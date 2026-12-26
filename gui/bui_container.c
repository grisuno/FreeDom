/*
 * bui_container — flex/grid containers and tables: laying out a container's items and
 * resolving a table's columns once over its cells (spec/table_layout.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"
#include "grid_tracks.h"


/* Lays out container `cid` over the runs [start, end). The parameters come from the
 * container TABLE (rd_cont_at) rather than from the head run, because a container
 * whose children are all containers has no run of its own to read them from -- that
 * is the whole reason the table exists. An absent entry falls back to the head run's
 * legacy per-run fields, so a view from an older code path still lays out. */
/* True iff the block lives inside an out-of-flow (absolute/fixed) subtree:
 * Stage 2 positions it separately, so the in-flow passes (grouping, flow,
 * measurement continuity) must treat it as invisible. Centralizes the
 * bt_oof_root test shared by layout_container and the container scan.
 * The explicit pv_run.oof_subtree flag is primary (boxes cannot carry this:
 * an undecorated abspos element registers no box, so a box-chain walk
 * misses the whole subtree); the box chain is the backstop for run kinds
 * whose emission predates the flag. */
static int block_is_oof(const rd_doc *doc, const rd_block *bk) {
    if (bk->oof) return 1;
    return bk->block_id >= 0
        && bt_oof_root(doc->boxes, rd_box_count(doc), bk->block_id) >= 0;
}

/* True iff the block really LEAVES the flow: out-of-flow AND Stage 2 can
 * anchor it (an absolute/fixed box on its chain). Without an anchor --
 * only when the box budget is exhausted, since page_view boxes every
 * abspos element -- the block stays in flow: positioned nowhere is worse
 * than positioned in flow (fail-open, content never vanishes). */
int block_leaves_flow(const rd_doc *doc, const rd_block *bk) {
    /* A faceless control (hidden field, submit-button proxy) is in no flow at
     * all: inside a flex form it used to become an item and paint a text box. */
    if (bk->kind == RD_INPUT && rd_input_invisible(bk->input_type)) return 1;
    if (!block_is_oof(doc, bk)) return 0;
    return bk->block_id >= 0
        && bt_oof_root(doc->boxes, rd_box_count(doc), bk->block_id) >= 0;
}

/* One maximal segment of an item's runs [k, end): the runs that belong to the same
 * direct child container of cid (or to none: plain text, *seg_cont = -1). A run
 * that leaves the flow carries no container annotation, and it belongs to the
 * segment around it rather than cutting it: an sr-only label inside a nested row's
 * first item split that row into two separate layouts, stacking the logo above
 * lobste.rs' nav. Returns the index one past the segment. */
size_t item_segment_end(const rd_doc *doc, size_t k, size_t end, int cid,
                               int *seg_cont) {
    size_t f = k;
    while (f < end && block_leaves_flow(doc, rd_at(doc, f))) ++f;
    if (f >= end) { *seg_cont = -1; return end; }
    int sc = child_cont_at_level(doc, rd_at(doc, f), cid);
    size_t e = f + 1;
    while (e < end && (block_leaves_flow(doc, rd_at(doc, e)) ||
                       child_cont_at_level(doc, rd_at(doc, e), cid) == sc))
        ++e;
    *seg_cont = sc;
    return e;
}

/* Max-content width of an item that holds nested containers, through its wrappers: the
 * WIDEST of its segments (item_segment_end), each a block of its own stacked in the item.
 * Measuring only the first one sized Facebook's login column by its heading's 180px while
 * the form below it is 546px wide. Bounded by the nesting depth like nested_cont_basis. */
double item_segments_basis(cairo_t *cr, const browser_window *w,
                                  const ui_theme *th, const rd_doc *doc,
                                  size_t b0, size_t b1, int cid, int item_box,
                                  int outer_box, double content_w, int depth, int cyclic) {
    double best = 0.0, line = 0.0;   /* line: consecutive inline-level atoms share it */
    int own = (item_box >= 0) ? item_box : outer_box;
    int flow = (own >= 0) ? bt_oof_anchor(doc->boxes, rd_box_count(doc), own) : -1;
    for (size_t k = b0; k < b1; ) {
        /* What hangs from the item out of its flow (a notification dot's ::after) sizes no segment. */
        const rd_block *kb = rd_at(doc, k);
        if (own >= 0 && block_leaves_flow(doc, kb) &&
            bt_oof_anchor(doc->boxes, rd_box_count(doc), kb->block_id) != flow) { ++k; continue; }
        int sc = -1;
        size_t se = item_segment_end(doc, k, b1, cid, &sc);
        if (se <= k) se = k + 1;
        double v = (sc >= 0)
            ? nested_wrap_outer(doc, sc, item_box, outer_box,
                                nested_cont_basis(cr, w, th, doc, k, se, sc, content_w,
                                                  depth, cyclic))
            : measure_inner_w(cr, w, th, doc, k, se, FLEX_MEASURE_W, item_box);
        /* An anonymous inline-block row is inline-level: consecutive ones sit on ONE line
         * and add up (MediaWiki's Read / View source / View history tabs). */
        const pv_cont_def *scd = (sc >= 0) ? rd_cont_at(doc, (size_t)sc) : NULL;
        if (scd != NULL && scd->anon_row) {
            line += v;
            v = line;
        } else {
            line = 0.0;
        }
        if (v > best) best = v;
        k = se;
    }
    return best;
}

/* A flex/grid item's vertical margins: its root box's own (author, else the UA
 * sheet's for its element). An item with no box has no author margin (a margin
 * alone makes a box); the UA margins of the blocks inside it -- its own block's
 * included -- are laid out INSIDE it by the item flow, which is the same space
 * for a box that paints nothing, and the right place for a descendant's. */
static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
                          const rd_block *first, double cb_w, double *mt, double *mb) {
    (void)doc;
    if (ib != NULL) {
        bx_box ua = bx_block_ua_box(0, 0, (bx_ua_tag)ib->ua_tag);
        double fpx = (ib->font_px > 0) ? (double)ib->font_px : th->body_font;
        *mt = (ib->box_mt != PV_LEN_UNSET || ib->box_mt_pct != 0)
              ? bx_lp_px(ib->box_mt, ib->box_mt_pct, cb_w) : ua.margin.top * fpx;
        *mb = (ib->box_mb != PV_LEN_UNSET || ib->box_mb_pct != 0)
              ? bx_lp_px(ib->box_mb, ib->box_mb_pct, cb_w) : ua.margin.bottom * fpx;
    } else {
        (void)th; (void)first; (void)cb_w;
        *mt = 0.0;
        *mb = 0.0;
    }
}

static double box_inner_h(const pv_box_def *cbd, double content_w);

/* A flex/grid container's definite inner (content-box) height: a declared
 * height, or a min-height floor, of its OWN box. A borrowed enclosing box (a
 * container with no decoration of its own) is some ancestor's, and its height is
 * not this container's. 0 = indefinite. */
static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w) {
    return box_inner_h((cdv->box_id >= 0 && cdv->box_own)
                       ? rd_box_at(doc, (size_t)cdv->box_id) : NULL, content_w);
}

/* The same of the container being laid out, whose content width is known: with no height, its aspect-ratio
 * gives one (Sizing 4 5.1), which its alignment shares out like a declared one. */
static double laid_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w) {
    double h = container_inner_h(doc, cdv, content_w);
    const pv_box_def *d = (cdv->box_id >= 0 && cdv->box_own) ? rd_box_at(doc, (size_t)cdv->box_id) : NULL;
    if (d == NULL || d->aspect_num <= 0 || d->aspect_den <= 0 || d->box_h > 0 || d->box_h_set) return h;
    double ex = 0.0, ey = 0.0, k = (double)d->aspect_den / (double)d->aspect_num;
    if (d->box_sizing == CSS_BOXS_BORDER) {
        ex = box_pad_px(d->pad_l, d->pad_l_pct, content_w) + box_pad_px(d->pad_r, d->pad_r_pct, content_w)
           + box_edge_px(d->bord_lw) + box_edge_px(d->bord_rw);
        ey = box_pad_px(d->pad_t, d->pad_t_pct, content_w) + box_pad_px(d->pad_b, d->pad_b_pct, content_w)
           + box_edge_px(d->bord_tw) + box_edge_px(d->bord_bw);
    }
    return fmax(h, (content_w + ex) * k - ey);
}

/* The content height the container's own box holds its content to: the declared one, or the
 * max-height that content passes; 0 = none. */
static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w, double natural) {
    const pv_box_def *d = (cdv->box_id >= 0 && cdv->box_own) ? rd_box_at(doc, (size_t)cdv->box_id) : NULL;
    if (d == NULL) return 0.0;
    if (d->box_h > 0) return box_inner_h(d, content_w);
    if (d->box_max_h <= 0 || d->box_h_set) return 0.0;
    double pt = box_pad_px(d->pad_t, d->pad_t_pct, content_w), pb = box_pad_px(d->pad_b, d->pad_b_pct, content_w);
    double bt = box_edge_px(d->bord_tw), bb = box_edge_px(d->bord_bw);
    double most = bx_border_box_h((double)d->box_max_h, d->box_sizing == CSS_BOXS_BORDER, pt, pb, bt, bb)
                - pt - pb - bt - bb;
    return (most > 0.0 && natural > most) ? most : 0.0;
}

/* What fit_container needs of an item: its main-axis sizes as border-box heights. */
static void grow_item_sizes(rc_grow_item *gi, const pv_box_def *d, double edge, double H, int basis) {
    int bb = d != NULL && d->box_sizing == CSS_BOXS_BORDER;
    gi->edge = edge;
    gi->basis = gi->min = -1.0;
    if (basis >= 0) gi->basis = (double)basis;
    else if (basis <= -1000000 && basis > -2000000) gi->basis = H * (double)(-basis - 1000000) / 1000.0;
    if (gi->basis >= 0.0 && !bb) gi->basis += edge;
    if (d == NULL) return;
    if (d->box_min_h_set || d->box_min_h > 0) gi->min = (double)d->box_min_h + (bb ? 0.0 : edge);
    if (d->box_max_h > 0 || d->box_max_h_zero) gi->max = fmax((double)d->box_max_h + (bb ? 0.0 : edge), 0.01);
    gi->clips = d->overflow_y > CSS_OF_VISIBLE || d->overflow_x > CSS_OF_VISIBLE;
    gi->scrolls = iscroll_container(d);
}

/* The definite content height box cbd declares (height, floored by min-height); 0 = indefinite. */
static double box_inner_h(const pv_box_def *cbd, double content_w) {
    if (cbd == NULL) return 0.0;
    double inner_h = 0.0;
    int bb = (cbd->box_sizing == CSS_BOXS_BORDER);
    double cpt = box_pad_px(cbd->pad_t, cbd->pad_t_pct, content_w);
    double cpb = box_pad_px(cbd->pad_b, cbd->pad_b_pct, content_w);
    double cbt = box_edge_px(cbd->bord_tw), cbb = box_edge_px(cbd->bord_bw);
    double edges = cpt + cpb + cbt + cbb;
    if (cbd->box_h > 0 || cbd->box_h_set)
        inner_h = bx_border_box_h((double)cbd->box_h, bb, cpt, cpb, cbt, cbb) - edges;
    if (cbd->box_min_h > 0) {
        double mn = bx_border_box_h((double)cbd->box_min_h, bb, cpt, cpb, cbt, cbb) - edges;
        if (mn > inner_h) inner_h = mn;
    }
    return (inner_h > 0.0) ? inner_h : 0.0;
}

/* A float whose founder box is float_box starts a band inside a flex/grid item
 * only when the founder lives INSIDE the item: not the item itself (`float` does
 * not apply to a flex item, Flexbox 3), and not an ancestor of the container --
 * a container laid out inside a float column carries that float's id on every
 * run, and re-banding it recursed without end. A founder without a box cannot
 * be placed and stays in flow (fail-safe: the old behaviour). */
static int float_inside_item(const rd_doc *doc, int float_box, int item_box, int cont_box) {
    if (float_box < 0 || (size_t)float_box >= rd_box_count(doc)) return 0;
    if (float_box == item_box) return 0;
    if (cont_box >= 0 && box_under(doc, cont_box, float_box)) return 0;
    return 1;
}

/* The next item of container cid at or after *k in [*k, end): returns 1 with [*k, *e) its
 * runs, 0 when none is left. Same grouping as layout_container: runs sharing an item
 * ordinal are one item, an out-of-flow run forms none and rides with the item before it. */
int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e) {
    size_t s0 = *k;
    while (s0 < end && block_leaves_flow(doc, rd_at(doc, s0))) ++s0;
    if (s0 >= end) return 0;
    int it = item_at_level(doc, rd_at(doc, s0), cid);
    size_t x = s0 + 1;
    while (x < end) {
        if (block_leaves_flow(doc, rd_at(doc, x))) { ++x; continue; }
        if (it < 0 || item_at_level(doc, rd_at(doc, x), cid) != it) break;
        ++x;
    }
    *k = s0; *e = x;
    return 1;
}

/* The row/column/colspan page_view stamped on the cell that starts at run k (-1 = not
 * stamped). A cell that is itself a container carries them on its descriptor. */
static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span) {
    const rd_block *bk = rd_at(doc, k);
    int nbc = child_cont_at_level(doc, bk, cid);
    const pv_cont_def *ncd = (nbc >= 0) ? rd_cont_at(doc, (size_t)nbc) : NULL;
    if (ncd != NULL) {
        *row = ncd->item_row_start; *col = ncd->item_col_start; *span = ncd->item_col_span;
    } else {
        *row = bk->grid_row_start; *col = bk->grid_col_start; *span = bk->grid_span;
    }
    if (*span < 1) *span = 1;
}

/* The declared width of a cell's box in solver terms: px of its margin box, or per-mille of the
 * table. Returns 1 when it is a px width. */
static int cell_declared(const rd_doc *doc, const item_sides *sd, tl_cell *cell) {
    const pv_box_def *bd = (sd->box >= 0) ? rd_box_at(doc, (size_t)sd->box) : NULL;
    cell->decl_w = -1.0;
    if (bd == NULL) return 0;
    /* A px width only: a percentage of a width still being solved is auto. */
    double dw = def_declared_width(bd, 0.0);
    if (dw > 0.0) {
        cell->decl_w = dw + ((bd->box_sizing == CSS_BOXS_BORDER) ? 0.0 : sd->pl + sd->pr + sd->bl + sd->br)
                     + sd->ml + sd->mr;
        return 1;
    }
    if (bd->box_w_pct > 0) cell->pct = bd->box_w_pct;       /* a share of the table (width: N%) */
    return 0;
}

/* `table-layout: fixed`: the columns of a sized table from its first row, no cell measured. */
static double table_solve_fixed(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                const rd_doc *doc, size_t b0, size_t b1, int cid, int item_cbox,
                                double avail, double table_w, size_t ncols, double gap, double *out) {
    tl_cell cells[TL_MAX_COLS];
    size_t n = 0;
    int first = -2, next = 0;
    for (size_t k = b0, e = b0; n < TL_MAX_COLS && cont_next_item(doc, cid, b1, &k, &e); k = e) {
        if (item_at_level(doc, rd_at(doc, k), cid) < 0) continue;
        int row, col, span;
        table_item_slot(doc, k, cid, &row, &col, &span);
        if (first == -2) first = row;
        if (col < 0) col = next;
        if (row != first || (size_t)col >= ncols) break;
        next = col + span;
        item_sides sd = item_sides_at_level(cr, w, th, doc, k, e, cid, item_cbox, avail);
        cells[n] = (tl_cell){ .col = col, .span = span };
        if (!cell_declared(doc, &sd, &cells[n]) && cells[n].pct > 0) {
            const pv_box_def *bd = rd_box_at(doc, (size_t)sd.box);
            cells[n].decl_w = (table_w - gap * (double)(ncols - 1)) * (double)cells[n].pct / 1000.0 +
                ((bd->box_sizing == CSS_BOXS_BORDER) ? 0.0 : sd.pl + sd.pr + sd.bl + sd.br);
        }
        ++n;
    }
    return tl_columns_fixed(cells, n, ncols, gap, table_w, out);
}

/* Measures every cell of table cid (runs [b0, b1)) and solves its columns (spec/
 * table_layout.md). With out != NULL writes the used column widths for a table laid out in
 * `avail` px with declared width table_w (< 0 = auto) and returns the table's width; with
 * out == NULL only the intrinsic widths are wanted (min_out/max_out). item_cbox bounds each
 * cell's box walk. A nested table contributes its own intrinsic widths (bounded depth). */
double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
                          const rd_doc *doc, size_t b0, size_t b1, int cid, int item_cbox,
                          double avail, double table_w, double *out,
                          double *min_out, double *max_out, int depth) {
    if (min_out != NULL) *min_out = 0.0;
    if (max_out != NULL) *max_out = 0.0;
    const pv_cont_def *cd = rd_cont_at(doc, (size_t)cid);
    if (cd == NULL) return 0.0;
    size_t ncols = (cd->cols > 0) ? (size_t)cd->cols : 1;
    if (ncols > TL_MAX_COLS) ncols = TL_MAX_COLS;
    if (cd->is_table == PV_TABLE_FIXED && table_w >= 0.0 && out != NULL && min_out == NULL && max_out == NULL)
        return table_solve_fixed(cr, w, th, doc, b0, b1, cid, item_cbox, avail, table_w, ncols,
                                 (cd->gap > 0) ? (double)cd->gap : 0.0, out);
    size_t n = 0;
    for (size_t k = b0, e = b0; cont_next_item(doc, cid, b1, &k, &e); k = e)
        if (item_at_level(doc, rd_at(doc, k), cid) >= 0) ++n;
    tl_cell *cells = (n > 0) ? calloc(n, sizeof *cells) : NULL;
    if (n > 0 && cells == NULL) return 0.0;
    double gap = (cd->gap > 0) ? (double)cd->gap : 0.0;
    size_t filled = 0;
    /* Measuring a cell flows its text, and min-content is a second flow of the same text.
     * Pass 0 measures max-content only (min = max); the minima are measured in pass 1 ONLY
     * when they can change the answer: the caller asked for them, the table does not fit
     * at max-content, a column is a percentage, or a cell is declared narrower than its
     * content. A table that fits -- most of them -- costs one flow per cell, as before. */
    int want_min = (min_out != NULL);
    for (int pass = 0; pass < 2; ++pass) {
        if (pass == 1 && !want_min) break;
        size_t i = 0;
        int seq_col = 0;
        for (size_t k = b0, e = b0; i < n && cont_next_item(doc, cid, b1, &k, &e); k = e) {
            /* A run that is not a cell of this table (the range may span the whole document). */
            if (item_at_level(doc, rd_at(doc, k), cid) < 0) continue;
            item_sides sd = item_sides_at_level(cr, w, th, doc, k, e, cid, item_cbox, avail);
            double inner = sd.pl + sd.pr + sd.bl + sd.br;
            double outer = inner + sd.ml + sd.mr;
            int child = child_cont_at_level(doc, rd_at(doc, k), cid);
            const pv_cont_def *ccd = (child >= 0) ? rd_cont_at(doc, (size_t)child) : NULL;
            int nested_table = (ccd != NULL && ccd->is_table && depth < PV_CONT_DEPTH);
            if (pass == 1) {
                double mn = 0.0;
                if (nested_table)
                    (void)table_solve(cr, w, th, doc, k, e, child, sd.box, avail, -1.0, NULL,
                                      &mn, NULL, depth + 1);
                else if (ccd != NULL)
                    mn = box_min_content_w(cr, w, th, doc, k, e, sd.box, avail);
                else
                    mn = measure_cell_w(cr, w, th, doc, k, e, 1.0, sd.box);
                if (mn + outer < cells[i].max_w) cells[i].min_w = mn + outer;
                ++i;
                continue;
            }
            int row, col, span;
            table_item_slot(doc, k, cid, &row, &col, &span);
            if (col < 0) {                       /* unstamped: cells fill the row in order */
                if (seq_col + span > (int)ncols) seq_col = 0;
                col = seq_col;
                seq_col += span;
            }
            double mx = 0.0;
            if (nested_table)
                (void)table_solve(cr, w, th, doc, k, e, child, sd.box, avail, -1.0, NULL,
                                  NULL, &mx, depth + 1);
            else if (ccd != NULL)
                mx = nested_cont_basis(cr, w, th, doc, k, e, child, avail, depth + 1, 1);
            else
                mx = measure_cell_w(cr, w, th, doc, k, e, FLEX_MEASURE_W, sd.box);
            cells[i].col = col;
            cells[i].span = span;
            cells[i].max_w = mx + outer;
            cells[i].min_w = cells[i].max_w;
            if (cell_declared(doc, &sd, &cells[i])) {
                if (cells[i].decl_w < cells[i].max_w) want_min = 1;
            } else if (cells[i].pct > 0 && table_w >= 0.0) {
                want_min = 1;
            }
            ++i;
        }
        filled = i;
        if (pass == 0 && out != NULL && !want_min) {
            double smax = 0.0;
            tl_intrinsic(cells, filled, ncols, gap, NULL, &smax);
            if (smax > ((table_w >= 0.0) ? table_w : avail) + 0.01) want_min = 1;
        }
    }
    double total = 0.0;
    if (out != NULL) total = tl_columns(cells, filled, ncols, gap, avail, table_w, out);
    if (min_out != NULL || max_out != NULL)
        tl_intrinsic(cells, filled, ncols, gap, min_out, max_out);
    /* The edge spacing layout_table insets the grid by is part of the table's width. */
    if (min_out != NULL) *min_out += 2.0 * gap;
    if (max_out != NULL) *max_out += 2.0 * gap;
    free(cells);
    return total;
}

/* Cell item [b0, b1) of a table whose row (or row group) has a box: the item's root box is the row's,
 * shared with its other cells, and the cell's own box is inside it. Every box down to the cell's fills
 * the row (CSS 2.1 17.5.3), only the content moved by dy. boxes are the ones opened in the item. */
static void cell_fills_row(rc_layout *L, const rd_doc *doc, const size_t *gstart, size_t j, size_t g,
                           int root, size_t box0, size_t nbox, double h, double dy) {
    for (unsigned depth = 0; depth < BT_MAX_DEPTH && root >= 0; ++depth) {
        int shared = (j > 0 && box_path_has(doc, rd_at(doc, gstart[j - 1])->block_id, root)) ||
                     (j + 1 < g && box_path_has(doc, rd_at(doc, gstart[j + 1])->block_id, root));
        if (!shared) return;
        int inner = -1;
        for (size_t bi = box0; bi < box0 + nbox && bi < L->nbox; ++bi) {
            const pv_box_def *d = (L->boxes[bi].block_id >= 0) ? rd_box_at(doc, (size_t)L->boxes[bi].block_id) : NULL;
            if (d == NULL || d->parent_id != root || d->position == BT_POS_ABSOLUTE ||
                d->position == BT_POS_FIXED) continue;
            inner = L->boxes[bi].block_id;
            L->boxes[bi].top -= dy;
            if (L->boxes[bi].h < h) L->boxes[bi].h = h;
            break;
        }
        root = inner;
    }
}

/* Lays out a table: solves its columns ONCE over every cell, then hands its rows to the
 * grid engine in chunks that fit it (BT_MAX_CHILDREN items), each with the same tracks. A
 * table used to degrade to plain flow past 128 cells -- any real listing -- and to an equal
 * split whenever a cell spanned columns. */
/* One declared size of box d as an outer size: its edges when the author sized the content box. */
static bt_size outer_size(const pv_box_def *d, int px, int pm, double edges, double margins) {
    double add = margins + (d->box_sizing == CSS_BOXS_BORDER ? 0.0 : edges);
    return (bt_size){ .set = px > 0 || pm != 0, .px = (double)px + add, .pm = pm };
}

/* What the item [b0, b1) of grid cid declares about its own width, for bt_layout. */
static void grid_item_sizes(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                            size_t b0, size_t b1, int cid, int cbox, double content_w, int mauto, bt_node *kid) {
    item_sides sd = item_sides_at_level(cr, w, th, doc, b0, b1, cid, cbox, content_w);
    const pv_box_def *d = (sd.box >= 0) ? rd_box_at(doc, (size_t)sd.box) : NULL;
    if (d == NULL || rd_at(doc, b0)->own_box_id == sd.box) return;   /* a replaced element sizes itself */
    double edges = sd.pl + sd.pr + sd.bl + sd.br, margins = sd.ml + sd.mr;
    if (!d->box_w_intrinsic) kid->size = outer_size(d, d->box_w, d->box_w_pct, edges, margins);
    kid->size_max = outer_size(d, d->box_mw, d->box_mw_pct, edges, margins);
    kid->size_min = outer_size(d, d->box_min_w, d->box_min_w_pct, edges, margins);
    kid->mauto = ((mauto & PV_MAUTO_LEFT) ? BT_MAUTO_LEFT : 0) | ((mauto & PV_MAUTO_RIGHT) ? BT_MAUTO_RIGHT : 0);
    if (!kid->size.set && kid->fit_w <= 0.0 && (kid->mauto != 0 || d->box_w_intrinsic))
        kid->fit_w = item_max_contribution(cr, w, th, doc, b0, b1, cid, cbox, content_w, 0);
}

/* The integer tracks of table ctx->cid laid out in content_w px (table_w >= 0: the author sized it), into
 * ctx->track; returns their sum. The pass remembers them: the box that asked its width and the table
 * laid out inside it solve the cells once. */
static double table_tracks(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, const rd_doc *doc,
                           int item_cbox, double content_w, double table_w, rc_table_ctx *ctx) {
    int sized = (table_w >= 0.0);
    int hit = -1;
    for (unsigned q = 0; L != NULL && q < RC_TABLE_SOLVED_N; ++q)
        if (L->tbl_ok[q] && L->tbl_solved[q].ctx.cid == ctx->cid &&
            L->tbl_solved[q].sized == sized && fabs(L->tbl_solved[q].w - content_w) < 0.01 &&
            L->tbl_solved[q].ctx.ncols == ctx->ncols) { hit = (int)q; break; }
    if (hit >= 0) {
        memcpy(ctx->track, L->tbl_solved[hit].ctx.track, sizeof ctx->track);
    } else {
        double colw[TL_MAX_COLS];
        for (size_t t = 0; t < TL_MAX_COLS; ++t) colw[t] = 0.0;
        /* Over every run of the document: the cells of this table wherever its segments are. */
        (void)table_solve(cr, w, th, doc, 0, rd_count(doc), ctx->cid, item_cbox, content_w, table_w,
                          colw, NULL, NULL, 0);
        /* Integer tracks. A sized table keeps its exact total (running rounding); an auto
         * one rounds every column UP, since a track half a pixel short wraps its widest cell. */
        double acc = 0.0;
        int placed = 0;
        for (size_t t = 0; t < ctx->ncols; ++t) {
            int px;
            if (sized) {
                acc += colw[t];
                px = (acc < (double)FC_TABLE_TRACK_MAX_PX * TL_MAX_COLS)
                     ? (int)floor(acc + 0.5) - placed : FC_TABLE_TRACK_MAX_PX;
            } else {
                px = (colw[t] < (double)FC_TABLE_TRACK_MAX_PX) ? (int)ceil(colw[t] - 0.001)
                                                              : FC_TABLE_TRACK_MAX_PX;
            }
            if (px < 1) px = 1;
            if (px > FC_TABLE_TRACK_MAX_PX) px = FC_TABLE_TRACK_MAX_PX;   /* int sums stay in range */
            placed += px;
            ctx->track[t] = px;
        }
        if (L != NULL) {
            unsigned slot = L->tbl_solved_next++ % RC_TABLE_SOLVED_N;
            L->tbl_solved[slot].ctx = *ctx;
            L->tbl_solved[slot].w = content_w;
            L->tbl_solved[slot].sized = sized;
            L->tbl_ok[slot] = 1;
        }
    }
    double sum = 0.0;
    for (size_t t = 0; t < ctx->ncols; ++t) sum += (double)ctx->track[t];
    return sum;
}

double table_grown_w(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, const rd_doc *doc,
                     int box, double ctx_w) {
    const pv_box_def *d = (box >= 0) ? rd_box_at(doc, (size_t)box) : NULL;
    if (d == NULL || cr == NULL || d->node_id == DOM_NODE_NONE || d->display == CSS_DISP_BLOCK) return 0.0;
    double decl = def_declared_width(d, ctx_w);
    if (decl <= 0.0) return 0.0;
    size_t nc = rd_cont_count(doc), c = 0;
    const pv_cont_def *cd = NULL;
    for (; c < nc; ++c) {
        cd = rd_cont_at(doc, c);
        if (cd != NULL && cd->is_table && cd->node_id == d->node_id) break;
    }
    if (c == nc || cd->is_table == PV_TABLE_FIXED) return 0.0;
    double bl = box_edge_px(d->bord_lw), br = box_edge_px(d->bord_rw);
    double gap = (cd->gap > 0) ? (double)cd->gap : 0.0;
    double inner = bx_border_span(decl, d->box_sizing == CSS_BOXS_BORDER, box_pad_px(d->pad_l, d->pad_l_pct, ctx_w),
                                  box_pad_px(d->pad_r, d->pad_r_pct, ctx_w), bl, br) - bl - br - 2.0 * gap;
    if (inner < 1.0) inner = 1.0;
    rc_table_ctx ctx;
    memset(&ctx, 0, sizeof ctx);
    ctx.cid = (int)c;
    ctx.ncols = (cd->cols > 0) ? (size_t)cd->cols : 1;
    if (ctx.ncols > TL_MAX_COLS) ctx.ncols = TL_MAX_COLS;
    double sum = table_tracks(cr, w, th, L, doc, (cd->box_id >= 0) ? cd->box_id : box, inner, inner, &ctx)
               + gap * (double)(ctx.ncols - 1);
    return (sum > inner + 0.5) ? sum + 2.0 * gap : 0.0;
}

static void layout_table(cairo_t *cr, const browser_window *w, rc_layout *L,
                         rc_state *s, const ui_theme *th, double origin_x, double content_w,
                         const rd_doc *doc, size_t start, size_t end, int cid,
                         const pv_cont_def *cd) {
    rc_table_ctx ctx;
    memset(&ctx, 0, sizeof ctx);
    ctx.cid = cid;
    ctx.ncols = (cd->cols > 0) ? (size_t)cd->cols : 1;
    if (ctx.ncols > TL_MAX_COLS) ctx.ncols = TL_MAX_COLS;
    int item_cbox = cont_bound_box(doc, cd, start, end);
    /* border-spacing also separates the cells from the table's edges (CSS 2.1 17.6.1):
     * the grid is inset by it on all four sides. */
    double edge = (cd->gap > 0) ? (double)cd->gap : 0.0;
    if (edge > 0.0 && content_w > 2.0 * edge) {
        flush_line(L, s, th);
        s->pending_gap += edge;
        origin_x += edge;
        content_w -= 2.0 * edge;
    } else {
        edge = 0.0;
    }

    /* The table's own box, when it has one, says whether the author sized the table: then
     * the box is already that wide and the columns fill it. */
    double table_w = -1.0;
    if (cd->node_id != DOM_NODE_NONE) {
        size_t nb = rd_box_count(doc);
        for (size_t b = 0; b < nb; ++b) {
            const pv_box_def *bd = rd_box_at(doc, b);
            if (bd == NULL || bd->node_id != cd->node_id) continue;
            if (def_declared_width(bd, content_w) > 0.0) table_w = content_w;
            ctx.fill_h = box_inner_h(bd, content_w) - 2.0 * edge;
            break;
        }
    }
    (void)table_tracks(cr, w, th, L, doc, item_cbox, content_w, table_w, &ctx);

    const rc_table_ctx *saved = L->tbl;
    L->tbl = &ctx;
    size_t chunk_start = start, row_start = start;
    size_t count = 0, before_row = 0;
    int prev_row = -2, chunk_row = -1, row_start_row = -1;
    int seq_row = -1, seq_col = 0;
    for (size_t k = start, e = start; cont_next_item(doc, cid, end, &k, &e); k = e) {
        int row, col, span;
        table_item_slot(doc, k, cid, &row, &col, &span);
        if (row < 0) {                       /* unstamped: rows fill in document order */
            if (seq_row < 0 || seq_col + span > (int)ctx.ncols) { ++seq_row; seq_col = 0; }
            seq_col += span;
            row = seq_row;
        }
        if (getenv("FREEDOM_MEASURE_DEBUG") != NULL)
            fprintf(stderr, "[table] cid=%d run=%zu..%zu row=%d col=%d span=%d\n",
                    cid, k, e, row, col, span);
        if (row != prev_row) {
            row_start = k; before_row = count; row_start_row = row;
            if (chunk_row < 0) chunk_row = row;
            prev_row = row;
        }
        if (count >= BT_MAX_CHILDREN - 1u ||
            row - chunk_row >= (int)BT_MAX_CHILDREN - 1) {
            /* Close the chunk at the last row boundary; a single row too long for the
             * engine is cut where it stands. */
            size_t cut = (row_start > chunk_start) ? row_start : k;
            ctx.fill_h = 0.0;   /* more rows than one grid holds: no chunk knows the others' heights */
            ctx.row_base = chunk_row;
            layout_container(cr, w, L, s, th, origin_x, content_w, doc, chunk_start, cut, cid);
            count = (cut == row_start) ? count - before_row : 0;
            chunk_start = cut;
            chunk_row = (cut == row_start) ? row_start_row : row;
            row_start = cut; before_row = 0;
        }
        ++count;
    }
    if (chunk_start < end) {
        ctx.row_base = (chunk_row >= 0) ? chunk_row : 0;
        layout_container(cr, w, L, s, th, origin_x, content_w, doc, chunk_start, end, cid);
    }
    s->cur_top += edge;
    L->tbl = saved;
}

void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                             rc_state *s, const ui_theme *th,
                             double origin_x, double content_w,
                             const rd_doc *doc, size_t start, size_t end, int cid) {
    size_t nruns = end - start;
    if (getenv("FREEDOM_MEASURE_DEBUG") != NULL)
        fprintf(stderr, "[cont] cid=%d origin_x=%.1f content_w=%.1f start=%zu end=%zu\n",
                cid, origin_x, content_w, start, end);
    const rd_block *head = rd_at(doc, start);
    pv_cont_def cdv;
    {
        const pv_cont_def *t = (cid >= 0) ? rd_cont_at(doc, (size_t)cid) : NULL;
        if (t != NULL) {
            cdv = *t;
        } else {
            memset(&cdv, 0, sizeof cdv);
            cdv.parent_id = -1; cdv.parent_item = -1;
            cdv.display = head->cont_display;
            cdv.gap = head->cont_gap;
            cdv.justify = head->cont_justify;
            cdv.cols = head->cont_cols;
            cdv.rows = head->cont_rows;
            cdv.direction = head->flex_direction;
            cdv.wrap = head->cont_wrap;
            cdv.row_gap = head->cont_row_gap;
            cdv.align_items = head->cont_align_items;
            cdv.box_id = head->cont_box_id;
            for (int gk = 0; gk < PV_GRID_TRACKS; ++gk)
                cdv.col_w[gk] = head->cont_col_w[gk];
        }
    }
    int is_grid = (cdv.display == BX_DISPLAY_GRID);
    int tbl_chunk = (L->tbl != NULL && L->tbl->cid == cid);
    if (is_grid && cdv.is_table && cid >= 0 && !tbl_chunk && nruns > 0) {
        layout_table(cr, w, L, s, th, origin_x, content_w, doc, start, end, cid, &cdv);
        return;
    }

    /* A table's grid is SYNTHESISED, so page_view stamps no container box on its cell
     * runs. Left unbounded, each cell's item-box walk reaches the outermost box and
     * the cell adopts it -- every row inheriting the <body> box's padding, which made
     * a data table about twice as tall as Firefox's. The box every cell shares IS the
     * table's enclosing box, so use it as the bound. Only tables take this path, so
     * every author flex/grid container keeps its existing item boxes. */
    int item_cbox = cdv.box_id;
    /* Any container without a stamped box, not only a synthesised table: with no
     * bound, the item-box walk climbs to the ROOT and <html> becomes "the item's
     * box" -- re-opened inside every card with its min-height:100vh (1080px
     * columns on huggingface/github). The box all the container's runs share is
     * the context the container sits in. */
    if (item_cbox < 0 && end > start) {
        if (cdv.is_table)
            item_cbox = table_outer_box(doc, &cdv, start, end);
        else
            item_cbox = deepest_open_on_path(s, doc, rd_at(doc, start)->block_id);
    }

    /* Group consecutive runs into ITEMS by cont_item: inline fragments of one
     * direct child of the container share an ordinal and flow together in one
     * cell ("the <a>free</a> web" is ONE item, not three columns). A run without
     * an ordinal (-1: synthesized runs, old wire) is its own item — collected
     * table cells carry one ordinal per cell, so cells never merge. */
    size_t gstart[BT_MAX_CHILDREN + 1];
    size_t g = 0;
    int grp_overflow = 0;
    {
        int prev_item = -1;
        int have_prev = 0;
        for (size_t k = start; k < end; ++k) {
            const rd_block *bk = rd_at(doc, k);
            /* An out-of-flow run (absolute/fixed subtree) is invisible to the
             * row (CSS 2.1 9.7): it forms no item, takes no space and flows no
             * text -- Stage 2 positions it separately. Skipping (not grouping)
             * is what keeps a badge inside one item from splitting the row
             * into one line per item. Its static position is recorded here at
             * the row top, exactly as the flat flow would before anything
             * flows (first fragment wins, same guard). Anchorless (box budget
             * exhausted) stays grouped: fail-open, see block_leaves_flow. */
            if (block_leaves_flow(doc, bk)) {
                int oroot = bt_oof_root(doc->boxes, rd_box_count(doc),
                                        bk->block_id);
                size_t sbid = (size_t)oroot;
                /* One that sits INSIDE an item has that item's flow for a static position
                 * (recorded below, when the item is laid out), not the container's. */
                const pv_box_def *od = rd_box_at(doc, sbid);
                /* A child of a flex container is placed as its sole item once the
                 * container's box is known (Flexbox 4.1, docflow), not at this row's top. */
                int flex_child = od != NULL && flex_container_of(doc, od->parent_id) != NULL;
                if (sbid < BT_MAX_POSITIONED && !L->oof_static_set[sbid] && !flex_child &&
                    (od == NULL || !box_inside_item(doc, od->parent_id, item_cbox))) {
                    double ox, oy;
                    oof_static_xy(doc, s, th, content_w, od, &ox, &oy);
                    oof_static_note(L, sbid, ox, oy);
                }
                continue;
            }
            /* The ordinal is taken AT THIS LEVEL: a run inside a nested container
             * reports the nested container's own item slot in cid, so every run of
             * that container collapses into ONE item of this one. */
            int it = item_at_level(doc, bk, cid);
            if (!have_prev || it < 0 || it != prev_item) {
                if (g >= BT_MAX_CHILDREN) { grp_overflow = 1; break; }
                gstart[g++] = k;
            }
            prev_item = it;
            have_prev = 1;
        }
        gstart[g] = end;
    }
    /* repeat(auto-fill, minmax(min, max)) (spec/css.md 2026-10-09): cdv.cols
     * carries -min_px (never 0 here) and cdv.col_w[0] the single pattern track.
     * The count fits min-wide tracks into this container's own content width;
     * the pattern repeats over the carried slots (past PV_GRID_TRACKS, auto is
     * an equal share -- exact for the dominant 1fr pattern). cdv.cols comes
     * from the confined worker over IPC, so the minimum is range-checked
     * (long long: negating INT_MIN is well-defined) and the count re-clamped
     * to BT_MAX_CHILDREN like every other path below. */
    size_t ncols;
    if (is_grid && cdv.cols < 0) {
        long long m = (long long)cdv.cols;
        double minw = (m < 0 && m > -1000000LL) ? (double)(-m) : 1.0;
        double agap = (cdv.gap >= 0) ? (double)cdv.gap : 0.0;
        ncols = fx_autofill_count(content_w, agap, minw);
        if (ncols > BT_MAX_CHILDREN) ncols = BT_MAX_CHILDREN;
        {
            size_t lim = (ncols < (size_t)PV_GRID_TRACKS) ? ncols
                                                         : (size_t)PV_GRID_TRACKS;
            for (size_t t = 1; t < lim; ++t) {
                cdv.col_w[t] = cdv.col_w[0];
                cdv.col_min[t] = cdv.col_min[0];
            }
            cdv.cols = (int)ncols;
        }
    } else {
        ncols = is_grid ? (size_t)fx_grid_column_count(cdv.grid_flow, cdv.cols, cdv.rows, g)
                        : g;
    }
    if (ncols < 1) ncols = 1;

    if (nruns == 0 || grp_overflow || ncols > BT_MAX_CHILDREN) {
        /* Too many items for the grid engine: degrade to plain flow, but honor each
         * run's block_break so a table that overflows the engine still lays out one
         * ROW per line (page_view marks the first cell of every <tr>) instead of one
         * continuous blob. This is the Hacker News case (>128 cells). */
        for (size_t k = start; k < end; ++k) {
            const rd_block *bk = rd_at(doc, k);
            if (bk->block_break) flush_line(L, s, th);
            s->bg_rgb = (!w->force_theme) ? bk->bg_rgb : -1;
            s->bg_inline = bk->bg_inline;
            flow_nested_block(cr, w, L, s, th, doc, k, end, content_w);
        }
        return;
    }

    /* A flex COLUMN goes through the same per-item flow as a row (each item's own
     * box, the boxes nested in it, nested containers, heights); only the placement
     * differs: items stack on the vertical main axis (fx_column_place) and align on
     * the horizontal cross axis (fx_cross_offset). spec/flex_layout.md, tanda 40. */
    int is_col = !is_grid && (cdv.direction == CSS_FD_COLUMN ||
                              cdv.direction == CSS_FD_COLUMN_REVERSE);
    /* A column whose own box grows later (a `flex-grow` child of a column that flows as
     * block) only learns its free space when its parent closes: record where its
     * justify-content puts the content, so that space is spent the way it says
     * (Facebook's login card sat at the top of a 590px centring column). */
    if (is_col && cdv.box_id >= 0 && cdv.box_own &&
        (cdv.justify == FX_JUSTIFY_CENTER || cdv.justify == FX_JUSTIFY_END) &&
        laid_inner_h(doc, &cdv, content_w) <= 0.0) {
        for (int d = s->box_depth - 1; d >= 0; --d) {
            if (s->box_stack[d].block_id != cdv.box_id) continue;
            if (s->box_stack[d].box_idx < L->nbox)
                L->boxes[s->box_stack[d].box_idx].col_justify =
                    (cdv.justify == FX_JUSTIFY_CENTER) ? 1 : 2;
            break;
        }
    }

    flush_line(L, s, th);
    double base_top = s->cur_top + s->pending_gap;
    s->pending_gap = 0;

    /* Stage 3: per-item flex. pos_of[j] is the layout slot of document item j —
     * the identity map unless `order` reorders the main axis (stable insertion
     * sort: equal order keeps document order, matching CSS). An item's flex
     * values are read from its first run (fragments share them). */
    /* Every flex container goes through the flex engine. It used to fall back to
     * "g equal columns" unless an item declared a flex property, which made
     * justify-content a no-op (equal columns leave no free space to distribute) and
     * stretched every item to a full share -- a nav bar of three links filled the
     * page instead of shrink-wrapping. Items now take their content size as base
     * (flex_item_basis) and the leftover is justify-content's to place, matching
     * the CSS flex model. */
    int use_flex = !is_grid;
    size_t pos_of[BT_MAX_CHILDREN];
    for (size_t j = 0; j < g; ++j) pos_of[j] = j;
    /* CSS order reorders flex AND grid main-axis items (stable insertion
     * sort: equal order keeps document order). */
    {
        int has_order = 0;
        for (size_t j = 0; j < g; ++j) {
            if (item_order_at(doc, gstart[j], cid) != CSS_LEN_UNSET) { has_order = 1; break; }
        }
        if (has_order) {
            size_t slot[BT_MAX_CHILDREN];
            for (size_t j = 0; j < g; ++j) slot[j] = j;
            for (size_t j = 1; j < g; ++j) {
                size_t it = slot[j];
                int oi_raw = item_order_at(doc, gstart[it], cid);
                int oi = (oi_raw != CSS_LEN_UNSET) ? oi_raw : 0;
                size_t m = j;
                while (m > 0) {
                    int oj_raw = item_order_at(doc, gstart[slot[m - 1]], cid);
                    int oj = (oj_raw != CSS_LEN_UNSET) ? oj_raw : 0;
                    if (oj <= oi) break;
                    slot[m] = slot[m - 1];
                    --m;
                }
                slot[m] = it;
            }
            for (size_t j = 0; j < g; ++j) pos_of[slot[j]] = j;
        }
    }
    bt_node kids[BT_MAX_CHILDREN];
    bt_node root;
    int item_va[BT_MAX_CHILDREN];   /* css_align_kw of a table cell's content; css_valign in an anonymous row */
    memset(item_va, 0, sizeof item_va[0] * g);
    /* root.grid_col_x/_w point here, so they must outlive the block that fills them. */
    double col_x[BT_MAX_CHILDREN], col_w[BT_MAX_CHILDREN];
    memset(&root, 0, sizeof root);
    memset(kids, 0, sizeof kids[0] * g);
    root.gap = cont_gap_px(cr, w, th, doc, &cdv, start);
    root.justify = (fx_justify)cdv.justify;
    root.children = kids;
    root.child_count = g;
    /* row-gap (author `row-gap`, distinct from `gap`/column-gap): applies to both
     * the flex-wrap cross axis and grid row spacing below. Unset (-1) leaves
     * has_row_gap at its zero-init 0, so `gap` keeps serving both axes exactly as
     * before this property existed. */
    if (cdv.row_gap >= 0) {
        root.has_row_gap = 1;
        root.row_gap = (double)cdv.row_gap;
    } else if (cdv.gap == PV_GAP_WORD_SPACE) {
        root.has_row_gap = 1;   /* a word space separates atoms along their line, never two lines */
        root.row_gap = 0.0;
    }
    if (use_flex) {
        /* An item's base size is its content size unless the author sized it
         * (flex_item_basis). That is what makes justify-content mean anything: the
         * line's leftover space is content_w minus the sum of the base sizes. */
        root.display = BX_DISPLAY_FLEX;
        root.wrap = (cdv.wrap == CSS_FW_WRAP || cdv.wrap == CSS_FW_WRAP_REVERSE) ? 1 : 0;
        root.wrap_reverse = (cdv.wrap == CSS_FW_WRAP_REVERSE) ? 1 : 0;
        root.row_reverse = (cdv.direction == CSS_FD_ROW_REVERSE) ? 1 : 0;
        for (size_t j = 0; j < g; ++j) {
            const rd_block *bk = rd_at(doc, gstart[j]);
            bt_node *kid = &kids[pos_of[j]];
            item_sides sd = item_sides_at_level(cr, w, th, doc, gstart[j], gstart[j + 1],
                                                cid, item_cbox, content_w);
            kid->display = BX_DISPLAY_BLOCK;
            /* An item that is a nested container reads its flex props from that
             * container's descriptor (item_*): bk is a run INSIDE the nested
             * container and carries the nested level's item values, not this
             * wrapper's. Without this a Bootstrap `.col{flex:1 0 0%}` that wraps a
             * `.row` never grew -- it froze at the nested content's width. An undeclared
             * value is the property's initial one: the inner item's never stands in. */
            int nb_child = item_child_cont(doc, gstart[j], gstart[j + 1], cid);
            const pv_cont_def *ncd = (nb_child >= 0) ? rd_cont_at(doc, (size_t)nb_child) : NULL;
            int it_grow  = (ncd != NULL) ? ncd->item_grow   : bk->flex_grow;
            int it_shrink= (ncd != NULL) ? ncd->item_shrink : bk->flex_shrink;
            int it_align = (ncd != NULL) ? ncd->item_align_self : bk->flex_align_self;
            if (cdv.anon_row) { item_va[j] = PV_ITEM_VA_OF(it_align); it_align = CSS_AK_UNSET; }
            kid->grow = (it_grow >= 0) ? (double)it_grow / 100.0 : 0.0;
            kid->shrink = (it_shrink >= 0) ? (double)it_shrink / 100.0 : 1.0;
            /* Main-axis auto margins (Flexbox 8.1): `margin-left:auto` pushes the
             * item (and everything after it) to the end of the line. */
            int it_mauto = (ncd != NULL) ? ncd->item_mauto : bk->flex_mauto;
            kid->mauto = ((it_mauto & PV_MAUTO_LEFT) ? BT_MAUTO_LEFT : 0)
                       | ((it_mauto & PV_MAUTO_RIGHT) ? BT_MAUTO_RIGHT : 0);
            if (!cdv.anon_row)
                kid->mauto |= ((it_mauto & PV_MAUTO_TOP) ? BT_MAUTO_TOP : 0)
                            | ((it_mauto & PV_MAUTO_BOTTOM) ? BT_MAUTO_BOTTOM : 0);
            if (nb_child >= 0) {
                /* An explicit item flex-basis/width (col-lg-9's 75%, `.col`'s 0) wins;
                 * otherwise the nested container's OWN max-content width (items+gaps),
                 * never its text flowed end to end. */
                int ib = (ncd != NULL) ? ncd->item_basis : CSS_LEN_UNSET;
                double ib_px = -1.0;
                /* The item's flex-basis is a width only in a row (see flex_item_basis). */
                if (is_col) ib_px = -1.0;
                else if (ib >= 0) ib_px = (double)ib;
                else if (ib <= -1000000 && ib > -2000000)
                    ib_px = content_w * (double)(-ib - 1000000) / 1000.0;
                double b;
                double decl_w = is_col ? item_declared_basis(doc, &sd, content_w)
                                       : item_row_base(doc, &sd, content_w);

                if (ib_px >= 0.0) {
                    b = ib_px + sd.ml + sd.mr;
                } else if (decl_w > 0.0) {
                    /* A definite width on the wrapper IS its flex base size, and it
                     * outranks measuring what the nested container holds. */
                    b = decl_w + sd.ml + sd.mr;
                } else {
                    /* The base is the item's MAX-CONTENT width, and a percentage
                     * inside a max-content measurement is cyclic: it behaves as auto
                     * (CSS Sizing 3 5.2.1) whatever the container's direction. Resolved
                     * against the row instead, a `width:100%` wrapper inside an
                     * auto-width item made that item claim the whole line -- the
                     * left tab group of MediaWiki's toolbar took all the free space
                     * and its `justify-content:end` list landed mid-row. */
                    b = item_segments_basis(cr, w, th, doc, gstart[j], gstart[j + 1],
                                            cid, sd.box, item_cbox, content_w, 0, 1)
                      + sd.pl + sd.pr + sd.bl + sd.br + sd.ml + sd.mr;
                    if (b > content_w) b = content_w;    /* measured: the line is its room; a declared size overflows */
                }
                if (b < item_least_w(&sd)) b = item_least_w(&sd);
                kid->basis = b;
            } else {
                kid->basis = flex_item_basis(cr, w, th, doc, gstart[j], gstart[j + 1],
                                             &sd, content_w, !is_col);
            }
            /* The author's maximum is a bound of the resolution (Flexbox 9.7), never the
             * base: `flex:1 1 0` items share the line whatever their min/max-width. */
            if (!is_col && sd.box >= 0) {
                const pv_box_def *ibd = rd_box_at(doc, (size_t)sd.box);
                if (ibd != NULL && (ibd->box_mw > 0 || ibd->box_mw_pct > 0))
                    kid->max_main = bx_flex_max_clamp(
                        INFINITY, bx_width_cap(ibd->box_mw, ibd->box_mw_pct, content_w),
                        ibd->box_sizing == CSS_BOXS_BORDER,
                        sd.pl + sd.pr + sd.bl + sd.br, sd.ml + sd.mr);
            }
            kid->min_main = flex_item_min_main(cr, w, th, doc, gstart[j],
                                               gstart[j + 1], &sd, content_w,
                                               cid, item_cbox);
            int akw = (it_align != CSS_AK_UNSET && it_align != CSS_AK_AUTO)
                      ? it_align : cdv.align_items;
            kid->align = css_align_to_bt(akw);
            /* An inline-block keeps the width it declares: its line overflows (CSS 2.1 10.3.9). */
            if (cdv.anon_row && item_declared_basis(doc, &sd, content_w) > 0.0) kid->shrink = 0.0;
            /* The initial `normal` behaves as `stretch` (Box Alignment 6.1): an
             * unset alignment fills the line, in a row as in a column. */
            if (akw == CSS_AK_UNSET || akw == CSS_AK_AUTO || akw == CSS_AK_STRETCH)
                kid->align = BT_ALIGN_STRETCH;
        }
        /* A single-line row's line is the container's definite inner height (Flexbox 9.4
         * step 15); a wrapping row's lines share it out by align-content. */
        if (!is_col) root.inner_h = laid_inner_h(doc, &cdv, content_w);
        root.align_content = cdv.align_content;
    } else {
        root.display = BX_DISPLAY_GRID;   /* flex row == grid with g columns, one row */
        root.grid_cols = ncols;
        /* Sized tracks + column spans (2026-07-11): only a real author grid carries
         * them (the flex-degrade row keeps equal columns and 1-cell items). */
        if (is_grid) {
            root.grid_track = cdv.col_w;
            root.grid_track_min = cdv.col_min;
            root.grid_ntrack = PV_GRID_TRACKS;
            root.grid_rows = (cdv.rows > 0) ? (size_t)cdv.rows : 0;
            /* Row tracks, sized against the container's definite inner height
             * (CSS Grid 1 11.7), and every item placed in its area by its
             * block-axis alignment (stretch by default: equal-height cards). */
            if (cdv.rows > 0) {
                root.grid_row_track = cdv.row_h;
                root.grid_nrow_track = PV_GRID_TRACKS;
            }
            root.inner_h = cdv.is_table ? 0.0 : laid_inner_h(doc, &cdv, content_w);
            root.align_content = cdv.align_content;
            root.grid_align = 1;
            root.grid_table = cdv.is_table;
        }
        for (size_t j = 0; j < g; ++j) {
            kids[j].display = BX_DISPLAY_BLOCK;
            if (is_grid) {
                const rd_block *bk = rd_at(doc, gstart[j]);
                kids[pos_of[j]].grid_span = bk->grid_span;
                kids[pos_of[j]].grid_row_span = bk->row_span;
                /* The cell `grid-area: <name>` resolved to, ONE-BASED on the box
                 * struct (0 = auto); page_view did the name matching, so nothing
                 * here needs to know the template. spec/grid_areas.md. */
                int row_base = tbl_chunk ? L->tbl->row_base : 0;
                kids[pos_of[j]].grid_row_start =
                    (bk->grid_row_start >= row_base) ? bk->grid_row_start - row_base + 1 : 0;
                kids[pos_of[j]].grid_col_start =
                    (bk->grid_col_start >= 0) ? bk->grid_col_start + 1 : 0;
                /* An item that is itself a container: bk is a run INSIDE it and
                 * carries the inner level's placement; the wrapper's own line
                 * placement rides the nested descriptor (spec/grid_areas.md 6). */
                int nbc = child_cont_at_level(doc, bk, cid);
                const pv_cont_def *ncd = (nbc >= 0) ? rd_cont_at(doc, (size_t)nbc) : NULL;
                /* Even when the wrapper is auto-placed: bk's own placement then
                 * belongs to the INNER grid (an area row of MDN's reference layout
                 * pulled the whole page body above the banner and header). */
                if (ncd != NULL) {
                    kids[pos_of[j]].grid_span = ncd->item_col_span;
                    kids[pos_of[j]].grid_row_span = ncd->item_row_span;
                    kids[pos_of[j]].grid_col_start =
                        (ncd->item_col_start >= 0) ? ncd->item_col_start + 1 : 0;
                    kids[pos_of[j]].grid_row_start =
                        (ncd->item_row_start >= row_base) ? ncd->item_row_start - row_base + 1 : 0;
                }
                int it_align = (ncd != NULL && ncd->item_align_self != CSS_AK_UNSET)
                               ? ncd->item_align_self : bk->flex_align_self;
                int akw = (it_align != CSS_AK_UNSET && it_align != CSS_AK_AUTO)
                          ? it_align : cdv.align_items;
                if (cdv.is_table) {
                    /* A cell fills its row and moves its CONTENT (CSS 2.1 17.5.3). */
                    item_va[j] = it_align;
                    akw = CSS_AK_STRETCH;
                }
                kids[pos_of[j]].align = (akw == CSS_AK_UNSET || akw == CSS_AK_AUTO ||
                                         akw == CSS_AK_STRETCH)
                                        ? BT_ALIGN_STRETCH : css_align_to_bt(akw);
                /* justify-self, else the container's justify-items (CSS Box
                 * Alignment 6.1): start/center/end make the item as wide as its
                 * content (or its declared width) and place it in its area. */
                int jself = (ncd != NULL && ncd->item_justify_self != CSS_AK_UNSET)
                            ? ncd->item_justify_self : bk->justify_self;
                int jkw = (jself != CSS_AK_UNSET && jself != CSS_AK_AUTO)
                          ? jself : cdv.justify_items;
                if (jkw == CSS_AK_START || jkw == CSS_AK_CENTER || jkw == CSS_AK_END) {
                    kids[pos_of[j]].fit_w = item_max_contribution(cr, w, th, doc, gstart[j], gstart[j + 1],
                                                                  cid, item_cbox, content_w, 0);
                    kids[pos_of[j]].justify_self = css_align_to_bt(jkw);
                }
                if (!cdv.is_table) grid_item_sizes(cr, w, th, doc, gstart[j], gstart[j + 1], cid, item_cbox,
                                                   content_w, (ncd != NULL) ? ncd->item_mauto : bk->flex_mauto,
                                                   &kids[pos_of[j]]);
            }
        }
        /* A table's columns were solved once, over all of its cells (layout_table,
         * spec/table_layout.md): every chunk of rows uses the same tracks. */
        if (is_grid && cdv.is_table && tbl_chunk) {
            root.grid_track = L->tbl->track;
            root.grid_ntrack = L->tbl->ncols;
        }
        /* Columns sized by what they hold (CSS Grid 1 section 11, spec/grid_tracks.md). */
        if (is_grid && !cdv.is_table) {
            size_t from[BT_MAX_CHILDREN], to[BT_MAX_CHILDREN];
            grid_cell cell[BT_MAX_CHILDREN];
            for (size_t j = 0; j < g; ++j) {
                size_t at = pos_of[j];
                from[at] = gstart[j];
                to[at] = gstart[j + 1];
                grid_item_cell(doc, gstart[j], cid, &cell[at]);
            }
            grid_flow_columns(&cdv, cell, g);
            for (size_t at = 0; at < g; ++at) {
                kids[at].grid_col_start = (cell[at].col >= 0) ? cell[at].col + 1 : 0;
                kids[at].grid_row_start = (cell[at].row >= 0) ? cell[at].row + 1 : 0;
            }
            if (grid_solve_columns(cr, w, th, doc, &cdv, cid, item_cbox, from, to, cell, g, ncols,
                                   root.gap, content_w, GTK_FIT, 0, col_x, col_w) >= 0.0) {
                root.grid_col_x = col_x;
                root.grid_col_w = col_w;
            }
        }
    }

    /* First pass: column widths (heights still 0). A column sizes each item on its
     * CROSS axis instead: a declared width is the item's width, `stretch` (with no
     * auto margin) fills the line, anything else shrinks to its content. */
    if (is_col) {
        for (size_t j = 0; j < g; ++j) {
            bt_node *kid = &kids[pos_of[j]];
            item_sides sd = item_sides_at_level(cr, w, th, doc, gstart[j], gstart[j + 1],
                                                cid, item_cbox, content_w);
            double decl = item_declared_basis(doc, &sd, content_w);
            int ml_auto = (kid->mauto & BT_MAUTO_LEFT) != 0;
            int mr_auto = (kid->mauto & BT_MAUTO_RIGHT) != 0;
            double iw;
            if (decl > 0.0)
                iw = decl + sd.ml + sd.mr;
            else if (kid->align == BT_ALIGN_STRETCH && !ml_auto && !mr_auto)
                iw = content_w;
            else
                iw = kid->basis;
            /* The item's max-width caps its cross size whichever way it was reached
             * (CSS 2.1 10.4): a stretched or shrink-to-fit `p{max-width:600px}` in a
             * centred column is 600px wide and centred, not the whole line. */
            if (decl <= 0.0 && sd.box >= 0) {
                const pv_box_def *ibd = rd_box_at(doc, (size_t)sd.box);
                if (ibd != NULL && (ibd->box_mw > 0 || ibd->box_mw_pct > 0))
                    iw = bx_flex_max_clamp(
                        iw, bx_width_cap(ibd->box_mw, ibd->box_mw_pct, content_w),
                        ibd->box_sizing == CSS_BOXS_BORDER,
                        sd.pl + sd.pr + sd.bl + sd.br, sd.ml + sd.mr);
            }
            if (iw > content_w) iw = content_w;
            if (iw < 1.0) iw = 1.0;
            kid->w = iw;
            kid->x = fx_cross_offset(content_w, iw,
                                     (kid->align == BT_ALIGN_STRETCH) ? BT_ALIGN_START
                                                                      : kid->align,
                                     ml_auto, mr_auto);
        }
    } else if (bt_layout(&root, content_w) != BT_OK) {
        for (size_t k = start; k < end; ++k) {
            const rd_block *bk = rd_at(doc, k);
            if (bk->block_break) flush_line(L, s, th);
            s->bg_rgb = (!w->force_theme) ? bk->bg_rgb : -1;
            s->bg_inline = bk->bg_inline;
            flow_nested_block(cr, w, L, s, th, doc, k, end, content_w);
        }
        return;
    }

    /* Flow each item into L at its column width; record its row range and height.
     * A multi-run item flows its fragments inline, breaking a line only where a
     * run inside the item starts a new block. */
    size_t row_start[BT_MAX_CHILDREN], row_count[BT_MAX_CHILDREN];
    int    item_box[BT_MAX_CHILDREN];
    double item_ox[BT_MAX_CHILDREN], item_oy[BT_MAX_CHILDREN];
    double item_ml[BT_MAX_CHILDREN], item_mx[BT_MAX_CHILDREN];
    /* The item's own rc_box slot, RESERVED before its content flows so it paints
     * UNDER the boxes nested inside it (the painter walks boxes in array order),
     * plus the range of those nested boxes so the second pass can translate them
     * into the item's column exactly like it translates the item's rows. Without
     * this a box inside a card -- a badge pill, an icon chip, an avatar -- laid
     * out but never painted (the documented v1 gap in spec/page_view.md §4). */
    size_t item_root_idx[BT_MAX_CHILDREN];
    /* Each item's vertical margins (Flexbox 4.2: outside its border box, never
     * collapsing with a neighbour's) -- on the cross axis of a row, the main axis
     * of a column. */
    double item_mt[BT_MAX_CHILDREN], item_mb[BT_MAX_CHILDREN];
    size_t item_box_start[BT_MAX_CHILDREN], item_box_count[BT_MAX_CHILDREN];
    size_t item_oof_start[BT_MAX_CHILDREN], item_oof_count[BT_MAX_CHILDREN];
    /* Which items were laid out by a NESTED container (their rows already carry an
     * x of their own, so the translation pass adds instead of overwriting). */
    int item_nested[BT_MAX_CHILDREN];
    /* The nested container of such an item: its justify-content needs the item's final
     * (cross-stretched) height, which only this level knows. */
    int item_seg_cont[BT_MAX_CHILDREN];
    /* The item's content as it flowed and its vertical padding+border: what a nested
     * column that GROWS inside its wrapper has to justify within. */
    double item_flow_h[BT_MAX_CHILDREN], item_vedge[BT_MAX_CHILDREN], item_content_h[BT_MAX_CHILDREN];
    for (size_t jz = 0; jz < g; ++jz) {
        item_nested[jz] = 0; item_seg_cont[jz] = -1;
        item_flow_h[jz] = 0.0; item_vedge[jz] = 0.0;
    }
    for (size_t j = 0; j < g; ++j) {
        rc_state si;
        rc_state_reset(&si);
        bt_node *kid = &kids[pos_of[j]];
        double cw = (kid->w < 1.0) ? 1.0 : kid->w;
        if (getenv("FREEDOM_MEASURE_DEBUG") != NULL)
            fprintf(stderr, "[item] cid=%d j=%zu basis=%.1f w=%.1f grow=%.2f\n",
                    cid, j, kid->basis, kid->w, kid->grow);
        /* The item's ROOT box (its own element's card/tile decoration) reserves
         * its box_h/min-height and insets the content by its padding+border; an
         * rc_box painted below draws it. Without this an empty grid tile collapsed
         * to zero height and a flex card lost its background/border/radius/shadow
         * (spec/page_view.md §4 "Ítems flex/grid"). block_id < 0 (table cells,
         * author CSS off) => no box => byte-identical to the pre-existing path. */
        item_sides sd = item_sides_at_level(cr, w, th, doc, gstart[j], gstart[j + 1],
                                            cid, item_cbox, content_w);
        int rb = sd.box;
        item_box[j] = rb;
        const pv_box_def *rbd = (rb >= 0) ? rd_box_at(doc, (size_t)rb) : NULL;
        double pl = sd.pl, pr = sd.pr, pt = sd.pt, pb = sd.pb;
        double bl = sd.bl, br = sd.br, bt = sd.bt, bb = sd.bb;
        item_ox[j] = sd.ml + pl + bl;
        item_oy[j] = pt + bt;
        item_ml[j] = sd.ml;
        item_mx[j] = sd.ml + sd.mr;
        double inner_w = cw - sd.ml - sd.mr - pl - pr - bl - br;
        if (inner_w < 1.0) inner_w = 1.0;
        /* The item's author background paints its own column rect (zebra rows in
         * data tables via tr:nth-child(even), header bands...). The root box now
         * paints its OWN bg via the rc_box, so suppress the row-level bg for runs
         * that belong to it -- else a rectangular row bg would fill in a rounded
         * box's corners over the decoration. Non-root (nested) runs keep their bg. */
        si.bg_w = inner_w;
        const rd_block *only = rd_at(doc, gstart[j]);
        size_t after = gstart[j] + 1;
        while (after < gstart[j + 1] && block_leaves_flow(doc, rd_at(doc, after))) ++after;
        if (after == gstart[j + 1] && (rb < 0 || rb == only->own_box_id)) si.flexed_repl = only;
        item_root_idx[j] = (size_t)-1;
        if (rb >= 0) {
            rc_box *slot = rc_add_box(L);
            if (slot != NULL) {
                memset(slot, 0, sizeof *slot);
                slot->block_id = -1;   /* inert until the second pass fills it in */
                item_root_idx[j] = L->nbox - 1;
            }
        }
        size_t sb = L->nbox;
        size_t sr = L->nrow;
        size_t so = L->noof_log;
        /* An item's content is a sequence of segments: plain runs that flow as text,
         * and nested flex/grid containers that recurse. The container a run belongs
         * to (a direct child of cid, or -1 for plain) splits the item into maximal
         * same-container segments -- so a col that holds [heading, nested .row,
         * paragraph] lays the heading and paragraph as text and the .row as a real
         * side-by-side row. Deciding by the FIRST run alone flowed the whole item flat
         * whenever any plain content preceded a nested row, which stacked every
         * Bootstrap sub-row (jkanime's player column). Both a recursed segment and a
         * flat one emit item-local coordinates and advance si.cur_top, so the
         * translation pass below just adds this item's origin. */
        item_nested[j] = 0;
        for (size_t k = gstart[j]; k < gstart[j + 1]; ) {
            /* A float INSIDE the item (not the item itself: `float` does not apply
             * to a flex item, CSS Flexbox 3) lays out as a float band in the item's
             * own flow -- nested containers in it included -- so the item's text
             * wraps beside it: the same band the top level builds (spec/float.md). */
            const rd_block *fk = rd_at(doc, k);
            rc_clear_before(L, &si, th, doc, fk, rb);
            int seg_cont;
            size_t seg_end = item_segment_end(doc, k, gstart[j + 1], cid, &seg_cont);
            /* Inside a nested container (which does not itself live in the float) the float
             * belongs to that container's own item, reached by the recursion below. */
            int nested_float = seg_cont >= 0 && !runs_share_float(doc, k, seg_end, fk->float_id);
            if (fk->float_id >= 0 && !nested_float && !block_leaves_flow(doc, fk) &&
                float_inside_item(doc, fk->float_box, rb, cdv.box_id)) {
                size_t mj = k + 1;
                while (mj < gstart[j + 1]) {
                    const rd_block *bj = rd_at(doc, mj);
                    if (block_leaves_flow(doc, bj)) { ++mj; continue; }
                    if (bj->float_id < 0 || bj->clear_before != 0) break;
                    if (bj->float_clear != 0 && bj->float_id != fk->float_id) break;
                    ++mj;
                }
                int shared = band_shared_box(doc, &si, k, mj);
                int fstop = (rb >= 0) ? rb : nested_stop(s, doc, fk->block_id, item_cbox);
                /* Only a box INSIDE the item can be the band's shared context here:
                 * the item's own ancestors belong to the container level, and
                 * re-opening one (a `height:100%` page wrapper) inside the item
                 * pushed everything after the band a whole viewport down. */
                if (shared >= 0 && (shared == fstop || fstop < 0 || !box_under(doc, shared, fstop)))
                    shared = -1;
                size_t band_r0 = L->nrow;
                int beside = !fk->block_break || (fk->br_line & PV_BR_FLOAT) != 0;
                if (beside && float_beside_line(cr, w, L, &si, th, inner_w, doc, k, mj,
                                                (shared >= 0) ? shared : fstop)) {
                    for (size_t r = band_r0; r < L->nrow; ++r) L->rows[r].x_local = 1;
                    k = mj;
                    continue;
                }
                flush_line(L, &si, th);
                int under = float_band_begin(&si, doc, k, mj);
                if (shared >= 0)
                    reconcile_boxes_below(cr, w, L, &si, th, doc, inner_w, shared, k, fstop);
                /* The columns reconcile below the shared box, or below the item's
                 * own top: never re-open the boxes the container level owns. */
                float_band_place(cr, w, L, &si, th, inner_w, doc, k, mj,
                                 (shared >= 0) ? shared : fstop, under);
                for (size_t r = band_r0; r < L->nrow; ++r) L->rows[r].x_local = 1;
                k = mj;
                continue;
            }
            /* A flat segment ends where a float inside the item begins: the band
             * above takes it from its first block (its heading included). */
            if (seg_cont < 0)
                for (size_t m = k + 1; m < seg_end; ++m) {
                    const rd_block *fm = rd_at(doc, m);
                    if (fm->float_id >= 0 && !block_leaves_flow(doc, fm) &&
                        float_inside_item(doc, fm->float_box, rb, cdv.box_id)) {
                        seg_end = m;
                        break;
                    }
                }
            if (seg_cont >= 0) {
                /* A nested flex/grid container is ONE run-range of this item: recurse
                 * instead of flowing its runs as plain text. layout_container emits
                 * rows/boxes into L in item-local coordinates and advances si.cur_top.
                 * spec/page_view.md "Contenedores flex/grid ANIDADOS". */
                /* Open the boxes between the item's root and the nested
                 * container's own box first -- the same reconcile the top level
                 * does before laying a container out -- so its padding, border
                 * and background (a card's `.article-details{padding:25px}`) are
                 * there, and lay the container out inside that box. Without it
                 * the nested container's box never opened and its items sat on
                 * the item's edge. */
                const pv_cont_def *scd = rd_cont_at(doc, (size_t)seg_cont);
                double sl = 0.0, sw = inner_w;
                /* A container that opens no box of its own (undecorated, or its box is
                 * one already open) cannot collapse the previous block's bottom margin
                 * with anything: that margin is the gap before it (a heading's
                 * `margin-bottom` above a `display:grid` list). */
                /* A synthesised table grid stamps no container box: the box every
                 * cell shares IS the table's enclosing box, exactly as the top level
                 * derives it. Without it the boxes between the item's root and the
                 * table never opened for the table -- it started on the item's edge --
                 * and each cell's item-box walk re-opened them instead, one bordered,
                 * padded copy of the wrapper per cell (Wikipedia's sister projects). */
                int seg_box = (scd != NULL) ? scd->box_id : -1;
                if (seg_box < 0 && scd != NULL && scd->is_table)
                    seg_box = table_outer_box(doc, scd, k, seg_end);
                int seg_box_open = (seg_box < 0 || seg_box == rb);
                for (int bk = 0; !seg_box_open && bk < si.box_depth; ++bk)
                    if (si.box_stack[bk].block_id == seg_box) seg_box_open = 1;
                if (seg_box >= 0) {
                    flush_line(L, &si, th);
                    int stop_at = (rb >= 0) ? rb : nested_stop(s, doc, seg_box, item_cbox);
                    reconcile_boxes_below(cr, w, L, &si, th, doc, inner_w, seg_box, k, stop_at);
                    rc_box_context(&si, inner_w, &sl, &sw);
                }
                if (seg_box_open && si.prev_bottom > 0.0)
                    si.pending_gap = bf_collapse(si.prev_bottom, 0.0);
                layout_container(cr, w, L, &si, th, sl, sw, doc,
                                 k, seg_end, seg_cont);
                flush_line(L, &si, th);
                item_nested[j] = 1;
                item_seg_cont[j] = seg_cont;
            } else
            for (size_t m = k; m < seg_end; ++m) {
                const rd_block *bk = rd_at(doc, m);
                if (block_leaves_flow(doc, bk)) {   /* positioned separately */
                    int oroot = bt_oof_root(doc->boxes, rd_box_count(doc), bk->block_id);
                    const pv_box_def *od = (oroot >= 0) ? rd_box_at(doc, (size_t)oroot) : NULL;
                    if (od != NULL && ((rb >= 0 && box_under(doc, od->parent_id, rb)) || inline_box_is_open(&si, od->parent_id))) {
                        double ox, oy;
                        if (od->oof_inline) leave_inline_box(L, &si, doc, od->parent_id);
                        oof_static_xy(doc, &si, th, inner_w, od, &ox, &oy);
                        oof_static_note(L, (size_t)oroot, ox, oy);
                    }
                    continue;
                }
                if (m > gstart[j] && bk->block_break) end_line_before(L, &si, th, doc, bk);
                /* A flex/grid item is a block formatting context: the blocks inside
                 * it collapse their vertical margins with each other exactly as in
                 * the main flow (CSS 2.1 8.3.1), and none escapes the item. A run of
                 * the item's own boxed block carries the item's margins, which
                 * item_vmargins already placed outside it. */
                int own_block = (rbd != NULL && bk->block_node != DOM_NODE_NONE)
                              ? (bk->block_node == rbd->node_id)
                              : (rb >= 0 && bk->block_id == rb);
                /* A run directly in the item's root box whose element IS the box's
                 * (same user-agent tag) is the box's own content even when it is not
                 * the nearest block node -- an inline-block `<h2>` flattened into a
                 * line of inline-blocks: its margin is the item's, already placed. */
                if (!own_block && rbd != NULL && rb >= 0 && bk->block_id == rb &&
                    rbd->display == CSS_DISP_INLINE_BLOCK &&
                    ((bk->ua_tag != BX_UA_NONE && bk->ua_tag == rbd->ua_tag) ||
                     (bk->kind == RD_HEADING && rbd->ua_tag >= BX_UA_H1 &&
                      rbd->ua_tag <= BX_UA_H6)))
                    own_block = 1;
                /* A run whose nearest block element is the one that owns the CONTAINER's
                 * box sits at or above the container: that block's margins are the
                 * container's, placed once outside it, never the item's. Without this
                 * every atom of an inline-block row inside a `<p>` or a heading grew by
                 * the paragraph's bottom margin, and the margin was then added again
                 * below the row. */
                if (!own_block && cdv.box_id >= 0 && bk->block_node != DOM_NODE_NONE) {
                    const pv_box_def *cbd = rd_box_at(doc, (size_t)cdv.box_id);
                    if (cbd != NULL && cbd->node_id == bk->block_node) own_block = 1;
                }
                /* Same fact seen from the box side, for a run whose block is unknown or is the
                 * container: an item with no root box has no author margin (one is enough to
                 * generate a box), so what the run carries was stamped by the container's
                 * element. A block of the item's own keeps its user-agent margins. */
                if (!own_block && rb < 0 && cdv.box_id >= 0 && bk->block_id == cdv.box_id &&
                    (cdv.anon_row || cdv.is_table || bk->block_node == DOM_NODE_NONE ||
                     cdv.node_id == DOM_NODE_NONE || bk->block_node <= cdv.node_id))
                    own_block = 1;
                /* Boxes nested INSIDE the item open here, in item-local coordinates
                 * (the second pass translates them into the column). rb bounds the
                 * walk so the item's own root box is not reopened. */
                /* Called for EVERY block, including those that belong to the item's
                 * root box: reconciling is what CLOSES a nested box once the flow
                 * leaves its subtree. Skipping those blocks left a badge's pill open
                 * for the rest of the card and stretched it the card's full height. */
                /* Boxes at or ABOVE the container belong to the container, not to this
                 * item: the container level already opened them. When the item has no
                 * root box of its own (rb < 0) the walk must still stop at the
                 * container's box, or it re-opens the container (and its ancestors)
                 * INSIDE the item -- which is what painted a nested nav's own backdrop a
                 * second time, at item size, on top of itself. */
                leave_inline_box(L, &si, doc, bk->block_id);
                int stop_at = (rb >= 0) ? rb : nested_stop(s, doc, bk->block_id, item_cbox);
                /* An inline atom that opens the line opens it in the reconcile: the gap above the
                 * line is settled first, as in the main flow (the button under a form's last field). */
                int atom_first = (m > gstart[j] && si.ibx_open == 0 && atom_opens_line(doc, m));
                double atom_mb = 0.0;
                if (atom_first) {
                    double amt = 0.0;
                    while (si.box_depth > 0 &&
                           !box_path_has(doc, bk->block_id, si.box_stack[si.box_depth - 1].block_id))
                        close_top_box(L, &si, th);
                    if (!own_block) block_margins(th, bk, inner_w, &amt, &atom_mb);
                    si.pending_gap = bf_collapse(si.prev_bottom, amt);
                }
                reconcile_nested_run(cr, w, L, &si, th, doc, inner_w, m, seg_end, stop_at);
                if (atom_first) si.prev_bottom = atom_mb;
                /* After the reconcile, as in the main flow: a box that ended above ends above this
                 * block's margin, and one that just opened collapses it through its edge. */
                if ((bk->block_break || m == gstart[j]) && !(bk->br_line & PV_BR_CONT)
                    && !own_block && !atom_first) {
                    double bmt, bmb;
                    block_margins(th, bk, inner_w, &bmt, &bmb);
                    si.pending_gap = collapse_into_parent(L, &si, bmt) ? 0.0 : bf_collapse(si.prev_bottom, bmt);
                    si.prev_bottom = bmb;
                }
                int owns = (rb >= 0 && bk->block_id == rb);
                si.bg_rgb = ((owns && !bk->bg_inline) || w->force_theme) ? -1 : bk->bg_rgb;
                si.bg_inline = bk->bg_inline;
                /* A replaced element (image/svg/form control/video) inside a flex item
                 * emits its atomic row here, sized to the element, rather than flowing
                 * as zero-width text -- the same row the top-level path produces, so the
                 * translation pass places it in the column and the painter blits it. */
                /* A box opened inside the item already placed its content rect
                 * (padding, border, its own width cap): the run flows there, as the
                 * top-level loop does, or the text of every padded block nested in a
                 * card hugs the box's edge instead of its padding. */
                double nest_w = inner_w;
                si.indent_px = 0.0;
                if (si.box_depth > 0) {
                    double nest_l, nest_cw;
                    rc_box_context(&si, inner_w, &nest_l, &nest_cw);
                    si.indent_px = nest_l;
                    si.bg_w = nest_cw;
                    nest_w = (nest_cw < 1.0) ? 1.0 : nest_cw;
                }
                flow_nested_block(cr, w, L, &si, th, doc, m, seg_end, nest_w);
            }
            k = seg_end;
        }
        /* close_all_boxes finalises any box still open inside the item; it is a
         * no-op when none is, so the line flush stays explicit -- dropping it lost
         * the last line of every wrapped paragraph in a card. */
        close_all_boxes(L, &si, th);
        flush_line(L, &si, th);
        /* The last block's bottom margin stays inside the item (its own
         * formatting context). */
        spend_last_margin(&si, 0.0);
        rc_float_clear(&si);   /* and so do its floats (CSS 2.1 10.6.7) */
        if (rbd != NULL) clamp_lines(L, &si, sr, sb, rbd->line_clamp, inner_w);
        item_oof_start[j] = so;
        item_oof_count[j] = L->noof_log - so;
        item_box_start[j] = sb;
        item_box_count[j] = L->nbox - sb;
        row_start[j] = sr;
        row_count[j] = L->nrow - sr;
        /* Item cell height = content + vertical padding/border, floored by the
         * box's own height/min-height and capped by max-height (mirrors
         * close_top_box so the flat and container paths agree). */
        double ih = si.cur_top + pt + pb + bt + bb;
        item_flow_h[j] = si.cur_top;
        item_vedge[j] = pt + pb + bt + bb;
        if (rbd != NULL) {
            /* A declared height is a CONTENT height unless the box is border-box
             * (CSS 2.1 10.6.3), so the vertical padding and border sit OUTSIDE it --
             * the same conversion close_top_box does through bx_border_box_h. Taking
             * the declared value as the border box (which this path used to do,
             * despite the comment above claiming the two agreed) made every sized,
             * padded grid or flex item exactly its own vertical padding too short.
             * `height` + `padding` on a card is how every tile grid on the web is
             * written, so the shortfall repeated once per item, per row. */
            int bbox = (rbd->box_sizing == CSS_BOXS_BORDER);
            if (rbd->box_h > 0 || rbd->box_h_set) {
                double dh = bx_border_box_h((double)rbd->box_h, bbox, pt, pb, bt, bb);
                if (!cdv.is_table || dh > ih) ih = dh;   /* a cell's height is a minimum (17.5.3) */
            }
            /* The used width gives an auto height through aspect-ratio (Sizing 4 5.1), as in close_top_box. */
            const int ratio = rbd->aspect_num > 0 && rbd->aspect_den > 0 && !rbd->box_h_set && rbd->box_h <= 0;
            if (ratio) {
                double k = (double)rbd->aspect_den / (double)rbd->aspect_num;
                double ah = bbox ? (inner_w + pl + pr + bl + br) * k : inner_w * k + pt + pb + bt + bb;
                if (ah > ih) ih = ah;
                if (is_grid && !cdv.is_table && kid->align == BT_ALIGN_STRETCH) kid->align = BT_ALIGN_START;
            }
            if (rbd->box_min_h > 0) {
                double mn = bx_border_box_h((double)rbd->box_min_h, bbox, pt, pb, bt, bb);
                if (ih < mn) ih = mn;
            }
            if (rbd->box_max_h > 0 || rbd->box_max_h_zero) {
                double mx = bx_border_box_h((double)rbd->box_max_h, bbox, pt, pb, bt, bb);
                if (ih > mx) ih = mx;
            }
        }
        kid->content_h = ih;
        item_content_h[j] = si.cur_top + pt + pb + bt + bb;
        kid->gives = is_grid && !cdv.is_table && rbd != NULL && rbd->box_h <= 0 && rbd->box_min_h <= 0
                  && (rbd->box_min_h_set || rbd->overflow_y > CSS_OF_VISIBLE || rbd->overflow_x > CSS_OF_VISIBLE);
        /* stretch only fills an item whose height is auto (Box Alignment 6.1). */
        if (((is_grid && !cdv.is_table) || (use_flex && !is_col)) && kid->align == BT_ALIGN_STRETCH && rbd != NULL &&
            (rbd->box_h > 0 || rbd->box_h_set))
            kid->align = BT_ALIGN_START;
        item_vmargins(th, doc, rbd, rd_at(doc, gstart[j]), content_w,
                      &item_mt[j], &item_mb[j]);
        /* A row's line is as tall as its items' MARGIN boxes. */
        if (!is_col) kid->content_h += item_mt[j] + item_mb[j];
    }

    /* Second pass: final row packing + y now that the heights are known. */
    if (is_col) {
        /* Vertical margins sit OUTSIDE each item and never collapse between flex
         * items (Flexbox 4.2); the item's own box declares them, or the UA sheet
         * for its element, else its first block's. */
        double hs[BT_MAX_CHILDREN], gs[BT_MAX_CHILDREN], ys[BT_MAX_CHILDREN];
        double ho[BT_MAX_CHILDREN], mts[BT_MAX_CHILDREN], mbs[BT_MAX_CHILDREN];
        for (size_t j = 0; j < g; ++j) {
            size_t p = pos_of[j];
            double mt = item_mt[j], mb = item_mb[j];
            mts[p] = mt;
            mbs[p] = mb;
            hs[p] = kids[p].content_h + mt + mb;
            gs[p] = kids[p].grow;
        }
        /* The container's definite inner height, when it has one: a declared (or,
         * for an out-of-flow box between two insets, forced) height, or a
         * min-height floor -- that is what justify-content and grow distribute. */
        double inner_h = laid_inner_h(doc, &cdv, content_w);
        int ma[BT_MAX_CHILDREN];
        for (size_t j = 0; j < g; ++j) {
            const rd_block *bk0 = rd_at(doc, gstart[j]);
            int nbc = child_cont_at_level(doc, bk0, cid);
            const pv_cont_def *ncd0 = (nbc >= 0) ? rd_cont_at(doc, (size_t)nbc) : NULL;
            int m = (ncd0 != NULL) ? ncd0->item_mauto : bk0->flex_mauto;
            ma[pos_of[j]] = ((m & PV_MAUTO_TOP) ? FX_MAUTO_TOP : 0)
                          | ((m & PV_MAUTO_BOTTOM) ? FX_MAUTO_BOTTOM : 0);
        }
        double extent = 0.0;
        if (fx_column_place_m(hs, gs, ma, g, (double)(cdv.gap > 0 ? cdv.gap : 0), inner_h,
                              cdv.justify, cdv.direction == CSS_FD_COLUMN_REVERSE,
                              ys, ho, &extent) != FX_OK)
            return;
        for (size_t p = 0; p < g; ++p) {
            kids[p].y = ys[p] + mts[p];
            kids[p].h = ho[p] - mts[p] - mbs[p];
            if (kids[p].h < kids[p].content_h) kids[p].h = kids[p].content_h;
        }
        root.h = extent;
    } else {
        if (bt_layout(&root, content_w) != BT_OK) return;
        if (tbl_chunk && L->tbl->fill_h > root.h) {
            double ky[BT_MAX_CHILDREN], kh[BT_MAX_CHILDREN], ny[BT_MAX_CHILDREN], nh[BT_MAX_CHILDREN];
            unsigned char fixed[BT_MAX_CHILDREN];
            for (size_t j = 0; j < g; ++j) {
                const pv_box_def *cb = (item_box[j] >= 0) ? rd_box_at(doc, (size_t)item_box[j]) : NULL;
                fixed[pos_of[j]] = cb != NULL && cb->box_h > 0;
                ky[j] = ny[j] = kids[j].y; kh[j] = nh[j] = kids[j].h;
            }
            root.h = tl_fill_rows(ky, kh, fixed, g, root.has_row_gap ? root.row_gap : root.gap, root.h,
                                  L->tbl->fill_h, ny, nh);
            for (size_t j = 0; j < g; ++j) { kids[j].y = ny[j]; kids[j].h = nh[j]; }
        }
        /* The line placed each item's MARGIN box; its border box (what the rows,
         * the nested boxes and the root box are relative to) sits inside it. */
        for (size_t j = 0; j < g; ++j) {
            bt_node *kid = &kids[pos_of[j]];
            kid->y += item_mt[j];
            kid->h -= item_mt[j] + item_mb[j];
            if (kid->h < 0.0) kid->h = 0.0;
        }
        /* The items of an anonymous inline-block row sit on their LINE's baseline
         * (CSS 2.1 10.8.1), not stretched or top-packed like flex items: the box of
         * an inline-block rides on the baseline of its last line of text, so a
         * 35px heading and a 28px button with differently-padded labels line their
         * TEXT up, and the line is as tall as the tallest above-baseline part plus
         * the tallest below-baseline part (or any top/bottom-aligned item). */
        if (cdv.anon_row) {
            /* An item's baseline and height, measured on its MARGIN box: that is what an atom gives
             * its line (CSS 2.1 10.8). */
            double base_of[BT_MAX_CHILDREN], out_h[BT_MAX_CHILDREN];
            int    va_of[BT_MAX_CHILDREN];
            for (size_t j = 0; j < g; ++j) {
                /* Stretch is not an inline-block's business: it keeps its own height. */
                bt_node *kn = &kids[pos_of[j]];
                double nat = kn->content_h - item_mt[j] - item_mb[j];
                kn->h = (nat > 0.0) ? nat : 0.0;   /* an empty atom is 0 tall, not line-stretched */
                const bt_node *kd = &kids[pos_of[j]];
                double bl = kd->h;                       /* no text: the bottom edge */
                if (row_count[j] > 0) {
                    const rc_row *r0 = &L->rows[row_start[j]];
                    bl = item_oy[j] + r0->top + ((r0->ascent > 0.0) ? r0->ascent : r0->height);
                }
                base_of[j] = bl;
                int va = item_va[j] != CSS_VA_UNSET ? item_va[j] : rd_at(doc, gstart[j])->valign;
                va_of[j] = (va == CSS_VA_TOP || va == CSS_VA_BOTTOM) ? va : 0;
                /* middle: its midpoint half an x-height above the line's baseline. */
                if (va == CSS_VA_MIDDLE) base_of[j] = kd->h / 2.0 + th->body_font * 0.26;
                base_of[j] += item_mt[j];
                out_h[j] = kn->h + item_mt[j] + item_mb[j];
                kn->y -= item_mt[j];
            }
            /* Lines: items that bt_layout put at the same y. */
            double shift = 0.0;               /* growth of the lines above */
            size_t done[BT_MAX_CHILDREN];
            size_t ndone = 0;
            double bottom = 0.0;
            for (size_t guard = 0; guard < g && ndone < g; ++guard) {
                double ly = 1e30;
                for (size_t j = 0; j < g; ++j) {
                    int seen = 0;
                    for (size_t d = 0; d < ndone; ++d) if (done[d] == j) seen = 1;
                    if (!seen && kids[pos_of[j]].y < ly) ly = kids[pos_of[j]].y;
                }
                if (ly > 1e29) break;
                double above = 0.0, below = 0.0, tall = 0.0, old_h = 0.0;
                size_t members[BT_MAX_CHILDREN];
                size_t nm = 0;
                for (size_t j = 0; j < g; ++j) {
                    int seen = 0;
                    for (size_t d = 0; d < ndone; ++d) if (done[d] == j) seen = 1;
                    if (seen || kids[pos_of[j]].y > ly + 0.5) continue;
                    members[nm++] = j;
                    if (out_h[j] > old_h) old_h = out_h[j];
                    if (va_of[j] != 0) { if (out_h[j] > tall) tall = out_h[j]; continue; }
                    if (base_of[j] > above) above = base_of[j];
                    if (out_h[j] - base_of[j] > below) below = out_h[j] - base_of[j];
                    double up = 0.0, down = 0.0;
                    if (rd_at(doc, gstart[j])->kind == RD_PARAGRAPH &&
                        strut_extents(cr, th, rd_at(doc, gstart[j]), &up, &down)) {
                        above = fmax(above, up);
                        below = fmax(below, down);
                    }
                }
                double line_h = above + below;
                if (tall > line_h) line_h = tall;
                for (size_t m = 0; m < nm; ++m) {
                    size_t j = members[m];
                    bt_node *kd = &kids[pos_of[j]];
                    double dy = 0.0;
                    if (va_of[j] == CSS_VA_BOTTOM) dy = line_h - out_h[j];
                    else if (va_of[j] == 0) dy = above - base_of[j];
                    kd->y = ly + shift + dy + item_mt[j];
                    done[ndone++] = j;
                }
                bottom = fmax(bottom, ly + shift + line_h);
                shift += line_h - old_h;
            }
            for (size_t j = 0; j < g; ++j) {
                const bt_node *kd = &kids[pos_of[j]];
                if (kd->y + kd->h + item_mb[j] > bottom) bottom = kd->y + kd->h + item_mb[j];
            }
            if (bottom > root.h) root.h = bottom;
        }
    }

    /* Translate each item's rows into its column rectangle (offset by the item's
     * padding+border so the content sits inside the box) and add an rc_box for the
     * item's root box so its decoration paints behind the content, through the same
     * box loop the flat path uses. */
    for (size_t j = 0; j < g; ++j) {
        const bt_node *kid = &kids[pos_of[j]];
        /* A nested flex COLUMN laid out at its content height and then stretched by its
         * row (align-items:stretch) has free main space: justify-content places its
         * content in it (Flexbox 8.2). Only start/center/end are positionable by one
         * shift; the space-* modes need per-item distribution and stay at start. */
        double jshift = 0.0;
        int grown_box = -1;
        double grown_h = 0.0, inner_grow = 0.0;
        if (item_nested[j] && item_seg_cont[j] >= 0) {
            const pv_cont_def *ncd = rd_cont_at(doc, (size_t)item_seg_cont[j]);
            double extra = kid->h - (kid->content_h - (is_col ? 0.0 : item_mt[j] + item_mb[j]));
            /* The nested column is not the item but a `flex-grow` child of the item's
             * wrapper column: it fills the wrapper's content box, however tall a
             * min-height made it, and justifies within THAT (Facebook's login card, a
             * `justify-content:center` column under a `min-height:590px` hero). */
            const pv_box_def *nbd = (ncd != NULL && ncd->box_id >= 0 && ncd->box_id != item_box[j])
                                  ? rd_box_at(doc, (size_t)ncd->box_id) : NULL;
            if (nbd != NULL && nbd->col_grow > 0 && nbd->parent_id == item_box[j]) {
                double avail = kid->h - item_vedge[j];
                if (avail - item_flow_h[j] > extra) {
                    extra = avail - item_flow_h[j];
                    grown_box = ncd->box_id;
                    grown_h = avail;
                }
            }
            if (ncd != NULL && extra > 0.0 &&
                (ncd->direction == CSS_FD_COLUMN || ncd->direction == CSS_FD_COLUMN_REVERSE) &&
                container_inner_h(doc, ncd, content_w) <= 0.0) {
                if (ncd->justify == FX_JUSTIFY_CENTER) jshift = extra / 2.0;
                else if (ncd->justify == FX_JUSTIFY_END) jshift = extra;
            } else if (ncd != NULL && extra > 0.0 && ncd->display == BX_DISPLAY_FLEX &&
                       ncd->is_item &&
                       container_inner_h(doc, ncd, content_w) <= 0.0) {
                /* The same for a nested ROW: it was laid out before the line gave it a
                 * height, and its single line is that height (Flexbox 9.4 step 15). Only
                 * when the row IS the item: a nav row inside a tall column keeps its place. */
                inner_grow = extra;
            }
        }
        if (item_box[j] >= 0) {
            const pv_box_def *ibd = rd_box_at(doc, (size_t)item_box[j]);
            double extra = kid->h - item_vedge[j] - item_flow_h[j];
            if (ibd != NULL && ibd->vcenter && extra > 0.0 && jshift == 0.0) jshift = extra / 2.0;
        }
        if (!cdv.anon_row && (item_va[j] == CSS_AK_CENTER || item_va[j] == CSS_AK_END)) {
            double extra = kid->h - item_vedge[j] - item_flow_h[j];
            if (extra > 0.0) jshift = (item_va[j] == CSS_AK_CENTER) ? floor(extra / 2.0 + 0.5) : extra;
        }
        /* position:relative paints the item and all it holds off its place; the line keeps
         * the place itself (CSS 2.1 9.4.3). */
        double ix = origin_x + kid->x, iy = base_top + kid->y;
        {
            const pv_box_def *rbd = (item_box[j] >= 0) ? rd_box_at(doc, (size_t)item_box[j]) : NULL;
            if (rbd != NULL && rbd->position == BT_POS_RELATIVE) {
                ix += bx_rel_shift(rbd->inset_left, rbd->inset_left_pct,
                                   rbd->inset_right, rbd->inset_right_pct, content_w);
                iy += bx_rel_shift(rbd->inset_top, rbd->inset_top_pct,
                                   rbd->inset_bottom, rbd->inset_bottom_pct,
                                   container_inner_h(doc, &cdv, content_w));
            }
        }
        for (size_t r = row_start[j]; r < row_start[j] + row_count[j]; ++r) {
            L->rows[r].top += jshift;
            L->rows[r].top += iy + item_oy[j];
            /* Every row is item-local: a recursed item's rows carry the nested
             * container's placement and a flat item's rows carry the inset of the
             * boxes opened inside it (a padded <pre> after a paragraph), so this
             * level ADDS its column origin. Taking it outright dropped that inset
             * and the text of every nested padded box hugged its edge. */
            (void)item_nested;
            L->rows[r].x_off += ix + item_ox[j];
        }
        for (size_t q = item_oof_start[j]; q < item_oof_start[j] + item_oof_count[j]; ++q) {
            L->oof_sx[L->oof_log[q]] += ix + item_ox[j];
            L->oof_sy[L->oof_log[q]] += iy + item_oy[j] + jshift;
        }
        /* Translate the boxes that opened inside this item into its column. */
        for (size_t bi = item_box_start[j]; bi < item_box_start[j] + item_box_count[j]
                                            && bi < L->nbox; ++bi) {
            L->boxes[bi].x += ix + item_ox[j];
            L->boxes[bi].top += iy + item_oy[j];
            if (grown_box >= 0 && L->boxes[bi].block_id == grown_box) {
                if (L->boxes[bi].h < grown_h) L->boxes[bi].h = grown_h;
            } else if (bi != item_root_idx[j]) L->boxes[bi].top += jshift;
        }
        if (cdv.is_table && item_box[j] >= 0)
            cell_fills_row(L, doc, gstart, j, g, item_box[j], item_box_start[j], item_box_count[j],
                           kid->h - item_vedge[j], jshift);
        if (item_box[j] >= 0 && item_root_idx[j] < L->nbox) {
            const pv_box_def *def = rd_box_at(doc, (size_t)item_box[j]);
            rc_box *bx = &L->boxes[item_root_idx[j]];
            if (def != NULL) {
                /* The item's border box sits inside its margin box (kid->w spans
                 * margin+border box, since the margin is part of the main-axis
                 * space the item takes). */
                double bw = kid->w - item_mx[j];
                bx->x = ix + item_ml[j];
                bx->top = iy;
                bx->w = (bw < 0.0) ? 0.0 : bw;
                bx->h = (kid->h < 0.0) ? 0.0 : kid->h;
                bx->block_id = item_box[j];
                bx->ibox_row = 0;   /* placed by its container now, not by a line */
                rc_box_copy_decoration(bx, def);
                double held = item_content_h[j];
                if (kid->gives && item_nested[j] && item_seg_cont[j] >= 0 && item_flow_h[j] > bx->h - item_vedge[j]) {
                    const pv_cont_def *ncd = rd_cont_at(doc, (size_t)item_seg_cont[j]);
                    if (ncd != NULL && ncd->is_item)
                        held = fit_container(L, item_seg_cont[j], bx->h - item_vedge[j], 1) + item_vedge[j];
                }
                if (iscroll_container(def) && held > bx->h + 0.5) bx->scroll_max = held - bx->h;
                bx->hidden = bt_box_hidden(doc->boxes, rd_box_count(doc), (size_t)item_box[j]);
            }
        }
        if (inner_grow > 0.0) (void)grow_container(L, item_seg_cont[j], inner_grow, 0);
    }
    if (!is_grid && !cdv.anon_row && cid >= 0) {
        rc_grow_item gi[BT_MAX_CHILDREN];
        size_t lines = 1;
        double fixed_h = container_fixed_h(doc, &cdv, content_w, root.h);
        for (size_t j = 0; j < g; ++j) {
            const pv_box_def *ibd = (item_box[j] >= 0) ? rd_box_at(doc, (size_t)item_box[j]) : NULL;
            const pv_cont_def *ncd = (item_seg_cont[j] >= 0) ? rd_cont_at(doc, (size_t)item_seg_cont[j]) : NULL;
            int is_item = ncd != NULL && ncd->is_item && container_inner_h(doc, ncd, content_w) <= 0.0;
            const bt_node *kid = &kids[pos_of[j]];
            const rd_block *bk0 = rd_at(doc, gstart[j]);
            int nb = item_child_cont(doc, gstart[j], gstart[j + 1], cid);
            const pv_cont_def *own = (nb >= 0) ? rd_cont_at(doc, (size_t)nb) : NULL;
            rc_grow_item *it = &gi[pos_of[j]];
            *it = (rc_grow_item){ .row0 = row_start[j], .nrow = row_count[j],
                .box0 = item_box_start[j], .nbox = item_box_count[j],
                .oof0 = item_oof_start[j], .noof = item_oof_count[j],
                .root = item_root_idx[j], .cont_id = is_item ? item_seg_cont[j] : -1, .align = kids[pos_of[j]].align,
                .vcenter = ibd != NULL && ibd->vcenter,
                .h = kid->h, .margins = item_mt[j] + item_mb[j],
                .nat = kid->content_h - (is_col ? 0.0 : item_mt[j] + item_mb[j]),
                .content = item_content_h[j],
                .grow = kid->grow, .shrink = kid->shrink };
            grow_item_sizes(it, ibd, item_vedge[j], fixed_h, (own != NULL) ? own->item_basis : bk0->flex_basis);
            if (!is_col && j > 0 && kids[j].x <= kids[j - 1].x) ++lines;
        }
        int pack = cdv.align_content;
        if (is_col) pack = (cdv.justify == FX_JUSTIFY_CENTER) ? CSS_AK_CENTER
                         : (cdv.justify == FX_JUSTIFY_END) ? CSS_AK_END : CSS_AK_START;
        grow_record(L, &(rc_grow_cont){ .cont_id = cid, .is_col = is_col, .wraps = root.wrap,
                                        .pack = pack, .nlines = lines, .nitem = g,
                                        .gap = (double)(cdv.gap > 0 ? cdv.gap : 0), .extent = root.h,
                                        .reverse = cdv.direction == CSS_FD_COLUMN_REVERSE }, gi);
        if (fixed_h > 0.0) root.h = fit_container(L, cid, fixed_h, 0);
    }
    s->cur_top = base_top + root.h;
}
