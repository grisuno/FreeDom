# src: text_shape

src: text_shape groups 52 files (c, h) around FREEDOM_DATA_URL_H, allocation, du_status, DU_MAX_ENCODED_LEN, du_is_data_url. libFuzzer harness for the prefetch lookahead scanner (Hito 29).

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

## fuzz (4.1)

fuzz groups 7 files (c) around worker, fres, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, FZ_CAP. libFuzzer harness for the prefetch lookahead scanner (Hito 29).

## include (4.2)

include groups 14 files (h) around FREEDOM_DATA_URL_H, allocation, du_status, DU_MAX_ENCODED_LEN, du_is_data_url. du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real...

## src (4.3)

src groups 17 files (c) around lower, ci_starts_with, du_is_data_url, du_base64_payload, du_shape_ok. b64_val: 0-63 for a base64 alphabet character, -1 otherwise.

## tests (4.4)

tests groups 14 files (c) around test_is_data_url_true, test_is_data_url_false, test_payload_basic, test_payload_no_mediatype, test_payload_empty. test_tld_entry_blocks_every_host_under_it: A bare top-level label blocks the whole TLD...

**Files**:

- fuzz/fuzz_data_url.c
- fuzz/fuzz_import_map.c
- fuzz/fuzz_prefetch.c
- fuzz/fuzz_text_shape.c
- fuzz/fuzz_tls_impersonate.c
- fuzz/fuzz_webfont.c
- fuzz/fuzz_webfont_register.c
- include/data_url.h
- include/host_conf.h
- include/hostblock.h
- include/import_map.h
- include/js_policy.h
- include/net_realm.h
- include/perf_trace.h
- include/prefetch.h
- include/text_shape.h
- include/tls_impersonate.h
- include/webcaps.h
- include/webfont.h
- include/webfont_load.h
- include/wl_display.h
- src/data_url.c
- src/freedom.c
- src/host_conf.c
- src/hostblock.c
- src/image_loader.c
- src/import_map.c
- src/js_policy.c
- src/net_realm.c
- src/page_load.c
- src/perf_trace.c
- src/prefetch.c
- src/text_shape.c
- src/tls_impersonate.c
- src/webcaps.c
- src/webfont.c
- src/webfont_load.c
- src/wl_display.c
- tests/test_data_url.c
- tests/test_host_conf.c
- tests/test_hostblock.c
- tests/test_import_map.c
- tests/test_js_policy.c
- tests/test_net_realm.c
- tests/test_perf_trace.c
- tests/test_prefetch.c
- tests/test_text_shape.c
- tests/test_tls_impersonate.c
- tests/test_webcaps.c
- tests/test_webfont.c
- tests/test_webfont_load.c
- tests/test_wl_display.c
