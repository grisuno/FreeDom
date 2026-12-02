/*
 * test_canvas2d -- CMocka suite for the 2D canvas engine (spec/canvas2d.md).
 */
#define _GNU_SOURCE
#include <math.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <cmocka.h>

#include "canvas2d.h"

static void px(c2d_canvas *c, int x, int y, uint8_t out[4]) {
    assert_int_equal(c2d_get_image_data(c, x, y, 1, 1, out), C2D_OK);
}

static void assert_px(c2d_canvas *c, int x, int y, int r, int g, int b, int a) {
    uint8_t p[4];
    px(c, x, y, p);
    assert_true(abs((int)p[0] - r) <= 1 && abs((int)p[1] - g) <= 1
                && abs((int)p[2] - b) <= 1 && abs((int)p[3] - a) <= 1);
}

static c2d_canvas *mk(uint32_t w, uint32_t h) {
    c2d_canvas *c = NULL;
    assert_int_equal(c2d_new(w, h, &c), C2D_OK);
    assert_non_null(c);
    return c;
}

static void set_fill(c2d_canvas *c, const char *css) {
    double rgba[4];
    assert_int_equal(c2d_parse_color(css, rgba), 0);
    c2d_set_color(c, 0, rgba);
}

static void test_fill_rect_and_readback(void **state) {
    (void)state;
    c2d_canvas *c = mk(10, 10);
    set_fill(c, "#ff0000");
    c2d_fill_rect(c, 0, 0, 5, 5);
    assert_px(c, 0, 0, 255, 0, 0, 255);
    assert_px(c, 4, 4, 255, 0, 0, 255);
    assert_px(c, 7, 7, 0, 0, 0, 0);
    /* outside the canvas reads transparent */
    assert_px(c, -3, 2, 0, 0, 0, 0);
    assert_px(c, 20, 2, 0, 0, 0, 0);
    c2d_free(c);
}

static void test_global_alpha_unpremultiplied(void **state) {
    (void)state;
    c2d_canvas *c = mk(4, 4);
    set_fill(c, "blue");
    c2d_set_global_alpha(c, 0.5);
    c2d_fill_rect(c, 0, 0, 4, 4);
    assert_px(c, 1, 1, 0, 0, 255, 128);
    /* out-of-range alpha is ignored (HTML) */
    c2d_set_global_alpha(c, 3.0);
    assert_true(fabs(c2d_global_alpha(c) - 0.5) < 1e-9);
    c2d_set_global_alpha(c, NAN);
    assert_true(fabs(c2d_global_alpha(c) - 0.5) < 1e-9);
    c2d_free(c);
}

static void test_arc_fill(void **state) {
    (void)state;
    c2d_canvas *c = mk(10, 10);
    set_fill(c, "#00ff00");
    c2d_begin_path(c);
    assert_int_equal(c2d_arc(c, 5, 5, 4, 0, 2 * M_PI, 0), C2D_OK);
    c2d_fill(c, 0);
    assert_px(c, 5, 5, 0, 255, 0, 255);
    assert_px(c, 0, 0, 0, 0, 0, 0);
    assert_int_equal(c2d_arc(c, 5, 5, -1, 0, 1, 0), C2D_ERR_INVALID);
    c2d_free(c);
}

static void test_transform_and_state(void **state) {
    (void)state;
    c2d_canvas *c = mk(10, 10);
    set_fill(c, "red");
    c2d_save(c);
    c2d_transform(c, 1, 0, 0, 1, 5, 5);
    c2d_fill_rect(c, 0, 0, 1, 1);
    double m[6];
    c2d_get_transform(c, m);
    assert_true(m[4] == 5 && m[5] == 5);
    c2d_restore(c);
    c2d_get_transform(c, m);
    assert_true(m[0] == 1 && m[3] == 1 && m[4] == 0 && m[5] == 0);
    assert_px(c, 5, 5, 255, 0, 0, 255);
    assert_px(c, 0, 0, 0, 0, 0, 0);
    /* restore without save does nothing; many saves are bounded */
    c2d_restore(c);
    for (int i = 0; i < 1000; ++i) c2d_save(c);
    for (int i = 0; i < 1000; ++i) c2d_restore(c);
    c2d_free(c);
}

static void test_clip(void **state) {
    (void)state;
    c2d_canvas *c = mk(10, 10);
    c2d_begin_path(c);
    c2d_rect(c, 2, 2, 3, 3);
    c2d_clip(c, 0);
    set_fill(c, "#0000ff");
    c2d_fill_rect(c, 0, 0, 10, 10);
    assert_px(c, 3, 3, 0, 0, 255, 255);
    assert_px(c, 0, 0, 0, 0, 0, 0);
    assert_px(c, 6, 6, 0, 0, 0, 0);
    c2d_free(c);
}

static void test_draw_image_scaled(void **state) {
    (void)state;
    c2d_canvas *c = mk(8, 8);
    uint32_t src[4] = { 0xFFFF0000u, 0xFFFF0000u, 0xFFFF0000u, 0xFFFF0000u };
    c2d_set_smoothing(c, 0);
    assert_int_equal(c2d_draw_image(c, (const uint8_t *)src, 2, 2, 8, 0, 0, 2, 2, 0, 0, 4, 4),
                     C2D_OK);
    assert_px(c, 3, 3, 255, 0, 0, 255);
    assert_px(c, 5, 5, 0, 0, 0, 0);
    /* source rectangle outside the bitmap draws nothing, never reads out of bounds */
    assert_int_equal(c2d_draw_image(c, (const uint8_t *)src, 2, 2, 8, 0, 0, 0, 0, 4, 4, 4, 4),
                     C2D_OK);
    assert_px(c, 5, 5, 0, 0, 0, 0);
    /* a stretch past C2D_MAX_SCALE draws nothing and never crashes (fuzz-c2d) */
    assert_int_equal(c2d_draw_image(c, (const uint8_t *)src, 2, 2, 8, 0, 0, 1e-9, 1e-9, 0, 0, 8, 8), C2D_OK);
    assert_px(c, 5, 5, 0, 0, 0, 0);
    /* transform x stretch past pixman's 16.16 range: skipped, never a crash (fuzz-c2d) */
    c2d_save(c);
    c2d_set_transform(c, -78129.2, -78129.2, -78129.2, 14.75, 0, 0);
    assert_int_equal(c2d_draw_image(c, (const uint8_t *)src, 2, 2, 8, 0, 0, 2, 2, 5, 0, 83062, 279628), C2D_OK);
    c2d_restore(c);
    /* canvas into canvas */
    c2d_canvas *d = mk(8, 8);
    uint32_t w, h, st;
    const uint8_t *p = c2d_pixels(c, &w, &h, &st);
    assert_non_null(p);
    assert_int_equal(c2d_draw_image(d, p, w, h, st, 0, 0, w, h, 0, 0, w, h), C2D_OK);
    assert_px(d, 1, 1, 255, 0, 0, 255);
    c2d_free(d);
    /* a canvas onto itself (its own pixels as the source) reads a snapshot */
    p = c2d_pixels(c, &w, &h, &st);
    assert_int_equal(c2d_draw_image(c, p, w, h, st, 0, 0, 4, 4, 4, 4, 4, 4), C2D_OK);
    assert_px(c, 5, 5, 255, 0, 0, 255);
    c2d_free(c);
}

static void test_put_image_data_replaces(void **state) {
    (void)state;
    c2d_canvas *c = mk(4, 4);
    set_fill(c, "#ffffff");
    c2d_fill_rect(c, 0, 0, 4, 4);
    uint8_t rgba[2 * 2 * 4];
    memset(rgba, 0, sizeof rgba);
    rgba[0] = 10; rgba[1] = 20; rgba[2] = 30; rgba[3] = 255;
    assert_int_equal(c2d_put_image_data(c, rgba, 2, 2, 1, 1, 0, 0, 2, 2), C2D_OK);
    assert_px(c, 1, 1, 10, 20, 30, 255);
    assert_px(c, 2, 2, 0, 0, 0, 0);   /* alpha 0 replaces, it does not compose */
    assert_px(c, 0, 0, 255, 255, 255, 255);
    /* a put partly off the canvas is clipped, never written out of bounds */
    assert_int_equal(c2d_put_image_data(c, rgba, 2, 2, 3, 3, 0, 0, 2, 2), C2D_OK);
    assert_px(c, 3, 3, 10, 20, 30, 255);
    c2d_free(c);
}

static void test_clear_rect_and_composite(void **state) {
    (void)state;
    c2d_canvas *c = mk(4, 4);
    set_fill(c, "black");
    c2d_fill_rect(c, 0, 0, 4, 4);
    c2d_clear_rect(c, 0, 0, 2, 2);
    assert_px(c, 0, 0, 0, 0, 0, 0);
    assert_px(c, 3, 3, 0, 0, 0, 255);
    assert_int_equal(c2d_set_composite(c, "destination-out"), C2D_OK);
    assert_string_equal(c2d_composite(c), "destination-out");
    c2d_fill_rect(c, 2, 2, 2, 2);
    assert_px(c, 3, 3, 0, 0, 0, 0);
    assert_int_equal(c2d_set_composite(c, "bogus"), C2D_ERR_INVALID);
    assert_string_equal(c2d_composite(c), "destination-out");
    c2d_free(c);
}

static void test_non_finite_is_noop(void **state) {
    (void)state;
    c2d_canvas *c = mk(4, 4);
    set_fill(c, "red");
    c2d_fill_rect(c, NAN, 0, 4, 4);
    c2d_fill_rect(c, 0, 0, INFINITY, 4);
    assert_px(c, 1, 1, 0, 0, 0, 0);
    c2d_transform(c, NAN, 0, 0, 1, 0, 0);
    double m[6];
    c2d_get_transform(c, m);
    assert_true(m[0] == 1);
    /* a singular transform paints nothing but never fails */
    c2d_set_transform(c, 0, 0, 0, 0, 0, 0);
    c2d_fill_rect(c, 0, 0, 4, 4);
    assert_px(c, 1, 1, 0, 0, 0, 0);
    /* a scale past C2D_MAX_SCALE is degenerate too (fuzz-c2d: a 4e6 scale stroked for seconds) */
    c2d_set_transform(c, 4e6, 0, 0, 4e6, 0, 0);
    c2d_begin_path(c);
    c2d_rect(c, 0, 0, 1, 1);
    c2d_stroke(c);
    c2d_fill_rect(c, 0, 0, 4, 4);
    assert_px(c, 1, 1, 0, 0, 0, 0);
    c2d_free(c);
}

static void test_bounds_and_resize(void **state) {
    (void)state;
    c2d_canvas *c = NULL;
    assert_int_equal(c2d_new(C2D_MAX_SIDE + 1u, 1, &c), C2D_ERR_TOO_BIG);
    assert_int_equal(c2d_new(20000, 20000, &c), C2D_ERR_TOO_BIG);
    c = mk(0, 0);
    c2d_fill_rect(c, 0, 0, 10, 10);
    uint8_t p[4];
    assert_int_equal(c2d_get_image_data(c, 0, 0, 1, 1, p), C2D_OK);
    assert_int_equal(p[3], 0);
    assert_int_equal(c2d_resize(c, 3, 3), C2D_OK);
    set_fill(c, "red");
    c2d_fill_rect(c, 0, 0, 3, 3);
    c2d_set_global_alpha(c, 0.25);
    assert_int_equal(c2d_resize(c, 3, 3), C2D_OK);
    assert_px(c, 1, 1, 0, 0, 0, 0);
    assert_true(c2d_global_alpha(c) == 1.0);
    assert_int_equal(c2d_take_dirty(c), 1);
    assert_int_equal(c2d_take_dirty(c), 0);
    c2d_free(c);
}

static void test_colors(void **state) {
    (void)state;
    double v[4];
    char s[40];
    assert_int_equal(c2d_parse_color("rgba(255, 0, 0, 0.5)", v), 0);
    assert_true(v[0] == 1.0 && v[3] == 0.5);
    assert_true(c2d_serialize_color(v, s, sizeof s) > 0);
    assert_string_equal(s, "rgba(255, 0, 0, 0.5)");
    assert_int_equal(c2d_parse_color("#00ff0080", v), 0);
    assert_true(fabs(v[3] - 128.0 / 255.0) < 1e-9);
    assert_int_equal(c2d_parse_color("rgb(0 0 255 / 25%)", v), 0);
    assert_true(fabs(v[3] - 0.25) < 1e-9 && v[2] == 1.0);
    assert_int_equal(c2d_parse_color("Teal", v), 0);
    assert_true(c2d_serialize_color(v, s, sizeof s) > 0);
    assert_string_equal(s, "#008080");
    assert_int_equal(c2d_parse_color("transparent", v), 0);
    assert_true(v[3] == 0.0);
    assert_true(c2d_serialize_color(v, s, sizeof s) > 0);
    assert_string_equal(s, "rgba(0, 0, 0, 0)");
    assert_int_equal(c2d_parse_color("not-a-color", v), -1);
    assert_int_equal(c2d_parse_color("", v), -1);
}

static void test_gradient_and_dash(void **state) {
    (void)state;
    c2d_canvas *c = mk(10, 1);
    const double geo[6] = { 0, 0, 10, 0, 0, 0 };
    const double stops[10] = { 0, 1, 0, 0, 1,  1, 0, 0, 1, 1 };
    assert_int_equal(c2d_set_gradient(c, 0, 0, geo, stops, 2), C2D_OK);
    c2d_fill_rect(c, 0, 0, 10, 1);
    uint8_t a[4], b[4];
    px(c, 0, 0, a);
    px(c, 9, 0, b);
    assert_true(a[0] > 200 && a[2] < 60);
    assert_true(b[2] > 200 && b[0] < 60);
    const double bad[2] = { 1, -1 };
    assert_int_equal(c2d_set_dash(c, bad, 2, 0), C2D_ERR_INVALID);
    assert_int_equal(c2d_set_gradient(c, 0, 0, geo, stops, C2D_MAX_STOPS + 1), C2D_ERR_INVALID);
    c2d_free(c);
}

static void test_point_in_path(void **state) {
    (void)state;
    c2d_canvas *c = mk(10, 10);
    c2d_begin_path(c);
    c2d_rect(c, 2, 2, 4, 4);
    assert_true(c2d_is_point_in_path(c, 3, 3, 0));
    assert_false(c2d_is_point_in_path(c, 8, 8, 0));
    c2d_free(c);
}

/* A dash pattern with tiny segments over a huge path must not explode (found by fuzz-c2d:
 * a 3 GB allocation inside the stroker). */
static void test_dash_work_is_bounded(void **state) {
    (void)state;
    c2d_canvas *c = mk(8, 8);
    const double tiny[2] = { 0.001, 0.001 };
    assert_int_equal(c2d_set_dash(c, tiny, 2, 0), C2D_OK);
    c2d_begin_path(c);
    c2d_move_to(c, -4e6, 4);
    c2d_line_to(c, 4e6, 4);
    c2d_line_to(c, 4e6, -4e6);
    c2d_line_to(c, -4e6, 4e6);
    c2d_stroke(c);
    uint8_t p[4];
    px(c, 3, 4, p);
    assert_true(p[3] > 100);   /* still painted: the line, without its dashes */
    c2d_free(c);
}

/* A path whose flattening is millions of crossing edges (huge overlapping ellipses: fuzz-c2d) made
 * Cairo's tessellator run for minutes. Past C2D_MAX_PATH_EDGES the fill/stroke/clip draws nothing
 * (fail closed, bounded work); an ordinary path is unaffected. */
static void test_path_work_is_bounded(void **state) {
    (void)state;
    c2d_canvas *c = NULL;
    assert_int_equal(c2d_new(41, 49, &c), C2D_OK);
    alarm(20);
    {
        (void)c2d_ellipse(c,143922.1875,143922.1875,143922.1875,189154.875,143922.1875,143922.1875,143922.1875,1);
        (void)c2d_ellipse(c,402978.1875,1650614882000000.0,1967141474000000.0,410160.625,402978.1875,1650614882000000.0,1967141474000000.0,1);
        (void)c2d_ellipse(c,402982.125,189154.875,189154.875,189154.875,402982.125,189154.875,189154.875,1);
        (void)c2d_ellipse(c,402982.125,1650614882000000.0,1937063986000000.0,1701061386000000.0,402982.125,1650614882000000.0,1937063986000000.0,1);
        c2d_quad_to(c,410160.625,431943.1875,145222.0625,143922.1875);
        (void)c2d_ellipse(c,778199650000000.0,189154.875,189154.875,189154.875,778199650000000.0,189154.875,189154.875,1);
        (void)c2d_ellipse(c,402978.1875,1650614882000000.0,774778466000000.0,189154.875,402978.1875,1650614882000000.0,774778466000000.0,1);
        (void)c2d_ellipse(c,402978.1875,1650614882000000.0,1967141474000000.0,410160.625,402978.1875,1650614882000000.0,1967141474000000.0,1);
        (void)c2d_ellipse(c,402982.125,189154.875,189154.875,189154.875,402982.125,189154.875,189154.875,1);
        (void)c2d_ellipse(c,401970.1875,1650614882000000.0,774791778000000.0,189154.875,401970.1875,1650614882000000.0,774791778000000.0,1);
        (void)c2d_ellipse(c,143922.1875,143922.1875,1650614882000000.0,1919050338000000.0,143922.1875,143922.1875,1650614882000000.0,1);
        c2d_rect(c,143527.1875,190262.3125,189154.875,189154.875);
        c2d_rect(c,49344.75,-297096.5625,489335.4375,489335.4375);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_bezier_to(c,-472887.25,-472887.25,-472887.25,-472887.25,-472887.25,-472887.25);
        c2d_bezier_to(c,-472887.25,489672.75,61687.4375,61680.9375,-472887.25,489672.75);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_restore(c);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_restore(c);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_quad_to(c,399078.5625,176690.1875,401970.1875,774791778000000.0);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_fill(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_save(c);
        c2d_restore(c);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        (void)c2d_ellipse(c,143922.1875,402978.1875,778199650000000.0,61680.9375,143922.1875,402978.1875,778199650000000.0,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_clip(c,1);
        c2d_fill(c,1);
        c2d_quad_to(c,0.0,0.0,0.0,0.0);
        c2d_bezier_to(c,0.0,0.0,0.0,0.0,0.0,0.0);
    }
    c2d_fill(c, 0);
    alarm(0);
    uint8_t px[4];
    assert_int_equal(c2d_get_image_data(c, 20, 20, 1, 1, px), C2D_OK);
    assert_int_equal(px[3], 0);
    c2d_free(c);
    /* an ordinary circle still fills */
    assert_int_equal(c2d_new(20, 20, &c), C2D_OK);
    c2d_begin_path(c);
    assert_int_equal(c2d_arc(c, 10, 10, 8, 0, 6.2832, 0), C2D_OK);
    c2d_fill(c, 0);
    assert_int_equal(c2d_get_image_data(c, 10, 10, 1, 1, px), C2D_OK);
    assert_int_equal(px[3], 255);
    c2d_free(c);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_fill_rect_and_readback),
        cmocka_unit_test(test_path_work_is_bounded),
        cmocka_unit_test(test_global_alpha_unpremultiplied),
        cmocka_unit_test(test_arc_fill),
        cmocka_unit_test(test_transform_and_state),
        cmocka_unit_test(test_clip),
        cmocka_unit_test(test_draw_image_scaled),
        cmocka_unit_test(test_put_image_data_replaces),
        cmocka_unit_test(test_clear_rect_and_composite),
        cmocka_unit_test(test_non_finite_is_noop),
        cmocka_unit_test(test_bounds_and_resize),
        cmocka_unit_test(test_colors),
        cmocka_unit_test(test_gradient_and_dash),
        cmocka_unit_test(test_point_in_path),
        cmocka_unit_test(test_dash_work_is_bounded),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
