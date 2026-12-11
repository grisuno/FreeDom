# src: frame_host

src: frame_host groups 9 files (c, h) around FREEDOM_FRAME_BROKER_H, FBK_MAX_FRAMES, FBK_MAX_DEPTH, FBK_MAX_MSG, FBK_ORIGIN_MAX. fuzz_popup_link -- random link/route/gone sequences against a naive model...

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

fuzz groups 2 files (c) around mlink, LLVMFuzzerTestOneInput. fuzz_popup_link -- random link/route/gone sequences against a naive model...

## include (13.2)

include groups 2 files (h) around FREEDOM_FRAME_BROKER_H, FBK_MAX_FRAMES, FBK_MAX_DEPTH, FBK_MAX_MSG, FBK_ORIGIN_MAX. fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for...

## src (13.3)

src groups 3 files (c) around lc, host_char_ok, fbk_origin_of, fbk_init, live. fh_job: One frame load: fetch + confined worker + its first load.

## tests (13.4)

tests groups 2 files (c) around test_origin_of, build, test_parent_top_child_routes, test_any_frame_by_serial, test_siblings_not_addressable. test_frame_broker -- CMocka suite for the pure iframe tree + postMessage router.

**Files**:

- fuzz/fuzz_frame_broker.c
- fuzz/fuzz_popup_link.c
- include/frame_broker.h
- include/popup_link.h
- src/frame_broker.c
- src/frame_host.c
- src/popup_link.c
- tests/test_frame_broker.c
- tests/test_popup_link.c
