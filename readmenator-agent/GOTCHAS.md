# Gotchas

## God Nodes (high connectivity)

These files have the most connections. Changes here have high blast radius.

- `gui/bui_window.h` (score: 171.00, imported by 1 files)
- `include/css.h` (score: 104.90, imported by 42 files)
- `src/tab_internal.h` (score: 101.90, imported by 5 files)
- `gui/bui_shared.h` (score: 90.10, imported by 25 files)
- `src/page_view_internal.h` (score: 69.90, imported by 8 files)
- `src/css_internal.h` (score: 67.70, imported by 6 files)
- `src/freedom.c` (score: 65.00)
- `include/js_sandbox.h` (score: 63.80, imported by 30 files)
- `include/html_parse.h` (score: 56.60, imported by 27 files)
- `include/dom.h` (score: 53.50, imported by 24 files)

## Blast Radius (change impact)

Editing these files can break the listed number of dependents. Run their tests after any change.

- `include/url.h` -- 22 direct, 74 total dependents
- `include/page_view.h` -- 17 direct, 71 total dependents
- `include/css_color.h` -- 15 direct, 64 total dependents
- `include/css_decl.h` -- 12 direct, 64 total dependents
- `include/freedom_config.h` -- 15 direct, 63 total dependents
- `include/flex_layout.h` -- 13 direct, 62 total dependents
- `include/box_style.h` -- 12 direct, 54 total dependents
- `include/css.h` -- 42 direct, 54 total dependents
- `include/dom.h` -- 24 direct, 52 total dependents
- `include/css_counter.h` -- 4 direct, 51 total dependents

## Hotspots (complexity + centrality)

- `gui/bui_window.h` -- complexity: 0.2, centrality: 1.0, combined: 0.7
- `gui/bui_shared.h` -- complexity: 1.0, centrality: 0.1, combined: 0.5
- `src/tab_internal.h` -- complexity: 0.3, centrality: 0.5, combined: 0.4
- `src/page_view_internal.h` -- complexity: 0.5, centrality: 0.3, combined: 0.4
- `src/css_internal.h` -- complexity: 0.5, centrality: 0.2, combined: 0.4
- `include/css.h` -- complexity: 0.4, centrality: 0.3, combined: 0.3
- `src/freedom.c` -- complexity: 0.1, centrality: 0.3, combined: 0.3
- `include/page_view.h` -- complexity: 0.3, centrality: 0.1, combined: 0.2
- `src/js_dom.c` -- complexity: 0.2, centrality: 0.2, combined: 0.2
- `src/secure_fetch.c` -- complexity: 0.2, centrality: 0.1, combined: 0.2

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
- `gui/bui_border.c:98` `paint_box_borders` [DEAD_STORE] `bw`: `bw` assigned at line 98 but never read afterwards.
- `gui/bui_border.c:115` `paint_box_borders` [DEAD_STORE] `on`: `on` assigned at line 115 but never read afterwards.
- `gui/bui_border.c:164` `cairo_set_dash` [DEAD_STORE] `on`: `on` assigned at line 164 but never read afterwards.
- `gui/bui_border.c:199` `convention` [DEAD_STORE] `nr`: `nr` assigned at line 199 but never read afterwards.
- `gui/bui_border.c:200` `convention` [DEAD_STORE] `ng`: `ng` assigned at line 200 but never read afterwards.
- `gui/bui_border.c:201` `convention` [DEAD_STORE] `nb`: `nb` assigned at line 201 but never read afterwards.
- `gui/bui_boxes.c:852` `reconcile_boxes_below` [DEAD_STORE] `n`: `n` assigned at line 852 but never read afterwards.
- `gui/bui_container.c:1024` `descriptor` [DEAD_STORE] `sb`: `sb` assigned at line 1024 but never read afterwards.
