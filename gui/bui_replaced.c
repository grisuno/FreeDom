/*
 * bui_replaced -- the box of a replaced element (<img>, <svg>, <video>): its own margin, border and
 * padding around the picture, where its row places it, and the effects (transform, opacity, filter,
 * blend) its style composes it with. That box never opens in the flow: whoever paints the picture
 * asks here.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w) {
    repl_edges e;
    memset(&e, 0, sizeof e);
    if (doc == NULL || b == NULL || b->own_box_id < 0) return e;
    const pv_box_def *d = rd_box_at(doc, (size_t)b->own_box_id);
    if (d == NULL) return e;
    e.pl = box_pad_px(d->pad_l, d->pad_l_pct, cb_w);
    e.pr = box_pad_px(d->pad_r, d->pad_r_pct, cb_w);
    e.pt = box_pad_px(d->pad_t, d->pad_t_pct, cb_w);
    e.pb = box_pad_px(d->pad_b, d->pad_b_pct, cb_w);
    e.bl = box_edge_px(d->bord_lw); e.br = box_edge_px(d->bord_rw);
    e.bt = box_edge_px(d->bord_tw); e.bb = box_edge_px(d->bord_bw);
    /* box_l/box_r carry margin + padding (the box's horizontal insets). */
    e.ml = bx_lp_px(d->box_l, d->box_l_pct, cb_w) - e.pl; if (e.ml < 0.0) e.ml = 0.0;
    e.mr = bx_lp_px(d->box_r, d->box_r_pct, cb_w) - e.pr; if (e.mr < 0.0) e.mr = 0.0;
    if (d->box_mt != PV_LEN_UNSET || d->box_mt_pct != 0)
        e.mt = bx_lp_px(d->box_mt, d->box_mt_pct, cb_w);
    if (d->box_mb != PV_LEN_UNSET || d->box_mb_pct != 0)
        e.mb = bx_lp_px(d->box_mb, d->box_mb_pct, cb_w);
    if (e.mt < 0.0) e.mt = 0.0;
    if (e.mb < 0.0) e.mb = 0.0;
    return e;
}

/* Whether b is the root of the out-of-flow subtree doc lays out: the column it is given already is its
 * percentage of the containing block, as a flex item's is. */
int repl_is_oof_root(const rd_doc *doc, const rd_block *b) {
    if (doc == NULL || doc->oof_view_root <= 0 || doc->float_view || b->node_id == DOM_NODE_NONE) return 0;
    const pv_box_def *d = rd_box_at(doc, (size_t)doc->oof_view_root - 1);
    return d != NULL && d->node_id == b->node_id;
}

double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, int flexed) {
    double used = content_w - repl_edges_x(e);
    if (b->box_w_pct <= 0) return used < 1.0 ? 1.0 : used;
    if (!flexed) {
        const pv_box_def *d = (doc != NULL && b->own_box_id >= 0) ? rd_box_at(doc, (size_t)b->own_box_id) : NULL;
        used = content_w * (double)b->box_w_pct / 1000.0;
        if (d != NULL && d->box_sizing == CSS_BOXS_BORDER) used -= e->bl + e->pl + e->pr + e->br;
    }
    if (used < 1.0) used = 1.0;
    return used * 1000.0 / (double)b->box_w_pct;
}

double repl_edges_x(const repl_edges *e) {
    return e->ml + e->bl + e->pl + e->pr + e->br + e->mr;
}

double repl_edges_y(const repl_edges *e) {
    return e->mt + e->bt + e->pt + e->pb + e->bb + e->mb;
}

/* Paints a replaced element's own background and solid borders around its
 * content rect (x, y, cw, ch) -- the frame the edges above reserve. */
void paint_replaced_frame(cairo_t *cr, const rd_doc *doc, const rd_block *b,
                                 const repl_edges *e, double x, double y,
                                 double cw, double ch) {
    if (cr == NULL || doc == NULL || b->own_box_id < 0) return;
    const pv_box_def *d = rd_box_at(doc, (size_t)b->own_box_id);
    if (d == NULL) return;
    double bx = x - e->pl - e->bl, by = y - e->pt - e->bt;
    double bw = cw + e->pl + e->pr + e->bl + e->br;
    double bh = ch + e->pt + e->pb + e->bt + e->bb;
    if (d->bg_rgb >= 0) {
        set_rgb(cr, rgb_from_packed(d->bg_rgb));
        cairo_rectangle(cr, bx + e->bl, by + e->bt, bw - e->bl - e->br, bh - e->bt - e->bb);
        cairo_fill(cr);
    }
    const struct { double w; int c, st; double x, y, rw, rh; } side[4] = {
        { e->bt, d->bord_tc, d->bord_ts, bx, by, bw, e->bt },
        { e->bb, d->bord_bc, d->bord_bs, bx, by + bh - e->bb, bw, e->bb },
        { e->bl, d->bord_lc, d->bord_ls, bx, by, e->bl, bh },
        { e->br, d->bord_rc, d->bord_rs, bx + bw - e->br, by, e->br, bh },
    };
    for (int k = 0; k < 4; ++k) {
        if (!(side[k].w > 0.0) || side[k].st < CSS_BST_SOLID) continue;
        set_packed_rgba(cr, side[k].c >= 0 ? side[k].c : 0);
        cairo_rectangle(cr, side[k].x, side[k].y, side[k].rw, side[k].rh);
        cairo_fill(cr);
    }
}

/* How far a picture on a row of its own moves into the free space of its column: the two auto
 * margins of a block split it (CSS 2.1 10.3.4), else the inherited text-align places it. */
double repl_row_shift(const rd_doc *doc, const rd_block *b, double slack) {
    if (!(slack > 0.0)) return 0.0;
    const pv_box_def *d = (doc != NULL && b->own_box_id >= 0) ? rd_box_at(doc, (size_t)b->own_box_id)
                                                              : NULL;
    if (d != NULL && d->box_center) return slack / 2.0;
    if (b->text_align == CSS_ALIGN_CENTER) return slack / 2.0;
    return (b->text_align == CSS_ALIGN_RIGHT) ? slack : 0.0;
}

/* The part of an inline picture h px tall (margin box) above the baseline: all of it, unless its
 * vertical-align says otherwise (CSS 2.1 10.8.1). `middle` is half the parent's x-height above the
 * baseline; a length raises the bottom edge by that much. */
double repl_ascent(const rd_block *b, double h, double font_px) {
    const double x_height = 0.52;                        /* of the sans face every page falls back to */
    if (PV_VALIGN_IS_LEN(b->valign)) return h + (double)PV_VALIGN_PX(b->valign);
    if (b->valign == CSS_VA_MIDDLE) return h / 2.0 + font_px * x_height / 2.0;
    if (b->valign == CSS_VA_SUB)    return h - font_px * 0.2;
    if (b->valign == CSS_VA_SUPER)  return h + font_px * 0.34;
    return h;
}

/* Opens the group a replaced element composes in; repl_fx_end closes it. (x, y, cw, ch) is the
 * picture. Returns 0 when the element renders nothing (a singular transform). */
int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
                  double x, double y, double cw, double ch, repl_fx *fx) {
    fx->def = NULL;
    const pv_box_def *d = (b->own_box_id >= 0) ? rd_box_at(w->doc, (size_t)b->own_box_id) : NULL;
    if (d == NULL || !box_forms_stacking_context(d)) return 1;
    memset(&fx->box, 0, sizeof fx->box);
    fx->box.block_id = b->own_box_id;
    fx->box.x = x - e->pl - e->bl;
    fx->box.top = y - e->pt - e->bt;
    fx->box.w = cw + e->pl + e->pr + e->bl + e->br;
    fx->box.h = ch + e->pt + e->pb + e->bt + e->bb;
    cairo_matrix_t m;
    if (!box_transform_matrix(d, fx->box.x, fx->box.top, fx->box.w, fx->box.h, &m,
                              (int64_t)(now_ms() - w->page_load_mono_ms)))
        return 0;
    bui_paint_backdrop_blur(cr, d, fx->box.x, fx->box.top, fx->box.w, fx->box.h);
    fx->def = d;
    cairo_push_group(cr);
    cairo_save(cr);
    cairo_transform(cr, &m);
    return 1;
}

void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx) {
    if (fx->def == NULL) return;
    cairo_restore(cr);
    bui_pop_group_composite(cr, fx->def, now_ms() - w->page_load_mono_ms, &fx->box, 0.0, 0.0, NULL);
}

/* Draws one SVG block into an arbitrary rect. Shared by the row painter and the
 * inline-fragment painter so an <svg> looks the same whether it owns a row or
 * flows inside a line. cur is the resolved currentColor. */
static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         double dx, double dy, double dw, double dh) {
    if (blk == NULL || blk->text == NULL) return;
    /* Parse per paint: the markup is small, the parser is pure and bounded, and
     * keeping no cache means a re-render can never paint stale geometry. */
    sv_image *img = (sv_image *)calloc(1, sizeof *img);
    if (img == NULL) return;
    /* A shape nobody gave a `fill` is black (SVG 2 13.3), whatever the text colour around it:
     * an icon follows the text only by saying `currentColor`, in the markup or in CSS (the
     * worker writes a CSS fill into the markup). */
    if (sv_parse_box(blk->text, strlen(blk->text), img, 0x000000, dw, dh) == SV_OK)
        svp_draw(cr, img, dx, dy, dw, dh, cur);
    free(img);
}

/* Resolves currentColor for a replaced element: the run's own author colour when
 * it has one, else the theme's text colour, so a monochrome icon matches the
 * prose around it in every theme. */
static int replaced_current_color(const browser_window *w, const rd_block *blk) {
    if (blk != NULL && blk->fg_rgb >= 0) return blk->fg_rgb;
    ui_rgb tc = w->theme.text;
    return ((int)(tc.r * 255.0 + 0.5) << 16)
         | ((int)(tc.g * 255.0 + 0.5) << 8)
         |  (int)(tc.b * 255.0 + 0.5);
}

/* Paints an <svg> in its MARGIN box: the picture inside its own edges, framed by them. */
void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                          double x, double y, double ow, double oh, double cb_w) {
    repl_edges ed = replaced_edges(w->doc, blk, cb_w);
    double cw = ow - repl_edges_x(&ed), ch = oh - repl_edges_y(&ed);
    if (cw <= 0.0 || ch <= 0.0) return;
    double cx = x + ed.ml + ed.bl + ed.pl, cy = y + ed.mt + ed.bt + ed.pt;
    repl_fx fx;
    if (!repl_fx_begin(cr, w, blk, &ed, cx, cy, cw, ch, &fx)) return;
    paint_replaced_frame(cr, w->doc, blk, &ed, cx, cy, cw, ch);
    paint_svg_at(cr, blk, replaced_current_color(w, blk), cx, cy, cw, ch);
    repl_fx_end(cr, w, &fx);
}
