/*
 * bui_xform -- where CSS transforms put a box (CSS Transforms 1): its own matrix, the one its
 * ancestors add, and the way back for a hit test. One matrix for the painter, the pointer and the
 * geometry a page reads (spec/compositor.md, spec/box_hit.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"

enum { XF_MAX_NEST = 32 };   /* transformed ancestors composed; more are left out */

int box_is_transformed(const pv_box_def *d) {
    return d->transform_tx != PV_LEN_UNSET || d->transform_ty != PV_LEN_UNSET ||
           d->transform_tx_pct != 0 || d->transform_ty_pct != 0 ||
           d->transform_sx != PV_LEN_UNSET || d->transform_sy != PV_LEN_UNSET ||
           d->transform_rotate != PV_LEN_UNSET || d->transform_skx != PV_LEN_UNSET ||
           d->transform_sky != PV_LEN_UNSET;
}

/* transform (M1.2 translate; M1.2b scale/rotate; M1.2c skew + origin): builds
 * the box's full 2D affine transform -- translate, then (pivoted) rotate,
 * scale and skew -- as a Cairo matrix. The pivot is transform-origin
 * (percents of the box; PV_LEN_UNSET = the CSS default 50% center). Skew
 * angles whose tangent is non-finite or enormous (~90deg mod 180) degrade to
 * identity -- never non-finite coordinates inside Cairo. Identity when the box
 * has no transform, so callers can apply it unconditionally with no visual
 * change for the untransformed common case. box_x/box_y are the box's
 * DEVICE-space top-left (e.g. ox+bx->x, oy+bx->top -- what
 * paint_box_decoration receives). Forward application (cairo_transform around
 * a box's paint calls) lives at the three call sites below; hit-testing (the
 * inverse) is out of scope for this increment, see include/page_view.h
 * pv_box_def. */
static double bui_skew_tan(int deg) {
    if (deg == PV_LEN_UNSET || deg == 0) return 0.0;
    double t = tan((double)deg * (M_PI / 180.0));
    if (!isfinite(t) || t > 1e3 || t < -1e3) return 0.0;
    return t;
}

int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,
                                double box_w, double box_h, cairo_matrix_t *m,
                                int64_t elapsed_ms) {
    cairo_matrix_init_identity(m);
    if (def == NULL) return 1;
    /* A translate() percentage measures the box's OWN border box (CSS
     * Transforms 1 section 8), not any containing block -- which is exactly why
     * `translate(-50%,-50%)` recentres a box of any size on the point that
     * `left:50%; top:50%` put its corner at. */
    double tx = bx_lp_px(def->transform_tx, def->transform_tx_pct, box_w);
    double ty = bx_lp_px(def->transform_ty, def->transform_ty_pct, box_h);
    double sx = (def->transform_sx != PV_LEN_UNSET) ? (double)def->transform_sx / 100.0 : 1.0;
    double sy = (def->transform_sy != PV_LEN_UNSET) ? (double)def->transform_sy / 100.0 : 1.0;
    double rot = (def->transform_rotate != PV_LEN_UNSET)
               ? (double)def->transform_rotate * (M_PI / 180.0) : 0.0;
    /* Phase R1d: @keyframes transform animation overrides */
    if (elapsed_ms > 0 && def->anim_duration_ms > 0 && def->anim_nkf > 0) {
        /* Build progress keyframes: 0% → 100% */
        ip_keyframe prog_kf[2] = { {0.0, 0.0}, {100.0, 100.0} };
        int ekind = (def->anim_timing >= 0 && def->anim_timing < IP_EASE_COUNT)
                  ? def->anim_timing : IP_EASE_LINEAR;
        ip_ease_fn ease = { .kind = ekind, .steps_n = 1, .steps_dir = 0 };
        int iters = def->anim_iterations > 0 ? def->anim_iterations
                  : def->anim_iterations == -1 ? IP_ITERATION_INFINITE : 1;
        int dir = (def->anim_direction >= 0 && def->anim_direction <= 3)
                ? def->anim_direction : IP_DIR_NORMAL;
        int fill = (def->anim_fill_mode >= 0) ? def->anim_fill_mode : IP_FILL_FORWARDS;
        double delay = (def->anim_delay_ms > 0) ? (double)def->anim_delay_ms : 0.0;
        ip_anim a;
        ip_anim_init(&a, IP_VAL_SCALAR, &ease, prog_kf, 2,
                     (double)def->anim_duration_ms, delay, iters, dir, fill);
        ip_anim_tick(&a, (double)elapsed_ms);
        double progress = ip_anim_current(&a);
        /* Interpolate each transform component that has keyframes */
        ip_keyframe comp_kf[8];
        int nkf;
        /* Translate X */
        nkf = 0;
        for (int k = 0; k < def->anim_nkf && k < 8; ++k) {
            if (def->anim_kf_tx[k] != PV_LEN_UNSET) {
                comp_kf[nkf].pct = (double)def->anim_kf_pct[k] / 100.0;
                comp_kf[nkf].val = (double)def->anim_kf_tx[k];
                ++nkf;
            }
        }
        if (nkf > 0) tx = ip_kf_interp(IP_VAL_SCALAR, comp_kf, nkf, progress);
        /* Translate Y */
        nkf = 0;
        for (int k = 0; k < def->anim_nkf && k < 8; ++k) {
            if (def->anim_kf_ty[k] != PV_LEN_UNSET) {
                comp_kf[nkf].pct = (double)def->anim_kf_pct[k] / 100.0;
                comp_kf[nkf].val = (double)def->anim_kf_ty[k];
                ++nkf;
            }
        }
        if (nkf > 0) ty = ip_kf_interp(IP_VAL_SCALAR, comp_kf, nkf, progress);
        /* Scale X */
        nkf = 0;
        for (int k = 0; k < def->anim_nkf && k < 8; ++k) {
            if (def->anim_kf_sx[k] != 0 || def->anim_nkf <= 1) {
                comp_kf[nkf].pct = (double)def->anim_kf_pct[k] / 100.0;
                comp_kf[nkf].val = (def->anim_kf_sx[k] != 0)
                    ? (double)def->anim_kf_sx[k] / 100.0 : 0.0;
                ++nkf;
            }
        }
        if (nkf > 0) sx = ip_kf_interp(IP_VAL_SCALAR, comp_kf, nkf, progress);
        /* Scale Y */
        nkf = 0;
        for (int k = 0; k < def->anim_nkf && k < 8; ++k) {
            if (def->anim_kf_sy[k] != 0 || def->anim_nkf <= 1) {
                comp_kf[nkf].pct = (double)def->anim_kf_pct[k] / 100.0;
                comp_kf[nkf].val = (def->anim_kf_sy[k] != 0)
                    ? (double)def->anim_kf_sy[k] / 100.0 : 0.0;
                ++nkf;
            }
        }
        if (nkf > 0) sy = ip_kf_interp(IP_VAL_SCALAR, comp_kf, nkf, progress);
        /* Rotate */
        nkf = 0;
        for (int k = 0; k < def->anim_nkf && k < 8; ++k) {
            if (def->anim_kf_rot[k] != 0 || def->anim_nkf <= 1) {
                comp_kf[nkf].pct = (double)def->anim_kf_pct[k] / 100.0;
                comp_kf[nkf].val = (double)def->anim_kf_rot[k];
                ++nkf;
            }
        }
        if (nkf > 0) {
            double rot_deg = ip_kf_interp(IP_VAL_SCALAR, comp_kf, nkf, progress);
            rot = rot_deg * (M_PI / 180.0);
        }
    }
    double skx_t = bui_skew_tan(def->transform_skx);
    double sky_t = bui_skew_tan(def->transform_sky);
    if (tx == 0.0 && ty == 0.0 && sx == 1.0 && sy == 1.0 && rot == 0.0 &&
        skx_t == 0.0 && sky_t == 0.0) return 1;
    /* transform-origin (M1.2c): percents of the box; unset = 50% center. */
    double opx = (def->transform_ox != PV_LEN_UNSET) ? (double)def->transform_ox : 50.0;
    double opy = (def->transform_oy != PV_LEN_UNSET) ? (double)def->transform_oy : 50.0;
    double cx = box_x + box_w * (opx / 100.0), cy = box_y + box_h * (opy / 100.0);
    cairo_matrix_translate(m, tx, ty);
    cairo_matrix_translate(m, cx, cy);
    cairo_matrix_rotate(m, rot);
    cairo_matrix_scale(m, sx, sy);
    if (skx_t != 0.0 || sky_t != 0.0) {
        /* Shear applies innermost of the pivoted pipeline (T-P-R-S-K-P inverse):
         * matches the parse-time matrix() QR decomposition M = R-S-K. */
        cairo_matrix_t k = { 1.0, sky_t, skx_t, 1.0, 0.0, 0.0 };
        cairo_matrix_multiply(m, &k, m);
    }
    cairo_matrix_translate(m, -cx, -cy);
    /* A non-invertible matrix (scaleX(0): every empty progress bar) means the
     * element is not rendered (CSS Transforms 1 section 6). It must never reach
     * cairo_transform: that puts the context into a STICKY error state and every
     * later paint of the page is silently dropped. */
    cairo_matrix_t inv = *m;
    if (cairo_matrix_invert(&inv) != CAIRO_STATUS_SUCCESS) {
        cairo_matrix_init_identity(m);
        return 0;
    }
    return 1;
}

/* The matrix the transforms of box `id` and of the boxes around it (up to `stop`, exclusive; -1 = the
 * page) put on what lies inside `id`, laid out in L at (left, origin): a transform moves the box and
 * everything inside it (section 3). FLOW_STILL leaves the identity in *m; FLOW_NOT_RENDERED: one of
 * them is singular. */
int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left,
                double origin, cairo_matrix_t *m) {
    int chain[XF_MAX_NEST], n = 0;
    size_t nbox = rd_box_count(w->doc);
    cairo_matrix_init_identity(m);
    for (size_t guard = 0; id >= 0 && id != stop && (size_t)id < nbox && n < XF_MAX_NEST && guard < nbox; ++guard) {
        const pv_box_def *d = rd_box_at(w->doc, (size_t)id);
        if (box_is_transformed(d)) chain[n++] = id;
        id = d->parent_id;
    }
    if (n == 0) return FLOW_STILL;
    int64_t elapsed = (int64_t)(now_ms() - w->page_load_mono_ms);
    for (int k = 0; k < n; ++k) {                       /* innermost first */
        rc_box r;
        cairo_matrix_t own;
        if (!ov_box_bounds(w->doc, L, chain[k], &r)) continue;
        if (!box_transform_matrix(rd_box_at(w->doc, (size_t)chain[k]), left + r.x, origin + r.top,
                                  r.w, r.h, &own, elapsed))
            return FLOW_NOT_RENDERED;
        cairo_matrix_multiply(m, m, &own);
    }
    return FLOW_MOVED;
}

/* The visible band [*y, *y + *h) as content painted under m sees it: the bounding box of the
 * viewport taken back through the transform. Testing rows where they were laid out instead dropped
 * the lower half of every `top:50%; translateY(-50%)` dialog. */
void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h) {
    cairo_matrix_t inv = *m;
    if (cairo_matrix_invert(&inv) != CAIRO_STATUS_SUCCESS) return;
    double lo = 0.0, hi = 0.0;
    for (int k = 0; k < 4; ++k) {
        double px = left + ((k & 1) ? page_w : 0.0), py = *y + ((k & 2) ? *h : 0.0);
        cairo_matrix_transform_point(&inv, &px, &py);
        if (k == 0 || py < lo) lo = py;
        if (k == 0 || py > hi) hi = py;
    }
    *y = lo;
    *h = hi - lo;
}

/* Whether the span [y, y + h) of box `id`, grown by `ink`, shows in the band [top, top + band_h) once
 * the transforms of `id` and those around it moved it. *m gets that matrix (identity when none). */
int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left,
                    double origin, double page_w, double y, double h, double ink, double top,
                    double band_h, cairo_matrix_t *m) {
    int moved = flow_matrix(w, L, id, stop, left, origin, m);
    if (moved == FLOW_NOT_RENDERED) return 0;
    if (moved == FLOW_MOVED) cull_band(m, left, page_w, &top, &band_h);
    return cx_span_visible(y, h, ink, top, band_h);
}

/* The transform paint_positioned_one puts on positioned box pb (its ancestors', then its own when it
 * forms a group), as one matrix from its layout space to the window. *any = 0 when there is none (m is
 * the identity). `origin` already carries the pinned scroll. 0 when the box renders nothing. */
int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
                      double left, double origin, cairo_matrix_t *m, int *any) {
    const pv_box_def *def = rd_box_at(w->doc, pb->box_index);
    cairo_matrix_init_identity(m);
    *any = 0;
    if (def == NULL) return 0;
    int moved = flow_matrix(w, L, def->parent_id, -1, left, origin, m);
    if (moved == FLOW_NOT_RENDERED) return 0;
    *any = (moved == FLOW_MOVED) || box_is_transformed(def);
    if (box_is_transformed(def)) {
        cairo_matrix_t own;
        if (!box_transform_matrix(def, left + pb->x, origin + pb->y, pb->w, pb->h, &own,
                                  (int64_t)(now_ms() - w->page_load_mono_ms))) return 0;
        cairo_matrix_multiply(m, &own, m);
    }
    return 1;
}

/* Maps the window point (*px, *py) into positioned box pb's untransformed layout space, so a hit lands on
 * what is painted: a `top:50%; translateY(-50%)` login modal took every click half its height too high. */
int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
                         double left, double origin, double *px, double *py) {
    cairo_matrix_t m;
    int any;
    if (!positioned_matrix(w, L, pb, left, origin, &m, &any)) return 0;
    if (!any) return 1;
    if (cairo_matrix_invert(&m) != CAIRO_STATUS_SUCCESS) return 0;
    cairo_matrix_transform_point(&m, px, py);
    return 1;
}

/* The transforms a fragment has beyond its row's: those of the inline-level boxes it sits in, up to
 * the box that owns the row. FLOW_STILL when it has none. */
int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f,
                double left, double origin, cairo_matrix_t *m) {
    int owner = row_owner_block_id(L, r);
    if (f->block_id == owner || f->block_id < 0 || w->doc == NULL ||
        (owner >= 0 && !box_within(w->doc, f->block_id, owner))) {
        cairo_matrix_init_identity(m);
        return FLOW_STILL;
    }
    return flow_matrix(w, L, f->block_id, owner, left, origin, m);
}

/* Maps (*px, *py) into the space box `id`'s content was laid out in, back through its transforms and
 * those around it up to `stop` (exclusive); 0 when it renders nothing. */
int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left,
                   double origin, double *px, double *py) {
    cairo_matrix_t m;
    int moved = flow_matrix(w, L, id, stop, left, origin, &m);
    if (moved == FLOW_NOT_RENDERED) return 0;
    if (moved == FLOW_STILL) return 1;
    if (cairo_matrix_invert(&m) != CAIRO_STATUS_SUCCESS) return 0;
    cairo_matrix_transform_point(&m, px, py);
    return 1;
}
