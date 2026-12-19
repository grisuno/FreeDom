# src: text_shape

*Community 5 | 36 files | cohesion 0.53*

## Definition

This community groups 36 file(s) rooted at `src` with dominant language c (cohesion 0.53). Central symbols: `ASCII`, `C2D_COORD_LIMIT`, `C2D_MAX_CLIPS`, `C2D_MAX_CLIP_DATA`, `C2D_MAX_DASH`, `C2D_MAX_DASH_SEGMENTS`, `C2D_MAX_PIXELS`, `C2D_MAX_SCALE`. Core file: `tests/test_freedom.c` (122 symbols). Documented purpose: libFuzzer harness for the webfont lookahead scanner (spec/webfont.md). The.

## Files

### `src` (11 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/canvas2d.c` | c | utility | 80 | no |
| `src/data_url.c` | c | data_access | 11 | no |
| `src/image_decode.c` | c | utility | 27 | no |
| `src/image_loader.c` | c | utility | 12 | no |
| `src/js_canvas.c` | c | utility | 43 | no |

### `include` (9 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/canvas2d.h` | h | utility | 52 | no |
| `include/data_url.h` | h | data_access | 7 | no |
| `include/image_decode.h` | h | utility | 14 | no |
| `include/svg_paint.h` | h | utility | 4 | no |
| `include/svg_raster.h` | h | utility | 6 | no |

### `tests` (9 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_canvas2d.c` | c | testing | 21 | no |
| `tests/test_data_url.c` | c | testing | 26 | no |
| `tests/test_freedom.c` | c | testing | 122 | no |
| `tests/test_image_decode.c` | c | testing | 38 | no |
| `tests/test_svg_raster.c` | c | testing | 10 | yes |

### `fuzz` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_canvas2d.c` | c | utility | 2 | no |
| `fuzz/fuzz_data_url.c` | c | data_access | 1 | no |
| `fuzz/fuzz_image_decode.c` | c | utility | 2 | no |
| `fuzz/fuzz_svg_render.c` | c | presentation | 1 | no |
| `fuzz/fuzz_text_shape.c` | c | utility | 4 | no |

*... and 16 more files in this community.*


## Key Symbols

- `num` (function, `fuzz/fuzz_canvas2d.c:13`) `static double num(const uint8_t **p, const uint8_t *end)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_canvas2d.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `worker` (function, `fuzz/fuzz_data_url.c:6`) `* confined tab worker (OP_DECODE_IMAGE_B64) on bytes the parent only sliced, nev`
- `poke_and_free` (function, `fuzz/fuzz_image_decode.c:22`) `static void poke_and_free(img_pixels *px)` - Touch every claimed pixel corner so the sanitizer flags an out-of-bounds extent, * then release. Saf
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_image_decode.c:33`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_svg_render.c:24`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FZ_CAP` (macro, `fuzz/fuzz_text_shape.c:23`) `#define FZ_CAP`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_text_shape.c:25`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `glyph` (function, `fuzz/fuzz_text_shape.c:54`) `* one lacks a glyph (spec/text_shape.md 8);`
- `ASCII` (function, `fuzz/fuzz_text_shape.c:56`) `* printable ASCII (one run, the requested face) the two must agree. */ double m`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webfont.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FZ_GLYPHS` (macro, `fuzz/fuzz_webfont_register.c:24`) `#define FZ_GLYPHS`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webfont_register.c:26`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 45
- Cross-boundary resolved imports (EXTRACTED): 40

## Connections

- [EXTRACTED] depends_on community 1 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/svg_paint.h.

## Risks

- [layer strict] `src/render_doc.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access)
- [layer strict] `tests/test_svg_render.c` (testing) -> `include/svg_render.h` (presentation)

## Open Questions

- Why do 30 file(s) lack file-level docs (e.g. `fuzz/fuzz_canvas2d.c`)? What purpose do they serve?
- What would break if the most connected file in src: text_shape changed?
- Should src: text_shape be split, given cohesion 0.53?

## Sources

- `fuzz/fuzz_canvas2d.c`
- `fuzz/fuzz_data_url.c`
- `fuzz/fuzz_image_decode.c`
- `fuzz/fuzz_svg_render.c`
- `fuzz/fuzz_text_shape.c`
- `fuzz/fuzz_webfont.c`
- `fuzz/fuzz_webfont_register.c`
- `include/canvas2d.h`
- `include/data_url.h`
- `include/image_decode.h`
- `include/svg_paint.h`
- `include/svg_raster.h`
- `include/svg_render.h`
- `include/text_shape.h`
- `include/webfont.h`
- `include/webfont_load.h`
- `src/canvas2d.c`
- `src/data_url.c`
- `src/image_decode.c`
- `src/image_loader.c`
- *... and 16 more*
