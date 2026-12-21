# src: text_shape

src: text_shape groups 36 files (c, h) around FREEDOM_IMAGE_DECODE_H, guards, img_format, img_status, img_pixels. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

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

fuzz groups 7 files (c) around num, LLVMFuzzerTestOneInput, worker, poke_and_free, LLVMFuzzerTestOneInput. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

## include (7.2)

include groups 9 files (h) around FREEDOM_IMAGE_DECODE_H, guards, img_format, img_status, img_pixels. c2d_save: Setting width/height: cleared to transparent and the context state reset...

## src (7.3)

src groups 11 files (c) around _GNU_SOURCE, C2D_COORD_LIMIT, kind, c2d_style, m. singular: Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE...

## tests (7.4)

tests groups 9 files (c) around _GNU_SOURCE, px, assert_px, mk, set_fill. test_dash_work_is_bounded: A dash pattern with tiny segments over a huge path must not...

**Files**:

- fuzz/fuzz_canvas2d.c
- fuzz/fuzz_data_url.c
- fuzz/fuzz_image_decode.c
- fuzz/fuzz_svg_render.c
- fuzz/fuzz_text_shape.c
- fuzz/fuzz_webfont.c
- fuzz/fuzz_webfont_register.c
- include/canvas2d.h
- include/data_url.h
- include/image_decode.h
- include/svg_paint.h
- include/svg_raster.h
- include/svg_render.h
- include/text_shape.h
- include/webfont.h
- include/webfont_load.h
- src/canvas2d.c
- src/data_url.c
- src/image_decode.c
- src/image_loader.c
- src/js_canvas.c
- src/svg_paint.c
- src/svg_raster.c
- src/svg_render.c
- src/text_shape.c
- src/webfont.c
- src/webfont_load.c
- tests/test_canvas2d.c
- tests/test_data_url.c
- tests/test_freedom.c
- tests/test_image_decode.c
- tests/test_svg_raster.c
- tests/test_svg_render.c
- tests/test_text_shape.c
- tests/test_webfont.c
- tests/test_webfont_load.c
