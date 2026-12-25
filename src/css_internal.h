/*
 * css_internal — types and functions the css_* parser units share. Internal to src/:
 * the public contract is include/css.h.
 */

#ifndef FREEDOM_CSS_INTERNAL_H
#define FREEDOM_CSS_INTERNAL_H

#include "css.h"
#include "css_color.h"
#include "css_length.h"
#include "css_values.h"
#include "css_gradient.h"
#include "css_mask.h"
#include "css_box.h"
#include "css_text.h"
#include "webfont.h"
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
#define CSS_DECL_SLOTS_MIN         48u
#define CSS_INIT_RULES           256u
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
/* Like P_META_VARSRC, for a value holding container query units (cqw...): re-resolved for
 * EVERY element against its nearest query container (spec/css_length.md section 12), the
 * span after it being the viewport meaning. */
#define P_META_CQSRC (P_NSLOTS + 3)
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
    cmo_kf         *kf;                         /* @keyframes, in order (css_keyframes.c) */
    size_t          nkf, kfcap;
    /* @font-face declarations (v1: font-family name + src URL). No I/O, no
     * network — the caller resolves and downloads the URL against the page
     * origin, same as background-image. url() is the only source format that
     * is not discarded (other formats like local() are ignored). The family
     * registers even with an empty src_url (data: URLs overflow the capture
     * cap): element matching is by family hash, and only the trusted parent
     * ever resolves a src (spec/webfont.md b3b). */
#define CSS_MAX_FONT_FACES 32
    struct {
        char family[CSS_TOK_MAX];
        char src_url[CSS_URL_MAX];
        /* The first local(NAME) source, lowercased; "" when none. A face whose
         * ONLY sources are local() is an alias of NAME (spec/webfont.md 2c). */
        char local_name[CSS_TOK_MAX];
    } font_faces[CSS_MAX_FONT_FACES];
    size_t          nfont_faces;
};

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

/* An <animation-iteration-count> number as the slot stores it. A count past
 * CSS_ANIM_ITERS_FINITE_MAX outlasts any page session, so it IS `infinite` (-1):
 * converting it to int was undefined behaviour (fuzz-css, 3.3e36). */
#define CSS_ANIM_ITERS_FINITE_MAX 1000000.0

typedef int (*tok_interp)(const char *tok, int *out);

/* R8: escapes inside a quoted content value are decoded by csel_unescape
 * (css_select), the one CSS Syntax 4.3.7 decoder shared with selector idents. */

/* content: attr(name[, fallback]) marker. Stored as "\x01attr:" + lowercased name
 * + optional "\x1f" + fallback (unescaped). The 0x01 prefix can never start a real
 * quoted string value (a control char + literal), so the marker is unambiguous. */
#define CSS_ATTR_MARK "\x01" "attr:"
#define CSS_ATTR_SEP  '\x1f'

enum { TR_LIST_MAX = 8 };

enum {
    SPEC_TX = 1u, SPEC_TY = 2u, SPEC_SX = 4u, SPEC_SY = 8u,
    SPEC_ROT = 16u, SPEC_SKX = 32u, SPEC_SKY = 64u,
    SPEC_ALL7 = SPEC_TX | SPEC_TY | SPEC_SX | SPEC_SY | SPEC_ROT | SPEC_SKX | SPEC_SKY
};


/* Anti-DoS bounds of the @container condition table. */
#define CSS_MAX_CQ      4096u
#define CSS_CQ_TEXT_MAX 480u

/* Nesting bound for conditional group rules (@media, @supports, @layer) -- they
 * nest in real sheets (a @layer holding @media holding @supports). */
#define CSS_MEDIA_MAX_DEPTH 8

/* Unit scales for len_rebase; a scale <= 0 leaves that unit family untouched. */
typedef struct len_rebase_ctx {
    double rem_px;    /* 1rem in px (the author's root font-size) */
    double vw_px;     /* 1vw in px: the RENDER width / 100 (what @media sees) */
    double vh_px;     /* 1vh in px; the normalized 10.8 unless the page is trusted */
    int    in_block;  /* 1: s is a declaration list (inline style), not a sheet */
} len_rebase_ctx;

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

/* url()/content strings a re-resolved declaration may carry; they only need to
 * live until apply_decl has copied them. */
#define CSS_VAR_POOL 4u

/* --- functions and data one unit provides to another --- */

int parse_num(const char *s, double *out, const char **endp);
int interp_color(const char *v);
int color_ok(int c);
int css_wide_keyword(const char *v);
int bg_alpha_of(const char *v);
int interp_bg(const char *v);
int expand_bg_image(const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
int expand_background(const char *val, css_decl *dst, int cap,
                             char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
int emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_auto, int allow_neg);
int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,
                       css_decl *dst, int cap);
int expand_box2(const char *val, int slot_start, int slot_end,
                       int allow_auto, int allow_neg, css_decl *dst, int cap);
int interp_len(const char *v, int allow_auto, int *out);
int interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, int *out_pm);
int lp_can_be_nonneg(int px_val, int pct_pm);
int next_ws_token(const char **p, char *tok, size_t cap);
int interp_align(const char *v);
int interp_fontsize_ex(const char *v, int *abs_out);
int interp_lineheight(const char *v);
int interp_weight(const char *v);
int interp_style(const char *v);
int interp_textdeco(const char *v);
int interp_display(const char *v);
int interp_gap(const char *v);
int interp_justify(const char *v);
int expand_grid_template_cols(const char *val, css_decl *dst, int cap);
int interp_fontfamily(const char *v);
int interp_texttransform(const char *v);
int interp_opacity(const char *v);
int expand_valign(const char *val, css_decl *dst, int cap);
int interp_whitespace(const char *v);
int interp_tabsize(const char *v);
int interp_textdeco_style(const char *v);
int interp_textdeco_thickness(const char *v);
int interp_aspect_ratio(const char *v, int *num, int *den);
int interp_direction(const char *v);
int interp_liststyle(const char *v);
int emit_spacing(css_decl *dst, int cap, int slot, const char *val);
int expand_shadow(const char *val, css_decl *dst, int cap);
int interp_position(const char *v);
int interp_boxsizing(const char *v);
int interp_float(const char *v);
int interp_clear(const char *v);
int interp_visibility(const char *v);
int interp_overflow(const char *v);
int expand_overflow(const char *val, css_decl *dst, int cap);
int interp_cursor(const char *v);
int interp_text_overflow(const char *v);
int interp_word_break(const char *v);
int interp_overflow_wrap(const char *v);
int interp_border_collapse(const char *v);
int interp_border_spacing(const char *v);
int interp_empty_cells(const char *v);
int interp_caption_side(const char *v);
int interp_table_layout(const char *v);
int interp_font_variant(const char *v);
int interp_hyphens(const char *v);
int interp_user_select(const char *v);
int interp_caret_color(const char *v);
int interp_appearance(const char *v);
int interp_pointer_events(const char *v);
int interp_bg_repeat2(const char *v);
int expand_background_layer(const char *val, css_decl *dst, int cap);
int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap);
int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
int interp_bg_size(const char *v);
int interp_bg_clip(const char *v);
int interp_bg_origin(const char *v);
int interp_bg_attachment(const char *v);
int interp_isolation(const char *v);
int interp_contain(const char *v);
int interp_content_visibility(const char *v);
int interp_image_rendering(const char *v);
int interp_accent_color(const char *v);
int interp_print_color_adjust(const char *v);
int interp_forced_color_adjust(const char *v);
int interp_mix_blend_mode(const char *v);
int interp_object_pos(const char *v);
int interp_object_fit(const char *v);
int interp_list_style_pos(const char *v);
int interp_font_kerning(const char *v);
int interp_text_rendering(const char *v);
int interp_font_stretch(const char *v);
int interp_resize(const char *v);
int interp_scroll_behavior(const char *v);
int interp_touch_action(const char *v);
int interp_overscroll_behavior(const char *v);
int interp_backface_visibility(const char *v);
int interp_int(const char *v, int *out);
int interp_border_style(const char *v);
int interp_bwidth1(const char *v);
int expand_border_radius(const char *val, css_decl *dst, int cap);
int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val);
int interp_bw_tok(const char *t, int *o);
int interp_bs_tok(const char *t, int *o);
int interp_border_color(const char *v);
int interp_bc_tok(const char *t, int *o);
int expand_quad(const char *val, int slot_top, tok_interp f, css_decl *dst, int cap);
int expand_border_shorthand(const char *val, int mask, css_decl *dst, int cap);
int interp_outline_style(const char *v);
int expand_outline(const char *val, css_decl *dst, int cap);
int interp_column_count(const char *v);
int interp_column_width(const char *v);
int expand_columns(const char *val, css_decl *dst, int cap);
int expand_flex_flow(const char *val, css_decl *dst, int cap);
int expand_column_rule(const char *val, css_decl *dst, int cap);
void first_comma_item(const char *val, char *buf, size_t cap);
size_t comma_item_len(const char *val);

/* css_bg_layers.c (spec/css_bg_layers.md). A background longhand slot as the same component of the group
 * of CSS_MG_* slots at `base` (-1: it has none), and the same over n declarations (0: one had none). */
int css_layer_slot(int prop, int base);
int css_remap_layer(css_decl *dst, int n, int base);
/* background-repeat/-size/-position with the geometry of the second layer too. */
int cbl_geometry(const char *prop, const char *val, css_decl *dst, int cap);
/* background-image: the two painted layers. */
int cbl_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
/* The second painted layer of the `background` list val, after the n declarations of its first item. */
int cbl_second_of_shorthand(const char *val, css_decl *dst, int n, int cap,
                            char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
int expand_filter(const char *val, css_decl *dst, int cap);
int expand_backdrop_filter(const char *val, css_decl *dst, int cap);
int expand_bg_position(const char *val, css_decl *dst, int cap);
int expand_bg_size(const char *val, css_decl *dst, int cap);
int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,
                                char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                                size_t contentcap);
int expand_content(const char *decl, css_decl *dst, int cap,
                          char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap);
int expand_grid_areas(const char *val, css_decl *dst, int cap,
                             char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                             size_t contentcap);
int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end);
int expand_grid_area(const char *val, css_decl *dst, int cap);
int expand_grid_names(const char *val, css_decl *dst, int cap, int n, int slot,
                      char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap);
int expand_grid_template(const char *val, css_decl *dst, int cap,
                                char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                                size_t contentcap);
int expand_box_shadow(const char *val, css_decl *dst, int cap);
int interp_flex_factor(const char *v);
int interp_flex_basis(const char *v, int *out);
int expand_flex(const char *val, css_decl *dst, int cap);
int interp_align_kw(const char *v, int allow_auto, int allow_dist);
int interp_flex_direction(const char *v);
int interp_box_orient(const char *v);
int interp_flex_pack(const char *v);
int interp_flex_line_pack(const char *v);
int interp_flex_wrap(const char *v);
int interp_grid_flow(const char *v);
size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap);
int strip_important(char *val);
int has_double_dash(const char *p, size_t n);
int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,
                                 const char *root_scope);
int selector_is_root_scoped(const char *s, size_t a, size_t b,
                                   const char *root_scope);
/* css_transform.c: `transform` and the individual transform properties. */
int expand_transform(const char *val, css_decl *dst, int cap);
int expand_individual_transform(const char *prop, const char *val, css_decl *dst, int cap);
void fold_individual_transforms(css_style *o);
/* The slots the functions of a `transform` value name, and only those. */
int expand_transform_functions(const char *val, css_decl *dst, int cap);
void tr_mul(double out[6], const double l[6], const double r[6]);
int tr_decompose(const double m[6], int *tx, int *ty, int *rot, int *sx, int *sy, int *skx);
int expand_transform_origin(const char *val, css_decl *dst, int cap);
int expand_gap(const char *val, css_decl *dst, int cap);
int expand_place(const char *prop, const char *val, css_decl *dst, int cap);
int expand_clip(const char *val, css_decl *dst, int cap);
int expand_clip_path(const char *val, css_decl *dst, int cap,
                     char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap);
int expand_fontfamily(const char *val, css_decl *dst, int cap,
                             char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                             size_t contentcap);
int expand_font(const char *val, css_decl *dst, int cap,
                       char (*contenttab)[CSS_URL_MAX], size_t *ncontent,
                       size_t contentcap);
/* Rewrites each math function of plain numbers in val as its value. 1 when it changed something. */
int css_fold_numbers(const char *val, char *out, size_t cap);

int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,
                           char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap,
                           char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap,
                           int *known);
void drop_record(css_drop_log *log, const char *prop, const char *val, int cause);
int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl);
size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                               const cvr_scope *vs, css_sheet *rawsh,
                               char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap,
                               char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap,
                               css_drop_log *log);
size_t sel_list_comma(const char *s, size_t i, size_t end);
int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope);
void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                                        const css_media *m, const char *root_scope,
                                        cvr_table *tab, cvr_table *initial, int depth);
void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        const css_media *media, int depth, css_drop_log *log);
int css_media_height(const css_media *m);
/* Removes C-style block comments (never inside a string) and a leading BOM into a fresh
 * NUL-terminated buffer; each comment becomes one space. NULL on OOM. Caller frees. */
char *strip_comments(const char *text, size_t len, size_t *outlen);
char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen);
void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
                        const css_decl *d,
                        int spec, int layer, int ord, const char (*urltab)[CSS_URL_MAX],
                        const char (*contenttab)[CSS_URL_MAX], int pseudo_kind,
                        const css_element *el, const css_sheet *sheet);
double computed_font_size(const css_style *o, const css_element *el);
css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,
                      const char *const *classes, size_t nclasses,
                      const char *inline_style, size_t inline_len);

/* The viewport the sheet was parsed for, in px (the normalized one without a sheet). */
void sheet_viewport(const css_sheet *sheet, double *w, double *h);

/* src/css_keyframes.c (spec/motion.md) */
int  css_motion_list(int slot);      /* the CMO_* list of a P_ANIM_ or P_TRANSITION_ slot, -1 for another */
int  expand_motion(const char *prop, const char *val, css_decl *dst, int cap,
                   char (*tab)[CSS_URL_MAX], size_t *n, size_t tabcap);
/* @keyframes whose prelude starts at name and whose block is (open, end). */
void css_parse_keyframes(css_sheet *sh, const char *s, size_t name, size_t open, size_t end, css_drop_log *log);
css_style css_style_of_decls(const css_decl *d, int n, const char (*urls)[CSS_URL_MAX], const char (*txt)[CSS_URL_MAX]);

#endif /* FREEDOM_CSS_INTERNAL_H */
