# src: frame_host

src: frame_host groups 22 files (c, h) around FREEDOM_FRAME_BROKER_H, FBK_MAX_FRAMES, FBK_MAX_DEPTH, FBK_MAX_MSG, FBK_ORIGIN_MAX. Fuzzer for link_preview (spec/link_preview.md): input = base NUL href.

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

## fuzz (14.1)

fuzz groups 4 files (c) around LLVMFuzzerTestOneInput, mlink, LLVMFuzzerTestOneInput, check_split, LLVMFuzzerTestOneInput. Fuzzer for link_preview (spec/link_preview.md): input = base NUL href.

## include (14.2)

include groups 6 files (h) around FREEDOM_FRAME_BROKER_H, FBK_MAX_FRAMES, FBK_MAX_DEPTH, FBK_MAX_MSG, FBK_ORIGIN_MAX. fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for...

## src (14.3)

src groups 7 files (c) around lc, host_char_ok, fbk_origin_of, fbk_init, live. fh_job: One frame load: fetch + confined worker + its first load.

## tests (14.4)

tests groups 5 files (c) around test_origin_of, build, test_parent_top_child_routes, test_any_frame_by_serial, test_siblings_not_addressable. test_frame_broker -- CMocka suite for the pure iframe tree + postMessage router.

**Files**:

- fuzz/fuzz_frame_broker.c
- fuzz/fuzz_link_preview.c
- fuzz/fuzz_popup_link.c
- fuzz/fuzz_url.c
- include/frame_broker.h
- include/link_nav.h
- include/link_preview.h
- include/popup_link.h
- include/video_pick.h
- include/video_scan.h
- src/frame_broker.c
- src/frame_host.c
- src/link_nav.c
- src/link_preview.c
- src/popup_link.c
- src/video_pick.c
- src/video_scan.c
- tests/test_frame_broker.c
- tests/test_link_nav.c
- tests/test_link_preview.c
- tests/test_popup_link.c
- tests/test_video_pick.c
