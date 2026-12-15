/*
 * bui_mse -- the pictures of the page's MediaSource players in the window (spec/mse.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"

/* Repaints of the whole window cost more than a frame interval on heavy pages: at most one per
 * this many times its own measured cost, so scripts and sound keep their share of the time. */
#define MSE_PAINT_SHARE 2u
#define MSE_MIN_GAP_MS  15u

static void mse_answer(void *ctx, const mw_req *q, mw_rep *rep) { msp_request((msp_hub *)ctx, q, rep); }
static void mse_release(void *ctx) { msp_unref((msp_hub *)ctx); }

/* The player hub of a document about to load; the tab holds its own reference. NULL: the page finds
 * no media engine. */
msp_hub *mse_for_tab(tab *t) {
    msp_hub *h = msp_new(1);
    if (h != NULL) tab_set_mse(t, mse_answer, msp_ref(h), mse_release);
    return h;
}

/* fh_engine_open / fh_engine_close: each frame's document plays on a hub of its own. */
void *mse_for_frame(tab *t) { return mse_for_tab(t); }
void mse_close_frame(void *engine) {
    msp_stop((msp_hub *)engine);
    msp_unref((msp_hub *)engine);
}

/* Paints the current picture of this <video> fitted and centred in its box; 0 when it has none. */
int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,
                    double x, double y, double wd, double h) {
    int fw = 0, fh = 0;
    if (w->live.mse == NULL || blk->node_id == DOM_NODE_NONE || wd <= 0.0 || h <= 0.0) return 0;
    const uint8_t *px = msp_lock_frame(w->live.mse, (int)blk->node_id, &fw, &fh);
    if (px == NULL) return 0;
    /* Cairo only reads a source surface; the const is the player's. */
    cairo_surface_t *s = cairo_image_surface_create_for_data((unsigned char *)(uintptr_t)px,
                                                             CAIRO_FORMAT_RGB24, fw, fh, fw * 4);
    int ok = cairo_surface_status(s) == CAIRO_STATUS_SUCCESS;
    if (ok) {
        double k = fmin(wd / fw, h / fh);
        cairo_save(cr);
        cairo_rectangle(cr, x, y, wd, h);
        cairo_clip(cr);
        cairo_translate(cr, x + (wd - fw * k) / 2.0, y + (h - fh * k) / 2.0);
        cairo_scale(cr, k, k);
        cairo_set_source_surface(cr, s, 0.0, 0.0);
        cairo_pattern_set_filter(cairo_get_source(cr), CAIRO_FILTER_BILINEAR);
        cairo_pattern_set_extend(cairo_get_source(cr), CAIRO_EXTEND_PAD);
        cairo_rectangle(cr, 0, 0, fw, fh);
        cairo_fill(cr);
        cairo_restore(cr);
    }
    cairo_surface_destroy(s);
    msp_unlock_frame(w->live.mse);
    return ok;
}

static uint64_t mse_gap(const browser_window *w) {
    uint64_t gap = w->live.mse_paint_cost_ms * MSE_PAINT_SHARE;
    return gap < MSE_MIN_GAP_MS ? MSE_MIN_GAP_MS : gap;
}

/* How long the event loop may sleep before mse_step has something to do; -1 = nothing plays. */
int mse_timeout(browser_window *w, uint64_t now) {
    int ms = msp_next_ms(w->live.mse);
    for (int i = 0; w->live.frames != NULL && i < FBK_MAX_FRAMES; ++i) {
        int f = msp_next_ms((msp_hub *)fh_engine_at(w->live.frames, i));
        if (f >= 0 && (ms < 0 || f < ms)) ms = f;
    }
    uint64_t due = w->live.mse_paint_ms + mse_gap(w);
    if (ms >= 0 && due > now && (uint64_t)ms < due - now) ms = (int)(due - now);
    return ms;
}

void mse_step(browser_window *w) {
    uint64_t t0 = now_ms();
    if (t0 < w->live.mse_paint_ms + mse_gap(w)) return;
    int paint = msp_advance(w->live.mse);
    for (int i = 0; w->live.frames != NULL && i < FBK_MAX_FRAMES; ++i) {
        msp_hub *h = (msp_hub *)fh_engine_at(w->live.frames, i);
        if (!msp_advance(h)) continue;
        repaint_frames_of(w, h);
        paint = 1;
    }
    if (!paint) return;
    redraw(w);
    w->live.mse_paint_ms = t0;
    w->live.mse_paint_cost_ms = now_ms() - t0;
}

/* The used size of a <video>'s content box (CSS 2.1 10.3.2, 10.6.2): the declared axes, the other
 * one by the aspect ratio of its media -- 300x150 until that is known (HTML 4.8.8). */
void video_display_size(const browser_window *w, const rd_block *blk, double box_w,
                        double *dw, double *dh) {
    int nw = 0, nh = 0;
    if (!msp_video_size(w->live.mse, (int)blk->node_id, &nw, &nh)) {
        const ui_image *pi = (blk->poster_src != NULL) ? find_image(w, blk->poster_src) : NULL;
        int has = pi != NULL && pi->nat_w > 0 && pi->nat_h > 0;
        nw = has ? pi->nat_w : 300;
        nh = has ? pi->nat_h : 150;
    }
    double ratio = (double)nh / (double)nw;
    int set_w = blk->video_w > 0 || blk->box_w_pct > 0, set_h = blk->video_h > 0;
    double wd = blk->box_w_pct > 0 ? box_w * (double)blk->box_w_pct / 1000.0 : (double)blk->video_w;
    double h = (double)blk->video_h;
    if (!set_w) wd = set_h ? h / ratio : (double)nw;
    if (!set_h) h = wd * ratio;
    if (!blk->img_h_css && wd > box_w && box_w >= 1.0) { h *= box_w / wd; wd = box_w; }
    *dw = fmax(wd, 1.0);
    *dh = fmax(h, 1.0);
}

/* Where a video row's content box lands: inside its own margin, border and padding. One answer for
 * the painter, the pointer and the page's geometry. */
void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
                    double content_w, double *x, double *y, double *dw, double *dh) {
    repl_edges ed = replaced_edges(w->doc, blk, content_w);
    double box_w = content_w - repl_edges_x(&ed);
    video_display_size(w, blk, box_w, dw, dh);
    double slack = box_w - *dw, ax = 0.0;
    if (slack > 0.0 && blk->text_align == CSS_ALIGN_CENTER) ax = slack / 2.0;
    else if (slack > 0.0 && blk->text_align == CSS_ALIGN_RIGHT) ax = slack;
    *x = left + ed.ml + ed.bl + ed.pl + ax;
    *y = ry + ed.mt + ed.bt + ed.pt;
}
