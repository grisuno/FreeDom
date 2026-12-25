/*
 * bui_layout — types of the GUI content layout engine: fragments, rows, boxes and the
 * layout state (rc_*). Internal to gui/.
 */

#ifndef FREEDOM_BUI_LAYOUT_H
#define FREEDOM_BUI_LAYOUT_H

#include <stddef.h>
#include <string.h>
#include "bui_window.h"


/* ===================== structured content layout + paint ==================== */
/*
 * The content area paints an rd_doc (the same structured document the headless
 * mode prints): headings, paragraphs and inline links flow word-by-word into
 * lines, the image-tracking warning is a banner, and each image is a bordered
 * placeholder showing its render_policy decision. Layout runs once per frame into
 * transient arrays so vertical scrolling can be a smooth pixel offset over the
 * real total height. This is visual-only (no headless test) but compiles under
 * the same hardened flags.
 */

typedef struct rc_frag {
    int         bullet;       /* list marker drawn as a shape: 1 disc, 2 circle, 3 square; 0 text */
    double      x, width, font_size;
    int         bold, italic, underline, strike, overline;
    ui_rgb      color;
    const char *text;     /* slice into a rd_block text (not owned) */
    size_t      len;
    /* The bytes of the document it shows when text is a tab-expanded copy (NULL: text itself). */
    const char *src;
    size_t      src_len;
    const char *href;     /* link target (aliases the rd_block href, not owned); NULL if not a link */
    dom_node_id node_id;  /* element that produced this fragment (DOM_NODE_NONE if none) */
    int         block_id; /* owning box-def index (-1 if none), for hover-cursor lookup */
    /* Author background of the INLINE run this fragment came from (0xRRGGBB, or -1).
     * An inline element (<code>, <mark>, a highlighted <span>) paints its background
     * behind its own glyphs only -- it is not a full-width band. The row-level bg_rgb
     * covers the block-level band case; a line whose fragments disagree paints no row
     * band at all and leaves it to these per-fragment fills. */
    int         bg_rgb;
    /* Author text-presentation extensions (Hito 23b-6), applied by the painter and
     * consistently by the layout measure. Defaults (no author style): family 0
     * (sans), transform 0 (none), letter_spacing 0, valign_dy 0, shadow_color -1
     * (no shadow), opacity -1 (opaque). */
    int         family;       /* css_font_family */
    /* Author @font-face match (spec/webfont.md b3b): wf_name_hash, 0 = none.
     * rc_add_frag zeroes it; the flow_text copy below sets it from rc_ext. */
    unsigned    webfont;
    int         localfont;    /* tsh_local_handle of the author list, 0 = none */
    int         transform;    /* css_text_transform */
    double      letter_spacing;/* px between clusters */
    double      valign_dy;    /* baseline shift px (sub/super) */
    double      rel_dx, rel_dy; /* position:relative of its inline elements: paint offset */
    int         valign_edge;  /* hangs from the line box: 0 no, 1 its top, 2 its bottom */
    double      va_up, va_dn; /* its line-height box above/below its own baseline (edge only) */
    int         shadow_dx, shadow_dy, shadow_color;
    int         opacity;      /* 0..100, or -1 */
    /* Author text-decoration sub-properties (Hito 23b-...): color overrides the
     * current fg for the line stroke (-1 = use fragment color), style is the
     * css_text_decoration_style (0 unset -> solid), thickness is px (-1 unset -> 1.0).
     * Applied by the painter, no effect on the layout measure. */
    int         deco_color;   /* 0xRRGGBB, or -1 (use fragment color) */
    int         deco_style;   /* css_text_decoration_style */
    int         deco_thick;   /* px, or -1 (use default 1.0) */
    int         deco_ul_on;   /* an explicit text-underline-offset was declared (0 = font default) */
    int         deco_ul_px;   /* its value in px, meaningful only when deco_ul_on */
    /* 2026-07-10 text-extension batch. font_variant applies small-caps to the
     * fragment (uppercase + scaled font when set; baked at flow time so the
     * layout/paint stay consistent). */
    int         font_variant; /* css_font_variant (small-caps etc.) */
    /* Gradient text (2026-07-19): when grad_n >= 2 the painter fills the
     * glyphs with a Cairo linear pattern spanning the row (continuous across
     * fragments of one row) instead of the solid color. */
    int         grad_n, grad_angle;
    int         grad_c[4];
    /* visibility:hidden reaching this fragment (CSS 2.1 11.2), resolved per-run by
     * page_view so inline text with no box of its own hides too, and a descendant
     * that declares `visible` reappears. Space is reserved, glyphs do not paint. */
    int         hidden;
    /* An INLINE-LEVEL replaced element (an <img> or inline <svg> that appeared
     * between text runs of the same block) participates in the line box as an
     * atomic inline, not as a block of its own -- CSS 2.1 9.2.2/10.8. When repl
     * is non-NULL this fragment paints that element at repl_w x repl_h sitting
     * on the baseline instead of glyphs, and text/len are unused.
     *
     * Without this every icon, badge and emoji-image on the web ended the line
     * and took a full row, so a sentence with one 16px icon in it occupied
     * three lines instead of one. */
    const rd_block *repl;
    double      repl_w, repl_h;
    double      repl_dy;   /* position:relative shift of the picture */
    double      repl_asc;  /* part above the baseline; 0 = all of it (an image) */
} rc_frag;

typedef enum rc_rowkind { RC_TEXT = 0, RC_IMAGE, RC_INPUT, RC_VIDEO, RC_SVG } rc_rowkind;

/* The part of the layout the scroll containers around something leave in sight (on = 0: no limit). */
typedef struct rc_view { int on; double top, bottom; } rc_view;

typedef struct rc_row {
    rc_rowkind      kind;
    /* 1 = x_off already carries an offset WITHIN its flex/grid item (a float
     * column laid out in the item): the item translation adds its origin
     * instead of assigning it. 0 (default) = a plain flat-item row. */
    int             x_local;
    double          top, height, ascent;
    size_t          first, count;  /* RC_TEXT: frag range */
    int             banner;        /* RC_TEXT: draw the notice background */
    int             bg_rgb;        /* author background-color packed 0xRRGGBB, or -1 */
    double          bg_w;          /* background width; 0 = full content width */
    double          x_off;         /* extra horizontal offset (flex/grid column), 0 normally */
    int             align;         /* author text-align (css_align), 0 = left/unset */
    double          trail;         /* RC_TEXT: what inline-level boxes put after the last fragment */
    const rd_block *blk;           /* RC_IMAGE: source image block */
    int             hidden;        /* visibility:hidden on this row's box (or an ancestor):
                                     * space is still reserved, painting is skipped */
    /* RC_TEXT: the box that holds the WHOLE line (-1 none) when owned is set. An icon atom that
     * opens the line is not it: its overflow would clip the words beside it. */
    int             owned, owner;
    /* 1-based index of the line whose inline-block this row belongs to (0 = none): that line's
     * text-align shift moves it too. */
    int             atom_row;
    int             flexed;        /* RC_IMAGE: a flex item, its % width already taken (repl_avail) */
    rc_view         view;
} rc_row;

/* One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space
 * with its author decoration, painted behind the rows it encloses. Built from a
 * maximal run of rd_blocks sharing one block_id. block_id is stamped at open_box
 * time so position_doc can map an in-flow rc_box back to its pv_box_def (and the
 * resolved out-of-flow rect to the right ancestor). */
typedef struct rc_box {
    double x, top, w, h;   /* border-box rect (layout space) */
    /* A scroll container (spec/inner_scroll.md): how far its content can move, 0 = it fits, and how
     * far the layout has it moved. */
    double scroll_max, scroll_y;
    double stick;          /* how far `position: sticky` has it moved (sticky_apply) */
    rc_view view;
    /* 1-based index of the text row an inline-level box sits on (0 = not an inline box):
     * the row's text-align shift moves the box with its glyphs. */
    int    ibox_row;
    int    block_id;       /* pv_box_def index, -1 if none */
    int    bord_tw, bord_rw, bord_bw, bord_lw;
    int    bord_ts, bord_rs, bord_bs, bord_ls;
    int    bord_tc, bord_rc, bord_bc, bord_lc;
    /* The four border-radius corners in CSS corner order, already resolved to
     * px (the percentage halves were combined against the box's own size at
     * open_box time, where that size is known). */
    double radius_c[4];
    /* The percentage halves of the same four corners (per-mille). They can only
     * be resolved where the box's own size is known, which is paint time -- the
     * box height is not final until every row inside it has been placed. */
    int    radius_pct[4];
    int    bsh_dx, bsh_dy, bsh_blur, bsh_spread, bsh_color, bsh_inset;
    int    bsh_n;                                  /* pv_box_def.bsh_n */
    int    bsh_x[PV_BSHADOW_LAYERS - 1][6];        /* pv_box_def.bsh_x */
    int    outline_w, outline_style, outline_color;
    int    outline_offset;  /* px outset from the border edge; CSS_LEN_UNSET = 0 */
    int    bg_rgb;
    int    bg_alpha;     /* background alpha percent 0..100; PV_LEN_UNSET opaque */
    int    bg_clip;      /* pv_box_def.bg_clip: 2 = padding-box, 3 = content-box, else border-box */
    int    pad_px[4], pad_pct[4]; /* top, right, bottom, left (the content-box clip needs them at paint time) */
    int    hidden;   /* visibility:hidden on this box (or an ancestor): geometry (h/w)
                       * is still resolved, decoration painting is skipped */
    /* 2026-07-10 author vertical dimensions: a fixed height/width sets the box's
     * size when the content is smaller (height) or wider (min-width); a max-height
     * caps the painted height. 0 = unset. Applied at open_box time; aspect_ratio
     * (num/den x1000) sizes a box that has one dimension only. */
    int    box_h, box_min_h, box_max_h, box_min_w;
    int    box_max_h_zero;   /* `max-height:0` */
    int    legend;           /* pv_box_def.legend */
    double legend_dy;        /* how far down its border starts, at the middle of its legend */
    int    box_h_set;  /* 1 = author declared height (incl. 0px), 0 = auto/unset */
    /* pv_box_def.col_grow / col_mauto: this box's share of its flex-column
     * parent's free space, spent (and cleared) when that parent closes. */
    int    col_grow, col_mauto;
    /* The box is itself a flex column with no definite height whose justify-content
     * places its content in free space it is GIVEN afterwards (col_spend_free_space):
     * 0 = start (nothing moves), 1 = center, 2 = end. Painter-local, never on the wire. */
    int    col_justify;
    int    vcenter;     /* pv_box_def.vcenter */
    int    aspect_num, aspect_den;
    /* linear-gradient background (2026-07-11): stop count (0 = none), CSS degrees,
     * packed stops. Wins over bg_rgb when set. */
    int    grad_n, grad_angle;
    int    grad_c[CSS_GRAD_STOPS_MAX];
    int    grad_pos[CSS_GRAD_STOPS_MAX];  /* R5d: stop positions 0-1000, -1=evenly spaced */
    int    grad_radial;  /* R5c */
    int    rad_size, rad_cx, rad_cy, rad_rx, rad_ry;   /* radial geometry (css_gradient.h) */
    int    canvas_bg;    /* the body box whose solid background is the canvas background */
    int    canvas_done;  /* the canvas pre-pass already painted it: the in-flow pass must not */
    /* background-image size/repeat (2026-07-16). css_bg_size/css_bg_repeat, 0
     * unset (natural size / CSS default "repeat"). The decoded surface itself is
     * looked up separately by the painter (ui_bg_image, keyed by pv_box_def
     * pointer) -- not carried here, unlike the color/gradient fields above,
     * because it is an owned decoded resource, not a small resolved value. */
    int    bg_size, bg_repeat;
    /* background-position (R5a): px offset, PV_LEN_UNSET/AUTO → compute from
     * keyword (center = (box_w - img_w)/2). */
    int    bg_pos_x, bg_pos_y;
    /* background-position's percentage halves and background-size's explicit
     * component pair; resolved against the box by bx_background_layer. */
    int    bg_pos_x_pct, bg_pos_y_pct;
    int    bg_size_w, bg_size_h, bg_size_w_pct, bg_size_h_pct;
    int    bg2_geo[CSS_MASK_GEO_N];   /* CSS_MG_* of the second background layer */
    int    grad_behind;               /* the gradient is that second layer: a url is the first */
} rc_box;

struct rc_oof_sub;

/* The column tracks of the table being laid out row-chunk by row-chunk (layout_table):
 * layout_container reads them instead of sizing the tracks of each chunk on its own. */
typedef struct rc_table_ctx {
    int    cid;                    /* the table's container id */
    int    track[TL_MAX_COLS];     /* used column widths, px */
    size_t ncols;
    int    row_base;               /* table row the current chunk starts at */
    double fill_h;                 /* height the rows share out when the author sized the table, 0 = none */
} rc_table_ctx;

#define RC_TABLE_SOLVED_N 8u

/* The items of a flex container as its layout left them, for grow_container (bui_grow.c). */
typedef struct rc_grow_item {
    size_t row0, nrow, box0, nbox, oof0, noof;   /* its content; the root box is apart */
    size_t root;                                 /* index of its root box, or (size_t)-1 */
    int    cont_id;                              /* the container that IS this item, or -1 */
    int    align;                                /* BT_ALIGN_* on the cross axis */
    int    vcenter;                              /* its box centres what it holds */
    double h, nat, edge, margins;                /* border box, the one it asks for; vertical px */
    double content;                              /* its content with its edges, whatever cap it has */
    double basis, min, max;                      /* border-box main sizes: < 0 = auto, max 0 = none */
    double grow, shrink;
    int    clips, scrolls;                       /* overflow is not visible; is a scroll container */
} rc_grow_item;
typedef struct rc_grow_cont {
    int    cont_id;
    int    is_col, wraps;
    int    pack;           /* css_align_kw: align-content of a wrapping row, justify-content of a column */
    double gap, extent;    /* between items along a column; height of the content */
    int    reverse;
    size_t nlines;
    size_t item0, nitem;   /* into rc_layout.grow_items */
} rc_grow_cont;

typedef struct rc_layout {
    const rc_table_ctx *tbl;       /* non-NULL while a table's chunks are laid out */
    /* The tables solved in this layout pass. The caller hands a table over in SEGMENTS
     * (cut wherever a run outside the grid interrupts it: an empty spacer row), and every
     * segment must use the columns of the WHOLE table; nested tables are solved in
     * between, so more than one entry is kept (round-robin). Valid for (cid, width, sized); the
     * entries themselves are tbl_solved, below. */
    char     tbl_ok[RC_TABLE_SOLVED_N];
    unsigned tbl_solved_next;
    cairo_t *cr;                   /* the context that measured the fragments */
    rc_frag *frags; size_t nfrag, capfrag;
    rc_row  *rows;  size_t nrow,  caprow;
    rc_box  *boxes; size_t nbox,  capbox;
    double   total_h;
    /* Stage 2: out-of-flow positioned boxes, in stacking order (z_index ASC,
     * doc_order ASC). Allocated as a fixed-size array bounded by BT_MAX_POSITIONED;
     * npositioned is the number of valid entries (out-of-flow blocks painted on
     * top of the in-flow content). z_index < 0 entries are skipped by the painter
     * in v1 (would need a two-pass painter to paint behind in-flow). */
    size_t        npositioned;   /* entries of positioned, below */
    /* Tanda 47: the in-flow positioned subtrees the painter defers into the
     * positioned layer (bt_defer_roots): defer_root[box id] = the outermost
     * deferred root containing it, or -1. ndefer = box count it covers (0 = none:
     * the array is unwritten and every box paints in the normal pass). */
    size_t        ndefer;
    size_t       *mixed;      /* text rows holding fragments of more than one of those passes */
    size_t        nmixed;
    /* Stage 2b: static (hypothetical in-flow) position of each out-of-flow box,
     * recorded by layout_doc at the moment it skips the block — the pen position
     * where the box would have started in flow (CSS 2.2 §10.3.7: top/left:auto
     * resolve to this, not to the containing-block origin). Indexed by block_id;
     * oof_static_set guards the first fragment (a multi-fragment box keeps the
     * position of its first block). Unrecorded boxes (no laid-out blocks) keep
     * zeros and never paint (zero geometry). */
    char   oof_static_set[BT_MAX_POSITIONED];
    /* Boxes drop_rows_past cut: below the end of a clipping ancestor. What is placed against one is
     * out of sight with it (hidden_with_cb), not placed against the next ancestor up. */
    char   cut_off[BT_MAX_POSITIONED];
    /* The boxes in the order their static position was recorded: a column or item whose
     * content was laid out in its own coordinates shifts the ones recorded since it began
     * (oof_static_shift), exactly like its rows and boxes. */
    size_t         noof_log;
    rc_grow_cont *grow_conts; size_t ngrow_cont, capgrow_cont;
    rc_grow_item *grow_items; size_t ngrow_item, capgrow_item;
    /* 2026-07-10 tab expansion in <pre> needs a buffer that lives as long as
     * the layout: the rc_frag.text slice is just an offset into one of these
     * owned buffers (heap-allocated, freed by rc_free). Without this, a
     * tab-expanded slice from a local stack buffer would dangle by the time
     * the painter runs. Bounded by a total cap to keep the layout bounded. */
    char  **text_bufs;       /* array of owned heap buffers */
    size_t  n_text_bufs;     /* count of valid entries */
    size_t  cap_text_bufs;   /* allocated slots */
    /* Stage 2f (spec/box_engine.md): the out-of-flow subtrees laid out by the real
     * engine, indexed by the anchor's box id (noof_sub entries, NULL = none built:
     * that anchor keeps the Stage 2d approximation). Owned; rc_free releases it. */
    struct rc_oof_sub *oof_sub;
    size_t             noof_sub;
    size_t             defer_placed;   /* deferred float columns placed so far */

    /* From here on nothing is read before it is written (each array has its count or its flag above),
     * except oof_sx/oof_sy by the pass that places boxes: rc_layout_reset clears those two for a
     * whole document and nothing for a measure. Clearing all of it on every measured label was a
     * tenth of the time GitHub kept the window busy. */
    double         oof_sx[BT_MAX_POSITIONED];
    double         oof_sy[BT_MAX_POSITIONED];
    struct {
        rc_table_ctx ctx;
        double       w;
        int          sized;
    } tbl_solved[RC_TABLE_SOLVED_N];
    bt_positioned  positioned[BT_MAX_POSITIONED];
    int            defer_root[BT_MAX_POSITIONED];
    size_t         defer_order[BT_MAX_POSITIONED];   /* tree order of every box */
    unsigned short oof_log[BT_MAX_POSITIONED];
} rc_layout;

/* An empty layout: for a whole document, or only to measure runs in (no static positions read). */
static inline void rc_layout_reset(rc_layout *L, int measure) {
    memset(L, 0, measure ? offsetof(rc_layout, oof_sx) : offsetof(rc_layout, tbl_solved));
}

/* One out-of-flow subtree's own layout and where it lands on the page. */
typedef struct rc_oof_sub {
    rc_layout *L;      /* owned sub-layout, NULL = not built */
    double     dx, dy; /* sub-layout space -> page layout space */
    double     w;      /* width the subtree was laid out at */
} rc_oof_sub;

/* Box engine (Hito 23b-8 Step D): one entry of the open-box stack. A box's content
 * rect (inner_left/inner_w) is the coordinate context its children (text or nested
 * boxes) are placed in; bl/br/pb/bb are its borders/bottom-padding reserved geometry;
 * box_idx points at the rc_box rect being measured. */
typedef struct rc_open_box {
    int    block_id;
    size_t box_idx;
    double bl, br, pb, bb;
    /* Top padding/border kept alongside the bottom pair, and whether the box is
     * border-box: close_top_box needs all four to turn a DECLARED height (which
     * under the CSS default sizes the CONTENT) into the border-box height. */
    double pt, bt;
    int    border_box;
    double inner_left, inner_w;
    /* Multi-column state (CSS Multi-column Layout 1). col_n > 1 means the box's
     * content was flowed at ONE column's width and must be fragmented into
     * col_n columns when the box closes. row0/box0 mark where that content
     * starts in the display list; content_top is its layout-space origin. */
    int    col_n;
    double col_w, col_gap;
    size_t col_row0, col_box0;
    size_t empty_box0;       /* the boxes up to here are empty ones whose margins went through (8.3.1) */
    double col_content_top;
    /* line-clamp: at most this many line boxes survive inside the box (0 = no
     * clamp). Cut when the box closes, from the same row range multicol uses. */
    int    holds_floats;        /* pv_box_def.holds_floats */
    int    clamp_lines;
    /* Scroll-container clip (2026-09-06): nonzero when the box clips overflowing
     * content (some overflow axis non-visible, via bx_content_clipped). A capped
     * used height then ends the page flow there: close_top_box drops the rows
     * past the cap like line-clamp does and rewinds the cursor. */
    int    clip_content;
    int    scrolls;   /* what does not fit is reached by scrolling: kept, not dropped */
    int    atom;  /* an inline-block that has its line for itself */
    int    bfc;   /* a block formatting context: its children's margins never leave it (CSS 2.1 8.3.1) */
    /* The box's own USED margin-bottom, resolved at open time (that is when the
     * containing block width the percentage half needs is in hand). close_top_box
     * publishes it as prev_bottom so the NEXT sibling can collapse against it --
     * which is the whole of CSS 2.1 8.3.1 for adjacent siblings. */
    /* The <caption> laid out inside this table's box: its rows and boxes, and the height they take
     * from the top of the content (0 = none). bui_caption.c */
    size_t cap_row0, cap_row1, cap_box0, cap_box1;
    double cap_h;
    int    float_base;      /* rc_state.float_base to restore when the box closes */
    double margin_bottom;
    /* PARENT-CHILD collapsing state (CSS 2.1 8.3.1, second half). A block's top
     * margin collapses with its FIRST in-flow child's when nothing separates them
     * (no top border, no top padding): the child's margin does not push the child
     * down inside the parent, it moves the PARENT down. chain_margin is the single
     * collapsed margin currently sitting above this box AND above every ancestor
     * it collapsed through; chain_first_box is the display-list index of the
     * outermost box of that chain, so admitting one more margin means shifting the
     * whole chain [chain_first_box, nbox) down by the difference. */
    double chain_margin;
    double chain_pos, chain_neg;   /* its largest positive and most negative member */
    size_t chain_first_box;
    /* position:relative: the inset offset (px) the box's own rect took at open. The
     * content it encloses moves with it (CSS 2.1 9.4.3) -- applied when the box closes,
     * once its rows exist -- while the flow around it is untouched. */
    double rel_dx, rel_dy;
    /* rc_layout.defer_placed when the box opened: pulled columns placed while it was open
     * moved the cursor past anything its own declared height describes. */
    size_t defer_mark;
} rc_open_box;

/* Max box-nesting depth the painter composes (anti-DoS; deeper boxes are clamped to
 * the innermost open box, so a pathological tree never overflows the stack). */
/* One inline-level box of the open line (see rc_state.ibx). */
typedef struct rc_ibox {
    const pv_box_def *def;
    int    id;
    int    hidden;      /* visibility, inherited: bt_box_hidden of its box */
    size_t frag0;
    /* Fragment index one past the box's last fragment, or (size_t)-1 while it is
     * still open. Without it the rect was measured at flush_line over EVERY
     * fragment on the line, so the badge's pill swallowed the rest of the sentence. */
    size_t frag1;
    double pen0;        /* pen at the border-box left edge */
    double pad_l;       /* left padding + border: the text starts this far in */
    double pad_r;       /* right padding + border, added once the box closes */
    double mar_l, mar_r; /* margins, spent outside its border box */
    int    cut_l, cut_r; /* sliced by a line break on that side: no border, padding or corners there */
    /* Tallest font extents of the fragments it produced: an inline box's content
     * area is the font's ascent + descent, not the whole line box (CSS 2.1 10.6.1). */
    double max_asc, max_desc;
    double lead_px;     /* tallest author line-height of its fragments, 0 = normal */
    /* An EMPTY inline-block (an icon `<i class=ico></i>` with a declared size) is an
     * atom of its line (CSS 2.1 9.2.2, 10.8.1): it advances the pen by its own width
     * and sits on the baseline, bottom edge first. min_w/min_h are its content size;
     * both 0 for a box that wraps real fragments. */
    double min_w, min_h;
    /* Its extent above/below the line's baseline, decided by atoms_extend_line when the
     * line closes (0/0 = not an atom that shapes the line), so the painted rect and the
     * row height come from ONE computation. */
    double up, down;
    double raise;       /* how far vertical-align lifts the atom and all it holds */
    int inner_block;    /* a sized empty block alone in an atom: laid out as an atom of it */
    int holds_atom;     /* another atom sits directly in it (valign_feed_parent) */
    int valign;         /* css_valign of the atom itself (its run carries it) */
    int talign;         /* css_align of the line INSIDE a sized atom */
    /* 1-based index of the inline-level box this one sits INSIDE (0 = none): a tag
     * pill (display:inline with a border) inside an inline-block list of tags. The
     * open boxes form a chain, innermost at ibx_open. */
    int parent;
    /* An inline-block laid out as its own formatting context (flow_line_atom): its rows
     * [sub_row0, sub_row1), boxes and static positions, placed at 0,0 until the line closes;
     * sub_base is its baseline below its top margin edge and sub_h its margin box's height. */
    int sub;
    size_t sub_row0, sub_row1, sub_box0, sub_box1, sub_oof0, sub_oof1;
    double sub_base, sub_h;
} rc_ibox;
#define RC_IBOX_MAX 16

#define RC_BOX_STACK_MAX 64   /* sixteen was shallower than an ordinary page */

/* Live float exclusions one layout state tracks (anti-DoS). A ninth float is
 * dropped, so a pathological page overlaps a float instead of losing content. */
#define RC_FLOAT_MAX 32

/* Narrowest strip beside a float that still counts as room for a line box.
 * Below it the line is shifted under the float instead (CSS 2.1 9.5). It is a
 * width in px, not a heuristic about content: a strip narrower than one average
 * word cannot hold a line box, and pretending it can is what makes text paint
 * on top of the float. */
#define RC_FLOAT_FIT_MIN 32.0
#define RC_FLOAT_STRUT   16.0   /* least height a line asks for beside floats, before its text is known */

typedef struct rc_state {
    /* Inside a float band column whose width was SHRUNK TO FIT: the float
     * founder's own box (col_founder_set). The column already IS that box's
     * border box, so open_box must not apply the box's width/max-width again
     * -- against the column they resolve to a fraction of themselves. */
    int    col_founder_set, col_founder_box;
    int col_outer_set, col_outer_box;   /* the deferred column's founder around a nested float */
    const rd_block *flexed_repl;   /* a replaced flex item: its % width is already the item's */
    double cur_top, pending_gap, pen_x, line_asc, line_desc;
    double wrap_cap;   /* text-wrap:balance break width, 0 = none */
    double prev_bottom;  /* bottom margin (px) of the last block, for CSS margin collapsing */
    double indent_px;    /* left indent of the current line (list nesting), applied as row x_off */
    int    line_open, banner;
    int    bg_rgb;       /* current block's author background-color, or -1 */
    int    line_bg;      /* background shared by the fragments of the open line, or -1 */
    int    line_bg_mixed;/* set when the open line's fragments disagree on background */
    int    bg_inline;    /* bg_rgb is an inline element's (rd_block.bg_inline): never a band */
    double bg_w;         /* background width for the current rows; 0 = full content width */
    int    align;        /* current block's author text-align (css_align), 0 = left/unset */
    int    line_scale;   /* current block's author line-height percent, 0 = use theme spacing */
    /* Per-LINE leading (CSS 2.1 §10.8): a line box is as tall as the largest
     * leaded fragment on it, so a trailing low line-height run (Wikipedia's
     * `.mw-editsection{line-height:0}` after a heading) must not shrink the
     * whole line. flow_emit_frag accumulates the tallest leaded fragment and
     * whether any fragment uses the theme default; flush_line takes the max.
     *
     * Accumulated in PIXELS, not as a factor, because the two contributions are
     * multiples of DIFFERENT things: an author `line-height` is a multiple of the
     * fragment's own font-size (CSS 2.1 §10.8.1), while the theme default is a
     * multiple of the font's natural line box (ascent+descent, ~1.44x the font
     * size on this host). Mixing the two units made every author line-height come
     * out ~1.44x too tall -- the whole reason a search-results page rendered 1.8x
     * the height Firefox gives it. spec/box_style.md 4e. */
    double line_hi, line_lo;  /* reach above / below the baseline of the author-leaded inline boxes of
                               * the open line, each with its own half-leading (CSS 2.1 10.8.1) */
    int    line_led;          /* 1 when line_hi/line_lo hold something */
    double line_tasc, line_tdesc;  /* tallest ascent/descent of those at `normal` */
    /* Shifted text (bui_valign.c): its reach above/below the line's baseline, and the height of
     * the tallest fragment hanging from a line edge. All 0 on a line with none. */
    double line_up, line_dn, line_edge_h;
    int    line_any_theme;  /* 1 when a fragment of the open line has no author line-height */
    double pending_indent;/* author text-indent (px) to apply to the next opened line, 0 normally */
    int    nowrap;       /* current block's white-space suppresses line wrapping */
    int    keep_all;     /* word-break: keep-all */
    int    break_words;  /* mid-word split mode: 0 none; 1 greedy (word-break:break-all,
                          * fills each line); 2 last-resort (overflow-wrap:break-word,
                          * split only a word that cannot fit on a line by itself). */
    int    text_overflow;/* current block's text-overflow (css_text_overflow) */
    /* 2026-07-10 text-extensions. white_space is the full css_white_space (flow_text
     * uses it to know when to expand tabs in <pre>); tab_size is the author override
     * (0 -> 8). The rest are read from rc_ext in flow_text and not cached here. */
    int    white_space;  /* css_white_space of the current block */
    int    tab_size;     /* author tab-size of the current block (0 -> 8) */
    /* Whether the last run flowed onto the open line ENDED in whitespace. CSS
     * collapses a sequence of spaces into one but never invents one where the
     * source had none: without this the flow put a space before every word that
     * did not open a line, so `<strong>bold</strong>,` painted as `bold ,`.
     * spec/page_view.md "Colapso de espacio en el borde entre runs". */
    int    prev_ended_ws;
    /* That whitespace is an opportunity to break although the words around it are
     * `nowrap`: a space keeps its own opportunity when it collapses (CSS Text 3 4.1.1). */
    int    prev_ws_wraps;
    size_t break_frag;   /* first fragment after the last opportunity on this line */
    double prev_space_w;   /* the space advance of that run, for an atom that follows it */
    int    line_atoms;     /* inline-block atoms the flow has LEFT on the open line */
    /* INLINE-LEVEL boxes of the open line: a display:inline-block sitting in a line
     * of text (a badge, a pill, a chip) or a display:inline element with box-model
     * decoration (a link with padding, a tag with a border). They are deliberately
     * NOT on box_stack: a block box flushes the line and insets the content rect,
     * which is exactly what must not happen to something that flows inside a
     * sentence. Each rect is materialised at flush_line from the fragments it
     * produced. n_ibx == 0 means none -- a count, not a pointer, so the memset(0)
     * every rc_state gets already means "none". ibx_open is the 1-based index of the
     * box still collecting fragments (0 = every box on the line is closed).
     * spec/page_view.md "Cajas de nivel inline". */
    int icon_lead;      /* the run being reconciled is an icon whose atom opens the line */
    int    n_ibx;
    int    ibx_open;
    size_t line_first;
    /* Box engine (Hito 23b-8 Step D) visibility: hidden_from is 0 (not hidden) or the
     * box_stack depth (1-based) at which a visibility:hidden box was opened -- every
     * row/box created while hidden_from != 0 is marked hidden (space reserved, paint
     * skipped). Cleared when that box closes (box_depth drops back below it). */
    int    hidden_from;
    /* Box engine (Hito 23b-8 Step D): the STACK of currently-open block boxes, from
     * outermost (index 0) to innermost. A run is laid out inside the innermost box's
     * content rect; a child box nests inside its parent's, so a box is no longer split
     * when a child interrupts it. box_depth 0 = no open box (default flat flow). */
    int         box_depth;
    /* Float exclusions the following line boxes must flow BESIDE (CSS 2.1 §9.5;
     * spec/float.md §6b). A single-item float band registers one instead of pushing
     * cur_top past the float, so the next paragraph wraps in the space that is left
     * and returns to the full width once it clears the float's bottom.
     * float_l/float_r are the current line's insets, refreshed once per line by
     * open_line from cur_top. Edges are in the column's coordinates (as inner_left), so a
     * float keeps shortening lines in any box of its formatting context; float_avail is the
     * column's width and float_depth the depth of the box the newest one lives in, which
     * becomes its parent's when that box closes.
     * All zero by default (memset), which is exactly "no float on this page". */
    fx_float_rect floats[RC_FLOAT_MAX];
    int    float_many;           /* a band of several floats lets the flow in beside it too */
    double probe_w;              /* width of the word about to open a line beside floats, 0 unknown */
    double probe_h;              /* height of the text about to open a line, for its floats */
    double band_flow, band_end; /* where the last band of several floats started, and its bottom margin
                                 * edge while nothing has flowed since; band_end 0 = none */
    int         nfloats;
    /* floats[0, float_base) lie outside the innermost open box that is a formatting context of its
     * own (CSS 2.1 9.4.1): nothing inside it is shortened by them, clears them or holds them. */
    int         float_base;
    int         float_depth;
    double      float_avail;
    double      float_l, float_r;
    /* Width left for the line after both insets, in the CURRENT box context.
     * rc_float_fit_line uses it to decide whether the line fits beside the
     * float at all or has to be pushed below it. */
    double      float_line_avail;
    /* Not cleared (rc_state_reset): written whole when n_ibx / box_depth reach them. */
    rc_ibox     ibx[RC_IBOX_MAX];
    rc_open_box box_stack[RC_BOX_STACK_MAX];
} rc_state;

static inline void rc_state_reset(rc_state *s) { memset(s, 0, offsetof(rc_state, ibx)); }

/* Author text-presentation extensions for a block, derived from its rd_block (already
 * gated by caps.css upstream) and handed to flow_text. */
typedef struct rc_ext {
    int    family;        /* css_font_family */
    /* Author @font-face match (spec/webfont.md b3b): wf_name_hash, 0 = none.
     * Rides beside family everywhere it does (block -> frag -> content_font). */
    unsigned webfont;
    int    localfont;     /* tsh_local_handle of the author family list, 0 = none */
    int    transform;     /* css_text_transform */
    double letter_spacing;/* px between clusters */
    double word_spacing;  /* px added to each inter-word gap */
    double valign_dy;     /* baseline shift px (sub/super) */
    double rel_dx, rel_dy; /* position:relative of the inline elements, px */
    int    valign_edge;   /* 1 = line top, 2 = line bottom, 0 = on the baseline */
    int    shadow_dx, shadow_dy, shadow_color;
    int    opacity;       /* 0..100, or -1 */
    /* Author text-decoration sub-properties (per-fragment). Same semantics as on
     * rc_frag. */
    int    deco_color, deco_style, deco_thick, deco_ul_off;   /* deco_ul_off: CSS_LEN_UNSET/AUTO = none */
    /* 2026-07-10 text-extension batch. tab_size 0 -> 8 (CSS default) at the
     * pre block; font_variant is applied via uppercase transform (v1 small-caps
     * approximation: see flow_text); list_style_pos CSS_LP_INSIDE means the
     * list marker is part of the line (no extra first-line indent). */
    int    tab_size;       /* 0 unset */
    int    direction;      /* css_direction (carried; layout is still LTR) */
    int    font_variant;   /* css_font_variant */
    int    list_style_pos; /* css_list_pos */
    /* Gradient text (2026-07-19): glyph fill gradient (n 0 = none). */
    int    grad_n, grad_angle;
    int    grad_c[4];
    /* Resolved visibility of the run these fragments come from (css_visibility,
     * 0 unset). Combined with the box stack by pv_content_hidden. */
    int    visibility;
    double strut_asc, strut_desc, strut_lead;   /* the line's strut in px, half gap included; lead 0 = normal */
} rc_ext;

/* Emits one fragment at the current pen position, advancing it. Shared by the
 * whole-word path and the word-break split path in flow_text. */
/* Fragments of a glued word tail flow_text_block may carry to the next line. */
#define RC_GLUE_TAIL_MAX 16

/* Padding + border edges (px) of a flex/grid item's ROOT box, plus that box's
 * index (-1 when the item carries none: table cells, author CSS off). Extracted
 * so the auto-basis measuring pre-pass and the flow loop below cannot drift on
 * what an item's content inset is. */
typedef struct item_sides {
    double ml, mr;           /* horizontal margin */
    double pl, pr, pt, pb;   /* padding */
    double bl, br, bt, bb;   /* border */
    int    box;              /* item_root_box index, -1 when none */
} item_sides;

/* Wrap threshold used when measuring an item's MAX-CONTENT width: wide enough that
 * no realistic line wraps, small enough to stay far from any overflow in the
 * accumulating pen arithmetic. */
#define FLEX_MEASURE_W  100000.0
/* The other end of the same measuring stick: flowed this narrow, every legal break
 * is taken, so the widest resulting line IS the item's MIN-CONTENT width (CSS Sizing
 * 3 5.1). Like FLEX_MEASURE_W it is a measurement device, not a layout value -- no
 * rendered geometry is ever placed at this width. */
#define FLEX_MIN_MEASURE_W  1.0

/* text-wrap: balance: the narrowest width (to 1px) that keeps the line count the
 * block has at W, for 2..BALANCE_MAX_LINES lines (Gecko balances up to 10). 0 =
 * leave the block alone. */
#define BALANCE_MAX_LINES 10

/* An inline-block WITH TEXT that opens a line whose line goes on after it: the badge in
 * `<span class=badge>972</span> likes`. It is an atom of that line exactly as when text
 * precedes it (CSS 2.1 9.2.2: inline-level wherever it sits); opened as a block it flushed
 * the line and the rest of the sentence dropped to the next one. Only an atom made of
 * plain runs of its own box qualifies -- a structured inline-block (a card with block
 * children) keeps the block treatment. Bounded scan (RC_ATOM_SCAN runs). */
#define RC_ATOM_SCAN 64

/* Closes the open block box: flushes the current line, reserves the box's bottom
 * padding+border, and finalizes the recorded border-box height. No-op if none open. */
/* The free space of a flex column that flows as block (spec/flex_layout.md,
 * tanda 44), spent when its box closes: the children that claim a share
 * (rc_box.col_grow / col_mauto, only ever set under such a column) grow or are
 * pushed down, and everything after each one moves with it. Every claim inside
 * this box is consumed here, so a grandchild's claim (its own column already
 * closed) is never spent twice. Rows and boxes carry absolute tops; fragments
 * ride their row. */
#define RC_COL_FREE_MAX 32

/* Stage 2: positioned blocks (absolute/fixed) that were skipped from the in-flow
 * pass are recorded here for position_doc to lay out afterwards. The cap mirrors
 * PV's per-page container cap; a hostile page cannot exceed it. */
#define RC_MAX_OUT_OF_FLOW 256

/* An out-of-flow box met before its parent box has opened (`li::before{position:absolute}`
 * is the first thing in its <li>): its static position is where the parent's first line
 * starts, known only once the next in-flow run has opened that box. */
#define RC_OOF_PENDING 32

/* Deferred pull-up float columns (spec/float.md §7d.2-7d.3).
 *
 * A float band whose groups live inside an OUTER float founder (the rail's
 * inner poll section, the stories inside .main-wrap) cannot be placed by the
 * sequential band loop: its outer column never shares a band with the earlier
 * content it must sit beside. Such bands defer: their block ranges collect
 * into a column keyed by the outermost founder id, and the column is placed
 * (beside earlier content, at the tracked anchor) at the next in-flow,
 * non-deferred block or EOF. Everything is bounded static storage; every
 * overflow degrades to the old inline path (fail-open: content overlaps or
 * stacks instead of vanishing). With no nested float in the document the map
 * stays empty and every band lays out exactly as before. */
#define RC_DEFER_COLS 8
#define RC_DEFER_RANGES 32
typedef struct rc_defer_col {
    int key;                                /* outermost founder group id */
    int side;                               /* its css_float side */
    int ml, mlpct, mr, mrpct;               /* its own margins (halves) */
    size_t rs[RC_DEFER_RANGES], re[RC_DEFER_RANGES];
    int nr;
} rc_defer_col;
typedef struct rc_defer {
    rc_defer_col col[RC_DEFER_COLS];
    int n;
    double anchor_top;                      /* §7d.3: bottom of the last
                                             * in-flow, non-whitespace block */
    int anchor_set;
    int pkey[RC_DEFER_COLS];                /* placed columns: later fragments
                                             * of a key stack beneath earlier
                                             * ones instead of overlapping */
    double pbot[RC_DEFER_COLS];
    int np;
    int flush_now;                          /* the band just split pulls nothing up:
                                             * place it at the pen, below earlier flow */
} rc_defer;

/* Partition band [start, end) by defer key (spec/float.md §7d.2): a real band
 * carries several outer founders (stories under 6, the aside under 67,
 * footer nav under 75/89, plus single-level floats like the fortune quote
 * under their own id). Appends each key's maximal runs to its deferred
 * column and returns the number of distinct keys. Returns -1 (lay the whole
 * band inline, today's path, fail-open) when the band has no nesting at all
 * (no oid and no id naming an outer founder: the byte-identical fast path
 * for ordinary float pages) or any bound would overflow. OOF blocks ride the
 * run they sit in (grouping and flow skip them with the same predicate, so
 * they break nothing). */
#define RC_DEFER_BAND_RUNS 64

/* An inline-level box is placed at its fragments' pen position, but the painter shifts the
 * fragments by their row's text-align offset at paint time: without the same shift the
 * pill of a centred `<a style="background;padding">` stayed at the line start while its
 * label was drawn centred (gnu.org's Donate buttons: empty pills on the left). */
#define RC_IBOX_ALIGN_SLACK 96.0

#define BUI_CONIC_LUT 4096      /* colours round the turn of a conic gradient */

#define ROW_PAINT_ALL     0
#define ROW_PAINT_BAND    1
#define ROW_PAINT_CONTENT 2

/* Max overflow:hidden nesting depth (anti-DoS). */
#define OV_MAX_DEPTH 16

/* The alpha mask of a box (CSS Masking 1, spec/css_mask.md): up to two linear-gradient layers,
 * each filling its clip box (border / padding / content, with the corner radii that box has),
 * composed by mask-composite -- layer 0 over layer 1 -- into one A8 surface. Returns NULL when
 * there is nothing to mask or the surface would be unreasonable. *out_x/out_y: where the
 * surface's origin lands (user space). `alpha` (the box's opacity) is folded in, so the caller
 * paints the group through the mask instead of paint_with_alpha. */
/* What the mask builder may need besides the box itself: the layout (to find the box that
 * DECLARED an inherited mask) and the document (its box defs). Either may be NULL. */
typedef struct bui_mask_ctx {
    const rc_layout *L;
    const rd_doc *doc;
    const browser_window *w;   /* the decoded mask-image urls (find_bg_image) */
    int stop;                  /* the box whose transforms the target already carries (-1: none) */
} bui_mask_ctx;

/* Paints one deferred in-flow subtree: the caller's in-flow pass restricted to the
 * subtree rooted at box `root` (see paint_positioned_layer). */
typedef void (*defer_paint_fn)(void *ctx, int root);

/* The interactive painter's in-flow context: everything paint_structured has
 * resolved that the in-flow pass needs, so the normal pass and each deferred
 * subtree pass (see paint_positioned_layer) run the SAME code. */
typedef struct screen_flow_ctx {
    cairo_t *cr;
    browser_window *w;
    rc_layout *L;
    double origin, left, content_top, content_h, content_w;
    size_t nbox_total;
    /* Frame index (spec/group_index.md), NULL = full scans (same result, slower): boxes and
     * rows grouped by deferred root, and block_id -> first box index (-1 = none). */
    const size_t *dbox_offs, *dbox_items, *drow_offs, *drow_items;
    const int *box_of_bid;
    size_t nbid;
} screen_flow_ctx;

/* PDF page geometry: US Letter at 72 dpi (Cairo's PDF user-space unit is 1 point =
 * 1/72 inch), with a uniform margin. */
#define PDF_PAGE_W  612.0
#define PDF_PAGE_H  792.0
#define PDF_MARGIN  48.0

/* PNG raster geometry: a single continuous bitmap (not paginated) of the whole
 * page, sized to the laid-out content. The width fixes the wrap column; the height
 * follows the content but is capped so a hostile page cannot force an unbounded
 * allocation (a taller page is clipped at PNG_MAX_H). */
#define PNG_PAGE_W   1000.0
/* Headless image padding. 0 by default: the PNG canvas IS the 1000px viewport,
 * laid out edge to edge exactly like the reference renderer's headless
 * screenshot (no scrollbar gutter, no window margins in either), so the two
 * bitmaps share canvas AND content width 1:1 (spec/parity.md §4). A page can
 * still opt into top whitespace via html_margin_top. Before, 24px here laid
 * every headless page out 48px narrower than the reference at the same nominal
 * width, and the absolute gap propagated down every inset chain (slashdot text
 * 50px too narrow at every level once float columns started honouring boxes).
 * Only the headless PNG/dump paths read this; the interactive window keeps its
 * own margins + scrollbar gutter (content_width). */
#define PNG_MARGIN   0.0
#define PNG_MAX_H    30000   /* px; 1000 * 30000 * 4B ~= 120 MiB worst case */

/* The headless PNG painter's in-flow context, shared by the normal pass and the
 * deferred-subtree passes. */
typedef struct png_flow_ctx {
    cairo_t *cr;
    browser_window *w;
    rc_layout *L;
    double left, margin, content_w;
    double no_cull_top, no_cull_h;
    double page_w;   /* the canvas width: the viewport the box/row painters cull against */
} png_flow_ctx;

#define FRAME_BOX_MAX 4096

/* One text fragment under the pointer: the predicate decides whether it is the hit (a
 * link wants an href, the cursor any fragment) and records what it needs in ctx. */
typedef int (*hit_frag_fn)(void *ctx, const browser_window *w, const rc_frag *f);

typedef struct frag_hit {
    dom_node_id node;
    int block_id;
} frag_hit;

#define BOX_HIT_MAX 8192u

/* The live frame under window point (px, py), with the mapping to its frame-local coordinates and
 * the node there. 0 when the point is not on a frame box. */
typedef struct frame_tgt {
    uint32_t    uid;
    dom_node_id node;
    double      x0, y0, sx, sy;   /* local = ((px - x0) * sx, (py - y0) * sy) */
    int         box;              /* the frame row's box, -1 none */
} frame_tgt;

/* ===================== Freebug (developer console, second window) ===================== */
/* A second Wayland xdg_toplevel: a log pane (the active page's captured console.* +
 * uncaught script errors, held in browser_window.console) over a JS REPL editor that
 * tab_eval's against the live page worker (browser_window.tab_worker, kept alive after
 * render). Opened with F12 or the hamburger menu. It shares display/compositor/shm/
 * wm_base/seat with the main window; the shared seat listeners route input here while
 * this surface holds focus (kbd_focus/ptr_focus). */

#define FBW_W          760
#define FBW_H          560
#define FBW_HEADER     26.0
#define FBW_TABBAR     24.0
#define FBW_TOP        (FBW_HEADER + FBW_TABBAR)  /* y where the body starts, below the tab bar */
#define FBW_TAB_PAD    1.0   /* cells of padding each side of a tab label */
#define FBW_PAD         8.0
#define FBW_LINE       16.0
#define FBW_GUTTER     16.0
#define FBW_MIN_SPLIT   0.20
#define FBW_MAX_SPLIT   0.88
#define FBW_COPY_BTN_W 56.0
#define FBW_COPY_BTN_H 16.0

struct freebug_window {
    browser_window      *owner;
    struct wl_surface   *surface;
    struct xdg_surface  *xdg_surface;
    struct xdg_toplevel *xdg_toplevel;
    struct zxdg_toplevel_decoration_v1 *deco;
    int    width, height;
    int    configured;
    int    visible;
    struct wl_buffer *buffer;
    void  *shm_data;
    size_t shm_size;
    cairo_surface_t *cairo_surface;
    double split;          /* log-pane fraction of the body height */
    double scroll;         /* log scroll offset (px) */
    int    dragging_split; /* the divider is being dragged */
    int    hover_copy;     /* mouse is over the copy button */
    int    copy_status;    /* 0=idle, 1=no-clipboard(red), 2=OK(green) */
    uint64_t copy_ts;      /* last copy timestamp (ms), for "Copied!" feedback */
    tf_field editor;       /* the JS REPL input (newlines allowed) */
    int    tab;                        /* active fbp_tab */
    char  *pane_text[FBP_COUNT];       /* last text of each panel, NULL = not fetched */
    char  *saved_arg[FBP_COUNT];       /* each tab's editor text while another tab is active */
    double saved_scroll[FBP_COUNT];    /* each tab's scroll while another tab is active */
    fbc_history hist;                  /* REPL history (RAM only, never persisted) */
    long   mark;                       /* the line of the HTML panel that stands for $0, -1 none */
    long   css_line;                   /* the line of the CSS panel being edited, -1 none */
    char  *css_arg;                    /* the panel's argument while the editor holds a declaration */
    int    css_stale;                  /* the CSS panel predates: 1 = the new layout, 2 = it was sent */
    char   css_note[96];               /* why an edit was refused */
    int    filter;                     /* fbc_filter applied to the console log */
};

/* Called every loop turn while FREEDOM_GUI_TIMING is set. The page must stay idle with no new
 * paint for TIMING_QUIET_MS before it counts; the reported time is the LAST PAINT, not the
 * moment the quiet period ended. Returns the wake-up (ms) the poll must respect, or -1. */
#define TIMING_QUIET_MS 150u

/* Diagnostic, for reviewing the REAL window (CLAUDE.md: measure in the GUI, not headless):
 * FREEDOM_GUI_EVAL=<js expression> is evaluated once against the live page worker
 * FREEDOM_GUI_EVAL_AFTER_MS (default 15000) after the page loaded -- with the
 * geometry, fonts and timers of a real session, which `--eval` cannot have -- and its value
 * is written to FREEDOM_GUI_EVAL_OUT, followed by the frames' console lines. An operator affordance like FREEDOM_GUI_SHOT: the
 * expression comes from the environment, never from content. Returns the wake-up or -1. */
#define GUI_EVAL_DEFAULT_AFTER_MS 15000u

#endif /* FREEDOM_BUI_LAYOUT_H */
