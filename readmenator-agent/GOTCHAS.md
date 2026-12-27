# Gotchas

## God Nodes (high connectivity)

These files have the most connections. Changes here have high blast radius.

- `gui/bui_window.h` (score: 211.70, imported by 1 files)
- `gui/bui_shared.h` (score: 208.30, imported by 60 files)
- `src/tab_internal.h` (score: 166.30, imported by 17 files)
- `include/css.h` (score: 129.90, imported by 50 files)
- `include/js_sandbox.h` (score: 114.50, imported by 55 files)
- `src/js_native_internal.h` (score: 88.30, imported by 44 files)
- `src/page_view_internal.h` (score: 87.50, imported by 14 files)
- `src/freedom.c` (score: 83.60)
- `src/css_internal.h` (score: 74.60, imported by 10 files)
- `src/js_dom.c` (score: 70.40)

## Blast Radius (change impact)

Editing these files can break the listed number of dependents. Run their tests after any change.

- `include/box_style.h` -- 12 direct, 107 total dependents
- `include/input_queue.h` -- 4 direct, 107 total dependents
- `include/json_lite.h` -- 20 direct, 105 total dependents
- `include/webfont.h` -- 16 direct, 105 total dependents
- `include/tab.h` -- 21 direct, 103 total dependents
- `include/anti_fp.h` -- 8 direct, 99 total dependents
- `include/box_tree.h` -- 7 direct, 99 total dependents
- `include/css_gradient.h` -- 7 direct, 96 total dependents
- `include/request_policy.h` -- 17 direct, 96 total dependents
- `include/webext.h` -- 16 direct, 95 total dependents

## Hotspots (complexity + centrality)

- `src/shims/web_audio.js` -- complexity: 0.2, centrality: 1.0, combined: 0.7
- `src/shims/svg_dom.js` -- complexity: 0.1, centrality: 1.0, combined: 0.6
- `src/shims/platform.js` -- complexity: 0.1, centrality: 0.8, combined: 0.5
- `gui/bui_shared.h` -- complexity: 1.0, centrality: 0.1, combined: 0.5
- `src/shims/waapi.js` -- complexity: 0.1, centrality: 0.7, combined: 0.4
- `gui/bui_window.h` -- complexity: 0.1, centrality: 0.5, combined: 0.3
- `src/shims/tracks.js` -- complexity: 0.1, centrality: 0.5, combined: 0.3
- `src/shims/svg_attrs.js` -- complexity: 0.0, centrality: 0.5, combined: 0.3
- `src/shims/xpath.js` -- complexity: 0.0, centrality: 0.4, combined: 0.3
- `src/tab_internal.h` -- complexity: 0.2, centrality: 0.3, combined: 0.3

## Dependency Cycles

Circular dependencies. Refactor to break the cycle.

- `include/js_dom.h` -> `include/js_location.h` -> `include/js_dom.h`
- `src/shims/clone.js` -> `src/shims/platform.js` -> `src/shims/clone.js`
- `src/shims/clone.js` -> `src/shims/platform.js` -> `src/shims/clone.js`
- `src/shims/clone.js` -> `src/shims/platform.js` -> `src/shims/clone.js`

## Layer Violations

- `gui/bui_pagemenu.c` (presentation) -> `include/data_url.h` (data_access): presentation must not import data_access
- `include/http_cache.h` (presentation) -> `include/local_store.h` (data_access): presentation must not import data_access
- `include/page_view.h` (presentation) -> `include/data_refs.h` (data_access): presentation must not import data_access
- `src/ext_action.c` (presentation) -> `include/data_url.h` (data_access): presentation must not import data_access
- `src/http_cache.c` (presentation) -> `include/disk_store.h` (data_access): presentation must not import data_access
- `src/render_doc.c` (presentation) -> `include/data_url.h` (data_access): presentation must not import data_access
- `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access): presentation must not import data_access
- `tests/test_about_page.c` (testing) -> `include/about_page.h` (presentation): testing must not import presentation
- `tests/test_bookmark_page.c` (testing) -> `include/bookmark_page.h` (presentation): testing must not import presentation
- `tests/test_box_tree.c` (testing) -> `include/page_view.h` (presentation): testing must not import presentation

## Dataflow Issues (INFERRED, review each lead)

- `fuzz/fuzz_browser.c:57` `flip` [UNCHECKED_ALLOC] `o`: Result of allocator stored in `o` is never checked against NULL.
- `fuzz/fuzz_fb_cmdline.c:26` `LLVMFuzzerTestOneInput` [UNCHECKED_ALLOC] `cut`: Result of allocator stored in `cut` is never checked against NULL.
- `fuzz/fuzz_fb_cmdline.c:26` `LLVMFuzzerTestOneInput` [UNCHECKED_ALLOC] `t`: Result of allocator stored in `t` is never checked against NULL.
- `fuzz/fuzz_motion.c:45` `shorthand` [DEAD_STORE] `n`: `n` assigned at line 45 but never read afterwards.
- `fuzz/fuzz_text_codec.c:30` `LLVMFuzzerTestOneInput` [DEAD_STORE] `enc`: `enc` assigned at line 30 but never read afterwards.
- `gui/bui_action.c:42` `from_rgba` [DEAD_STORE] `row`: `row` assigned at line 42 but never read afterwards.
- `gui/bui_border.c:120` `paint_box_borders` [DEAD_STORE] `bw`: `bw` assigned at line 120 but never read afterwards.
- `gui/bui_border.c:138` `paint_box_borders` [DEAD_STORE] `on`: `on` assigned at line 138 but never read afterwards.
- `gui/bui_border.c:187` `cairo_set_dash` [DEAD_STORE] `on`: `on` assigned at line 187 but never read afterwards.
- `gui/bui_boxes.c:119` `two` [DEAD_STORE] `h`: `h` assigned at line 119 but never read afterwards.
