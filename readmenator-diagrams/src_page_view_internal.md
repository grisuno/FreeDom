# src: page_view_internal

src: page_view_internal groups 82 files (c, h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. Hostile box trees (any parent graph, cycles included) through the positioned paint

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    gui -- "depends on" --> include
    include -- "calls into" --> src
    include -- "calls into" --> tests
    src -- "calls into" --> include
    src -- "calls into" --> tests
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (3.1)

fuzz groups 7 files (c) around FB_MAX, order, LLVMFuzzerTestOneInput, fuzz_root_match, LLVMFuzzerTestOneInput. Hostile box trees (any parent graph, cycles included) through the positioned paint

## gui (3.2)

gui groups 1 files (c) around bui_paint_mask_image. bui_mask_img -- paints a mask-image: url() layer into a mask surface.

## include (3.3)

include groups 24 files (h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. bx_edges: anything longer fails closed instead of truncating into a wrong match....

## src (3.4)

src groups 29 files (c, h) around FREEDOM_PAGE_VIEW_INTERNAL_H, PV_MAX_DIM, PV_FONT_REL_MIN, PV_FONT_REL_MAX, PV_FONT_CHAIN_MAX. tag_row: One row of the user-agent sheet.

## tests (3.5)

tests groups 21 files (c) around dbl_eq, assert_edges, test_body_has_no_margin, test_paragraph, test_heading_ladder. dbl_eq: #include <setjmp.h> #include <stdarg.h> #include <stddef.h> #include...

**Files**:

- fuzz/fuzz_box_tree.c
- fuzz/fuzz_css.c
- fuzz/fuzz_css_counter.c
- fuzz/fuzz_dom_debug.c
- fuzz/fuzz_grid_minmax.c
- fuzz/fuzz_page_view.c
- fuzz/fuzz_text_case.c
- gui/bui_mask_img.c
- include/box_style.h
- include/box_tree.h
- include/compositor.h
- include/css.h
- include/css_atrule.h
- include/css_chain.h
- include/css_counter.h
- include/css_select.h
- include/css_vars.h
- include/dom_debug.h
- include/flex_layout.h
- include/freedom_config.h
- include/host_conf.h
- include/hostblock.h
- include/js_policy.h
- include/page_view.h
- include/perf_trace.h
- include/render_doc.h
- include/render_policy.h
- include/sheet_cache.h
- include/text_case.h
- include/util.h
- include/webcaps.h
- include/wl_display.h
- src/box_style.c
- src/box_tree.c
- src/compositor.c
- src/css_atrule.c
- src/css_chain.c
- src/css_counter.c
- src/css_select.c
- src/css_vars.c
- src/dom.c
- src/dom_debug.c
- src/flex_layout.c
- src/freedom.c
- src/host_conf.c
- src/hostblock.c
- src/js_policy.c
- src/page_view_internal.h
- src/perf_trace.c
- src/pv_canvas.c
- src/pv_container.c
- src/pv_inline.c
- src/pv_live.c
- src/pv_media.c
- src/pv_style.c
- src/pv_svg_markup.c
- src/render_doc.c
- src/sheet_cache.c
- src/text_case.c
- src/webcaps.c
- src/wl_display.c
- tests/test_box_style.c
- tests/test_box_tree.c
- tests/test_compositor.c
- tests/test_css.c
- tests/test_css_atrule.c
- tests/test_css_counter.c
- tests/test_css_drops.c
- tests/test_css_vars.c
- tests/test_dom_debug.c
- tests/test_flex_layout.c
- tests/test_host_conf.c
- tests/test_hostblock.c
- tests/test_js_policy.c
- tests/test_page_view.c
- tests/test_perf_trace.c
- tests/test_render_doc.c
- tests/test_render_policy.c
- tests/test_sheet_cache.c
- tests/test_text_case.c
- tests/test_webcaps.c
- tests/test_wl_display.c
