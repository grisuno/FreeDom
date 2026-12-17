# src: text_shape

src: text_shape groups 17 files (c, h) around FREEDOM_DATA_URL_H, allocation, du_status, DU_MAX_ENCODED_LEN, du_is_data_url. libFuzzer harness for the webfont lookahead scanner (spec/webfont.md).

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

## fuzz (13.1)

fuzz groups 4 files (c) around worker, FZ_CAP, LLVMFuzzerTestOneInput, glyph, ASCII. libFuzzer harness for the webfont lookahead scanner (spec/webfont.md).

## include (13.2)

include groups 4 files (h) around FREEDOM_DATA_URL_H, allocation, du_status, DU_MAX_ENCODED_LEN, du_is_data_url. du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real...

## src (13.3)

src groups 5 files (c) around lower, ci_starts_with, du_is_data_url, du_base64_payload, du_shape_ok. b64_val: 0-63 for a base64 alphabet character, -1 otherwise.

## tests (13.4)

tests groups 4 files (c) around test_is_data_url_true, test_is_data_url_false, test_payload_basic, test_payload_no_mediatype, test_payload_empty. inked_pixels: Given a Private Use Area code point that no installed face covers (an...

**Files**:

- fuzz/fuzz_data_url.c
- fuzz/fuzz_text_shape.c
- fuzz/fuzz_webfont.c
- fuzz/fuzz_webfont_register.c
- include/data_url.h
- include/text_shape.h
- include/webfont.h
- include/webfont_load.h
- src/data_url.c
- src/image_loader.c
- src/text_shape.c
- src/webfont.c
- src/webfont_load.c
- tests/test_data_url.c
- tests/test_text_shape.c
- tests/test_webfont.c
- tests/test_webfont_load.c
