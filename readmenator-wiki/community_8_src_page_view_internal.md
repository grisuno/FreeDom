# src: page_view_internal

*Community 8 | 32 files | cohesion 0.48*

## Definition

This community groups 32 file(s) rooted at `src` with dominant language c (cohesion 0.48). Central symbols: `ERR_FILE`, `FC_ANCHOR_HOLD_MS`, `FC_CANVAS_MAX_LIVE`, `FC_CANVAS_MAX_PIXELS`, `FC_CANVAS_TOTAL_BYTES`, `FC_CANVAS_VIEW_BYTES`, `FC_FLEX_MEASURE_W`, `FC_FLEX_MIN_MEASURE_W`. Core file: `src/page_view_internal.h` (194 symbols). Documented purpose: fuzz_wasm -- hostile bytes into WAMR's loader, then instantiate and run every nullary export under the same metering and memory cap the worker uses (spec/js_was.

## Files

### `src` (16 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/image_decode.c` | c | utility | 27 | no |
| `src/js_canvas.c` | c | utility | 43 | no |
| `src/page_view.c` | c | presentation | 106 | no |
| `src/page_view_internal.h` | h | presentation | 194 | no |
| `src/pv_canvas.c` | c | utility | 6 | no |
| `src/pv_container.c` | c | infrastructure | 47 | no |

### `include` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/freedom_config.h` | h | infrastructure | 48 | no |
| `include/image_decode.h` | h | utility | 14 | no |
| `include/sheet_cache.h` | h | infrastructure | 12 | no |
| `include/svg_paint.h` | h | utility | 3 | no |
| `include/svg_raster.h` | h | utility | 5 | no |

### `tests` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_freedom.c` | c | testing | 121 | no |
| `tests/test_image_decode.c` | c | testing | 38 | no |
| `tests/test_sheet_cache.c` | c | testing | 20 | yes |
| `tests/test_svg_raster.c` | c | testing | 10 | yes |
| `tests/test_svg_render.c` | c | testing | 19 | yes |

### `fuzz` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_image_decode.c` | c | utility | 2 | no |
| `fuzz/fuzz_page_view.c` | c | presentation | 0 | no |
| `fuzz/fuzz_svg_render.c` | c | presentation | 1 | no |
| `fuzz/fuzz_wasm.c` | c | utility | 1 | yes |

*... and 12 more files in this community.*


## Key Symbols

- `poke_and_free` (function, `fuzz/fuzz_image_decode.c:22`) `static void poke_and_free(img_pixels *px)` - Touch every claimed pixel corner so the sanitizer flags an out-of-bounds extent, * then release. Saf
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_image_decode.c:33`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_svg_render.c:24`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_wasm.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `FREEDOM_CONFIG_H` (macro, `include/freedom_config.h:14`) `#define FREEDOM_CONFIG_H`
- `FC_PNG_PAGE_W` (macro, `include/freedom_config.h:20`) `#define FC_PNG_PAGE_W`
- `FC_MONO_DEFAULT_PX` (macro, `include/freedom_config.h:26`) `#define FC_MONO_DEFAULT_PX`
- `FC_SMOOTH_SCROLL_MS` (macro, `include/freedom_config.h:31`) `#define FC_SMOOTH_SCROLL_MS`
- `FC_SMOOTH_SCROLL_FRAME_MS` (macro, `include/freedom_config.h:32`) `#define FC_SMOOTH_SCROLL_FRAME_MS`
- `FC_GUI_STALL_LOG_MS` (macro, `include/freedom_config.h:35`) `#define FC_GUI_STALL_LOG_MS`
- `FC_IMG_THREADS` (macro, `include/freedom_config.h:37`) `#define FC_IMG_THREADS`
- `FC_KEY_RESPONSE_MS` (macro, `include/freedom_config.h:40`) `#define FC_KEY_RESPONSE_MS`
- `FC_PREVIEW_SCRIPT_BYTES` (macro, `include/freedom_config.h:43`) `#define FC_PREVIEW_SCRIPT_BYTES`
- `FC_PREVIEW_HOLD_MS` (macro, `include/freedom_config.h:44`) `#define FC_PREVIEW_HOLD_MS`
- `FC_SMOOTH_SCROLL_ANCHOR_MS` (macro, `include/freedom_config.h:47`) `#define FC_SMOOTH_SCROLL_ANCHOR_MS`
- `FC_ANCHOR_HOLD_MS` (macro, `include/freedom_config.h:50`) `#define FC_ANCHOR_HOLD_MS`
- `FC_JS_FRAGMENT_DEPTH` (macro, `include/freedom_config.h:53`) `#define FC_JS_FRAGMENT_DEPTH`
- `FC_HEADLESS_VIEW_H` (macro, `include/freedom_config.h:57`) `#define FC_HEADLESS_VIEW_H`
- `FC_TRUSTED_JS_BUDGET_MS` (macro, `include/freedom_config.h:63`) `#define FC_TRUSTED_JS_BUDGET_MS`
- `FC_TRUSTED_TASK_BUDGET_MS` (macro, `include/freedom_config.h:69`) `#define FC_TRUSTED_TASK_BUDGET_MS`
- `FC_PNG_MARGIN` (macro, `include/freedom_config.h:73`) `#define FC_PNG_MARGIN`
- `FC_PNG_MAX_H` (macro, `include/freedom_config.h:78`) `#define FC_PNG_MAX_H`
- `FC_FLEX_MEASURE_W` (macro, `include/freedom_config.h:84`) `#define FC_FLEX_MEASURE_W`
- `FC_FLEX_MIN_MEASURE_W` (macro, `include/freedom_config.h:90`) `#define FC_FLEX_MIN_MEASURE_W`
- `FC_FONT_CHAIN_MAX` (macro, `include/freedom_config.h:95`) `#define FC_FONT_CHAIN_MAX`
- `FC_MAX_BOXES` (macro, `include/freedom_config.h:100`) `#define FC_MAX_BOXES`
- `FC_FONT_FALLBACK_PX` (macro, `include/freedom_config.h:105`) `#define FC_FONT_FALLBACK_PX`
- `FC_UI_FONT_SIZE` (macro, `include/freedom_config.h:109`) `#define FC_UI_FONT_SIZE`
- `FC_MAX_AUTHOR_CSS_BYTES` (macro, `include/freedom_config.h:117`) `#define FC_MAX_AUTHOR_CSS_BYTES`
- `FC_SHC_MAX_TEXT_BYTES` (macro, `include/freedom_config.h:123`) `#define FC_SHC_MAX_TEXT_BYTES`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 39
- Cross-boundary resolved imports (EXTRACTED): 42

## Connections

- [EXTRACTED] depends_on community 8 <-> 1 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_page_view.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 8 <-> 4 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_page_view.c imports include/page_view.h.
- [EXTRACTED] depends_on community 7 <-> 8 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui_internal.h imports include/freedom_config.h.
- [EXTRACTED] depends_on community 0 <-> 8 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/svg_paint.h.

## Risks

- [layer strict] `tests/test_svg_render.c` (testing) -> `include/svg_render.h` (presentation)

## Open Questions

- Why do 24 file(s) lack file-level docs (e.g. `fuzz/fuzz_image_decode.c`)? What purpose do they serve?
- What would break if the most connected file in src: page_view_internal changed?
- Should src: page_view_internal be split, given cohesion 0.48?

## Sources

- `fuzz/fuzz_image_decode.c`
- `fuzz/fuzz_page_view.c`
- `fuzz/fuzz_svg_render.c`
- `fuzz/fuzz_wasm.c`
- `include/freedom_config.h`
- `include/image_decode.h`
- `include/sheet_cache.h`
- `include/svg_paint.h`
- `include/svg_raster.h`
- `include/svg_render.h`
- `include/wamr_glue.h`
- `src/image_decode.c`
- `src/js_canvas.c`
- `src/page_view.c`
- `src/page_view_internal.h`
- `src/pv_canvas.c`
- `src/pv_container.c`
- `src/pv_inline.c`
- `src/pv_live.c`
- `src/pv_media.c`
- *... and 12 more*
