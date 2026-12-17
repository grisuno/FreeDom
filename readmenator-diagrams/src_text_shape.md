# src: text_shape

src: text_shape groups 44 files (c, h) around FREEDOM_REQ_META_H, RQM_REFERER_MAX, RQM_ORIGIN_MAX, rqm_accept, rqm_dest_token. libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile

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

fuzz groups 9 files (c) around worker, LLVMFuzzerTestOneInput, fres, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput. libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile

## include (6.2)

include groups 11 files (h) around FREEDOM_REQ_META_H, RQM_REFERER_MAX, RQM_ORIGIN_MAX, rqm_accept, rqm_dest_token. du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real...

## src (6.3)

src groups 14 files (c) around lower, ci_starts_with, du_is_data_url, du_base64_payload, du_shape_ok. b64_val: 0-63 for a base64 alphabet character, -1 otherwise.

## tests (6.4)

tests groups 10 files (c) around test_is_data_url_true, test_is_data_url_false, test_payload_basic, test_payload_no_mediatype, test_payload_empty. test_unterminated_tag_stays_in_bounds: static void...

**Files**:

- fuzz/fuzz_data_url.c
- fuzz/fuzz_hls.c
- fuzz/fuzz_import_map.c
- fuzz/fuzz_prefetch.c
- fuzz/fuzz_req_meta.c
- fuzz/fuzz_request_headers.c
- fuzz/fuzz_text_shape.c
- fuzz/fuzz_webfont.c
- fuzz/fuzz_webfont_register.c
- include/data_url.h
- include/hls.h
- include/import_map.h
- include/link_sheets.h
- include/prefetch.h
- include/psl_data.h
- include/req_meta.h
- include/request_policy.h
- include/text_shape.h
- include/webfont.h
- include/webfont_load.h
- src/data_url.c
- src/hls.c
- src/image_loader.c
- src/import_map.c
- src/link_sheets.c
- src/page_load.c
- src/prefetch.c
- src/render_policy.c
- src/req_meta.c
- src/request_policy.c
- src/tab_child_css.c
- src/text_shape.c
- src/webfont.c
- src/webfont_load.c
- tests/test_data_url.c
- tests/test_hls.c
- tests/test_import_map.c
- tests/test_link_sheets.c
- tests/test_prefetch.c
- tests/test_req_meta.c
- tests/test_request_policy.c
- tests/test_text_shape.c
- tests/test_webfont.c
- tests/test_webfont_load.c
