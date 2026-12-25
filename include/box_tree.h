#ifndef FREEDOM_BOX_TREE_H
#define FREEDOM_BOX_TREE_H

#include <stddef.h>

#include "box_style.h"
#include "flex_layout.h"
#include "page_view.h"   /* pv_box_def (box tree) */

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * box_tree — pure recursive block/flex/grid layout over a tree of boxes, plus
 * the Stage 2 positioning pass (position + z-index stacking).
 *
 * No I/O, no global state, no dynamic allocation (bounded fixed-size stack
 * scratch): given a nested tree of boxes (each carrying its display, margins and
 * padding in px, flex factors, and, for leaves, its content height) and an
 * available width, it computes every node's position and size. It measures no
 * text, paints nothing, touches no DOM.
 *
 * It closes the path box_style (what each box is) + flex_layout (how one container
 * distributes space) open: here the tree is nested and resolved as a whole. The
 * caller (the GUI orchestrator) builds the tree from the DOM, measuring text with
 * Cairo and converting box_style's em to px; bt_layout only resolves geometry.
 *
 * See spec/box_tree.md (layout) and spec/box_engine.md (box decoration + Stage 2
 * position/z-index) for the full contract.
 */

/* Anti-DoS caps: recursion depth and children per container. Exceeding either
 * fails closed (BT_ERR_RANGE) instead of overflowing the stack. */
#define BT_MAX_DEPTH      64u
#define BT_MAX_CHILDREN   128u
/* Stage 2: the out-of-flow solver's arrays are indexed BY BOX ID, so this bounds
 * the box count of a whole page, not the number of positioned elements on it. It
 * must therefore stay >= page_view's PV_MAX_BOXES, or a page with more boxes than
 * this makes position_doc bail wholesale and NOTHING out of flow is placed. At 256
 * that cliff was reached by ordinary news front pages. */
#define BT_MAX_POSITIONED 4096u

/* Stage 2: position values for bt_node.position and pv_box_def.position. 0 covers
 * both unset and CSS_POS_STATIC (in-flow); the 1 gap is intentional, mirroring
 * css_position. */
#define BT_POS_STATIC    0
#define BT_POS_RELATIVE  2
#define BT_POS_ABSOLUTE  3
#define BT_POS_FIXED     4
#define BT_POS_STICKY    5

/* Cross-axis alignment of a node as a flex item of its FLEX parent (bt_node.align).
 * 0 (the zero-init default) is START, matching the layout's behaviour before this
 * field existed: every existing caller that never sets it keeps its exact geometry.
 * STRETCH is v1-approximated as START (the engine has no mechanism to force a leaf's
 * content to grow to fill the line -- see spec/box_engine.md). */
#define BT_ALIGN_START   0
#define BT_ALIGN_CENTER  1
#define BT_ALIGN_END     2
#define BT_ALIGN_STRETCH 3

/* bt_node.mauto bits (same values as page_view's PV_MAUTO_*). */
#define BT_MAUTO_LEFT  1
#define BT_MAUTO_RIGHT 2
#define BT_MAUTO_TOP    4      /* the cross axis of a row */
#define BT_MAUTO_BOTTOM 8

/* A declared outer size of a grid item: px plus per mille of its grid area. */
typedef struct bt_size {
    int    set;
    double px;
    int    pm;
} bt_size;

typedef struct bt_node {
    bx_display      display;     /* BLOCK / FLEX / GRID / NONE; others => block leaf */
    bx_edges        margin;      /* px; used by the parent when placing this node */
    bx_edges        padding;     /* px; inside this node */

    /* container parameters (FLEX / GRID): */
    double          gap;         /* px between children (FLEX: main axis; GRID: columns) */
    fx_justify      justify;     /* FLEX main-axis distribution */
    size_t          grid_cols;   /* GRID: number of columns (>= 1) */
    size_t          grid_rows;   /* GRID: explicit row count from grid-template-rows, 0 = auto */
    const int      *grid_track;  /* GRID: per-track sizes (0 auto / >0 px / <0 fr x100);
                                  * NULL (zero-init default) = equal columns, unchanged */
    size_t          grid_ntrack; /* valid entries in grid_track (tracks past it are auto) */
    const int      *grid_track_min; /* GRID: minmax() minimums per track (0 none, N>0 =
                                     * N-1 px); NULL (default) = no minmax anywhere */
    const double   *grid_col_x;  /* GRID: the columns already solved (left edge and width of */
    const double   *grid_col_w;  /* grid_cols of them); NULL (default) = solve grid_track */
    const int      *grid_row_track;  /* GRID: per-ROW sizes, same encoding as grid_track;
                                      * NULL (default) = every row content-sized */
    size_t          grid_nrow_track; /* valid entries in grid_row_track */
    double          inner_h;     /* definite content height of the container, <= 0
                                  * (default) = indefinite. GRID: the rows fill it
                                  * (fr rows share the rest, CSS Grid 1 11.7).
                                  * single-line FLEX: the line's cross size
                                  * (Flexbox 9.4 step 15), so align-items centers/
                                  * ends/stretches against it. */
    double          fit_w;           /* GRID item: > 0 = it does not stretch across its
                                      * column (justify-self start/center/end, CSS Box
                                      * Alignment 6.1): it is this wide (clamped to the
                                      * column) and placed by `justify_self`. 0 (default) =
                                      * the column's width, unchanged. */
    int             justify_self;    /* GRID item: BT_ALIGN_*, for an item narrower than its area */
    bt_size         size;            /* GRID item: its declared width; it wins over fit_w and may overflow */
    bt_size         size_min, size_max; /* GRID item: min-width / max-width */
    int             grid_table;      /* GRID: a table's rows, whose rowspans keep their own rule */
    int             grid_align;      /* GRID: 1 = place each item in its grid area by
                                      * its `align` (Box Alignment 6.1; stretch fills
                                      * the area). 0 (default) = top, content height. */
    int             wrap;        /* FLEX: nonzero packs items onto multiple lines instead
                                  * of forcing them all onto one (flex-wrap); 0 (default)
                                  * is the original single-line behaviour, unchanged. */
    int             row_reverse; /* FLEX: the main axis runs right to left (flex-direction:
                                  * row-reverse): lines fill, pack and wrap from the right. */
    int             wrap_reverse;/* FLEX: when wrap is active, 1 reverses the cross-axis
                                  * order (lines stack from bottom to top instead of
                                  * top to bottom). 0 (default) is normal wrap. */
    int             align_content; /* FLEX with wrap and a definite inner_h: css_align_kw, how the
                                  * lines share it (Box Alignment 5.1.1). 0 (default) stretches. */
    double          row_gap;     /* cross-axis gap: between GRID rows, or between wrapped
                                  * FLEX lines. Only consulted when has_row_gap is set. */
    int             has_row_gap; /* 0 (zero-init default): `gap` serves both axes, exactly
                                  * as before this field existed. 1: use row_gap instead of
                                  * `gap` for the row/cross axis (author `row-gap`). */

    /* this node as a flex item of its FLEX parent: */
    double          grow, shrink, basis, min_main;
    double          max_main;    /* main-axis maximum; <= 0 (zero-init) = none */
    int             mauto;       /* BT_MAUTO_* bits: which margins are `auto` (Flexbox 8.1); on
                                  * the cross axis they outrank `align`. 0 (zero-init) = none. */
    int             align;       /* BT_ALIGN_*: this item's cross-axis alignment within
                                  * its line (already resolved from align-self / the
                                  * container's align-items by the caller). */
    /* this node as a grid item of its GRID parent (2026-07-11): columns it spans
     * (grid-column: span N); <= 0 (zero-init default) = 1 column. Clamped to the
     * columns remaining on its row (CSS auto-placement). */
    int             grid_span;
    /* grid-row: span N; 0 (default) = 1 row. */
    int             grid_row_span;
    /* EXPLICIT cell of this grid item (2026-08-14): what `grid-area: <name>`
     * resolved to against the parent's `grid-template-areas`. ONE-BASED, and 0
     * means auto-placement -- the same convention CSS itself uses for grid lines,
     * chosen so that ZERO-INIT means "auto". A -1 sentinel would have made every
     * caller that predates named placement pin its items to cell (0,0), which is
     * exactly the class of bug V-002 exists to prevent. See spec/grid_areas.md. */
    int             grid_row_start, grid_col_start;
    int             gives;       /* its automatic minimum height is 0 (a scroll container, or
                                  * `min-height:0`): it may end up shorter than its content in a
                                  * grid of definite height (CSS Grid 1 6.6) */

    /* leaf content height in px (ignored for containers; computed): */
    double          content_h;

    struct bt_node *children;    /* array of children (caller-owned), or NULL */
    size_t          child_count;

    /* output: border-box rectangle relative to the PARENT's content-box origin (px).
     * w/h include padding, not margin; x/y are parent-relative. */
    double          x, y, w, h;
} bt_node;

/* Stage 2: one positioned box in the final paint order. The GUI paints the
 * in-flow rc_layout.rows first, then the bt_positioned list in this order (on
 * top of in-flow content). Negative z_index entries are skipped by the GUI in
 * v1 (a two-pass painter would be needed to paint them behind in-flow). */
typedef struct bt_positioned {
    size_t  box_index;   /* index into the pv_box_def array (== block_id) */
    int     z_index;     /* signed, or 0 if CSS_LEN_UNSET */
    size_t  doc_order;   /* depth-first pre-order index, for stable tiebreak */
    double  x, y, w, h;  /* final content-box rect, viewport-relative (px) */
} bt_positioned;

typedef enum bt_status {
    BT_OK = 0,
    BT_ERR_NULL_ARG,  /* root was NULL, or required out pointer was NULL */
    BT_ERR_RANGE      /* depth/children/columns over the cap, or negative flex/grid gap,
                         or nbox > BT_MAX_POSITIONED */
} bt_status;

/* Resolves the whole tree for an available width. root == NULL => BT_ERR_NULL_ARG;
 * avail_w < 0 is treated as 0. Sets root->x = root->y = 0 and fills x/y/w/h on every
 * node (x/y parent-relative, w/h border-box). display:none nodes get a zero rect and
 * take no space. The caller composes absolute coordinates by accumulating parent
 * origins. */
bt_status bt_layout(bt_node *root, double avail_w);

/* Stage 2: resolves out-of-flow positioning for every box in pv_box_def. Walks
 * the box tree (parent_id chain) depth-first, assigns doc_order, then for each
 * box with position != BT_POS_STATIC computes its final content-box rect:
 *
 *   - BT_POS_RELATIVE / BT_POS_STICKY (sticky fail-closed to relative): keep
 *     the in-flow (box_x[i], box_y[i]) and offset by (inset_left, inset_top).
 *     Siblings are unaffected (the box's own content moves).
 *   - BT_POS_ABSOLUTE: walk parent_id to the nearest positioned ancestor; its
 *     (box_x[a], box_y[a], box_w[a], box_h[a]) is the containing block (or the
 *     viewport if none). Offset by (inset_left, inset_top).
 *   - BT_POS_FIXED: containing block is the viewport. Offset by (inset_left,
 *     inset_top).
 *
 * CSS_LEN_UNSET / CSS_LEN_AUTO on an inset → 0 offset on that axis (the box
 * anchors at the containing block's edge). Only top/left are honored in v1
 * (right/bottom are read but ignored; CSS_LEN_AUTO has no shrink-to-fit solver).
 *
 * The output is sorted by (z_index ASC, doc_order ASC). out_count is set to the
 * number of positioned boxes found (may exceed out_cap; truncation fills up to
 * out_cap entries). box_x/y/w/h may be NULL — boxes without an in-flow rect
 * then resolve to zero-size at the containing block's origin.
 *
 * Errors: BT_ERR_NULL_ARG if (boxes == NULL && nbox > 0) or out_count == NULL;
 * BT_ERR_RANGE if nbox > BT_MAX_POSITIONED (fails closed; the caller skips the
 * pass for that frame rather than painting garbage). */
bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,
                                 const double *box_x, const double *box_y,
                                 const double *box_w, const double *box_h,
                                 double viewport_w, double viewport_h,
                                 bt_positioned *out, size_t out_cap,
                                 size_t *out_count);

/* Offset of an absolutely positioned box between two declared insets when BOTH its margins on that
 * axis are auto (CSS 2.1 10.3.7, 10.6.4): half the room left. Along the inline axis (horizontal) an
 * overflowing box keeps its start edge; along the block axis it overflows both ways. */
double bt_abs_auto_shift(double avail, double size, int horizontal);
/* The same for the BT_MAUTO_* bits of one axis: the free room goes to the margins that are auto, all of it
 * to a single one. room is what the box and its other margin leave. */
double bt_abs_auto_offset(double room, int before, int after, int horizontal);

/* Border-box origin of the single positioned box i, by the rules of bt_resolve_positioning_ex and
 * without its paint order: what a caller placing one box at a time needs. Returns 0 (outputs
 * untouched) when the box is not positioned. */
int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,
                   const double *box_x, const double *box_y,
                   const double *box_w, const double *box_h,
                   const double *static_x, const double *static_y, const char *placed,
                   double viewport_w, double viewport_h, double *out_x, double *out_y);

/* Stage 2b: bt_resolve_positioning plus the STATIC position of each out-of-flow
 * box (static_x/static_y, indexed by box_index; either may be NULL). The static
 * position is where the box would have started in flow (CSS 2.2 §10.3.7/§10.6.4);
 * the GUI's layout pass records it when it skips the block. For an
 * ABSOLUTE/FIXED box:
 *   - left unset/auto  -> x = static_x[i] when provided (else the legacy
 *     containing-block edge). An explicit left wins; right with auto left still
 *     anchors right (R4).
 *   - top  unset/auto  -> y = static_y[i] same rule. An explicit top wins;
 *     bottom with auto top still anchors bottom (R8).
 * `placed` (may be NULL) marks which boxes have an in-flow rect in box_x/y/w/h:
 * an absolutely positioned box whose containing block was never placed (a card
 * whose only in-flow content is a blocked image, so nothing opened its box)
 * would otherwise resolve its offsets against a zero rect and land off-page.
 * The lookup then climbs to the nearest placed ancestor (whose rect is real);
 * with none placed it falls back to the viewport, and with placed == NULL every
 * box counts as placed (legacy behaviour).
 * bt_resolve_positioning delegates with NULL arrays (legacy behaviour). */
bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,
                                    const double *box_x, const double *box_y,
                                    const double *box_w, const double *box_h,
                                    const double *static_x, const double *static_y,
                                    const char *placed,
                                    double viewport_w, double viewport_h,
                                    bt_positioned *out, size_t out_cap,
                                    size_t *out_count);

/* Stage 2b visibility gate: 1 when the nearest box from `bid` up the parent_id chain
 * that declares a visibility declares HIDDEN/COLLAPSE. The property inherits (CSS 2.1
 * section 11.2): a box declaring `visible` shows inside a hidden one. The walk is bounded by nbox links and fails closed (returns 1,
 * hidden) on NULL boxes, an out-of-range bid, a dangling parent link or a
 * parent cycle -- a hostile box tree can never make it loop or read out of
 * bounds. Pure; no allocation. */
int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid);

/* 1 when box `bid` is `root` or a descendant of it on the parent_id chain, else 0
 * (ancestors, siblings, out-of-range ids, NULL, a parent cycle). The walk is bounded
 * by nbox links. An out-of-flow sub-layout owns its anchor's subtree only: any other
 * box a run's container membership dragged in is not the subtree's to paint. */
int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid);

/* Stage 2d out-of-flow subtree classification (spec/box_engine.md). Both walk
 * the parent_id chain from `bid` (self first) looking for a box whose position
 * is ABSOLUTE or FIXED:
 *   - bt_oof_anchor returns the NEAREST such box: the box a block's content
 *     belongs to for out-of-flow measurement and painting (a nested absolute
 *     box owns its own content).
 *   - bt_oof_root returns the OUTERMOST such box: the box whose static
 *     position the flow records when it skips the subtree.
 * Both return -1 (in flow) when the chain has none, and FAIL OPEN to -1 on
 * NULL boxes, out-of-range/negative bid, a dangling link or a parent cycle --
 * a misclassified hostile chain renders in flow (visible) rather than
 * vanishing. Pure; bounded by nbox links; no allocation. */
int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid);
int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid);

/* Viewport pinning (spec/box_engine.md "Fixed pinned to the viewport"): 1 when box
 * `bid` is position:fixed or lies inside a position:fixed box, AND no box strictly above
 * that fixed box has a transform or a filter (CSS Transforms 1 §2 / Filter Effects 1 §5:
 * such an ancestor becomes the fixed box's containing block, so it scrolls with it --
 * unless an outer fixed box above the capturing one pins the whole chain). A
 * pinned box keeps its place in the viewport while the page scrolls, and no overflow
 * clip of an ancestor above its fixed box applies to it. 0 for everything else, and FAILS
 * OPEN to 0 (scrolls with the page: the pre-pinning behaviour, never content that hides)
 * on NULL boxes, an out-of-range bid, a dangling link or a parent cycle. Pure; bounded
 * by nbox links; no allocation. */
int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid);

/* Stage 2f (spec/box_engine.md, CSS 2.1 10.3.7 / 10.6.4): the size available to
 * an out-of-flow box's MARGIN box on one axis of its containing block `cb`: cb
 * minus the two insets (px half + per-mille half of cb), an auto/unset inset
 * counting 0, never below 0. *both (may be NULL) is 1 iff both insets were
 * declared -- the box then stretches between them instead of shrink-wrapping. */
double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both);

/* The containing block of box i as the positioning solver resolves it: the
 * viewport for FIXED (and for ABSOLUTE with no positioned ancestor), else the
 * PADDING box of the nearest positioned ancestor (CSS 2.1 10.1) -- climbing to the nearest PLACED
 * ancestor when `placed` (may be NULL) says it never got a rect. Any non-absolute
 * box answers the viewport. Pure; out pointers must be non-NULL. */
void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,
                         const double *box_x, const double *box_y,
                         const double *box_w, const double *box_h,
                         const char *placed, double viewport_w, double viewport_h,
                         double *cb_x, double *cb_y, double *cb_w, double *cb_h);

/* CSS 2.1 Appendix E steps 8-9 (spec/box_engine.md, tanda 47): an in-flow
 * position:relative|sticky box S paints its whole subtree in the POSITIONED layer,
 * in tree order with the absolute/fixed boxes of z-index auto/0. When one of those
 * (an absolute backdrop, say) comes EARLIER in the tree than S, S must paint above
 * it -- but the painter draws all in-flow content first. This names the subtrees
 * the painter has to defer.
 *
 * `pos` is the positioned list (out-of-flow boxes), `in_flow[i]` nonzero when box i
 * was laid out in flow. S is deferred iff it is RELATIVE/STICKY, in flow, and some
 * non-negative-z out-of-flow P with no out-of-flow ancestor has box_index < S and
 * z(P) <= z(S) (an unset z counts 0), "earlier" meaning TREE order (a depth-first
 * walk of the parent links: a child box can hold a lower id than its parent).
 * order_of (nbox entries, may be NULL) receives that tree order so the painter can
 * merge roots with the positioned list. root_of[i] (nbox entries, always written) gets
 * the nearest deferred root that contains box i (self included) or -1: a root nested in another
 * one stays its own when an out-of-flow box INSIDE the outer root has to paint between them (it is
 * painted right after that root), and rides with the outer root otherwise. Returns
 * the number of distinct roots. A box that bt_fades with boxes inside is a root too: its
 * opacity groups the whole subtree (Color 4 section 3.2), and none of it leaves. Pure; bounded by nbox links per box; NULL or
 * malformed input fails OPEN: every entry -1, nothing deferred (normal paint). */
size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,
                      const bt_positioned *pos, size_t npos,
                      const char *in_flow, int *root_of, size_t *order_of);

/* The z-index at which deferred root `root` takes its turn: its own, or the one of the roots it is
 * nested in when higher (its own z is local to their context). root_of is bt_defer_roots' output. */
int bt_defer_z(const pv_box_def *boxes, size_t nbox, const int *root_of, size_t root);

/* The out-of-flow box of negative z-index that box i paints with: i itself, or the nearest ancestor
 * whose stacking context holds it. -1 = none. */
int bt_behind_root(const pv_box_def *boxes, size_t nbox, size_t i);

/* How many of the first boxes of a resolved positioned list paint behind the flow: the negative
 * contexts and, right after each, what they hold (whatever its own z-index). */
size_t bt_behind_count(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos);

/* 1 when box i holds other boxes and shows them through a declared opacity (0 < opacity < 1), which
 * places it like a positioned box of z-index 0. */
int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i);

#endif /* FREEDOM_BOX_TREE_H */
