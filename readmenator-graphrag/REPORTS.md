# GraphRAG Community Reports

Entities: 12357 | Relationships: 23026 | Communities: 21 | Themes: 6 | Text units: 11660

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

585 files in 21 communities and 6 themes. Highest-impact communities: src: tab_internal (7.0), src: page_view_internal (6.1), include: tab (5.6). God nodes: gui/bui_window.h, include/css.h, src/tab_internal.h, gui/bui_shared.h, src/page_view_internal.h.

- [src: tab_internal] rating 7.0: `include/html_parse.h` ranks 1 by PageRank, 27 importers, 26 symbols: hp_script: One executable <script>.
- [src: page_view_internal] rating 6.1: `include/css.h` ranks 1 by PageRank, 42 importers, 149 symbols: css_style: A resolved presentation.
- [include: tab] rating 5.6: `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 70 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [src: css_internal] rating 4.7: `include/css_color.h` ranks 1 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [include: secure_fetch] rating 2.7: `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- [gui] rating 2.3: `gui/bui_shared.h` ranks 1 by PageRank, 25 importers, 381 symbols: clamp_lines: Keeps the first `lines` rows of a block whose content is rows [row0, nrow) and boxes * [box0, nbox), ending the last one with an ellipsis before x = right.
- [include: http_cache] rating 2.0: `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [src: frame_host] rating 1.9: `include/freebug.h` ranks 1 by PageRank, 15 importers, 18 symbols: fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *...
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:tests/test_css.c, file:tests/test_page_view.c, file:gui/bui_window.h, file:include/tab.h
- Children: t0, t1, t2, t3, t4, t5
- Root rating = highest community rating.

## src: tab_internal + include: http_cache +4 (`t1`, theme, rating 7.0)

Theme of 6 communities and 147 files: src: tab_internal (84 files, rating 7.0); include: http_cache (28 files, rating 2.0); src: freedom_config (25 files, rating 1.6); include: media_probe (4 files, rating 0.2); include: sha2 (3 files, rating 0.2); include: subreq_batch (3 files, rating 0.2).

- [src: tab_internal] `include/html_parse.h` ranks 1 by PageRank, 27 importers, 26 symbols: hp_script: One executable <script>.
- [src: tab_internal] `include/js_sandbox.h` ranks 2 by PageRank, 30 importers, 38 symbols: js_limits: Per-evaluation resource limits.
- [include: http_cache] `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [include: http_cache] `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- [src: freedom_config] `include/freedom_config.h` ranks 1 by PageRank, 15 importers, 50 symbols.
- [src: freedom_config] `include/image_decode.h` ranks 2 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- [include: media_probe] `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- [include: media_probe] `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:src/http_cache.c, file:src/local_store.c, file:tests/test_freedom.c, file:include/freedom_config.h, file:src/media_probe.c, file:tests/test_media_probe.c
- Children: c0, c8, c10, c16, c18, c19
- Theme rating = highest child community rating.

## src: page_view_internal + src: css_internal +3 (`t0`, theme, rating 6.1)

Theme of 5 communities and 170 files: src: page_view_internal (68 files, rating 6.1); src: css_internal (57 files, rating 4.7); src: tab_parent (33 files, rating 1.7); include: pres_hints (7 files, rating 0.4); src: page_view (5 files, rating 0.3).

- [src: page_view_internal] `include/css.h` ranks 1 by PageRank, 42 importers, 149 symbols: css_style: A resolved presentation.
- [src: page_view_internal] `include/css_counter.h` ranks 2 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- [src: css_internal] `include/css_color.h` ranks 1 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [src: css_internal] `include/css_mq.h` ranks 2 by PageRank, 5 importers, 12 symbols: cmq_container: @container condition s[0,len) (optionally led by a container name) is SURELY true for every container no wider than max_width: it must be a pure width interval (width/inline-size comparisons joined by `and`) true at width...
- [src: tab_parent] `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- [src: tab_parent] `include/media_convert.h` ranks 2 by PageRank, 4 importers, 8 symbols: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on. * 0 when a dimension is out of 1..MCV_MAX_DIM.
- [include: pres_hints] `include/table_layout.h` ranks 1 by PageRank, 4 importers, 8 symbols: table_layout (tl_) -- used column widths of a table (automatic table layout).
- [include: pres_hints] `include/pres_hints.h` ranks 2 by PageRank, 4 importers, 10 symbols: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- Key entities: file:tests/test_css.c, file:tests/test_page_view.c, file:src/css_internal.h, file:src/css.c, file:src/tab_parent.c, file:src/tab.c, file:tests/test_table_layout.c, file:tests/test_pres_hints.c
- Children: c2, c3, c5, c14, c15
- Theme rating = highest child community rating.

## include: tab + gui +2 (`t2`, theme, rating 5.6)

Theme of 4 communities and 130 files: include: tab (84 files, rating 5.6); gui (27 files, rating 2.3); include: browser (11 files, rating 0.6); include: download (8 files, rating 0.5).

- [include: tab] `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 70 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [include: tab] `include/tab.h` ranks 2 by PageRank, 10 importers, 78 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- [gui] `gui/bui_shared.h` ranks 1 by PageRank, 25 importers, 381 symbols: clamp_lines: Keeps the first `lines` rows of a block whose content is rows [row0, nrow) and boxes * [box0, nbox), ending the last one with an ellipsis before x = right.
- [gui] `gui/bui_layout.h` ranks 2 by PageRank, 1 importers, 82 symbols: rc_box: One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with its author decoration, painted behind the rows it encloses.
- [include: browser] `include/about_page.h` ranks 1 by PageRank, 5 importers, 4 symbols: ab_query_len: Classifies url (case-insensitive name).
- [include: browser] `include/settings_page.h` ranks 2 by PageRank, 4 importers, 15 symbols: stp_state: typedef enum stp_cat { STP_CAT_GENERAL = 0, STP_CAT_PRIVACY, STP_CAT_NETWORK, STP_CAT_IDENTITY, STP_CAT_ABOUT, STP_CAT_COUNT } stp_cat; typedef enum stp_theme { STP_THEME_LIGHT = 0, STP_THEME_DARK, STP_THEME_SEPIA }...
- [include: download] `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- [include: download] `include/download.h` ranks 2 by PageRank, 4 importers, 9 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- Key entities: file:gui/bui_window.h, file:include/tab.h, file:gui/bui_shared.h, file:gui/bui_layout.h, file:src/browser.c, file:include/browser.h, file:tests/test_pdf_export.c, file:tests/test_download.c
- Children: c1, c9, c12, c13
- Theme rating = highest child community rating.

## include: secure_fetch + src: frame_host +2 (`t3`, theme, rating 2.7)

Theme of 4 communities and 113 files: include: secure_fetch (38 files, rating 2.7); src: frame_host (29 files, rating 1.9); src: bui_chrome (29 files, rating 1.7); src: text_shape (17 files, rating 1.0).

- [include: secure_fetch] `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- [include: secure_fetch] `include/secure_fetch.h` ranks 2 by PageRank, 8 importers, 50 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [src: frame_host] `include/freebug.h` ranks 1 by PageRank, 15 importers, 18 symbols: fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *...
- [src: frame_host] `include/req_meta.h` ranks 2 by PageRank, 7 importers, 15 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- [src: bui_chrome] `include/app_menu.h` ranks 1 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- [src: bui_chrome] `include/chrome_layout.h` ranks 2 by PageRank, 4 importers, 44 symbols: chl_tab_rect: Computes the layout. tab_count >= 1 and 0 <= active < tab_count, else CHL_EINVAL * (out untouched).
- [src: text_shape] `include/data_url.h` ranks 1 by PageRank, 12 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- [src: text_shape] `include/webfont.h` ranks 2 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:src/frame_host.c, file:include/freebug.h, file:gui/bui_chrome.c, file:include/chrome_layout.h, file:src/text_shape.c, file:tests/test_text_shape.c
- Children: c4, c7, c6, c11
- Theme rating = highest child community rating.

## unassigned files (`t4`, theme, rating 0.7)

Theme of 1 communities and 21 files: unassigned files (21 files, rating 0.7).

- [unassigned files] `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- [unassigned files] `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c
- Children: c20
- Theme rating = highest child community rating.

## tools (`t5`, theme, rating 0.2)

Theme of 1 communities and 4 files: tools (4 files, rating 0.2).

- [tools] `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- [tools] `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- Key entities: file:tools/guitime.py, file:tools/guistall.py
- Children: c17
- Theme rating = highest child community rating.

## src: tab_internal (`c0`, community, rating 7.0)

84 files under src (c 53, h 31), mostly utility. Core file include/html_parse.h (PageRank 0.0215, imported by 27 files): hp_script: One executable <script>. Key abstractions: hp_status, hp_config, hp_script, hp_stylesheet, FREEDOM_HTML_PARSE_H, max_bytes. Depends on src: page_view_internal (9), src: frame_host (9), src: freedom_config (6). Used by src: page_view_internal (10), include: tab (9), src: tab_parent (9).

- `include/html_parse.h` ranks 1 by PageRank, 27 importers, 26 symbols: hp_script: One executable <script>.
- `include/js_sandbox.h` ranks 2 by PageRank, 30 importers, 38 symbols: js_limits: Per-evaluation resource limits.
- `include/dom.h` ranks 3 by PageRank, 25 importers, 35 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- Hotspot `src/tab_internal.h`: 99 symbols, 103 connections (score 0.43).
- Hotspot `tests/test_js_dom.c`: 310 symbols, 30 connections (score 0.42).
- Dependency cycle: js_dom.h -> js_location.h -> js_dom.h.
- Taint: 3 paths reach this group via input.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:src/tab_internal.h, file:src/js_dom.c, file:src/js_sandbox.c, file:include/js_sandbox.h, file:tests/test_js_sandbox.c, file:tests/test_dom.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 199.

## src: page_view_internal (`c2`, community, rating 6.1)

68 files under src (c 48, h 20), mostly utility. Core file include/css.h (PageRank 0.0338, imported by 42 files): css_style: A resolved presentation. Key abstractions: css_status, css_align, css_display, css_justify, css_font_family, css_text_transform. Depends on src: css_internal (12), src: tab_internal (10), src: text_shape (6). Used by src: css_internal (14), include: tab (13), src: tab_internal (9).

- `include/css.h` ranks 1 by PageRank, 42 importers, 149 symbols: css_style: A resolved presentation.
- `include/css_counter.h` ranks 2 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- `include/page_view.h` ranks 3 by PageRank, 17 importers, 117 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- Hotspot `tests/test_css.c`: 376 symbols, 19 connections (score 0.45).
- Hotspot `src/page_view_internal.h`: 199 symbols, 52 connections (score 0.37).
- 16 layer violations, e.g. render_doc.c (presentation) -> data_url.h (data_access).
- Taint: 3 paths reach this group via input.
- Key entities: file:tests/test_css.c, file:tests/test_page_view.c, file:src/page_view_internal.h, file:include/css.h, file:include/page_view.h, file:tests/test_box_tree.c, file:tests/test_flex_layout.c, file:src/freedom.c
- Rating 6.1/10 = 7 x PageRank share 0.86 + 3 x risk 0.00. Internal imports: 116.

## include: tab (`c1`, community, rating 5.6)

84 files under include (c 58, h 26), mostly utility. Core file gui/bui_window.h (PageRank 0.0150, imported by 1 files): ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced). Key abstractions: ui_input_state, ui_image, ui_bg_image, page_live, tab_ctx, browser_window. Depends on src: page_view_internal (13), src: tab_internal (9), include: secure_fetch (8). Used by src: page_view_internal (4), src: tab_internal (3), src: bui_chrome (1).

- `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 70 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- `include/tab.h` ranks 2 by PageRank, 10 importers, 78 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- `include/scroll_req.h` ranks 3 by PageRank, 6 importers, 14 symbols: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- Hotspot `gui/bui_window.h`: 70 symbols, 192 connections (score 0.67).
- Hotspot `include/tab.h`: 78 symbols, 23 connections (score 0.15).
- 1 layer violations, e.g. test_page_load.c (testing) -> page_load.h (presentation).
- Taint: 9 paths reach this group via input.
- Key entities: file:gui/bui_window.h, file:include/tab.h, file:tests/test_frame_host.c, file:include/frame_host.h, file:include/tls_impersonate.h, file:tests/test_page_load.c, file:include/find_text.h, file:include/msg_port.h
- Rating 5.6/10 = 7 x PageRank share 0.80 + 3 x risk 0.00. Internal imports: 91.

## src: css_internal (`c3`, community, rating 4.7)

57 files under src (c 39, h 18), mostly utility. Core file include/css_color.h (PageRank 0.0144, imported by 15 files): cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1). Key abstractions: cc_rgb, cc_status, FREEDOM_CSS_COLOR_H, b, cc_pack, CC_COLOR_CURRENT. Depends on src: page_view_internal (14), src: tab_internal (3), src: freedom_config (1). Used by src: page_view_internal (12), include: tab (5), src: freedom_config (4).

- `include/css_color.h` ranks 1 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- `include/css_mq.h` ranks 2 by PageRank, 5 importers, 12 symbols: cmq_container: @container condition s[0,len) (optionally led by a container name) is SURELY true for every container no wider than max_width: it must be a pure width interval (width/inline-size comparisons joined by `and`) true at width...
- `include/css_select.h` ranks 3 by PageRank, 16 importers, 45 symbols: css_attr_match: Sub-selector for :not()/:is()/:where(): a simple compound with only tag/.class/#id/[attr] (no combinators, no pseudo-classes inside * sub-selectors).
- Hotspot `src/css_internal.h`: 197 symbols, 48 connections (score 0.36).
- Hotspot `src/dom.c`: 82 symbols, 16 connections (score 0.14).
- Taint: 2 paths reach this group via input.
- Key entities: file:src/css_internal.h, file:src/css.c, file:src/dom.c, file:src/canvas2d.c, file:src/css_select.c, file:include/css_select.h, file:src/css_box.c, file:include/canvas2d.h
- Rating 4.7/10 = 7 x PageRank share 0.68 + 3 x risk 0.00. Internal imports: 92.

## include: secure_fetch (`c4`, community, rating 2.7)

38 files under include (c 27, h 11), mostly utility. Core file include/anti_fp.h (PageRank 0.0057, imported by 8 files): fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define... Key abstractions: FREEDOM_ANTI_FP_H, FP_TIMER_RESOLUTION_MS, FP_USER_AGENT, FP_ACCEPT_LANGUAGE, FP_ACCEPT_LANGUAGE_HEADER, fp_timer_resolution_ms. Depends on src: tab_internal (1), src: page_view_internal (1), src: frame_host (1). Used by include: tab (8), src: tab_internal (5), src: page_view_internal (4).

- `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- `include/secure_fetch.h` ranks 2 by PageRank, 8 importers, 50 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- `include/hls.h` ranks 3 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- Hotspot `src/secure_fetch.c`: 87 symbols, 23 connections (score 0.16).
- Hotspot `tests/test_secure_fetch.c`: 64 symbols, 19 connections (score 0.13).
- 1 layer violations, e.g. render_policy.c (presentation) -> data_url.h (data_access).
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:include/secure_fetch.h, file:include/anti_fp.h, file:src/ws_hub.c, file:include/identity.h, file:include/video_controls.h, file:tests/test_hls.c
- Rating 2.7/10 = 7 x PageRank share 0.38 + 3 x risk 0.00. Internal imports: 40.

## gui (`c9`, community, rating 2.3)

27 files under gui (c 25, h 2), mostly utility. Core file gui/bui_shared.h (PageRank 0.0186, imported by 25 files): clamp_lines: Keeps the first `lines` rows of a block whose content is rows [row0, nrow) and boxes * [box0, nbox), ending the last one with an ellipsis before x = right. Key abstractions: FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener, ensure_buffer. Depends on include: tab (1).

- `gui/bui_shared.h` ranks 1 by PageRank, 25 importers, 381 symbols: clamp_lines: Keeps the first `lines` rows of a block whose content is rows [row0, nrow) and boxes * [box0, nbox), ending the last one with an ellipsis before x = right.
- `gui/bui_layout.h` ranks 2 by PageRank, 1 importers, 82 symbols: rc_box: One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with its author decoration, painted behind the rows it encloses.
- `gui/browser_ui.c` ranks 3 by PageRank, 0 importers, 47 symbols: now_ms: Owns the window lifecycle: shm buffers, the redraw entry point, the pointer, the seat/registry wiring and the public API (include/ui.h).
- Hotspot `gui/bui_shared.h`: 381 symbols, 27 connections (score 0.48).
- Hotspot `gui/bui_layout.h`: 82 symbols, 3 connections (score 0.10).
- Dataflow: 48 INFERRED issues (first: DEAD_STORE in paint_box_borders).
- Key entities: file:gui/bui_shared.h, file:gui/bui_layout.h, file:gui/bui_load.c, file:gui/bui_nav.c, file:gui/bui_fetch.c, file:gui/browser_ui.c, file:gui/bui_items.c, file:gui/bui_keys.c
- Rating 2.3/10 = 7 x PageRank share 0.33 + 3 x risk 0.00. Internal imports: 26.

## include: http_cache (`c8`, community, rating 2.0)

28 files under include (c 19, h 9), mostly utility. Core file include/local_store.h (PageRank 0.0098, imported by 8 files): ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len... Key abstractions: ls_aead, ls_status, FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN. Depends on src: tab_internal (1), src: page_view_internal (1), src: freedom_config (1). Used by include: tab (5), src: page_view_internal (1), include: secure_fetch (1).

- `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `include/zoom.h` ranks 3 by PageRank, 5 importers, 10 symbols: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Hotspot `src/http_cache.c`: 38 symbols, 20 connections (score 0.10).
- Hotspot `gui/ui_render.c`: 29 symbols, 13 connections (score 0.07).
- 4 layer violations, e.g. http_cache.h (presentation) -> local_store.h (data_access).
- Surprising bridge: fuzz_media_probe.c <-> pq_seal.c (9 hops across communities).
- Key entities: file:src/http_cache.c, file:src/local_store.c, file:gui/ui_render.c, file:src/prefs.c, file:include/ui.h, file:include/prefs.h, file:include/http_cache.h, file:tests/test_profile.c
- Rating 2.0/10 = 7 x PageRank share 0.29 + 3 x risk 0.00. Internal imports: 34.

## src: frame_host (`c7`, community, rating 1.9)

29 files under src (c 21, h 8), mostly utility. Core file include/freebug.h (PageRank 0.0061, imported by 15 files): fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *... Key abstractions: fb_level, fb_entry, fb_buffer, FREEDOM_FREEBUG_H, level, FB_MAX_ENTRIES. Depends on include: tab (1), src: page_view_internal (1), include: secure_fetch (1). Used by src: tab_internal (9), include: tab (7), src: page_view_internal (2).

- `include/freebug.h` ranks 1 by PageRank, 15 importers, 18 symbols: fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *...
- `include/req_meta.h` ranks 2 by PageRank, 7 importers, 15 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- `include/frame_broker.h` ranks 3 by PageRank, 7 importers, 22 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- Hotspot `src/frame_host.c`: 49 symbols, 15 connections (score 0.10).
- Hotspot `include/freebug.h`: 18 symbols, 16 connections (score 0.07).
- Taint: 1 paths reach this group via input.
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in LLVMFuzzerTestOneInput).
- Key entities: file:src/frame_host.c, file:include/freebug.h, file:include/frame_broker.h, file:include/fb_cmdline.h, file:src/req_meta.c, file:include/req_meta.h, file:include/popup_link.h, file:include/fb_panes.h
- Rating 1.9/10 = 7 x PageRank share 0.27 + 3 x risk 0.00. Internal imports: 30.

## src: tab_parent (`c5`, community, rating 1.7)

33 files under src (c 23, h 10), mostly utility. Core file include/gl_wire.h (PageRank 0.0050, imported by 10 files): glw_reply: or GLW_ERR_SIZE on allocation failure. Key abstractions: glw_status, glw_op, glw_ukind, glw_cmd, glw_hdr, glw_reply. Depends on src: tab_internal (9), src: page_view_internal (2), src: text_shape (1). Used by src: tab_internal (2), include: tab (2), src: page_view_internal (2).

- `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- `include/media_convert.h` ranks 2 by PageRank, 4 importers, 8 symbols: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on. * 0 when a dimension is out of 1..MCV_MAX_DIM.
- `include/os_sandbox.h` ranks 3 by PageRank, 6 importers, 15 symbols: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0, OS_ERR_UNSUPPORTED, /* not Linux/x86_64, or seccomp-bpf / Landlock / namespaces unavailable OS_ERR_PRCTL,       /* prctl(NO_NEW_PRIVS) or...
- Hotspot `src/os_sandbox.c`: 49 symbols, 18 connections (score 0.11).
- Hotspot `tests/test_os_sandbox.c`: 24 symbols, 23 connections (score 0.10).
- 1 layer violations, e.g. test_renderer.c (testing) -> renderer.h (presentation).
- Key entities: file:src/tab_parent.c, file:src/tab.c, file:src/os_sandbox.c, file:include/gl_wire.h, file:src/tab_child.c, file:tests/test_os_sandbox.c, file:src/gpu_exec.c, file:src/media_decoder.c
- Rating 1.7/10 = 7 x PageRank share 0.25 + 3 x risk 0.00. Internal imports: 36.

## src: bui_chrome (`c6`, community, rating 1.7)

29 files under src (c 22, h 7), mostly utility. Core file include/app_menu.h (PageRank 0.0036, imported by 5 files): am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel... Key abstractions: am_action, am_part, am_item, am_rect, am_layout, FREEDOM_APP_MENU_H. Depends on src: tab_internal (4), include: tab (1), src: page_view_internal (1). Used by include: tab (4), src: page_view_internal (3), src: tab_internal (2).

- `include/app_menu.h` ranks 1 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- `include/chrome_layout.h` ranks 2 by PageRank, 4 importers, 44 symbols: chl_tab_rect: Computes the layout. tab_count >= 1 and 0 <= active < tab_count, else CHL_EINVAL * (out untouched).
- `include/link_nav.h` ranks 3 by PageRank, 9 importers, 11 symbols: ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for * agent-friendly structured output.
- Hotspot `gui/bui_chrome.c`: 71 symbols, 5 connections (score 0.09).
- Hotspot `gui/browser_ui_internal.h`: 28 symbols, 18 connections (score 0.09).
- 1 layer violations, e.g. test_chrome_layout.c (testing) -> chrome_layout.h (presentation).
- Key entities: file:gui/bui_chrome.c, file:include/chrome_layout.h, file:gui/browser_ui_internal.h, file:include/prefetch.h, file:src/prefetch.c, file:include/app_menu.h, file:tests/test_prefetch.c, file:src/import_map.c
- Rating 1.7/10 = 7 x PageRank share 0.24 + 3 x risk 0.00. Internal imports: 29.

## src: freedom_config (`c10`, community, rating 1.6)

25 files under src (c 18, h 7), mostly utility. Core file include/freedom_config.h (PageRank 0.0065, imported by 15 files). Key abstractions: FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS, FC_GUI_STALL_LOG_MS. Depends on src: tab_internal (6), src: css_internal (4), src: page_view_internal (3). Used by src: tab_internal (6), src: page_view_internal (4), include: tab (3).

- `include/freedom_config.h` ranks 1 by PageRank, 15 importers, 50 symbols.
- `include/image_decode.h` ranks 2 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- `include/svg_render.h` ranks 3 by PageRank, 7 importers, 19 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- Hotspot `tests/test_freedom.c`: 121 symbols, 12 connections (score 0.16).
- Hotspot `src/js_canvas.c`: 43 symbols, 21 connections (score 0.11).
- 1 layer violations, e.g. test_svg_render.c (testing) -> svg_render.h (presentation).
- Key entities: file:tests/test_freedom.c, file:include/freedom_config.h, file:src/svg_render.c, file:src/js_canvas.c, file:tests/test_image_decode.c, file:src/js_wasm.c, file:src/image_decode.c, file:tests/test_sheet_cache.c
- Rating 1.6/10 = 7 x PageRank share 0.24 + 3 x risk 0.00. Internal imports: 31.

## src: text_shape (`c11`, community, rating 1.0)

17 files under src (c 13, h 4), mostly utility. Core file include/data_url.h (PageRank 0.0046, imported by 12 files): du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN... Key abstractions: du_status, FREEDOM_DATA_URL_H, allocation, DU_MAX_ENCODED_LEN, du_is_data_url, worker. Depends on src: page_view_internal (3), src: tab_internal (1), include: tab (1). Used by src: page_view_internal (6), include: tab (4), src: tab_internal (1).

- `include/data_url.h` ranks 1 by PageRank, 12 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- `include/webfont.h` ranks 2 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- `include/text_shape.h` ranks 3 by PageRank, 8 importers, 25 symbols: tsh_font: Font selector: a css_font_family bucket (CSS_FF_*) plus weight/slant flags.
- Hotspot `src/text_shape.c`: 82 symbols, 16 connections (score 0.14).
- Hotspot `tests/test_text_shape.c`: 30 symbols, 15 connections (score 0.08).
- Key entities: file:src/text_shape.c, file:tests/test_text_shape.c, file:include/text_shape.h, file:include/webfont.h, file:tests/test_data_url.c, file:tests/test_webfont_load.c, file:src/webfont.c, file:src/webfont_load.c
- Rating 1.0/10 = 7 x PageRank share 0.14 + 3 x risk 0.00. Internal imports: 22.

## unassigned files (`c20`, community, rating 0.7)

21 files under tools (py 12, sh 5, c 4), mostly utility. Core file app.py (PageRank 0.0008, imported by 0 files): Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode. Key abstractions: read_fuzz_stats, list_unique_crashes, run_freedom_headless, take_double, check_text, check_rect.

- `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- `docker_run.sh` ranks 3 by PageRank, 0 importers, 0 symbols: Thin wrapper.
- Hotspot `tests/test_site_panel.c`: 13 symbols, 7 connections (score 0.04).
- Hotspot `tools/pngdiff.c`: 14 symbols, 6 connections (score 0.03).
- Taint: 2 paths reach this group via subprocess.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c, file:tools/ffgeom.py, file:tools/gen_psl.c, file:tools/fbench.py, file:tools/mutate.py, file:tools/snapshot.py, file:tools/csplit.py
- Rating 0.7/10 = 7 x PageRank share 0.10 + 3 x risk 0.00. Internal imports: 0.

## include: browser (`c12`, community, rating 0.6)

11 files under include (c 8, h 3), mostly presentation. Core file include/about_page.h (PageRank 0.0030, imported by 5 files): ab_query_len: Classifies url (case-insensitive name). Key abstractions: ab_page, FREEDOM_ABOUT_PAGE_H, ab_query_len, ab_canonical, stp_cat, stp_theme. Depends on src: page_view_internal (1), include: secure_fetch (1). Used by include: tab (3).

- `include/about_page.h` ranks 1 by PageRank, 5 importers, 4 symbols: ab_query_len: Classifies url (case-insensitive name).
- `include/settings_page.h` ranks 2 by PageRank, 4 importers, 15 symbols: stp_state: typedef enum stp_cat { STP_CAT_GENERAL = 0, STP_CAT_PRIVACY, STP_CAT_NETWORK, STP_CAT_IDENTITY, STP_CAT_ABOUT, STP_CAT_COUNT } stp_cat; typedef enum stp_theme { STP_THEME_LIGHT = 0, STP_THEME_DARK, STP_THEME_SEPIA }...
- `include/browser.h` ranks 3 by PageRank, 4 importers, 28 symbols: browser_closed: Transient status line (a toast, e.g. "blocked: insecure http link"). msg is copied (truncated to fit) and shown until now_ms reaches the expiry (now_ms + BROWSER_STATUS_DURATION_MS).
- Hotspot `src/browser.c`: 51 symbols, 9 connections (score 0.08).
- Hotspot `tests/test_browser.c`: 28 symbols, 11 connections (score 0.06).
- 2 layer violations, e.g. test_about_page.c (testing) -> about_page.h (presentation).
- Key entities: file:src/browser.c, file:include/browser.h, file:src/settings_page.c, file:tests/test_browser.c, file:include/settings_page.h, file:tests/test_settings_page.c, file:fuzz/fuzz_browser.c, file:include/about_page.h
- Rating 0.6/10 = 7 x PageRank share 0.09 + 3 x risk 0.00. Internal imports: 10.

## include: download (`c13`, community, rating 0.5)

8 files under include (c 6, h 2), mostly utility. Core file include/pdf_export.h (PageRank 0.0035, imported by 5 files): pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row. Key abstractions: pe_status, FREEDOM_PDF_EXPORT_H, PE_NAME_MAX, PE_EXT, PE_EXT_PNG, PE_FALLBACK_NAME. Used by include: tab (2).

- `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- `include/download.h` ranks 2 by PageRank, 4 importers, 9 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `fuzz/fuzz_download.c` ranks 3 by PageRank, 0 importers, 1 symbols.
- Hotspot `tests/test_pdf_export.c`: 30 symbols, 8 connections (score 0.06).
- Hotspot `tests/test_download.c`: 21 symbols, 8 connections (score 0.05).
- Key entities: file:tests/test_pdf_export.c, file:tests/test_download.c, file:src/download.c, file:include/pdf_export.h, file:include/download.h, file:src/pdf_export.c, file:fuzz/fuzz_pdf_export.c, file:fuzz/fuzz_download.c
- Rating 0.5/10 = 7 x PageRank share 0.07 + 3 x risk 0.00. Internal imports: 7.

## include: pres_hints (`c14`, community, rating 0.4)

7 files under include (c 5, h 2), mostly presentation. Core file include/table_layout.h (PageRank 0.0028, imported by 4 files): table_layout (tl_) -- used column widths of a table (automatic table layout). Key abstractions: tl_cell, FREEDOM_TABLE_LAYOUT_H, TL_MAX_COLS, TL_WIDTH_MAX, TL_PER_MILLE, col. Depends on src: page_view_internal (1), src: css_internal (1). Used by include: tab (1), src: page_view_internal (1).

- `include/table_layout.h` ranks 1 by PageRank, 4 importers, 8 symbols: table_layout (tl_) -- used column widths of a table (automatic table layout).
- `include/pres_hints.h` ranks 2 by PageRank, 4 importers, 10 symbols: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- `fuzz/fuzz_table_layout.c` ranks 3 by PageRank, 0 importers, 3 symbols: libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md).
- Hotspot `tests/test_pres_hints.c`: 14 symbols, 8 connections (score 0.04).
- Hotspot `tests/test_table_layout.c`: 14 symbols, 8 connections (score 0.04).
- 1 layer violations, e.g. test_table_layout.c (testing) -> table_layout.h (presentation).
- Key entities: file:tests/test_table_layout.c, file:tests/test_pres_hints.c, file:include/pres_hints.h, file:src/pres_hints.c, file:include/table_layout.h, file:src/table_layout.c, file:fuzz/fuzz_table_layout.c, sym:src/pres_hints.c::PH_PER_MILLE_MAX@8
- Rating 0.4/10 = 7 x PageRank share 0.06 + 3 x risk 0.00. Internal imports: 6.

## src: page_view (`c15`, community, rating 0.3)

5 files under src (c 4, h 1), mostly utility. Core file include/style_set.h (PageRank 0.0033, imported by 4 files): Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER Key abstractions: FREEDOM_STYLE_SET_H, sts_keep_mask, lower_ascii, oracle_layer, LLVMFuzzerTestOneInput, round_pct. Depends on src: page_view_internal (1).

- `include/style_set.h` ranks 1 by PageRank, 4 importers, 2 symbols: Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER
- `fuzz/fuzz_style_set.c` ranks 2 by PageRank, 0 importers, 3 symbols: libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md).
- `src/page_view.c` ranks 3 by PageRank, 0 importers, 108 symbols: round_pct: Rounds a font-size percent to int, clamped to the same window one declaration gets.
- Hotspot `src/page_view.c`: 108 symbols, 4 connections (score 0.13).
- Hotspot `tests/test_style_set.c`: 6 symbols, 9 connections (score 0.03).
- Surprising bridge: fuzz_media_probe.c <-> fuzz_style_set.c (9 hops across communities).
- Key entities: file:src/page_view.c, file:tests/test_style_set.c, file:src/style_set.c, file:include/style_set.h, file:fuzz/fuzz_style_set.c, sym:src/page_view.c::_POSIX_C_SOURCE@7, sym:src/page_view.c::annotate_replaced_run@1488, sym:src/page_view.c::append_hidden_controls@1734
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 4.

## include: media_probe (`c16`, community, rating 0.2)

4 files under include (c 3, h 1), mostly utility. Core file include/media_probe.h (PageRank 0.0032, imported by 4 files). Key abstractions: mpr_container, mpr_info, mpr_status, FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES. Used by src: tab_internal (1).

- `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- `src/media_probe.c` ranks 3 by PageRank, 0 importers, 15 symbols: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double d) { if (isfinite(d) && d > 0.0 && d <= MPR_MAX_DURATION_S) o->duration_s = d; } static void set_dims(mpr_info...
- Hotspot `tests/test_media_probe.c`: 9 symbols, 8 connections (score 0.03).
- Hotspot `include/media_probe.h`: 9 symbols, 6 connections (score 0.03).
- Surprising bridge: fuzz_media_probe.c <-> fuzz_style_set.c (9 hops across communities).
- Key entities: file:src/media_probe.c, file:tests/test_media_probe.c, file:include/media_probe.h, file:fuzz/fuzz_media_probe.c, sym:src/media_probe.c::be32@9, sym:src/media_probe.c::be64@12, sym:src/media_probe.c::boxes@13, sym:src/media_probe.c::ebml_float@107
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 3.

## tools (`c17`, community, rating 0.2)

4 files under tools (py 4), mostly utility. Core file tools/guitime.py (PageRank 0.0030, imported by 3 files): guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". Key abstractions: start_display, one_run, main, phase_ms, one_page, main.

- `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- `tools/guishot.py` ranks 3 by PageRank, 0 importers, 2 symbols: guishot -- a picture of the REAL Freedom window for the README.
- Hotspot `tools/guitime.py`: 3 symbols, 11 connections (score 0.04).
- Hotspot `tools/guistall.py`: 5 symbols, 10 connections (score 0.04).
- Key entities: file:tools/guitime.py, file:tools/guistall.py, file:tools/guishot.py, file:tools/guiscroll.py, sym:tools/guiscroll.py::one_page@48, sym:tools/guiscroll.py::main@95, sym:tools/guistall.py::main@95, sym:tools/guitime.py::main@96
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 3.

## include: sha2 (`c18`, community, rating 0.2)

3 files under include (c 2, h 1), mostly utility. Core file include/sha2.h (PageRank 0.0024, imported by 3 files): sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free. Key abstractions: sha_alg, FREEDOM_SHA2_H, SHA_MAX_DIGEST, sha_digest_len, sha_alg_from_name, sha_digest. Used by src: tab_internal (1).

- `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `tests/test_sha2.c` ranks 3 by PageRank, 0 importers, 7 symbols: test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors).
- Hotspot `tests/test_sha2.c`: 7 symbols, 10 connections (score 0.04).
- Hotspot `src/sha2.c`: 15 symbols, 3 connections (score 0.03).
- Key entities: file:src/sha2.c, file:include/sha2.h, file:tests/test_sha2.c, sym:src/sha2.c::ROL32@9, sym:src/sha2.c::ROR32@8, sym:src/sha2.c::ROR64@10, sym:src/sha2.c::be32@40, sym:src/sha2.c::be64@43
- Rating 0.2/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.

## include: subreq_batch (`c19`, community, rating 0.2)

3 files under include (c 2, h 1), mostly utility. Core file include/subreq_batch.h (PageRank 0.0023, imported by 3 files): sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest... Key abstractions: sqb_req, sqb_res, SUBREQ_BATCH_H, SQB_MAX_JOBS, ok, sqb. Used by src: tab_internal (1).

- `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest...
- `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- `tests/test_subreq_batch.c` ranks 3 by PageRank, 0 importers, 13 symbols: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Hotspot `tests/test_subreq_batch.c`: 13 symbols, 12 connections (score 0.05).
- Hotspot `src/subreq_batch.c`: 20 symbols, 7 connections (score 0.04).
- Key entities: file:src/subreq_batch.c, file:include/subreq_batch.h, file:tests/test_subreq_batch.c, sym:src/subreq_batch.c::_GNU_SOURCE@2, sym:src/subreq_batch.c::all_done_locked@169, sym:src/subreq_batch.c::batch_destroy@59, sym:src/subreq_batch.c::dup_n@38, sym:src/subreq_batch.c::job_free@52
- Rating 0.2/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.
