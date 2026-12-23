/*
 * bui_fade -- the compositing groups the window's painter opens (spec/compositor.md "Grupos abiertos").
 *
 * Boxes, rows and positioned boxes are painted from flat lists, so the group of an ancestor may or may
 * not be open when something inside it is painted. browser_window.fade_open lists the boxes whose group
 * is: whatever is painted takes the opacity of the others on its chain, and of none twice.
 */
#include "bui_shared.h"

/* The box's opacity at elapsed_ms (its animation included), 0..1. */
double box_alpha_now(const pv_box_def *def, uint64_t elapsed_ms) {
    int eff_opacity = (def ? def->opacity : -1);
    if (def && def->anim_duration_ms > 0) {
        int ekind = (def->anim_timing >= 0 && def->anim_timing < IP_EASE_COUNT)
                  ? def->anim_timing : IP_EASE_LINEAR;
        ip_ease_fn ease = { .kind = ekind, .steps_n = 1, .steps_dir = 0 };
        int kf_n = 0;
        ip_keyframe kf_buf[8];
        if (def->anim_nkf > 0) {
            int nk = def->anim_nkf;
            if (nk > 8) nk = 8;
            for (int k = 0; k < nk; ++k) {
                kf_buf[k].pct = (double)def->anim_kf_pct[k] / 100.0;
                kf_buf[k].val = (double)def->anim_kf_val[k];
            }
            kf_n = nk;
        }
        if (kf_n < 2) {
            kf_buf[0] = (ip_keyframe){0.0, 0.0};
            kf_buf[1] = (ip_keyframe){100.0, 100.0};
            kf_n = 2;
        }
        int iters = def->anim_iterations > 0 ? def->anim_iterations
                  : def->anim_iterations == -1 ? IP_ITERATION_INFINITE
                  : 1;
        /* Phase R4: wire anim_direction (0=normal, 1=reverse, 2=alternate,
         * 3=alternate-reverse, -1=default=normal), anim_fill_mode (-1=default=
         * forwards), and anim_delay_ms (delay before start). */
        int dir = (def->anim_direction >= 0 && def->anim_direction <= 3)
                ? def->anim_direction : IP_DIR_NORMAL;
        int fill = (def->anim_fill_mode >= 0) ? def->anim_fill_mode : IP_FILL_FORWARDS;
        double delay = (def->anim_delay_ms > 0) ? (double)def->anim_delay_ms : 0.0;
        ip_anim a;
        ip_anim_init(&a, IP_VAL_SCALAR, &ease, kf_buf, kf_n,
                     (double)def->anim_duration_ms, delay,
                     iters, dir, fill);
        ip_anim_tick(&a, (double)elapsed_ms);
        int anim = (int)ip_anim_current(&a);
        if (anim >= 0 && anim <= 100) eff_opacity = anim;
    }
    return (eff_opacity >= 0 && eff_opacity < 100)
                 ? (double)eff_opacity / 100.0 : 1.0;
}

/* Whether any box of the document blends with what is behind it: then a stacking context has to
 * stay a group, or the blend would reach through it (CSS Compositing 1 section 3.2). */
static int doc_blends(browser_window *w) {
    if (w->blend_doc != w->doc || w->blend_serial != w->doc_serial) {
        w->blend_doc = w->doc;
        w->blend_serial = w->doc_serial;
        w->blend_any = 0;
        for (size_t i = 0; i < rd_box_count(w->doc) && !w->blend_any; ++i)
            w->blend_any = rd_box_at(w->doc, i)->mix_blend > CSS_MB_NORMAL;
    }
    return w->blend_any;
}

static int box_filters(const pv_box_def *def) {
    return def->filter_blur > 0 || def->filter_grayscale > 0 || def->filter_brightness > 0
           || def->filter_contrast > 0 || def->filter_sepia > 0 || def->filter_invert > 0
           || def->filter_saturate > 0 || def->filter_hue_rotate > 0 || def->filter_drop_color >= 0;
}

/* Opens the group the stacking context `def` composes in, only if composing it as a unit can change a
 * pixel: painted back opaque, unblended, unfiltered and unmasked it is what painting straight onto
 * the page gives. Each group is a surface the size of the window, cleared and copied back, so the
 * needless ones were a third of every frame on GitHub. Returns what bui_group_end needs. */
int bui_group_begin(cairo_t *cr, browser_window *w, int bid) {
    const pv_box_def *def = rd_box_at(w->doc, (size_t)bid);
    for (int i = 0; i < w->nfade_open; ++i) if (w->fade_open[i] == bid) return 0;   /* the caller's */
    if (!box_filters(def) && def->mask_n <= 0 && def->mix_blend <= CSS_MB_NORMAL
        && box_alpha_now(def, now_ms() - w->page_load_mono_ms) >= 1.0 && !doc_blends(w)) return 0;
    if (w->nfade_open >= UI_FADE_MAX) return 0;
    w->fade_open[w->nfade_open++] = bid;
    cairo_push_group(cr);
    return w->nfade_open;
}

void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx,
                   double ox, double oy, const bui_mask_ctx *mc) {
    if (open <= 0) return;
    w->nfade_open = open - 1;
    bui_pop_group_composite(cr, rd_box_at(w->doc, (size_t)w->fade_open[open - 1]),
                            now_ms() - w->page_load_mono_ms, bx, ox, oy, mc);
}

/* The product of the opacities of `box` and the boxes around it, up to `stop` (excluded; -1 = the root),
 * without those already open, which it marks open (CSS Color 4 section 3.2: opacity groups an element
 * with its whole subtree). */
static double fade_chain(browser_window *w, int box, int stop) {
    size_t nbox = rd_box_count(w->doc);
    uint64_t elapsed = now_ms() - w->page_load_mono_ms;
    double alpha = 1.0;
    for (size_t guard = 0; box >= 0 && box != stop && (size_t)box < nbox && alpha > 0.0 && guard < nbox; ++guard) {
        const pv_box_def *d = rd_box_at(w->doc, (size_t)box);
        double a = box_alpha_now(d, elapsed);
        int open = 0;
        for (int i = 0; a < 1.0 && i < w->nfade_open && !open; ++i) open = w->fade_open[i] == box;
        if (a < 1.0 && !open && (a <= 0.0 || w->nfade_open < UI_FADE_MAX)) {
            alpha *= a;
            if (a > 0.0) w->fade_open[w->nfade_open++] = box;
        }
        box = d->parent_id;
    }
    return alpha;
}

static int fade_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f) {
    f->mark = w->nfade_open;
    f->alpha = fade_chain(w, box, stop);
    if (f->alpha <= 0.0) { w->nfade_open = f->mark; return 0; }
    if (f->alpha < 1.0) cairo_push_group(cr);
    return 1;
}

/* Opens one group for the opacities around `box` that no open group applies; 0 = nothing shows. */
int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f) {
    const pv_box_def *d = (box >= 0) ? rd_box_at(w->doc, (size_t)box) : NULL;
    return fade_open(cr, w, d != NULL ? d->parent_id : -1, stop, f);
}

/* The same with the opacity of `box` itself, for what paints apart from it (its negative-z children). */
int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f) {
    const pv_box_def *d = rd_box_at(w->doc, (size_t)box);
    return fade_open(cr, w, box, d != NULL ? d->parent_id : -1, f);
}

/* The group of a whole deferred subtree (bt_defer_roots; root < 0: none). A root whose own filter, mask or
 * blend makes its group is left to bui_group_begin. Closed with flow_group_close; 0 = nothing shows. */
int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f) {
    f->mark = w->nfade_open;
    f->alpha = 1.0;
    const pv_box_def *d = (root >= 0) ? rd_box_at(w->doc, (size_t)root) : NULL;
    if (d == NULL || box_filters(d) || d->mask_n > 0 || d->mix_blend > CSS_MB_NORMAL) return 1;
    return flow_group_open_self(cr, w, root, f);
}

/* For a row at ry of `box`: its own box counts, unless it is the picture's, whose effects are
 * repl_fx_begin's. The group is only as tall as the row and what its glyphs may overhang. */
int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, flow_fade *f) {
    if (r->blk != NULL && r->blk->own_box_id == box && box >= 0) box = rd_box_at(w->doc, (size_t)box)->parent_id;
    double x0, y0, x1, y1, reach = r->height + UI_FADE_REACH;
    f->mark = w->nfade_open;
    f->alpha = fade_chain(w, box, stop);
    if (f->alpha <= 0.0) { w->nfade_open = f->mark; return 0; }
    if (f->alpha >= 1.0) return 1;
    cairo_save(cr);
    cairo_clip_extents(cr, &x0, &y0, &x1, &y1);
    cairo_rectangle(cr, x0, ry - reach, x1 - x0, r->height + 2.0 * reach);
    cairo_clip(cr);
    cairo_push_group(cr);
    return 1;
}

void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f) {
    w->nfade_open = f->mark;
    if (f->alpha >= 1.0) return;
    cairo_pop_group_to_source(cr);
    cairo_paint_with_alpha(cr, f->alpha);
}

void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f) {
    flow_group_close(cr, w, f);
    if (f->alpha < 1.0) cairo_restore(cr);
}
