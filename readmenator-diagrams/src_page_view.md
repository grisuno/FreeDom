# src: page_view

src: page_view groups 28 files (c, h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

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

## fuzz (6.1)

fuzz groups 5 files (c) around num, LLVMFuzzerTestOneInput, poke_and_free, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

## include (6.2)

include groups 8 files (h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. c2d_save: Setting width/height: cleared to transparent and the context state reset...

## src (6.3)

src groups 9 files (c) around exit, PNG_IHDR_MIN, read_be32, img_png_dimensions, img_dimensions_ok. jpeg_err_ctx: libjpeg error manager that longjmps instead of calling exit(), so a...

## tests (6.4)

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
- src/image_decode.c
- src/js_canvas.c
- src/page_view.c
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
