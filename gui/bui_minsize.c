/* Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5,
 * Flexbox 1 section 4.5 and 9.9.1). spec/flex_layout.md. */
#include "bui_shared.h"
#include "grid_tracks.h"

static double box_edges_x(const pv_box_def *d) {
    return box_pad_px(d->pad_l, d->pad_l_pct, 0.0) + box_pad_px(d->pad_r, d->pad_r_pct, 0.0)
         + box_edge_px(d->bord_lw) + box_edge_px(d->bord_rw);
}

/* The outermost box strictly between run `bk` and the item's root box that declares a px width or
 * `min-width: max-content`, or -1: whatever it holds, its contribution to the item is that width. */
static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root) {
    int found = -1, id = bk->block_id;
    for (size_t steps = 0; id >= 0 && id != root && steps <= rd_box_count(doc); ++steps) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) break;
        if (box_declared_content_w(d) > 0.0 || d->box_min_w_set == PV_MINW_MAX_CONTENT) found = id;
        id = d->parent_id;
    }
    /* Without a root box the walk has no bound: an ancestor of the item could answer. */
    return (root >= 0 && id == root) ? found : -1;
}

/* A replaced element sized or capped by a percentage is compressible: it contributes nothing to a
 * min-content size (Sizing 3 section 5.2.2), its min-width aside. */
static int run_compressible(const rd_doc *doc, const rd_block *bk) {
    if (!is_picture(bk)) return 0;
    const pv_box_def *own = (bk->own_box_id >= 0) ? rd_box_at(doc, (size_t)bk->own_box_id) : NULL;
    return bk->box_w_pct > 0 || bk->box_mw_pct > 0 || (own != NULL && own->box_mw_pct > 0);
}

/* Min-content width of runs [b0, b1) that belong to no nested container, root box edges out. */
static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                 const rd_doc *doc, size_t b0, size_t b1, int root) {
    double best = 0.0;
    int flow = measure_flow(doc, b0, b1, root);
    for (size_t k = b0; k < b1; ) {
        const rd_block *bk = rd_at(doc, k);
        /* Judged against the whole range: a piece that starts inside an absolute menu would take the
         * menu's flow for its own (GitHub's "Products" was as wide as its closed panel). */
        if (block_leaves_flow(doc, bk) &&
            bt_oof_anchor(doc->boxes, rd_box_count(doc), bk->block_id) != flow) { ++k; continue; }
        int sized = sized_box_below(doc, bk, root);
        double v = 0.0;
        size_t e = k + 1;
        if (sized >= 0) {
            while (e < b1 && box_path_has(doc, rd_at(doc, e)->block_id, sized)) ++e;
            const pv_box_def *sbd = rd_box_at(doc, (size_t)sized);
            v = box_declared_content_w(sbd);
            if (sbd->box_min_w_set == PV_MINW_MAX_CONTENT) {
                double mx = measure_inner_w(cr, w, th, doc, k, e, FLEX_MEASURE_W, sized);
                if (mx > v) v = mx;
            }
            int id = sized;
            for (unsigned n = 0; id >= 0 && id != root && n < BT_MAX_DEPTH; ++n) {
                const pv_box_def *d = rd_box_at(doc, (size_t)id);
                if (d == NULL) break;
                v += box_edges_x(d);
                id = d->parent_id;
            }
        } else if (!run_compressible(doc, bk) &&
                   /* the empty run that only carries the item's own box has no content */
                   !(root >= 0 && bk->block_id == root && bk->kind == RD_PARAGRAPH &&
                     (bk->text == NULL || bk->text[0] == '\0'))) {
            while (e < b1 && sized_box_below(doc, rd_at(doc, e), root) < 0 &&
                   !run_compressible(doc, rd_at(doc, e)))
                ++e;
            v = measure_inner_w(cr, w, th, doc, k, e, FLEX_MIN_MEASURE_W, root);
        } else {
            v = image_min_width(doc, bk);      /* compressible, but never below its min-width */
        }
        if (v > best) best = v;
        k = e;
    }
    return best;
}

static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                 const rd_doc *doc, size_t b0, size_t b1, int cid, int root,
                                 int cont_box, double content_w, int depth);

/* Outer max-content size of the CONTENT of item [k, e) of container cid: what `min-width:
 * max-content` floors it at, whatever width it declares. */
double item_max_content_outer(cairo_t *cr, const browser_window *w, const ui_theme *th,
                              const rd_doc *doc, size_t k, size_t e, int cid, int bound,
                              const item_sides *sd, double content_w, int depth) {
    double in = (item_child_cont(doc, k, e, cid) >= 0)
              ? item_segments_basis(cr, w, th, doc, k, e, cid, sd->box, bound, content_w, depth + 1, 1)
              : measure_inner_w(cr, w, th, doc, k, e, FLEX_MEASURE_W, sd->box);
    return in + sd->pl + sd->pr + sd->bl + sd->br + sd->ml + sd->mr;
}

/* Outer min-content contribution of item [k, e) of container cid. */
double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
                             const rd_doc *doc, size_t k, size_t e, int cid, int bound,
                             double content_w, int depth) {
    item_sides isd = item_sides_at_level(cr, w, th, doc, k, e, cid, bound, content_w);
    double edges = isd.pl + isd.pr + isd.bl + isd.br;
    double v = item_declared_basis(doc, &isd, 0.0);
    if (v <= 0.0)
        v = edges + item_min_content_w(cr, w, th, doc, k, e, cid, isd.box, bound,
                                       content_w, depth + 1);
    v += isd.ml + isd.mr;
    const pv_box_def *d = (isd.box >= 0) ? rd_box_at(doc, (size_t)isd.box) : NULL;
    v = cap_outer_w(v, d, edges, isd.ml + isd.mr);
    if (d != NULL && d->box_min_w > 0)
        v = bx_flex_min_clamp(v, (double)d->box_min_w, d->box_sizing == CSS_BOXS_BORDER,
                              edges, isd.ml + isd.mr);
    if (d != NULL && d->box_min_w_set == PV_MINW_MAX_CONTENT) {
        double mx = item_max_content_outer(cr, w, th, doc, k, e, cid, bound, &isd, content_w, depth);
        if (mx > v) v = mx;
    }
    return v;
}

/* Min-content width of nested container cid holding runs [b0, b1): a single-line row needs all
 * of its items side by side, anything that can break or stack needs its widest one. An item's
 * contribution is its outer size, so its declared width counts here (Flexbox 9.9.1). */
static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                 const rd_doc *doc, size_t b0, size_t b1, int cid,
                                 double content_w, int depth) {
    const pv_cont_def *cd = rd_cont_at(doc, (size_t)cid);
    if (cd == NULL || depth > PV_CONT_DEPTH) return 0.0;
    int one_line = cd->display == BX_DISPLAY_FLEX && !cd->wrap && !cd->anon_row && !cd->is_table
                && cd->direction != CSS_FD_COLUMN && cd->direction != CSS_FD_COLUMN_REVERSE;
    double total = 0.0, best = 0.0;
    size_t n = 0;
    int bound = cont_bound_box(doc, cd, b0, b1);
    if (cd->display == BX_DISPLAY_GRID && !cd->is_table) {
        double gw = grid_intrinsic_w(cr, w, th, doc, b0, b1, cid, bound, content_w, GTK_MIN_CONTENT, depth);
        if (gw >= 0.0) return gw;
    }
    for (size_t k = b0, e = b0; k < b1 && cont_next_item(doc, cid, b1, &k, &e); k = e, ++n) {
        double v = item_min_contribution(cr, w, th, doc, k, e, cid, bound, content_w, depth);
        total += v;
        if (v > best) best = v;
    }
    if (!one_line) return best;
    return total + ((n > 1) ? cont_gap_px(cr, w, th, doc, cd, b0) * (double)(n - 1) : 0.0);
}

/* Min-content width of the CONTENT of an item of container cid, its root box's edges out. The
 * item's own declared width is not content. */
static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                 const rd_doc *doc, size_t b0, size_t b1, int cid, int root,
                                 int cont_box, double content_w, int depth) {
    double best = 0.0;
    for (size_t k = b0; k < b1; ) {
        int sc = -1;
        size_t e = item_segment_end(doc, k, b1, cid, &sc);
        if (e <= k) e = k + 1;
        double v = (sc >= 0)
            ? nested_wrap_outer(doc, sc, root, cont_box,
                                cont_min_content_w(cr, w, th, doc, k, e, sc, content_w, depth))
            : flow_min_content_w(cr, w, th, doc, k, e, root);
        if (v > best) best = v;
        k = e;
    }
    return best;
}

/* The preferred minimum width (CSS 2.1 10.3.7) of box `box` holding runs [b0, b1): its content's
 * min-content width, or its columns/items' when the box is itself a flex or grid container. */
double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                         const rd_doc *doc, size_t b0, size_t b1, int box, double content_w) {
    for (size_t c = 0; c < rd_cont_count(doc); ++c) {
        const pv_cont_def *cd = rd_cont_at(doc, c);
        if (cd != NULL && cd->box_id == box && cd->box_own && !cd->anon_row && !cd->is_table)
            return cont_min_content_w(cr, w, th, doc, b0, b1, (int)c, content_w, 0);
    }
    return item_min_content_w(cr, w, th, doc, b0, b1, -1, box, box, content_w, 0);
}

/* Automatic minimum size of one flex item (CSS Flexbox 4.5), in the same
 * border-box+margin units flex_item_basis returns -- the floor fx_flex_line must not
 * shrink it below. The RULE lives in fx_auto_min_size (pure, unit-tested); this
 * wrapper only supplies the three measured inputs: the author's own `min-width`, the
 * item's min-content width, and whether the item clips (a scroll container's
 * automatic minimum size is 0, which is what makes `overflow:hidden` truncation
 * work). The min-content pass is skipped whenever it cannot affect the answer, so
 * the common cases cost nothing extra. */
double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 const ui_theme *th, const rd_doc *doc,
                                 size_t b0, size_t b1, const item_sides *sd,
                                 double content_w, int cid, int cont_box) {
    const pv_box_def *d = (sd->box >= 0) ? rd_box_at(doc, (size_t)sd->box) : NULL;
    /* The specified size suggestion is the item's DECLARED width; a flex-basis (`0%`
     * of `flex:1`) is not a size the author specified for the content to respect. */
    double decl = item_declared_basis(doc, sd, content_w);
    double specified = (decl > 0.0) ? decl + sd->ml + sd->mr : -1.0;
    /* A cell's width is a wish: its column is never narrower than its content (CSS 2.1 17.5.2.2). */
    if (d != NULL && d->display == CSS_DISP_TABLE_CELL) specified = -1.0;
    /* box_min_w_set, not box_min_w > 0: `min-width:0` is a declared minimum that
     * switches the automatic one off (Flexbox 4.5) -- the idiom that lets a
     * `flex:1` column shrink beside a fixed sidebar. */
    double author_min = (d != NULL && d->box_min_w_set)
        ? bx_flex_min_clamp(sd->ml + sd->mr, box_min_width(d, content_w),
                            d->box_sizing == CSS_BOXS_BORDER,
                            sd->pl + sd->pr + sd->bl + sd->br, sd->ml + sd->mr)
        : -1.0;
    int scroll = (d != NULL) ? ov_box_clips(d) : 0;
    int min_kw = (d != NULL && d->box_min_w_set > 1) ? d->box_min_w_set : 0;
    if (min_kw == PV_MINW_MAX_CONTENT)
        return item_max_content_outer(cr, w, th, doc, b0, b1, cid, cont_box, sd, content_w, 0);
    if (min_kw != 0) author_min = -1.0;
    double mc = 0.0;
    if (author_min < 0.0 && (!scroll || min_kw != 0)) {
        mc = item_min_content_w(cr, w, th, doc, b0, b1, cid, sd->box, cont_box, content_w, 0)
           + sd->pl + sd->pr + sd->bl + sd->br + sd->ml + sd->mr;
        if (min_kw != 0) return mc;
        mc = cap_outer_w(mc, d, sd->pl + sd->pr + sd->bl + sd->br, sd->ml + sd->mr);
    }
    /* A picture of definite height asks for the width its ratio gives (Flexbox 4.5, transferred
     * size): a `width:320px; height:200px` thumbnail of 533x400 shrinks to 267. */
    const rd_block *pic = (b1 == b0 + 1) ? rd_at(doc, b0) : NULL;
    if (pic != NULL && pic->kind == RD_IMAGE && pic->video_h > 0 && pic->img_h_css) {
        const ui_image *im = find_image(w, pic->href);
        if (im != NULL && im->nat_w > 0 && im->nat_h > 0) {
            repl_edges ed = replaced_edges(doc, pic, FLEX_MEASURE_W);
            double tw = (double)pic->video_h * (double)im->nat_w / (double)im->nat_h + repl_edges_x(&ed)
                      + sd->pl + sd->pr + sd->bl + sd->br + sd->ml + sd->mr;
            if (tw < mc) mc = tw;
        }
    }
    return fx_auto_min_size(mc, specified, author_min, scroll);
}

void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out) {
    const rd_block *bk = rd_at(doc, b0);
    int nested = child_cont_at_level(doc, bk, cid);
    const pv_cont_def *ncd = (nested >= 0) ? rd_cont_at(doc, (size_t)nested) : NULL;
    /* An item that is itself a container: bk is a run INSIDE it and carries the inner level's
     * placement, even when the item is auto-placed; its own rides its descriptor
     * (spec/grid_areas.md 6). */
    if (ncd != NULL)
        *out = (grid_cell){ ncd->item_col_start, ncd->item_col_span,
                            ncd->item_row_start, ncd->item_row_span };
    else
        *out = (grid_cell){ bk->grid_col_start, bk->grid_span, bk->grid_row_start, bk->row_span };
}

void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n) {
    if (cd->is_table || cd->grid_flow != CSS_GF_COLUMN || cd->rows <= 1) return;
    for (size_t i = 0; i < n; ++i)
        if (cell[i].col >= 0 || cell[i].row >= 0 || cell[i].col_span > 1 || cell[i].row_span > 1) return;
    for (size_t i = 0; i < n; ++i) {
        cell[i].col = (int)(i / (size_t)cd->rows);
        cell[i].row = (int)(i % (size_t)cd->rows);
    }
}

/* The template of container cd over ncols columns. The descriptor carries PV_GRID_TRACKS of
 * them: a longer template goes on as its last one, and what is past it is implicit. */
static void grid_template(const pv_cont_def *cd, size_t ncols, int *track, int *minv) {
    size_t named = (cd->cols > 0) ? (size_t)cd->cols : ncols;
    for (size_t i = 0; i < ncols; ++i) {
        size_t s = (i < PV_GRID_TRACKS) ? i : PV_GRID_TRACKS - 1;
        track[i] = (i < named) ? cd->col_w[s] : cd->auto_col;
        minv[i] = (i < named) ? cd->col_min[s] : cd->auto_col_min;
    }
}

double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                          const pv_cont_def *cd, int cid, int bound, const size_t *b0,
                          const size_t *b1, const grid_cell *cell, size_t n, size_t ncols,
                          double gap, double avail, int mode, int depth, double *col_x, double *col_w) {
    if (n > BT_MAX_CHILDREN || ncols == 0 || ncols > BT_MAX_CHILDREN) return -1.0;
    int track[BT_MAX_CHILDREN], minv[BT_MAX_CHILDREN];
    int span[BT_MAX_CHILDREN] = { 0 }, rspan[BT_MAX_CHILDREN] = { 0 };
    int row[BT_MAX_CHILDREN] = { 0 }, col[BT_MAX_CHILDREN] = { 0 };
    size_t prow[BT_MAX_CHILDREN], pcol[BT_MAX_CHILDREN];
    gtk_item items[BT_MAX_CHILDREN];
    grid_template(cd, ncols, track, minv);
    for (size_t i = 0; i < n; ++i) {
        span[i] = cell[i].col_span;
        rspan[i] = cell[i].row_span;
        row[i] = cell[i].row;
        col[i] = cell[i].col;
    }
    if (fx_grid_place_span(n, ncols, span, rspan, row, col, prow, pcol) != FX_OK) return -1.0;
    for (size_t i = 0; i < n; ++i) {
        gtk_item *it = &items[i];
        *it = (gtk_item){ .col = pcol[i], .span = (span[i] > 1) ? (size_t)span[i] : 1 };
        unsigned need = gtk_needs((gtk_mode)mode, track, minv, ncols, ncols, it->col, it->span);
        if (need & 1u) {
            item_sides sd = item_sides_at_level(cr, w, th, doc, b0[i], b1[i], cid, bound, avail);
            const pv_box_def *d = (sd.box >= 0) ? rd_box_at(doc, (size_t)sd.box) : NULL;
            it->scrolls = d != NULL && (ov_box_clips(d) || (d->box_min_w_set == 1 && d->box_min_w == 0))
                        && item_declared_basis(doc, &sd, 0.0) <= 0.0;
            it->min_w = item_min_contribution(cr, w, th, doc, b0[i], b1[i], cid, bound, avail, depth);
        }
        if (need & 2u)
            it->max_w = item_max_contribution(cr, w, th, doc, b0[i], b1[i], cid, bound, avail, depth);
        if (it->max_w < it->min_w) it->max_w = it->min_w;
    }
    return gtk_columns((gtk_mode)mode, avail, ncols, gap, track, minv, ncols, items, n,
                       cd->justify == FX_JUSTIFY_NORMAL, (fx_justify)cd->justify, col_x, col_w);
}

double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                        size_t b0, size_t b1, int cid, int bound, double content_w, int mode,
                        int depth) {
    const pv_cont_def *cd = rd_cont_at(doc, (size_t)cid);
    size_t from[BT_MAX_CHILDREN], to[BT_MAX_CHILDREN], n = 0;
    grid_cell cell[BT_MAX_CHILDREN];
    double col_x[BT_MAX_CHILDREN], col_w[BT_MAX_CHILDREN];
    if (cd == NULL || depth > PV_CONT_DEPTH) return -1.0;
    for (size_t k = b0, e = b0; k < b1 && cont_next_item(doc, cid, b1, &k, &e); k = e) {
        if (item_at_level(doc, rd_at(doc, k), cid) < 0) continue;
        if (n == BT_MAX_CHILDREN) return -1.0;
        from[n] = k;
        to[n] = e;
        grid_item_cell(doc, k, cid, &cell[n]);
        ++n;
    }
    grid_flow_columns(cd, cell, n);
    /* auto-fill in an indefinite width is one repetition (CSS Grid 1 7.2.3.2). */
    size_t ncols = (cd->cols < 0) ? 1 : (size_t)fx_grid_column_count(cd->grid_flow, cd->cols, cd->rows, n);
    return grid_solve_columns(cr, w, th, doc, cd, cid, bound, from, to, cell, n, ncols,
                              (n > 0) ? cont_gap_px(cr, w, th, doc, cd, b0) : 0.0, content_w, mode,
                              depth + 1, col_x, col_w);
}

/* The outermost float of run b inside box root: its id with its founder box in *box, or -1. */
static int float_under(const rd_doc *doc, const rd_block *b, int root, int *box) {
    int in_o = b->float_oid >= 0 && b->float_obox >= 0 && b->float_obox != root && box_under(doc, b->float_obox, root);
    *box = in_o ? b->float_obox : b->float_box;
    if (in_o) return b->float_oid;
    return (b->float_id >= 0 && *box >= 0 && *box != root && box_under(doc, *box, root)) ? b->float_id : -1;
}

/* Max-content width of runs [b0, b1) when box root holds floats: those between two clears stand side by
 * side, with the text of root itself beside them; a block of its own counts alone (CSS Sizing 3 5.1).
 * -1: root holds no float, the runs are plain lines. */
double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                             size_t b0, size_t b1, int root) {
    /* An item without a box of its own: its container's bounds it. */
    if (root < 0 && b0 < b1) {
        int c = rd_at(doc, b0)->cont_id;
        const pv_cont_def *cd = (c >= 0) ? rd_cont_at(doc, (size_t)c) : NULL;
        root = (cd != NULL) ? cd->box_id : -1;
    }
    if (root < 0) return -1.0;
    int box, any = 0;
    for (size_t k = b0; k < b1 && !any; ++k)
        any = !block_leaves_flow(doc, rd_at(doc, k)) && float_under(doc, rd_at(doc, k), root, &box) >= 0;
    if (!any) return -1.0;
    double best = 0.0, line = 0.0;
    for (size_t k = b0; k < b1; ) {
        const rd_block *b = rd_at(doc, k);
        if (block_leaves_flow(doc, b)) { ++k; continue; }
        int id = float_under(doc, b, root, &box), other;
        size_t e = k + 1;
        while (e < b1 && (block_leaves_flow(doc, rd_at(doc, e)) ||
                          float_under(doc, rd_at(doc, e), root, &other) == id)) ++e;
        if (b->clear_before != 0) line = 0.0;
        if (id >= 0) {
            int own = box == b->float_box;
            double dw = own ? float_declared_w(doc, box, b->float_w, 0, 0.0)
                            : float_declared_w(doc, box, b->float_ow, 0, 0.0);
            if (dw <= 0.0)
                dw = measure_inner_w(cr, w, th, doc, k, e, FLEX_MEASURE_W, box) + float_founder_edges(doc, box, 0.0);
            line += dw + (double)(own ? b->float_ml + b->float_mr : b->float_oml + b->float_omr);
        } else {
            double tw = measure_inner_w(cr, w, th, doc, k, e, FLEX_MEASURE_W, root);
            if (b->block_id == root) line += tw;
            else if (tw > best) best = tw;
        }
        if (line > best) best = line;
        k = e;
    }
    return ceil(best);
}
