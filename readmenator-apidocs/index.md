# freedom-0.0.3 API Reference

> Generated offline by readmenator: 810 modules, 12151 documented entities, documentation coverage 42.5% (5126/12071 public items). Deterministic, zero tokens: signatures from source, docs parsed from Google, NumPy, reST, Javadoc/JSDoc/Doxygen, C# XML, and Rustdoc comments.

Navigate: [Interactive architecture and flows](flows.html) | [Architecture and flows (Mermaid)](architecture.md) | [Class hierarchy](classes.md) | [General index](genindex.md) | [Coverage and warnings](COVERAGE.md) | [`api/index.json`](api/index.json) | [HTML browser](index.html)

Languages: c (480), h (267), inc (4), js (26), py (28), sh (5)

## Modules

### `.`

| Module | Summary | Types | Callables | Coverage |
|---|---|---|---|---|
| [`app`](modules/app.py.md) | app.py | 0 | 3 | 100.0% |
| [`docker-entrypoint.sh`](modules/docker-entrypoint.sh.md) |  | 0 | 0 | 0.0% |
| [`docker_run.sh`](modules/docker_run.sh.md) | Thin wrapper. | 0 | 0 | 100.0% |
| [`fuzz.sh`](modules/fuzz.sh.md) | Thin wrapper. | 0 | 0 | 100.0% |
| [`install.sh`](modules/install.sh.md) | Exit immediately if a command exits with a non-zero status, | 0 | 0 | 100.0% |
| [`run_freedom.sh`](modules/run_freedom.sh.md) | Thin wrapper over the Makefile (single source of truth). | 0 | 0 | 100.0% |

### `fuzz`

| Module | Summary | Types | Callables | Coverage |
|---|---|---|---|---|
| [`fuzz/fuzz_anchor.c`](modules/fuzz.fuzz_anchor.c.md) | Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a | 0 | 1 | 50.0% |
| [`fuzz/fuzz_app_menu.c`](modules/fuzz.fuzz_app_menu.c.md) | libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes, | 0 | 1 | 50.0% |
| [`fuzz/fuzz_blur_cache.c`](modules/fuzz.fuzz_blur_cache.c.md) | fuzz_blur_cache -- every answer of the cache equals a blur made from scratch (spec/blur_cache.md). | 0 | 1 | 50.0% |
| [`fuzz/fuzz_bookmark_io.c`](modules/fuzz.fuzz_bookmark_io.c.md) | bookmark files of other browsers and the codec of the sealed file (spec/bookmarks.md). | 0 | 2 | 66.7% |
| [`fuzz/fuzz_border_collapse.c`](modules/fuzz.fuzz_border_collapse.c.md) | fuzz_border_collapse.c - any grid: no crash, refusal leaves the cells alone, and between two plain neighbours the two halves add up to the border that won... | 0 | 2 | 33.3% |
| [`fuzz/fuzz_box_blur.c`](modules/fuzz.fuzz_box_blur.c.md) | libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma | 0 | 1 | 50.0% |
| [`fuzz/fuzz_box_hit.c`](modules/fuzz.fuzz_box_hit.c.md) |  | 0 | 2 | 0.0% |
| [`fuzz/fuzz_box_tree.c`](modules/fuzz.fuzz_box_tree.c.md) | Hostile box trees (any parent graph, cycles included) through the positioned paint | 0 | 3 | 50.0% |
| [`fuzz/fuzz_browser.c`](modules/fuzz.fuzz_browser.c.md) |  | 2 | 3 | 33.3% |
| [`fuzz/fuzz_canvas2d.c`](modules/fuzz.fuzz_canvas2d.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_canvas_text.c`](modules/fuzz.fuzz_canvas_text.c.md) |  | 0 | 2 | 0.0% |
| [`fuzz/fuzz_cert_log.c`](modules/fuzz.fuzz_cert_log.c.md) | Receipts are the server's bytes: no crash, no leak, and without a log's key none may count (spec/cert_log.md). | 0 | 4 | 40.0% |
| [`fuzz/fuzz_cert_status.c`](modules/fuzz.fuzz_cert_status.c.md) | Stapled OCSP bytes come from the server: no crash, no leak, and without the authority's key no input may read as good or revoked (spec/cert_status.md). | 0 | 4 | 20.0% |
| [`fuzz/fuzz_chrome_layout.c`](modules/fuzz.fuzz_chrome_layout.c.md) | libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page | 0 | 1 | 50.0% |
| [`fuzz/fuzz_clip_shape.c`](modules/fuzz.fuzz_clip_shape.c.md) | clip_shape (spec/clip_shape.md): hostile text. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_cookie.c`](modules/fuzz.fuzz_cookie.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_csp.c`](modules/fuzz.fuzz_csp.c.md) | csp: no crash; a policy added to a list never turns a refusal into a grant, and one that forbids scripts always refuses. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_css.c`](modules/fuzz.fuzz_css.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_css_counter.c`](modules/fuzz.fuzz_css_counter.c.md) | libFuzzer harness for css_counter (spec/css_counter.md): hostile `content` and counter | 0 | 1 | 50.0% |
| [`fuzz/fuzz_css_import.c`](modules/fuzz.fuzz_css_import.c.md) | fuzz_css_import -- hostile stylesheet text through the @import prelude reader | 1 | 1 | 33.3% |
| [`fuzz/fuzz_css_nest.c`](modules/fuzz.fuzz_css_nest.c.md) | libFuzzer harness for css_nest (spec/css_nest.md): hostile nested stylesheets. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_data_refs.c`](modules/fuzz.fuzz_data_refs.c.md) | data_refs over hostile sheet text. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_data_url.c`](modules/fuzz.fuzz_data_url.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_dbg_core.c`](modules/fuzz.fuzz_dbg_core.c.md) | The debugger's list of breakpoints crosses a pipe as text (spec/debugger.md): what is read writes back the same, a refused text changes nothing, and the... | 0 | 2 | 33.3% |
| [`fuzz/fuzz_dnr.c`](modules/fuzz.fuzz_dnr.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_dnr_regex.c`](modules/fuzz.fuzz_dnr_regex.c.md) |  | 0 | 0 | 0.0% |
| [`fuzz/fuzz_doc_title.c`](modules/fuzz.fuzz_doc_title.c.md) | Fuzzer for doc_title (spec/doc_title.md): the title is always valid UTF-8, bounded by | 0 | 1 | 50.0% |
| [`fuzz/fuzz_dom.c`](modules/fuzz.fuzz_dom.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_dom_debug.c`](modules/fuzz.fuzz_dom_debug.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_download.c`](modules/fuzz.fuzz_download.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_exact_key.c`](modules/fuzz.fuzz_exact_key.c.md) | libFuzzer harness for exact_key (spec/exact_key.md). | 0 | 1 | 50.0% |
| [`fuzz/fuzz_ext_action.c`](modules/fuzz.fuzz_ext_action.c.md) |  | 2 | 2 | 20.0% |
| [`fuzz/fuzz_ext_api.c`](modules/fuzz.fuzz_ext_api.c.md) |  | 1 | 1 | 0.0% |
| [`fuzz/fuzz_ext_inject.c`](modules/fuzz.fuzz_ext_inject.c.md) | ext_inject: random opens, answers and departures against a shadow count; every finished answer must be one well-formed JSON value (a window cannot splice text... | 0 | 1 | 50.0% |
| [`fuzz/fuzz_ext_install.c`](modules/fuzz.fuzz_ext_install.c.md) |  | 0 | 2 | 0.0% |
| [`fuzz/fuzz_ext_menu.c`](modules/fuzz.fuzz_ext_menu.c.md) |  | 0 | 3 | 0.0% |
| [`fuzz/fuzz_ext_msg.c`](modules/fuzz.fuzz_ext_msg.c.md) |  | 2 | 1 | 25.0% |
| [`fuzz/fuzz_ext_prompt.c`](modules/fuzz.fuzz_ext_prompt.c.md) | libFuzzer: ext_prompt, addon_api and load_status over hostile text and geometry. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_fb_cmdline.c`](modules/fuzz.fuzz_fb_cmdline.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_file_picker.c`](modules/fuzz.fuzz_file_picker.c.md) | libFuzzer harness for file_picker (spec/file_picker.md): hostile names, accept lists and windows. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_find_text.c`](modules/fuzz.fuzz_find_text.c.md) | libFuzzer harness for find_text (spec/find_text.md). | 0 | 2 | 33.3% |
| [`fuzz/fuzz_fmp4.c`](modules/fuzz.fuzz_fmp4.c.md) |  | 0 | 2 | 0.0% |
| [`fuzz/fuzz_frame_broker.c`](modules/fuzz.fuzz_frame_broker.c.md) |  | 0 | 0 | 0.0% |
| [`fuzz/fuzz_frame_policy.c`](modules/fuzz.fuzz_frame_policy.c.md) | frame_policy: no crash; one more policy, header or ancestor never turns a refusal into a grant, and frame-ancestors 'none' always refuses. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_freebug.c`](modules/fuzz.fuzz_freebug.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_gl_wire.c`](modules/fuzz.fuzz_gl_wire.c.md) | fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md). | 0 | 2 | 33.3% |
| [`fuzz/fuzz_gpu_exec.c`](modules/fuzz.fuzz_gpu_exec.c.md) | fuzz_gpu_exec -- the GPU process's executor against hostile, well-formed WebGL streams | 0 | 3 | 25.0% |
| [`fuzz/fuzz_grid_minmax.c`](modules/fuzz.fuzz_grid_minmax.c.md) | libFuzzer harness for fx_grid_columns_minmax (spec/grid_minmax.md). | 0 | 2 | 33.3% |
| [`fuzz/fuzz_grid_names.c`](modules/fuzz.fuzz_grid_names.c.md) | libFuzzer harness for grid line names (spec/grid_areas.md section 7): track list, areas template | 0 | 1 | 50.0% |
| [`fuzz/fuzz_grid_tracks.c`](modules/fuzz.fuzz_grid_tracks.c.md) | libFuzzer harness for gtk_columns (spec/grid_tracks.md). | 1 | 2 | 25.0% |
| [`fuzz/fuzz_group_index.c`](modules/fuzz.fuzz_group_index.c.md) | libFuzzer harness for group_index (spec/group_index.md): random keys (including out-of-range ones) and key counts, checked against a naive per-key scan. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_hit_stack.c`](modules/fuzz.fuzz_hit_stack.c.md) |  | 0 | 2 | 0.0% |
| [`fuzz/fuzz_hls.c`](modules/fuzz.fuzz_hls.c.md) | libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile | 0 | 1 | 50.0% |
| [`fuzz/fuzz_html_parse.c`](modules/fuzz.fuzz_html_parse.c.md) |  | 0 | 0 | 0.0% |
| [`fuzz/fuzz_identity.c`](modules/fuzz.fuzz_identity.c.md) | libFuzzer harness for identity (spec/identity.md) and he_cdn_kind (spec/hostedit.md): | 0 | 1 | 50.0% |
| [`fuzz/fuzz_image_decode.c`](modules/fuzz.fuzz_image_decode.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_img_memo.c`](modules/fuzz.fuzz_img_memo.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_import_map.c`](modules/fuzz.fuzz_import_map.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_inner_scroll.c`](modules/fuzz.fuzz_inner_scroll.c.md) | libFuzzer harness for inner_scroll (spec/inner_scroll.md): arbitrary doubles, contract checked after every step; the table against a plain list that never... | 0 | 1 | 50.0% |
| [`fuzz/fuzz_input_queue.c`](modules/fuzz.fuzz_input_queue.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_js_dom.c`](modules/fuzz.fuzz_js_dom.c.md) |  | 0 | 6 | 0.0% |
| [`fuzz/fuzz_js_geom.c`](modules/fuzz.fuzz_js_geom.c.md) |  | 1 | 2 | 0.0% |
| [`fuzz/fuzz_js_sandbox.c`](modules/fuzz.fuzz_js_sandbox.c.md) |  | 1 | 2 | 25.0% |
| [`fuzz/fuzz_json_lite.c`](modules/fuzz.fuzz_json_lite.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_line_break.c`](modules/fuzz.fuzz_line_break.c.md) | fuzz_line_break.c - the scanner ends, only moves forward, cuts on code point starts, and the two derived calls agree with it (spec/line_break.md). | 0 | 0 | 100.0% |
| [`fuzz/fuzz_link_preview.c`](modules/fuzz.fuzz_link_preview.c.md) | Fuzzer for link_preview (spec/link_preview.md): input = base NUL href. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_mask_cache.c`](modules/fuzz.fuzz_mask_cache.c.md) | libFuzzer harness for mask_cache (spec/mask_cache.md). | 0 | 2 | 33.3% |
| [`fuzz/fuzz_media_convert.c`](modules/fuzz.fuzz_media_convert.c.md) | fuzz_media_convert -- one converter across frames of hostile geometry and pixel format | 0 | 3 | 25.0% |
| [`fuzz/fuzz_media_frames.c`](modules/fuzz.fuzz_media_frames.c.md) |  | 2 | 1 | 0.0% |
| [`fuzz/fuzz_media_probe.c`](modules/fuzz.fuzz_media_probe.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_motion.c`](modules/fuzz.fuzz_motion.c.md) |  | 0 | 2 | 0.0% |
| [`fuzz/fuzz_mp4_remux.c`](modules/fuzz.fuzz_mp4_remux.c.md) |  | 0 | 0 | 0.0% |
| [`fuzz/fuzz_mse_wire.c`](modules/fuzz.fuzz_mse_wire.c.md) |  | 1 | 1 | 0.0% |
| [`fuzz/fuzz_msg_port.c`](modules/fuzz.fuzz_msg_port.c.md) | fuzz_msg_port -- random transfer/route/close/gone against a naive model, plus mp_parse. | 1 | 1 | 33.3% |
| [`fuzz/fuzz_nav_token.c`](modules/fuzz.fuzz_nav_token.c.md) | libFuzzer harness for nav_token (spec/nav_token.md): a byte program of new / ref | 0 | 2 | 33.3% |
| [`fuzz/fuzz_net_guard.c`](modules/fuzz.fuzz_net_guard.c.md) | libFuzzer harness for net_guard (spec/net_guard.md): hostile host and address text. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_page_view.c`](modules/fuzz.fuzz_page_view.c.md) |  | 0 | 0 | 0.0% |
| [`fuzz/fuzz_pdf_export.c`](modules/fuzz.fuzz_pdf_export.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_popup_link.c`](modules/fuzz.fuzz_popup_link.c.md) | fuzz_popup_link -- random link/route/gone sequences against a naive model (spec/popup_link.md). | 1 | 1 | 33.3% |
| [`fuzz/fuzz_prefetch.c`](modules/fuzz.fuzz_prefetch.c.md) | libFuzzer harness for the prefetch lookahead scanner (Hito 29). | 0 | 1 | 50.0% |
| [`fuzz/fuzz_prefs.c`](modules/fuzz.fuzz_prefs.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_req_meta.c`](modules/fuzz.fuzz_req_meta.c.md) | Request metadata (spec/req_meta.md) over two hostile URLs. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_request_headers.c`](modules/fuzz.fuzz_request_headers.c.md) |  | 0 | 0 | 0.0% |
| [`fuzz/fuzz_resource_gate.c`](modules/fuzz.fuzz_resource_gate.c.md) |  | 0 | 2 | 33.3% |
| [`fuzz/fuzz_scroll_req.c`](modules/fuzz.fuzz_scroll_req.c.md) | fuzz_scroll_req -- spec/scroll_req.md: a hostile wire record either decodes to an | 0 | 1 | 50.0% |
| [`fuzz/fuzz_sel_syntax.c`](modules/fuzz.fuzz_sel_syntax.c.md) | sel_syntax (spec/sel_syntax.md) over hostile selector strings. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_select_menu.c`](modules/fuzz.fuzz_select_menu.c.md) | libFuzzer harness for select_menu (spec/select_menu.md): a hostile options string (as a confined | 0 | 1 | 50.0% |
| [`fuzz/fuzz_settings_page.c`](modules/fuzz.fuzz_settings_page.c.md) | libFuzzer harness for settings_page + about_page (spec/settings_page.md, | 0 | 1 | 50.0% |
| [`fuzz/fuzz_site_lists.c`](modules/fuzz.fuzz_site_lists.c.md) | The sealed site lists (spec/site_lists.md): parsed whole or not at all, and byte-identical back. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_site_panel.c`](modules/fuzz.fuzz_site_panel.c.md) | libFuzzer harness for site_panel (spec/site_panel.md): a hostile URL and KE-group text | 0 | 1 | 50.0% |
| [`fuzz/fuzz_smooth_scroll.c`](modules/fuzz.fuzz_smooth_scroll.c.md) | libFuzzer harness for smooth_scroll (spec/smooth_scroll.md): drives random sequences of | 0 | 1 | 50.0% |
| [`fuzz/fuzz_sri.c`](modules/fuzz.fuzz_sri.c.md) | sri: no crash; a matching sha512 beside anything weaker admits, and a broken sha512 beside anything weaker refuses. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_style_set.c`](modules/fuzz.fuzz_style_set.c.md) | libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md). | 0 | 1 | 50.0% |
| [`fuzz/fuzz_svg_render.c`](modules/fuzz.fuzz_svg_render.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_table_layout.c`](modules/fuzz.fuzz_table_layout.c.md) | libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md). | 1 | 1 | 33.3% |
| [`fuzz/fuzz_text_case.c`](modules/fuzz.fuzz_text_case.c.md) | libFuzzer harness for text_case (spec/text_case.md): case mapping and the | 0 | 1 | 50.0% |
| [`fuzz/fuzz_text_codec.c`](modules/fuzz.fuzz_text_codec.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_text_select.c`](modules/fuzz.fuzz_text_select.c.md) | libFuzzer harness for text_select (spec/text_select.md). | 0 | 3 | 25.0% |
| [`fuzz/fuzz_text_shape.c`](modules/fuzz.fuzz_text_shape.c.md) |  | 0 | 4 | 0.0% |
| [`fuzz/fuzz_textfield.c`](modules/fuzz.fuzz_textfield.c.md) | fuzz_textfield -- random edits against a plain model: the text of a field is what replacing the selection gives, its ends stay in range, and undoing everything... | 0 | 2 | 33.3% |
| [`fuzz/fuzz_tls_impersonate.c`](modules/fuzz.fuzz_tls_impersonate.c.md) |  | 0 | 0 | 0.0% |
| [`fuzz/fuzz_url.c`](modules/fuzz.fuzz_url.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_url_clean.c`](modules/fuzz.fuzz_url_clean.c.md) | url_clean: no crash; the result is shorter, stable, and has the same path and fragment. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_url_whatwg.c`](modules/fuzz.fuzz_url_whatwg.c.md) | Hostile URLs and setter values. | 0 | 1 | 50.0% |
| [`fuzz/fuzz_video_controls.c`](modules/fuzz.fuzz_video_controls.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_view_wire.c`](modules/fuzz.fuzz_view_wire.c.md) |  | 0 | 2 | 33.3% |
| [`fuzz/fuzz_wasm.c`](modules/fuzz.fuzz_wasm.c.md) | fuzz_wasm -- hostile bytes into WAMR's loader, then instantiate and run every nullary export under the same metering and memory cap the worker uses... | 0 | 1 | 50.0% |
| [`fuzz/fuzz_web_audio.c`](modules/fuzz.fuzz_web_audio.c.md) |  | 1 | 1 | 0.0% |
| [`fuzz/fuzz_web_request.c`](modules/fuzz.fuzz_web_request.c.md) |  | 0 | 2 | 0.0% |
| [`fuzz/fuzz_web_storage.c`](modules/fuzz.fuzz_web_storage.c.md) |  | 0 | 0 | 0.0% |
| [`fuzz/fuzz_web_store.c`](modules/fuzz.fuzz_web_store.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_webcrypto.c`](modules/fuzz.fuzz_webcrypto.c.md) | webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to | 0 | 2 | 33.3% |
| [`fuzz/fuzz_webext.c`](modules/fuzz.fuzz_webext.c.md) |  | 0 | 1 | 0.0% |
| [`fuzz/fuzz_webfont.c`](modules/fuzz.fuzz_webfont.c.md) | libFuzzer harness for the webfont lookahead scanner (spec/webfont.md). | 0 | 1 | 50.0% |
| [`fuzz/fuzz_webfont_register.c`](modules/fuzz.fuzz_webfont_register.c.md) |  | 0 | 2 | 0.0% |
| [`fuzz/fuzz_wire_identity.c`](modules/fuzz.fuzz_wire_identity.c.md) | wire_identity (spec/wire_identity.md) over hostile header lists and extension bodies. | 0 | 2 | 33.3% |
| [`fuzz/fuzz_zip_read.c`](modules/fuzz.fuzz_zip_read.c.md) |  | 0 | 0 | 0.0% |
| [`fuzz/lexbor_quarantine.h`](modules/fuzz.lexbor_quarantine.h.md) |  | 0 | 2 | 0.0% |

### `gui`

| Module | Summary | Types | Callables | Coverage |
|---|---|---|---|---|
| [`gui/browser_ui.c`](modules/gui.browser_ui.c.md) |  | 0 | 25 | 46.2% |
| [`gui/browser_ui_internal.h`](modules/gui.browser_ui_internal.h.md) |  | 8 | 21 | 56.7% |
| [`gui/bui_action.c`](modules/gui.bui_action.c.md) |  | 1 | 9 | 45.5% |
| [`gui/bui_addons.c`](modules/gui.bui_addons.c.md) |  | 1 | 21 | 43.5% |
| [`gui/bui_bfc.c`](modules/gui.bui_bfc.c.md) |  | 0 | 11 | 50.0% |
| [`gui/bui_bookmarks.c`](modules/gui.bui_bookmarks.c.md) |  | 2 | 27 | 43.3% |
| [`gui/bui_border.c`](modules/gui.bui_border.c.md) | bui_border -- the four borders of a box (CSS Backgrounds 3 section 5). | 0 | 7 | 37.5% |
| [`gui/bui_boxes.c`](modules/gui.bui_boxes.c.md) |  | 0 | 24 | 32.0% |
| [`gui/bui_caption.c`](modules/gui.bui_caption.c.md) | bui_caption -- a <caption> is outside its table's borders and background (CSS 2.1 17.4). | 0 | 2 | 66.7% |
| [`gui/bui_chrome.c`](modules/gui.bui_chrome.c.md) |  | 0 | 40 | 53.7% |
| [`gui/bui_clamp.c`](modules/gui.bui_clamp.c.md) | bui_clamp -- line-clamp (CSS Overflow 4 "line-clamp"): a block keeps its first N line boxes | 0 | 3 | 50.0% |
| [`gui/bui_container.c`](modules/gui.bui_container.c.md) |  | 0 | 17 | 16.7% |
| [`gui/bui_control.c`](modules/gui.bui_control.c.md) | bui_control -- native form controls: their font, sizes and painting. | 0 | 16 | 94.1% |
| [`gui/bui_debug.c`](modules/gui.bui_debug.c.md) |  | 1 | 15 | 64.7% |
| [`gui/bui_defer.c`](modules/gui.bui_defer.c.md) |  | 0 | 11 | 50.0% |
| [`gui/bui_docflow.c`](modules/gui.bui_docflow.c.md) |  | 0 | 13 | 28.6% |
| [`gui/bui_events.c`](modules/gui.bui_events.c.md) |  | 1 | 26 | 46.4% |
| [`gui/bui_export.c`](modules/gui.bui_export.c.md) |  | 0 | 30 | 48.4% |
| [`gui/bui_ext.c`](modules/gui.bui_ext.c.md) |  | 0 | 12 | 61.5% |
| [`gui/bui_fade.c`](modules/gui.bui_fade.c.md) |  | 0 | 9 | 60.0% |
| [`gui/bui_fetch.c`](modules/gui.bui_fetch.c.md) |  | 0 | 43 | 54.5% |
| [`gui/bui_field.c`](modules/gui.bui_field.c.md) |  | 0 | 20 | 38.1% |
| [`gui/bui_files.c`](modules/gui.bui_files.c.md) |  | 0 | 14 | 46.7% |
| [`gui/bui_flow.c`](modules/gui.bui_flow.c.md) |  | 0 | 17 | 44.4% |
| [`gui/bui_frame.c`](modules/gui.bui_frame.c.md) |  | 3 | 12 | 37.5% |
| [`gui/bui_freebug.c`](modules/gui.bui_freebug.c.md) |  | 0 | 23 | 29.2% |
| [`gui/bui_fullscreen.c`](modules/gui.bui_fullscreen.c.md) | Fullscreen: the user's own (F11), the playing video's (Alt+Enter) and a page's request (spec/fullscreen.md). | 0 | 8 | 55.6% |
| [`gui/bui_grow.c`](modules/gui.bui_grow.c.md) | A nested flex container is laid out before the line it sits on has a height. | 0 | 3 | 75.0% |
| [`gui/bui_hit.c`](modules/gui.bui_hit.c.md) |  | 4 | 28 | 39.4% |
| [`gui/bui_inspect.c`](modules/gui.bui_inspect.c.md) |  | 0 | 9 | 10.0% |
| [`gui/bui_iscroll.c`](modules/gui.bui_iscroll.c.md) |  | 4 | 18 | 65.2% |
| [`gui/bui_items.c`](modules/gui.bui_items.c.md) |  | 0 | 46 | 46.8% |
| [`gui/bui_keys.c`](modules/gui.bui_keys.c.md) |  | 2 | 22 | 64.0% |
| [`gui/bui_layout.h`](modules/gui.bui_layout.h.md) |  | 39 | 46 | 54.7% |
| [`gui/bui_load.c`](modules/gui.bui_load.c.md) |  | 0 | 51 | 57.7% |
| [`gui/bui_mask_img.c`](modules/gui.bui_mask_img.c.md) | bui_mask_img -- paints a mask-image: url() layer into a mask surface. | 0 | 1 | 50.0% |
| [`gui/bui_measure.c`](modules/gui.bui_measure.c.md) |  | 2 | 8 | 36.4% |
| [`gui/bui_media.c`](modules/gui.bui_media.c.md) |  | 0 | 13 | 42.9% |
| [`gui/bui_menu.c`](modules/gui.bui_menu.c.md) |  | 0 | 9 | 30.0% |
| [`gui/bui_minsize.c`](modules/gui.bui_minsize.c.md) | Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5, Flexbox 1 section 4.5 and 9.9.1). spec/flex_layout.md. | 0 | 9 | 90.0% |
| [`gui/bui_motion.c`](modules/gui.bui_motion.c.md) |  | 0 | 5 | 66.7% |
| [`gui/bui_mse.c`](modules/gui.bui_mse.c.md) |  | 0 | 14 | 66.7% |
| [`gui/bui_nav.c`](modules/gui.bui_nav.c.md) |  | 0 | 33 | 50.0% |
| [`gui/bui_oof.c`](modules/gui.bui_oof.c.md) |  | 0 | 29 | 33.3% |
| [`gui/bui_pagemenu.c`](modules/gui.bui_pagemenu.c.md) |  | 1 | 19 | 38.1% |
| [`gui/bui_paint.c`](modules/gui.bui_paint.c.md) |  | 0 | 21 | 27.3% |
| [`gui/bui_pane.c`](modules/gui.bui_pane.c.md) |  | 1 | 15 | 29.4% |
| [`gui/bui_panel.c`](modules/gui.bui_panel.c.md) |  | 0 | 31 | 31.2% |
| [`gui/bui_picker.c`](modules/gui.bui_picker.c.md) |  | 3 | 23 | 22.2% |
| [`gui/bui_popup.c`](modules/gui.bui_popup.c.md) |  | 1 | 24 | 42.3% |
| [`gui/bui_replaced.c`](modules/gui.bui_replaced.c.md) |  | 1 | 11 | 38.5% |
| [`gui/bui_scaled.c`](modules/gui.bui_scaled.c.md) | bui_scaled -- a picture resampled to its place on screen, retained across frames | 4 | 1 | 66.7% |
| [`gui/bui_select.c`](modules/gui.bui_select.c.md) |  | 1 | 17 | 31.6% |
| [`gui/bui_settings.c`](modules/gui.bui_settings.c.md) |  | 2 | 14 | 17.6% |
| [`gui/bui_shared.h`](modules/gui.bui_shared.h.md) |  | 17 | 814 | 24.9% |
| [`gui/bui_sites.c`](modules/gui.bui_sites.c.md) |  | 1 | 11 | 46.2% |
| [`gui/bui_stack.c`](modules/gui.bui_stack.c.md) |  | 0 | 31 | 37.5% |
| [`gui/bui_sticky.c`](modules/gui.bui_sticky.c.md) |  | 1 | 1 | 33.3% |
| [`gui/bui_tabs.c`](modules/gui.bui_tabs.c.md) |  | 0 | 29 | 63.3% |
| [`gui/bui_text.c`](modules/gui.bui_text.c.md) |  | 0 | 38 | 51.3% |
| [`gui/bui_textsel.c`](modules/gui.bui_textsel.c.md) |  | 2 | 17 | 55.0% |
| [`gui/bui_theme.c`](modules/gui.bui_theme.c.md) |  | 0 | 6 | 85.7% |
| [`gui/bui_unlock.c`](modules/gui.bui_unlock.c.md) |  | 1 | 10 | 41.7% |
| [`gui/bui_valign.c`](modules/gui.bui_valign.c.md) | Freedom - vertical-align inside one line box (CSS 2.1 10.8.1, spec/page_view.md). | 0 | 9 | 100.0% |
| [`gui/bui_webreq.c`](modules/gui.bui_webreq.c.md) |  | 0 | 9 | 60.0% |
| [`gui/bui_window.h`](modules/gui.bui_window.h.md) |  | 32 | 61 | 58.5% |
| [`gui/bui_xform.c`](modules/gui.bui_xform.c.md) |  | 0 | 10 | 63.6% |
| [`gui/freedom_view.c`](modules/gui.freedom_view.c.md) |  | 0 | 2 | 0.0% |
| [`gui/ui_render.c`](modules/gui.ui_render.c.md) |  | 1 | 6 | 37.5% |

### `include`

| Module | Summary | Types | Callables | Coverage |
|---|---|---|---|---|
| [`include/about_page.h`](modules/include.about_page.h.md) |  | 1 | 2 | 50.0% |
| [`include/addon_api.h`](modules/include.addon_api.h.md) |  | 3 | 6 | 20.0% |
| [`include/anchor.h`](modules/include.anchor.h.md) |  | 1 | 7 | 55.6% |
| [`include/anti_fp.h`](modules/include.anti_fp.h.md) |  | 0 | 29 | 63.3% |
| [`include/app_menu.h`](modules/include.app_menu.h.md) |  | 8 | 12 | 47.6% |
| [`include/audio_sink.h`](modules/include.audio_sink.h.md) |  | 2 | 5 | 50.0% |
| [`include/block_flow.h`](modules/include.block_flow.h.md) | block_flow (bf_) -- vertical margin collapsing for block-level boxes. | 0 | 3 | 50.0% |
| [`include/blur_cache.h`](modules/include.blur_cache.h.md) |  | 1 | 5 | 42.9% |
| [`include/bookmark_io.h`](modules/include.bookmark_io.h.md) |  | 4 | 3 | 25.0% |
| [`include/bookmark_page.h`](modules/include.bookmark_page.h.md) |  | 5 | 5 | 54.5% |
| [`include/bookmarks.h`](modules/include.bookmarks.h.md) |  | 7 | 16 | 50.0% |
| [`include/border_collapse.h`](modules/include.border_collapse.h.md) | border_collapse.h - conflict resolution of the collapsing border model (CSS 2.1 17.6.2). | 2 | 2 | 60.0% |
| [`include/box_blur.h`](modules/include.box_blur.h.md) | Gaussian blur of an 8-bit alpha mask by three box passes per axis (spec/box_blur.md). | 0 | 4 | 60.0% |
| [`include/box_hit.h`](modules/include.box_hit.h.md) |  | 2 | 1 | 50.0% |
| [`include/box_style.h`](modules/include.box_style.h.md) |  | 12 | 19 | 65.6% |
| [`include/box_tree.h`](modules/include.box_tree.h.md) |  | 7 | 38 | 47.8% |
| [`include/browser.h`](modules/include.browser.h.md) |  | 3 | 26 | 46.7% |
| [`include/cached_fetch.h`](modules/include.cached_fetch.h.md) |  | 0 | 3 | 50.0% |
| [`include/canvas2d.h`](modules/include.canvas2d.h.md) |  | 4 | 47 | 25.0% |
| [`include/canvas_text.h`](modules/include.canvas_text.h.md) |  | 4 | 8 | 30.8% |
| [`include/cert_log.h`](modules/include.cert_log.h.md) |  | 3 | 7 | 45.5% |
| [`include/cert_status.h`](modules/include.cert_status.h.md) |  | 0 | 4 | 60.0% |
| [`include/chrome_layout.h`](modules/include.chrome_layout.h.md) |  | 10 | 35 | 60.9% |
| [`include/clip_shape.h`](modules/include.clip_shape.h.md) |  | 2 | 6 | 77.8% |
| [`include/compositor.h`](modules/include.compositor.h.md) |  | 5 | 5 | 90.9% |
| [`include/cookie.h`](modules/include.cookie.h.md) |  | 3 | 16 | 60.0% |
| [`include/cookie_jar.h`](modules/include.cookie_jar.h.md) |  | 0 | 9 | 60.0% |
| [`include/csp.h`](modules/include.csp.h.md) |  | 0 | 2 | 66.7% |
| [`include/csp_match.h`](modules/include.csp_match.h.md) |  | 2 | 10 | 46.2% |
| [`include/csp_request.h`](modules/include.csp_request.h.md) | csp_request (cspr_) -- whether the policies of the document that asks admit a request (spec/csp.md). | 0 | 2 | 100.0% |
| [`include/css.h`](modules/include.css.h.md) |  | 72 | 106 | 69.8% |
| [`include/css_atrule.h`](modules/include.css_atrule.h.md) |  | 2 | 8 | 63.6% |
| [`include/css_box.h`](modules/include.css_box.h.md) |  | 2 | 36 | 15.4% |
| [`include/css_chain.h`](modules/include.css_chain.h.md) |  | 4 | 14 | 42.1% |
| [`include/css_color.h`](modules/include.css_color.h.md) |  | 3 | 3 | 42.9% |
| [`include/css_computed.h`](modules/include.css_computed.h.md) |  | 1 | 7 | 55.6% |
| [`include/css_counter.h`](modules/include.css_counter.h.md) |  | 4 | 18 | 39.1% |
| [`include/css_decl.h`](modules/include.css_decl.h.md) |  | 2 | 10 | 15.4% |
| [`include/css_gradient.h`](modules/include.css_gradient.h.md) |  | 4 | 12 | 29.4% |
| [`include/css_import.h`](modules/include.css_import.h.md) |  | 2 | 14 | 70.6% |
| [`include/css_index.h`](modules/include.css_index.h.md) |  | 3 | 5 | 44.4% |
| [`include/css_length.h`](modules/include.css_length.h.md) |  | 5 | 17 | 60.9% |
| [`include/css_mask.h`](modules/include.css_mask.h.md) | CSS Masking 1, alpha gradients only (spec/css_mask.md). | 4 | 5 | 50.0% |
| [`include/css_motion.h`](modules/include.css_motion.h.md) |  | 13 | 28 | 57.1% |
| [`include/css_mq.h`](modules/include.css_mq.h.md) |  | 4 | 7 | 75.0% |
| [`include/css_nest.h`](modules/include.css_nest.h.md) |  | 1 | 5 | 57.1% |
| [`include/css_select.h`](modules/include.css_select.h.md) |  | 12 | 44 | 68.4% |
| [`include/css_text.h`](modules/include.css_text.h.md) |  | 0 | 15 | 0.0% |
| [`include/css_values.h`](modules/include.css_values.h.md) | Single owner of CSS value interpretation for colors and backgrounds. | 0 | 8 | 33.3% |
| [`include/css_vars.h`](modules/include.css_vars.h.md) |  | 4 | 14 | 73.7% |
| [`include/data_refs.h`](modules/include.data_refs.h.md) |  | 3 | 11 | 46.7% |
| [`include/data_url.h`](modules/include.data_url.h.md) |  | 1 | 5 | 28.6% |
| [`include/dbg_core.h`](modules/include.dbg_core.h.md) |  | 8 | 14 | 39.1% |
| [`include/disk_store.h`](modules/include.disk_store.h.md) |  | 1 | 1 | 33.3% |
| [`include/dnr.h`](modules/include.dnr.h.md) |  | 4 | 14 | 26.3% |
| [`include/dnr_redirect.h`](modules/include.dnr_redirect.h.md) |  | 0 | 4 | 60.0% |
| [`include/dnr_regex.h`](modules/include.dnr_regex.h.md) |  | 2 | 11 | 64.3% |
| [`include/doc_title.h`](modules/include.doc_title.h.md) | doc_title -- the <title> of a received document that has not been laid out yet | 0 | 2 | 100.0% |
| [`include/dom.h`](modules/include.dom.h.md) |  | 5 | 44 | 50.0% |
| [`include/dom_debug.h`](modules/include.dom_debug.h.md) |  | 0 | 3 | 75.0% |
| [`include/download.h`](modules/include.download.h.md) |  | 1 | 13 | 46.7% |
| [`include/exact_key.h`](modules/include.exact_key.h.md) | exact_key (ek_) -- a cache key built by OBSERVING every input of what is cached, compared | 1 | 7 | 88.9% |
| [`include/ext_action.h`](modules/include.ext_action.h.md) |  | 2 | 12 | 66.7% |
| [`include/ext_api.h`](modules/include.ext_api.h.md) |  | 7 | 35 | 55.8% |
| [`include/ext_buf.h`](modules/include.ext_buf.h.md) |  | 1 | 4 | 16.7% |
| [`include/ext_host.h`](modules/include.ext_host.h.md) |  | 6 | 13 | 75.0% |
| [`include/ext_inject.h`](modules/include.ext_inject.h.md) |  | 3 | 14 | 55.6% |
| [`include/ext_install.h`](modules/include.ext_install.h.md) |  | 3 | 9 | 23.1% |
| [`include/ext_menu.h`](modules/include.ext_menu.h.md) |  | 6 | 16 | 34.8% |
| [`include/ext_msg.h`](modules/include.ext_msg.h.md) |  | 12 | 20 | 66.7% |
| [`include/ext_persist.h`](modules/include.ext_persist.h.md) |  | 1 | 5 | 28.6% |
| [`include/ext_pin.h`](modules/include.ext_pin.h.md) |  | 4 | 15 | 40.0% |
| [`include/ext_prompt.h`](modules/include.ext_prompt.h.md) |  | 11 | 9 | 23.8% |
| [`include/fb_cmdline.h`](modules/include.fb_cmdline.h.md) |  | 2 | 15 | 61.1% |
| [`include/fb_panes.h`](modules/include.fb_panes.h.md) |  | 3 | 21 | 76.0% |
| [`include/file_grant.h`](modules/include.file_grant.h.md) |  | 1 | 9 | 45.5% |
| [`include/file_picker.h`](modules/include.file_picker.h.md) |  | 4 | 11 | 62.5% |
| [`include/find_text.h`](modules/include.find_text.h.md) |  | 8 | 9 | 44.4% |
| [`include/flat_tree.h`](modules/include.flat_tree.h.md) |  | 1 | 9 | 54.5% |
| [`include/flex_layout.h`](modules/include.flex_layout.h.md) |  | 12 | 44 | 56.1% |
| [`include/fmp4.h`](modules/include.fmp4.h.md) |  | 7 | 6 | 14.3% |
| [`include/form.h`](modules/include.form.h.md) |  | 8 | 5 | 35.7% |
| [`include/frame_broker.h`](modules/include.frame_broker.h.md) |  | 6 | 15 | 31.8% |
| [`include/frame_clock.h`](modules/include.frame_clock.h.md) |  | 2 | 4 | 14.3% |
| [`include/frame_host.h`](modules/include.frame_host.h.md) |  | 3 | 38 | 73.8% |
| [`include/frame_policy.h`](modules/include.frame_policy.h.md) |  | 0 | 3 | 75.0% |
| [`include/freebug.h`](modules/include.freebug.h.md) |  | 4 | 13 | 72.2% |
| [`include/freedom_build.h`](modules/include.freedom_build.h.md) | What this binary was built from: "0.0.86-3-gabc1234+changes (2026-12-22)". | 0 | 0 | 100.0% |
| [`include/freedom_config.h`](modules/include.freedom_config.h.md) |  | 0 | 65 | 83.3% |
| [`include/gl_wire.h`](modules/include.gl_wire.h.md) |  | 9 | 32 | 54.8% |
| [`include/gpu_proc.h`](modules/include.gpu_proc.h.md) |  | 3 | 8 | 66.7% |
| [`include/grid_tracks.h`](modules/include.grid_tracks.h.md) | Column track sizing by content (CSS Grid 1 sections 11.3 to 11.8). | 3 | 2 | 50.0% |
| [`include/group_index.h`](modules/include.group_index.h.md) |  | 0 | 2 | 33.3% |
| [`include/header_ops.h`](modules/include.header_ops.h.md) |  | 2 | 11 | 71.4% |
| [`include/hit_stack.h`](modules/include.hit_stack.h.md) |  | 2 | 4 | 42.9% |
| [`include/hls.h`](modules/include.hls.h.md) |  | 4 | 6 | 54.5% |
| [`include/host_conf.h`](modules/include.host_conf.h.md) |  | 1 | 8 | 60.0% |
| [`include/hostblock.h`](modules/include.hostblock.h.md) |  | 4 | 9 | 57.1% |
| [`include/hostedit.h`](modules/include.hostedit.h.md) |  | 3 | 4 | 62.5% |
| [`include/html_parse.h`](modules/include.html_parse.h.md) |  | 6 | 20 | 51.9% |
| [`include/http_cache.h`](modules/include.http_cache.h.md) |  | 5 | 14 | 25.0% |
| [`include/identity.h`](modules/include.identity.h.md) |  | 3 | 18 | 40.9% |
| [`include/idle_lock.h`](modules/include.idle_lock.h.md) | idle_lock (ilk_) -- when an unused window locks itself (spec/profile.md 7). | 0 | 3 | 75.0% |
| [`include/image_decode.h`](modules/include.image_decode.h.md) |  | 4 | 9 | 42.9% |
| [`include/image_loader.h`](modules/include.image_loader.h.md) |  | 3 | 6 | 60.0% |
| [`include/img_memo.h`](modules/include.img_memo.h.md) |  | 1 | 8 | 30.0% |
| [`include/import_map.h`](modules/include.import_map.h.md) |  | 1 | 8 | 30.0% |
| [`include/inner_scroll.h`](modules/include.inner_scroll.h.md) |  | 4 | 10 | 46.7% |
| [`include/input_queue.h`](modules/include.input_queue.h.md) |  | 4 | 17 | 31.8% |
| [`include/js_addons.h`](modules/include.js_addons.h.md) | js_addons (jam_) -- navigator.mozAddonManager for addons.mozilla.org (spec/ext_prompt.md). | 0 | 1 | 100.0% |
| [`include/js_adopt.h`](modules/include.js_adopt.h.md) |  | 0 | 4 | 40.0% |
| [`include/js_blob.h`](modules/include.js_blob.h.md) |  | 0 | 5 | 83.3% |
| [`include/js_canvas.h`](modules/include.js_canvas.h.md) |  | 0 | 2 | 66.7% |
| [`include/js_clipboard.h`](modules/include.js_clipboard.h.md) | js_clipboard (jcb_) -- a page puts text on the clipboard (spec/js_clipboard.md). | 0 | 1 | 100.0% |
| [`include/js_collection.h`](modules/include.js_collection.h.md) | js_collection -- live HTMLCollection objects (spec/js_collection.md). | 0 | 1 | 100.0% |
| [`include/js_console.h`](modules/include.js_console.h.md) |  | 0 | 2 | 33.3% |
| [`include/js_cookie.h`](modules/include.js_cookie.h.md) |  | 0 | 0 | 0.0% |
| [`include/js_crypto.h`](modules/include.js_crypto.h.md) | js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md). | 0 | 1 | 50.0% |
| [`include/js_csp.h`](modules/include.js_csp.h.md) |  | 0 | 1 | 0.0% |
| [`include/js_cssom.h`](modules/include.js_cssom.h.md) | js_cssom -- CSSStyleDeclaration objects shaped like Firefox's (spec/js_cssom.md). | 0 | 1 | 100.0% |
| [`include/js_cssrule.h`](modules/include.js_cssrule.h.md) |  | 0 | 1 | 50.0% |
| [`include/js_debug.h`](modules/include.js_debug.h.md) |  | 1 | 7 | 55.6% |
| [`include/js_doc_all.h`](modules/include.js_doc_all.h.md) | js_doc_all -- document.all, the one [[IsHTMLDDA]] object of the platform (spec/js_doc_all.md). | 0 | 1 | 50.0% |
| [`include/js_doc_write.h`](modules/include.js_doc_write.h.md) |  | 0 | 1 | 50.0% |
| [`include/js_dom.h`](modules/include.js_dom.h.md) |  | 5 | 22 | 39.3% |
| [`include/js_dynscript.h`](modules/include.js_dynscript.h.md) |  | 0 | 2 | 33.3% |
| [`include/js_env.h`](modules/include.js_env.h.md) |  | 1 | 2 | 25.0% |
| [`include/js_event_model.h`](modules/include.js_event_model.h.md) | js_event_model -- the DOM event interfaces (spec/js_event_model.md). | 0 | 1 | 100.0% |
| [`include/js_event_target.h`](modules/include.js_event_target.h.md) |  | 0 | 1 | 0.0% |
| [`include/js_ext.h`](modules/include.js_ext.h.md) |  | 3 | 17 | 57.1% |
| [`include/js_geom.h`](modules/include.js_geom.h.md) |  | 3 | 26 | 80.0% |
| [`include/js_idl.h`](modules/include.js_idl.h.md) | js_idl -- what the platform's interfaces declare, over the host's own objects (spec/js_idl.md). | 0 | 2 | 100.0% |
| [`include/js_inner_text.h`](modules/include.js_inner_text.h.md) | js_inner_text -- HTMLElement.innerText as rendered (HTML 3.2.7, spec/js_inner_text.md). | 0 | 1 | 100.0% |
| [`include/js_intl.h`](modules/include.js_intl.h.md) |  | 0 | 1 | 50.0% |
| [`include/js_link.h`](modules/include.js_link.h.md) |  | 0 | 3 | 50.0% |
| [`include/js_location.h`](modules/include.js_location.h.md) |  | 0 | 10 | 45.5% |
| [`include/js_media.h`](modules/include.js_media.h.md) |  | 0 | 2 | 33.3% |
| [`include/js_mse.h`](modules/include.js_mse.h.md) |  | 1 | 3 | 20.0% |
| [`include/js_named.h`](modules/include.js_named.h.md) |  | 0 | 2 | 33.3% |
| [`include/js_native.h`](modules/include.js_native.h.md) |  | 0 | 1 | 0.0% |
| [`include/js_navigation.h`](modules/include.js_navigation.h.md) |  | 0 | 1 | 50.0% |
| [`include/js_policy.h`](modules/include.js_policy.h.md) |  | 1 | 5 | 42.9% |
| [`include/js_range.h`](modules/include.js_range.h.md) | js_range -- Range, StaticRange and Selection (DOM Standard 5, spec/js_range.md). | 0 | 1 | 100.0% |
| [`include/js_reflect.h`](modules/include.js_reflect.h.md) |  | 0 | 2 | 66.7% |
| [`include/js_sandbox.h`](modules/include.js_sandbox.h.md) |  | 6 | 38 | 57.8% |
| [`include/js_text.h`](modules/include.js_text.h.md) | js_text -- the page-visible TextDecoder and TextEncoder classes (spec/text_codec.md). | 0 | 1 | 100.0% |
| [`include/js_trusted.h`](modules/include.js_trusted.h.md) |  | 4 | 14 | 42.1% |
| [`include/js_url.h`](modules/include.js_url.h.md) | js_url -- the page-visible URL and URLSearchParams classes (spec/url_whatwg.md). | 0 | 1 | 100.0% |
| [`include/js_wasm.h`](modules/include.js_wasm.h.md) |  | 0 | 1 | 0.0% |
| [`include/js_web.h`](modules/include.js_web.h.md) |  | 0 | 7 | 87.5% |
| [`include/js_web_data.h`](modules/include.js_web_data.h.md) | The host scripts of src/shims, embedded by tools/gen_shims.c in the order the Makefile lists them. | 1 | 0 | 50.0% |
| [`include/js_webaudio.h`](modules/include.js_webaudio.h.md) |  | 1 | 3 | 20.0% |
| [`include/js_webauthn.h`](modules/include.js_webauthn.h.md) | js_webauthn -- WebAuthn as Firefox on Linux answers with no authenticator (spec/js_webauthn.md). | 0 | 1 | 100.0% |
| [`include/js_webgl.h`](modules/include.js_webgl.h.md) |  | 0 | 0 | 0.0% |
| [`include/json_lite.h`](modules/include.json_lite.h.md) |  | 1 | 21 | 73.9% |
| [`include/lazy_load.h`](modules/include.lazy_load.h.md) |  | 0 | 0 | 0.0% |
| [`include/line_break.h`](modules/include.line_break.h.md) | line_break.h - soft wrap opportunities inside a word (UAX 14, as Firefox takes them). | 1 | 5 | 85.7% |
| [`include/link_nav.h`](modules/include.link_nav.h.md) |  | 6 | 4 | 36.4% |
| [`include/link_preview.h`](modules/include.link_preview.h.md) |  | 4 | 1 | 16.7% |
| [`include/link_sheets.h`](modules/include.link_sheets.h.md) |  | 5 | 11 | 52.9% |
| [`include/load_status.h`](modules/include.load_status.h.md) |  | 3 | 5 | 66.7% |
| [`include/local_store.h`](modules/include.local_store.h.md) |  | 2 | 8 | 18.2% |
| [`include/mask_cache.h`](modules/include.mask_cache.h.md) | mask_cache (mkc_) -- 8-bit alpha masks retained across frames (spec/mask_cache.md). | 3 | 7 | 81.8% |
| [`include/media_convert.h`](modules/include.media_convert.h.md) |  | 0 | 7 | 50.0% |
| [`include/media_decoder.h`](modules/include.media_decoder.h.md) |  | 4 | 7 | 75.0% |
| [`include/media_frames.h`](modules/include.media_frames.h.md) |  | 4 | 15 | 40.0% |
| [`include/media_pcm.h`](modules/include.media_pcm.h.md) |  | 2 | 11 | 28.6% |
| [`include/media_probe.h`](modules/include.media_probe.h.md) |  | 4 | 4 | 0.0% |
| [`include/media_probe_audio.h`](modules/include.media_probe_audio.h.md) |  | 0 | 1 | 50.0% |
| [`include/motion.h`](modules/include.motion.h.md) |  | 1 | 6 | 62.5% |
| [`include/mp4_remux.h`](modules/include.mp4_remux.h.md) |  | 2 | 4 | 0.0% |
| [`include/mse_player.h`](modules/include.mse_player.h.md) |  | 3 | 11 | 80.0% |
| [`include/mse_store.h`](modules/include.mse_store.h.md) |  | 8 | 12 | 23.8% |
| [`include/mse_wire.h`](modules/include.mse_wire.h.md) |  | 5 | 18 | 41.7% |
| [`include/msg_port.h`](modules/include.msg_port.h.md) |  | 6 | 9 | 37.5% |
| [`include/nav_token.h`](modules/include.nav_token.h.md) |  | 2 | 10 | 15.4% |
| [`include/net_guard.h`](modules/include.net_guard.h.md) |  | 2 | 6 | 55.6% |
| [`include/net_realm.h`](modules/include.net_realm.h.md) |  | 4 | 5 | 20.0% |
| [`include/os_sandbox.h`](modules/include.os_sandbox.h.md) |  | 4 | 12 | 52.9% |
| [`include/page_load.h`](modules/include.page_load.h.md) |  | 4 | 8 | 38.5% |
| [`include/page_menu.h`](modules/include.page_menu.h.md) |  | 9 | 8 | 38.9% |
| [`include/page_view.h`](modules/include.page_view.h.md) |  | 22 | 153 | 56.2% |
| [`include/pdf_export.h`](modules/include.pdf_export.h.md) |  | 1 | 8 | 30.0% |
| [`include/perf_trace.h`](modules/include.perf_trace.h.md) |  | 5 | 11 | 52.9% |
| [`include/popup_link.h`](modules/include.popup_link.h.md) |  | 6 | 9 | 50.0% |
| [`include/pq_seal.h`](modules/include.pq_seal.h.md) |  | 2 | 5 | 12.5% |
| [`include/prefetch.h`](modules/include.prefetch.h.md) |  | 11 | 17 | 51.7% |
| [`include/prefs.h`](modules/include.prefs.h.md) |  | 4 | 15 | 50.0% |
| [`include/pres_hints.h`](modules/include.pres_hints.h.md) | pres_hints (ph_) -- HTML presentational attributes as zero-specificity style. | 1 | 15 | 82.4% |
| [`include/profile.h`](modules/include.profile.h.md) |  | 3 | 9 | 38.5% |
| [`include/psl_data.h`](modules/include.psl_data.h.md) |  | 0 | 0 | 0.0% |
| [`include/render_doc.h`](modules/include.render_doc.h.md) |  | 6 | 30 | 48.6% |
| [`include/render_policy.h`](modules/include.render_policy.h.md) |  | 3 | 5 | 77.8% |
| [`include/renderer.h`](modules/include.renderer.h.md) |  | 3 | 3 | 14.3% |
| [`include/req_meta.h`](modules/include.req_meta.h.md) | req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md). | 1 | 23 | 52.0% |
| [`include/request_policy.h`](modules/include.request_policy.h.md) |  | 1 | 13 | 66.7% |
| [`include/resource_gate.h`](modules/include.resource_gate.h.md) | resource_gate (rsg_) -- X-Content-Type-Options and the Cross-Origin-*-Policy headers (spec/resource_gate.md). | 1 | 4 | 83.3% |
| [`include/scroll_req.h`](modules/include.scroll_req.h.md) |  | 7 | 6 | 35.7% |
| [`include/secure_fetch.h`](modules/include.secure_fetch.h.md) |  | 10 | 42 | 49.1% |
| [`include/sel_syntax.h`](modules/include.sel_syntax.h.md) | sel_syntax (sx_) -- is a selectors string well formed? | 0 | 2 | 66.7% |
| [`include/select_menu.h`](modules/include.select_menu.h.md) |  | 4 | 16 | 52.4% |
| [`include/settings_page.h`](modules/include.settings_page.h.md) |  | 21 | 19 | 65.9% |
| [`include/sha2.h`](modules/include.sha2.h.md) |  | 1 | 4 | 50.0% |
| [`include/sheet_cache.h`](modules/include.sheet_cache.h.md) |  | 5 | 9 | 73.3% |
| [`include/shm_slots.h`](modules/include.shm_slots.h.md) |  | 2 | 4 | 42.9% |
| [`include/smooth_scroll.h`](modules/include.smooth_scroll.h.md) |  | 2 | 6 | 11.1% |
| [`include/sri.h`](modules/include.sri.h.md) |  | 0 | 3 | 75.0% |
| [`include/style_set.h`](modules/include.style_set.h.md) |  | 0 | 1 | 50.0% |
| [`include/subreq_batch.h`](modules/include.subreq_batch.h.md) |  | 4 | 12 | 64.7% |
| [`include/svg_paint.h`](modules/include.svg_paint.h.md) |  | 0 | 3 | 50.0% |
| [`include/svg_raster.h`](modules/include.svg_raster.h.md) |  | 0 | 5 | 66.7% |
| [`include/svg_render.h`](modules/include.svg_render.h.md) |  | 15 | 18 | 41.2% |
| [`include/tab.h`](modules/include.tab.h.md) |  | 19 | 83 | 50.5% |
| [`include/table_layout.h`](modules/include.table_layout.h.md) | table_layout (tl_) -- used column widths of a table (automatic table layout). | 2 | 9 | 66.7% |
| [`include/text_case.h`](modules/include.text_case.h.md) | Case mapping for text-transform and synthesized small caps (spec/text_case.md). | 1 | 6 | 75.0% |
| [`include/text_codec.h`](modules/include.text_codec.h.md) |  | 4 | 2 | 57.1% |
| [`include/text_select.h`](modules/include.text_select.h.md) |  | 7 | 10 | 44.4% |
| [`include/text_shape.h`](modules/include.text_shape.h.md) |  | 6 | 25 | 75.0% |
| [`include/textfield.h`](modules/include.textfield.h.md) |  | 3 | 24 | 39.3% |
| [`include/tls_impersonate.h`](modules/include.tls_impersonate.h.md) |  | 4 | 18 | 30.4% |
| [`include/ui.h`](modules/include.ui.h.md) |  | 9 | 12 | 36.4% |
| [`include/url.h`](modules/include.url.h.md) |  | 4 | 16 | 47.6% |
| [`include/url_clean.h`](modules/include.url_clean.h.md) | url_clean (ucl_) -- an address without the per-person click identifiers of ad networks (spec/url_clean.md). | 0 | 1 | 100.0% |
| [`include/url_whatwg.h`](modules/include.url_whatwg.h.md) |  | 5 | 3 | 33.3% |
| [`include/utf8_step.h`](modules/include.utf8_step.h.md) |  | 0 | 7 | 75.0% |
| [`include/util.h`](modules/include.util.h.md) | util.h — shared pure helpers (no I/O except where noted). | 0 | 5 | 33.3% |
| [`include/video_controls.h`](modules/include.video_controls.h.md) |  | 5 | 19 | 56.0% |
| [`include/video_pick.h`](modules/include.video_pick.h.md) | Which video a click plays (spec/video_pick.md). | 0 | 4 | 80.0% |
| [`include/video_scan.h`](modules/include.video_scan.h.md) | First `.m3u8` (else `.mp4`) URL written in a document's bytes, scripts included: a player page | 0 | 2 | 66.7% |
| [`include/view_check.h`](modules/include.view_check.h.md) |  | 0 | 1 | 50.0% |
| [`include/wa_dsp.h`](modules/include.wa_dsp.h.md) |  | 0 | 13 | 42.9% |
| [`include/wamr_glue.h`](modules/include.wamr_glue.h.md) |  | 2 | 7 | 70.0% |
| [`include/web_audio.h`](modules/include.web_audio.h.md) |  | 4 | 35 | 32.5% |
| [`include/web_request.h`](modules/include.web_request.h.md) |  | 2 | 20 | 60.9% |
| [`include/web_storage.h`](modules/include.web_storage.h.md) |  | 2 | 14 | 64.7% |
| [`include/web_store.h`](modules/include.web_store.h.md) |  | 1 | 6 | 37.5% |
| [`include/webcaps.h`](modules/include.webcaps.h.md) |  | 4 | 3 | 75.0% |
| [`include/webcrypto.h`](modules/include.webcrypto.h.md) | webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes. | 0 | 25 | 61.5% |
| [`include/webcrypto_rsa.h`](modules/include.webcrypto_rsa.h.md) | webcrypto_rsa (wrs_) -- the RSA half of crypto.subtle (spec/webcrypto.md, "RSA"), over bytes. | 4 | 14 | 52.6% |
| [`include/webext.h`](modules/include.webext.h.md) |  | 8 | 39 | 56.2% |
| [`include/webext_store.h`](modules/include.webext_store.h.md) |  | 4 | 34 | 71.8% |
| [`include/webfont.h`](modules/include.webfont.h.md) |  | 5 | 21 | 40.7% |
| [`include/webfont_load.h`](modules/include.webfont_load.h.md) |  | 1 | 6 | 37.5% |
| [`include/wire_identity.h`](modules/include.wire_identity.h.md) | The connection says what the User-Agent says (spec/wire_identity.md): Firefox 153's TLS | 2 | 23 | 46.2% |
| [`include/wire_tls.h`](modules/include.wire_tls.h.md) | OpenSSL glue of spec/wire_identity.md section 2.1: shapes an SSL_CTX into Firefox 153's ClientHello. | 1 | 1 | 33.3% |
| [`include/wl_display.h`](modules/include.wl_display.h.md) |  | 0 | 5 | 33.3% |
| [`include/wl_guard.h`](modules/include.wl_guard.h.md) |  | 2 | 2 | 60.0% |
| [`include/ws_hub.h`](modules/include.ws_hub.h.md) |  | 1 | 13 | 73.3% |
| [`include/xfer_loop.h`](modules/include.xfer_loop.h.md) |  | 0 | 1 | 50.0% |
| [`include/zip_read.h`](modules/include.zip_read.h.md) |  | 1 | 10 | 50.0% |
| [`include/zoom.h`](modules/include.zoom.h.md) |  | 0 | 9 | 60.0% |

### `src`

| Module | Summary | Types | Callables | Coverage |
|---|---|---|---|---|
| [`src/about_page.c`](modules/src.about_page.c.md) |  | 1 | 3 | 40.0% |
| [`src/addon_api.c`](modules/src.addon_api.c.md) | addon_api -- see include/addon_api.h and spec/ext_prompt.md. | 0 | 3 | 75.0% |
| [`src/anchor.c`](modules/src.anchor.c.md) | anchor.c — the indicated part of a document and where it sits (spec/anchor.md). | 0 | 6 | 71.4% |
| [`src/anti_fp.c`](modules/src.anti_fp.c.md) |  | 0 | 22 | 73.9% |
| [`src/app_menu.c`](modules/src.app_menu.c.md) |  | 0 | 7 | 62.5% |
| [`src/audio_sink.c`](modules/src.audio_sink.c.md) |  | 0 | 6 | 42.9% |
| [`src/block_flow.c`](modules/src.block_flow.c.md) | block_flow (bf_) -- vertical margin collapsing. | 0 | 3 | 50.0% |
| [`src/blur_cache.c`](modules/src.blur_cache.c.md) |  | 2 | 5 | 37.5% |
| [`src/bookmark_io.c`](modules/src.bookmark_io.c.md) |  | 7 | 5 | 46.2% |
| [`src/bookmark_page.c`](modules/src.bookmark_page.c.md) |  | 2 | 14 | 17.6% |
| [`src/bookmarks.c`](modules/src.bookmarks.c.md) |  | 4 | 24 | 20.7% |
| [`src/border_collapse.c`](modules/src.border_collapse.c.md) | border_collapse.c - see border_collapse.h and spec/border_collapse.md. | 0 | 2 | 66.7% |
| [`src/box_blur.c`](modules/src.box_blur.c.md) |  | 0 | 5 | 33.3% |
| [`src/box_hit.c`](modules/src.box_hit.c.md) |  | 0 | 3 | 25.0% |
| [`src/box_style.c`](modules/src.box_style.c.md) |  | 2 | 43 | 32.6% |
| [`src/box_tree.c`](modules/src.box_tree.c.md) |  | 2 | 23 | 57.7% |
| [`src/browser.c`](modules/src.browser.c.md) |  | 0 | 41 | 26.2% |
| [`src/cached_fetch.c`](modules/src.cached_fetch.c.md) |  | 0 | 6 | 28.6% |
| [`src/canvas2d.c`](modules/src.canvas2d.c.md) |  | 5 | 53 | 20.3% |
| [`src/canvas_text.c`](modules/src.canvas_text.c.md) |  | 5 | 4 | 50.0% |
| [`src/canvas_text_wire.c`](modules/src.canvas_text_wire.c.md) | The bounds of canvas_text's wire, checked on both sides: no font library here. | 0 | 2 | 100.0% |
| [`src/cert_log.c`](modules/src.cert_log.c.md) | cert_log -- see include/cert_log.h and spec/cert_log.md. | 0 | 10 | 54.5% |
| [`src/cert_log_known.c`](modules/src.cert_log_known.c.md) | Generated by `make cert-logs` from Firefox's CTKnownLogs.h (MPL 2.0) and the public roots. | 0 | 1 | 100.0% |
| [`src/cert_status.c`](modules/src.cert_status.c.md) | cert_status -- see include/cert_status.h and spec/cert_status.md. | 0 | 6 | 71.4% |
| [`src/chrome_layout.c`](modules/src.chrome_layout.c.md) | chrome_layout -- browser chrome geometry + identity badge. spec/chrome_layout.md | 0 | 20 | 76.2% |
| [`src/clip_shape.c`](modules/src.clip_shape.c.md) | clip_shape -- see include/clip_shape.h and spec/clip_shape.md. | 0 | 5 | 83.3% |
| [`src/compositor.c`](modules/src.compositor.c.md) |  | 0 | 9 | 60.0% |
| [`src/cookie.c`](modules/src.cookie.c.md) |  | 0 | 13 | 64.3% |
| [`src/cookie_jar.c`](modules/src.cookie_jar.c.md) | --- ephemeral cookie jars (in-memory, zero persistence, Zero Knowledge) --- | 3 | 14 | 72.2% |
| [`src/csp.c`](modules/src.csp.c.md) |  | 0 | 2 | 66.7% |
| [`src/csp_internal.h`](modules/src.csp_internal.h.md) | The tokens of a serialized policy, shared by csp.c and csp_match.c. | 1 | 7 | 33.3% |
| [`src/csp_match.c`](modules/src.csp_match.c.md) |  | 6 | 9 | 37.5% |
| [`src/csp_request.c`](modules/src.csp_request.c.md) | csp_request -- see include/csp_request.h and spec/csp.md. | 0 | 2 | 100.0% |
| [`src/css.c`](modules/src.css.c.md) |  | 0 | 93 | 45.7% |
| [`src/css_atrule.c`](modules/src.css_atrule.c.md) |  | 0 | 5 | 66.7% |
| [`src/css_bg_layers.c`](modules/src.css_bg_layers.c.md) | The layers of `background` (CSS Backgrounds 3 section 2.4). | 0 | 6 | 71.4% |
| [`src/css_box.c`](modules/src.css_box.c.md) |  | 3 | 38 | 50.0% |
| [`src/css_cascade.c`](modules/src.css_cascade.c.md) |  | 0 | 12 | 38.5% |
| [`src/css_chain.c`](modules/src.css_chain.c.md) |  | 3 | 23 | 44.4% |
| [`src/css_color.c`](modules/src.css_color.c.md) |  | 4 | 12 | 41.2% |
| [`src/css_computed.c`](modules/src.css_computed.c.md) |  | 1 | 7 | 33.3% |
| [`src/css_computed_more.c`](modules/src.css_computed_more.c.md) |  | 2 | 5 | 50.0% |
| [`src/css_counter.c`](modules/src.css_counter.c.md) |  | 3 | 29 | 36.4% |
| [`src/css_dispatch.c`](modules/src.css_dispatch.c.md) |  | 0 | 8 | 22.2% |
| [`src/css_expand.c`](modules/src.css_expand.c.md) |  | 0 | 29 | 63.3% |
| [`src/css_expand_fx.c`](modules/src.css_expand_fx.c.md) |  | 0 | 35 | 44.4% |
| [`src/css_gradient.c`](modules/src.css_gradient.c.md) |  | 0 | 17 | 22.2% |
| [`src/css_has.c`](modules/src.css_has.c.md) |  | 0 | 4 | 60.0% |
| [`src/css_import.c`](modules/src.css_import.c.md) | css_import -- @import prelude reader (spec/css_import.md). | 0 | 6 | 71.4% |
| [`src/css_index.c`](modules/src.css_index.c.md) | css_index -- see include/css_index.h and spec/css_index.md. | 1 | 4 | 100.0% |
| [`src/css_internal.h`](modules/src.css_internal.h.md) |  | 8 | 197 | 15.0% |
| [`src/css_keyframes.c`](modules/src.css_keyframes.c.md) |  | 0 | 8 | 66.7% |
| [`src/css_length.c`](modules/src.css_length.c.md) |  | 0 | 14 | 33.3% |
| [`src/css_mask.c`](modules/src.css_mask.c.md) |  | 0 | 6 | 42.9% |
| [`src/css_motion.c`](modules/src.css_motion.c.md) | css_motion (cmo_) -- implementation. | 0 | 21 | 63.6% |
| [`src/css_mq.c`](modules/src.css_mq.c.md) |  | 3 | 11 | 33.3% |
| [`src/css_nest.c`](modules/src.css_nest.c.md) |  | 4 | 4 | 33.3% |
| [`src/css_number.c`](modules/src.css_number.c.md) |  | 1 | 2 | 25.0% |
| [`src/css_rebase.c`](modules/src.css_rebase.c.md) |  | 0 | 18 | 26.3% |
| [`src/css_select.c`](modules/src.css_select.c.md) |  | 6 | 26 | 57.6% |
| [`src/css_text.c`](modules/src.css_text.c.md) | --- text-presentation extensions (Hito 23b-6) --- | 0 | 13 | 71.4% |
| [`src/css_transform.c`](modules/src.css_transform.c.md) |  | 0 | 2 | 33.3% |
| [`src/css_values.c`](modules/src.css_values.c.md) |  | 0 | 9 | 20.0% |
| [`src/css_vars.c`](modules/src.css_vars.c.md) |  | 0 | 8 | 55.6% |
| [`src/data_refs.c`](modules/src.data_refs.c.md) | data_refs -- see include/data_refs.h and spec/data_refs.md. | 0 | 7 | 62.5% |
| [`src/data_url.c`](modules/src.data_url.c.md) |  | 0 | 5 | 16.7% |
| [`src/dbg_core.c`](modules/src.dbg_core.c.md) |  | 0 | 9 | 60.0% |
| [`src/disk_store.c`](modules/src.disk_store.c.md) |  | 0 | 4 | 20.0% |
| [`src/dnr.c`](modules/src.dnr.c.md) | Within one priority: allow = allowAllRequests > block > upgradeScheme > redirect. | 13 | 17 | 29.0% |
| [`src/dnr_redirect.c`](modules/src.dnr_redirect.c.md) | dnr_redirect -- see include/dnr_redirect.h and spec/dnr_redirect.md. | 2 | 5 | 50.0% |
| [`src/dnr_regex.c`](modules/src.dnr_regex.c.md) |  | 15 | 12 | 28.6% |
| [`src/doc_title.c`](modules/src.doc_title.c.md) | doc_title -- the <title> of a received document that has not been laid out yet. | 1 | 4 | 33.3% |
| [`src/dom.c`](modules/src.dom.c.md) |  | 9 | 69 | 24.1% |
| [`src/dom_debug.c`](modules/src.dom_debug.c.md) |  | 1 | 2 | 75.0% |
| [`src/download.c`](modules/src.download.c.md) |  | 0 | 13 | 50.0% |
| [`src/emoji_pres.inc`](modules/src.emoji_pres.inc.md) | Generated by make emoji-table from Unicode 17.0 (Emoji_Presentation). | 0 | 0 | 100.0% |
| [`src/exact_key.c`](modules/src.exact_key.c.md) |  | 0 | 6 | 85.7% |
| [`src/ext_action.c`](modules/src.ext_action.c.md) | ext_action (xc_) -- the toolbar button of an extension. spec/ext_action.md. | 3 | 8 | 66.7% |
| [`src/ext_api.c`](modules/src.ext_api.c.md) |  | 17 | 25 | 39.5% |
| [`src/ext_host.c`](modules/src.ext_host.c.md) |  | 5 | 12 | 61.1% |
| [`src/ext_inject.c`](modules/src.ext_inject.c.md) |  | 5 | 9 | 26.7% |
| [`src/ext_install.c`](modules/src.ext_install.c.md) |  | 0 | 5 | 50.0% |
| [`src/ext_menu.c`](modules/src.ext_menu.c.md) | ext_menu (xu_) -- contextMenus items of an extension. spec/ext_menu.md. | 4 | 10 | 33.3% |
| [`src/ext_msg.c`](modules/src.ext_msg.c.md) |  | 0 | 14 | 53.3% |
| [`src/ext_persist.c`](modules/src.ext_persist.c.md) |  | 0 | 4 | 20.0% |
| [`src/ext_pin.c`](modules/src.ext_pin.c.md) | ext_pin -- see include/ext_pin.h and spec/ext_install.md. | 0 | 8 | 77.8% |
| [`src/ext_prompt.c`](modules/src.ext_prompt.c.md) | ext_prompt -- see include/ext_prompt.h and spec/ext_prompt.md. | 1 | 14 | 25.0% |
| [`src/fb_cmdline.c`](modules/src.fb_cmdline.c.md) |  | 0 | 11 | 66.7% |
| [`src/fb_panes.c`](modules/src.fb_panes.c.md) |  | 0 | 15 | 81.2% |
| [`src/file_grant.c`](modules/src.file_grant.c.md) |  | 3 | 6 | 40.0% |
| [`src/file_picker.c`](modules/src.file_picker.c.md) |  | 0 | 19 | 55.0% |
| [`src/find_text.c`](modules/src.find_text.c.md) | find_text (ft_) -- find in page over the rendered text. spec/find_text.md. | 0 | 6 | 71.4% |
| [`src/flat_tree.c`](modules/src.flat_tree.c.md) |  | 2 | 2 | 40.0% |
| [`src/flex_layout.c`](modules/src.flex_layout.c.md) |  | 0 | 35 | 41.7% |
| [`src/fmp4.c`](modules/src.fmp4.c.md) |  | 5 | 11 | 11.8% |
| [`src/form.c`](modules/src.form.c.md) |  | 1 | 4 | 0.0% |
| [`src/frame_broker.c`](modules/src.frame_broker.c.md) |  | 0 | 9 | 60.0% |
| [`src/frame_clock.c`](modules/src.frame_clock.c.md) |  | 0 | 4 | 0.0% |
| [`src/frame_host.c`](modules/src.frame_host.c.md) |  | 5 | 39 | 66.7% |
| [`src/frame_policy.c`](modules/src.frame_policy.c.md) |  | 0 | 3 | 75.0% |
| [`src/freebug.c`](modules/src.freebug.c.md) |  | 0 | 9 | 70.0% |
| [`src/freedom.c`](modules/src.freedom.c.md) |  | 5 | 17 | 21.7% |
| [`src/gl_wire.c`](modules/src.gl_wire.c.md) |  | 2 | 13 | 50.0% |
| [`src/gpu_exec.c`](modules/src.gpu_exec.c.md) |  | 5 | 8 | 28.6% |
| [`src/gpu_proc.c`](modules/src.gpu_proc.c.md) |  | 1 | 7 | 44.4% |
| [`src/grid_tracks.c`](modules/src.grid_tracks.c.md) |  | 3 | 4 | 25.0% |
| [`src/group_index.c`](modules/src.group_index.c.md) | group_index (gi_) -- spec/group_index.md. | 0 | 1 | 100.0% |
| [`src/header_ops.c`](modules/src.header_ops.c.md) |  | 0 | 9 | 70.0% |
| [`src/hit_stack.c`](modules/src.hit_stack.c.md) |  | 4 | 2 | 42.9% |
| [`src/hls.c`](modules/src.hls.c.md) |  | 0 | 13 | 14.3% |
| [`src/host_conf.c`](modules/src.host_conf.c.md) |  | 0 | 11 | 41.7% |
| [`src/hostblock.c`](modules/src.hostblock.c.md) |  | 2 | 13 | 50.0% |
| [`src/hostedit.c`](modules/src.hostedit.c.md) |  | 1 | 5 | 28.6% |
| [`src/html_parse.c`](modules/src.html_parse.c.md) |  | 1 | 19 | 47.6% |
| [`src/http_cache.c`](modules/src.http_cache.c.md) |  | 2 | 20 | 17.4% |
| [`src/identity.c`](modules/src.identity.c.md) |  | 0 | 14 | 46.7% |
| [`src/idle_lock.c`](modules/src.idle_lock.c.md) | idle_lock -- see include/idle_lock.h. | 0 | 3 | 75.0% |
| [`src/image_decode.c`](modules/src.image_decode.c.md) |  | 3 | 13 | 35.3% |
| [`src/image_loader.c`](modules/src.image_loader.c.md) |  | 2 | 6 | 44.4% |
| [`src/img_memo.c`](modules/src.img_memo.c.md) |  | 2 | 8 | 36.4% |
| [`src/import_map.c`](modules/src.import_map.c.md) |  | 4 | 6 | 45.5% |
| [`src/inner_scroll.c`](modules/src.inner_scroll.c.md) | inner_scroll — offsets of the scroll containers inside a page (spec/inner_scroll.md). | 0 | 8 | 66.7% |
| [`src/input_queue.c`](modules/src.input_queue.c.md) |  | 0 | 9 | 60.0% |
| [`src/js_addons.c`](modules/src.js_addons.c.md) |  | 0 | 1 | 50.0% |
| [`src/js_adopt.c`](modules/src.js_adopt.c.md) |  | 0 | 2 | 33.3% |
| [`src/js_blob.c`](modules/src.js_blob.c.md) |  | 3 | 4 | 25.0% |
| [`src/js_canvas.c`](modules/src.js_canvas.c.md) |  | 5 | 6 | 33.3% |
| [`src/js_clipboard.c`](modules/src.js_clipboard.c.md) |  | 0 | 1 | 50.0% |
| [`src/js_collection.c`](modules/src.js_collection.c.md) |  | 0 | 1 | 50.0% |
| [`src/js_console.c`](modules/src.js_console.c.md) |  | 0 | 2 | 33.3% |
| [`src/js_cookie.c`](modules/src.js_cookie.c.md) |  | 2 | 1 | 25.0% |
| [`src/js_crypto.c`](modules/src.js_crypto.c.md) | js_crypto -- crypto.subtle over the webcrypto primitives (spec/webcrypto.md). | 0 | 2 | 33.3% |
| [`src/js_csp.c`](modules/src.js_csp.c.md) |  | 0 | 1 | 0.0% |
| [`src/js_css_props.inc`](modules/src.js_css_props.inc.md) |  | 0 | 4 | 20.0% |
| [`src/js_cssom.c`](modules/src.js_cssom.c.md) |  | 0 | 2 | 33.3% |
| [`src/js_cssrule.c`](modules/src.js_cssrule.c.md) |  | 0 | 1 | 50.0% |
| [`src/js_custom_elements.c`](modules/src.js_custom_elements.c.md) |  | 0 | 1 | 0.0% |
| [`src/js_custom_elements.h`](modules/src.js_custom_elements.h.md) | Private to js_dom.c: installs Custom Elements v1 (spec/js_custom_elements.md) on top of the document facade. | 0 | 1 | 50.0% |
| [`src/js_debug.c`](modules/src.js_debug.c.md) |  | 6 | 12 | 26.3% |
| [`src/js_doc_all.c`](modules/src.js_doc_all.c.md) |  | 0 | 1 | 0.0% |
| [`src/js_doc_write.c`](modules/src.js_doc_write.c.md) |  | 0 | 1 | 50.0% |
| [`src/js_dom.c`](modules/src.js_dom.c.md) |  | 1 | 31 | 6.1% |
| [`src/js_dom_ext.c`](modules/src.js_dom_ext.c.md) |  | 0 | 10 | 9.1% |
| [`src/js_dom_ext.h`](modules/src.js_dom_ext.h.md) | Private to js_dom.c / js_dom_ext.c: installs the DOM Standard extras (tree | 0 | 1 | 50.0% |
| [`src/js_dom_internal.h`](modules/src.js_dom_internal.h.md) | Private to the js_dom family (js_dom.c, js_fetch.c, js_events.c, js_embed.c): the context accessors every native needs. | 0 | 4 | 60.0% |
| [`src/js_dynscript.c`](modules/src.js_dynscript.c.md) |  | 0 | 5 | 33.3% |
| [`src/js_embed.c`](modules/src.js_embed.c.md) |  | 0 | 4 | 40.0% |
| [`src/js_env.c`](modules/src.js_env.c.md) |  | 0 | 7 | 0.0% |
| [`src/js_event_model.c`](modules/src.js_event_model.c.md) |  | 0 | 1 | 50.0% |
| [`src/js_event_target.c`](modules/src.js_event_target.c.md) |  | 2 | 1 | 25.0% |
| [`src/js_events.c`](modules/src.js_events.c.md) |  | 1 | 13 | 26.7% |
| [`src/js_ext.c`](modules/src.js_ext.c.md) |  | 1 | 10 | 50.0% |
| [`src/js_fetch.c`](modules/src.js_fetch.c.md) |  | 0 | 7 | 25.0% |
| [`src/js_geom.c`](modules/src.js_geom.c.md) |  | 2 | 16 | 73.7% |
| [`src/js_idl.c`](modules/src.js_idl.c.md) |  | 0 | 2 | 66.7% |
| [`src/js_idl_len.inc`](modules/src.js_idl_len.inc.md) | Generated by tools/idl_lengths.py from Firefox 153 (make idl-lengths). | 0 | 0 | 100.0% |
| [`src/js_idl_parent.inc`](modules/src.js_idl_parent.inc.md) | Generated by tools/idl_parents.py from Firefox 153 (make idl-parents). | 0 | 0 | 100.0% |
| [`src/js_inner_text.c`](modules/src.js_inner_text.c.md) |  | 0 | 1 | 50.0% |
| [`src/js_intl.c`](modules/src.js_intl.c.md) |  | 0 | 1 | 50.0% |
| [`src/js_link.c`](modules/src.js_link.c.md) |  | 2 | 4 | 71.4% |
| [`src/js_location.c`](modules/src.js_location.c.md) |  | 0 | 9 | 40.0% |
| [`src/js_location_internal.h`](modules/src.js_location_internal.h.md) | Private to js_dom.c / js_location.c: the dom.histTarget native lives with the | 0 | 1 | 50.0% |
| [`src/js_media.c`](modules/src.js_media.c.md) |  | 3 | 2 | 50.0% |
| [`src/js_mse.c`](modules/src.js_mse.c.md) |  | 5 | 4 | 10.0% |
| [`src/js_named.c`](modules/src.js_named.c.md) |  | 0 | 2 | 33.3% |
| [`src/js_native.c`](modules/src.js_native.c.md) |  | 0 | 5 | 16.7% |
| [`src/js_native_internal.h`](modules/src.js_native_internal.h.md) |  | 1 | 1 | 33.3% |
| [`src/js_navigation.c`](modules/src.js_navigation.c.md) | L is js_location's side: list(), at(), href(), target(url), hop(kind,state,url), nav(url,replace), go(delta), ahead() (the deltas asked for and not yet... | 4 | 1 | 50.0% |
| [`src/js_policy.c`](modules/src.js_policy.c.md) |  | 0 | 5 | 50.0% |
| [`src/js_range.c`](modules/src.js_range.c.md) |  | 0 | 1 | 50.0% |
| [`src/js_reflect.c`](modules/src.js_reflect.c.md) |  | 0 | 2 | 66.7% |
| [`src/js_repl.c`](modules/src.js_repl.c.md) |  | 0 | 3 | 0.0% |
| [`src/js_sandbox.c`](modules/src.js_sandbox.c.md) |  | 3 | 40 | 43.2% |
| [`src/js_text.c`](modules/src.js_text.c.md) |  | 2 | 1 | 25.0% |
| [`src/js_trusted.c`](modules/src.js_trusted.c.md) |  | 1 | 17 | 31.6% |
| [`src/js_url.c`](modules/src.js_url.c.md) |  | 2 | 1 | 25.0% |
| [`src/js_wasm.c`](modules/src.js_wasm.c.md) |  | 5 | 1 | 0.0% |
| [`src/js_web.c`](modules/src.js_web.c.md) |  | 2 | 6 | 66.7% |
| [`src/js_webaudio.c`](modules/src.js_webaudio.c.md) |  | 2 | 14 | 11.8% |
| [`src/js_webauthn.c`](modules/src.js_webauthn.c.md) |  | 0 | 1 | 50.0% |
| [`src/js_webgl.c`](modules/src.js_webgl.c.md) |  | 3 | 1 | 0.0% |
| [`src/js_webgl_consts.h`](modules/src.js_webgl_consts.h.md) | WebGL constants (generated once from the GLES 2/3 headers plus the WebGL-only names). | 0 | 0 | 100.0% |
| [`src/json_lite.c`](modules/src.json_lite.c.md) |  | 5 | 16 | 63.6% |
| [`src/line_break.c`](modules/src.line_break.c.md) | line_break.c - see line_break.h and spec/line_break.md. | 1 | 10 | 91.7% |
| [`src/link_nav.c`](modules/src.link_nav.c.md) |  | 0 | 2 | 33.3% |
| [`src/link_preview.c`](modules/src.link_preview.c.md) | link_preview -- the status-strip description of a hovered link (spec/link_preview.md). | 1 | 1 | 66.7% |
| [`src/link_sheets.c`](modules/src.link_sheets.c.md) |  | 1 | 12 | 57.1% |
| [`src/load_status.c`](modules/src.load_status.c.md) | load_status -- see include/load_status.h and spec/load_status.md. | 0 | 4 | 80.0% |
| [`src/local_store.c`](modules/src.local_store.c.md) |  | 0 | 28 | 17.2% |
| [`src/mask_cache.c`](modules/src.mask_cache.c.md) |  | 3 | 7 | 72.7% |
| [`src/media_convert.c`](modules/src.media_convert.c.md) | media_convert -- decoded AVFrame to wire bytes. | 0 | 7 | 75.0% |
| [`src/media_decoder.c`](modules/src.media_decoder.c.md) |  | 3 | 6 | 30.0% |
| [`src/media_frames.c`](modules/src.media_frames.c.md) |  | 0 | 7 | 62.5% |
| [`src/media_frames_run.c`](modules/src.media_frames_run.c.md) |  | 0 | 3 | 75.0% |
| [`src/media_pcm.c`](modules/src.media_pcm.c.md) |  | 0 | 5 | 33.3% |
| [`src/media_probe.c`](modules/src.media_probe.c.md) |  | 4 | 1 | 0.0% |
| [`src/media_probe_audio.c`](modules/src.media_probe_audio.c.md) |  | 2 | 3 | 33.3% |
| [`src/motion.c`](modules/src.motion.c.md) | motion (mo_) -- implementation. | 5 | 6 | 41.7% |
| [`src/mp4_remux.c`](modules/src.mp4_remux.c.md) |  | 7 | 6 | 21.4% |
| [`src/mse_player.c`](modules/src.mse_player.c.md) |  | 6 | 21 | 50.0% |
| [`src/mse_store.c`](modules/src.mse_store.c.md) |  | 0 | 8 | 33.3% |
| [`src/mse_wire.c`](modules/src.mse_wire.c.md) |  | 0 | 6 | 28.6% |
| [`src/msg_port.c`](modules/src.msg_port.c.md) |  | 0 | 6 | 71.4% |
| [`src/nav_token.c`](modules/src.nav_token.c.md) | nav_token -- per-tab navigation identity shared with fetch threads. spec/nav_token.md | 1 | 11 | 15.4% |
| [`src/net_guard.c`](modules/src.net_guard.c.md) | net_guard -- see include/net_guard.h and spec/net_guard.md. | 0 | 9 | 50.0% |
| [`src/net_realm.c`](modules/src.net_realm.c.md) |  | 0 | 7 | 25.0% |
| [`src/os_sandbox.c`](modules/src.os_sandbox.c.md) |  | 0 | 45 | 32.6% |
| [`src/page_load.c`](modules/src.page_load.c.md) |  | 2 | 12 | 40.0% |
| [`src/page_menu.c`](modules/src.page_menu.c.md) | page_menu (pm_) -- the right-click menu. spec/page_menu.md. | 1 | 7 | 44.4% |
| [`src/page_view.c`](modules/src.page_view.c.md) |  | 0 | 95 | 60.4% |
| [`src/page_view_internal.h`](modules/src.page_view_internal.h.md) |  | 26 | 227 | 36.6% |
| [`src/pdf_export.c`](modules/src.pdf_export.c.md) |  | 0 | 4 | 20.0% |
| [`src/perf_trace.c`](modules/src.perf_trace.c.md) |  | 0 | 11 | 75.0% |
| [`src/popup_link.c`](modules/src.popup_link.c.md) |  | 0 | 6 | 71.4% |
| [`src/pq_seal.c`](modules/src.pq_seal.c.md) |  | 1 | 8 | 10.0% |
| [`src/prefetch.c`](modules/src.prefetch.c.md) |  | 1 | 12 | 42.9% |
| [`src/prefs.c`](modules/src.prefs.c.md) |  | 0 | 14 | 46.7% |
| [`src/pres_hints.c`](modules/src.pres_hints.c.md) | pres_hints (ph_) -- see include/pres_hints.h and spec/pres_hints.md. | 0 | 11 | 83.3% |
| [`src/profile.c`](modules/src.profile.c.md) |  | 2 | 14 | 29.4% |
| [`src/pv_canvas.c`](modules/src.pv_canvas.c.md) |  | 0 | 6 | 14.3% |
| [`src/pv_clear.c`](modules/src.pv_clear.c.md) | Freedom - `clear` belongs to the element, not to each run in it (CSS 2.1 9.5.2, spec/float.md). | 0 | 4 | 100.0% |
| [`src/pv_collapse.c`](modules/src.pv_collapse.c.md) | pv_collapse.c - the collapsing border model over the parsed tables (spec/border_collapse.md). | 1 | 1 | 66.7% |
| [`src/pv_cols.c`](modules/src.pv_cols.c.md) | pv_cols.c - `<col>`/`<colgroup>` widths (CSS 2.1 17.3, spec/table_layout.md). | 1 | 1 | 66.7% |
| [`src/pv_container.c`](modules/src.pv_container.c.md) |  | 0 | 47 | 58.3% |
| [`src/pv_counters.c`](modules/src.pv_counters.c.md) |  | 0 | 1 | 0.0% |
| [`src/pv_generated.c`](modules/src.pv_generated.c.md) |  | 0 | 5 | 33.3% |
| [`src/pv_inline.c`](modules/src.pv_inline.c.md) |  | 0 | 27 | 35.7% |
| [`src/pv_links.c`](modules/src.pv_links.c.md) |  | 0 | 11 | 41.7% |
| [`src/pv_live.c`](modules/src.pv_live.c.md) |  | 0 | 15 | 0.0% |
| [`src/pv_media.c`](modules/src.pv_media.c.md) |  | 0 | 17 | 44.4% |
| [`src/pv_strut.c`](modules/src.pv_strut.c.md) | pv_strut.c - the strut of the lines a small inline text sits on (spec/page_view.md "Strut"). | 0 | 1 | 100.0% |
| [`src/pv_style.c`](modules/src.pv_style.c.md) |  | 1 | 37 | 59.0% |
| [`src/pv_svg_markup.c`](modules/src.pv_svg_markup.c.md) |  | 1 | 2 | 0.0% |
| [`src/render_doc.c`](modules/src.render_doc.c.md) |  | 0 | 27 | 50.0% |
| [`src/render_policy.c`](modules/src.render_policy.c.md) |  | 0 | 5 | 50.0% |
| [`src/renderer.c`](modules/src.renderer.c.md) |  | 0 | 4 | 20.0% |
| [`src/req_meta.c`](modules/src.req_meta.c.md) |  | 0 | 32 | 33.3% |
| [`src/request_policy.c`](modules/src.request_policy.c.md) |  | 0 | 10 | 72.7% |
| [`src/resource_gate.c`](modules/src.resource_gate.c.md) |  | 1 | 5 | 42.9% |
| [`src/scroll_req.c`](modules/src.scroll_req.c.md) |  | 0 | 4 | 80.0% |
| [`src/secure_fetch.c`](modules/src.secure_fetch.c.md) |  | 8 | 51 | 28.3% |
| [`src/sel_syntax.c`](modules/src.sel_syntax.c.md) | sel_syntax (sx_) -- is a selectors string well formed? | 1 | 2 | 50.0% |
| [`src/select_menu.c`](modules/src.select_menu.c.md) |  | 0 | 12 | 69.2% |
| [`src/settings_page.c`](modules/src.settings_page.c.md) |  | 4 | 25 | 53.3% |
| [`src/sha2.c`](modules/src.sha2.c.md) |  | 0 | 6 | 42.9% |
| [`src/sheet_cache.c`](modules/src.sheet_cache.c.md) | sheet_cache -- see include/sheet_cache.h and spec/sheet_cache.md. | 4 | 9 | 85.7% |
| [`src/smooth_scroll.c`](modules/src.smooth_scroll.c.md) | smooth_scroll (sms_) -- spec/smooth_scroll.md. | 0 | 6 | 14.3% |
| [`src/sri.c`](modules/src.sri.c.md) |  | 0 | 3 | 50.0% |
| [`src/style_set.c`](modules/src.style_set.c.md) |  | 0 | 1 | 50.0% |
| [`src/subreq_batch.c`](modules/src.subreq_batch.c.md) |  | 2 | 12 | 66.7% |
| [`src/svg_paint.c`](modules/src.svg_paint.c.md) | svg_paint — Cairo back end for the shapes svg_render extracted. | 0 | 4 | 80.0% |
| [`src/svg_raster.c`](modules/src.svg_raster.c.md) | svg_raster -- SVG served as an image, rasterized inside the confined worker. spec/svg_raster.md. | 1 | 2 | 75.0% |
| [`src/svg_render.c`](modules/src.svg_render.c.md) | svg_render — inline <svg> markup -> a bounded list of geometric shapes. | 10 | 11 | 31.8% |
| [`src/tab.c`](modules/src.tab.c.md) |  | 0 | 63 | 48.4% |
| [`src/tab_child.c`](modules/src.tab_child.c.md) |  | 0 | 32 | 51.5% |
| [`src/tab_child_base.c`](modules/src.tab_child_base.c.md) |  | 0 | 5 | 33.3% |
| [`src/tab_child_box.c`](modules/src.tab_child_box.c.md) |  | 2 | 4 | 57.1% |
| [`src/tab_child_csp.c`](modules/src.tab_child_csp.c.md) |  | 0 | 8 | 33.3% |
| [`src/tab_child_css.c`](modules/src.tab_child_css.c.md) |  | 0 | 9 | 40.0% |
| [`src/tab_child_ev.c`](modules/src.tab_child_ev.c.md) |  | 0 | 14 | 40.0% |
| [`src/tab_child_js.c`](modules/src.tab_child_js.c.md) |  | 2 | 19 | 31.8% |
| [`src/tab_child_layout.c`](modules/src.tab_child_layout.c.md) |  | 0 | 3 | 25.0% |
| [`src/tab_child_motion.c`](modules/src.tab_child_motion.c.md) |  | 0 | 3 | 50.0% |
| [`src/tab_child_point.c`](modules/src.tab_child_point.c.md) |  | 0 | 2 | 0.0% |
| [`src/tab_internal.h`](modules/src.tab_internal.h.md) |  | 10 | 129 | 36.4% |
| [`src/tab_parent.c`](modules/src.tab_parent.c.md) |  | 0 | 44 | 24.4% |
| [`src/tab_view_in.c`](modules/src.tab_view_in.c.md) |  | 0 | 5 | 33.3% |
| [`src/tab_view_out.c`](modules/src.tab_view_out.c.md) |  | 0 | 2 | 33.3% |
| [`src/tab_wire.c`](modules/src.tab_wire.c.md) |  | 0 | 7 | 50.0% |
| [`src/table_layout.c`](modules/src.table_layout.c.md) | table_layout (tl_) -- see include/table_layout.h and spec/table_layout.md. | 1 | 5 | 71.4% |
| [`src/text_case.c`](modules/src.text_case.c.md) |  | 0 | 5 | 50.0% |
| [`src/text_codec.c`](modules/src.text_codec.c.md) | text_codec -- Encoding Standard decoders (spec/text_codec.md). | 1 | 4 | 50.0% |
| [`src/text_select.c`](modules/src.text_select.c.md) | text_select (txs_) -- selecting and copying the text of a page. spec/text_select.md. | 1 | 8 | 70.0% |
| [`src/text_shape.c`](modules/src.text_shape.c.md) |  | 17 | 40 | 53.4% |
| [`src/textfield.c`](modules/src.textfield.c.md) | textfield -- see include/textfield.h and spec/textfield.md. | 6 | 24 | 38.7% |
| [`src/tls_impersonate.c`](modules/src.tls_impersonate.c.md) |  | 2 | 7 | 10.0% |
| [`src/ui_layout.c`](modules/src.ui_layout.c.md) |  | 0 | 3 | 50.0% |
| [`src/url.c`](modules/src.url.c.md) |  | 1 | 27 | 20.7% |
| [`src/url_clean.c`](modules/src.url_clean.c.md) |  | 0 | 1 | 50.0% |
| [`src/url_whatwg.c`](modules/src.url_whatwg.c.md) | url_whatwg -- see include/url_whatwg.h and spec/url_whatwg.md. | 3 | 5 | 66.7% |
| [`src/video_controls.c`](modules/src.video_controls.c.md) |  | 0 | 11 | 75.0% |
| [`src/video_pick.c`](modules/src.video_pick.c.md) | Only an absolute http(s) URL names a stream the decoder can fetch; anything else a script stored in src ("[object Object]", blob:, javascript:) is not a video. | 0 | 3 | 75.0% |
| [`src/video_scan.c`](modules/src.video_scan.c.md) |  | 0 | 1 | 50.0% |
| [`src/view_check.c`](modules/src.view_check.c.md) | view_check -- see include/view_check.h and spec/ipc_codec.md. | 0 | 1 | 100.0% |
| [`src/wa_conv.c`](modules/src.wa_conv.c.md) |  | 4 | 5 | 20.0% |
| [`src/wa_dsp.c`](modules/src.wa_dsp.c.md) |  | 0 | 12 | 46.2% |
| [`src/wa_nodes.c`](modules/src.wa_nodes.c.md) |  | 2 | 17 | 25.0% |
| [`src/wa_param.c`](modules/src.wa_param.c.md) |  | 0 | 9 | 20.0% |
| [`src/wamr_glue.c`](modules/src.wamr_glue.c.md) |  | 0 | 11 | 58.3% |
| [`src/web_audio.c`](modules/src.web_audio.c.md) |  | 0 | 23 | 37.5% |
| [`src/web_audio_internal.h`](modules/src.web_audio_internal.h.md) | Shared by the units of web_audio: web_audio.c (graph, sources, render), wa_param.c (AudioParam) and wa_nodes.c (the nodes that transform). | 13 | 24 | 34.2% |
| [`src/web_request.c`](modules/src.web_request.c.md) |  | 10 | 14 | 40.0% |
| [`src/web_storage.c`](modules/src.web_storage.c.md) |  | 3 | 11 | 60.0% |
| [`src/web_store.c`](modules/src.web_store.c.md) |  | 3 | 9 | 23.1% |
| [`src/webcaps.c`](modules/src.webcaps.c.md) |  | 0 | 5 | 16.7% |
| [`src/webcrypto.c`](modules/src.webcrypto.c.md) | webcrypto -- the primitives behind crypto.subtle (spec/webcrypto.md). | 0 | 21 | 68.2% |
| [`src/webcrypto_rsa.c`](modules/src.webcrypto_rsa.c.md) | webcrypto_rsa -- see include/webcrypto_rsa.h and spec/webcrypto.md ("RSA"). | 0 | 9 | 80.0% |
| [`src/webext.c`](modules/src.webext.c.md) | --- small helpers --- | 2 | 39 | 47.6% |
| [`src/webext_store.c`](modules/src.webext_store.c.md) |  | 10 | 39 | 60.0% |
| [`src/webfont.c`](modules/src.webfont.c.md) |  | 0 | 10 | 27.3% |
| [`src/webfont_load.c`](modules/src.webfont_load.c.md) |  | 4 | 5 | 70.0% |
| [`src/wire_h2.c`](modules/src.wire_h2.c.md) |  | 0 | 5 | 16.7% |
| [`src/wire_identity.c`](modules/src.wire_identity.c.md) | The connection says what the User-Agent says (spec/wire_identity.md). | 0 | 5 | 100.0% |
| [`src/wire_tls.c`](modules/src.wire_tls.c.md) | Firefox 153's ClientHello on an OpenSSL SSL_CTX (spec/wire_identity.md section 2.1). | 0 | 1 | 50.0% |
| [`src/wl_display.c`](modules/src.wl_display.c.md) |  | 0 | 7 | 25.0% |
| [`src/wl_guard.c`](modules/src.wl_guard.c.md) |  | 1 | 4 | 33.3% |
| [`src/ws_hub.c`](modules/src.ws_hub.c.md) |  | 5 | 14 | 70.0% |
| [`src/xfer_loop.c`](modules/src.xfer_loop.c.md) |  | 2 | 8 | 72.7% |
| [`src/zip_read.c`](modules/src.zip_read.c.md) |  | 3 | 15 | 31.6% |
| [`src/zoom.c`](modules/src.zoom.c.md) |  | 0 | 7 | 75.0% |

### `src/shims`

| Module | Summary | Types | Callables | Coverage |
|---|---|---|---|---|
| [`src/shims/clone.js`](modules/src.shims.clone.js.md) | Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and windows. | 1 | 11 | 46.2% |
| [`src/shims/dom_more.js`](modules/src.shims.dom_more.js.md) | Members of the DOM interfaces that have no home of their own (spec/js_web.md 12). | 3 | 24 | 7.1% |
| [`src/shims/event_source.js`](modules/src.shims.event_source.js.md) | Server-sent events (HTML 9.2, spec/js_web.md 10) over the gated fetch: a connection is one request, and a server that ends it is asked again after its retry... | 1 | 2 | 25.0% |
| [`src/shims/font_face.js`](modules/src.shims.font_face.js.md) | CSS Font Loading 3: FontFace and document.fonts. | 2 | 32 | 8.6% |
| [`src/shims/fullscreen.js`](modules/src.shims.fullscreen.js.md) | The Fullscreen API's page half (spec/fullscreen.md). | 0 | 10 | 9.1% |
| [`src/shims/inline_handler.js`](modules/src.shims.inline_handler.js.md) | Event handler content attributes (spec/js_dom.md "Manejadores en línea"): on<type>="..." compiled when it is first needed. | 0 | 3 | 50.0% |
| [`src/shims/kit.js`](modules/src.shims.kit.js.md) | Helpers the other shims of this directory share; __kit is a host name, hidden from the page. | 0 | 11 | 33.3% |
| [`src/shims/members.js`](modules/src.shims.members.js.md) | Members of the platform's interfaces that need no engine (spec/js_web.md 14): legacy reflections, constants, prefixed aliases and what a browser answers when... | 1 | 17 | 10.5% |
| [`src/shims/motion.js`](modules/src.shims.motion.js.md) | The events of CSS animations and transitions (spec/motion.md 5). | 0 | 1 | 50.0% |
| [`src/shims/perf.js`](modules/src.shims.perf.js.md) | User Timing, the performance timeline and PerformanceObserver (spec/js_web.md 4). | 9 | 31 | 4.9% |
| [`src/shims/platform.js`](modules/src.shims.platform.js.md) | Smaller interfaces a page expects from a current browser (spec/js_web.md 7). | 23 | 45 | 11.6% |
| [`src/shims/refresh.js`](modules/src.shims.refresh.js.md) | <meta http-equiv=refresh> (HTML 4.2.5.3, spec/js_dom.md 7e.2): once the document has loaded, and after its delay, the page goes where it says, as its own... | 0 | 1 | 100.0% |
| [`src/shims/scheduler.js`](modules/src.shims.scheduler.js.md) | Prioritized Task Scheduling (spec/js_web.md 11): one task a turn, the most urgent first. | 3 | 13 | 11.8% |
| [`src/shims/storage.js`](modules/src.shims.storage.js.md) | Storage (HTML 12.2): named properties are the stored items, except where the interface has a member of that name (spec/web_storage.md). __mkStorage() = a new... | 1 | 18 | 5.0% |
| [`src/shims/streams.js`](modules/src.shims.streams.js.md) | Queuing strategies and compression over the engine's streams (spec/js_web.md 8); __zlib is native. | 0 | 3 | 25.0% |
| [`src/shims/svg_attrs.js`](modules/src.shims.svg_attrs.js.md) | SVG attributes as their interfaces show them (spec/js_web.md 13): one table over the attributes, no state. | 4 | 34 | 17.9% |
| [`src/shims/svg_dom.js`](modules/src.shims.svg_dom.js.md) | SVG 2 DOM (spec/js_web.md 5): interfaces per tag, lengths, transforms, points, path geometry and the matrices between an element and the screen, computed from... | 7 | 82 | 8.9% |
| [`src/shims/top_layer.js`](modules/src.shims.top_layer.js.md) | Popover API, <dialog>'s modal half, invoker commands and CloseWatcher (HTML 6.12, 6.13, 4.11.4). | 1 | 33 | 11.4% |
| [`src/shims/tracks.js`](modules/src.shims.tracks.js.md) | Timed text (HTML 4.8.11.11, WebVTT), media metadata, and the collections and event interfaces that hold the pieces together (spec/js_web.md 9). | 8 | 36 | 13.3% |
| [`src/shims/url_pattern.js`](modules/src.shims.url_pattern.js.md) | URL Pattern (spec/js_web.md 9): pathname-to-regexp syntax per URL component. | 1 | 6 | 25.0% |
| [`src/shims/waapi.js`](modules/src.shims.waapi.js.md) | Web Animations 1 (spec/js_web.md 2): a running animation writes the interpolated value over the inline style once a frame and puts back what the page had when... | 5 | 71 | 5.2% |
| [`src/shims/web_audio.js`](modules/src.shims.web_audio.js.md) | Web Audio (spec/web_audio.md) over the engine in __waN: nodes and contexts are numbers there and WebIDL objects here. | 30 | 109 | 7.1% |
| [`src/shims/worker.js`](modules/src.shims.worker.js.md) | Dedicated workers (HTML 10, spec/js_worker.md). | 1 | 24 | 11.5% |
| [`src/shims/xpath.js`](modules/src.shims.xpath.js.md) | XPath 1.0 over the live tree (spec/js_web.md 6): document.evaluate, createExpression, XPathResult. | 3 | 22 | 11.5% |

### `tools`

| Module | Summary | Types | Callables | Coverage |
|---|---|---|---|---|
| [`tools.apigaps`](modules/tools.apigaps.py.md) | What the page platform of Firefox has and Freedom lacks (`make api-gaps`, spec/js_web.md 12). | 0 | 3 | 25.0% |
| [`tools.cert_logs`](modules/tools.cert_logs.py.md) | Generate src/cert_log_known.c: cert_logs.py CTKnownLogs.h ROOTS_DIR > out (spec/cert_log.md). | 0 | 4 | 20.0% |
| [`tools.changelog`](modules/tools.changelog.py.md) | Release notes from git: what was committed between each tag and the one before it (make changelog). | 0 | 4 | 20.0% |
| [`tools.csplit`](modules/tools.csplit.py.md) | Split one C translation unit into several by contract (CLAUDE.md section 3, anti-monolith). | 0 | 5 | 33.3% |
| [`tools.css_props`](modules/tools.css_props.py.md) | css_props -- the CSSOM property tables of Firefox 153 (spec/js_cssom.md). | 0 | 2 | 33.3% |
| [`tools/emoji_table.js`](modules/tools.emoji_table.js.md) | Prints src/emoji_pres.inc: the ranges with the Unicode property Emoji_Presentation (make emoji-table). | 0 | 0 | 100.0% |
| [`tools.fbench`](modules/tools.fbench.py.md) | fbench -- turn the PNG pairs `make parity` leaves behind into something you can act on. | 0 | 11 | 33.3% |
| [`tools.ffbreaks`](modules/tools.ffbreaks.py.md) | ffbreaks -- where Firefox may break a line, as a fixture for tests/test_line_break.c. | 0 | 2 | 33.3% |
| [`tools.ffgeom`](modules/tools.ffgeom.py.md) | ffgeom -- Firefox geometry as TEXT, no image reading. | 0 | 7 | 25.0% |
| [`tools.fflive`](modules/tools.fflive.py.md) | fflive -- a live page in Firefox at the size of Freedom's window, to compare against it. | 0 | 1 | 50.0% |
| [`tools.ffq`](modules/tools.ffq.py.md) | ffq -- ask Firefox what it computed, as TEXT. | 0 | 1 | 50.0% |
| [`tools.ffshot`](modules/tools.ffshot.py.md) | ffshot -- full-page Firefox screenshot at a FIXED viewport, for `make parity`/`make wpt`. | 0 | 1 | 50.0% |
| [`tools.fftime`](modules/tools.fftime.py.md) | fftime -- Firefox's time from "navigate" to "painted and idle", for `make fbench`. | 0 | 1 | 50.0% |
| [`tools.gconsole`](modules/tools.gconsole.py.md) | gconsole -- what a live page's console says in Freedom's window and not in Firefox. | 0 | 4 | 40.0% |
| [`tools/gen_psl.c`](modules/tools.gen_psl.c.md) |  | 1 | 2 | 0.0% |
| [`tools/gen_shims.c`](modules/tools.gen_shims.c.md) |  | 0 | 1 | 0.0% |
| [`tools.guiscroll`](modules/tools.guiscroll.py.md) | guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls. | 0 | 4 | 40.0% |
| [`tools.guishot`](modules/tools.guishot.py.md) | guishot -- a picture of the REAL Freedom window for the README. | 0 | 4 | 40.0% |
| [`tools.guistall`](modules/tools.guistall.py.md) | guistall -- how long the REAL Freedom window stops answering while the user interacts. | 0 | 4 | 20.0% |
| [`tools.guitime`](modules/tools.guitime.py.md) | guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". | 0 | 3 | 50.0% |
| [`tools.hitparity`](modules/tools.hitparity.py.md) | hitparity -- does an event land where Firefox would put it? | 0 | 6 | 14.3% |
| [`tools/idl_dump.js`](modules/tools.idl_dump.js.md) |  | 0 | 1 | 0.0% |
| [`tools.idl_lengths`](modules/tools.idl_lengths.py.md) | idl_lengths -- the `length` Firefox 153 gives each platform function, where Freedom's differs. | 0 | 3 | 25.0% |
| [`tools.idl_parents`](modules/tools.idl_parents.py.md) | idl_parents -- the interface each Firefox 153 interface inherits from (WebIDL `: Parent`). | 0 | 1 | 50.0% |
| [`tools.mutate`](modules/tools.mutate.py.md) | mutate -- compile-time mutation testing for the CMocka suites. | 0 | 6 | 14.3% |
| [`tools.parity_report`](modules/tools.parity_report.py.md) | The parity score as a release publishes it and as CI holds it (spec/parity.md, "Published score"). | 0 | 5 | 33.3% |
| [`tools/pngdiff.c`](modules/tools.pngdiff.c.md) |  | 3 | 5 | 44.4% |
| [`tools.pngprof`](modules/tools.pngprof.py.md) | pngprof -- structural ink-profile dump for page screenshots. | 0 | 4 | 20.0% |
| [`tools.prune`](modules/tools.prune.py.md) | prune -- cut a corpus page down to ONE subtree, keeping its whole ancestor chain. | 0 | 1 | 50.0% |
| [`tools.snapshot`](modules/tools.snapshot.py.md) | Freeze a live page into one self-contained HTML file for `make parity`. | 0 | 4 | 40.0% |
| [`tools.snapshot_age`](modules/tools.snapshot_age.py.md) | Report parity snapshots older than N days (stamped by tools/snapshot.py). | 0 | 1 | 50.0% |
| [`tools.wirecheck`](modules/tools.wirecheck.py.md) | Every int the worker writes for a box must be read once, at an index inside the array. | 0 | 1 | 50.0% |
