# Index (page 1 of 3)
Pages: [INDEX.md](INDEX.md), [INDEX_p2.md](INDEX_p2.md), [INDEX_p3.md](INDEX_p3.md)

| File | Purpose | Subsystem | Symbols | Used by |
|------|---------|-----------|---------|---------|
| `app.py` | Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL... | root | 3 | 0 |
| `docker-entrypoint.sh` | - | root | 0 | 0 |
| `docker_run.sh` | Thin wrapper. | root | 0 | 0 |
| `fuzz.sh` | Thin wrapper. | root | 0 | 0 |
| `fuzz/fuzz_anchor.c` | Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a | fuzz | 3 | 0 |
| `fuzz/fuzz_app_menu.c` | libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes, | fuzz | 3 | 0 |
| `fuzz/fuzz_blur_cache.c` | fuzz_blur_cache -- every answer of the cache equals a blur made from scratch (spec/blur_cache.md). | fuzz | 1 | 0 |
| `fuzz/fuzz_bookmark_io.c` | bookmark files of other browsers and the codec of the sealed file (spec/bookmarks.md). | fuzz | 8 | 0 |
| `fuzz/fuzz_border_collapse.c` | any grid: no crash, refusal leaves the cells alone, and between two plain neighbours the two... | fuzz | 2 | 0 |
| `fuzz/fuzz_box_blur.c` | libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma | fuzz | 2 | 0 |
| `fuzz/fuzz_box_hit.c` | - | fuzz | 3 | 0 |
| `fuzz/fuzz_box_tree.c` | Hostile box trees (any parent graph, cycles included) through the positioned paint | fuzz | 3 | 0 |
| `fuzz/fuzz_browser.c` | flip: static void snap_check(const snap *s, const browser_state *bs) { if (bs->history_len !=... | fuzz | 11 | 0 |
| `fuzz/fuzz_canvas2d.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_canvas_text.c` | - | fuzz | 3 | 0 |
| `fuzz/fuzz_cert_log.c` | Receipts are the server's bytes: no crash, no leak, and without a log's key none may count... | fuzz | 5 | 0 |
| `fuzz/fuzz_cert_status.c` | Stapled OCSP bytes come from the server: no crash, no leak, and without the authority's key no... | fuzz | 5 | 0 |
| `fuzz/fuzz_chrome_layout.c` | libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page | fuzz | 3 | 0 |
| `fuzz/fuzz_clip_shape.c` | clip_shape (spec/clip_shape.md): hostile text. | fuzz | 1 | 0 |
| `fuzz/fuzz_cookie.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_csp.c` | csp: no crash; a policy added to a list never turns a refusal into a grant, and one that forbids... | fuzz | 1 | 0 |
| `fuzz/fuzz_css.c` | fuzz_root_match: Root matcher for the attribute-scoped custom-property path: a fixed <html... | fuzz | 2 | 0 |
| `fuzz/fuzz_css_counter.c` | libFuzzer harness for css_counter (spec/css_counter.md): hostile `content` and counter | fuzz | 1 | 0 |
| `fuzz/fuzz_css_import.c` | fuzz_css_import -- hostile stylesheet text through the @import prelude reader | fuzz | 4 | 0 |
| `fuzz/fuzz_css_nest.c` | libFuzzer harness for css_nest (spec/css_nest.md): hostile nested stylesheets. | fuzz | 1 | 0 |
| `fuzz/fuzz_data_refs.c` | data_refs over hostile sheet text. | fuzz | 1 | 0 |
| `fuzz/fuzz_data_url.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_dbg_core.c` | The debugger's list of breakpoints crosses a pipe as text (spec/debugger.md): what is read... | fuzz | 2 | 0 |
| `fuzz/fuzz_dnr.c` | ref_glob: #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h" #include... | fuzz | 4 | 0 |
| `fuzz/fuzz_dnr_regex.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_doc_title.c` | Fuzzer for doc_title (spec/doc_title.md): the title is always valid UTF-8, bounded by | fuzz | 1 | 0 |
| `fuzz/fuzz_dom.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_dom_debug.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_download.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_exact_key.c` | libFuzzer harness for exact_key (spec/exact_key.md). | fuzz | 1 | 0 |
| `fuzz/fuzz_ext_action.c` | h: define FUZZ_TABS 4u | fuzz | 8 | 0 |
| `fuzz/fuzz_ext_api.c` | - | fuzz | 3 | 0 |
| `fuzz/fuzz_ext_inject.c` | ext_inject: random opens, answers and departures against a shadow count; every finished answer... | fuzz | 2 | 0 |
| `fuzz/fuzz_ext_install.c` | - | fuzz | 4 | 0 |
| `fuzz/fuzz_ext_menu.c` | - | fuzz | 6 | 0 |
| `fuzz/fuzz_ext_msg.c` | pshadow: #include "ext_msg.h" typedef struct { uint64_t id, local; uint32_t from, to; uint16_t... | fuzz | 8 | 0 |
| `fuzz/fuzz_ext_prompt.c` | libFuzzer: ext_prompt, addon_api and load_status over hostile text and geometry. | fuzz | 6 | 0 |
| `fuzz/fuzz_fb_cmdline.c` | A line of the CSS panel stays inside its line, and an edit's expression holds no quote that ends... | fuzz | 2 | 0 |
| `fuzz/fuzz_file_picker.c` | libFuzzer harness for file_picker (spec/file_picker.md): hostile names, accept lists and windows. | fuzz | 2 | 0 |
| `fuzz/fuzz_find_text.c` | libFuzzer harness for find_text (spec/find_text.md). | fuzz | 2 | 0 |
| `fuzz/fuzz_fmp4.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_frame_broker.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_frame_policy.c` | frame_policy: no crash; one more policy, header or ancestor never turns a refusal into a grant... | fuzz | 1 | 0 |
| `fuzz/fuzz_freebug.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_gl_wire.c` | fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md). | fuzz | 2 | 0 |
| `fuzz/fuzz_gpu_exec.c` | fuzz_gpu_exec -- the GPU process's executor against hostile, well-formed WebGL streams | fuzz | 5 | 0 |
| `fuzz/fuzz_grid_minmax.c` | libFuzzer harness for fx_grid_columns_minmax (spec/grid_minmax.md). | fuzz | 3 | 0 |
| `fuzz/fuzz_grid_names.c` | libFuzzer harness for grid line names (spec/grid_areas.md section 7): track list, areas template | fuzz | 2 | 0 |
| `fuzz/fuzz_grid_tracks.c` | libFuzzer harness for gtk_columns (spec/grid_tracks.md). | fuzz | 6 | 0 |
| `fuzz/fuzz_group_index.c` | libFuzzer harness for group_index (spec/group_index.md): random keys (including out-of-range... | fuzz | 1 | 0 |
| `fuzz/fuzz_hit_stack.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_hls.c` | libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile | fuzz | 1 | 0 |
| `fuzz/fuzz_html_parse.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_identity.c` | libFuzzer harness for identity (spec/identity.md) and he_cdn_kind (spec/hostedit.md): | fuzz | 1 | 0 |
| `fuzz/fuzz_image_decode.c` | poke_and_free: Touch every claimed pixel corner so the sanitizer flags an out-of-bounds extent... | fuzz | 2 | 0 |
| `fuzz/fuzz_img_memo.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_import_map.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_inner_scroll.c` | libFuzzer harness for inner_scroll (spec/inner_scroll.md): arbitrary doubles, contract checked... | fuzz | 2 | 0 |
| `fuzz/fuzz_input_queue.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_js_dom.c` | run: if (f == NULL) return; (void)fwrite(P.trail, 1, P.trail_len, f); (void)fclose(f); } static... | fuzz | 14 | 0 |
| `fuzz/fuzz_js_geom.c` | fz_parent_of: trigger UB, and a decoded table must re-encode to a table that decodes again. | fuzz | 4 | 0 |
| `fuzz/fuzz_js_sandbox.c` | fz_mod: Module host for the fuzzer: every "./" specifier resolves, and "./self.js" loads the... | fuzz | 5 | 0 |
| `fuzz/fuzz_json_lite.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_line_break.c` | the scanner ends, only moves forward, cuts on code point starts, and the two derived calls agree... | fuzz | 0 | 0 |
| `fuzz/fuzz_link_preview.c` | Fuzzer for link_preview (spec/link_preview.md): input = base NUL href. | fuzz | 1 | 0 |
| `fuzz/fuzz_mask_cache.c` | libFuzzer harness for mask_cache (spec/mask_cache.md). | fuzz | 3 | 0 |
| `fuzz/fuzz_media_convert.c` | fuzz_media_convert -- one converter across frames of hostile geometry and pixel format | fuzz | 3 | 0 |
| `fuzz/fuzz_media_frames.c` | - | fuzz | 6 | 0 |
| `fuzz/fuzz_media_probe.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_motion.c` | - | fuzz | 10 | 0 |
| `fuzz/fuzz_mp4_remux.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_mse_wire.c` | - | fuzz | 4 | 0 |
| `fuzz/fuzz_msg_port.c` | fuzz_msg_port -- random transfer/route/close/gone against a naive model, plus mp_parse. | fuzz | 2 | 0 |
| `fuzz/fuzz_nav_token.c` | libFuzzer harness for nav_token (spec/nav_token.md): a byte program of new / ref | fuzz | 2 | 0 |
| `fuzz/fuzz_net_guard.c` | libFuzzer harness for net_guard (spec/net_guard.md): hostile host and address text. | fuzz | 2 | 0 |
| `fuzz/fuzz_page_view.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_pdf_export.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_popup_link.c` | fuzz_popup_link -- random link/route/gone sequences against a naive model (spec/popup_link.md). | fuzz | 2 | 0 |
| `fuzz/fuzz_prefetch.c` | libFuzzer harness for the prefetch lookahead scanner (Hito 29). | fuzz | 1 | 0 |
| `fuzz/fuzz_prefs.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_req_meta.c` | Request metadata (spec/req_meta.md) over two hostile URLs. | fuzz | 2 | 0 |
| `fuzz/fuzz_request_headers.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_resource_gate.c` | resource_gate: no crash; without the two headers everything is admitted; the user is never... | fuzz | 2 | 0 |
| `fuzz/fuzz_scroll_req.c` | fuzz_scroll_req -- spec/scroll_req.md: a hostile wire record either decodes to an | fuzz | 1 | 0 |
| `fuzz/fuzz_sel_syntax.c` | sel_syntax (spec/sel_syntax.md) over hostile selector strings. | fuzz | 1 | 0 |
| `fuzz/fuzz_select_menu.c` | libFuzzer harness for select_menu (spec/select_menu.md): a hostile options string (as a confined | fuzz | 1 | 0 |
| `fuzz/fuzz_settings_page.c` | libFuzzer harness for settings_page + about_page (spec/settings_page.md, | fuzz | 3 | 0 |
| `fuzz/fuzz_site_lists.c` | The sealed site lists (spec/site_lists.md): parsed whole or not at all, and byte-identical back. | fuzz | 1 | 0 |
| `fuzz/fuzz_site_panel.c` | libFuzzer harness for site_panel (spec/site_panel.md): a hostile URL and KE-group text | fuzz | 4 | 0 |
| `fuzz/fuzz_smooth_scroll.c` | libFuzzer harness for smooth_scroll (spec/smooth_scroll.md): drives random sequences of | fuzz | 2 | 0 |
| `fuzz/fuzz_sri.c` | sri: no crash; a matching sha512 beside anything weaker admits, and a broken sha512 beside... | fuzz | 1 | 0 |
| `fuzz/fuzz_style_set.c` | libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md). | fuzz | 3 | 0 |
| `fuzz/fuzz_svg_render.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_table_layout.c` | libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md). | fuzz | 3 | 0 |
| `fuzz/fuzz_text_case.c` | libFuzzer harness for text_case (spec/text_case.md): case mapping and the | fuzz | 1 | 0 |
| `fuzz/fuzz_text_codec.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_text_select.c` | libFuzzer harness for text_select (spec/text_select.md). | fuzz | 6 | 0 |
| `fuzz/fuzz_text_shape.c` | - | fuzz | 4 | 0 |
| `fuzz/fuzz_textfield.c` | fuzz_textfield -- random edits against a plain model: the text of a field is what replacing the... | fuzz | 3 | 0 |
| `fuzz/fuzz_tls_impersonate.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_url.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_url_clean.c` | url_clean: no crash; the result is shorter, stable, and has the same path and fragment. | fuzz | 1 | 0 |
| `fuzz/fuzz_url_whatwg.c` | Hostile URLs and setter values. | fuzz | 2 | 0 |
| `fuzz/fuzz_video_controls.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_view_wire.c` | - | fuzz | 5 | 0 |
| `fuzz/fuzz_wasm.c` | fuzz_wasm -- hostile bytes into WAMR's loader, then instantiate and run every nullary export... | fuzz | 1 | 0 |
| `fuzz/fuzz_web_audio.c` | - | fuzz | 6 | 0 |
| `fuzz/fuzz_web_request.c` | - | fuzz | 3 | 0 |
| `fuzz/fuzz_web_storage.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_web_store.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_webcrypto.c` | webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to | fuzz | 5 | 0 |
| `fuzz/fuzz_webext.c` | ref_glob: 1 match pattern + URL (the fragment never changes the verdict), 2 glob vs a recursive... | fuzz | 3 | 0 |
| `fuzz/fuzz_webfont.c` | libFuzzer harness for the webfont lookahead scanner (spec/webfont.md). | fuzz | 1 | 0 |
| `fuzz/fuzz_webfont_register.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_wire_identity.c` | wire_identity (spec/wire_identity.md) over hostile header lists and extension bodies. | fuzz | 2 | 0 |
| `fuzz/fuzz_zip_read.c` | - | fuzz | 0 | 0 |
| `fuzz/lexbor_quarantine.h` | - | fuzz | 3 | 4 |
| `gui/browser_ui.c` | now_ms: and the tab sandbox live in src/; layout, painting and input handling live in the... | gui | 55 | 0 |
| `gui/browser_ui_internal.h` | bui_chrome_view: ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to a palette... | gui | 30 | 6 |
| `gui/bui_action.c` | icon: #define _GNU_SOURCE #include "bui_shared.h" #include <stdio.h> #include <stdlib.h>... | gui | 17 | 0 |
| `gui/bui_addons.c` | entry_stem: char      warn[XPN_SAY_MAX];         /* why it is not an ordinary update, or "" char... | gui | 56 | 0 |
| `gui/bui_bfc.c` | reroot_run: One run of the view: the founder's float is gone (it is the root), and a run whose... | gui | 22 | 0 |
| `gui/bui_bookmarks.c` | save: char        *star_url;             /* the page it was opened on }; static struct... | gui | 56 | 0 |
| `gui/bui_border.c` | bui_border -- the four borders of a box (CSS Backgrounds 3 section 5). | gui | 10 | 0 |
| `gui/bui_boxes.c` | spend_last_margin: The bottom margin of the last child, kept inside by a formatting context... | gui | 34 | 0 |
| `gui/bui_caption.c` | bui_caption -- a <caption> is outside its table's borders and background (CSS 2.1 17.4). | gui | 2 | 0 |
| `gui/bui_chrome.c` | tab_path: void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r) {... | gui | 84 | 0 |
| `gui/bui_clamp.c` | bui_clamp -- line-clamp (CSS Overflow 4 "line-clamp"): a block keeps its first N line boxes | gui | 3 | 0 |
| `gui/bui_container.c` | block_is_oof: True iff the block lives inside an out-of-flow (absolute/fixed) subtree: Stage 2... | gui | 29 | 0 |
| `gui/bui_control.c` | bui_control -- native form controls: their font, sizes and painting. | gui | 18 | 0 |
| `gui/bui_debug.c` | debug_hub: bui_debug — the debugger's window side (spec/debugger.md): the breakpoints, and the... | gui | 23 | 0 |
| `gui/bui_defer.c` | block_in_table_caption: True when a block sits inside a `display: table-caption` box. | gui | 15 | 0 |
| `gui/bui_docflow.c` | abs_is_replaced: the box count (a hostile parent cycle terminates). static int oof_depth(const... | gui | 18 | 0 |
| `gui/bui_events.c` | ensure_download_dir: Builds ~/Downloads/freedom into out and creates both levels (best effort... | gui | 53 | 0 |
| `gui/bui_export.c` | write_doc_pdf: Writes the window's current laid-out document to a vector PDF at `path`... | gui | 44 | 0 |
| `gui/bui_ext.c` | storage_restore: storage.local/sync of ext i from its sealed file (spec/ext_background.md 4b). | gui | 21 | 0 |
| `gui/bui_fade.c` | box_alpha_now: bui_fade -- the compositing groups the window's painter opens (spec/compositor.md... | gui | 13 | 0 |
| `gui/bui_fetch.c` | fetch_job_cancelled: Polled by libcurl on the fetch thread: a job whose navigation was... | gui | 61 | 0 |
| `gui/bui_field.c` | fit: } void field_states_free(ui_input_state *st, size_t n) { for (size_t i = 0; st != NULL && i... | gui | 47 | 0 |
| `gui/bui_files.c` | page_picked: } static void keep(ui_input_state *st, char **paths, size_t n) { char... | gui | 20 | 0 |
| `gui/bui_flow.c` | atom_line_edge: The right edge of an inline-block of declared width that opens at the pen, or... | gui | 43 | 0 |
| `gui/bui_frame.c` | root_at: cairo_set_source_rgba(cr, c.r, c.g, c.b, a); cairo_paint(cr); cairo_restore(cr)... | gui | 37 | 0 |
| `gui/bui_freebug.c` | fbw_split_y: bui_freebug — Freebug, the developer console in its own Wayland window... | gui | 55 | 0 |
| `gui/bui_fullscreen.c` | Fullscreen: the user's own (F11), the playing video's (Alt+Enter) and a page's request... | gui | 11 | 0 |
| `gui/bui_grow.c` | A nested flex container is laid out before the line it sits on has a height. | gui | 11 | 0 |
| `gui/bui_hit.c` | hit_spot: if (sub != NULL && sublayout_occludes(w, sub->L, qx, qy, left + sub->dx, o + sub->dy... | gui | 67 | 0 |
| `gui/bui_inspect.c` | box_on_window: inspect_node(w, node, box, label); w->insp_hover = node; } int... | gui | 10 | 0 |
| `gui/bui_iscroll.c` | scroller: if (d == NULL) return 0; if (d->overflow_y == CSS_OF_AUTO \|\| d->overflow_y ==... | gui | 36 | 0 |
| `gui/bui_items.c` | run_is_content: Whether a run is real content, as opposed to the empty or whitespace-only... | gui | 71 | 0 |
| `gui/bui_keys.c` | mime_is_text: bar control (spec/find_text.md).  #define _GNU_SOURCE #include "bui_shared.h"... | gui | 58 | 0 |
| `gui/bui_layout.h` | rc_view: on the baseline instead of glyphs, and text/len are unused. | gui | 90 | 2 |
| `gui/bui_load.c` | build_file_origin: Builds a "file:///<canonical absolute path>" origin from a local path (or... | gui | 71 | 0 |
| `gui/bui_mask_img.c` | bui_mask_img -- paints a mask-image: url() layer into a mask surface. | gui | 1 | 0 |
| `gui/bui_measure.c` | measure_doc: static void ask_settle(layout_ask *a, int state) { pthread_mutex_lock(&a->mu); if... | gui | 19 | 0 |
| `gui/bui_media.c` | v_read: EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error. | gui | 22 | 0 |
| `gui/bui_menu.c` | - | gui | 12 | 0 |
| `gui/bui_minsize.c` | Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5... | gui | 17 | 0 |
| `gui/bui_motion.c` | - | gui | 5 | 0 |
| `gui/bui_mse.c` | mse_for_tab: The player hub of a document about to load; the tab holds its own reference. | gui | 17 | 0 |
| `gui/bui_nav.c` | do_load_as: Resolves a clicked link's raw href against the current page location through the... | gui | 59 | 0 |
| `gui/bui_oof.c` | box_path_of: Box path root..block_id via the box-def parent_id chain (root first), written into... | gui | 39 | 0 |
| `gui/bui_pagemenu.c` | fill: if (m == NULL) return; free(m->link); free(m->image); free(m->selection); free(m->page)... | gui | 31 | 0 |
| `gui/bui_paint.c` | row_align_offset: Horizontal shift a row's text gets from author text-align (center/right): the... | gui | 40 | 0 |
| `gui/bui_pane.c` | follow_focus: The control of the focused element; its caret keeps its distance to the end of the... | gui | 21 | 0 |
| `gui/bui_panel.c` | field_advance: return te.x_advance; } double panel_measure(void *ctx, const char *s, size_t n... | gui | 43 | 0 |
| `gui/bui_picker.c` | go: static void drop_entries(struct picker_ui *p) { for (size_t i = 0; i < p->n; ++i) free((void... | gui | 43 | 0 |
| `gui/bui_popup.c` | action_ext: int              pw;       /* panel width: the painted content's, clamped int... | gui | 37 | 0 |
| `gui/bui_replaced.c` | repl_is_oof_root: Whether b is the root of the out-of-flow subtree doc lays out: the column it... | gui | 15 | 0 |
| `gui/bui_scaled.c` | bui_scaled -- a picture resampled to its place on screen, retained across frames | gui | 10 | 0 |
| `gui/bui_select.c` | anchor_of: double top = toolbar_top(w) + UI_TOOLBAR_H; return sm_place(m->ax, m->ay, m->aw... | gui | 25 | 0 |
| `gui/bui_settings.c` | hosts_refresh: } typedef struct host_pick { const char *want; const char **v; size_t n, cap; }... | gui | 44 | 0 |
| `gui/bui_shared.h` | ext_entry: void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x... | gui | 843 | 60 |
| `gui/bui_sites.c` | build_host_filter: Host filter: the lists of the search path (host_conf) and those of the profile. | gui | 20 | 0 |
| `gui/bui_stack.c` | ov_box_bounds: Fills *out (x/top/w/h only) with the UNION of every rc_box fragment carrying... | gui | 46 | 0 |
| `gui/bui_sticky.c` | carried: #include "bui_shared.h" #include <math.h> #include <stdlib.h> typedef struct stick_ctx... | gui | 7 | 0 |
| `gui/bui_tabs.c` | load_settings_page: bui_tabs — navigation entry (do_load), the tab strip state and the frame... | gui | 38 | 0 |
| `gui/bui_text.c` | rc_float_bottom: bui_text — text primitives of the content layout: fonts, shaped slices... | gui | 45 | 0 |
| `gui/bui_textsel.c` | keep_text: free(t->text); t->text = NULL; t->tlen = 0; } void textsel_free(browser_window *w) {... | gui | 33 | 0 |
| `gui/bui_theme.c` | ui_theme_default: bui_theme — presentation palettes for the Wayland/Cairo GUI. | gui | 6 | 0 |
| `gui/bui_unlock.c` | under_key: stp_layout  layout; }; static const stp_layout *lay(browser_window *w, cairo_t *cr) {... | gui | 23 | 0 |
| `gui/bui_valign.c` | Freedom - vertical-align inside one line box (CSS 2.1 10.8.1, spec/page_view.md). | gui | 9 | 0 |
| `gui/bui_webreq.c` | frame_of: A frame has no number of its own on the network side: its document's address names it... | gui | 15 | 0 |
| `gui/bui_window.h` | field_box: Live editable state for one form text control, aliasing a block of the current rd_doc... | gui | 97 | 1 |
| `gui/bui_xform.c` | bui_skew_tan: transform (M1.2 translate; M1.2b scale/rotate; M1.2c skew + origin): builds the... | gui | 11 | 0 |
| `gui/freedom_view.c` | - | gui | 2 | 0 |
| `gui/ui_render.c` | sanitize_utf8_inplace: Rewrites s in place to well-formed UTF-8, replacing any byte that is not... | gui | 29 | 0 |
| `include/about_page.h` | ab_query_len: Classifies url (case-insensitive name). | include | 4 | 5 |
| `include/addon_api.h` | aap_origin_ok: #define AAP_URL_MAX   2048u #define AAP_HASH_HEX  64u typedef enum aap_verb {... | include | 10 | 5 |
| `include/anchor.h` | anc_collect: Writes target and its element subtree in preorder (*nsub handles), then the... | include | 9 | 6 |
| `include/anti_fp.h` | fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0)... | include | 30 | 8 |
| `include/app_menu.h` | am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark... | include | 25 | 5 |
| `include/audio_sink.h` | aus_play: #define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs catch-up... | include | 8 | 3 |
| `include/block_flow.h` | block_flow (bf_) -- vertical margin collapsing for block-level boxes. | include | 4 | 3 |
| `include/blur_cache.h` | blur_cache (bbc_) -- blurred ARGB rectangles retained across frames (spec/blur_cache.md). | include | 7 | 4 |
| `include/bookmark_io.h` | bio_export_html: BIO_ERR_LARGE,      /* over BIO_MAX_FILE or BM_MAX_NODES BIO_ERR_EMPTY,      /*... | include | 8 | 4 |
| `include/bookmark_page.h` | bkp_state: BKP_ACT_IMPORT,         /* offers where from BKP_ACT_SOURCE,         /* index in... | include | 12 | 4 |
| `include/bookmarks.h` | bm_info: #define BM_NONE 0u #define BM_ROOT 1u typedef enum bm_status { BM_OK = 0, BM_ERR_ARG... | include | 24 | 4 |
| `include/border_collapse.h` | conflict resolution of the collapsing border model (CSS 2.1 17.6.2). | include | 5 | 4 |
| `include/box_blur.h` | Gaussian blur of an 8-bit alpha mask by three box passes per axis (spec/box_blur.md). | include | 5 | 5 |
| `include/box_hit.h` | bh_pick_rect: The rect itself (NULL: none). | include | 4 | 4 |
| `include/box_style.h` | bx_edges: anything longer fails closed instead of truncating into a wrong match. #define... | include | 32 | 12 |
| `include/box_tree.h` | bt_size: STRETCH is v1-approximated as START (the engine has no mechanism to force a leaf's *... | include | 46 | 7 |
| `include/browser.h` | browser_closed: Transient status line (a toast, e.g. "blocked: insecure http link"). msg is... | include | 30 | 4 |
| `include/cached_fetch.h` | cf_set_store: Cache-aware GET. | include | 4 | 3 |
| `include/canvas2d.h` | c2d_save: Setting width/height: cleared to transparent and the context state reset (also for the... | include | 52 | 4 |
| `include/canvas_text.h` | cvt_req_ok: uint32_t bold, italic, outline;          /* outline 0: metrics only uint32_t rtl... | include | 13 | 6 |
| `include/cert_log.h` | clg_receipt: size_t      key_len; int64_t     since_ms;  /* of the current state: for a retired... | include | 11 | 7 |
| `include/cert_status.h` | cst_must_staple: Judges the DER response `der` (NULL or n == 0 => CST_NONE) for `leaf`. chain... | include | 5 | 4 |
| `include/chrome_layout.h` | chl_set_actions: Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu... | include | 51 | 7 |
| `include/clip_shape.h` | csh_len: #ifndef FREEDOM_CLIP_SHAPE_H #define FREEDOM_CLIP_SHAPE_H #ifdef __cplusplus #error... | include | 9 | 5 |
| `include/compositor.h` | cx_style: A box's resolved style, in the SAME value-spaces as css.h: position uses css_position... | include | 11 | 4 |
| `include/cookie.h` | ck_from_script: One document.cookie assignment on the document at host (lowercase) and path. | include | 20 | 8 |
| `include/cookie_jar.h` | cj_site: #define FREEDOM_COOKIE_JAR_H #ifdef __cplusplus #error "Freedom is pure C (C11). | include | 10 | 3 |
| `include/csp.h` | csp_inline_attr_ok: csp -- whether a document's Content-Security-Policy lets its inline event... | include | 3 | 7 |
| `include/csp_match.h` | cspm_asker: The element that asks. nonce: its nonce, "" or NULL when none. inserted: a script... | include | 13 | 10 |
| `include/csp_request.h` | csp_request (cspr_) -- whether the policies of the document that asks admit a request (spec/csp.md). | include | 3 | 6 |
| `include/css.h` | css_style: A resolved presentation. | include | 179 | 50 |
| `include/css_atrule.h` | car_ops: The questions @supports asks the caller's own engine. prop is lowercased and * both... | include | 11 | 3 |
| `include/css_box.h` | cb_lp3: One <length-percentage>: px, per-mille and thousandths of an em and of a line (already... | include | 39 | 6 |
| `include/css_chain.h` | cch_state: The document's dynamic state (spec/css_select.md "Estado dinamico"): what :hover... | include | 19 | 6 |
| `include/css_color.h` | cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for... | include | 7 | 16 |
| `include/css_computed.h` | ccm_get: Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL... | include | 9 | 5 |
| `include/css_counter.h` | cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are *... | include | 23 | 4 |
| `include/css_decl.h` | The sheet's two string pools -- background url()s, and the ::before/::after | include | 13 | 12 |
| `include/css_gradient.h` | The first url(...) token of val, unquoted and trimmed, into out. | include | 17 | 7 |
| `include/css_import.h` | ci_scan: Reads the leading @import rules of css[0,len) into out (at most cap). | include | 17 | 7 |
| `include/css_index.h` | cix_build: Builds the index over sels[0,n) into *idx, overwriting it (a built index must be *... | include | 9 | 3 |
| `include/css_length.h` | cl_ctx: The state a <length> is measured against. | include | 23 | 12 |
| `include/css_mask.h` | CSS Masking 1, alpha gradients only (spec/css_mask.md). | include | 10 | 4 |
| `include/css_motion.h` | cmo_css: uint32_t mask;              /* CMO_G_* set here float    v[CMO_NV]; } cmo_vals; enum {... | include | 42 | 5 |
| `include/css_mq.h` | cmq_container: @container condition s[0,len) (optionally led by a container name) is SURELY true... | include | 12 | 5 |
| `include/css_nest.h` | cn_has_nesting: 1 iff some style rule's block holds a nested block (a rule or a conditional... | include | 7 | 4 |
| `include/css_select.h` | css_attr_match: Sub-selector for :not()/:is()/:where(): simple compounds with only *... | include | 57 | 18 |
| `include/css_text.h` | - | include | 16 | 3 |
| `include/css_values.h` | Single owner of CSS value interpretation for colors and backgrounds. | include | 9 | 8 |
| `include/css_vars.h` | cvr_table: Zero-initialise ({0}) before first use. | include | 19 | 5 |
| `include/data_refs.h` | dr_add: Stores url[0, len) once. | include | 15 | 4 |
| `include/data_url.h` | du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/... | include | 7 | 17 |
| `include/dbg_core.h` | dbg_breaks_has: typedef struct dbg_break { char    *file;                  /* owned int... | include | 23 | 10 |
| `include/disk_store.h` | ds_free: Reads and decrypts path. | include | 3 | 5 |
| `include/dnr.h` | dnr_finish: Adds one rule-resource file (a JSON array of rules) of extension ext (0-based, the... | include | 19 | 4 |
| `include/dnr_redirect.h` | drd_parse: Compiles the action.redirect object `node` into a NUL-terminated plan (never holding... | include | 5 | 2 |
| `include/dnr_regex.h` | drx_groups: DRX_OK = 0, DRX_ERR_SYNTAX,   /* outside the accepted subset (isRegexSupported... | include | 14 | 6 |
| `include/doc_title.h` | doc_title -- the <title> of a received document that has not been laid out yet | include | 3 | 4 |
| `include/dom.h` | dom_ns: /* Node at the given document-order position, or DOM_NODE_NONE if out of range.... | include | 50 | 27 |
| `include/dom_debug.h` | dd_format: Formats doc into out[0..cap) as a NUL-terminated, line-oriented dump (see the spec... | include | 4 | 5 |
| `include/download.h` | dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media... | include | 15 | 5 |
| `include/exact_key.h` | exact_key (ek_) -- a cache key built by OBSERVING every input of what is cached, compared | include | 9 | 4 |
| `include/ext_action.h` | xc_view: #include <stddef.h> #include <stdint.h> #include "json_lite.h" #define XC_ICON_PX   32u... | include | 15 | 4 |
| `include/ext_api.h` | xa_frame: int      tab_op;                        /* xa_tab_op uint32_t tab_id... | include | 43 | 7 |
| `include/ext_buf.h` | xb_str: while (c < b->n + l + 1) c *= 2; char *g = (char *)realloc(b->p, c); if (g == NULL) {... | include | 6 | 3 |
| `include/ext_host.h` | xh_out: A message a background produced; data == NULL means that background is gone (crashed or... | include | 20 | 4 |
| `include/ext_inject.h` | xj_done: A finished injection: data (malloc'd) is "b\t<call>\t[...]" or... | include | 18 | 4 |
| `include/ext_install.h` | xi_offer: 1 when the response is a package to offer: a package Content-Type, or a URL path... | include | 13 | 4 |
| `include/ext_menu.h` | xu_ctx: #define XU_ID_MAX       256u    /* bytes of an id, as JSON #define XU_LABEL_MAX    160u... | include | 23 | 6 |
| `include/ext_msg.h` | xm_parsed: #endif #include <stddef.h> #include <stdint.h> #define XM_MAX_MSG      (1u << 20)... | include | 33 | 5 |
| `include/ext_persist.h` | xp_file_name: #define XP_DIR        "extdata" #define XP_NAME_LEN   64u                       /*... | include | 7 | 4 |
| `include/ext_pin.h` | xpn_version_cmp: xpn_rec v[XPN_MAX]; size_t  n; } xpn_list; /* What is different about the... | include | 20 | 4 |
| `include/ext_prompt.h` | xpr_build: Lays the panel out under y = top, at anchor_x when it fits. | include | 21 | 4 |
| `include/fb_cmdline.h` | fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define... | include | 18 | 5 |
| `include/fb_panes.h` | fbp_css_kind: Live CSS editing: what line `line` of the CSS panel's text stands for. | include | 25 | 8 |
| `include/file_grant.h` | fg_clear: #include <stddef.h> #define FG_SCHEME     "freedom-file:" #define FG_TOKEN_HEX  32u... | include | 11 | 4 |
| `include/file_picker.h` | fpk_accepts: } fpk_entry; typedef enum fpk_part { FPK_OUTSIDE = 0, FPK_PANEL, FPK_UP, FPK_PATH... | include | 17 | 5 |
| `include/find_text.h` | ft_piece: One laid-out text piece. gap_before = 1: white space separates it from the previous *... | include | 18 | 4 |
| `include/flat_tree.h` | ft_set_sheet_off: lxb_dom_node_t.user of an ELEMENT or text: bit 0 = the node is a direct child... | include | 11 | 6 |
| `include/flex_layout.h` | fx_item: void fx_abspos_static(int justify, int align, int direction, double cw, double ch... | include | 57 | 16 |
| `include/fmp4.h` | default_dur: fmp4 -- cuts an ISO BMFF byte stream (Media Source Extensions) into initialization... | include | 14 | 6 |
| `include/form.h` | fm_field: One named control. value == NULL is treated as the empty value; name == NULL is *... | include | 15 | 4 |
| `include/frame_broker.h` | fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for... | include | 22 | 8 |
| `include/frame_clock.h` | active: frame_clock (fc_) — pure animation frame scheduler. | include | 7 | 3 |
| `include/frame_host.h` | wxs_store: The user's WebExtensions (spec/webext.md): each frame document gets the content... | include | 42 | 4 |
| `include/frame_policy.h` | frp_embed_ok: hdrs: response lines ("name: value\n"), NULL = unknown = no restriction. csp: its... | include | 4 | 4 |
| `include/freebug.h` | fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated).... | include | 18 | 16 |
| `include/freedom_build.h` | What this binary was built from: "0.0.86-3-gabc1234+changes (2026-12-22)". | include | 2 | 2 |
| `include/freedom_config.h` | - | include | 70 | 19 |
| `include/gl_wire.h` | glw_reply: /* Bytes of d such images one after another; 0 also past GLW_MAX_DEPTH or... | include | 42 | 10 |
| `include/gpu_proc.h` | gpu_status: Parent side: gpu_client spawns the process lazily (fork + exec of this binary with... | include | 12 | 7 |
| `include/grid_tracks.h` | Column track sizing by content (CSS Grid 1 sections 11.3 to 11.8). | include | 6 | 6 |
| `include/group_index.h` | gi_build: Groups item i under keys[i] when 0 <= keys[i] < nkeys (other keys are left out). | include | 3 | 4 |
| `include/header_ops.h` | ho_op: 1 when the answer whose header lines these are lets origin read it without credentials... | include | 14 | 8 |
| `include/hit_stack.h` | hs_pick: e[0,n) in tree order (a parent before its children, siblings in order). | include | 7 | 5 |
| `include/hls.h` | hls_segment: or variant info. | include | 11 | 6 |
| `include/host_conf.h` | hcf_shipped_dir: Pure. | include | 10 | 5 |
| `include/hostblock.h` | hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted... | include | 14 | 5 |
| `include/hostedit.h` | he_edit: Rewrites a hosts-format text without any mention of host (nor of "!host"), then appends... | include | 8 | 4 |
| `include/html_parse.h` | hp_script: One executable <script>. | include | 27 | 28 |
| `include/http_cache.h` | hc_parse_http_date: } hc_class; typedef struct hc_meta { char   final_url[HC_URL_MAX]; char... | include | 20 | 3 |
| `include/identity.h` | idn_defaults: typedef struct idn_config { char   user_agent[IDN_UA_MAX];  /* "" = FP_USER_AGENT... | include | 22 | 6 |
| `include/idle_lock.h` | idle_lock (ilk_) -- when an unused window locks itself (spec/profile.md 7). | include | 4 | 4 |
| `include/image_decode.h` | img_pixels: A decoded bitmap that owns its pixel buffer. | include | 14 | 8 |
| `include/image_loader.h` | il_result: #ifdef __cplusplus #error "Freedom is pure C (C11). | include | 10 | 3 |
| `include/img_memo.h` | imc_new: img_memo -- a bounded LRU of decoded images by URL, reused across repaints of one page... | include | 10 | 4 |
| `include/import_map.h` | im_resolve: Resolves specifier as imported from base (the importing module's URL). | include | 10 | 5 |
| `include/inner_scroll.h` | isc_clamp: typedef struct isc_entry { uint32_t node; unsigned used; double top; } isc_entry... | include | 15 | 5 |
| `include/input_queue.h` | iq_push: } iq_item; typedef struct iq_queue { iq_item *v;             /* IQ_MAX slots, allocated... | include | 22 | 4 |
| `include/js_addons.h` | js_addons (jam_) -- navigator.mozAddonManager for addons.mozilla.org (spec/ext_prompt.md). | include | 2 | 2 |
| `include/js_adopt.h` | jad_install: document or on a shadow root. | include | 5 | 3 |
| `include/js_blob.h` | jbl_install: #error "Freedom is pure C (C11). | include | 6 | 2 |
| `include/js_canvas.h` | jc_take_dirty: Installs the 2D context for every scripted page; with load_images != 0 (a trusted... | include | 3 | 2 |
| `include/js_clipboard.h` | js_clipboard (jcb_) -- a page puts text on the clipboard (spec/js_clipboard.md). | include | 2 | 2 |
| `include/js_collection.h` | js_collection -- live HTMLCollection objects (spec/js_collection.md). | include | 2 | 2 |
| `include/js_console.h` | jcn_page_frame: js_console -- the page's `console` (Console Standard) writing into Freebug. | include | 3 | 2 |
| `include/js_cookie.h` | - | include | 1 | 3 |
| `include/js_crypto.h` | js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md). | include | 2 | 2 |
| `include/js_csp.h` | - | include | 2 | 2 |
| `include/js_cssom.h` | js_cssom -- CSSStyleDeclaration objects shaped like Firefox's (spec/js_cssom.md). | include | 2 | 2 |
| `include/js_cssrule.h` | jcu_install: js_cssrule -- the CSSOM rule tree behind every sheet script can read... | include | 2 | 2 |
| `include/js_debug.h` | jdbg_new: A script stopped: state[0,n) says where ("<line>\t<file>\n", then the text the panel... | include | 9 | 3 |
| `include/js_doc_all.h` | js_doc_all -- document.all, the one [[IsHTMLDDA]] object of the platform (spec/js_doc_all.md). | include | 2 | 2 |
| `include/js_doc_write.h` | jdw_install: js_doc_write -- document.write, writeln, open and close (spec/js_doc_write.md).... | include | 2 | 2 |
| `include/js_dom.h` | jd_iframe_track: Tracks iframes already processed by jd_process_iframes, to avoid re-fetching... | include | 28 | 26 |
| `include/js_dynscript.h` | jds_parser_done: js_dynscript -- the <script> elements a script inserts (HTML 4.12.1). | include | 3 | 2 |
| `include/js_env.h` | - | include | 4 | 4 |
| `include/js_event_model.h` | js_event_model -- the DOM event interfaces (spec/js_event_model.md). | include | 2 | 2 |
| `include/js_event_target.h` | - | include | 2 | 2 |
| `include/js_ext.h` | jx_port_new: #define JX_MAX_DELIVER ((size_t)72u << 20)   /* one message INTO a worker... | include | 21 | 4 |
| `include/js_geom.h` | jg_init: int32_t     lw, lh;           /* w, h before any transform: offsetWidth (CSSOM View 7)... | include | 30 | 12 |
| `include/js_idl.h` | js_idl -- what the platform's interfaces declare, over the host's own objects (spec/js_idl.md). | include | 3 | 3 |
| `include/js_inner_text.h` | js_inner_text -- HTMLElement.innerText as rendered (HTML 3.2.7, spec/js_inner_text.md). | include | 2 | 2 |
| `include/js_intl.h` | ji_install: Installs `Intl` and the Number/BigInt/Date toLocale* methods that delegate to it. *... | include | 2 | 3 |
| `include/js_link.h` | jl_start: Starts the request of link id on element h. dest is "style" or "script"; a data: url... | include | 4 | 2 |
| `include/js_location.h` | jd_take_history: Drains the history operations page JS performed since the last call: an owned... | include | 11 | 2 |
| `include/js_media.h` | jm_touch: The page shows this <video>: it loads as its attributes say, even when no script ever... | include | 3 | 2 |
| `include/js_mse.h` | jme_state: js_mse -- MediaSource / SourceBuffer for a trusted page (spec/mse.md): the appended... | include | 5 | 3 |
| `include/js_named.h` | jnm_install: js_named -- named access on the Window object (HTML 7.2.2.3, spec/js_named.md). | include | 3 | 4 |
| `include/js_native.h` | - | include | 2 | 9 |
| `include/js_navigation.h` | jnv_install: js_navigation -- window.navigation (HTML 7.2.6, spec/js_navigation.md) over the... | include | 2 | 2 |
| `include/js_policy.h` | jsp_trusted: Trusted-host doctrine (Hito 28): a host the user declared trustworthy TWICE -- its... | include | 7 | 5 |
| `include/js_range.h` | js_range -- Range, StaticRange and Selection (DOM Standard 5, spec/js_range.md). | include | 2 | 2 |
| `include/js_reflect.h` | jrf_install: js_reflect -- the DOM surface every browser has and pages call unguarded... | include | 3 | 6 |
| `include/js_sandbox.h` | js_limits: Per-evaluation resource limits. | include | 45 | 55 |
| `include/js_text.h` | js_text -- the page-visible TextDecoder and TextEncoder classes (spec/text_codec.md). | include | 2 | 2 |
| `include/js_trusted.h` | jt_scan_frames: Marks the <iframe> elements added since the last scan and queues their opens and... | include | 19 | 4 |
| `include/js_url.h` | js_url -- the page-visible URL and URLSearchParams classes (spec/url_whatwg.md). | include | 2 | 2 |
| `include/js_wasm.h` | - | include | 2 | 2 |
| `include/js_web.h` | jwb_install: #ifndef FREEDOM_JS_WEB_H #define FREEDOM_JS_WEB_H #ifdef __cplusplus #error "C... | include | 8 | 5 |
| `include/js_web_data.h` | The host scripts of src/shims, embedded by tools/gen_shims.c in the order the Makefile lists them. | include | 4 | 1 |
| `include/js_webaudio.h` | jau_state: over the engine (web_audio.h), whose contexts live here, in the confined worker. | include | 5 | 2 |
| `include/js_webauthn.h` | js_webauthn -- WebAuthn as Firefox on Linux answers with no authenticator (spec/js_webauthn.md). | include | 2 | 3 |
| `include/js_webgl.h` | - | include | 1 | 2 |
| `include/json_lite.h` | jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else). | include | 23 | 20 |
| `include/lazy_load.h` | - | include | 1 | 2 |
| `include/line_break.h` | soft wrap opportunities inside a word (UAX 14, as Firefox takes them). | include | 7 | 4 |
| `include/link_nav.h` | ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for *... | include | 11 | 10 |
| `include/link_preview.h` | - | include | 6 | 4 |
| `include/link_sheets.h` | lks_item: #include <stddef.h> #include <stdint.h> #define LKS_MAX 2048u           /* links... | include | 17 | 4 |
| `include/load_status.h` | lds_state: load_status (lds_) -- how far a navigation is and what the window says about it: a... | include | 9 | 4 |
| `include/local_store.h` | ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and... | include | 11 | 10 |
| `include/mask_cache.h` | mask_cache (mkc_) -- 8-bit alpha masks retained across frames (spec/mask_cache.md). | include | 11 | 4 |
| `include/media_convert.h` | mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may... | include | 8 | 4 |
| `include/media_decoder.h` | md_cmd: Communicates with the parent over two pipes: out_fd: decoder → parent (frames, stream... | include | 12 | 7 |
| `include/media_frames.h` | mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages... | include | 20 | 10 |
| `include/media_pcm.h` | mpc_push: Appends n bytes at rate/ch; the first call fixes the format. | include | 14 | 7 |
| `include/media_probe.h` | - | include | 9 | 4 |
| `include/media_probe_audio.h` | mpra_probe: 1 when it is one of them, with *seconds its length (0 = unknown, may be not finite... | include | 2 | 2 |
| `include/motion.h` | mo_reset: #endif #include "css_motion.h" typedef struct mo_state mo_state; /* Events to fire... | include | 8 | 5 |
| `include/mp4_remux.h` | - | include | 7 | 4 |
| `include/mse_player.h` | msp_state: What the browser's own controls show of an element; known = the page plays it here... | include | 15 | 2 |
| `include/mse_store.h` | mst_remove: Copies a media segment in. | include | 21 | 4 |
| `include/mse_wire.h` | mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0... | include | 24 | 6 |
| `include/msg_port.h` | mp_transfer: End `side` of channel gid moves from window `from` to window `to` (registers a new... | include | 16 | 5 |
| `include/nav_token.h` | nt_set_progress: How far the navigation is (spec/load_status.md): written by its threads, read... | include | 13 | 4 |
| `include/net_guard.h` | ng_request: #ifndef __STDC_VERSION__ #error "net_guard requires C11" #endif #ifdef __cplusplus... | include | 9 | 4 |
| `include/net_realm.h` | nr_realm_allows_http: 1 iff plain http:// is acceptable for this realm. | include | 10 | 4 |
| `include/os_sandbox.h` | os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0... | include | 17 | 6 |
| `include/page_load.h` | pgl_css: Contract: spec/page_load.md. | include | 13 | 3 |
| `include/page_menu.h` | pm_ctx: #define PM_ROW_MIN_H  18.0 #define PM_SEP_H      9.0 #define PM_PAD        5.0   /*... | include | 21 | 3 |
| `include/page_view.h` | Separates the sheets that precede the document's <style> text (extension, <link>, @import) from... | include | 179 | 21 |
| `include/pdf_export.h` | pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order)... | include | 10 | 5 |
| `include/perf_trace.h` | pt_init: #define PT_MAX_SAMPLES 256 typedef struct pt_stage_stats { uint64_t... | include | 17 | 3 |
| `include/popup_link.h` | pl_note: #define PL_MAX_LINKS 32 #define PL_MAX_TOKEN 65535 #define PL_REL_MAX   8      /*... | include | 16 | 4 |
| `include/pq_seal.h` | pqs_buf_free: DER of the PRIVATE key: secret, the caller seals it before it touches disk. *der... | include | 8 | 3 |
| `include/prefetch.h` | pf_ref: One scanned reference. url is the RAW attribute value (the policy-gated fetcher *... | include | 29 | 6 |
| `include/prefs.h` | prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, *... | include | 20 | 7 |
| `include/pres_hints.h` | pres_hints (ph_) -- HTML presentational attributes as zero-specificity style. | include | 17 | 4 |
| `include/profile.h` | profile_has_password: The master password (spec 6). | include | 13 | 3 |
| `include/psl_data.h` | - | include | 7 | 1 |
| `include/render_doc.h` | img_fail_reason: Reason an ALLOWed image could not be loaded (post-decision failure). | include | 37 | 8 |
| `include/render_policy.h` | rdp_caps: Render capabilities for a page. | include | 9 | 9 |
| `include/renderer.h` | rd_result_free: Renders untrusted HTML out-of-process and returns an inert title + text. html ==... | include | 7 | 2 |
| `include/req_meta.h` | req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md). | include | 25 | 26 |
| `include/request_policy.h` | rp_headers_have: 1 when the sanitized block `lines` carries a header called `name`... | include | 15 | 17 |
| `include/resource_gate.h` | resource_gate (rsg_) -- X-Content-Type-Options and the Cross-Origin-*-Policy headers... | include | 6 | 5 |
| `include/scroll_req.h` | srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom... | include | 14 | 8 |
| `include/secure_fetch.h` | sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. *... | include | 53 | 10 |
| `include/sel_syntax.h` | sel_syntax (sx_) -- is a selectors string well formed? | include | 3 | 4 |
| `include/select_menu.h` | sm_buf: #define SM_IN_GROUP 8u #define SM_HIDDEN   16u #define SM_FLAGS    31u #define... | include | 21 | 6 |
| `include/settings_page.h` | stp_item: /* The line icon of an item. | include | 41 | 5 |
| `include/sha2.h` | sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and... | include | 6 | 5 |
| `include/sheet_cache.h` | shc_key: Every input of the parse. | include | 15 | 6 |
| `include/shm_slots.h` | ss_committed: Chooses the slot to paint into: the current one if free, else the other free one. | include | 7 | 2 |
| `include/smooth_scroll.h` | from: smooth_scroll (sms_) -- pure arithmetic of the page's animated scroll: a cubic ease-out... | include | 9 | 4 |
| `include/sri.h` | sri_hash_ok: sri -- Subresource Integrity (spec/sri.md): whether bytes are the ones an integrity... | include | 4 | 6 |
| `include/style_set.h` | Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER | include | 2 | 4 |
| `include/subreq_batch.h` | sqb_res: #include <stddef.h> #include "req_meta.h" #define SQB_MAX_JOBS 64 typedef struct... | include | 17 | 3 |
| `include/svg_paint.h` | svp_draw: Paints `img` into the rect [x, y, w, h] of `cr`, scaled uniformly and centred... | include | 4 | 3 |
| `include/svg_raster.h` | sr_sniff: 1 when the first element of the document (after BOM, whitespace, the XML *... | include | 6 | 5 |
| `include/svg_render.h` | sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g>... | include | 35 | 8 |
| `include/tab.h` | tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState... | include | 103 | 21 |
| `include/table_layout.h` | table_layout (tl_) -- used column widths of a table (automatic table layout). | include | 12 | 4 |
| `include/text_case.h` | Case mapping for text-transform and synthesized small caps (spec/text_case.md). | include | 8 | 4 |
| `include/text_codec.h` | tcd_state: #ifndef FREEDOM_TEXT_CODEC_H #define FREEDOM_TEXT_CODEC_H #ifdef __cplusplus #error... | include | 7 | 4 |
| `include/text_select.h` | txs_block: #ifndef FREEDOM_TEXT_SELECT_H #define FREEDOM_TEXT_SELECT_H #ifdef __cplusplus #error... | include | 18 | 4 |
| `include/text_shape.h` | tsh_font: Font selector: a css_font_family bucket (CSS_FF_*) plus weight/slant flags. | include | 32 | 8 |
| `include/textfield.h` | tf_field: #include <stddef.h> #ifdef __cplusplus #error "Freedom is pure C (C11). | include | 28 | 4 |
| `include/tls_impersonate.h` | ti_req: Request: parent -> helper. | include | 23 | 5 |
| `include/ui.h` | ui_line: A laid-out line is a contiguous slice [offset, offset+len) of the source * text (no... | include | 22 | 6 |
| `include/url.h` | url_parts: Components of a validated absolute https URL, sliced for a JS location object. | include | 21 | 28 |
| `include/url_clean.h` | url_clean (ucl_) -- an address without the per-person click identifiers of ad networks... | include | 2 | 4 |
| `include/url_whatwg.h` | uw_url: #include <stddef.h> #define UW_MAX_LEN ((size_t)32 * 1024 * 1024) typedef enum uw_status... | include | 9 | 4 |
| `include/utf8_step.h` | u8_prev: fields, omnibox, settings) moves and deletes by whole characters, never through the... | include | 8 | 11 |
| `include/util.h` | — shared pure helpers (no I/O except where noted). | include | 6 | 11 |
| `include/video_controls.h` | vcl_layout: Lays out the bar inside the video rect (x,y,w,h). | include | 30 | 5 |
| `include/video_pick.h` | Which video a click plays (spec/video_pick.md). | include | 5 | 3 |
| `include/video_scan.h` | First `.m3u8` (else `.mp4`) URL written in a document's bytes, scripts included: a player page | include | 3 | 4 |
| `include/view_check.h` | vck_links: Turns every link to a record that does not exist into "none" and checks that no box... | include | 2 | 4 |
| `include/wa_dsp.h` | wad_log2: wa_dsp -- the arithmetic of web_audio (spec/web_audio.md): elementary functions, FFT... | include | 14 | 4 |
| `include/wamr_glue.h` | wg_engine_new: WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a... | include | 10 | 4 |
| `include/web_audio.h` | wau_new: WAU_K_DISCRETE, WAU_K_FFT, WAU_K_SMOOTH, WAU_K_MIN_DB, WAU_K_MAX_DB, WAU_K_NORMALIZE... | include | 40 | 3 |
| `include/web_request.h` | wr_set_ext: Declares extension ext from its manifest: webRequest, webRequestBlocking and the... | include | 23 | 4 |
| `include/web_storage.h` | wst_area: web_storage — in-MEMORY localStorage for trusted hosts (owner decision: nothing... | include | 17 | 12 |
| `include/web_store.h` | cws_item_id: #include <stddef.h> #include <stdint.h> #define CWS_ID_LEN      32u #define... | include | 8 | 4 |
| `include/webcaps.h` | wc_caps: Full capability table for one page. | include | 8 | 4 |
| `include/webcrypto.h` | webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes. | include | 26 | 6 |
| `include/webcrypto_rsa.h` | webcrypto_rsa (wrs_) -- the RSA half of crypto.subtle (spec/webcrypto.md, "RSA"), over bytes. | include | 19 | 5 |
| `include/webext.h` | wx_cscript: WX_ITEM_JS runs in the extension's isolated world. | include | 48 | 16 |
| `include/webext_store.h` | wxs_hdr_ask: Who asks for a request whose headers the extensions may change (spec/dnr.md 2b). | include | 39 | 7 |
| `include/webfont.h` | wf_seen: The @font-face blocks of css that `seen` does not know yet, one after another... | include | 27 | 16 |
| `include/webfont_load.h` | wf_sheet: One collected stylesheet: text plus the URL it was fetched from (the * resolution base... | include | 8 | 5 |
| `include/wire_identity.h` | The connection says what the User-Agent says (spec/wire_identity.md): Firefox 153's TLS | include | 27 | 5 |
| `include/wire_tls.h` | OpenSSL glue of spec/wire_identity.md section 2.1: shapes an SSL_CTX into Firefox 153's ClientHello. | include | 3 | 2 |
| `include/wl_display.h` | wd_pick: Choose the lowest-numbered "wayland-N" (N = digits only) from names[0..n). | include | 6 | 3 |
| `include/wl_guard.h` | wlg_start: wl_guard -- keeps the Wayland connection drained while the GUI thread is busy. | include | 5 | 3 |
| `include/ws_hub.h` | wh_new: #define WH_MAX 8   /* == JD_WS_MAX: sockets per page /* Event kinds delivered to the... | include | 15 | 3 |
| `include/xfer_loop.h` | xl_forget: site picks the pool (NULL is ""). | include | 2 | 4 |
| `include/zip_read.h` | zr_open: Parses the central directory of the ZIP in data (borrowed: it must outlive the... | include | 12 | 6 |
| `include/zoom.h` | zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser. | include | 10 | 5 |
| `install.sh` | Exit immediately if a command exits with a non-zero status, | root | 0 | 0 |
| `run_freedom.sh` | Thin wrapper over the Makefile (single source of truth). | root | 0 | 0 |
| `src/about_page.c` | match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s does not *... | src | 6 | 0 |
| `src/addon_api.c` | addon_api -- see include/addon_api.h and spec/ext_prompt.md. | src | 5 | 0 |
| `src/anchor.c` | — the indicated part of a document and where it sits (spec/anchor.md). | src | 11 | 0 |
| `src/anti_fp.c` | - | src | 23 | 0 |
| `src/app_menu.c` | - | src | 10 | 0 |
| `src/audio_sink.c` | exec_player: SIGKILL + blocking reap: a raw PCM player holds no state, and it MUST have released... | src | 8 | 0 |
| `src/block_flow.c` | block_flow (bf_) -- vertical margin collapsing. | src | 4 | 0 |
| `src/blur_cache.c` | One retained blur: buf holds the input pixels, then the output, both without padding. | src | 12 | 0 |
| `src/bookmark_io.c` | entry: } if (is_name(k.p, k.n, "href") && g->href.p == NULL) g->href = v; else if (is_name(k.p... | src | 36 | 0 |
| `src/bookmark_page.c` | line_open: } static void icon(stp_item *it, stp_icon i, int on) { if (it != NULL) { it->icon =... | src | 37 | 0 |
| `src/bookmarks.c` | sink: +m.dups; } to[i] = have; } if (st != BM_OK) while (n_made > 0) (void)bm_remove(dst... | src | 50 | 0 |
| `src/border_collapse.c` | see border_collapse.h and spec/border_collapse.md. | src | 5 | 0 |
| `src/box_blur.c` | box_recip: floor((sum + bw/2) / bw) without a division: m = floor(2^32 / bw) + 1 makes (n * m)... | src | 9 | 0 |
| `src/box_hit.c` | inside: box_hit -- the element under the pointer when no text is (spec/box_hit.md). | src | 8 | 0 |
| `src/box_style.c` | tag_row: One row of the user-agent sheet. | src | 51 | 0 |
| `src/box_tree.c` | layout_block: Block container: stack non-none children vertically, collapsing each child's top *... | src | 55 | 0 |
| `src/browser.c` | clear_status: #include <stdlib.h> #include <math.h> #include <string.h> static void... | src | 58 | 0 |
| `src/cached_fetch.c` | trace: fetcher, and so the same policy, as an uncached request.  #define _POSIX_C_SOURCE 200809L... | src | 14 | 0 |
| `src/canvas2d.c` | singular: Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE, where one... | src | 80 | 0 |
| `src/canvas_text.c` | canvas_text (cvt_) -- implementation. | src | 32 | 0 |
| `src/canvas_text_wire.c` | The bounds of canvas_text's wire, checked on both sides: no font library here. | src | 2 | 0 |
| `src/cert_log.c` | cert_log -- see include/cert_log.h and spec/cert_log.md. | src | 21 | 0 |
| `src/cert_log_known.c` | Generated by `make cert-logs` from Firefox's CTKnownLogs.h (MPL 2.0) and the public roots. | src | 1 | 0 |
| `src/cert_status.c` | cert_status -- see include/cert_status.h and spec/cert_status.md. | src | 14 | 0 |
| `src/chrome_layout.c` | chrome_layout -- browser chrome geometry + identity badge. spec/chrome_layout.md | src | 26 | 0 |
| `src/clip_shape.c` | clip_shape -- see include/clip_shape.h and spec/clip_shape.md. | src | 19 | 0 |
| `src/compositor.c` | eff_z: Not a stacking context: a positioned box with z:auto still paints in the *... | src | 10 | 0 |
| `src/cookie.c` | domain_match: while (s.n > 0 && (s.p[0] == ' ' \|\| s.p[0] == '\t')) { ++s.p; --s.n; } while (s.n... | src | 28 | 0 |
| `src/cookie_jar.c` | --- ephemeral cookie jars (in-memory, zero persistence, Zero Knowledge) --- | src | 33 | 0 |
| `src/csp.c` | - | src | 4 | 0 |
| `src/csp_internal.h` | The tokens of a serialized policy, shared by csp.c and csp_match.c. | src | 9 | 4 |
| `src/csp_match.c` | split_host: for (size_t i = 0; i < a.n; ++i) if (lower(a.p[i]) != lower(b.p[i])) return 0... | src | 39 | 0 |
| `src/csp_request.c` | csp_request -- see include/csp_request.h and spec/csp.md. | src | 2 | 0 |
| `src/css.c` | parse_num: Parses a leading non-negative number (digits + optional fraction). | src | 109 | 0 |
| `src/css_atrule.c` | keyword_at: Scratch size for one declaration or selector handed to the caller. | src | 12 | 0 |
| `src/css_bg_layers.c` | The layers of `background` (CSS Backgrounds 3 section 2.4). | src | 10 | 0 |
| `src/css_box.c` | calc_val: bare0: the token was a unitless 0. | src | 69 | 0 |
| `src/css_cascade.c` | cq_container_box: The element's nearest query container's content box for container query units... | src | 23 | 0 |
| `src/css_chain.c` | cch_node: One element's selector inputs (tag/id/classes) plus its css_element view, with *... | src | 40 | 0 |
| `src/css_color.c` | normalize: Trims surrounding ASCII spaces and lowercases into out (CC_TOKEN_MAX bytes). *... | src | 36 | 0 |
| `src/css_computed.c` | put_lp: if (alpha_pct == 0) return putf(out, cap, "rgba(%d, %d, %d, 0)", r, g, b); if (alpha_pct... | src | 54 | 0 |
| `src/css_computed_more.c` | wr: back to run its effects (transform, transitions, shadows, backgrounds). | src | 20 | 0 |
| `src/css_counter.c` | valid_name: A <custom-ident> usable as a counter name: identifier syntax, not a CSS-wide *... | src | 50 | 0 |
| `src/css_dispatch.c` | emit_scroll_side: One scroll-margin/-padding side (spec/scroll_req.md 3). | src | 16 | 0 |
| `src/css_expand.c` | emit_radius_corner: One corner longhand (border-top-left-radius and friends). | src | 37 | 0 |
| `src/css_expand_fx.c` | box_shadow_layer: One box-shadow layer: up to four lengths in order dx, dy, blur, spread, an... | src | 43 | 0 |
| `src/css_gradient.c` | find_gradient_call: Locates a gradient function call `fn` (e.g. "linear-gradient(") in v... | src | 36 | 0 |
| `src/css_has.c` | covers: reads Lexbor nodes. | src | 19 | 0 |
| `src/css_import.c` | css_import -- @import prelude reader (spec/css_import.md). | src | 19 | 0 |

Next: [INDEX_p2.md](INDEX_p2.md)
