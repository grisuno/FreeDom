# src: frame_host

src: frame_host groups 29 files (c, h) around FREEDOM_FREEBUG_H, fb_level, fb_entry, level, fb_buffer. LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h>...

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

## fuzz (7.1)

fuzz groups 5 files (c) around LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, mlink, LLVMFuzzerTestOneInput, check_value. LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h>...

## include (7.2)

include groups 8 files (h) around FREEDOM_FREEBUG_H, fb_level, fb_entry, level, fb_buffer. fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path...

## src (7.3)

src groups 9 files (c) around dup_n, fbc_history_init, fbc_history_free, fbc_history_push, fbc_history_prev.

## tests (7.4)

tests groups 7 files (c) around test_history_walks_and_restores_the_draft, test_history_is_bounded_and_push_returns_to_live, test_complete_split, test_names_expr_quotes_the_base, test_pick_common_prefix_and_list. test_net_pane_shows_timing_and_headers: assert_int_equal(fbp_expr(FBP_CONSOLE, "", 0...

**Files**:

- fuzz/fuzz_fb_cmdline.c
- fuzz/fuzz_frame_broker.c
- fuzz/fuzz_freebug.c
- fuzz/fuzz_popup_link.c
- fuzz/fuzz_req_meta.c
- include/fb_cmdline.h
- include/fb_panes.h
- include/frame_broker.h
- include/freebug.h
- include/popup_link.h
- include/req_meta.h
- include/video_pick.h
- include/video_scan.h
- src/fb_cmdline.c
- src/fb_panes.c
- src/frame_broker.c
- src/frame_host.c
- src/freebug.c
- src/popup_link.c
- src/req_meta.c
- src/video_pick.c
- src/video_scan.c
- tests/test_fb_cmdline.c
- tests/test_fb_panes.c
- tests/test_frame_broker.c
- tests/test_freebug.c
- tests/test_popup_link.c
- tests/test_req_meta.c
- tests/test_video_pick.c
