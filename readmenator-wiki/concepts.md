# Concepts

Second-brain semantic layer: nouns map atomically to file sets (EXTRACTED); verbs aggregate structural edges (INFERRED).

| Concept | Files | Mentions | Top Files |
|---------|-------|----------|-----------|
| `one` | 317 | 1026 | `fuzz/fuzz_anchor.c`, `fuzz/fuzz_app_menu.c`, `fuzz/fuzz_box_blur.c`, `fuzz/fuzz_box_hit.c`, `fuzz/fuzz_box_tree.c` |
| `null` | 302 | 1864 | `fuzz/fuzz_css_import.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_container.c`, `gui/bui_control.c` |
| `spec` | 276 | 559 | `fuzz/fuzz_anchor.c`, `fuzz/fuzz_app_menu.c`, `fuzz/fuzz_box_blur.c`, `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_chrome_layout.c` |
| `max` | 245 | 1161 | `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_browser.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_media_convert.c`, `gui/browser_ui.c` |
| `when` | 245 | 816 | `fuzz/fuzz_box_tree.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_boxes.c`, `gui/bui_chrome.c` |
| `not` | 242 | 913 | `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_docflow.c` |
| `size` | 238 | 1267 | `fuzz/fuzz_box_blur.c`, `fuzz/fuzz_js_geom.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c` |
| `out` | 237 | 1014 | `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_css_import.c`, `fuzz/fuzz_group_index.c`, `fuzz/fuzz_image_decode.c`, `gui/browser_ui.c` |
| `int` | 233 | 1945 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c`, `gui/bui_control.c`, `gui/bui_events.c` |
| `include` | 228 | 486 | `fuzz/fuzz_fb_cmdline.c`, `fuzz/fuzz_js_geom.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_control.c` |
| `const` | 226 | 1192 | `fuzz/fuzz_js_geom.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c`, `gui/bui_control.c` |
| `its` | 225 | 1076 | `fuzz/fuzz_box_tree.c`, `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_chrome.c`, `gui/bui_clamp.c` |
| `freedom` | 212 | 307 | `app.py`, `gui/browser_ui_internal.h`, `gui/bui_events.c`, `gui/bui_export.c`, `gui/bui_frame.c` |
| `free` | 205 | 806 | `app.py`, `fuzz/fuzz_browser.c`, `fuzz/fuzz_image_decode.c`, `gui/bui_boxes.c`, `gui/bui_events.c` |
| `never` | 195 | 501 | `fuzz.sh`, `fuzz/fuzz_box_tree.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_boxes.c` |
| `returns` | 192 | 430 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_events.c` |
| `char` | 187 | 889 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_fetch.c` |
| `only` | 187 | 530 | `gui/browser_ui.c`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_docflow.c`, `gui/bui_export.c` |
| `every` | 187 | 496 | `fuzz/fuzz_image_decode.c`, `fuzz/fuzz_js_sandbox.c`, `fuzz/fuzz_wasm.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h` |
| `text` | 186 | 1054 | `fuzz/fuzz_css_import.c`, `fuzz/fuzz_find_text.c`, `fuzz/fuzz_hls.c`, `fuzz/fuzz_link_preview.c`, `fuzz/fuzz_net_guard.c` |
| `void` | 185 | 999 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c`, `gui/bui_control.c`, `gui/bui_events.c` |
| `static` | 183 | 583 | `gui/browser_ui.c`, `gui/bui_chrome.c`, `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_export.c` |
| `page` | 181 | 928 | `fuzz.sh`, `fuzz/fuzz_chrome_layout.c`, `fuzz/fuzz_page_view.c`, `fuzz/fuzz_settings_page.c`, `fuzz/fuzz_webcrypto.c` |
| `css` | 175 | 2445 | `fuzz/fuzz_css.c`, `fuzz/fuzz_css_counter.c`, `fuzz/fuzz_css_import.c`, `fuzz/fuzz_css_nest.c`, `gui/browser_ui.c` |
| `return` | 171 | 1357 | `fuzz/fuzz_css_import.c`, `gui/browser_ui.c`, `gui/bui_chrome.c`, `gui/bui_control.c`, `gui/bui_events.c` |
| `url` | 158 | 887 | `fuzz/fuzz_anchor.c`, `fuzz/fuzz_chrome_layout.c`, `fuzz/fuzz_data_url.c`, `fuzz/fuzz_site_panel.c`, `fuzz/fuzz_url.c` |
| `len` | 154 | 706 | `gui/browser_ui_internal.h`, `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_fetch.c`, `gui/bui_frame.c` |
| `set` | 152 | 724 | `fuzz/fuzz_style_set.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_border.c`, `gui/bui_chrome.c` |
| `source` | 151 | 266 | `docker_run.sh`, `fuzz.sh`, `fuzz/fuzz_browser.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h` |
| `name` | 150 | 518 | `gui/browser_ui.c`, `gui/bui_export.c`, `gui/bui_keys.c`, `gui/bui_load.c`, `gui/ui_render.c` |
| `bytes` | 147 | 419 | `fuzz/fuzz_js_geom.c`, `fuzz/fuzz_wasm.c`, `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_export.c` |
| `first` | 145 | 348 | `gui/bui_boxes.c`, `gui/bui_clamp.c`, `gui/bui_control.c`, `gui/bui_docflow.c`, `gui/bui_events.c` |
| `per` | 141 | 290 | `fuzz/fuzz_group_index.c`, `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_events.c`, `gui/bui_export.c` |
| `input` | 140 | 343 | `app.py`, `fuzz/fuzz_anchor.c`, `fuzz/fuzz_app_menu.c`, `fuzz/fuzz_box_blur.c`, `fuzz/fuzz_box_hit.c` |
| `empty` | 139 | 332 | `gui/browser_ui_internal.h`, `gui/bui_freebug.c`, `gui/bui_items.c`, `gui/bui_layout.h`, `gui/bui_load.c` |
| `none` | 133 | 504 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_export.c` |
| `cap` | 133 | 350 | `fuzz/fuzz_text_shape.c`, `fuzz/fuzz_wasm.c`, `gui/bui_hit.c`, `gui/bui_items.c`, `gui/bui_load.c` |
| `count` | 132 | 336 | `fuzz/fuzz_style_set.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c`, `gui/bui_docflow.c`, `gui/bui_export.c` |
| `same` | 131 | 350 | `fuzz/fuzz_wasm.c`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_export.c` |
| `value` | 130 | 468 | `fuzz/fuzz_req_meta.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_control.c`, `gui/bui_freebug.c` |
| `own` | 125 | 413 | `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_fetch.c` |
| `closed` | 123 | 247 | `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_load.c`, `gui/bui_nav.c`, `gui/bui_shared.h` |
| `line` | 120 | 549 | `fuzz/fuzz_box_blur.c`, `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_chrome.c`, `gui/bui_clamp.c` |
| `state` | 120 | 537 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_boxes.c`, `gui/bui_events.c`, `gui/bui_export.c` |
| `non` | 120 | 266 | `fuzz/fuzz_box_tree.c`, `gui/browser_ui.c`, `gui/bui_control.c`, `gui/bui_events.c`, `gui/bui_hit.c` |
| `caller` | 118 | 234 | `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_control.c`, `gui/bui_docflow.c`, `gui/bui_export.c` |
| `then` | 118 | 229 | `fuzz/fuzz_image_decode.c`, `fuzz/fuzz_wasm.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_boxes.c` |
| `any` | 116 | 204 | `fuzz/fuzz_box_tree.c`, `gui/browser_ui.c`, `gui/bui_boxes.c`, `gui/bui_export.c`, `gui/bui_fetch.c` |
| `define` | 114 | 404 | `fuzz/fuzz_browser.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_chrome.c`, `gui/bui_control.c` |
| `must` | 114 | 251 | `fuzz/fuzz_js_geom.c`, `fuzz/fuzz_style_set.c`, `gui/browser_ui.c`, `gui/bui_chrome.c`, `gui/bui_container.c` |

## Verb Edges

| Source | Verb | Target | Strength |
|--------|------|--------|----------|
| `one` | `depends_on` | `freedom` | 1.00 |
| `null` | `depends_on` | `freedom` | 0.99 |
| `one` | `depends_on` | `include` | 0.93 |
| `null` | `depends_on` | `include` | 0.91 |
| `not` | `depends_on` | `freedom` | 0.89 |
| `spec` | `depends_on` | `freedom` | 0.87 |
| `max` | `depends_on` | `freedom` | 0.82 |
| `not` | `depends_on` | `include` | 0.82 |
| `its` | `depends_on` | `freedom` | 0.81 |
| `spec` | `depends_on` | `include` | 0.81 |
| `when` | `depends_on` | `freedom` | 0.81 |
| `one` | `depends_on` | `max` | 0.80 |
| `css` | `depends_on` | `freedom` | 0.79 |
| `text` | `depends_on` | `freedom` | 0.78 |
| `int` | `depends_on` | `freedom` | 0.77 |
| `max` | `depends_on` | `include` | 0.77 |
| `never` | `depends_on` | `freedom` | 0.77 |
| `null` | `depends_on` | `max` | 0.76 |
| `one` | `depends_on` | `null` | 0.76 |
| `page` | `depends_on` | `freedom` | 0.76 |
| `size` | `depends_on` | `freedom` | 0.76 |
| `its` | `depends_on` | `include` | 0.74 |
| `text` | `depends_on` | `include` | 0.73 |
| `when` | `depends_on` | `include` | 0.73 |
| `css` | `depends_on` | `include` | 0.72 |
| `free` | `depends_on` | `freedom` | 0.72 |
| `int` | `depends_on` | `include` | 0.71 |
| `never` | `depends_on` | `include` | 0.71 |
| `set` | `depends_on` | `freedom` | 0.70 |
| `size` | `depends_on` | `include` | 0.70 |
| `page` | `depends_on` | `include` | 0.69 |
| `spec` | `depends_on` | `max` | 0.69 |
| `url` | `depends_on` | `freedom` | 0.69 |
| `one` | `depends_on` | `when` | 0.68 |
| `free` | `depends_on` | `include` | 0.67 |
| `not` | `depends_on` | `max` | 0.67 |
| `const` | `depends_on` | `freedom` | 0.66 |
| `not` | `depends_on` | `null` | 0.65 |
| `spec` | `depends_on` | `null` | 0.65 |
| `url` | `depends_on` | `include` | 0.65 |
| `its` | `depends_on` | `max` | 0.64 |
| `null` | `depends_on` | `when` | 0.64 |
| `set` | `depends_on` | `include` | 0.64 |
| `its` | `depends_on` | `null` | 0.63 |
| `null` | `depends_on` | `one` | 0.63 |
| `char` | `depends_on` | `freedom` | 0.62 |
| `every` | `depends_on` | `freedom` | 0.62 |
| `return` | `depends_on` | `freedom` | 0.62 |
| `source` | `depends_on` | `freedom` | 0.62 |
| `static` | `depends_on` | `freedom` | 0.62 |

## Dialectic Prompts

- Thesis: `any` centralizes 116 files; Antithesis: `caller` pulls 118 files with 56 shared (Jaccard 0.31); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 116 files; Antithesis: `every` pulls 187 files with 73 shared (Jaccard 0.32); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 116 files; Antithesis: `first` pulls 145 files with 62 shared (Jaccard 0.31); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 116 files; Antithesis: `its` pulls 225 files with 85 shared (Jaccard 0.33); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 116 files; Antithesis: `never` pulls 195 files with 77 shared (Jaccard 0.33); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 116 files; Antithesis: `not` pulls 242 files with 86 shared (Jaccard 0.32); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 116 files; Antithesis: `only` pulls 187 files with 79 shared (Jaccard 0.35); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 116 files; Antithesis: `own` pulls 125 files with 58 shared (Jaccard 0.32); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 116 files; Antithesis: `per` pulls 141 files with 68 shared (Jaccard 0.36); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `any` centralizes 116 files; Antithesis: `same` pulls 131 files with 61 shared (Jaccard 0.33); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
