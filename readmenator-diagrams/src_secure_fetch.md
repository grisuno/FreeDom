# src: secure_fetch

src: secure_fetch groups 60 files (c, h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile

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
    include -- "calls into" --> tests
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (7.1)

fuzz groups 8 files (c) around LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, private, LLVMFuzzerTestOneInput. libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile

## gui (7.2)

gui groups 1 files (c) around _GNU_SOURCE, ext_gate_set, frame_of, same_document, describe. frame_of: A frame has no number of its own on the network side: its document's address...

## include (7.3)

include groups 17 files (h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64...

## src (7.4)

src groups 18 files (c) around fp_coarsen_time_ms, fp_user_agent, fp_accept_language, fp_accept_language_header, fp_timezone. trace: fetcher, and so the same policy, as an uncached request.  #define...

## tests (7.5)

tests groups 16 files (c) around always_cancel, CHECK, main, test_coarsen_time, test_identity_is_fixed. test_origin_key_unlinks_readback: The property that actually matters: the same canvas...

**Files**:

- fuzz/fuzz_cookie.c
- fuzz/fuzz_hls.c
- fuzz/fuzz_identity.c
- fuzz/fuzz_net_guard.c
- fuzz/fuzz_request_headers.c
- fuzz/fuzz_resource_gate.c
- fuzz/fuzz_url_clean.c
- fuzz/fuzz_wire_identity.c
- gui/bui_webreq.c
- include/anti_fp.h
- include/cached_fetch.h
- include/cookie.h
- include/cookie_jar.h
- include/hls.h
- include/hostedit.h
- include/identity.h
- include/net_guard.h
- include/psl_data.h
- include/request_policy.h
- include/resource_gate.h
- include/secure_fetch.h
- include/url_clean.h
- include/wire_identity.h
- include/wire_tls.h
- include/ws_hub.h
- include/xfer_loop.h
- src/anti_fp.c
- src/cached_fetch.c
- src/cookie.c
- src/cookie_jar.c
- src/hls.c
- src/hostedit.c
- src/identity.c
- src/net_guard.c
- src/render_policy.c
- src/request_policy.c
- src/resource_gate.c
- src/secure_fetch.c
- src/url_clean.c
- src/wire_h2.c
- src/wire_identity.c
- src/wire_tls.c
- src/ws_hub.c
- src/xfer_loop.c
- tests/itest_secure_fetch.c
- tests/test_anti_fp.c
- tests/test_cached_fetch.c
- tests/test_cookie.c
- tests/test_hls.c
- tests/test_hostedit.c
- tests/test_identity.c
- tests/test_net_guard.c
- tests/test_request_flow.c
- tests/test_request_policy.c
- tests/test_resource_gate.c
- tests/test_secure_fetch.c
- tests/test_url_clean.c
- tests/test_wire_identity.c
- tests/test_ws_hub.c
- tests/test_xfer_loop.c
