# src: secure_fetch

src: secure_fetch groups 53 files (c, h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    include -- "calls into" --> tests
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (7.1)

fuzz groups 6 files (c) around LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, private, LLVMFuzzerTestOneInput, take. libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile

## include (7.2)

include groups 15 files (h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64...

## src (7.3)

src groups 17 files (c) around fp_coarsen_time_ms, fp_user_agent, fp_accept_language, fp_accept_language_header, fp_timezone. trace: fetcher, and so the same policy, as an uncached request.  #define...

## tests (7.4)

tests groups 15 files (c) around always_cancel, CHECK, main, test_coarsen_time, test_identity_is_fixed. test_origin_key_unlinks_readback: The property that actually matters: the same canvas...

**Files**:

- fuzz/fuzz_hls.c
- fuzz/fuzz_identity.c
- fuzz/fuzz_net_guard.c
- fuzz/fuzz_request_headers.c
- fuzz/fuzz_video_controls.c
- fuzz/fuzz_wire_identity.c
- include/anti_fp.h
- include/cached_fetch.h
- include/cookie.h
- include/hls.h
- include/hostedit.h
- include/identity.h
- include/net_guard.h
- include/psl_data.h
- include/request_policy.h
- include/secure_fetch.h
- include/video_controls.h
- include/wire_identity.h
- include/wire_tls.h
- include/ws_hub.h
- include/xfer_loop.h
- src/anti_fp.c
- src/cached_fetch.c
- src/cookie.c
- src/hls.c
- src/hostedit.c
- src/identity.c
- src/js_cookie.c
- src/net_guard.c
- src/render_policy.c
- src/request_policy.c
- src/secure_fetch.c
- src/video_controls.c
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
- tests/test_secure_fetch.c
- tests/test_video_controls.c
- tests/test_wire_identity.c
- tests/test_ws_hub.c
- tests/test_xfer_loop.c
