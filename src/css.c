/*
 * css — pure author-CSS parser + simple cascade. See include/css.h, spec/css.md.
 *
 * Hostile content: never fetches (url()/@-rules dropped), bounded (anti-DoS),
 * fails closed. No global state; the only allocation is the sheet. This unit holds
 * the shared value helpers, declaration interpretation and the rule/at-rule parser;
 * the other css_* units split from it share src/css_internal.h.
 */

#include "css_internal.h"


/* The small ASCII helpers (csel_lower_ch / csel_ci_eq / csel_substr /
 * csel_ident_ch) are shared with the selector engine via css_select.h. */

/* Parses a leading non-negative number (digits + optional fraction). Returns 1 on
 * success, setting *out and *endp to the first unconsumed char. */
int parse_num(const char *s, double *out, const char **endp) {
    /* Delegates to the canonical CSS <number> grammar so a number means the same
     * thing here as in a length, a colour channel and a transform argument. The
     * private version this replaced required a digit before the decimal point,
     * which silently dropped every `.5`-style value in the stylesheet. */
    return cl_number(s, out, endp);
}

/* --- value interpreters (return -1 / sentinel when the value is unsupported) --- */

/* Like cc_parse but returns packed int with sentinels for currentColor/transparent. */
static int parse_color(const char *v) {
    return cv_parse_color(v);
}

int interp_color(const char *v) {
    return cv_interp_color(v);
}

/* Whether a parse_color/interp_color result is a VALUE. The two sentinels are
 * negative (CC_COLOR_CURRENT -2, CC_COLOR_TRANSPARENT -3) and only -1 means "not a
 * colour", so every acceptance test written as `>= 0` silently rejected
 * `transparent` and `currentColor` -- which is how a page clears an inherited or UA
 * background, and how it says "match the text colour". 65 declarations in the
 * measured corpus, on every page in it. One predicate so the next colour-valued
 * property cannot get it wrong again. */
int color_ok(int c) { return cv_color_ok(c); }

int css_wide_keyword(const char *v) {
    return csel_ci_eq(v, "initial") || csel_ci_eq(v, "inherit") ||
           csel_ci_eq(v, "unset")   || csel_ci_eq(v, "revert")  ||
           csel_ci_eq(v, "revert-layer");
}

/* Alpha (4th) component of the first rgba()/hsla() call inside v, as a percent
 * 0..100; CSS_LEN_UNSET when there is none. Accepts a bare 0..1 float or an N%
 * form -- the same shapes css_color validates (it parses the channel and
 * discards it; the color itself resolves there unchanged). A malformed alpha
 * yields UNSET here AND an invalid color there, so the declaration still fails
 * closed as a whole. */
int bg_alpha_of(const char *v) {
    return cv_bg_alpha_of(v);
}

int interp_bg(const char *v) {
    return cv_interp_bg(v);
}

/* Gradient/background-image family lives in css_gradient.c (single owner).
 * Thin wrappers keep existing call sites stable while the cascade
 * decomposes. See spec/css_gradient.md. */

int expand_bg_image(const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap) {
    return cg_expand_bg_image(val, dst, cap, urltab, nurl, urlcap);
}

int expand_background(const char *val, css_decl *dst, int cap,
                             char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap) {
    return cg_expand_background(val, dst, cap, urltab, nurl, urlcap);
}

int emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_auto, int allow_neg) {
    return cb_emit_len(dst, cap, slot, val, allow_auto, allow_neg);
}

int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,
                       css_decl *dst, int cap) {
    return cb_expand_box4(val, slot_top, allow_auto, allow_neg, dst, cap);
}

int expand_box2(const char *val, int slot_start, int slot_end,
                       int allow_auto, int allow_neg, css_decl *dst, int cap) {
    return cb_expand_box2(val, slot_start, slot_end, allow_auto, allow_neg, dst, cap);
}

int interp_len(const char *v, int allow_auto, int *out) {
    return cb_interp_len(v, allow_auto, out);
}

int interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, int *out_pm) {
    return cb_interp_lp(v, allow_auto, allow_pct, out_px, out_pm);
}

int lp_can_be_nonneg(int px_val, int pct_pm) {
    return cb_lp_can_be_nonneg(px_val, pct_pm);
}

int next_ws_token(const char **p, char *tok, size_t cap) {
    return cb_next_ws_token(p, tok, cap);
}

int interp_align(const char *v) {
    return cb_interp_align(v);
}

int interp_fontsize_ex(const char *v, int *abs_out) {
    return cb_interp_fontsize_ex(v, abs_out);
}
int anim_iters(double d) {
    if (!(d >= 0.0)) return 0;
    if (d > CSS_ANIM_ITERS_FINITE_MAX) return -1;
    return (int)(d + 0.5);
}

int interp_lineheight(const char *v) {
    return cb_interp_lineheight(v);
}

int interp_weight(const char *v) {
    return cb_interp_weight(v);
}

int interp_style(const char *v) {
    return cb_interp_style(v);
}

int interp_textdeco(const char *v) {
    return cb_interp_textdeco(v);
}

int interp_display(const char *v) {
    return cb_interp_display(v);
}

int interp_gap(const char *v) {
    return cb_interp_gap(v);
}

int interp_justify(const char *v) {
    return cb_interp_justify(v);
}

int expand_grid_template_cols(const char *val, css_decl *dst, int cap) {
    return cb_expand_grid_template_cols(val, dst, cap);
}

/* Text-presentation family lives in css_text.c (single owner). Wrappers keep
 * call sites stable. See spec/css_text.md. */
int interp_fontfamily(const char *v) { return ct_interp_fontfamily(v); }
int interp_texttransform(const char *v) { return ct_interp_texttransform(v); }
int interp_opacity(const char *v) { return ct_interp_opacity(v); }
int expand_valign(const char *val, css_decl *dst, int cap) { return ct_expand_valign(val, dst, cap); }
int interp_transition_property(const char *v) { return ct_interp_transition_property(v); }
int interp_whitespace(const char *v) { return ct_interp_whitespace(v); }
int interp_tabsize(const char *v) { return ct_interp_tabsize(v); }
int interp_textdeco_style(const char *v) { return ct_interp_textdeco_style(v); }
int interp_textdeco_thickness(const char *v) { return ct_interp_textdeco_thickness(v); }
int interp_aspect_ratio(const char *v, int *num, int *den) { return ct_interp_aspect_ratio(v, num, den); }
int interp_direction(const char *v) { return ct_interp_direction(v); }
int interp_liststyle(const char *v) { return ct_interp_liststyle(v); }
int emit_spacing(css_decl *dst, int cap, int slot, const char *val) { return ct_emit_spacing(dst, cap, slot, val); }
int expand_shadow(const char *val, css_decl *dst, int cap) { return ct_expand_shadow(val, dst, cap); }

/* --- Layout / box decoration (Hito 23b-7) --------------------------------- */

int interp_position(const char *v) {
    if (csel_ci_eq(v, "static"))   return CSS_POS_STATIC;
    if (csel_ci_eq(v, "relative")) return CSS_POS_RELATIVE;
    if (csel_ci_eq(v, "absolute")) return CSS_POS_ABSOLUTE;
    if (csel_ci_eq(v, "fixed"))    return CSS_POS_FIXED;
    if (csel_ci_eq(v, "sticky"))   return CSS_POS_STICKY;
    return -1;
}

int interp_boxsizing(const char *v) {
    if (csel_ci_eq(v, "content-box")) return CSS_BOXS_CONTENT;
    if (csel_ci_eq(v, "border-box"))  return CSS_BOXS_BORDER;
    return -1;
}

int interp_float(const char *v) {
    if (csel_ci_eq(v, "none"))  return CSS_FLOAT_NONE;
    if (csel_ci_eq(v, "left"))  return CSS_FLOAT_LEFT;
    if (csel_ci_eq(v, "right")) return CSS_FLOAT_RIGHT;
    return -1;
}

int interp_clear(const char *v) {
    if (csel_ci_eq(v, "none"))  return CSS_CLEAR_NONE;
    if (csel_ci_eq(v, "left"))  return CSS_CLEAR_LEFT;
    if (csel_ci_eq(v, "right")) return CSS_CLEAR_RIGHT;
    if (csel_ci_eq(v, "both"))  return CSS_CLEAR_BOTH;
    return -1;
}

/* --- visibility / overflow / cursor / text-overflow / word-break ---------- */

int interp_visibility(const char *v) {
    if (csel_ci_eq(v, "visible"))  return CSS_VIS_VISIBLE;
    if (csel_ci_eq(v, "hidden"))   return CSS_VIS_HIDDEN;
    if (csel_ci_eq(v, "collapse")) return CSS_VIS_COLLAPSE;
    return -1;
}

int interp_overflow(const char *v) {
    if (csel_ci_eq(v, "visible")) return CSS_OF_VISIBLE;
    if (csel_ci_eq(v, "hidden"))  return CSS_OF_HIDDEN;
    if (csel_ci_eq(v, "clip"))    return CSS_OF_HIDDEN; /* clip: like hidden, never scrolls */
    if (csel_ci_eq(v, "scroll"))  return CSS_OF_SCROLL;
    if (csel_ci_eq(v, "auto"))    return CSS_OF_AUTO;
    return -1;
}

/* `overflow` is a shorthand for overflow-x and overflow-y (CSS Overflow 3 3): one
 * token sets both, two tokens set x then y. The two-token form is how a page asks
 * for one scrollable axis (`hidden auto` on wikipedia's wide tables), and rejecting
 * it lost the clipping on BOTH axes, not just the one it could not express. */
int expand_overflow(const char *val, css_decl *dst, int cap) {
    if (cap < 2) return 0;
    const char *p = val;
    char tx[CSS_VAL_TOK_MAX], ty[CSS_VAL_TOK_MAX];
    if (!next_ws_token(&p, tx, sizeof tx)) return 0;
    int ox = interp_overflow(tx);
    if (ox < 0) return 0;
    int oy = ox;
    if (next_ws_token(&p, ty, sizeof ty)) {
        oy = interp_overflow(ty);
        if (oy < 0) return 0;
        char extra[CSS_VAL_TOK_MAX];
        if (next_ws_token(&p, extra, sizeof extra)) return 0;  /* at most two */
    }
    dst[0].prop = P_OVERFLOW_X; dst[0].ival = ox;
    dst[1].prop = P_OVERFLOW_Y; dst[1].ival = oy;
    return 2;
}

int interp_cursor(const char *v) {
    if (csel_ci_eq(v, "auto"))        return CSS_CUR_AUTO;
    if (csel_ci_eq(v, "default"))     return CSS_CUR_DEFAULT;
    if (csel_ci_eq(v, "pointer"))     return CSS_CUR_POINTER;
    if (csel_ci_eq(v, "text"))        return CSS_CUR_TEXT;
    if (csel_ci_eq(v, "move"))        return CSS_CUR_MOVE;
    if (csel_ci_eq(v, "not-allowed")) return CSS_CUR_NOT_ALLOWED;
    if (csel_ci_eq(v, "help"))        return CSS_CUR_HELP;
    if (csel_ci_eq(v, "wait"))        return CSS_CUR_WAIT;
    if (csel_ci_eq(v, "crosshair"))   return CSS_CUR_CROSSHAIR;
    if (csel_ci_eq(v, "grab"))        return CSS_CUR_GRAB;
    if (csel_ci_eq(v, "grabbing"))    return CSS_CUR_GRABBING;
    if (csel_ci_eq(v, "zoom-in"))     return CSS_CUR_ZOOM_IN;
    if (csel_ci_eq(v, "zoom-out"))    return CSS_CUR_ZOOM_OUT;
    if (csel_ci_eq(v, "ew-resize"))   return CSS_CUR_EW_RESIZE;
    if (csel_ci_eq(v, "ns-resize"))   return CSS_CUR_NS_RESIZE;
    if (csel_ci_eq(v, "nesw-resize")) return CSS_CUR_NESW_RESIZE;
    if (csel_ci_eq(v, "nwse-resize")) return CSS_CUR_NWSE_RESIZE;
    if (csel_ci_eq(v, "col-resize"))  return CSS_CUR_COL_RESIZE;
    if (csel_ci_eq(v, "row-resize"))  return CSS_CUR_ROW_RESIZE;
    if (csel_ci_eq(v, "all-scroll"))  return CSS_CUR_ALL_SCROLL;
    if (csel_ci_eq(v, "cell"))        return CSS_CUR_CELL;
    if (csel_ci_eq(v, "copy"))        return CSS_CUR_COPY;
    if (csel_ci_eq(v, "alias"))       return CSS_CUR_ALIAS;
    if (csel_ci_eq(v, "context-menu")) return CSS_CUR_CONTEXT_MENU;
    if (csel_ci_eq(v, "progress"))    return CSS_CUR_PROGRESS;
    if (csel_ci_eq(v, "no-drop"))     return CSS_CUR_NO_DROP;
    if (csel_ci_eq(v, "vertical-text")) return CSS_CUR_VERTICAL_TEXT;
    if (csel_ci_eq(v, "none"))        return CSS_CUR_NONE;
    return -1;
}

int interp_text_overflow(const char *v) {
    if (csel_ci_eq(v, "clip"))     return CSS_TO_CLIP;
    if (csel_ci_eq(v, "ellipsis")) return CSS_TO_ELLIPSIS;
    return -1;
}

int interp_word_break(const char *v) {
    if (csel_ci_eq(v, "normal"))     return CSS_WB_NORMAL;
    if (csel_ci_eq(v, "break-all"))  return CSS_WB_BREAK;       /* greedy mid-line break */
    if (csel_ci_eq(v, "break-word")) return CSS_WB_ANYWHERE;    /* = overflow-wrap:anywhere (Text 3 5.2) */
    if (csel_ci_eq(v, "keep-all"))   return CSS_WB_KEEP_ALL;
    return -1;
}

int interp_overflow_wrap(const char *v) {
    if (csel_ci_eq(v, "normal"))     return CSS_WB_NORMAL;
    if (csel_ci_eq(v, "break-word")) return CSS_WB_BREAK_WORD;  /* last-resort break only */
    if (csel_ci_eq(v, "anywhere"))   return CSS_WB_ANYWHERE;
    return -1;
}

/* border-collapse: collapse/separate. -1 if unknown. */
int interp_border_collapse(const char *v) {
    if (csel_ci_eq(v, "collapse")) return CSS_BCOL_COLLAPSE;
    if (csel_ci_eq(v, "separate")) return CSS_BCOL_SEPARATE;
    return -1;
}

/* border-spacing: the first length only (a single value: uniform; the two-value
 * h/v form gives horizontal and only the first is honoured in v1). px/em/rem/0,
 * clamped to [0, CSS_BORDER_SPACING_MAX]. -1 unsupported. Also accepts a bare
 * number (no unit) as px (common in shorthand context like "10 5"). */
int interp_border_spacing(const char *v) {
    char tok[CSS_VAL_TOK_MAX];
    size_t k = 0;
    const char *p = v;
    while (*p == ' ' || *p == '\t') ++p;
    while (*p != '\0' && *p != ' ' && *p != '\t' && k + 1 < sizeof tok) tok[k++] = *p++;
    tok[k] = '\0';
    /* Try interp_len first (handles px/em/rem/0/calc). A bare non-zero number
     * fails there, so fall back to a simple numeric parse as px. */
    int px;
    if (interp_len(tok, 0, &px) && px >= 0) {
        if (px > CSS_BORDER_SPACING_MAX) px = CSS_BORDER_SPACING_MAX;
        return px;
    }
    double num;
    const char *end;
    if (parse_num(tok, &num, &end) && *end == '\0' && num >= 0.0) {
        px = css_round_clamp(num, 0, CSS_BORDER_SPACING_MAX);
        return px;
    }
    return -1;
}

/* empty-cells: show/hide. -1 unknown. */
int interp_empty_cells(const char *v) {
    if (csel_ci_eq(v, "show")) return CSS_EC_SHOW;
    if (csel_ci_eq(v, "hide")) return CSS_EC_HIDE;
    return -1;
}

/* caption-side: top/bottom. -1 unknown. */
int interp_caption_side(const char *v) {
    if (csel_ci_eq(v, "top"))    return CSS_CS_TOP;
    if (csel_ci_eq(v, "bottom")) return CSS_CS_BOTTOM;
    return -1;
}

/* table-layout: auto/fixed. -1 unknown. */
int interp_table_layout(const char *v) {
    if (csel_ci_eq(v, "auto"))  return CSS_TL_AUTO;
    if (csel_ci_eq(v, "fixed")) return CSS_TL_FIXED;
    return -1;
}

/* font-variant (subset: only small-caps). normal/small-caps. -1 unknown. */
int interp_font_variant(const char *v) {
    if (csel_ci_eq(v, "normal"))     return CSS_FV_NORMAL;
    if (csel_ci_eq(v, "small-caps")) return CSS_FV_SMALL_CAPS;
    /* all-small-caps, petite-caps, etc: out of scope, fail closed */
    return -1;
}

/* hyphens: none/manual/auto. -1 unknown. */
int interp_hyphens(const char *v) {
    if (csel_ci_eq(v, "none"))   return CSS_HY_NONE;
    if (csel_ci_eq(v, "manual")) return CSS_HY_MANUAL;
    if (csel_ci_eq(v, "auto"))   return CSS_HY_AUTO;
    return -1;
}

/* user-select: none/text/all/auto. -1 unknown. */
int interp_user_select(const char *v) {
    if (csel_ci_eq(v, "none")) return CSS_US_NONE;
    if (csel_ci_eq(v, "text")) return CSS_US_TEXT;
    if (csel_ci_eq(v, "all"))  return CSS_US_ALL;
    if (csel_ci_eq(v, "auto")) return CSS_US_AUTO;
    return -1;
}

/* caret-color: auto -> CSS_LEN_AUTO sentinel; color -> 0xRRGGBB; -1 unset. */
int interp_caret_color(const char *v) {
    if (csel_ci_eq(v, "auto")) return CSS_LEN_AUTO;
    return parse_color(v);
}

/* appearance (CSS Basic UI 4 section 6.1). Beyond auto/none the property takes the
 * "compat" keywords (button, textfield, checkbox, ...), every one of which names a
 * NATIVE control look. This engine draws one chrome per control type from the
 * element's own tag, so every compat keyword means the same thing it does: keep the
 * native appearance. They resolve to AUTO rather than being dropped, because the
 * declaration's real job on a page is to compete for the slot against a `none` that
 * would strip the chrome. */
int interp_appearance(const char *v) {
    if (csel_ci_eq(v, "auto")) return CSS_AP_AUTO;
    if (csel_ci_eq(v, "none")) return CSS_AP_NONE;
    static const char *const COMPAT[] = {
        "button", "textfield", "searchfield", "textarea", "checkbox", "radio",
        "menulist", "menulist-button", "listbox", "meter", "progress-bar",
        "push-button", "square-button", "slider-horizontal",
    };
    for (size_t i = 0; i < sizeof COMPAT / sizeof *COMPAT; ++i)
        if (csel_ci_eq(v, COMPAT[i])) return CSS_AP_AUTO;
    return -1;
}

/* pointer-events. Beyond auto/none the property takes the SVG hit-testing keywords
 * (visiblePainted, fill, stroke, all, ...), which differ only in WHICH part of an
 * SVG shape is a hit target. This engine hit-tests a box, not a shape, so every one
 * of them means "this element is a target" -- the same answer as `auto`. Only `none`
 * is a different answer, and it is the one pages actually rely on. */
int interp_pointer_events(const char *v) {
    if (csel_ci_eq(v, "none")) return CSS_PE_NONE;
    static const char *const TARGET[] = {
        "auto", "all", "visible", "visiblepainted", "visiblefill", "visiblestroke",
        "painted", "fill", "stroke", "inherit-hit",
    };
    for (size_t i = 0; i < sizeof TARGET / sizeof *TARGET; ++i)
        if (csel_ci_eq(v, TARGET[i])) return CSS_PE_AUTO;
    return -1;
}

/* background-repeat: repeat/no-repeat/repeat-x/repeat-y/space/round. -1 unknown. */
static int interp_bg_repeat(const char *v) {
    if (csel_ci_eq(v, "repeat"))    return CSS_BGR_REPEAT;
    if (csel_ci_eq(v, "no-repeat")) return CSS_BGR_NO_REPEAT;
    if (csel_ci_eq(v, "repeat-x"))  return CSS_BGR_REPEAT_X;
    if (csel_ci_eq(v, "repeat-y"))  return CSS_BGR_REPEAT_Y;
    if (csel_ci_eq(v, "space"))     return CSS_BGR_SPACE;
    if (csel_ci_eq(v, "round"))     return CSS_BGR_ROUND;
    return -1;
}
/* Two-value background-repeat (CSS Backgrounds 3 3.4): `repeat no-repeat` is
 * repeat-x, `no-repeat repeat` is repeat-y, a matching pair is the one keyword. */
int interp_bg_repeat2(const char *v) {
    int one = interp_bg_repeat(v);
    if (one >= 0) return one;
    char a[24], b[24];
    const char *p = v;
    if (!cb_next_ws_token(&p, a, sizeof a) || !cb_next_ws_token(&p, b, sizeof b)) return -1;
    while (*p == ' ' || *p == '\t') ++p;
    if (*p != '\0') return -1;
    int x = interp_bg_repeat(a), y = interp_bg_repeat(b);
    if (x < 0 || y < 0 || x == CSS_BGR_REPEAT_X || x == CSS_BGR_REPEAT_Y ||
        y == CSS_BGR_REPEAT_X || y == CSS_BGR_REPEAT_Y)
        return -1;
    if (x == y) return x;
    if (x == CSS_BGR_REPEAT && y == CSS_BGR_NO_REPEAT) return CSS_BGR_REPEAT_X;
    if (x == CSS_BGR_NO_REPEAT && y == CSS_BGR_REPEAT) return CSS_BGR_REPEAT_Y;
    return x;
}

/* The `background` shorthand sets EVERY longhand of its layer (CSS Backgrounds 3
 * 3.10): what it omits is reset to the initial value. The colour/image half is
 * cg_expand_background; this is the other half -- repeat, position and size of the
 * first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling
 * and a later `background: red` resets an earlier rule's `background-size`. */
static int is_bg_position_tok(const char *t) {
    static const char *const KW[] = { "left", "right", "top", "bottom", "center" };
    for (size_t k = 0; k < sizeof KW / sizeof *KW; ++k) if (csel_ci_eq(t, KW[k])) return 1;
    int px, pm;
    return interp_lp(t, AUTO_REJECT, 1, &px, &pm);
}

int expand_background_layer(const char *val, css_decl *dst, int cap) {
    char rep[2][CSS_VAL_TOK_MAX], pos[CSS_VAL_TOK_MAX], size[CSS_VAL_TOK_MAX];
    int nrep = 0;
    size_t np = 0, ns = 0;
    int in_size = 0, last = 0;
    pos[0] = size[0] = '\0';
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    while (!last && next_ws_token(&p, tok, sizeof tok)) {
        size_t tl = strlen(tok);
        int depth = 0;
        for (size_t k = 0; k < tl; ++k) {              /* a top-level comma ends the layer */
            if (tok[k] == '(') ++depth;
            else if (tok[k] == ')') --depth;
            else if (tok[k] == ',' && depth == 0) { tok[k] = '\0'; tl = k; last = 1; break; }
        }
        /* `center/cover` arrives as one token: split it at the top-level slash. */
        char *sl = NULL;
        depth = 0;
        for (size_t k = 0; k < tl; ++k) {
            if (tok[k] == '(') ++depth;
            else if (tok[k] == ')') --depth;
            else if (tok[k] == '/' && depth == 0) { sl = tok + k; break; }
        }
        const char *parts[2] = { tok, NULL };
        if (sl != NULL) { *sl = '\0'; parts[1] = sl + 1; }
        for (int q = 0; q < 2; ++q) {
            const char *t = parts[q];
            if (t == NULL) continue;
            if (q == 1) in_size = 1;
            if (*t == '\0') continue;
            char *dstbuf = in_size ? size : pos;
            size_t *dn = in_size ? &ns : &np;
            /* A repeat keyword is never a size, so it is recognised in either half;
             * any other non-size word ends the size that a slash opened. */
            if (interp_bg_repeat(t) >= 0) {
                if (nrep < 2) { snprintf(rep[nrep], sizeof rep[nrep], "%s", t); ++nrep; }
                in_size = 0;
                continue;
            }
            if (in_size && (csel_ci_eq(t, "auto") || csel_ci_eq(t, "cover") ||
                            csel_ci_eq(t, "contain") || is_bg_position_tok(t))) {
                /* fall through to append */
            } else if (in_size) {
                in_size = 0;
                continue;
            } else if (!is_bg_position_tok(t)) {
                continue;                       /* colour, image, attachment, box words */
            }
            size_t need = strlen(t) + 1;
            if (*dn + need + 1 >= sizeof pos) return 0;
            if (*dn > 0) dstbuf[(*dn)++] = ' ';
            memcpy(dstbuf + *dn, t, need);
            *dn += need - 1;
        }
    }
    int n = 0;
    if (cap - n < 1) return n;
    char rv[2 * CSS_VAL_TOK_MAX + 2];
    if (nrep == 2) snprintf(rv, sizeof rv, "%s %s", rep[0], rep[1]);
    else snprintf(rv, sizeof rv, "%s", nrep == 1 ? rep[0] : "repeat");
    int r = interp_bg_repeat2(rv);
    dst[n].prop = P_BG_REPEAT;
    dst[n].ival = (r >= 0) ? r : CSS_BGR_REPEAT;
    ++n;
    n += expand_bg_position(np > 0 ? pos : "0% 0%", dst + n, cap - n);
    n += expand_bg_size(ns > 0 ? size : "auto", dst + n, cap - n);
    return n;
}

static int bg_to_mask_slot(int prop) {
    if (prop == P_BG_REPEAT) return P_MASK_GEO0 + CSS_MG_REPEAT;
    if (prop == P_BG_SIZE) return P_MASK_GEO0 + CSS_MG_SIZE;
    if (prop == P_BG_SIZE_W) return P_MASK_GEO0 + CSS_MG_SIZE_W;
    if (prop == P_BG_SIZE_H) return P_MASK_GEO0 + CSS_MG_SIZE_H;
    if (prop == P_PCT_FIRST + CSS_PCT_BG_SIZE_W) return P_MASK_GEO0 + CSS_MG_SIZE_WP;
    if (prop == P_PCT_FIRST + CSS_PCT_BG_SIZE_H) return P_MASK_GEO0 + CSS_MG_SIZE_HP;
    if (prop == P_BG_POS_X) return P_MASK_GEO0 + CSS_MG_POS_X;
    if (prop == P_BG_POS_Y) return P_MASK_GEO0 + CSS_MG_POS_Y;
    if (prop == P_PCT_FIRST + CSS_PCT_BG_POS_X) return P_MASK_GEO0 + CSS_MG_POS_XP;
    if (prop == P_PCT_FIRST + CSS_PCT_BG_POS_Y) return P_MASK_GEO0 + CSS_MG_POS_YP;
    return -1;
}

static int remap_to_mask(css_decl *dst, int n) {
    for (int k = 0; k < n; ++k) {
        int m = bg_to_mask_slot(dst[k].prop);
        if (m < 0) return 0;               /* an unexpected slot: drop rather than leak */
        dst[k].prop = m;
    }
    return n;
}

int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap) {
    char first[CSS_VAL_TOK_MAX];
    first_comma_item(val, first, sizeof first);
    if (strcmp(prop, "mask-repeat") == 0) {
        int r = interp_bg_repeat2(first);
        if (r < 0 || cap < 1) return 0;
        dst[0].prop = P_MASK_GEO0 + CSS_MG_REPEAT;
        dst[0].ival = r;
        return 1;
    }
    int n = (strcmp(prop, "mask-size") == 0) ? expand_bg_size(first, dst, cap)
                                             : expand_bg_position(first, dst, cap);
    return remap_to_mask(dst, n);
}

/* mask / mask-image with a url(): the URL into the image pool (gated downstream like
 * a background-image; a data: SVG is decoded by the worker, spec/svg_raster.md) and,
 * for the shorthand, the layer's repeat/position/size. The longhand leaves the
 * geometry to its own properties. */
int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap) {
    char u[CSS_URL_MAX];
    int has = (cg_first_url(val, u, sizeof u) == 1);
    int n = 0;
    dst[n].prop = P_MASK_URL;
    dst[n].ival = -1;
    if (has && urltab != NULL && *nurl < urlcap) {
        memcpy(urltab[*nurl], u, strlen(u) + 1);
        dst[n].ival = (int)*nurl;
        ++*nurl;
    }
    ++n;
    if (strcmp(prop, "mask") == 0 && !css_wide_keyword(val))
        n += remap_to_mask(dst + n, expand_background_layer(val, dst + n, cap - n));
    return n;
}

/* background-size: auto/cover/contain. -1 unknown (lengths dropped). */
int interp_bg_size(const char *v) {
    if (csel_ci_eq(v, "auto"))    return CSS_BGS_AUTO;
    if (csel_ci_eq(v, "cover"))   return CSS_BGS_COVER;
    if (csel_ci_eq(v, "contain")) return CSS_BGS_CONTAIN;
    return -1;
}
/* background-clip: border-box/padding-box/content-box/text. -1 unknown. */
int interp_bg_clip(const char *v) {
    if (csel_ci_eq(v, "border-box"))   return CSS_BGC_BORDER_BOX;
    if (csel_ci_eq(v, "padding-box"))  return CSS_BGC_PADDING_BOX;
    if (csel_ci_eq(v, "content-box"))  return CSS_BGC_CONTENT_BOX;
    if (csel_ci_eq(v, "text"))         return CSS_BGC_TEXT;
    return -1;
}
/* background-origin: padding-box/border-box/content-box. -1 unknown. */
int interp_bg_origin(const char *v) {
    if (csel_ci_eq(v, "padding-box"))  return CSS_BGO_PADDING_BOX;
    if (csel_ci_eq(v, "border-box"))   return CSS_BGO_BORDER_BOX;
    if (csel_ci_eq(v, "content-box"))  return CSS_BGO_CONTENT_BOX;
    return -1;
}
/* background-attachment: scroll/fixed/local. -1 unknown. */
int interp_bg_attachment(const char *v) {
    if (csel_ci_eq(v, "scroll")) return CSS_BGA_SCROLL;
    if (csel_ci_eq(v, "fixed"))  return CSS_BGA_FIXED;
    if (csel_ci_eq(v, "local"))  return CSS_BGA_LOCAL;
    return -1;
}
/* isolation: auto/isolate. -1 unknown. */
int interp_isolation(const char *v) {
    if (csel_ci_eq(v, "auto"))    return CSS_ISO_AUTO;
    if (csel_ci_eq(v, "isolate")) return CSS_ISO_ISOLATE;
    return -1;
}
/* contain: none/strict/content / space-separated size layout style paint. */
int interp_contain(const char *v) {
    if (csel_ci_eq(v, "none"))    return 0;
    if (csel_ci_eq(v, "strict"))  return CSS_CONTAIN_SIZE|CSS_CONTAIN_LAYOUT|CSS_CONTAIN_STYLE|CSS_CONTAIN_PAINT;
    if (csel_ci_eq(v, "content")) return CSS_CONTAIN_LAYOUT|CSS_CONTAIN_STYLE|CSS_CONTAIN_PAINT;
    int mask = 0;
    const char *p = v;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0') break;
        char tok[CSS_VAL_TOK_MAX];
        size_t k = 0;
        while (*p != '\0' && *p != ' ' && *p != '\t' && k + 1 < sizeof tok) tok[k++] = *p++;
        tok[k] = '\0';
        if (csel_ci_eq(tok, "size"))   mask |= CSS_CONTAIN_SIZE;
        else if (csel_ci_eq(tok, "layout")) mask |= CSS_CONTAIN_LAYOUT;
        else if (csel_ci_eq(tok, "style"))  mask |= CSS_CONTAIN_STYLE;
        else if (csel_ci_eq(tok, "paint"))  mask |= CSS_CONTAIN_PAINT;
    }
    return mask;
}
/* content-visibility: visible/auto/hidden. -1 unknown. */
int interp_content_visibility(const char *v) {
    if (csel_ci_eq(v, "visible")) return CSS_CV_VISIBLE;
    if (csel_ci_eq(v, "auto"))    return CSS_CV_AUTO;
    if (csel_ci_eq(v, "hidden"))  return CSS_CV_HIDDEN;
    return -1;
}
/* image-rendering: auto/pixelated/crisp-edges. -1 unknown. */
int interp_image_rendering(const char *v) {
    if (csel_ci_eq(v, "auto"))        return CSS_IR_AUTO;
    if (csel_ci_eq(v, "pixelated"))   return CSS_IR_PIXELATED;
    if (csel_ci_eq(v, "crisp-edges")) return CSS_IR_CRISP_EDGES;
    return -1;
}
/* color-scheme: normal, or a list naming light, dark or both (Color Adjust 1 2.2); `only` and
 * unknown schemes add nothing. -1 when the list names neither. */
int interp_color_scheme(const char *v) {
    if (csel_ci_eq(v, "normal")) return CSS_CSH_NORMAL;
    int light = 0, dark = 0;
    for (const char *p = v; *p != '\0';) {
        while (*p == ' ' || *p == '\t') ++p;
        size_t n = strcspn(p, " \t");
        if (n == 5 && csel_span_eq(p, "light", 5, 1)) light = 1;
        if (n == 4 && csel_span_eq(p, "dark", 4, 1)) dark = 1;
        p += n;
    }
    return light && dark ? CSS_CSH_BOTH : light ? CSS_CSH_LIGHT : dark ? CSS_CSH_DARK : -1;
}
/* accent-color: auto -> CSS_LEN_AUTO; color -> 0xRRGGBB; -1 unknown. */
int interp_accent_color(const char *v) {
    if (csel_ci_eq(v, "auto")) return CSS_LEN_AUTO;
    return parse_color(v);
}
/* print-color-adjust: economy/exact. -1 unknown. */
int interp_print_color_adjust(const char *v) {
    if (csel_ci_eq(v, "economy")) return CSS_PCA_ECONOMY;
    if (csel_ci_eq(v, "exact"))   return CSS_PCA_EXACT;
    return -1;
}
/* forced-color-adjust: auto/none. -1 unknown. */
int interp_forced_color_adjust(const char *v) {
    if (csel_ci_eq(v, "auto")) return CSS_FCA_AUTO;
    if (csel_ci_eq(v, "none")) return CSS_FCA_NONE;
    return -1;
}

/* mix-blend-mode: normal/multiply/screen/… -1 unknown. */
int interp_mix_blend_mode(const char *v) {
    if (csel_ci_eq(v, "normal"))       return CSS_MB_NORMAL;
    if (csel_ci_eq(v, "multiply"))     return CSS_MB_MULTIPLY;
    if (csel_ci_eq(v, "screen"))       return CSS_MB_SCREEN;
    if (csel_ci_eq(v, "overlay"))      return CSS_MB_OVERLAY;
    if (csel_ci_eq(v, "darken"))       return CSS_MB_DARKEN;
    if (csel_ci_eq(v, "lighten"))      return CSS_MB_LIGHTEN;
    if (csel_ci_eq(v, "color-dodge"))  return CSS_MB_COLOR_DODGE;
    if (csel_ci_eq(v, "color-burn"))   return CSS_MB_COLOR_BURN;
    if (csel_ci_eq(v, "difference"))   return CSS_MB_DIFFERENCE;
    if (csel_ci_eq(v, "exclusion"))    return CSS_MB_EXCLUSION;
    if (csel_ci_eq(v, "hue"))          return CSS_MB_HUE;
    if (csel_ci_eq(v, "saturation"))   return CSS_MB_SATURATION;
    if (csel_ci_eq(v, "plus-lighter")) return CSS_MB_PLUS_LIGHTER;
    if (csel_ci_eq(v, "color"))        return CSS_MB_COLOR;
    if (csel_ci_eq(v, "luminosity"))   return CSS_MB_LUMINOSITY;
    return -1;
}
/* object-fit: fill/contain/cover/none/scale-down. -1 unknown. */
/* object-position: <position> restricted to keywords and percentages (a length
 * would need the free space at paint time, so it fails closed). Returns a
 * CSS_OBJPOS_PACK value or -1. One value sets one axis and centres the other;
 * with two, a vertical keyword first (or a horizontal one second) swaps the axes. */
int interp_object_pos(const char *v) {
    char t[2][CSS_VAL_TOK_MAX];
    const char *q = v;
    int n = 0;
    while (n < 2 && next_ws_token(&q, t[n], sizeof t[n])) ++n;
    char extra[CSS_VAL_TOK_MAX];
    if (n == 0 || next_ws_token(&q, extra, sizeof extra)) return -1;
    /* axis: 1 = horizontal only, 2 = vertical only, 0 = either. */
    int pm[2], axis[2];
    for (int i = 0; i < n; ++i) {
        if (csel_ci_eq(t[i], "left"))        { pm[i] = 0;    axis[i] = 1; }
        else if (csel_ci_eq(t[i], "right"))  { pm[i] = 1000; axis[i] = 1; }
        else if (csel_ci_eq(t[i], "top"))    { pm[i] = 0;    axis[i] = 2; }
        else if (csel_ci_eq(t[i], "bottom")) { pm[i] = 1000; axis[i] = 2; }
        else if (csel_ci_eq(t[i], "center")) { pm[i] = 500;  axis[i] = 0; }
        else {
            size_t len = strlen(t[i]);
            if (len < 2 || t[i][len - 1] != '%') return -1;
            char num[CSS_VAL_TOK_MAX];
            memcpy(num, t[i], len - 1);
            num[len - 1] = '\0';
            char *end = NULL;
            double d = strtod(num, &end);
            if (end == num || *end != '\0' || d < 0.0 || d > 100.0) return -1;
            pm[i] = (int)(d * 10.0 + 0.5);
            axis[i] = 0;
        }
    }
    int x = 500, y = 500;
    if (n == 1) {
        if (axis[0] == 2) y = pm[0]; else x = pm[0];
    } else {
        int swap = (axis[0] == 2) || (axis[1] == 1);
        if (swap && (axis[0] == 1 || axis[1] == 2)) return -1;
        if (axis[0] == 1 && axis[1] == 1) return -1;
        if (axis[0] == 2 && axis[1] == 2) return -1;
        x = swap ? pm[1] : pm[0];
        y = swap ? pm[0] : pm[1];
    }
    return CSS_OBJPOS_PACK(x, y);
}

int interp_object_fit(const char *v) {
    if (csel_ci_eq(v, "fill"))        return CSS_OFI_FILL;
    if (csel_ci_eq(v, "contain"))     return CSS_OFI_CONTAIN;
    if (csel_ci_eq(v, "cover"))       return CSS_OFI_COVER;
    if (csel_ci_eq(v, "none"))        return CSS_OFI_NONE;
    if (csel_ci_eq(v, "scale-down"))  return CSS_OFI_SCALE_DOWN;
    return -1;
}
/* list-style-position: inside/outside. -1 unknown. */
int interp_list_style_pos(const char *v) {
    if (csel_ci_eq(v, "inside"))  return CSS_LP_INSIDE;
    if (csel_ci_eq(v, "outside")) return CSS_LP_OUTSIDE;
    return -1;
}
/* font-kerning: auto/normal/none. -1 unknown. */
int interp_font_kerning(const char *v) {
    if (csel_ci_eq(v, "auto"))   return CSS_FK_AUTO;
    if (csel_ci_eq(v, "normal")) return CSS_FK_NORMAL;
    if (csel_ci_eq(v, "none"))   return CSS_FK_NONE;
    return -1;
}
/* text-rendering: auto/optimizeSpeed/optimizeLegibility/geometricPrecision. -1 unknown. */
int interp_text_rendering(const char *v) {
    if (csel_ci_eq(v, "auto"))                return CSS_TR_AUTO;
    if (csel_ci_eq(v, "optimizeSpeed"))       return CSS_TR_OPTIMIZE_SPEED;
    if (csel_ci_eq(v, "optimizeLegibility"))  return CSS_TR_OPTIMIZE_LEGIBILITY;
    if (csel_ci_eq(v, "geometricPrecision"))  return CSS_TR_GEOMETRIC_PRECISION;
    return -1;
}
/* font-stretch: normal/condensed/expanded/etc. -1 unknown. */
int interp_font_stretch(const char *v) {
    if (csel_ci_eq(v, "normal"))             return CSS_FS_NORMAL;
    if (csel_ci_eq(v, "condensed"))          return CSS_FS_CONDENSED;
    if (csel_ci_eq(v, "expanded"))           return CSS_FS_EXPANDED;
    if (csel_ci_eq(v, "ultra-condensed"))    return CSS_FS_ULTRA_CONDENSED;
    if (csel_ci_eq(v, "extra-condensed"))    return CSS_FS_EXTRA_CONDENSED;
    if (csel_ci_eq(v, "semi-condensed"))     return CSS_FS_SEMI_CONDENSED;
    if (csel_ci_eq(v, "semi-expanded"))      return CSS_FS_SEMI_EXPANDED;
    if (csel_ci_eq(v, "extra-expanded"))     return CSS_FS_EXTRA_EXPANDED;
    if (csel_ci_eq(v, "ultra-expanded"))     return CSS_FS_ULTRA_EXPANDED;
    return -1;
}
/* resize: none/both/horizontal/vertical. -1 unknown. */
int interp_resize(const char *v) {
    if (csel_ci_eq(v, "none"))        return CSS_RS_NONE;
    if (csel_ci_eq(v, "both"))        return CSS_RS_BOTH;
    if (csel_ci_eq(v, "horizontal"))  return CSS_RS_HORIZONTAL;
    if (csel_ci_eq(v, "vertical"))    return CSS_RS_VERTICAL;
    return -1;
}
/* scroll-behavior: auto/smooth. -1 unknown. */
int interp_scroll_behavior(const char *v) {
    if (csel_ci_eq(v, "auto"))   return CSS_SB_AUTO;
    if (csel_ci_eq(v, "smooth")) return CSS_SB_SMOOTH;
    return -1;
}
/* touch-action. Beyond auto/none/manipulation the property takes the pan and
 * pinch keywords (pan-x/pan-y/pan-left/..., pinch-zoom), which select which
 * gestures the browser handles itself. This engine has no touch physics at
 * all, so every one of them behaves exactly like the default -- the same
 * answer as `auto`. Only `none` (no default handling) is a different answer.
 * Same precedent as the appearance/pointer-events compat mappings above. */
int interp_touch_action(const char *v) {
    if (csel_ci_eq(v, "auto"))         return CSS_TA_AUTO;
    if (csel_ci_eq(v, "none"))         return CSS_TA_NONE;
    if (csel_ci_eq(v, "manipulation")) return CSS_TA_MANIPULATION;
    if (csel_ci_eq(v, "pan-x") || csel_ci_eq(v, "pan-y") ||
        csel_ci_eq(v, "pan-left") || csel_ci_eq(v, "pan-right") ||
        csel_ci_eq(v, "pan-up") || csel_ci_eq(v, "pan-down") ||
        csel_ci_eq(v, "pinch-zoom"))   return CSS_TA_AUTO;
    return -1;
}
/* overscroll-behavior: auto/contain/none. -1 unknown. */
int interp_overscroll_behavior(const char *v) {
    if (csel_ci_eq(v, "auto"))    return CSS_OS_AUTO;
    if (csel_ci_eq(v, "contain")) return CSS_OS_CONTAIN;
    if (csel_ci_eq(v, "none"))    return CSS_OS_NONE;
    return -1;
}
/* backface-visibility: visible/hidden. -1 unknown. */
int interp_backface_visibility(const char *v) {
    if (csel_ci_eq(v, "visible")) return CSS_BF_VISIBLE;
    if (csel_ci_eq(v, "hidden"))  return CSS_BF_HIDDEN;
    return -1;
}
/* Signed integer (z-index/order). Returns 1 with *out (clamped to +-CSS_LEN_MAX),
 * 0 if not a pure integer (auto / floats / units -> dropped, leaving unset). */
int interp_int(const char *v, int *out) {
    const char *p = v;
    int neg = 0;
    if (*p == '+') ++p; else if (*p == '-') { neg = 1; ++p; }
    if (*p < '0' || *p > '9') return 0;
    long val = 0;
    while (*p >= '0' && *p <= '9') {
        val = val * 10 + (*p - '0');
        if (val > CSS_LEN_MAX) val = CSS_LEN_MAX;
        ++p;
    }
    if (*p != '\0') return 0;   /* trailing fraction/unit: not an integer */
    *out = neg ? -(int)val : (int)val;
    return 1;
}

int interp_border_style(const char *v) {
    if (csel_ci_eq(v, "none"))   return CSS_BST_NONE;
    if (csel_ci_eq(v, "hidden")) return CSS_BST_HIDDEN;
    if (csel_ci_eq(v, "solid"))  return CSS_BST_SOLID;
    if (csel_ci_eq(v, "dashed")) return CSS_BST_DASHED;
    if (csel_ci_eq(v, "dotted")) return CSS_BST_DOTTED;
    if (csel_ci_eq(v, "double")) return CSS_BST_DOUBLE;
    if (csel_ci_eq(v, "groove")) return CSS_BST_GROOVE;
    if (csel_ci_eq(v, "ridge"))  return CSS_BST_RIDGE;
    if (csel_ci_eq(v, "inset"))  return CSS_BST_INSET;
    if (csel_ci_eq(v, "outset")) return CSS_BST_OUTSET;
    return -1;
}

/* Interprets one declaration span s[0,n) into dst (up to cap). Returns the number of
 * css_decl written (0 if unsupported). Splits `prop: value`, strips a trailing
 * `!important` (stamping every emitted decl), resolves any var() reference against
 * vs, then dispatches on the property. `log` (optional) records what was discarded.
 *
 * With a sheet (rawsh != NULL) two meta declarations make the value re-resolvable
 * per element (spec/css_vars.md): a `--name` declaration becomes P_META_CUSTOM, and
 * a value holding var() is preceded by a P_META_VARSRC marker whose `span` counts
 * the page-global declarations that follow it. */
static int parse_one_decl(const char *s, size_t n, css_decl *dst, int cap,
                           const cvr_scope *vs, css_sheet *rawsh,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap,
                           char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap,
                           css_drop_log *log) {
    if (cap < 1) return 0;
    size_t c = 0;
    while (c < n && s[c] != ':') ++c;
    if (c >= n) return 0;  /* no colon */

    /* A custom property: its name is case-sensitive and may be longer than any
     * real property name, so it is read before the lowercased prop buffer. It is
     * not a property, so it is never a drop. */
    {
        size_t a = 0, b = c;
        while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\n' || s[a] == '\r')) ++a;
        while (b > a && (s[b-1] == ' ' || s[b-1] == '\t' || s[b-1] == '\n' || s[b-1] == '\r')) --b;
        if (b - a >= 2 && s[a] == '-' && s[a + 1] == '-') {
            if (rawsh == NULL || b - a >= CVR_NAME_MAX) return 0;
            char v[CSS_URL_MAX];
            if (copy_trim(s, c + 1, n, v, sizeof v) == (size_t)-1) return 0;
            int imp = strip_important(v);
            size_t vl = strlen(v);               /* 0 is a value: `--x: ;` */
            int idx = raw_add(rawsh, s + a, b - a, v, vl);
            if (idx < 0) return 0;
            memset(&dst[0], 0, sizeof dst[0]);
            dst[0].prop = P_META_CUSTOM;
            dst[0].ival = idx;
            dst[0].important = imp;
            return 1;
        }
    }

    char prop[CSS_TOK_MAX];
    char val[CSS_URL_MAX];
    if (copy_trim(s, 0, c, prop, sizeof prop) == (size_t)-1) return 0;
    if (copy_trim(s, c + 1, n, val, sizeof val) == (size_t)-1) return 0;
    if (prop[0] == '\0' || val[0] == '\0') return 0;
    for (char *p = prop; *p != '\0'; ++p) *p = csel_lower_ch(*p);

    int important = strip_important(val);
    if (val[0] == '\0') return 0;  /* bare "!important" with no value */

    const char *use_val = val;
    char resolved[CSS_URL_MAX];
    int marker = 0;
    if (csel_substr(val, "var(", 1)) {
        if (rawsh != NULL && cap >= 2) {
            int idx = raw_add(rawsh, prop, strlen(prop), val, strlen(val));
            if (idx >= 0) {
                memset(&dst[0], 0, sizeof dst[0]);
                dst[0].prop = P_META_VARSRC;
                dst[0].ival = idx;
                dst[0].important = important;
                marker = 1;
            }
        }
        if (!cvr_resolve(val, resolved, sizeof resolved, vs)) {
            /* Unresolvable against the page-global table. With a marker the
             * element's own cascade may still resolve it, so it is not a drop;
             * without one it is invalid at computed-value time (CSS Variables 1). */
            if (!marker) drop_record(log, prop, val, CSS_DROP_BAD_VALUE);
            int inner = 0;
            int nu = (cap > marker) ? interpret_prop(prop, "unset", dst + marker, cap - marker, urltab, nurl, urlcap,
                                                     contenttab, ncontent, contentcap, &inner) : 0;
            for (int k = 0; k < nu; ++k) dst[marker + k].important = important;
            if (nu < 0) nu = 0;
            if (marker) dst[0].span = nu;
            return marker + nu;
        }
        use_val = resolved;
    } else if (csel_substr(val, "env(", 1)) {
        if (!cvr_resolve(val, resolved, sizeof resolved, vs)) {
            drop_record(log, prop, val, CSS_DROP_BAD_VALUE);
            return 0;
        }
        use_val = resolved;
    }

    /* Container query units depend on the element: keep the raw text (a var() marker is
     * reused, re-resolved always), and give the declaration its no-container meaning, the
     * small viewport (spec/css_length.md section 12). */
    char cqv[CSS_URL_MAX];
    if (cl_has_cq_units(use_val)) {
        if (marker) {
            dst[0].prop = P_META_CQSRC;
        } else if (rawsh != NULL && cap >= 2) {
            int idx = raw_add(rawsh, prop, strlen(prop), val, strlen(val));
            if (idx >= 0) {
                memset(&dst[0], 0, sizeof dst[0]);
                dst[0].prop = P_META_CQSRC;
                dst[0].ival = idx;
                dst[0].important = important;
                marker = 1;
            }
        }
        double fw, fh;
        sheet_viewport(rawsh, &fw, &fh);
        if (cl_cq_rewrite(use_val, -1.0, -1.0, fw, fh, cqv, sizeof cqv) == (size_t)-1) {
            if (!marker) drop_record(log, prop, val, CSS_DROP_BAD_VALUE);
            return marker;
        }
        use_val = cqv;
    }

    char picked[CSS_URL_MAX];
    double vw, vh;
    sheet_viewport(rawsh, &vw, &vh);
    const char *src_val = use_val;
    if (cb_math_pick(prop, use_val, vw, vh, picked, sizeof picked)) use_val = picked;

    int known = 1;
    int nw = interpret_prop(prop, use_val, dst + marker, cap - marker, urltab, nurl, urlcap,
                             contenttab, ncontent, contentcap, &known);
    if (nw == 0) {
        drop_record(log, prop, src_val,
                    known ? CSS_DROP_BAD_VALUE : CSS_DROP_UNKNOWN_PROP);
        if (src_val == resolved && known && cap > marker)   /* it came from a var(): unset, not dropped */
            nw = interpret_prop(prop, "unset", dst + marker, cap - marker, urltab, nurl, urlcap,
                                contenttab, ncontent, contentcap, &known);
    }
    for (int i = 0; i < nw; ++i) dst[marker + i].important = important;
    if (marker) dst[0].span = nw;
    return nw + marker;
}

void sheet_viewport(const css_sheet *sheet, double *w, double *h) {
    *w = (sheet != NULL && sheet->rw_vw_px > 0.0) ? sheet->rw_vw_px * 100.0
                                                  : (double)CSS_MEDIA_DEFAULT_WIDTH;
    *h = (sheet != NULL && sheet->rw_vh_px > 0.0) ? sheet->rw_vh_px * 100.0
                                                  : (double)CSS_MEDIA_DEFAULT_HEIGHT;
}

/* Splits a ';'-separated declaration block into dst (up to cap). Returns count.
 * tab/ntab is the custom-property table var() resolves against (NULL/0 when none,
 * e.g. an inline style resolved against a NULL sheet). urltab/nurl/urlcap is the
 * background-image url() pool (see P_BG_IMAGE_URL). */
size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                               const cvr_scope *vs, css_sheet *rawsh,
                               char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap,
                               char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap,
                               css_drop_log *log) {
    size_t count = 0, i = 0;
    while (i < n && count < cap) {
        size_t j = csel_decl_end(s, i, n, 0);
        count += (size_t)parse_one_decl(s + i, j - i, &dst[count], (int)(cap - count), vs, rawsh,
                                        urltab, nurl, urlcap, contenttab, ncontent, contentcap,
                                        log);
        i = (j < n) ? j + 1 : j;
    }
    return count;
}

/* Index of the next TOP-LEVEL comma of the selector list s[i,end), or end.
 * Commas inside (...) or [...] belong to a functional pseudo-class argument or an
 * attribute value, and quoted text is opaque (Selectors 4 4.1). Splitting on every
 * comma turned `*:not(div, .link)` into a bare `.link` rule. */
size_t sel_list_comma(const char *s, size_t i, size_t end) {
    int depth = 0;
    char quote = 0;
    for (; i < end; ++i) {
        char c = s[i];
        if (quote) {
            if (c == '\\' && i + 1 < end) ++i;
            else if (c == quote) quote = 0;
        } else if (c == '\\' && i + 1 < end) {
            ++i;                                  /* `\,` is part of an identifier */
        } else if (c == '"' || c == '\'') {
            quote = c;
        } else if (c == '(' || c == '[') {
            ++depth;
        } else if (c == ')' || c == ']') {
            if (depth > 0) --depth;
        } else if (c == ',' && depth == 0) {
            return i;
        }
    }
    return end;
}

/* Grows one string pool so at least CSS_POOL_HEADROOM slots are free, by
 * doubling up to hard_cap (spec/css.md "pools de cadenas"). On OOM or at the
 * cap the pool stays as it is: the emitters then fail closed on a full pool,
 * which is the old behaviour, never a write past it. */
static void pool_reserve(char (**pool)[CSS_URL_MAX], size_t n, size_t *cap, size_t hard_cap) {
    if (*cap >= hard_cap || *cap - n >= CSS_POOL_HEADROOM) return;
    size_t nc = (*cap == 0) ? CSS_POOL_INIT : *cap * 2;
    while (nc - n < CSS_POOL_HEADROOM && nc < hard_cap) nc *= 2;
    if (nc > hard_cap) nc = hard_cap;
    char (*g)[CSS_URL_MAX] = (char (*)[CSS_URL_MAX])realloc(*pool, nc * sizeof *g);
    if (g == NULL) return;
    *pool = g;
    *cap = nc;
}

static void sheet_pools_reserve(css_sheet *sh) {
    pool_reserve(&sh->bg_urls, sh->nbg_urls, &sh->bg_cap, CSS_MAX_BG_URLS);
    pool_reserve(&sh->content_urls, sh->ncontent_urls, &sh->content_cap, CSS_MAX_CONTENT_URLS);
}

/* Appends one parsed selector of the rule about to be added; 0 on OOM. */
static int push_sel(css_sheet *sh, css_sel *sel) {
    if (sh->nsels >= sh->sels_cap) {
        size_t nc = sh->sels_cap ? sh->sels_cap * 2 : CSS_INIT_SELS;
        css_sel **gr = (css_sel **)realloc(sh->sels, nc * sizeof *gr);
        if (gr == NULL) return 0;
        sh->sels = gr;
        sh->sels_cap = nc;
    }
    sel->rule = (int)sh->nrules;
    sel->layer = sh->cur_layer;
    sel->cq = sh->cur_cq;
    sel->pierces = sh->cur_layer == CAR_LAYER_USER ||
                   (sh->cur_layer != 0 && strcmp(sh->cur_layer_path, CSS_UA_LAYER) == 0) ||
                   csel_is_shadow_scoped(sel);
    sel->order = (int)sh->nsels;
    css_sel *dst = csel_compact_dup(sel);
    if (dst == NULL) return 0;
    sh->sels[sh->nsels++] = dst;
    return 1;
}

/* Appends every supported selector of the list s[ss,se), however long: a reset names some seventy
 * types and the last ones are the lists it exists for. */
static void push_selectors(css_sheet *sh, const char *s, size_t ss, size_t se) {
    csel_is_alt alts[CSEL_IS_MAX_ALT];
    css_sel sel;
    for (size_t i = ss; i < se; ) {
        size_t j = sel_list_comma(s, i, se), nalt = 0;
        if (csel_expand_is(s, i, j, alts, CSEL_IS_MAX_ALT, &nalt)) {
            /* :is()/:where() with a complex argument: its plain-selector rewrite, each
             * alternative with the original's specificity (spec/css_select.md). */
            for (size_t k = 0; k < nalt; ++k) {
                if (!csel_parse(alts[k].text, 0, strlen(alts[k].text), &sel)) continue;
                sel.spec = alts[k].spec;
                if (!push_sel(sh, &sel)) return;
            }
        } else if (csel_parse(s, i, j, &sel) && !push_sel(sh, &sel)) {
            return;
        }
        i = (j < se) ? j + 1 : j;
    }
}

static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log);

/* Adds a rule: selector list s[ss,se), declaration block s[ds,de). */
static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     size_t ds, size_t de, css_drop_log *log) {
    size_t first = sh->nsels;
    push_selectors(sh, s, ss, se);
    if (sh->nsels == first) return;  /* no supported selector: skip the whole rule */
    if (!add_rule_block(sh, s, ds, de, log))
        while (sh->nsels > first) free(sh->sels[--sh->nsels]);
}

/* The declaration block of the rule its selectors were just pushed for; 0 = no rule was added. */
static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log) {
    /* Interpret the block with GUARANTEED headroom, growing and retrying until the
     * result is provably complete: the rule is trusted only when it finishes with
     * CSS_DECL_SLOTS_MIN slots still free, which proves no declaration in it was
     * refused for want of room. Growing once per rule (the old behaviour) left the
     * free space cycling down to 1, and whichever rules landed there lost most of
     * their declarations without a trace. */
    size_t dstart = sh->ndecls;
    size_t dn = 0;
    for (;;) {
        size_t room = sh->decls_cap - dstart;
        if (room >= CSS_DECL_SLOTS_MIN) {
            /* The retry re-reads the same text, so the log has to be rewound with
             * it or the same drop would be counted once per attempt. Rewinding
             * n/total alone is NOT enough: buckets that already existed keep the
             * counts the failed attempt bumped (their rows never roll back), so a
             * retried rule over-counts exactly those buckets -- measured as a
             * transition-property 5->6 with the report total unchanged. Snapshot
             * the pre-existing bucket counts (and the string-pool cursors, which
             * leak slots the same way) and restore all of it. The scratch is
             * heap (no VLA) and lives only on the rare retry path. */
            size_t log_n = (log != NULL) ? log->n : 0;
            size_t log_total = (log != NULL) ? log->total : 0;
            int *log_counts = NULL;
            if (log != NULL && log_n > 0) {
                log_counts = (int *)malloc(log_n * sizeof *log_counts);
                if (log_counts != NULL)
                    for (size_t k = 0; k < log_n; ++k)
                        log_counts[k] = log->items[k].count;
            }
            size_t raw_n = sh->nraw;
            size_t nbg = sh->nbg_urls;
            size_t ncontent = sh->ncontent_urls;
            const cvr_scope vs = { &sh->vars, NULL, NULL, &sh->initial };
            sheet_pools_reserve(sh);
            dn = interpret_decls(s + ds, de - ds, &sh->decls[dstart], room, &vs, sh,
                                 sh->bg_urls, &sh->nbg_urls, sh->bg_cap,
                                 sh->content_urls, &sh->ncontent_urls, sh->content_cap, log);
            if (room - dn >= CSS_DECL_SLOTS_MIN) { free(log_counts); break; }
            if (log != NULL) {
                log->n = log_n;
                log->total = log_total;
                if (log_counts != NULL)
                    for (size_t k = 0; k < log_n; ++k)
                        log->items[k].count = log_counts[k];
            }
            free(log_counts);
            sh->nbg_urls = nbg;
            sh->ncontent_urls = ncontent;
            while (sh->nraw > raw_n) free(sh->raw[--sh->nraw]);
        }
        size_t nc = sh->decls_cap ? sh->decls_cap * 2 : CSS_INIT_DECLS;
        if (nc <= sh->decls_cap) return 0;                /* overflow: fail closed */
        css_decl *g = (css_decl *)realloc(sh->decls, nc * sizeof *g);
        if (g == NULL) return 0;
        /* V-002: zero the fresh region. The property emitters write only the fields
         * their property has -- `emil`, the font-relative coefficient, is written by
         * the LENGTH emitters alone -- so an unzeroed tail would hand a non-length
         * slot a coefficient made of whatever realloc returned, and the cascade
         * would then scale it by the element's font-size. */
        memset(g + sh->decls_cap, 0, (nc - sh->decls_cap) * sizeof *g);
        sh->decls = g;
        sh->decls_cap = nc;
        dn = 0;
    }
    if (dn == 0) return 0;

    sh->ndecls += dn;

    /* Grow rules array if needed. */
    if (sh->nrules >= sh->rules_cap) {
        size_t nc = sh->rules_cap ? sh->rules_cap * 2 : CSS_INIT_RULES;
        css_rule *g = (css_rule *)realloc(sh->rules, nc * sizeof *g);
        if (g == NULL) return 0;
        sh->rules = g;
        sh->rules_cap = nc;
    }
    size_t rule_idx = sh->nrules;
    sh->rules[rule_idx].start = dstart;
    sh->rules[rule_idx].count = dn;
    ++sh->nrules;
    return 1;
}

/* Skips an @-rule starting at s[i] ('@'): to the terminating ';' or past a
 * brace-balanced block. Returns the index just past it. */
static size_t skip_at_rule(const char *s, size_t i, size_t n) {
    while (i < n && s[i] != ';' && s[i] != '{') ++i;
    if (i < n && s[i] == ';') return i + 1;
    if (i < n && s[i] == '{') {
        int depth = 0;
        while (i < n) {
            if (s[i] == '{') ++depth;
            else if (s[i] == '}') { --depth; ++i; if (depth == 0) return i; continue; }
            ++i;
        }
    }
    return i;
}

/* Index just past the '}' that closes the block whose '{' is at s[open]. n if
 * unbalanced. */
static size_t block_end(const char *s, size_t open, size_t n) {
    int depth = 0;
    for (size_t i = open; i < n; ++i) {
        if (s[i] == '{') ++depth;
        else if (s[i] == '}') { --depth; if (depth == 0) return i + 1; }
    }
    return n;
}

/* --- @media query evaluation (Hito 23b). All inputs are bounded substrings; the
 * query never fetches and unknown features fail closed (do not match). --- */

/* A media query list s[a,b), evaluated by the Media Queries 4 module against the
 * render width (the only real datum, tanda 12) and the normalized desktop for
 * everything else (spec/css_mq.md). */
static int media_matches(const char *s, size_t a, size_t b, const css_media *m) {
    if (b < a) return 0;
    cmq_env env = { m->width_px, css_media_height(m), m->prefers_dark, m->print };
    return cmq_matches(s + a, b - a, &env);
}

/* True when s[i] ('@') begins an "@media" at-rule. */
static int at_is_media(const char *s, size_t i, size_t n) {
    static const char kw[5] = { 'm', 'e', 'd', 'i', 'a' };
    if (i + 6 > n) return 0;
    for (int k = 0; k < 5; ++k) if (csel_lower_ch(s[i + 1 + k]) != kw[k]) return 0;
    size_t j = i + 6;
    return j >= n || s[j] == ' ' || s[j] == '\t' || s[j] == '\n' || s[j] == '\r'
        || s[j] == '{' || s[j] == '(';
}

/* True when s[i] ('@') begins the at-keyword kw (lowercase, without '@') followed
 * by a delimiter. */
static int at_keyword(const char *s, size_t i, size_t n, const char *kw) {
    size_t k = strlen(kw);
    if (i + 1 + k > n) return 0;
    for (size_t j = 0; j < k; ++j) if (csel_lower_ch(s[i + 1 + j]) != kw[j]) return 0;
    size_t j = i + 1 + k;
    return j >= n || s[j] == ' ' || s[j] == '\t' || s[j] == '\n' || s[j] == '\r'
        || s[j] == '{' || s[j] == '(' || s[j] == ';';
}

/* @supports asks this engine, not a list: a declaration is supported iff the
 * property interpreter accepts it (a var() value only needs a known property --
 * it is valid at parse time). Scratch pools with zero capacity make a url() or a
 * content string fail closed without being stored anywhere. */
/* A page asks `@supports (-webkit-touch-callout: none)` to know which browser it is in, so a prefixed name is
 * supported only where Firefox takes it (its -webkit- aliases and its own -moz- names). */
static int prefixed_elsewhere(const char *prop) {
    static const char *const ALIAS[] = {
        "align-", "animation", "appearance", "backface-visibility", "background-", "border-", "box-align",
        "box-direction", "box-flex", "box-ordinal-group", "box-orient", "box-pack", "box-shadow", "box-sizing",
        "clip-path", "filter", "flex", "font-feature-settings", "justify-content", "line-clamp", "mask", "order",
        "perspective", "text-fill-color", "text-security", "text-size-adjust", "text-stroke", "transform",
        "transition", "user-select",
    };
    if (prop[0] != '-' || prop[1] == '-' || strncmp(prop, "-moz-", 5) == 0) return 0;
    if (strncmp(prop, "-webkit-", 8) != 0) return 1;
    for (size_t i = 0; i < sizeof ALIAS / sizeof *ALIAS; ++i)
        if (strncmp(prop + 8, ALIAS[i], strlen(ALIAS[i])) == 0) return 0;
    return 1;
}

static int supports_decl_ok(void *ctx, const char *prop, const char *val) {
    (void)ctx;
    if (prefixed_elsewhere(prop)) return 0;
    css_decl tmp[CSS_DECL_SLOTS_MIN];
    memset(tmp, 0, sizeof tmp);
    size_t nurl = 0, ncontent = 0;
    int known = 0;
    int nw = interpret_prop(prop, val, tmp, (int)CSS_DECL_SLOTS_MIN, NULL, &nurl, 0,
                            NULL, &ncontent, 0, &known);
    if (nw > 0) return 1;
    return known && csel_substr(val, "var(", 1);
}

static int supports_selector_ok(void *ctx, const char *sel) {
    (void)ctx;
    css_sel *scratch = (css_sel *)calloc(1, sizeof *scratch);   /* too large for the stack */
    if (scratch == NULL) return 0;
    int ok = csel_parse(sel, 0, strlen(sel), scratch);
    free(scratch);
    return ok;
}

static int supports_matches(const char *s, size_t a, size_t b) {
    static const car_ops ops = { supports_decl_ok, supports_selector_ok, NULL };
    return car_supports(s, a, b, &ops);
}

/* Locates the block of the at-rule whose prelude starts at s[p]: *q is the '{' or
 * ';' that ends the prelude. Returns 1 for a block (body_a, body_b and be set),
 * 0 for a statement or an unterminated prelude (be just past it). */
static int at_block(const char *s, size_t p, size_t end, size_t *q,
                    size_t *body_a, size_t *body_b, size_t *be) {
    size_t k = p;
    while (k < end && s[k] != '{' && s[k] != ';') ++k;
    *q = k;
    if (k < end && s[k] == '{') {
        *be = block_end(s, k, end);
        *body_a = k + 1;
        *body_b = (*be > *body_a) ? *be - 1 : *body_a;
        return 1;
    }
    *be = (k < end) ? k + 1 : end;
    return 0;
}

/* Stores the initial-value descriptor of `@property <name> { ... }` (prelude
 * s[pa,pb), body s[ba,bb)) in `initial`. A missing or empty descriptor stores
 * nothing (the property then has the guaranteed-invalid initial value). */
static void property_initial(const char *s, size_t pa, size_t pb, size_t ba, size_t bb,
                             cvr_table *initial) {
    while (pa < pb && (s[pa] == ' ' || s[pa] == '\t' || s[pa] == '\n' || s[pa] == '\r')) ++pa;
    while (pb > pa && (s[pb-1] == ' ' || s[pb-1] == '\t' || s[pb-1] == '\n' || s[pb-1] == '\r')) --pb;
    if (pb - pa < 3 || s[pa] != '-' || s[pa + 1] != '-') return;
    size_t i = ba;
    while (i < bb) {
        size_t j = csel_decl_end(s, i, bb, 0);
        size_t c = i;
        while (c < j && s[c] != ':') ++c;
        if (c < j) {
            size_t a = i, b = c;
            while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\n' || s[a] == '\r')) ++a;
            while (b > a && (s[b-1] == ' ' || s[b-1] == '\t' || s[b-1] == '\n' || s[b-1] == '\r')) --b;
            if (b - a == 13 && csel_span_eq(s + a, "initial-value", 13, 1)) {
                size_t va = c + 1, vb = j;
                while (va < vb && (s[va] == ' ' || s[va] == '\t' || s[va] == '\n' || s[va] == '\r')) ++va;
                while (vb > va && (s[vb-1] == ' ' || s[vb-1] == '\t' || s[vb-1] == '\n' || s[vb-1] == '\r')) --vb;
                (void)cvr_set(initial, s + pa, pb - pa, s + va, vb - va);
            }
        }
        i = (j < bb) ? j + 1 : j;
    }
}

/* Records an @container prelude under the condition the parser is inside and returns
 * its 1-based id, or 0 when it cannot be recorded (bound, OOM, oversized prelude). */
static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w) {
    if (len == 0 || len > CSS_CQ_TEXT_MAX || sh->ncq >= CSS_MAX_CQ) return 0;
    if (sh->ncq == sh->cqcap) {
        size_t nc = sh->cqcap ? sh->cqcap * 2 : 16;
        struct css_cq *g = (struct css_cq *)realloc(sh->cq, nc * sizeof *g);
        if (g == NULL) return 0;
        sh->cq = g;
        sh->cqcap = nc;
    }
    char *t = (char *)malloc(len + 1);
    if (t == NULL) return 0;
    memcpy(t, text, len);
    t[len] = '\0';
    sh->cq[sh->ncq].text = t;
    sh->cq[sh->ncq].parent = sh->cur_cq;
    sh->cq[sh->ncq].max_w = max_w;
    return (int)++sh->ncq;
}

/* Every @container condition from id outward holds for an element whose ancestor
 * containers are `scope`. A parent id is always smaller than its child's, so the walk
 * terminates. */
int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope) {
    while (id > 0) {
        if ((size_t)id > sheet->ncq) return 0;
        const struct css_cq *c = &sheet->cq[id - 1];
        if (!cmq_container_holds(c->text, strlen(c->text), scope, c->max_w)) return 0;
        if (c->parent >= id) return 0;
        id = c->parent;
    }
    return 1;
}

/* Registers the layer name s[a,b) (trimmed; empty = anonymous) nested under the
 * sheet's current layer, and returns its rank. When path_out is non-NULL it
 * receives the full dotted path, the prefix for layers nested inside it. */
static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,
                          char *path_out) {
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\n' || s[a] == '\r')) ++a;
    while (b > a && (s[b-1] == ' ' || s[b-1] == '\t' || s[b-1] == '\n' || s[b-1] == '\r')) --b;
    int rank;
    if (a == b) {
        rank = car_layer_rank(&sh->layers, "", 0);
        if (path_out != NULL) {
            if (rank >= 1 && (size_t)rank <= sh->layers.n)
                memcpy(path_out, sh->layers.name[rank - 1], CAR_LAYER_NAME_MAX);
            else
                path_out[0] = '\0';
        }
        return rank;
    }
    char path[CAR_LAYER_NAME_MAX];
    size_t pl = strlen(sh->cur_layer_path);
    size_t need = (pl ? pl + 1 : 0) + (b - a);
    if (need >= sizeof path) {
        if (path_out != NULL) path_out[0] = '\0';
        return CAR_MAX_LAYERS;
    }
    size_t o = 0;
    if (pl) { memcpy(path, sh->cur_layer_path, pl); o = pl; path[o++] = '.'; }
    memcpy(path + o, s + a, b - a);
    o += b - a;
    path[o] = '\0';
    rank = car_layer_rank(&sh->layers, path, o);
    if (path_out != NULL) memcpy(path_out, path, o + 1);
    return rank;
}

/* Structure-aware custom-property collection (see the block comment above
 * cvr_collect_decls): walks s[start,end) with the same @media gating as
 * parse_block (a non-matching block — e.g. a dark palette in a light render — is
 * skipped whole; other @-rules are opaque) and folds `--name: value` declarations
 * into tab only from rules with a root-scoped selector (selector_is_root_scoped
 * against root_scope). Runs BEFORE parse_block so every rule's var() references
 * resolve against the complete applicable table regardless of document order. */
void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                                        const css_media *m, const char *root_scope,
                                        cvr_table *tab, cvr_table *initial, int depth) {
    size_t i = start;
    while (i < end) {
        while (i < end && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')) ++i;
        if (i >= end) break;
        if (s[i] == '@') {
            if (at_is_media(s, i, end)) {
                size_t q = i + 6;
                while (q < end && s[q] != '{' && s[q] != ';') ++q;
                if (q < end && s[q] == '{') {
                    size_t be = block_end(s, q, end);
                    size_t body_start = q + 1;
                    size_t body_end = (be > body_start) ? be - 1 : body_start;
                    if (depth < CSS_MEDIA_MAX_DEPTH && media_matches(s, i + 6, q, m))
                        collect_custom_props_scoped(s, body_start, body_end, m,
                                                    root_scope, tab, initial, depth + 1);
                    i = be;
                    continue;
                }
                i = (q < end && s[q] == ';') ? q + 1 : end;
                continue;
            }
            /* @property --name { initial-value: v } (CSS Properties and Values
             * API 1 section 3): the value a var() sees when nothing declares the
             * name -- Tailwind v4's --tw-* defaults live only here. */
            if (at_keyword(s, i, end, "property")) {
                size_t q, ba, bb, be;
                if (at_block(s, i + 9, end, &q, &ba, &bb, &be) && initial != NULL)
                    property_initial(s, i + 9, q, ba, bb, initial);
                i = be;
                continue;
            }
            int is_layer = at_keyword(s, i, end, "layer");
            int is_supports = !is_layer && at_keyword(s, i, end, "supports");
            int is_container = !is_layer && !is_supports && at_keyword(s, i, end, "container");
            if (is_layer || is_supports || is_container) {
                size_t pre = i + (is_layer ? 6 : is_supports ? 9 : 10), q, ba, bb, be;
                if (at_block(s, pre, end, &q, &ba, &bb, &be) && depth < CSS_MEDIA_MAX_DEPTH &&
                    (is_layer || (is_supports && supports_matches(s, pre, q)) ||
                     (is_container && q > pre &&
                      cmq_container_surely(s + pre, q - pre, m->width_px))))
                    collect_custom_props_scoped(s, ba, bb, m, root_scope, tab, initial,
                                                depth + 1);
                i = be;
                continue;
            }
            i = skip_at_rule(s, i, end);
            continue;
        }
        if (s[i] == '}') { ++i; continue; }  /* stray */

        size_t ss = i;
        while (i < end && s[i] != '{' && s[i] != '}') ++i;
        if (i >= end || s[i] != '{') { if (i < end && s[i] == '}') ++i; continue; }
        size_t se = i;
        ++i;
        size_t ds = i;
        while (i < end && s[i] != '}') ++i;
        size_t de = i;
        if (i < end) ++i;

        /* Only a rule that declares a custom property can contribute one: most have no `--` at all,
         * and testing their selectors against the root is the cost of this whole pass. */
        if (!has_double_dash(s + ds, de > ds ? de - ds : 0)) continue;

        size_t p = ss;
        while (p < se) {
            size_t q = sel_list_comma(s, p, se);
            if (selector_is_root_scoped(s, p, q, root_scope) ||
                selector_matches_root(s, p, q, m, root_scope)) {
                cvr_collect_decls(tab, s, ds, de);
                break;
            }
            p = (q < se) ? q + 1 : q;
        }
    }
}

/* Parses rules in s[start,end). A matched @media block is descended into (bounded
 * depth); @import/@font-face/other @-rules and a non-matching @media are skipped. */
void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        const css_media *media, int depth, css_drop_log *log) {
    size_t i = start;
    while (i < end) {
        while (i < end && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')) ++i;
        if (i >= end) break;
        if (s[i] == '@') {
            if (at_is_media(s, i, end)) {
                size_t q = i + 6;
                while (q < end && s[q] != '{' && s[q] != ';') ++q;
                if (q < end && s[q] == '{') {
                    size_t be = block_end(s, q, end);     /* past the closing '}' */
                    size_t body_start = q + 1;
                    size_t body_end = (be > body_start) ? be - 1 : body_start;
                    if (depth < CSS_MEDIA_MAX_DEPTH && media_matches(s, i + 6, q, media))
                        parse_block(sh, s, body_start, body_end, media, depth + 1, log);
                    i = be;
                    continue;
                }
                i = (q < end && s[q] == ';') ? q + 1 : end;  /* @media with no block */
                continue;
            }
            /* @layer: a block is parsed inside its layer (its rules carry the rank,
             * which the cascade compares before specificity); a statement
             * `@layer a, b;` only fixes the order. CSS Cascade 5 section 6.4. */
            /* The user origin: only at the top level, and only the composer can spell it
                 * (every page-controlled text went through css_defang_origin). */
            if (depth == 0 && at_keyword(s, i, end, CSS_USER_ORIGIN_AT)) {
                size_t q, ba, bb, be;
                if (at_block(s, i + 1 + sizeof CSS_USER_ORIGIN_AT - 1, end, &q, &ba, &bb, &be)) {
                    int saved = sh->cur_layer;
                    sh->cur_layer = CAR_LAYER_USER;
                    parse_block(sh, s, ba, bb, media, depth + 1, log);
                    sh->cur_layer = saved;
                }
                i = be;
                continue;
            }
            if (at_keyword(s, i, end, "layer")) {
                size_t q, ba, bb, be;
                if (at_block(s, i + 6, end, &q, &ba, &bb, &be)) {
                    if (depth < CSS_MEDIA_MAX_DEPTH) {
                        int saved = sh->cur_layer;
                        char saved_path[CAR_LAYER_NAME_MAX];
                        memcpy(saved_path, sh->cur_layer_path, sizeof saved_path);
                        char path[CAR_LAYER_NAME_MAX];
                        int rank = layer_register(sh, s, i + 6, q, path);
                        sh->cur_layer = rank;
                        memcpy(sh->cur_layer_path, path, sizeof path);
                        parse_block(sh, s, ba, bb, media, depth + 1, log);
                        sh->cur_layer = saved;
                        memcpy(sh->cur_layer_path, saved_path, sizeof saved_path);
                    }
                } else if (q < end) {
                    size_t a = i + 6;
                    while (a < q) {
                        size_t c = a;
                        while (c < q && s[c] != ',') ++c;
                        (void)layer_register(sh, s, a, c, NULL);
                        a = c + 1;
                    }
                }
                i = be;
                continue;
            }
            /* @supports: parsed iff this engine supports the condition (CSS
             * Conditional 3 section 6) -- what it does not implement is false, so
             * the author's fallback for that case is what applies. */
            if (at_keyword(s, i, end, "supports")) {
                size_t q, ba, bb, be;
                if (at_block(s, i + 9, end, &q, &ba, &bb, &be) &&
                    depth < CSS_MEDIA_MAX_DEPTH && supports_matches(s, i + 9, q))
                    parse_block(sh, s, ba, bb, media, depth + 1, log);
                i = be;
                continue;
            }
            /* @container: its rules are kept, tagged with the condition, and gated per
             * element at match time against the element's real container when the engine
             * knows it, or the layout-free bound when it does not (spec/css_mq.md). A
             * condition the table cannot hold falls back to that bound here. */
            if (at_keyword(s, i, end, "container")) {
                size_t q, ba, bb, be;
                if (at_block(s, i + 10, end, &q, &ba, &bb, &be) && depth < CSS_MEDIA_MAX_DEPTH &&
                    q > i + 10) {
                    int id = cq_register(sh, s + i + 10, q - (i + 10), media->width_px);
                    if (id > 0) {
                        int saved = sh->cur_cq;
                        sh->cur_cq = id;
                        parse_block(sh, s, ba, bb, media, depth + 1, log);
                        sh->cur_cq = saved;
                    } else if (cmq_container_surely(s + i + 10, q - (i + 10), media->width_px)) {
                        parse_block(sh, s, ba, bb, media, depth + 1, log);
                    }
                }
                i = be;
                continue;
            }
            /* @font-face { font-family: ...; src: url(...); } — v1: only
             * font-family and src are captured; local() and other descriptors
             * are ignored. The caller resolves src_url against the page origin
             * and downloads the font file, same as background-image. */
            if (i + 9 < end && memcmp(s + i, "@font-face", 10) == 0
                && (s[i + 10] == ' ' || s[i + 10] == '\t' || s[i + 10] == '{')) {
                size_t ob = i + 10;
                while (ob < end && s[ob] != '{') ++ob;
                if (ob < end && s[ob] == '{') {
                    size_t be = block_end(s, ob, end);
                    size_t bstart = ob + 1;
                    size_t bend = (be > bstart) ? be - 1 : bstart;
                    char fam[CSS_TOK_MAX] = "";
                    char surl[CSS_URL_MAX] = "";
                    char lname[CSS_TOK_MAX] = "";
                    /* Manually scan for font-family: and src: url(...). */
                    size_t j = bstart;
                    while (j < bend) {
                        while (j < bend && (s[j] == ' ' || s[j] == '\t'
                               || s[j] == '\n' || s[j] == '\r')) ++j;
                        if (j >= bend) break;
                        size_t pstart = j;
                        while (j < bend && s[j] != ':') ++j;
                        if (j >= bend) break;
                        size_t pnlen = j - pstart;
                        size_t vstart = j + 1;
                        while (vstart < bend && (s[vstart] == ' '
                               || s[vstart] == '\t')) ++vstart;
                        /* Find end of value (; or end of block). */
                        size_t vend = vstart;
                        int paren_depth = 0;
                        while (vend < bend) {
                            if (paren_depth == 0 && s[vend] == ';') break;
                            if (s[vend] == '(') ++paren_depth;
                            if (s[vend] == ')' && paren_depth > 0) --paren_depth;
                            ++vend;
                        }
                        if (pnlen == 11 && memcmp(s + pstart, "font-family", 11) == 0) {
                            size_t qs = vstart, qe = vend;
                            if (vend - vstart >= 2 && (s[qs] == '\'' || s[qs] == '"'))
                                { ++qs; --qe; }
                            if (qe > qs) {
                                size_t fl = qe - qs;
                                if (fl >= CSS_TOK_MAX) fl = CSS_TOK_MAX - 1;
                                memcpy(fam, s + qs, fl);
                                fam[fl] = '\0';
                            }
                        } else if (pnlen == 3 && memcmp(s + pstart, "src", 3) == 0) {
                            /* The first url(...) is the download; the first
                             * local(...) names a local family. Each function is
                             * matched by NAME: taking whatever sat in the first
                             * parenthesis captured local("Arial")'s argument as
                             * if it were a URL. */
                            for (size_t k = vstart; k < vend; ++k) {
                                int is_url = (k + 4 <= vend &&
                                              csel_lower_ch(s[k]) == 'u' &&
                                              csel_lower_ch(s[k + 1]) == 'r' &&
                                              csel_lower_ch(s[k + 2]) == 'l' && s[k + 3] == '(');
                                int is_loc = (k + 6 <= vend &&
                                              csel_lower_ch(s[k]) == 'l' &&
                                              csel_lower_ch(s[k + 1]) == 'o' &&
                                              csel_lower_ch(s[k + 2]) == 'c' &&
                                              csel_lower_ch(s[k + 3]) == 'a' &&
                                              csel_lower_ch(s[k + 4]) == 'l' && s[k + 5] == '(');
                                if (!is_url && !is_loc) continue;
                                if (k > vstart && (csel_ident_ch(s[k - 1]) || s[k - 1] == '-'))
                                    continue;
                                size_t us = k + (is_url ? 4 : 6);
                                size_t ue = us;
                                while (ue < vend && s[ue] != ')') ++ue;
                                size_t a = us, b = ue;
                                while (a < b && (s[a] == ' ' || s[a] == '\t')) ++a;
                                while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t')) --b;
                                if (is_loc && b - a >= 2 && (s[a] == '"' || s[a] == '\''))
                                    { ++a; --b; }
                                if (is_url && surl[0] == '\0' && a < b && ue - us < CSS_URL_MAX) {
                                    memcpy(surl, s + us, ue - us);
                                    surl[ue - us] = '\0';
                                } else if (is_loc && lname[0] == '\0' && a < b &&
                                           b - a < CSS_TOK_MAX) {
                                    for (size_t q = 0; q < b - a; ++q)
                                        lname[q] = (char)csel_lower_ch(s[a + q]);
                                    lname[b - a] = '\0';
                                }
                                k = ue;
                            }
                        }
                        j = (vend < bend) ? vend + 1 : bend;
                    }
                    /* The family registers even when no src bytes were kept
                     * (data: URLs exceed the capture cap by design, local()
                     * yields none): the painter matches elements by family
                     * hash, and the trusted parent rescans the same bytes for
                     * the download (spec/webfont.md b3b). An empty src_url
                     * simply never resolves worker-side. */
                    /* A family split by unicode-range repeats its block per subset. */
                    size_t dup = 0;
                    while (dup < sh->nfont_faces && strcmp(sh->font_faces[dup].family, fam) != 0) ++dup;
                    int known = dup < sh->nfont_faces &&
                                (sh->font_faces[dup].src_url[0] != '\0' || surl[0] == '\0');
                    if (fam[0] != '\0' && !known && sh->nfont_faces < CSS_MAX_FONT_FACES) {
                        memcpy(sh->font_faces[sh->nfont_faces].family, fam, sizeof fam);
                        memcpy(sh->font_faces[sh->nfont_faces].src_url, surl, sizeof surl);
                        memcpy(sh->font_faces[sh->nfont_faces].local_name, lname, sizeof lname);
                        sh->nfont_faces++;
                    }
                    i = be;
                    continue;
                }
            }
            /* R1b: @keyframes name { percentage { decls } ... } */
            if (i + 9 < end && memcmp(s + i, "@keyframes", 10) == 0 &&
                (s[i + 10] == ' ' || s[i + 10] == '\t')) {
                size_t ns = i + 11;
                while (ns < end && (s[ns] == ' ' || s[ns] == '\t')) ++ns;
                size_t ne = ns;
                while (ne < end && s[ne] != ' ' && s[ne] != '\t' && s[ne] != '{') ++ne;
                size_t be = 0;
                if (ne > ns && sh->nkeyframes < CSS_MAX_KEYFRAMES) {
                    char kname[CSS_TOK_MAX];
                    size_t kn = ne - ns;
                    if (kn >= sizeof kname) kn = sizeof kname - 1;
                    memcpy(kname, s + ns, kn);
                    kname[kn] = '\0';
                    size_t ob = ne;
                    while (ob < end && s[ob] != '{') ++ob;
                    if (ob < end) {
                        be = block_end(s, ob, end);
                        /* Parse stops: 0% { ... } 100% { ... } */
                        size_t kp = ob + 1, ke = be - 1;
                        int nst = 0;
                        while (kp < ke && nst < CSS_MAX_KEYFRAME_STOPS) {
                            while (kp < ke && (s[kp] == ' ' || s[kp] == '\t' || s[kp] == '\n')) ++kp;
                            if (kp >= ke || (s[kp] >= '0' && s[kp] <= '9') ||
                                (s[kp] == 'f' && ke - kp >= 4 && memcmp(s + kp, "from", 4) == 0) ||
                                (s[kp] == 't' && ke - kp >= 2 && memcmp(s + kp, "to", 2) == 0)) {
                                double pct;
                                if (s[kp] == 'f') { pct = 0.0; kp += 4; }
                                else if (s[kp] == 't') { pct = 100.0; kp += 2; }
                                else { double d; const char *ep;
                                       if (!parse_num(s + kp, &d, &ep)) break;
                                       pct = d; kp = (size_t)(ep - s); }
                                while (kp < ke && s[kp] != '{') ++kp;
                                if (kp >= ke) break;
                                size_t db = kp + 1;
                                size_t de2 = db;
                                while (de2 < ke && s[de2] != '}') ++de2;
                                /* Parse inner declarations to extract opacity */
                                css_decl kdecls[CSS_MAX_KEYFRAME_DECLS] = { { 0 } };  /* V-002: zero EVERY field, so a field added to css_decl cannot reintroduce the hole */
                                const cvr_scope kvs = { &sh->vars, NULL, NULL, NULL };
                                /* No content-string pool here: a zero-capacity
                                 * counter makes `content` fail closed. A NULL one
                                 * was dereferenced (SIGSEGV on hostile CSS). */
                                size_t kncontent = 0;
                                sheet_pools_reserve(sh);
                                int nd = interpret_decls(s + db, de2 - db,
                                    kdecls, CSS_MAX_KEYFRAME_DECLS, &kvs, NULL,
                                    sh->bg_urls, &sh->nbg_urls, sh->bg_cap,
                                    NULL, &kncontent, 0, log);
                                int kop = -1, kbg = -1, kfg = -1, ktx = CSS_LEN_UNSET, kty = CSS_LEN_UNSET, ksx = 0, ksy = 0, krot = 0;
                                for (int dd = 0; dd < nd; ++dd) {
                                    int p = kdecls[dd].prop;
                                    if (p == P_OPACITY)
                                        kop = kdecls[dd].ival;
                                    else if (p == P_BG)
                                        kbg = kdecls[dd].ival;
                                    else if (p == P_COLOR)
                                        kfg = kdecls[dd].ival;
                                    else if (kdecls[dd].ival != CSS_LEN_UNSET && (p == P_TRANSFORM_TX || p == P_INDIV_TX))
                                        ktx = kdecls[dd].ival;
                                    else if (kdecls[dd].ival != CSS_LEN_UNSET && (p == P_TRANSFORM_TY || p == P_INDIV_TY))
                                        kty = kdecls[dd].ival;
                                    else if (kdecls[dd].ival != CSS_LEN_UNSET && (p == P_TRANSFORM_SX || p == P_INDIV_SX))
                                        ksx = kdecls[dd].ival;
                                    else if (kdecls[dd].ival != CSS_LEN_UNSET && (p == P_TRANSFORM_SY || p == P_INDIV_SY))
                                        ksy = kdecls[dd].ival;
                                    else if (kdecls[dd].ival != CSS_LEN_UNSET && (p == P_TRANSFORM_ROTATE || p == P_INDIV_ROTATE))
                                        krot = kdecls[dd].ival;
                                }
                                int kfi = sh->nkeyframes;
                                sh->keyframes[kfi].stops[nst].pct = pct;
                                sh->keyframes[kfi].stops[nst].opacity = kop;
                                sh->keyframes[kfi].stops[nst].bg_color = kbg;
                                sh->keyframes[kfi].stops[nst].fg_color = kfg;
                                sh->keyframes[kfi].stops[nst].transform_tx = ktx;
                                sh->keyframes[kfi].stops[nst].transform_ty = kty;
                                sh->keyframes[kfi].stops[nst].transform_sx = ksx;
                                sh->keyframes[kfi].stops[nst].transform_sy = ksy;
                                sh->keyframes[kfi].stops[nst].transform_rotate = krot;
                                ++nst;
                                kp = de2 + 1;
                            } else break;
                        }
                        if (nst >= 2) {
                            memcpy(sh->keyframes[sh->nkeyframes].name, kname, kn + 1);
                            sh->keyframes[sh->nkeyframes].nstops = nst;
                            ++sh->nkeyframes;
                        }
                    }
                }
                i = (be > 0) ? be : skip_at_rule(s, i, end);
                continue;
            }
            i = skip_at_rule(s, i, end);
            continue;
        }
        if (s[i] == '}') { ++i; continue; }  /* stray */

        size_t ss = i;
        while (i < end && s[i] != '{' && s[i] != '}') ++i;
        if (i >= end || s[i] != '{') { if (i < end && s[i] == '}') ++i; continue; }
        size_t se = i;     /* at '{' */
        ++i;
        size_t ds = i;
        while (i < end && s[i] != '}') ++i;
        size_t de = i;     /* at '}' or end */
        if (i < end) ++i;
        add_rule(sh, s, ss, se, ds, de, log);
    }
}
