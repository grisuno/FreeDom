# GraphRAG Community Reports

Entities: 16773 | Relationships: 31397 | Communities: 23 | Themes: 6 | Text units: 15874

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

790 files in 23 communities and 6 themes. Highest-impact communities: src: tab_internal (7.0), src: css_internal (5.9), include: bui_window (5.6). God nodes: gui/bui_window.h, gui/bui_shared.h, include/css.h, src/tab_internal.h, include/js_sandbox.h.

- [src: tab_internal] rating 7.0: `include/js_sandbox.h` ranks 1 by PageRank, 43 importers, 41 symbols: js_limits: Per-evaluation resource limits.
- [src: css_internal] rating 5.9: `include/css.h` ranks 1 by PageRank, 50 importers, 174 symbols: css_style: A resolved presentation.
- [include: bui_window] rating 5.6: `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 85 symbols: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [src: page_view_internal] rating 3.4: `include/page_view.h` ranks 1 by PageRank, 19 importers, 156 symbols: Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md).
- [src: ext_api] rating 3.1: `include/json_lite.h` ranks 1 by PageRank, 19 importers, 23 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- [gui] rating 2.9: `gui/bui_shared.h` ranks 1 by PageRank, 45 importers, 639 symbols: ext_req: One request as the extensions' webRequest sees it (gui/bui_webreq.c, spec/web_request.md).
- [src: secure_fetch] rating 2.3: `include/secure_fetch.h` ranks 1 by PageRank, 9 importers, 52 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [src: canvas2d] rating 1.8: `include/freedom_config.h` ranks 1 by PageRank, 17 importers, 62 symbols.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:tests/test_css.c, file:src/css_internal.h, file:gui/bui_window.h, file:include/tab.h
- Children: t0, t1, t2, t3, t4, t5
- Root rating = highest community rating.

## src: tab_internal + include: fb_cmdline +5 (`t2`, theme, rating 7.0)

Theme of 7 communities and 145 files: src: tab_internal (117 files, rating 7.0); include: fb_cmdline (7 files, rating 0.3); src: tab_child_ev (7 files, rating 0.3); include: media_probe (4 files, rating 0.2); include: sel_syntax (4 files, rating 0.2); include: sha2 (3 files, rating 0.1); include: subreq_batch (3 files, rating 0.1).

- [src: tab_internal] `include/js_sandbox.h` ranks 1 by PageRank, 43 importers, 41 symbols: js_limits: Per-evaluation resource limits.
- [src: tab_internal] `include/html_parse.h` ranks 2 by PageRank, 28 importers, 26 symbols: hp_script: One executable <script>.
- [include: fb_cmdline] `include/fb_panes.h` ranks 1 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- [include: fb_cmdline] `include/fb_cmdline.h` ranks 2 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- [src: tab_child_ev] `include/webcrypto.h` ranks 1 by PageRank, 5 importers, 26 symbols: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- [src: tab_child_ev] `include/js_crypto.h` ranks 2 by PageRank, 2 importers, 2 symbols: js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).
- [include: media_probe] `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- [include: media_probe] `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:include/fb_cmdline.h, file:include/fb_panes.h, file:src/webcrypto.c, file:src/tab_child_ev.c, file:src/media_probe.c, file:tests/test_media_probe.c
- Children: c0, c15, c16, c17, c18, c20, c21
- Theme rating = highest child community rating.

## src: css_internal + src: ext_api +4 (`t0`, theme, rating 5.9)

Theme of 6 communities and 281 files: src: css_internal (81 files, rating 5.9); src: ext_api (58 files, rating 3.1); src: secure_fetch (49 files, rating 2.3); src: canvas2d (40 files, rating 1.8); src: bui_chrome (30 files, rating 1.3); src: page_view (23 files, rating 0.9).

- [src: css_internal] `include/css.h` ranks 1 by PageRank, 50 importers, 174 symbols: css_style: A resolved presentation.
- [src: css_internal] `include/css_color.h` ranks 2 by PageRank, 16 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [src: ext_api] `include/json_lite.h` ranks 1 by PageRank, 19 importers, 23 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- [src: ext_api] `include/req_meta.h` ranks 2 by PageRank, 13 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- [src: secure_fetch] `include/secure_fetch.h` ranks 1 by PageRank, 9 importers, 52 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [src: secure_fetch] `include/anti_fp.h` ranks 2 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- [src: canvas2d] `include/freedom_config.h` ranks 1 by PageRank, 17 importers, 62 symbols.
- [src: canvas2d] `include/image_decode.h` ranks 2 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- Key entities: file:tests/test_css.c, file:src/css_internal.h, file:src/ext_api.c, file:gui/bui_load.c, file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:tests/test_freedom.c, file:src/canvas2d.c
- Children: c2, c4, c5, c7, c9, c11
- Theme rating = highest child community rating.

## include: bui_window + gui +2 (`t1`, theme, rating 5.6)

Theme of 4 communities and 214 files: include: bui_window (113 files, rating 5.6); gui (47 files, rating 2.9); include: http_cache (32 files, rating 1.7); include: bui_settings (22 files, rating 0.9).

- [include: bui_window] `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 85 symbols: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [include: bui_window] `include/tab.h` ranks 2 by PageRank, 14 importers, 81 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- [gui] `gui/bui_shared.h` ranks 1 by PageRank, 45 importers, 639 symbols: ext_req: One request as the extensions' webRequest sees it (gui/bui_webreq.c, spec/web_request.md).
- [gui] `gui/bui_layout.h` ranks 2 by PageRank, 1 importers, 88 symbols: rc_view: on the baseline instead of glyphs, and text/len are unused.
- [include: http_cache] `include/local_store.h` ranks 1 by PageRank, 9 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [include: http_cache] `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- [include: bui_settings] `include/inner_scroll.h` ranks 1 by PageRank, 5 importers, 15 symbols: isc_clamp: typedef struct isc_entry { uint32_t node; unsigned used; double top; } isc_entry; typedef struct isc_table { isc_entry e[ISC_MAX]; size_t    n; unsigned  clock;   /* moves with every write } isc_table; void...
- [include: bui_settings] `include/about_page.h` ranks 2 by PageRank, 5 importers, 4 symbols: ab_query_len: Classifies url (case-insensitive name).
- Key entities: file:gui/bui_window.h, file:include/tab.h, file:gui/bui_shared.h, file:gui/bui_layout.h, file:src/http_cache.c, file:gui/ui_render.c, file:gui/bui_settings.c, file:src/settings_page.c
- Children: c1, c6, c8, c12
- Theme rating = highest child community rating.

## src: page_view_internal + src: mse_player +2 (`t3`, theme, rating 3.4)

Theme of 4 communities and 118 files: src: page_view_internal (65 files, rating 3.4); src: mse_player (24 files, rating 1.1); src: tab_parent (21 files, rating 0.8); include: download (8 files, rating 0.3).

- [src: page_view_internal] `include/page_view.h` ranks 1 by PageRank, 19 importers, 156 symbols: Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md).
- [src: page_view_internal] `src/page_view_internal.h` ranks 2 by PageRank, 13 importers, 236 symbols: pv_ptrmap: A small open-addressed map pointer -> int: the per-element verdict on a generated box (-2 display:none, -1 no box, >= 0 its box id), so the pseudo's cascade runs ONCE per element even though every text node of it asks.
- [src: mse_player] `include/mse_store.h` ranks 1 by PageRank, 4 importers, 20 symbols: mst_remove: Copies a media segment in.
- [src: mse_player] `include/mse_wire.h` ranks 2 by PageRank, 6 importers, 22 symbols: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t  flags; int64_t   pos_us; uint64_t  bytes;              /* held by the named...
- [src: tab_parent] `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- [src: tab_parent] `include/os_sandbox.h` ranks 2 by PageRank, 6 importers, 15 symbols: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0, OS_ERR_UNSUPPORTED, /* not Linux/x86_64, or seccomp-bpf / Landlock / namespaces unavailable OS_ERR_PRCTL,       /* prctl(NO_NEW_PRIVS) or...
- [include: download] `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- [include: download] `include/download.h` ranks 2 by PageRank, 5 importers, 15 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- Key entities: file:tests/test_page_view.c, file:src/page_view_internal.h, file:src/mse_player.c, file:src/media_decoder.c, file:src/tab_parent.c, file:src/tab.c, file:tests/test_pdf_export.c, file:tests/test_download.c
- Children: c3, c10, c13, c14
- Theme rating = highest child community rating.

## unassigned files (`t4`, theme, rating 0.7)

Theme of 1 communities and 28 files: unassigned files (28 files, rating 0.7).

- [unassigned files] `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- [unassigned files] `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- Key entities: file:tests/test_flow_details.c, file:tools/pngdiff.c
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

117 files under src (c 70, h 44, inc 3), mostly utility. Core file include/js_sandbox.h (PageRank 0.0214, imported by 43 files): js_limits: Per-evaluation resource limits. Key abstractions: js_status, js_limits, js_result, FREEDOM_JS_SANDBOX_H, max_source_bytes, js_context. Depends on include: bui_window (7), src: canvas2d (7), src: css_internal (6). Used by include: bui_window (13), src: page_view_internal (11), src: canvas2d (6).

- `include/js_sandbox.h` ranks 1 by PageRank, 43 importers, 41 symbols: js_limits: Per-evaluation resource limits.
- `include/html_parse.h` ranks 2 by PageRank, 28 importers, 26 symbols: hp_script: One executable <script>.
- `include/dom.h` ranks 3 by PageRank, 28 importers, 43 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- Hotspot `src/tab_internal.h`: 116 symbols, 117 connections (score 0.40).
- Hotspot `tests/test_js_dom.c`: 339 symbols, 38 connections (score 0.32).
- Dependency cycle: js_dom.h -> js_location.h -> js_dom.h.
- Taint: 4 paths reach this group via input.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:src/tab_internal.h, file:src/js_dom.c, file:src/js_sandbox.c, file:include/js_sandbox.h, file:include/dom.h, file:tests/test_js_native.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 272.

## src: css_internal (`c2`, community, rating 5.9)

81 files under src (c 58, h 23), mostly utility. Core file include/css.h (PageRank 0.0277, imported by 50 files): css_style: A resolved presentation. Key abstractions: css_status, css_align, css_display, css_justify, css_font_family, css_text_transform. Depends on src: page_view_internal (8), src: tab_internal (3), src: page_view (2). Used by src: page_view_internal (16), include: bui_window (8), src: canvas2d (7).

- `include/css.h` ranks 1 by PageRank, 50 importers, 174 symbols: css_style: A resolved presentation.
- `include/css_color.h` ranks 2 by PageRank, 16 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- `include/css_counter.h` ranks 3 by PageRank, 4 importers, 23 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- Hotspot `tests/test_css.c`: 391 symbols, 19 connections (score 0.30).
- Hotspot `include/css.h`: 174 symbols, 57 connections (score 0.27).
- 1 layer violations, e.g. test_css.c (testing) -> flex_layout.h (presentation).
- Taint: 4 paths reach this group via input.
- Surprising bridge: fuzz_css_nest.c <-> fuzz_wire_identity.c (10 hops across communities).
- Key entities: file:tests/test_css.c, file:src/css_internal.h, file:include/css.h, file:src/css.c, file:src/dom.c, file:src/css_select.c, file:include/css_select.h, file:src/css_box.c
- Rating 5.9/10 = 7 x PageRank share 0.84 + 3 x risk 0.00. Internal imports: 142.

## include: bui_window (`c1`, community, rating 5.6)

113 files under include (c 78, h 35), mostly utility. Core file gui/bui_window.h (PageRank 0.0163, imported by 1 files): field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced). Key abstractions: field_box, ui_input_state, ui_image, ui_bg_image, page_live, tab_ctx. Depends on src: page_view_internal (14), src: tab_internal (13), src: ext_api (12). Used by src: tab_internal (7), src: page_view_internal (6), src: css_internal (1).

- `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 85 symbols: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- `include/tab.h` ranks 2 by PageRank, 14 importers, 81 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- `include/scroll_req.h` ranks 3 by PageRank, 8 importers, 14 symbols: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- Hotspot `gui/bui_window.h`: 85 symbols, 216 connections (score 0.65).
- Hotspot `include/tab.h`: 81 symbols, 29 connections (score 0.13).
- 3 layer violations, e.g. test_ext_host.c (testing) -> ext_api.h (presentation).
- Taint: 7 paths reach this group via input.
- Key entities: file:gui/bui_window.h, file:include/tab.h, file:src/frame_host.c, file:tests/test_webext.c, file:tests/test_frame_host.c, file:include/webext_store.h, file:include/frame_host.h, file:tests/test_interp.c
- Rating 5.6/10 = 7 x PageRank share 0.80 + 3 x risk 0.00. Internal imports: 134.

## src: page_view_internal (`c3`, community, rating 3.4)

65 files under src (c 47, h 18), mostly utility. Core file include/page_view.h (PageRank 0.0063, imported by 19 files): Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md). Key abstractions: pv_status, pv_kind, pv_input_type, pv_form_method, pv_run, pv_box_def. Depends on src: css_internal (16), src: tab_internal (11), include: bui_window (6). Used by include: bui_window (14), src: css_internal (8), src: tab_internal (5).

- `include/page_view.h` ranks 1 by PageRank, 19 importers, 156 symbols: Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md).
- `src/page_view_internal.h` ranks 2 by PageRank, 13 importers, 236 symbols: pv_ptrmap: A small open-addressed map pointer -> int: the per-element verdict on a generated box (-2 display:none, -1 no box, >= 0 its box id), so the pseudo's cascade runs ONCE per element even though every text node of it asks.
- `include/flex_layout.h` ranks 3 by PageRank, 14 importers, 49 symbols: fx_item: void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx, double *dy); typedef enum fx_justify { FX_JUSTIFY_START = 0, FX_JUSTIFY_END, FX_JUSTIFY_CENTER...
- Hotspot `src/page_view_internal.h`: 236 symbols, 57 connections (score 0.31).
- Hotspot `tests/test_page_view.c`: 290 symbols, 32 connections (score 0.27).
- 18 layer violations, e.g. page_view.h (presentation) -> data_refs.h (data_access).
- Taint: 2 paths reach this group via input.
- Key entities: file:tests/test_page_view.c, file:src/page_view_internal.h, file:include/page_view.h, file:tests/test_box_tree.c, file:tests/test_flex_layout.c, file:src/freedom.c, file:src/pv_style.c, file:include/flex_layout.h
- Rating 3.4/10 = 7 x PageRank share 0.48 + 3 x risk 0.00. Internal imports: 96.

## src: ext_api (`c4`, community, rating 3.1)

58 files under src (c 42, h 16), mostly utility. Core file include/json_lite.h (PageRank 0.0110, imported by 19 files): jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else). Key abstractions: FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH, JSL_COMMENTS. Depends on src: tab_internal (4), src: secure_fetch (3), src: css_internal (2). Used by include: bui_window (12), src: tab_internal (2), src: secure_fetch (2).

- `include/json_lite.h` ranks 1 by PageRank, 19 importers, 23 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- `include/req_meta.h` ranks 2 by PageRank, 13 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- `include/ext_menu.h` ranks 3 by PageRank, 6 importers, 23 symbols: xu_ctx: #define XU_ID_MAX       256u    /* bytes of an id, as JSON #define XU_LABEL_MAX    160u /* Contexts of an item, and what a click is on. enum { XU_PAGE = 1, XU_SELECTION = 2, XU_LINK = 4, XU_EDITABLE = 8, XU_IMAGE = 16, XU_VIDEO...
- Hotspot `src/webext_store.c`: 69 symbols, 25 connections (score 0.11).
- Hotspot `src/ext_api.c`: 108 symbols, 16 connections (score 0.11).
- 3 layer violations, e.g. ext_action.c (presentation) -> data_url.h (data_access).
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in gui_sub_deliver).
- Key entities: file:src/ext_api.c, file:gui/bui_load.c, file:src/webext_store.c, file:src/dnr.c, file:src/dnr_regex.c, file:src/webext.c, file:include/webext.h, file:include/ext_api.h
- Rating 3.1/10 = 7 x PageRank share 0.44 + 3 x risk 0.00. Internal imports: 87.

## gui (`c6`, community, rating 2.9)

47 files under gui (c 43, h 4), mostly utility. Core file gui/bui_shared.h (PageRank 0.0209, imported by 45 files): ext_req: One request as the extensions' webRequest sees it (gui/bui_webreq.c, spec/web_request.md). Key abstractions: ext_req, ext_hdr_ask, grid_cell, repl_fx, doc_hit, FREEDOM_BUI_SHARED_H. Depends on src: css_internal (3), include: bui_window (1), src: page_view_internal (1). Used by src: canvas2d (2), include: bui_settings (2), src: css_internal (1).

- `gui/bui_shared.h` ranks 1 by PageRank, 45 importers, 639 symbols: ext_req: One request as the extensions' webRequest sees it (gui/bui_webreq.c, spec/web_request.md).
- `gui/bui_layout.h` ranks 2 by PageRank, 1 importers, 88 symbols: rc_view: on the baseline instead of glyphs, and text/len are unused.
- `include/text_select.h` ranks 3 by PageRank, 4 importers, 18 symbols: txs_block: #ifndef FREEDOM_TEXT_SELECT_H #define FREEDOM_TEXT_SELECT_H #ifdef __cplusplus #error "Freedom is pure C (C11).
- Hotspot `gui/bui_shared.h`: 639 symbols, 47 connections (score 0.53).
- Hotspot `gui/bui_layout.h`: 88 symbols, 3 connections (score 0.06).
- Dataflow: 44 INFERRED issues (first: DEAD_STORE in from_rgba).
- Key entities: file:gui/bui_shared.h, file:gui/bui_layout.h, file:gui/bui_items.c, file:gui/bui_fetch.c, file:gui/bui_keys.c, file:gui/bui_nav.c, file:gui/bui_hit.c, file:gui/bui_stack.c
- Rating 2.9/10 = 7 x PageRank share 0.41 + 3 x risk 0.00. Internal imports: 48.

## src: secure_fetch (`c5`, community, rating 2.3)

49 files under src (c 35, h 14), mostly utility. Core file include/secure_fetch.h (PageRank 0.0045, imported by 9 files): sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function. Key abstractions: sf_status, sf_policy, sf_chain_info, sf_proxy_type, sf_config, sf_response. Depends on src: ext_api (2), src: tab_internal (1), src: page_view_internal (1). Used by include: bui_window (8), src: tab_internal (5), src: page_view_internal (4).

- `include/secure_fetch.h` ranks 1 by PageRank, 9 importers, 52 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- `include/anti_fp.h` ranks 2 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- `include/hls.h` ranks 3 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- Hotspot `src/secure_fetch.c`: 106 symbols, 29 connections (score 0.15).
- Hotspot `tests/test_secure_fetch.c`: 64 symbols, 19 connections (score 0.09).
- 1 layer violations, e.g. render_policy.c (presentation) -> data_url.h (data_access).
- Surprising bridge: fuzz_css_nest.c <-> fuzz_wire_identity.c (10 hops across communities).
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:include/secure_fetch.h, file:include/anti_fp.h, file:src/ws_hub.c, file:include/wire_identity.h, file:tests/test_request_flow.c, file:include/request_policy.h
- Rating 2.3/10 = 7 x PageRank share 0.33 + 3 x risk 0.00. Internal imports: 52.

## src: canvas2d (`c7`, community, rating 1.8)

40 files under src (c 30, h 10), mostly utility. Core file include/freedom_config.h (PageRank 0.0054, imported by 17 files). Key abstractions: FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS, FC_GUI_STALL_LOG_MS. Depends on src: css_internal (7), src: tab_internal (6), src: page_view_internal (3). Used by src: tab_internal (7), src: page_view_internal (6), include: bui_window (4).

- `include/freedom_config.h` ranks 1 by PageRank, 17 importers, 62 symbols.
- `include/image_decode.h` ranks 2 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- `include/data_url.h` ranks 3 by PageRank, 16 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- Hotspot `tests/test_freedom.c`: 144 symbols, 13 connections (score 0.13).
- Hotspot `include/freedom_config.h`: 62 symbols, 17 connections (score 0.09).
- 3 layer violations, e.g. bui_pagemenu.c (presentation) -> data_url.h (data_access).
- Key entities: file:tests/test_freedom.c, file:src/canvas2d.c, file:src/svg_render.c, file:include/freedom_config.h, file:include/canvas2d.h, file:src/js_canvas.c, file:tests/test_image_decode.c, file:include/svg_render.h
- Rating 1.8/10 = 7 x PageRank share 0.26 + 3 x risk 0.00. Internal imports: 49.

## include: http_cache (`c8`, community, rating 1.7)

32 files under include (c 22, h 10), mostly utility. Core file include/local_store.h (PageRank 0.0089, imported by 9 files): ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len... Key abstractions: ls_aead, ls_status, FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN. Depends on src: tab_internal (2), src: page_view_internal (1), gui (1). Used by include: bui_window (5), src: page_view_internal (1), src: secure_fetch (1).

- `include/local_store.h` ranks 1 by PageRank, 9 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `include/zoom.h` ranks 3 by PageRank, 5 importers, 10 symbols: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Hotspot `src/http_cache.c`: 38 symbols, 20 connections (score 0.08).
- Hotspot `tests/test_profile.c`: 17 symbols, 16 connections (score 0.06).
- 4 layer violations, e.g. http_cache.h (presentation) -> local_store.h (data_access).
- Key entities: file:src/http_cache.c, file:gui/ui_render.c, file:src/local_store.c, file:src/prefs.c, file:include/ui.h, file:gui/bui_ext.c, file:include/prefs.h, file:include/http_cache.h
- Rating 1.7/10 = 7 x PageRank share 0.24 + 3 x risk 0.00. Internal imports: 39.

## src: bui_chrome (`c9`, community, rating 1.3)

30 files under src (c 23, h 7), mostly utility. Core file include/app_menu.h (PageRank 0.0027, imported by 5 files): am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel... Key abstractions: am_action, am_part, am_item, am_rect, am_layout, FREEDOM_APP_MENU_H. Depends on src: tab_internal (4), src: css_internal (3), include: bui_window (1). Used by include: bui_window (4), src: tab_internal (2), src: page_view_internal (2).

- `include/app_menu.h` ranks 1 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- `include/chrome_layout.h` ranks 2 by PageRank, 4 importers, 47 symbols: chl_set_actions: Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `include/link_nav.h` ranks 3 by PageRank, 9 importers, 11 symbols: ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for * agent-friendly structured output.
- Hotspot `gui/browser_ui_internal.h`: 28 symbols, 18 connections (score 0.07).
- Hotspot `gui/bui_chrome.c`: 80 symbols, 5 connections (score 0.06).
- 1 layer violations, e.g. test_chrome_layout.c (testing) -> chrome_layout.h (presentation).
- Key entities: file:gui/bui_chrome.c, file:include/chrome_layout.h, file:gui/browser_ui_internal.h, file:include/prefetch.h, file:src/prefetch.c, file:include/app_menu.h, file:tests/test_prefetch.c, file:src/chrome_layout.c
- Rating 1.3/10 = 7 x PageRank share 0.18 + 3 x risk 0.00. Internal imports: 30.

## src: mse_player (`c10`, community, rating 1.1)

24 files under src (c 15, h 9), mostly utility. Core file include/mse_store.h (PageRank 0.0046, imported by 4 files): mst_remove: Copies a media segment in. Key abstractions: mst_init, mst_seg, mst_store, mst_status, mst_range, FREEDOM_MSE_STORE_H. Depends on src: tab_internal (2), src: page_view_internal (2), src: tab_parent (1). Used by include: bui_window (5), src: tab_internal (3), src: page_view_internal (1).

- `include/mse_store.h` ranks 1 by PageRank, 4 importers, 20 symbols: mst_remove: Copies a media segment in.
- `include/mse_wire.h` ranks 2 by PageRank, 6 importers, 22 symbols: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t  flags; int64_t   pos_us; uint64_t  bytes;              /* held by the named...
- `include/media_convert.h` ranks 3 by PageRank, 4 importers, 8 symbols: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on. * 0 when a dimension is out of 1..MCV_MAX_DIM.
- Hotspot `src/mse_player.c`: 51 symbols, 15 connections (score 0.07).
- Hotspot `src/media_decoder.c`: 26 symbols, 20 connections (score 0.07).
- Taint: 2 paths reach this group via input.
- Surprising bridge: fuzz_fmp4.c <-> fuzz_wire_identity.c (10 hops across communities).
- Key entities: file:src/mse_player.c, file:src/media_decoder.c, file:src/fmp4.c, file:include/mse_wire.h, file:include/mse_store.h, file:tests/test_mse.c, file:tests/test_media_frames.c, file:include/media_decoder.h
- Rating 1.1/10 = 7 x PageRank share 0.16 + 3 x risk 0.00. Internal imports: 25.

## src: page_view (`c11`, community, rating 0.9)

23 files under src (c 17, h 5, inc 1), mostly utility. Core file include/webfont.h (PageRank 0.0034, imported by 14 files): wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names. Key abstractions: wf_ref, wf_list, FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX. Depends on src: css_internal (4), src: tab_internal (2), src: canvas2d (2). Used by src: page_view_internal (4), include: bui_window (3), src: tab_internal (2).

- `include/webfont.h` ranks 1 by PageRank, 14 importers, 18 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- `include/css_import.h` ranks 2 by PageRank, 7 importers, 17 symbols: ci_scan: Reads the leading @import rules of css[0,len) into out (at most cap).
- `include/style_set.h` ranks 3 by PageRank, 4 importers, 2 symbols: Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER
- Hotspot `src/text_shape.c`: 104 symbols, 18 connections (score 0.12).
- Hotspot `src/page_view.c`: 118 symbols, 10 connections (score 0.10).
- Key entities: file:src/page_view.c, file:src/text_shape.c, file:tests/test_text_shape.c, file:include/text_shape.h, file:include/webfont.h, file:include/css_import.h, file:tests/test_css_import.c, file:src/webfont.c
- Rating 0.9/10 = 7 x PageRank share 0.13 + 3 x risk 0.00. Internal imports: 27.

## include: bui_settings (`c12`, community, rating 0.9)

22 files under include (c 16, h 6), mostly utility. Core file include/inner_scroll.h (PageRank 0.0025, imported by 5 files): isc_clamp: typedef struct isc_entry { uint32_t node; unsigned used; double top; } isc_entry; typedef struct isc_table { isc_entry e[ISC_MAX]; size_t    n; unsigned  clock;   /* moves with every write } isc_table; void... Key abstractions: isc_entry, isc_table, FREEDOM_INNER_SCROLL_H, ISC_MAX, ISC_THUMB_MIN, node. Depends on gui (2), src: tab_internal (1), src: page_view_internal (1). Used by include: bui_window (5).

- `include/inner_scroll.h` ranks 1 by PageRank, 5 importers, 15 symbols: isc_clamp: typedef struct isc_entry { uint32_t node; unsigned used; double top; } isc_entry; typedef struct isc_table { isc_entry e[ISC_MAX]; size_t    n; unsigned  clock;   /* moves with every write } isc_table; void...
- `include/about_page.h` ranks 2 by PageRank, 5 importers, 4 symbols: ab_query_len: Classifies url (case-insensitive name).
- `include/textfield.h` ranks 3 by PageRank, 4 importers, 27 symbols: tf_field: #define FREEDOM_TEXTFIELD_H #include <stddef.h> #ifdef __cplusplus #error "Freedom is pure C (C11).
- Hotspot `src/browser.c`: 53 symbols, 13 connections (score 0.07).
- Hotspot `gui/bui_field.c`: 47 symbols, 10 connections (score 0.06).
- 2 layer violations, e.g. test_about_page.c (testing) -> about_page.h (presentation).
- Dataflow: 2 INFERRED issues (first: DEAD_STORE in field_key).
- Key entities: file:gui/bui_settings.c, file:src/settings_page.c, file:src/browser.c, file:gui/bui_field.c, file:src/textfield.c, file:include/settings_page.h, file:include/browser.h, file:tests/test_browser.c
- Rating 0.9/10 = 7 x PageRank share 0.13 + 3 x risk 0.00. Internal imports: 22.

## src: tab_parent (`c13`, community, rating 0.8)

21 files under src (c 15, h 6), mostly utility. Core file include/gl_wire.h (PageRank 0.0036, imported by 10 files): glw_reply: or GLW_ERR_SIZE on allocation failure. Key abstractions: glw_status, glw_op, glw_ukind, glw_cmd, glw_hdr, glw_reply. Depends on src: tab_internal (6), src: page_view_internal (1), src: ext_api (1). Used by src: tab_internal (2), src: page_view_internal (1), src: mse_player (1).

- `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- `include/os_sandbox.h` ranks 2 by PageRank, 6 importers, 15 symbols: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0, OS_ERR_UNSUPPORTED, /* not Linux/x86_64, or seccomp-bpf / Landlock / namespaces unavailable OS_ERR_PRCTL,       /* prctl(NO_NEW_PRIVS) or...
- `include/gpu_proc.h` ranks 3 by PageRank, 7 importers, 12 symbols: gpu_status: Parent side: gpu_client spawns the process lazily (fork + exec of this binary with --gpu-process, so it inherits none of the browser's memory), sends one validated stream (gl_wire) per call and reads the replies under a...
- Hotspot `src/os_sandbox.c`: 49 symbols, 18 connections (score 0.08).
- Hotspot `tests/test_os_sandbox.c`: 24 symbols, 23 connections (score 0.08).
- 1 layer violations, e.g. test_renderer.c (testing) -> renderer.h (presentation).
- Key entities: file:src/tab_parent.c, file:src/tab.c, file:src/os_sandbox.c, file:include/gl_wire.h, file:tests/test_os_sandbox.c, file:src/tab_child_js.c, file:src/gpu_exec.c, file:src/gl_wire.c
- Rating 0.8/10 = 7 x PageRank share 0.12 + 3 x risk 0.00. Internal imports: 24.

## unassigned files (`c22`, community, rating 0.7)

28 files under tools (py 16, c 5, sh 5, js 2), mostly utility. Core file app.py (PageRank 0.0006, imported by 0 files): Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode. Key abstractions: read_fuzz_stats, list_unique_crashes, run_freedom_headless, take_double, check_text, check_rect.

- `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- `docker_run.sh` ranks 3 by PageRank, 0 importers, 0 symbols: Thin wrapper.
- Hotspot `tests/test_flow_details.c`: 24 symbols, 8 connections (score 0.04).
- Hotspot `tools/idl_dump.js`: 1 symbols, 13 connections (score 0.04).
- Taint: 1 paths reach this group via subprocess.
- Key entities: file:tests/test_flow_details.c, file:tools/pngdiff.c, file:tests/test_site_panel.c, file:tools/ffgeom.py, file:tools/gen_psl.c, file:tools/fbench.py, file:tools/snapshot.py, file:tools/mutate.py
- Rating 0.7/10 = 7 x PageRank share 0.10 + 3 x risk 0.00. Internal imports: 0.

## include: download (`c14`, community, rating 0.3)

8 files under include (c 6, h 2), mostly utility. Core file include/pdf_export.h (PageRank 0.0026, imported by 5 files): pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row. Key abstractions: pe_status, FREEDOM_PDF_EXPORT_H, PE_NAME_MAX, PE_EXT, PE_EXT_PNG, PE_FALLBACK_NAME. Used by include: bui_window (2), src: page_view_internal (1).

- `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- `include/download.h` ranks 2 by PageRank, 5 importers, 15 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `fuzz/fuzz_download.c` ranks 3 by PageRank, 0 importers, 1 symbols.
- Hotspot `tests/test_download.c`: 24 symbols, 10 connections (score 0.04).
- Hotspot `tests/test_pdf_export.c`: 30 symbols, 8 connections (score 0.04).
- Key entities: file:tests/test_pdf_export.c, file:tests/test_download.c, file:src/download.c, file:include/download.h, file:include/pdf_export.h, file:src/pdf_export.c, file:fuzz/fuzz_pdf_export.c, file:fuzz/fuzz_download.c
- Rating 0.3/10 = 7 x PageRank share 0.05 + 3 x risk 0.00. Internal imports: 7.

## include: fb_cmdline (`c15`, community, rating 0.3)

7 files under include (c 5, h 2), mostly utility. Core file include/fb_panes.h (PageRank 0.0020, imported by 6 files): fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties... Key abstractions: fbp_tab, FREEDOM_FB_PANES_H, FBP_SELECTOR_MAX, FBP_EXPR_MAX, fbp_tab_label, fbp_tab_from_name. Depends on src: tab_internal (2). Used by src: tab_internal (2), include: bui_window (2), src: page_view_internal (1).

- `include/fb_panes.h` ranks 1 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- `include/fb_cmdline.h` ranks 2 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- `fuzz/fuzz_fb_cmdline.c` ranks 3 by PageRank, 0 importers, 1 symbols: LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h> include "fb_cmdline.h"
- Hotspot `src/fb_cmdline.c`: 13 symbols, 9 connections (score 0.03).
- Hotspot `tests/test_fb_cmdline.c`: 7 symbols, 10 connections (score 0.03).
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in LLVMFuzzerTestOneInput).
- Key entities: file:include/fb_cmdline.h, file:include/fb_panes.h, file:tests/test_fb_panes.c, file:src/fb_cmdline.c, file:src/fb_panes.c, file:tests/test_fb_cmdline.c, file:fuzz/fuzz_fb_cmdline.c, sym:src/fb_panes.c::fbp_expr@186
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 6.

## src: tab_child_ev (`c16`, community, rating 0.3)

7 files under src (c 5, h 2), mostly utility. Core file include/webcrypto.h (PageRank 0.0026, imported by 5 files): webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes. Key abstractions: FREEDOM_WEBCRYPTO_H, WCR_MAX_SCALAR, WCR_MAX_POINT, WCR_MAX_DER, WCR_MAX_DIGEST, wcr_scalar_len. Depends on src: tab_internal (2). Used by src: tab_internal (1).

- `include/webcrypto.h` ranks 1 by PageRank, 5 importers, 26 symbols: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- `include/js_crypto.h` ranks 2 by PageRank, 2 importers, 2 symbols: js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).
- `fuzz/fuzz_webcrypto.c` ranks 3 by PageRank, 0 importers, 4 symbols: webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to
- Hotspot `src/webcrypto.c`: 26 symbols, 12 connections (score 0.05).
- Hotspot `src/js_crypto.c`: 22 symbols, 9 connections (score 0.04).
- Key entities: file:src/webcrypto.c, file:src/tab_child_ev.c, file:include/webcrypto.h, file:src/js_crypto.c, file:tests/test_webcrypto.c, file:fuzz/fuzz_webcrypto.c, file:include/js_crypto.h, sym:include/webcrypto.h::FREEDOM_WEBCRYPTO_H@4
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 6.

## include: media_probe (`c17`, community, rating 0.2)

4 files under include (c 3, h 1), mostly utility. Core file include/media_probe.h (PageRank 0.0023, imported by 4 files). Key abstractions: mpr_container, mpr_info, mpr_status, FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES. Used by src: tab_internal (1).

- `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- `src/media_probe.c` ranks 3 by PageRank, 0 importers, 15 symbols: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double d) { if (isfinite(d) && d > 0.0 && d <= MPR_MAX_DURATION_S) o->duration_s = d; } static void set_dims(mpr_info...
- Hotspot `tests/test_media_probe.c`: 9 symbols, 8 connections (score 0.03).
- Hotspot `include/media_probe.h`: 9 symbols, 6 connections (score 0.02).
- Key entities: file:src/media_probe.c, file:tests/test_media_probe.c, file:include/media_probe.h, file:fuzz/fuzz_media_probe.c, sym:src/media_probe.c::be32@9, sym:src/media_probe.c::be64@12, sym:src/media_probe.c::boxes@13, sym:src/media_probe.c::ebml_float@107
- Rating 0.2/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 3.

## include: sel_syntax (`c18`, community, rating 0.2)

4 files under include (c 3, h 1), mostly utility. Core file include/sel_syntax.h (PageRank 0.0022, imported by 4 files): sel_syntax (sx_) -- is a selectors string well formed? Key abstractions: FREEDOM_SEL_SYNTAX_H, SX_MAX_DEPTH, sx_valid, LLVMFuzzerTestOneInput, sx_in, FAIL. Used by src: tab_internal (1).

- `include/sel_syntax.h` ranks 1 by PageRank, 4 importers, 3 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- `fuzz/fuzz_sel_syntax.c` ranks 2 by PageRank, 0 importers, 1 symbols: sel_syntax (spec/sel_syntax.md) over hostile selector strings.
- `src/sel_syntax.c` ranks 3 by PageRank, 0 importers, 20 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- Hotspot `tests/test_sel_syntax.c`: 8 symbols, 8 connections (score 0.03).
- Hotspot `src/sel_syntax.c`: 20 symbols, 3 connections (score 0.02).
- Key entities: file:src/sel_syntax.c, file:tests/test_sel_syntax.c, file:include/sel_syntax.h, file:fuzz/fuzz_sel_syntax.c, sym:src/sel_syntax.c::FAIL@9, sym:src/sel_syntax.c::attribute@139, sym:src/sel_syntax.c::balanced@86, sym:src/sel_syntax.c::complex_sel@207
- Rating 0.2/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 3.

## tools (`c19`, community, rating 0.2)

4 files under tools (py 4), mostly utility. Core file tools/guitime.py (PageRank 0.0022, imported by 3 files): guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". Key abstractions: start_display, one_run, main, phase_ms, one_page, main.

- `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- `tools/guishot.py` ranks 3 by PageRank, 0 importers, 4 symbols: guishot -- a picture of the REAL Freedom window for the README.
- Hotspot `tools/guitime.py`: 3 symbols, 11 connections (score 0.03).
- Hotspot `tools/guistall.py`: 5 symbols, 10 connections (score 0.03).
- Key entities: file:tools/guitime.py, file:tools/guishot.py, file:tools/guistall.py, file:tools/guiscroll.py, sym:tools/guiscroll.py::one_page@48, sym:tools/guiscroll.py::main@95, sym:tools/guitime.py::main@96, sym:tools/guishot.py::main@89
- Rating 0.2/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 3.

## include: sha2 (`c20`, community, rating 0.1)

3 files under include (c 2, h 1), mostly utility. Core file include/sha2.h (PageRank 0.0018, imported by 3 files): sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free. Key abstractions: sha_alg, FREEDOM_SHA2_H, SHA_MAX_DIGEST, sha_digest_len, sha_alg_from_name, sha_digest. Used by src: tab_internal (1).

- `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `tests/test_sha2.c` ranks 3 by PageRank, 0 importers, 7 symbols: test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors).
- Hotspot `tests/test_sha2.c`: 7 symbols, 10 connections (score 0.03).
- Hotspot `src/sha2.c`: 15 symbols, 3 connections (score 0.02).
- Key entities: file:src/sha2.c, file:include/sha2.h, file:tests/test_sha2.c, sym:src/sha2.c::ROL32@9, sym:src/sha2.c::ROR32@8, sym:src/sha2.c::ROR64@10, sym:src/sha2.c::be32@40, sym:src/sha2.c::be64@43
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.

## include: subreq_batch (`c21`, community, rating 0.1)

3 files under include (c 2, h 1), mostly utility. Core file include/subreq_batch.h (PageRank 0.0017, imported by 3 files): sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest... Key abstractions: sqb_req, sqb_res, SUBREQ_BATCH_H, SQB_MAX_JOBS, ok, sqb. Used by src: tab_internal (1).

- `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest...
- `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- `tests/test_subreq_batch.c` ranks 3 by PageRank, 0 importers, 13 symbols: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Hotspot `tests/test_subreq_batch.c`: 13 symbols, 12 connections (score 0.04).
- Hotspot `src/subreq_batch.c`: 20 symbols, 7 connections (score 0.03).
- Key entities: file:src/subreq_batch.c, file:include/subreq_batch.h, file:tests/test_subreq_batch.c, sym:src/subreq_batch.c::_GNU_SOURCE@2, sym:src/subreq_batch.c::all_done_locked@170, sym:src/subreq_batch.c::batch_destroy@59, sym:src/subreq_batch.c::dup_n@38, sym:src/subreq_batch.c::job_free@52
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.
