# Concepts

Second-brain semantic layer: nouns map atomically to file sets (EXTRACTED); verbs aggregate structural edges (INFERRED).

| Concept | Files | Mentions | Top Files |
|---------|-------|----------|-----------|
| `one` | 528 | 1877 | `fuzz/fuzz_anchor.c`, `fuzz/fuzz_app_menu.c`, `fuzz/fuzz_blur_cache.c`, `fuzz/fuzz_bookmark_io.c`, `fuzz/fuzz_box_blur.c` |
| `null` | 494 | 3485 | `fuzz/fuzz_bookmark_io.c`, `fuzz/fuzz_css_import.c`, `fuzz/fuzz_ext_msg.c`, `fuzz/fuzz_ext_prompt.c`, `fuzz/fuzz_js_dom.c` |
| `spec` | 455 | 1069 | `fuzz/fuzz_anchor.c`, `fuzz/fuzz_app_menu.c`, `fuzz/fuzz_blur_cache.c`, `fuzz/fuzz_bookmark_io.c`, `fuzz/fuzz_border_collapse.c` |
| `int` | 452 | 4880 | `fuzz/fuzz_dnr.c`, `fuzz/fuzz_ext_msg.c`, `fuzz/fuzz_text_select.c`, `fuzz/fuzz_webcrypto.c`, `gui/browser_ui.c` |
| `const` | 435 | 3996 | `fuzz/fuzz_ext_prompt.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_geom.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h` |
| `size` | 431 | 2790 | `fuzz/fuzz_box_blur.c`, `fuzz/fuzz_ext_msg.c`, `fuzz/fuzz_ext_prompt.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_geom.c` |
| `its` | 409 | 2190 | `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_fb_cmdline.c`, `fuzz/fuzz_textfield.c`, `fuzz/fuzz_webcrypto.c`, `gui/browser_ui.c` |
| `max` | 390 | 2091 | `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_browser.c`, `fuzz/fuzz_ext_menu.c`, `fuzz/fuzz_grid_tracks.c`, `fuzz/fuzz_js_dom.c` |
| `not` | 385 | 1464 | `fuzz/fuzz_grid_tracks.c`, `gui/browser_ui.c`, `gui/bui_action.c`, `gui/bui_addons.c`, `gui/bui_bfc.c` |
| `when` | 376 | 1491 | `fuzz/fuzz_box_tree.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_addons.c`, `gui/bui_bookmarks.c` |
| `include` | 376 | 936 | `fuzz/fuzz_dnr.c`, `fuzz/fuzz_ext_msg.c`, `fuzz/fuzz_fb_cmdline.c`, `fuzz/fuzz_js_geom.c`, `fuzz/fuzz_text_select.c` |
| `out` | 374 | 1818 | `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_css_import.c`, `fuzz/fuzz_group_index.c`, `fuzz/fuzz_image_decode.c`, `gui/browser_ui.c` |
| `char` | 346 | 2418 | `fuzz/fuzz_dnr.c`, `fuzz/fuzz_ext_install.c`, `fuzz/fuzz_ext_prompt.c`, `fuzz/fuzz_text_select.c`, `gui/browser_ui_internal.h` |
| `void` | 334 | 2459 | `fuzz/fuzz_ext_msg.c`, `fuzz/fuzz_ext_prompt.c`, `fuzz/fuzz_js_dom.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h` |
| `static` | 334 | 1161 | `fuzz/fuzz_dnr.c`, `fuzz/fuzz_ext_msg.c`, `fuzz/fuzz_ext_prompt.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_text_select.c` |
| `return` | 331 | 2963 | `fuzz/fuzz_css_import.c`, `fuzz/fuzz_dnr.c`, `fuzz/fuzz_ext_msg.c`, `fuzz/fuzz_ext_prompt.c`, `fuzz/fuzz_js_dom.c` |
| `free` | 330 | 1514 | `app.py`, `fuzz/fuzz_bookmark_io.c`, `fuzz/fuzz_browser.c`, `fuzz/fuzz_image_decode.c`, `gui/bui_action.c` |
| `text` | 319 | 1945 | `fuzz/fuzz_bookmark_io.c`, `fuzz/fuzz_canvas_text.c`, `fuzz/fuzz_clip_shape.c`, `fuzz/fuzz_css_import.c`, `fuzz/fuzz_data_refs.c` |
| `freedom` | 313 | 483 | `app.py`, `fuzz/lexbor_quarantine.h`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_addons.c` |
| `page` | 305 | 1889 | `fuzz.sh`, `fuzz/fuzz_chrome_layout.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_page_view.c`, `fuzz/fuzz_settings_page.c` |
| `every` | 280 | 725 | `fuzz/fuzz_blur_cache.c`, `fuzz/fuzz_data_refs.c`, `fuzz/fuzz_ext_inject.c`, `fuzz/fuzz_grid_tracks.c`, `fuzz/fuzz_image_decode.c` |
| `only` | 276 | 759 | `fuzz/fuzz_line_break.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_addons.c`, `gui/bui_bfc.c` |
| `what` | 271 | 708 | `fuzz/fuzz_dbg_core.c`, `fuzz/fuzz_req_meta.c`, `fuzz/fuzz_text_select.c`, `fuzz/fuzz_textfield.c`, `fuzz/fuzz_webcrypto.c` |
| `never` | 263 | 660 | `fuzz.sh`, `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_csp.c`, `fuzz/fuzz_ext_prompt.c`, `fuzz/fuzz_frame_policy.c` |
| `name` | 253 | 997 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_addons.c`, `gui/bui_bfc.c`, `gui/bui_bookmarks.c` |
| `set` | 248 | 1304 | `fuzz/fuzz_style_set.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_action.c`, `gui/bui_addons.c` |
| `len` | 246 | 1285 | `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_webcrypto.c`, `gui/browser_ui_internal.h`, `gui/bui_addons.c`, `gui/bui_events.c` |
| `url` | 244 | 1617 | `fuzz/fuzz_anchor.c`, `fuzz/fuzz_chrome_layout.c`, `fuzz/fuzz_data_url.c`, `fuzz/fuzz_site_panel.c`, `fuzz/fuzz_url.c` |
| `source` | 234 | 445 | `docker_run.sh`, `fuzz.sh`, `fuzz/fuzz_browser.c`, `fuzz/fuzz_ext_install.c`, `fuzz/fuzz_resource_gate.c` |
| `none` | 231 | 893 | `fuzz/fuzz_frame_policy.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_addons.c`, `gui/bui_bookmarks.c` |
| `own` | 230 | 788 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_bfc.c`, `gui/bui_boxes.c`, `gui/bui_chrome.c` |
| `css` | 229 | 3322 | `fuzz/fuzz_css.c`, `fuzz/fuzz_css_counter.c`, `fuzz/fuzz_css_import.c`, `fuzz/fuzz_css_nest.c`, `fuzz/fuzz_fb_cmdline.c` |
| `returns` | 228 | 564 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_boxes.c`, `gui/bui_container.c`, `gui/bui_events.c` |
| `bytes` | 221 | 682 | `fuzz/fuzz_js_geom.c`, `fuzz/fuzz_text_select.c`, `fuzz/fuzz_view_wire.c`, `fuzz/fuzz_wasm.c`, `fuzz/fuzz_webext.c` |
| `first` | 217 | 600 | `gui/browser_ui.c`, `gui/bui_action.c`, `gui/bui_addons.c`, `gui/bui_boxes.c`, `gui/bui_chrome.c` |
| `nothing` | 211 | 428 | `fuzz/fuzz_dbg_core.c`, `fuzz/fuzz_ext_prompt.c`, `gui/browser_ui.c`, `gui/bui_addons.c`, `gui/bui_bfc.c` |
| `input` | 210 | 538 | `app.py`, `fuzz/fuzz_anchor.c`, `fuzz/fuzz_app_menu.c`, `fuzz/fuzz_blur_cache.c`, `fuzz/fuzz_bookmark_io.c` |
| `define` | 207 | 861 | `fuzz/fuzz_browser.c`, `fuzz/fuzz_ext_action.c`, `fuzz/fuzz_text_select.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h` |
| `cap` | 206 | 628 | `fuzz/fuzz_text_select.c`, `fuzz/fuzz_text_shape.c`, `fuzz/fuzz_wasm.c`, `gui/bui_addons.c`, `gui/bui_boxes.c` |
| `new` | 201 | 601 | `fuzz/fuzz_bookmark_io.c`, `fuzz/fuzz_nav_token.c`, `gui/browser_ui.c`, `gui/bui_addons.c`, `gui/bui_boxes.c` |
| `over` | 200 | 393 | `fuzz.sh`, `fuzz/fuzz_data_refs.c`, `fuzz/fuzz_ext_prompt.c`, `fuzz/fuzz_req_meta.c`, `fuzz/fuzz_sel_syntax.c` |
| `same` | 199 | 530 | `fuzz/fuzz_bookmark_io.c`, `fuzz/fuzz_data_refs.c`, `fuzz/fuzz_dbg_core.c`, `fuzz/fuzz_ext_menu.c`, `fuzz/fuzz_ext_prompt.c` |
| `else` | 196 | 419 | `fuzz/fuzz_js_sandbox.c`, `gui/browser_ui.c`, `gui/bui_addons.c`, `gui/bui_chrome.c`, `gui/bui_container.c` |
| `value` | 191 | 774 | `fuzz/fuzz_ext_inject.c`, `fuzz/fuzz_req_meta.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_control.c` |
| `string` | 190 | 525 | `fuzz/fuzz_dnr.c`, `fuzz/fuzz_fb_cmdline.c`, `fuzz/fuzz_js_geom.c`, `fuzz/fuzz_select_menu.c`, `fuzz/fuzz_text_select.c` |
| `state` | 189 | 986 | `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `gui/bui_addons.c`, `gui/bui_bookmarks.c`, `gui/bui_boxes.c` |
| `line` | 187 | 1087 | `fuzz/fuzz_box_blur.c`, `fuzz/fuzz_dbg_core.c`, `fuzz/fuzz_fb_cmdline.c`, `fuzz/fuzz_grid_names.c`, `fuzz/fuzz_line_break.c` |
| `does` | 185 | 372 | `gui/bui_action.c`, `gui/bui_bfc.c`, `gui/bui_boxes.c`, `gui/bui_debug.c`, `gui/bui_defer.c` |
| `before` | 182 | 446 | `fuzz/fuzz_text_select.c`, `gui/browser_ui.c`, `gui/bui_bfc.c`, `gui/bui_chrome.c`, `gui/bui_container.c` |
| `count` | 181 | 520 | `fuzz/fuzz_ext_inject.c`, `fuzz/fuzz_style_set.c`, `fuzz/fuzz_webcrypto.c`, `gui/browser_ui.c`, `gui/bui_bfc.c` |

## Verb Edges

| Source | Verb | Target | Strength |
|--------|------|--------|----------|
| `null` | `depends_on` | `freedom` | 1.00 |
| `one` | `depends_on` | `freedom` | 1.00 |
| `one` | `depends_on` | `include` | 0.92 |
| `null` | `depends_on` | `include` | 0.91 |
| `size` | `depends_on` | `freedom` | 0.91 |
| `int` | `depends_on` | `freedom` | 0.85 |
| `spec` | `depends_on` | `freedom` | 0.85 |
| `its` | `depends_on` | `freedom` | 0.83 |
| `size` | `depends_on` | `include` | 0.83 |
| `not` | `depends_on` | `freedom` | 0.82 |
| `one` | `depends_on` | `max` | 0.82 |
| `const` | `depends_on` | `freedom` | 0.81 |
| `null` | `depends_on` | `max` | 0.80 |
| `spec` | `depends_on` | `include` | 0.80 |
| `max` | `depends_on` | `freedom` | 0.79 |
| `when` | `depends_on` | `freedom` | 0.78 |
| `int` | `depends_on` | `include` | 0.77 |
| `one` | `depends_on` | `null` | 0.77 |
| `text` | `depends_on` | `freedom` | 0.77 |
| `one` | `depends_on` | `when` | 0.76 |
| `its` | `depends_on` | `include` | 0.75 |
| `not` | `depends_on` | `include` | 0.75 |
| `page` | `depends_on` | `freedom` | 0.75 |
| `free` | `depends_on` | `freedom` | 0.74 |
| `null` | `depends_on` | `when` | 0.74 |
| `const` | `depends_on` | `include` | 0.73 |
| `max` | `depends_on` | `include` | 0.73 |
| `size` | `depends_on` | `max` | 0.73 |
| `void` | `depends_on` | `freedom` | 0.73 |
| `char` | `depends_on` | `freedom` | 0.72 |
| `static` | `depends_on` | `freedom` | 0.72 |
| `return` | `depends_on` | `freedom` | 0.71 |
| `text` | `depends_on` | `include` | 0.71 |
| `int` | `depends_on` | `max` | 0.70 |
| `null` | `depends_on` | `one` | 0.70 |
| `when` | `depends_on` | `include` | 0.70 |
| `free` | `depends_on` | `include` | 0.69 |
| `null` | `depends_on` | `not` | 0.69 |
| `null` | `depends_on` | `out` | 0.69 |
| `one` | `depends_on` | `const` | 0.69 |
| `one` | `depends_on` | `not` | 0.69 |
| `one` | `depends_on` | `out` | 0.69 |
| `one` | `depends_on` | `size` | 0.69 |
| `spec` | `depends_on` | `max` | 0.69 |
| `its` | `depends_on` | `max` | 0.68 |
| `never` | `depends_on` | `freedom` | 0.68 |
| `null` | `depends_on` | `const` | 0.68 |
| `null` | `depends_on` | `size` | 0.68 |
| `one` | `depends_on` | `its` | 0.68 |
| `out` | `depends_on` | `freedom` | 0.68 |

## Dialectic Prompts

- Thesis: `bytes` centralizes 221 files; Antithesis: `free` pulls 330 files with 134 shared (Jaccard 0.32); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `bytes` centralizes 221 files; Antithesis: `len` pulls 246 files with 117 shared (Jaccard 0.33); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `bytes` centralizes 221 files; Antithesis: `max` pulls 390 files with 153 shared (Jaccard 0.33); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `bytes` centralizes 221 files; Antithesis: `null` pulls 494 files with 166 shared (Jaccard 0.30); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `bytes` centralizes 221 files; Antithesis: `out` pulls 374 files with 138 shared (Jaccard 0.30); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `bytes` centralizes 221 files; Antithesis: `size` pulls 431 files with 172 shared (Jaccard 0.36); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `cap` centralizes 206 files; Antithesis: `char` pulls 346 files with 145 shared (Jaccard 0.36); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `cap` centralizes 206 files; Antithesis: `const` pulls 435 files with 154 shared (Jaccard 0.32); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `cap` centralizes 206 files; Antithesis: `int` pulls 452 files with 154 shared (Jaccard 0.31); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
- Thesis: `cap` centralizes 206 files; Antithesis: `max` pulls 390 files with 152 shared (Jaccard 0.34); Synthesis: should they merge, split by layer, or keep `bridges` explicit?
