/* Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5,
 * Flexbox 1 section 4.5 and 9.9.1). spec/flex_layout.md. */
#include "bui_shared.h"

static double box_edges_x(const pv_box_def *d) {
    return box_pad_px(d->pad_l, d->pad_l_pct, 0.0) + box_pad_px(d->pad_r, d->pad_r_pct, 0.0)
         + box_edge_px(d->bord_lw) + box_edge_px(d->bord_rw);
}

/* The outermost box strictly between run `bk` and the item's root box that declares a px width,
 * or -1: whatever it holds, its contribution to the item is that width. */
static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root) {
    int found = -1, id = bk->block_id;
    for (size_t steps = 0; id >= 0 && id != root && steps <= rd_box_count(doc); ++steps) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) break;
        if (box_declared_content_w(d) > 0.0) found = id;
        id = d->parent_id;
    }
    /* Without a root box the walk has no bound: an ancestor of the item could answer. */
    return (root >= 0 && id == root) ? found : -1;
}

/* A replaced element sized by a percentage is compressible: it contributes nothing to a
 * min-content size (Sizing 3 section 5.2.2). */
static int run_compressible(const rd_block *bk) {
    return (bk->kind == RD_SVG || bk->kind == RD_IMAGE) && bk->box_w_pct > 0;
}

/* Min-content width of runs [b0, b1) that belong to no nested container, root box edges out. */
static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                 const rd_doc *doc, size_t b0, size_t b1, int root) {
    double best = 0.0;
    for (size_t k = b0; k < b1; ) {
        const rd_block *bk = rd_at(doc, k);
        int sized = sized_box_below(doc, bk, root);
        double v = 0.0;
        size_t e = k + 1;
        if (sized >= 0) {
            v = box_declared_content_w(rd_box_at(doc, (size_t)sized));
            int id = sized;
            for (unsigned n = 0; id >= 0 && id != root && n < BT_MAX_DEPTH; ++n) {
                const pv_box_def *d = rd_box_at(doc, (size_t)id);
                if (d == NULL) break;
                v += box_edges_x(d);
                id = d->parent_id;
            }
            while (e < b1 && box_path_has(doc, rd_at(doc, e)->block_id, sized)) ++e;
        } else if (!run_compressible(bk) &&
                   /* the empty run that only carries the item's own box has no content */
                   !(root >= 0 && bk->block_id == root && bk->kind == RD_PARAGRAPH &&
                     (bk->text == NULL || bk->text[0] == '\0'))) {
            while (e < b1 && sized_box_below(doc, rd_at(doc, e), root) < 0 &&
                   !run_compressible(rd_at(doc, e)))
                ++e;
            v = measure_item_w_at(cr, w, th, doc, k, e, FLEX_MIN_MEASURE_W)
              + item_inner_inset(doc, k, e, root);
        }
        if (v > best) best = v;
        k = e;
    }
    return best;
}

static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                 const rd_doc *doc, size_t b0, size_t b1, int cid, int root,
                                 int cont_box, double content_w, int depth);

/* Min-content width of nested container cid holding runs [b0, b1): a single-line row needs all
 * of its items side by side, anything that can break or stack needs its widest one. An item's
 * contribution is its outer size, so its declared width counts here (Flexbox 9.9.1). */
static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                 const rd_doc *doc, size_t b0, size_t b1, int cid,
                                 double content_w, int depth) {
    const pv_cont_def *cd = rd_cont_at(doc, (size_t)cid);
    if (cd == NULL || depth > PV_CONT_DEPTH) return 0.0;
    int one_line = cd->display == CSS_DISP_FLEX && !cd->wrap && !cd->anon_row && !cd->is_table
                && cd->direction != CSS_FD_COLUMN && cd->direction != CSS_FD_COLUMN_REVERSE;
    double total = 0.0, best = 0.0;
    size_t n = 0;
    for (size_t k = b0, e = b0; k < b1 && cont_next_item(doc, cid, b1, &k, &e); k = e, ++n) {
        item_sides isd = item_sides_at_level(cr, w, th, doc, k, e, cid, cd->box_id, content_w);
        double edges = isd.pl + isd.pr + isd.bl + isd.br;
        double v = item_declared_basis(doc, &isd, 0.0);
        if (v <= 0.0)
            v = edges + item_min_content_w(cr, w, th, doc, k, e, cid, isd.box, cd->box_id,
                                           content_w, depth + 1);
        v += isd.ml + isd.mr;
        const pv_box_def *d = (isd.box >= 0) ? rd_box_at(doc, (size_t)isd.box) : NULL;
        if (d != NULL && d->box_min_w > 0)
            v = bx_flex_min_clamp(v, (double)d->box_min_w, d->box_sizing == CSS_BOXS_BORDER,
                                  edges, isd.ml + isd.mr);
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
    /* box_min_w_set, not box_min_w > 0: `min-width:0` is a declared minimum that
     * switches the automatic one off (Flexbox 4.5) -- the idiom that lets a
     * `flex:1` column shrink beside a fixed sidebar. */
    double author_min = (d != NULL && d->box_min_w_set)
        ? bx_flex_min_clamp(sd->ml + sd->mr, (double)d->box_min_w,
                            d->box_sizing == CSS_BOXS_BORDER,
                            sd->pl + sd->pr + sd->bl + sd->br, sd->ml + sd->mr)
        : -1.0;
    int scroll = (d != NULL) ? ov_box_clips(d) : 0;
    double mc = 0.0;
    if (author_min < 0.0 && !scroll) {
        mc = item_min_content_w(cr, w, th, doc, b0, b1, cid, sd->box, cont_box, content_w, 0)
           + sd->pl + sd->pr + sd->bl + sd->br + sd->ml + sd->mr;
    }
    return fx_auto_min_size(mc, specified, author_min, scroll);
}
