# src: page_view_internal

src: page_view_internal groups 61 files (c, h) around FREEDOM_PAGE_VIEW_H, PV_ADOPTED_MARK, pv_status, PV_BSHADOW_LAYERS, PV_MAUTO_LEFT. Hostile box trees (any parent graph, cycles included) through the positioned paint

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

include groups 18 files (h) around FREEDOM_PAGE_VIEW_H, PV_ADOPTED_MARK, pv_status, PV_BSHADOW_LAYERS, PV_MAUTO_LEFT. bx_edges: anything longer fails closed instead of truncating into a wrong match....

## src (4.3)

src groups 23 files (c, h) around FREEDOM_PAGE_VIEW_INTERNAL_H, PV_MAX_DIM, PV_FONT_REL_MIN, PV_FONT_REL_MAX, PV_FONT_CHAIN_MAX. tag_row: One row of the user-agent sheet.

## tests (4.4)

tests groups 15 files (c) around dbl_eq, assert_edges, test_body_has_no_margin, test_paragraph, test_heading_ladder. dbl_eq: #include <setjmp.h> #include <stdarg.h> #include <stddef.h> #include...

**Files**:

- fuzz/fuzz_box_tree.c
- fuzz/fuzz_dom_debug.c
- fuzz/fuzz_grid_minmax.c
- fuzz/fuzz_page_view.c
- fuzz/fuzz_wasm.c
- include/box_style.h
- include/box_tree.h
- include/dom_debug.h
- include/flex_layout.h
- include/freedom_config.h
- include/grid_tracks.h
- include/host_conf.h
- include/hostblock.h
- include/js_policy.h
- include/page_view.h
- include/perf_trace.h
- include/render_doc.h
- include/render_policy.h
- include/sheet_cache.h
- include/util.h
- include/wamr_glue.h
- include/webcaps.h
- include/wl_display.h
- src/box_style.c
- src/dom_debug.c
- src/flex_layout.c
- src/freedom.c
- src/grid_tracks.c
- src/host_conf.c
- src/hostblock.c
- src/js_policy.c
- src/js_wasm.c
- src/page_view_internal.h
- src/perf_trace.c
- src/pv_canvas.c
- src/pv_container.c
- src/pv_inline.c
- src/pv_links.c
- src/pv_media.c
- src/pv_style.c
- src/pv_svg_markup.c
- src/render_doc.c
- src/sheet_cache.c
- src/wamr_glue.c
- src/webcaps.c
- src/wl_display.c
- tests/test_box_style.c
- tests/test_box_tree.c
- tests/test_dom_debug.c
- tests/test_flex_layout.c
- tests/test_host_conf.c
- tests/test_hostblock.c
- tests/test_js_adopt.c
- tests/test_js_policy.c
- tests/test_page_view.c
- tests/test_perf_trace.c
- tests/test_render_doc.c
- tests/test_render_policy.c
- tests/test_sheet_cache.c
- tests/test_webcaps.c
- tests/test_wl_display.c
