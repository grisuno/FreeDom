# src: page_view_internal

src: page_view_internal groups 100 files (c, h) around FREEDOM_FLEX_LAYOUT_H, FX_MAX_ITEMS, fx_abspos_static, fx_justify, basis. Hostile box trees (any parent graph, cycles included) through the positioned paint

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
    include -- "calls into" --> gui
    include -- "calls into" --> src
    include -- "calls into" --> tests
    src -- "calls into" --> gui
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (3.1)

fuzz groups 14 files (c, h) around FREEDOM_FUZZ_LEXBOR_QUARANTINE_H, __attribute__, __attribute__, FB_MAX, order. Hostile box trees (any parent graph, cycles included) through the positioned paint

## gui (3.2)

gui groups 1 files (c) around _GNU_SOURCE, now_ms, apply_theme, apply_zoom, buffer_release. now_ms: seat/registry wiring and the public API (include/ui.h).

## include (3.3)

include groups 25 files (h) around FREEDOM_FLEX_LAYOUT_H, FX_MAX_ITEMS, fx_abspos_static, fx_justify, basis. bx_edges: anything longer fails closed instead of truncating into a wrong match....

## src (3.4)

src groups 37 files (c, h) around FREEDOM_PAGE_VIEW_INTERNAL_H, PV_MAX_DIM, PV_FONT_REL_MIN, PV_FONT_REL_MAX, PV_FONT_CHAIN_MAX. tag_row: One row of the user-agent sheet.

## tests (3.5)

tests groups 23 files (c) around dbl_eq, assert_edges, test_body_has_no_margin, test_paragraph, test_heading_ladder. dbl_eq: #include <setjmp.h> #include <stdarg.h> #include <stddef.h> #include...

**Files**:

- fuzz/fuzz_box_tree.c
- fuzz/fuzz_css_import.c
- fuzz/fuzz_data_refs.c
- fuzz/fuzz_dom_debug.c
- fuzz/fuzz_grid_minmax.c
- fuzz/fuzz_grid_names.c
- fuzz/fuzz_html_parse.c
- fuzz/fuzz_motion.c
- fuzz/fuzz_page_view.c
- fuzz/fuzz_select_menu.c
- fuzz/fuzz_style_set.c
- fuzz/fuzz_tls_impersonate.c
- fuzz/fuzz_view_wire.c
- fuzz/lexbor_quarantine.h
- gui/browser_ui.c
- include/box_style.h
- include/box_tree.h
- include/css_import.h
- include/css_motion.h
- include/data_refs.h
- include/dom_debug.h
- include/flat_tree.h
- include/flex_layout.h
- include/freedom_config.h
- include/hostblock.h
- include/js_policy.h
- include/motion.h
- include/net_realm.h
- include/page_view.h
- include/perf_trace.h
- include/render_doc.h
- include/render_policy.h
- include/select_menu.h
- include/sheet_cache.h
- include/style_set.h
- include/tls_impersonate.h
- include/util.h
- include/view_check.h
- include/webcaps.h
- include/wl_display.h
- src/box_style.c
- src/css_import.c
- src/css_motion.c
- src/data_refs.c
- src/dom_debug.c
- src/flat_tree.c
- src/flex_layout.c
- src/freedom.c
- src/hostblock.c
- src/js_policy.c
- src/motion.c
- src/net_realm.c
- src/page_view.c
- src/page_view_internal.h
- src/perf_trace.c
- src/pv_canvas.c
- src/pv_clear.c
- src/pv_cols.c
- src/pv_container.c
- src/pv_counters.c
- src/pv_generated.c
- src/pv_inline.c
- src/pv_links.c
- src/pv_live.c
- src/pv_media.c
- src/pv_strut.c
- src/pv_style.c
- src/pv_svg_markup.c
- src/render_doc.c
- src/select_menu.c
- src/sheet_cache.c
- src/style_set.c
- src/tab_view_in.c
- src/tls_impersonate.c
- src/view_check.c
- src/webcaps.c
- src/wl_display.c
- tests/test_box_style.c
- tests/test_box_tree.c
- tests/test_css_import.c
- tests/test_css_motion.c
- tests/test_data_refs.c
- tests/test_dom_debug.c
- tests/test_flex_layout.c
- tests/test_hostblock.c
- tests/test_js_adopt.c
- tests/test_js_policy.c
- tests/test_motion.c
- tests/test_net_realm.c
- tests/test_page_view.c
- tests/test_perf_trace.c
- tests/test_render_doc.c
- tests/test_render_policy.c
- tests/test_select_menu.c
- tests/test_sheet_cache.c
- tests/test_style_set.c
- tests/test_tls_impersonate.c
- tests/test_view_wire.c
- tests/test_webcaps.c
- tests/test_wl_display.c
