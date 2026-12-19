# GraphRAG Community Reports

Entities: 14642 | Relationships: 27416 | Communities: 23 | Themes: 6 | Text units: 13814

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

701 files in 23 communities and 6 themes. Highest-impact communities: src: tab_internal (7.0), src: css_internal (6.0), include: tab (5.8). God nodes: gui/bui_window.h, gui/bui_shared.h, src/tab_internal.h, include/css.h, include/js_sandbox.h.

- [src: tab_internal] rating 7.0: `include/js_sandbox.h` ranks 1 by PageRank, 41 importers, 38 symbols: js_limits: Per-evaluation resource limits.
- [src: css_internal] rating 6.0: `include/css.h` ranks 1 by PageRank, 45 importers, 169 symbols: css_style: A resolved presentation.
- [include: tab] rating 5.8: `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 78 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [src: page_view_internal] rating 3.6: `include/page_view.h` ranks 1 by PageRank, 19 importers, 142 symbols: Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md).
- [gui] rating 2.5: `gui/bui_shared.h` ranks 1 by PageRank, 34 importers, 481 symbols: repl_fx: void fip_clear_hits(browser_window *w); void fip_sync(browser_window *w, const rc_layout *L); void fip_reveal(browser_window *w, double content_h); void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L...
- [src: ext_api] rating 2.2: `include/req_meta.h` ranks 1 by PageRank, 10 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- [include: http_cache] rating 1.9: `include/local_store.h` ranks 1 by PageRank, 9 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [src: text_shape] rating 1.8: `include/image_decode.h` ranks 1 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- Key entities: file:tests/test_js_dom.c, file:src/tab_internal.h, file:tests/test_css.c, file:src/css_internal.h, file:gui/bui_window.h, file:include/tab.h
- Children: t0, t1, t2, t3, t4, t5
- Root rating = highest community rating.

## src: tab_internal + include: fb_cmdline +5 (`t2`, theme, rating 7.0)

Theme of 7 communities and 136 files: src: tab_internal (104 files, rating 7.0); include: fb_cmdline (11 files, rating 0.6); src: tab_child_ev (7 files, rating 0.3); include: media_probe (4 files, rating 0.2); include: sel_syntax (4 files, rating 0.2); include: sha2 (3 files, rating 0.1); include: subreq_batch (3 files, rating 0.1).

- [src: tab_internal] `include/js_sandbox.h` ranks 1 by PageRank, 41 importers, 38 symbols: js_limits: Per-evaluation resource limits.
- [src: tab_internal] `include/html_parse.h` ranks 2 by PageRank, 28 importers, 26 symbols: hp_script: One executable <script>.
- [include: fb_cmdline] `include/freebug.h` ranks 1 by PageRank, 15 importers, 18 symbols: fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *...
- [include: fb_cmdline] `include/fb_panes.h` ranks 2 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- [src: tab_child_ev] `include/webcrypto.h` ranks 1 by PageRank, 5 importers, 26 symbols: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- [src: tab_child_ev] `include/js_crypto.h` ranks 2 by PageRank, 2 importers, 2 symbols: js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).
- [include: media_probe] `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- [include: media_probe] `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- Key entities: file:tests/test_js_dom.c, file:src/tab_internal.h, file:include/freebug.h, file:include/fb_cmdline.h, file:src/webcrypto.c, file:src/tab_child_ev.c, file:src/media_probe.c, file:tests/test_media_probe.c
- Children: c0, c15, c16, c17, c18, c20, c21
- Theme rating = highest child community rating.

## src: css_internal + src: ext_api +3 (`t1`, theme, rating 6.0)

Theme of 5 communities and 196 files: src: css_internal (72 files, rating 6.0); src: ext_api (44 files, rating 2.2); src: text_shape (36 files, rating 1.8); include: bui_chrome (27 files, rating 1.4); src: prefetch (17 files, rating 0.8).

- [src: css_internal] `include/css.h` ranks 1 by PageRank, 45 importers, 169 symbols: css_style: A resolved presentation.
- [src: css_internal] `include/css_color.h` ranks 2 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [src: ext_api] `include/req_meta.h` ranks 1 by PageRank, 10 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- [src: ext_api] `include/json_lite.h` ranks 2 by PageRank, 9 importers, 22 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- [src: text_shape] `include/image_decode.h` ranks 1 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- [src: text_shape] `include/data_url.h` ranks 2 by PageRank, 14 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- [include: bui_chrome] `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- [include: bui_chrome] `include/request_policy.h` ranks 2 by PageRank, 12 importers, 11 symbols: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).
- Key entities: file:tests/test_css.c, file:src/css_internal.h, file:src/ext_api.c, file:src/webext_store.c, file:tests/test_freedom.c, file:src/text_shape.c, file:gui/bui_chrome.c, file:include/chrome_layout.h
- Children: c2, c4, c5, c9, c12
- Theme rating = highest child community rating.

## include: tab + gui +3 (`t0`, theme, rating 5.8)

Theme of 5 communities and 220 files: include: tab (104 files, rating 5.8); gui (34 files, rating 2.5); include: http_cache (32 files, rating 1.9); src: secure_fetch (34 files, rating 1.8); include: bui_settings (16 files, rating 0.7).

- [include: tab] `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 78 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [include: tab] `include/tab.h` ranks 2 by PageRank, 13 importers, 81 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- [gui] `gui/bui_shared.h` ranks 1 by PageRank, 34 importers, 481 symbols: repl_fx: void fip_clear_hits(browser_window *w); void fip_sync(browser_window *w, const rc_layout *L); void fip_reveal(browser_window *w, double content_h); void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L...
- [gui] `gui/bui_layout.h` ranks 2 by PageRank, 1 importers, 86 symbols: rc_box: One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with its author decoration, painted behind the rows it encloses.
- [include: http_cache] `include/local_store.h` ranks 1 by PageRank, 9 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [include: http_cache] `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- [src: secure_fetch] `include/secure_fetch.h` ranks 1 by PageRank, 8 importers, 50 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [src: secure_fetch] `include/anti_fp.h` ranks 2 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- Key entities: file:gui/bui_window.h, file:include/tab.h, file:gui/bui_shared.h, file:gui/bui_layout.h, file:src/http_cache.c, file:gui/ui_render.c, file:src/secure_fetch.c, file:tests/test_secure_fetch.c
- Children: c1, c7, c8, c6, c13
- Theme rating = highest child community rating.

## src: page_view_internal + src: page_view +2 (`t3`, theme, rating 3.6)

Theme of 4 communities and 120 files: src: page_view_internal (61 files, rating 3.6); src: page_view (25 files, rating 1.2); src: tab_parent (21 files, rating 0.9); include: mse_player (13 files, rating 0.8).

- [src: page_view_internal] `include/page_view.h` ranks 1 by PageRank, 19 importers, 142 symbols: Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md).
- [src: page_view_internal] `include/freedom_config.h` ranks 2 by PageRank, 16 importers, 60 symbols.
- [src: page_view] `include/media_frames.h` ranks 1 by PageRank, 9 importers, 20 symbols: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md).
- [src: page_view] `include/css_import.h` ranks 2 by PageRank, 7 importers, 17 symbols: ci_scan: Reads the leading @import rules of css[0,len) into out (at most cap).
- [src: tab_parent] `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- [src: tab_parent] `include/os_sandbox.h` ranks 2 by PageRank, 6 importers, 15 symbols: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0, OS_ERR_UNSUPPORTED, /* not Linux/x86_64, or seccomp-bpf / Landlock / namespaces unavailable OS_ERR_PRCTL,       /* prctl(NO_NEW_PRIVS) or...
- [include: mse_player] `include/mse_store.h` ranks 1 by PageRank, 4 importers, 20 symbols: mst_remove: Copies a media segment in.
- [include: mse_player] `include/mse_wire.h` ranks 2 by PageRank, 6 importers, 22 symbols: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t  flags; int64_t   pos_us; uint64_t  bytes;              /* held by the named...
- Key entities: file:tests/test_page_view.c, file:src/page_view_internal.h, file:tests/test_tab.c, file:src/page_view.c, file:src/tab_parent.c, file:src/tab.c, file:src/mse_player.c, file:src/fmp4.c
- Children: c3, c10, c11, c14
- Theme rating = highest child community rating.

## unassigned files (`t4`, theme, rating 0.7)

Theme of 1 communities and 25 files: unassigned files (25 files, rating 0.7).

- [unassigned files] `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- [unassigned files] `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c
- Children: c22
- Theme rating = highest child community rating.

## tools (`t5`, theme, rating 0.2)

Theme of 1 communities and 4 files: tools (4 files, rating 0.2).

- [tools] `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- [tools] `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- Key entities: file:tools/guitime.py, file:tools/guishot.py
- Children: c19
- Theme rating = highest child community rating.

## src: tab_internal (`c0`, community, rating 7.0)

104 files under src (c 61, h 40, inc 3), mostly utility. Core file include/js_sandbox.h (PageRank 0.0227, imported by 41 files): js_limits: Per-evaluation resource limits. Key abstractions: js_status, js_limits, js_result, FREEDOM_JS_SANDBOX_H, max_source_bytes, js_context. Depends on src: page_view_internal (8), include: fb_cmdline (8), src: css_internal (5). Used by src: page_view_internal (13), include: tab (7), src: tab_parent (6).

- `include/js_sandbox.h` ranks 1 by PageRank, 41 importers, 38 symbols: js_limits: Per-evaluation resource limits.
- `include/html_parse.h` ranks 2 by PageRank, 28 importers, 26 symbols: hp_script: One executable <script>.
- `include/dom.h` ranks 3 by PageRank, 27 importers, 37 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- Hotspot `src/tab_internal.h`: 114 symbols, 114 connections (score 0.43).
- Hotspot `tests/test_js_dom.c`: 317 symbols, 34 connections (score 0.36).
- Dependency cycle: js_dom.h -> js_location.h -> js_dom.h.
- Taint: 3 paths reach this group via input.
- Key entities: file:tests/test_js_dom.c, file:src/tab_internal.h, file:src/js_dom.c, file:src/js_sandbox.c, file:include/js_sandbox.h, file:include/dom.h, file:src/css_computed.c, file:tests/test_js_native.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 245.

## src: css_internal (`c2`, community, rating 6.0)

72 files under src (c 50, h 22), mostly utility. Core file include/css.h (PageRank 0.0291, imported by 45 files): css_style: A resolved presentation. Key abstractions: css_status, css_align, css_display, css_justify, css_font_family, css_text_transform. Depends on src: page_view_internal (7), src: tab_internal (3), src: text_shape (2). Used by src: page_view_internal (19), include: tab (8), src: text_shape (7).

- `include/css.h` ranks 1 by PageRank, 45 importers, 169 symbols: css_style: A resolved presentation.
- `include/css_color.h` ranks 2 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- `include/css_counter.h` ranks 3 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- Hotspot `tests/test_css.c`: 382 symbols, 19 connections (score 0.37).
- Hotspot `src/css_internal.h`: 198 symbols, 48 connections (score 0.30).
- 1 layer violations, e.g. test_css.c (testing) -> flex_layout.h (presentation).
- Taint: 4 paths reach this group via input.
- Surprising bridge: fuzz_css_nest.c <-> fuzz_wire_identity.c (10 hops across communities).
- Key entities: file:tests/test_css.c, file:src/css_internal.h, file:include/css.h, file:src/css.c, file:src/dom.c, file:src/css_select.c, file:src/css_box.c, file:include/css_select.h
- Rating 6.0/10 = 7 x PageRank share 0.85 + 3 x risk 0.00. Internal imports: 130.

## include: tab (`c1`, community, rating 5.8)

104 files under include (c 73, h 31), mostly utility. Core file gui/bui_window.h (PageRank 0.0159, imported by 1 files): ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced). Key abstractions: ui_input_state, ui_image, ui_bg_image, page_live, tab_ctx, browser_window. Depends on src: page_view_internal (10), src: css_internal (8), src: tab_internal (7). Used by src: page_view_internal (5), src: ext_api (4), src: tab_internal (2).

- `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 78 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- `include/tab.h` ranks 2 by PageRank, 13 importers, 81 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- `include/frame_broker.h` ranks 3 by PageRank, 8 importers, 22 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- Hotspot `gui/bui_window.h`: 78 symbols, 206 connections (score 0.66).
- Hotspot `include/tab.h`: 81 symbols, 28 connections (score 0.15).
- 2 layer violations, e.g. test_page_load.c (testing) -> page_load.h (presentation).
- Taint: 8 paths reach this group via input.
- Key entities: file:gui/bui_window.h, file:include/tab.h, file:tests/test_frame_host.c, file:include/frame_host.h, file:tests/test_interp.c, file:tests/test_pdf_export.c, file:include/frame_broker.h, file:include/tls_impersonate.h
- Rating 5.8/10 = 7 x PageRank share 0.83 + 3 x risk 0.00. Internal imports: 115.

## src: page_view_internal (`c3`, community, rating 3.6)

61 files under src (c 42, h 19), mostly utility. Core file include/page_view.h (PageRank 0.0070, imported by 19 files): Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md). Key abstractions: pv_status, pv_kind, pv_input_type, pv_form_method, pv_run, pv_box_def. Depends on src: css_internal (19), src: tab_internal (13), src: text_shape (6). Used by include: tab (10), src: tab_internal (8), src: css_internal (7).

- `include/page_view.h` ranks 1 by PageRank, 19 importers, 142 symbols: Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md).
- `include/freedom_config.h` ranks 2 by PageRank, 16 importers, 60 symbols.
- `include/flex_layout.h` ranks 3 by PageRank, 14 importers, 49 symbols: fx_item: void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx, double *dy); typedef enum fx_justify { FX_JUSTIFY_START = 0, FX_JUSTIFY_END, FX_JUSTIFY_CENTER...
- Hotspot `src/page_view_internal.h`: 204 symbols, 52 connections (score 0.32).
- Hotspot `tests/test_page_view.c`: 269 symbols, 28 connections (score 0.31).
- 16 layer violations, e.g. render_doc.c (presentation) -> data_url.h (data_access).
- Taint: 1 paths reach this group via input.
- Key entities: file:tests/test_page_view.c, file:src/page_view_internal.h, file:include/page_view.h, file:tests/test_box_tree.c, file:tests/test_flex_layout.c, file:src/freedom.c, file:include/freedom_config.h, file:include/flex_layout.h
- Rating 3.6/10 = 7 x PageRank share 0.51 + 3 x risk 0.00. Internal imports: 100.

## gui (`c7`, community, rating 2.5)

34 files under gui (c 32, h 2), mostly utility. Core file gui/bui_shared.h (PageRank 0.0202, imported by 34 files): repl_fx: void fip_clear_hits(browser_window *w); void fip_sync(browser_window *w, const rc_layout *L); void fip_reveal(browser_window *w, double content_h); void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L... Key abstractions: repl_fx, FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. Depends on include: tab (1), src: page_view_internal (1). Used by include: http_cache (1), include: bui_settings (1).

- `gui/bui_shared.h` ranks 1 by PageRank, 34 importers, 481 symbols: repl_fx: void fip_clear_hits(browser_window *w); void fip_sync(browser_window *w, const rc_layout *L); void fip_reveal(browser_window *w, double content_h); void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L...
- `gui/bui_layout.h` ranks 2 by PageRank, 1 importers, 86 symbols: rc_box: One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with its author decoration, painted behind the rows it encloses.
- `gui/browser_ui.c` ranks 3 by PageRank, 0 importers, 48 symbols: now_ms: seat/registry wiring and the public API (include/ui.h).
- Hotspot `gui/bui_shared.h`: 481 symbols, 36 connections (score 0.50).
- Hotspot `gui/bui_layout.h`: 86 symbols, 3 connections (score 0.08).
- Dataflow: 48 INFERRED issues (first: DEAD_STORE in set_bevel).
- Key entities: file:gui/bui_shared.h, file:gui/bui_layout.h, file:gui/bui_load.c, file:gui/bui_items.c, file:gui/bui_fetch.c, file:gui/bui_nav.c, file:gui/browser_ui.c, file:gui/bui_keys.c
- Rating 2.5/10 = 7 x PageRank share 0.36 + 3 x risk 0.00. Internal imports: 33.

## src: ext_api (`c4`, community, rating 2.2)

44 files under src (c 31, h 13), mostly utility. Core file include/req_meta.h (PageRank 0.0049, imported by 10 files): req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md). Key abstractions: rqm_ask, FREEDOM_REQ_META_H, RQM_REFERER_MAX, RQM_ORIGIN_MAX, rqm_accept, rqm_dest_token. Depends on include: tab (4), src: tab_internal (2), src: page_view_internal (2). Used by include: tab (6), src: tab_internal (5), src: page_view_internal (3).

- `include/req_meta.h` ranks 1 by PageRank, 10 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- `include/json_lite.h` ranks 2 by PageRank, 9 importers, 22 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- `include/dnr.h` ranks 3 by PageRank, 4 importers, 17 symbols: dnr_finish: Adds one rule-resource file (a JSON array of rules) of extension ext (0-based, the load order).
- Hotspot `src/webext_store.c`: 58 symbols, 23 connections (score 0.12).
- Hotspot `src/ext_api.c`: 77 symbols, 12 connections (score 0.10).
- 1 layer violations, e.g. test_ext_api.c (testing) -> ext_api.h (presentation).
- Key entities: file:src/ext_api.c, file:src/webext_store.c, file:src/dnr.c, file:src/frame_host.c, file:src/webext.c, file:src/dnr_regex.c, file:include/webext.h, file:tests/test_webext.c
- Rating 2.2/10 = 7 x PageRank share 0.31 + 3 x risk 0.00. Internal imports: 57.

## include: http_cache (`c8`, community, rating 1.9)

32 files under include (c 22, h 10), mostly utility. Core file include/local_store.h (PageRank 0.0102, imported by 9 files): ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len... Key abstractions: ls_aead, ls_status, FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN. Depends on src: page_view_internal (2), src: tab_internal (1), gui (1). Used by include: tab (5), src: page_view_internal (1), src: secure_fetch (1).

- `include/local_store.h` ranks 1 by PageRank, 9 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `include/zoom.h` ranks 3 by PageRank, 5 importers, 10 symbols: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Hotspot `src/http_cache.c`: 38 symbols, 20 connections (score 0.09).
- Hotspot `gui/ui_render.c`: 29 symbols, 13 connections (score 0.06).
- 4 layer violations, e.g. http_cache.h (presentation) -> local_store.h (data_access).
- Key entities: file:src/http_cache.c, file:gui/ui_render.c, file:src/local_store.c, file:src/prefs.c, file:include/ui.h, file:include/prefs.h, file:include/http_cache.h, file:tests/test_profile.c
- Rating 1.9/10 = 7 x PageRank share 0.27 + 3 x risk 0.00. Internal imports: 39.

## src: text_shape (`c5`, community, rating 1.8)

36 files under src (c 27, h 9), mostly utility. Core file include/image_decode.h (PageRank 0.0047, imported by 8 files): img_pixels: A decoded bitmap that owns its pixel buffer. Key abstractions: img_format, img_status, img_pixels, FREEDOM_IMAGE_DECODE_H, guards, width. Depends on src: css_internal (7), src: tab_internal (4), src: page_view_internal (4). Used by include: tab (7), src: page_view_internal (6), src: tab_internal (4).

- `include/image_decode.h` ranks 1 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- `include/data_url.h` ranks 2 by PageRank, 14 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- `include/webfont.h` ranks 3 by PageRank, 14 importers, 18 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- Hotspot `tests/test_freedom.c`: 122 symbols, 13 connections (score 0.14).
- Hotspot `src/text_shape.c`: 85 symbols, 16 connections (score 0.12).
- 1 layer violations, e.g. test_svg_render.c (testing) -> svg_render.h (presentation).
- Key entities: file:tests/test_freedom.c, file:src/text_shape.c, file:src/canvas2d.c, file:src/svg_render.c, file:include/canvas2d.h, file:src/js_canvas.c, file:tests/test_image_decode.c, file:tests/test_text_shape.c
- Rating 1.8/10 = 7 x PageRank share 0.26 + 3 x risk 0.00. Internal imports: 45.

## src: secure_fetch (`c6`, community, rating 1.8)

34 files under src (c 24, h 10), mostly utility. Core file include/secure_fetch.h (PageRank 0.0048, imported by 8 files): sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function. Key abstractions: sf_status, sf_policy, sf_chain_info, sf_proxy_type, sf_config, sf_response. Depends on src: tab_internal (1), src: ext_api (1), include: http_cache (1). Used by include: tab (5), src: tab_internal (4), src: page_view_internal (2).

- `include/secure_fetch.h` ranks 1 by PageRank, 8 importers, 50 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- `include/anti_fp.h` ranks 2 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- `include/wire_identity.h` ranks 3 by PageRank, 5 importers, 27 symbols: The connection says what the User-Agent says (spec/wire_identity.md): Firefox 153's TLS
- Hotspot `src/secure_fetch.c`: 91 symbols, 27 connections (score 0.15).
- Hotspot `tests/test_secure_fetch.c`: 64 symbols, 19 connections (score 0.11).
- Surprising bridge: fuzz_css_nest.c <-> fuzz_wire_identity.c (10 hops across communities).
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:include/secure_fetch.h, file:include/anti_fp.h, file:src/ws_hub.c, file:include/wire_identity.h, file:include/identity.h, file:src/identity.c
- Rating 1.8/10 = 7 x PageRank share 0.26 + 3 x risk 0.00. Internal imports: 35.

## include: bui_chrome (`c9`, community, rating 1.4)

27 files under include (c 20, h 7), mostly utility. Core file include/hls.h (PageRank 0.0047, imported by 6 files): hls_segment: or variant info. Key abstractions: hls_status, hls_segment, hls_variant, hls_playlist, FREEDOM_HLS_H, hls_select_variant. Depends on src: css_internal (3), src: page_view_internal (3), src: text_shape (1). Used by include: tab (5), src: page_view_internal (2), src: ext_api (2).

- `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- `include/request_policy.h` ranks 2 by PageRank, 12 importers, 11 symbols: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).
- `include/app_menu.h` ranks 3 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- Hotspot `gui/browser_ui_internal.h`: 28 symbols, 18 connections (score 0.08).
- Hotspot `gui/bui_chrome.c`: 71 symbols, 5 connections (score 0.07).
- 2 layer violations, e.g. render_policy.c (presentation) -> data_url.h (data_access).
- Key entities: file:gui/bui_chrome.c, file:include/chrome_layout.h, file:gui/browser_ui_internal.h, file:include/app_menu.h, file:include/video_controls.h, file:tests/test_hls.c, file:src/chrome_layout.c, file:src/hls.c
- Rating 1.4/10 = 7 x PageRank share 0.21 + 3 x risk 0.00. Internal imports: 27.

## src: page_view (`c10`, community, rating 1.2)

25 files under tests (c 18, h 7), mostly utility. Core file include/media_frames.h (PageRank 0.0031, imported by 9 files): mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md). Key abstractions: mf_frame, mf_set, FREEDOM_MEDIA_FRAMES_H, MF_MAX_INPUT, MF_MAX_FRAMES, MF_STEP_US. Depends on src: tab_internal (5), src: page_view_internal (3), include: tab (1). Used by include: tab (4), src: tab_internal (3), src: page_view_internal (1).

- `include/media_frames.h` ranks 1 by PageRank, 9 importers, 20 symbols: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md).
- `include/css_import.h` ranks 2 by PageRank, 7 importers, 17 symbols: ci_scan: Reads the leading @import rules of css[0,len) into out (at most cap).
- `include/media_convert.h` ranks 3 by PageRank, 4 importers, 8 symbols: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on. * 0 when a dimension is out of 1..MCV_MAX_DIM.
- Hotspot `tests/test_tab.c`: 238 symbols, 35 connections (score 0.30).
- Hotspot `src/page_view.c`: 116 symbols, 8 connections (score 0.12).
- Key entities: file:tests/test_tab.c, file:src/page_view.c, file:src/media_decoder.c, file:include/media_frames.h, file:tests/test_css_import.c, file:include/css_import.h, file:src/css_import.c, file:tests/test_media_frames.c
- Rating 1.2/10 = 7 x PageRank share 0.17 + 3 x risk 0.00. Internal imports: 26.

## src: tab_parent (`c11`, community, rating 0.9)

21 files under src (c 15, h 6), mostly utility. Core file include/gl_wire.h (PageRank 0.0042, imported by 10 files): glw_reply: or GLW_ERR_SIZE on allocation failure. Key abstractions: glw_status, glw_op, glw_ukind, glw_cmd, glw_hdr, glw_reply. Depends on src: tab_internal (6), src: page_view_internal (1), src: text_shape (1). Used by src: tab_internal (2), src: page_view_internal (1), src: page_view (1).

- `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- `include/os_sandbox.h` ranks 2 by PageRank, 6 importers, 15 symbols: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0, OS_ERR_UNSUPPORTED, /* not Linux/x86_64, or seccomp-bpf / Landlock / namespaces unavailable OS_ERR_PRCTL,       /* prctl(NO_NEW_PRIVS) or...
- `include/gpu_proc.h` ranks 3 by PageRank, 7 importers, 12 symbols: gpu_status: Parent side: gpu_client spawns the process lazily (fork + exec of this binary with --gpu-process, so it inherits none of the browser's memory), sends one validated stream (gl_wire) per call and reads the replies under a...
- Hotspot `src/os_sandbox.c`: 49 symbols, 18 connections (score 0.09).
- Hotspot `tests/test_os_sandbox.c`: 24 symbols, 23 connections (score 0.09).
- 1 layer violations, e.g. test_renderer.c (testing) -> renderer.h (presentation).
- Key entities: file:src/tab_parent.c, file:src/tab.c, file:src/os_sandbox.c, file:include/gl_wire.h, file:tests/test_os_sandbox.c, file:src/gpu_exec.c, file:src/tab_child_js.c, file:src/gl_wire.c
- Rating 0.9/10 = 7 x PageRank share 0.13 + 3 x risk 0.00. Internal imports: 24.

## src: prefetch (`c12`, community, rating 0.8)

17 files under src (c 13, h 4), mostly utility. Core file include/link_nav.h (PageRank 0.0028, imported by 9 files): ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for * agent-friendly structured output. Key abstractions: ln_action, ln_target_kind, ln_block_reason, ln_result, ln_status, FREEDOM_LINK_NAV_H. Depends on src: tab_internal (4), include: tab (1), src: ext_api (1). Used by src: tab_internal (2), include: tab (2), src: page_view_internal (2).

- `include/link_nav.h` ranks 1 by PageRank, 9 importers, 11 symbols: ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for * agent-friendly structured output.
- `include/import_map.h` ranks 2 by PageRank, 5 importers, 10 symbols: im_resolve: Resolves specifier as imported from base (the importing module's URL).
- `include/prefetch.h` ranks 3 by PageRank, 6 importers, 28 symbols: pf_ref: One scanned reference. url is the RAW attribute value (the policy-gated fetcher * resolves and validates it, exactly as it does for the worker's own request).
- Hotspot `src/prefetch.c`: 30 symbols, 11 connections (score 0.06).
- Hotspot `src/page_load.c`: 16 symbols, 12 connections (score 0.05).
- Key entities: file:include/prefetch.h, file:src/prefetch.c, file:tests/test_prefetch.c, file:src/import_map.c, file:tests/test_link_nav.c, file:src/page_load.c, file:include/link_nav.h, file:tests/test_link_preview.c
- Rating 0.8/10 = 7 x PageRank share 0.11 + 3 x risk 0.00. Internal imports: 17.

## include: mse_player (`c14`, community, rating 0.8)

13 files under include (c 8, h 5), mostly utility. Core file include/mse_store.h (PageRank 0.0052, imported by 4 files): mst_remove: Copies a media segment in. Key abstractions: mst_init, mst_seg, mst_store, mst_status, mst_range, FREEDOM_MSE_STORE_H. Depends on src: page_view_internal (1), src: page_view (1). Used by include: tab (3), src: tab_internal (2).

- `include/mse_store.h` ranks 1 by PageRank, 4 importers, 20 symbols: mst_remove: Copies a media segment in.
- `include/mse_wire.h` ranks 2 by PageRank, 6 importers, 22 symbols: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t  flags; int64_t   pos_us; uint64_t  bytes;              /* held by the named...
- `include/fmp4.h` ranks 3 by PageRank, 4 importers, 14 symbols: default_dur: fmp4 -- cuts an ISO BMFF byte stream (Media Source Extensions) into initialization and media segments and reads their times (spec/mse.md).
- Hotspot `src/mse_player.c`: 51 symbols, 15 connections (score 0.09).
- Hotspot `tests/test_mse.c`: 19 symbols, 12 connections (score 0.05).
- Taint: 2 paths reach this group via input.
- Surprising bridge: fuzz_fmp4.c <-> fuzz_wire_identity.c (10 hops across communities).
- Key entities: file:src/mse_player.c, file:src/fmp4.c, file:include/mse_wire.h, file:include/mse_store.h, file:tests/test_mse.c, file:include/fmp4.h, file:include/mse_player.h, file:include/audio_sink.h
- Rating 0.8/10 = 7 x PageRank share 0.11 + 3 x risk 0.00. Internal imports: 14.

## include: bui_settings (`c13`, community, rating 0.7)

16 files under include (c 11, h 5), mostly utility. Core file include/about_page.h (PageRank 0.0025, imported by 5 files): ab_query_len: Classifies url (case-insensitive name). Key abstractions: ab_page, FREEDOM_ABOUT_PAGE_H, ab_query_len, ab_canonical, browser_state, browser_status. Depends on src: tab_internal (1), src: page_view_internal (1), gui (1). Used by include: tab (4).

- `include/about_page.h` ranks 1 by PageRank, 5 importers, 4 symbols: ab_query_len: Classifies url (case-insensitive name).
- `include/browser.h` ranks 2 by PageRank, 4 importers, 28 symbols: browser_closed: Transient status line (a toast, e.g. "blocked: insecure http link"). msg is copied (truncated to fit) and shown until now_ms reaches the expiry (now_ms + BROWSER_STATUS_DURATION_MS).
- `include/settings_page.h` ranks 3 by PageRank, 4 importers, 34 symbols: stp_item: STP_K_HOST,             /* a host row (text only) STP_K_REMOVE,           /* the cross of a host row STP_K_FACT,             /* a check mark and a sentence STP_K_KEY               /* a shortcut: sub is the keys } stp_kind...
- Hotspot `src/browser.c`: 52 symbols, 13 connections (score 0.08).
- Hotspot `gui/bui_settings.c`: 62 symbols, 5 connections (score 0.07).
- 2 layer violations, e.g. test_about_page.c (testing) -> about_page.h (presentation).
- Key entities: file:gui/bui_settings.c, file:src/settings_page.c, file:src/browser.c, file:include/settings_page.h, file:include/browser.h, file:tests/test_browser.c, file:include/textfield.h, file:tests/test_settings_page.c
- Rating 0.7/10 = 7 x PageRank share 0.11 + 3 x risk 0.00. Internal imports: 16.

## unassigned files (`c22`, community, rating 0.7)

25 files under tools (py 15, sh 5, c 4, js 1), mostly utility. Core file app.py (PageRank 0.0007, imported by 0 files): Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode. Key abstractions: read_fuzz_stats, list_unique_crashes, run_freedom_headless, take_double, check_text, check_rect.

- `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- `docker_run.sh` ranks 3 by PageRank, 0 importers, 0 symbols: Thin wrapper.
- Hotspot `tools/idl_dump.js`: 1 symbols, 13 connections (score 0.04).
- Hotspot `tests/test_site_panel.c`: 13 symbols, 7 connections (score 0.03).
- Taint: 1 paths reach this group via subprocess.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c, file:tools/ffgeom.py, file:tools/gen_psl.c, file:tools/fbench.py, file:tools/mutate.py, file:tools/csplit.py, file:tools/fftime.py
- Rating 0.7/10 = 7 x PageRank share 0.10 + 3 x risk 0.00. Internal imports: 0.

## include: fb_cmdline (`c15`, community, rating 0.6)

11 files under include (c 8, h 3), mostly utility. Core file include/freebug.h (PageRank 0.0053, imported by 15 files): fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *... Key abstractions: fb_level, fb_entry, fb_buffer, FREEDOM_FREEBUG_H, level, FB_MAX_ENTRIES. Used by src: tab_internal (8), include: tab (4), src: page_view_internal (2).

- `include/freebug.h` ranks 1 by PageRank, 15 importers, 18 symbols: fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *...
- `include/fb_panes.h` ranks 2 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- `include/fb_cmdline.h` ranks 3 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- Hotspot `include/freebug.h`: 18 symbols, 16 connections (score 0.06).
- Hotspot `src/fb_cmdline.c`: 13 symbols, 9 connections (score 0.04).
- Taint: 1 paths reach this group via input.
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in LLVMFuzzerTestOneInput).
- Key entities: file:include/freebug.h, file:include/fb_cmdline.h, file:include/fb_panes.h, file:tests/test_freebug.c, file:tests/test_fb_panes.c, file:src/fb_cmdline.c, file:src/fb_panes.c, file:tests/test_fb_cmdline.c
- Rating 0.6/10 = 7 x PageRank share 0.09 + 3 x risk 0.00. Internal imports: 11.

## src: tab_child_ev (`c16`, community, rating 0.3)

7 files under src (c 5, h 2), mostly utility. Core file include/webcrypto.h (PageRank 0.0030, imported by 5 files): webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes. Key abstractions: FREEDOM_WEBCRYPTO_H, WCR_MAX_SCALAR, WCR_MAX_POINT, WCR_MAX_DER, WCR_MAX_DIGEST, wcr_scalar_len. Depends on src: tab_internal (2). Used by src: tab_internal (1).

- `include/webcrypto.h` ranks 1 by PageRank, 5 importers, 26 symbols: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- `include/js_crypto.h` ranks 2 by PageRank, 2 importers, 2 symbols: js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).
- `fuzz/fuzz_webcrypto.c` ranks 3 by PageRank, 0 importers, 4 symbols: webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to
- Hotspot `src/webcrypto.c`: 26 symbols, 12 connections (score 0.06).
- Hotspot `src/js_crypto.c`: 22 symbols, 9 connections (score 0.04).
- Key entities: file:src/webcrypto.c, file:src/tab_child_ev.c, file:include/webcrypto.h, file:src/js_crypto.c, file:tests/test_webcrypto.c, file:fuzz/fuzz_webcrypto.c, file:include/js_crypto.h, sym:include/webcrypto.h::FREEDOM_WEBCRYPTO_H@4
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 6.

## include: media_probe (`c17`, community, rating 0.2)

4 files under include (c 3, h 1), mostly utility. Core file include/media_probe.h (PageRank 0.0027, imported by 4 files). Key abstractions: mpr_container, mpr_info, mpr_status, FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES. Used by src: tab_internal (1).

- `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- `src/media_probe.c` ranks 3 by PageRank, 0 importers, 15 symbols: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double d) { if (isfinite(d) && d > 0.0 && d <= MPR_MAX_DURATION_S) o->duration_s = d; } static void set_dims(mpr_info...
- Hotspot `tests/test_media_probe.c`: 9 symbols, 8 connections (score 0.03).
- Hotspot `include/media_probe.h`: 9 symbols, 6 connections (score 0.03).
- Key entities: file:src/media_probe.c, file:tests/test_media_probe.c, file:include/media_probe.h, file:fuzz/fuzz_media_probe.c, sym:src/media_probe.c::be32@9, sym:src/media_probe.c::be64@12, sym:src/media_probe.c::boxes@13, sym:src/media_probe.c::ebml_float@107
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 3.

## include: sel_syntax (`c18`, community, rating 0.2)

4 files under include (c 3, h 1), mostly utility. Core file include/sel_syntax.h (PageRank 0.0025, imported by 4 files): sel_syntax (sx_) -- is a selectors string well formed? Key abstractions: FREEDOM_SEL_SYNTAX_H, SX_MAX_DEPTH, sx_valid, LLVMFuzzerTestOneInput, sx_in, FAIL. Used by src: tab_internal (1).

- `include/sel_syntax.h` ranks 1 by PageRank, 4 importers, 3 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- `fuzz/fuzz_sel_syntax.c` ranks 2 by PageRank, 0 importers, 1 symbols: sel_syntax (spec/sel_syntax.md) over hostile selector strings.
- `src/sel_syntax.c` ranks 3 by PageRank, 0 importers, 20 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- Hotspot `tests/test_sel_syntax.c`: 8 symbols, 8 connections (score 0.03).
- Hotspot `src/sel_syntax.c`: 20 symbols, 3 connections (score 0.03).
- Key entities: file:src/sel_syntax.c, file:tests/test_sel_syntax.c, file:include/sel_syntax.h, file:fuzz/fuzz_sel_syntax.c, sym:src/sel_syntax.c::escape@37, sym:src/sel_syntax.c::FAIL@9, sym:src/sel_syntax.c::attribute@139, sym:src/sel_syntax.c::balanced@86
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 3.

## tools (`c19`, community, rating 0.2)

4 files under tools (py 4), mostly utility. Core file tools/guitime.py (PageRank 0.0025, imported by 3 files): guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". Key abstractions: start_display, one_run, main, phase_ms, one_page, main.

- `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- `tools/guishot.py` ranks 3 by PageRank, 0 importers, 2 symbols: guishot -- a picture of the REAL Freedom window for the README.
- Hotspot `tools/guitime.py`: 3 symbols, 11 connections (score 0.03).
- Hotspot `tools/guistall.py`: 5 symbols, 10 connections (score 0.03).
- Key entities: file:tools/guitime.py, file:tools/guishot.py, file:tools/guiscroll.py, file:tools/guistall.py, sym:tools/guiscroll.py::one_page@48, sym:tools/guiscroll.py::main@95, sym:tools/guistall.py::main@95, sym:tools/guitime.py::main@96
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 3.

## include: sha2 (`c20`, community, rating 0.1)

3 files under include (c 2, h 1), mostly utility. Core file include/sha2.h (PageRank 0.0020, imported by 3 files): sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free. Key abstractions: sha_alg, FREEDOM_SHA2_H, SHA_MAX_DIGEST, sha_digest_len, sha_alg_from_name, sha_digest. Used by src: tab_internal (1).

- `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `tests/test_sha2.c` ranks 3 by PageRank, 0 importers, 7 symbols: test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors).
- Hotspot `tests/test_sha2.c`: 7 symbols, 10 connections (score 0.03).
- Hotspot `src/sha2.c`: 15 symbols, 3 connections (score 0.02).
- Key entities: file:src/sha2.c, file:include/sha2.h, file:tests/test_sha2.c, sym:src/sha2.c::ROL32@9, sym:src/sha2.c::ROR32@8, sym:src/sha2.c::ROR64@10, sym:src/sha2.c::be32@40, sym:src/sha2.c::be64@43
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.

## include: subreq_batch (`c21`, community, rating 0.1)

3 files under include (c 2, h 1), mostly utility. Core file include/subreq_batch.h (PageRank 0.0019, imported by 3 files): sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest... Key abstractions: sqb_req, sqb_res, SUBREQ_BATCH_H, SQB_MAX_JOBS, ok, sqb. Used by src: tab_internal (1).

- `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest...
- `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- `tests/test_subreq_batch.c` ranks 3 by PageRank, 0 importers, 13 symbols: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Hotspot `tests/test_subreq_batch.c`: 13 symbols, 12 connections (score 0.05).
- Hotspot `src/subreq_batch.c`: 20 symbols, 7 connections (score 0.04).
- Key entities: file:src/subreq_batch.c, file:include/subreq_batch.h, file:tests/test_subreq_batch.c, sym:src/subreq_batch.c::_GNU_SOURCE@2, sym:src/subreq_batch.c::all_done_locked@170, sym:src/subreq_batch.c::batch_destroy@59, sym:src/subreq_batch.c::dup_n@38, sym:src/subreq_batch.c::job_free@52
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.
