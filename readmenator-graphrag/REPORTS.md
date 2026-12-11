# GraphRAG Community Reports

Entities: 12027 | Relationships: 22321 | Communities: 22 | Themes: 5 | Text units: 11342

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

554 files in 22 communities and 5 themes. Highest-impact communities: src: tab_internal (7.0), src: page_view_internal (6.8), include: tab (6.4). God nodes: gui/bui_window.h, include/css.h, src/tab_internal.h, gui/bui_shared.h, src/page_view_internal.h.

- [src: tab_internal] rating 7.0: `include/html_parse.h` ranks 1 by PageRank, 26 importers, 26 symbols: hp_script: One executable <script>.
- [src: page_view_internal] rating 6.8: `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- [include: tab] rating 6.4: `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 65 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [src: css_internal] rating 5.1: `include/css_color.h` ranks 1 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [include: secure_fetch] rating 3.1: `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- [include: http_cache] rating 2.2: `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [gui] rating 2.2: `gui/bui_shared.h` ranks 1 by PageRank, 21 importers, 362 symbols.
- [src: canvas2d] rating 2.1: `include/freedom_config.h` ranks 1 by PageRank, 15 importers, 50 symbols.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:tests/test_css.c, file:tests/test_page_view.c, file:gui/bui_window.h, file:include/tab.h
- Children: t0, t1, t2, t3, t4
- Root rating = highest community rating.

## src: tab_internal + src: frame_host +3 (`t2`, theme, rating 7.0)

Theme of 5 communities and 92 files: src: tab_internal (73 files, rating 7.0); src: frame_host (9 files, rating 0.6); include: media_probe (4 files, rating 0.3); include: sha2 (3 files, rating 0.2); include: subreq_batch (3 files, rating 0.2).

- [src: tab_internal] `include/html_parse.h` ranks 1 by PageRank, 26 importers, 26 symbols: hp_script: One executable <script>.
- [src: tab_internal] `include/dom.h` ranks 2 by PageRank, 24 importers, 35 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- [src: frame_host] `include/frame_broker.h` ranks 1 by PageRank, 7 importers, 22 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- [src: frame_host] `include/popup_link.h` ranks 2 by PageRank, 4 importers, 16 symbols: pl_note: #define PL_MAX_LINKS 32 #define PL_MAX_TOKEN 65535 #define PL_REL_MAX   8      /* "w65535" + NUL typedef struct pl_link_entry { uint32_t opener;   /* 0 = unused slot uint32_t popup; int      token; } pl_link_entry; typedef...
- [include: media_probe] `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- [include: media_probe] `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- [include: sha2] `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- [include: sha2] `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:src/frame_host.c, file:include/frame_broker.h, file:src/media_probe.c, file:tests/test_media_probe.c, file:src/sha2.c, file:include/sha2.h
- Children: c1, c12, c17, c19, c20
- Theme rating = highest child community rating.

## src: page_view_internal + include: tab +9 (`t0`, theme, rating 6.8)

Theme of 11 communities and 310 files: src: page_view_internal (68 files, rating 6.8); include: tab (87 files, rating 6.4); include: secure_fetch (38 files, rating 3.1); include: http_cache (28 files, rating 2.2); gui (23 files, rating 2.2); src: tab_parent (28 files, rating 1.8); include: browser (11 files, rating 0.7); include: download (8 files, rating 0.5); include: fb_cmdline (7 files, rating 0.4); include: pres_hints (7 files, rating 0.4); src: page_view (5 files, rating 0.3).

- [src: page_view_internal] `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- [src: page_view_internal] `include/css_counter.h` ranks 2 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- [include: tab] `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 65 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [include: tab] `include/tab.h` ranks 2 by PageRank, 10 importers, 76 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- [include: secure_fetch] `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- [include: secure_fetch] `include/secure_fetch.h` ranks 2 by PageRank, 8 importers, 50 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [include: http_cache] `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [include: http_cache] `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- Key entities: file:tests/test_css.c, file:tests/test_page_view.c, file:gui/bui_window.h, file:include/tab.h, file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:src/http_cache.c, file:gui/ui_render.c
- Children: c2, c0, c4, c8, c9, c7, c11, c13, c14, c15, c16
- Theme rating = highest child community rating.

## src: css_internal + src: canvas2d +2 (`t1`, theme, rating 5.1)

Theme of 4 communities and 127 files: src: css_internal (53 files, rating 5.1); src: canvas2d (28 files, rating 2.1); src: bui_chrome (29 files, rating 1.9); src: text_shape (17 files, rating 1.1).

- [src: css_internal] `include/css_color.h` ranks 1 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [src: css_internal] `include/css_mq.h` ranks 2 by PageRank, 5 importers, 12 symbols: cmq_container: @container condition s[0,len) (optionally led by a container name) is SURELY true for every container no wider than max_width: it must be a pure width interval (width/inline-size comparisons joined by `and`) true at width...
- [src: canvas2d] `include/freedom_config.h` ranks 1 by PageRank, 15 importers, 50 symbols.
- [src: canvas2d] `include/image_decode.h` ranks 2 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- [src: bui_chrome] `include/app_menu.h` ranks 1 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- [src: bui_chrome] `include/chrome_layout.h` ranks 2 by PageRank, 4 importers, 44 symbols: chl_tab_rect: Computes the layout. tab_count >= 1 and 0 <= active < tab_count, else CHL_EINVAL * (out untouched).
- [src: text_shape] `include/webfont.h` ranks 1 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- [src: text_shape] `include/data_url.h` ranks 2 by PageRank, 11 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- Key entities: file:src/css_internal.h, file:src/css.c, file:tests/test_freedom.c, file:src/canvas2d.c, file:gui/bui_chrome.c, file:include/chrome_layout.h, file:src/text_shape.c, file:tests/test_text_shape.c
- Children: c3, c6, c5, c10
- Theme rating = highest child community rating.

## unassigned files (`t3`, theme, rating 0.8)

Theme of 1 communities and 21 files: unassigned files (21 files, rating 0.8).

- [unassigned files] `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- [unassigned files] `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c
- Children: c21
- Theme rating = highest child community rating.

## tools (`t4`, theme, rating 0.3)

Theme of 1 communities and 4 files: tools (4 files, rating 0.3).

- [tools] `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- [tools] `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- Key entities: file:tools/guitime.py, file:tools/guistall.py
- Children: c18
- Theme rating = highest child community rating.

## src: tab_internal (`c1`, community, rating 7.0)

73 files under src (c 47, h 26), mostly utility. Core file include/html_parse.h (PageRank 0.0227, imported by 26 files): hp_script: One executable <script>. Key abstractions: hp_status, hp_config, hp_script, hp_stylesheet, FREEDOM_HTML_PARSE_H, max_bytes. Depends on src: page_view_internal (9), src: canvas2d (8), src: tab_parent (6). Used by src: page_view_internal (11), include: tab (9), src: bui_chrome (4).

- `include/html_parse.h` ranks 1 by PageRank, 26 importers, 26 symbols: hp_script: One executable <script>.
- `include/dom.h` ranks 2 by PageRank, 24 importers, 35 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- `include/js_sandbox.h` ranks 3 by PageRank, 23 importers, 38 symbols: js_limits: Per-evaluation resource limits.
- Hotspot `src/tab_internal.h`: 98 symbols, 101 connections (score 0.42).
- Hotspot `tests/test_js_dom.c`: 300 symbols, 30 connections (score 0.41).
- Dependency cycle: js_dom.h -> js_location.h -> js_dom.h.
- Taint: 4 paths reach this group via input.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:src/tab_internal.h, file:src/js_dom.c, file:src/js_sandbox.c, file:include/js_sandbox.h, file:tests/test_js_sandbox.c, file:tests/test_dom.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 173.

## src: page_view_internal (`c2`, community, rating 6.8)

68 files under src (c 48, h 20), mostly utility. Core file include/css.h (PageRank 0.0358, imported by 42 files): css_style: A resolved presentation. Key abstractions: css_status, css_align, css_display, css_justify, css_font_family, css_text_transform. Depends on src: css_internal (12), src: tab_internal (11), src: text_shape (6). Used by include: tab (14), src: css_internal (14), src: tab_internal (9).

- `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- `include/css_counter.h` ranks 2 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- `include/page_view.h` ranks 3 by PageRank, 17 importers, 113 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- Hotspot `tests/test_css.c`: 375 symbols, 19 connections (score 0.46).
- Hotspot `src/page_view_internal.h`: 194 symbols, 52 connections (score 0.37).
- 16 layer violations, e.g. render_doc.c (presentation) -> data_url.h (data_access).
- Taint: 3 paths reach this group via input.
- Key entities: file:tests/test_css.c, file:tests/test_page_view.c, file:src/page_view_internal.h, file:include/css.h, file:include/page_view.h, file:tests/test_box_tree.c, file:tests/test_flex_layout.c, file:src/freedom.c
- Rating 6.8/10 = 7 x PageRank share 0.98 + 3 x risk 0.00. Internal imports: 116.

## include: tab (`c0`, community, rating 6.4)

87 files under include (c 60, h 27), mostly utility. Core file gui/bui_window.h (PageRank 0.0137, imported by 1 files): ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced). Key abstractions: ui_input_state, ui_image, ui_bg_image, page_live, tab_ctx, browser_window. Depends on src: page_view_internal (14), src: tab_internal (9), include: secure_fetch (8). Used by src: page_view_internal (4), src: tab_internal (3), src: bui_chrome (1).

- `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 65 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- `include/tab.h` ranks 2 by PageRank, 10 importers, 76 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- `include/scroll_req.h` ranks 3 by PageRank, 6 importers, 14 symbols: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- Hotspot `gui/bui_window.h`: 65 symbols, 192 connections (score 0.67).
- Hotspot `include/tab.h`: 76 symbols, 23 connections (score 0.15).
- 1 layer violations, e.g. test_page_load.c (testing) -> page_load.h (presentation).
- Taint: 9 paths reach this group via input.
- Key entities: file:gui/bui_window.h, file:include/tab.h, file:tests/test_frame_host.c, file:include/frame_host.h, file:include/tls_impersonate.h, file:tests/test_page_load.c, file:include/find_text.h, file:include/msg_port.h
- Rating 6.4/10 = 7 x PageRank share 0.91 + 3 x risk 0.00. Internal imports: 94.

## src: css_internal (`c3`, community, rating 5.1)

53 files under src (c 36, h 17), mostly utility. Core file include/css_color.h (PageRank 0.0152, imported by 15 files): cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1). Key abstractions: cc_rgb, cc_status, FREEDOM_CSS_COLOR_H, b, cc_pack, CC_COLOR_CURRENT. Depends on src: page_view_internal (14), src: tab_internal (3), src: text_shape (1). Used by src: page_view_internal (12), include: tab (5), src: canvas2d (5).

- `include/css_color.h` ranks 1 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- `include/css_mq.h` ranks 2 by PageRank, 5 importers, 12 symbols: cmq_container: @container condition s[0,len) (optionally led by a container name) is SURELY true for every container no wider than max_width: it must be a pure width interval (width/inline-size comparisons joined by `and`) true at width...
- `include/css_select.h` ranks 3 by PageRank, 16 importers, 45 symbols: css_attr_match: Sub-selector for :not()/:is()/:where(): a simple compound with only tag/.class/#id/[attr] (no combinators, no pseudo-classes inside * sub-selectors).
- Hotspot `src/css_internal.h`: 196 symbols, 48 connections (score 0.36).
- Hotspot `src/dom.c`: 82 symbols, 16 connections (score 0.14).
- Taint: 2 paths reach this group via input.
- Key entities: file:src/css_internal.h, file:src/css.c, file:src/dom.c, file:src/css_select.c, file:include/css_select.h, file:src/css_box.c, file:src/css_expand_fx.c, file:src/css_mq.c
- Rating 5.1/10 = 7 x PageRank share 0.73 + 3 x risk 0.00. Internal imports: 87.

## include: secure_fetch (`c4`, community, rating 3.1)

38 files under include (c 27, h 11), mostly utility. Core file include/anti_fp.h (PageRank 0.0086, imported by 8 files): fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against... Key abstractions: FREEDOM_ANTI_FP_H, FP_TIMER_RESOLUTION_MS, FP_USER_AGENT, FP_ACCEPT_LANGUAGE, FP_ACCEPT_LANGUAGE_HEADER, FP_ACCEPT_HEADER_NAV. Depends on src: tab_internal (1), src: page_view_internal (1), include: http_cache (1). Used by include: tab (8), src: tab_internal (5), src: page_view_internal (4).

- `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- `include/secure_fetch.h` ranks 2 by PageRank, 8 importers, 50 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- `include/hls.h` ranks 3 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- Hotspot `src/secure_fetch.c`: 84 symbols, 23 connections (score 0.16).
- Hotspot `tests/test_secure_fetch.c`: 64 symbols, 19 connections (score 0.13).
- 1 layer violations, e.g. render_policy.c (presentation) -> data_url.h (data_access).
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:include/secure_fetch.h, file:include/anti_fp.h, file:src/ws_hub.c, file:include/identity.h, file:include/video_controls.h, file:tests/test_hls.c
- Rating 3.1/10 = 7 x PageRank share 0.44 + 3 x risk 0.00. Internal imports: 40.

## include: http_cache (`c8`, community, rating 2.2)

28 files under include (c 19, h 9), mostly utility. Core file include/local_store.h (PageRank 0.0103, imported by 8 files): ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len... Key abstractions: ls_aead, ls_status, FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN. Depends on src: tab_internal (1), src: page_view_internal (1), src: canvas2d (1). Used by include: tab (5), src: page_view_internal (1), include: secure_fetch (1).

- `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `include/zoom.h` ranks 3 by PageRank, 5 importers, 10 symbols: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Hotspot `src/http_cache.c`: 38 symbols, 20 connections (score 0.10).
- Hotspot `gui/ui_render.c`: 29 symbols, 13 connections (score 0.07).
- 4 layer violations, e.g. http_cache.h (presentation) -> local_store.h (data_access).
- Surprising bridge: fuzz_media_probe.c <-> pq_seal.c (9 hops across communities).
- Key entities: file:src/http_cache.c, file:gui/ui_render.c, file:src/local_store.c, file:src/prefs.c, file:include/ui.h, file:include/prefs.h, file:include/http_cache.h, file:tests/test_profile.c
- Rating 2.2/10 = 7 x PageRank share 0.32 + 3 x risk 0.00. Internal imports: 34.

## gui (`c9`, community, rating 2.2)

23 files under gui (c 21, h 2), mostly utility. Core file gui/bui_shared.h (PageRank 0.0167, imported by 21 files). Key abstractions: FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener, ensure_buffer. Depends on include: tab (1).

- `gui/bui_shared.h` ranks 1 by PageRank, 21 importers, 362 symbols.
- `gui/bui_layout.h` ranks 2 by PageRank, 1 importers, 82 symbols: rc_box: One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with its author decoration, painted behind the rows it encloses.
- `gui/browser_ui.c` ranks 3 by PageRank, 0 importers, 46 symbols: now_ms: Owns the window lifecycle: shm buffers, the redraw entry point, the pointer, the seat/registry wiring and the public API (include/ui.h).
- Hotspot `gui/bui_shared.h`: 362 symbols, 23 connections (score 0.46).
- Hotspot `gui/bui_layout.h`: 82 symbols, 3 connections (score 0.10).
- Dataflow: 48 INFERRED issues (first: DEAD_STORE in reconcile_boxes_below).
- Key entities: file:gui/bui_shared.h, file:gui/bui_layout.h, file:gui/bui_load.c, file:gui/bui_fetch.c, file:gui/bui_paint.c, file:gui/browser_ui.c, file:gui/bui_nav.c, file:gui/bui_items.c
- Rating 2.2/10 = 7 x PageRank share 0.32 + 3 x risk 0.00. Internal imports: 22.

## src: canvas2d (`c6`, community, rating 2.1)

28 files under src (c 20, h 8), mostly utility. Core file include/freedom_config.h (PageRank 0.0069, imported by 15 files). Key abstractions: FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS, FC_GUI_STALL_LOG_MS. Depends on src: css_internal (5), src: tab_internal (4), src: page_view_internal (3). Used by src: tab_internal (8), src: page_view_internal (4), include: tab (3).

- `include/freedom_config.h` ranks 1 by PageRank, 15 importers, 50 symbols.
- `include/image_decode.h` ranks 2 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- `include/svg_render.h` ranks 3 by PageRank, 7 importers, 19 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- Hotspot `tests/test_freedom.c`: 121 symbols, 12 connections (score 0.17).
- Hotspot `src/canvas2d.c`: 80 symbols, 12 connections (score 0.12).
- 1 layer violations, e.g. test_svg_render.c (testing) -> svg_render.h (presentation).
- Key entities: file:tests/test_freedom.c, file:src/canvas2d.c, file:include/freedom_config.h, file:include/canvas2d.h, file:src/svg_render.c, file:src/js_canvas.c, file:tests/test_image_decode.c, file:src/image_decode.c
- Rating 2.1/10 = 7 x PageRank share 0.29 + 3 x risk 0.00. Internal imports: 34.

## src: bui_chrome (`c5`, community, rating 1.9)

29 files under src (c 22, h 7), mostly utility. Core file include/app_menu.h (PageRank 0.0038, imported by 5 files): am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel... Key abstractions: am_action, am_part, am_item, am_rect, am_layout, FREEDOM_APP_MENU_H. Depends on src: tab_internal (4), include: tab (1), src: page_view_internal (1). Used by include: tab (4), src: page_view_internal (3), src: tab_internal (2).

- `include/app_menu.h` ranks 1 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- `include/chrome_layout.h` ranks 2 by PageRank, 4 importers, 44 symbols: chl_tab_rect: Computes the layout. tab_count >= 1 and 0 <= active < tab_count, else CHL_EINVAL * (out untouched).
- `include/link_nav.h` ranks 3 by PageRank, 9 importers, 11 symbols: ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for * agent-friendly structured output.
- Hotspot `gui/bui_chrome.c`: 71 symbols, 5 connections (score 0.09).
- Hotspot `gui/browser_ui_internal.h`: 28 symbols, 18 connections (score 0.09).
- 1 layer violations, e.g. test_chrome_layout.c (testing) -> chrome_layout.h (presentation).
- Key entities: file:gui/bui_chrome.c, file:include/chrome_layout.h, file:gui/browser_ui_internal.h, file:include/prefetch.h, file:src/prefetch.c, file:include/app_menu.h, file:tests/test_prefetch.c, file:src/import_map.c
- Rating 1.9/10 = 7 x PageRank share 0.27 + 3 x risk 0.00. Internal imports: 29.

## src: tab_parent (`c7`, community, rating 1.8)

28 files under src (c 20, h 8), mostly utility. Core file include/gl_wire.h (PageRank 0.0053, imported by 10 files): glw_reply: or GLW_ERR_SIZE on allocation failure. Key abstractions: glw_status, glw_op, glw_ukind, glw_cmd, glw_hdr, glw_reply. Depends on src: tab_internal (4), src: page_view_internal (2). Used by src: tab_internal (6), include: tab (4), src: page_view_internal (2).

- `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- `include/media_frames.h` ranks 2 by PageRank, 9 importers, 20 symbols: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md).
- `include/os_sandbox.h` ranks 3 by PageRank, 6 importers, 15 symbols: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0, OS_ERR_UNSUPPORTED, /* not Linux/x86_64, or seccomp-bpf / Landlock / namespaces unavailable OS_ERR_PRCTL,       /* prctl(NO_NEW_PRIVS) or...
- Hotspot `src/os_sandbox.c`: 49 symbols, 18 connections (score 0.11).
- Hotspot `tests/test_os_sandbox.c`: 24 symbols, 23 connections (score 0.10).
- 1 layer violations, e.g. test_renderer.c (testing) -> renderer.h (presentation).
- Key entities: file:src/tab_parent.c, file:src/tab.c, file:src/os_sandbox.c, file:include/gl_wire.h, file:src/tab_child.c, file:tests/test_os_sandbox.c, file:src/gpu_exec.c, file:src/media_decoder.c
- Rating 1.8/10 = 7 x PageRank share 0.25 + 3 x risk 0.00. Internal imports: 32.

## src: text_shape (`c10`, community, rating 1.1)

17 files under src (c 13, h 4), mostly utility. Core file include/webfont.h (PageRank 0.0046, imported by 13 files): wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names. Key abstractions: wf_ref, wf_list, FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX. Depends on src: page_view_internal (3), include: tab (1), src: tab_internal (1). Used by src: page_view_internal (6), include: tab (4), src: tab_internal (1).

- `include/webfont.h` ranks 1 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- `include/data_url.h` ranks 2 by PageRank, 11 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- `include/text_shape.h` ranks 3 by PageRank, 8 importers, 25 symbols: tsh_font: Font selector: a css_font_family bucket (CSS_FF_*) plus weight/slant flags.
- Hotspot `src/text_shape.c`: 82 symbols, 16 connections (score 0.14).
- Hotspot `tests/test_text_shape.c`: 30 symbols, 15 connections (score 0.08).
- Key entities: file:src/text_shape.c, file:tests/test_text_shape.c, file:include/text_shape.h, file:include/webfont.h, file:tests/test_data_url.c, file:tests/test_webfont_load.c, file:src/webfont.c, file:src/webfont_load.c
- Rating 1.1/10 = 7 x PageRank share 0.16 + 3 x risk 0.00. Internal imports: 22.

## unassigned files (`c21`, community, rating 0.8)

21 files under tools (py 12, sh 5, c 4), mostly utility. Core file app.py (PageRank 0.0009, imported by 0 files): Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode. Key abstractions: read_fuzz_stats, list_unique_crashes, run_freedom_headless, take_double, check_text, check_rect.

- `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- `docker_run.sh` ranks 3 by PageRank, 0 importers, 0 symbols: Thin wrapper.
- Hotspot `tests/test_site_panel.c`: 13 symbols, 7 connections (score 0.04).
- Hotspot `tools/pngdiff.c`: 14 symbols, 6 connections (score 0.03).
- Taint: 2 paths reach this group via subprocess.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c, file:tools/ffgeom.py, file:tools/gen_psl.c, file:tools/fbench.py, file:tools/mutate.py, file:tools/snapshot.py, file:tools/csplit.py
- Rating 0.8/10 = 7 x PageRank share 0.12 + 3 x risk 0.00. Internal imports: 0.

## include: browser (`c11`, community, rating 0.7)

11 files under include (c 8, h 3), mostly presentation. Core file include/about_page.h (PageRank 0.0032, imported by 5 files): ab_query_len: Classifies url (case-insensitive name). Key abstractions: ab_page, FREEDOM_ABOUT_PAGE_H, ab_query_len, ab_canonical, stp_cat, stp_theme. Depends on src: page_view_internal (1), include: secure_fetch (1). Used by include: tab (3).

- `include/about_page.h` ranks 1 by PageRank, 5 importers, 4 symbols: ab_query_len: Classifies url (case-insensitive name).
- `include/settings_page.h` ranks 2 by PageRank, 4 importers, 15 symbols: stp_state: typedef enum stp_cat { STP_CAT_GENERAL = 0, STP_CAT_PRIVACY, STP_CAT_NETWORK, STP_CAT_IDENTITY, STP_CAT_ABOUT, STP_CAT_COUNT } stp_cat; typedef enum stp_theme { STP_THEME_LIGHT = 0, STP_THEME_DARK, STP_THEME_SEPIA }...
- `include/browser.h` ranks 3 by PageRank, 4 importers, 28 symbols: browser_closed: Transient status line (a toast, e.g. "blocked: insecure http link"). msg is copied (truncated to fit) and shown until now_ms reaches the expiry (now_ms + BROWSER_STATUS_DURATION_MS).
- Hotspot `src/browser.c`: 51 symbols, 9 connections (score 0.08).
- Hotspot `tests/test_browser.c`: 28 symbols, 11 connections (score 0.06).
- 2 layer violations, e.g. test_about_page.c (testing) -> about_page.h (presentation).
- Key entities: file:src/browser.c, file:include/browser.h, file:src/settings_page.c, file:tests/test_browser.c, file:include/settings_page.h, file:tests/test_settings_page.c, file:fuzz/fuzz_browser.c, file:include/about_page.h
- Rating 0.7/10 = 7 x PageRank share 0.10 + 3 x risk 0.00. Internal imports: 10.

## src: frame_host (`c12`, community, rating 0.6)

9 files under src (c 7, h 2), mostly utility. Core file include/frame_broker.h (PageRank 0.0043, imported by 7 files): fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL. Key abstractions: fbk_rel, fbk_verdict, fbk_frame, fbk_table, FREEDOM_FRAME_BROKER_H, FBK_MAX_FRAMES. Depends on include: tab (1), src: tab_internal (1). Used by include: tab (2).

- `include/frame_broker.h` ranks 1 by PageRank, 7 importers, 22 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- `include/popup_link.h` ranks 2 by PageRank, 4 importers, 16 symbols: pl_note: #define PL_MAX_LINKS 32 #define PL_MAX_TOKEN 65535 #define PL_REL_MAX   8      /* "w65535" + NUL typedef struct pl_link_entry { uint32_t opener;   /* 0 = unused slot uint32_t popup; int      token; } pl_link_entry; typedef...
- `fuzz/fuzz_frame_broker.c` ranks 3 by PageRank, 0 importers, 0 symbols.
- Hotspot `src/frame_host.c`: 48 symbols, 11 connections (score 0.09).
- Hotspot `include/frame_broker.h`: 22 symbols, 8 connections (score 0.05).
- Key entities: file:src/frame_host.c, file:include/frame_broker.h, file:include/popup_link.h, file:tests/test_frame_broker.c, file:src/frame_broker.c, file:tests/test_popup_link.c, file:src/popup_link.c, file:fuzz/fuzz_popup_link.c
- Rating 0.6/10 = 7 x PageRank share 0.08 + 3 x risk 0.00. Internal imports: 9.

## include: download (`c13`, community, rating 0.5)

8 files under include (c 6, h 2), mostly utility. Core file include/pdf_export.h (PageRank 0.0037, imported by 5 files): pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row. Key abstractions: pe_status, FREEDOM_PDF_EXPORT_H, PE_NAME_MAX, PE_EXT, PE_EXT_PNG, PE_FALLBACK_NAME. Used by include: tab (2).

- `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- `include/download.h` ranks 2 by PageRank, 4 importers, 9 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `fuzz/fuzz_download.c` ranks 3 by PageRank, 0 importers, 1 symbols.
- Hotspot `tests/test_pdf_export.c`: 30 symbols, 8 connections (score 0.06).
- Hotspot `tests/test_download.c`: 21 symbols, 8 connections (score 0.05).
- Key entities: file:tests/test_pdf_export.c, file:tests/test_download.c, file:src/download.c, file:include/pdf_export.h, file:include/download.h, file:src/pdf_export.c, file:fuzz/fuzz_pdf_export.c, file:fuzz/fuzz_download.c
- Rating 0.5/10 = 7 x PageRank share 0.08 + 3 x risk 0.00. Internal imports: 7.

## include: fb_cmdline (`c14`, community, rating 0.4)

7 files under include (c 5, h 2), mostly utility. Core file include/fb_panes.h (PageRank 0.0029, imported by 6 files): fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties... Key abstractions: fbp_tab, FREEDOM_FB_PANES_H, FBP_SELECTOR_MAX, FBP_EXPR_MAX, fbp_tab_label, fbp_tab_from_name. Depends on src: tab_internal (2). Used by include: tab (2), src: tab_internal (2), src: page_view_internal (1).

- `include/fb_panes.h` ranks 1 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- `include/fb_cmdline.h` ranks 2 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- `fuzz/fuzz_fb_cmdline.c` ranks 3 by PageRank, 0 importers, 1 symbols: LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h> include "fb_cmdline.h"
- Hotspot `src/fb_cmdline.c`: 13 symbols, 9 connections (score 0.04).
- Hotspot `tests/test_fb_cmdline.c`: 7 symbols, 10 connections (score 0.04).
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in LLVMFuzzerTestOneInput).
- Key entities: file:include/fb_cmdline.h, file:include/fb_panes.h, file:tests/test_fb_panes.c, file:src/fb_cmdline.c, file:src/fb_panes.c, file:tests/test_fb_cmdline.c, file:fuzz/fuzz_fb_cmdline.c, sym:src/fb_panes.c::fbp_expr@186
- Rating 0.4/10 = 7 x PageRank share 0.06 + 3 x risk 0.00. Internal imports: 6.

## include: pres_hints (`c15`, community, rating 0.4)

7 files under include (c 5, h 2), mostly presentation. Core file include/table_layout.h (PageRank 0.0029, imported by 4 files): table_layout (tl_) -- used column widths of a table (automatic table layout). Key abstractions: tl_cell, FREEDOM_TABLE_LAYOUT_H, TL_MAX_COLS, TL_WIDTH_MAX, TL_PER_MILLE, col. Depends on src: page_view_internal (1), src: css_internal (1). Used by include: tab (1), src: page_view_internal (1).

- `include/table_layout.h` ranks 1 by PageRank, 4 importers, 8 symbols: table_layout (tl_) -- used column widths of a table (automatic table layout).
- `include/pres_hints.h` ranks 2 by PageRank, 4 importers, 10 symbols: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- `fuzz/fuzz_table_layout.c` ranks 3 by PageRank, 0 importers, 3 symbols: libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md).
- Hotspot `tests/test_pres_hints.c`: 14 symbols, 8 connections (score 0.04).
- Hotspot `tests/test_table_layout.c`: 14 symbols, 8 connections (score 0.04).
- 1 layer violations, e.g. test_table_layout.c (testing) -> table_layout.h (presentation).
- Key entities: file:tests/test_table_layout.c, file:tests/test_pres_hints.c, file:include/pres_hints.h, file:src/pres_hints.c, file:include/table_layout.h, file:src/table_layout.c, file:fuzz/fuzz_table_layout.c, sym:src/pres_hints.c::PH_PER_MILLE_MAX@8
- Rating 0.4/10 = 7 x PageRank share 0.06 + 3 x risk 0.00. Internal imports: 6.

## src: page_view (`c16`, community, rating 0.3)

5 files under src (c 4, h 1), mostly utility. Core file include/style_set.h (PageRank 0.0035, imported by 4 files): Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER Key abstractions: FREEDOM_STYLE_SET_H, sts_keep_mask, lower_ascii, oracle_layer, LLVMFuzzerTestOneInput, round_pct. Depends on src: page_view_internal (1).

- `include/style_set.h` ranks 1 by PageRank, 4 importers, 2 symbols: Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER
- `fuzz/fuzz_style_set.c` ranks 2 by PageRank, 0 importers, 3 symbols: libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md).
- `src/page_view.c` ranks 3 by PageRank, 0 importers, 108 symbols: round_pct: Rounds a font-size percent to int, clamped to the same window one declaration gets.
- Hotspot `src/page_view.c`: 108 symbols, 4 connections (score 0.13).
- Hotspot `tests/test_style_set.c`: 6 symbols, 9 connections (score 0.03).
- Surprising bridge: fuzz_media_probe.c <-> fuzz_style_set.c (9 hops across communities).
- Key entities: file:src/page_view.c, file:tests/test_style_set.c, file:src/style_set.c, file:include/style_set.h, file:fuzz/fuzz_style_set.c, sym:src/page_view.c::_POSIX_C_SOURCE@7, sym:src/page_view.c::annotate_replaced_run@1488, sym:src/page_view.c::append_hidden_controls@1727
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 4.

## include: media_probe (`c17`, community, rating 0.3)

4 files under include (c 3, h 1), mostly utility. Core file include/media_probe.h (PageRank 0.0033, imported by 4 files). Key abstractions: mpr_container, mpr_info, mpr_status, FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES. Used by src: tab_internal (1).

- `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- `src/media_probe.c` ranks 3 by PageRank, 0 importers, 15 symbols: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double d) { if (isfinite(d) && d > 0.0 && d <= MPR_MAX_DURATION_S) o->duration_s = d; } static void set_dims(mpr_info...
- Hotspot `tests/test_media_probe.c`: 9 symbols, 8 connections (score 0.03).
- Hotspot `src/media_probe.c`: 15 symbols, 4 connections (score 0.03).
- Surprising bridge: fuzz_media_probe.c <-> fuzz_style_set.c (9 hops across communities).
- Key entities: file:src/media_probe.c, file:tests/test_media_probe.c, file:include/media_probe.h, file:fuzz/fuzz_media_probe.c, sym:src/media_probe.c::be32@9, sym:src/media_probe.c::be64@12, sym:src/media_probe.c::boxes@13, sym:src/media_probe.c::ebml_float@107
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 3.

## tools (`c18`, community, rating 0.3)

4 files under tools (py 4), mostly utility. Core file tools/guitime.py (PageRank 0.0031, imported by 3 files): guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". Key abstractions: start_display, one_run, main, phase_ms, one_page, main.

- `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- `tools/guishot.py` ranks 3 by PageRank, 0 importers, 2 symbols: guishot -- a picture of the REAL Freedom window for the README.
- Hotspot `tools/guitime.py`: 3 symbols, 11 connections (score 0.04).
- Hotspot `tools/guistall.py`: 5 symbols, 10 connections (score 0.04).
- Key entities: file:tools/guitime.py, file:tools/guistall.py, file:tools/guishot.py, file:tools/guiscroll.py, sym:tools/guiscroll.py::one_page@48, sym:tools/guiscroll.py::main@95, sym:tools/guistall.py::main@95, sym:tools/guitime.py::main@96
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 3.

## include: sha2 (`c19`, community, rating 0.2)

3 files under include (c 2, h 1), mostly utility. Core file include/sha2.h (PageRank 0.0025, imported by 3 files): sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free. Key abstractions: sha_alg, FREEDOM_SHA2_H, SHA_MAX_DIGEST, sha_digest_len, sha_alg_from_name, sha_digest. Used by src: tab_internal (1).

- `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `tests/test_sha2.c` ranks 3 by PageRank, 0 importers, 7 symbols: test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors).
- Hotspot `tests/test_sha2.c`: 7 symbols, 10 connections (score 0.04).
- Hotspot `src/sha2.c`: 15 symbols, 3 connections (score 0.03).
- Key entities: file:src/sha2.c, file:include/sha2.h, file:tests/test_sha2.c, sym:src/sha2.c::ROL32@9, sym:src/sha2.c::ROR32@8, sym:src/sha2.c::ROR64@10, sym:src/sha2.c::be32@40, sym:src/sha2.c::be64@43
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 2.

## include: subreq_batch (`c20`, community, rating 0.2)

3 files under include (c 2, h 1), mostly utility. Core file include/subreq_batch.h (PageRank 0.0025, imported by 3 files): sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by... Key abstractions: sqb_req, sqb_res, SUBREQ_BATCH_H, SQB_MAX_JOBS, ok, sqb. Used by src: tab_internal (1).

- `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by...
- `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- `tests/test_subreq_batch.c` ranks 3 by PageRank, 0 importers, 13 symbols: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Hotspot `tests/test_subreq_batch.c`: 13 symbols, 12 connections (score 0.05).
- Hotspot `src/subreq_batch.c`: 20 symbols, 7 connections (score 0.04).
- Key entities: file:src/subreq_batch.c, file:include/subreq_batch.h, file:tests/test_subreq_batch.c, sym:src/subreq_batch.c::_GNU_SOURCE@2, sym:src/subreq_batch.c::all_done_locked@164, sym:src/subreq_batch.c::batch_destroy@58, sym:src/subreq_batch.c::dup_n@37, sym:src/subreq_batch.c::job_free@51
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 2.
