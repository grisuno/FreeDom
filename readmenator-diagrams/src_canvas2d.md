# src: canvas2d

src: canvas2d groups 40 files (c, h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    gui -- "calls into" --> include
    gui -- "calls into" --> src
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (8.1)

fuzz groups 6 files (c) around num, LLVMFuzzerTestOneInput, worker, poke_and_free, LLVMFuzzerTestOneInput. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

## gui (8.2)

gui groups 2 files (c) around _GNU_SOURCE, PMU_FONT, PMU_PAD, PMU_CHECK_W, PMU_INDENT. fill: w->pmenu = NULL; if (m == NULL) return; free(m->link); free(m->image)...

## include (8.3)

include groups 10 files (h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. c2d_save: Setting width/height: cleared to transparent and the context state reset...

## src (8.4)

src groups 14 files (c) around _GNU_SOURCE, C2D_COORD_LIMIT, kind, c2d_style, m. singular: Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE...

## tests (8.5)

tests groups 8 files (c) around _GNU_SOURCE, px, assert_px, mk, set_fill. test_dash_work_is_bounded: A dash pattern with tiny segments over a huge path must not...

**Files**:

- fuzz/fuzz_canvas2d.c
- fuzz/fuzz_data_url.c
- fuzz/fuzz_image_decode.c
- fuzz/fuzz_page_view.c
- fuzz/fuzz_svg_render.c
- fuzz/fuzz_wasm.c
- gui/bui_pagemenu.c
- gui/bui_webreq.c
- include/canvas2d.h
- include/data_url.h
- include/freedom_config.h
- include/image_decode.h
- include/page_menu.h
- include/sheet_cache.h
- include/svg_paint.h
- include/svg_raster.h
- include/svg_render.h
- include/wamr_glue.h
- src/canvas2d.c
- src/data_url.c
- src/image_decode.c
- src/image_loader.c
- src/js_canvas.c
- src/js_wasm.c
- src/page_menu.c
- src/pv_canvas.c
- src/pv_links.c
- src/sheet_cache.c
- src/svg_paint.c
- src/svg_raster.c
- src/svg_render.c
- src/wamr_glue.c
- tests/test_canvas2d.c
- tests/test_data_url.c
- tests/test_freedom.c
- tests/test_image_decode.c
- tests/test_page_menu.c
- tests/test_sheet_cache.c
- tests/test_svg_raster.c
- tests/test_svg_render.c
