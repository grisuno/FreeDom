# include: canvas2d

*Community 8 | 18 files | cohesion 0.56*

## Definition

This community groups 18 file(s) rooted at `include` with dominant language c (cohesion 0.56). Central symbols: `C2D_MAX_CLIPS`, `C2D_MAX_CLIP_DATA`, `C2D_MAX_DASH`, `C2D_MAX_DASH_SEGMENTS`, `C2D_MAX_PIXELS`, `C2D_MAX_SCALE`, `C2D_MAX_SIDE`, `C2D_MAX_STATE`. Core file: `tests/test_freedom.c` (121 symbols). Documented purpose: svg_paint — Cairo back end for the shapes svg_render extracted..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_canvas2d.c` | c | utility | 2 | no |
| `fuzz/fuzz_image_decode.c` | c | utility | 2 | no |
| `fuzz/fuzz_svg_render.c` | c | presentation | 1 | no |
| `include/canvas2d.h` | h | utility | 52 | no |
| `include/image_decode.h` | h | utility | 14 | no |
| `include/svg_paint.h` | h | utility | 3 | no |
| `include/svg_raster.h` | h | utility | 5 | no |
| `include/svg_render.h` | h | presentation | 19 | no |
| `src/image_decode.c` | c | utility | 27 | no |
| `src/js_canvas.c` | c | utility | 43 | no |
| `src/svg_paint.c` | c | utility | 6 | yes |
| `src/svg_raster.c` | c | utility | 4 | yes |
| `src/svg_render.c` | c | presentation | 34 | yes |
| `tests/test_canvas2d.c` | c | testing | 21 | no |
| `tests/test_freedom.c` | c | testing | 121 | no |
| `tests/test_image_decode.c` | c | testing | 38 | no |
| `tests/test_svg_raster.c` | c | testing | 10 | yes |
| `tests/test_svg_render.c` | c | testing | 17 | yes |

## Key Symbols

- `num` (function, `fuzz/fuzz_canvas2d.c:13`) `static double num(const uint8_t **p, const uint8_t *end)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_canvas2d.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `poke_and_free` (function, `fuzz/fuzz_image_decode.c:22`) `static void poke_and_free(img_pixels *px)` - Touch every claimed pixel corner so the sanitizer flags an out-of-bounds extent, * then release. Saf
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_image_decode.c:33`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_svg_render.c:24`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_CANVAS2D_H` (macro, `include/canvas2d.h:2`) `#define FREEDOM_CANVAS2D_H`
- `C2D_MAX_PIXELS` (macro, `include/canvas2d.h:22`) `#define C2D_MAX_PIXELS`
- `C2D_MAX_SIDE` (macro, `include/canvas2d.h:23`) `#define C2D_MAX_SIDE`
- `C2D_MAX_STATE` (macro, `include/canvas2d.h:24`) `#define C2D_MAX_STATE`
- `C2D_MAX_DASH` (macro, `include/canvas2d.h:25`) `#define C2D_MAX_DASH`
- `C2D_MAX_STOPS` (macro, `include/canvas2d.h:26`) `#define C2D_MAX_STOPS`
- `C2D_MAX_SCALE` (macro, `include/canvas2d.h:28`) `#define C2D_MAX_SCALE`
- `C2D_MAX_DASH_SEGMENTS` (macro, `include/canvas2d.h:30`) `#define C2D_MAX_DASH_SEGMENTS`
- `C2D_MAX_CLIPS` (macro, `include/canvas2d.h:33`) `#define C2D_MAX_CLIPS`
- `C2D_MAX_CLIP_DATA` (macro, `include/canvas2d.h:34`) `#define C2D_MAX_CLIP_DATA`
- `c2d_canvas` (type_alias, `include/canvas2d.h:35`) `typedef struct c2d_canvas c2d_canvas;` - clip() calls one state may fold in, and their total path size (cairo path data entries); past * eith
- `c2d_status` (enum, `include/canvas2d.h:38`)
- `c2d_cap` (enum, `include/canvas2d.h:46`)
- `c2d_join` (enum, `include/canvas2d.h:47`)
- `c2d_free` (function, `include/canvas2d.h:51`) `void c2d_free(c2d_canvas *c);`
- `c2d_width` (function, `include/canvas2d.h:55`) `uint32_t c2d_width(const c2d_canvas *c);`
- `c2d_height` (function, `include/canvas2d.h:56`) `uint32_t c2d_height(const c2d_canvas *c);`
- `c2d_save` (function, `include/canvas2d.h:59`) `void c2d_save(c2d_canvas *c);` - Setting width/height: cleared to transparent and the context state reset (also for the * same size).
- `c2d_restore` (function, `include/canvas2d.h:60`) `void c2d_restore(c2d_canvas *c);`
- `c2d_set_transform` (function, `include/canvas2d.h:61`) `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, d`
- `c2d_transform` (function, `include/canvas2d.h:62`) `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, doubl`
- `c2d_get_transform` (function, `include/canvas2d.h:63`) `void c2d_get_transform(const c2d_canvas *c, double m[6]);`
- `c2d_set_global_alpha` (function, `include/canvas2d.h:64`) `void c2d_set_global_alpha(c2d_canvas *c, double a);`
- `c2d_global_alpha` (function, `include/canvas2d.h:65`) `double c2d_global_alpha(const c2d_canvas *c);`
- `c2d_composite` (function, `include/canvas2d.h:69`) `const char *c2d_composite(const c2d_canvas *c);`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 20
- Cross-boundary resolved imports (EXTRACTED): 16

## Connections

- [EXTRACTED] depends_on community 0 <-> 8 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/svg_paint.h.

## Risks

- [layer strict] `tests/test_svg_render.c` (testing) -> `include/svg_render.h` (presentation)

## Open Questions

- Why do 13 file(s) lack file-level docs (e.g. `fuzz/fuzz_canvas2d.c`)? What purpose do they serve?
- What would break if the most connected file in include: canvas2d changed?
- Should include: canvas2d be split, given cohesion 0.56?

## Sources

- `fuzz/fuzz_canvas2d.c`
- `fuzz/fuzz_image_decode.c`
- `fuzz/fuzz_svg_render.c`
- `include/canvas2d.h`
- `include/image_decode.h`
- `include/svg_paint.h`
- `include/svg_raster.h`
- `include/svg_render.h`
- `src/image_decode.c`
- `src/js_canvas.c`
- `src/svg_paint.c`
- `src/svg_raster.c`
- `src/svg_render.c`
- `tests/test_canvas2d.c`
- `tests/test_freedom.c`
- `tests/test_image_decode.c`
- `tests/test_svg_raster.c`
- `tests/test_svg_render.c`
