/*
 * fuzz_canvas2d -- hostile operation sequences against the 2D canvas engine (spec/canvas2d.md).
 * Oracles: no crash/UB/leak; readback of an opaque putImageData pixel is exact (the engine never
 * reads or writes outside its surface); a canvas stays within its declared size.
 */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "canvas2d.h"

static double num(const uint8_t **p, const uint8_t *end) {
    if (end - *p < 4) return 0;
    int32_t v;
    memcpy(&v, *p, 4);
    *p += 4;
    switch (v & 7) {
        case 0: return NAN;
        case 1: return (v & 8) ? INFINITY : -INFINITY;
        case 2: return (double)v * 1e6;
        default: return (double)(v >> 8) / 16.0;
    }
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 3) return 0;
    c2d_canvas *c = NULL;
    if (c2d_new(data[0] % 64, data[1] % 64, &c) != C2D_OK) return 0;
    const uint8_t *p = data + 2, *end = data + size;
    static const char *ops[] = { "source-over", "copy", "xor", "multiply", "destination-in", "lighter", "bogus" };
    uint32_t img[16];
    for (int i = 0; i < 16; ++i) img[i] = 0xFF000000u | (uint32_t)(i * 0x111111u);
    int steps = 0;
    while (p < end && steps++ < 200) {
        uint8_t op = *p++;
        double a = num(&p, end), b = num(&p, end), cc = num(&p, end), d = num(&p, end);
        switch (op % 26) {
            case 0: c2d_save(c); break;
            case 1: c2d_restore(c); break;
            case 2: c2d_transform(c, a, b, cc, d, a, b); break;
            case 3: c2d_set_transform(c, a, b, cc, d, 0, 0); break;
            case 4: c2d_begin_path(c); break;
            case 5: c2d_move_to(c, a, b); break;
            case 6: c2d_line_to(c, a, b); break;
            case 7: (void)c2d_arc(c, a, b, cc, d, a, op & 1); break;
            case 8: (void)c2d_arc_to(c, a, b, cc, d, a); break;
            case 9: (void)c2d_ellipse(c, a, b, cc, d, a, b, cc, op & 1); break;
            case 10: c2d_bezier_to(c, a, b, cc, d, a, b); break;
            case 11: c2d_quad_to(c, a, b, cc, d); break;
            case 12: c2d_rect(c, a, b, cc, d); break;
            case 13: c2d_fill(c, op & 1); break;
            case 14: c2d_stroke(c); break;
            case 15: c2d_clip(c, op & 1); break;
            case 16: c2d_fill_rect(c, a, b, cc, d); break;
            case 17: c2d_clear_rect(c, a, b, cc, d); break;
            case 18: c2d_set_line_width(c, a); c2d_set_line_cap(c, (c2d_cap)(op % 3)); break;
            case 19: { double s[3] = { a, b, cc }; (void)c2d_set_dash(c, s, op % 4, d); break; }
            case 20: (void)c2d_set_composite(c, ops[op % 7]); c2d_set_global_alpha(c, a); break;
            case 21: { double g[6] = { a, b, cc, d, a, b }; double st[10] = { 0, 1, 0, 0, 1, 1, 0, 0, 1, a };
                       (void)c2d_set_gradient(c, op & 1, (op >> 1) & 1, g, st, 2); break; }
            case 22: (void)c2d_draw_image(c, (const uint8_t *)img, 4, 4, 16, a, b, cc, d, b, a, d, cc); break;
            case 23: { uint32_t w = 0, h = 0, st = 0; const uint8_t *px = c2d_pixels(c, &w, &h, &st);
                       if (px != NULL) (void)c2d_draw_image(c, px, w, h, st, 0, 0, w, h, a, b, cc, d); break; }
            case 24: (void)c2d_is_point_in_path(c, a, b, op & 1); break;
            case 25: (void)c2d_resize(c, (uint32_t)(op % 40), (uint32_t)((op >> 2) % 40)); break;
        }
    }
    /* Oracle: an opaque pixel written with putImageData reads back exactly. */
    uint32_t w = c2d_width(c), h = c2d_height(c);
    if (w > 0 && h > 0) {
        uint8_t px[4] = { data[0], data[1], data[2], 255 }, out[4];
        int32_t x = (int32_t)(data[size - 1] % w), y = (int32_t)(data[size - 2 < size ? size - 2 : 0] % h);
        if (c2d_put_image_data(c, px, 1, 1, x, y, 0, 0, 1, 1) != C2D_OK) abort();
        if (c2d_get_image_data(c, x, y, 1, 1, out) != C2D_OK || memcmp(px, out, 4) != 0) abort();
        uint8_t big[16 * 4];
        if (c2d_get_image_data(c, -2, -2, 4, 4, big) != C2D_OK) abort();
    }
    c2d_free(c);
    return 0;
}
