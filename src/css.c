/*
 * css — pure author-CSS parser + simple cascade. See include/css.h, spec/css.md.
 *
 * Hostile content: never fetches (url()/@-rules dropped), bounded (anti-DoS),
 * fails closed. No global state; the only allocation is the sheet.
 */

#include "css.h"
#include "css_color.h"
#include "css_length.h"
#include "css_values.h"
#include "css_gradient.h"
#include "css_mask.h"
#include "css_box.h"
#include "css_text.h"
#include "webfont.h"
#include "interp.h"       /* IP_EASE_*: the easing kinds the painter animates */
#include "flex_layout.h"  /* fx_grid_area_hash: an area name reduces to one int */
_Static_assert(FX_GL_SPAN_MAX == CSS_GRID_SPAN_MAX, "grid span caps must agree");
#include "css_select.h"
#include "css_index.h"
#include "css_nest.h"

#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Bounds (anti-DoS). A stylesheet beyond these is truncated, never unbounded.
 * CSS_TOK_MAX / CSS_MAX_CLASSES_PER_SEL live in css_select.h (shared with the
 * selector engine).
 *
 * These were 512/2048/384 until a real-world audit (a single vendored, minified
 * Bootstrap 4.5.2 stylesheet -- ~2100 rules, ~3600 individual selectors once
 * comma groups are split, ~2100 declarations) showed CSS_MAX_RULES silently
 * dropping essentially every utility class (.bg-dark, .text-success, ...): they
 * sit near the end of a real compiled stylesheet, past rule #384, so the visible
 * symptom was "the whole page ignores your background/text-color classes" with
 * no error anywhere (truncation here is deliberately silent -- see parse_block's
 * "leave decls; harmless, unreferenced" comment). Raised 16x to comfortably fit
 * one real component-library stylesheet plus a handful of smaller ones (this is
 * still a hard, finite cap -- a hostile/pathological sheet is still bounded, just
 * at a size that matches real pages instead of a toy one). Paired with the
 * per-element style cache in page_view.c's pv_style_cache: with the cascade now
 * O(nsels) per unique element instead of per (element, ancestor-visit) pair,
 * a bigger nsels does not multiply page_view's runtime by every text node. */
/* Initial capacities (anti-DoS hint: start small, grow on demand).
 * Every real browser does this; hardcoding an artificial ceiling is
 * a bug, not a feature. */
#define CSS_INIT_SELS            512u
#define CSS_INIT_DECLS           1024u
/* Free declaration slots guaranteed to be available before a rule's block is
 * interpreted, and the slack that must REMAIN afterwards for the result to be
 * trusted as complete.
 *
 * Without it, a rule parsed while the sheet's array happened to be nearly full lost
 * every declaration after the first few, silently: the array doubled only once it
 * was completely full, so the free space cycled down to 1 and whichever rules landed
 * there were truncated. Measured with the drop log, which reported them as
 * "bad-value" -- a plain `width: 70%` and `margin-left: 20px` appearing as invalid
 * is what exposed it.
 *
 * It must exceed the most slots ANY single declaration can emit (the widest today
 * is the `background` shorthand at 12), so that finishing with this much slack
 * proves no declaration in the rule was refused for lack of room. */
#define CSS_DECL_SLOTS_MIN         32u
#define CSS_INIT_RULES           256u
#define CSS_SELS_PER_GROUP      32
#define CSS_INLINE_DECLS        64u

/* Custom properties + var(): the table and the substitution live in css_vars
 * (spec/css_vars.md); this file only decides WHICH declarations feed it. */
#include "css_vars.h"
#include "css_atrule.h"
#include "css_mq.h"

/* Meta declarations (spec/css_vars.md, "Alcance por elemento"). They live in a
 * rule's declaration array but never claim a cascade slot: P_META_CUSTOM is a
 * `--name: value` declaration, P_META_VARSRC the raw text of a declaration whose
 * value holds var(), followed by the `span` declarations the page-global
 * resolution produced. ival indexes the sheet's raw pool. */
#define P_META_CUSTOM (P_NSLOTS + 1)
#define P_META_VARSRC (P_NSLOTS + 2)
/* Raw-pool entries per sheet (anti-DoS); past it a declaration keeps only its
 * page-global meaning. */
#define CSS_MAX_RAW ((size_t)1 << 20)

/* background-image: url(...) text pool (2026-07-16). A page-global table, same
 * flavour as the custom-property table above: parse time appends the raw url()
 * text and stores the INDEX in the css_decl (int-only, see P_BG_IMAGE_URL); apply
 * time looks the string back up by index. Sized small on purpose (a real page
 * declares far fewer distinct background-image rules than colors/gradients) so
 * it does not multiply CSS_MAX_DECLS' footprint the way embedding the string in
 * every css_decl would. */
#include "css_decl.h"


/* The selector types (css_attr_match/css_compound/css_sel) and their parser/matcher
 * live in css_select.{h,c}. */

typedef struct { size_t start, count; } css_rule;

struct css_sheet {
    css_decl *decls;
    size_t    decls_cap;
    size_t    ndecls;

    css_rule *rules;
    size_t    rules_cap;
    size_t    nrules;

    css_sel **sels;   /* each compact (csel_compact_dup): only the compounds it uses */
    size_t    sels_cap;
    size_t    nsels;
    /* Rule index over sels[] (spec/css_index.md): rebuilt after every full parse,
     * dropped by sheet_rewind. Stale or invalid means a linear scan. */
    cix_index idx;

    cvr_table       vars;   /* --name table, page-global (css_vars) */
    /* @layer registry and the layer the parser is currently inside (0 = none).
     * cur_layer_path is its full dotted name, the prefix of a nested layer. */
    /* Raw text of the declarations the cascade re-resolves per element: a
     * custom property ("--name\0value") or a declaration whose value holds var()
     * ("prop\0value"). Owned; freed by css_free, emptied by sheet_rewind. */
    char          **raw;
    size_t          nraw, rawcap;
    /* @property initial values: the base of every var() lookup. */
    cvr_table       initial;
    car_layers      layers;
    /* The unit scales the sheet text was rewritten with (len_rebase), 0 = that unit
     * was left alone. Kept so an element's inline style gets the SAME rewrite:
     * `style="width:30vw"` must agree with `.x{width:30vw}`. */
    double          rw_rem_px, rw_vw_px, rw_vh_px;
    int             cur_layer;
    char            cur_layer_path[CAR_LAYER_NAME_MAX];
    /* @container conditions (spec/css_mq.md): a rule inside one is kept and gated per
     * element. cq[k].text is the prelude, parent the 1-based enclosing condition (0 =
     * none), max_w the render width its layout-free bound is taken against. cur_cq is
     * the condition the parser is inside. Owned; emptied by sheet_rewind. */
    struct css_cq { char *text; int parent; int max_w; } *cq;
    size_t          ncq, cqcap;
    int             cur_cq;
    char          (*bg_urls)[CSS_URL_MAX];      /* background-image url() pool (heap) */
    size_t          nbg_urls, bg_cap;
    char          (*content_urls)[CSS_URL_MAX]; /* ::before/::after content strings (heap) */
    size_t          ncontent_urls, content_cap;
    /* @keyframes animation blocks (R1b). Bounded anti-DoS. */
    struct {
        char name[CSS_TOK_MAX];
        struct css_keyframe_stop {
            double pct;
            int opacity;       /* -1 = unset */
            int bg_color;      /* -1 = unset, packed 0xRRGGBB */
            int fg_color;      /* -1 = unset, packed 0xRRGGBB */
            int transform_tx;  /* CSS_LEN_UNSET = unset */
            int transform_ty;  /* CSS_LEN_UNSET = unset */
            int transform_sx;  /* 0 = unset (meaning 100% = identity) */
            int transform_sy;  /* 0 = unset */
            int transform_rotate; /* 0 = unset */
        } stops[CSS_MAX_KEYFRAME_STOPS];
        int nstops;
    } keyframes[CSS_MAX_KEYFRAMES];
    size_t          nkeyframes;
    /* @font-face declarations (v1: font-family name + src URL). No I/O, no
     * network — the caller resolves and downloads the URL against the page
     * origin, same as background-image. url() is the only source format that
     * is not discarded (other formats like local() are ignored). The family
     * registers even with an empty src_url (data: URLs overflow the capture
     * cap): element matching is by family hash, and only the trusted parent
     * ever resolves a src (spec/webfont.md b3b). */
#define CSS_MAX_FONT_FACES 16
    struct {
        char family[CSS_TOK_MAX];
        char src_url[CSS_URL_MAX];
        /* The first local(NAME) source, lowercased; "" when none. A face whose
         * ONLY sources are local() is an alias of NAME (spec/webfont.md 2c). */
        char local_name[CSS_TOK_MAX];
    } font_faces[CSS_MAX_FONT_FACES];
    size_t          nfont_faces;
};

/* The small ASCII helpers (csel_lower_ch / csel_ci_eq / csel_substr /
 * csel_ident_ch) are shared with the selector engine via css_select.h. */

/* Parses a leading non-negative number (digits + optional fraction). Returns 1 on
 * success, setting *out and *endp to the first unconsumed char. */
static int parse_num(const char *s, double *out, const char **endp) {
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

static int interp_color(const char *v) {
    return cv_interp_color(v);
}

/* Whether a parse_color/interp_color result is a VALUE. The two sentinels are
 * negative (CC_COLOR_CURRENT -2, CC_COLOR_TRANSPARENT -3) and only -1 means "not a
 * colour", so every acceptance test written as `>= 0` silently rejected
 * `transparent` and `currentColor` -- which is how a page clears an inherited or UA
 * background, and how it says "match the text colour". 65 declarations in the
 * measured corpus, on every page in it. One predicate so the next colour-valued
 * property cannot get it wrong again. */
static int color_ok(int c) { return cv_color_ok(c); }

/* A CSS-wide keyword (CSS Cascade 5 section 7.3). These are valid on EVERY
 * property and none of them names a value in the property's own grammar, so every
 * value interpreter in this file rejects them -- which is why they are recognised
 * at the two SHARED chokepoints every property funnels through (the generic
 * dispatch tail, and emit_len for the <length-percentage> family) rather than in a
 * per-property table that would go stale on the next property added.
 *
 * `revert`/`revert-layer` roll back to the previous cascade origin. With one author
 * origin and a UA sheet expressed as per-tag defaults rather than as declarations,
 * "the previous origin" IS the unset default here, so they collapse onto the same
 * handling -- correct by construction rather than by approximation. */
/* wv[] marker: a CSS-wide keyword won a slot some earlier declaration had already
 * won (and possibly written). Distinct from every length sentinel. */
#define CSS_WIDE_RESET (INT_MIN + 64)   /* clear of CSS_LEN_* sentinels (INT_MIN..+5) */

static int css_wide_keyword(const char *v) {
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
static int bg_alpha_of(const char *v) {
    return cv_bg_alpha_of(v);
}

static int interp_bg(const char *v) {
    return cv_interp_bg(v);
}

/* Gradient/background-image family lives in css_gradient.c (single owner).
 * Thin wrappers keep existing call sites stable while the cascade
 * decomposes. See spec/css_gradient.md. */

static int expand_bg_image(const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap) {
    return cg_expand_bg_image(val, dst, cap, urltab, nurl, urlcap);
}

static int expand_bg_position(const char *val, css_decl *dst, int cap);
static int expand_bg_size(const char *val, css_decl *dst, int cap);

static int expand_background(const char *val, css_decl *dst, int cap,
                             char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap) {
    return cg_expand_background(val, dst, cap, urltab, nurl, urlcap);
}


/*
 * The context every <length> in the cascade resolves against.
 *
 * The cascade is pure and element-free: it runs before any element is known, so
 * it cannot see a computed font-size and must use the CSS initial context. That
 * is precisely why the ROOT font-size is handled by rewriting `rem` in the
 * source text (rem_rebase, see below) rather than by threading a context here.
 *
 * Viewport units resolve against the NORMALIZED 1920x1080 desktop, never the
 * real window: the cascade runs on hostile content and a computed length must
 * not leak real geometry (only @media width queries see the render width).
 * cl_ctx_initial already encodes that.
 */
/* Length/box/grid/calc value family lives in css_box.c (single owner).
 * Thin wrappers keep existing call sites stable while the cascade
 * decomposes. See spec/css_box.md. */
#define AUTO_REJECT CB_AUTO_REJECT
#define AUTO_VALUE CB_AUTO_VALUE
#define AUTO_RESET CB_AUTO_RESET
#define AUTO_RESET_NONE CB_AUTO_RESET_NONE

static int emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_auto, int allow_neg) {
    return cb_emit_len(dst, cap, slot, val, allow_auto, allow_neg);
}

static int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,
                       css_decl *dst, int cap) {
    return cb_expand_box4(val, slot_top, allow_auto, allow_neg, dst, cap);
}

static int expand_box2(const char *val, int slot_start, int slot_end,
                       int allow_auto, int allow_neg, css_decl *dst, int cap) {
    return cb_expand_box2(val, slot_start, slot_end, allow_auto, allow_neg, dst, cap);
}

static int interp_len(const char *v, int allow_auto, int *out) {
    return cb_interp_len(v, allow_auto, out);
}

static int interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, int *out_pm) {
    return cb_interp_lp(v, allow_auto, allow_pct, out_px, out_pm);
}

static int lp_can_be_nonneg(int px_val, int pct_pm) {
    return cb_lp_can_be_nonneg(px_val, pct_pm);
}

static int next_ws_token(const char **p, char *tok, size_t cap) {
    return cb_next_ws_token(p, tok, cap);
}

static int interp_align(const char *v) {
    return cb_interp_align(v);
}

static int interp_fontsize_ex(const char *v, int *abs_out) {
    return cb_interp_fontsize_ex(v, abs_out);
}

/* An <animation-iteration-count> number as the slot stores it. A count past
 * CSS_ANIM_ITERS_FINITE_MAX outlasts any page session, so it IS `infinite` (-1):
 * converting it to int was undefined behaviour (fuzz-css, 3.3e36). */
#define CSS_ANIM_ITERS_FINITE_MAX 1000000.0
static int anim_iters(double d) {
    if (!(d >= 0.0)) return 0;
    if (d > CSS_ANIM_ITERS_FINITE_MAX) return -1;
    return (int)(d + 0.5);
}

static int interp_lineheight(const char *v) {
    return cb_interp_lineheight(v);
}

static int interp_weight(const char *v) {
    return cb_interp_weight(v);
}

static int interp_style(const char *v) {
    return cb_interp_style(v);
}

static int interp_textdeco(const char *v) {
    return cb_interp_textdeco(v);
}

static int interp_display(const char *v) {
    return cb_interp_display(v);
}

static int interp_gap(const char *v) {
    return cb_interp_gap(v);
}

static int interp_justify(const char *v) {
    return cb_interp_justify(v);
}

static int expand_grid_template_cols(const char *val, css_decl *dst, int cap) {
    return cb_expand_grid_template_cols(val, dst, cap);
}

/* Text-presentation family lives in css_text.c (single owner). Wrappers keep
 * call sites stable. See spec/css_text.md. */
static int interp_fontfamily(const char *v) { return ct_interp_fontfamily(v); }
static int interp_texttransform(const char *v) { return ct_interp_texttransform(v); }
static int interp_opacity(const char *v) { return ct_interp_opacity(v); }
static int expand_valign(const char *val, css_decl *dst, int cap) { return ct_expand_valign(val, dst, cap); }
static int interp_transition_property(const char *v) { return ct_interp_transition_property(v); }
static int interp_whitespace(const char *v) { return ct_interp_whitespace(v); }
static int interp_tabsize(const char *v) { return ct_interp_tabsize(v); }
static int interp_textdeco_style(const char *v) { return ct_interp_textdeco_style(v); }
static int interp_textdeco_thickness(const char *v) { return ct_interp_textdeco_thickness(v); }
static int interp_aspect_ratio(const char *v, int *num, int *den) { return ct_interp_aspect_ratio(v, num, den); }
static int interp_direction(const char *v) { return ct_interp_direction(v); }
static int interp_liststyle(const char *v) { return ct_interp_liststyle(v); }
static int emit_spacing(css_decl *dst, int cap, int slot, const char *val) { return ct_emit_spacing(dst, cap, slot, val); }
static int expand_shadow(const char *val, css_decl *dst, int cap) { return ct_expand_shadow(val, dst, cap); }

/* --- Layout / box decoration (Hito 23b-7) --------------------------------- */

static int interp_position(const char *v) {
    if (csel_ci_eq(v, "static"))   return CSS_POS_STATIC;
    if (csel_ci_eq(v, "relative")) return CSS_POS_RELATIVE;
    if (csel_ci_eq(v, "absolute")) return CSS_POS_ABSOLUTE;
    if (csel_ci_eq(v, "fixed"))    return CSS_POS_FIXED;
    if (csel_ci_eq(v, "sticky"))   return CSS_POS_STICKY;
    return -1;
}

static int interp_boxsizing(const char *v) {
    if (csel_ci_eq(v, "content-box")) return CSS_BOXS_CONTENT;
    if (csel_ci_eq(v, "border-box"))  return CSS_BOXS_BORDER;
    return -1;
}

static int interp_float(const char *v) {
    if (csel_ci_eq(v, "none"))  return CSS_FLOAT_NONE;
    if (csel_ci_eq(v, "left"))  return CSS_FLOAT_LEFT;
    if (csel_ci_eq(v, "right")) return CSS_FLOAT_RIGHT;
    return -1;
}

static int interp_clear(const char *v) {
    if (csel_ci_eq(v, "none"))  return CSS_CLEAR_NONE;
    if (csel_ci_eq(v, "left"))  return CSS_CLEAR_LEFT;
    if (csel_ci_eq(v, "right")) return CSS_CLEAR_RIGHT;
    if (csel_ci_eq(v, "both"))  return CSS_CLEAR_BOTH;
    return -1;
}

/* --- visibility / overflow / cursor / text-overflow / word-break ---------- */

static int interp_visibility(const char *v) {
    if (csel_ci_eq(v, "visible"))  return CSS_VIS_VISIBLE;
    if (csel_ci_eq(v, "hidden"))   return CSS_VIS_HIDDEN;
    if (csel_ci_eq(v, "collapse")) return CSS_VIS_COLLAPSE;
    return -1;
}

static int interp_overflow(const char *v) {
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
static int expand_overflow(const char *val, css_decl *dst, int cap) {
    if (cap < 2) return 0;
    const char *p = val;
    char tx[CSS_TOK_MAX], ty[CSS_TOK_MAX];
    if (!next_ws_token(&p, tx, sizeof tx)) return 0;
    int ox = interp_overflow(tx);
    if (ox < 0) return 0;
    int oy = ox;
    if (next_ws_token(&p, ty, sizeof ty)) {
        oy = interp_overflow(ty);
        if (oy < 0) return 0;
        char extra[CSS_TOK_MAX];
        if (next_ws_token(&p, extra, sizeof extra)) return 0;  /* at most two */
    }
    dst[0].prop = P_OVERFLOW_X; dst[0].ival = ox;
    dst[1].prop = P_OVERFLOW_Y; dst[1].ival = oy;
    return 2;
}

static int interp_cursor(const char *v) {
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

static int interp_text_overflow(const char *v) {
    if (csel_ci_eq(v, "clip"))     return CSS_TO_CLIP;
    if (csel_ci_eq(v, "ellipsis")) return CSS_TO_ELLIPSIS;
    return -1;
}

static int interp_word_break(const char *v) {
    if (csel_ci_eq(v, "normal"))     return CSS_WB_NORMAL;
    if (csel_ci_eq(v, "break-all"))  return CSS_WB_BREAK;       /* greedy mid-line break */
    if (csel_ci_eq(v, "break-word")) return CSS_WB_BREAK_WORD;  /* deprecated alias of overflow-wrap:break-word */
    if (csel_ci_eq(v, "keep-all"))   return CSS_WB_NORMAL; /* CJK line-breaking not modeled */
    return -1;
}

static int interp_overflow_wrap(const char *v) {
    if (csel_ci_eq(v, "normal"))     return CSS_WB_NORMAL;
    if (csel_ci_eq(v, "break-word")) return CSS_WB_BREAK_WORD;  /* last-resort break only */
    if (csel_ci_eq(v, "anywhere"))   return CSS_WB_BREAK_WORD;  /* last-resort break only (min-content diff not modeled) */
    return -1;
}

/* border-collapse: collapse/separate. -1 if unknown. */
static int interp_border_collapse(const char *v) {
    if (csel_ci_eq(v, "collapse")) return CSS_BCOL_COLLAPSE;
    if (csel_ci_eq(v, "separate")) return CSS_BCOL_SEPARATE;
    return -1;
}

/* border-spacing: the first length only (a single value: uniform; the two-value
 * h/v form gives horizontal and only the first is honoured in v1). px/em/rem/0,
 * clamped to [0, CSS_BORDER_SPACING_MAX]. -1 unsupported. Also accepts a bare
 * number (no unit) as px (common in shorthand context like "10 5"). */
static int interp_border_spacing(const char *v) {
    char tok[CSS_TOK_MAX];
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
static int interp_empty_cells(const char *v) {
    if (csel_ci_eq(v, "show")) return CSS_EC_SHOW;
    if (csel_ci_eq(v, "hide")) return CSS_EC_HIDE;
    return -1;
}

/* caption-side: top/bottom. -1 unknown. */
static int interp_caption_side(const char *v) {
    if (csel_ci_eq(v, "top"))    return CSS_CS_TOP;
    if (csel_ci_eq(v, "bottom")) return CSS_CS_BOTTOM;
    return -1;
}

/* table-layout: auto/fixed. -1 unknown. */
static int interp_table_layout(const char *v) {
    if (csel_ci_eq(v, "auto"))  return CSS_TL_AUTO;
    if (csel_ci_eq(v, "fixed")) return CSS_TL_FIXED;
    return -1;
}

/* font-variant (subset: only small-caps). normal/small-caps. -1 unknown. */
static int interp_font_variant(const char *v) {
    if (csel_ci_eq(v, "normal"))     return CSS_FV_NORMAL;
    if (csel_ci_eq(v, "small-caps")) return CSS_FV_SMALL_CAPS;
    /* all-small-caps, petite-caps, etc: out of scope, fail closed */
    return -1;
}

/* hyphens: none/manual/auto. -1 unknown. */
static int interp_hyphens(const char *v) {
    if (csel_ci_eq(v, "none"))   return CSS_HY_NONE;
    if (csel_ci_eq(v, "manual")) return CSS_HY_MANUAL;
    if (csel_ci_eq(v, "auto"))   return CSS_HY_AUTO;
    return -1;
}

/* user-select: none/text/all/auto. -1 unknown. */
static int interp_user_select(const char *v) {
    if (csel_ci_eq(v, "none")) return CSS_US_NONE;
    if (csel_ci_eq(v, "text")) return CSS_US_TEXT;
    if (csel_ci_eq(v, "all"))  return CSS_US_ALL;
    if (csel_ci_eq(v, "auto")) return CSS_US_AUTO;
    return -1;
}

/* caret-color: auto -> CSS_LEN_AUTO sentinel; color -> 0xRRGGBB; -1 unset. */
static int interp_caret_color(const char *v) {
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
static int interp_appearance(const char *v) {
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
static int interp_pointer_events(const char *v) {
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
static int interp_bg_repeat2(const char *v) {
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

static int expand_background_layer(const char *val, css_decl *dst, int cap) {
    char rep[2][CSS_TOK_MAX], pos[64], size[64];
    int nrep = 0;
    size_t np = 0, ns = 0;
    int in_size = 0, last = 0;
    pos[0] = size[0] = '\0';
    const char *p = val;
    char tok[CSS_TOK_MAX];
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
            if (*dn + need + 1 >= 64) return 0;
            if (*dn > 0) dstbuf[(*dn)++] = ' ';
            memcpy(dstbuf + *dn, t, need);
            *dn += need - 1;
        }
    }
    int n = 0;
    if (cap - n < 1) return n;
    char rv[2 * CSS_TOK_MAX + 2];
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

/* The mask layer shares the background layer's geometry vocabulary (CSS Masking 1
 * 7.4-7.6 define mask-repeat/-position/-size by reference to Backgrounds 3), so the
 * background emitters do the parsing and their output is renamed onto the mask
 * slots: ONE grammar, two destinations. */
static void first_comma_item(const char *val, char *buf, size_t cap);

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

static int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap) {
    char first[CSS_TOK_MAX];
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
static int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,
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
static int interp_bg_size(const char *v) {
    if (csel_ci_eq(v, "auto"))    return CSS_BGS_AUTO;
    if (csel_ci_eq(v, "cover"))   return CSS_BGS_COVER;
    if (csel_ci_eq(v, "contain")) return CSS_BGS_CONTAIN;
    return -1;
}
/* background-clip: border-box/padding-box/content-box/text. -1 unknown. */
static int interp_bg_clip(const char *v) {
    if (csel_ci_eq(v, "border-box"))   return CSS_BGC_BORDER_BOX;
    if (csel_ci_eq(v, "padding-box"))  return CSS_BGC_PADDING_BOX;
    if (csel_ci_eq(v, "content-box"))  return CSS_BGC_CONTENT_BOX;
    if (csel_ci_eq(v, "text"))         return CSS_BGC_TEXT;
    return -1;
}
/* background-origin: padding-box/border-box/content-box. -1 unknown. */
static int interp_bg_origin(const char *v) {
    if (csel_ci_eq(v, "padding-box"))  return CSS_BGO_PADDING_BOX;
    if (csel_ci_eq(v, "border-box"))   return CSS_BGO_BORDER_BOX;
    if (csel_ci_eq(v, "content-box"))  return CSS_BGO_CONTENT_BOX;
    return -1;
}
/* background-attachment: scroll/fixed/local. -1 unknown. */
static int interp_bg_attachment(const char *v) {
    if (csel_ci_eq(v, "scroll")) return CSS_BGA_SCROLL;
    if (csel_ci_eq(v, "fixed"))  return CSS_BGA_FIXED;
    if (csel_ci_eq(v, "local"))  return CSS_BGA_LOCAL;
    return -1;
}
/* isolation: auto/isolate. -1 unknown. */
static int interp_isolation(const char *v) {
    if (csel_ci_eq(v, "auto"))    return CSS_ISO_AUTO;
    if (csel_ci_eq(v, "isolate")) return CSS_ISO_ISOLATE;
    return -1;
}
/* contain: none/strict/content / space-separated size layout style paint. */
static int interp_contain(const char *v) {
    if (csel_ci_eq(v, "none"))    return 0;
    if (csel_ci_eq(v, "strict"))  return CSS_CONTAIN_SIZE|CSS_CONTAIN_LAYOUT|CSS_CONTAIN_STYLE|CSS_CONTAIN_PAINT;
    if (csel_ci_eq(v, "content")) return CSS_CONTAIN_LAYOUT|CSS_CONTAIN_STYLE|CSS_CONTAIN_PAINT;
    int mask = 0;
    const char *p = v;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0') break;
        char tok[CSS_TOK_MAX];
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
static int interp_content_visibility(const char *v) {
    if (csel_ci_eq(v, "visible")) return CSS_CV_VISIBLE;
    if (csel_ci_eq(v, "auto"))    return CSS_CV_AUTO;
    if (csel_ci_eq(v, "hidden"))  return CSS_CV_HIDDEN;
    return -1;
}
/* image-rendering: auto/pixelated/crisp-edges. -1 unknown. */
static int interp_image_rendering(const char *v) {
    if (csel_ci_eq(v, "auto"))        return CSS_IR_AUTO;
    if (csel_ci_eq(v, "pixelated"))   return CSS_IR_PIXELATED;
    if (csel_ci_eq(v, "crisp-edges")) return CSS_IR_CRISP_EDGES;
    return -1;
}
/* color-scheme: normal/light/dark; multi-keyword "light dark" -> first wins. -1 unknown. */
static int interp_color_scheme(const char *v) {
    if (csel_ci_eq(v, "normal")) return CSS_CSH_NORMAL;
    if (csel_ci_eq(v, "light"))  return CSS_CSH_LIGHT;
    if (csel_ci_eq(v, "dark"))   return CSS_CSH_DARK;
    const char *p = v;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0') break;
        char tok[CSS_TOK_MAX];
        size_t k = 0;
        while (*p != '\0' && *p != ' ' && *p != '\t' && k + 1 < sizeof tok) tok[k++] = *p++;
        tok[k] = '\0';
        if (csel_ci_eq(tok, "light")) return CSS_CSH_LIGHT;
        if (csel_ci_eq(tok, "dark"))  return CSS_CSH_DARK;
    }
    return -1;
}
/* accent-color: auto -> CSS_LEN_AUTO; color -> 0xRRGGBB; -1 unknown. */
static int interp_accent_color(const char *v) {
    if (csel_ci_eq(v, "auto")) return CSS_LEN_AUTO;
    return parse_color(v);
}
/* print-color-adjust: economy/exact. -1 unknown. */
static int interp_print_color_adjust(const char *v) {
    if (csel_ci_eq(v, "economy")) return CSS_PCA_ECONOMY;
    if (csel_ci_eq(v, "exact"))   return CSS_PCA_EXACT;
    return -1;
}
/* forced-color-adjust: auto/none. -1 unknown. */
static int interp_forced_color_adjust(const char *v) {
    if (csel_ci_eq(v, "auto")) return CSS_FCA_AUTO;
    if (csel_ci_eq(v, "none")) return CSS_FCA_NONE;
    return -1;
}

/* mix-blend-mode: normal/multiply/screen/… -1 unknown. */
static int interp_mix_blend_mode(const char *v) {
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
static int interp_object_pos(const char *v) {
    char t[2][CSS_TOK_MAX];
    const char *q = v;
    int n = 0;
    while (n < 2 && next_ws_token(&q, t[n], sizeof t[n])) ++n;
    char extra[CSS_TOK_MAX];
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
            char num[CSS_TOK_MAX];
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

static int interp_object_fit(const char *v) {
    if (csel_ci_eq(v, "fill"))        return CSS_OFI_FILL;
    if (csel_ci_eq(v, "contain"))     return CSS_OFI_CONTAIN;
    if (csel_ci_eq(v, "cover"))       return CSS_OFI_COVER;
    if (csel_ci_eq(v, "none"))        return CSS_OFI_NONE;
    if (csel_ci_eq(v, "scale-down"))  return CSS_OFI_SCALE_DOWN;
    return -1;
}
/* list-style-position: inside/outside. -1 unknown. */
static int interp_list_style_pos(const char *v) {
    if (csel_ci_eq(v, "inside"))  return CSS_LP_INSIDE;
    if (csel_ci_eq(v, "outside")) return CSS_LP_OUTSIDE;
    return -1;
}
/* font-kerning: auto/normal/none. -1 unknown. */
static int interp_font_kerning(const char *v) {
    if (csel_ci_eq(v, "auto"))   return CSS_FK_AUTO;
    if (csel_ci_eq(v, "normal")) return CSS_FK_NORMAL;
    if (csel_ci_eq(v, "none"))   return CSS_FK_NONE;
    return -1;
}
/* text-rendering: auto/optimizeSpeed/optimizeLegibility/geometricPrecision. -1 unknown. */
static int interp_text_rendering(const char *v) {
    if (csel_ci_eq(v, "auto"))                return CSS_TR_AUTO;
    if (csel_ci_eq(v, "optimizeSpeed"))       return CSS_TR_OPTIMIZE_SPEED;
    if (csel_ci_eq(v, "optimizeLegibility"))  return CSS_TR_OPTIMIZE_LEGIBILITY;
    if (csel_ci_eq(v, "geometricPrecision"))  return CSS_TR_GEOMETRIC_PRECISION;
    return -1;
}
/* font-stretch: normal/condensed/expanded/etc. -1 unknown. */
static int interp_font_stretch(const char *v) {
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
static int interp_resize(const char *v) {
    if (csel_ci_eq(v, "none"))        return CSS_RS_NONE;
    if (csel_ci_eq(v, "both"))        return CSS_RS_BOTH;
    if (csel_ci_eq(v, "horizontal"))  return CSS_RS_HORIZONTAL;
    if (csel_ci_eq(v, "vertical"))    return CSS_RS_VERTICAL;
    return -1;
}
/* scroll-behavior: auto/smooth. -1 unknown. */
static int interp_scroll_behavior(const char *v) {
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
static int interp_touch_action(const char *v) {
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
static int interp_overscroll_behavior(const char *v) {
    if (csel_ci_eq(v, "auto"))    return CSS_OS_AUTO;
    if (csel_ci_eq(v, "contain")) return CSS_OS_CONTAIN;
    if (csel_ci_eq(v, "none"))    return CSS_OS_NONE;
    return -1;
}
/* backface-visibility: visible/hidden. -1 unknown. */
static int interp_backface_visibility(const char *v) {
    if (csel_ci_eq(v, "visible")) return CSS_BF_VISIBLE;
    if (csel_ci_eq(v, "hidden"))  return CSS_BF_HIDDEN;
    return -1;
}
/* Signed integer (z-index/order). Returns 1 with *out (clamped to +-CSS_LEN_MAX),
 * 0 if not a pure integer (auto / floats / units -> dropped, leaving unset). */
static int interp_int(const char *v, int *out) {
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

static int interp_border_style(const char *v) {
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

static int interp_bwidth1(const char *v) {
    int o;
    return interp_border_width(v, &o) ? o : -1;
}

/* border-radius: the first value only (corner-by-corner / elliptical out of scope).
 * px >= 0, or -1 (unsupported: %/units dropped -> stays unset). */
/* Parses a CSS time: "2s" → 2000, "500ms" → 500, "0s" → 0.
 * Returns -1 on invalid/missing unit. */
static int interp_time_ms(const char *v) {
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
static int expand_border_radius(const char *val, css_decl *dst, int cap) {
    /* Everything after '/' is the vertical radius set: cut it off. */
    char horiz[CSS_TOK_MAX];
    size_t hn = 0;
    for (const char *q = val; *q != '\0' && *q != '/' && hn + 1 < sizeof horiz; ++q)
        horiz[hn++] = *q;
    horiz[hn] = '\0';
    return expand_box4(horiz, P_BORDER_RADIUS, 0, 0, dst, cap);
}

/* One corner longhand (border-top-left-radius and friends). Same elliptical
 * simplification as the shorthand: `8px 4px` keeps the horizontal 8px. */
static int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val) {
    char tok[CSS_TOK_MAX];
    const char *p = val;
    if (!next_ws_token(&p, tok, sizeof tok)) return 0;
    return emit_len(dst, cap, slot, tok, 0, 0);
}

/* token classifiers for the per-category border-{width,style,color} quad expanders. */
static int interp_bw_tok(const char *t, int *o) { return interp_border_width(t, o); }
static int interp_bs_tok(const char *t, int *o) { int r = interp_border_style(t); if (r < 0) return 0; *o = r; return 1; }
/* A border color keeps its alpha as transparency in bits 24..30 (cv_parse_color_t7), the
 * encoding box-shadow already uses; the painter reads it (spec/css.md, 2026-11-23). */
static int interp_border_color(const char *v) { return cv_parse_color_t7(v); }
static int interp_bc_tok(const char *t, int *o) { int r = interp_border_color(t); if (!color_ok(r)) return 0; *o = r; return 1; }

typedef int (*tok_interp)(const char *tok, int *out);

/* Expands a 1-4 value box property (CSS order all / `v h` / `t h b` / `t r b l`) over
 * a token classifier f into the four contiguous slots from slot_top. Any unsupported
 * token drops the WHOLE shorthand (fail closed). Returns the number written (<= cap). */
static int expand_quad(const char *val, int slot_top, tok_interp f, css_decl *dst, int cap) {
    int vals[4], nv = 0;
    const char *p = val;
    char tok[CSS_TOK_MAX];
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
    char tok[CSS_TOK_MAX];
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
static int expand_border_shorthand(const char *val, int mask, css_decl *dst, int cap) {
    int w = 0, s = 0, c = 0, hw, hs, hc;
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
static int interp_outline_style(const char *v) {
    if (csel_ci_eq(v, "auto")) return interp_border_style("solid");
    return interp_border_style(v);
}

static int expand_outline(const char *val, css_decl *dst, int cap) {
    int w = 0, s = 0, c = 0, hw = 0, hs = 0, hc = 0;
    if (csel_substr(val, "url(", 1)) return 0;
    const char *p = val;
    char tok[CSS_TOK_MAX];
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
static int interp_column_count(const char *v) {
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
static int interp_column_width(const char *v) {
    if (csel_ci_eq(v, "auto")) return 0;
    int px;
    if (!interp_len(v, 0, &px) || px < 0) return -1;
    return px;
}

/* `columns` shorthand: <'column-width'> || <'column-count'> in either order,
 * one or two tokens. A bare number is the count, a length is the width, `auto`
 * fills whichever slot is still free -- which is exactly the grammar, and the
 * reason a positional reading would mis-parse the very common `columns: 2`. */
static int expand_columns(const char *val, css_decl *dst, int cap) {
    if (cap < 2) return 0;
    int count = 0, width = 0, have_count = 0, have_width = 0, nauto = 0;
    const char *p = val;
    char tok[CSS_TOK_MAX];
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

static int interp_flex_direction(const char *v);
static int interp_flex_wrap(const char *v);

/* `flex-flow` shorthand: the direction and the wrap keyword in either order,
 * one or two tokens. Fails closed on an unknown token rather than applying half
 * the declaration. */
static int expand_flex_flow(const char *val, css_decl *dst, int cap) {
    int dir = -1, wrap = -1;
    const char *p = val;
    char tok[CSS_TOK_MAX];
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
static int expand_column_rule(const char *val, css_decl *dst, int cap) {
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
static void first_comma_item(const char *val, char *buf, size_t cap) {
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

static int anim_easing_iv(const char *tok) {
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
static int expand_animation(const char *val, css_decl *dst, int cap) {
    if (csel_ci_eq(val, "none")) {
        if (cap < 1) return 0;
        dst[0].prop = P_ANIM_NAME; dst[0].ival = 0; return 1;
    }
    char first[CSS_URL_MAX];
    first_comma_item(val, first, sizeof first);
    /* Blank-split keeping (...) groups whole. Over-long tokens truncate and
     * then match nothing (fail closed per token, never the declaration). */
    char toks[8][CSS_TOK_MAX];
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
                    if (k + 1 < CSS_TOK_MAX) toks[nt][k++] = c;
                    ++p;
                    if (c == '\\' && *p != '\0') {
                        if (k + 1 < CSS_TOK_MAX) toks[nt][k++] = *p;
                        ++p;
                    } else if (c == quote) {
                        quote = 0;
                    }
                } else if (c == '"' || c == '\'') {
                    quote = c;
                    if (k + 1 < CSS_TOK_MAX) toks[nt][k++] = c;
                    ++p;
                } else if (c == '(') {
                    ++depth;
                    if (k + 1 < CSS_TOK_MAX) toks[nt][k++] = c;
                    ++p;
                } else if (c == ')') {
                    if (depth > 0) --depth;
                    if (k + 1 < CSS_TOK_MAX) toks[nt][k++] = c;
                    ++p;
                } else if ((c == ' ' || c == '\t') && depth == 0) {
                    break;
                } else {
                    if (k + 1 < CSS_TOK_MAX) toks[nt][k++] = c;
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
static int expand_transition(const char *val, css_decl *dst, int cap) {
    if (cap < 4) return 0;
    if (csel_ci_eq(val, "none")) {
        dst[0].prop = P_TRANSITION_PROPERTY; dst[0].ival = 0; return 1;
    }
    char first[CSS_URL_MAX];
    first_comma_item(val, first, sizeof first);
    char tok[CSS_TOK_MAX];
    char toks[4][CSS_TOK_MAX];
    int nt = 0;
    const char *p = first;
    while (nt < 4 && next_ws_token(&p, tok, sizeof tok)) {
        size_t tl = strlen(tok);
        if (tl >= CSS_TOK_MAX) break;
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
static int expand_filter(const char *val, css_decl *dst, int cap) {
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
        char tok[CSS_TOK_MAX];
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
            char arg[CSS_TOK_MAX];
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

/* backdrop-filter / -webkit-backdrop-filter (2026-07-19, glassmorphism v1):
 * same lax space-separated function-list grammar as expand_filter, but v1
 * consumes ONLY blur(Npx); other functions in the list are ignored (so the
 * ubiquitous "blur(10px) saturate(1.8)" combo still gets its blur). url()
 * never accepted; "none" emits nothing. */
static int expand_backdrop_filter(const char *val, css_decl *dst, int cap) {
    if (csel_substr(val, "url(", 1)) return 0;
    if (csel_ci_eq(val, "none")) return 0;
    const char *p = val;
    char tok[CSS_TOK_MAX];
    int n = 0;
    while (n + 1 <= cap && next_ws_token(&p, tok, sizeof tok)) {
        if (strncmp(tok, "blur(", 5) == 0) {
            const char *body = filter_paren_body(tok, "blur(", 5);
            if (!body) continue;
            int px;
            if (interp_len(body, 0, &px) && px >= 0) {
                dst[n].prop = P_BACKDROP_BLUR; dst[n].ival = px; ++n;
            }
        }
    }
    return n;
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
static int expand_bg_position(const char *val, css_decl *dst, int cap) {
    if (cap < 4) return 0;
    int px[2] = { CSS_LEN_UNSET, CSS_LEN_UNSET };
    int pm[2] = { 0, 0 };
    int seen[2] = { 0, 0 };
    int center_on[2] = { 0, 0 }; /* axis claimed by a bare center (yieldable) */
    const char *p = val;
    char tok[CSS_TOK_MAX];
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
            char nx[CSS_TOK_MAX];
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
static int expand_bg_size(const char *val, css_decl *dst, int cap) {
    if (cap < 5) return 0;
    int kw = interp_bg_size(val);
    int w = CSS_LEN_UNSET, h = CSS_LEN_UNSET, wp = 0, hp = 0;
    if (kw == CSS_BGS_COVER || kw == CSS_BGS_CONTAIN) {
        /* A keyword sizes both axes; the explicit pair must not survive under it. */
    } else {
        const char *p = val;
        char tok[CSS_TOK_MAX];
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
        char extra[CSS_TOK_MAX];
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

/* R8: escapes inside a quoted content value are decoded by csel_unescape
 * (css_select), the one CSS Syntax 4.3.7 decoder shared with selector idents. */

/* content: attr(name[, fallback]) marker. Stored as "\x01attr:" + lowercased name
 * + optional "\x1f" + fallback (unescaped). The 0x01 prefix can never start a real
 * quoted string value (a control char + literal), so the marker is unambiguous. */
#define CSS_ATTR_MARK "\x01" "attr:"
#define CSS_ATTR_SEP  '\x1f'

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
static int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,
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

/* R8: content property. Extracts quoted string, stores in content pool, emits
 * P_CONTENT with pool index. Returns 1 if parsed. */
static int expand_content(const char *val, css_decl *dst, int cap,
                          char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap) {
    if (cap < 1) return 0;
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
    int q = (val[0] == '"' || val[0] == '\'') ? val[0] : 0;
    if (!q) return 0;
    size_t len = strlen(val);
    /* len == 2 is the EMPTY string, `content: ""`, which is valid and meaningful:
     * it is how an author makes a pseudo-element exist so that its own box
     * properties (a decorative bar, an icon, a clearfix) have something to apply
     * to. Requiring three characters dropped it. */
    if (len < 2 || val[len-1] != q) return 0;
    size_t inner_len = len - 2;
    char buf[CSS_URL_MAX];
    if (inner_len >= sizeof buf) inner_len = sizeof buf - 1;
    csel_unescape(buf, sizeof buf, val + 1, inner_len);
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
static int expand_grid_areas(const char *val, css_decl *dst, int cap,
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
static int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end) {
    if (cap < 2) return 0;
    int a, b;
    if (!fx_grid_line_parse(val, &a, &b)) return 0;
    dst[0].prop = p_start; dst[0].ival = a;
    dst[1].prop = p_end;   dst[1].ival = b;
    return 2;
}

static int expand_grid_area(const char *val, css_decl *dst, int cap) {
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
static int expand_grid_template(const char *val, css_decl *dst, int cap,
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

static size_t sel_list_comma(const char *s, size_t i, size_t end);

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
    char tok[CSS_TOK_MAX];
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
static int expand_box_shadow(const char *val, css_decl *dst, int cap) {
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
static int interp_flex_factor(const char *v) {
    double num;
    const char *end;
    if (!parse_num(v, &num, &end) || *end != '\0' || num < 0.0) return -1;
    return css_round_clamp(num * 100.0, 0, CSS_FLEX_FACTOR_MAX);
}

/* flex-basis: `auto`/`content` -> CSS_LEN_AUTO; a non-negative length -> px; a
 * percentage as per-mille encoded negative (e.g. 75% -> -(1000000+750)). Returns 1
 * with *out, 0 if unsupported. */
static int interp_flex_basis(const char *v, int *out) {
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
static int expand_flex(const char *val, css_decl *dst, int cap) {
    if (cap < 3) return 0;
    int grow, shrink, basis;
    if (csel_ci_eq(val, "none"))         { grow = 0;   shrink = 0;   basis = CSS_LEN_AUTO; }
    else if (csel_ci_eq(val, "auto"))    { grow = 100; shrink = 100; basis = CSS_LEN_AUTO; }
    else if (csel_ci_eq(val, "initial")) { grow = 0;   shrink = 100; basis = CSS_LEN_AUTO; }
    else {
        int g = 0, sh = 0, ba = 0, have_g = 0, have_sh = 0, have_ba = 0;
        const char *p = val;
        int ntok = 0;
        char tok[CSS_TOK_MAX];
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
static int interp_align_kw(const char *v, int allow_auto, int allow_dist) {
    /* <overflow-position> (safe/unsafe) only matters when the item overflows;
     * <baseline-position> first/last both align on a baseline here. */
    if (csel_ci_starts(v, "safe ")) v += 5;
    else if (csel_ci_starts(v, "unsafe ")) v += 7;
    else if (csel_ci_starts(v, "first ")) v += 6;
    else if (csel_ci_starts(v, "last ")) v += 5;
    while (*v == ' ') ++v;
    if (allow_auto && csel_ci_eq(v, "auto")) return CSS_AK_AUTO;
    /* `normal` behaves as stretch for flex and grid items (Box Align 3 6.3). */
    if (!allow_dist && csel_ci_eq(v, "normal")) return CSS_AK_STRETCH;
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

static int interp_flex_direction(const char *v) {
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
static int interp_box_orient(const char *v) {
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
static int interp_flex_pack(const char *v) {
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
static int interp_flex_line_pack(const char *v) {
    if (csel_ci_eq(v, "start")) return CSS_AK_START;
    if (csel_ci_eq(v, "end")) return CSS_AK_END;
    if (csel_ci_eq(v, "center")) return CSS_AK_CENTER;
    if (csel_ci_eq(v, "justify")) return CSS_AK_SPACE_BETWEEN;
    if (csel_ci_eq(v, "distribute")) return CSS_AK_SPACE_AROUND;
    if (csel_ci_eq(v, "stretch")) return CSS_AK_STRETCH;
    return -1;
}

static int interp_flex_wrap(const char *v) {
    if (csel_ci_eq(v, "nowrap")) return CSS_FW_NOWRAP;
    if (csel_ci_eq(v, "wrap")) return CSS_FW_WRAP;
    if (csel_ci_eq(v, "wrap-reverse")) return CSS_FW_WRAP_REVERSE;
    return -1;
}

/* grid-auto-flow: the first row/column axis keyword wins; `dense` ignored. */
static int interp_grid_flow(const char *v) {
    const char *p = v;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0') break;
        char tok[CSS_TOK_MAX];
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
static size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap) {
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\n' || s[a] == '\r')) ++a;
    while (b > a && (s[b-1] == ' ' || s[b-1] == '\t' || s[b-1] == '\n' || s[b-1] == '\r')) --b;
    size_t n = b - a;
    if (n + 1 > cap) return (size_t)-1;
    memcpy(dst, s + a, n);
    dst[n] = '\0';
    return n;
}

/* Strips a trailing "!important" (case-insensitive, with optional whitespace before
 * '!' and between '!' and the keyword) from val, in place. Returns 1 if found. A '!'
 * that does not begin "!important" is left intact (the value will fail to interpret). */
static int strip_important(char *val) {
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
static int has_double_dash(const char *p, size_t n) {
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

static int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,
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
static int selector_is_root_scoped(const char *s, size_t a, size_t b,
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

enum { TR_LIST_MAX = 8 };

enum {
    SPEC_TX = 1u, SPEC_TY = 2u, SPEC_SX = 4u, SPEC_SY = 8u,
    SPEC_ROT = 16u, SPEC_SKX = 32u, SPEC_SKY = 64u,
    SPEC_ALL7 = SPEC_TX | SPEC_TY | SPEC_SX | SPEC_SY | SPEC_ROT | SPEC_SKX | SPEC_SKY
};

/**
 * Right-multiply 2D affine matrices: out = l * r (r applies first).
 *
 * Contract: matrices are {a,b,c,d,e,f} with x' = a*x + c*y + e and
 * y' = b*x + d*y + f, the layout expand_transform's matrix() branch
 * decomposes. Pure arithmetic, no allocation, no I/O.
 */
static void tr_mul(double out[6], const double l[6], const double r[6]) {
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
static int tr_decompose(const double m[6], int *tx, int *ty, int *rot,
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
        char tok[CSS_TOK_MAX];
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
        char a[CSS_TOK_MAX], b[CSS_TOK_MAX], c[CSS_TOK_MAX];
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
            if (deg != 0) return 0;   /* edge-on tilt: no 2D form, fail closed */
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
        ++n;
    }
    if (spec & SPEC_TY) {
        dst[n].prop = P_TRANSFORM_TY;
        dst[n].ival = (typ != 0 && ty == 0) ? CSS_LEN_UNSET : ty;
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
static int expand_transform(const char *val, css_decl *dst, int cap) {
    if (cap < 2) return 0;
    const char *p = val;
    while (*p == ' ' || *p == '\t') ++p;

    /* `transform: none` is the initial value and, on a page, a RESET -- it is how a
     * rule cancels a transform a lower-specificity rule applied. Dropping it left
     * the transform in place, which is the opposite of what the author wrote. It
     * emits the identity explicitly rather than returning 0, so it claims the
     * cascade slots instead of yielding them. */
    if (csel_ci_eq(p, "none")) {
        dst[0].prop = P_TRANSFORM_TX; dst[0].ival = 0;
        dst[1].prop = P_TRANSFORM_TY; dst[1].ival = 0;
        int k = 2;
        if (k < cap) { dst[k].prop = P_TRANSFORM_SX;  dst[k].ival = 100; ++k; }
        if (k < cap) { dst[k].prop = P_TRANSFORM_SY;  dst[k].ival = 100; ++k; }
        if (k < cap) { dst[k].prop = P_TRANSFORM_ROTATE; dst[k].ival = 0; ++k; }
        if (k < cap) { dst[k].prop = P_TRANSFORM_SKX;    dst[k].ival = 0; ++k; }
        if (k < cap) { dst[k].prop = P_TRANSFORM_SKY;    dst[k].ival = 0; ++k; }
        return k;
    }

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

    char a[CSS_TOK_MAX], b[CSS_TOK_MAX];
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
        dst[1].prop = P_PCT_FIRST + CSS_PCT_TRANSLATE_X; dst[1].ival = txp;
        return 2;
    }
    if (kind == TR_Y) {
        if (has_second || !interp_lp(a, 0, 1, &ty, &typ)) return 0;
        if (cap < 2) return 0;
        dst[0].prop = P_TRANSFORM_TY; dst[0].ival = (typ != 0 && ty == 0) ? CSS_LEN_UNSET : ty;
        dst[1].prop = P_PCT_FIRST + CSS_PCT_TRANSLATE_Y; dst[1].ival = typ;
        return 2;
    }
    ty = 0; typ = 0;
    if (!interp_lp(a, 0, 1, &tx, &txp)) return 0;
    if (has_second && !interp_lp(b, 0, 1, &ty, &typ)) return 0;
    if (cap < 4) return 0;
    dst[0].prop = P_TRANSFORM_TX; dst[0].ival = (txp != 0 && tx == 0) ? CSS_LEN_UNSET : tx;
    dst[1].prop = P_TRANSFORM_TY; dst[1].ival = (typ != 0 && ty == 0) ? CSS_LEN_UNSET : ty;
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
static int expand_transform_origin(const char *val, css_decl *dst, int cap) {
    if (cap < 2) return 0;
    char a[CSS_TOK_MAX], b[CSS_TOK_MAX], extra[CSS_TOK_MAX];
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
static int expand_gap(const char *val, css_decl *dst, int cap) {
    char a[CSS_TOK_MAX], b[CSS_TOK_MAX], extra[CSS_TOK_MAX];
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
static int expand_place(const char *prop, const char *val, css_decl *dst, int cap) {
    char a[CSS_TOK_MAX], b[CSS_TOK_MAX], extra[CSS_TOK_MAX];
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
static int expand_clip(const char *val, css_decl *dst, int cap) {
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
 * `inset()` is also honoured as a clip rectangle on the clip edges (cb_clip_inset); the other
 * shapes are not modelled and clip nothing. `none` releases both. The legacy `rect()`
 * idiom of visually-hidden text clips nothing the engine models: accepted, no effect. */
static int expand_clip_path(const char *val, css_decl *dst, int cap) {
    const char *v = val;
    while (*v == ' ') ++v;
    int px[4], pm[4];
    if (strncmp(v, "inset(", 6) == 0 && cb_clip_inset(v, px, pm) && cap >= 9) {
        dst[0].prop = P_ISOLATION; dst[0].ival = CSS_ISO_ISOLATE;
        for (int i = 0; i < 4; ++i) {
            dst[1 + i].prop = P_CLIP_TOP + i;    dst[1 + i].ival = px[i];
            dst[5 + i].prop = P_CLIP_TOP_PM + i; dst[5 + i].ival = pm[i];
        }
        return 9;
    }
    if (strncmp(v, "inset(", 6) == 0 || strncmp(v, "circle(", 7) == 0 ||
        strncmp(v, "ellipse(", 8) == 0 || strncmp(v, "polygon(", 8) == 0 ||
        strncmp(v, "path(", 5) == 0 || strncmp(v, "url(", 4) == 0) {
        if (cap < 1) return 0;
        dst[0].prop = P_ISOLATION; dst[0].ival = CSS_ISO_ISOLATE;
        return 1;
    }
    if (strncmp(v, "none", 4) == 0 && cap >= 5) {
        dst[0].prop = P_ISOLATION; dst[0].ival = 0;
        for (int i = 0; i < 4; ++i) { dst[1 + i].prop = P_CLIP_TOP + i; dst[1 + i].ival = CSS_LEN_UNSET; }
        return 5;
    }
    if (strncmp(v, "rect(", 5) == 0 && cap >= 1) {
        dst[0].prop = P_ISOLATION; dst[0].ival = 0;
        return 1;
    }
    return 0;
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
static void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap) {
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
static int expand_fontfamily(const char *val, css_decl *dst, int cap,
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
 * closed). Unmentioned longhands stay unset -- this cascade has no
 * reset-to-initial, a documented simplification. A family that maps to no
 * generic bucket keeps the rest of the shorthand (same net effect as the
 * font-family longhand dropping an unknown name). */
static int expand_font(const char *val, css_decl *dst, int cap,
                       char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                       size_t contentcap) {
    const char *p = val;
    char tok[CSS_TOK_MAX];
    int style = -1, weight = -1, variant = -1;

    for (;;) {
        const char *save = p;
        if (!next_ws_token(&p, tok, sizeof tok)) return 0;  /* ran out: no size */
        if (csel_ci_eq(tok, "normal")) continue;  /* ambiguous reset: leave unset */
        if (csel_ci_eq(tok, "italic") || csel_ci_eq(tok, "oblique")) { style = 1; continue; }
        if (csel_ci_eq(tok, "small-caps")) { variant = CSS_FV_SMALL_CAPS; continue; }
        if (csel_ci_eq(tok, "bold") || csel_ci_eq(tok, "bolder")) { weight = 1; continue; }
        if (csel_ci_eq(tok, "lighter")) { weight = 0; continue; }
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
    int line = 0;
    char *slash = strchr(tok, '/');
    if (slash != NULL) *slash = '\0';
    int size_abs;
    int size = interp_fontsize_ex(tok, &size_abs);
    if (size < 0) return 0;
    if (slash != NULL) {
        line = interp_lineheight(slash + 1);
        if (line < 0) return 0;   /* a present but invalid line-height: all invalid */
    }

    while (*p == ' ' || *p == '\t') ++p;
    if (*p == '\0') return 0;     /* family required */
    int fam = interp_fontfamily(p);

    int n = 0;
    if (cap < 7) return 0;
    if (style >= 0)   { dst[n].prop = P_STYLE;        dst[n].ival = style;   ++n; }
    if (weight >= 0)  { dst[n].prop = P_WEIGHT;       dst[n].ival = weight;  ++n; }
    if (variant >= 0) { dst[n].prop = P_FONT_VARIANT; dst[n].ival = variant; ++n; }
    dst[n].prop = P_FONTSIZE; dst[n].ival = size;     ++n;
    dst[n].prop = P_FONTABS;  dst[n].ival = size_abs; ++n;
    if (line > 0)     { dst[n].prop = P_LINEHEIGHT;   dst[n].ival = line;    ++n; }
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

/* Maps property name `prop` (lowercased) + value `val` to css_decl(s) in dst (up to
 * cap). Returns the number written (0 if unsupported). Most properties emit one; the
 * margin/padding shorthands expand to up to four (one per side). The important flag is
 * left to the caller (parse_one_decl stamps it). */
/* `known` (optional) reports whether the property NAME reached a branch of the
 * dispatch below, which is what separates "not implemented" from "implemented but
 * this value was rejected" for the drop log (spec/css_drops.md). It is written at
 * the two exits that mean "no name matched" and nowhere else, so the dispatch stays
 * the single source of truth -- a parallel list of known names would go stale on the
 * next property added. */
static int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap,
                           char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap,
                           int *known);

/* CSS Transforms 2: the individual `translate`, `scale` and `rotate` properties.
 * Each is the single-function `transform` it names and writes ONLY that function's
 * slots, so the three compose with one another (`translate:10px; rotate:5deg`) the
 * way they do in a browser, and `none` resets just its own slots. Limitation: when
 * one of them AND `transform` write the same slot, the later declaration wins
 * instead of the two multiplying (no page measured needs both on one element).
 * A third (z) component or a 3D rotation axis fails closed, as in the list path. */
static int expand_individual_transform(const char *prop, const char *val,
                                       css_decl *dst, int cap) {
    char t1[CSS_TOK_MAX], t2[CSS_TOK_MAX], t3[CSS_TOK_MAX], fn[3 * CSS_TOK_MAX + 16];
    const char *q = val;
    int n = 0;
    if (next_ws_token(&q, t1, sizeof t1)) ++n;
    if (n == 1 && next_ws_token(&q, t2, sizeof t2)) ++n;
    if (n == 2 && next_ws_token(&q, t3, sizeof t3)) ++n;
    if (n == 0 || next_ws_token(&q, fn, sizeof fn)) return 0;
    int is_tr = strcmp(prop, "translate") == 0;
    int is_sc = strcmp(prop, "scale") == 0;
    if (n == 1 && csel_ci_eq(t1, "none")) {
        if (is_tr) {
            if (cap < 2) return 0;
            dst[0].prop = P_TRANSFORM_TX; dst[0].ival = 0;
            dst[1].prop = P_TRANSFORM_TY; dst[1].ival = 0;
            return 2;
        }
        if (is_sc) {
            if (cap < 2) return 0;
            dst[0].prop = P_TRANSFORM_SX; dst[0].ival = 100;
            dst[1].prop = P_TRANSFORM_SY; dst[1].ival = 100;
            return 2;
        }
        dst[0].prop = P_TRANSFORM_ROTATE; dst[0].ival = 0;
        return 1;
    }
    int w;
    if (!is_tr && !is_sc) {
        /* rotate: <angle> | z <angle>. x / y / <vector> would need 3D. */
        if (n == 1) w = snprintf(fn, sizeof fn, "rotate(%s)", t1);
        else if (n == 2 && csel_ci_eq(t1, "z")) w = snprintf(fn, sizeof fn, "rotate(%s)", t2);
        else return 0;
    } else {
        const char *name = is_tr ? "translate" : "scale";
        if (n == 3) {
            if (!is_tr || !(csel_ci_eq(t3, "0") || csel_ci_eq(t3, "0px"))) return 0;
            n = 2;
        }
        w = (n == 1) ? snprintf(fn, sizeof fn, "%s(%s)", name, t1)
                     : snprintf(fn, sizeof fn, "%s(%s, %s)", name, t1, t2);
    }
    if (w < 0 || (size_t)w >= sizeof fn) return 0;
    return expand_transform(fn, dst, cap);
}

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
    char tok[4][CSS_TOK_MAX];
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
            char v1[CSS_TOK_MAX], v2[CSS_TOK_MAX];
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
        if (memchr(val, ',', vlen) != NULL && vlen != (size_t)-1) {
            layer = malloc(vlen + 1);
            if (layer == NULL) return 0;
            first_comma_item(val, layer, vlen + 1);
            val = layer;
        }
        int n = expand_background(val, dst, cap, urltab, nurl, urlcap);
        if (n > 0 && !css_wide_keyword(val)) n += expand_background_layer(val, dst + n, cap - n);
        free(layer);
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
    else if (strcmp(prop, "line-height") == 0)       { prop_id = P_LINEHEIGHT; ival = interp_lineheight(val); }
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
        char first[CSS_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        prop_id = P_BG_REPEAT; ival = interp_bg_repeat2(first);
    }
    else if (strcmp(prop, "background-size") == 0) {
        char first[CSS_TOK_MAX];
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
        char first[CSS_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int ms = interp_time_ms(first);
        if (ms < 0) return 0;
        dst[0].prop = P_ANIM_DURATION; dst[0].ival = ms; return 1;
    }
    else if (strcmp(prop, "animation-name") == 0) {
        /* store name in ival as first-char encoding for cascade; the full
         * name string is recovered later from sheet->keyframes[] by matching
         * first character + length (see resolve_anim_keyframes). */
        char first[CSS_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        if (first[0] == '\0') return 0;
        int enc = (int)(first[0]) | ((int)(strlen(first) > 63 ? 63 : strlen(first)) << 8);
        dst[0].prop = P_ANIM_NAME; dst[0].ival = enc; return 1;
    }
    else if (strcmp(prop, "animation-iteration-count") == 0) {
        char first[CSS_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        if (csel_ci_eq(first, "infinite")) { dst[0].prop = P_ANIM_ITERS; dst[0].ival = -1; return 1; }
        double d; const char *e;
        if (!parse_num(first, &d, &e) || *e != '\0' || d < 0.0) return 0;
        dst[0].prop = P_ANIM_ITERS; dst[0].ival = anim_iters(d); return 1;
    }
    else if (strcmp(prop, "animation-direction") == 0) {
        char first[CSS_TOK_MAX];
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
        char first[CSS_TOK_MAX];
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
        char first[CSS_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int iv = anim_easing_iv(first);
        if (iv < 0) return 0;
        dst[0].prop = P_ANIM_TIMING; dst[0].ival = iv; return 1;
    }
    else if (strcmp(prop, "animation-delay") == 0) {
        char first[CSS_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int ms = interp_time_ms(first);
        if (ms < 0) return 0;
        dst[0].prop = P_ANIM_DELAY; dst[0].ival = ms; return 1;
    }
    else if (strcmp(prop, "transition-duration") == 0) {
        char first[CSS_TOK_MAX];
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
        char first[CSS_TOK_MAX];
        first_comma_item(val, first, sizeof first);
        int iv = anim_easing_iv(first);
        if (iv < 0) return 0;
        dst[0].prop = P_TRANSITION_TIMING; dst[0].ival = iv; return 1;
    }
    else if (strcmp(prop, "transition-delay") == 0) {
        char first[CSS_TOK_MAX];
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
        char first[CSS_TOK_MAX];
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
    else if (strcmp(prop, "grid-auto-columns") == 0 || strcmp(prop, "grid-auto-rows") == 0) {
        /* Implicit tracks are shared equally by the layout, which is exactly auto and
         * 1fr (a stretched auto track grows by an equal share). A fixed size would
         * be a lie, so it stays a visible drop. */
        int rows = (prop[10] == 'r');   /* grid-auto-rows: 1fr would equalise heights */
        if (!(csel_ci_eq(val, "auto") ||
              (!rows && (csel_ci_eq(val, "1fr") || csel_ci_eq(val, "minmax(0,1fr)") ||
                         csel_ci_eq(val, "minmax(0, 1fr)")))))
            return 0;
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
            dst[k].wide = 1;
        }
        return n;
    }
    return 0;
}

/* The two value-level rules that hold for EVERY property, applied once around the
 * dispatch so no per-property branch has to remember them. Order matters: the
 * dispatch runs first, so a property whose own grammar happens to define one of
 * these spellings keeps its meaning. */
static int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap,
                           char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap,
                           int *known) {
    int nw = interpret_prop_dispatch(prop, val, dst, cap, urltab, nurl, urlcap,
                                     contenttab, ncontent, contentcap, known);
    if (nw > 0) return nw;
    /* An unknown property NAME has no grammar to retry against. */
    if (known != NULL && *known == 0) return 0;

    char bare[CSS_TOK_MAX];
    if (devendor_value(val, bare, sizeof bare)) {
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
static void drop_record(css_drop_log *log, const char *prop, const char *val, int cause) {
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
static int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl) {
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
            size_t vl = strlen(v);
            if (vl == 0) return 0;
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
            return marker;
        }
        use_val = resolved;
    } else if (csel_substr(val, "env(", 1)) {
        if (!cvr_resolve(val, resolved, sizeof resolved, vs)) {
            drop_record(log, prop, val, CSS_DROP_BAD_VALUE);
            return 0;
        }
        use_val = resolved;
    }

    int known = 1;
    int nw = interpret_prop(prop, use_val, dst + marker, cap - marker, urltab, nurl, urlcap,
                             contenttab, ncontent, contentcap, &known);
    if (nw == 0) {
        drop_record(log, prop, use_val,
                    known ? CSS_DROP_BAD_VALUE : CSS_DROP_UNKNOWN_PROP);
    }
    for (int i = 0; i < nw; ++i) dst[marker + i].important = important;
    if (marker) dst[0].span = nw;
    return nw + marker;
}

/* Splits a ';'-separated declaration block into dst (up to cap). Returns count.
 * tab/ntab is the custom-property table var() resolves against (NULL/0 when none,
 * e.g. an inline style resolved against a NULL sheet). urltab/nurl/urlcap is the
 * background-image url() pool (see P_BG_IMAGE_URL). */
static size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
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
static size_t sel_list_comma(const char *s, size_t i, size_t end) {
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

/* Adds a rule: selector list s[ss,se), declaration block s[ds,de). */
static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     size_t ds, size_t de, css_drop_log *log) {
    css_sel tmp[CSS_SELS_PER_GROUP];
    int got = 0;
    size_t i = ss;
    csel_is_alt alts[CSEL_IS_MAX_ALT];
    while (i < se && got < CSS_SELS_PER_GROUP) {
        size_t j = sel_list_comma(s, i, se);
        size_t nalt = 0;
        if (csel_expand_is(s, i, j, alts, CSEL_IS_MAX_ALT, &nalt)) {
            /* :is()/:where() with a complex argument: its plain-selector rewrite, each
             * alternative with the original's specificity (spec/css_select.md). */
            for (size_t k = 0; k < nalt && got < CSS_SELS_PER_GROUP; ++k) {
                if (!csel_parse(alts[k].text, 0, strlen(alts[k].text), &tmp[got])) continue;
                tmp[got].spec = alts[k].spec;
                ++got;
            }
        } else if (csel_parse(s, i, j, &tmp[got])) {
            ++got;
        }
        i = (j < se) ? j + 1 : j;
    }
    if (got == 0) return;  /* no supported selector: skip the whole rule */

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
        if (nc <= sh->decls_cap) return;                  /* overflow: fail closed */
        css_decl *g = (css_decl *)realloc(sh->decls, nc * sizeof *g);
        if (g == NULL) return;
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
    if (dn == 0) return;

    sh->ndecls += dn;

    /* Grow rules array if needed. */
    if (sh->nrules >= sh->rules_cap) {
        size_t nc = sh->rules_cap ? sh->rules_cap * 2 : CSS_INIT_RULES;
        css_rule *g = (css_rule *)realloc(sh->rules, nc * sizeof *g);
        if (g == NULL) return;
        sh->rules = g;
        sh->rules_cap = nc;
    }
    size_t rule_idx = sh->nrules;
    sh->rules[rule_idx].start = dstart;
    sh->rules[rule_idx].count = dn;
    ++sh->nrules;

    /* Grow sels array if needed. */
    for (int g = 0; g < got; ++g) {
        if (sh->nsels >= sh->sels_cap) {
            size_t nc = sh->sels_cap ? sh->sels_cap * 2 : CSS_INIT_SELS;
            css_sel **gr = (css_sel **)realloc(sh->sels, nc * sizeof *gr);
            if (gr == NULL) break;  /* keep what we have */
            sh->sels = gr;
            sh->sels_cap = nc;
        }
        tmp[g].rule = (int)rule_idx;
        tmp[g].layer = sh->cur_layer;
        tmp[g].cq = sh->cur_cq;
        tmp[g].order = (int)sh->nsels;
        css_sel *dst = csel_compact_dup(&tmp[g]);
        if (dst == NULL) break;
        sh->sels[sh->nsels++] = dst;
    }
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
    cmq_env env = { m->width_px, CSS_MEDIA_DEFAULT_HEIGHT, m->prefers_dark, m->print };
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
static int supports_decl_ok(void *ctx, const char *prop, const char *val) {
    (void)ctx;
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


/* Anti-DoS bounds of the @container condition table. */
#define CSS_MAX_CQ      4096u
#define CSS_CQ_TEXT_MAX 480u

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
static int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope) {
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

/* Nesting bound for conditional group rules (@media, @supports, @layer) -- they
 * nest in real sheets (a @layer holding @media holding @supports). */
#define CSS_MEDIA_MAX_DEPTH 8

/* Structure-aware custom-property collection (see the block comment above
 * cvr_collect_decls): walks s[start,end) with the same @media gating as
 * parse_block (a non-matching block — e.g. a dark palette in a light render — is
 * skipped whole; other @-rules are opaque) and folds `--name: value` declarations
 * into tab only from rules with a root-scoped selector (selector_is_root_scoped
 * against root_scope). Runs BEFORE parse_block so every rule's var() references
 * resolve against the complete applicable table regardless of document order. */
static void collect_custom_props_scoped(const char *s, size_t start, size_t end,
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
static void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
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
                    if (fam[0] != '\0' && sh->nfont_faces < CSS_MAX_FONT_FACES) {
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
                                    else if (p == P_TRANSFORM_TX) ktx = kdecls[dd].ival;
                                    else if (p == P_TRANSFORM_TY) kty = kdecls[dd].ival;
                                    else if (p == P_TRANSFORM_SX) ksx = kdecls[dd].ival;
                                    else if (p == P_TRANSFORM_SY) ksy = kdecls[dd].ival;
                                    else if (p == P_TRANSFORM_ROTATE) krot = kdecls[dd].ival;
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

/* Unit scales for len_rebase; a scale <= 0 leaves that unit family untouched. */
typedef struct len_rebase_ctx {
    double rem_px;    /* 1rem in px (the author's root font-size) */
    double vw_px;     /* 1vw in px: the RENDER width / 100 (what @media sees) */
    double vh_px;     /* 1vh in px: the normalized height / 100 (anti-fp) */
    int    in_block;  /* 1: s is a declaration list (inline style), not a sheet */
} len_rebase_ctx;

/* px per unit for a unit identifier u[0,len) under c, or 0 when c leaves it alone.
 * The viewport WIDTH family is vw/vi (inline axis = width, horizontal writing) with
 * the s/l/d variants of CSS Values 4 6.1.2 -- no toolbars here, so all three are
 * the same viewport. vmin/vmax take both axes, so they are rewritten too; vh/vb
 * are not: they already resolve against the normalized height. */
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
static char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen) {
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
    sh->nkeyframes = 0;
    sh->nfont_faces = 0;
    while (sh->nraw > 0) free(sh->raw[--sh->nraw]);
    cvr_reset(&sh->initial);
    memset(&sh->layers, 0, sizeof sh->layers);
    sh->cur_layer = 0;
    sh->cur_layer_path[0] = '\0';
    while (sh->ncq > 0) free(sh->cq[--sh->ncq].text);
    sh->cur_cq = 0;
}

static void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                                        const css_media *m, const char *root_scope,
                                        cvr_table *tab, cvr_table *initial, int depth);
static void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        const css_media *media, int depth, css_drop_log *log);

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
static double sheet_root_font_px(const css_sheet *sh) {
    css_style root = css_resolve(sh, "html", NULL, NULL, 0, NULL, 0);
    if (root.font_scale <= 0) return 16.0;
    return 16.0 * (double)root.font_scale / 100.0;
}

/* Removes C-style block comments into a fresh NUL-terminated buffer (each comment
 * becomes one space). Caller frees. */
static char *strip_comments(const char *text, size_t len, size_t *outlen) {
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
    while (i < len) {
        if (i + 1 < len && text[i] == '/' && text[i+1] == '*') {
            i += 2;
            while (i + 1 < len && !(text[i] == '*' && text[i+1] == '/')) ++i;
            i = (i + 1 < len) ? i + 2 : len;
            buf[o++] = ' ';
        } else {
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
    css_media def = { 0, 0, CSS_MEDIA_DEFAULT_WIDTH, NULL, NULL };  /* screen / light / desktop */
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
         * that path stays byte-identical. vh keeps the normalized 1080. */
        if (m->width_px > 0 && m->width_px != CSS_MEDIA_DEFAULT_WIDTH) {
            const len_rebase_ctx vc = { 0.0, (double)m->width_px / 100.0,
                                        (double)CSS_MEDIA_DEFAULT_HEIGHT / 100.0, 0 };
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
        double rem_px = sheet_root_font_px(sh);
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
                if (sheet_root_font_px(sh) != rem_px) {
                    if (log != NULL) { log->n = 0; log->total = 0; }
                    sheet_reparse(sh, clean, clen, m, root_scope, log);
                } else {
                    sh->rw_rem_px = rem_px;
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

static void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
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
        if (wem != NULL) wem[slot] = d->emil;
        if (wv  != NULL) wv[slot]  = d->ival;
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
            case P_WEIGHT:   o->bold = d->ival; break;
            case P_STYLE:    o->italic = d->ival; break;
            case P_TEXTDECO:       o->text_decoration = d->ival; break;
            case P_TEXTDECO_COLOR: o->text_decoration_color = d->ival; break;
            case P_TEXTDECO_STYLE: o->text_decoration_style = d->ival; break;
            case P_DISPLAY:
                o->display = (css_display)(d->ival & CSS_DISP_INNER_MASK);
                o->display_inline = (d->ival & CSS_DISP_INLINE_OUTER) != 0;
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
            case P_WIDTH:      o->width = d->ival; o->width_auto = (d->wide != 0); break;
            case P_MAXWIDTH:   o->max_width = d->ival; break;

            case P_MINWIDTH:   o->min_width = d->ival; break;
            case P_HEIGHT:     o->height = d->ival; o->height_auto = (d->wide != 0); break;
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
            case P_ANIM_DURATION:       o->anim_duration_ms = d->ival; break;
            case P_ANIM_NAME: {
                /* Decode first-char + length from ival. Store the first
                 * character; the full name is recovered later in
                 * resolve_anim_keyframes by matching against sheet->keyframes[]. */
                char fc = (char)(d->ival & 0xff);
                int nlen = (d->ival >> 8) & 0xff;
                if (fc != '\0' && nlen > 0) {
                    o->anim_name[0] = fc;
                    o->anim_name[1] = '\0';
                } else {
                    o->anim_name[0] = '\0';
                }
                break;
            }
            case P_ANIM_ITERS:          o->anim_iterations = d->ival; break;
            case P_ANIM_DIR:            o->anim_direction = d->ival; break;
            case P_ANIM_FILL:           o->anim_fill_mode = d->ival; break;
            case P_ANIM_TIMING:         o->anim_timing = d->ival; break;
            case P_ANIM_DELAY:          o->anim_delay_ms = d->ival; break;
            case P_TRANSITION_DURATION: o->transition_duration_ms = d->ival; break;
            case P_TRANSITION_PROPERTY: o->transition_property = d->ival; break;
            case P_TRANSITION_TIMING:   o->transition_timing = d->ival; break;
            case P_TRANSITION_DELAY:    o->transition_delay_ms = d->ival; break;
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
 * font_scale is a percentage and font_abs says what of -- an ABSOLUTE size
 * (px/pt/rem/keyword) is a percentage of the CSS initial size, a RELATIVE one
 * (em/%/smaller/larger) a percentage of the INHERITED size. font_scale == 0
 * means the element declared no font-size at all, so it inherits unchanged.
 */
double css_computed_font_size(const css_style *o, double inherited_px) {
    if (o == NULL) return (inherited_px > 0.0) ? inherited_px : CL_INITIAL_FONT_SIZE;
    if (!(inherited_px > 0.0)) inherited_px = CL_INITIAL_FONT_SIZE;
    if (o->font_scale == 0) return inherited_px;
    double base = o->font_abs ? CL_INITIAL_FONT_SIZE : inherited_px;
    double fs = base * (double)o->font_scale / 100.0;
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

static double computed_font_size(const css_style *o, const css_element *el) {
    return css_computed_font_size_for_tag(o, (el != NULL) ? el->font_size : 0.0,
                                          (el != NULL) ? el->tag : NULL);
}

/* One matched selector, remembered between the passes of the element cascade. */
typedef struct css_match {
    const css_sel *sel;
    int            pseudo;
} css_match;

/* A competing `--name` declaration: cascade key, then its text. */
typedef struct css_cand {
    int imp, espec, ord, idx;
    const char *entry;   /* "--name\0value" in the sheet's raw pool */
} css_cand;

static int cand_cmp(const void *pa, const void *pb) {
    const css_cand *a = (const css_cand *)pa, *b = (const css_cand *)pb;
    int nc = strcmp(a->entry, b->entry);   /* group by name ("--name\0...") */
    if (nc != 0) return nc;
    if (a->imp != b->imp) return a->imp < b->imp ? -1 : 1;
    if (a->espec != b->espec) return a->espec < b->espec ? -1 : 1;
    if (a->ord != b->ord) return a->ord < b->ord ? -1 : 1;
    return (a->idx > b->idx) - (a->idx < b->idx);
}

/* The element's winning custom properties from its matched rules: grouped by name
 * and sorted into cascade order, so the last of each group is the winner. A winner
 * whose value is already the one the element inherits (`inh`) is not stored: it
 * changes no lookup, and a universal rule re-declaring Tailwind's thirty --tw-*
 * resets on every element would otherwise cost a table per element. A
 * ::before/::after rule declares them for the pseudo box, not the element. */
static void element_custom_props(const css_sheet *sheet, const css_match *mt, size_t nm,
                                 const cvr_scope *inh, cvr_table *own) {
    if (sheet == NULL || nm == 0) return;
    size_t n = 0;
    for (size_t k = 0; k < nm; ++k) {
        if (mt[k].pseudo == PSEUDO_BEFORE || mt[k].pseudo == PSEUDO_AFTER) continue;
        const css_rule *r = &sheet->rules[mt[k].sel->rule];
        for (size_t d = 0; d < r->count; ++d)
            if (sheet->decls[r->start + d].prop == P_META_CUSTOM) ++n;
    }
    if (n == 0) return;
    css_cand *c = (css_cand *)calloc(n, sizeof *c);
    if (c == NULL) return;
    size_t o = 0;
    for (size_t k = 0; k < nm && o < n; ++k) {
        if (mt[k].pseudo == PSEUDO_BEFORE || mt[k].pseudo == PSEUDO_AFTER) continue;
        const css_sel *sel = mt[k].sel;
        const css_rule *r = &sheet->rules[sel->rule];
        for (size_t d = 0; d < r->count && o < n; ++d) {
            const css_decl *dc = &sheet->decls[r->start + d];
            if (dc->prop != P_META_CUSTOM || dc->ival < 0 || (size_t)dc->ival >= sheet->nraw)
                continue;
            c[o].imp = dc->important;
            c[o].espec = car_effective_spec(sel->spec, sel->layer, dc->important);
            c[o].ord = sel->order;
            c[o].idx = (int)(r->start + d);
            c[o].entry = sheet->raw[dc->ival];
            ++o;
        }
    }
    qsort(c, o, sizeof *c, cand_cmp);
    for (size_t k = 0; k < o; ++k) {
        if (k + 1 < o && strcmp(c[k].entry, c[k + 1].entry) == 0) continue;  /* not the winner */
        const char *name = c[k].entry;
        size_t nl = strlen(name);
        const char *val = name + nl + 1;
        const char *was = cvr_lookup(inh, name, nl);
        if (was != NULL && strcmp(was, val) == 0) continue;
        (void)cvr_set(own, name, nl, val, strlen(val));
    }
    free(c);
}

/* url()/content strings a re-resolved declaration may carry; they only need to
 * live until apply_decl has copied them. */
#define CSS_VAR_POOL 4u

/* Re-resolves one var() source ("prop\0value") against the element's scope and
 * applies what it interprets to, exactly as the rule would have. */
static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
                             const char *entry, int important, const cvr_scope *sc,
                             int spec, int layer, int ord, int pseudo,
                             const css_element *el, const css_sheet *sheet) {
    const char *prop = entry;
    const char *val = entry + strlen(entry) + 1;
    char resolved[CSS_URL_MAX];
    if (!cvr_resolve(val, resolved, sizeof resolved, sc)) return;
    css_decl tmp[CSS_DECL_SLOTS_MIN];
    memset(tmp, 0, sizeof tmp);
    char urls[CSS_VAR_POOL][CSS_URL_MAX];
    char texts[CSS_VAR_POOL][CSS_URL_MAX];
    size_t nu = 0, nt = 0;
    int known = 1;
    int nw = interpret_prop(prop, resolved, tmp, (int)CSS_DECL_SLOTS_MIN, urls, &nu,
                            CSS_VAR_POOL, texts, &nt, CSS_VAR_POOL, &known);
    for (int i = 0; i < nw; ++i) {
        tmp[i].important = important;
        apply_decl(o, wi, ws, wo, wem, wv, &tmp[i], spec, layer, ord,
                   (const char (*)[CSS_URL_MAX])urls, (const char (*)[CSS_URL_MAX])texts,
                   pseudo, el, sheet);
    }
}

/* Applies one matched rule. es == NULL: the page-global meaning of every var()
 * (markers skipped, their spans applied). Otherwise each marker is re-resolved
 * against es and its span skipped. */
static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
                       const css_sheet *sheet, const css_sel *sel, int pseudo,
                       const cvr_scope *es, const css_element *el) {
    const css_rule *r = &sheet->rules[sel->rule];
    for (size_t d = 0; d < r->count; ++d) {
        const css_decl *dc = &sheet->decls[r->start + d];
        if (dc->prop == P_META_CUSTOM) continue;
        if (dc->prop == P_META_VARSRC) {
            if (es != NULL) {
                if (dc->ival >= 0 && (size_t)dc->ival < sheet->nraw)
                    apply_var_source(o, wi, ws, wo, wem, wv, sheet->raw[dc->ival],
                                     dc->important, es, sel->spec, sel->layer,
                                     sel->order, pseudo, el, sheet);
                d += (size_t)dc->span;
            }
            continue;
        }
        apply_decl(o, wi, ws, wo, wem, wv, dc, sel->spec, sel->layer, sel->order,
                   sheet->bg_urls, sheet->content_urls, pseudo, el, sheet);
    }
}

/*
 * Folds every font-relative length in the resolved style against this element's
 * computed font-size. This is the ONE place a font-relative length becomes
 * pixels, the way bx_lp_px is the one place a percentage does
 * (spec/css_length.md section 8.5).
 *
 * The correction is applied by re-running apply_decl with the winning
 * declaration's OWN specificity and order -- the cascade's test is
 * `ord >= wo[slot]`, so re-applying wins -- instead of a parallel slot->field
 * switch. A second mapping would be duplicated knowledge that goes stale the
 * next time a length property is added; this way a new property is folded as
 * soon as its emitter records a coefficient, with no edit here at all.
 *
 * Inert when the element computes to the initial font-size, which is what makes
 * the whole mechanism provably a no-op on a page that never restyles text.
 */
static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,
                               const int *wem, const int *wv,
                               const css_element *el,
                               const char (*urltab)[CSS_URL_MAX],
                               const char (*contenttab)[CSS_URL_MAX],
                               const css_sheet *sheet) {
    double fs = computed_font_size(o, el);
    if (!isfinite(fs) || fs <= 0.0 || fs == CL_INITIAL_FONT_SIZE) return;

    for (int slot = 0; slot < P_NSLOTS; ++slot) {
        if (wem[slot] == 0) continue;
        /* CSS_LEN_AUTO/UNSET are sentinels, not lengths: scaling them would turn
         * `width:auto` into a number. The emitter already refuses to record a
         * coefficient for auto; this is the belt to that braces. */
        if (wv[slot] == CSS_LEN_AUTO || wv[slot] == CSS_LEN_UNSET ||
            wv[slot] == CSS_WIDE_RESET) continue;

        double px = cl_em_refit((double)wv[slot], (double)wem[slot] / 1000.0,
                                CL_INITIAL_FONT_SIZE, fs);
        css_decl folded = {
            .prop = slot,
            .ival = css_round_clamp(px, -CSS_LEN_MAX, CSS_LEN_MAX),
            .important = wi[slot],
            .emil = 0,   /* already folded: never fold twice */
        };
        if (folded.ival == wv[slot]) continue;   /* nothing moved */
        apply_decl(o, wi, ws, wo, NULL, NULL, &folded,
                   ws[slot], -1, wo[slot], urltab, contenttab, -1, el, sheet);
    }
}

css_style css_resolve_el(const css_sheet *sheet, const css_element *el,
                         const char *inline_style, size_t inline_len) {
    return css_resolve_el_ex(sheet, el, inline_style, inline_len, NULL);
}

static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                              const char *inline_style, size_t inline_len,
                              cvr_table *own_out, int want_pseudo);

css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,
                            const char *inline_style, size_t inline_len,
                            cvr_table *own_out) {
    return resolve_core(sheet, el, inline_style, inline_len, own_out, 0);
}

/* The selector engine's pseudo-element kind for a css_resolve_pseudo `which`. */
static int pseudo_of(int which) {
    switch (which) {
        case CSS_PSEUDO_BEFORE:      return PSEUDO_BEFORE;
        case CSS_PSEUDO_AFTER:       return PSEUDO_AFTER;
        case CSS_PSEUDO_PLACEHOLDER: return PSEUDO_PLACEHOLDER;
        default:                     return -1;
    }
}

css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which) {
    if (which != CSS_PSEUDO_BEFORE && which != CSS_PSEUDO_AFTER &&
        which != CSS_PSEUDO_PLACEHOLDER) {
        return resolve_core(NULL, NULL, NULL, 0, NULL, 0);   /* all-unset style */
    }
    return resolve_core(sheet, el, NULL, 0, NULL, which);
}

/* The cascade. want_pseudo 0 resolves the ELEMENT (a ::before/::after rule only
 * hands it `content`); CSS_PSEUDO_BEFORE/AFTER resolves that generated box: only
 * the rules whose subject carries it, applying all their declarations. */
static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                              const char *inline_style, size_t inline_len,
                              cvr_table *own_out, int want_pseudo) {
    /* Designated initializers: robust against field insertion/reordering (every
     * "unset" sentinel is named, so a new field cannot silently default to 0). */
    css_style out = {
        .color = -1, .svg_fill = -1, .svg_stroke = -1, .svg_stroke_w = -1, .text_balance = -1, .background = -1, .bg_alpha = CSS_LEN_UNSET, .text_align = CSS_ALIGN_UNSET,
        .font_scale = 0, .font_abs = 0, .line_scale = 0, .text_decoration = -1, .text_decoration_color = -1,
        .text_decoration_style = CSS_TDS_UNSET,
        .bold = -1, .italic = -1, .display = CSS_DISP_UNSET,
        .gap = -1, .justify = CSS_JUSTIFY_UNSET, .grid_cols = 0,
        .grid_col_w = { 0 },
        .grid_col_min = { 0 },
        .grid_areas = { 0 }, .grid_area_name = 0u,
        .margin_top = CSS_LEN_UNSET, .margin_right = CSS_LEN_UNSET,
        .margin_bottom = CSS_LEN_UNSET, .margin_left = CSS_LEN_UNSET,
        .pad_top = CSS_LEN_UNSET, .pad_right = CSS_LEN_UNSET,
        .pad_bottom = CSS_LEN_UNSET, .pad_left = CSS_LEN_UNSET,
        .width = CSS_LEN_UNSET, .max_width = CSS_LEN_UNSET,
        .min_width = CSS_LEN_UNSET, .height = CSS_LEN_UNSET,
        .min_height = CSS_LEN_UNSET, .max_height = CSS_LEN_UNSET,
        .font_family = CSS_FF_UNSET, .fontface = 0u, .font_list = "", .text_transform = CSS_TT_UNSET,
        .letter_spacing = CSS_LEN_UNSET, .word_spacing = CSS_LEN_UNSET,
        .shadow_dx = 0, .shadow_dy = 0, .shadow_color = -1,
        .opacity = -1, .valign = CSS_VA_UNSET, .valign_shift = CSS_LEN_UNSET,
        .text_indent = CSS_LEN_UNSET, .white_space = CSS_WS_UNSET,
        .tab_size = 0,
        .list_style = CSS_LS_UNSET,
        .direction = CSS_DIR_UNSET,
        .position = CSS_POS_UNSET,
        .inset_top = CSS_LEN_UNSET, .inset_right = CSS_LEN_UNSET,
        .inset_bottom = CSS_LEN_UNSET, .inset_left = CSS_LEN_UNSET,
        .z_index = CSS_LEN_UNSET, .box_sizing = CSS_BOXS_UNSET,
        .border_top_width = CSS_LEN_UNSET, .border_right_width = CSS_LEN_UNSET,
        .border_bottom_width = CSS_LEN_UNSET, .border_left_width = CSS_LEN_UNSET,
        .border_top_style = CSS_BST_UNSET, .border_right_style = CSS_BST_UNSET,
        .border_bottom_style = CSS_BST_UNSET, .border_left_style = CSS_BST_UNSET,
        .border_top_color = -1, .border_right_color = -1,
        .border_bottom_color = -1, .border_left_color = -1,
        .border_radius = CSS_LEN_UNSET, .border_radius_tr = CSS_LEN_UNSET,
        .border_radius_br = CSS_LEN_UNSET, .border_radius_bl = CSS_LEN_UNSET,
        .shadow2_dx = 0, .shadow2_dy = 0, .shadow2_blur = 0, .shadow2_spread = 0,
        .box_shadow_color = -1, .box_shadow_inset = -1,
        .outline_width = CSS_LEN_UNSET, .outline_style = CSS_BST_UNSET,
        .outline_color = -1, .outline_offset = CSS_LEN_UNSET,
        .flex_grow = -1, .flex_shrink = -1, .flex_basis = CSS_LEN_UNSET,
        .order = CSS_LEN_UNSET,
        .align_items = CSS_AK_UNSET, .align_self = CSS_AK_UNSET,
        .align_content = CSS_AK_UNSET, .justify_items = CSS_AK_UNSET,
        .justify_self = CSS_AK_UNSET,
        .flex_direction = CSS_FD_UNSET, .flex_wrap = CSS_FW_UNSET,
        .grid_rows = 0, .row_gap = -1, .grid_auto_flow = CSS_GF_UNSET,
        .grid_col_start = 0, .grid_col_end = 0, .grid_row_start = 0, .grid_row_end = 0,
        .float_side = CSS_FLOAT_UNSET, .clear = CSS_CLEAR_UNSET,
        .visibility = CSS_VIS_UNSET,
        .overflow_x = CSS_OF_UNSET, .overflow_y = CSS_OF_UNSET,
        .cursor = CSS_CUR_UNSET,
        .text_overflow = CSS_TO_UNSET, .word_break = CSS_WB_UNSET,
        .border_collapse = CSS_BCOL_UNSET, .border_spacing = CSS_LEN_UNSET,
        .empty_cells = CSS_EC_UNSET, .caption_side = CSS_CS_UNSET,
        .table_layout = CSS_TL_UNSET,
        .font_variant = CSS_FV_UNSET,
        .hyphens = CSS_HY_UNSET, .user_select = CSS_US_UNSET,
        .caret_color = -1,
        .appearance = CSS_AP_UNSET, .pointer_events = CSS_PE_UNSET,
        .bg_repeat = CSS_BGR_UNSET, .bg_size = CSS_BGS_UNSET,
        .bg_size_w = CSS_LEN_UNSET, .bg_size_h = CSS_LEN_UNSET,
        .bg_clip = CSS_BGC_UNSET, .bg_origin = CSS_BGO_UNSET,
        .bg_attachment = CSS_BGA_UNSET,
        .isolation = CSS_ISO_UNSET, .contain = 0,
        .content_visibility = CSS_CV_UNSET,
        .image_rendering = CSS_IR_UNSET,
        .color_scheme = CSS_CSH_UNSET, .accent_color = -1,
        .print_color_adjust = CSS_PCA_UNSET,
        .forced_color_adjust = CSS_FCA_UNSET,
        .mix_blend_mode = CSS_MB_UNSET, .object_fit = CSS_OFI_UNSET,
        .list_style_pos = CSS_LP_UNSET,
        .font_kerning = CSS_FK_UNSET, .text_rendering = CSS_TR_UNSET,
        .font_stretch = CSS_FS_UNSET,
        .resize = CSS_RS_UNSET, .scroll_behavior = CSS_SB_UNSET,
        .touch_action = CSS_TA_UNSET, .overscroll_behavior = CSS_OS_UNSET,
        .backface_visibility = CSS_BF_UNSET,
        .text_decoration_thickness = -1, .text_underline_offset = CSS_LEN_UNSET,
        .scroll_margin_top = CSS_LEN_UNSET, .scroll_margin_bottom = CSS_LEN_UNSET,
        .scroll_pad_top = CSS_LEN_UNSET, .scroll_pad_bottom = CSS_LEN_UNSET,
        .aspect_num = 0, .aspect_den = 0,
        .bg_grad_n = 0, .bg_grad_angle = 180, .bg_grad_radial = 0,
        .bg_rad_size = 0, .bg_rad_cx = 500, .bg_rad_cy = 500,
        .bg_rad_rx = CG_LEN_UNSET, .bg_rad_ry = CG_LEN_UNSET,
        .bg_grad_c = { -1, -1, -1, -1 },
        .bg_grad_pos = { -1, -1, -1, -1 },
        .transform_tx = CSS_LEN_UNSET, .transform_ty = CSS_LEN_UNSET,
        .transform_sx = CSS_LEN_UNSET, .transform_sy = CSS_LEN_UNSET,
        .transform_rotate = CSS_LEN_UNSET,
        .transform_skx = CSS_LEN_UNSET, .transform_sky = CSS_LEN_UNSET,
        .transform_ox = CSS_LEN_UNSET, .transform_oy = CSS_LEN_UNSET,
        .anim_duration_ms = 0,
        .anim_nkf = 0,
        .anim_kf_pct = { 0 },
        .anim_kf_val = { 0 },
        .anim_kf_bg = { 0 },
        .anim_kf_fg = { 0 },
        .filter_blur = 0, .filter_grayscale = 0, .backdrop_blur = 0,
        .filter_drop_dx = 0, .filter_drop_dy = 0, .filter_drop_blur = 0,
        .filter_drop_color = -1,
        .text_fill_color = -1,
        .bg_pos_x = CSS_LEN_UNSET, .bg_pos_y = CSS_LEN_UNSET,
        .clip_top = CSS_LEN_UNSET, .clip_right = CSS_LEN_UNSET,
        .clip_bottom = CSS_LEN_UNSET, .clip_left = CSS_LEN_UNSET,
        /* Multi-column: 0 is `auto` for both count and width, which is the CSS
         * initial value and means "not a multi-column container". */
        .line_clamp = 0,
        .column_count = 0, .column_width = 0,
        .column_fill = CSS_CF_UNSET, .column_span = CSS_CSP_UNSET,
        .column_rule_width = CSS_LEN_UNSET, .column_rule_style = CSS_BST_UNSET,
        .column_rule_color = -1,
        .pct = { 0 },
        .mask_geo = { CSS_BGR_UNSET, CSS_BGS_UNSET, CSS_LEN_UNSET, CSS_LEN_UNSET, 0, 0,
                      CSS_LEN_UNSET, CSS_LEN_UNSET, 0, 0 },
    };
    int wi[P_NSLOTS], ws[P_NSLOTS], wo[P_NSLOTS], wem[P_NSLOTS], wv[P_NSLOTS];
    for (int k = 0; k < P_NSLOTS; ++k) {
        wi[k] = -1; ws[k] = -1; wo[k] = -1; wem[k] = 0; wv[k] = 0;
    }

    /* Pass 1: match once, remembering the rules. OOM degrades to the page-global
     * meaning of var() (never a partial cascade). */
    css_match *mt = NULL;
    size_t nm = 0, mcap = 0;
    int m_oom = 0;
    if (sheet != NULL && el != NULL) {
        /* Only the selectors the rule index says CAN match, in document order; a
         * missing, stale or OOM index scans them all (same answer, slower). */
        uint32_t *cand = NULL;
        size_t ccap = 0, ncand = (size_t)-1;
        if (sheet->idx.valid && sheet->idx.nsels == sheet->nsels)
            ncand = cix_candidates(&sheet->idx, el, &cand, &ccap);
        const int scan_all = (ncand == (size_t)-1);
        const size_t nloop = scan_all ? sheet->nsels : ncand;
        for (size_t ci = 0; ci < nloop; ++ci) {
            const size_t si = scan_all ? ci : (size_t)cand[ci];
            if (si >= sheet->nsels) continue;
            const css_sel *sel = sheet->sels[si];
            int pseudo_kind = -1;
            if (csel_anc_reject(sel, el)) continue;   /* an ancestor it needs is absent */
            if (!csel_matches(sel, el, NULL, 1, &pseudo_kind)) continue;
            if (sel->cq != 0 && !cq_holds(sheet, sel->cq, el->containers)) continue;
            if (want_pseudo != 0) {
                if (pseudo_kind != pseudo_of(want_pseudo)) continue;
                pseudo_kind = -1;   /* the generated box takes every declaration */
            } else if (pseudo_kind == PSEUDO_PLACEHOLDER) {
                continue;   /* styles the placeholder text, never the control */
            }
            if (nm == mcap) {
                size_t nc = mcap ? mcap * 2 : 32;
                css_match *g = (css_match *)realloc(mt, nc * sizeof *g);
                if (g == NULL) { m_oom = 1; break; }
                mt = g;
                mcap = nc;
            }
            mt[nm].sel = sel;
            mt[nm].pseudo = pseudo_kind;
            ++nm;
        }
        free(cand);
    }

    /* Pass 2: the element's own custom properties (spec/css_vars.md, "Alcance por
     * elemento"), inline ones last so they win. */
    cvr_table local = { 0 };
    cvr_table *own = (own_out != NULL) ? own_out : &local;
    const cvr_scope inh_scope = { NULL, sheet != NULL ? &sheet->vars : NULL,
                                  (el != NULL) ? el->vars : NULL,
                                  sheet != NULL ? &sheet->initial : NULL };
    if (!m_oom) element_custom_props(sheet, mt, nm, &inh_scope, own);
    if (want_pseudo != 0) inline_style = NULL;   /* an attribute styles the element */
    if (inline_style != NULL) {
        if (inline_len == 0) inline_len = strlen(inline_style);
        cvr_collect_decls(own, inline_style, 0, inline_len);
    }
    const cvr_chain *inherited = (el != NULL) ? el->vars : NULL;
    int per_element = !m_oom && (cvr_count(own) > 0 || inherited != NULL);
    const cvr_scope es = { own, sheet != NULL ? &sheet->vars : NULL, inherited,
                           sheet != NULL ? &sheet->initial : NULL };

    /* Pass 3: the declarations. A var() source marker is re-resolved against the
     * element's scope when it has one, replacing the page-global declarations it
     * spans; otherwise the marker is skipped and they apply as always.
     *
     * Run at most twice. A CSS-wide keyword that won a slot after a loser had
     * already written it (wv == CSS_WIDE_RESET) re-runs the pass from the initial
     * style with exactly those slots pre-claimed at the keyword's precedence: the
     * loser then cannot write, and the keyword (equal precedence, `ord >=`) wins
     * again without writing. Every other slot replays identically. */
    /* The inline declarations get the unit rewrite their sheet got. Done ONCE,
     * before the (possibly repeated) pass below, which reads it on every run. */
    char *inl_rw = NULL;
    if (inline_style != NULL && sheet != NULL &&
        (sheet->rw_rem_px > 0.0 || sheet->rw_vw_px > 0.0)) {
        const len_rebase_ctx ic = { sheet->rw_rem_px, sheet->rw_vw_px,
                                    sheet->rw_vh_px, 1 };
        size_t il = (inline_len != 0) ? inline_len : strlen(inline_style), ol = 0;
        inl_rw = len_rebase(inline_style, il, &ic, &ol);
        if (inl_rw != NULL) { inline_style = inl_rw; inline_len = ol; }
    }
    const css_style initial = out;
    for (int cpass = 0; cpass < 2; ++cpass) {
    if (cpass == 1) {
        int need = 0;
        for (int k = 0; k < P_NSLOTS; ++k) if (wv[k] == CSS_WIDE_RESET) { need = 1; break; }
        if (!need) break;
        out = initial;
        for (int k = 0; k < P_NSLOTS; ++k) {
            if (wv[k] != CSS_WIDE_RESET) { wi[k] = -1; ws[k] = -1; wo[k] = -1; }
            wem[k] = 0;
            wv[k] = 0;
        }
    }
    if (m_oom && sheet != NULL && el != NULL) {
        for (size_t si = 0; si < sheet->nsels; ++si) {
            const css_sel *sel = sheet->sels[si];
            int pseudo_kind = -1;
            if (csel_anc_reject(sel, el)) continue;   /* an ancestor it needs is absent */
            if (!csel_matches(sel, el, NULL, 1, &pseudo_kind)) continue;
            if (want_pseudo != 0) {
                if (pseudo_kind != pseudo_of(want_pseudo)) continue;
                pseudo_kind = -1;
            } else if (pseudo_kind == PSEUDO_PLACEHOLDER) {
                continue;
            }
            apply_rule(&out, wi, ws, wo, wem, wv, sheet, sel, pseudo_kind, NULL, el);
        }
    }
    for (size_t k = 0; k < nm && !m_oom; ++k)
        apply_rule(&out, wi, ws, wo, wem, wv, sheet, mt[k].sel, mt[k].pseudo,
                   per_element ? &es : NULL, el);

    if (inline_style != NULL) {
        css_decl tmp[CSS_INLINE_DECLS] = { { 0 } };  /* V-002, as above */
        char inline_bg_urls[CSS_INLINE_BG_URLS][CSS_URL_MAX];
        size_t n_inline_bg_urls = 0;
        char inline_content_urls[CSS_INLINE_BG_URLS][CSS_URL_MAX];
        size_t n_inline_content_urls = 0;
        size_t dn = interpret_decls(inline_style, inline_len, tmp, CSS_INLINE_DECLS, &es, NULL,
                                    inline_bg_urls, &n_inline_bg_urls, CSS_INLINE_BG_URLS,
                                    inline_content_urls, &n_inline_content_urls, CSS_INLINE_BG_URLS,
                                    NULL);
        for (size_t d = 0; d < dn; ++d)
            apply_decl(&out, wi, ws, wo, wem, wv, &tmp[d], CAR_INLINE_SPEC, -1, INT_MAX,
                       inline_bg_urls, inline_content_urls, -1, el, sheet);
    }
    }
    free(inl_rw);
    free(mt);
    cvr_free(&local);

    fold_font_relative(&out, wi, ws, wo, wem, wv, el,
                       sheet != NULL ? sheet->bg_urls : NULL,
                       sheet != NULL ? sheet->content_urls : NULL,
                       sheet);

    css_resolve_anim_keyframes(&out, sheet);
    return out;
}

css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,
                      const char *const *classes, size_t nclasses,
                      const char *inline_style, size_t inline_len) {
    /* No ancestor context: a parentless element. A complex (multi-compound) selector
     * therefore cannot match through its combinator (complex_matches needs parents).
     * No attributes are supplied, so [attr] selectors do not match via this entry
     * point (callers that need them build a css_element with attrs). */
    /* Designated and zero-based: a field added to css_element must not silently
     * shift the meaning of the ones after it (V-002 applied to view structs).
     * child_count -1 = unknown, so :empty keeps failing closed; font_size 0 =
     * unknown, so font-relative lengths keep the CSS initial context. */
    css_element el = {
        .tag = tag, .id = id, .classes = classes, .nclasses = nclasses,
        .attrs = NULL, .nattrs = 0, .parent = NULL,
        .nth = 0, .nsib = 0, .prev = NULL,
        .nth_of_type = 0, .nsib_of_type = 0,
        .child_count = -1, .dom_node = NULL, .state = 0, .font_size = 0.0,
    };
    return css_resolve_el(sheet, &el, inline_style, inline_len);
}

/* Resolve @keyframes for an animated element: scans sheet->keyframes[] for a
 * name matching anim_name[0] (first char + length from the cascade encoding).
 * If a unique match is found, copies stops into anim_kf_* fields.
 * Sheet can be NULL (inline style, no @keyframes). */
void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet) {
    if (s == NULL || sheet == NULL || s->anim_name[0] == '\0') return;
    char fc = s->anim_name[0];
    int match = -1;
    for (size_t i = 0; i < sheet->nkeyframes; ++i) {
        if (sheet->keyframes[i].name[0] == fc) {
            match = (int)i;
            break;
        }
    }
    if (match < 0) return;
    /* Copy full name and stops */
    size_t nlen = strlen(sheet->keyframes[match].name);
    if (nlen >= sizeof s->anim_name) nlen = sizeof s->anim_name - 1;
    memcpy(s->anim_name, sheet->keyframes[match].name, nlen);
    s->anim_name[nlen] = '\0';
    s->anim_nkf = sheet->keyframes[match].nstops;
    for (int k = 0; k < s->anim_nkf && k < CSS_MAX_KF_STOPS; ++k) {
        const struct css_keyframe_stop *st = &sheet->keyframes[match].stops[k];
        s->anim_kf_pct[k] = (int)(st->pct * 100.0 + 0.5);
        s->anim_kf_val[k] = st->opacity;
        s->anim_kf_bg[k]  = st->bg_color;
        s->anim_kf_fg[k]  = st->fg_color;
        s->anim_kf_tx[k]  = st->transform_tx;
        s->anim_kf_ty[k]  = st->transform_ty;
        s->anim_kf_sx[k]  = st->transform_sx;
        s->anim_kf_sy[k]  = st->transform_sy;
        s->anim_kf_rot[k] = st->transform_rotate;
    }
}

size_t css_font_face_count(const css_sheet *sheet) {
    return (sheet != NULL) ? sheet->nfont_faces : 0;
}

int css_font_face_at(const css_sheet *sheet, size_t i,
                     char *family, size_t fam_cap,
                     char *src_url, size_t url_cap) {
    if (sheet == NULL || i >= sheet->nfont_faces
        || family == NULL || src_url == NULL) return -1;
    snprintf(family, fam_cap, "%s", sheet->font_faces[i].family);
    snprintf(src_url, url_cap, "%s", sheet->font_faces[i].src_url);
    return 0;
}

css_style css_parse_inline(const char *style, size_t len) {
    return css_resolve(NULL, NULL, NULL, NULL, 0, style, len);
}

int css_sheet_uses_containers(const css_sheet *sheet) {
    return sheet != NULL && sheet->ncq > 0;
}

int css_sheet_uses_counters(const css_sheet *sheet) {
    if (sheet == NULL) return 0;
    for (size_t i = 0; i < sheet->ndecls; ++i)
        if (sheet->decls[i].prop == P_CNT_RESET || sheet->decls[i].prop == P_CNT_INC ||
            sheet->decls[i].prop == P_CNT_SET) return 1;
    return 0;
}
