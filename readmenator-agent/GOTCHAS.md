# Gotchas

## God Nodes (high connectivity)

These files have the most connections. Changes here have high blast radius.

- `gui/bui_window.h` (score: 200.70, imported by 1 files)
- `gui/bui_shared.h` (score: 174.80, imported by 50 files)
- `src/tab_internal.h` (score: 134.30, imported by 9 files)
- `include/css.h` (score: 125.70, imported by 50 files)
- `include/js_sandbox.h` (score: 102.20, imported by 49 files)
- `src/page_view_internal.h` (score: 86.90, imported by 14 files)
- `src/js_native_internal.h` (score: 80.30, imported by 40 files)
- `src/freedom.c` (score: 73.30)
- `src/css_internal.h` (score: 71.90, imported by 9 files)
- `src/js_dom.c` (score: 68.20)

## Blast Radius (change impact)

Editing these files can break the listed number of dependents. Run their tests after any change.

- `include/json_lite.h` -- 19 direct, 94 total dependents
- `include/mse_store.h` -- 4 direct, 91 total dependents
- `include/box_style.h` -- 12 direct, 89 total dependents
- `include/mse_wire.h` -- 6 direct, 88 total dependents
- `include/req_meta.h` -- 13 direct, 86 total dependents
- `include/scroll_req.h` -- 8 direct, 86 total dependents
- `include/input_queue.h` -- 4 direct, 84 total dependents
- `include/css_color.h` -- 16 direct, 82 total dependents
- `include/box_tree.h` -- 6 direct, 81 total dependents
- `include/anti_fp.h` -- 8 direct, 80 total dependents

## Hotspots (complexity + centrality)

- `src/shims/svg_dom.js` -- complexity: 0.1, centrality: 1.0, combined: 0.7
- `src/shims/platform.js` -- complexity: 0.1, centrality: 0.7, combined: 0.5
- `gui/bui_shared.h` -- complexity: 1.0, centrality: 0.1, combined: 0.5
- `src/shims/waapi.js` -- complexity: 0.1, centrality: 0.7, combined: 0.4
- `gui/bui_window.h` -- complexity: 0.1, centrality: 0.5, combined: 0.3
- `src/shims/tracks.js` -- complexity: 0.1, centrality: 0.5, combined: 0.3
- `src/shims/xpath.js` -- complexity: 0.0, centrality: 0.4, combined: 0.3
- `src/shims/top_layer.js` -- complexity: 0.0, centrality: 0.4, combined: 0.3
- `src/tab_internal.h` -- complexity: 0.2, centrality: 0.3, combined: 0.2
- `src/page_view_internal.h` -- complexity: 0.4, centrality: 0.1, combined: 0.2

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
- `tests/test_box_tree.c` (testing) -> `include/page_view.h` (presentation): testing must not import presentation
- `tests/test_chrome_layout.c` (testing) -> `include/chrome_layout.h` (presentation): testing must not import presentation

## Dataflow Issues (INFERRED, review each lead)

- `fuzz/fuzz_fb_cmdline.c:7` `LLVMFuzzerTestOneInput` [UNCHECKED_ALLOC] `cut`: Result of allocator stored in `cut` is never checked against NULL.
- `fuzz/fuzz_fb_cmdline.c:7` `LLVMFuzzerTestOneInput` [UNCHECKED_ALLOC] `t`: Result of allocator stored in `t` is never checked against NULL.
- `fuzz/fuzz_motion.c:45` `shorthand` [DEAD_STORE] `n`: `n` assigned at line 45 but never read afterwards.
- `fuzz/fuzz_text_codec.c:30` `LLVMFuzzerTestOneInput` [DEAD_STORE] `enc`: `enc` assigned at line 30 but never read afterwards.
- `gui/bui_action.c:42` `from_rgba` [DEAD_STORE] `row`: `row` assigned at line 42 but never read afterwards.
- `gui/bui_border.c:120` `paint_box_borders` [DEAD_STORE] `bw`: `bw` assigned at line 120 but never read afterwards.
- `gui/bui_border.c:138` `paint_box_borders` [DEAD_STORE] `on`: `on` assigned at line 138 but never read afterwards.
- `gui/bui_border.c:187` `cairo_set_dash` [DEAD_STORE] `on`: `on` assigned at line 187 but never read afterwards.
- `gui/bui_boxes.c:112` `two` [DEAD_STORE] `h`: `h` assigned at line 112 but never read afterwards.
- `gui/bui_boxes.c:99` `two` [DEAD_STORE] `capped`: `capped` assigned at line 99 but never read afterwards.
