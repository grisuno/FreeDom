/* bui_scaled -- a picture resampled to its place on screen, retained across frames
 * (spec/scaled_picture.md). Every frame of the window repaints the page, and resampling the same
 * photographs again was most of the frame on an image-heavy page. */
#include "bui_shared.h"

/* Everything the resampled pixels are a function of besides the picture itself, whose surface owns the
 * copy: where the box falls inside its first pixel, its size, and the matrix the picture is drawn with.
 * Compared field by field; a NaN never equals. */
typedef struct scaled_key {
    double x, y, w, h;          /* the clip box in device units, from its first whole pixel */
    double sx, sy, px, py;      /* picture to device, from the same pixel */
    int    nearest;
} scaled_key;

typedef struct scaled_copy {
    scaled_key       seen, built;   /* asked for last / what `pixels` holds */
    cairo_surface_t *pixels;        /* NULL = nothing retained */
} scaled_copy;

static const cairo_user_data_key_t copy_key;

static int same(const scaled_key *a, const scaled_key *b) {
    return a->x == b->x && a->y == b->y && a->w == b->w && a->h == b->h && a->sx == b->sx && a->sy == b->sy &&
           a->px == b->px && a->py == b->py && a->nearest == b->nearest;
}

static void copy_free(void *p) {
    scaled_copy *c = (scaled_copy *)p;
    if (c->pixels != NULL) cairo_surface_destroy(c->pixels);
    free(c);
}

/* The clip (already set) and the picture under the current matrix. */
static void draw(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, int nearest) {
    cairo_set_source_surface(cr, img, 0.0, 0.0);
    cairo_pattern_set_filter(cairo_get_source(cr), nearest ? CAIRO_FILTER_NEAREST : CAIRO_FILTER_GOOD);
    /* The filter samples past the edge: the edge pixel itself, not transparency, or an enlarged
     * picture fades out at its borders. */
    cairo_pattern_set_extend(cairo_get_source(cr), CAIRO_EXTEND_PAD);
    cairo_rectangle(cr, 0.0, 0.0, nat_w, nat_h);
    cairo_fill(cr);
}

static cairo_surface_t *resample(cairo_surface_t *img, double nat_w, double nat_h, const scaled_key *k, int w, int h) {
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, w, h);
    if (cairo_surface_status(s) != CAIRO_STATUS_SUCCESS) { cairo_surface_destroy(s); return NULL; }
    cairo_t *c = cairo_create(s);
    cairo_rectangle(c, k->x, k->y, k->w, k->h);
    cairo_clip(c);
    cairo_matrix_t m = { k->sx, 0.0, 0.0, k->sy, k->px, k->py };
    cairo_set_matrix(c, &m);
    draw(c, img, nat_w, nat_h, k->nearest);
    int ok = cairo_status(c) == CAIRO_STATUS_SUCCESS;
    cairo_destroy(c);
    cairo_surface_flush(s);
    if (!ok) { cairo_surface_destroy(s); return NULL; }
    return s;
}

/* FREEDOM_SCALED_CHECK=1: every hit is resampled again and must be byte-identical. */
static void check_hit(cairo_surface_t *img, double nat_w, double nat_h, const scaled_copy *c, int w, int h) {
    static int on = -1;
    if (on < 0) on = getenv("FREEDOM_SCALED_CHECK") != NULL;
    if (!on) return;
    cairo_surface_t *f = resample(img, nat_w, nat_h, &c->built, w, h);
    if (f == NULL) return;
    size_t n = (size_t)cairo_image_surface_get_stride(f) * (size_t)h;
    if (memcmp(cairo_image_surface_get_data(f), cairo_image_surface_get_data(c->pixels), n) != 0) {
        fprintf(stderr, "bui_scaled: stale hit %dx%d\n", w, h);
        abort();
    }
    cairo_surface_destroy(f);
}

void bui_draw_picture(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, const cairo_matrix_t *box,
                      double dw, double dh, int nearest) {
    cairo_matrix_t p;
    cairo_get_matrix(cr, &p);
    double x0 = floor(box->x0), y0 = floor(box->y0);
    scaled_key k = { box->x0 - x0, box->y0 - y0, dw * box->xx, dh * box->yy, p.xx, p.yy, p.x0 - x0, p.y0 - y0, nearest };
    double w = ceil(k.x + k.w), h = ceil(k.y + k.h);
    int still = p.xx == 1.0 && p.yy == 1.0 && k.px == floor(k.px) && k.py == floor(k.py);   /* nothing to resample */
    if (still || cairo_get_user_data(cr, &bui_mask_cache_key) == NULL || p.xy != 0.0 || p.yx != 0.0 ||
        !(p.xx > 0.0) || !(p.yy > 0.0) || !(w >= 1.0) || !(h >= 1.0) || w * h > (double)FC_SCALED_MAX_PIXELS) {
        draw(cr, img, nat_w, nat_h, nearest);
        return;
    }
    scaled_copy *c = (scaled_copy *)cairo_surface_get_user_data(img, &copy_key);
    if (c == NULL) {
        c = (scaled_copy *)calloc(1, sizeof *c);
        if (c != NULL && cairo_surface_set_user_data(img, &copy_key, c, copy_free) != CAIRO_STATUS_SUCCESS) {
            free(c);
            c = NULL;
        }
    }
    int hit = c != NULL && c->pixels != NULL && same(&c->built, &k);
    /* Retained the second time it is asked for in a row: a picture that is moving, or shown at two sizes,
     * is not worth a copy nobody reads. */
    if (c != NULL && !hit && same(&c->seen, &k)) {
        cairo_surface_t *s = resample(img, nat_w, nat_h, &k, (int)w, (int)h);
        if (s != NULL) {
            if (c->pixels != NULL) cairo_surface_destroy(c->pixels);
            c->pixels = s;
            c->built = k;
            hit = 1;
        }
    } else if (hit) {
        check_hit(img, nat_w, nat_h, c, (int)w, (int)h);
    }
    if (c != NULL) c->seen = k;
    if (!hit) { draw(cr, img, nat_w, nat_h, nearest); return; }
    cairo_identity_matrix(cr);
    cairo_set_source_surface(cr, c->pixels, x0, y0);
    cairo_pattern_set_filter(cairo_get_source(cr), CAIRO_FILTER_NEAREST);
    cairo_rectangle(cr, x0, y0, w, h);
    cairo_fill(cr);
}
