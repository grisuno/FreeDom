# Gotchas

## God Nodes (high connectivity)

These files have the most connections. Changes here have high blast radius.

- `gui/bui_window.h` (score: 185.80, imported by 1 files)
- `gui/bui_shared.h` (score: 118.10, imported by 34 files)
- `src/tab_internal.h` (score: 115.40, imported by 6 files)
- `include/css.h` (score: 112.90, imported by 45 files)
- `include/js_sandbox.h` (score: 85.80, imported by 41 files)
- `src/freedom.c` (score: 71.10)
- `src/page_view_internal.h` (score: 70.40, imported by 8 files)
- `src/css_internal.h` (score: 67.80, imported by 6 files)
- `src/js_native_internal.h` (score: 60.30, imported by 30 files)
- `include/html_parse.h` (score: 58.60, imported by 28 files)

## Blast Radius (change impact)

Editing these files can break the listed number of dependents. Run their tests after any change.

- `include/css_decl.h` -- 12 direct, 74 total dependents
- `include/flex_layout.h` -- 14 direct, 74 total dependents
- `include/freedom_config.h` -- 16 direct, 74 total dependents
- `include/mse_store.h` -- 4 direct, 69 total dependents
- `include/css_color.h` -- 15 direct, 66 total dependents
- `include/mse_wire.h` -- 6 direct, 66 total dependents
- `include/box_style.h` -- 12 direct, 64 total dependents
- `include/req_meta.h` -- 10 direct, 63 total dependents
- `include/input_queue.h` -- 4 direct, 62 total dependents
- `include/scroll_req.h` -- 6 direct, 62 total dependents

## Hotspots (complexity + centrality)

- `gui/bui_window.h` -- complexity: 0.2, centrality: 1.0, combined: 0.7
- `gui/bui_shared.h` -- complexity: 1.0, centrality: 0.2, combined: 0.5
- `src/tab_internal.h` -- complexity: 0.2, centrality: 0.6, combined: 0.4
- `src/page_view_internal.h` -- complexity: 0.4, centrality: 0.3, combined: 0.3
- `src/css_internal.h` -- complexity: 0.4, centrality: 0.2, combined: 0.3
- `include/css.h` -- complexity: 0.4, centrality: 0.3, combined: 0.3
- `src/freedom.c` -- complexity: 0.1, centrality: 0.4, combined: 0.3
- `src/js_dom.c` -- complexity: 0.1, centrality: 0.3, combined: 0.2
- `include/page_view.h` -- complexity: 0.3, centrality: 0.1, combined: 0.2
- `include/js_sandbox.h` -- complexity: 0.1, centrality: 0.2, combined: 0.2

## Dependency Cycles

Circular dependencies. Refactor to break the cycle.

- `include/js_dom.h` -> `include/js_location.h` -> `include/js_dom.h`

## Layer Violations

- `include/http_cache.h` (presentation) -> `include/local_store.h` (data_access): presentation must not import data_access
- `src/http_cache.c` (presentation) -> `include/disk_store.h` (data_access): presentation must not import data_access
- `src/render_doc.c` (presentation) -> `include/data_url.h` (data_access): presentation must not import data_access
- `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access): presentation must not import data_access
- `tests/test_about_page.c` (testing) -> `include/about_page.h` (presentation): testing must not import presentation
- `tests/test_box_tree.c` (testing) -> `include/page_view.h` (presentation): testing must not import presentation
- `tests/test_chrome_layout.c` (testing) -> `include/chrome_layout.h` (presentation): testing must not import presentation
- `tests/test_css.c` (testing) -> `include/flex_layout.h` (presentation): testing must not import presentation
- `tests/test_dom_debug.c` (testing) -> `include/flex_layout.h` (presentation): testing must not import presentation
- `tests/test_dom_debug.c` (testing) -> `include/page_view.h` (presentation): testing must not import presentation

## Dataflow Issues (INFERRED, review each lead)

- `fuzz/fuzz_fb_cmdline.c:7` `LLVMFuzzerTestOneInput` [UNCHECKED_ALLOC] `cut`: Result of allocator stored in `cut` is never checked against NULL.
- `fuzz/fuzz_fb_cmdline.c:7` `LLVMFuzzerTestOneInput` [UNCHECKED_ALLOC] `t`: Result of allocator stored in `t` is never checked against NULL.
- `gui/bui_border.c:17` `set_bevel` [DEAD_STORE] `f`: `f` assigned at line 17 but never read afterwards.
- `gui/bui_border.c:113` `paint_box_borders` [DEAD_STORE] `bw`: `bw` assigned at line 113 but never read afterwards.
- `gui/bui_border.c:131` `paint_box_borders` [DEAD_STORE] `on`: `on` assigned at line 131 but never read afterwards.
- `gui/bui_border.c:180` `cairo_set_dash` [DEAD_STORE] `on`: `on` assigned at line 180 but never read afterwards.
- `gui/bui_boxes.c:112` `two` [DEAD_STORE] `h`: `h` assigned at line 112 but never read afterwards.
- `gui/bui_boxes.c:99` `two` [DEAD_STORE] `capped`: `capped` assigned at line 99 but never read afterwards.
- `gui/bui_boxes.c:960` `reconcile_boxes_below` [DEAD_STORE] `n`: `n` assigned at line 960 but never read afterwards.
- `gui/bui_container.c:1026` `descriptor` [DEAD_STORE] `sb`: `sb` assigned at line 1026 but never read afterwards.
