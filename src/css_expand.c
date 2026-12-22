/*
 * css_expand — value expanders, part 1: borders, outlines, colours with alpha,
 * filters, easing, animation/transition shorthands and generated content.
 */

#include "css_internal.h"


/* Border/outline width token: thin/medium/thick keywords or a non-negative length.
 * Returns 1 with *out (px >= 0), 0 if unsupported. */
static int interp_border_width(const char *v, int *out) {
    if (csel_ci_eq(v, "thin"))   { *out = 1; return 1; }
    if (csel_ci_eq(v, "medium")) { *out = 3; return 1; }
    if (csel_ci_eq(v, "thick"))  { *out = 5; return 1; }
    int px;
    if (!interp_len(v, 0, &px) || px < 0) return 0;
    *out = px;
    return 1;
}

int interp_bwidth1(const char *v) {
    int o;
    return interp_border_width(v, &o) ? o : -1;
}

/* border-radius: the first value only (corner-by-corner / elliptical out of scope).
 * px >= 0, or -1 (unsupported: %/units dropped -> stays unset). */
/* Parses a CSS time: "2s" → 2000, "500ms" → 500, "0s" → 0.
 * Returns -1 on invalid/missing unit. */
int interp_time_ms(const char *v) {
    double d; const char *e;
    if (!parse_num(v, &d, &e)) return -1;
    if (d < 0.0) return -1;
    while (*e == ' ' || *e == '\t') ++e;
    if (strcmp(e, "s") == 0 || strcmp(e, "S") == 0)
        return (int)(d * 1000.0 + 0.5);
    if (strcmp(e, "ms") == 0 || strcmp(e, "MS") == 0 || strcmp(e, "mS") == 0 || strcmp(e, "Ms") == 0)
        return (int)(d + 0.5);
    return -1;
}

/* The `border-radius` shorthand: one to four <length-percentage> corner values
 * in CSS corner order (all / "tl-br tr-bl" / "tl tr-bl br" / "tl tr br bl"),
 * optionally followed by `/` and the vertical radii.
 *
 * The vertical half is PARSED AND DROPPED on purpose: this engine draws a
 * circular corner, so it keeps the horizontal radius rather than failing the
 * whole declaration closed -- losing `border-radius: 50% / 20%` entirely would
 * turn a rounded card into a square one, which is further from the author's
 * intent than a circular approximation of it. */
int expand_border_radius(const char *val, css_decl *dst, int cap) {
    /* Everything after '/' is the vertical radius set: cut it off. */
    char horiz[CSS_VAL_TOK_MAX];
    size_t hn = 0;
    for (const char *q = val; *q != '\0' && *q != '/' && hn + 1 < sizeof horiz; ++q)
        horiz[hn++] = *q;
    horiz[hn] = '\0';
    return expand_box4(horiz, P_BORDER_RADIUS, 0, 0, dst, cap);
}

/* One corner longhand (border-top-left-radius and friends). Same elliptical
 * simplification as the shorthand: `8px 4px` keeps the horizontal 8px. */
int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val) {
    char tok[CSS_VAL_TOK_MAX];
    const char *p = val;
    if (!next_ws_token(&p, tok, sizeof tok)) return 0;
    return emit_len(dst, cap, slot, tok, 0, 0);
}

/* token classifiers for the per-category border-{width,style,color} quad expanders. */
int interp_bw_tok(const char *t, int *o) { return interp_border_width(t, o); }
int interp_bs_tok(const char *t, int *o) { int r = interp_border_style(t); if (r < 0) return 0; *o = r; return 1; }
/* A border color keeps its alpha as transparency in bits 24..30 (cv_parse_color_t7), the
 * encoding box-shadow already uses; the painter reads it (spec/css.md, 2026-11-23). */
int interp_border_color(const char *v) { return cv_parse_color_t7(v); }
int interp_bc_tok(const char *t, int *o) { int r = interp_border_color(t); if (!color_ok(r)) return 0; *o = r; return 1; }

/* Expands a 1-4 value box property (CSS order all / `v h` / `t h b` / `t r b l`) over
 * a token classifier f into the four contiguous slots from slot_top. Any unsupported
 * token drops the WHOLE shorthand (fail closed). Returns the number written (<= cap). */
int expand_quad(const char *val, int slot_top, tok_interp f, css_decl *dst, int cap) {
    int vals[4], nv = 0;
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    while (nv < 4 && next_ws_token(&p, tok, sizeof tok)) {
        int o;
        if (!f(tok, &o)) return 0;
        vals[nv++] = o;
    }
    if (nv == 0) return 0;
    int top, right, bottom, left;
    switch (nv) {
        case 1: top = right = bottom = left = vals[0]; break;
        case 2: top = bottom = vals[0]; right = left = vals[1]; break;
        case 3: top = vals[0]; right = left = vals[1]; bottom = vals[2]; break;
        default: top = vals[0]; right = vals[1]; bottom = vals[2]; left = vals[3]; break;
    }
    int sides[4] = { top, right, bottom, left };
    int n = 0;
    for (int s = 0; s < 4 && n < cap; ++s) { dst[n].prop = slot_top + s; dst[n].ival = sides[s]; ++n; }
    return n;
}

/* Classifies a `border`/`outline` shorthand value into an optional width, style and
 * color (each at most once, any order). An unrecognised token drops the whole edge
 * (fail closed). url() is dropped (never fetch). Returns 1 if any part was set. */
static int classify_box_edge(const char *val, int *w, int *hw, int *s, int *hs,
                             int *c, int *hc) {
    *hw = *hs = *hc = 0;
    if (csel_substr(val, "url(", 1)) return 0;
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    while (next_ws_token(&p, tok, sizeof tok)) {
        int tmp;
        if (!*hw && interp_border_width(tok, &tmp)) { *w = tmp; *hw = 1; }
        else if (!*hs && (tmp = interp_border_style(tok)) >= 0) { *s = tmp; *hs = 1; }
        else if (!*hc && color_ok(tmp = interp_border_color(tok))) { *c = tmp; *hc = 1; }
        else return 0;   /* unrecognised token: drop the whole shorthand */
    }
    return (*hw || *hs || *hc);
}

/* border / border-<side> shorthand: sets the present width/style/color for each side
 * named in mask (bit s: 0 top, 1 right, 2 bottom, 3 left). Only the parts given are
 * emitted (omitted longhands stay unset — no initial-value reset). */
int expand_border_shorthand(const char *val, int mask, css_decl *dst, int cap) {
    int w = 0, s = 0, c = 0, hw, hs, hc;
    if (csel_ci_eq(val, "initial") || csel_ci_eq(val, "unset")) val = "0 none";
    if (!classify_box_edge(val, &w, &hw, &s, &hs, &c, &hc)) return 0;
    int n = 0;
    for (int side = 0; side < 4; ++side) {
        if (!(mask & (1 << side))) continue;
        if (hw && n < cap) { dst[n].prop = P_BW_TOP + side; dst[n].ival = w; ++n; }
        if (hs && n < cap) { dst[n].prop = P_BS_TOP + side; dst[n].ival = s; ++n; }
        if (hc && n < cap) { dst[n].prop = P_BC_TOP + side; dst[n].ival = c; ++n; }
    }
    return n;
}

/* `outline-style: auto` (CSS UI 4 section 3.3) is the UA focus ring. This engine
 * draws it as the solid ring it looks like; the keyword exists only on outlines,
 * never on borders, so it is mapped here and not in interp_border_style. */
int interp_outline_style(const char *v) {
    if (csel_ci_eq(v, "auto")) return interp_border_style("solid");
    return interp_border_style(v);
}

int expand_outline(const char *val, css_decl *dst, int cap) {
    int w = 0, s = 0, c = 0, hw = 0, hs = 0, hc = 0;
    if (csel_substr(val, "url(", 1)) return 0;
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    while (next_ws_token(&p, tok, sizeof tok)) {
        int tmp;
        if (!hw && interp_border_width(tok, &tmp)) { w = tmp; hw = 1; }
        else if (!hs && (tmp = interp_outline_style(tok)) >= 0) { s = tmp; hs = 1; }
        else if (!hc && color_ok(tmp = interp_color(tok))) { c = tmp; hc = 1; }
        else return 0;   /* unrecognised token: drop the whole shorthand */
    }
    if (!hw && !hs && !hc) return 0;
    int n = 0;
    if (hw && n < cap) { dst[n].prop = P_OUTLINE_W; dst[n].ival = w; ++n; }
    if (hs && n < cap) { dst[n].prop = P_OUTLINE_S; dst[n].ival = s; ++n; }
    if (hc && n < cap) { dst[n].prop = P_OUTLINE_C; dst[n].ival = c; ++n; }
    return n;
}

/* --- Multi-column (CSS Multi-column Layout 1) ------------------------------ */

/* `column-count`: a positive <integer>, or `auto`. Anything else fails closed.
 * The count is clamped to FX_MAX_COLUMNS' worth of sanity here rather than in
 * layout, for the same reason CSS_LEN_MAX lives on the emitter: it is an
 * anti-DoS policy of the box model, not a property of the value. */
int interp_column_count(const char *v) {
    if (csel_ci_eq(v, "auto")) return 0;
    double num; const char *end;
    if (!cl_number(v, &num, &end)) return -1;
    while (*end == ' ' || *end == '\t') ++end;
    if (*end != '\0') return -1;
    if (num < 1.0) return -1;
    if (num > (double)CSS_COLUMN_COUNT_MAX) num = (double)CSS_COLUMN_COUNT_MAX;
    return (int)(num + 0.5);
}

/* `column-width`: a non-negative <length>, or `auto` (0). */
int interp_column_width(const char *v) {
    if (csel_ci_eq(v, "auto")) return 0;
    int px;
    if (!interp_len(v, 0, &px) || px < 0) return -1;
    return px;
}

/* `columns` shorthand: <'column-width'> || <'column-count'> in either order,
 * one or two tokens. A bare number is the count, a length is the width, `auto`
 * fills whichever slot is still free -- which is exactly the grammar, and the
 * reason a positional reading would mis-parse the very common `columns: 2`. */
int expand_columns(const char *val, css_decl *dst, int cap) {
    if (cap < 2) return 0;
    int count = 0, width = 0, have_count = 0, have_width = 0, nauto = 0;
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    int ntok = 0;
    while (ntok < 3 && next_ws_token(&p, tok, sizeof tok)) {
        ++ntok;
        if (csel_ci_eq(tok, "auto")) { ++nauto; continue; }
        double num; const char *end;
        if (cl_number(tok, &num, &end) && *end == '\0') {
            if (have_count) return 0;
            int c = interp_column_count(tok);
            if (c <= 0) return 0;
            count = c; have_count = 1;
            continue;
        }
        int wpx = interp_column_width(tok);
        if (wpx <= 0 || have_width) return 0;
        width = wpx; have_width = 1;
    }
    if (ntok == 0 || ntok > 2) return 0;
    if (!have_count && !have_width && nauto == 0) return 0;
    dst[0].prop = P_COLUMN_COUNT; dst[0].ival = count;
    dst[1].prop = P_COLUMN_WIDTH; dst[1].ival = width;
    return 2;
}

/* `flex-flow` shorthand: the direction and the wrap keyword in either order,
 * one or two tokens. Fails closed on an unknown token rather than applying half
 * the declaration. */
int expand_flex_flow(const char *val, css_decl *dst, int cap) {
    int dir = -1, wrap = -1;
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    int ntok = 0;
    while (ntok < 3 && next_ws_token(&p, tok, sizeof tok)) {
        ++ntok;
        int d = interp_flex_direction(tok);
        if (d > 0) { if (dir >= 0) return 0; dir = d; continue; }
        int wv = interp_flex_wrap(tok);
        if (wv > 0) { if (wrap >= 0) return 0; wrap = wv; continue; }
        return 0;
    }
    if (ntok == 0 || ntok > 2) return 0;
    int n = 0;
    if (dir  >= 0 && n < cap) { dst[n].prop = P_FLEX_DIR;  dst[n].ival = dir;  ++n; }
    if (wrap >= 0 && n < cap) { dst[n].prop = P_FLEX_WRAP; dst[n].ival = wrap; ++n; }
    return n;
}

/* `column-rule` shorthand: same <line-width> || <line-style> || <color> grammar
 * as `border`/`outline`, so it reuses classify_box_edge rather than repeating it. */
int expand_column_rule(const char *val, css_decl *dst, int cap) {
    int w = 0, st = 0, c = 0, hw, hs, hc;
    if (!classify_box_edge(val, &w, &hw, &st, &hs, &c, &hc)) return 0;
    int n = 0;
    if (hw && n < cap) { dst[n].prop = P_COLRULE_W; dst[n].ival = w; ++n; }
    if (hs && n < cap) { dst[n].prop = P_COLRULE_S; dst[n].ival = st; ++n; }
    if (hc && n < cap) { dst[n].prop = P_COLRULE_C; dst[n].ival = c; ++n; }
    return n;
}

/* Parse a percentage (or 0..1 float) from inside a filter function's parens.
 * Returns 0..100 (clamped), -1 on error. */
static int interp_filter_pct(const char *s) {
    double d; const char *e;
    if (!parse_num(s, &d, &e)) return -1;
    int pct;
    if (*e == '%') pct = (int)(d + 0.5);
    else pct = (int)(d * 100.0 + 0.5);
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    return pct;
}

/* Parse a degrees value (e.g. "45deg") from inside a filter function's parens.
 * Returns degrees 0..360 (modulo), or -1 on error. Returns the integer degree
 * nearest the parsed value. */
static int interp_filter_deg(const char *s) {
    double d; const char *e;
    if (!parse_num(s, &d, &e)) return -1;
    if (*e == 'g' && *(e+1) == 'r' && *(e+2) == 'a' && *(e+3) == 'd') d = d * 360.0 / 400.0;
    else if (*e == 'r' && *(e+1) == 'a' && *(e+2) == 'd') d = d * 57.29577951308232; /* 180/pi */
    else if (*e == 't' && *(e+1) == 'u' && *(e+2) == 'r' && *(e+3) == 'n') d = d * 360.0;
    /* otherwise assume deg */
    int deg = (int)(d + 0.5);
    deg = deg % 360;
    if (deg < 0) deg += 360;
    return deg;
}

/* Helper: extract content inside filter(...) parens. Modifies tok by replacing
 * the closing ')' with '\0'. Returns pointer past the opening '(', or NULL. */
static const char *filter_paren_body(char *tok, const char *fn, size_t fnlen) {
    if (strncmp(tok, fn, fnlen) != 0) return NULL;
    char *ep = strchr(tok, '(');
    if (ep == NULL) return NULL;
    char *cp = strrchr(tok, ')');
    if (cp == NULL || cp <= ep) return NULL;
    *cp = '\0';
    return ep + 1;
}

/* Copies val up to its first top-level comma (parens depth and quotes
 * respected, so cubic-bezier(0, 1) stays whole) into buf, trimmed of
 * surrounding blanks. v1 represents a single animation/transition, so every
 * timing list takes its first item (CSS Animations/Transitions 1: with one
 * transition/animation running, extra items have nothing to apply to). */
void first_comma_item(const char *val, char *buf, size_t cap) {
    size_t n = strlen(val);
    int depth = 0;
    char quote = 0;
    size_t end = n;
    for (size_t i = 0; i < n; ++i) {
        char c = val[i];
        if (quote != 0) {
            if (c == '\\' && i + 1 < n) ++i;
            else if (c == quote) quote = 0;
        } else if (c == '\\' && i + 1 < n) {
            ++i;
        } else if (c == '"' || c == '\'') {
            quote = c;
        } else if (c == '(') {
            ++depth;
        } else if (c == ')') {
            if (depth > 0) --depth;
        } else if (c == ',' && depth == 0) {
            end = i;
            break;
        }
    }
    while (end > 0 && (val[end - 1] == ' ' || val[end - 1] == '\t')) --end;
    size_t st = 0;
    while (st < end && (val[st] == ' ' || val[st] == '\t')) ++st;
    size_t len = (end > st) ? end - st : 0;
    if (cap > 0) {
        if (len + 1 > cap) len = cap - 1;
        memcpy(buf, val + st, len);
        buf[len] = '\0';
    }
}

/* Named easing shared by the animation/transition timing parsers (CSS Easing 1:
 * the five keywords; cubic-bezier()/steps() need parametric slots this engine
 * does not model, so they stay unrepresentable). Returns the ip_easing code. */
/* The slot holds one easing KIND, not its parameters, so a parametric curve is
 * stored as the named curve closest to it: cubic-bezier() by L1 distance over its
 * four control coordinates against the five keyword curves (CSS Easing 1 2.2), and
 * steps(n) as step-start/step-end for one step or as its continuous limit (linear)
 * for several. A curve that does not parse still fails closed. */
static int easing_nearest_bezier(const char *tok) {
    static const double KW[5][4] = {
        { 0.0, 0.0, 1.0, 1.0 }, { 0.25, 0.1, 0.25, 1.0 }, { 0.42, 0.0, 1.0, 1.0 },
        { 0.0, 0.0, 0.58, 1.0 }, { 0.42, 0.0, 0.58, 1.0 } };
    const char *p = tok + 13;            /* past "cubic-bezier(" */
    double c[4];
    for (int k = 0; k < 4; ++k) {
        while (*p == ' ' || *p == '\t') ++p;
        char *e;
        c[k] = strtod(p, &e);
        if (e == p || c[k] != c[k]) return -1;
        p = e;
        while (*p == ' ' || *p == '\t') ++p;
        if (*p != (k < 3 ? ',' : ')')) return -1;
        ++p;
    }
    if (*p != '\0' || c[0] < 0.0 || c[0] > 1.0 || c[2] < 0.0 || c[2] > 1.0) return -1;
    int best = 0;
    double bd = 1e9;
    for (int i = 0; i < 5; ++i) {
        double d = 0.0;
        for (int k = 0; k < 4; ++k) d += (c[k] > KW[i][k]) ? c[k] - KW[i][k] : KW[i][k] - c[k];
        if (d < bd) { bd = d; best = i; }
    }
    return best;
}

static int easing_steps(const char *tok) {
    const char *p = tok + 6;             /* past "steps(" */
    char *e;
    long n = strtol(p, &e, 10);
    if (e == p || n < 1) return -1;
    p = e;
    while (*p == ' ' || *p == '\t') ++p;
    int start = 0;
    if (*p == ',') {
        ++p;
        while (*p == ' ' || *p == '\t') ++p;
        if (csel_ci_starts(p, "jump-start") || csel_ci_starts(p, "start")) start = 1;
        else if (!(csel_ci_starts(p, "jump-end") || csel_ci_starts(p, "end") ||
                   csel_ci_starts(p, "jump-none") || csel_ci_starts(p, "jump-both")))
            return -1;
        while (*p != '\0' && *p != ')') ++p;
    }
    if (*p != ')' || p[1] != '\0') return -1;
    if (n > 1) return IP_EASE_LINEAR;
    return start ? IP_EASE_STEP_START : IP_EASE_STEP_END;
}

int anim_easing_iv(const char *tok) {
    if (csel_ci_eq(tok, "linear")) return 0;
    if (csel_ci_eq(tok, "ease")) return 1;
    if (csel_ci_eq(tok, "ease-in")) return 2;
    if (csel_ci_eq(tok, "ease-out")) return 3;
    if (csel_ci_eq(tok, "ease-in-out")) return 4;
    if (csel_ci_eq(tok, "step-start")) return IP_EASE_STEP_START;
    if (csel_ci_eq(tok, "step-end")) return IP_EASE_STEP_END;
    if (csel_ci_starts(tok, "cubic-bezier(")) return easing_nearest_bezier(tok);
    if (csel_ci_starts(tok, "steps(")) return easing_steps(tok);
    if (csel_ci_starts(tok, "linear(")) return IP_EASE_LINEAR;
    return -1;
}

/* True when tok is a CSS <custom-ident> (the shape an animation-name takes):
 * starts with a letter, underscore, hyphen or non-ASCII byte; the rest adds
 * digits. Anything with parens or quotes is a function or string, never a name. */
static int is_anim_ident(const char *tok) {
    unsigned char c0 = (unsigned char)tok[0];
    if (!((c0 >= 'a' && c0 <= 'z') || (c0 >= 'A' && c0 <= 'Z') ||
          c0 == '_' || c0 == '-' || c0 >= 0x80)) return 0;
    for (const char *p = tok + 1; *p != '\0'; ++p) {
        unsigned char c = (unsigned char)*p;
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_' || c == '-' || c >= 0x80)) return 0;
    }
    return 1;
}

/* animation shorthand (CSS Animations 1 6.2): every longhand in any order in the
 * first top-level comma item. Unrepresentable tokens (cubic-bezier()/steps()
 * timing, a second name) are ignored laxly rather than failing the whole
 * declaration (precedent: expand_filter); each slot keeps its first value. */
int expand_animation(const char *val, css_decl *dst, int cap) {
    if (csel_ci_eq(val, "none")) {
        if (cap < 1) return 0;
        dst[0].prop = P_ANIM_NAME; dst[0].ival = 0; return 1;
    }
    char first[CSS_URL_MAX];
    first_comma_item(val, first, sizeof first);
    /* Blank-split keeping (...) groups whole. Over-long tokens truncate and
     * then match nothing (fail closed per token, never the declaration). */
    char toks[8][CSS_VAL_TOK_MAX];
    int nt = 0;
    {
        const char *p = first;
        while (*p != '\0' && nt < 8) {
            while (*p == ' ' || *p == '\t') ++p;
            if (*p == '\0') break;
            size_t k = 0;
            int depth = 0;
            char quote = 0;
            while (*p != '\0') {
                char c = *p;
                if (quote != 0) {
                    if (k + 1 < CSS_VAL_TOK_MAX) toks[nt][k++] = c;
                    ++p;
                    if (c == '\\' && *p != '\0') {
                        if (k + 1 < CSS_VAL_TOK_MAX) toks[nt][k++] = *p;
                        ++p;
                    } else if (c == quote) {
                        quote = 0;
                    }
                } else if (c == '"' || c == '\'') {
                    quote = c;
                    if (k + 1 < CSS_VAL_TOK_MAX) toks[nt][k++] = c;
                    ++p;
                } else if (c == '(') {
                    ++depth;
                    if (k + 1 < CSS_VAL_TOK_MAX) toks[nt][k++] = c;
                    ++p;
                } else if (c == ')') {
                    if (depth > 0) --depth;
                    if (k + 1 < CSS_VAL_TOK_MAX) toks[nt][k++] = c;
                    ++p;
                } else if ((c == ' ' || c == '\t') && depth == 0) {
                    break;
                } else {
                    if (k + 1 < CSS_VAL_TOK_MAX) toks[nt][k++] = c;
                    ++p;
                }
            }
            toks[nt][k] = '\0';
            if (k > 0) ++nt;
        }
    }
    int nout = 0;
    int have_dur = 0, have_delay = 0, have_timing = 0, have_iters = 0;
    int have_dir = 0, have_fill = 0, have_name = 0;
    for (int i = 0; i < nt; ++i) {
        const char *t = toks[i];
        if (!have_dur || !have_delay) {
            int ms = interp_time_ms(t);
            if (ms >= 0) {
                if (!have_dur) {
                    if (nout < cap) { dst[nout].prop = P_ANIM_DURATION; dst[nout].ival = ms; ++nout; }
                    have_dur = 1;
                } else if (!have_delay) {
                    if (nout < cap) { dst[nout].prop = P_ANIM_DELAY; dst[nout].ival = ms; ++nout; }
                    have_delay = 1;
                }
                continue;
            }
        }
        if (!have_timing) {
            int iv = anim_easing_iv(t);
            if (iv >= 0) {
                if (nout < cap) { dst[nout].prop = P_ANIM_TIMING; dst[nout].ival = iv; ++nout; }
                have_timing = 1;
                continue;
            }
        }
        if (!have_iters && csel_ci_eq(t, "infinite")) {
            if (nout < cap) { dst[nout].prop = P_ANIM_ITERS; dst[nout].ival = -1; ++nout; }
            have_iters = 1;
            continue;
        }
        if (!have_iters) {
            double d;
            const char *e;
            if (parse_num(t, &d, &e) && *e == '\0' && d >= 0.0) {
                if (nout < cap) { dst[nout].prop = P_ANIM_ITERS; dst[nout].ival = anim_iters(d); ++nout; }
                have_iters = 1;
                continue;
            }
        }
        if (!have_dir && (csel_ci_eq(t, "normal") || csel_ci_eq(t, "reverse") ||
                          csel_ci_eq(t, "alternate") || csel_ci_eq(t, "alternate-reverse"))) {
            int iv = csel_ci_eq(t, "reverse") ? 1 : csel_ci_eq(t, "alternate") ? 2
                     : csel_ci_eq(t, "alternate-reverse") ? 3 : 0;
            if (nout < cap) { dst[nout].prop = P_ANIM_DIR; dst[nout].ival = iv; ++nout; }
            have_dir = 1;
            continue;
        }
        if (!have_fill && (csel_ci_eq(t, "none") || csel_ci_eq(t, "forwards") ||
                           csel_ci_eq(t, "backwards") || csel_ci_eq(t, "both"))) {
            int iv = csel_ci_eq(t, "forwards") ? 1 : csel_ci_eq(t, "backwards") ? 2
                     : csel_ci_eq(t, "both") ? 3 : 0;
            if (nout < cap) { dst[nout].prop = P_ANIM_FILL; dst[nout].ival = iv; ++nout; }
            have_fill = 1;
            continue;
        }
        if (!have_name && is_anim_ident(t)) {
            size_t tl = strlen(t);
            int enc = (int)(t[0]) | ((int)(tl > 63 ? 63 : tl) << 8);
            if (nout < cap) { dst[nout].prop = P_ANIM_NAME; dst[nout].ival = enc; ++nout; }
            have_name = 1;
            continue;
        }
        /* Anything else (cubic-bezier()/steps() timing, a second name): ignored. */
    }
    return nout;
}

/* transition shorthand: "<property> <duration> <timing> <delay>". v1 handles
 * a single value set (non-comma). Returns the number of decls emitted. */
int expand_transition(const char *val, css_decl *dst, int cap) {
    if (cap < 4) return 0;
    if (csel_ci_eq(val, "none")) {
        dst[0].prop = P_TRANSITION_PROPERTY; dst[0].ival = 0; return 1;
    }
    char first[CSS_URL_MAX];
    first_comma_item(val, first, sizeof first);
    char tok[CSS_VAL_TOK_MAX];
    char toks[4][CSS_VAL_TOK_MAX];
    int nt = 0;
    const char *p = first;
    while (nt < 4 && next_ws_token(&p, tok, sizeof tok)) {
        size_t tl = strlen(tok);
        if (tl >= CSS_VAL_TOK_MAX) break;
        memcpy(toks[nt], tok, tl + 1);
        ++nt;
    }
    int nout = 0;
    int has_prop = 0, has_dur = 0, has_timing = 0, has_delay = 0;
    for (int i = 0; i < nt && nout + 1 <= cap; ++i) {
        if (!has_dur) {
            int ms = interp_time_ms(toks[i]);
            if (ms >= 0) {
                if (!has_delay && has_dur) {
                    dst[nout].prop = P_TRANSITION_DELAY; dst[nout].ival = ms;
                    has_delay = 1;
                } else {
                    dst[nout].prop = P_TRANSITION_DURATION; dst[nout].ival = ms;
                    has_dur = 1;
                }
                ++nout;
                continue;
            }
        }
        if (!has_timing && anim_easing_iv(toks[i]) >= 0) {
            dst[nout].prop = P_TRANSITION_TIMING; dst[nout].ival = anim_easing_iv(toks[i]);
            has_timing = 1; ++nout;
            continue;
        }
        if (!has_prop) {
            int v = interp_transition_property(toks[i]);
            if (v >= 0) {
                dst[nout].prop = P_TRANSITION_PROPERTY; dst[nout].ival = v;
                has_prop = 1; ++nout;
                continue;
            }
        }
    }
    return nout;
}

/* filter (Phase R3): space-separated function list. Supported: blur(Npx),
 * grayscale(N%), brightness(N), contrast(N), sepia(N), invert(N), saturate(N),
 * hue-rotate(Ndeg). Unknown functions and chained filters beyond the first few
 * are ignored (fail closed). url() never accepted. */
int expand_filter(const char *val, css_decl *dst, int cap) {
    /* ONE filter value owns ALL its slots (Filter Effects 1 section 5): a function
     * the list does not name is back at its initial value, so `filter:none` RESETS
     * a lower rule's grayscale instead of leaving it on, and two rules' lists never
     * mix. A CSS-wide keyword claims every slot without writing. */
    enum { F_BLUR, F_GRAY, F_BRIGHT, F_CONTRAST, F_SEPIA, F_INVERT, F_SAT, F_HUE,
           F_DDX, F_DDY, F_DBLUR, F_DCOLOR, F_N };
    static const int slot[F_N] = {
        P_FILTER_BLUR, P_FILTER_GRAYSCALE, P_FILTER_BRIGHTNESS, P_FILTER_CONTRAST,
        P_FILTER_SEPIA, P_FILTER_INVERT, P_FILTER_SATURATE, P_FILTER_HUE_ROTATE,
        P_FILTER_DROP_DX, P_FILTER_DROP_DY, P_FILTER_DROP_BLUR, P_FILTER_DROP_COLOR,
    };
    if (cap < F_N) return 0;
    if (css_wide_keyword(val)) {
        for (int k = 0; k < F_N; ++k) { dst[k].prop = slot[k]; dst[k].wide = 1; }
        return F_N;
    }
    if (csel_substr(val, "url(", 1)) return 0;
    int v[F_N] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1 };
    if (!csel_ci_eq(val, "none")) {
        const char *p = val;
        char tok[CSS_VAL_TOK_MAX];
        int any = 0;
        while (next_ws_token(&p, tok, sizeof tok)) {
            /* Each function with its default for an empty argument (`grayscale()`
             * is grayscale(1), `blur()` is blur(0)). */
            static const struct { const char *name; size_t n; int idx; int kind; int dflt; } fn[] = {
                { "blur(", 5, F_BLUR, 0, 0 },          { "grayscale(", 10, F_GRAY, 1, 100 },
                { "brightness(", 11, F_BRIGHT, 1, 100 }, { "contrast(", 9, F_CONTRAST, 1, 100 },
                { "sepia(", 6, F_SEPIA, 1, 100 },       { "invert(", 7, F_INVERT, 1, 100 },
                { "saturate(", 9, F_SAT, 1, 100 },      { "hue-rotate(", 11, F_HUE, 2, 0 },
            };
            int matched = 0;
            for (size_t f = 0; f < sizeof fn / sizeof *fn && !matched; ++f) {
                if (strncmp(tok, fn[f].name, fn[f].n) != 0) continue;
                matched = 1;
                const char *body = filter_paren_body(tok, fn[f].name, fn[f].n);
                if (body == NULL) continue;
                int r = -1;
                if (body[0] == '\0') r = fn[f].dflt;
                else if (fn[f].kind == 0) { int px; if (interp_len(body, 0, &px) && px >= 0) r = px; }
                else if (fn[f].kind == 1) r = interp_filter_pct(body);
                else r = interp_filter_deg(body);
                if (r >= 0) { v[fn[f].idx] = r; any = 1; }
            }
            if (matched || strncmp(tok, "drop-shadow(", 12) != 0) continue;
            /* drop-shadow(<dx> <dy> [<blur>] [<color>]) (2026-07-19). The outer
             * tokenizer is paren-aware, so the whole call is one token. Lengths in
             * declaration order (dx, dy, optional blur >= 0); one optional color
             * anywhere among them. Malformed drops only this function. */
            const char *body = filter_paren_body(tok, "drop-shadow(", 12);
            if (body == NULL) continue;
            int lens[3], nl = 0, color = -1, ok = 1;
            const char *q = body;
            char arg[CSS_VAL_TOK_MAX];
            while (next_ws_token(&q, arg, sizeof arg)) {
                int px;
                if (interp_len(arg, 0, &px)) {
                    if (nl < 3) lens[nl++] = px;
                    else { ok = 0; break; }
                } else {
                    /* The alpha rides in bits 24..30 like box-shadow's (cv_parse_color_t7). */
                    int cv = cv_parse_color_t7(arg);
                    if (color == -1 && cv >= 0) color = cv;
                    else if (color == -1 && cv == CC_COLOR_CURRENT) color = 0x000000;
                    else { ok = 0; break; }
                }
            }
            if (!ok || nl < 2) continue;
            if (nl >= 3 && lens[2] < 0) continue;   /* negative blur invalid */
            v[F_DDX] = lens[0];
            v[F_DDY] = lens[1];
            v[F_DBLUR] = (nl >= 3) ? lens[2] : 0;
            v[F_DCOLOR] = (color == -1) ? 0x000000 : color;
            any = 1;
        }
        if (!any) return 0;   /* nothing recognised: the declaration is invalid */
    }
    for (int k = 0; k < F_N; ++k) { dst[k].prop = slot[k]; dst[k].ival = v[k]; }
    return F_N;
}

/* backdrop-filter / -webkit-backdrop-filter (glassmorphism v1; spec/compositor.md).
 * The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`:
 * `none` or a valid list without blur() writes 0 so it cancels a lower rule's blur, and
 * a CSS-wide keyword claims the slot without writing. A list is valid only when every
 * token is a filter function (Filter Effects 1 section 5); anything else, url()
 * included, is an invalid declaration that leaves the cascade alone. */
int expand_backdrop_filter(const char *val, css_decl *dst, int cap) {
    static const char *const fn[] = { "blur(", "brightness(", "contrast(", "drop-shadow(",
                                      "grayscale(", "hue-rotate(", "invert(", "opacity(",
                                      "saturate(", "sepia(" };
    if (cap < 1) return 0;
    memset(&dst[0], 0, sizeof dst[0]);
    dst[0].prop = P_BACKDROP_BLUR;
    if (css_wide_keyword(val)) { dst[0].wide = 1; return 1; }
    if (csel_substr(val, "url(", 1)) return 0;
    if (csel_ci_eq(val, "none")) return 1;
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    int blur = 0, any = 0;
    while (next_ws_token(&p, tok, sizeof tok)) {
        size_t n = strlen(tok), k = 0;
        while (k < sizeof fn / sizeof *fn && strncmp(tok, fn[k], strlen(fn[k])) != 0) ++k;
        if (k == sizeof fn / sizeof *fn || n == 0 || tok[n - 1] != ')') return 0;
        if (k == 0) {
            const char *body = filter_paren_body(tok, "blur(", 5);
            int px = 0;
            if (body == NULL) return 0;
            if (body[0] != '\0' && !(interp_len(body, 0, &px) && px >= 0)) return 0;
            blur = px;
        }
        any = 1;
    }
    if (!any) return 0;
    dst[0].ival = blur;
    return 1;
}

/* background-position (R5a): 1 or 2 values. Keywords map to edges/center; px
 * lengths are used directly. % is not supported in v1 (falls to 0). */
/* background-position (CSS Backgrounds 3 section 3.6).
 *
 * The keywords ARE percentages: left/top = 0%, center = 50%, right/bottom = 100%.
 * And a percentage does not mean "this fraction of the area" -- it aligns that
 * fraction of the IMAGE with the same fraction of the area, so the used offset is
 * (area - image) * pct. Writing the keywords as three private sentinels and
 * rejecting real percentages was two mechanisms for one value type, and it dropped
 * `background-position: 50% 50%` -- the centring idiom -- entirely.
 *
 * Since 2026-10-09 the 3-4 value form works too: a length after an edge keyword
 * is THAT edge's offset (`right 10px` = free space minus 10px, i.e. pct 100% +
 * px -10 under the painter's ox = px + pct*(area-img) -- no painter change), and
 * keywords claim their axis by identity, so an explicit edge colliding with a
 * bare center displaces it to the free axis (`center right` = x:right, y:center).
 * Any other collision (`left right`, `10px left`, a third stray component)
 * drops the whole declaration. `center` keeps its historical order-based claim
 * (`center 10px` = x:center, y:10px), so only the colliding case is new.
 *
 * Both axes are always emitted, px half and percentage half, like every other
 * <length-percentage> emitter: a partially written pair lets a lower-specificity
 * declaration survive underneath the winner on the half it did not write. */
int expand_bg_position(const char *val, css_decl *dst, int cap) {
    if (cap < 4) return 0;
    int px[2] = { CSS_LEN_UNSET, CSS_LEN_UNSET };
    int pm[2] = { 0, 0 };
    int seen[2] = { 0, 0 };
    int center_on[2] = { 0, 0 }; /* axis claimed by a bare center (yieldable) */
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    int order = 0;              /* next axis for an axis-agnostic component */
    int pending = -1;           /* axis whose edge awaits its optional offset */
    int any = 0;
    while (next_ws_token(&p, tok, sizeof tok)) {
        int axis = -1, kwpm = -1, is_edge = 0;
        if (csel_ci_eq(tok, "left"))        { axis = 0; kwpm = 0; is_edge = 1; }
        else if (csel_ci_eq(tok, "right"))  { axis = 0; kwpm = 1000; is_edge = 1; }
        else if (csel_ci_eq(tok, "top"))    { axis = 1; kwpm = 0; is_edge = 1; }
        else if (csel_ci_eq(tok, "bottom")) { axis = 1; kwpm = 1000; is_edge = 1; }
        else if (csel_ci_eq(tok, "center")) { kwpm = 500; }
        if (kwpm >= 0) {
            pending = -1;   /* a keyword ends any open edge offset */
            if (axis < 0) {
                axis = (order < 2) ? order : 1;
                if (axis > 1 || seen[axis]) return 0;
            } else if (seen[axis]) {
                int other = 1 - axis;
                if (!is_edge || !center_on[axis] || seen[other]) return 0;
                pm[other] = 500; px[other] = CSS_LEN_UNSET;
                seen[other] = 1; center_on[other] = 1; center_on[axis] = 0;
                seen[axis] = 0;
                order = 2;
            }
            seen[axis] = 1;
            pm[axis] = kwpm;
            px[axis] = CSS_LEN_UNSET;
            if (!is_edge) center_on[axis] = 1;
            else pending = axis;
            if (axis == order) ++order;
            any = 1;
            continue;
        }
        /* A <length-percentage>. NEGATIVE offsets are the whole point of a sprite
         * sheet: `background-position: -304px -82px` picks a tile out of a strip
         * (38 declarations on one corpus page). A position is an OFFSET, not a
         * size, so the non-negative rule that applies to widths never applied. */
        int lpx, lpm;
        if (!interp_lp(tok, AUTO_REJECT, 1, &lpx, &lpm)) return 0;
        /* A length after an edge keyword is that edge's offset when more
         * components follow (`right 10px center`) or when the positional axis
         * is already taken (`top X right Y`: the trailing Y can only belong
         * to right). A trailing length with the positional axis free (`right
         * 10px`, `top 10px`) keeps the historical positional reading -- first
         * value horizontal unless top/bottom -- which is also what
         * Backgrounds 4's simplified ordering gives. Peeking consumes nothing. */
        int is_offset = 0;
        int edge_axis = pending;
        if (pending >= 0) {
            const char *q = p;
            char nx[CSS_VAL_TOK_MAX];
            if (next_ws_token(&q, nx, sizeof nx)) {
                is_offset = 1;
            } else {
                int oa = (order < 2) ? order : 1;
                is_offset = seen[oa];
            }
            pending = -1;
        }
        if (is_offset) {
            /* Offset of the edge: from the start edge it is a plain position;
             * from the end edge it is the free space minus the offset
             * (Backgrounds 3 3.6). The axis is the edge's own. */
            axis = edge_axis;
            if (pm[axis] == 1000) {
                px[axis] = (lpx == CSS_LEN_UNSET) ? 0 : -lpx;
                pm[axis] = 1000 - lpm;
            } else {
                px[axis] = lpx;
                pm[axis] = lpm;
            }
        } else {
            axis = (order < 2) ? order : -1;
            if (axis < 0 || seen[axis]) return 0;
            seen[axis] = 1;
            px[axis] = lpx;
            pm[axis] = lpm;
            ++order;
        }
        any = 1;
    }
    if (!any) return 0;
    /* One component sets the horizontal position; the vertical one is `center`
     * (Backgrounds 3 section 3.6), not "unset". */
    if (!seen[1]) pm[1] = 500;
    dst[0].prop = P_BG_POS_X; dst[0].ival = px[0];
    dst[1].prop = P_BG_POS_Y; dst[1].ival = px[1];
    dst[2].prop = P_PCT_FIRST + CSS_PCT_BG_POS_X; dst[2].ival = pm[0];
    dst[3].prop = P_PCT_FIRST + CSS_PCT_BG_POS_Y; dst[3].ival = pm[1];
    return 4;
}

/* background-size (CSS Backgrounds 3 section 3.9): either a keyword
 * (cover/contain) or one-to-two <length-percentage>|auto components, where one
 * component means "that width, auto height". The keyword and the explicit pair are
 * different kinds of value and take different slots; both are emitted on every
 * declaration so whichever the author wrote CLEARS the other.
 *
 * Only the keyword form existed, so `background-size: 44px 12px` (11 declarations
 * on ddg alone) and every calc() pair were dropped, taking the icon sprites with
 * them. */
int expand_bg_size(const char *val, css_decl *dst, int cap) {
    if (cap < 5) return 0;
    int kw = interp_bg_size(val);
    int w = CSS_LEN_UNSET, h = CSS_LEN_UNSET, wp = 0, hp = 0;
    if (kw == CSS_BGS_COVER || kw == CSS_BGS_CONTAIN) {
        /* A keyword sizes both axes; the explicit pair must not survive under it. */
    } else {
        const char *p = val;
        char tok[CSS_VAL_TOK_MAX];
        int n = 0;
        int comp_px[2] = { CSS_LEN_AUTO, CSS_LEN_AUTO };
        int comp_pm[2] = { 0, 0 };
        while (n < 2 && next_ws_token(&p, tok, sizeof tok)) {
            if (csel_ci_eq(tok, "auto")) { comp_px[n] = CSS_LEN_AUTO; ++n; continue; }
            int lpx, lpm;
            if (!interp_lp(tok, AUTO_REJECT, 1, &lpx, &lpm) ||
                !lp_can_be_nonneg(lpx, lpm))
                return 0;                       /* a size cannot be negative */
            comp_px[n] = lpx;
            comp_pm[n] = lpm;
            ++n;
        }
        if (n == 0) return 0;
        char extra[CSS_VAL_TOK_MAX];
        if (next_ws_token(&p, extra, sizeof extra)) return 0;   /* at most two */
        w = comp_px[0]; wp = comp_pm[0];
        h = (n == 2) ? comp_px[1] : CSS_LEN_AUTO;
        hp = (n == 2) ? comp_pm[1] : 0;
        /* The bare keyword keeps its own code; an explicit pair is sized by w/h. */
        if (kw != CSS_BGS_AUTO) kw = CSS_BGS_UNSET;
    }
    dst[0].prop = P_BG_SIZE;   dst[0].ival = kw;
    dst[1].prop = P_BG_SIZE_W; dst[1].ival = w;
    dst[2].prop = P_BG_SIZE_H; dst[2].ival = h;
    dst[3].prop = P_PCT_FIRST + CSS_PCT_BG_SIZE_W; dst[3].ival = wp;
    dst[4].prop = P_PCT_FIRST + CSS_PCT_BG_SIZE_H; dst[4].ival = hp;
    return 5;
}

/* R8: emit a content string into the pool, storing its index in ival (-1 = none). */
static int emit_content(css_decl *dst, int cap, const char *str,
                        char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap) {
    if (cap < 1) return 0;
    dst[0].prop = P_CONTENT;
    if (str == NULL || *ncontent >= contentcap) { dst[0].ival = -1; return 1; }
    memcpy(contenttab[*ncontent], str, strlen(str) + 1);
    dst[0].ival = (int)*ncontent;
    ++*ncontent;
    return 1;
}

/* Parses attr(name[, fallback]) into the content pool. Returns 1 if parsed. */
static int expand_content_attr(const char *val, css_decl *dst, int cap,
                               char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                               size_t contentcap) {
    const char *p = val;
    while (*p == ' ' || *p == '\t') ++p;
    if (!( (p[0]=='a'||p[0]=='A') && (p[1]=='t'||p[1]=='T') && (p[2]=='t'||p[2]=='T')
        && (p[3]=='r'||p[3]=='R') && p[4]=='(')) return 0;
    size_t vlen = strlen(val);
    while (vlen > 0 && (val[vlen-1]==' '||val[vlen-1]=='\t')) --vlen;
    if (vlen == 0 || val[vlen-1] != ')') return 0;
    const char *inner = p + 5;
    size_t ilen = (val + vlen - 1) - inner;
    /* Split on the first top-level comma (quotes respected) for the fallback. */
    size_t comma = ilen + 1;
    {
        int qq = 0;
        for (size_t i = 0; i < ilen; ++i) {
            char c = inner[i];
            if (qq) { if (c == qq) qq = 0; }
            else if (c == '"' || c == '\'') qq = c;
            else if (c == ',') { comma = i; break; }
        }
    }
    const char *nstart = inner;
    size_t nlen = (comma <= ilen) ? comma : ilen;
    while (nlen > 0 && (*nstart==' '||*nstart=='\t')) { ++nstart; --nlen; }
    while (nlen > 0 && (nstart[nlen-1]==' '||nstart[nlen-1]=='\t')) --nlen;
    if (nlen == 0 || nlen >= 64) return 0;
    for (size_t i = 0; i < nlen; ++i) {
        char c = nstart[i];
        if (!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')
              ||c=='-'||c=='_'||c==':'||c=='.'||((unsigned char)c>=0x80))) return 0;
    }
    char fb[CSS_URL_MAX];
    size_t flen = 0;
    if (comma <= ilen) {
        const char *fstart = inner + comma + 1;
        size_t rem = ilen - comma - 1;
        while (rem > 0 && (*fstart==' '||*fstart=='\t')) { ++fstart; --rem; }
        while (rem > 0 && (fstart[rem-1]==' '||fstart[rem-1]=='\t')) --rem;
        if (rem >= 2 && ((fstart[0]=='"'&&fstart[rem-1]=='"')
                      || (fstart[0]=='\''&&fstart[rem-1]=='\''))) {
            size_t il = rem - 2;
            if (il >= sizeof fb) il = sizeof fb - 1;
            csel_unescape(fb, sizeof fb, fstart + 1, il);
            flen = strlen(fb);
        } else {
            if (rem >= sizeof fb) rem = sizeof fb - 1;
            memcpy(fb, fstart, rem);
            fb[rem] = '\0';
            flen = rem;
        }
    }
    if (cap < 1) return 0;
    /* Pool full degrades to explicit empty (ival -1), exactly like a quoted
     * string past the cap (emit_content): a conforming declaration must not
     * count as a discard just because an icon font ate the pool. */
    if (*ncontent >= contentcap)
        return emit_content(dst, cap, NULL, contenttab, ncontent, contentcap);
    char *slot = contenttab[*ncontent];
    size_t o = 0;
    static const char mark[] = CSS_ATTR_MARK;
    size_t mlen = sizeof mark - 1;
    memcpy(slot, mark, mlen);
    o = mlen;
    for (size_t i = 0; i < nlen && o + 1 < (size_t)CSS_URL_MAX; ++i) {
        char c = nstart[i];
        slot[o++] = (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
    }
    if (flen > 0 && o + 1 < (size_t)CSS_URL_MAX) {
        slot[o++] = CSS_ATTR_SEP;
        size_t room = (size_t)CSS_URL_MAX - 1 - o;
        if (flen > room) flen = room;
        memcpy(slot + o, fb, flen);
        o += flen;
    }
    slot[o] = '\0';
    dst[0].prop = P_CONTENT;
    dst[0].ival = (int)*ncontent;
    ++*ncontent;
    return 1;
}

/* counter-reset / counter-increment / counter-set: validated here (hostile text), stored VERBATIM in the
 * content pool and re-parsed when the declaration is applied. `none` claims the slot with
 * -1. An invalid list drops the whole declaration (fail closed). */
int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,
                                char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                                size_t contentcap) {
    if (cap < 1) return 0;
    int inc = (prop[8] == 'i');   /* counter-increment */
    int set = (prop[8] == 's');   /* counter-set */
    cnt_decl tmp[CNT_MAX_DECL];
    int n = cnt_parse_decls(val, inc ? 1 : 0, tmp);
    if (n < 0) return 0;
    dst[0].prop = inc ? P_CNT_INC : set ? P_CNT_SET : P_CNT_RESET;
    if (n == 0 || *ncontent >= contentcap || strlen(val) >= CSS_URL_MAX) { dst[0].ival = -1; return 1; }
    memcpy(contenttab[*ncontent], val, strlen(val) + 1);
    dst[0].ival = (int)*ncontent;
    ++*ncontent;
    return 1;
}

/* End of the quoted string opening at p (its closing quote), or NULL when it never closes. */
static const char *content_string_end(const char *p) {
    for (const char *e = p + 1; *e != '\0'; ++e) {
        if (*e == '\\' && e[1] != '\0') ++e;
        else if (*e == *p) return e;
    }
    return NULL;
}

/* Cuts the alternative text off a `content` value (CSS Content 3 section 1.2, `" >>" / "next"`):
 * it is for assistive technology and is never painted. In place. */
static void content_drop_alt(char *v) {
    for (char *p = v; *p != '\0'; ++p) {
        if (*p == '"' || *p == '\'') {
            const char *e = content_string_end(p);
            if (e == NULL) return;
            p = v + (e - v);
        } else if (*p == '(') {
            while (*p != '\0' && *p != ')') ++p;
            if (*p == '\0') return;
        } else if (*p == '/') {
            while (p > v && (p[-1] == ' ' || p[-1] == '\t')) --p;
            *p = '\0';
            return;
        }
    }
}

/* R8: content property. Extracts quoted string, stores in content pool, emits
 * P_CONTENT with pool index. Returns 1 if parsed. */
int expand_content(const char *decl, css_decl *dst, int cap,
                          char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap) {
    if (cap < 1) return 0;
    char val[CSS_URL_MAX];
    size_t dn = strlen(decl);
    if (dn >= sizeof val) return 0;
    memcpy(val, decl, dn + 1);
    content_drop_alt(val);
    /* `none`/`normal` are valid values meaning "no generated content": claim
     * the slot with an explicit empty (ival -1) instead of dropping, or a
     * lower-priority string would leak through and the drops gate would count
     * a conforming declaration as a discard. */
    if (csel_ci_eq(val, "none") || csel_ci_eq(val, "normal"))
        return emit_content(dst, cap, NULL, contenttab, ncontent, contentcap);
    if (csel_substr(val, "url(", 1)) return 0;
    {
        const char *t = val;
        while (*t == ' ' || *t == '\t') ++t;
        if ((t[0]=='a'||t[0]=='A')&&(t[1]=='t'||t[1]=='T')&&(t[2]=='t'||t[2]=='T')
            &&(t[3]=='r'||t[3]=='R')&&t[4]=='(')
            return expand_content_attr(val, dst, cap, contenttab, ncontent, contentcap);
    }
    {
        /* counter()/counters() (spec/css_counter.md): a marker the document-order pass
         * of page_view expands. 0 = no counter function, the string path below. */
        char marker[CSS_URL_MAX];
        int cr = cnt_parse_content(val, marker, sizeof marker);
        if (cr < 0) return 0;
        if (cr > 0) return emit_content(dst, cap, marker, contenttab, ncontent, contentcap);
    }
    /* A list of strings is their concatenation. The EMPTY string is valid and meaningful: it is
     * how an author makes a pseudo-element exist so that its own box properties (a decorative
     * bar, an icon, a clearfix) have something to apply to. */
    char buf[CSS_URL_MAX];
    size_t n = 0;
    const char *p = val;
    if (*p == '\0') return 0;
    while (*p != '\0') {
        if (*p != '"' && *p != '\'') return 0;
        const char *e = content_string_end(p);
        if (e == NULL) return 0;
        size_t inner = (size_t)(e - p) - 1;
        buf[n] = '\0';
        csel_unescape(buf + n, sizeof buf - n, p + 1, inner);
        n += strlen(buf + n);
        p = e + 1;
        while (*p == ' ' || *p == '\t') ++p;
    }
    return emit_content(dst, cap, buf, contenttab, ncontent, contentcap);
}


/* grid-template-areas (CSS Grid 1 7.3): the value is a list of quoted strings, one
 * per grid row. It is stored VERBATIM in the shared string pool and parsed into a
 * cell grid later, by flex_layout, where the geometry lives -- the cascade's job is
 * only to decide which declaration wins.
 *
 * `none` resets it to the empty string (an explicit "no template" that overrides a
 * lower-tier declaration, which is why it emits rather than returning 0). Anything
 * with no quoted string in it, or longer than the cap, is DROPPED: half a template
 * would place items against a grid the author never wrote. url() is refused like
 * everywhere else -- a template can never be one, and the guard costs nothing. */
int expand_grid_areas(const char *val, css_decl *dst, int cap,
                             char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                             size_t contentcap) {
    if (cap < 1) return 0;
    if (csel_substr(val, "url(", 1)) return 0;
    if (csel_ci_eq(val, "none") || csel_ci_eq(val, "normal")) {
        dst[0].prop = P_GRID_AREAS;
        dst[0].ival = -1;
        return 1;
    }
    if (strchr(val, '\'') == NULL && strchr(val, '"') == NULL) return 0;
    size_t len = strlen(val);
    if (len == 0 || len >= CSS_GRID_AREAS_MAX) return 0;
    if (*ncontent >= contentcap) return 0;
    memcpy(contenttab[*ncontent], val, len + 1);
    dst[0].prop = P_GRID_AREAS;
    dst[0].ival = (int)*ncontent;
    ++*ncontent;
    return 1;
}

/* grid-area on an ITEM. CSS Grid 1 8.3 gives the property two shapes: a single
 * <custom-ident> naming an area (reduced to its hash on the spot, so an item's
 * placement is one int all the way to the painter), and up to four slash-separated
 * lines `row-start / column-start / row-end / column-end` (spec/grid_areas.md 6).
 * As a shorthand it writes ALL its longhands, so a name clears earlier lines and
 * lines clear an earlier name. A named LINE (`main-start / 2`) is not representable
 * and drops the whole declaration. */
static int expand_grid_area_lines(const char *val, css_decl *dst, int cap) {
    if (cap < 5) return 0;
    int side[4] = { FX_GL_AUTO, FX_GL_AUTO, FX_GL_AUTO, FX_GL_AUTO };
    char part[64];
    const char *p = val;
    for (int k = 0; k < 4; ++k) {
        const char *slash = strchr(p, '/');
        size_t n = (slash != NULL) ? (size_t)(slash - p) : strlen(p);
        if (n + 1 > sizeof part) return 0;
        memcpy(part, p, n);
        part[n] = '\0';
        if (!fx_grid_line_side(part, &side[k])) return 0;
        if (slash == NULL) break;
        p = slash + 1;
        if (k == 3) return 0;          /* a fifth side */
    }
    static const int slot[4] = { P_GRID_ROW_START, P_GRID_COL_START,
                                 P_GRID_ROW_END, P_GRID_COL_END };
    for (int k = 0; k < 4; ++k) { dst[k].prop = slot[k]; dst[k].ival = side[k]; }
    dst[4].prop = P_GRID_AREA_NAME;
    dst[4].ival = 0;
    return 5;
}

/* grid-column / grid-row: `<side> [ / <side> ]` into the axis's two longhands. */
int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end) {
    if (cap < 2) return 0;
    int a, b;
    if (!fx_grid_line_parse(val, &a, &b)) return 0;
    dst[0].prop = p_start; dst[0].ival = a;
    dst[1].prop = p_end;   dst[1].ival = b;
    return 2;
}

int expand_grid_area(const char *val, css_decl *dst, int cap) {
    if (cap < 5) return 0;
    if (csel_substr(val, "url(", 1)) return 0;
    if (csel_ci_eq(val, "none")) return expand_grid_area_lines("auto", dst, cap);
    /* `auto`, a line number, `span n` or any slash form: the line shape. */
    int one;
    if (strchr(val, '/') != NULL || fx_grid_line_side(val, &one))
        return expand_grid_area_lines(val, dst, cap);
    const char *p = val;
    while (*p == ' ' || *p == '\t') ++p;
    /* A CSS custom-ident starts with a letter, underscore or a non-ASCII byte; a
     * leading digit means this is a line number, not a name. */
    if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') ||
          *p == '_' || *p == '-' || (unsigned char)*p >= 0x80)) return 0;
    size_t len = strlen(val);
    if (len >= FX_AREA_NAME_MAX) return 0;
    unsigned h = fx_grid_area_hash(val);
    if (h == 0u) return 0;
    if (expand_grid_area_lines("auto", dst, cap) != 5) return 0;   /* lines reset */
    dst[4].prop = P_GRID_AREA_NAME;
    dst[4].ival = (int)h;
    return 5;
}

/* The `grid-template` shorthand (CSS Grid 1 7.4). Two forms reach a real page:
 *
 *   grid-template: <rows> / <columns>            e.g. `auto / 15.5rem minmax(0,1fr)`
 *   grid-template: "a b" 1fr "c d" 1fr / 20% 1fr  (rows interleaved with areas)
 *
 * Both are handled by splitting on the LAST top-level `/` -- top-level because
 * minmax(0,1fr) and repeat(2, 1fr) contain commas and parens but never a bare
 * slash -- and feeding each half to the longhand expander it already has. When the
 * row half contains quoted strings it is ALSO the areas template, which is exactly
 * how the shorthand is defined; expand_grid_areas ignores the track sizes between
 * the strings. Without a slash the whole value is the rows half.
 *
 * `grid` is the same shorthand plus the implicit-track properties this engine does
 * not model, so it routes here too: taking the tracks and areas from it is strictly
 * better than dropping the declaration. */
int expand_grid_template(const char *val, css_decl *dst, int cap,
                                char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                                size_t contentcap) {
    if (csel_substr(val, "url(", 1)) return 0;
    if (csel_ci_eq(val, "none")) return 0;

    size_t len = strlen(val);
    if (len == 0 || len >= CSS_GRID_AREAS_MAX) return 0;

    /* Find the last slash that is neither inside parentheses nor inside a string. */
    long slash = -1;
    int depth = 0, quote = 0;
    for (size_t i = 0; i < len; ++i) {
        char ch = val[i];
        if (quote) { if (ch == quote) quote = 0; continue; }
        if (ch == '\'' || ch == '"') { quote = ch; continue; }
        if (ch == '(') ++depth;
        else if (ch == ')') { if (depth > 0) --depth; }
        else if (ch == '/' && depth == 0) slash = (long)i;
    }

    char rows[CSS_GRID_AREAS_MAX], cols[CSS_GRID_AREAS_MAX];
    size_t rlen = (slash >= 0) ? (size_t)slash : len;
    if (rlen >= sizeof rows) return 0;
    memcpy(rows, val, rlen);
    rows[rlen] = '\0';
    cols[0] = '\0';
    if (slash >= 0) {
        size_t clen = len - (size_t)slash - 1;
        if (clen >= sizeof cols) return 0;
        memcpy(cols, val + slash + 1, clen);
        cols[clen] = '\0';
    }

    int n = 0;
    if (cols[0] != '\0' && cap - n >= 1 + 2 * CSS_GRID_TRACKS_MAX)
        n += expand_grid_template_cols(cols, dst + n, cap - n);
    if (rows[0] != '\0' && cap - n >= 1 + CSS_GRID_TRACKS_MAX)
        n += cb_expand_grid_template_rows(rows, dst + n, cap - n);
    /* Quoted strings in the row half ARE the areas template (7.4). */
    if ((strchr(rows, '\'') != NULL || strchr(rows, '"') != NULL) && cap - n >= 1)
        n += expand_grid_areas(rows, dst + n, cap - n, contenttab, ncontent, contentcap);
    return n;
}
