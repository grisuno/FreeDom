# src: svg_render

src: svg_render groups 21 files (c, h) around FREEDOM_IMAGE_DECODE_H, guards, img_format, img_status, img_pixels. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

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

## fuzz (14.1)

fuzz groups 3 files (c) around CHECK, slow_check, LLVMFuzzerTestOneInput, poke_and_free, LLVMFuzzerTestOneInput. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

## include (14.2)

include groups 6 files (h) around FREEDOM_IMAGE_DECODE_H, guards, img_format, img_status, img_pixels. cvt_req_ok: uint32_t bold, italic, outline;          /* outline 0: metrics only...

## src (14.3)

src groups 7 files (c) around _GNU_SOURCE, F26, SKEW, face, query. canvas_text (cvt_) -- implementation.

## tests (14.4)

tests groups 5 files (c) around lay, test_metrics, test_edges, test_many_fallbacks, test_bidi. test_canvas_text -- outlines for canvas text (spec/canvas_text.md).

**Files**:

- fuzz/fuzz_canvas_text.c
- fuzz/fuzz_image_decode.c
- fuzz/fuzz_svg_render.c
- include/canvas_text.h
- include/image_decode.h
- include/js_canvas.h
- include/svg_paint.h
- include/svg_raster.h
- include/svg_render.h
- src/canvas_text.c
- src/canvas_text_wire.c
- src/image_decode.c
- src/js_canvas.c
- src/svg_paint.c
- src/svg_raster.c
- src/svg_render.c
- tests/test_canvas_text.c
- tests/test_freedom.c
- tests/test_image_decode.c
- tests/test_svg_raster.c
- tests/test_svg_render.c
