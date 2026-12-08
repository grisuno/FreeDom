/*
 * bui_paint — row painting: text alignment, rounded rects, box shadows, gradients,
 * background layers, text decorations and inline SVG.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha);


/* Horizontal shift a row's text gets from author text-align (center/right): the
 * slack between the available width and the line's right edge. 0 for left/justify/
 * unset, and for non-text rows. Shared by the painter and the link hit-test so the
 * click target matches exactly what is drawn. */
double row_align_offset(const rc_layout *L, const rc_row *r, double content_w) {
    if (r->align != CSS_ALIGN_CENTER && r->align != CSS_ALIGN_RIGHT) return 0.0;
    double slack = row_line_slack(L, r, content_w);
    if (slack <= 0.0) return 0.0;
    return (r->align == CSS_ALIGN_CENTER) ? slack / 2.0 : slack;
}
void align_inline_boxes(rc_layout *L, double content_w) {
    for (size_t k = 0; k < L->nbox; ++k) {
        rc_box *bx = &L->boxes[k];
        if (bx->ibox_row <= 0 || (size_t)bx->ibox_row > L->nrow) continue;
        const rc_row *r = &L->rows[bx->ibox_row - 1];
        bx->ibox_row = 0;
        /* Row indices can go stale (rows are re-placed by containers and bands), and a
         * box can grow past its line (an inline-block holding blocks): only a box that
         * still sits on that row, as tall as a line plus its own vertical edges, moves. */
        if (bx->top > r->top + r->height || bx->top + bx->h < r->top ||
            bx->h > r->height + RC_IBOX_ALIGN_SLACK)
            continue;
        bx->x += row_align_offset(L, r, content_w);
    }
}

/* For text-align: justify, returns the extra width to add per inter-word space
 * (the slack evenly split across all SPACE characters in the row), or 0.0 when
 * the row should not be justified (no slack, no spaces, single fragment, not a
 * justify row). The caller must multiply this by the number of SPACE characters
 * that precede the current fragment to get the fragment's shift. */
double row_justify_gap(const rc_layout *L, const rc_row *r, double content_w) {
    if (r->align != CSS_ALIGN_JUSTIFY || r->count < 2) return 0.0;
    double slack = row_line_slack(L, r, content_w);
    if (slack <= 0.0) return 0.0;
    size_t nsp = 0;
    for (size_t k = r->first; k < r->first + r->count; ++k) {
        const rc_frag *ff = &L->frags[k];
        for (size_t i = 0; i < ff->len; ++i)
            if (ff->text[i] == ' ') ++nsp;
    }
    return (nsp == 0) ? 0.0 : slack / (double)nsp;
}

/* Appends a rectangle path with radius r (px) to cr. r <= 0 falls back to a plain
 * rectangle; r is clamped so opposite corners never overlap (min(w,h)/2). One radius
 * for all four corners: per-corner / elliptical radii collapse to the first value
 * upstream (see spec/css.md). */
void box_path4(cairo_t *cr, double x, double y, double w, double h,
                      const double *rc) {
    if (w <= 0.0 || h <= 0.0) { cairo_rectangle(cr, x, y, w, h); return; }
    double half = (w < h ? w : h) / 2.0;
    double tl = rc[0], tr = rc[1], br = rc[2], bl = rc[3];
    if (tl < 0.0) tl = 0.0;
    if (tr < 0.0) tr = 0.0;
    if (br < 0.0) br = 0.0;
    if (bl < 0.0) bl = 0.0;
    if (tl > half) tl = half;
    if (tr > half) tr = half;
    if (br > half) br = half;
    if (bl > half) bl = half;
    if (tl <= 0.0 && tr <= 0.0 && br <= 0.0 && bl <= 0.0) {
        cairo_rectangle(cr, x, y, w, h);
        return;
    }
    cairo_new_sub_path(cr);
    cairo_arc(cr, x + w - tr, y + tr,     tr, -M_PI / 2.0, 0.0);
    cairo_arc(cr, x + w - br, y + h - br, br, 0.0,          M_PI / 2.0);
    cairo_arc(cr, x + bl,     y + h - bl, bl, M_PI / 2.0,   M_PI);
    cairo_arc(cr, x + tl,     y + tl,     tl, M_PI,         3.0 * M_PI / 2.0);
    cairo_close_path(cr);
}

/* One radius for all four corners: the shape every non-border-radius caller
 * (shadow blur, backdrop clip) still wants. */
void box_path(cairo_t *cr, double x, double y, double w, double h, double r) {
    double rc[4] = { r, r, r, r };
    box_path4(cr, x, y, w, h, rc);
}

/* One box-shadow layer {dx, dy, blur, spread, color, inset} around the border box
 * (x, y, w, h, corner radius r). The color's alpha rides bits 24..30 as
 * transparency. The blur is a Gaussian of standard deviation blur/2 (CSS
 * Backgrounds 3 7.1), applied to the shadow's silhouette in an A8 mask
 * (box_blur); a mask too large for the anti-DoS cap paints the silhouette sharp.
 * An outset shadow never paints under the box, an inset one never outside it. */
/* The box-shadow layers of a box as {dx, dy, blur, spread, color, inset} rows, first on
 * top; returns how many (0 = no shadow). */
static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6]) {
    if (bx->bsh_color == -1) return 0;
    layers[0][0] = bx->bsh_dx; layers[0][1] = bx->bsh_dy;
    layers[0][2] = bx->bsh_blur; layers[0][3] = bx->bsh_spread;
    layers[0][4] = bx->bsh_color; layers[0][5] = bx->bsh_inset;
    int nl = (bx->bsh_n > 1 && bx->bsh_n <= PV_BSHADOW_LAYERS) ? bx->bsh_n : 1;
    for (int k = 1; k < nl; ++k) memcpy(layers[k], bx->bsh_x[k - 1], sizeof layers[k]);
    return nl;
}

/* How far past its border box a box's decoration paints (outset shadows, outline):
 * the margin the viewport cull grows the box by (cx_ink_reach, spec/compositor.md). */
double box_ink_reach(const rc_box *bx) {
    int layers[PV_BSHADOW_LAYERS][6];
    int nl = box_shadow_layers(bx, layers);
    int ow = box_line_visible(bx->outline_style) ? bx->outline_w : 0;
    int off = (bx->outline_offset == CSS_LEN_UNSET) ? 0 : bx->outline_offset;
    return cx_ink_reach((const int (*)[6])layers, nl, ow, off);
}

/* The blurred-silhouette cache the screen painter hangs on its cairo_t (spec/mask_cache.md);
 * NULL on every other context (PDF, headless PNG), which then paints uncached. */
const cairo_user_data_key_t bui_mask_cache_key;

static mkc_cache *cr_mask_cache(cairo_t *cr) {
    return (mkc_cache *)cairo_get_user_data(cr, &bui_mask_cache_key);
}

/* Builds the blurred silhouette of key k into buf (stride bytes per row): the silhouette
 * filled at full alpha (inverted for inset), then the Gaussian of k->sigma. Returns 1 on
 * success, 0 when the blur refused (the caller then paints the unblurred fill). */
static int build_shadow_mask(unsigned char *buf, int stride, const mkc_key *k) {
    cairo_surface_t *m = cairo_image_surface_create_for_data(buf, CAIRO_FORMAT_A8, k->w, k->h,
                                                             stride);
    if (cairo_surface_status(m) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(m);
        return 0;
    }
    cairo_t *mc = cairo_create(m);
    cairo_set_source_rgba(mc, 0, 0, 0, 1.0);
    if (k->inset) {
        /* Everything but the shrunken silhouette casts the inner shadow. */
        cairo_rectangle(mc, 0, 0, k->w, k->h);
        if (k->sw > 0.0 && k->sh > 0.0) box_path(mc, k->sx, k->sy, k->sw, k->sh, k->sr);
        cairo_set_fill_rule(mc, CAIRO_FILL_RULE_EVEN_ODD);
    } else {
        box_path(mc, k->sx, k->sy, k->sw, k->sh, k->sr);
    }
    cairo_fill(mc);
    cairo_destroy(mc);
    cairo_surface_flush(m);
    cairo_surface_destroy(m);
    return bb_blur_a8(buf, k->w, k->h, stride, k->sigma) >= 0;
}

/* The blurred mask for k as an A8 surface the caller masks with and destroys: from the
 * window's cache when it holds k, built (and retained) otherwise. Without a cache (PDF,
 * headless PNG) the surface owns its pixels, so a backend that keeps a reference past the
 * call (the PDF surface does, until the page ends) never sees freed memory; the cached
 * path only runs on the screen's image surface, which composites immediately.
 * FREEDOM_MASK_CACHE_CHECK=1 rebuilds every hit and aborts on any differing byte (the
 * differential oracle of spec/mask_cache.md). NULL when the mask cannot be built. */
static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k) {
    if (mc == NULL) {
        cairo_surface_t *m = cairo_image_surface_create(CAIRO_FORMAT_A8, k->w, k->h);
        if (cairo_surface_status(m) != CAIRO_STATUS_SUCCESS) {
            cairo_surface_destroy(m);
            return NULL;
        }
        cairo_surface_flush(m);
        if (!build_shadow_mask(cairo_image_surface_get_data(m), cairo_image_surface_get_stride(m), k)) {
            cairo_surface_destroy(m);
            return NULL;
        }
        cairo_surface_mark_dirty(m);
        return m;
    }
    int stride = cairo_format_stride_for_width(CAIRO_FORMAT_A8, k->w);
    if (stride <= 0) return NULL;
    const unsigned char *hit = mkc_get(mc, k, &stride);
    if (hit != NULL) {
        static int check = -1;
        if (check < 0) check = (getenv("FREEDOM_MASK_CACHE_CHECK") != NULL);
        if (check) {
            size_t n = (size_t)stride * (size_t)k->h;
            unsigned char *fresh = (unsigned char *)calloc(n, 1);
            if (fresh != NULL && build_shadow_mask(fresh, stride, k) &&
                memcmp(fresh, hit, n) != 0) {
                fprintf(stderr, "mask_cache: stale hit %dx%d sigma %.2f\n", k->w, k->h, k->sigma);
                abort();
            }
            free(fresh);
        }
        return cairo_image_surface_create_for_data((unsigned char *)hit, CAIRO_FORMAT_A8,
                                                   k->w, k->h, stride);
    }
    unsigned char *buf = mkc_put(mc, k, stride);
    if (buf == NULL) return shadow_mask_surface(NULL, k);   /* over budget: paint uncached */
    if (!build_shadow_mask(buf, stride, k)) return NULL;
    return cairo_image_surface_create_for_data(buf, CAIRO_FORMAT_A8, k->w, k->h, stride);
}

static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
                                   double r, const int L6[6]) {
    int col = L6[4];
    if (col < 0 || w <= 0.0 || h <= 0.0) return;
    double alpha = 1.0 - (double)((col >> 24) & 0x7f) / 127.0;
    if (alpha <= 0.0) return;
    ui_rgb sc = rgb_from_packed(col & 0xffffff);
    double dx = L6[0], dy = L6[1];
    double blur = (L6[2] > 0) ? (double)L6[2] : 0.0, sp = L6[3];
    int inset = (L6[5] == 1);
    /* The silhouette: the border box grown by the spread (shrunk for inset),
     * offset; its corner radius follows the spread. */
    double sx = x + dx - (inset ? -sp : sp), sy = y + dy - (inset ? -sp : sp);
    double sw = w + (inset ? -2.0 : 2.0) * sp, sh = h + (inset ? -2.0 : 2.0) * sp;
    /* The spread moves a rounded corner's radius with it; a square corner stays
     * square (CSS Backgrounds 3 7.1.1). */
    double sr = (r > 0.0) ? r + (inset ? -sp : sp) : 0.0;
    if (sr < 0.0) sr = 0.0;
    if (!inset && (sw <= 0.0 || sh <= 0.0)) return;
    double ext = ceil(blur * 1.5) + 1.0;   /* 3 sigma of the Gaussian */
    cairo_save(cr);
    /* Clip: outside the border box for outset, inside it for inset. */
    if (inset) {
        box_path(cr, x, y, w, h, r);
        cairo_clip(cr);
    } else {
        cairo_rectangle(cr, sx - ext, sy - ext, sw + 2.0 * ext, sh + 2.0 * ext);
        box_path(cr, x, y, w, h, r);
        cairo_set_fill_rule(cr, CAIRO_FILL_RULE_EVEN_ODD);
        cairo_clip(cr);
        cairo_set_fill_rule(cr, CAIRO_FILL_RULE_WINDING);
    }
    cairo_set_source_rgba(cr, sc.r, sc.g, sc.b, alpha);
    /* The mask covers the region the shadow can reach: around the silhouette
     * for outset, the border box for inset. */
    double mx = inset ? x - ext : sx - ext, my = inset ? y - ext : sy - ext;
    double mw = (inset ? w : sw) + 2.0 * ext, mh = (inset ? h : sh) + 2.0 * ext;
    int iw = (int)ceil(mw), ih = (int)ceil(mh);
    int blurred = 0;
    if (blur > 0.0 && iw > 0 && ih > 0 && (long long)iw * ih <= (long long)BB_MAX_PIXELS) {
        /* The mask is a function of the silhouette's geometry inside it and the sigma, never
         * of where the box sits on screen: retained across frames (spec/mask_cache.md). */
        mkc_key k = { iw, ih, sx - mx, sy - my, sw, sh, sr, blur / 2.0, inset };
        cairo_surface_t *m = shadow_mask_surface(cr_mask_cache(cr), &k);
        if (m != NULL && cairo_surface_status(m) == CAIRO_STATUS_SUCCESS) {
            cairo_mask_surface(cr, m, mx, my);
            blurred = 1;
        }
        if (m != NULL) cairo_surface_destroy(m);
    }
    if (!blurred) {
        if (inset) {
            cairo_rectangle(cr, x - 1.0, y - 1.0, w + 2.0, h + 2.0);
            if (sw > 0.0 && sh > 0.0) box_path(cr, sx, sy, sw, sh, sr);
            cairo_set_fill_rule(cr, CAIRO_FILL_RULE_EVEN_ODD);
        } else {
            box_path(cr, sx, sy, sw, sh, sr);
        }
        cairo_fill(cr);
    }
    cairo_restore(cr);
}

/* Linear gradient pattern along the CSS angle (0 = to top, 90 = to right)
 * across rect (x,y,w,h): the gradient line runs through the rect center, long
 * enough that the first/last stops land on the corners. Stops at explicit
 * 0-1000 positions (pos1000, -1 or NULL = evenly spaced); alpha 0..1 rides
 * every stop. Caller owns (destroys) the pattern. Shared by the box background
 * fill and gradient text (2026-07-19). */
cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h,
                                        int angle_deg, const int *cols,
                                        const int *pos1000, int nst, double alpha) {
    double a = (double)angle_deg * M_PI / 180.0;
    double dx = sin(a), dy = -cos(a);
    double half = (fabs(dx) * w + fabs(dy) * h) / 2.0;
    double cx = x + w / 2.0, cy = y + h / 2.0;
    cairo_pattern_t *pat = cairo_pattern_create_linear(
        cx - dx * half, cy - dy * half, cx + dx * half, cy + dy * half);
    if (nst > 4) nst = 4;
    for (int k = 0; k < nst; ++k) {
        double sa;
        ui_rgb sc = grad_stop(cols, nst, k, &sa);
        double pos = (pos1000 != NULL && pos1000[k] >= 0)
                   ? (double)pos1000[k] / 1000.0
                   : (double)k / (double)(nst - 1);
        cairo_pattern_add_color_stop_rgba(pat, pos, sc.r, sc.g, sc.b, alpha * sa);
    }
    return pat;
}

/* Stop k of a gradient (spec/css.md, stop alpha): its colour and opacity. The
 * stop's TRANSPARENCY rides bits 24..30 of the packed colour (0 opaque, 127
 * clear). A fully transparent stop borrows its neighbour's colour, which is what
 * premultiplied interpolation does: `#fff0 -> #fff` must fade white, not through
 * grey. */
static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha) {
    int c = (cols[k] >= 0) ? cols[k] : 0;
    int t7 = (c >> 24) & 0x7f;
    *alpha = 1.0 - (double)t7 / 127.0;
    if (t7 == 127) {
        int nb = (k + 1 < nst) ? k + 1 : k - 1;
        if (nb >= 0 && cols[nb] >= 0 && ((cols[nb] >> 24) & 0x7f) != 127) c = cols[nb];
    }
    return rgb_from_packed(c & 0xffffff);
}

/* Interpolated gradient color at fraction t (0..1) of the stop run. Stops sit
 * at explicit 0-1000 positions or evenly spaced; positions are clamped
 * non-decreasing (author order wins, like browsers); a zero-width segment is a
 * hard edge. */
static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                                double t, double *alpha) {
    double p[4] = { 0.0, 0.0, 0.0, 0.0 };
    if (nst > 4) nst = 4;
    for (int k = 0; k < nst; ++k) {
        p[k] = (pos1000 != NULL && pos1000[k] >= 0)
             ? (double)pos1000[k] / 1000.0
             : (double)k / (double)(nst - 1);
        if (k > 0 && p[k] < p[k - 1]) p[k] = p[k - 1];
    }
    if (t <= p[0]) return grad_stop(cols, nst, 0, alpha);
    for (int k = 0; k + 1 < nst; ++k) {
        if (t > p[k + 1]) continue;
        double a0, a1;
        ui_rgb c0 = grad_stop(cols, nst, k, &a0);
        ui_rgb c1 = grad_stop(cols, nst, k + 1, &a1);
        double span = p[k + 1] - p[k];
        double u = (span > 0.0) ? (t - p[k]) / span : 1.0;
        ui_rgb out = { c0.r + (c1.r - c0.r) * u,
                       c0.g + (c1.g - c0.g) * u,
                       c0.b + (c1.b - c0.b) * u };
        *alpha = a0 + (a1 - a0) * u;
        return out;
    }
    return grad_stop(cols, nst, nst - 1, alpha);
}

/* conic-gradient fill (2026-07-19): Cairo has no native conic pattern, so the
 * rect is filled with BUI_CONIC_SLICES pie sectors interpolating the stops by
 * turn fraction, starting at `from` (CSS: 0deg = 12 o'clock, clockwise),
 * clipped by the border-radius path. Stops at 0-1000 turn-fraction positions
 * or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, double y, double w, double h,
                            double rad_px, int from_deg, const int *cols,
                            const int *pos1000, int nst) {
    double cx = x + w / 2.0, cy = y + h / 2.0;
    double R = sqrt(w * w + h * h) / 2.0 + 1.0;
    cairo_save(cr);
    box_path(cr, x, y, w, h, rad_px);
    cairo_clip(cr);
    for (int s = 0; s < BUI_CONIC_SLICES; ++s) {
        double t0 = (double)s / BUI_CONIC_SLICES;
        double t1 = (double)(s + 1) / BUI_CONIC_SLICES;
        double sa;
        ui_rgb sc = bui_grad_color_at(cols, pos1000, nst, (t0 + t1) / 2.0, &sa);
        /* CSS 0deg points up and runs clockwise; Cairo's y-down arc runs
         * clockwise from the +x axis, so shift by -90deg. A hair of overlap on
         * the closing edge hides antialiasing seams between sectors. */
        double a0 = ((double)from_deg + t0 * 360.0 - 90.0) * M_PI / 180.0;
        double a1 = ((double)from_deg + t1 * 360.0 - 90.0) * M_PI / 180.0 + 0.004;
        cairo_move_to(cr, cx, cy);
        cairo_arc(cr, cx, cy, R, a0, a1);
        cairo_close_path(cr);
        cairo_set_source_rgba(cr, sc.r, sc.g, sc.b, sa);
        cairo_fill(cr);
    }
    cairo_restore(cr);
}

/* Paints one background-image layer into the box rect (x,y,w,h) with `radius_c`
 * corners. The geometry -- used image size and offset, from background-size and
 * background-position -- is bx_background_layer, so this function only clips,
 * translates and tiles. Both layers go through it: they differ in nothing but the
 * surface, and the two hand-written copies had already drifted apart. */
static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
                           double x, double y, double w, double h,
                           const double radius_c[4]) {
    if (img == NULL || img->surface == NULL || img->nat_w <= 0 || img->nat_h <= 0)
        return;
    if (!(w > 0.0) || !(h > 0.0)) return;

    bx_bg_layer L = {
        .nat_w = (double)img->nat_w, .nat_h = (double)img->nat_h,
        .area_w = w, .area_h = h,
        .size_kw = bx->bg_size,
        .size_w = bx->bg_size_w, .size_h = bx->bg_size_h,
        .size_w_pct = bx->bg_size_w_pct, .size_h_pct = bx->bg_size_h_pct,
        .pos_x = bx->bg_pos_x, .pos_y = bx->bg_pos_y,
        .pos_x_pct = bx->bg_pos_x_pct, .pos_y_pct = bx->bg_pos_y_pct,
    };
    double iw = 0.0, ih = 0.0, ox = 0.0, oy = 0.0;
    if (!bx_background_layer(&L, &iw, &ih, &ox, &oy)) return;

    cairo_save(cr);
    box_path4(cr, x, y, w, h, radius_c);
    cairo_clip(cr);
    /* Cairo's EXTEND_REPEAT tiles BOTH axes, so repeat-x/repeat-y are expressed by
     * clipping to a one-tile-tall/-wide strip. space/round fall back to plain
     * repeat (their tile-count math is a separate refinement, see spec/css.md). */
    if (bx->bg_repeat == CSS_BGR_REPEAT_X) {
        cairo_rectangle(cr, x, y + oy, w, ih);
        cairo_clip(cr);
    } else if (bx->bg_repeat == CSS_BGR_REPEAT_Y) {
        cairo_rectangle(cr, x + ox, y, iw, h);
        cairo_clip(cr);
    }
    cairo_translate(cr, x + ox, y + oy);
    cairo_scale(cr, iw / (double)img->nat_w, ih / (double)img->nat_h);
    cairo_pattern_t *ipat = cairo_pattern_create_for_surface(img->surface);
    cairo_pattern_set_extend(ipat, bx->bg_repeat == CSS_BGR_NO_REPEAT
                                   ? CAIRO_EXTEND_NONE : CAIRO_EXTEND_REPEAT);
    cairo_pattern_set_filter(ipat, CAIRO_FILTER_GOOD);
    cairo_set_source(cr, ipat);
    cairo_paint(cr);
    cairo_pattern_destroy(ipat);
    cairo_restore(cr);
}

/* Fills (x,y,w,h) with the box's gradient (conic, radial or linear), clipped to the rounded
 * path. The one painter for both the whole box and a single background-size tile. */
static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
                                double w, double h, const double radius_c[4], double rad) {
        if (bx->grad_radial == 2) {
        /* conic-gradient (2026-07-19): pie-sector fan around the center. */
        bui_paint_conic(cr, x, y, w, h, rad, bx->grad_angle,
                        bx->grad_c, bx->grad_pos, bx->grad_n);
    } else if (bx->grad_radial == 1) {
        /* Radial gradient (CSS Images 3 3.2): shape, size and position from the box's
         * own geometry (cg_radial_geometry, pure and tested). Cairo's radial pattern is
         * a circle, so an ellipse is the unit circle under a scale. */
        cg_radial rg = { bx->rad_size / 16, bx->rad_size % 16, bx->rad_rx, bx->rad_ry,
                         bx->rad_cx, bx->rad_cy };
        double rcx, rcy, rrx, rry;
        cg_radial_geometry(&rg, w, h, &rcx, &rcy, &rrx, &rry);
        cairo_pattern_t *pat = cairo_pattern_create_radial(0.0, 0.0, 0.0, 0.0, 0.0, 1.0);
        cairo_matrix_t pm;
        cairo_matrix_init(&pm, 1.0 / rrx, 0.0, 0.0, 1.0 / rry,
                          -(x + rcx) / rrx, -(y + rcy) / rry);
        cairo_pattern_set_matrix(pat, &pm);
        cairo_pattern_set_extend(pat, CAIRO_EXTEND_PAD);
        int nst = bx->grad_n <= 4 ? bx->grad_n : 4;
        for (int k = 0; k < nst; ++k) {
            double sa;
            ui_rgb sc = grad_stop(bx->grad_c, nst, k, &sa);
            double pos = (bx->grad_pos[k] >= 0) ? (double)bx->grad_pos[k] / 1000.0
                                                 : (double)k / (double)(nst - 1);
            cairo_pattern_add_color_stop_rgba(pat, pos, sc.r, sc.g, sc.b, sa);
        }
        cairo_set_source(cr, pat);
        box_path4(cr, x, y, w, h, radius_c);
        cairo_fill(cr);
        cairo_pattern_destroy(pat);
    } else {
        cairo_pattern_t *pat = bui_linear_grad(x, y, w, h, bx->grad_angle,
                                               bx->grad_c, bx->grad_pos,
                                               bx->grad_n, 1.0);
        cairo_set_source(cr, pat);
        box_path4(cr, x, y, w, h, radius_c);
        cairo_fill(cr);
        cairo_pattern_destroy(pat);
    }
}

/* A gradient with an explicit px background-size repeats as a tile (`radial-gradient(circle,
 * #8a8a934d .8px, #0000 1.1px) 0 0/4px 4px`, the dot-grid idiom). The tile is painted once
 * into its own surface and tiled over the box; position is the tile origin at the box's
 * top-left, the initial value. */
static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
                                 double w, double h, const double radius_c[4], double rad) {
    double tw = (double)bx->bg_size_w, th = (double)bx->bg_size_h;
    if (bx->bg_size_w_pct != 0) tw = w * (double)bx->bg_size_w_pct / 1000.0;
    if (bx->bg_size_h_pct != 0) th = h * (double)bx->bg_size_h_pct / 1000.0;
    int tiled = bx->bg_repeat != CSS_BGR_NO_REPEAT && tw >= 1.0 && th >= 1.0
             && tw <= w && th <= h && (tw < w || th < h)
             && bx->bg_size != CSS_BGS_COVER && bx->bg_size != CSS_BGS_CONTAIN
             && (w / tw) * (h / th) <= 4.0e6;
    if (!tiled) { paint_gradient_fill(cr, bx, x, y, w, h, radius_c, rad); return; }
    cairo_surface_t *tile = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, (int)ceil(tw), (int)ceil(th));
    cairo_t *tc = cairo_create(tile);
    static const double zero4[4] = { 0.0, 0.0, 0.0, 0.0 };
    paint_gradient_fill(tc, bx, 0.0, 0.0, tw, th, zero4, 0.0);
    cairo_destroy(tc);
    cairo_pattern_t *pat = cairo_pattern_create_for_surface(tile);
    cairo_pattern_set_extend(pat, CAIRO_EXTEND_REPEAT);
    cairo_matrix_t m;
    cairo_matrix_init_translate(&m, -x, -y);
    cairo_pattern_set_matrix(pat, &m);
    cairo_set_source(cr, pat);
    box_path4(cr, x, y, w, h, radius_c);
    cairo_fill(cr);
    cairo_pattern_destroy(pat);
    cairo_surface_destroy(tile);
}

void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                                 const ui_bg_image *bgimg, const ui_bg_image *bgimg2,
                                 const ui_theme *th) {
    if (bx->hidden) return;  /* visibility:hidden: geometry stood, decoration does not paint */
    double x = ox + bx->x, y = oy + bx->top, w = bx->w, h = bx->h;
    if (w <= 0.0 || h <= 0.0) return;
    double bt = box_edge_px(bx->bord_tw), br = box_edge_px(bx->bord_rw);
    double bb = box_edge_px(bx->bord_bw), bl = box_edge_px(bx->bord_lw);
    /* Resolve each corner's percentage half now: a percentage radius measures
     * the box itself (CSS Backgrounds 3 5.1), and the box's height is only
     * final here. `border-radius: 50%` on a square is how every avatar on the
     * web is made round. */
    double radius_c[4];
    double rad_basis = (w < h) ? w : h;
    for (int rk = 0; rk < 4; ++rk)
        radius_c[rk] = bx->radius_c[rk]
                     + ((bx->radius_pct[rk] != 0) ? rad_basis * (double)bx->radius_pct[rk] / 1000.0 : 0.0);
    /* The largest corner drives the effects that only take one radius (the
     * shadow silhouette, the uniform-border fast path); the background and the
     * outline use the four independently through box_path4. */
    double rad = 0.0;
    for (int rk = 0; rk < 4; ++rk) if (radius_c[rk] > rad) rad = radius_c[rk];

    /* box-shadow (CSS Backgrounds 3 7.1): every layer, the first painted on top. */
    {
        int layers[PV_BSHADOW_LAYERS][6];
        int nl = box_shadow_layers(bx, layers);
        for (int k = nl - 1; k >= 0; --k)
            paint_box_shadow_layer(cr, x, y, w, h, rad, layers[k]);
    }

    /* background-clip (CSS Backgrounds 3 3.7): padding-box stops at the padding edge,
     * content-box inside the padding. The fill and every image layer share the clip; the
     * percentage padding basis is the box's own width (exact for inset:0 overlays). */
    int bgclip_on = (bx->bg_clip == CSS_BGC_PADDING_BOX || bx->bg_clip == CSS_BGC_CONTENT_BOX);
    if (bgclip_on) {
        double cl = box_edge_px(bx->bord_lw), cr_ = box_edge_px(bx->bord_rw);
        double ct = box_edge_px(bx->bord_tw), cb_ = box_edge_px(bx->bord_bw);
        if (bx->bg_clip == CSS_BGC_CONTENT_BOX) {
            ct += box_pad_px(bx->pad_px[0], bx->pad_pct[0], w);
            cr_ += box_pad_px(bx->pad_px[1], bx->pad_pct[1], w);
            cb_ += box_pad_px(bx->pad_px[2], bx->pad_pct[2], w);
            cl += box_pad_px(bx->pad_px[3], bx->pad_pct[3], w);
        }
        double kw = w - cl - cr_, kh = h - ct - cb_;
        cairo_save(cr);
        cairo_rectangle(cr, x + cl, y + ct, kw > 0.0 ? kw : 0.0, kh > 0.0 ? kh : 0.0);
        cairo_clip(cr);
    }

    /* Background fill inside the border box (covers the padding area). A linear
     * gradient wins over the solid color: the gradient line runs through the box
     * center along the CSS angle (0 = to top, 90 = to right), long enough that the
     * first/last stops land on the box corners; stops paint evenly spaced. */
    if (bx->grad_n >= 2) {
        paint_gradient_tiled(cr, bx, x, y, w, h, radius_c, rad);
    } else if (bx->bg_rgb >= 0 && !(bx->canvas_bg && bx->canvas_done)) {
        /* Background alpha (2026-07-19): an rgba()/hsla() panel paints
         * translucent so the backdrop (or its backdrop-filter blur) shows
         * through. PV_LEN_UNSET = opaque, alpha 0 = nothing to paint. */
        double bga = (bx->bg_alpha != PV_LEN_UNSET) ? (double)bx->bg_alpha / 100.0 : 1.0;
        if (bga > 0.0) {
            ui_rgb bgc = rgb_from_packed(bx->bg_rgb);
            cairo_set_source_rgba(cr, bgc.r, bgc.g, bgc.b, bga);
            box_path4(cr, x, y, w, h, radius_c);
            cairo_fill(cr);
        }
    }

    /* R5b: second background-image layer (bg_image_url2): paints UNDER the
     * first layer (CSS multi-background: the first declared URL is the topmost)
     * and OVER bg_rgb/gradient, UNDER the border. Same sizing/repeat/position
     * as the first layer, using the SAME rc_box fields (bg_size, bg_repeat,
     * and bg_pos are shared across layers in v1 -- see spec/css.md). */
    paint_bg_layer(cr, bx, bgimg2, x, y, w, h, radius_c);

    /* CSS background-image (first layer): paints OVER bg_rgb/gradient (and over the
     * second layer, if any), UNDER the border (CSS background layering: color, then
     * image layers from back to front, then border box edge) -- an image with
     * transparency lets the layers underneath show through. background-size chooses
     * the scale: cover/contain both preserve aspect ratio (cover fills the box,
     * possibly cropping; contain fits inside, possibly letterboxing); unset/auto uses
     * the natural pixel size. background-position is not resolved in v1 (see spec/
     * css.md) so tiling/placement always starts at the top-left corner, which matches
     * the CSS initial value 0% 0% -- the common case, not a compromise. repeat-x/
     * repeat-y clip to a one-tile-tall/-wide strip so Cairo's single EXTEND_REPEAT
     * (which tiles both axes) only shows through on the axis that should repeat;
     * space/round fall back to plain repeat (their exact tile-count/spacing math is a
     * v2 refinement, see spec/css.md). */
    paint_bg_layer(cr, bx, bgimg, x, y, w, h, radius_c);
    if (bgclip_on) cairo_restore(cr);

    /* The four borders. With a radius and UNIFORM sides (same width, colour and a
     * visible style on all four) the ring is one rounded stroke centred on the
     * half-width inset; otherwise each side is a filled rect of its width along its
     * edge (square corners). An unset/currentColor color falls back to a dark grey
     * (CSS would use currentColor, but we lack the element's color here).
     *
     * Non-solid styles: DASHED/DOTTED use Cairo's cairo_set_dash; DOUBLE paints
     * two parallel strokes separated by a gap; GROOVE/RIDGE/INSET/OUTSET adjust
     * colour lightness per side to simulate a 3D bevel (light top/left, dark
     * right/bottom for OUTSET/RIDGE; the reverse for INSET/GROOVE). The groove/
     * ridge/inset/outset variants are approximations (no real lighting or bevel
     * geometry), but convey the intended visual direction. */
    const double bw[4] = { bt, br, bb, bl };
    const int    bs[4] = { bx->bord_ts, bx->bord_rs, bx->bord_bs, bx->bord_ls };
    const int    bc[4] = { bx->bord_tc, bx->bord_rc, bx->bord_bc, bx->bord_lc };
    int uniform = rad > 0.0 && bt > 0.0 && bt == br && bt == bb && bt == bl &&
                  box_line_visible(bs[0]) && bs[0] == bs[1] && bs[0] == bs[2] &&
                  bs[0] == bs[3] && bc[0] == bc[1] && bc[0] == bc[2] && bc[0] == bc[3];
    /* A `transparent` border keeps its width (layout already took it) and paints
     * nothing; folding the sentinel into the default grey drew a frame the author
     * had explicitly made invisible (`border:1px solid rgba(0,0,0,0)`). */
    if (uniform && bc[0] == CC_COLOR_TRANSPARENT) goto after_borders;
    /* A ROUNDED box with some sides unbordered (`border-bottom:0`: a tab, a frame
     * whose lower edge runs off the section) is still ONE ring, not four straight
     * strokes: each present side is solid and they share a colour, the ring is the
     * region between the outer rounded edge and the inner one, whose corner radius is
     * the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight
     * per-side path below squared the corners the radius had rounded. */
    if (!uniform && rad > 0.0) {
        int nz = 0, same = 1, solid = 1, first = -1;
        for (int k = 0; k < 4; ++k) {
            if (bw[k] <= 0.0) continue;
            ++nz;
            if (bs[k] != CSS_BST_SOLID) solid = 0;
            if (first < 0) first = k;
            else if (bc[k] != bc[first]) same = 0;
        }
        if (nz > 0 && nz < 4 && solid && same && bc[first] != CC_COLOR_TRANSPARENT) {
            double inner_rc[4];
            const double wa[4] = { bt > bl ? bt : bl, bt > br ? bt : br,
                                   bb > br ? bb : br, bb > bl ? bb : bl };
            for (int rk = 0; rk < 4; ++rk) {
                double ir = radius_c[rk] - wa[rk];
                inner_rc[rk] = ir > 0.0 ? ir : 0.0;
            }
            set_packed_rgba(cr, bc[first] >= 0 ? bc[first] : 0x333333);
            cairo_new_path(cr);
            box_path4(cr, x, y, w, h, radius_c);
            box_path4(cr, x + bl, y + bt, w - bl - br, h - bt - bb, inner_rc);
            cairo_set_fill_rule(cr, CAIRO_FILL_RULE_EVEN_ODD);
            cairo_fill(cr);
            cairo_set_fill_rule(cr, CAIRO_FILL_RULE_WINDING);
            goto after_borders;
        }
    }
    if (uniform) {
        int style = bs[0];
        int col = bc[0] >= 0 ? bc[0] : 0x333333;
        set_packed_rgba(cr, col);
        cairo_set_line_width(cr, bt);
        if (style == CSS_BST_DASHED) {
            double on = 4.0 * bt, off = 2.0 * bt;
            cairo_set_dash(cr, (double[]){ on, off }, 2, 0.0);
        } else if (style == CSS_BST_DOTTED) {
            cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
            cairo_set_dash(cr, (double[]){ 0.0, bt * 2.0 }, 2, 0.0);
        } else if (style == CSS_BST_DOUBLE) {
            double third = bt / 3.0;
            cairo_set_line_width(cr, third);
            double inner_rad_outer = rad - bt / 2.0 + third / 2.0;
            double inner_rad_inner = rad - bt / 2.0 - third / 2.0;
            box_path(cr, x + bt / 2.0 - third / 2.0, y + bt / 2.0 - third / 2.0,
                     w - bt + third, h - bt + third,
                     inner_rad_outer > 0.0 ? inner_rad_outer : 0.0);
            cairo_stroke(cr);
            set_packed_rgba(cr, col);
            cairo_set_line_width(cr, third);
            box_path(cr, x + bt / 2.0 + third / 2.0, y + bt / 2.0 + third / 2.0,
                     w - bt - third, h - bt - third,
                     inner_rad_inner > 0.0 ? inner_rad_inner : 0.0);
            cairo_stroke(cr);
            goto after_borders;
        } else {
            cairo_set_dash(cr, NULL, 0, 0.0);
        }
        /* The ring follows each corner's OWN radius, inset by half the line width: with
         * `border-radius:24px 24px 0 0` the bottom corners stay square. One shared radius
         * rounded all four whenever a border was present. */
        double ring_rc[4];
        for (int rk = 0; rk < 4; ++rk) {
            double ir = radius_c[rk] - bt / 2.0;
            ring_rc[rk] = ir > 0.0 ? ir : 0.0;
        }
        box_path4(cr, x + bt / 2.0, y + bt / 2.0, w - bt, h - bt, ring_rc);
        cairo_stroke(cr);
        cairo_set_dash(cr, NULL, 0, 0.0);
        cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    } else {
        for (int k = 0; k < 4; ++k) {
            double side_w = bw[k];
            if (side_w <= 0.0 || !box_line_visible(bs[k])) continue;
            if (bc[k] == CC_COLOR_TRANSPARENT) continue;
            int style = bs[k];
            int col = bc[k] >= 0 ? bc[k] : 0x333333;
            double x1, y1, x2, y2;
            if      (k == 0) { x1 = x; y1 = y + side_w / 2.0; x2 = x + w; y2 = y1; }
            else if (k == 1) { x1 = x + w - side_w / 2.0; y1 = y; x2 = x1; y2 = y + h; }
            else if (k == 2) { x1 = x; y1 = y + h - side_w / 2.0; x2 = x + w; y2 = y1; }
            else             { x1 = x + side_w / 2.0; y1 = y; x2 = x1; y2 = y + h; }
            if (style == CSS_BST_DASHED) {
                double on = 4.0 * side_w, off = 2.0 * side_w;
                cairo_set_dash(cr, (double[]){ on, off }, 2, 0.0);
            } else if (style == CSS_BST_DOTTED) {
                cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
                cairo_set_dash(cr, (double[]){ 0.0, side_w * 2.0 }, 2, 0.0);
            } else if (style == CSS_BST_DOUBLE) {
                double third = side_w / 3.0;
                set_packed_rgba(cr, col);
                cairo_set_line_width(cr, third);
                if (k == 0 || k == 2) {
                    double dy = (k == 0) ? -third : third;
                    cairo_move_to(cr, x1, y1 + dy); cairo_line_to(cr, x2, y2 + dy); cairo_stroke(cr);
                    cairo_move_to(cr, x1, y1 - dy); cairo_line_to(cr, x2, y2 - dy); cairo_stroke(cr);
                } else {
                    double dx = (k == 1) ? -third : third;
                    cairo_move_to(cr, x1 + dx, y1); cairo_line_to(cr, x2 + dx, y2); cairo_stroke(cr);
                    cairo_move_to(cr, x1 - dx, y1); cairo_line_to(cr, x2 - dx, y2); cairo_stroke(cr);
                }
                continue;
            } else {
                cairo_set_dash(cr, NULL, 0, 0.0);
            }
            cairo_set_line_width(cr, side_w);
            /* GROOVE/RIDGE/INSET/OUTSET: adjust lightness per side based
             * on the 3D bevel convention (light top/left, dark right/bottom). */
            int is_3d = (style == CSS_BST_GROOVE || style == CSS_BST_RIDGE ||
                         style == CSS_BST_INSET || style == CSS_BST_OUTSET);
            if (is_3d) {
                int rev = (style == CSS_BST_INSET || style == CSS_BST_GROOVE);
                int is_lt = (k == 0 || k == 3);
                ui_rgb c = rgb_from_packed(col);
                double f = (is_lt == !rev) ? 0.6 : 1.4;
                double nr = c.r * f;
                double ng = c.g * f;
                double nb = c.b * f;
                if (nr > 1.0) nr = 1.0;
                if (ng > 1.0) ng = 1.0;
                if (nb > 1.0) nb = 1.0;
                set_rgb(cr, (ui_rgb){ nr, ng, nb });
            } else {
                set_packed_rgba(cr, col);
            }
            cairo_move_to(cr, x1, y1); cairo_line_to(cr, x2, y2); cairo_stroke(cr);
        }
        cairo_set_dash(cr, NULL, 0, 0.0);
        cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    }

after_borders:

    /* Outline: stroked just outside the border box, offset by outline_offset
     * (positive pushes the outline further out, negative pulls it inside).
     * Non-solid outline styles follow the same dash/double pattern as borders. */
    double ow = box_edge_px(bx->outline_w);
    if (ow > 0.0 && box_line_visible(bx->outline_style)
        && bx->outline_color != CC_COLOR_TRANSPARENT) {
        int ostyle = bx->outline_style;
        int ocol = bx->outline_color >= 0 ? bx->outline_color : 0x333333;
        set_rgb(cr, rgb_from_packed(ocol));
        cairo_set_line_width(cr, ow);
        if (ostyle == CSS_BST_DASHED) {
            double on = 4.0 * ow, off = 2.0 * ow;
            cairo_set_dash(cr, (double[]){ on, off }, 2, 0.0);
        } else if (ostyle == CSS_BST_DOTTED) {
            cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
            cairo_set_dash(cr, (double[]){ 0.0, ow * 2.0 }, 2, 0.0);
        } else if (ostyle == CSS_BST_DOUBLE) {
            double third = ow / 3.0;
            cairo_set_line_width(cr, third);
            double oo = (double)bx->outline_offset;
            box_path(cr, x - ow / 2.0 - oo - third / 2.0, y - ow / 2.0 - oo - third / 2.0,
                     w + ow + 2.0 * oo + third, h + ow + 2.0 * oo + third,
                     rad > 0.0 ? rad + ow / 2.0 + oo + third / 2.0 : 0.0);
            cairo_stroke(cr);
            set_rgb(cr, rgb_from_packed(ocol));
            cairo_set_line_width(cr, third);
            box_path(cr, x - ow / 2.0 - oo + third / 2.0, y - ow / 2.0 - oo + third / 2.0,
                     w + ow + 2.0 * oo - third, h + ow + 2.0 * oo - third,
                     rad > 0.0 ? rad + ow / 2.0 + oo - third / 2.0 : 0.0);
            cairo_stroke(cr);
        } else {
            cairo_set_dash(cr, NULL, 0, 0.0);
            double oo = (double)bx->outline_offset;
            box_path(cr, x - ow / 2.0 - oo, y - ow / 2.0 - oo,
                     w + ow + 2.0 * oo, h + ow + 2.0 * oo,
                     rad > 0.0 ? rad + ow / 2.0 + oo : 0.0);
            cairo_stroke(cr);
        }
        cairo_set_dash(cr, NULL, 0, 0.0);
        cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    }

    /* R8: ::before/::after generated content text. When a box carries a non-empty
     * content_str (a block-level pseudo-element with display:block), paint it as
     * text inside the content area (inside padding, inside border). Inline
     * pseudo-elements are already handled as text runs by page_view.c -- this only
     * fires for boxes whose content is the generated text itself. Uses the theme's
     * body font and text color as sensible defaults (the box itself does not carry
     * font/color style independently in v1). */
    if (bx->content_str[0] != '\0' && th != NULL) {
        double cx = x + bl;  /* content area: inside the border */
        double cy = y + bt;
        double cw = w - bl - br;
        if (cw > 4.0 && bx->h > bt + bb + 2.0) {
            double fs = (double)th->body_font;
            content_font(cr, fs, 0, 0, CSS_FF_UNSET, 0);
            set_rgb(cr, th->text);
            cairo_save(cr);
            cairo_rectangle(cr, cx, cy, cw, bx->h - bt - bb);
            cairo_clip(cr);
            double tx = cx + 2.0, ty = cy + fs;
            cairo_move_to(cr, tx, ty);
            cairo_show_text(cr, bx->content_str);
            cairo_restore(cr);
        }
    }
}

/* Paints one text-decoration line at a given y. Shared by underline, strikethrough
 * and overline so the wavy/double/dashed/dotted style logic lives in one place.
 * Wavy approximates a sine wave with cubic beziers; double draws two parallel strokes
 * separated by a gap; dashed/dotted use Cairo's cairo_set_dash; solid is a straight
 * stroke. The line goes from x0 to x1 (the fragment's painted width). */
static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                            double thick, int style) {
    if (style == CSS_TDS_WAVY) {
        double amp = thick * 1.2;
        double wl = thick * 6.0;
        if (wl < 4.0) wl = 4.0;
        if (amp < 1.0) amp = 1.0;
        cairo_set_line_width(cr, thick * 0.8);
        cairo_move_to(cr, x0, ly);
        double cx = x0;
        while (cx < x1) {
            double nx = cx + wl;
            if (nx > x1) nx = x1;
            double half = (nx - cx) / 2.0;
            double cy = ly + amp;
            cairo_curve_to(cr, cx + half * 0.5, ly, cx + half * 0.5, cy,
                           cx + half, cy);
            cairo_curve_to(cr, cx + half + half * 0.5, cy, cx + half + half * 0.5, ly,
                           nx, ly);
            cx = nx;
        }
        cairo_stroke(cr);
    } else if (style == CSS_TDS_DOUBLE) {
        double gap = thick * 0.5;
        if (gap < 0.5) gap = 0.5;
        cairo_set_line_width(cr, thick * 0.5);
        cairo_move_to(cr, x0, ly - gap); cairo_line_to(cr, x1, ly - gap);
        cairo_stroke(cr);
        cairo_move_to(cr, x0, ly + gap); cairo_line_to(cr, x1, ly + gap);
        cairo_stroke(cr);
    } else {
        cairo_set_line_width(cr, thick);
        if (style == CSS_TDS_DASHED) {
            double on = 4.0 * thick, off = 2.0 * thick;
            cairo_set_dash(cr, (double[]){ on, off }, 2, 0.0);
        } else if (style == CSS_TDS_DOTTED) {
            cairo_set_dash(cr, (double[]){ 0.0, thick * 2.0 }, 2, 0.0);
        } else {
            cairo_set_dash(cr, NULL, 0, 0.0);
        }
        cairo_move_to(cr, x0, ly); cairo_line_to(cr, x1, ly); cairo_stroke(cr);
        cairo_set_dash(cr, NULL, 0, 0.0);
    }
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
    /* The root fill only overrides shapes with NO fill of their own; an explicit
     * fill or currentColor up the <g> chain still wins. Seed it only when the
     * author actually set a colour on the element -- a bare icon with no author
     * colour keeps the SVG default black. */
    int root_fill = (blk->fg_rgb >= 0) ? cur : 0x000000;
    if (sv_parse_ex(blk->text, strlen(blk->text), img, root_fill) == SV_OK)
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

/* Paints an inline-level replaced fragment at (x, y) in its resolved size. */
static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                                  const rc_frag *f, double x, double y) {
    const rd_block *blk = f->repl;
    if (blk == NULL || f->repl_w <= 0.0 || f->repl_h <= 0.0) return;
    if (blk->kind == RD_SVG) {
        paint_svg_at(cr, blk, replaced_current_color(w, blk),
                     x, y, f->repl_w, f->repl_h);
        return;
    }
    if (blk->kind == RD_IMAGE) {
        /* The frag carries the layout-resolved MARGIN box: the picture sits
         * inside its own edges, framed by them (place_inline_replaced). Blit
         * the resolved size exactly (like the SVG path above): routing through
         * paint_image_row would re-resolve a % width and compound it (tanda 42). */
        repl_edges ed = replaced_edges(w->doc, blk, 0.0);
        double cw = f->repl_w - repl_edges_x(&ed), ch = f->repl_h - repl_edges_y(&ed);
        if (cw < 1.0 || ch < 1.0) return;
        double cx = x + ed.ml + ed.bl + ed.pl, cy = y + ed.mt + ed.bt + ed.pt;
        paint_replaced_frame(cr, w->doc, blk, &ed, cx, cy, cw, ch);
        blit_image_box(cr, w, blk, cx, cy, cw, ch);
        return;
    }
    if (blk->kind == RD_INPUT) {
        /* A native control in its line: the field the row path draws, at the
         * frag's width (draw_input_row clamps its box to that width). */
        content_font(cr, UI_CONTROL_FONT, 0, 0, CSS_FF_UNSET, 0);
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        draw_input_row(cr, w, blk, x, f->repl_w, y, fe.ascent, f->repl_h);
    }
}

/* Row painting modes: the block-level BAND (a banner or the row's background)
 * and the row's CONTENT. Painting every band first, then every content, keeps
 * the in-flow block backgrounds BELOW the floats beside them (CSS 2.1 Appendix
 * E: block backgrounds, then floats, then inline content). */
/* --- Find in page (spec/find_text.md) ------------------------------------------------- */

/* First hit whose span starts at or after addr (fip_hits is sorted by addr). */
static size_t fip_lower(const browser_window *w, uintptr_t addr) {
    size_t lo = 0, hi = w->fip_nhit;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (w->fip_hits[mid].addr < addr) lo = mid + 1; else hi = mid;
    }
    return lo;
}

/* Highlights the parts of fragment f that are matches, behind its glyphs. The content font
 * is already selected; a styled fragment (letter-spacing, transform) highlights whole. */
static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
                           double fx, double ry, double rh, double gap) {
    if (f->text == NULL || f->len == 0 || f->repl != NULL) return;
    uintptr_t a0 = (uintptr_t)f->text, a1 = a0 + f->len;
    for (size_t i = fip_lower(w, a0); i < w->fip_nhit && w->fip_hits[i].addr < a1; ++i) {
        const fip_hit *h = &w->fip_hits[i];
        size_t st = (size_t)(h->addr - a0);
        size_t en = st + h->len;
        if (en > f->len) en = f->len;
        double x0 = 0.0, x1 = f->width;
        if (!frag_styled(f)) {
            x0 = (st > 0) ? measure_slice(cr, f->text, st) : 0.0;
            x1 = (en < f->len) ? measure_slice(cr, f->text, en) : f->width;
        }
        if (h->cont && en == f->len && gap > 0.0) x1 = f->width + gap;
        set_rgb(cr, ((long)h->match == w->fip_cur) ? w->theme.find_hl_cur : w->theme.find_hl);
        cairo_rectangle(cr, fx + x0, ry, x1 - x0, rh);
        cairo_fill(cr);
    }
}

void fip_clear_hits(browser_window *w) {
    free(w->fip_hits);
    free(w->fip_y);
    w->fip_hits = NULL;
    w->fip_y = NULL;
    w->fip_nhit = 0;
    w->fip_total = 0;
    w->fip_cur = -1;
    w->fip_trunc = 0;
}

static int fip_hit_cmp(const void *a, const void *b) {
    uintptr_t x = ((const fip_hit *)a)->addr, y = ((const fip_hit *)b)->addr;
    return (x > y) - (x < y);
}

/* Appends the visible text fragments of L as find pieces (layout-space row top in ys). */
static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
                        size_t *n) {
    for (size_t ri = 0; ri < L->nrow; ++ri) {
        const rc_row *r = &L->rows[ri];
        if (r->kind != RC_TEXT || r->hidden) continue;
        const rc_frag *prev = NULL;
        for (size_t k = r->first; k < r->first + r->count && k < L->nfrag; ++k) {
            const rc_frag *f = &L->frags[k];
            if (f->hidden || f->repl != NULL || f->text == NULL || f->len == 0) continue;
            if (*n >= cap) return;
            p[*n].text = f->text;
            p[*n].len = f->len;
            p[*n].gap_before = (prev == NULL) || (f->x > prev->x + prev->width + 0.5);
            ys[*n] = r->top + dy;
            ++*n;
            prev = f;
        }
    }
}

/* Recomputes the matches against layout L when the query, the layout or the document
 * changed. Keeps the current match index when it is still in range. */
void fip_sync(browser_window *w, const rc_layout *L) {
    if (!w->fip_open) return;
    if (!w->fip_dirty && w->fip_gen == w->lc_gen && w->fip_serial == w->doc_serial) return;
    long keep = w->fip_dirty ? 0 : w->fip_cur;
    w->fip_dirty = 0;
    w->fip_gen = w->lc_gen;
    w->fip_serial = w->doc_serial;
    fip_clear_hits(w);
    uint32_t q[FT_QUERY_MAX];
    size_t qn = ft_compile(tf_text(&w->fip_field), tf_len(&w->fip_field), q, FT_QUERY_MAX);
    if (qn == 0 || L == NULL) return;
    size_t cap = L->nfrag;
    for (size_t i = 0; i < L->noof_sub; ++i)
        if (L->oof_sub[i].L != NULL) cap += L->oof_sub[i].L->nfrag;
    if (cap == 0) return;
    ft_piece *p = (ft_piece *)calloc(cap, sizeof *p);
    double *ys = (double *)calloc(cap, sizeof *ys);
    ft_match *m = (ft_match *)calloc(FT_MATCH_MAX, sizeof *m);
    size_t scap = (size_t)FT_MATCH_MAX * 8u;
    ft_span *sp = (ft_span *)calloc(scap, sizeof *sp);
    if (p == NULL || ys == NULL || m == NULL || sp == NULL) goto out;
    size_t n = 0;
    fip_collect(L, 0.0, p, ys, cap, &n);
    for (size_t i = 0; i < L->noof_sub; ++i)
        if (L->oof_sub[i].L != NULL) fip_collect(L->oof_sub[i].L, L->oof_sub[i].dy, p, ys, cap, &n);
    size_t nm = 0;
    if (ft_search(p, n, q, qn, m, FT_MATCH_MAX, &nm, &w->fip_trunc) != FT_OK || nm == 0) goto out;
    size_t ns = ft_spans(p, n, m, nm, sp, scap);
    w->fip_hits = (fip_hit *)calloc(ns > 0 ? ns : 1, sizeof *w->fip_hits);
    w->fip_y = (double *)calloc(nm, sizeof *w->fip_y);
    if (w->fip_hits == NULL || w->fip_y == NULL) { fip_clear_hits(w); goto out; }
    for (size_t i = 0; i < ns; ++i) {
        w->fip_hits[i].addr = (uintptr_t)p[sp[i].piece].text + sp[i].start;
        w->fip_hits[i].len = sp[i].end - sp[i].start;
        w->fip_hits[i].match = sp[i].match;
        w->fip_hits[i].cont = (i + 1 < ns && sp[i + 1].match == sp[i].match);
    }
    qsort(w->fip_hits, ns, sizeof *w->fip_hits, fip_hit_cmp);
    for (size_t i = 0; i < nm; ++i) w->fip_y[i] = ys[m[i].start.piece];
    w->fip_nhit = ns;
    w->fip_total = nm;
    w->fip_cur = (keep >= 0 && (size_t)keep < nm) ? keep : 0;
out:
    free(p);
    free(ys);
    free(m);
    free(sp);
}

/* Scrolls the current match into view (a third of the way down) when it is outside it. */
void fip_reveal(browser_window *w, double content_h) {
    if (!w->fip_scroll) return;
    w->fip_scroll = 0;
    if (w->fip_cur < 0 || (size_t)w->fip_cur >= w->fip_total || w->fip_y == NULL) return;
    double y = w->fip_y[w->fip_cur] + page_gutter(w);
    double margin = content_h * 0.1;
    if (y >= w->scroll + margin && y <= w->scroll + content_h - margin) return;
    w->scroll = y - content_h / 3.0;
}

void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                              const rc_row *r, double left, double ry,
                              double content_w, double band_w) {
    paint_content_row_ex(cr, w, L, r, left, ry, content_w, band_w, ROW_PAINT_ALL);
}

void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                                 const rc_row *r, double left, double ry,
                                 double content_w, double band_w, int mode) {
    const ui_theme *th = &w->theme;

    if (r->hidden) return;  /* visibility:hidden: space stood, nothing paints */

    if (r->kind == RC_SVG && r->blk != NULL && r->blk->text != NULL) {
        double dw = (r->bg_w > 0.0) ? r->bg_w : content_w;
        double dx = left + r->x_off;
        /* An SVG is a replaced element: the parent's text-align places it, like
         * any other inline box. A container item (a button's anonymous row, a flex
         * column) was already placed by the layout in its own column: the slack is
         * measured against that column, never against the whole page. */
        double slack = (r->blk->cont_id >= 0) ? 0.0 : content_w - dw;
        if (slack > 0.0) {
            if (r->align == CSS_ALIGN_CENTER)     dx += slack / 2.0;
            else if (r->align == CSS_ALIGN_RIGHT) dx += slack;
        }
        paint_svg_at(cr, r->blk, replaced_current_color(w, r->blk),
                     dx, ry, dw, r->height);
        return;
    }
    /* A replaced row placed in a flex/grid column carries its column offset in
     * r->x_off and the column width in r->bg_w (both 0 for a normal in-flow row, so
     * top-level layout is unchanged). Painting at `left` with the full content width
     * ignored the column and stacked every column's replaced element at x=0, on top
     * of each other -- the jkanime header/poster overlap. */
    if (r->kind == RC_IMAGE && r->blk != NULL) {
        double cw = (r->bg_w > 0.0) ? r->bg_w : content_w;
        paint_image_row(cr, w, r->blk, left + r->x_off, ry, cw, r->height);
        return;
    }
    if (r->kind == RC_VIDEO) {
        if (r->blk != NULL) {
            double cw = (r->bg_w > 0.0) ? r->bg_w : content_w;
            paint_video_row(cr, w, r->blk, left + r->x_off, ry, cw, r->height);
            return;
        }
    }
    if (r->kind == RC_INPUT && r->blk != NULL) {
        double cw = (r->bg_w > 0.0) ? r->bg_w : content_w;
        draw_input_row(cr, w, r->blk, left + r->x_off, cw, ry, r->ascent, r->height);
        return;
    }

    if (mode == ROW_PAINT_CONTENT) {
        /* the band was painted by the earlier pass */
    } else if (r->banner) {
        set_rgb(cr, th->notice_bg);
        cairo_rectangle(cr, 0.0, ry, band_w, r->height);
        cairo_fill(cr);
    } else if (r->bg_rgb >= 0) {
        /* Row-bg dedup (2026-07-19): a row whose bg cascades the SAME color
         * its owning box already filled repaints nothing -- the box covered
         * the area, and this opaque full-width band would destroy translucent
         * (rgba/backdrop-filter) panels and overhang narrow boxes. A row with
         * its own DISTINCT bg (an inline span highlight) still paints. */
        int own_bid = row_owner_block_id(L, r);
        const pv_box_def *own_bd = (own_bid >= 0 && w->doc != NULL)
                                 ? rd_box_at(w->doc, own_bid) : NULL;
        if (own_bd == NULL || own_bd->bg_rgb != r->bg_rgb) {
            /* Author background-color behind the block's text (content box).
             * Stage 2: r->x_off carries the column offset (flex/grid) OR the
             * positioned box's resolved x. Either way the background sits on
             * top of the same rect the text is drawn in. A container item's
             * background is clipped to its own column (bg_w). */
            double bw = (r->bg_w > 0.0) ? r->bg_w : content_w;
            set_rgb(cr, rgb_from_packed(r->bg_rgb));
            cairo_rectangle(cr, left + r->x_off, ry, bw, r->height);
            cairo_fill(cr);
        }
    }
    if (mode == ROW_PAINT_BAND) return;
    double baseline = ry + r->ascent;
    /* row origin (column offset for flex/grid) plus any author text-align shift. */
    double rx = left + r->x_off + row_align_offset(L, r, content_w);
    /* text-align: justify: distribute slack evenly between SPACE characters */
    double jgap = row_justify_gap(L, r, content_w);
    double jdx = 0.0; /* accumulates per-fragment justify shift */
    /* Gradient text (2026-07-19): the pattern spans the row's full text extent
     * so fragments of one row share a continuous gradient (pattern coordinates
     * are user-space; each fragment just draws at its own x). Multi-line
     * restarts per row -- documented v1 approximation (spec/css.md). */
    double grad_row_w = 0.0;
    for (size_t k = r->first; k < r->first + r->count && k < L->nfrag; ++k) {
        const rc_frag *gf = &L->frags[k];
        if (gf->grad_n >= 2 && gf->x + gf->width > grad_row_w)
            grad_row_w = gf->x + gf->width;
    }
    for (size_t k = r->first; k < r->first + r->count && k < L->nfrag; ++k) {
        const rc_frag *f = &L->frags[k];
        /* visibility:hidden (CSS 2.1 11.2): the fragment kept its width so the line
         * still breaks where it did, but nothing about it paints -- not the glyphs,
         * not its inline background, not its decoration. */
        if (f->hidden) continue;
        double fx = rx + f->x + jdx;
        /* An atomic inline replaced element (R7): paints inside the line box,
         * sitting on the baseline, instead of owning a row. */
        if (f->repl != NULL) {
            paint_inline_replaced(cr, w, f, fx,
                                  baseline - ((f->repl_asc > 0.0) ? f->repl_asc : f->repl_h) + f->repl_dy);
            continue;
        }
        /* Inline background (<code>, <mark>, a highlighted <span>): fills behind
         * THIS fragment's glyphs only, not the whole line. The row band above only
         * covers a line whose fragments agree on a background; an inline highlight
         * lives inside a line that does not, so without this it painted nothing at
         * all. Skipped when the row band already filled the same colour. */
        if (f->bg_rgb >= 0 && f->bg_rgb != r->bg_rgb) {
            /* Reach to the next fragment when it shares this background: words are
             * separate fragments and the inter-word space is pen advance, not
             * fragment width, so filling each fragment alone left a hole in the
             * middle of `<code>code span</code>`. A browser paints ONE box. */
            double bgw = f->width;
            if (k + 1 < r->first + r->count && k + 1 < L->nfrag) {
                const rc_frag *nf = &L->frags[k + 1];
                if (nf->bg_rgb == f->bg_rgb && nf->x > f->x) bgw = nf->x - f->x;
            }
            set_rgb(cr, rgb_from_packed(f->bg_rgb));
            cairo_rectangle(cr, fx, ry, bgw, r->height);
            cairo_fill(cr);
        }
        content_font_ex(cr, f->font_size, f->bold, f->italic, f->family, f->webfont,
                        f->localfont);
        if (w->fip_painting && w->fip_nhit > 0) {
            const rc_frag *gf = (k + 1 < r->first + r->count && k + 1 < L->nfrag)
                              ? &L->frags[k + 1] : NULL;
            double gap = (gf != NULL && gf->x > f->x + f->width && gf->x - (f->x + f->width) < f->font_size)
                       ? gf->x - (f->x + f->width) : 0.0;
            fip_paint_frag(cr, w, f, fx, ry, r->height, gap);
        }
        /* vertical-align sub/super shifts this fragment's baseline (and the
         * decorations below); default valign_dy 0 keeps it on the line. */
        double fbaseline = baseline + f->valign_dy;
        /* Accumulate justify offset: count spaces in this fragment */
        if (jgap > 0.0)
            for (size_t i = 0; i < f->len; ++i)
                if (f->text[i] == ' ') jdx += jgap;
        /* Author text-shadow: one offset copy behind the glyphs, in the shadow color
         * (honoring opacity). shadow_color -1 (the default) means no shadow.
         * CC_COLOR_CURRENT (-2) resolves to the fragment's text color. */
        if (f->shadow_color >= 0 || f->shadow_color == CC_COLOR_CURRENT) {
            ui_rgb sc = (f->shadow_color >= 0) ? rgb_from_packed(f->shadow_color) : f->color;
            set_rgb_alpha(cr, sc, f->opacity);
            styled_draw(cr, fx + f->shadow_dx, fbaseline + f->shadow_dy, f);
        }
        if (f->grad_n >= 2 && grad_row_w > 0.0) {
            double ga = (f->opacity >= 0 && f->opacity <= 100)
                      ? (double)f->opacity / 100.0 : 1.0;
            cairo_pattern_t *tp = bui_linear_grad(rx, ry, grad_row_w, r->height,
                                                  f->grad_angle, f->grad_c, NULL,
                                                  f->grad_n, ga);
            cairo_set_source(cr, tp);
            styled_draw(cr, fx, fbaseline, f);
            cairo_pattern_destroy(tp);
        } else {
            set_rgb_alpha(cr, f->color, f->opacity);
            styled_draw(cr, fx, fbaseline, f);
        }
        if (f->underline || f->strike || f->overline) {
            /* Author text-decoration sub-properties override the line stroke:
             * - color -1/CC_COLOR_CURRENT means use the fragment's text color
             * - thickness -1 means use the default 1.0px
             * - style 0 (unset) means solid; CSS_TDS_WAVY draws an approximate
             *   sine wave; CSS_TDS_DOUBLE draws two parallel strokes; CSS_TDS_DASHED
             *   and DOTTED use cairo dashes. The shared helper paint_deco_line
             *   handles all six styles at a given y coordinate. */
            ui_rgb deco_rgb = (f->deco_color >= 0) ? rgb_from_packed(f->deco_color)
                            : (f->deco_color == CC_COLOR_CURRENT) ? f->color
                            : f->color;
            double deco_thick = (f->deco_thick >= 0) ? (double)f->deco_thick : UI_UNDERLINE_THICK;
            set_rgb(cr, deco_rgb);
            double x0 = fx, x1 = x0 + f->width;
            /* A decoration belongs to the INLINE element, not to each word: when
             * the next fragment on the line comes from the same element (same
             * link, or same source node) the line runs on across the space
             * between them, as every browser draws it. */
            double xn = x1;
            const rc_frag *nf = (k + 1 < r->first + r->count && k + 1 < L->nfrag)
                              ? &L->frags[k + 1] : NULL;
            if (nf != NULL && !nf->hidden && nf->repl == NULL &&
                ((f->href != NULL && nf->href == f->href) ||
                 (f->node_id != DOM_NODE_NONE && nf->node_id == f->node_id)) &&
                nf->x > f->x + f->width && nf->x - (f->x + f->width) < f->font_size)
                xn = rx + nf->x + jdx;
            if (f->underline) {
                /* text-underline-offset: the line sits that far below the alphabetic baseline
                 * (its top edge, as Gecko places it), instead of the font-derived default. */
                double uy = f->deco_ul_on
                          ? fbaseline + (double)f->deco_ul_px + deco_thick * 0.5
                          : fbaseline + f->font_size * UI_UNDERLINE_OFFSET;
                paint_deco_line(cr, x0, (nf != NULL && nf->underline) ? xn : x1, uy,
                                deco_thick, f->deco_style);
            }
            if (f->strike) {
                double sy = fbaseline - f->font_size * UI_STRIKE_OFFSET;
                paint_deco_line(cr, x0, (nf != NULL && nf->strike) ? xn : x1, sy,
                                deco_thick, f->deco_style);
            }
            if (f->overline) {
                double oy = fbaseline - f->font_size * UI_OVERLINE_OFFSET;
                paint_deco_line(cr, x0, (nf != NULL && nf->overline) ? xn : x1, oy,
                                deco_thick, f->deco_style);
            }
        }
    }
}

/* Returns nonzero if a box clips content on either axis (single predicate with
 * the layout path's close_top_box, which decides the scroll-container cut). */
int ov_box_clips(const pv_box_def *d) {
    if (d == NULL) return 0;
    return bx_content_clipped(d->overflow_x, d->overflow_y);
}

/* Walks the ancestor chain of block_id and collects overflow:hidden box IDs
 * into out[] (outermost first). Returns count, limited to OV_MAX_DEPTH. */
int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap) {
    int tmp[OV_MAX_DEPTH], n = 0;
    for (int id = block_id; id >= 0 && n < cap; ) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) break;
        if (ov_box_clips(d)) tmp[n++] = id;
        /* No overflow clip above a viewport-pinned fixed box applies to it: its
         * containing block is the viewport (CSS Overflow 3 §2.3). */
        if (d->position == CSS_POS_FIXED &&
            bt_fixed_pinned(doc->boxes, rd_box_count(doc), id))
            break;
        id = d->parent_id;
    }
    /* tmp is innermost..outermost; reverse to outermost..innermost */
    for (int i = 0; i < n; ++i) out[i] = tmp[n - 1 - i];
    return n;
}
