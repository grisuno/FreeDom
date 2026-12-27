# src: secure_fetch

src: secure_fetch groups 65 files (c, h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. ref_glob: #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h"...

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
    gui -- "calls into" --> src
    include -- "calls into" --> gui
    include -- "calls into" --> src
    include -- "calls into" --> tests
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (7.1)

fuzz groups 9 files (c) around LLVMFuzzerTestOneInput, lo, ref_glob, ref_match, LLVMFuzzerTestOneInput. ref_glob: #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h"...

## gui (7.2)

gui groups 2 files (c) around _GNU_SOURCE, build_file_origin, build_impersonate_optin, freedom_write_dir, omni_refresh. build_file_origin: Builds a "file:///<canonical absolute path>" origin from a local...

## include (7.3)

include groups 18 files (h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64...

## src (7.4)

src groups 20 files (c) around fp_coarsen_time_ms, fp_user_agent, fp_accept_language, fp_accept_language_header, fp_timezone. trace: fetcher, and so the same policy, as an uncached request.  #define...

## tests (7.5)

tests groups 16 files (c) around always_cancel, CHECK, main, test_coarsen_time, test_identity_is_fixed. test_origin_key_unlinks_readback: The property that actually matters: the same canvas...

**Files**:

- fuzz/fuzz_cookie.c
- fuzz/fuzz_dnr.c
- fuzz/fuzz_hls.c
- fuzz/fuzz_identity.c
- fuzz/fuzz_net_guard.c
- fuzz/fuzz_request_headers.c
- fuzz/fuzz_resource_gate.c
- fuzz/fuzz_url_clean.c
- fuzz/fuzz_wire_identity.c
- gui/bui_load.c
- gui/bui_webreq.c
- include/anti_fp.h
- include/cached_fetch.h
- include/cookie.h
- include/cookie_jar.h
- include/dnr.h
- include/header_ops.h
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
- src/anti_fp.c
- src/cached_fetch.c
- src/cookie.c
- src/cookie_jar.c
- src/dnr.c
- src/header_ops.c
- src/hls.c
- src/hostedit.c
- src/identity.c
- src/net_guard.c
- src/render_policy.c
- src/req_meta.c
- src/request_policy.c
- src/resource_gate.c
- src/secure_fetch.c
- src/url_clean.c
- src/wire_h2.c
- src/wire_identity.c
- src/wire_tls.c
- src/ws_hub.c
- tests/itest_secure_fetch.c
- tests/test_anti_fp.c
- tests/test_cached_fetch.c
- tests/test_cookie.c
- tests/test_dnr.c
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
