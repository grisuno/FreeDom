# src: ext_api

src: ext_api groups 20 files (c, h) around FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH. ref_glob: #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include...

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

## fuzz (12.1)

fuzz groups 5 files (c) around lo, ref_glob, ref_match, LLVMFuzzerTestOneInput, kv. ref_glob: #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include...

## include (12.2)

include groups 5 files (h) around FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH. dnr_finish: Adds one rule-resource file (a JSON array of rules) of extension ext...

## src (12.3)

src groups 6 files (c) around DNR_MAX_EXTS, DNR_HOST_MAX, DNR_RULES_FILE, act_rank, n. Within one priority: allow = allowAllRequests > block > upgradeScheme > redirect.

## tests (12.4)

tests groups 4 files (c) around ask, engine, test_conditions, test_redirect_and_allow_all, test_priority_ties_and_extensions. test_partial_tokens_not_indexed: A token cut by the end of an unanchored filter (or by...

**Files**:

- fuzz/fuzz_dnr.c
- fuzz/fuzz_ext_api.c
- fuzz/fuzz_json_lite.c
- fuzz/fuzz_webext.c
- fuzz/fuzz_zip_read.c
- include/dnr.h
- include/ext_api.h
- include/json_lite.h
- include/webext.h
- include/zip_read.h
- src/dnr.c
- src/ext_api.c
- src/json_lite.c
- src/webext.c
- src/webext_store.c
- src/zip_read.c
- tests/test_dnr.c
- tests/test_ext_api.c
- tests/test_json_lite.c
- tests/test_zip_read.c
