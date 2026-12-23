/*
 * css_dispatch — the property dispatch: maps a property name and value to the
 * css_decl slots it writes (css_prop_to_decls), vendor prefixes and drop reports.
 */

#include "css_internal.h"


/* Properties that are valid CSS but change nothing in a static, non-interactive
 * render: scrolling affordances, compositor hints, text-size inflation and
 * accessibility/speech hints. Names are given WITHOUT a vendor prefix (the dispatch
 * strips it first). Recognising them keeps `@supports` truthful and leaves the drop
 * log listing only real gaps. A prefix entry ends in '-'. */
static int is_inert_prop(const char *prop) {
    static const char *const EXACT[] = {
        "will-change", "scrollbar-width", "scrollbar-color", "scrollbar-gutter",
        "font-smoothing", "osx-font-smoothing", "tap-highlight-color", "overflow-scrolling",
        "text-size-adjust", "overflow-style", "speak", "view-transition-name",
        "contain-intrinsic-size", "contain-intrinsic-width", "contain-intrinsic-height",
        "touch-callout", "user-drag", "scroll-timeline", "view-timeline",
        /* tanda 83: a container/anchor NAME or TYPE changes nothing by itself -- the
         * queries that read it are evaluated (or not) on their own;
         * the rendering hints below are quality knobs with no geometry or colour. */
        "anchor-name", "anchor-scope",
        "position-try-fallbacks", "position-try-order", "position-try", "position-visibility",
        "text-rendering", "forced-color-adjust", "print-color-adjust", "color-adjust",
        "interpolate-size",
    };
    static const char *const PREFIX[] = { "scroll-margin", "scroll-padding", "scroll-snap-" };
    for (size_t i = 0; i < sizeof EXACT / sizeof *EXACT; ++i)
        if (strcmp(prop, EXACT[i]) == 0) return 1;
    for (size_t i = 0; i < sizeof PREFIX / sizeof *PREFIX; ++i)
        if (strncmp(prop, PREFIX[i], strlen(PREFIX[i])) == 0) return 1;
    return 0;
}

/* One scroll-margin/-padding side (spec/scroll_req.md 3). Padding is non-negative and its
 * `auto` is the initial value (it claims the slot, like any CSS-wide keyword). */
static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding) {
    if (padding && csel_ci_eq(v, "auto")) v = "initial";
    return emit_len(dst, cap, slot, v, 0, padding ? 0 : 1);
}

/* scroll-margin[-top|-bottom|-block[-start|-end]] and the scroll-padding twins. Only the
 * block axis matters to a vertical scroll; the inline sides return 0 (the caller marks them
 * inert). The 1-4 value shorthand follows margin's (top, right, bottom, left) rule. All
 * sides must parse or nothing is written (a shorthand is atomic). */
static int expand_scroll_box(const char *prop, const char *val, css_decl *dst, int cap) {
    int padding = (prop[7] == 'p');
    const char *side = prop + (padding ? 14 : 13);
    int st = padding ? P_SCROLL_PT : P_SCROLL_MT, sb = padding ? P_SCROLL_PB : P_SCROLL_MB;
    if (strcmp(side, "-top") == 0 || strcmp(side, "-block-start") == 0)
        return emit_scroll_side(dst, cap, st, val, padding);
    if (strcmp(side, "-bottom") == 0 || strcmp(side, "-block-end") == 0)
        return emit_scroll_side(dst, cap, sb, val, padding);
    if (strcmp(side, "") != 0 && strcmp(side, "-block") != 0) return 0;
    char tok[4][CSS_VAL_TOK_MAX];
    int nt = 0;
    const char *p = val;
    while (nt < 4 && next_ws_token(&p, tok[nt], sizeof tok[nt])) ++nt;
    while (*p == ' ' || *p == '\t') ++p;
    int block = (side[0] != '\0');
    if (nt == 0 || *p != '\0' || (block && nt > 2)) return 0;
    const char *top = tok[0];
    const char *bottom = block ? tok[nt == 2 ? 1 : 0] : tok[nt >= 3 ? 2 : 0];
    if (cap < 2) return 0;
    int a = emit_scroll_side(dst, cap, st, top, padding);
    if (a <= 0) return 0;
    int b = emit_scroll_side(dst + a, cap - a, sb, bottom, padding);
    if (b <= 0) return 0;
    if (!block) {   /* the inline sides must still be valid for the declaration to be */
        css_decl scratch[2];
        for (int i = 1; i < nt; ++i) {
            if (i == 2) continue;
            if (emit_scroll_side(scratch, 2, st, tok[i], padding) <= 0) return 0;
        }
    }
    return a + b;
}

/* Where the last top-level comma item of a list starts; v itself when there is one item. */
static const char *last_comma_item(const char *v) {
    const char *last = v;
    int depth = 0;
    char q = 0;
    for (const char *p = v; *p != '\0'; ++p) {
        if (q != 0) {
            if (*p == '\\' && p[1] != '\0') ++p;
            else if (*p == q) q = 0;
        } else if (*p == '"' || *p == '\'') q = *p;
        else if (*p == '(') ++depth;
        else if (*p == ')') --depth;
        else if (*p == ',' && depth == 0) last = p + 1;
    }
    while (*last == ' ' || *last == '\t') ++last;
    return last;
}

/* background-color belongs to the FINAL layer of the shorthand (Backgrounds 3 section 3.10), while
 * the image painted is the first one's: a page writes its glows first and its colour last. */
static void final_layer_color(const char *whole, css_decl *dst, int n,
                              char (*urltab)[CSS_URL_MAX], const size_t *nurl, size_t urlcap) {
    const char *last = last_comma_item(whole);
    if (last == whole) return;
    css_decl tmp[CSS_DECL_SLOTS_MIN];
    memset(tmp, 0, sizeof tmp);
    size_t nu = (nurl != NULL) ? *nurl : 0;   /* its image is not painted: the pool does not grow */
    const int m = expand_background(last, tmp, (int)CSS_DECL_SLOTS_MIN, urltab, &nu, urlcap);
    for (int i = 0; i < m; ++i)
        for (int k = 0; (tmp[i].prop == P_BG || tmp[i].prop == P_BG_ALPHA) && k < n; ++k)
            if (dst[k].prop == tmp[i].prop) dst[k].ival = tmp[i].ival;
}

static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap,
                           char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap,
                           int *known) {
    if (known != NULL) *known = 1;
    /*
     * A vendor-prefixed property IS the standard property: `-webkit-transform`
     * and `transform` are the same declaration, and every engine treats the
     * prefixed spelling as an alias. Dropping them cost ~900 declarations in the
     * parity corpus alone -- -webkit-transform (88), -moz-border-radius (70),
     * -webkit-border-radius (69), -webkit-box-shadow (44), -webkit/-moz-
     * box-sizing (26, and that one is geometry, not paint).
     *
     * The rule is exactly "strip the prefix and ask again", ONCE, and the alias
     * table falls out of the dispatch below instead of being a second list that
     * goes stale. Since 2026-10-09 the stripped 2012 tweener names (`flex-pack`,
     * `flex-order`, `flex-align`, `flex-line-pack`, `flex-item-align`,
     * `flex-positive`, `flex-negative`, `flex-preferred-size`) and the 2009
     * `box-pack`/`box-align` DO dispatch -- to the modern slots, with the exact
     * historical value grammar (`justify` IS `space-between`, `distribute` IS
     * `space-around`; Flexbox CR 2012 8.2), not a guess. See spec/css.md.
     *
     * `--x` is a custom property, not a vendor prefix, and is excluded by
     * requiring a letter after the leading '-'.
     */
    if (prop[0] == '-' && prop[1] != '\0' && prop[1] != '-') {
        static const char *const VENDOR[] = { "-webkit-", "-moz-", "-ms-", "-o-" };
        for (size_t v = 0; v < sizeof VENDOR / sizeof *VENDOR; ++v) {
            size_t plen = strlen(VENDOR[v]);
            if (strncmp(prop, VENDOR[v], plen) != 0) continue;
            const char *bare = prop + plen;
            /* Once only: a doubly-prefixed name is not a property, and
             * recursing on it would be a loop with attacker-chosen depth. */
            if (bare[0] == '\0' || bare[0] == '-') return 0;
            return interpret_prop(bare, val, dst, cap, urltab, nurl, urlcap,
                                  contenttab, ncontent, contentcap, known);
        }
        if (known != NULL) *known = 0;
        return 0;   /* an unknown vendor prefix: fail closed */
    }

    /* Query containers: the grammar is css_mq's; this only lays the slots out. */
    if (strncmp(prop, "container", 9) == 0) {
        int type = CMQ_CT_NORMAL, has_type = 0, has_names = 0, n = 0;
        unsigned names[CMQ_CONTAINER_NAMES];
        if (!cmq_container_decl(prop, val, &type, names, &has_type, &has_names) ||
            cap < 1 + CMQ_CONTAINER_NAMES)
            return 0;
        if (has_type) {
            memset(&dst[n], 0, sizeof dst[n]);
            dst[n].prop = P_CONTAINER_TYPE; dst[n].ival = type; ++n;
        }
        if (has_names) {
            static const int slot[CMQ_CONTAINER_NAMES] = { P_CONTAINER_NAME0, P_CONTAINER_NAME1 };
            for (int k = 0; k < CMQ_CONTAINER_NAMES; ++k, ++n) {
                memset(&dst[n], 0, sizeof dst[n]);
                dst[n].prop = slot[k]; dst[n].ival = (int)names[k];
            }
        }
        return n;
    }

    /* CSS Grid 1 section 10.2: `grid-column-gap` / `grid-row-gap` are the legacy
     * spellings of `column-gap` / `row-gap`. A rename, asked again once. */
    if (strncmp(prop, "grid-", 5) == 0) {
        const char *std = (strcmp(prop, "grid-column-gap") == 0) ? "column-gap"
                        : (strcmp(prop, "grid-row-gap") == 0)    ? "row-gap" : NULL;
        if (std != NULL)
            return interpret_prop(std, val, dst, cap, urltab, nurl, urlcap,
                                  contenttab, ncontent, contentcap, known);
    }

    /* Logical BORDERS (CSS Logical 1 section 6), in the same horizontal-tb LTR
     * mapping the logical margins/paddings below use: block-start = top,
     * block-end = bottom, inline-start = left, inline-end = right. Like a vendor
     * prefix this is a RENAME, asked again once, so every border longhand grammar
     * is the physical one's. ~500 declarations of github's design system alone. */
    if (strncmp(prop, "border-block", 12) == 0 || strncmp(prop, "border-inline", 13) == 0) {
        static const struct { const char *lg; const char *a; const char *b; } LB[] = {
            { "border-block-start",  "border-top",    NULL },
            { "border-block-end",    "border-bottom", NULL },
            { "border-inline-start", "border-left",   NULL },
            { "border-inline-end",   "border-right",  NULL },
            { "border-block",        "border-top",    "border-bottom" },
            { "border-inline",       "border-left",   "border-right" },
        };
        for (size_t k = 0; k < sizeof LB / sizeof *LB; ++k) {
            size_t ll = strlen(LB[k].lg);
            if (strncmp(prop, LB[k].lg, ll) != 0) continue;
            const char *rest = prop + ll;   /* "", "-width", "-style" or "-color" */
            if (rest[0] != '\0' && strcmp(rest, "-width") != 0 && strcmp(rest, "-style") != 0
                && strcmp(rest, "-color") != 0)
                continue;
            char pa[40], pb[40];
            if (snprintf(pa, sizeof pa, "%s%s", LB[k].a, rest) >= (int)sizeof pa) return 0;
            if (LB[k].b == NULL)
                return interpret_prop(pa, val, dst, cap, urltab, nurl, urlcap,
                                      contenttab, ncontent, contentcap, known);
            if (snprintf(pb, sizeof pb, "%s%s", LB[k].b, rest) >= (int)sizeof pb) return 0;
            /* The two-sided shorthand: a longhand takes `start [end]`, the
             * border shorthand one value for both sides. */
            char v1[CSS_VAL_TOK_MAX], v2[CSS_VAL_TOK_MAX];
            const char *va = val, *vb = val;
            if (rest[0] != '\0') {
                const char *q = val;
                if (!next_ws_token(&q, v1, sizeof v1)) return 0;
                va = v1;
                vb = next_ws_token(&q, v2, sizeof v2) ? v2 : v1;
            }
            int n1 = interpret_prop(pa, va, dst, cap, urltab, nurl, urlcap,
                                    contenttab, ncontent, contentcap, known);
            if (n1 <= 0) return 0;
            int n2 = interpret_prop(pb, vb, dst + n1, cap - n1, urltab, nurl, urlcap,
                                    contenttab, ncontent, contentcap, known);
            return (n2 > 0) ? n1 + n2 : 0;
        }
    }

    /* Box model: margins allow 'auto' and negatives; padding/width neither. The
     * shorthands expand; the longhands and width/max-width emit one. */
    if (strcmp(prop, "margin") == 0)  return expand_box4(val, P_MARGIN_TOP, 1, 1, dst, cap);
    if (strcmp(prop, "padding") == 0) return expand_box4(val, P_PAD_TOP, 0, 0, dst, cap);
    if (strcmp(prop, "margin-top") == 0)     return emit_len(dst, cap, P_MARGIN_TOP, val, 1, 1);
    if (strcmp(prop, "margin-right") == 0)   return emit_len(dst, cap, P_MARGIN_RIGHT, val, 1, 1);
    if (strcmp(prop, "margin-bottom") == 0)  return emit_len(dst, cap, P_MARGIN_BOTTOM, val, 1, 1);
    if (strcmp(prop, "margin-left") == 0)    return emit_len(dst, cap, P_MARGIN_LEFT, val, 1, 1);
    if (strcmp(prop, "padding-top") == 0)    return emit_len(dst, cap, P_PAD_TOP, val, 0, 0);
    if (strcmp(prop, "padding-right") == 0)  return emit_len(dst, cap, P_PAD_RIGHT, val, 0, 0);
    if (strcmp(prop, "padding-bottom") == 0) return emit_len(dst, cap, P_PAD_BOTTOM, val, 0, 0);
    if (strcmp(prop, "padding-left") == 0)   return emit_len(dst, cap, P_PAD_LEFT, val, 0, 0);
    /* width/max-width and every other box length go through the one
     * <length-percentage> emitter: the % half is carried symbolically and
     * resolved against the containing block at layout time. */
    if (strcmp(prop, "width") == 0)     return emit_len(dst, cap, P_WIDTH, val, AUTO_RESET, 0);
    if (strcmp(prop, "max-width") == 0) return emit_len(dst, cap, P_MAXWIDTH, val, AUTO_RESET_NONE, 0);
    if (strcmp(prop, "min-width") == 0) return emit_len(dst, cap, P_MINWIDTH, val, AUTO_RESET, 0);
    if (strcmp(prop, "height") == 0)    return emit_len(dst, cap, P_HEIGHT, val, AUTO_RESET, 0);
    if (strcmp(prop, "min-height") == 0)return emit_len(dst, cap, P_MINHEIGHT, val, AUTO_RESET, 0);
    if (strcmp(prop, "max-height") == 0)return emit_len(dst, cap, P_MAXHEIGHT, val, AUTO_RESET_NONE, 0);

    /* Logical properties (2026-07-10): physical horizontal-tb LTR mapping (the
     * engine has no writing-mode, and the cascade interprets values before it
     * knows the element's resolved direction -- see spec/css.md). */
    if (strcmp(prop, "margin-inline-start") == 0)  return emit_len(dst, cap, P_MARGIN_LEFT, val, 1, 1);
    if (strcmp(prop, "margin-inline-end") == 0)    return emit_len(dst, cap, P_MARGIN_RIGHT, val, 1, 1);
    if (strcmp(prop, "margin-block-start") == 0)   return emit_len(dst, cap, P_MARGIN_TOP, val, 1, 1);
    if (strcmp(prop, "margin-block-end") == 0)     return emit_len(dst, cap, P_MARGIN_BOTTOM, val, 1, 1);
    if (strcmp(prop, "margin-inline") == 0)  return expand_box2(val, P_MARGIN_LEFT, P_MARGIN_RIGHT, 1, 1, dst, cap);
    if (strcmp(prop, "margin-block") == 0)   return expand_box2(val, P_MARGIN_TOP, P_MARGIN_BOTTOM, 1, 1, dst, cap);
    if (strcmp(prop, "padding-inline-start") == 0) return emit_len(dst, cap, P_PAD_LEFT, val, 0, 0);
    if (strcmp(prop, "padding-inline-end") == 0)   return emit_len(dst, cap, P_PAD_RIGHT, val, 0, 0);
    if (strcmp(prop, "padding-block-start") == 0)  return emit_len(dst, cap, P_PAD_TOP, val, 0, 0);
    if (strcmp(prop, "padding-block-end") == 0)    return emit_len(dst, cap, P_PAD_BOTTOM, val, 0, 0);
    if (strcmp(prop, "padding-inline") == 0) return expand_box2(val, P_PAD_LEFT, P_PAD_RIGHT, 0, 0, dst, cap);
    if (strcmp(prop, "padding-block") == 0)  return expand_box2(val, P_PAD_TOP, P_PAD_BOTTOM, 0, 0, dst, cap);
    if (strcmp(prop, "inset-inline-start") == 0)   return emit_len(dst, cap, P_INSET_LEFT, val, 1, 1);
    if (strcmp(prop, "inset-inline-end") == 0)     return emit_len(dst, cap, P_INSET_RIGHT, val, 1, 1);
    if (strcmp(prop, "inset-block-start") == 0)    return emit_len(dst, cap, P_INSET_TOP, val, 1, 1);
    if (strcmp(prop, "inset-block-end") == 0)      return emit_len(dst, cap, P_INSET_BOTTOM, val, 1, 1);
    if (strcmp(prop, "inset-inline") == 0)   return expand_box2(val, P_INSET_LEFT, P_INSET_RIGHT, 1, 1, dst, cap);
    if (strcmp(prop, "inset-block") == 0)    return expand_box2(val, P_INSET_TOP, P_INSET_BOTTOM, 1, 1, dst, cap);
    if (strcmp(prop, "inline-size") == 0)     return emit_len(dst, cap, P_WIDTH, val, AUTO_RESET, 0);
    if (strcmp(prop, "block-size") == 0)      return emit_len(dst, cap, P_HEIGHT, val, AUTO_RESET, 0);
    if (strcmp(prop, "min-inline-size") == 0) return emit_len(dst, cap, P_MINWIDTH, val, AUTO_RESET, 0);
    if (strcmp(prop, "max-inline-size") == 0) return emit_len(dst, cap, P_MAXWIDTH, val, AUTO_RESET_NONE, 0);
    if (strcmp(prop, "min-block-size") == 0)  return emit_len(dst, cap, P_MINHEIGHT, val, AUTO_RESET, 0);
    if (strcmp(prop, "max-block-size") == 0)  return emit_len(dst, cap, P_MAXHEIGHT, val, AUTO_RESET_NONE, 0);

    /* Multi-slot shorthands (2026-07-10): two-value gap, place-*, font. */
    if (strcmp(prop, "gap") == 0 || strcmp(prop, "grid-gap") == 0)
        return expand_gap(val, dst, cap);
    if (strcmp(prop, "place-items") == 0 || strcmp(prop, "place-content") == 0 ||
        strcmp(prop, "place-self") == 0)
        return expand_place(prop, val, dst, cap);
    if (strcmp(prop, "font") == 0)
        return expand_font(val, dst, cap, contenttab, ncontent, contentcap);
    if (strcmp(prop, "transform") == 0) return expand_transform(val, dst, cap);
    if (strcmp(prop, "transform-origin") == 0) return expand_transform_origin(val, dst, cap);
    if (strcmp(prop, "clip") == 0)   return expand_clip(val, dst, cap);
    if (strcmp(prop, "clip-path") == 0) return expand_clip_path(val, dst, cap);

    /* Text-presentation extensions whose value may legitimately be 0 or negative
     * (so they bypass the generic ival<0 drop, like the box-model lengths). */
    if (strcmp(prop, "text-shadow") == 0)    return expand_shadow(val, dst, cap);
    if (strcmp(prop, "letter-spacing") == 0) return emit_spacing(dst, cap, P_LETTERSPACING, val);
    if (strcmp(prop, "word-spacing") == 0)   return emit_spacing(dst, cap, P_WORDSPACING, val);
    if (strcmp(prop, "text-indent") == 0)    return emit_len(dst, cap, P_TEXTINDENT, val, 0, 1);

    /* Layout box properties whose value may be negative or a sentinel (insets allow
     * auto + negatives; z-index/order are signed; flex-basis can be auto), or which
     * expand to several slots (border / box-shadow / outline / flex). */
    if (strcmp(prop, "top") == 0)     return emit_len(dst, cap, P_INSET_TOP, val, 1, 1);
    if (strcmp(prop, "right") == 0)   return emit_len(dst, cap, P_INSET_RIGHT, val, 1, 1);
    if (strcmp(prop, "bottom") == 0)  return emit_len(dst, cap, P_INSET_BOTTOM, val, 1, 1);
    if (strcmp(prop, "left") == 0)    return emit_len(dst, cap, P_INSET_LEFT, val, 1, 1);
    if (strcmp(prop, "inset") == 0)   return expand_box4(val, P_INSET_TOP, 1, 1, dst, cap);
    if (strcmp(prop, "z-index") == 0) {
        int o;
        if (cap < 1 || !interp_int(val, &o)) return 0;
        dst[0].prop = P_ZINDEX; dst[0].ival = o; return 1;
    }
    if (strcmp(prop, "order") == 0) {
        int o;
        if (cap < 1 || !interp_int(val, &o)) return 0;
        dst[0].prop = P_ORDER; dst[0].ival = o; return 1;
    }
    if (strcmp(prop, "flex-basis") == 0) {
        int o;
        if (cap < 1 || !interp_flex_basis(val, &o)) return 0;
        dst[0].prop = P_FLEX_BASIS; dst[0].ival = o; return 1;
    }
    if (strcmp(prop, "flex") == 0)         return expand_flex(val, dst, cap);
    if (strcmp(prop, "border") == 0)        return expand_border_shorthand(val, 0xF, dst, cap);
    if (strcmp(prop, "border-top") == 0)    return expand_border_shorthand(val, 0x1, dst, cap);
    if (strcmp(prop, "border-right") == 0)  return expand_border_shorthand(val, 0x2, dst, cap);
    if (strcmp(prop, "border-bottom") == 0) return expand_border_shorthand(val, 0x4, dst, cap);
    if (strcmp(prop, "border-left") == 0)   return expand_border_shorthand(val, 0x8, dst, cap);
    if (strcmp(prop, "border-width") == 0)  return expand_quad(val, P_BW_TOP, interp_bw_tok, dst, cap);
    if (strcmp(prop, "border-style") == 0)  return expand_quad(val, P_BS_TOP, interp_bs_tok, dst, cap);
    if (strcmp(prop, "border-color") == 0)  return expand_quad(val, P_BC_TOP, interp_bc_tok, dst, cap);
    if (strcmp(prop, "box-shadow") == 0)    return expand_box_shadow(val, dst, cap);
    if (strcmp(prop, "outline") == 0)       return expand_outline(val, dst, cap);
    if (strcmp(prop, "columns") == 0)       return expand_columns(val, dst, cap);
    /* flex-flow: <'flex-direction'> || <'flex-wrap'>, in either order. Dropping
     * it silently lost BOTH the axis and the wrapping of every container written
     * with the shorthand. */
    if (strcmp(prop, "flex-flow") == 0)     return expand_flex_flow(val, dst, cap);
    if (strcmp(prop, "column-rule") == 0)   return expand_column_rule(val, dst, cap);
    /* border-radius: the shorthand plus the four physical corners and the eight
     * logical spellings, all mapped onto the same four slots (horizontal-tb LTR,
     * like the rest of the logical properties here). Before this the shorthand
     * kept only ONE value and every corner longhand was dropped whole -- 158
     * declarations in the parity corpus alone. */
    if (strcmp(prop, "border-radius") == 0) return expand_border_radius(val, dst, cap);
    if (strcmp(prop, "border-top-left-radius") == 0)
        return emit_radius_corner(dst, cap, P_BORDER_RADIUS, val);
    if (strcmp(prop, "border-top-right-radius") == 0)
        return emit_radius_corner(dst, cap, P_RADIUS_TR, val);
    if (strcmp(prop, "border-bottom-right-radius") == 0)
        return emit_radius_corner(dst, cap, P_RADIUS_BR, val);
    if (strcmp(prop, "border-bottom-left-radius") == 0)
        return emit_radius_corner(dst, cap, P_RADIUS_BL, val);
    /* The pre-standard Gecko/Presto corner spellings put the corner LAST
     * (`border-radius-topright`), which is why stripping the vendor prefix and
     * asking again does not find them -- the bare name is a different name, not the
     * standard one. They are the same property with the same value grammar, so the
     * mapping is a rename, not an invented rule (unlike the IE10 tweener flexbox
     * names, whose VALUES differ and which therefore stay dropped). */
    if (strcmp(prop, "border-radius-topleft") == 0)
        return emit_radius_corner(dst, cap, P_BORDER_RADIUS, val);
    if (strcmp(prop, "border-radius-topright") == 0)
        return emit_radius_corner(dst, cap, P_RADIUS_TR, val);
    if (strcmp(prop, "border-radius-bottomright") == 0)
        return emit_radius_corner(dst, cap, P_RADIUS_BR, val);
    if (strcmp(prop, "border-radius-bottomleft") == 0)
        return emit_radius_corner(dst, cap, P_RADIUS_BL, val);
    if (strcmp(prop, "border-start-start-radius") == 0)
        return emit_radius_corner(dst, cap, P_BORDER_RADIUS, val);
    if (strcmp(prop, "border-start-end-radius") == 0)
        return emit_radius_corner(dst, cap, P_RADIUS_TR, val);
    if (strcmp(prop, "border-end-end-radius") == 0)
        return emit_radius_corner(dst, cap, P_RADIUS_BR, val);
    if (strcmp(prop, "border-end-start-radius") == 0)
        return emit_radius_corner(dst, cap, P_RADIUS_BL, val);
    if (strcmp(prop, "outline-offset") == 0) return emit_len(dst, cap, P_OUTLINE_OFFSET, val, 0, 1);
    if (strcmp(prop, "outline-width") == 0) {
        int o = interp_bwidth1(val);
        if (o < 0) return 0;
        dst[0].prop = P_OUTLINE_W; dst[0].ival = o; return 1;
    }
    if (strcmp(prop, "outline-style") == 0) {
        int o = interp_outline_style(val);
        if (o < 0) return 0;
        dst[0].prop = P_OUTLINE_S; dst[0].ival = o; return 1;
    }
    if (strcmp(prop, "outline-color") == 0) {
        int o = interp_color(val);
        if (o < 0) return 0;
        dst[0].prop = P_OUTLINE_C; dst[0].ival = o; return 1;
    }
    if (strcmp(prop, "overflow") == 0)      return expand_overflow(val, dst, cap);
    if (strcmp(prop, "background-color") == 0) {
        /* Longhand: color + its rgba()/hsla() alpha (2026-07-19). Alpha is
         * always emitted -- a plain color's UNSET resets a lower-tier alpha,
         * matching how the color slot itself overwrites. */
        if (cap < 2) return 0;
        int o = interp_bg(val);
        if (!color_ok(o)) return 0;
        dst[0].prop = P_BG;       dst[0].ival = o;
        dst[1].prop = P_BG_ALPHA; dst[1].ival = bg_alpha_of(val);
        return 2;
    }
    /* mask: alpha gradients only (css_mask.c, spec/css_mask.md). The -webkit- spelling reaches
     * here without its prefix; its composite vocabulary (xor, source-in, ...) is accepted. */
    if (cm_is_mask_prop(prop)) {
        int n = cm_expand(prop, val, dst, cap, 1);
        int img = (strcmp(prop, "mask") == 0 || strcmp(prop, "mask-image") == 0);
        if (n > 0 && img && cap - n >= 1 + CSS_MASK_GEO_N)
            n += emit_mask_image(prop, val, dst + n, cap - n, urltab, nurl, urlcap);
        return n;
    }
    if (strcmp(prop, "mask-size") == 0 || strcmp(prop, "mask-position") == 0 ||
        strcmp(prop, "mask-repeat") == 0)
        return expand_mask_geometry(prop, val, dst, cap);
    if (strcmp(prop, "background") == 0)
    {
        /* One background layer is painted: the first, the one background-image keeps too.
         * The list is cut at its first top-level comma (a comma inside a function or a
         * string is not a separator). */
        size_t vlen = strlen(val);
        char *layer = NULL;
        const char *whole = val;
        if (memchr(val, ',', vlen) != NULL && vlen != (size_t)-1) {
            layer = malloc(vlen + 1);
            if (layer == NULL) return 0;
            first_comma_item(val, layer, vlen + 1);
            val = layer;
        }
        int n = expand_background(val, dst, cap, urltab, nurl, urlcap);
        if (n > 0 && !css_wide_keyword(val)) n += expand_background_layer(val, dst + n, cap - n);
        free(layer);
        if (n > 0) final_layer_color(whole, dst, n, urltab, nurl, urlcap);
        return n;
    }
    if (strcmp(prop, "background-image") == 0)
        return expand_bg_image(val, dst, cap, urltab, nurl, urlcap);
    if (strcmp(prop, "grid-template-columns") == 0)
        return expand_grid_template_cols(val, dst, cap);

    int prop_id, ival;
    if (strcmp(prop, "color") == 0) {
        /* `color` inherits: a CSS-wide keyword means "the parent's", which the
         * cascade carries as the currentColor sentinel (in `color` the two are the
         * same thing); `initial` too, since the engine's initial colour is the
         * inherited default. Written (wide == 2), not just claimed. */
        if (css_wide_keyword(val)) {
            dst[0].prop = P_COLOR;
            dst[0].ival = CC_COLOR_CURRENT;
            dst[0].wide = 2;
            return 1;
        }
        prop_id = P_COLOR;    ival = cv_text_color(val);
    }
    else if (strcmp(prop, "text-align") == 0)        { prop_id = P_ALIGN;    ival = interp_align(val); }
    /* font-size emits TWO pairs (percent + absolute flag) so the cascade keeps them
     * in lock-step, exactly like aspect-ratio's num/den below. */
    else if (strcmp(prop, "font-size") == 0) {
        int fabs_flag;
        int fs = interp_fontsize_ex(val, &fabs_flag);
        if (fs < 0) return 0;
        if (cap < 2) return 0;
        dst[0].prop = P_FONTSIZE; dst[0].ival = fs;
        dst[1].prop = P_FONTABS;  dst[1].ival = fabs_flag;
        return 2;
    }
    else if (strcmp(prop, "line-height") == 0)       {
        int lh = interp_lineheight(val);
        if (lh == -1 || cap < 1) return 0;
        dst[0].prop = P_LINEHEIGHT;
        dst[0].ival = lh;
        dst[0].emil = cb_lineheight_is_length(val, lh);
        return 1;
    }
    else if (strcmp(prop, "font-weight") == 0)       { prop_id = P_WEIGHT;   ival = interp_weight(val); }
    else if (strcmp(prop, "font-style") == 0)        { prop_id = P_STYLE;    ival = interp_style(val); }
    else if (strcmp(prop, "text-decoration") == 0 ||
             strcmp(prop, "text-decoration-line") == 0) {
        /* A CSS-wide keyword resolves to `none` here (wide == 2 writes it): the
         * initial value, and what `inherit` takes from any parent that is not
         * itself decorated -- the case `a{text-decoration:inherit}` in every reset
         * is written for. Claiming without writing let the link underline back. */
        if (css_wide_keyword(val)) {
            dst[0].prop = P_TEXTDECO;
            dst[0].ival = 0;
            dst[0].wide = 2;
            return 1;
        }
        prop_id = P_TEXTDECO; ival = interp_textdeco(val);
    }
    else if (strcmp(prop, "text-decoration-color") == 0) { prop_id = P_TEXTDECO_COLOR; ival = interp_color(val); }
    else if (strcmp(prop, "text-decoration-style") == 0) { prop_id = P_TEXTDECO_STYLE; ival = interp_textdeco_style(val); }
    else if (strcmp(prop, "text-decoration-thickness") == 0) { prop_id = P_TEXTDECO_THICKNESS; ival = interp_textdeco_thickness(val); }
    /* aspect-ratio emits TWO property-value pairs (num + den) so the cascade can
     * keep them in lock-step; the only caller that drops > 1 decl (var() in
     * shorthand expansion) sees the same order in parse_one_decl's fall-through. */
    else if (strcmp(prop, "aspect-ratio") == 0) {
        int num, den;
        interp_aspect_ratio(val, &num, &den);
        if (cap < 2) return 0;
        dst[0].prop = P_ASPECT_NUM; dst[0].ival = num;
        dst[1].prop = P_ASPECT_DEN; dst[1].ival = den;
        return 2;
    }
    else if (strcmp(prop, "display") == 0)           { prop_id = P_DISPLAY;  ival = interp_display(val); }
    else if (strcmp(prop, "column-gap") == 0)         { prop_id = P_GAP;      ival = interp_gap(val); }
    else if (strcmp(prop, "justify-content") == 0)    { prop_id = P_JUSTIFY;  ival = interp_justify(val); }
    else if (strcmp(prop, "font-family") == 0)
        return expand_fontfamily(val, dst, cap, contenttab, ncontent, contentcap);
    else if (strcmp(prop, "text-transform") == 0)     { prop_id = P_TEXTTRANSFORM; ival = interp_texttransform(val); }
    else if (strcmp(prop, "opacity") == 0)            { prop_id = P_OPACITY;       ival = interp_opacity(val); }
    else if (strcmp(prop, "vertical-align") == 0)     return expand_valign(val, dst, cap);
    else if (strcmp(prop, "white-space") == 0)        { prop_id = P_WHITESPACE;    ival = interp_whitespace(val); }
    else if (strcmp(prop, "text-wrap") == 0 || strcmp(prop, "text-wrap-style") == 0) {
        /* Only the balance style changes layout here; every other keyword is a
         * real value that resets an inherited balance. `nowrap` (a text-wrap-mode)
         * also turns balancing off; the mode itself still rides white-space. */
        prop_id = P_TEXT_BALANCE;
        if (csel_ci_eq(val, "balance")) ival = 1;
        else if (csel_ci_eq(val, "wrap") || csel_ci_eq(val, "nowrap") ||
                 csel_ci_eq(val, "pretty") || csel_ci_eq(val, "stable") ||
                 csel_ci_eq(val, "auto")) ival = 0;
        else ival = -1;
    }
    else if (strcmp(prop, "tab-size") == 0)            { prop_id = P_TABSIZE;       ival = interp_tabsize(val); }
    else if (strcmp(prop, "direction") == 0)           { prop_id = P_DIRECTION;     ival = interp_direction(val); }
    else if (strcmp(prop, "list-style-type") == 0 ||
             strcmp(prop, "list-style") == 0)          { prop_id = P_LISTSTYLE;     ival = interp_liststyle(val); }
    else if (strcmp(prop, "position") == 0)            { prop_id = P_POSITION;      ival = interp_position(val); }
    else if (strcmp(prop, "box-sizing") == 0)          { prop_id = P_BOXSIZING;     ival = interp_boxsizing(val); }
    else if (strcmp(prop, "line-clamp") == 0 ||
             strcmp(prop, "-webkit-line-clamp") == 0) { prop_id = P_LINE_CLAMP;
        /* Same positive-<integer>-or-none grammar as column-count, and the same
         * anti-DoS cap: a clamp of 10000 lines is not a clamp. */
        ival = csel_ci_eq(val, "none") ? 0 : interp_column_count(val);
        if (ival < 0) return 0; }
    else if (strcmp(prop, "column-count") == 0)        { prop_id = P_COLUMN_COUNT; ival = interp_column_count(val); if (ival < 0) return 0; }
    else if (strcmp(prop, "column-width") == 0)        { prop_id = P_COLUMN_WIDTH; ival = interp_column_width(val); if (ival < 0) return 0; }
    else if (strcmp(prop, "column-fill") == 0)         { prop_id = P_COLUMN_FILL;
        ival = csel_ci_eq(val, "balance") ? CSS_CF_BALANCE
             : csel_ci_eq(val, "auto")    ? CSS_CF_AUTO : -1; }
    else if (strcmp(prop, "column-span") == 0)         { prop_id = P_COLUMN_SPAN;
        ival = csel_ci_eq(val, "none") ? CSS_CSP_NONE
             : csel_ci_eq(val, "all")  ? CSS_CSP_ALL : -1; }
    else if (strcmp(prop, "column-rule-width") == 0)   { prop_id = P_COLRULE_W; ival = interp_bwidth1(val); }
    else if (strcmp(prop, "column-rule-style") == 0)   { prop_id = P_COLRULE_S; ival = interp_border_style(val); }
    else if (strcmp(prop, "column-rule-color") == 0)   { prop_id = P_COLRULE_C; ival = interp_color(val); }
    else if (strcmp(prop, "border-top-width") == 0)    { prop_id = P_BW_TOP;        ival = interp_bwidth1(val); }
    else if (strcmp(prop, "border-right-width") == 0)  { prop_id = P_BW_RIGHT;      ival = interp_bwidth1(val); }
    else if (strcmp(prop, "border-bottom-width") == 0) { prop_id = P_BW_BOTTOM;     ival = interp_bwidth1(val); }
    else if (strcmp(prop, "border-left-width") == 0)   { prop_id = P_BW_LEFT;       ival = interp_bwidth1(val); }
    else if (strcmp(prop, "border-top-style") == 0)    { prop_id = P_BS_TOP;        ival = interp_border_style(val); }
    else if (strcmp(prop, "border-right-style") == 0)  { prop_id = P_BS_RIGHT;      ival = interp_border_style(val); }
    else if (strcmp(prop, "border-bottom-style") == 0) { prop_id = P_BS_BOTTOM;     ival = interp_border_style(val); }
    else if (strcmp(prop, "border-left-style") == 0)   { prop_id = P_BS_LEFT;       ival = interp_border_style(val); }
    else if (strcmp(prop, "border-top-color") == 0)    { prop_id = P_BC_TOP;        ival = interp_border_color(val); }
    else if (strcmp(prop, "border-right-color") == 0)  { prop_id = P_BC_RIGHT;      ival = interp_border_color(val); }
    else if (strcmp(prop, "border-bottom-color") == 0) { prop_id = P_BC_BOTTOM;     ival = interp_border_color(val); }
    else if (strcmp(prop, "border-left-color") == 0)   { prop_id = P_BC_LEFT;       ival = interp_border_color(val); }
    else if (strcmp(prop, "flex-grow") == 0)           { prop_id = P_FLEX_GROW;     ival = interp_flex_factor(val); }
    else if (strcmp(prop, "flex-shrink") == 0)         { prop_id = P_FLEX_SHRINK;   ival = interp_flex_factor(val); }
    else if (strcmp(prop, "align-items") == 0)         { prop_id = P_ALIGN_ITEMS;   ival = interp_align_kw(val, 0, 0); }
    else if (strcmp(prop, "align-self") == 0)          { prop_id = P_ALIGN_SELF;    ival = interp_align_kw(val, 1, 0); }
    else if (strcmp(prop, "align-content") == 0)       { prop_id = P_ALIGN_CONTENT; ival = interp_align_kw(val, 0, 1); }
    else if (strcmp(prop, "justify-items") == 0)       { prop_id = P_JUSTIFY_ITEMS; ival = interp_align_kw(val, 0, 0); }
    else if (strcmp(prop, "justify-self") == 0)        { prop_id = P_JUSTIFY_SELF;  ival = interp_align_kw(val, 1, 0); }
    else if (strcmp(prop, "flex-direction") == 0)      { prop_id = P_FLEX_DIR;      ival = interp_flex_direction(val); }
    else if (strcmp(prop, "box-orient") == 0)          { prop_id = P_FLEX_DIR;      ival = interp_box_orient(val); }
    /* 2012 tweener item/container properties (spec/css.md 2026-10-09): the
     * stripped -ms-/-webkit-box- names land here via strip-prefix-and-ask-again
     * and reuse the modern interpreters and slots outright. */
    else if (strcmp(prop, "flex-order") == 0) {
        int o;
        if (cap < 1 || !interp_int(val, &o)) return 0;
        dst[0].prop = P_ORDER; dst[0].ival = o; return 1;
    }
    else if (strcmp(prop, "flex-positive") == 0)      { prop_id = P_FLEX_GROW;     ival = interp_flex_factor(val); }
    else if (strcmp(prop, "flex-negative") == 0)      { prop_id = P_FLEX_SHRINK;   ival = interp_flex_factor(val); }
    else if (strcmp(prop, "flex-preferred-size") == 0) {
        int o;
        if (cap < 1 || !interp_flex_basis(val, &o)) return 0;
        dst[0].prop = P_FLEX_BASIS; dst[0].ival = o; return 1;
    }
    else if (strcmp(prop, "flex-align") == 0
             || strcmp(prop, "box-align") == 0)       { prop_id = P_ALIGN_ITEMS;   ival = interp_align_kw(val, 0, 0); }
    else if (strcmp(prop, "flex-item-align") == 0)   { prop_id = P_ALIGN_SELF;    ival = interp_align_kw(val, 1, 0); }
    else if (strcmp(prop, "flex-pack") == 0
             || strcmp(prop, "box-pack") == 0)        { prop_id = P_JUSTIFY;       ival = interp_flex_pack(val); }
    else if (strcmp(prop, "flex-line-pack") == 0)    { prop_id = P_ALIGN_CONTENT; ival = interp_flex_line_pack(val); }
    else if (strcmp(prop, "flex-wrap") == 0)           { prop_id = P_FLEX_WRAP;     ival = interp_flex_wrap(val); }
    else if (strcmp(prop, "grid-column-start") == 0 || strcmp(prop, "grid-column-end") == 0 ||
             strcmp(prop, "grid-row-start") == 0 || strcmp(prop, "grid-row-end") == 0) {
        prop_id = (prop[5] == 'c') ? ((prop[12] == 's') ? P_GRID_COL_START : P_GRID_COL_END)
                                   : ((prop[9] == 's') ? P_GRID_ROW_START : P_GRID_ROW_END);
        int side;
        if (!fx_grid_line_side(val, &side)) return 0;
        dst[0].prop = prop_id;
        dst[0].ival = side;
        return 1;
    }
    else if (strcmp(prop, "grid-template-rows") == 0)
        return cb_expand_grid_template_rows(val, dst, cap);
    else if (strcmp(prop, "row-gap") == 0)             { prop_id = P_ROW_GAP;       ival = interp_gap(val); }
    else if (strcmp(prop, "grid-auto-flow") == 0)      { prop_id = P_GRID_FLOW;     ival = interp_grid_flow(val); }
    else if (strcmp(prop, "float") == 0)               { prop_id = P_FLOAT;         ival = interp_float(val); }
    else if (strcmp(prop, "clear") == 0)               { prop_id = P_CLEAR;         ival = interp_clear(val); }
    else if (strcmp(prop, "visibility") == 0)          { prop_id = P_VISIBILITY;    ival = interp_visibility(val); }
    else if (strcmp(prop, "overflow-x") == 0)          { prop_id = P_OVERFLOW_X;    ival = interp_overflow(val); }
    else if (strcmp(prop, "overflow-y") == 0)          { prop_id = P_OVERFLOW_Y;    ival = interp_overflow(val); }
    else if (strcmp(prop, "cursor") == 0)              { prop_id = P_CURSOR;        ival = interp_cursor(val); }
    else if (strcmp(prop, "text-overflow") == 0)       { prop_id = P_TEXT_OVERFLOW; ival = interp_text_overflow(val); }
    else if (strcmp(prop, "word-break") == 0)          { prop_id = P_WORD_BREAK;    ival = interp_word_break(val); }
    else if (strcmp(prop, "overflow-wrap") == 0 ||
             strcmp(prop, "word-wrap") == 0)            { prop_id = P_WORD_BREAK;    ival = interp_overflow_wrap(val); }
    else if (strcmp(prop, "border-collapse") == 0)      { prop_id = P_BORDER_COLLAPSE; ival = interp_border_collapse(val); }
    else if (strcmp(prop, "border-spacing") == 0)       { prop_id = P_BORDER_SPACING;  ival = interp_border_spacing(val); }
    else if (strcmp(prop, "empty-cells") == 0)           { prop_id = P_EMPTY_CELLS;     ival = interp_empty_cells(val); }
    else if (strcmp(prop, "caption-side") == 0)          { prop_id = P_CAPTION_SIDE;    ival = interp_caption_side(val); }
    else if (strcmp(prop, "table-layout") == 0)          { prop_id = P_TABLE_LAYOUT;    ival = interp_table_layout(val); }
    else if (strcmp(prop, "font-variant") == 0)          { prop_id = P_FONT_VARIANT;    ival = interp_font_variant(val); }
    else if (strcmp(prop, "hyphens") == 0)               { prop_id = P_HYPHENS;         ival = interp_hyphens(val); }
    else if (strcmp(prop, "user-select") == 0)           { prop_id = P_USER_SELECT;     ival = interp_user_select(val); }
    else if (strcmp(prop, "caret-color") == 0) {
        int o = interp_caret_color(val);
        if (o != CSS_LEN_AUTO && o < 0) return 0;
        dst[0].prop = P_CARET_COLOR; dst[0].ival = o; return 1;
    }
    else if (strcmp(prop, "appearance") == 0)            { prop_id = P_APPEARANCE;      ival = interp_appearance(val); }
    else if (strcmp(prop, "pointer-events") == 0)        { prop_id = P_POINTER_EVENTS;  ival = interp_pointer_events(val); }
    /* One background layer is painted: the first, the one background-image keeps
     * too, so a multi-layer list's per-layer properties take their first item. */
    else if (strcmp(prop, "background-repeat") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        prop_id = P_BG_REPEAT; ival = interp_bg_repeat2(first);
    }
    else if (strcmp(prop, "background-size") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        return expand_bg_size(first, dst, cap);
    }
    else if (strcmp(prop, "background-clip") == 0 ||
             strcmp(prop, "-webkit-background-clip") == 0)
                                                        { prop_id = P_BG_CLIP;       ival = interp_bg_clip(val); }
    else if (strcmp(prop, "-webkit-text-fill-color") == 0 ||
             strcmp(prop, "text-fill-color") == 0) {
        /* transparent (CC_COLOR_TRANSPARENT, negative) must survive: the generic
         * `ival < 0` drop below would eat it. currentColor is a no-op (the fill
         * IS the element color) and junk fails closed, both dropped here. */
        int o = interp_color(val);
        if (o == -1 || o == CC_COLOR_CURRENT) return 0;
        dst[0].prop = P_TEXT_FILL; dst[0].ival = o; return 1;
    }
    else if (strcmp(prop, "fill") == 0) {
        /* SVG `fill` on an element tints its inline-<svg> shapes that carry no fill
         * of their own. currentColor stays a sentinel (the painter substitutes the
         * element colour); junk/none fail closed to unset (the SVG default black). */
        int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);
        if (o == -1) return 0;
        prop_id = P_SVG_FILL; ival = o;
    }
    else if (strcmp(prop, "stroke") == 0) {
        /* SVG 2 13.2: <paint> -- a colour, currentColor, or none. url() paint
         * servers have no form here (fail closed). */
        int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);
        if (o == -1) return 0;
        prop_id = P_SVG_STROKE; ival = o;
    }
    else if (strcmp(prop, "stroke-width") == 0) {
        /* A <length> or a bare number (user units = px for an inline icon), kept in
         * hundredths so `1.5` survives; negative is invalid. */
        double num;
        const char *end;
        int o = -1;
        if (parse_num(val, &num, &end) && num >= 0.0) {
            while (*end == ' ') ++end;
            if (*end == '\0') o = (int)(num * 100.0 + 0.5);
            else { int px; if (interp_len(val, 0, &px) && px >= 0) o = px * 100; }
            if (csel_ci_eq(end, "px")) o = (int)(num * 100.0 + 0.5);
        }
        if (o < 0 || o > 100000) return 0;
        prop_id = P_SVG_STROKE_W; ival = o;
    }
    else if (strcmp(prop, "background-origin") == 0)    { prop_id = P_BG_ORIGIN;     ival = interp_bg_origin(val); }
    else if (strcmp(prop, "background-attachment") == 0){ prop_id = P_BG_ATTACHMENT; ival = interp_bg_attachment(val); }
    else if (strcmp(prop, "isolation") == 0)            { prop_id = P_ISOLATION;     ival = interp_isolation(val); }
    else if (strcmp(prop, "contain") == 0)              { prop_id = P_CONTAIN;       ival = interp_contain(val); }
    else if (strcmp(prop, "content-visibility") == 0)   { prop_id = P_CONTENT_VISIBILITY; ival = interp_content_visibility(val); }
    else if (strcmp(prop, "image-rendering") == 0)      { prop_id = P_IMAGE_RENDERING;    ival = interp_image_rendering(val); }
    else if (strcmp(prop, "color-scheme") == 0)         { prop_id = P_COLOR_SCHEME;       ival = interp_color_scheme(val); }
    else if (strcmp(prop, "accent-color") == 0) {
        int o = interp_accent_color(val);
        if (o != CSS_LEN_AUTO && o < 0) return 0;
        dst[0].prop = P_ACCENT_COLOR; dst[0].ival = o; return 1;
    }
    else if (strcmp(prop, "print-color-adjust") == 0)   { prop_id = P_PRINT_COLOR_ADJUST;   ival = interp_print_color_adjust(val); }
    else if (strcmp(prop, "forced-color-adjust") == 0)  { prop_id = P_FORCED_COLOR_ADJUST;  ival = interp_forced_color_adjust(val); }
    else if (strcmp(prop, "mix-blend-mode") == 0)       { prop_id = P_MIX_BLEND_MODE;   ival = interp_mix_blend_mode(val); }
    else if (strcmp(prop, "object-fit") == 0)           { prop_id = P_OBJECT_FIT;       ival = interp_object_fit(val); }
    else if (strcmp(prop, "object-position") == 0)      { prop_id = P_OBJECT_POS;       ival = interp_object_pos(val); }
    else if (strcmp(prop, "list-style-position") == 0)  { prop_id = P_LIST_STYLE_POS;   ival = interp_list_style_pos(val); }
    else if (strcmp(prop, "font-kerning") == 0)         { prop_id = P_FONT_KERNING;     ival = interp_font_kerning(val); }
    else if (strcmp(prop, "text-rendering") == 0)       { prop_id = P_TEXT_RENDERING;   ival = interp_text_rendering(val); }
    else if (strcmp(prop, "font-stretch") == 0)         { prop_id = P_FONT_STRETCH;     ival = interp_font_stretch(val); }
    else if (strcmp(prop, "resize") == 0)               { prop_id = P_RESIZE;           ival = interp_resize(val); }
    else if (strcmp(prop, "scroll-behavior") == 0)      { prop_id = P_SCROLL_BEHAVIOR;  ival = interp_scroll_behavior(val); }
    else if (strcmp(prop, "touch-action") == 0)         { prop_id = P_TOUCH_ACTION;     ival = interp_touch_action(val); }
    else if (strcmp(prop, "overscroll-behavior") == 0)  { prop_id = P_OVERSCROLL_BEHAVIOR; ival = interp_overscroll_behavior(val); }
    else if (strcmp(prop, "backface-visibility") == 0)  { prop_id = P_BACKFACE_VISIBILITY; ival = interp_backface_visibility(val); }
    else if (strcmp(prop, "animation") == 0)
        return expand_animation(val, dst, cap);
    else if (strcmp(prop, "animation-duration") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int ms = interp_time_ms(first);
        if (ms < 0) return 0;
        dst[0].prop = P_ANIM_DURATION; dst[0].ival = ms; return 1;
    }
    else if (strcmp(prop, "animation-name") == 0) {
        /* store name in ival as first-char encoding for cascade; the full
         * name string is recovered later from sheet->keyframes[] by matching
         * first character + length (see resolve_anim_keyframes). */
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        if (first[0] == '\0') return 0;
        int enc = (int)(first[0]) | ((int)(strlen(first) > 63 ? 63 : strlen(first)) << 8);
        dst[0].prop = P_ANIM_NAME; dst[0].ival = enc; return 1;
    }
    else if (strcmp(prop, "animation-iteration-count") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        if (csel_ci_eq(first, "infinite")) { dst[0].prop = P_ANIM_ITERS; dst[0].ival = -1; return 1; }
        double d; const char *e;
        if (!parse_num(first, &d, &e) || *e != '\0' || d < 0.0) return 0;
        dst[0].prop = P_ANIM_ITERS; dst[0].ival = anim_iters(d); return 1;
    }
    else if (strcmp(prop, "animation-direction") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int iv = -1;
        if (csel_ci_eq(first, "normal")) iv = 0;
        else if (csel_ci_eq(first, "reverse")) iv = 1;
        else if (csel_ci_eq(first, "alternate")) iv = 2;
        else if (csel_ci_eq(first, "alternate-reverse")) iv = 3;
        else return 0;
        dst[0].prop = P_ANIM_DIR; dst[0].ival = iv; return 1;
    }
    else if (strcmp(prop, "animation-fill-mode") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int iv = -1;
        if (csel_ci_eq(first, "none")) iv = 0;
        else if (csel_ci_eq(first, "forwards")) iv = 1;
        else if (csel_ci_eq(first, "backwards")) iv = 2;
        else if (csel_ci_eq(first, "both")) iv = 3;
        else return 0;
        dst[0].prop = P_ANIM_FILL; dst[0].ival = iv; return 1;
    }
    else if (strcmp(prop, "animation-timing-function") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int iv = anim_easing_iv(first);
        if (iv < 0) return 0;
        dst[0].prop = P_ANIM_TIMING; dst[0].ival = iv; return 1;
    }
    else if (strcmp(prop, "animation-delay") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int ms = interp_time_ms(first);
        if (ms < 0) return 0;
        dst[0].prop = P_ANIM_DELAY; dst[0].ival = ms; return 1;
    }
    else if (strcmp(prop, "transition-duration") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int ms = interp_time_ms(first);
        if (ms < 0) return 0;
        dst[0].prop = P_TRANSITION_DURATION; dst[0].ival = ms; return 1;
    }
    else if (strcmp(prop, "transition-property") == 0) {
        int v = interp_transition_property(val);
        if (v < 0) return 0;
        dst[0].prop = P_TRANSITION_PROPERTY; dst[0].ival = v; return 1;
    }
    else if (strcmp(prop, "transition-timing-function") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int iv = anim_easing_iv(first);
        if (iv < 0) return 0;
        dst[0].prop = P_TRANSITION_TIMING; dst[0].ival = iv; return 1;
    }
    else if (strcmp(prop, "transition-delay") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int ms = interp_time_ms(first);
        if (ms < 0) return 0;
        dst[0].prop = P_TRANSITION_DELAY; dst[0].ival = ms; return 1;
    }
    else if (strcmp(prop, "transition") == 0)
        return expand_transition(val, dst, cap);
    else if (strcmp(prop, "filter") == 0)               return expand_filter(val, dst, cap);
    else if (strcmp(prop, "backdrop-filter") == 0 ||
             strcmp(prop, "-webkit-backdrop-filter") == 0)
        return expand_backdrop_filter(val, dst, cap);
    else if (strcmp(prop, "background-position") == 0) {
        char first[CSS_VAL_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        return expand_bg_position(first, dst, cap);
    }
    else if (strcmp(prop, "text-underline-offset") == 0)
        return emit_len(dst, cap, P_TEXT_UL_OFFSET, val, CB_AUTO_VALUE, 1);
    else if (strncmp(prop, "scroll-margin", 13) == 0 || strncmp(prop, "scroll-padding", 14) == 0) {
        int n = expand_scroll_box(prop, val, dst, cap);
        if (n != 0 || !is_inert_prop(prop) || val[0] == '\0' || cap <= 0) return n;
        memset(&dst[0], 0, sizeof dst[0]);   /* inline axis: valid, no block-axis effect */
        dst[0].prop = P_INERT;
        return 1;
    }
    else if (strcmp(prop, "counter-reset") == 0 || strcmp(prop, "counter-increment") == 0 ||
             strcmp(prop, "counter-set") == 0)
        return expand_counter_decls(prop, val, dst, cap, contenttab, ncontent, contentcap);
    else if (strcmp(prop, "quotes") == 0) {
        char q[CNT_QUOTES_MAX];
        if (cap < 1 || *ncontent >= contentcap || cnt_parse_quotes(val, q, sizeof q) != 0) return 0;
        memset(&dst[0], 0, sizeof dst[0]);
        memset(contenttab[*ncontent], 0, CSS_URL_MAX);
        memcpy(contenttab[*ncontent], q, sizeof q);
        dst[0].prop = P_QUOTES;
        dst[0].ival = (int)(*ncontent)++;
        return 1;
    }
    else if (strcmp(prop, "content") == 0)                return expand_content(val, dst, cap, contenttab, ncontent, contentcap);
    else if (strcmp(prop, "grid-template-areas") == 0)
        return expand_grid_areas(val, dst, cap, contenttab, ncontent, contentcap);
    else if (strcmp(prop, "grid-area") == 0)              return expand_grid_area(val, dst, cap);
    else if (strcmp(prop, "grid-column") == 0)
        return expand_grid_line(val, dst, cap, P_GRID_COL_START, P_GRID_COL_END);
    else if (strcmp(prop, "grid-row") == 0)
        return expand_grid_line(val, dst, cap, P_GRID_ROW_START, P_GRID_ROW_END);
    else if (strcmp(prop, "grid-template") == 0 || strcmp(prop, "grid") == 0)
        return expand_grid_template(val, dst, cap, contenttab, ncontent, contentcap);
    else if (strcmp(prop, "translate") == 0 || strcmp(prop, "scale") == 0 ||
             strcmp(prop, "rotate") == 0)
        return expand_individual_transform(prop, val, dst, cap);
    else if (strcmp(prop, "grid-auto-columns") == 0)
        return cb_expand_grid_auto_cols(val, dst, cap);
    else if (strcmp(prop, "grid-auto-rows") == 0) {
        /* Implicit rows are always auto: any other size would be a lie, so it stays a
         * visible drop. */
        if (!csel_ci_eq(val, "auto")) return 0;
        memset(&dst[0], 0, sizeof dst[0]);
        dst[0].prop = P_INERT;
        return 1;
    }
    else if (is_inert_prop(prop) && val[0] != '\0' && cap > 0) {
        /* Last on purpose: a known property never pays for this table. */
        memset(&dst[0], 0, sizeof dst[0]);
        dst[0].prop = P_INERT;
        return 1;
    }
    else { if (known != NULL) *known = 0; return 0; }

    /* `transparent` (-3) and `currentColor` (-2) are VALUES, not failures: the
     * colour interpreters return them as sentinels and the blanket `ival < 0`
     * below used to eat every one. `background-color:transparent` is how a page
     * clears an inherited or UA background, so dropping it left the old paint in
     * place -- 65 declarations in the measured corpus, on every page in it. */
    if (ival == CC_COLOR_CURRENT || ival == CC_COLOR_TRANSPARENT ||
        (ival == CSS_SVG_PAINT_NONE && (prop_id == P_SVG_FILL || prop_id == P_SVG_STROKE))) {
        dst[0].prop = prop_id;
        dst[0].ival = ival;
        return 1;
    }
    if (ival < 0) {
        /* One chokepoint for every property that reaches the tail: a CSS-wide
         * keyword claims the slot without writing a value. */
        if (css_wide_keyword(val)) {
            dst[0].prop = prop_id;
            dst[0].wide = 1;
            return 1;
        }
        return 0;  /* unsupported value */
    }
    dst[0].prop = prop_id;
    dst[0].ival = ival;
    return 1;
}

/* True when `v` is a single identifier carrying a vendor prefix, and writes the
 * unprefixed spelling to `out`. A vendor prefix on a VALUE is the same aliasing
 * rule as one on a property name (`position: -webkit-sticky` IS `position: sticky`,
 * `user-select: -moz-none` IS `user-select: none`), so it is applied at the same
 * one place and with the same "strip once, ask again" bound. Multi-token values are
 * excluded on purpose: a prefixed token inside a shorthand names something the
 * standard grammar may not have (`-webkit-focus-ring-color` is not a colour), and
 * rewriting one token of several would be guessing. */
static int devendor_value(const char *v, char *out, size_t outcap) {
    if (v[0] != '-' || v[1] == '\0' || v[1] == '-') return 0;
    for (const char *q = v; *q != '\0'; ++q)
        if (*q == ' ' || *q == '\t' || *q == ',' || *q == '(') return 0;
    static const char *const VENDOR[] = { "-webkit-", "-moz-", "-ms-", "-o-" };
    for (size_t i = 0; i < sizeof VENDOR / sizeof *VENDOR; ++i) {
        size_t plen = strlen(VENDOR[i]);
        if (strncmp(v, VENDOR[i], plen) != 0) continue;
        const char *bare = v + plen;
        if (bare[0] == '\0' || bare[0] == '-') return 0;
        size_t n = strlen(bare);
        if (n + 1 > outcap) return 0;
        memcpy(out, bare, n + 1);
        return 1;
    }
    return 0;
}

/* The generic values a shorthand's grammar is most likely to accept. Used only to
 * DISCOVER which longhand slots a shorthand writes -- see wide_claim below. They are
 * ordinary CSS values, not sentinels: whichever one parses, parses through the same
 * dispatch that will parse the page's real declarations. */
static const char *const WIDE_PROBES[] = {
    "0", "none", "auto", "normal", "0 0", "medium serif", "1 1 auto",
    "medium none currentcolor", "0 0 0 0", "0s", "ease", "currentcolor",
};

/* CSS Cascade 5 section 7.3: a CSS-wide keyword is valid on EVERY property, and on a
 * SHORTHAND it applies to every longhand the shorthand expands to. So honouring one
 * needs the longhand SLOT SET, not the property name -- and the set is already
 * encoded, exactly once, in the shorthand's own expander.
 *
 * Rather than keep a second shorthand->longhands table that would go stale on the
 * next shorthand added, the set is read back OUT of the dispatch: a shorthand writes
 * its slots for any value its grammar accepts, so parsing a generic probe value
 * yields the slots, and those slots are then claimed with no value written. A
 * property that accepts no probe (it has no shorthand grammar) falls through to the
 * single-slot claim the generic tail already did.
 *
 * Claiming matters because a dropped declaration hands its slot to a LOWER
 * specificity rule: `p{padding:8px} p.bare{padding:inherit}` painted 8px where every
 * other engine paints the parent's padding. */
static int wide_claim(const char *prop, css_decl *dst, int cap,
                      char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap,
                      char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap) {
    (void)urltab; (void)nurl; (void)urlcap;
    (void)contenttab; (void)ncontent; (void)contentcap;
    /* Scratch pools: a probe must never consume an entry of the real url/content
     * pools, which belong to the declarations the page actually wrote. */
    char probe_urls[2][CSS_URL_MAX];
    char probe_content[2][CSS_URL_MAX];
    size_t nprobe_url = 0, nprobe_content = 0;
    for (size_t i = 0; i < sizeof WIDE_PROBES / sizeof *WIDE_PROBES; ++i) {
        /* Wide enough for the widest shorthand in the dispatch (the four-side
         * length shorthands emit a px and a percentage slot per side, and
         * grid-template-columns emits one slot per track). V-002: zero every
         * field, so a field added to css_decl cannot leak through the probe. */
        css_decl tmp[CSS_WIDE_PROBE_DECLS];
        memset(tmp, 0, sizeof tmp);
        int inner_known = 1;
        int n = interpret_prop_dispatch(prop, WIDE_PROBES[i], tmp,
                                        (int)(sizeof tmp / sizeof *tmp),
                                        probe_urls, &nprobe_url, 2,
                                        probe_content, &nprobe_content, 2,
                                        &inner_known);
        if (n <= 0) continue;
        if (n > cap) n = cap;
        for (int k = 0; k < n; ++k) {
            dst[k].prop = tmp[k].prop;
            dst[k].ival = 0;
            dst[k].emil = 0;
            dst[k].lhil = 0;
            dst[k].wide = 1;
        }
        return n;
    }
    return 0;
}

/* `background-color: initial|unset` is transparent and `border: initial|unset` is no border, not the face
 * a control has when nobody declares one. A CSS-wide keyword on the font properties has a value of its own: `inherit` is the parent's size,
 * not the user-agent one a heading falls back to when nobody declares it, and `initial` is the
 * property's initial value. `revert` is the user-agent rule, which is what a bare claim gives. */
static void settle_wide(const char *val, css_decl *d, int n) {
    const int initial = csel_ci_eq(val, "initial");
    if (!initial && !csel_ci_eq(val, "inherit") && !csel_ci_eq(val, "unset")) return;
    const int cleared = !csel_ci_eq(val, "inherit");
    for (int k = 0; k < n; ++k) {
        if (d[k].wide != 1) continue;
        switch (d[k].prop) {
            case P_FONTSIZE:   d[k].ival = CSS_FONT_ONE; d[k].wide = 2; break;
            case P_FONTABS:    d[k].ival = initial; d[k].wide = 2; break;
            case P_LINEHEIGHT: if (initial) { d[k].ival = CSS_LINE_NORMAL; d[k].wide = 2; } break;
            case P_WEIGHT:
            case P_STYLE:      if (initial) { d[k].ival = 0; d[k].wide = 2; } break;
            case P_BS_TOP: case P_BS_RIGHT: case P_BS_BOTTOM: case P_BS_LEFT:
                if (cleared) { d[k].ival = CSS_BST_NONE; d[k].wide = 2; }
                break;
            case P_BG:         if (cleared) { d[k].ival = CC_COLOR_TRANSPARENT; d[k].wide = 2; } break;
            default: break;
        }
    }
}

/* The two value-level rules that hold for EVERY property, applied once around the
 * dispatch so no per-property branch has to remember them. Order matters: the
 * dispatch runs first, so a property whose own grammar happens to define one of
 * these spellings keeps its meaning. */
static int interpret_prop_value(const char *prop, const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap,
                           char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap,
                           int *known) {
    int nw = interpret_prop_dispatch(prop, val, dst, cap, urltab, nurl, urlcap,
                                     contenttab, ncontent, contentcap, known);
    if (nw > 0) return nw;
    /* An unknown property NAME has no grammar to retry against. */
    if (known != NULL && *known == 0) return 0;

    char bare[CSS_VAL_TOK_MAX];
    if (devendor_value(val, bare, sizeof bare)) {
        int inner_known = 1;
        nw = interpret_prop_dispatch(prop, bare, dst, cap, urltab, nurl, urlcap,
                                     contenttab, ncontent, contentcap, &inner_known);
        if (nw > 0) return nw;
    }
    if (strchr(val, '(') != NULL && css_fold_numbers(val, bare, sizeof bare)) {
        int inner_known = 1;
        nw = interpret_prop_dispatch(prop, bare, dst, cap, urltab, nurl, urlcap,
                                     contenttab, ncontent, contentcap, &inner_known);
        if (nw > 0) return nw;
    }
    /* `z-index: auto` IS the initial value (CSS 2.1 9.9.1): it has no slot value of
     * its own here, but it must still beat a lower-specificity `z-index: 2`. */
    if (css_wide_keyword(val) || (strcmp(prop, "z-index") == 0 && csel_ci_eq(val, "auto")))
        return wide_claim(prop, dst, cap, urltab, nurl, urlcap,
                          contenttab, ncontent, contentcap);
    return 0;
}

/* Copies hostile CSS text into a fixed report buffer: bounded, NUL-terminated,
 * truncated with a visible "..." marker rather than silently cut, and with control
 * bytes folded to '.' -- the drop report is printed to a terminal, and an ANSI escape
 * smuggled through a remote stylesheet must not be able to paint it. */
static void drop_copy_text(char *dst, size_t cap, const char *src) {
    if (cap == 0) return;
    size_t len = strlen(src);
    size_t room = cap - 1;
    size_t take = len;
    int trunc = 0;
    if (take > room) { trunc = 1; take = (room > 3) ? room - 3 : 0; }
    size_t o = 0;
    for (size_t i = 0; i < take; ++i) {
        unsigned char c = (unsigned char)src[i];
        dst[o++] = (c < 0x20 || c == 0x7f) ? '.' : (char)c;
    }
    if (trunc) { for (int k = 0; k < 3 && o + 1 < cap; ++k) dst[o++] = '.'; }
    dst[o] = '\0';
}

/* Records one dropped declaration, coalescing by (property, cause). `total` counts
 * every drop seen even once the listing is full, so a report can state the real
 * magnitude instead of understating it. */
void drop_record(css_drop_log *log, const char *prop, const char *val, int cause) {
    if (log == NULL) return;
    ++log->total;
    if (log->items == NULL || log->cap == 0) return;
    for (size_t i = 0; i < log->n; ++i) {
        if (log->items[i].cause == cause &&
            strcmp(log->items[i].prop, prop) == 0) {
            if (log->items[i].count < INT_MAX) ++log->items[i].count;
            return;
        }
    }
    if (log->n >= log->cap) return;
    css_drop *d = &log->items[log->n++];
    drop_copy_text(d->prop, sizeof d->prop, prop);
    drop_copy_text(d->val, sizeof d->val, val);
    d->cause = cause;
    d->count = 1;
}

/* Interprets one declaration span s[0,n) into dst (up to cap). Returns the number of
 * css_decl written (0 if unsupported). Splits `prop: value`, strips a trailing
 * `!important` (stamping every emitted decl), resolves any var() reference against
 * tab/ntab (a custom-property declaration itself, `--name: ...`, is not a real
 * property and falls through interpret_prop's unknown-property path unchanged),
 * then dispatches on the property. `log` (optional) records what was discarded. */
/* Stores "a\0b" in the sheet's raw pool; returns its index, or -1 (bound/OOM). */
int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl) {
    if (sh == NULL || sh->nraw >= CSS_MAX_RAW) return -1;
    if (al > CSS_URL_MAX || bl > CSS_URL_MAX) return -1;
    if (sh->nraw == sh->rawcap) {
        size_t nc = sh->rawcap ? sh->rawcap * 2 : 256;
        char **g = (char **)realloc(sh->raw, nc * sizeof *g);
        if (g == NULL) return -1;
        sh->raw = g;
        sh->rawcap = nc;
    }
    char *e = (char *)malloc(al + bl + 2);
    if (e == NULL) return -1;
    memcpy(e, a, al);
    e[al] = '\0';
    memcpy(e + al + 1, b, bl);
    e[al + 1 + bl] = '\0';
    sh->raw[sh->nraw] = e;
    return (int)sh->nraw++;
}

int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap,
                           char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap,
                           int *known) {
    int n = interpret_prop_value(prop, val, dst, cap, urltab, nurl, urlcap,
                                 contenttab, ncontent, contentcap, known);
    if (n > 0) settle_wide(val, dst, n);
    if ((val[0] == 'i' || val[0] == 'I') && csel_ci_eq(val, "inherit"))
        for (int k = 0; k < n; ++k) dst[k].inherit = dst[k].wide != 0;
    return n;
}
