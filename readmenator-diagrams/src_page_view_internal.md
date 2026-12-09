# src: page_view_internal

src: page_view_internal groups 32 files (c, h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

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

## fuzz (9.1)

fuzz groups 4 files (c) around poke_and_free, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

## include (9.2)

include groups 7 files (h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. img_pixels: A decoded bitmap that owns its pixel buffer.

## src (9.3)

src groups 16 files (c, h) around FREEDOM_PAGE_VIEW_INTERNAL_H, PV_MAX_DIM, PV_FONT_REL_MIN, PV_FONT_REL_MAX, PV_FONT_CHAIN_MAX. jpeg_err_ctx: libjpeg error manager that longjmps instead of calling exit(), so a...

## tests (9.4)

tests groups 5 files (c) around _DEFAULT_SOURCE, _POSIX_C_SOURCE, FREEDOM_BIN, OUT_FILE, ERR_FILE. run_freedom_raw: Runs the binary with a raw argument string (no implicit --headless)...

**Files**:

- fuzz/fuzz_image_decode.c
- fuzz/fuzz_page_view.c
- fuzz/fuzz_svg_render.c
- fuzz/fuzz_wasm.c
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
- src/page_view_internal.h
- src/pv_canvas.c
- src/pv_container.c
- src/pv_inline.c
- src/pv_live.c
- src/pv_media.c
- src/pv_style.c
- src/pv_svg_markup.c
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
