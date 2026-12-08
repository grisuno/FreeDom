# Gotchas

## God Nodes (high connectivity)

These files have the most connections. Changes here have high blast radius.

- `gui/browser_ui.c` (score: 248.80)
- `src/tab.c` (score: 105.50)
- `include/css.h` (score: 104.80, imported by 42 files)
- `src/page_view.c` (score: 63.80)
- `src/css.c` (score: 63.60)
- `src/freedom.c` (score: 63.00)
- `include/html_parse.h` (score: 54.50, imported by 26 files)
- `include/dom.h` (score: 51.50, imported by 23 files)
- `include/page_view.h` (score: 51.30, imported by 17 files)

## Blast Radius (change impact)

Editing these files can break the listed number of dependents. Run their tests after any change.

- `include/html_parse.h` -- 26 direct, 55 total dependents
- `include/css_counter.h` -- 4 direct, 54 total dependents
- `include/css_mq.h` -- 5 direct, 53 total dependents
- `include/css.h` -- 42 direct, 50 total dependents
- `include/css_color.h` -- 15 direct, 50 total dependents
- `include/dom.h` -- 23 direct, 50 total dependents
- `include/js_geom.h` -- 11 direct, 42 total dependents
- `include/freebug.h` -- 15 direct, 40 total dependents
- `include/url.h` -- 20 direct, 38 total dependents
- `include/css_select.h` -- 16 direct, 32 total dependents

## Hotspots (complexity + centrality)

- `gui/browser_ui.c` -- complexity: 1.0, centrality: 1.0, combined: 1.0
- `src/tab.c` -- complexity: 0.3, centrality: 0.5, combined: 0.4
- `src/page_view.c` -- complexity: 0.3, centrality: 0.2, combined: 0.3
- `src/css.c` -- complexity: 0.3, centrality: 0.2, combined: 0.3
- `src/freedom.c` -- complexity: 0.1, centrality: 0.3, combined: 0.2
- `include/css.h` -- complexity: 0.2, centrality: 0.3, combined: 0.2
- `include/page_view.h` -- complexity: 0.1, centrality: 0.1, combined: 0.1
- `src/js_dom.c` -- complexity: 0.1, centrality: 0.1, combined: 0.1
- `src/secure_fetch.c` -- complexity: 0.1, centrality: 0.1, combined: 0.1
- `include/tab.h` -- complexity: 0.1, centrality: 0.1, combined: 0.1

## Dependency Cycles

Circular dependencies. Refactor to break the cycle.

- `include/js_dom.h` -> `include/js_location.h` -> `include/js_dom.h`

## Layer Violations

- `gui/browser_ui.c` (presentation) -> `include/data_url.h` (data_access): presentation must not import data_access
- `gui/browser_ui.c` (presentation) -> `include/web_storage.h` (data_access): presentation must not import data_access
- `include/http_cache.h` (presentation) -> `include/local_store.h` (data_access): presentation must not import data_access
- `src/http_cache.c` (presentation) -> `include/disk_store.h` (data_access): presentation must not import data_access
- `src/render_doc.c` (presentation) -> `include/data_url.h` (data_access): presentation must not import data_access
- `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access): presentation must not import data_access
- `tests/test_about_page.c` (testing) -> `include/about_page.h` (presentation): testing must not import presentation
- `tests/test_box_tree.c` (testing) -> `include/page_view.h` (presentation): testing must not import presentation
- `tests/test_chrome_layout.c` (testing) -> `include/chrome_layout.h` (presentation): testing must not import presentation
- `tests/test_css.c` (testing) -> `include/flex_layout.h` (presentation): testing must not import presentation

## Dataflow Issues (INFERRED, review each lead)

- `fuzz/fuzz_fb_cmdline.c:7` `LLVMFuzzerTestOneInput` [UNCHECKED_ALLOC] `cut`: Result of allocator stored in `cut` is never checked against NULL.
- `fuzz/fuzz_fb_cmdline.c:7` `LLVMFuzzerTestOneInput` [UNCHECKED_ALLOC] `t`: Result of allocator stored in `t` is never checked against NULL.
- `gui/browser_ui.c:1922` `gui_sub_perform` [UNCHECKED_ALLOC] `out_ctype`: Result of allocator stored in `out_ctype` is never checked against NULL.
- `gui/browser_ui.c:5392` `flow_text` [DEAD_STORE] `space_w`: `space_w` assigned at line 5392 but never read afterwards.
- `gui/browser_ui.c:5394` `flow_text` [DEAD_STORE] `i`: `i` assigned at line 5394 but never read afterwards.
- `gui/browser_ui.c:6427` `nested_wrap_outer` [DEAD_STORE] `edges`: `edges` assigned at line 6427 but never read afterwards.
- `gui/browser_ui.c:6578` `table` [DEAD_STORE] `parent`: `parent` assigned at line 6578 but never read afterwards.
- `gui/browser_ui.c:6579` `table` [DEAD_STORE] `seen`: `seen` assigned at line 6579 but never read afterwards.
- `gui/browser_ui.c:6581` `table` [DEAD_STORE] `j`: `j` assigned at line 6581 but never read afterwards.
- `gui/browser_ui.c:6761` `measure_item_w_ex` [DEAD_STORE] `atom_line_max`: `atom_line_max` assigned at line 6761 but never read afterwards.
