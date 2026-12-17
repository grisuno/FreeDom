# Concepts

Second-brain semantic layer: nouns map atomically to file sets (EXTRACTED); verbs aggregate structural edges (INFERRED).

| Concept | Files | Mentions | Top Files |
|---------|-------|----------|-----------|
| `one` | 324 | 1044 | `fuzz/fuzz_anchor.c`, `fuzz/fuzz_app_menu.c`, `fuzz/fuzz_box_blur.c`, `fuzz/fuzz_box_hit.c`, `fuzz/fuzz_box_tree.c` |
| `null` | 313 | 1929 | `fuzz/fuzz_css_import.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_container.c`, `gui/bui_control.c` |
| `spec` | 282 | 573 | `fuzz/fuzz_anchor.c`, `fuzz/fuzz_app_menu.c`, `fuzz/fuzz_box_blur.c`, `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_chrome_layout.c` |
| `max` | 251 | 1197 | `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_browser.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_media_convert.c`, `gui/browser_ui.c` |
| `when` | 251 | 845 | `fuzz/fuzz_box_tree.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_boxes.c`, `gui/bui_chrome.c` |
| `size` | 248 | 1323 | `fuzz/fuzz_box_blur.c`, `fuzz/fuzz_js_geom.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c` |
| `not` | 246 | 929 | `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_docflow.c` |
| `out` | 240 | 1021 | `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_css_import.c`, `fuzz/fuzz_group_index.c`, `fuzz/fuzz_image_decode.c`, `gui/browser_ui.c` |
| `int` | 239 | 1994 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c`, `gui/bui_control.c`, `gui/bui_events.c` |
| `include` | 235 | 502 | `fuzz/fuzz_fb_cmdline.c`, `fuzz/fuzz_js_geom.c`, `fuzz/fuzz_webext.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h` |
| `const` | 234 | 1263 | `fuzz/fuzz_js_geom.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c`, `gui/bui_control.c` |
| `its` | 230 | 1095 | `fuzz/fuzz_box_tree.c`, `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_chrome.c`, `gui/bui_clamp.c` |
| `freedom` | 217 | 312 | `app.py`, `gui/browser_ui_internal.h`, `gui/bui_events.c`, `gui/bui_export.c`, `gui/bui_frame.c` |
| `free` | 214 | 829 | `app.py`, `fuzz/fuzz_browser.c`, `fuzz/fuzz_image_decode.c`, `gui/bui_boxes.c`, `gui/bui_events.c` |
| `never` | 197 | 509 | `fuzz.sh`, `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_webext.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h` |
| `char` | 194 | 922 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_fetch.c` |
| `returns` | 194 | 437 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_events.c` |
| `every` | 191 | 504 | `fuzz/fuzz_image_decode.c`, `fuzz/fuzz_js_sandbox.c`, `fuzz/fuzz_wasm.c`, `fuzz/fuzz_webext.c`, `gui/browser_ui.c` |
| `text` | 190 | 1071 | `fuzz/fuzz_css_import.c`, `fuzz/fuzz_find_text.c`, `fuzz/fuzz_hls.c`, `fuzz/fuzz_link_preview.c`, `fuzz/fuzz_net_guard.c` |
| `only` | 189 | 537 | `gui/browser_ui.c`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_docflow.c`, `gui/bui_export.c` |
| `void` | 187 | 1011 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c`, `gui/bui_control.c`, `gui/bui_events.c` |
| `static` | 187 | 590 | `gui/browser_ui.c`, `gui/bui_chrome.c`, `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_export.c` |
| `page` | 182 | 935 | `fuzz.sh`, `fuzz/fuzz_chrome_layout.c`, `fuzz/fuzz_page_view.c`, `fuzz/fuzz_settings_page.c`, `fuzz/fuzz_webcrypto.c` |
| `css` | 178 | 2457 | `fuzz/fuzz_css.c`, `fuzz/fuzz_css_counter.c`, `fuzz/fuzz_css_import.c`, `fuzz/fuzz_css_nest.c`, `gui/browser_ui.c` |
| `return` | 175 | 1372 | `fuzz/fuzz_css_import.c`, `gui/browser_ui.c`, `gui/bui_chrome.c`, `gui/bui_control.c`, `gui/bui_events.c` |
| `url` | 162 | 907 | `fuzz/fuzz_anchor.c`, `fuzz/fuzz_chrome_layout.c`, `fuzz/fuzz_data_url.c`, `fuzz/fuzz_site_panel.c`, `fuzz/fuzz_url.c` |
| `len` | 162 | 750 | `gui/browser_ui_internal.h`, `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_fetch.c`, `gui/bui_frame.c` |
| `name` | 156 | 541 | `gui/browser_ui.c`, `gui/bui_export.c`, `gui/bui_keys.c`, `gui/bui_load.c`, `gui/ui_render.c` |
| `source` | 153 | 268 | `docker_run.sh`, `fuzz.sh`, `fuzz/fuzz_browser.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h` |
| `set` | 152 | 729 | `fuzz/fuzz_style_set.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_border.c`, `gui/bui_chrome.c` |
| `bytes` | 151 | 426 | `fuzz/fuzz_js_geom.c`, `fuzz/fuzz_wasm.c`, `fuzz/fuzz_webext.c`, `gui/bui_control.c`, `gui/bui_events.c` |
| `first` | 146 | 351 | `gui/bui_boxes.c`, `gui/bui_clamp.c`, `gui/bui_control.c`, `gui/bui_docflow.c`, `gui/bui_events.c` |
| `input` | 143 | 347 | `app.py`, `fuzz/fuzz_anchor.c`, `fuzz/fuzz_app_menu.c`, `fuzz/fuzz_box_blur.c`, `fuzz/fuzz_box_hit.c` |
| `per` | 142 | 291 | `fuzz/fuzz_group_index.c`, `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_events.c`, `gui/bui_export.c` |
| `empty` | 141 | 338 | `gui/browser_ui_internal.h`, `gui/bui_freebug.c`, `gui/bui_items.c`, `gui/bui_layout.h`, `gui/bui_load.c` |
| `count` | 140 | 347 | `fuzz/fuzz_style_set.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c`, `gui/bui_docflow.c`, `gui/bui_export.c` |
| `cap` | 136 | 354 | `fuzz/fuzz_text_shape.c`, `fuzz/fuzz_wasm.c`, `gui/bui_hit.c`, `gui/bui_items.c`, `gui/bui_load.c` |
| `none` | 134 | 513 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_export.c` |
| `value` | 132 | 490 | `fuzz/fuzz_req_meta.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_control.c`, `gui/bui_freebug.c` |
| `same` | 132 | 351 | `fuzz/fuzz_wasm.c`, `fuzz/fuzz_webext.c`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_events.c` |
| `own` | 126 | 415 | `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_fetch.c` |
| `closed` | 123 | 247 | `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_load.c`, `gui/bui_nav.c`, `gui/bui_shared.h` |
| `non` | 122 | 268 | `fuzz/fuzz_box_tree.c`, `gui/browser_ui.c`, `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_hit.c` |
| `line` | 121 | 551 | `fuzz/fuzz_box_blur.c`, `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_chrome.c`, `gui/bui_clamp.c` |
| `state` | 120 | 539 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_boxes.c`, `gui/bui_events.c`, `gui/bui_export.c` |
| `any` | 120 | 213 | `fuzz/fuzz_box_tree.c`, `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_export.c`, `gui/bui_fetch.c` |
| `caller` | 118 | 236 | `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_control.c`, `gui/bui_docflow.c`, `gui/bui_export.c` |
| `define` | 117 | 419 | `fuzz/fuzz_browser.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c`, `gui/bui_control.c` |
| `then` | 117 | 229 | `fuzz/fuzz_image_decode.c`, `fuzz/fuzz_wasm.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_boxes.c` |
| `must` | 116 | 254 | `fuzz/fuzz_js_geom.c`, `fuzz/fuzz_style_set.c`, `fuzz/fuzz_webext.c`, `gui/browser_ui.c`, `gui/bui_chrome.c` |

## Verb Edges

| Source | Verb | Target | Strength |
|--------|------|--------|----------|
| `null` | `depends_on` | `freedom` | 1.00 |
| `one` | `depends_on` | `freedom` | 1.00 |
| `one` | `depends_on` | `include` | 0.93 |
| `null` | `depends_on` | `include` | 0.92 |
| `not` | `depends_on` | `freedom` | 0.88 |
| `spec` | `depends_on` | `freedom` | 0.87 |
| `size` | `depends_on` | `freedom` | 0.83 |
| `max` | `depends_on` | `freedom` | 0.82 |
| `its` | `depends_on` | `freedom` | 0.81 |
| `not` | `depends_on` | `include` | 0.81 |
| `spec` | `depends_on` | `include` | 0.81 |
| `when` | `depends_on` | `freedom` | 0.81 |
| `one` | `depends_on` | `max` | 0.80 |
| `css` | `depends_on` | `freedom` | 0.78 |
| `max` | `depends_on` | `include` | 0.78 |
| `text` | `depends_on` | `freedom` | 0.78 |
| `int` | `depends_on` | `freedom` | 0.77 |
| `null` | `depends_on` | `max` | 0.77 |
| `size` | `depends_on` | `include` | 0.77 |
| `never` | `depends_on` | `freedom` | 0.76 |
| `one` | `depends_on` | `null` | 0.76 |
| `page` | `depends_on` | `freedom` | 0.75 |
| `its` | `depends_on` | `include` | 0.74 |
| `free` | `depends_on` | `freedom` | 0.73 |
| `text` | `depends_on` | `include` | 0.73 |
| `when` | `depends_on` | `include` | 0.73 |
| `css` | `depends_on` | `include` | 0.72 |
| `int` | `depends_on` | `include` | 0.71 |
| `never` | `depends_on` | `include` | 0.71 |
| `set` | `depends_on` | `freedom` | 0.69 |
| `spec` | `depends_on` | `max` | 0.69 |
| `url` | `depends_on` | `freedom` | 0.69 |
| `free` | `depends_on` | `include` | 0.68 |
| `one` | `depends_on` | `when` | 0.68 |
| `page` | `depends_on` | `include` | 0.68 |
| `const` | `depends_on` | `freedom` | 0.67 |
| `not` | `depends_on` | `max` | 0.66 |
| `null` | `depends_on` | `when` | 0.66 |
| `not` | `depends_on` | `null` | 0.65 |
| `size` | `depends_on` | `max` | 0.65 |
| `spec` | `depends_on` | `null` | 0.65 |
| `url` | `depends_on` | `include` | 0.65 |
| `null` | `depends_on` | `one` | 0.64 |
| `set` | `depends_on` | `include` | 0.64 |
| `its` | `depends_on` | `max` | 0.63 |
| `its` | `depends_on` | `null` | 0.63 |
| `source` | `depends_on` | `freedom` | 0.63 |
| `static` | `depends_on` | `freedom` | 0.63 |
| `char` | `depends_on` | `freedom` | 0.62 |
| `every` | `depends_on` | `freedom` | 0.62 |

## Dialectic Prompts

- Thesis: `any` centralizes 120 files; Antithesis: `caller` pulls 118 files with 56 shared (Jaccard 0.31); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 120 files; Antithesis: `every` pulls 191 files with 75 shared (Jaccard 0.32); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 120 files; Antithesis: `first` pulls 146 files with 62 shared (Jaccard 0.30); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 120 files; Antithesis: `its` pulls 230 files with 88 shared (Jaccard 0.34); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 120 files; Antithesis: `never` pulls 197 files with 77 shared (Jaccard 0.32); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 120 files; Antithesis: `not` pulls 246 files with 88 shared (Jaccard 0.32); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 120 files; Antithesis: `only` pulls 189 files with 80 shared (Jaccard 0.35); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 120 files; Antithesis: `own` pulls 126 files with 58 shared (Jaccard 0.31); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 120 files; Antithesis: `per` pulls 142 files with 68 shared (Jaccard 0.35); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 120 files; Antithesis: `same` pulls 132 files with 61 shared (Jaccard 0.32); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
