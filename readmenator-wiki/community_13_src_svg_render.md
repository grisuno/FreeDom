# src: svg_render

*Community 13 | 21 files | cohesion 0.53*

## Definition

This community groups 21 file(s) rooted at `src` with dominant language c (cohesion 0.53). Central symbols: `BAR`, `CHECK`, `CVT_MAX_FAMILY`, `CVT_MAX_PATH`, `CVT_MAX_PX`, `CVT_MAX_TEXT`, `CVT_MIN_PX`, `DOT_PAGE`. Core file: `tests/test_freedom.c` (157 symbols). Documented purpose: canvas_text (cvt_) -- implementation. Contract: include/canvas_text.h, spec/canvas_text.md..

## Files

### `src` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/canvas_text.c` | c | utility | 32 | yes |
| `src/canvas_text_wire.c` | c | utility | 2 | yes |
| `src/image_decode.c` | c | utility | 27 | no |
| `src/js_canvas.c` | c | utility | 47 | no |
| `src/svg_paint.c` | c | utility | 13 | yes |
| `src/svg_raster.c` | c | utility | 7 | yes |

### `include` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/canvas_text.h` | h | utility | 13 | no |
| `include/image_decode.h` | h | utility | 14 | no |
| `include/js_canvas.h` | h | utility | 3 | no |
| `include/svg_paint.h` | h | utility | 4 | no |
| `include/svg_raster.h` | h | utility | 6 | no |
| `include/svg_render.h` | h | presentation | 35 | no |

### `tests` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_canvas_text.c` | c | testing | 7 | yes |
| `tests/test_freedom.c` | c | testing | 157 | no |
| `tests/test_image_decode.c` | c | testing | 38 | no |
| `tests/test_svg_raster.c` | c | testing | 14 | yes |
| `tests/test_svg_render.c` | c | testing | 30 | yes |

### `fuzz` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_canvas_text.c` | c | utility | 3 | no |
| `fuzz/fuzz_image_decode.c` | c | utility | 2 | no |
| `fuzz/fuzz_svg_render.c` | c | presentation | 1 | no |

*... and 1 more files in this community.*


## Key Symbols

- `CHECK` (macro, `fuzz/fuzz_canvas_text.c:14`) `#define CHECK(c)`
- `slow_check` (function, `fuzz/fuzz_canvas_text.c:16`) `static int slow_check(const float *p, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_canvas_text.c:31`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `poke_and_free` (function, `fuzz/fuzz_image_decode.c:22`) `static void poke_and_free(img_pixels *px)` - Touch every claimed pixel corner so the sanitizer flags an out-of-bounds extent, * then release. Saf
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_image_decode.c:33`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_svg_render.c:24`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_CANVAS_TEXT_H` (macro, `include/canvas_text.h:10`) `#define FREEDOM_CANVAS_TEXT_H`
- `CVT_MAX_FAMILY` (macro, `include/canvas_text.h:19`) `#define CVT_MAX_FAMILY`
- `CVT_MAX_TEXT` (macro, `include/canvas_text.h:20`) `#define CVT_MAX_TEXT`
- `CVT_MIN_PX` (macro, `include/canvas_text.h:21`) `#define CVT_MIN_PX`
- `CVT_MAX_PX` (macro, `include/canvas_text.h:22`) `#define CVT_MAX_PX`
- `CVT_MAX_PATH` (macro, `include/canvas_text.h:24`) `#define CVT_MAX_PATH`
- `letter_spacing` (type_alias, `include/canvas_text.h:28`) `typedef struct cvt_req { double px, letter_spacing;`
- `cvt_req` (struct, `include/canvas_text.h:29`)
- `advance` (type_alias, `include/canvas_text.h:35`) `typedef struct cvt_metrics { double advance;`
- `cvt_metrics` (struct, `include/canvas_text.h:36`)
- `cvt_req_ok` (function, `include/canvas_text.h:45`) `int cvt_req_ok(const cvt_req *q);` - uint32_t bold, italic, outline;          /* outline 0: metrics only uint32_t rtl, pad;
- `cvt_layout` (function, `include/canvas_text.h:47`) `int cvt_layout(const cvt_req *q, const char *family, const char *text, cvt_metri` - uint32_t family_len, text_len; } cvt_req; typedef struct cvt_metrics { double advance; double left,
- `cvt_check` (function, `include/canvas_text.h:49`) `int cvt_check(const float *path, size_t n);` - typedef struct cvt_metrics { double advance; double left, right, top, bottom;         /* ink box; to
- `FREEDOM_IMAGE_DECODE_H` (macro, `include/image_decode.h:2`) `#define FREEDOM_IMAGE_DECODE_H`
- `guards` (function, `include/image_decode.h:25`) `* guards (in-memory source only, longjmp error manager so a bad stream never * c`
- `img_format` (enum, `include/image_decode.h:33`)
- `img_status` (enum, `include/image_decode.h:41`)
- `img_pixels` (struct, `include/image_decode.h:56`) - A decoded bitmap that owns its pixel buffer. The pixel format is Cairo's native premultiplied ARGB32
- `width` (type_alias, `include/image_decode.h:56`) `typedef struct img_pixels { uint32_t width;` - A decoded bitmap that owns its pixel buffer. The pixel format is Cairo's native premultiplied ARGB32
- `IMG_MAX_SCALE` (macro, `include/image_decode.h:68`) `#define IMG_MAX_SCALE`
- `IMG_MAX_DIM` (macro, `include/image_decode.h:72`) `#define IMG_MAX_DIM`
- `IMG_MAX_PIXELS` (macro, `include/image_decode.h:73`) `#define IMG_MAX_PIXELS`
- `img_dimensions_ok` (function, `include/image_decode.h:85`) `int img_dimensions_ok(uint32_t w, uint32_t h);` - 1 iff (w,h) is non-zero and fits the anti-DoS caps (per-side and area, no * overflow of width*height
- `inputs` (function, `include/image_decode.h:88`) `* Degenerate inputs (<= 0) yield (0,0). Pure. */ void img_fit(uint32_t iw, uint3`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 23
- Cross-boundary resolved imports (EXTRACTED): 20

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- [layer strict] `tests/test_page_view.c` (testing) -> `include/svg_render.h` (presentation)
- [layer strict] `tests/test_svg_render.c` (testing) -> `include/svg_render.h` (presentation)

## Open Questions

- Why do 13 file(s) lack file-level docs (e.g. `fuzz/fuzz_canvas_text.c`)? What purpose do they serve?
- What would break if the most connected file in src: svg_render changed?
- Should src: svg_render be split, given cohesion 0.53?

## Sources

- `fuzz/fuzz_canvas_text.c`
- `fuzz/fuzz_image_decode.c`
- `fuzz/fuzz_svg_render.c`
- `include/canvas_text.h`
- `include/image_decode.h`
- `include/js_canvas.h`
- `include/svg_paint.h`
- `include/svg_raster.h`
- `include/svg_render.h`
- `src/canvas_text.c`
- `src/canvas_text_wire.c`
- `src/image_decode.c`
- `src/js_canvas.c`
- `src/svg_paint.c`
- `src/svg_raster.c`
- `src/svg_render.c`
- `tests/test_canvas_text.c`
- `tests/test_freedom.c`
- `tests/test_image_decode.c`
- `tests/test_svg_raster.c`
- *... and 1 more*
