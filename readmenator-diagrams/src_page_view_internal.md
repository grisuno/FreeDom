# src: page_view_internal

src: page_view_internal groups 48 files (c, h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. Hostile box trees (any parent graph, cycles included) through the positioned paint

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
    src -- "depends on" --> include
    src -- "calls into" --> tests
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (5.1)

fuzz groups 6 files (c) around FB_MAX, order, LLVMFuzzerTestOneInput, fuzz_root_match, LLVMFuzzerTestOneInput. Hostile box trees (any parent graph, cycles included) through the positioned paint

## gui (5.2)

gui groups 1 files (c) around bui_paint_mask_image. bui_mask_img -- paints a mask-image: url() layer into a mask surface.

## include (5.3)

include groups 12 files (h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. bx_edges: anything longer fails closed instead of truncating into a wrong match....

## src (5.4)

src groups 16 files (c, h) around FREEDOM_PAGE_VIEW_INTERNAL_H, PV_MAX_DIM, PV_FONT_REL_MIN, PV_FONT_REL_MAX, PV_FONT_CHAIN_MAX. tag_row: One row of the user-agent sheet.

## tests (5.5)

tests groups 13 files (c) around dbl_eq, assert_edges, test_body_has_no_margin, test_paragraph, test_heading_ladder. dbl_eq: #include <setjmp.h> #include <stdarg.h> #include <stddef.h> #include...

**Files**:

- fuzz/fuzz_box_tree.c
- fuzz/fuzz_css.c
- fuzz/fuzz_css_counter.c
- fuzz/fuzz_dom_debug.c
- fuzz/fuzz_grid_minmax.c
- fuzz/fuzz_text_case.c
- gui/bui_mask_img.c
- include/box_style.h
- include/box_tree.h
- include/compositor.h
- include/css.h
- include/css_computed.h
- include/css_counter.h
- include/dom_debug.h
- include/flex_layout.h
- include/page_view.h
- include/render_doc.h
- include/render_policy.h
- include/text_case.h
- src/box_style.c
- src/box_tree.c
- src/compositor.c
- src/css_computed.c
- src/css_counter.c
- src/dom_debug.c
- src/flex_layout.c
- src/page_view.c
- src/page_view_internal.h
- src/pv_container.c
- src/pv_inline.c
- src/pv_live.c
- src/pv_media.c
- src/pv_style.c
- src/render_doc.c
- src/text_case.c
- tests/test_box_style.c
- tests/test_box_tree.c
- tests/test_compositor.c
- tests/test_css.c
- tests/test_css_computed.c
- tests/test_css_counter.c
- tests/test_css_drops.c
- tests/test_dom_debug.c
- tests/test_flex_layout.c
- tests/test_page_view.c
- tests/test_render_doc.c
- tests/test_render_policy.c
- tests/test_text_case.c
