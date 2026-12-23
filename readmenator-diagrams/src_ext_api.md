# src: ext_api

src: ext_api groups 58 files (c, h) around FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH. ref_glob: #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h"...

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
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (5.1)

fuzz groups 12 files (c) around lo, ref_glob, ref_match, LLVMFuzzerTestOneInput, FUZZ_TABS. ref_glob: #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h"...

## gui (5.2)

gui groups 1 files (c) around _GNU_SOURCE, build_file_origin, build_host_filter, build_js_filter, build_impersonate_optin. build_file_origin: Builds a "file:///<canonical absolute path>" origin from a local...

## include (5.3)

include groups 16 files (h) around FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH. dnr_finish: Adds one rule-resource file (a JSON array of rules) of extension ext...

## src (5.4)

src groups 17 files (c) around DNR_MAX_EXTS, DNR_MAX_REGEX_RULES, DNR_HOST_MAX, DNR_RULES_FILE, act_rank. Within one priority: allow = allowAllRequests > block > upgradeScheme > redirect.

## tests (5.5)

tests groups 12 files (c) around ask, engine, test_conditions, test_redirect_and_allow_all, test_priority_ties_and_extensions. test_partial_tokens_not_indexed: A token cut by the end of an unanchored filter (or by...

**Files**:

- fuzz/fuzz_dnr.c
- fuzz/fuzz_dnr_regex.c
- fuzz/fuzz_ext_action.c
- fuzz/fuzz_ext_api.c
- fuzz/fuzz_ext_inject.c
- fuzz/fuzz_ext_install.c
- fuzz/fuzz_ext_menu.c
- fuzz/fuzz_json_lite.c
- fuzz/fuzz_req_meta.c
- fuzz/fuzz_web_request.c
- fuzz/fuzz_webext.c
- fuzz/fuzz_zip_read.c
- gui/bui_load.c
- include/dnr.h
- include/dnr_redirect.h
- include/dnr_regex.h
- include/ext_action.h
- include/ext_api.h
- include/ext_buf.h
- include/ext_inject.h
- include/ext_install.h
- include/ext_menu.h
- include/header_ops.h
- include/json_lite.h
- include/link_sheets.h
- include/req_meta.h
- include/web_request.h
- include/webext.h
- include/zip_read.h
- src/dnr.c
- src/dnr_redirect.c
- src/dnr_regex.c
- src/ext_action.c
- src/ext_api.c
- src/ext_inject.c
- src/ext_install.c
- src/ext_menu.c
- src/header_ops.c
- src/json_lite.c
- src/link_sheets.c
- src/req_meta.c
- src/tab_child_css.c
- src/web_request.c
- src/webext.c
- src/webext_store.c
- src/zip_read.c
- tests/test_dnr.c
- tests/test_dnr_regex.c
- tests/test_ext_action.c
- tests/test_ext_api.c
- tests/test_ext_inject.c
- tests/test_ext_install.c
- tests/test_ext_menu.c
- tests/test_json_lite.c
- tests/test_link_sheets.c
- tests/test_req_meta.c
- tests/test_web_request.c
- tests/test_zip_read.c
