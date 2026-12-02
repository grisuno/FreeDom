# include: page_view

include: page_view groups 52 files (c, h) around FREEDOM_PAGE_VIEW_H, pv_status, PV_BSHADOW_LAYERS, PV_MAUTO_LEFT, PV_MAUTO_RIGHT. Hostile box trees (any parent graph, cycles included) through the positioned paint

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

## fuzz (4.1)

fuzz groups 5 files (c) around FB_MAX, order, LLVMFuzzerTestOneInput, pass, NMAX. Hostile box trees (any parent graph, cycles included) through the positioned paint

## include (4.2)

include groups 17 files (h) around FREEDOM_PAGE_VIEW_H, pv_status, PV_BSHADOW_LAYERS, PV_MAUTO_LEFT, PV_MAUTO_RIGHT. bx_edges: anything longer fails closed instead of truncating into a wrong match....

## src (4.3)

src groups 13 files (c) around BX_TAG_MAX, BX_DISPLAY_MAX, is_ws, copy_lower_trim, name_cmp. tag_row: One row of the user-agent sheet.

## tests (4.4)

tests groups 17 files (c) around dbl_eq, assert_edges, test_body_has_no_margin, test_paragraph, test_heading_ladder. dbl_eq: #include <setjmp.h> #include <stdarg.h> #include <stddef.h> #include...

**Files**:

- fuzz/fuzz_box_tree.c
- fuzz/fuzz_dom_debug.c
- fuzz/fuzz_grid_minmax.c
- fuzz/fuzz_msg_port.c
- fuzz/fuzz_tls_impersonate.c
- include/box_style.h
- include/box_tree.h
- include/dom_debug.h
- include/flex_layout.h
- include/frame_host.h
- include/js_policy.h
- include/msg_port.h
- include/net_realm.h
- include/page_view.h
- include/perf_trace.h
- include/render_doc.h
- include/render_policy.h
- include/tab.h
- include/tls_impersonate.h
- include/video_pick.h
- include/webcaps.h
- include/wl_display.h
- src/box_style.c
- src/dom_debug.c
- src/flex_layout.c
- src/freedom.c
- src/js_policy.c
- src/msg_port.c
- src/net_realm.c
- src/perf_trace.c
- src/render_doc.c
- src/tls_impersonate.c
- src/video_pick.c
- src/webcaps.c
- src/wl_display.c
- tests/test_box_style.c
- tests/test_box_tree.c
- tests/test_dom_debug.c
- tests/test_flex_layout.c
- tests/test_frame_host.c
- tests/test_js_policy.c
- tests/test_js_wasm.c
- tests/test_msg_port.c
- tests/test_net_realm.c
- tests/test_page_view.c
- tests/test_perf_trace.c
- tests/test_render_doc.c
- tests/test_render_policy.c
- tests/test_tls_impersonate.c
- tests/test_video_pick.c
- tests/test_webcaps.c
- tests/test_wl_display.c
