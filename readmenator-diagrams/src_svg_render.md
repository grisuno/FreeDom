# src: svg_render

src: svg_render groups 24 files (c, h) around FREEDOM_IMAGE_DECODE_H, guards, img_format, img_status, img_pixels. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "depends on" --> include
    fuzz -- "calls into" --> src
    gui -- "calls into" --> include
    include -- "calls into" --> src
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (12.1)

fuzz groups 3 files (c) around worker, poke_and_free, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

## gui (12.2)

gui groups 1 files (c) around _GNU_SOURCE, PMU_FONT, PMU_PAD, PMU_CHECK_W, PMU_INDENT. fill: w->pmenu = NULL; if (m == NULL) return; free(m->link); free(m->image)...

## include (12.3)

include groups 6 files (h) around FREEDOM_IMAGE_DECODE_H, guards, img_format, img_status, img_pixels. du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real...

## src (12.4)

src groups 8 files (c) around lower, ci_starts_with, du_is_data_url, du_base64_payload, du_shape_ok. b64_val: 0-63 for a base64 alphabet character, -1 otherwise.

## tests (12.5)

tests groups 6 files (c) around test_is_data_url_true, test_is_data_url_false, test_payload_basic, test_payload_no_mediatype, test_payload_empty. run_freedom_raw: Runs the binary with a raw argument string (no implicit --headless)...

**Files**:

- fuzz/fuzz_data_url.c
- fuzz/fuzz_image_decode.c
- fuzz/fuzz_svg_render.c
- gui/bui_pagemenu.c
- include/data_url.h
- include/image_decode.h
- include/page_menu.h
- include/svg_paint.h
- include/svg_raster.h
- include/svg_render.h
- src/data_url.c
- src/image_decode.c
- src/image_loader.c
- src/js_canvas.c
- src/page_menu.c
- src/svg_paint.c
- src/svg_raster.c
- src/svg_render.c
- tests/test_data_url.c
- tests/test_freedom.c
- tests/test_image_decode.c
- tests/test_page_menu.c
- tests/test_svg_raster.c
- tests/test_svg_render.c
