/* A retained resampled picture paints the very pixels a fresh one does (spec/scaled_picture.md). */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>

#include "bui_shared.h"

const cairo_user_data_key_t bui_mask_cache_key;

#define SIDE 64

static cairo_surface_t *picture(uint32_t seed) {
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 40, 30);
    uint8_t *d = cairo_image_surface_get_data(s);
    int st = cairo_image_surface_get_stride(s);
    for (int y = 0; y < 30; ++y)
        for (int x = 0; x < 40; ++x) {
            uint32_t v = 0xff000000u | ((uint32_t)(x * 6) << 16) | ((uint32_t)(y * 8) << 8) | ((seed * (uint32_t)(x ^ y)) & 0xff);
            memcpy(d + y * st + x * 4, &v, 4);
        }
    cairo_surface_mark_dirty(s);
    return s;
}

/* Paints img at (x, y) sized w x h, `times` in a row, and leaves the last result in out. */
static void paint(cairo_surface_t *img, int screen, int times, double x, double y, double w, double h, uint8_t *out) {
    static int on;
    for (int i = 0; i < times; ++i) {
        cairo_surface_t *t = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, SIDE, SIDE);
        cairo_t *cr = cairo_create(t);
        cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
        cairo_paint(cr);
        if (screen) cairo_set_user_data(cr, &bui_mask_cache_key, &on, NULL);
        cairo_translate(cr, x, y);
        cairo_rectangle(cr, 0.0, 0.0, w, h);
        cairo_clip(cr);
        cairo_matrix_t box;
        cairo_get_matrix(cr, &box);
        cairo_scale(cr, w / 40.0, h / 30.0);
        bui_draw_picture(cr, img, 40.0, 30.0, &box, w, h, 0);
        assert_int_equal(cairo_status(cr), CAIRO_STATUS_SUCCESS);
        cairo_destroy(cr);
        cairo_surface_flush(t);
        memcpy(out, cairo_image_surface_get_data(t), SIDE * SIDE * 4);
        cairo_surface_destroy(t);
    }
}

static void test_a_hit_is_the_picture(void **state) {
    (void)state;
    static const double T[][4] = {
        { 3, 5, 20, 15 }, { 3, 5, 55, 50 }, { -8, -4, 30, 40 }, { 3, 21, 20, 15 }, { 50, 50, 30, 30 }, { 0, 0, 80, 60 },
    };
    static uint8_t a[SIDE * SIDE * 4], b[SIDE * SIDE * 4];
    cairo_surface_t *plain = picture(7), *kept = picture(7);
    for (size_t i = 0; i < sizeof T / sizeof *T; ++i) {
        paint(plain, 0, 1, T[i][0], T[i][1], T[i][2], T[i][3], a);
        for (int n = 1; n <= 3; ++n) {
            paint(kept, 1, n, T[i][0], T[i][1], T[i][2], T[i][3], b);
            for (size_t k = 0; k < sizeof a; ++k)
                if (a[k] > b[k] + 1 || b[k] > a[k] + 1) fail_msg("case %zu, frame %d, byte %zu: %u %u", i, n, k, a[k], b[k]);
        }
    }
    cairo_surface_destroy(plain);
    cairo_surface_destroy(kept);
}

/* The copy belongs to the picture: another one in its place never shows the old pixels. */
static void test_a_new_picture_shows_itself(void **state) {
    (void)state;
    static uint8_t a[SIDE * SIDE * 4], b[SIDE * SIDE * 4], old[SIDE * SIDE * 4];
    cairo_surface_t *first = picture(7);
    paint(first, 1, 3, 3, 5, 20, 15, old);
    cairo_surface_destroy(first);
    cairo_surface_t *next = picture(99);
    paint(next, 1, 3, 3, 5, 20, 15, a);
    paint(next, 0, 1, 3, 5, 20, 15, b);
    assert_memory_equal(a, b, sizeof a);
    assert_memory_not_equal(a, old, sizeof a);
    cairo_surface_destroy(next);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_a_hit_is_the_picture),
        cmocka_unit_test(test_a_new_picture_shows_itself),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
