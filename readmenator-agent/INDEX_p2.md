# Index (page 2 of 2)
Previous: [INDEX.md](INDEX.md)

| File | Purpose | Subsystem | Symbols | Used by |
|------|---------|-----------|---------|---------|
| `src/js_trusted.c` | ws_payload: } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for... | src | 20 | 0 |
| `src/js_url.c` | parts: "    toJSON(){ return V(this)[HREF]; }\n" "    static canParse(url,base=undefined){... | src | 6 | 0 |
| `src/js_wasm.c` | name_js: } } static JSValue to_js(JSContext *ctx, const wasm_val_t *v) { switch (v->kind) { case... | src | 31 | 0 |
| `src/js_webauthn.c` | - | src | 1 | 0 |
| `src/js_webgl.c` | n_create: for (uint32_t i = 0; i < GLW_MAX_CONTEXTS; ++i) free(st->s[i].b); free(st); } static... | src | 11 | 0 |
| `src/js_webgl_consts.h` | WebGL constants (generated once from the GLES 2/3 headers plus the WebGL-only names). | src | 1 | 1 |
| `src/json_lite.c` | parse_string: for (int k = 0; k < 4; ++k) { char c = p->s[p->i + (size_t)k]; v <<= 4; if (c >=... | src | 35 | 0 |
| `src/line_break.c` | see line_break.h and spec/line_break.md. | src | 19 | 0 |
| `src/link_nav.c` | clean_href: Removes tab/newline/CR anywhere and trims leading/trailing spaces, in place * into out. | src | 10 | 0 |
| `src/link_preview.c` | link_preview -- the status-strip description of a hovered link (spec/link_preview.md). | src | 7 | 0 |
| `src/link_sheets.c` | has_token: struct lks_set { lks_entry e[LKS_MAX]; size_t    n; uint32_t  next_id; }; static char... | src | 22 | 0 |
| `src/local_store.c` | - | src | 31 | 0 |
| `src/mask_cache.c` | One retained mask. tick orders recency (larger = more recent); buf NULL = free slot. | src | 14 | 0 |
| `src/media_convert.c` | media_convert -- decoded AVFrame to wire bytes. | src | 10 | 0 |
| `src/media_decoder.c` | send_error: #include <signal.h> #include <stdint.h> #include <stdio.h> #include <stdlib.h>... | src | 26 | 0 |
| `src/media_frames.c` | - | src | 8 | 0 |
| `src/media_frames_run.c` | rd_until: #include <string.h> #include <sys/wait.h> #include <time.h> #include <unistd.h>... | src | 6 | 0 |
| `src/media_probe.c` | mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void... | src | 15 | 0 |
| `src/mse_player.c` | data_end: Where playback from pos must stop for lack of data: the nearest end of a buffered range. | src | 51 | 0 |
| `src/mse_store.c` | free_init_slot: if (s == NULL) return; for (uint32_t i = 0; i < s->ninit; ++i)... | src | 11 | 0 |
| `src/mse_wire.c` | - | src | 10 | 0 |
| `src/msg_port.c` | - | src | 8 | 0 |
| `src/nav_token.c` | nav_token -- per-tab navigation identity shared with fetch threads. spec/nav_token.md | src | 10 | 0 |
| `src/net_guard.c` | net_guard -- see include/net_guard.h and spec/net_guard.md. | src | 14 | 0 |
| `src/net_realm.c` | ends_with_realm: True if the lowercased host (length n) ends with ".suffix" AND has at least one... | src | 10 | 0 |
| `src/os_sandbox.c` | os_prot_allowed: W^X mirror: mmap/mprotect keep their membership but lose any request that asks... | src | 49 | 0 |
| `src/page_load.c` | css_sink: c[n] = '\0'; return c; } void pgl_css_free(pgl_css *c) { if (c == NULL) return; for... | src | 16 | 0 |
| `src/page_menu.c` | page_menu (pm_) -- the right-click menu. spec/page_menu.md. | src | 12 | 0 |
| `src/page_view.c` | round_font: Rounds a font-size share (CSS_FONT_ONE units) to int, clamped to the same window one... | src | 118 | 0 |
| `src/page_view_internal.h` | pv_ptrmap: A small open-addressed map pointer -> int: the per-element verdict on a generated box... | src | 236 | 13 |
| `src/pdf_export.c` | - | src | 4 | 0 |
| `src/perf_trace.c` | - | src | 12 | 0 |
| `src/popup_link.c` | - | src | 8 | 0 |
| `src/pq_seal.c` | derive_key: pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out) { if (der ==... | src | 11 | 0 |
| `src/prefetch.c` | ci_starts: static int is_ws(char c) { return c == ' ' \|\| c == '\t' \|\| c == '\n' \|\| c == '\r' \|\|... | src | 30 | 0 |
| `src/prefs.c` | url_valid: A representable URL: 1..PREFS_MAX_URL-1 bytes, no control bytes, no DEL. * Space is... | src | 26 | 0 |
| `src/pres_hints.c` | pres_hints (ph_) -- see include/pres_hints.h and spec/pres_hints.md. | src | 18 | 0 |
| `src/profile.c` | keyfile_create: #include <unistd.h> #include <openssl/crypto.h> #include <openssl/rand.h>... | src | 9 | 0 |
| `src/pv_canvas.c` | - | src | 6 | 0 |
| `src/pv_clear.c` | Freedom - `clear` belongs to the element, not to each run in it (CSS 2.1 9.5.2, spec/float.md). | src | 2 | 0 |
| `src/pv_collapse.c` | the collapsing border model over the parsed tables (spec/border_collapse.md). | src | 10 | 0 |
| `src/pv_cols.c` | `<col>`/`<colgroup>` widths (CSS 2.1 17.3, spec/table_layout.md). | src | 8 | 0 |
| `src/pv_container.c` | node_next: pv_container — author flex/grid containers as structure: the builder helpers, the... | src | 54 | 0 |
| `src/pv_counters.c` | pv_cnt_resolve_field: static const char *pv_cnt_attr(void *ctx, const char *name) {... | src | 5 | 0 |
| `src/pv_generated.c` | takes_no_space: } static int blank(const char *s) { while (*s == ' ' \|\| *s == '\t' \|\| *s == '\n'... | src | 7 | 0 |
| `src/pv_inline.c` | is_bold_tag: Tags the user-agent sheet renders bold. | src | 49 | 0 |
| `src/pv_links.c` | - | src | 5 | 0 |
| `src/pv_live.c` | box_outside_table: The first box of the chain from `box` that is the table's own or further out... | src | 21 | 0 |
| `src/pv_media.c` | srcset_slot_width: Parses a sizes attribute ("(max-width: 600px) 100vw, 50vw") and returns the... | src | 21 | 0 |
| `src/pv_style.c` | ua_face: if (cs->margin_bottom != CSS_LEN_UNSET) h -= (double)cs->margin_bottom; return (h >... | src | 62 | 0 |
| `src/pv_svg_markup.c` | svm_escaped: while (nc < o->n + n + 1) nc *= 2; char *g = (char *)realloc(o->b, nc); if (g ==... | src | 12 | 0 |
| `src/render_doc.c` | rd_push: Appends one block, taking owned copies of text (required) and href (optional). *... | src | 29 | 0 |
| `src/render_policy.c` | - | src | 5 | 0 |
| `src/renderer.c` | - | src | 6 | 0 |
| `src/req_meta.c` | req_meta -- see include/req_meta.h and spec/req_meta.md. | src | 30 | 0 |
| `src/request_policy.c` | public_suffix_labels: Number of labels of the public suffix (eTLD) of a lowercased host... | src | 20 | 0 |
| `src/scroll_req.c` | element_scroll: The element's scroll for one block alignment inside the optimal viewing region *... | src | 8 | 0 |
| `src/secure_fetch.c` | tls_capture: Snapshot of the negotiated TLS state. curl exposes the live SSL* only while a... | src | 106 | 0 |
| `src/sel_syntax.c` | sel_syntax (sx_) -- is a selectors string well formed? | src | 20 | 0 |
| `src/select_menu.c` | next_record: char *o = b->s + b->n; o++ = (char)('0' + (flags & SM_FLAGS)); put_clean(o, value... | src | 15 | 0 |
| `src/settings_page.c` | flow: match(b, text); b->y += h; } static void shortcut(builder *b, const char *keys, const char... | src | 55 | 0 |
| `src/sha2.c` | pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a... | src | 15 | 0 |
| `src/sheet_cache.c` | sheet_cache -- see include/sheet_cache.h and spec/sheet_cache.md. | src | 17 | 0 |
| `src/smooth_scroll.c` | smooth_scroll (sms_) -- spec/smooth_scroll.md. | src | 6 | 0 |
| `src/style_set.c` | has_layer: #include <stdlib.h> #include <string.h> static uint64_t fnv1a(const char *s, size_t... | src | 4 | 0 |
| `src/subreq_batch.c` | subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md. | src | 20 | 0 |
| `src/svg_paint.c` | svg_paint — Cairo back end for the shapes svg_render extracted. | src | 11 | 0 |
| `src/svg_raster.c` | svg_raster -- SVG served as an image, rasterized inside the confined worker. spec/svg_raster.md. | src | 7 | 0 |
| `src/svg_render.c` | svg_render — inline <svg> markup -> a bounded list of geometric shapes. | src | 75 | 0 |
| `src/tab.c` | tab_write_full: The buffered pipe I/O of the tab protocol. | src | 70 | 0 |
| `src/tab_child.c` | child_cq_width: pv_cq_src.width: the element's laid-out border-box width from the last geometry... | src | 40 | 0 |
| `src/tab_child_css.c` | css_text_wrap: Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper. | src | 25 | 0 |
| `src/tab_child_ev.c` | write_ws: Writes the WebSocket block of a response: [n:int32] then per op *... | src | 28 | 0 |
| `src/tab_child_js.c` | tab_mod_resolve: Resolves a module specifier against the importing module's URL. | src | 30 | 0 |
| `src/tab_child_point.c` | next_in: #include "hit_stack.h" #include "js_geom.h" static int by_handle(const void *a, const... | src | 5 | 0 |
| `src/tab_internal.h` | tab_iobuf: Batched pipe I/O for the view codec. write_view/read_view move one int32 block and... | src | 116 | 7 |
| `src/tab_parent.c` | tab_batch: The batch, created on first use: with a stable fetcher it owns a copy of the pair and... | src | 75 | 0 |
| `src/table_layout.c` | table_layout (tl_) -- see include/table_layout.h and spec/table_layout.md. | src | 9 | 0 |
| `src/text_case.c` | Latin Extended-A and the Cyrillic historic block pair letters on adjacent code | src | 9 | 0 |
| `src/text_select.c` | text_select (txs_) -- selecting and copying the text of a page. spec/text_select.md. | src | 19 | 0 |
| `src/text_shape.c` | ft_lib: A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo... | src | 104 | 0 |
| `src/textfield.c` | textfield -- see include/textfield.h and spec/textfield.md. | src | 42 | 0 |
| `src/tls_impersonate.c` | get_bytes: \| ((uint32_t)r->p[r->off + 3] << 24); r->off += 4; return v; } static uint64_t... | src | 20 | 0 |
| `src/ui_layout.c` | - | src | 4 | 0 |
| `src/url.c` | ci_prefix: produced; every assembly is bounded and reports overflow rather than truncate.... | src | 40 | 0 |
| `src/url_whatwg.c` | url_whatwg -- see include/url_whatwg.h and spec/url_whatwg.md. | src | 24 | 0 |
| `src/video_controls.c` | - | src | 11 | 0 |
| `src/video_pick.c` | Only an absolute http(s) URL names a stream the decoder can fetch; anything else a script stored... | src | 3 | 0 |
| `src/video_scan.c` | vsc_document: Scans a body buffer for `.m3u8` (HLS) or `.mp4` (progressive) video URLs. | src | 1 | 0 |
| `src/wamr_glue.c` | - | src | 15 | 0 |
| `src/web_request.c` | can_block: #include <stdio.h> #include <stdlib.h> #include <string.h> #include "json_lite.h"... | src | 43 | 0 |
| `src/web_storage.c` | utf8_ok: Well-formed UTF-8, allowing encoded surrogates (WTF-8): a JS string may hold a lone... | src | 17 | 0 |
| `src/webcaps.c` | - | src | 5 | 0 |
| `src/webcrypto.c` | webcrypto -- the primitives behind crypto.subtle (spec/webcrypto.md). | src | 26 | 0 |
| `src/webext.c` | --- small helpers --- | src | 59 | 0 |
| `src/webext_store.c` | wxs_src: Where an extension's files come from: its directory, or the ZIP of a .xpi/.crx/.zip *... | src | 69 | 0 |
| `src/webfont.c` | ci_eq_span: #include <stdint.h> #include <stdlib.h> #include <string.h> static int is_ws(char c)... | src | 18 | 0 |
| `src/webfont_load.c` | wf_key: size_t k = 0; while (PREF[i][k] != '\0') ++k; size_t j = 0; for (; j < k; ++j) { char a... | src | 14 | 0 |
| `src/wire_h2.c` | Firefox 153's HTTP/2 shape under libcurl (spec/wire_identity.md section 2.2). | src | 6 | 0 |
| `src/wire_identity.c` | The connection says what the User-Agent says (spec/wire_identity.md). | src | 5 | 0 |
| `src/wire_tls.c` | Firefox 153's ClientHello on an OpenSSL SSL_CTX (spec/wire_identity.md section 2.1). | src | 4 | 0 |
| `src/wl_display.c` | - | src | 8 | 0 |
| `src/wl_guard.c` | - | src | 6 | 0 |
| `src/ws_hub.c` | wh_job: One open, owned by its thread until handed over through the pipe. | src | 27 | 0 |
| `src/xfer_loop.c` | xl_job: #define _GNU_SOURCE #include "xfer_loop.h" #include <pthread.h> #include <signal.h>... | src | 11 | 0 |
| `src/zip_read.c` | find_eocd: skip = 12u + hs; } else if (ver == 2) { if (len < 16) return NULL; uint64_t ks =... | src | 21 | 0 |
| `src/zoom.c` | - | src | 7 | 0 |
| `tests/itest_secure_fetch.c` | - | tests | 3 | 0 |
| `tests/test_about_page.c` | Suite for about_page (spec/about_page.md). | tests | 5 | 0 |
| `tests/test_anchor.c` | — CMocka suite for the anchor module (spec/anchor.md). | tests | 16 | 0 |
| `tests/test_anti_fp.c` | test_origin_key_unlinks_readback: The property that actually matters: the same canvas buffer... | tests | 15 | 0 |
| `tests/test_app_menu.c` | Suite for app_menu (spec/app_menu.md). | tests | 8 | 0 |
| `tests/test_block_flow.c` | test_two_positive_collapse_to_max: Two positive margins collapse to the LARGER, never to their... | tests | 8 | 0 |
| `tests/test_border_collapse.c` | spec/border_collapse.md. | tests | 9 | 0 |
| `tests/test_box_blur.c` | ref_line: put_px(argb, W * 4, 30, 20, 255); int r[4]; assert_int_equal(bb_ink_rect(argb, W, H, W... | tests | 15 | 0 |
| `tests/test_box_hit.c` | test_descendant_beats_smaller_ancestor: A child that overflows a narrower parent is still the... | tests | 6 | 0 |
| `tests/test_box_style.c` | dbl_eq: #include <setjmp.h> #include <stdarg.h> #include <stddef.h> #include <stdint.h> #include... | tests | 50 | 0 |
| `tests/test_box_tree.c` | test_flex_auto_margin_pushes_item: Flexbox 8.1: an item's auto margin takes the free space... | tests | 85 | 0 |
| `tests/test_browser.c` | nav: #include <stdarg.h> #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include... | tests | 30 | 0 |
| `tests/test_cached_fetch.c` | - | tests | 14 | 0 |
| `tests/test_canvas2d.c` | test_dash_work_is_bounded: A dash pattern with tiny segments over a huge path must not explode... | tests | 21 | 0 |
| `tests/test_chrome_layout.c` | Suite for chrome_layout (spec/chrome_layout.md). | tests | 21 | 0 |
| `tests/test_compositor.c` | test_sort_matches_zindex_only_ordering: The positioned subset the painter already orders by... | tests | 24 | 0 |
| `tests/test_css.c` | test_inline_font_size_absolute_flag: 2026-07-31: a font-size carries whether its percent is OF... | tests | 391 | 0 |
| `tests/test_css_atrule.c` | test_css_atrule -- @supports evaluation and @layer ranks (spec/css_atrule.md). | tests | 10 | 0 |
| `tests/test_css_box.c` | test_lineheight_abs_vs_scale: line-height (CSS 2.1 10.8.1): a number, a percentage and an em... | tests | 15 | 0 |
| `tests/test_css_color.c` | test_hsl_fractional_hue: A fractional hue is a <number> too (and hsl() takes an <angle>, whose... | tests | 37 | 0 |
| `tests/test_css_computed.c` | test_percentages_and_flex_items: (void)state; assert_true(ccm_property_count() >= 40); css_style... | tests | 10 | 0 |
| `tests/test_css_counter.c` | Suite for css_counter (spec/css_counter.md). | tests | 17 | 0 |
| `tests/test_css_drops.c` | Suite for the parser drop log (spec/css_drops.md). | tests | 31 | 0 |
| `tests/test_css_gradient.c` | - | tests | 14 | 0 |
| `tests/test_css_import.c` | test_css_import -- @import prelude reader (spec/css_import.md). | tests | 23 | 0 |
| `tests/test_css_index.c` | test_css_index -- cascade rule index (spec/css_index.md). | tests | 16 | 0 |
| `tests/test_css_length.c` | test_unitless: static double px_of(const char *value, const cl_ctx *ctx) { double px = -12345.0... | tests | 26 | 0 |
| `tests/test_css_mask.c` | Finds the value a decl list assigns to prop, or def when absent. | tests | 12 | 0 |
| `tests/test_css_mq.c` | test_math_function_values: assert_true(m("(width>=48rem)")); assert_false(m("(width>=64rem)"))... | tests | 12 | 0 |
| `tests/test_css_nest.c` | Suite for css_nest (spec/css_nest.md). | tests | 11 | 0 |
| `tests/test_css_text.c` | test_aspect_ratio_large_keeps_shape: A large ratio (video sizes, `1206/684`) must keep its... | tests | 7 | 0 |
| `tests/test_css_values.c` | test_light_dark_takes_the_light_branch: light-dark(<light>, <dark>) (CSS Color 5 section 6): the... | tests | 10 | 0 |
| `tests/test_css_vars.c` | test_css_vars -- the custom-property table and var() substitution (spec/css_vars.md). | tests | 16 | 0 |
| `tests/test_data_refs.c` | data_refs: spec/data_refs.md. | tests | 7 | 0 |
| `tests/test_data_url.c` | - | tests | 26 | 0 |
| `tests/test_disk_store.c` | - | tests | 16 | 0 |
| `tests/test_dnr.c` | test_partial_tokens_not_indexed: A token cut by the end of an unanchored filter (or by a `*`) is... | tests | 20 | 0 |
| `tests/test_dnr_regex.c` | test_linear: drx_status st = drx_compile(bad[i], strlen(bad[i]), 1, &r); if (st == DRX_OK)... | tests | 8 | 0 |
| `tests/test_doc_title.c` | Tests for doc_title (spec/doc_title.md). | tests | 7 | 0 |
| `tests/test_dom.c` | setup_doc: #include "dom.h" #include "html_parse.h" static const char HTML[] = "<!DOCTYPE... | tests | 49 | 0 |
| `tests/test_dom_debug.c` | build: #include "dom_debug.h" #include "page_view.h" #include "render_doc.h" #include... | tests | 11 | 0 |
| `tests/test_download.c` | test_text_documents: assert_int_equal(dl_should_download(NULL, NULL), 0);          /* missing... | tests | 24 | 0 |
| `tests/test_exact_key.c` | - | tests | 6 | 0 |
| `tests/test_ext_action.c` | Suite for ext_action (spec/ext_action.md). | tests | 15 | 0 |
| `tests/test_ext_api.c` | call: #include <string.h> #include <cmocka.h> #include "ext_api.h" static const char MANIFEST[]... | tests | 21 | 0 |
| `tests/test_ext_host.c` | test_blocking_background_page: static wr_verdict ask(xh_group *g, const char *url, char *to... | tests | 18 | 0 |
| `tests/test_ext_inject.c` | test_invalid_json_is_an_error: assert_int_equal(ans(t, id, 7, 3, "1null", &d), -1);    /*... | tests | 6 | 0 |
| `tests/test_ext_install.c` | - | tests | 16 | 0 |
| `tests/test_ext_menu.c` | Suite for ext_menu (spec/ext_menu.md). | tests | 23 | 0 |
| `tests/test_ext_msg.c` | win: /* a tab that owes an answer goes away: the bg hears "x" assert_int_equal(xm_from_bg(&x, 2... | tests | 8 | 0 |
| `tests/test_ext_persist.c` | only_file: static int setup(void **state) { (void)state; strcpy(g_dir... | tests | 7 | 0 |
| `tests/test_fb_cmdline.c` | - | tests | 7 | 0 |
| `tests/test_fb_panes.c` | test_net_pane_shows_timing_and_headers: assert_int_equal(fbp_expr(FBP_CONSOLE, "", 0, out... | tests | 11 | 0 |
| `tests/test_find_text.c` | Suite for find_text (spec/find_text.md). | tests | 12 | 0 |
| `tests/test_flex_layout.c` | test_grid_column_count_for_column_flow: Given `grid-auto-flow: column` with no explicit rows... | tests | 78 | 0 |
| `tests/test_flow_details.c` | The geometry the shipped binary gives to small pages, each value measured in Firefox (`make geom`): | tests | 24 | 0 |
| `tests/test_form.c` | - | tests | 20 | 0 |
| `tests/test_frame_broker.c` | test_frame_broker -- CMocka suite for the pure iframe tree + postMessage router. | tests | 11 | 0 |
| `tests/test_frame_clock.c` | - | tests | 4 | 0 |
| `tests/test_frame_host.c` | on_top_msg: static const char FRAME_PAGE[] = "<html><body><script>"... | tests | 44 | 0 |
| `tests/test_freebug.c` | - | tests | 13 | 0 |
| `tests/test_freedom.c` | run_freedom_raw: Runs the binary with a raw argument string (no implicit --headless), capturing... | tests | 144 | 0 |
| `tests/test_gl_wire.c` | test_gl_wire -- CMocka suite for the WebGL command stream codec (spec/webgl.md). | tests | 8 | 0 |
| `tests/test_gpu_proc.c` | test_gpu_proc -- the confined GPU process runs a real WebGL stream (spec/webgl.md). | tests | 11 | 0 |
| `tests/test_grid_tracks.c` | grid_tracks: columns sized by what they hold (spec/grid_tracks.md). | tests | 7 | 0 |
| `tests/test_group_index.c` | Tests for group_index (spec/group_index.md). | tests | 5 | 0 |
| `tests/test_hit_stack.c` | test_hit_stack -- spec/hit_stack.md. | tests | 9 | 0 |
| `tests/test_hls.c` | test_unterminated_tag_stays_in_bounds: static void test_segment_single_packet_and_bmff(void... | tests | 25 | 0 |
| `tests/test_host_conf.c` | test_working_directory_is_never_searched: assert_int_equal(hcf_shipped_dir("//freedom", out... | tests | 10 | 0 |
| `tests/test_hostblock.c` | test_tld_entry_blocks_every_host_under_it: A bare top-level label blocks the whole TLD (.cyou is... | tests | 25 | 0 |
| `tests/test_hostedit.c` | test_cdn_kind_from_url_path: Which auto-allow switch a subresource falls under, from its URL... | tests | 14 | 0 |
| `tests/test_html_parse.c` | test_extract_script_list_external_semantics: External-script semantics (Hito 24 EXT): a <script... | tests | 26 | 0 |
| `tests/test_http_cache.c` | - | tests | 17 | 0 |
| `tests/test_identity.c` | test_auto_allow_defaults_off_and_counts_as_a_change: assert_int_equal(idn_apply_query(&c... | tests | 11 | 0 |
| `tests/test_image_decode.c` | test_png_16bit_is_srgb: A 16-bit PNG with no gamma chunk is sRGB like any other (PNG 13.13)... | tests | 38 | 0 |
| `tests/test_img_memo.c` | - | tests | 6 | 0 |
| `tests/test_import_map.c` | tres: Test URL resolver: absolute https passes, "/x" is origin-relative, "./x" and "../x" * are... | tests | 8 | 0 |
| `tests/test_inner_scroll.c` | inner_scroll (spec/inner_scroll.md). | tests | 6 | 0 |
| `tests/test_input_queue.c` | test_input_queue -- spec/input_queue.md | tests | 13 | 0 |
| `tests/test_interp.c` | assert_float_equal: ip_ease_fn fns_0to0[] = { { .kind = IP_EASE_LINEAR }, { .kind = IP_EASE_EASE... | tests | 37 | 0 |
| `tests/test_js_adopt.c` | test_shared_sheet_is_composed_once: Components that share one large sheet (every Lit + Tailwind... | tests | 17 | 0 |
| `tests/test_js_dom.c` | fake_net: HTMLAnchorElement URL decomposition (HTML 4.6.3): YouTube routes on a.pathname and... | tests | 339 | 0 |
| `tests/test_js_env.c` | test_install_identity_override: The user's identity override (spec/identity.md) reaches... | tests | 37 | 0 |
| `tests/test_js_event_target.c` | test_js_event_target -- spec/js_event_target.md, after the native seal as a page sees it. | tests | 8 | 0 |
| `tests/test_js_geom.c` | test_same_node_unions: assert_int_equal(jg_add(&t, 2, 0, 0, 5, 5), 0)... | tests | 14 | 0 |
| `tests/test_js_intl.c` | - | tests | 15 | 0 |
| `tests/test_js_native.c` | test_gecko_errors: The engine reports errors the way the claimed browser's engine (SpiderMonkey)... | tests | 53 | 0 |
| `tests/test_js_policy.c` | test_trusted_requires_both_signals: Hito 28: a host is TRUSTED (full author CSS + images, on top... | tests | 5 | 0 |
| `tests/test_js_reflect.c` | test_js_reflect -- spec/js_reflect.md: each row is one page expression and the answer Firefox... | tests | 21 | 0 |
| `tests/test_js_sandbox.c` | test_limits_default_heap_holds_real_bundles: A real site bundle (YouTube: ~1.2 MB of minified... | tests | 50 | 0 |
| `tests/test_js_wasm.c` | test_standalone_memory: new WebAssembly.Memory(descriptor) (JS API 5.2): a standalone memory... | tests | 17 | 0 |
| `tests/test_json_lite.c` | test_large_and_iteration: } static void test_null_safety(void **state) { (void)state... | tests | 8 | 0 |
| `tests/test_line_break.c` | soft wrap opportunities against what Firefox does (spec/line_break.md). | tests | 9 | 0 |
| `tests/test_link_nav.c` | test_resolve_long_bundle_target: Modern bundle URLs exceed the old 4096 target cap (google's xjs... | tests | 22 | 0 |
| `tests/test_link_preview.c` | Suite for link_preview (spec/link_preview.md). | tests | 13 | 0 |
| `tests/test_link_sheets.c` | test_link_sheets -- spec/link_sheets.md. | tests | 5 | 0 |
| `tests/test_local_store.c` | - | tests | 18 | 0 |
| `tests/test_mask_cache.c` | - | tests | 10 | 0 |
| `tests/test_media_convert.c` | test_media_convert -- spec/media_convert.md. | tests | 12 | 0 |
| `tests/test_media_decoder.c` | test_pacer_paces_by_pts_delta: #include "media_decoder.h" /* First frame anchors the epoch and... | tests | 6 | 0 |
| `tests/test_media_frames.c` | test_media_frames -- spec/media_frames.md. | tests | 14 | 0 |
| `tests/test_media_probe.c` | make_mp4: #include <cmocka.h> #include "media_probe.h" static size_t put32(uint8_t *p, uint32_t... | tests | 9 | 0 |
| `tests/test_mse.c` | spec/mse.md: the three pure modules of Media Source Extensions -- container cutter (fmp4)... | tests | 19 | 0 |
| `tests/test_msg_port.c` | test_msg_port -- CMocka suite for the pure cross-window MessagePort registry (spec/msg_port.md). | tests | 6 | 0 |
| `tests/test_nav_token.c` | Suite for nav_token (spec/nav_token.md). | tests | 7 | 0 |
| `tests/test_net_guard.c` | Suite for net_guard (spec/net_guard.md). | tests | 10 | 0 |
| `tests/test_net_realm.c` | test_classify_host_lookalikes: static void test_classify_host_i2p(void **state) { (void)state... | tests | 13 | 0 |
| `tests/test_os_sandbox.c` | test_policy_denies_io_uring: io_uring is a seccomp-bypass primitive (its IORING_OP_* operations... | tests | 24 | 0 |
| `tests/test_page_load.c` | test_page_load -- page_load, image_loader and the tab's non-waiting calls (spec/page_load.md) | tests | 20 | 0 |
| `tests/test_page_menu.c` | Suite for page_menu (spec/page_menu.md). | tests | 5 | 0 |
| `tests/test_page_view.c` | ids_probe: spec/page_view.md "Los ids de la vista son handles del DOM vivo": with a resolver the... | tests | 290 | 0 |
| `tests/test_pdf_export.c` | - | tests | 30 | 0 |
| `tests/test_perf_trace.c` | - | tests | 12 | 0 |
| `tests/test_popup_link.c` | test_popup_link -- CMocka suite for the pure opener/popup registry (spec/popup_link.md). | tests | 8 | 0 |
| `tests/test_pq_seal.c` | test_requires_both_secrets_and_detects_tamper: static void test_each_seal_is_fresh(void **state)... | tests | 7 | 0 |
| `tests/test_prefetch.c` | Tests for prefetch (Hito 29): pure lookahead scanner + parallel download pool. | tests | 19 | 0 |
| `tests/test_prefs.c` | - | tests | 16 | 0 |
| `tests/test_pres_hints.c` | test_pres_hints -- HTML presentational attributes (spec/pres_hints.md). | tests | 16 | 0 |
| `tests/test_profile.c` | dir: include "prefs.h" include "profile.h" | tests | 17 | 0 |
| `tests/test_render_doc.c` | first_kind: #include "flex_layout.h" #include "page_view.h" #include "render_doc.h" #include... | tests | 40 | 0 |
| `tests/test_render_policy.c` | test_image_allow_data_url: A data: URI embeds its bytes inline: no socket opens, so it skips the... | tests | 21 | 0 |
| `tests/test_renderer.c` | test_render_binary_does_not_crash_parent: (void)state; rd_result r... | tests | 8 | 0 |
| `tests/test_req_meta.c` | req_meta: what each request says about itself (spec/req_meta.md), against Firefox 153. | tests | 8 | 0 |
| `tests/test_request_flow.c` | test_credentials_stay_with_their_origin: }; for (size_t i = 0; i < sizeof c / sizeof c[0]; ++i)... | tests | 24 | 0 |
| `tests/test_request_policy.c` | test_site_of_psl: } static void test_site_of_multi_suffix(void **state) { (void)state; char... | tests | 17 | 0 |
| `tests/test_scroll_req.c` | test_scroll_req -- spec/scroll_req.md (tanda 104). | tests | 10 | 0 |
| `tests/test_secure_fetch.c` | drop_srv: A loopback TLS server that takes each request and drops the connection without... | tests | 64 | 0 |
| `tests/test_sel_syntax.c` | sel_syntax: selector strings Firefox 153 rejects with SyntaxError (spec/sel_syntax.md). | tests | 8 | 0 |
| `tests/test_select_menu.c` | test_options_round_trip: #include <math.h> #include <stdlib.h> #include <string.h> static void... | tests | 7 | 0 |
| `tests/test_settings_page.c` | Suite for settings_page (spec/settings_page.md). | tests | 17 | 0 |
| `tests/test_sha2.c` | test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors). | tests | 7 | 0 |
| `tests/test_sheet_cache.c` | Suite for sheet_cache (spec/sheet_cache.md). | tests | 22 | 0 |
| `tests/test_shm_slots.c` | - | tests | 4 | 0 |
| `tests/test_site_panel.c` | Suite for site_panel (spec/site_panel.md). | tests | 13 | 0 |
| `tests/test_smooth_scroll.c` | Tests for smooth_scroll (spec/smooth_scroll.md). | tests | 7 | 0 |
| `tests/test_style_set.c` | test_earlier_duplicate_dropped: #include <stdint.h> #include <stdlib.h> #include <string.h>... | tests | 6 | 0 |
| `tests/test_subreq_batch.c` | subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse. | tests | 13 | 0 |
| `tests/test_svg_raster.c` | tests/test_svg_raster.c -- CMocka suite for SVG-as-image rasterization (sr_). spec/svg_raster.md... | tests | 11 | 0 |
| `tests/test_svg_render.c` | tests/test_svg_render.c — CMocka suite for the pure inline-SVG parser (sv_). | tests | 28 | 0 |
| `tests/test_tab.c` | sink_cap: Served-stylesheet sink (spec/webfont.md b3b): the parent observes each served 2xx CSS... | tests | 248 | 0 |
| `tests/test_table_layout.c` | test_table_layout -- automatic table layout (spec/table_layout.md). | tests | 16 | 0 |
| `tests/test_text_case.c` | - | tests | 4 | 0 |
| `tests/test_text_select.c` | Suite for text_select (spec/text_select.md). | tests | 21 | 0 |
| `tests/test_text_shape.c` | inked_pixels: Given a Private Use Area code point that no installed face covers (an icon font... | tests | 36 | 0 |
| `tests/test_textfield.c` | show: assert_int_equal(tf_set(&f, "seed"), TF_OK); assert_int_equal(tf_set(&f, big)... | tests | 13 | 0 |
| `tests/test_tls_impersonate.c` | - | tests | 11 | 0 |
| `tests/test_ui.c` | assert_line: Build: make test   ;   ASan: make asan  #include <stdarg.h> #include <stddef.h>... | tests | 13 | 0 |
| `tests/test_url.c` | test_validate_long_bundle_url: Modern bundle URLs exceed 2048 bytes (google.com's xjs script URL... | tests | 55 | 0 |
| `tests/test_url_whatwg.c` | test_url_whatwg -- spec/url_whatwg.md. | tests | 5 | 0 |
| `tests/test_video_controls.c` | - | tests | 8 | 0 |
| `tests/test_video_pick.c` | page_driven_player_keeps_its_click: pv_view *f = view_with(fs, 1)... | tests | 10 | 0 |
| `tests/test_web_request.c` | asks: #include "web_request.h" #define MF(perms) "{\"manifest_version\":2,\"name\":\"n\",\"versio... | tests | 15 | 0 |
| `tests/test_web_storage.c` | - | tests | 9 | 0 |
| `tests/test_webcaps.c` | mk: projection, and the headless operator-flag path.  #include <setjmp.h> #include <stdarg.h>... | tests | 13 | 0 |
| `tests/test_webcrypto.c` | test_webcrypto -- spec/webcrypto.md. | tests | 11 | 0 |
| `tests/test_webext.c` | assert_true: }; size_t n = 0; char *src = wx_js_program_ch(it, 3, 0, WX_RUN_BG, "__fx0123", &n)... | tests | 48 | 0 |
| `tests/test_webfont.c` | test_weight_names: "@font-face{font-family:W;src:url(wild.woff2);unicode-range:U+??}"... | tests | 14 | 0 |
| `tests/test_webfont_load.c` | test_b64: if (b == NULL) { fclose(f); return NULL; } if (fread(b, 1, (size_t)sz, f) !=... | tests | 16 | 0 |
| `tests/test_wire_identity.c` | wire_identity: Firefox 153's ClientHello and HTTP/2 shape (spec/wire_identity.md). | tests | 10 | 0 |
| `tests/test_wl_display.c` | test_wl_display — CMocka suite for the pure Wayland socket picker. | tests | 5 | 0 |
| `tests/test_wl_guard.c` | test_guard_starts_idles_and_stops_promptly: The helper starts on a live display, tolerates an... | tests | 5 | 0 |
| `tests/test_ws_hub.c` | wait_notify: #include <string.h> #include <cmocka.h> #include "ws_hub.h" typedef struct rec {... | tests | 13 | 0 |
| `tests/test_xfer_loop.c` | test_xfer_loop -- spec/xfer_loop.md: many threads, one pool of connections. | tests | 14 | 0 |
| `tests/test_zip_read.c` | add: #include "zip_read.h" typedef struct zb { uint8_t *p; size_t n; uint8_t cd[8192]; size_t... | tests | 13 | 0 |
| `tests/test_zoom.c` | - | tests | 11 | 0 |
| `tests/tiny_mp4.h` | 64x48, 2 s H.264 test clip (ffmpeg testsrc, faststart): the <video> load tests... | tests | 0 | 3 |
| `tests/tiny_ts.h` | 32x32, 10 frames H.264 in MPEG-TS (ffmpeg testsrc): carries an SDT, whose service name makes... | tests | 0 | 1 |
| `tools/csplit.py` | Split one C translation unit into several by contract (CLAUDE.md section 3, anti-monolith).... | tools | 5 | 0 |
| `tools/css_props.py` | css_props -- the CSSOM property tables of Firefox 153 (spec/js_cssom.md). | tools | 2 | 0 |
| `tools/emoji_table.js` | Prints src/emoji_pres.inc: the ranges with the Unicode property Emoji_Presentation (make... | tools | 0 | 0 |
| `tools/fbench.py` | fbench -- turn the PNG pairs `make parity` leaves behind into something you can act on. | tools | 11 | 0 |
| `tools/ffbreaks.py` | ffbreaks -- where Firefox may break a line, as a fixture for tests/test_line_break.c. | tools | 2 | 0 |
| `tools/ffgeom.py` | ffgeom -- Firefox geometry as TEXT, no image reading. | tools | 12 | 0 |
| `tools/ffq.py` | ffq -- ask Firefox what it computed, as TEXT. | tools | 1 | 0 |
| `tools/ffshot.py` | ffshot -- full-page Firefox screenshot at a FIXED viewport, for `make parity`/`make wpt`. | tools | 1 | 0 |
| `tools/fftime.py` | fftime -- Firefox's time from "navigate" to "painted and idle", for `make fbench`. | tools | 1 | 0 |
| `tools/gen_psl.c` | sort_unique: v->cap = v->cap ? v->cap * 2 : 1024; v->items = (char **)realloc(v->items, v->cap *... | tools | 8 | 0 |
| `tools/guiscroll.py` | guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime... | tools | 4 | 0 |
| `tools/guishot.py` | guishot -- a picture of the REAL Freedom window for the README. | tools | 4 | 0 |
| `tools/guistall.py` | guistall -- how long the REAL Freedom window stops answering while the user interacts.... | tools | 5 | 0 |
| `tools/guitime.py` | guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". | tools | 3 | 3 |
| `tools/idl_dump.js` | - | tools | 1 | 0 |
| `tools/idl_lengths.py` | idl_lengths -- the `length` Firefox 153 gives each platform function, where Freedom's differs. | tools | 3 | 0 |
| `tools/idl_parents.py` | idl_parents -- the interface each Firefox 153 interface inherits from (WebIDL `: Parent`). | tools | 1 | 0 |
| `tools/mutate.py` | mutate -- compile-time mutation testing for the CMocka suites. | tools | 6 | 0 |
| `tools/pngdiff.c` | pd_reader_open: Opens `path` and normalises whatever colour type it carries into 8-bit RGB, so *... | tools | 14 | 0 |
| `tools/pngprof.py` | pngprof -- structural ink-profile dump for page screenshots. | tools | 4 | 0 |
| `tools/prune.py` | prune -- cut a corpus page down to ONE subtree, keeping its whole ancestor chain. | tools | 1 | 0 |
| `tools/snapshot.py` | Freeze a live page into one self-contained HTML file for `make parity`. | tools | 6 | 0 |
| `tools/snapshot_age.py` | Report parity snapshots older than N days (stamped by tools/snapshot.py). | tools | 1 | 0 |

