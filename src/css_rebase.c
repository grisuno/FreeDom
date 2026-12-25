/*
 * css_rebase — font- and viewport-relative units rebased in the sheet text
 * (rem/vw, len_rebase) and the root element's font-size.
 */

#include "css_internal.h"

css_status css_parse_media(const char *text, size_t len, const css_media *media,
                           css_sheet **out);
css_status css_parse_scoped(const char *text, size_t len, const css_media *media,
                            const char *root_scope, css_sheet **out);
css_status css_parse_logged(const char *text, size_t len, const css_media *media,
                            const char *root_scope, css_sheet **out,
                            css_drop_log *log);
void css_free(css_sheet *s);


/* --- rem rebased on the root font-size -------------------------------------
 *
 * The root element's font-size defines what `rem` means for the whole sheet, and
 * `html { font-size: 62.5% }` (so 1rem == 10px) is a near-universal idiom. Holding
 * rem at a fixed 16px rendered every such page 1.6x too large. See spec/css.md
 * "rem is rebased on the root font-size".
 *
 * The rebase rewrites the sheet TEXT rather than threading a base through the 22
 * interp_len call sites, so one change covers font-size, line-height, every box
 * length, calc()/min()/max()/clamp(), shorthands, gradients and var()-substituted
 * values at once, with no unit decoder left behind on the old base. */

int css_media_height(const css_media *m) {
    return (m != NULL && m->height_px > 0) ? m->height_px : CSS_MEDIA_DEFAULT_HEIGHT;
}

double css_sheet_viewport_h(const css_sheet *sheet) {
    return (sheet != NULL && sheet->rw_vh_px > 0.0) ? sheet->rw_vh_px * 100.0
                                                    : (double)CSS_MEDIA_DEFAULT_HEIGHT;
}

/* True for a character that continues a CSS identifier, so a `rem` glued to one is
 * part of a name and not a unit. */
static int rem_ident_ch(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
        || (c >= '0' && c <= '9') || c == '_' || c == '-';
}

/* True when a number may START at a character preceded by prev -- i.e. prev cannot
 * be part of a longer name or number. A sign is deliberately allowed through so the
 * '-' of `-1.5rem` stays in the output and keeps the value negative. */
static int rem_num_starts_after(char prev) {
    if ((prev >= 'a' && prev <= 'z') || (prev >= 'A' && prev <= 'Z')) return 0;
    if (prev >= '0' && prev <= '9') return 0;
    return prev != '_' && prev != '.' && prev != '#' && prev != '%';
}

/* Appends the px equivalent of num rem. Returns 0 (and writes nothing) when the
 * product is not a sane finite length or does not fit, so the caller can fall back
 * to copying the source token verbatim -- fail closed to the pre-rebase reading
 * rather than emitting a bogus length. */
static int rem_emit_px(char *out, size_t cap, size_t *o, double px) {
    if (!(px > -1e9 && px < 1e9)) return 0;
    size_t space = cap - *o;
    if (space == 0) return 0;
    int r = snprintf(out + *o, space, "%.4f", px);
    if (r < 0 || (size_t)r >= space) return 0;
    size_t end = *o + (size_t)r;
    while (end > *o && out[end - 1] == '0') --end;          /* 10.0800 -> 10.08 */
    if (end > *o && out[end - 1] == '.') --end;             /* 16.0000 -> 16    */
    if (cap - end < 3) return 0;
    out[end++] = 'p';
    out[end++] = 'x';
    out[end] = '\0';
    *o = end;
    return 1;
}

/* px per unit for a unit identifier u[0,len) under c, or 0 when c leaves it alone.
 * The viewport WIDTH family is vw/vi (inline axis = width, horizontal writing) with
 * the s/l/d variants of CSS Values 4 6.1.2 -- no toolbars here, so all three are
 * the same viewport. vmin/vmax take both axes. vh/vb are left alone at the normalized
 * height, which is what the length parser already resolves them against. */
static double len_unit_px(const char *u, size_t len, const len_rebase_ctx *c) {
    char k[8];
    if (len == 0 || len >= sizeof k) return 0.0;
    for (size_t i = 0; i < len; ++i) k[i] = (char)csel_lower_ch(u[i]);
    k[len] = '\0';
    if (c->rem_px > 0.0 && strcmp(k, "rem") == 0) return c->rem_px;
    if (c->vw_px <= 0.0) return 0.0;
    const char *b = k;
    if ((k[0] == 's' || k[0] == 'l' || k[0] == 'd') && k[1] == 'v') b = k + 1;
    if (strcmp(b, "vw") == 0 || strcmp(b, "vi") == 0) return c->vw_px;
    if (strcmp(b, "vh") == 0 || strcmp(b, "vb") == 0)
        return (c->vh_px != (double)CSS_MEDIA_DEFAULT_HEIGHT / 100.0) ? c->vh_px : 0.0;
    if (strcmp(b, "vmin") == 0) return (c->vw_px < c->vh_px) ? c->vw_px : c->vh_px;
    if (strcmp(b, "vmax") == 0) return (c->vw_px > c->vh_px) ? c->vw_px : c->vh_px;
    return 0.0;
}

/* Rewrites every `<number><unit>` length whose unit c scales (rem, and the viewport
 * width family) in s[0,n) into `<number x scale>px`. Pure: text in, freshly malloc'd
 * NUL-terminated text out (*outlen excludes the NUL). Returns NULL on OOM or an
 * unrepresentable size; the caller then keeps the original text, so a failure costs
 * correctness on those units and nothing else.
 *
 * Only DECLARATION VALUES are touched -- the scan tracks brace depth and rewrites
 * solely between a ':' inside a block and the next ';'/'{'/'}'. That single rule is
 * what keeps three classes of text safe at once:
 *   - at-rule preludes (`@media (min-width: 48rem)`), which sit at depth 0 and where
 *     rem means the INITIAL 16px, never the author's root (spec/css_mq.md);
 *   - selectors, including a class that merely spells a unit (`.mt-1rem`, `.w-100vw`);
 *   - quoted strings and url(...), skipped explicitly since `content: "5rem"` is
 *     text and a data: URI is opaque.
 * An inline style is a bare declaration list, so c->in_block starts it at depth 1. */
char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen) {
    /* V-001: a rebased token is at most ~3x its source ("1vw" -> "10.08px" plus
     * headroom for the widest finite product), and the multiply must not wrap. */
    if (n > (SIZE_MAX - 64) / 3) return NULL;
    size_t cap = 3 * n + 64;
    char *out = (char *)malloc(cap);
    if (out == NULL) return NULL;

    size_t o = 0, i = 0;
    int depth = c->in_block ? 1 : 0, in_value = 0;
    while (i < n && o + 1 < cap) {
        char ch = s[i];

        if (ch == '"' || ch == '\'') {               /* quoted text: verbatim */
            char q = ch;
            out[o++] = s[i++];
            while (i < n && o + 2 < cap) {
                if (s[i] == '\\' && i + 1 < n) { out[o++] = s[i++]; out[o++] = s[i++]; continue; }
                int closing = (s[i] == q);
                out[o++] = s[i++];
                if (closing) break;
            }
            continue;
        }
        if (in_value && (ch == 'u' || ch == 'U') && i + 4 <= n
            && csel_lower_ch(s[i + 1]) == 'r' && csel_lower_ch(s[i + 2]) == 'l'
            && s[i + 3] == '(') {                    /* url(...): opaque */
            size_t q = i + 4;
            while (q < n && (s[q] == ' ' || s[q] == '\t' || s[q] == '\n' || s[q] == '\r' || s[q] == '\f')) ++q;
            if (q < n && (s[q] == '"' || s[q] == '\'')) {    /* url("..."): the string rule above ends it */
                while (i < q && o + 1 < cap) out[o++] = s[i++];
                continue;
            }
            while (i < n && o + 1 < cap) {
                int closing = (s[i] == ')');
                out[o++] = s[i++];
                if (closing) break;
            }
            continue;
        }
        if (ch == '{')      { ++depth; in_value = 0; out[o++] = s[i++]; continue; }
        if (ch == '}')      { if (depth > 0) --depth; in_value = 0; out[o++] = s[i++]; continue; }
        if (ch == ';')      { in_value = 0; out[o++] = s[i++]; continue; }
        if (ch == ':')      { if (depth > 0) in_value = 1; out[o++] = s[i++]; continue; }

        /* A `<number><unit>` token, and only in a declaration value. */
        if (in_value && (ch == '.' || (ch >= '0' && ch <= '9'))
            && (i == 0 || rem_num_starts_after(s[i - 1]))
            && !(i >= 2 && s[i - 1] == '-' && s[i - 2] == '-')) {
            double num;
            const char *endp;
            if (parse_num(s + i, &num, &endp)) {
                size_t nlen = (size_t)(endp - (s + i));
                size_t u = i + nlen, ue = u;
                while (ue < n && ((s[ue] >= 'a' && s[ue] <= 'z') || (s[ue] >= 'A' && s[ue] <= 'Z')))
                    ++ue;
                double per = (ue > u && (ue >= n || !rem_ident_ch(s[ue])))
                             ? len_unit_px(s + u, ue - u, c) : 0.0;
                if (per > 0.0 && rem_emit_px(out, cap, &o, num * per)) {
                    i = ue;
                    continue;
                }
            }
        }
        out[o++] = s[i++];
    }
    if (i < n) { free(out); return NULL; }   /* fail closed rather than truncate */
    out[o] = '\0';
    *outlen = o;
    return out;
}

static char *rem_rebase(const char *s, size_t n, double rem_px, size_t *outlen) {
    const len_rebase_ctx c = { rem_px, 0.0, 0.0, 0 };
    return len_rebase(s, n, &c, outlen);
}

/* Rewinds a sheet to empty while keeping every allocation, so the text can be
 * re-parsed in place. Caps are preserved; only the counters move. */
/* (Re)builds the rule index once a full parse has filled sels[]. */
static void sheet_index(css_sheet *sh) {
    cix_free(&sh->idx);
    cix_build_ptrs(sh->sels, sh->nsels, &sh->idx);
}

static void sheet_rewind(css_sheet *sh) {
    /* V-002: the declaration slots are RECYCLED by the re-parse, and a property
     * emitter only writes the fields its property has. Without this, a slot that
     * held `margin:2em` on the first pass would hand its coefficient to whatever
     * non-length declaration lands there on the second -- and rem_rebase makes
     * that second pass the normal case, not an edge one. */
    if (sh->decls != NULL && sh->decls_cap > 0)
        memset(sh->decls, 0, sh->decls_cap * sizeof *sh->decls);
    sh->ndecls = 0;
    sh->nrules = 0;
    while (sh->nsels > 0) free(sh->sels[--sh->nsels]);
    cix_free(&sh->idx);
    cvr_reset(&sh->vars);
    sh->nbg_urls = 0;
    sh->ncontent_urls = 0;
    sh->nkf = 0;
    sh->nfont_faces = 0;
    while (sh->nraw > 0) free(sh->raw[--sh->nraw]);
    cvr_reset(&sh->initial);
    memset(&sh->layers, 0, sizeof sh->layers);
    sh->cur_layer = 0;
    sh->cur_layer_path[0] = '\0';
    while (sh->ncq > 0) free(sh->cq[--sh->ncq].text);
    sh->cur_cq = 0;
}

/* Replaces a sheet's contents with the result of parsing s[0,n). Custom properties
 * are collected first so every var() reference resolves against the complete table
 * regardless of document order, exactly as on the first parse. */
static void sheet_reparse(css_sheet *sh, const char *s, size_t n,
                          const css_media *m, const char *root_scope,
                          css_drop_log *log) {
    sheet_rewind(sh);
    collect_custom_props_scoped(s, 0, n, m, root_scope, &sh->vars, &sh->initial, 0);
    parse_block(sh, s, 0, n, m, 0, log);
    sheet_index(sh);
}

/* The root element's font-size in px, as the cascade resolves it (16px when the
 * sheet leaves the root alone). Tag "html" is what PSEUDO_ROOT matches, so `:root`
 * rules are included. */
static double sheet_root_font_px(const css_sheet *sh, const css_media *m) {
    css_style root = css_resolve(sh, "html", NULL, NULL, 0, m->root_style, 0);
    if (root.font_scale <= 0) return CL_INITIAL_FONT_SIZE;
    return CL_INITIAL_FONT_SIZE * (double)root.font_scale / CSS_FONT_ONE;
}

char *strip_comments(const char *text, size_t len, size_t *outlen) {
    if (len == (size_t)-1) return NULL;
    /* CSS Syntax 3 section 3.2 "Decode bytes": a stylesheet that begins with a
     * U+FEFF BYTE ORDER MARK has it REMOVED before tokenizing. Everywhere else
     * U+FEFF is ZERO WIDTH NO-BREAK SPACE, an ordinary identifier-invalid
     * character, so only the leading one is stripped.
     *
     * Measured on ddg-results, whose <style> opens with a BOM: the first rule's
     * selector parsed as "<BOM>:root", which is not a selector this engine can
     * recognise as root-scoped, so the entire custom-property palette was never
     * collected and forty var() declarations -- font sizes, widths, radii, the
     * whole theme -- died as invalid values further down. One byte. */
    if (len >= 3 && (unsigned char)text[0] == 0xEF &&
        (unsigned char)text[1] == 0xBB && (unsigned char)text[2] == 0xBF) {
        text += 3;
        len  -= 3;
    }
    char *buf = (char *)malloc(len + 1);
    if (buf == NULL) return NULL;
    size_t o = 0, i = 0;
    char q = '\0';
    while (i < len) {
        if (q != '\0') {   /* a string holds no comment; a raw newline ends a bad one */
            if (text[i] == '\\' && i + 1 < len) buf[o++] = text[i++];
            else if (text[i] == q || text[i] == '\n') q = '\0';
            buf[o++] = text[i++];
        } else if (i + 1 < len && text[i] == '/' && text[i+1] == '*') {
            i += 2;
            while (i + 1 < len && !(text[i] == '*' && text[i+1] == '/')) ++i;
            i = (i + 1 < len) ? i + 2 : len;
            buf[o++] = ' ';
        } else {
            if (text[i] == '"' || text[i] == '\'') q = text[i];
            buf[o++] = text[i++];
        }
    }
    buf[o] = '\0';
    *outlen = o;
    return buf;
}

css_status css_parse(const char *text, size_t len, css_sheet **out) {
    return css_parse_media(text, len, NULL, out);
}

css_status css_parse_media(const char *text, size_t len, const css_media *media,
                           css_sheet **out) {
    return css_parse_scoped(text, len, media, NULL, out);
}

css_status css_parse_scoped(const char *text, size_t len, const css_media *media,
                            const char *root_scope, css_sheet **out) {
    return css_parse_logged(text, len, media, root_scope, out, NULL);
}

css_status css_parse_logged(const char *text, size_t len, const css_media *media,
                            const char *root_scope, css_sheet **out,
                            css_drop_log *log) {
    if (out == NULL) return CSS_ERR_NULL_ARG;
    if (log != NULL) { log->n = 0; log->total = 0; }
    css_sheet *sh = (css_sheet *)calloc(1, sizeof *sh);
    if (sh == NULL) return CSS_ERR_OOM;
    css_media def = { 0, 0, CSS_MEDIA_DEFAULT_WIDTH, NULL, NULL, NULL, 0 };  /* screen / light / desktop */
    const css_media *m = (media != NULL) ? media : &def;

    /* Allocate initial dynamic arrays. Start small; add_rule doubles on demand.
     * Leak-safe: if any alloc fails, css_free releases whatever was allocated. */
    /* V-002: calloc, not malloc. A property emitter writes only the fields its
     * property has -- `emil`, the font-relative coefficient, is written by the
     * LENGTH emitters alone -- so an unzeroed slot hands a non-length
     * declaration a coefficient made of whatever the allocator returned, and
     * the cascade then scales it by the element's font-size. Measured: a page
     * whose only rule was `font-size:32px` came out 158px tall instead of 45,
     * because P_FONT_SIZE picked up a coefficient off a recycled text buffer. */
    sh->decls = (css_decl *)calloc(CSS_INIT_DECLS, sizeof(css_decl));
    sh->decls_cap = sh->decls ? CSS_INIT_DECLS : 0;
    sh->rules = (css_rule *)malloc(CSS_INIT_RULES * sizeof(css_rule));
    sh->rules_cap = sh->rules ? CSS_INIT_RULES : 0;
    sh->sels = (css_sel **)malloc(CSS_INIT_SELS * sizeof(css_sel *));
    sh->sels_cap = sh->sels ? CSS_INIT_SELS : 0;

    if (text != NULL) {
        if (len == 0) len = strlen(text);
        size_t clen = 0;
        char *clean = strip_comments(text, len, &clen);
        if (clean == NULL) { css_free(sh); return CSS_ERR_OOM; }
        /* CSS Nesting (spec/css_nest.md): desugared to flat rules in the text, so the
         * parser, the cascade and the @media gate see ordinary rules. A sheet with no
         * nested block keeps its text byte-identical. A flatten failure keeps the flat
         * text: the parser then drops the nested blocks as before. */
        if (cn_has_nesting(clean, clen)) {
            char *flat = NULL;
            size_t flen = 0;
            if (cn_flatten(clean, clen, &flat, &flen) == CN_OK) {
                free(clean);
                clean = flat;
                clen = flen;
            }
        }
        /* Viewport WIDTH units resolve against the render width @media already sees
         * (owner decision 2026-10-15): a computed length then leaks nothing a width
         * query did not. Rewritten once in the text, like rem below, so every
         * consumer (shorthands, calc(), var() values) gets it with no context
         * threaded through the emitters. The default width skips it entirely, so
         * that path stays byte-identical. The height is the window's for a trusted
         * page only (css_media.height_px). */
        int media_w = (m->width_px > 0) ? m->width_px : CSS_MEDIA_DEFAULT_WIDTH;
        if (media_w != CSS_MEDIA_DEFAULT_WIDTH || css_media_height(m) != CSS_MEDIA_DEFAULT_HEIGHT) {
            const len_rebase_ctx vc = { 0.0, (double)media_w / 100.0,
                                        (double)css_media_height(m) / 100.0, 0 };
            size_t vlen = 0;
            char *v = len_rebase(clean, clen, &vc, &vlen);
            if (v != NULL) {
                free(clean);
                clean = v;
                clen = vlen;
                sh->rw_vw_px = vc.vw_px;
                sh->rw_vh_px = vc.vh_px;
            }
        }
        collect_custom_props_scoped(clean, 0, clen, m, root_scope, &sh->vars,
                                    &sh->initial, 0);
        parse_block(sh, clean, 0, clen, m, 0, log);
        sheet_index(sh);

        /* Second pass, only when the sheet redefines the root font-size: `rem` is
         * the ROOT em, so `html{font-size:62.5%}` makes 1rem 10px and not 16px.
         * The size is read back through the real cascade, so specificity,
         * !important, document order and @media gating all apply with no second
         * selector engine to keep in sync. A sheet that leaves the root alone never
         * reaches the rebase, so the default path is byte-identical. */
        double rem_px = sheet_root_font_px(sh, m);
        if (rem_px != 16.0) {
            size_t rlen = 0;
            char *rebased = rem_rebase(clean, clen, rem_px, &rlen);
            if (rebased != NULL) {
                /* The rebase re-parses the whole sheet, so the first pass's drops
                 * are about text that no longer exists: restart the log rather than
                 * double-count. `total` is reset with it -- a report that counted
                 * both passes would claim twice the real number. */
                if (log != NULL) { log->n = 0; log->total = 0; }
                sheet_reparse(sh, rebased, rlen, m, root_scope, log);
                /* The rebase must be a FIXED POINT. If rewriting the sheet also
                 * moved the root size, the root declared its own font-size in rem
                 * -- where the spec says rem means the INITIAL 16px, not the value
                 * being defined -- so the rewrite fed on itself. Abstain and
                 * restore the unrebased parse rather than compound the error. */
                sh->rw_rem_px = rem_px;   /* the style attribute is rewritten by it */
                if (sheet_root_font_px(sh, m) != rem_px) {
                    sh->rw_rem_px = 0.0;
                    if (log != NULL) { log->n = 0; log->total = 0; }
                    sheet_reparse(sh, clean, clen, m, root_scope, log);
                }
                free(rebased);
            }
        }
        free(clean);
    }
    *out = sh;
    return CSS_OK;
}

void css_free(css_sheet *s) {
    if (s == NULL) return;
    free(s->decls);
    free(s->rules);
    while (s->nsels > 0) free(s->sels[--s->nsels]);
    free(s->sels);
    cix_free(&s->idx);
    cvr_free(&s->vars);
    cvr_free(&s->initial);
    for (size_t i = 0; i < s->nraw; ++i) free(s->raw[i]);
    free(s->raw);
    free(s->bg_urls);
    free(s->content_urls);
    free(s->kf);
    while (s->ncq > 0) free(s->cq[--s->ncq].text);
    free(s->cq);
    free(s);
}


/* Applies one declaration to the running style if it wins its property slot. The
 * cascade is two-tiered: an !important declaration beats any non-important one
 * (regardless of specificity); within a tier the higher specificity wins, ties
 * broken by document order. wi/ws/wo track the winning tier/specificity/order so far. */
/* Looks up an attribute value on the element being styled (names are stored
 * lowercased by css_chain; the query is lowercased at parse). NULL when absent. */
static const char *content_attr_of(const css_element *el, const char *name) {
    if (el == NULL || name == NULL) return NULL;
    for (size_t i = 0; i < el->nattrs; ++i) {
        if (el->attrs[i].name != NULL && csel_ci_eq(el->attrs[i].name, name))
            return el->attrs[i].value;
    }
    return NULL;
}

/* The CSS_INH_* bit of a slot, 0 for the ones that inherit on their own or that nobody copies. */
static unsigned inherit_bit(int slot) {
    switch (slot) {
        case P_BOXSIZING:     return CSS_INH_BOX_SIZING;
        case P_BG:            return CSS_INH_BACKGROUND;
        case P_WIDTH:         return CSS_INH_WIDTH;
        case P_HEIGHT:        return CSS_INH_HEIGHT;
        case P_MINHEIGHT:     return CSS_INH_MIN_HEIGHT;
        case P_MAXHEIGHT:     return CSS_INH_MAX_HEIGHT;
        case P_MAXWIDTH:      return CSS_INH_MAX_WIDTH;
        case P_OPACITY:       return CSS_INH_OPACITY;
        case P_BORDER_RADIUS: return CSS_INH_RADIUS_TL;
        case P_RADIUS_TR:     return CSS_INH_RADIUS_TR;
        case P_RADIUS_BR:     return CSS_INH_RADIUS_BR;
        case P_RADIUS_BL:     return CSS_INH_RADIUS_BL;
        case P_PAD_TOP:       return CSS_INH_PAD_TOP;
        case P_PAD_RIGHT:     return CSS_INH_PAD_RIGHT;
        case P_PAD_BOTTOM:    return CSS_INH_PAD_BOTTOM;
        case P_PAD_LEFT:      return CSS_INH_PAD_LEFT;
        case P_MARGIN_TOP:    return CSS_INH_MARGIN_TOP;
        case P_MARGIN_RIGHT:  return CSS_INH_MARGIN_RIGHT;
        case P_MARGIN_BOTTOM: return CSS_INH_MARGIN_BOTTOM;
        case P_MARGIN_LEFT:   return CSS_INH_MARGIN_LEFT;
        default:              return 0;
    }
}

void css_inherit_from(css_style *st, const css_style *parent) {
    unsigned in = st->inherit;
    st->inherit = 0;
    if (in == 0 || parent == NULL) return;
#define INH_LEN(bit, field, slot) \
    if (in & (bit)) { st->field = parent->field; st->pct[slot] = parent->pct[slot]; }
    if (in & CSS_INH_BOX_SIZING) st->box_sizing = parent->box_sizing;
    if (in & CSS_INH_OPACITY) st->opacity = parent->opacity;
    if (in & CSS_INH_BACKGROUND) {
        /* A parent nobody painted is transparent, which is not "undeclared": a button has a face then. */
        st->background = parent->background == -1 ? CC_COLOR_TRANSPARENT : parent->background;
        st->bg_alpha = parent->bg_alpha;
    }
    INH_LEN(CSS_INH_WIDTH, width, CSS_PCT_WIDTH)
    INH_LEN(CSS_INH_HEIGHT, height, CSS_PCT_HEIGHT)
    INH_LEN(CSS_INH_MIN_HEIGHT, min_height, CSS_PCT_MIN_HEIGHT)
    INH_LEN(CSS_INH_MAX_HEIGHT, max_height, CSS_PCT_MAX_HEIGHT)
    INH_LEN(CSS_INH_MAX_WIDTH, max_width, CSS_PCT_MAX_WIDTH)
    INH_LEN(CSS_INH_RADIUS_TL, border_radius, CSS_PCT_RADIUS_TL)
    INH_LEN(CSS_INH_RADIUS_TR, border_radius_tr, CSS_PCT_RADIUS_TR)
    INH_LEN(CSS_INH_RADIUS_BR, border_radius_br, CSS_PCT_RADIUS_BR)
    INH_LEN(CSS_INH_RADIUS_BL, border_radius_bl, CSS_PCT_RADIUS_BL)
    INH_LEN(CSS_INH_PAD_TOP, pad_top, CSS_PCT_PAD_TOP)
    INH_LEN(CSS_INH_PAD_RIGHT, pad_right, CSS_PCT_PAD_RIGHT)
    INH_LEN(CSS_INH_PAD_BOTTOM, pad_bottom, CSS_PCT_PAD_BOTTOM)
    INH_LEN(CSS_INH_PAD_LEFT, pad_left, CSS_PCT_PAD_LEFT)
    INH_LEN(CSS_INH_MARGIN_TOP, margin_top, CSS_PCT_MARGIN_TOP)
    INH_LEN(CSS_INH_MARGIN_RIGHT, margin_right, CSS_PCT_MARGIN_RIGHT)
    INH_LEN(CSS_INH_MARGIN_BOTTOM, margin_bottom, CSS_PCT_MARGIN_BOTTOM)
    INH_LEN(CSS_INH_MARGIN_LEFT, margin_left, CSS_PCT_MARGIN_LEFT)
#undef INH_LEN
}

/* A new winning width/height leaves the bounds of the one it beat behind. wem == NULL is the
 * font-size fold re-applying the same winner: its bounds stay. */
static void reset_bounds(int b[4]) {
    b[0] = CSS_LEN_UNSET; b[1] = 0;
    b[2] = CSS_LEN_UNSET; b[3] = 0;
}

void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
                        const css_decl *d,
                        int spec, int layer, int ord, const char (*urltab)[CSS_URL_MAX],
                        const char (*contenttab)[CSS_URL_MAX], int pseudo_kind,
                        const css_element *el, const css_sheet *sheet) {
    /* CSS 2.1 §12.1: a ::before/::after rule styles the GENERATED box, never the
     * element it originates from. Only `content` crosses over, because that is how
     * the generated text reaches page_view (which materialises it as a synthetic
     * run); the pseudo's own geometry has no box of its own here yet.
     *
     * Letting the rest through handed the originating element the pseudo's layout.
     * Wikipedia's
     *   figure[typeof~='mw:File/Thumb'] > figcaption::before{content:'';width:15px;float:right}
     * gave the whole <figcaption> a 15px width cap -- the article's image captions
     * came out as 131 one-character lines in a column at the page edge.
     *
     * Rejected BEFORE the cascade slots are claimed: a pseudo rule that took the slot
     * and then declined to write would block a later real rule for the same property,
     * turning a visible leak into a silent drop. Fails closed either way -- an
     * unrepresentable pseudo box paints nothing rather than corrupting a real one. */
    if ((pseudo_kind == PSEUDO_BEFORE || pseudo_kind == PSEUDO_AFTER)
        && d->prop != P_CONTENT) {
        return;
    }
    int slot = d->prop;
    int imp = d->important;
    /* Cascade layers compare BEFORE specificity (CSS Cascade 5 section 6.4), so both
     * fold into one value; layer < 0 means the caller already passes one. */
    if (layer >= 0) spec = car_effective_spec(spec, layer, imp);
    int win = imp > wi[slot] ||
              (imp == wi[slot] && (spec > ws[slot] || (spec == ws[slot] && ord >= wo[slot])));
    if (win) {
        int had_winner = (wi[slot] >= 0);
        wi[slot] = imp;
        ws[slot] = spec;
        wo[slot] = ord;
        /* A CSS-wide keyword WINS the slot and writes nothing (CSS Cascade 5
         * section 7.3). Leaving the field at the style's unset default is what
         * gives the keyword its meaning without a second slot->field switch that
         * would go stale: the caller's ancestor merge fills an unset inherited
         * property from the parent (`inherit`), and an unset non-inherited one
         * stands at its initial value (`initial`/`unset`/`revert`).
         *
         * The winner bookkeeping above is the whole point -- it is what stops a
         * lower-specificity rule from writing the slot afterwards. The font-relative
         * and value caches are cleared so the font-size fold cannot re-apply a
         * coefficient belonging to the declaration this one just beat. */
        {
            unsigned ib = inherit_bit(slot);
            o->inherit = (ib != 0 && d->inherit) ? (o->inherit | ib) : (o->inherit & ~ib);
        }
        if (d->wide) {
            if (wem != NULL) wem[slot] = 0;
            /* A LOSER that won the slot earlier may already have written the field,
             * and this keyword cannot undo it here (it has no value to write). Flag
             * the slot: resolve_core re-runs the cascade with it pre-claimed, so the
             * loser never writes and the field keeps its initial value. */
            if (wv  != NULL) wv[slot]  = had_winner ? CSS_WIDE_RESET : CSS_LEN_UNSET;
            /* wide == 1 cannot write: the generic tail claims slots for properties
             * whose unset default it does not know. wide == 2 comes from an emitter
             * that does know it and carries it in ival, so it falls through to the
             * switch and actually clears the field -- without that, the claim wins
             * the slot but leaves an earlier lower-specificity value in place. */
            if (d->wide == 1) return;
        }
        /* Remember the winner's font-relative coefficient so the fold below can
         * find it without a second slot->field mapping. wem may be NULL for
         * callers that do not fold (css_parse_inline, which has no element and
         * therefore no computed font-size). */
        if (wem != NULL) { wem[slot] = d->emil; wem[P_NSLOTS + slot] = d->lhil; }
        if (wv  != NULL) wv[slot]  = d->ival;
        if (d->prop >= P_BG2_GEO0 && d->prop <= P_BG2_GEO9) {
            o->bg2_geo[d->prop - P_BG2_GEO0] = d->ival;
            return;
        }
        switch (d->prop) {
            case P_COLOR:    o->color = d->ival; break;
            case P_SVG_FILL: o->svg_fill = d->ival; break;
            case P_SVG_STROKE: o->svg_stroke = d->ival; break;
            case P_SVG_STROKE_W: o->svg_stroke_w = d->ival; break;
            case P_BG:       o->background = d->ival; break;
            case P_BG_ALPHA: o->bg_alpha = d->ival; break;
            case P_BG_GRAD_ANGLE: o->bg_grad_angle = d->ival; break;
            case P_BG_GRAD_N:     o->bg_grad_n = d->ival; break;
            case P_BG_GRAD_RADIAL: o->bg_grad_radial = d->ival; break;
            case P_MASK_N:    o->mask_n = d->ival; break;
            case P_MASK_COMP: o->mask_comp = d->ival; break;
            case P_MASK_CLIP: o->mask_clip = d->ival; break;
            case P_MASK_L0A: case P_MASK_L0B: case P_MASK_L0C:
                o->mask_w[d->prop - P_MASK_L0A] = d->ival; break;
            case P_MASK_L1A: case P_MASK_L1B: case P_MASK_L1C:
                o->mask_w[3 + (d->prop - P_MASK_L1A)] = d->ival; break;
            case P_BG_RAD_SIZE: o->bg_rad_size = d->ival; break;
            case P_BG_RAD_CX:   o->bg_rad_cx = d->ival; break;
            case P_BG_RAD_CY:   o->bg_rad_cy = d->ival; break;
            case P_BG_RAD_RX:   o->bg_rad_rx = d->ival; break;
            case P_BG_RAD_RY:   o->bg_rad_ry = d->ival; break;
            case P_BG_GRAD_C0: case P_BG_GRAD_C1:
            case P_BG_GRAD_C2: case P_BG_GRAD_C3:
                o->bg_grad_c[d->prop - P_BG_GRAD_C0] = d->ival; break;
            case P_BG_GRAD_POS0: case P_BG_GRAD_POS1:
            case P_BG_GRAD_POS2: case P_BG_GRAD_POS3:
                o->bg_grad_pos[d->prop - P_BG_GRAD_POS0] = d->ival; break;
            case P_BG_IMAGE_URL:
                if (d->ival < 0) {
                    o->bg_image_url[0] = '\0';
                } else {
                    memcpy(o->bg_image_url, urltab[d->ival], CSS_URL_MAX);
                    o->bg_image_url[CSS_URL_MAX - 1] = '\0';
                }
                break;
            case P_CLIP_SHAPE: {
                size_t n = d->ival < 0 ? 0 : strlen(urltab[d->ival]);
                if (n >= sizeof o->clip_shape) n = 0;
                if (n > 0) memcpy(o->clip_shape, urltab[d->ival], n);
                o->clip_shape[n] = '\0';
                break;
            }
            case P_MASK_URL:
                if (d->ival < 0) {
                    o->mask_url[0] = '\0';
                } else {
                    memcpy(o->mask_url, urltab[d->ival], CSS_URL_MAX);
                    o->mask_url[CSS_URL_MAX - 1] = '\0';
                }
                break;
            case P_MASK_GEO0: case P_MASK_GEO1: case P_MASK_GEO2: case P_MASK_GEO3:
            case P_MASK_GEO4: case P_MASK_GEO5: case P_MASK_GEO6: case P_MASK_GEO7:
            case P_MASK_GEO8: case P_MASK_GEO9:
                o->mask_geo[d->prop - P_MASK_GEO0] = d->ival;
                break;
            case P_BG_GRAD_C4: case P_BG_GRAD_C4 + 1: case P_BG_GRAD_C4 + 2: case P_BG_GRAD_C7:
                o->bg_grad_c[4 + d->prop - P_BG_GRAD_C4] = d->ival; break;
            case P_BG_GRAD_POS4: case P_BG_GRAD_POS4 + 1: case P_BG_GRAD_POS4 + 2: case P_BG_GRAD_POS7:
                o->bg_grad_pos[4 + d->prop - P_BG_GRAD_POS4] = d->ival; break;
            case P_BG2_SIZE_N: o->bg2_size_n = d->ival; break;
            case P_BG2_POS_N:  o->bg2_pos_n = d->ival; break;
            case P_BG_IMAGE_URL2:
                if (d->ival < 0) {
                    o->bg_image_url2[0] = '\0';
                } else {
                    memcpy(o->bg_image_url2, urltab[d->ival], CSS_URL_MAX);
                    o->bg_image_url2[CSS_URL_MAX - 1] = '\0';
                }
                break;
            case P_ALIGN:    o->text_align = (css_align)d->ival; break;
            case P_FONTSIZE: o->font_scale = d->ival; break;
            case P_FONTABS:  o->font_abs = d->ival; break;
            case P_LINEHEIGHT: o->line_scale = d->ival; break;
            case P_WEIGHT:   o->bold = d->ival >= 0 ? d->ival >= CSS_WEIGHT_BOLD_MIN : -1;
                             o->weight = d->ival > 0 ? d->ival : 0; break;
            case P_STYLE:    o->italic = d->ival; break;
            case P_TEXTDECO:       o->text_decoration = d->ival; break;
            case P_TEXTDECO_COLOR: o->text_decoration_color = d->ival; break;
            case P_TEXTDECO_STYLE: o->text_decoration_style = d->ival; break;
            case P_DISPLAY:
                o->display = (css_display)(d->ival & CSS_DISP_INNER_MASK);
                o->display_inline = (d->ival & CSS_DISP_INLINE_OUTER) != 0;
                o->display_legacy_box = (d->ival & CSS_DISP_LEGACY_BOX) != 0;
                break;
            case P_GAP:      o->gap = d->ival; break;
            case P_JUSTIFY:  o->justify = (css_justify)d->ival; break;
            case P_GRIDCOLS: o->grid_cols = d->ival; break;
            case P_GRID_TRACK0: case P_GRID_TRACK1: case P_GRID_TRACK2:
            case P_GRID_TRACK3: case P_GRID_TRACK4: case P_GRID_TRACK5:
            case P_GRID_TRACK6: case P_GRID_TRACK7:
                o->grid_col_w[d->prop - P_GRID_TRACK0] = d->ival; break;
            case P_GRID_TMIN0: case P_GRID_TMIN1: case P_GRID_TMIN2:
            case P_GRID_TMIN3: case P_GRID_TMIN4: case P_GRID_TMIN5:
            case P_GRID_TMIN6: case P_GRID_TMIN7:
                o->grid_col_min[d->prop - P_GRID_TMIN0] = d->ival; break;
            case P_GRID_RTRACK0: case P_GRID_RTRACK1: case P_GRID_RTRACK2:
            case P_GRID_RTRACK3: case P_GRID_RTRACK4: case P_GRID_RTRACK5:
            case P_GRID_RTRACK6: case P_GRID_RTRACK7:
                o->grid_row_h[d->prop - P_GRID_RTRACK0] = d->ival; break;
            case P_MARGIN_TOP:    o->margin_top = d->ival; break;
            case P_MARGIN_RIGHT:  o->margin_right = d->ival; break;
            case P_MARGIN_BOTTOM: o->margin_bottom = d->ival; break;
            case P_MARGIN_LEFT:   o->margin_left = d->ival; break;
            case P_PAD_TOP:    o->pad_top = d->ival; break;
            case P_PAD_RIGHT:  o->pad_right = d->ival; break;
            case P_PAD_BOTTOM: o->pad_bottom = d->ival; break;
            case P_PAD_LEFT:   o->pad_left = d->ival; break;
            case P_WIDTH:
                o->width = d->ival; o->width_auto = (d->wide != 0);
                if (wem != NULL) reset_bounds(o->size_bound[0]);
                break;
            case P_WIDTH_LO: case P_WIDTH_LO_PM: case P_WIDTH_HI: case P_WIDTH_HI_PM:
                o->size_bound[0][d->prop - P_WIDTH_LO] = d->ival; break;
            case P_HEIGHT_LO: case P_HEIGHT_LO_PM: case P_HEIGHT_HI: case P_HEIGHT_HI_PM:
                o->size_bound[1][d->prop - P_HEIGHT_LO] = d->ival; break;
            case P_MAXWIDTH:   o->max_width = d->ival; break;

            case P_MINWIDTH:   o->min_width = d->ival; break;
            case P_HEIGHT:
                o->height = d->ival; o->height_auto = (d->wide != 0);
                if (wem != NULL) reset_bounds(o->size_bound[1]);
                break;
            case P_MINHEIGHT:  o->min_height = d->ival; break;
            case P_MAXHEIGHT:  o->max_height = d->ival; break;
            case P_FONTFAMILY:    o->font_family = d->ival; break;
            case P_FONTFACE:
                /* First-name match against the sheet's @font-face families
                 * (spec/webfont.md): the hash both sides agree on, or 0.
                 * No sheet (inline-only resolve), no pool, or no match all
                 * mean "no webfont" -- the bucket above still applies. */
                o->fontface = 0;
                o->font_list[0] = '\0';
                if (d->ival >= 0 && contenttab != NULL) {
                    const char *ls = contenttab[d->ival];
                    font_list_alias(sheet, ls, o->font_list, sizeof o->font_list);
                    /* @font-face matches the FIRST name of the list. */
                    char nm[WF_FAMILY_MAX];
                    size_t fl = strcspn(ls, ",");
                    if (sheet != NULL && fl > 0 && fl < sizeof nm) {
                        memcpy(nm, ls, fl);
                        nm[fl] = '\0';
                        for (size_t fi = 0; fi < sheet->nfont_faces; ++fi) {
                            if (csel_ci_eq(sheet->font_faces[fi].family, nm)) {
                                o->fontface = wf_name_hash(nm, fl);
                                break;
                            }
                        }
                    }
                }
                break;
            case P_TEXTTRANSFORM: o->text_transform = d->ival; break;
            case P_LETTERSPACING: o->letter_spacing = d->ival; break;
            case P_WORDSPACING:   o->word_spacing = d->ival; break;
            case P_SHADOW_DX:     o->shadow_dx = d->ival; break;
            case P_SHADOW_DY:     o->shadow_dy = d->ival; break;
            case P_SHADOW_COLOR:  o->shadow_color = d->ival; break;
            case P_OPACITY:       o->opacity = d->ival; break;
            case P_VALIGN:        o->valign = d->ival; break;
            case P_TEXTINDENT:    o->text_indent = d->ival; break;
            case P_WHITESPACE:    o->white_space = d->ival; break;
            case P_TEXT_BALANCE:  o->text_balance = d->ival; break;
            case P_TABSIZE:       o->tab_size = d->ival; break;
            case P_LISTSTYLE:     o->list_style = d->ival; break;
            case P_DIRECTION:     o->direction = d->ival; break;
            case P_POSITION:      o->position = d->ival; break;
            case P_INSET_TOP:     o->inset_top = d->ival; break;
            case P_INSET_RIGHT:   o->inset_right = d->ival; break;
            case P_INSET_BOTTOM:  o->inset_bottom = d->ival; break;
            case P_INSET_LEFT:    o->inset_left = d->ival; break;
            case P_ZINDEX:        o->z_index = d->ival; break;
            case P_BOXSIZING:     o->box_sizing = d->ival; break;
            case P_BW_TOP:        o->border_top_width = d->ival; break;
            case P_BW_RIGHT:      o->border_right_width = d->ival; break;
            case P_BW_BOTTOM:     o->border_bottom_width = d->ival; break;
            case P_BW_LEFT:       o->border_left_width = d->ival; break;
            case P_BS_TOP:        o->border_top_style = d->ival; break;
            case P_BS_RIGHT:      o->border_right_style = d->ival; break;
            case P_BS_BOTTOM:     o->border_bottom_style = d->ival; break;
            case P_BS_LEFT:       o->border_left_style = d->ival; break;
            case P_BC_TOP:        o->border_top_color = d->ival; break;
            case P_BC_RIGHT:      o->border_right_color = d->ival; break;
            case P_BC_BOTTOM:     o->border_bottom_color = d->ival; break;
            case P_BC_LEFT:       o->border_left_color = d->ival; break;
            case P_BORDER_RADIUS: o->border_radius = d->ival; break;
            case P_RADIUS_TR:     o->border_radius_tr = d->ival; break;
            case P_RADIUS_BR:     o->border_radius_br = d->ival; break;
            case P_RADIUS_BL:     o->border_radius_bl = d->ival; break;
            case P_BSHADOW_DX:     o->shadow2_dx = d->ival; break;
            case P_BSHADOW_DY:     o->shadow2_dy = d->ival; break;
            case P_BSHADOW_BLUR:   o->shadow2_blur = d->ival; break;
            case P_BSHADOW_SPREAD: o->shadow2_spread = d->ival; break;
            case P_BSHADOW_COLOR:  o->box_shadow_color = d->ival; break;
            case P_BSHADOW_N:      o->box_shadow_n = d->ival; break;
            case P_BSHADOW_INSET:  o->box_shadow_inset = d->ival; break;
            case P_OUTLINE_W:     o->outline_width = d->ival; break;
            case P_OUTLINE_S:     o->outline_style = d->ival; break;
            case P_OUTLINE_C:     o->outline_color = d->ival; break;
            case P_OUTLINE_OFFSET: o->outline_offset = d->ival; break;
            case P_FLEX_GROW:     o->flex_grow = d->ival; break;
            case P_FLEX_SHRINK:   o->flex_shrink = d->ival; break;
            case P_FLEX_BASIS:    o->flex_basis = d->ival; break;
            case P_ORDER:         o->order = d->ival; break;
            case P_ALIGN_ITEMS:   o->align_items = d->ival; break;
            case P_ALIGN_SELF:    o->align_self = d->ival; break;
            case P_ALIGN_CONTENT: o->align_content = d->ival; break;
            case P_JUSTIFY_ITEMS: o->justify_items = d->ival; break;
            case P_JUSTIFY_SELF:  o->justify_self = d->ival; break;
            case P_FLEX_DIR:      o->flex_direction = d->ival; break;
            case P_FLEX_WRAP:     o->flex_wrap = d->ival; break;
            case P_GRID_ROWS:     o->grid_rows = d->ival; break;
            case P_ROW_GAP:       o->row_gap = d->ival; break;
            case P_GRID_FLOW:     o->grid_auto_flow = d->ival; break;
            case P_GRID_AUTO_COL:     o->grid_auto_col = d->ival; break;
            case P_GRID_AUTO_COL_MIN: o->grid_auto_col_min = d->ival; break;
            case P_GRID_COL_START: o->grid_col_start = d->ival; break;
            case P_GRID_COL_END:   o->grid_col_end = d->ival; break;
            case P_GRID_ROW_START: o->grid_row_start = d->ival; break;
            case P_GRID_ROW_END:   o->grid_row_end = d->ival; break;
            case P_FLOAT:         o->float_side = d->ival; break;
            case P_CLEAR:         o->clear = d->ival; break;
            case P_VISIBILITY:    o->visibility = d->ival; break;
            case P_OVERFLOW_X:    o->overflow_x = d->ival; break;
            case P_OVERFLOW_Y:    o->overflow_y = d->ival; break;
            case P_CURSOR:        o->cursor = d->ival; break;
            case P_TEXT_OVERFLOW:   o->text_overflow = d->ival; break;
            case P_WORD_BREAK:      o->word_break = d->ival; break;
            case P_BORDER_COLLAPSE: o->border_collapse = d->ival; break;
            case P_BORDER_SPACING:  o->border_spacing = d->ival; break;
            case P_EMPTY_CELLS:     o->empty_cells = d->ival; break;
            case P_CAPTION_SIDE:    o->caption_side = d->ival; break;
            case P_TABLE_LAYOUT:    o->table_layout = d->ival; break;
            case P_FONT_VARIANT:    o->font_variant = d->ival; break;
            case P_HYPHENS:         o->hyphens = d->ival; break;
            case P_USER_SELECT:     o->user_select = d->ival; break;
            case P_CARET_COLOR:     o->caret_color = d->ival; break;
            case P_APPEARANCE:      o->appearance = d->ival; break;
            case P_POINTER_EVENTS:      o->pointer_events = d->ival; break;
            case P_BG_REPEAT:           o->bg_repeat = d->ival; break;
            case P_BG_SIZE:             o->bg_size = d->ival; break;
            case P_BG_CLIP:             o->bg_clip = d->ival; break;
            case P_TEXT_FILL:           o->text_fill_color = d->ival; break;
            case P_BG_ORIGIN:           o->bg_origin = d->ival; break;
            case P_BG_ATTACHMENT:       o->bg_attachment = d->ival; break;
            case P_ISOLATION:           o->isolation = d->ival; break;
            case P_CONTAIN:             o->contain = d->ival; break;
            case P_CONTAINER_TYPE:      o->container_type = d->ival; break;
            case P_CONTAINER_NAME0:     o->container_names[0] = (unsigned)d->ival; break;
            case P_CONTAINER_NAME1:     o->container_names[1] = (unsigned)d->ival; break;
            case P_CONTENT_VISIBILITY:  o->content_visibility = d->ival; break;
            case P_IMAGE_RENDERING:     o->image_rendering = d->ival; break;
            case P_COLOR_SCHEME:        o->color_scheme = d->ival; break;
            case P_ACCENT_COLOR:        o->accent_color = d->ival; break;
            case P_PRINT_COLOR_ADJUST:  o->print_color_adjust = d->ival; break;
            case P_FORCED_COLOR_ADJUST: o->forced_color_adjust = d->ival; break;
            case P_MIX_BLEND_MODE:      o->mix_blend_mode = d->ival; break;
            case P_TRANSFORM_TX:        o->transform_tx = d->ival; break;
            case P_TRANSFORM_TY:        o->transform_ty = d->ival; break;
            case P_TRANSFORM_SX:        o->transform_sx = d->ival; break;
            case P_TRANSFORM_SY:        o->transform_sy = d->ival; break;
            case P_TRANSFORM_ROTATE:    o->transform_rotate = d->ival; break;
            case P_TRANSFORM_SKX:       o->transform_skx = d->ival; break;
            case P_TRANSFORM_SKY:       o->transform_sky = d->ival; break;
            case P_TRANSFORM_OX:        o->transform_ox = d->ival; break;
            case P_TRANSFORM_OY:        o->transform_oy = d->ival; break;
            case P_INDIV_TX:            o->indiv_tx = d->ival; break;
            case P_INDIV_TY:            o->indiv_ty = d->ival; break;
            case P_INDIV_TX_PM:         o->indiv_tx_pm = d->ival; break;
            case P_INDIV_TY_PM:         o->indiv_ty_pm = d->ival; break;
            case P_INDIV_SX:            o->indiv_sx = d->ival; break;
            case P_INDIV_SY:            o->indiv_sy = d->ival; break;
            case P_INDIV_ROTATE:        o->indiv_rotate = d->ival; break;
            case P_OBJECT_FIT:          o->object_fit = d->ival; break;
            case P_OBJECT_POS:          o->object_pos = d->ival; break;
            case P_CNT_RESET:
            case P_CNT_SET:
            case P_CNT_INC: {
                int is_inc = (d->prop == P_CNT_INC);
                cnt_decl *dstc = is_inc ? o->cnt_inc : d->prop == P_CNT_SET ? o->cnt_set : o->cnt_reset;
                int *dn = is_inc ? &o->cnt_inc_n : d->prop == P_CNT_SET ? &o->cnt_set_n : &o->cnt_reset_n;
                int pn = 0;
                if (d->ival >= 0 && contenttab != NULL)
                    pn = cnt_parse_decls(contenttab[d->ival], is_inc ? 1 : 0, dstc);
                *dn = (pn > 0) ? pn : 0;
                break;
            }
            case P_QUOTES:
                if (d->ival >= 0 && contenttab != NULL) {
                    memcpy(o->quotes, contenttab[d->ival], sizeof o->quotes);
                    o->quotes[sizeof o->quotes - 1] = '\0';
                }
                break;
            case P_LIST_STYLE_POS:      o->list_style_pos = d->ival; break;
            case P_FONT_KERNING:        o->font_kerning = d->ival; break;
            case P_TEXT_RENDERING:      o->text_rendering = d->ival; break;
            case P_FONT_STRETCH:        o->font_stretch = d->ival; break;
            case P_RESIZE:              o->resize = d->ival; break;
            case P_SCROLL_BEHAVIOR:     o->scroll_behavior = d->ival; break;
            case P_TOUCH_ACTION:        o->touch_action = d->ival; break;
            case P_OVERSCROLL_BEHAVIOR: o->overscroll_behavior = d->ival; break;
            case P_BACKFACE_VISIBILITY: o->backface_visibility = d->ival; break;
            case P_TEXTDECO_THICKNESS:  o->text_decoration_thickness = d->ival; break;
            case P_TEXT_UL_OFFSET:      o->text_underline_offset = d->ival; break;
            case P_SCROLL_MT:           o->scroll_margin_top = d->ival; break;
            case P_SCROLL_MB:           o->scroll_margin_bottom = d->ival; break;
            case P_SCROLL_PT:           o->scroll_pad_top = d->ival; break;
            case P_SCROLL_PB:           o->scroll_pad_bottom = d->ival; break;
            case P_ASPECT_NUM:          o->aspect_num = d->ival; break;
            case P_ASPECT_DEN:          o->aspect_den = d->ival; break;
            case P_ANIM_DURATION: case P_ANIM_NAME: case P_ANIM_ITERS: case P_ANIM_DIR: case P_ANIM_FILL:
            case P_ANIM_TIMING: case P_ANIM_DELAY: case P_ANIM_PLAY: case P_TRANSITION_DURATION:
            case P_TRANSITION_PROPERTY: case P_TRANSITION_TIMING: case P_TRANSITION_DELAY:
                if (d->ival >= 0 && contenttab != NULL)
                    (void)cmo_set(&o->motion, css_motion_list(d->prop), contenttab[d->ival]);
                break;
            case P_FILTER_BLUR:         o->filter_blur = d->ival; break;
            case P_FILTER_GRAYSCALE:    o->filter_grayscale = d->ival; break;
            case P_FILTER_BRIGHTNESS:   o->filter_brightness = d->ival; break;
            case P_FILTER_CONTRAST:     o->filter_contrast = d->ival; break;
            case P_FILTER_SEPIA:        o->filter_sepia = d->ival; break;
            case P_FILTER_INVERT:       o->filter_invert = d->ival; break;
            case P_FILTER_SATURATE:     o->filter_saturate = d->ival; break;
            case P_FILTER_HUE_ROTATE:   o->filter_hue_rotate = d->ival; break;
            case P_FILTER_DROP_DX:      o->filter_drop_dx = d->ival; break;
            case P_FILTER_DROP_DY:      o->filter_drop_dy = d->ival; break;
            case P_FILTER_DROP_BLUR:    o->filter_drop_blur = d->ival; break;
            case P_FILTER_DROP_COLOR:   o->filter_drop_color = d->ival; break;
            case P_BACKDROP_BLUR:       o->backdrop_blur = d->ival; break;
            case P_BG_POS_X:            o->bg_pos_x = d->ival; break;
            case P_BG_POS_Y:            o->bg_pos_y = d->ival; break;
            case P_CLIP_TOP:            o->clip_top = d->ival; break;
            case P_CLIP_RIGHT:          o->clip_right = d->ival; break;
            case P_CLIP_BOTTOM:         o->clip_bottom = d->ival; break;
            case P_CLIP_LEFT:           o->clip_left = d->ival; break;
            case P_CLIP_TOP_PM:         o->clip_top_pm = d->ival; break;
            case P_CLIP_RIGHT_PM:       o->clip_right_pm = d->ival; break;
            case P_CLIP_BOTTOM_PM:      o->clip_bottom_pm = d->ival; break;
            case P_CLIP_LEFT_PM:        o->clip_left_pm = d->ival; break;
            case P_CONTENT:
                if (d->ival < 0) {
                    /* Explicit `content: none|normal`: clears the channel the
                     * winning pseudo-kind (or the bare element) owns, so a
                     * higher-priority none beats a lower-priority string. */
                    if (pseudo_kind == PSEUDO_BEFORE) {
                        o->content_before_str[0] = '\0';
                        o->content_str[0] = '\0';
                        o->content_before_on = 0;
                    } else if (pseudo_kind == PSEUDO_AFTER) {
                        o->content_after_str[0] = '\0';
                        o->content_after_on = 0;
                    } else {
                        o->content_str[0] = '\0';
                        o->content_on = 0;
                    }
                } else if (contenttab != NULL) {
                    const char *src = contenttab[d->ival];
                    char resolved[CSS_URL_MAX];
                    /* attr() marker resolves per element; anything else copies. */
                    if (src[0] == '\x01' && strncmp(src, CSS_ATTR_MARK,
                                                   sizeof CSS_ATTR_MARK - 1) == 0) {
                        const char *nm = src + sizeof CSS_ATTR_MARK - 1;
                        const char *sep = strchr(nm, CSS_ATTR_SEP);
                        char aname[64];
                        size_t alen = (sep != NULL) ? (size_t)(sep - nm) : strlen(nm);
                        if (alen >= sizeof aname) alen = sizeof aname - 1;
                        memcpy(aname, nm, alen);
                        aname[alen] = '\0';
                        const char *av = content_attr_of(el, aname);
                        if (av != NULL) {
                            size_t vl = strlen(av);
                            if (vl >= sizeof resolved) vl = sizeof resolved - 1;
                            memcpy(resolved, av, vl);
                            resolved[vl] = '\0';
                        } else if (sep != NULL) {
                            size_t fl = strlen(sep + 1);
                            if (fl >= sizeof resolved) fl = sizeof resolved - 1;
                            memcpy(resolved, sep + 1, fl);
                            resolved[fl] = '\0';
                        } else {
                            resolved[0] = '\0';
                        }
                        src = resolved;
                    }
                    if (pseudo_kind == PSEUDO_BEFORE) o->content_before_on = 1;
                    else if (pseudo_kind == PSEUDO_AFTER) o->content_after_on = 1;
                    else o->content_on = 1;
                    if (pseudo_kind == PSEUDO_BEFORE) {
                        memcpy(o->content_before_str, src, CSS_URL_MAX);
                        o->content_before_str[CSS_URL_MAX - 1] = '\0';
                        memcpy(o->content_str, src, CSS_URL_MAX);
                        o->content_str[CSS_URL_MAX - 1] = '\0';
                    } else if (pseudo_kind == PSEUDO_AFTER) {
                        memcpy(o->content_after_str, src, CSS_URL_MAX);
                        o->content_after_str[CSS_URL_MAX - 1] = '\0';
                    } else {
                        memcpy(o->content_str, src, CSS_URL_MAX);
                        o->content_str[CSS_URL_MAX - 1] = '\0';
                    }
                }
                break;
            case P_LINE_CLAMP:   o->line_clamp = d->ival; break;
            /* Named grid placement (2026-08-14). The template rides the same string
             * pool as P_CONTENT; ival < 0 is the explicit `none` reset. */
            case P_GRID_AREAS:
                if (d->ival < 0 || contenttab == NULL) {
                    o->grid_areas[0] = '\0';
                } else {
                    size_t gl = strlen(contenttab[d->ival]);
                    if (gl >= CSS_GRID_AREAS_MAX) gl = CSS_GRID_AREAS_MAX - 1;
                    memcpy(o->grid_areas, contenttab[d->ival], gl);
                    o->grid_areas[gl] = '\0';
                }
                break;
            case P_GRID_COL_NAMES: case P_GRID_ROW_NAMES:
                fx_line_names_parse(d->ival >= 0 && contenttab != NULL ? contenttab[d->ival] : NULL,
                                    d->prop == P_GRID_COL_NAMES ? &o->grid_col_names : &o->grid_row_names);
                break;
            case P_GRID_AREA_NAME: o->grid_area_name = (unsigned)d->ival; break;
            case P_COLUMN_COUNT: o->column_count = d->ival; break;
            case P_COLUMN_WIDTH: o->column_width = d->ival; break;
            case P_COLUMN_FILL:  o->column_fill = d->ival; break;
            case P_COLUMN_SPAN:  o->column_span = d->ival; break;
            case P_COLRULE_W:    o->column_rule_width = d->ival; break;
            case P_COLRULE_S:    o->column_rule_style = d->ival; break;
            case P_COLRULE_C:    o->column_rule_color = d->ival; break;
            case P_BG_SIZE_W:    o->bg_size_w = d->ival; break;
            case P_BG_SIZE_H:    o->bg_size_h = d->ival; break;
            case P_VALIGN_SHIFT: o->valign_shift = d->ival; break;
            default:
                /* The percentage half of every <length-percentage> property:
                 * one contiguous slot block mirroring css_pct_slot, so a new
                 * percentage-capable property needs no case of its own here. */
                if (d->prop >= P_PCT_FIRST && d->prop <= P_PCT_LAST)
                    o->pct[d->prop - P_PCT_FIRST] = d->ival;
                if (d->prop >= P_BSHADOW_X_FIRST && d->prop <= P_BSHADOW_X_LAST) {
                    int k = d->prop - P_BSHADOW_X_FIRST;
                    o->box_shadow_x[k / 6][k % 6] = d->ival;
                }
                break;
        }
    }
}

/*
 * This element's computed font-size in px: the cascade result applied to the
 * inherited value (CSS Fonts 4.4, CSS 2.1 15.7).
 *
 * font_scale is a share (CSS_FONT_ONE) and font_abs says what of -- an ABSOLUTE size
 * (px/pt/rem/keyword) is a percentage of the CSS initial size, a RELATIVE one
 * (em/%/smaller/larger) a percentage of the INHERITED size. font_scale == 0
 * means the element declared no font-size at all, so it inherits unchanged.
 */
double css_computed_font_size(const css_style *o, double inherited_px) {
    if (o == NULL) return (inherited_px > 0.0) ? inherited_px : CL_INITIAL_FONT_SIZE;
    if (!(inherited_px > 0.0)) inherited_px = CL_INITIAL_FONT_SIZE;
    if (o->font_scale == 0) return inherited_px;
    double base = o->font_abs ? CL_INITIAL_FONT_SIZE : inherited_px;
    double fs = base * (double)o->font_scale / CSS_FONT_ONE;
    if (!isfinite(fs) || fs <= 0.0) return inherited_px;
    if (fs > (double)CSS_FONT_SIZE_MAX) fs = (double)CSS_FONT_SIZE_MAX;
    return fs;
}

double css_ua_heading_em(int level) {
    static const double em[7] = { 1.0, 2.0, 1.5, 1.17, 1.0, 0.83, 0.67 };
    return (level >= 1 && level <= 6) ? em[level] : 1.0;
}

double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag) {
    double fs = css_computed_font_size(o, inherited_px);
    if (o != NULL && o->font_scale != 0) return fs;   /* the author's size replaces the UA's */
    if (tag == NULL || tag[0] != 'h' || tag[1] < '1' || tag[1] > '6' || tag[2] != '\0') return fs;
    fs *= css_ua_heading_em(tag[1] - '0');
    return (isfinite(fs) && fs > 0.0 && fs <= (double)CSS_FONT_SIZE_MAX) ? fs : css_computed_font_size(o, inherited_px);
}

double computed_font_size(const css_style *o, const css_element *el) {
    return css_computed_font_size_for_tag(o, (el != NULL) ? el->font_size : 0.0,
                                          (el != NULL) ? el->tag : NULL);
}
