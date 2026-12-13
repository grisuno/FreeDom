# include: secure_fetch

include: secure_fetch groups 38 files (c, h) around FREEDOM_ANTI_FP_H, FP_TIMER_RESOLUTION_MS, FP_USER_AGENT, FP_ACCEPT_LANGUAGE, FP_ACCEPT_LANGUAGE_HEADER. libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "depends on" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (5.1)

fuzz groups 5 files (c) around LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, private, LLVMFuzzerTestOneInput, take. libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile

## include (5.2)

include groups 11 files (h) around FREEDOM_ANTI_FP_H, FP_TIMER_RESOLUTION_MS, FP_USER_AGENT, FP_ACCEPT_LANGUAGE, FP_ACCEPT_LANGUAGE_HEADER. fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64...

## src (5.3)

src groups 11 files (c) around fp_coarsen_time_ms, fp_user_agent, fp_accept_language, fp_accept_language_header, fp_timezone. trace: fetcher, and so the same policy, as an uncached request.  #define...

## tests (5.4)

tests groups 11 files (c) around always_cancel, CHECK, main, test_coarsen_time, test_identity_is_fixed. test_origin_key_unlinks_readback: The property that actually matters: the same canvas...

**Files**:

- fuzz/fuzz_hls.c
- fuzz/fuzz_identity.c
- fuzz/fuzz_net_guard.c
- fuzz/fuzz_request_headers.c
- fuzz/fuzz_video_controls.c
- include/anti_fp.h
- include/cached_fetch.h
- include/hls.h
- include/hostedit.h
- include/identity.h
- include/net_guard.h
- include/psl_data.h
- include/request_policy.h
- include/secure_fetch.h
- include/video_controls.h
- include/ws_hub.h
- src/anti_fp.c
- src/cached_fetch.c
- src/hls.c
- src/hostedit.c
- src/identity.c
- src/net_guard.c
- src/render_policy.c
- src/request_policy.c
- src/secure_fetch.c
- src/video_controls.c
- src/ws_hub.c
- tests/itest_secure_fetch.c
- tests/test_anti_fp.c
- tests/test_cached_fetch.c
- tests/test_hls.c
- tests/test_hostedit.c
- tests/test_identity.c
- tests/test_net_guard.c
- tests/test_request_policy.c
- tests/test_secure_fetch.c
- tests/test_video_controls.c
- tests/test_ws_hub.c
