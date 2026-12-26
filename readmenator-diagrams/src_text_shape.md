# src: text_shape

src: text_shape groups 31 files (c, h, inc) around FREEDOM_DATA_URL_H, allocation, du_status, DU_MAX_ENCODED_LEN, du_is_data_url. libFuzzer harness for the prefetch lookahead scanner (Hito 29).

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
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (9.1)

fuzz groups 6 files (c) around worker, fres, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, FZ_CAP. libFuzzer harness for the prefetch lookahead scanner (Hito 29).

## gui (9.2)

gui groups 1 files (c) around _GNU_SOURCE, PMU_FONT, PMU_PAD, PMU_CHECK_W, PMU_INDENT. fill: if (m == NULL) return; free(m->link); free(m->image); free(m->selection)...

## include (9.3)

include groups 7 files (h) around FREEDOM_DATA_URL_H, allocation, du_status, DU_MAX_ENCODED_LEN, du_is_data_url. du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real...

## src (9.4)

src groups 10 files (c, inc) around lower, ci_starts_with, du_is_data_url, du_base64_payload, du_shape_ok. b64_val: 0-63 for a base64 alphabet character, -1 otherwise.

## tests (9.5)

tests groups 7 files (c) around test_is_data_url_true, test_is_data_url_false, test_payload_basic, test_payload_no_mediatype, test_payload_empty. tres: Test URL resolver: absolute https passes, "/x" is origin-relative, "./x" and...

**Files**:

- fuzz/fuzz_data_url.c
- fuzz/fuzz_import_map.c
- fuzz/fuzz_prefetch.c
- fuzz/fuzz_text_shape.c
- fuzz/fuzz_webfont.c
- fuzz/fuzz_webfont_register.c
- gui/bui_pagemenu.c
- include/data_url.h
- include/import_map.h
- include/page_menu.h
- include/prefetch.h
- include/text_shape.h
- include/webfont.h
- include/webfont_load.h
- src/data_url.c
- src/emoji_pres.inc
- src/image_loader.c
- src/import_map.c
- src/page_load.c
- src/page_menu.c
- src/prefetch.c
- src/text_shape.c
- src/webfont.c
- src/webfont_load.c
- tests/test_data_url.c
- tests/test_import_map.c
- tests/test_page_menu.c
- tests/test_prefetch.c
- tests/test_text_shape.c
- tests/test_webfont.c
- tests/test_webfont_load.c
