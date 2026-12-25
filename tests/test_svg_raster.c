/* tests/test_svg_raster.c -- CMocka suite for SVG-as-image rasterization (sr_).
 * spec/svg_raster.md section 4. */

#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <cmocka.h>

#include "svg_raster.h"

static img_status raster(const char *s, img_pixels *px) {
    return sr_rasterize((const uint8_t *)s, strlen(s), px);
}

static uint32_t pixel(const img_pixels *px, uint32_t x, uint32_t y) {
    uint32_t v;
    memcpy(&v, px->data + (size_t)y * px->stride + (size_t)x * 4u, sizeof v);
    return v;
}

static void test_sniff(void **state) {
    (void)state;
    const char *yes[] = {
        "<svg xmlns=\"http://www.w3.org/2000/svg\"/>",
        "\xEF\xBB\xBF  <svg>",
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<!-- logo -->\n<svg viewBox=\"0 0 1 1\">",
        "<?xml version=\"1.0\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"x\"><svg>",
        "<SVG>",
    };
    for (size_t i = 0; i < sizeof yes / sizeof *yes; ++i)
        assert_int_equal(sr_sniff((const uint8_t *)yes[i], strlen(yes[i])), 1);
    const char *no[] = { "\x89PNG\r\n\x1a\n", "<html><svg></svg></html>", "", "<!-- unterminated",
                         "<svgfoo>", "   " };
    for (size_t i = 0; i < sizeof no / sizeof *no; ++i)
        assert_int_equal(sr_sniff((const uint8_t *)no[i], strlen(no[i])), 0);
    assert_int_equal(sr_sniff(NULL, 4), 0);
}

static void test_rect_fills_red(void **state) {
    (void)state;
    img_pixels px;
    assert_int_equal(raster("<svg width=\"20\" height=\"10\"><rect width=\"20\" height=\"10\" "
                            "fill=\"red\"/></svg>", &px), IMG_OK);
    /* 20x10 CSS px is under SR_MIN_RASTER: drawn at density 4, 80x40 device px. */
    assert_int_equal(px.scale, 4);
    assert_int_equal(px.width, 80);
    assert_int_equal(px.height, 40);
    assert_int_equal(px.stride, 320);
    assert_int_equal(pixel(&px, 40, 20), 0xFFFF0000u);
    img_pixels_free(&px);
}

static void test_viewbox_sets_size_and_transparent_bg(void **state) {
    (void)state;
    img_pixels px;
    assert_int_equal(raster("<?xml version=\"1.0\"?><!-- c --><svg viewBox=\"0 0 40 20\">"
                            "<circle cx=\"10\" cy=\"10\" r=\"5\" fill=\"#0000ff\"/></svg>", &px),
                     IMG_OK);
    assert_int_equal(px.width / px.scale, 40);
    assert_int_equal(px.height / px.scale, 20);
    assert_int_equal(pixel(&px, 10 * px.scale, 10 * px.scale), 0xFF0000FFu);
    assert_int_equal(pixel(&px, 35 * px.scale, 10 * px.scale), 0u);   /* transparent */
    img_pixels_free(&px);
}

/* A viewBox alone is a ratio, not a size (CSS Images 3 5.1): a background fits it to its box. */
static void test_ratio_without_a_size(void **state) {
    (void)state;
    static const struct { const char *root; int ratio; } k[] = {
        { "viewBox='0 0 128 64'", 1 }, { "viewBox='0 0 128 64' width='32'", 0 },
        { "viewBox='0 0 128 64' width='100%'", 1 }, { "width='30' height='20'", 0 }, { "", 0 },
    };
    for (size_t i = 0; i < sizeof k / sizeof k[0]; ++i) {
        char b[256];
        img_pixels px;
        snprintf(b, sizeof b, "<svg %s><rect width='9' height='9'/></svg>", k[i].root);
        assert_int_equal(raster(b, &px), IMG_OK);
        assert_int_equal(px.ratio_only, k[i].ratio);
        img_pixels_free(&px);
    }
}

/* The colour overlay drawing programs export (flood, in the source, over the source) recolours what the
 * group paints; a filter that does anything else is left out, as before. */
static void test_colour_overlay_filter(void **state) {
    (void)state;
#define FLT(body) "<svg width='20' height='20'><defs><style>.c{filter:url(#f)}</style><filter id='f'>" body "</filter></defs>" \
                  "<g class='c'><rect width='10' height='20' fill='red'/><path d='M0 0' fill='none'/></g><rect x='10' width='10' height='20' fill='lime'/></svg>"
    static const struct { const char *svg; uint32_t in; } k[] = {
        { FLT("<feFlood result='a' flood-color='#41392f'/><feComposite result='b' operator='in' in2='SourceGraphic'/>"
              "<feBlend result='c' in2='SourceGraphic'/>"), 0xFF41392Fu },
        { FLT("<feFlood flood-color='#41392f'/><feComposite operator='in' in2='SourceAlpha'/>"), 0xFF41392Fu },
        { FLT("<feFlood flood-color='#41392f'/><feComposite operator='out' in2='SourceGraphic'/>"), 0xFFFF0000u },
        { FLT("<feFlood flood-color='#41392f'/><feComposite operator='in' in2='SourceGraphic'/><feBlend mode='multiply' in2='SourceGraphic'/>"), 0xFFFF0000u },
        { FLT("<feGaussianBlur/><feFlood flood-color='#41392f'/><feComposite operator='in' in2='SourceGraphic'/>"), 0xFFFF0000u },
        { FLT("<feFlood flood-color='#41392f'/>"), 0xFFFF0000u },
    };
#undef FLT
    for (size_t i = 0; i < sizeof k / sizeof k[0]; ++i) {
        img_pixels px;
        assert_int_equal(raster(k[i].svg, &px), IMG_OK);
        assert_int_equal(pixel(&px, 5 * px.scale, 10 * px.scale), k[i].in);
        assert_int_equal(pixel(&px, 15 * px.scale, 10 * px.scale), 0xFF00FF00u);
        img_pixels_free(&px);
    }
}

/* The root's size is a CSS length (SVG 2 8.1): an icon of `1em` is 16 px, not one; a percentage is no
 * size of its own, and one given side takes the other from the viewBox. */
static void test_root_size_has_units(void **state) {
    (void)state;
    static const struct { const char *attrs; uint32_t w, h; } T[] = {
        { "width='1em' height='1em'", 16, 16 },    { "width='1.5rem' height='12pt'", 24, 16 },
        { "width='32px' height=' 20 '", 32, 20 },  { "width='100%' height='100%'", 24, 24 },
        { "width='48'", 48, 48 },                  { "height='1in'", 96, 96 },
        { "width='4zz' height='4zz'", 24, 24 },
    };
    for (size_t i = 0; i < sizeof T / sizeof *T; ++i) {
        char svg[256];
        img_pixels px;
        (void)snprintf(svg, sizeof svg, "<svg viewBox='0 0 24 24' %s><path d='M0 0h24v24H0z'/></svg>", T[i].attrs);
        assert_int_equal(raster(svg, &px), IMG_OK);
        assert_int_equal(px.width / px.scale, T[i].w);
        assert_int_equal(px.height / px.scale, T[i].h);
        assert_int_equal(pixel(&px, (int)px.width / 2, (int)px.height / 2), 0xFF000000u);
        img_pixels_free(&px);
    }
}

static void test_large_svg_is_not_oversampled(void **state) {
    (void)state;
    img_pixels px;
    assert_int_equal(raster("<svg width=\"200\" height=\"50\"><rect width=\"9\" height=\"9\"/></svg>", &px),
                     IMG_OK);
    assert_int_equal(px.scale, 1);
    assert_int_equal(px.width, 200);
    img_pixels_free(&px);
}

static void test_huge_scales_down(void **state) {
    (void)state;
    img_pixels px;
    assert_int_equal(raster("<svg width=\"100000\" height=\"10\"><rect width=\"100000\" "
                            "height=\"10\"/></svg>", &px), IMG_OK);
    assert_true(px.width <= SR_MAX_DIM);
    assert_true(px.height >= 1);
    img_pixels_free(&px);
}

static void test_garbage_fails_closed(void **state) {
    (void)state;
    img_pixels px;
    memset(&px, 0xAB, sizeof px);
    assert_int_not_equal(raster("not an svg at all", &px), IMG_OK);
    assert_null(px.data);
    assert_int_equal(px.width, 0);
    assert_int_not_equal(sr_rasterize(NULL, 3, &px), IMG_OK);
    assert_int_not_equal(raster("<svg width=\"10\" height=\"10\"></svg>", &px), IMG_OK);
    assert_null(px.data);
}

static void test_text_is_skipped_not_fatal(void **state) {
    (void)state;
    img_pixels px;
    assert_int_equal(raster("<svg width=\"30\" height=\"10\"><rect width=\"5\" height=\"5\"/>"
                            "<text x=\"10\" y=\"8\">Hi</text></svg>", &px), IMG_OK);
    assert_int_equal(pixel(&px, 2 * px.scale, 2 * px.scale), 0xFF000000u);
    assert_int_equal(pixel(&px, 15 * px.scale, 6 * px.scale), 0u);
    img_pixels_free(&px);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_sniff),
        cmocka_unit_test(test_rect_fills_red),
        cmocka_unit_test(test_viewbox_sets_size_and_transparent_bg),
        cmocka_unit_test(test_root_size_has_units),
        cmocka_unit_test(test_ratio_without_a_size),
        cmocka_unit_test(test_colour_overlay_filter),
        cmocka_unit_test(test_large_svg_is_not_oversampled),
        cmocka_unit_test(test_huge_scales_down),
        cmocka_unit_test(test_garbage_fails_closed),
        cmocka_unit_test(test_text_is_skipped_not_fatal),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
