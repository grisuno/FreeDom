# include: freedom_config

include: freedom_config groups 27 files (c, h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (8.1)

fuzz groups 4 files (c) around poke_and_free, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

## include (8.2)

include groups 9 files (h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. img_pixels: A decoded bitmap that owns its pixel buffer.

## src (8.3)

src groups 9 files (c) around exit, PNG_IHDR_MIN, read_be32, img_png_dimensions, img_dimensions_ok. jpeg_err_ctx: libjpeg error manager that longjmps instead of calling exit(), so a...

## tests (8.4)

tests groups 5 files (c) around _DEFAULT_SOURCE, _POSIX_C_SOURCE, FREEDOM_BIN, OUT_FILE, ERR_FILE. run_freedom_raw: Runs the binary with a raw argument string (no implicit --headless)...

**Files**:

- fuzz/fuzz_image_decode.c
- fuzz/fuzz_page_view.c
- fuzz/fuzz_svg_render.c
- fuzz/fuzz_wasm.c
- include/freedom_config.h
- include/image_decode.h
- include/js_canvas.h
- include/js_wasm.h
- include/sheet_cache.h
- include/svg_paint.h
- include/svg_raster.h
- include/svg_render.h
- include/wamr_glue.h
- src/image_decode.c
- src/js_canvas.c
- src/js_wasm.c
- src/pv_canvas.c
- src/sheet_cache.c
- src/svg_paint.c
- src/svg_raster.c
- src/svg_render.c
- src/wamr_glue.c
- tests/test_freedom.c
- tests/test_image_decode.c
- tests/test_sheet_cache.c
- tests/test_svg_raster.c
- tests/test_svg_render.c
