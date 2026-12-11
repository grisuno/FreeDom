# src: canvas2d

src: canvas2d groups 28 files (c, h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (7.1)

fuzz groups 5 files (c) around num, LLVMFuzzerTestOneInput, poke_and_free, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

## include (7.2)

include groups 8 files (h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. c2d_save: Setting width/height: cleared to transparent and the context state reset...

## src (7.3)

src groups 9 files (c) around _GNU_SOURCE, C2D_COORD_LIMIT, kind, c2d_style, m. singular: Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE...

## tests (7.4)

tests groups 6 files (c) around _GNU_SOURCE, px, assert_px, mk, set_fill. test_dash_work_is_bounded: A dash pattern with tiny segments over a huge path must not...

**Files**:

- fuzz/fuzz_canvas2d.c
- fuzz/fuzz_image_decode.c
- fuzz/fuzz_page_view.c
- fuzz/fuzz_svg_render.c
- fuzz/fuzz_wasm.c
- include/canvas2d.h
- include/freedom_config.h
- include/image_decode.h
- include/sheet_cache.h
- include/svg_paint.h
- include/svg_raster.h
- include/svg_render.h
- include/wamr_glue.h
- src/canvas2d.c
- src/image_decode.c
- src/js_canvas.c
- src/pv_canvas.c
- src/sheet_cache.c
- src/svg_paint.c
- src/svg_raster.c
- src/svg_render.c
- src/wamr_glue.c
- tests/test_canvas2d.c
- tests/test_freedom.c
- tests/test_image_decode.c
- tests/test_sheet_cache.c
- tests/test_svg_raster.c
- tests/test_svg_render.c
