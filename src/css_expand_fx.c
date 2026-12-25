/*
 * css_expand_fx — value expanders, part 2: box-shadow layers, token lists,
 * transforms and transform-origin.
 */

#include "css_internal.h"
#include "clip_shape.h"


/* One box-shadow layer: up to four lengths in order dx, dy, blur, spread, an
 * optional color, and an optional `inset` keyword, in any order (CSS Backgrounds
 * 3 7.1). Needs >= 2 lengths or the layer -- and with it the declaration -- is
 * invalid. The color keeps its alpha (cv_parse_color_t7); absent, it is
 * currentColor. Writes out[6] = {dx, dy, blur, spread, color, inset}. */
static int box_shadow_layer(const char *val, size_t len, int out[6]) {
    char buf[256];
    if (len >= sizeof buf) return 0;
    memcpy(buf, val, len);
    buf[len] = '\0';
    int lens[4], nlen = 0, color = CC_COLOR_CURRENT, have_color = 0, inset = 0;
    const char *p = buf;
    char tok[CSS_VAL_TOK_MAX];
    while (next_ws_token(&p, tok, sizeof tok)) {
        if (csel_ci_eq(tok, "inset")) { inset = 1; continue; }
        int px;
        if (interp_len(tok, 0, &px)) {
            if (nlen >= 4) return 0;
            lens[nlen++] = px;
        } else if (!have_color) {
            int cv = cv_parse_color_t7(tok);
            if (cv == -1) return 0;
            color = cv;
            have_color = 1;
        } else {
            return 0;
        }
    }
    if (nlen < 2) return 0;
    out[0] = lens[0];
    out[1] = lens[1];
    out[2] = (nlen > 2) ? lens[2] : 0;
    out[3] = (nlen > 3) ? lens[3] : 0;
    out[4] = color;
    out[5] = inset;
    return 1;
}

/* box-shadow: a comma list of layers, the first painted on top. The first layer
 * rides the six P_BSHADOW_* slots, the next CSS_BSHADOW_LAYERS-1 the P_BSHADOW_X
 * group, and P_BSHADOW_N counts them; layers past the cap are dropped. Any
 * invalid layer drops the whole declaration (fail closed). `none` is an explicit
 * no-shadow. url() dropped: never fetch. The whole group is always written, so a
 * later single-layer value clears an earlier list's extra layers. */
int expand_box_shadow(const char *val, css_decl *dst, int cap) {
    const int nslot = 7 + (CSS_BSHADOW_LAYERS - 1) * 6;
    if (cap < nslot) return 0;
    if (csel_substr(val, "url(", 1)) return 0;
    int layer[CSS_BSHADOW_LAYERS][6];
    int n = 0;
    memset(layer, 0, sizeof layer);
    int none = csel_ci_eq(val, "none");
    if (!none) {
        size_t len = strlen(val), i = 0;
        while (i <= len) {
            size_t j = sel_list_comma(val, i, len);
            size_t a = i, b = j;
            while (a < b && (val[a] == ' ' || val[a] == '\t')) ++a;
            while (b > a && (val[b - 1] == ' ' || val[b - 1] == '\t')) --b;
            if (a == b) return 0;
            if (n < CSS_BSHADOW_LAYERS) {
                if (!box_shadow_layer(val + a, b - a, layer[n])) return 0;
                ++n;
            }
            i = j + 1;
        }
    }
    dst[0].prop = P_BSHADOW_DX;     dst[0].ival = layer[0][0];
    dst[1].prop = P_BSHADOW_DY;     dst[1].ival = layer[0][1];
    dst[2].prop = P_BSHADOW_BLUR;   dst[2].ival = layer[0][2];
    dst[3].prop = P_BSHADOW_SPREAD; dst[3].ival = layer[0][3];
    dst[4].prop = P_BSHADOW_COLOR;  dst[4].ival = none ? -1 : layer[0][4];
    dst[5].prop = P_BSHADOW_INSET;  dst[5].ival = layer[0][5];
    dst[6].prop = P_BSHADOW_N;      dst[6].ival = n;
    for (int k = 0; k < (CSS_BSHADOW_LAYERS - 1) * 6; ++k) {
        dst[7 + k].prop = P_BSHADOW_X_FIRST + k;
        dst[7 + k].ival = layer[1 + k / 6][k % 6];
    }
    return nslot;
}

/* flex-grow / flex-shrink: a non-negative number stored x100 (0.5 -> 50), clamped to
 * [0, CSS_FLEX_FACTOR_MAX]. Negative / unparseable -> -1 (dropped, stays unset). */
int interp_flex_factor(const char *v) {
    double num;
    const char *end;
    if (!parse_num(v, &num, &end) || *end != '\0' || num < 0.0) return -1;
    return css_round_clamp(num * 100.0, 0, CSS_FLEX_FACTOR_MAX);
}

/* flex-basis: `auto`/`content` -> CSS_LEN_AUTO; a non-negative length -> px; a
 * percentage as per-mille encoded negative (e.g. 75% -> -(1000000+750)). Returns 1
 * with *out, 0 if unsupported. */
int interp_flex_basis(const char *v, int *out) {
    if (csel_ci_eq(v, "auto") || csel_ci_eq(v, "content")) { *out = CSS_LEN_AUTO; return 1; }
    /* Percentage: per-mille encoding so the painter can resolve against the
     * container width (no new IPC field needed). */
    {
        const char *p = v;
        if (*p == '+') ++p;
        double num;
        const char *end;
        if (parse_num(p, &num, &end)) {
            while (*end == ' ' || *end == '\t') ++end;
            if (end[0] == '%' && end[1] == '\0') {
                /* 0% is a valid <percentage> and is Bootstrap's basis on every
                 * column (`flex: 1 1 0%`); rejecting it dropped the whole
                 * shorthand, so the column lost its grow factor too. Only a
                 * NEGATIVE basis is invalid (Flexbox 1 section 7.2.3). */
                if (num < 0.0 || num > 1000.0) return 0;
                double pm = num * 10.0;
                if (pm > 10000.0) pm = 10000.0;
                *out = -(int)(1000000.0 + pm + 0.5);
                return 1;
            }
        }
    }
    int px;
    if (!interp_len(v, 0, &px) || px < 0) return 0;
    *out = px;
    return 1;
}

/* flex shorthand -> the three contiguous P_FLEX_GROW/SHRINK/BASIS slots. Keywords
 * none/auto/initial; otherwise up to three values (a unitless number is grow then
 * shrink; a length/auto is basis). Defaults: shrink 1, basis 0 when a grow is given,
 * else basis auto. */
int expand_flex(const char *val, css_decl *dst, int cap) {
    if (cap < 3) return 0;
    int grow, shrink, basis;
    if (csel_ci_eq(val, "none"))         { grow = 0;   shrink = 0;   basis = CSS_LEN_AUTO; }
    else if (csel_ci_eq(val, "auto"))    { grow = 100; shrink = 100; basis = CSS_LEN_AUTO; }
    else if (csel_ci_eq(val, "initial")) { grow = 0;   shrink = 100; basis = CSS_LEN_AUTO; }
    else {
        int g = 0, sh = 0, ba = 0, have_g = 0, have_sh = 0, have_ba = 0;
        const char *p = val;
        int ntok = 0;
        char tok[CSS_VAL_TOK_MAX];
        while (ntok < 4 && next_ws_token(&p, tok, sizeof tok)) {
            ++ntok;
            double num;
            const char *end;
            /* A unitless number fills the grow slot, then the shrink slot. Once both
             * factors are taken only <'flex-basis'> is left in the grammar, and a
             * unitless ZERO is a valid <length> there -- so `flex: 1 1 0` (one of the
             * most common idioms on the web) means basis 0, not a third factor.
             * interp_flex_basis rejects a bare non-zero number, so `flex: 1 1 10`
             * still fails closed rather than inventing a unit. */
            if (parse_num(tok, &num, &end) && *end == '\0' && !(have_g && have_sh)) {
                if (num < 0.0) return 0;
                int x100 = css_round_clamp(num * 100.0, 0, CSS_FLEX_FACTOR_MAX);
                if (!have_g)       { g = x100;  have_g = 1; }
                else               { sh = x100; have_sh = 1; }
            } else {                                            /* a length / auto */
                int b;
                if (have_ba || !interp_flex_basis(tok, &b)) return 0;
                ba = b; have_ba = 1;
            }
        }
        if (!have_g && !have_ba) return 0;   /* nothing usable */
        grow   = have_g  ? g  : 100;
        shrink = have_sh ? sh : 100;
        basis  = have_ba ? ba : (have_g ? 0 : CSS_LEN_AUTO);
    }
    dst[0].prop = P_FLEX_GROW;   dst[0].ival = grow;
    dst[1].prop = P_FLEX_SHRINK; dst[1].ival = shrink;
    dst[2].prop = P_FLEX_BASIS;  dst[2].ival = basis;
    return 3;
}

/* align-items / align-self / align-content / justify-items keyword. allow_auto is for
 * align-self; allow_dist (space-*) is for align-content. Unknown -> -1 (drop). */
int interp_align_kw(const char *v, int allow_auto, int allow_dist) {
    /* <overflow-position> (safe/unsafe) only matters when the item overflows;
     * <baseline-position> first/last both align on a baseline here. */
    if (csel_ci_starts(v, "safe ")) v += 5;
    else if (csel_ci_starts(v, "unsafe ")) v += 7;
    else if (csel_ci_starts(v, "first ")) v += 6;
    else if (csel_ci_starts(v, "last ")) v += 5;
    while (*v == ' ') ++v;
    if (allow_auto && csel_ci_eq(v, "auto")) return CSS_AK_AUTO;
    /* `normal` behaves as stretch for flex and grid items (Box Align 3 6.3). */
    if (csel_ci_eq(v, "normal")) return CSS_AK_STRETCH;
    if (csel_ci_eq(v, "self-start") || csel_ci_eq(v, "left")) return CSS_AK_START;
    if (csel_ci_eq(v, "self-end") || csel_ci_eq(v, "right")) return CSS_AK_END;
    if (csel_ci_eq(v, "stretch")) return CSS_AK_STRETCH;
    if (csel_ci_eq(v, "flex-start") || csel_ci_eq(v, "start")) return CSS_AK_START;
    if (csel_ci_eq(v, "flex-end") || csel_ci_eq(v, "end")) return CSS_AK_END;
    if (csel_ci_eq(v, "center")) return CSS_AK_CENTER;
    if (csel_ci_eq(v, "baseline")) return CSS_AK_BASELINE;
    if (allow_dist && csel_ci_eq(v, "space-between")) return CSS_AK_SPACE_BETWEEN;
    if (allow_dist && csel_ci_eq(v, "space-around")) return CSS_AK_SPACE_AROUND;
    if (allow_dist && csel_ci_eq(v, "space-evenly")) return CSS_AK_SPACE_EVENLY;
    return -1;
}

int interp_flex_direction(const char *v) {
    if (csel_ci_eq(v, "row")) return CSS_FD_ROW;
    if (csel_ci_eq(v, "row-reverse")) return CSS_FD_ROW_REVERSE;
    if (csel_ci_eq(v, "column")) return CSS_FD_COLUMN;
    if (csel_ci_eq(v, "column-reverse")) return CSS_FD_COLUMN_REVERSE;
    return -1;
}

/**
 * 2009 flexbox `box-orient` axis names onto `css_flex_direction`.
 *
 * Contract: the 2009 draft names the main axis, not the direction, so
 * `horizontal`/`inline-axis` mean row and `vertical`/`block-axis` mean
 * column. Modern `row`/`column` spellings are NOT accepted here: they belong
 * to `flex-direction`, and accepting them would merge two grammars. Reached
 * via the strip-prefix-and-ask-again rule (`-webkit-box-orient` strips to
 * `box-orient`), never dispatched under a prefixed name directly.
 */
int interp_box_orient(const char *v) {
    if (csel_ci_eq(v, "horizontal") || csel_ci_eq(v, "inline-axis")) return CSS_FD_ROW;
    if (csel_ci_eq(v, "vertical") || csel_ci_eq(v, "block-axis")) return CSS_FD_COLUMN;
    return -1;
}

/**
 * 2012 tweener packing vocabulary (`flex-pack` / `box-pack`, Flexbox CR 2012
 * 8.2): start/end/center shared with `justify-content`, plus the two names the
 * final spec renamed -- `justify` IS `space-between`, `distribute` IS
 * `space-around`. Reached via strip-prefix-and-ask-again (`-ms-flex-pack`,
 * `-webkit-box-pack`), never dispatched prefixed directly. Anything else
 * (notably `baseline`, which packs nothing) fails closed.
 */
int interp_flex_pack(const char *v) {
    if (csel_ci_eq(v, "start")) return CSS_JUSTIFY_START;
    if (csel_ci_eq(v, "end")) return CSS_JUSTIFY_END;
    if (csel_ci_eq(v, "center")) return CSS_JUSTIFY_CENTER;
    if (csel_ci_eq(v, "justify")) return CSS_JUSTIFY_SPACE_BETWEEN;
    if (csel_ci_eq(v, "distribute")) return CSS_JUSTIFY_SPACE_AROUND;
    return -1;
}

/**
 * `flex-line-pack` (2012 align-content): the `flex-pack` vocabulary plus
 * `stretch`, mapped onto the css_align_kw slots `align-content` reads.
 */
int interp_flex_line_pack(const char *v) {
    if (csel_ci_eq(v, "start")) return CSS_AK_START;
    if (csel_ci_eq(v, "end")) return CSS_AK_END;
    if (csel_ci_eq(v, "center")) return CSS_AK_CENTER;
    if (csel_ci_eq(v, "justify")) return CSS_AK_SPACE_BETWEEN;
    if (csel_ci_eq(v, "distribute")) return CSS_AK_SPACE_AROUND;
    if (csel_ci_eq(v, "stretch")) return CSS_AK_STRETCH;
    return -1;
}

int interp_flex_wrap(const char *v) {
    if (csel_ci_eq(v, "nowrap")) return CSS_FW_NOWRAP;
    if (csel_ci_eq(v, "wrap")) return CSS_FW_WRAP;
    if (csel_ci_eq(v, "wrap-reverse")) return CSS_FW_WRAP_REVERSE;
    return -1;
}

/* grid-auto-flow: the first row/column axis keyword wins; `dense` ignored. */
int interp_grid_flow(const char *v) {
    const char *p = v;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0') break;
        char tok[CSS_VAL_TOK_MAX];
        size_t k = 0;
        while (*p != '\0' && *p != ' ' && *p != '\t' && k + 1 < sizeof tok) tok[k++] = *p++;
        tok[k] = '\0';
        if (csel_ci_eq(tok, "row")) return CSS_GF_ROW;
        if (csel_ci_eq(tok, "column")) return CSS_GF_COLUMN;
        /* dense / other: skip */
    }
    return -1;
}

/* Copies s[a,b) into dst (bounded, NUL-terminated), trimming ASCII whitespace from
 * both ends. Returns the trimmed length, or SIZE_MAX if it does not fit dst. */
size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap) {
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\n' || s[a] == '\r')) ++a;
    while (b > a && (s[b-1] == ' ' || s[b-1] == '\t' || s[b-1] == '\n' || s[b-1] == '\r')) --b;
    size_t n = b - a;
    if (n + 1 > cap) return (size_t)-1;
    memcpy(dst, s + a, n);
    dst[n] = '\0';
    /* Any run of whitespace is one token (CSS Syntax 3 section 4.2): a value the author broke over
     * lines reads like the same one on a line. An escaped newline belongs to its string. */
    for (size_t i = 0; i < n; ++i) {
        if (dst[i] == '\\') { ++i; continue; }
        if (dst[i] == '\t' || dst[i] == '\n' || dst[i] == '\r' || dst[i] == '\f') dst[i] = ' ';
    }
    return n;
}

/* Strips a trailing "!important" (case-insensitive, with optional whitespace before
 * '!' and between '!' and the keyword) from val, in place. Returns 1 if found. A '!'
 * that does not begin "!important" is left intact (the value will fail to interpret). */
int strip_important(char *val) {
    size_t len = strlen(val);
    for (size_t i = len; i-- > 0; ) {
        if (val[i] != '!') continue;
        const char *r = val + i + 1;
        while (*r == ' ' || *r == '\t') ++r;
        if (!csel_ci_eq(r, "important")) return 0;   /* a non-!important '!': leave as-is */
        size_t e = i;
        while (e > 0 && (val[e-1] == ' ' || val[e-1] == '\t')) --e;
        val[e] = '\0';
        return 1;
    }
    return 0;
}

/* --- Custom properties (--name: value): which declarations feed the table -----
 *
 * Deliberately simplified vs. real cascade-scoped custom properties: all collected
 * declarations feed one flat page-global table (css_vars). Collection, however, is
 * structure-aware (collect_custom_props_scoped, further below): only rules whose
 * enclosing @media blocks match the render context AND whose selector is
 * root-scoped (`:root`, `html`, `body`, the universal selector, a .class actually
 * present on <html>/<body>, or anything the caller's root matcher says matches
 * them) contribute -- an inactive theme palette (a dark palette under `.theme-night`
 * or `@media (prefers-color-scheme: dark)`) must never clobber the active one.
 * cvr_resolve then substitutes var() references when a declaration's value is
 * interpreted (parse_one_decl). */

/* True when name[0,len) appears as a whole space-separated token in list. */
static int scope_has_class(const char *list, const char *name, size_t len) {
    if (list == NULL || len == 0) return 0;
    const char *p = list;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t') ++p;
        const char *t = p;
        while (*p != '\0' && *p != ' ' && *p != '\t') ++p;
        if ((size_t)(p - t) == len && memcmp(t, name, len) == 0) return 1;
    }
    return 0;
}

/* True when the caller's root matcher (css_media.scope_match) says the selector
 * s[a,b) matches the document's <html> or <body>. This is what lets an attribute-
 * scoped palette (`[data-color-mode=dark][data-dark-theme=dark]`) apply exactly when
 * the real root carries it; the css module never sees the DOM, the caller answers
 * with the same matcher the cascade uses. No matcher, or a selector csel_parse
 * refuses: not root-scoped (fail safe). */
int has_double_dash(const char *p, size_t n) {
    for (const char *e = p + n; p + 1 < e; ++p) {
        p = (const char *)memchr(p, '-', (size_t)(e - p));
        if (p == NULL || p + 1 >= e) return 0;
        if (p[1] == '-') return 1;
    }
    return 0;
}

static int subject_may_be_root(const char *s, size_t a, size_t b, const char *root_scope) {
    size_t start = a;
    int depth = 0;
    char quote = 0;
    for (size_t i = a; i < b; ++i) {
        char c = s[i];
        if (quote) { if (c == quote) quote = 0; else if (c == '\\') ++i; continue; }
        if (c == '"' || c == '\'') { quote = c; continue; }
        if (c == '\\') { ++i; continue; }
        if (c == '[' || c == '(') { ++depth; continue; }
        if (c == ']' || c == ')') { if (depth > 0) --depth; continue; }
        if (depth == 0 && (c == ' ' || c == '\t' || c == '\n' || c == '\r' ||
                           c == '>' || c == '+' || c == '~'))
            start = i + 1;
    }
    if (start >= b) return 1;
    /* A class in the subject compound must be on <html> or <body> for it to match either. */
    depth = 0;
    for (size_t i = start; i < b; ++i) {
        char c = s[i];
        if (c == '[' || c == '(') ++depth;
        else if (c == ']' || c == ')') { if (depth > 0) --depth; }
        else if (c == '\\' || c == '"' || c == '\'') break;
        else if (c == '.' && depth == 0) {
            size_t j = i + 1;
            while (j < b && csel_ident_ch(s[j])) ++j;
            if (j > i + 1 && !scope_has_class(root_scope, s + i + 1, j - i - 1)) return 0;
            i = j - 1;
        }
    }
    char c0 = s[start];
    if (!((c0 >= 'a' && c0 <= 'z') || (c0 >= 'A' && c0 <= 'Z'))) return 1;
    size_t e = start;
    while (e < b && csel_ident_ch(s[e])) ++e;
    size_t n = e - start;
    if (n == 4) {
        const char *h = "html", *bd = "body";
        int is_h = 1, is_b = 1;
        for (size_t k = 0; k < 4; ++k) {
            char l = csel_lower_ch(s[start + k]);
            if (l != h[k]) is_h = 0;
            if (l != bd[k]) is_b = 0;
        }
        return is_h || is_b;
    }
    return 0;
}

int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,
                                 const char *root_scope) {
    if (m == NULL || m->scope_match == NULL) return 0;
    if (!subject_may_be_root(s, a, b, root_scope)) return 0;
    css_sel sel;
    memset(&sel, 0, sizeof sel);
    if (!csel_parse(s, a, b, &sel)) return 0;
    return m->scope_match(m->scope_ctx, &sel) != 0;
}

/* True when the selector s[a,b) is root-scoped: a single compound (no
 * combinators) made only of `:root`, `html`, `body`, `*` and/or `.class` parts
 * whose classes appear in root_scope (the space-separated class list of the
 * document's <html>/<body>). Anything else — an absent theme class, #id, [attr],
 * other pseudos, any descendant scope — is not document-wide: fail closed (a
 * skipped palette degrades to UA defaults, never to the wrong palette). */
int selector_is_root_scoped(const char *s, size_t a, size_t b,
                                   const char *root_scope) {
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\n' || s[a] == '\r')) ++a;
    while (b > a && (s[b-1] == ' ' || s[b-1] == '\t' || s[b-1] == '\n' || s[b-1] == '\r')) --b;
    if (a >= b) return 0;
    size_t i = a;
    while (i < b) {
        char c = s[i];
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r' ||
            c == '>' || c == '+' || c == '~')
            return 0;                       /* combinator: not document-wide */
        if (c == '*') { ++i; continue; }
        if (c == '.') {
            size_t j = i + 1;
            while (j < b && csel_ident_ch(s[j])) ++j;
            if (j == i + 1 || !scope_has_class(root_scope, s + i + 1, j - i - 1))
                return 0;
            i = j;
            continue;
        }
        if (c == ':') {
            static const char kw[4] = { 'r', 'o', 'o', 't' };
            if (i + 5 > b) return 0;
            for (int k = 0; k < 4; ++k)
                if (csel_lower_ch(s[i + 1 + k]) != kw[k]) return 0;
            if (i + 5 < b && csel_ident_ch(s[i + 5])) return 0;
            i += 5;
            continue;
        }
        if (csel_ident_ch(c)) {
            size_t j = i;
            char t[8];
            size_t k = 0;
            while (j < b && csel_ident_ch(s[j])) {
                if (k + 1 < sizeof t) t[k++] = csel_lower_ch(s[j]);
                ++j;
            }
            t[k] = '\0';
            if (strcmp(t, "html") != 0 && strcmp(t, "body") != 0) return 0;
            i = j;
            continue;
        }
        return 0;                           /* #id, [attr], anything unknown */
    }
    return 1;
}

/* Unitless ratio argument for scale()/scaleX()/scaleY(): a bare signed decimal
 * number (CSS's <number>, no unit), returned as a PERCENT of identity
 * (scale(1) -> 100), matching font_scale's percent convention. A unit suffix,
 * empty string or junk fails closed. */
static int parse_scale_pct(const char *s, int *out) {
    const char *p = s;
    int neg = 0;
    if (*p == '+') ++p;
    else if (*p == '-') { neg = 1; ++p; }
    double num;
    const char *end;
    if (!parse_num(p, &num, &end)) return 0;
    while (*end == ' ' || *end == '\t') ++end;
    if (*end != '\0') return 0;                /* unitless only */
    if (neg) num = -num;
    *out = css_round_clamp(num * 100.0, -CSS_LEN_MAX, CSS_LEN_MAX);
    return 1;
}

/**
 * <angle> in whole degrees (CSS Values 4 6.1).
 *
 * Contract: a number plus any of the four angle units, fractional allowed;
 * the slot stores whole degrees so the result rounds (rotate(.5turn) is 180,
 * rotate(1rad) is 57). A missing unit fails closed, as does junk. Not
 * normalized mod 360 (a static rotation of e.g. 720deg is visually identical
 * to 0deg once fed through cos/sin at paint time).
 */
static int parse_angle_deg(const char *s, int *out) {
    const char *p = s;
    int neg = 0;
    if (*p == '+') ++p;
    else if (*p == '-') { neg = 1; ++p; }
    double num;
    const char *end;
    if (!parse_num(p, &num, &end)) return 0;
    while (*end == ' ' || *end == '\t') ++end;
    double deg;
    if (csel_ci_eq(end, "deg")) deg = num;
    else if (csel_ci_eq(end, "grad")) deg = num * 0.9;
    else if (csel_ci_eq(end, "rad")) deg = num * (180.0 / 3.14159265358979323846);
    else if (csel_ci_eq(end, "turn")) deg = num * 360.0;
    /* A unitless ZERO is an angle in the transform functions (CSS Transforms 1:
     * `[ <angle> | <zero> ]`): `rotate(0)` is everywhere in reset sheets. */
    else if (end[0] == '\0' && num == 0.0) deg = 0.0;
    else return 0;
    if (neg) deg = -deg;
    *out = css_round_clamp(deg, -CSS_LEN_MAX, CSS_LEN_MAX);
    return 1;
}

/**
 * Right-multiply 2D affine matrices: out = l * r (r applies first).
 *
 * Contract: matrices are {a,b,c,d,e,f} with x' = a*x + c*y + e and
 * y' = b*x + d*y + f, the layout expand_transform's matrix() branch
 * decomposes. Pure arithmetic, no allocation, no I/O.
 */
void tr_mul(double out[6], const double l[6], const double r[6]) {
    double a = l[0] * r[0] + l[2] * r[1];
    double b = l[1] * r[0] + l[3] * r[1];
    double c = l[0] * r[2] + l[2] * r[3];
    double d = l[1] * r[2] + l[3] * r[3];
    double e = l[0] * r[4] + l[2] * r[5] + l[4];
    double f = l[1] * r[4] + l[3] * r[5] + l[5];
    out[0] = a; out[1] = b; out[2] = c; out[3] = d; out[4] = e; out[5] = f;
}

/**
 * QR-decompose an affine matrix into whole px/percent/degree slots.
 *
 * Contract: the matrix() branch's math, shared so the single-function and
 * list paths cannot disagree. Skew lands on skx only (the decomposition
 * convention: a shear pair has a family of factorizations and this one pins
 * sky to zero); skewY inside a multi-function list is therefore approximated
 * and documented as such in expand_transform_list. Returns 0 when singular
 * (zero first column or zero determinant): the caller falls back or fails.
 */
int tr_decompose(const double m[6], int *tx, int *ty, int *rot,
                        int *sx, int *sy, int *skx) {
    double r11 = hypot(m[0], m[1]);
    double det = m[0] * m[3] - m[1] * m[2];
    if (r11 < 1e-9 || det == 0.0) return 0;
    const double rad2deg = 180.0 / 3.14159265358979323846;
    double r12 = (m[0] * m[2] + m[1] * m[3]) / r11;
    *tx = css_round_clamp(m[4], -CSS_LEN_MAX, CSS_LEN_MAX);
    *ty = css_round_clamp(m[5], -CSS_LEN_MAX, CSS_LEN_MAX);
    *rot = css_round_clamp(atan2(m[1], m[0]) * rad2deg, -CSS_LEN_MAX, CSS_LEN_MAX);
    *sx = css_round_clamp(r11 * 100.0, -CSS_LEN_MAX, CSS_LEN_MAX);
    *sy = css_round_clamp(det / r11 * 100.0, -CSS_LEN_MAX, CSS_LEN_MAX);
    *skx = css_round_clamp(atan(r12 / r11) * rad2deg, -CSS_LEN_MAX, CSS_LEN_MAX);
    return 1;
}

/**
 * Parse matrix(a,b,c,d,e,f): six comma-separated unitless numbers.
 *
 * Contract: the matrix() branch's argument grammar, shared with the list
 * path. Comma count must be exactly five; each argument is a bare signed
 * decimal. Anything else fails closed.
 */
static int parse_numlist(const char *p, size_t argn, double *m6, int count) {
    size_t k = 0;
    for (int arg = 0; arg < count; ++arg) {
        char tok[CSS_VAL_TOK_MAX];
        size_t stop = argn;
        for (size_t q = k; q < argn; ++q) {
            if (p[q] == ',') { stop = q; break; }
        }
        if ((arg < count - 1) != (stop < argn)) return 0;
        if (copy_trim(p, k, stop, tok, sizeof tok) == (size_t)-1 || tok[0] == '\0')
            return 0;
        const char *tp = tok;
        int neg = 0;
        if (*tp == '+') ++tp;
        else if (*tp == '-') { neg = 1; ++tp; }
        const char *tend;
        if (!parse_num(tp, &m6[arg], &tend) || *tend != '\0') return 0;
        if (neg) m6[arg] = -m6[arg];
        k = stop + 1;
    }
    return 1;
}

static int parse_matrix6(const char *p, size_t argn, double m6[6]) {
    return parse_numlist(p, argn, m6, 6);
}

/**
 * Split a top-level comma list honouring paren depth.
 *
 * Contract: calc()/min()/max() nest commas that must not split arguments, so
 * the scan tracks depth and only cuts at depth zero. Writes at most max spans
 * as [starts[i], stops[i]) offsets into s; returns the span count, or -1 when
 * more than max spans appear. Empty spans are kept (the caller's per-kind
 * validation rejects them), so a trailing comma fails closed downstream.
 */
static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,
                          int max) {
    int cnt = 0;
    size_t i = 0;
    while (i < n) {
        while (i < n && (s[i] == ' ' || s[i] == '\t')) ++i;
        if (i >= n) break;
        if (cnt >= max) return -1;
        starts[cnt] = i;
        int depth = 0;
        while (i < n && (depth > 0 || s[i] != ',')) {
            if (s[i] == '(') ++depth;
            else if (s[i] == ')') --depth;
            ++i;
        }
        stops[cnt] = i;
        ++cnt;
        if (i < n && s[i] == ',') ++i;
    }
    return cnt;
}

/**
 * transform FUNCTION LIST (CSS Transforms 1 3).
 *
 * Contract: space-separated functions apply in order and compose into one
 * affine matrix, QR-decomposed into the seven slots (shared with matrix()).
 * Only slots a function of the list specifies are emitted, so a list never
 * invents a phantom axis (translateX stays single-axis, like the legacy
 * single path); translate percent halves ride as ever, both halves always.
 * translate3d()/translateZ() flatten to their 2D projection (a 2D engine
 * renders z as nothing, which is what the projection says), with the z
 * argument still validated as a length. Skew angles accumulate outside the
 * matrix: the painter applies shear innermost in a fixed order, so list-order
 * shear has no exact slot form, and the accumulator is exactly as correct as
 * any choice under that painter. A bare translateZ() list, and rotateX(0) /
 * rotateY(0), are the identity projection: they emit tx = 0 (both halves, like
 * every emitter) instead of failing closed, because Firefox DOES build a
 * stacking context for them and the ubiquitous `translateZ(0)` GPU-layer hack
 * must not lose its context. Unknown functions, bad arguments, more than
 * TR_LIST_MAX functions, a NONZERO rotateX/rotateY (edge-on foreshortening has
 * no 2D form), or a singular coupled matrix reject the WHOLE declaration --
 * fail closed, never a half-applied transform.
 */
static int expand_transform_list(const char *val, css_decl *dst, int cap) {
    double m[6] = { 1.0, 0.0, 0.0, 1.0, 0.0, 0.0 };
    int txp = 0, typ = 0;
    int acc_skx = 0, acc_sky = 0;
    double rel[2][2] = { { 0.0, 0.0 }, { 0.0, 0.0 } };    /* the offset's em and lh parts, thousandths */
    unsigned spec = 0u;
    int any2d = 0, seentr = 0, seenz = 0;
    const char *p = val;
    int nfns = 0;
    const double pi = 3.14159265358979323846;
    for (;;) {
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0') break;
        if (++nfns > TR_LIST_MAX) return 0;
        char name[16];
        size_t nl = 0;
        while ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') ||
               (*p >= '0' && *p <= '9')) {
            if (nl + 1 >= sizeof name) return 0;
            name[nl++] = csel_lower_ch(*p++);
        }
        name[nl] = '\0';
        while (*p == ' ' || *p == '\t') ++p;
        if (*p != '(') return 0;
        ++p;
        const char *ab = p;
        int depth = 1;
        while (*p != '\0' && depth > 0) {
            if (*p == '(') ++depth;
            else if (*p == ')') --depth;
            ++p;
        }
        if (depth != 0) return 0;
        size_t argn = (size_t)(p - 1 - ab);
        double f[6] = { 1.0, 0.0, 0.0, 1.0, 0.0, 0.0 };
        size_t starts[3], stops[3];
        char a[CSS_VAL_TOK_MAX], b[CSS_VAL_TOK_MAX], c[CSS_VAL_TOK_MAX];
        const char *fx = NULL, *fy = NULL;
        b[0] = '\0';
        /* 3D functions whose projection onto the z=0 plane under the identity
         * camera is exactly a 2D function (Transforms 2 section 12): rotateZ is
         * rotate, scale3d drops its z factor, rotate3d about the z axis is rotate,
         * scaleZ/perspective leave a flat box unchanged, and a matrix3d whose z
         * row/column are the identity is its 2D matrix. Anything else still
         * fails closed: a real tilt has no 2D form. */
        if (strcmp(name, "rotatez") == 0) memcpy(name, "rotate", 7);
        if (strcmp(name, "scale3d") == 0) {
            double s3[3];
            if (!parse_numlist(ab, argn, s3, 3)) return 0;
            f[0] = s3[0];
            f[3] = s3[1];
            spec |= SPEC_SX | SPEC_SY;
            any2d = 1;
        } else if (strcmp(name, "scalez") == 0 || strcmp(name, "perspective") == 0) {
            if (split_top_args(ab, argn, starts, stops, 3) != 1) return 0;
            seenz = 1;
        } else if (strcmp(name, "rotate3d") == 0) {
            size_t cm = argn;
            int commas = 0;
            for (size_t q = 0; q < argn; ++q)
                if (ab[q] == ',' && ++commas == 3) { cm = q; break; }
            double ax[3];
            if (commas != 3 || !parse_numlist(ab, cm, ax, 3)) return 0;
            if (copy_trim(ab, cm + 1, argn, a, sizeof a) == (size_t)-1 || a[0] == '\0')
                return 0;
            int deg;
            if (!parse_angle_deg(a, &deg)) return 0;
            if (deg != 0) {
                if (ax[0] != 0.0 || ax[1] != 0.0 || ax[2] == 0.0) return 0;
                if (ax[2] < 0.0) deg = -deg;
                double r = (double)deg * pi / 180.0;
                f[0] = cos(r); f[1] = sin(r); f[2] = -sin(r); f[3] = cos(r);
                spec |= SPEC_ROT;
                any2d = 1;
            } else {
                seenz = 1;
            }
        } else if (strcmp(name, "matrix3d") == 0) {
            double q[16];
            if (!parse_numlist(ab, argn, q, 16)) return 0;
            if (q[2] != 0.0 || q[3] != 0.0 || q[6] != 0.0 || q[7] != 0.0 ||
                q[8] != 0.0 || q[9] != 0.0 || q[10] != 1.0 || q[11] != 0.0 ||
                q[14] != 0.0 || q[15] != 1.0)
                return 0;
            f[0] = q[0]; f[1] = q[1]; f[2] = q[4]; f[3] = q[5]; f[4] = q[12]; f[5] = q[13];
            spec |= SPEC_ALL7;
            any2d = 1;
        } else if (strcmp(name, "translatex") == 0 || strcmp(name, "translatey") == 0) {
            if (split_top_args(ab, argn, starts, stops, 3) != 1) return 0;
            if (copy_trim(ab, starts[0], stops[0], a, sizeof a) == (size_t)-1 ||
                a[0] == '\0')
                return 0;
            int px, pm;
            if (!interp_lp(a, 0, 1, &px, &pm)) return 0;
            if (name[9] == 'x') fx = a;
            else fy = a;
            if (name[9] == 'x') { f[4] = (double)px; txp += pm; spec |= SPEC_TX; }
            else { f[5] = (double)px; typ += pm; spec |= SPEC_TY; }
            seentr = 1;
            any2d = 1;
        } else if (strcmp(name, "translate") == 0) {
            int nargs = split_top_args(ab, argn, starts, stops, 3);
            if (nargs < 1 || nargs > 2) return 0;
            if (copy_trim(ab, starts[0], stops[0], a, sizeof a) == (size_t)-1 ||
                a[0] == '\0')
                return 0;
            int px, pm, qx = 0, qm = 0;
            if (!interp_lp(a, 0, 1, &px, &pm)) return 0;
            if (nargs == 2) {
                if (copy_trim(ab, starts[1], stops[1], b, sizeof b) == (size_t)-1 ||
                    b[0] == '\0')
                    return 0;
                if (!interp_lp(b, 0, 1, &qx, &qm)) return 0;
            }
            f[4] = (double)px;
            f[5] = (double)qx;
            fx = a;
            if (b[0] != '\0') fy = b;
            txp += pm;
            typ += qm;
            spec |= SPEC_TX | SPEC_TY;
            seentr = 1;
            any2d = 1;
        } else if (strcmp(name, "translate3d") == 0) {
            if (split_top_args(ab, argn, starts, stops, 3) != 3) return 0;
            if (copy_trim(ab, starts[0], stops[0], a, sizeof a) == (size_t)-1 ||
                a[0] == '\0')
                return 0;
            if (copy_trim(ab, starts[1], stops[1], b, sizeof b) == (size_t)-1 ||
                b[0] == '\0')
                return 0;
            if (copy_trim(ab, starts[2], stops[2], c, sizeof c) == (size_t)-1 ||
                c[0] == '\0')
                return 0;
            int px, pm, qx, qm, zd, zm;
            if (!interp_lp(a, 0, 1, &px, &pm)) return 0;
            if (!interp_lp(b, 0, 1, &qx, &qm)) return 0;
            if (!interp_lp(c, 0, 0, &zd, &zm)) return 0;
            f[4] = (double)px;
            f[5] = (double)qx;
            fx = a;
            if (b[0] != '\0') fy = b;
            txp += pm;
            typ += qm;
            spec |= SPEC_TX | SPEC_TY;
            seentr = 1;
            any2d = 1;
        } else if (strcmp(name, "translatez") == 0) {
            if (split_top_args(ab, argn, starts, stops, 3) != 1) return 0;
            if (copy_trim(ab, starts[0], stops[0], a, sizeof a) == (size_t)-1 ||
                a[0] == '\0')
                return 0;
            int zd, zm;
            if (!interp_lp(a, 0, 0, &zd, &zm)) return 0;
            seenz = 1;   /* identity projection (see contract): context, no shift */
        } else if (strcmp(name, "rotatex") == 0 || strcmp(name, "rotatey") == 0) {
            if (split_top_args(ab, argn, starts, stops, 3) != 1) return 0;
            if (copy_trim(ab, starts[0], stops[0], a, sizeof a) == (size_t)-1 ||
                a[0] == '\0')
                return 0;
            int deg;
            if (!parse_angle_deg(a, &deg)) return 0;
            /* Without perspective a tilt projects onto the page as a scale of the other axis
             * (Transforms 2 section 12). Past 90 degrees the back faces the viewer: its mirror
             * image needs backface-visibility and preserve-3d, so it stays the identity, which
             * still replaces a weaker rule's transform. */
            double face = cos((double)deg * pi / 180.0);
            if (deg != 0 && face > -1e-6) {
                f[name[6] == 'x' ? 3 : 0] = (face < 1e-6) ? 0.0 : face;
                spec |= (name[6] == 'x') ? SPEC_SY : SPEC_SX;
                any2d = 1;
            }
            seenz = 1;
        } else if (strcmp(name, "scalex") == 0 || strcmp(name, "scaley") == 0) {
            if (split_top_args(ab, argn, starts, stops, 3) != 1) return 0;
            if (copy_trim(ab, starts[0], stops[0], a, sizeof a) == (size_t)-1 ||
                a[0] == '\0')
                return 0;
            int v;
            if (!parse_scale_pct(a, &v)) return 0;
            if (name[5] == 'x') { f[0] = (double)v / 100.0; spec |= SPEC_SX; }
            else { f[3] = (double)v / 100.0; spec |= SPEC_SY; }
            any2d = 1;
        } else if (strcmp(name, "scale") == 0) {
            int nargs = split_top_args(ab, argn, starts, stops, 3);
            if (nargs < 1 || nargs > 2) return 0;
            if (copy_trim(ab, starts[0], stops[0], a, sizeof a) == (size_t)-1 ||
                a[0] == '\0')
                return 0;
            int vx, vy;
            if (!parse_scale_pct(a, &vx)) return 0;
            vy = vx;
            if (nargs == 2) {
                if (copy_trim(ab, starts[1], stops[1], b, sizeof b) == (size_t)-1 ||
                    b[0] == '\0')
                    return 0;
                if (!parse_scale_pct(b, &vy)) return 0;
            }
            f[0] = (double)vx / 100.0;
            f[3] = (double)vy / 100.0;
            spec |= SPEC_SX | SPEC_SY;
            any2d = 1;
        } else if (strcmp(name, "rotate") == 0) {
            if (split_top_args(ab, argn, starts, stops, 3) != 1) return 0;
            if (copy_trim(ab, starts[0], stops[0], a, sizeof a) == (size_t)-1 ||
                a[0] == '\0')
                return 0;
            int deg;
            if (!parse_angle_deg(a, &deg)) return 0;
            double r = (double)deg * pi / 180.0;
            f[0] = cos(r);
            f[1] = sin(r);
            f[2] = -sin(r);
            f[3] = cos(r);
            spec |= SPEC_ROT;
            any2d = 1;
        } else if (strcmp(name, "skewx") == 0 || strcmp(name, "skewy") == 0) {
            if (split_top_args(ab, argn, starts, stops, 3) != 1) return 0;
            if (copy_trim(ab, starts[0], stops[0], a, sizeof a) == (size_t)-1 ||
                a[0] == '\0')
                return 0;
            int deg;
            if (!parse_angle_deg(a, &deg)) return 0;
            if (name[4] == 'x') { acc_skx += deg; spec |= SPEC_SKX; }
            else { acc_sky += deg; spec |= SPEC_SKY; }
            any2d = 1;
        } else if (strcmp(name, "skew") == 0) {
            int nargs = split_top_args(ab, argn, starts, stops, 3);
            if (nargs < 1 || nargs > 2) return 0;
            if (copy_trim(ab, starts[0], stops[0], a, sizeof a) == (size_t)-1 ||
                a[0] == '\0')
                return 0;
            int ax, ay = 0;
            if (!parse_angle_deg(a, &ax)) return 0;
            if (nargs == 2) {
                if (copy_trim(ab, starts[1], stops[1], b, sizeof b) == (size_t)-1 ||
                    b[0] == '\0')
                    return 0;
                if (!parse_angle_deg(b, &ay)) return 0;
            }
            acc_skx += ax;
            acc_sky += ay;
            spec |= SPEC_SKX | SPEC_SKY;
            any2d = 1;
        } else if (strcmp(name, "matrix") == 0) {
            if (!parse_matrix6(ab, argn, f)) return 0;
            spec |= SPEC_ALL7;
            any2d = 1;
        } else {
            return 0;
        }
        double d[2][2] = { { fx ? cb_value_em_milli(fx) : 0, fy ? cb_value_em_milli(fy) : 0 },
                           { fx ? cb_value_lh_milli(fx) : 0, fy ? cb_value_lh_milli(fy) : 0 } };
        for (int k = 0; k < 2; ++k) {      /* a later translate moves along the axes made so far */
            rel[k][0] += m[0] * d[k][0] + m[2] * d[k][1];
            rel[k][1] += m[1] * d[k][0] + m[3] * d[k][1];
        }
        double acc[6];
        tr_mul(acc, m, f);
        m[0] = acc[0]; m[1] = acc[1]; m[2] = acc[2];
        m[3] = acc[3]; m[4] = acc[4]; m[5] = acc[5];
    }
    if (!any2d && txp == 0 && typ == 0) {
        if (!seenz) return 0;
        /* Identity projection (translateZ/rotateX(0)/rotateY(0) alone): claim
         * the tx slot at 0 with both halves, so the box still forms the
         * stacking context Firefox builds for it. */
        spec |= SPEC_TX;
        seentr = 1;
    }
    int tx, ty, rot, sx, sy, dskx;
    if (tr_decompose(m, &tx, &ty, &rot, &sx, &sy, &dskx)) {
    } else if (m[1] == 0.0 && m[2] == 0.0) {
        tx = css_round_clamp(m[4], -CSS_LEN_MAX, CSS_LEN_MAX);
        ty = css_round_clamp(m[5], -CSS_LEN_MAX, CSS_LEN_MAX);
        rot = 0;
        dskx = 0;
        sx = css_round_clamp(m[0] * 100.0, -CSS_LEN_MAX, CSS_LEN_MAX);
        sy = css_round_clamp(m[3] * 100.0, -CSS_LEN_MAX, CSS_LEN_MAX);
    } else {
        return 0;
    }
    if (txp > CSS_PCT_MAX) txp = CSS_PCT_MAX;
    if (txp < -CSS_PCT_MAX) txp = -CSS_PCT_MAX;
    if (typ > CSS_PCT_MAX) typ = CSS_PCT_MAX;
    if (typ < -CSS_PCT_MAX) typ = -CSS_PCT_MAX;
    int skx = css_round_clamp((double)dskx + (double)acc_skx, -CSS_LEN_MAX, CSS_LEN_MAX);
    int sky = css_round_clamp((double)acc_sky, -CSS_LEN_MAX, CSS_LEN_MAX);
    int need = (seentr ? 2 : 0);
    if (spec & SPEC_TX) ++need;
    if (spec & SPEC_TY) ++need;
    if (spec & SPEC_SX) ++need;
    if (spec & SPEC_SY) ++need;
    if (spec & SPEC_ROT) ++need;
    if (spec & SPEC_SKX) ++need;
    if (spec & SPEC_SKY) ++need;
    if (cap < need) return 0;
    int n = 0;
    if (spec & SPEC_TX) {
        dst[n].prop = P_TRANSFORM_TX;
        dst[n].ival = (txp != 0 && tx == 0) ? CSS_LEN_UNSET : tx;
        dst[n].emil = css_round_clamp(rel[0][0], -CSS_EM_MILLI_MAX, CSS_EM_MILLI_MAX);
        dst[n].lhil = css_round_clamp(rel[1][0], -CSS_EM_MILLI_MAX, CSS_EM_MILLI_MAX);
        ++n;
    }
    if (spec & SPEC_TY) {
        dst[n].prop = P_TRANSFORM_TY;
        dst[n].ival = (typ != 0 && ty == 0) ? CSS_LEN_UNSET : ty;
        dst[n].emil = css_round_clamp(rel[0][1], -CSS_EM_MILLI_MAX, CSS_EM_MILLI_MAX);
        dst[n].lhil = css_round_clamp(rel[1][1], -CSS_EM_MILLI_MAX, CSS_EM_MILLI_MAX);
        ++n;
    }
    if (spec & SPEC_ROT) { dst[n].prop = P_TRANSFORM_ROTATE; dst[n].ival = rot; ++n; }
    if (spec & SPEC_SX) { dst[n].prop = P_TRANSFORM_SX; dst[n].ival = sx; ++n; }
    if (spec & SPEC_SY) { dst[n].prop = P_TRANSFORM_SY; dst[n].ival = sy; ++n; }
    if (spec & SPEC_SKX) { dst[n].prop = P_TRANSFORM_SKX; dst[n].ival = skx; ++n; }
    if (spec & SPEC_SKY) { dst[n].prop = P_TRANSFORM_SKY; dst[n].ival = sky; ++n; }
    if (seentr) {
        dst[n].prop = P_PCT_FIRST + CSS_PCT_TRANSLATE_X; dst[n].ival = txp; ++n;
        dst[n].prop = P_PCT_FIRST + CSS_PCT_TRANSLATE_Y; dst[n].ival = typ; ++n;
    }
    return n;
}

/* The part of an offset that follows the element's font-size and line-height, for the cascade. */
static void font_part(css_decl *d, const char *v) {
    d->emil = cb_value_em_milli(v);
    d->lhil = cb_value_lh_milli(v);
}

/* transform (M1.2 translate; M1.2b adds scale/rotate): translate()/
 * translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %,
 * viewport units and bare non-calc numbers all fail closed, same as any other
 * box-model length here); scale()/scaleX()/scaleY() unitless ratios via
 * parse_scale_pct; rotate()/skew()/skewX()/skewY() <angle> values via
 * parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to
 * whole degrees); matrix(a,b,c,d,e,f) QR-decomposed at parse time into ALL
 * seven slots (M1.2c; singular matrices fail closed). Space-separated function
 * LISTS compose in order through expand_transform_list (CSS Transforms 1 3);
 * translate3d()/translateZ() flatten to their 2D projection; a bare
 * translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking
 * context Firefox builds); rotateZ() aliases rotate(). Any other
 * transform function (perspective/rotate3d/...), or unparseable syntax,
 * rejects the WHOLE declaration (no decl emitted -> cascades
 * as unset, byte-identical to a page that never declared transform at all --
 * fail closed, never a half-applied transform). Transformed hit-testing
 * (click, cursor, overflow-clip ancestor resolution) stays out of scope -- the
 * painter (gui/browser_ui.c box_transform_matrix) applies the real affine
 * transform, but hit-testing still resolves against the UNTRANSFORMED layout
 * rect, same documented limit as M1.2 translate. "none" is not special-cased
 * -- it simply fails every function-name match below and emits nothing, same
 * net effect (unset). */
int expand_transform_functions(const char *val, css_decl *dst, int cap) {
    if (cap < 2) return 0;
    const char *p = val;
    while (*p == ' ' || *p == '\t') ++p;

    enum { TR_X, TR_Y, TR_BOTH, TR_3D, TR_Z, SC_X, SC_Y, SC_BOTH, ROTATE,
           SK_X, SK_Y, SK_BOTH, MATRIX, RX, RY } kind;
    if (csel_span_eq(p, "translatex(", 11, 1))      { kind = TR_X;    p += 11; }
    else if (csel_span_eq(p, "translatey(", 11, 1)) { kind = TR_Y;    p += 11; }
    else if (csel_span_eq(p, "translate(", 10, 1))  { kind = TR_BOTH; p += 10; }
    else if (csel_span_eq(p, "translate3d(", 12, 1)) { kind = TR_3D;   p += 12; }
    else if (csel_span_eq(p, "translatez(", 11, 1)) { kind = TR_Z;    p += 11; }
    else if (csel_span_eq(p, "scalex(", 7, 1))      { kind = SC_X;    p += 7; }
    else if (csel_span_eq(p, "scaley(", 7, 1))      { kind = SC_Y;    p += 7; }
    else if (csel_span_eq(p, "scale(", 6, 1))       { kind = SC_BOTH; p += 6; }
    else if (csel_span_eq(p, "rotate(", 7, 1))      { kind = ROTATE;  p += 7; }
    /* rotateZ() IS rotate() in 2D (same angle grammar); rotateX()/rotateY()
     * take the list path, which accepts only the identity angle (spec/css.md). */
    else if (csel_span_eq(p, "rotatez(", 8, 1))     { kind = ROTATE;  p += 8; }
    else if (csel_span_eq(p, "rotatex(", 8, 1))     { kind = RX;      p += 8; }
    else if (csel_span_eq(p, "rotatey(", 8, 1))     { kind = RY;      p += 8; }
    else if (csel_span_eq(p, "skewx(", 6, 1))       { kind = SK_X;    p += 6; }
    else if (csel_span_eq(p, "skewy(", 6, 1))       { kind = SK_Y;    p += 6; }
    else if (csel_span_eq(p, "skew(", 5, 1))        { kind = SK_BOTH; p += 5; }
    else if (csel_span_eq(p, "matrix(", 7, 1))      { kind = MATRIX;  p += 7; }
    else if (csel_span_eq(p, "scale3d(", 8, 1) || csel_span_eq(p, "scalez(", 7, 1) ||
             csel_span_eq(p, "rotate3d(", 9, 1) || csel_span_eq(p, "matrix3d(", 9, 1) ||
             csel_span_eq(p, "perspective(", 12, 1))
        return expand_transform_list(val, dst, cap);
    else return 0;

    size_t n = strlen(p);
    size_t j = 0;
    int depth = 1;
    while (j < n && depth > 0) {
        if (p[j] == '(') ++depth;
        else if (p[j] == ')') --depth;
        ++j;
    }
    if (depth != 0) return 0;                 /* unbalanced parens */
    size_t argn = j - 1;                       /* [0, argn) is the arg list */
    const char *rest = p + j;
    while (*rest == ' ' || *rest == '\t') ++rest;
    /* A second function, or a 3D spelling, takes the list path: single
     * legacy functions continue below exactly as before. */
    if (kind == TR_3D || kind == TR_Z || kind == RX || kind == RY || *rest != '\0')
        return expand_transform_list(val, dst, cap);

    if (kind == MATRIX) {
        /* matrix(a,b,c,d,e,f) (M1.2c): six comma-separated unitless numbers,
         * QR-decomposed into the seven independent slots at the resolution each
         * slot already has (whole degrees / whole percent / whole px -- same
         * convention as rotate()'s whole-degree grammar; the precision loss is
         * documented in spec/compositor.md). A matrix() is a COMPLETE transform,
         * so all seven slots are emitted (a slot it "overwrites" is exactly the
         * cascade semantics of a full matrix). Singular (det == 0 or zero first
         * column) fails closed. */
        if (cap < 7) return 0;
        double m6[6];
        if (!parse_matrix6(p, argn, m6)) return 0;
        int mtx, mty, mrot, msx, msy, mskx;
        if (!tr_decompose(m6, &mtx, &mty, &mrot, &msx, &msy, &mskx)) return 0;
        dst[0].prop = P_TRANSFORM_TX;     dst[0].ival = mtx;
        dst[1].prop = P_TRANSFORM_TY;     dst[1].ival = mty;
        dst[2].prop = P_TRANSFORM_ROTATE; dst[2].ival = mrot;
        dst[3].prop = P_TRANSFORM_SX;     dst[3].ival = msx;
        dst[4].prop = P_TRANSFORM_SY;     dst[4].ival = msy;
        dst[5].prop = P_TRANSFORM_SKX;    dst[5].ival = mskx;
        dst[6].prop = P_TRANSFORM_SKY;    dst[6].ival = 0;
        return 7;
    }

    size_t comma = argn;
    for (size_t k = 0; k < argn; ++k) {
        if (p[k] == ',') { comma = k; break; }
    }
    int has_second = comma < argn;

    char a[CSS_VAL_TOK_MAX], b[CSS_VAL_TOK_MAX];
    if (copy_trim(p, 0, comma, a, sizeof a) == (size_t)-1 || a[0] == '\0') return 0;
    if (has_second &&
        (copy_trim(p, comma + 1, argn, b, sizeof b) == (size_t)-1 || b[0] == '\0'))
        return 0;

    if (kind == ROTATE) {
        int deg;
        if (has_second || !parse_angle_deg(a, &deg)) return 0;
        dst[0].prop = P_TRANSFORM_ROTATE; dst[0].ival = deg;
        return 1;
    }

    if (kind == SK_X) {
        int deg;
        if (has_second || !parse_angle_deg(a, &deg)) return 0;
        dst[0].prop = P_TRANSFORM_SKX; dst[0].ival = deg;
        return 1;
    }
    if (kind == SK_Y) {
        int deg;
        if (has_second || !parse_angle_deg(a, &deg)) return 0;
        dst[0].prop = P_TRANSFORM_SKY; dst[0].ival = deg;
        return 1;
    }
    if (kind == SK_BOTH) {
        /* skew(ax) means skew(ax, 0) -- like translate(x), both slots emitted. */
        int ax, ay = 0;
        if (!parse_angle_deg(a, &ax)) return 0;
        if (has_second && !parse_angle_deg(b, &ay)) return 0;
        dst[0].prop = P_TRANSFORM_SKX; dst[0].ival = ax;
        dst[1].prop = P_TRANSFORM_SKY; dst[1].ival = ay;
        return 2;
    }

    if (kind == SC_X) {
        int sx;
        if (has_second || !parse_scale_pct(a, &sx)) return 0;
        dst[0].prop = P_TRANSFORM_SX; dst[0].ival = sx;
        return 1;
    }
    if (kind == SC_Y) {
        int sy;
        if (has_second || !parse_scale_pct(a, &sy)) return 0;
        dst[0].prop = P_TRANSFORM_SY; dst[0].ival = sy;
        return 1;
    }
    if (kind == SC_BOTH) {
        /* scale(sx) means scale(sx, sx) -- unlike translate(), the missing axis
         * MIRRORS the first argument, not an identity default. */
        int sx, sy;
        if (!parse_scale_pct(a, &sx)) return 0;
        sy = sx;
        if (has_second && !parse_scale_pct(b, &sy)) return 0;
        dst[0].prop = P_TRANSFORM_SX; dst[0].ival = sx;
        dst[1].prop = P_TRANSFORM_SY; dst[1].ival = sy;
        return 2;
    }

    /* Emit only the axis/axes this function actually specifies: translateX/Y are
     * single-axis (the OTHER axis must stay CSS_LEN_UNSET, not become an implicit
     * 0 -- a `<div>` with only translateX() must not also pick up a phantom
     * translateY(0) declaration that shadows a separately-cascaded translateY).
     * translate(x) alone DOES mean translate(x, 0) per spec, so TR_BOTH always
     * emits both slots. */
    int tx, ty, txp, typ;
    if (kind == TR_X) {
        if (has_second || !interp_lp(a, 0, 1, &tx, &txp)) return 0;
        if (cap < 2) return 0;
        dst[0].prop = P_TRANSFORM_TX; dst[0].ival = (txp != 0 && tx == 0) ? CSS_LEN_UNSET : tx;
        font_part(&dst[0], a);
        dst[1].prop = P_PCT_FIRST + CSS_PCT_TRANSLATE_X; dst[1].ival = txp;
        return 2;
    }
    if (kind == TR_Y) {
        if (has_second || !interp_lp(a, 0, 1, &ty, &typ)) return 0;
        if (cap < 2) return 0;
        dst[0].prop = P_TRANSFORM_TY; dst[0].ival = (typ != 0 && ty == 0) ? CSS_LEN_UNSET : ty;
        font_part(&dst[0], a);
        dst[1].prop = P_PCT_FIRST + CSS_PCT_TRANSLATE_Y; dst[1].ival = typ;
        return 2;
    }
    ty = 0; typ = 0;
    if (!interp_lp(a, 0, 1, &tx, &txp)) return 0;
    if (has_second && !interp_lp(b, 0, 1, &ty, &typ)) return 0;
    if (cap < 4) return 0;
    dst[0].prop = P_TRANSFORM_TX; dst[0].ival = (txp != 0 && tx == 0) ? CSS_LEN_UNSET : tx;
    dst[1].prop = P_TRANSFORM_TY; dst[1].ival = (typ != 0 && ty == 0) ? CSS_LEN_UNSET : ty;
    font_part(&dst[0], a);
    if (has_second) font_part(&dst[1], b);
    dst[2].prop = P_PCT_FIRST + CSS_PCT_TRANSLATE_X; dst[2].ival = txp;
    dst[3].prop = P_PCT_FIRST + CSS_PCT_TRANSLATE_Y; dst[3].ival = typ;
    return 4;
}

/* One transform-origin component: keyword (axis-checked), a percent, or a
 * bare zero. axis: 0 = x (left/right valid), 1 = y (top/bottom valid).
 * Percents clamp to [-1000, 1000] (values outside [0,100] are legal CSS, e.g.
 * "150%"). A unitless zero is 0px, and 0px of any box edge is 0% of it, so it
 * maps to 0; any other unitless number is not a length and fails closed. */
static int origin_component(const char *tok, int axis, int *out) {
    if (csel_ci_eq(tok, "center"))                { *out = 50;  return 1; }
    if (axis == 0 && csel_ci_eq(tok, "left"))     { *out = 0;   return 1; }
    if (axis == 0 && csel_ci_eq(tok, "right"))    { *out = 100; return 1; }
    if (axis == 1 && csel_ci_eq(tok, "top"))      { *out = 0;   return 1; }
    if (axis == 1 && csel_ci_eq(tok, "bottom"))   { *out = 100; return 1; }
    double num;
    const char *end;
    if (parse_num(tok, &num, &end) && end[0] == '%' && end[1] == '\0') {
        *out = css_round_clamp(num, -1000, 1000);
        return 1;
    }
    const char *q = tok;
    if (*q == '+' || *q == '-') ++q;
    if (parse_num(q, &num, &end) && *end == '\0' && num == 0.0) {
        *out = 0;
        return 1;
    }
    return 0;
}

/* transform-origin (M1.2c): 1-2 values; keywords and percents only (px lengths
 * fail closed -- the parser has no box size to resolve them against). One value
 * names the x axis (y = 50% center) unless it is a y-only keyword. Two keyword
 * values may come in either order ("bottom left" == "left bottom"), per CSS.
 * Emits both percent slots; unset downstream means the CSS default 50% 50%. */
int expand_transform_origin(const char *val, css_decl *dst, int cap) {
    if (cap < 2) return 0;
    char a[CSS_VAL_TOK_MAX], b[CSS_VAL_TOK_MAX], extra[CSS_VAL_TOK_MAX];
    const char *p = val;
    if (!next_ws_token(&p, a, sizeof a)) return 0;
    int has_b = next_ws_token(&p, b, sizeof b);
    if (has_b && next_ws_token(&p, extra, sizeof extra)) return 0;
    int ox, oy;
    if (!has_b) {
        if (csel_ci_eq(a, "top") || csel_ci_eq(a, "bottom")) {
            ox = 50;
            if (!origin_component(a, 1, &oy)) return 0;
        } else {
            oy = 50;
            if (!origin_component(a, 0, &ox)) return 0;
        }
    } else {
        const char *xa = a, *ya = b;
        if (csel_ci_eq(a, "top") || csel_ci_eq(a, "bottom") ||
            csel_ci_eq(b, "left") || csel_ci_eq(b, "right")) { xa = b; ya = a; }
        if (!origin_component(xa, 0, &ox)) return 0;
        if (!origin_component(ya, 1, &oy)) return 0;
    }
    dst[0].prop = P_TRANSFORM_OX; dst[0].ival = ox;
    dst[1].prop = P_TRANSFORM_OY; dst[1].ival = oy;
    return 2;
}

/* gap / grid-gap (2026-07-10): one value keeps the pre-existing semantics (both
 * axes; row-gap stays unset and falls back to gap downstream), two values are
 * `<row> <col>` (row feeds row-gap, col feeds gap). column-gap stays a
 * single-value longhand in the dispatch below. */
int expand_gap(const char *val, css_decl *dst, int cap) {
    char a[CSS_VAL_TOK_MAX], b[CSS_VAL_TOK_MAX], extra[CSS_VAL_TOK_MAX];
    const char *p = val;
    if (!next_ws_token(&p, a, sizeof a)) return 0;
    int has_b = next_ws_token(&p, b, sizeof b);
    if (has_b && next_ws_token(&p, extra, sizeof extra)) return 0;
    int ga = interp_gap(a);
    if (ga < 0 || cap < 1) return 0;
    if (!has_b) {
        if (cap < 2) return 0;
        dst[0].prop = P_ROW_GAP; dst[0].ival = ga;   /* one value = both axes (CSS Box Alignment 3 8.5) */
        dst[1].prop = P_GAP;     dst[1].ival = ga;
        return 2;
    }
    int gb = interp_gap(b);
    if (gb < 0 || cap < 2) return 0;
    dst[0].prop = P_ROW_GAP; dst[0].ival = ga;
    dst[1].prop = P_GAP;     dst[1].ival = gb;
    return 2;
}

/* place-items / place-content / place-self (2026-07-10): `<align> [<justify>]`,
 * the justify half defaulting to the align token. place-content's justify half
 * feeds justify-content (its own keyword set); place-self's feeds justify-self.
 * An uninterpretable token drops the whole shorthand (fail closed). */
int expand_place(const char *prop, const char *val, css_decl *dst, int cap) {
    char a[CSS_VAL_TOK_MAX], b[CSS_VAL_TOK_MAX], extra[CSS_VAL_TOK_MAX];
    const char *p = val;
    if (!next_ws_token(&p, a, sizeof a)) return 0;
    int has_b = next_ws_token(&p, b, sizeof b);
    if (has_b && next_ws_token(&p, extra, sizeof extra)) return 0;

    if (strcmp(prop, "place-self") == 0) {
        int av = interp_align_kw(a, 1, 0);
        int jv = interp_align_kw(has_b ? b : a, 1, 0);
        if (av < 0 || jv < 0 || cap < 2) return 0;
        dst[0].prop = P_ALIGN_SELF;   dst[0].ival = av;
        dst[1].prop = P_JUSTIFY_SELF; dst[1].ival = jv;
        return 2;
    }
    if (strcmp(prop, "place-items") == 0) {
        int av = interp_align_kw(a, 0, 0);
        int jv = interp_align_kw(has_b ? b : a, 0, 0);
        if (av < 0 || jv < 0 || cap < 2) return 0;
        dst[0].prop = P_ALIGN_ITEMS;   dst[0].ival = av;
        dst[1].prop = P_JUSTIFY_ITEMS; dst[1].ival = jv;
        return 2;
    }
    int av = interp_align_kw(a, 0, 1);
    int jv = interp_justify(has_b ? b : a);
    if (av < 0 || jv < 0 || cap < 2) return 0;
    dst[0].prop = P_ALIGN_CONTENT; dst[0].ival = av;
    dst[1].prop = P_JUSTIFY;       dst[1].ival = jv;
    return 2;
}

/* clip: rect() / auto for positioned boxes (CSS 2.1 §11.1.2). Emits four
 * P_CLIP_TOP/RIGHT/BOTTOM/LEFT decls. auto → all CSS_LEN_UNSET (edge of
 * border-box). rect(t r b l) with commas or spaces → px values. Any parse
 * error drops the whole property (fail closed). */
int expand_clip(const char *val, css_decl *dst, int cap) {
    if (cap < 4) return 0;
    const char *p = val;
    while (*p == ' ' || *p == '\t') ++p;
    if (p[0] == 'a' && p[1] == 'u' && p[2] == 't' && p[3] == 'o'
        && (p[4] == '\0' || p[4] == ' ' || p[4] == '\t' || p[4] == ';')) {
        for (int i = 0; i < 4; ++i)
            { dst[i].prop = P_CLIP_TOP + i; dst[i].ival = CSS_LEN_UNSET; }
        return 4;
    }
    if (!(p[0] == 'r' && p[1] == 'e' && p[2] == 'c' && p[3] == 't' && p[4] == '('))
        return 0;
    p += 5;  /* past "rect(" */
    int vals[4] = { CSS_LEN_UNSET, CSS_LEN_UNSET, CSS_LEN_UNSET, CSS_LEN_UNSET };
    for (int i = 0; i < 4; ++i) {
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == ')') break;
        if (*p == ',') { ++p; while (*p == ' ' || *p == '\t') ++p; }
        if (*p == 'a' && *(p + 1) == 'u' && *(p + 2) == 't' && *(p + 3) == 'o') {
            p += 4; vals[i] = CSS_LEN_UNSET; continue;
        }
        double d = 0.0; int neg = (*p == '-') ? (++p, 1) : 0;
        const char *e = p; int has_digit = 0;
        while (*e >= '0' && *e <= '9') { d = d * 10.0 + (double)(*e - '0'); ++e; has_digit = 1; }
        if (*e == '.') { double f = 0.1; ++e;
            while (*e >= '0' && *e <= '9') { d += (double)(*e - '0') * f; f *= 0.1; ++e; has_digit = 1; } }
        if (!has_digit) return 0;
        if (neg) d = -d;
        vals[i] = (int)(d + (d < 0 ? -0.5 : 0.5));
        while ((*e >= 'a' && *e <= 'z') || (*e >= 'A' && *e <= 'Z') || *e == '%' || *e == '-') ++e;
        p = e;
    }
    for (int i = 0; i < 4; ++i)
        { dst[i].prop = P_CLIP_TOP + i; dst[i].ival = vals[i]; }
    return 4;
}

/* clip-path (CSS Masking 1 3). Every basic shape or url() makes the element a STACKING CONTEXT,
 * carried by the isolation channel (same effect on paint order, no new wire field), so a
 * negative-z glow inside `.hero{clip-path:inset(0)}` stays above the hero's own background.
 * What clip_shape.h models travels as text; an inset() it cannot read is a clip rectangle on the
 * clip edges (cb_clip_inset); path() and url() clip nothing. `none` releases all three. */
int expand_clip_path(const char *val, css_decl *dst, int cap,
                     char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap) {
    const char *v = val;
    while (*v == ' ') ++v;
    if (cap < 10) return 0;
    int none = strncmp(v, "none", 4) == 0, inset = strncmp(v, "inset(", 6) == 0;
    int context = inset || strncmp(v, "circle(", 7) == 0 || strncmp(v, "ellipse(", 8) == 0 ||
                  strncmp(v, "polygon(", 8) == 0 || strncmp(v, "path(", 5) == 0 || strncmp(v, "url(", 4) == 0 ||
                  strncmp(v, "rect(", 5) == 0 || strncmp(v, "xywh(", 5) == 0;
    if (!none && !context) return 0;
    int px[4] = { CSS_LEN_UNSET, CSS_LEN_UNSET, CSS_LEN_UNSET, CSS_LEN_UNSET }, pm[4] = { 0 };
    csh_shape shape;
    int text = -1;
    if (csh_parse(v, &shape) && urltab != NULL && *nurl < urlcap) {
        text = (int)(*nurl)++;
        memcpy(urltab[text], v, strlen(v) + 1);
    } else if (inset) {
        (void)cb_clip_inset(v, px, pm);
    }
    dst[0].prop = P_ISOLATION;  dst[0].ival = context ? CSS_ISO_ISOLATE : 0;
    dst[1].prop = P_CLIP_SHAPE; dst[1].ival = text;
    for (int i = 0; i < 4; ++i) {
        dst[2 + i].prop = P_CLIP_TOP + i;    dst[2 + i].ival = px[i];
        dst[6 + i].prop = P_CLIP_TOP_PM + i; dst[6 + i].ival = pm[i];
    }
    return 10;
}

/* First family name of a font-family/font value: up to the first comma,
 * trimmed, quotes stripped -- the same entry walk ct_interp_fontfamily
 * (css_text.c) uses, so the name and the bucket agree about which entry is
 * first. Returns 1 with the name in out (truncated to WF_FAMILY_MAX, the same
 * cap the trusted scanner applies, so both sides hash the same bytes), 0 when
 * there is no usable entry. */
/* The font-family list in the form the painter resolves (spec/text_shape.md
 * section 7): each name unquoted, trimmed, inner whitespace collapsed to one
 * space, lowercased (fontconfig and @font-face matching are case-insensitive),
 * joined by ','. A name that would not fit ends the list at a name boundary
 * (never half a name). Returns 1 when at least one name was written. */
/* Copies the normalized family list `ls` into out, replacing every name that
 * matches a local()-only @font-face of the sheet by that face's local() name,
 * marked '=' (spec/webfont.md 2c): `pnf{src:local("Arial")}` makes `x,pnf,serif`
 * read `x,=arial,serif`, and the font resolver matches `=arial` only against an
 * installed face whose FULL name is Arial. Truncation keeps whole names only. */
void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap) {
    size_t n = 0;
    out[0] = '\0';
    while (*ls != '\0') {
        size_t fl = strcspn(ls, ",");
        const char *nm = ls;
        size_t nl = fl;
        for (size_t fi = 0; sheet != NULL && fi < sheet->nfont_faces; ++fi) {
            const char *fam = sheet->font_faces[fi].family;
            if (sheet->font_faces[fi].local_name[0] == '\0' ||
                sheet->font_faces[fi].src_url[0] != '\0' || strlen(fam) != fl)
                continue;
            size_t q = 0;
            while (q < fl && csel_lower_ch(fam[q]) == csel_lower_ch(ls[q])) ++q;
            if (q == fl) {
                nm = sheet->font_faces[fi].local_name;
                nl = strlen(nm);
                break;
            }
        }
        /* A local() name is marked '=': it matches a face by exact full name,
         * never a family alias (CSS Fonts 4 4.3; text_shape resolves it). */
        int exact = (nm != ls);
        if (n + (n > 0) + (size_t)exact + nl + 1 > cap) break;
        if (n > 0) out[n++] = ',';
        if (exact) out[n++] = '=';
        memcpy(out + n, nm, nl);
        n += nl;
        out[n] = '\0';
        ls += fl;
        if (*ls == ',') ++ls;
    }
}

static int font_list_norm(const char *val, char *out, size_t cap) {
    if (cap == 0) return 0;
    out[0] = '\0';
    if (csel_substr(val, "url(", 1)) return 0;
    size_t w = 0;
    const char *p = val;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == ',') ++p;
        if (*p == '\0') break;
        const char *st = p;
        while (*p != '\0' && *p != ',') ++p;
        size_t e = (size_t)(p - st);
        while (e > 0 && (st[e - 1] == ' ' || st[e - 1] == '\t')) --e;
        size_t a = 0;
        if (e >= 2 && (st[0] == '"' || st[0] == '\'') && st[e - 1] == st[0]) {
            a = 1;
            --e;
        }
        char name[CSS_FONT_LIST_MAX];
        size_t n = 0;
        int sp = 0;
        for (size_t k = a; k < e && n + 1 < sizeof name; ++k) {
            char c = st[k];
            if (c == ' ' || c == '\t') { sp = 1; continue; }
            if (sp && n > 0) name[n++] = ' ';
            sp = 0;
            if (n + 1 < sizeof name) name[n++] = csel_lower_ch(c);
        }
        if (n == 0) continue;
        size_t need = n + (w > 0 ? 1 : 0);
        if (w + need + 1 > cap) break;
        if (w > 0) out[w++] = ',';
        memcpy(out + w, name, n);
        w += n;
        out[w] = '\0';
    }
    return w > 0;
}

/* font-family longhand: the bucket (today's behaviour, byte-identical) plus a
 * P_FONTFACE companion carrying the first name in the shared content pool for
 * @font-face matching at apply time (spec/webfont.md). A name with no bucket
 * (an icon font the generic table never heard of) still emits its companion --
 * that is the whole point -- while a valueless declaration still drops whole.
 * Wide keywords claim BOTH slots without writing (inheritance then flows, as
 * the tail does for single-slot properties). */
int expand_fontfamily(const char *val, css_decl *dst, int cap,
                             char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                             size_t contentcap) {
    if (cap < 1) return 0;
    if (css_wide_keyword(val)) {
        if (cap < 2) return 0;
        dst[0].prop = P_FONTFAMILY; dst[0].wide = 1;
        dst[1].prop = P_FONTFACE; dst[1].wide = 1;
        return 2;
    }
    int fam = interp_fontfamily(val);
    char name[CSS_FONT_LIST_MAX];
    int have_name = font_list_norm(val, name, sizeof name);
    if (fam < 0 && !have_name) return 0;
    int n = 0;
    if (fam >= 0) { dst[n].prop = P_FONTFAMILY; dst[n].ival = fam; ++n; }
    if (have_name && n < cap) {
        /* Pool full degrades to explicit none (ival -1 -> fontface 0 at
         * apply), exactly like a quoted content string past the cap: a
         * conforming declaration must not count as a discard just because an
         * icon font ate the pool (spec/webfont.md, slice2a doctrine). */
        if (*ncontent >= contentcap) {
            dst[n].prop = P_FONTFACE; dst[n].ival = -1;
            ++n;
            return n;
        }
        size_t nl = strlen(name);
        memcpy(contenttab[*ncontent], name, nl + 1);
        dst[n].prop = P_FONTFACE; dst[n].ival = (int)*ncontent;
        ++*ncontent;
        ++n;
    }
    return n;
}

/* font shorthand (2026-07-10): `[style|variant|weight|normal]* size[/line-height]
 * family...`. size and family are both required (per CSS); system keywords
 * (`font: caption` etc.) have no size token and drop the whole shorthand (fail
 * closed). An unmentioned style or weight resets to normal (CSS Fonts 4 2.9: `h1{font:16px
 * Arial}` is not bold); the same goes for line-height; variant stays unset, its initial
 * value has no representation here. A family that maps to no
 * generic bucket keeps the rest of the shorthand (same net effect as the
 * font-family longhand dropping an unknown name). */
int expand_font(const char *val, css_decl *dst, int cap,
                       char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                       size_t contentcap) {
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    int style = 0, weight = CSS_WEIGHT_NORMAL, variant = -1;

    if (css_wide_keyword(val)) {
        static const int SLOTS[] = { P_STYLE, P_WEIGHT, P_FONT_VARIANT, P_FONTSIZE, P_FONTABS,
                                     P_LINEHEIGHT, P_FONTFAMILY, P_FONTFACE };
        const int ns = (int)(sizeof SLOTS / sizeof SLOTS[0]);
        if (cap < ns) return 0;
        for (int k = 0; k < ns; ++k) { dst[k].prop = SLOTS[k]; dst[k].wide = 1; }
        return ns;
    }
    for (;;) {
        const char *save = p;
        if (!next_ws_token(&p, tok, sizeof tok)) return 0;  /* ran out: no size */
        if (csel_ci_eq(tok, "normal")) continue;  /* ambiguous reset: leave unset */
        if (csel_ci_eq(tok, "italic") || csel_ci_eq(tok, "oblique")) { style = 1; continue; }
        if (csel_ci_eq(tok, "small-caps")) { variant = CSS_FV_SMALL_CAPS; continue; }
        if (csel_ci_eq(tok, "bold") || csel_ci_eq(tok, "bolder")) { weight = CSS_WEIGHT_BOLD; continue; }
        if (csel_ci_eq(tok, "lighter")) { weight = CSS_WEIGHT_NORMAL; continue; }
        {   /* a bare 100..900 number is a weight (a size always carries a unit) */
            const char *q = tok;
            int all_digits = (*q != '\0');
            while (*q != '\0') { if (*q < '0' || *q > '9') { all_digits = 0; break; } ++q; }
            if (all_digits) {
                int w = interp_weight(tok);
                if (w >= 0) { weight = w; continue; }
            }
        }
        p = save;   /* not a leading keyword: must be the size token */
        break;
    }

    if (!next_ws_token(&p, tok, sizeof tok)) return 0;
    int line = CSS_LINE_NORMAL, line_len = 0;
    char *slash = strchr(tok, '/');
    if (slash != NULL) *slash = '\0';
    int size_abs;
    int size = interp_fontsize_ex(tok, &size_abs);
    if (size < 0) return 0;
    if (slash != NULL) {
        line = interp_lineheight(slash + 1);
        if (line == -1) return 0;   /* a present but invalid line-height: all invalid */
        line_len = cb_lineheight_em_milli(slash + 1, line);
    }

    while (*p == ' ' || *p == '\t') ++p;
    if (*p == '\0') return 0;     /* family required */
    int fam = interp_fontfamily(p);

    int n = 0;
    if (cap < 7) return 0;
    dst[n].prop = P_STYLE;    dst[n].ival = style;    ++n;
    dst[n].prop = P_WEIGHT;   dst[n].ival = weight;   ++n;
    if (variant >= 0) { dst[n].prop = P_FONT_VARIANT; dst[n].ival = variant; ++n; }
    dst[n].prop = P_FONTSIZE; dst[n].ival = size;     dst[n].emil = cb_fontsize_px_milli(tok); ++n;
    dst[n].prop = P_FONTABS;  dst[n].ival = size_abs; ++n;
    if (line != 0)    { dst[n].prop = P_LINEHEIGHT;   dst[n].ival = line;    dst[n].emil = line_len; ++n; }
    if (fam > 0)      { dst[n].prop = P_FONTFAMILY;   dst[n].ival = fam;     ++n; }
    /* The shorthand's first family name rides along for @font-face matching,
     * like the longhand's companion (spec/webfont.md). No room left degrades
     * to the bucket alone -- the 32-slot rule guarantee makes this unreachable
     * in practice. */
    if (n < cap) {
        char name[CSS_FONT_LIST_MAX];
        if (font_list_norm(p, name, sizeof name)) {
            if (*ncontent >= contentcap) {
                dst[n].prop = P_FONTFACE; dst[n].ival = -1;
                ++n;
            } else {
                size_t nl = strlen(name);
                memcpy(contenttab[*ncontent], name, nl + 1);
                dst[n].prop = P_FONTFACE; dst[n].ival = (int)*ncontent;
                ++*ncontent;
                ++n;
            }
        }
    }
    return n;
}
