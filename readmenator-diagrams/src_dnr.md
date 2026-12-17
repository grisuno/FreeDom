# src: dnr

src: dnr groups 44 files (c, h) around FREEDOM_REQ_META_H, RQM_REFERER_MAX, RQM_ORIGIN_MAX, rqm_accept, rqm_dest_token. ref_glob: #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include...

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
    src -- "calls into" --> tests
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (6.1)

fuzz groups 8 files (c) around lo, ref_glob, ref_match, LLVMFuzzerTestOneInput, shadow. ref_glob: #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include...

## include (6.2)

include groups 13 files (h) around FREEDOM_REQ_META_H, RQM_REFERER_MAX, RQM_ORIGIN_MAX, rqm_accept, rqm_dest_token. dnr_finish: Adds one rule-resource file (a JSON array of rules) of extension ext...

## src (6.3)

src groups 14 files (c) around DNR_MAX_EXTS, DNR_HOST_MAX, DNR_RULES_FILE, act_rank, n. Within one priority: allow = allowAllRequests > block > upgradeScheme > redirect.

## tests (6.4)

tests groups 9 files (c) around ask, engine, test_conditions, test_redirect_and_allow_all, test_priority_ties_and_extensions. test_partial_tokens_not_indexed: A token cut by the end of an unanchored filter (or by...

**Files**:

- fuzz/fuzz_dnr.c
- fuzz/fuzz_ext_msg.c
- fuzz/fuzz_hls.c
- fuzz/fuzz_json_lite.c
- fuzz/fuzz_req_meta.c
- fuzz/fuzz_request_headers.c
- fuzz/fuzz_webext.c
- fuzz/fuzz_zip_read.c
- include/dnr.h
- include/ext_host.h
- include/ext_msg.h
- include/hls.h
- include/json_lite.h
- include/psl_data.h
- include/req_meta.h
- include/request_policy.h
- include/video_pick.h
- include/video_scan.h
- include/webext.h
- include/webext_store.h
- include/zip_read.h
- src/dnr.c
- src/ext_host.c
- src/ext_msg.c
- src/frame_host.c
- src/hls.c
- src/json_lite.c
- src/render_policy.c
- src/req_meta.c
- src/request_policy.c
- src/video_pick.c
- src/video_scan.c
- src/webext.c
- src/webext_store.c
- src/zip_read.c
- tests/test_dnr.c
- tests/test_ext_msg.c
- tests/test_hls.c
- tests/test_json_lite.c
- tests/test_req_meta.c
- tests/test_request_policy.c
- tests/test_video_pick.c
- tests/test_webext.c
- tests/test_zip_read.c
