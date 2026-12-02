# GraphRAG Community Reports

Entities: 10652 | Relationships: 19201 | Communities: 22 | Themes: 6 | Text units: 10040

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

485 files in 22 communities and 6 themes. Highest-impact communities: src: css (7.0), src: tab (6.6), include: browser_ui (5.5). God nodes: gui/browser_ui.c, include/css.h, src/tab.c, src/page_view.c, src/css.c.

- [src: css] rating 7.0: `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- [src: tab] rating 6.6: `include/html_parse.h` ranks 1 by PageRank, 26 importers, 25 symbols: hp_script: One executable <script>.
- [include: browser_ui] rating 5.5: `include/webfont.h` ranks 1 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- [include: page_view] rating 4.1: `include/page_view.h` ranks 1 by PageRank, 17 importers, 113 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- [include: bui_chrome] rating 2.7: `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- [include: http_cache] rating 2.5: `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [src: page_view] rating 2.2: `include/freedom_config.h` ranks 1 by PageRank, 14 importers, 43 symbols.
- [include: secure_fetch] rating 2.2: `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- Key entities: file:tests/test_css.c, file:src/css.c, file:tests/test_js_dom.c, file:src/tab.c, file:gui/browser_ui.c, file:src/text_shape.c
- Children: t0, t1, t2, t3, t4, t5
- Root rating = highest community rating.

## src: css + include: bui_chrome +4 (`t1`, theme, rating 7.0)

Theme of 6 communities and 149 files: src: css (60 files, rating 7.0); include: bui_chrome (35 files, rating 2.7); src: page_view (28 files, rating 2.2); src: media_decoder (15 files, rating 1.1); include: css_counter (4 files, rating 0.7); include: pres_hints (7 files, rating 0.5).

- [src: css] `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- [src: css] `include/css_color.h` ranks 2 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [include: bui_chrome] `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- [include: bui_chrome] `include/request_policy.h` ranks 2 by PageRank, 10 importers, 11 symbols: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).
- [src: page_view] `include/freedom_config.h` ranks 1 by PageRank, 14 importers, 43 symbols.
- [src: page_view] `include/image_decode.h` ranks 2 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- [src: media_decoder] `include/media_frames.h` ranks 1 by PageRank, 9 importers, 20 symbols: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md).
- [src: media_decoder] `include/css_import.h` ranks 2 by PageRank, 6 importers, 17 symbols: ci_scan: Reads the leading @import rules of css[0,len) into out (at most cap).
- Key entities: file:tests/test_css.c, file:src/css.c, file:gui/bui_chrome.c, file:include/chrome_layout.h, file:src/page_view.c, file:tests/test_freedom.c, file:tests/test_tab.c, file:src/media_decoder.c
- Children: c2, c4, c5, c9, c15, c14
- Theme rating = highest child community rating.

## src: tab + include: media_probe +3 (`t2`, theme, rating 6.6)

Theme of 5 communities and 76 files: src: tab (62 files, rating 6.6); include: media_probe (4 files, rating 0.3); include: scroll_req (4 files, rating 0.3); include: sha2 (3 files, rating 0.2); include: subreq_batch (3 files, rating 0.2).

- [src: tab] `include/html_parse.h` ranks 1 by PageRank, 26 importers, 25 symbols: hp_script: One executable <script>.
- [src: tab] `include/dom.h` ranks 2 by PageRank, 24 importers, 34 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- [include: media_probe] `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- [include: media_probe] `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- [include: scroll_req] `include/scroll_req.h` ranks 1 by PageRank, 6 importers, 14 symbols: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- [include: scroll_req] `fuzz/fuzz_scroll_req.c` ranks 2 by PageRank, 0 importers, 1 symbols: fuzz_scroll_req -- spec/scroll_req.md: a hostile wire record either decodes to an
- [include: sha2] `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- [include: sha2] `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- Key entities: file:tests/test_js_dom.c, file:src/tab.c, file:src/media_probe.c, file:tests/test_media_probe.c, file:include/scroll_req.h, file:tests/test_scroll_req.c, file:src/sha2.c, file:include/sha2.h
- Children: c1, c16, c17, c18, c19
- Theme rating = highest child community rating.

## include: browser_ui + include: page_view +4 (`t0`, theme, rating 5.5)

Theme of 6 communities and 161 files: include: browser_ui (77 files, rating 5.5); include: page_view (52 files, rating 4.1); src: frame_host (9 files, rating 0.6); include: download (8 files, rating 0.6); include: prefetch (8 files, rating 0.6); include: fb_cmdline (7 files, rating 0.5).

- [include: browser_ui] `include/webfont.h` ranks 1 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- [include: browser_ui] `include/data_url.h` ranks 2 by PageRank, 10 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- [include: page_view] `include/page_view.h` ranks 1 by PageRank, 17 importers, 113 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- [include: page_view] `include/flex_layout.h` ranks 2 by PageRank, 13 importers, 47 symbols: fx_item: Upper bound on items per flex line / grid columns.
- [src: frame_host] `include/frame_broker.h` ranks 1 by PageRank, 7 importers, 18 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- [src: frame_host] `include/popup_link.h` ranks 2 by PageRank, 4 importers, 16 symbols: pl_note: #define PL_MAX_LINKS 32 #define PL_MAX_TOKEN 65535 #define PL_REL_MAX   8      /* "w65535" + NUL typedef struct pl_link_entry { uint32_t opener;   /* 0 = unused slot uint32_t popup; int      token; } pl_link_entry; typedef...
- [include: download] `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- [include: download] `include/download.h` ranks 2 by PageRank, 4 importers, 9 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- Key entities: file:gui/browser_ui.c, file:src/text_shape.c, file:tests/test_page_view.c, file:include/page_view.h, file:src/frame_host.c, file:include/frame_broker.h, file:tests/test_pdf_export.c, file:tests/test_download.c
- Children: c0, c3, c10, c11, c12, c13
- Theme rating = highest child community rating.

## include: http_cache + include: secure_fetch +1 (`t3`, theme, rating 2.5)

Theme of 3 communities and 76 files: include: http_cache (28 files, rating 2.5); include: secure_fetch (24 files, rating 2.2); include: browser (24 files, rating 1.8).

- [include: http_cache] `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [include: http_cache] `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- [include: secure_fetch] `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- [include: secure_fetch] `include/secure_fetch.h` ranks 2 by PageRank, 8 importers, 48 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [include: browser] `include/hostblock.h` ranks 1 by PageRank, 5 importers, 10 symbols: hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) } hb_decision; typedef enum hb_status { HB_OK = 0, HB_ERR_NULL_ARG,  /* set or...
- [include: browser] `include/about_page.h` ranks 2 by PageRank, 5 importers, 4 symbols: ab_query_len: Classifies url (case-insensitive name).
- Key entities: file:src/http_cache.c, file:gui/ui_render.c, file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:src/browser.c, file:src/os_sandbox.c
- Children: c6, c8, c7
- Theme rating = highest child community rating.

## unassigned files (`t4`, theme, rating 0.9)

Theme of 1 communities and 20 files: unassigned files (20 files, rating 0.9).

- [unassigned files] `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- [unassigned files] `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c
- Children: c21
- Theme rating = highest child community rating.

## tools (`t5`, theme, rating 0.2)

Theme of 1 communities and 3 files: tools (3 files, rating 0.2).

- [tools] `tools/guitime.py` ranks 1 by PageRank, 2 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- [tools] `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- Key entities: file:tools/guitime.py, file:tools/guishot.py
- Children: c20
- Theme rating = highest child community rating.

## src: css (`c2`, community, rating 7.0)

60 files under src (c 41, h 19), mostly utility. Core file include/css.h (PageRank 0.0390, imported by 42 files): css_style: A resolved presentation. Key abstractions: css_status, css_align, css_display, css_justify, css_font_family, css_text_transform. Depends on include: page_view (5), include: browser_ui (3), src: tab (3). Used by include: browser_ui (10), src: page_view (10), include: page_view (9).

- `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- `include/css_color.h` ranks 2 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- `include/css_mq.h` ranks 3 by PageRank, 5 importers, 12 symbols: cmq_container: @container condition s[0,len) (optionally led by a container name) is SURELY true for every container no wider than max_width: it must be a pure width interval (width/inline-size comparisons joined by `and`) true at width...
- Hotspot `src/css.c`: 276 symbols, 42 connections (score 0.27).
- Hotspot `tests/test_css.c`: 374 symbols, 19 connections (score 0.24).
- 1 layer violations, e.g. test_css.c (testing) -> flex_layout.h (presentation).
- Dataflow: 5 INFERRED issues (first: DEAD_STORE in layout_grid).
- Key entities: file:tests/test_css.c, file:src/css.c, file:include/css.h, file:src/canvas2d.c, file:src/dom.c, file:src/css_select.c, file:include/css_select.h, file:src/css_box.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 116.

## src: tab (`c1`, community, rating 6.6)

62 files under src (c 40, h 22), mostly utility. Core file include/html_parse.h (PageRank 0.0251, imported by 26 files): hp_script: One executable <script>. Key abstractions: hp_status, hp_config, hp_script, hp_stylesheet, FREEDOM_HTML_PARSE_H, max_bytes. Depends on src: page_view (7), src: css (5), include: page_view (4). Used by include: page_view (12), include: browser_ui (7), src: page_view (6).

- `include/html_parse.h` ranks 1 by PageRank, 26 importers, 25 symbols: hp_script: One executable <script>.
- `include/dom.h` ranks 2 by PageRank, 24 importers, 34 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- `include/js_sandbox.h` ranks 3 by PageRank, 23 importers, 37 symbols: js_limits: Per-evaluation resource limits.
- Hotspot `src/tab.c`: 233 symbols, 96 connections (score 0.42).
- Hotspot `tests/test_js_dom.c`: 283 symbols, 30 connections (score 0.23).
- Dependency cycle: js_dom.h -> js_location.h -> js_dom.h.
- Key entities: file:tests/test_js_dom.c, file:src/tab.c, file:src/js_dom.c, file:src/js_sandbox.c, file:include/js_sandbox.h, file:tests/test_url.c, file:tests/test_js_sandbox.c, file:include/dom.h
- Rating 6.6/10 = 7 x PageRank share 0.95 + 3 x risk 0.00. Internal imports: 155.

## include: browser_ui (`c0`, community, rating 5.5)

77 files under include (c 56, h 21), mostly utility. Core file include/webfont.h (PageRank 0.0052, imported by 13 files): wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names. Key abstractions: wf_ref, wf_list, FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX. Depends on include: page_view (12), src: css (10), src: tab (7). Used by include: page_view (5), src: css (3), src: tab (1).

- `include/webfont.h` ranks 1 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- `include/data_url.h` ranks 2 by PageRank, 10 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- `include/box_blur.h` ranks 3 by PageRank, 4 importers, 5 symbols: Gaussian blur of an 8-bit alpha mask by three box passes per axis (spec/box_blur.md).
- Hotspot `gui/browser_ui.c`: 834 symbols, 187 connections (score 1.00).
- Hotspot `src/text_shape.c`: 75 symbols, 16 connections (score 0.09).
- 2 layer violations, e.g. browser_ui.c (presentation) -> data_url.h (data_access).
- Dataflow: 43 INFERRED issues (first: UNCHECKED_ALLOC in gui_sub_perform).
- Key entities: file:gui/browser_ui.c, file:src/text_shape.c, file:tests/test_interp.c, file:tests/test_text_shape.c, file:include/text_shape.h, file:include/webfont.h, file:tests/test_data_url.c, file:include/interp.h
- Rating 5.5/10 = 7 x PageRank share 0.78 + 3 x risk 0.00. Internal imports: 85.

## include: page_view (`c3`, community, rating 4.1)

52 files under include (c 35, h 17), mostly utility. Core file include/page_view.h (PageRank 0.0088, imported by 17 files): pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for... Key abstractions: pv_status, pv_kind, pv_input_type, pv_form_method, pv_run, pv_box_def. Depends on src: tab (12), src: css (9), include: browser_ui (5). Used by include: browser_ui (12), src: page_view (6), src: css (5).

- `include/page_view.h` ranks 1 by PageRank, 17 importers, 113 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- `include/flex_layout.h` ranks 2 by PageRank, 13 importers, 47 symbols: fx_item: Upper bound on items per flex line / grid columns.
- `include/render_policy.h` ranks 3 by PageRank, 9 importers, 9 symbols: rdp_caps: Render capabilities for a page.
- Hotspot `src/freedom.c`: 50 symbols, 64 connections (score 0.23).
- Hotspot `tests/test_page_view.c`: 244 symbols, 26 connections (score 0.20).
- 14 layer violations, e.g. render_doc.c (presentation) -> data_url.h (data_access).
- Key entities: file:tests/test_page_view.c, file:include/page_view.h, file:tests/test_box_tree.c, file:tests/test_flex_layout.c, file:include/tab.h, file:src/freedom.c, file:include/flex_layout.h, file:tests/test_box_style.c
- Rating 4.1/10 = 7 x PageRank share 0.59 + 3 x risk 0.00. Internal imports: 80.

## include: bui_chrome (`c4`, community, rating 2.7)

35 files under include (c 26, h 9), mostly utility. Core file include/hls.h (PageRank 0.0067, imported by 6 files): hls_segment: or variant info. Key abstractions: hls_status, hls_segment, hls_variant, hls_playlist, FREEDOM_HLS_H, hls_select_variant. Depends on src: css (3), src: tab (2), include: page_view (2). Used by include: browser_ui (6), include: page_view (3), src: tab (2).

- `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- `include/request_policy.h` ranks 2 by PageRank, 10 importers, 11 symbols: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).
- `include/app_menu.h` ranks 3 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- Hotspot `gui/browser_ui_internal.h`: 28 symbols, 18 connections (score 0.07).
- Hotspot `gui/bui_chrome.c`: 71 symbols, 5 connections (score 0.05).
- 2 layer violations, e.g. render_policy.c (presentation) -> data_url.h (data_access).
- Key entities: file:gui/bui_chrome.c, file:include/chrome_layout.h, file:gui/browser_ui_internal.h, file:include/app_menu.h, file:include/video_controls.h, file:tests/test_hls.c, file:src/chrome_layout.c, file:src/hls.c
- Rating 2.7/10 = 7 x PageRank share 0.38 + 3 x risk 0.00. Internal imports: 36.

## include: http_cache (`c6`, community, rating 2.5)

28 files under include (c 19, h 9), mostly utility. Core file include/local_store.h (PageRank 0.0124, imported by 8 files): ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len... Key abstractions: ls_aead, ls_status, FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN. Depends on src: tab (1), src: page_view (1), include: browser (1). Used by include: browser_ui (5), include: page_view (1), include: secure_fetch (1).

- `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `include/zoom.h` ranks 3 by PageRank, 5 importers, 10 symbols: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Hotspot `src/http_cache.c`: 38 symbols, 20 connections (score 0.08).
- Hotspot `tests/test_profile.c`: 17 symbols, 16 connections (score 0.06).
- 4 layer violations, e.g. http_cache.h (presentation) -> local_store.h (data_access).
- Surprising bridge: fuzz_media_probe.c <-> pq_seal.c (9 hops across communities).
- Key entities: file:src/http_cache.c, file:gui/ui_render.c, file:src/local_store.c, file:src/prefs.c, file:include/ui.h, file:include/prefs.h, file:include/http_cache.h, file:tests/test_profile.c
- Rating 2.5/10 = 7 x PageRank share 0.35 + 3 x risk 0.00. Internal imports: 34.

## src: page_view (`c5`, community, rating 2.2)

28 files under src (c 20, h 8), mostly utility. Core file include/freedom_config.h (PageRank 0.0076, imported by 14 files). Key abstractions: FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS, FC_SMOOTH_SCROLL_ANCHOR_MS. Depends on src: css (10), src: tab (6), include: page_view (6). Used by src: tab (7), include: browser_ui (3), src: css (1).

- `include/freedom_config.h` ranks 1 by PageRank, 14 importers, 43 symbols.
- `include/image_decode.h` ranks 2 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- `include/svg_render.h` ranks 3 by PageRank, 7 importers, 19 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- Hotspot `src/page_view.c`: 297 symbols, 44 connections (score 0.28).
- Hotspot `tests/test_freedom.c`: 121 symbols, 12 connections (score 0.10).
- 1 layer violations, e.g. test_svg_render.c (testing) -> svg_render.h (presentation).
- Key entities: file:src/page_view.c, file:tests/test_freedom.c, file:include/canvas2d.h, file:include/freedom_config.h, file:src/js_canvas.c, file:tests/test_image_decode.c, file:src/svg_render.c, file:src/image_decode.c
- Rating 2.2/10 = 7 x PageRank share 0.32 + 3 x risk 0.00. Internal imports: 36.

## include: secure_fetch (`c8`, community, rating 2.2)

24 files under tests (c 17, h 7), mostly utility. Core file include/anti_fp.h (PageRank 0.0100, imported by 8 files): fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against... Key abstractions: FREEDOM_ANTI_FP_H, FP_TIMER_RESOLUTION_MS, FP_USER_AGENT, FP_ACCEPT_LANGUAGE, FP_ACCEPT_LANGUAGE_HEADER, FP_ACCEPT_HEADER_NAV. Depends on src: tab (1), include: bui_chrome (1), include: http_cache (1). Used by include: browser_ui (5), src: tab (4), include: page_view (2).

- `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- `include/secure_fetch.h` ranks 2 by PageRank, 8 importers, 48 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- `include/identity.h` ranks 3 by PageRank, 7 importers, 22 symbols: idn_defaults: typedef struct idn_config { char   user_agent[IDN_UA_MAX];  /* "" = FP_USER_AGENT char   languages[IDN_LANG_MAX]; /* "" = the anti_fp default; comma-separated tags int    geo_mode;                /* idn_geo_mode double...
- Hotspot `src/secure_fetch.c`: 82 symbols, 23 connections (score 0.11).
- Hotspot `include/secure_fetch.h`: 48 symbols, 13 connections (score 0.06).
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:include/secure_fetch.h, file:include/anti_fp.h, file:src/ws_hub.c, file:include/identity.h, file:src/identity.c, file:src/anti_fp.c
- Rating 2.2/10 = 7 x PageRank share 0.31 + 3 x risk 0.00. Internal imports: 25.

## include: browser (`c7`, community, rating 1.8)

24 files under include (c 16, h 8), mostly utility. Core file include/hostblock.h (PageRank 0.0050, imported by 5 files): hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) } hb_decision; typedef enum hb_status { HB_OK = 0, HB_ERR_NULL_ARG,  /* set or... Key abstractions: hb_list, hb_decision, hb_status, FREEDOM_HOSTBLOCK_H, hb_set, hb_new. Depends on src: tab (1), include: secure_fetch (1). Used by include: browser_ui (5), src: tab (3), include: page_view (3).

- `include/hostblock.h` ranks 1 by PageRank, 5 importers, 10 symbols: hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) } hb_decision; typedef enum hb_status { HB_OK = 0, HB_ERR_NULL_ARG,  /* set or...
- `include/about_page.h` ranks 2 by PageRank, 5 importers, 4 symbols: ab_query_len: Classifies url (case-insensitive name).
- `include/util.h` ranks 3 by PageRank, 10 importers, 6 symbols: — shared pure helpers (no I/O except where noted).
- Hotspot `tests/test_os_sandbox.c`: 19 symbols, 23 connections (score 0.08).
- Hotspot `src/os_sandbox.c`: 31 symbols, 17 connections (score 0.07).
- 3 layer violations, e.g. test_about_page.c (testing) -> about_page.h (presentation).
- Key entities: file:src/browser.c, file:src/os_sandbox.c, file:include/browser.h, file:tests/test_os_sandbox.c, file:src/settings_page.c, file:tests/test_browser.c, file:tests/test_hostblock.c, file:include/settings_page.h
- Rating 1.8/10 = 7 x PageRank share 0.26 + 3 x risk 0.00. Internal imports: 23.

## src: media_decoder (`c9`, community, rating 1.1)

15 files under tests (c 11, h 4), mostly utility. Core file include/media_frames.h (PageRank 0.0045, imported by 9 files): mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md). Key abstractions: mf_frame, mf_set, FREEDOM_MEDIA_FRAMES_H, MF_MAX_INPUT, MF_MAX_FRAMES, MF_STEP_US. Depends on src: tab (5), src: css (1), include: page_view (1). Used by src: tab (3), include: page_view (3), include: browser_ui (2).

- `include/media_frames.h` ranks 1 by PageRank, 9 importers, 20 symbols: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md).
- `include/css_import.h` ranks 2 by PageRank, 6 importers, 17 symbols: ci_scan: Reads the leading @import rules of css[0,len) into out (at most cap).
- `include/media_decoder.h` ranks 3 by PageRank, 6 importers, 12 symbols: md_cmd: Communicates with the parent over two pipes: out_fd: decoder → parent (frames, stream info, errors) cmd_fd: parent → decoder (commands + segment data)  The decoder runs as a separate process (fork+exec, see media_decoder_spawn)...
- Hotspot `tests/test_tab.c`: 219 symbols, 34 connections (score 0.21).
- Hotspot `src/media_decoder.c`: 21 symbols, 16 connections (score 0.06).
- Key entities: file:tests/test_tab.c, file:src/media_decoder.c, file:include/media_frames.h, file:tests/test_css_import.c, file:include/css_import.h, file:src/css_import.c, file:include/media_decoder.h, file:tests/test_media_frames.c
- Rating 1.1/10 = 7 x PageRank share 0.15 + 3 x risk 0.00. Internal imports: 16.

## unassigned files (`c21`, community, rating 0.9)

20 files under tools (py 11, sh 5, c 4), mostly utility. Core file app.py (PageRank 0.0011, imported by 0 files): Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode. Key abstractions: read_fuzz_stats, list_unique_crashes, run_freedom_headless, take_double, check_text, check_rect.

- `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- `docker_run.sh` ranks 3 by PageRank, 0 importers, 0 symbols: Thin wrapper.
- Hotspot `tests/test_site_panel.c`: 13 symbols, 7 connections (score 0.03).
- Hotspot `tools/fftime.py`: 1 symbols, 8 connections (score 0.03).
- Taint: 5 paths reach this group via subprocess, urllib.request.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c, file:tools/gen_psl.c, file:tools/ffgeom.py, file:tools/fbench.py, file:fuzz/fuzz_site_panel.c, file:tools/mutate.py, file:tools/snapshot.py
- Rating 0.9/10 = 7 x PageRank share 0.13 + 3 x risk 0.00. Internal imports: 0.

## include: css_counter (`c15`, community, rating 0.7)

4 files under include (c 3, h 1), mostly utility. Core file include/css_counter.h (PageRank 0.0148, imported by 4 files): cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive). Key abstractions: cnt_decl, cnt_style, FREEDOM_CSS_COUNTER_H, CNT_MAX_DECL, CNT_MAX_INSTANCES, CNT_NAME_MAX. Used by src: css (1).

- `include/css_counter.h` ranks 1 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- `fuzz/fuzz_css_counter.c` ranks 2 by PageRank, 0 importers, 1 symbols: libFuzzer harness for css_counter (spec/css_counter.md): hostile `content` and counter
- `src/css_counter.c` ranks 3 by PageRank, 0 importers, 35 symbols: valid_name: A <custom-ident> usable as a counter name: identifier syntax, not a CSS-wide * keyword or `none`, and short enough to be a name.
- Hotspot `src/css_counter.c`: 35 symbols, 6 connections (score 0.04).
- Hotspot `tests/test_css_counter.c`: 14 symbols, 7 connections (score 0.03).
- Key entities: file:src/css_counter.c, file:include/css_counter.h, file:tests/test_css_counter.c, file:fuzz/fuzz_css_counter.c, sym:src/css_counter.c::CNT_FIELD_SEP@14, sym:src/css_counter.c::CNT_ITEM_END@13, sym:src/css_counter.c::CNT_SEQ_MARK@12, sym:src/css_counter.c::CNT_STR_MAX@16
- Rating 0.7/10 = 7 x PageRank share 0.11 + 3 x risk 0.00. Internal imports: 3.

## src: frame_host (`c10`, community, rating 0.6)

9 files under src (c 7, h 2), mostly utility. Core file include/frame_broker.h (PageRank 0.0050, imported by 7 files): fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL. Key abstractions: fbk_rel, fbk_verdict, fbk_frame, fbk_table, FREEDOM_FRAME_BROKER_H, FBK_MAX_FRAMES. Depends on src: tab (1), include: page_view (1). Used by include: browser_ui (2).

- `include/frame_broker.h` ranks 1 by PageRank, 7 importers, 18 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- `include/popup_link.h` ranks 2 by PageRank, 4 importers, 16 symbols: pl_note: #define PL_MAX_LINKS 32 #define PL_MAX_TOKEN 65535 #define PL_REL_MAX   8      /* "w65535" + NUL typedef struct pl_link_entry { uint32_t opener;   /* 0 = unused slot uint32_t popup; int      token; } pl_link_entry; typedef...
- `fuzz/fuzz_frame_broker.c` ranks 3 by PageRank, 0 importers, 0 symbols.
- Hotspot `src/frame_host.c`: 43 symbols, 11 connections (score 0.06).
- Hotspot `tests/test_popup_link.c`: 7 symbols, 10 connections (score 0.04).
- Key entities: file:src/frame_host.c, file:include/frame_broker.h, file:include/popup_link.h, file:tests/test_frame_broker.c, file:src/frame_broker.c, file:tests/test_popup_link.c, file:src/popup_link.c, file:fuzz/fuzz_popup_link.c
- Rating 0.6/10 = 7 x PageRank share 0.09 + 3 x risk 0.00. Internal imports: 9.

## include: download (`c11`, community, rating 0.6)

8 files under include (c 6, h 2), mostly utility. Core file include/pdf_export.h (PageRank 0.0043, imported by 5 files): pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row. Key abstractions: pe_status, FREEDOM_PDF_EXPORT_H, PE_NAME_MAX, PE_EXT, PE_EXT_PNG, PE_FALLBACK_NAME. Used by include: browser_ui (2).

- `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- `include/download.h` ranks 2 by PageRank, 4 importers, 9 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `fuzz/fuzz_download.c` ranks 3 by PageRank, 0 importers, 1 symbols.
- Hotspot `tests/test_pdf_export.c`: 30 symbols, 8 connections (score 0.04).
- Hotspot `tests/test_download.c`: 21 symbols, 8 connections (score 0.04).
- Key entities: file:tests/test_pdf_export.c, file:tests/test_download.c, file:src/download.c, file:include/pdf_export.h, file:include/download.h, file:src/pdf_export.c, file:fuzz/fuzz_download.c, file:fuzz/fuzz_pdf_export.c
- Rating 0.6/10 = 7 x PageRank share 0.08 + 3 x risk 0.00. Internal imports: 7.

## include: prefetch (`c12`, community, rating 0.6)

8 files under include (c 6, h 2), mostly utility. Core file include/import_map.h (PageRank 0.0041, imported by 5 files): im_resolve: Resolves specifier as imported from base (the importing module's URL). Key abstractions: FREEDOM_IMPORT_MAP_H, algorithm, IM_MAX_TEXT, IM_MAX_ENTRIES, IM_MAX_SCOPES, im_map. Depends on src: tab (1). Used by include: browser_ui (1), src: tab (1), include: page_view (1).

- `include/import_map.h` ranks 1 by PageRank, 5 importers, 10 symbols: im_resolve: Resolves specifier as imported from base (the importing module's URL).
- `include/prefetch.h` ranks 2 by PageRank, 5 importers, 28 symbols: pf_ref: One scanned reference. url is the RAW attribute value (the policy-gated fetcher * resolves and validates it, exactly as it does for the worker's own request).
- `fuzz/fuzz_import_map.c` ranks 3 by PageRank, 0 importers, 2 symbols.
- Hotspot `tests/test_prefetch.c`: 19 symbols, 11 connections (score 0.04).
- Hotspot `src/prefetch.c`: 30 symbols, 9 connections (score 0.04).
- Key entities: file:include/prefetch.h, file:src/prefetch.c, file:tests/test_prefetch.c, file:src/import_map.c, file:include/import_map.h, file:tests/test_import_map.c, file:fuzz/fuzz_import_map.c, file:fuzz/fuzz_prefetch.c
- Rating 0.6/10 = 7 x PageRank share 0.08 + 3 x risk 0.00. Internal imports: 7.

## include: fb_cmdline (`c13`, community, rating 0.5)

7 files under include (c 5, h 2), mostly utility. Core file include/fb_panes.h (PageRank 0.0033, imported by 6 files): fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties... Key abstractions: fbp_tab, FREEDOM_FB_PANES_H, FBP_SELECTOR_MAX, FBP_EXPR_MAX, fbp_tab_label, fbp_tab_from_name. Depends on src: tab (2). Used by include: browser_ui (2), src: tab (2), include: page_view (1).

- `include/fb_panes.h` ranks 1 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- `include/fb_cmdline.h` ranks 2 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- `fuzz/fuzz_fb_cmdline.c` ranks 3 by PageRank, 0 importers, 1 symbols: LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h> include "fb_cmdline.h"
- Hotspot `tests/test_fb_cmdline.c`: 7 symbols, 10 connections (score 0.04).
- Hotspot `src/fb_cmdline.c`: 13 symbols, 9 connections (score 0.04).
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in LLVMFuzzerTestOneInput).
- Key entities: file:include/fb_cmdline.h, file:include/fb_panes.h, file:tests/test_fb_panes.c, file:src/fb_cmdline.c, file:src/fb_panes.c, file:tests/test_fb_cmdline.c, file:fuzz/fuzz_fb_cmdline.c, sym:src/fb_panes.c::fbp_expr@186
- Rating 0.5/10 = 7 x PageRank share 0.07 + 3 x risk 0.00. Internal imports: 6.

## include: pres_hints (`c14`, community, rating 0.5)

7 files under include (c 5, h 2), mostly presentation. Core file include/table_layout.h (PageRank 0.0034, imported by 4 files): table_layout (tl_) -- used column widths of a table (automatic table layout). Key abstractions: tl_cell, FREEDOM_TABLE_LAYOUT_H, TL_MAX_COLS, TL_WIDTH_MAX, TL_PER_MILLE, col. Depends on src: css (2). Used by include: browser_ui (1), src: page_view (1).

- `include/table_layout.h` ranks 1 by PageRank, 4 importers, 8 symbols: table_layout (tl_) -- used column widths of a table (automatic table layout).
- `include/pres_hints.h` ranks 2 by PageRank, 4 importers, 10 symbols: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- `fuzz/fuzz_table_layout.c` ranks 3 by PageRank, 0 importers, 3 symbols: libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md).
- Hotspot `tests/test_pres_hints.c`: 14 symbols, 8 connections (score 0.03).
- Hotspot `tests/test_table_layout.c`: 14 symbols, 8 connections (score 0.03).
- 1 layer violations, e.g. test_table_layout.c (testing) -> table_layout.h (presentation).
- Key entities: file:tests/test_table_layout.c, file:include/pres_hints.h, file:tests/test_pres_hints.c, file:src/pres_hints.c, file:include/table_layout.h, file:src/table_layout.c, file:fuzz/fuzz_table_layout.c, sym:src/pres_hints.c::PH_PER_MILLE_MAX@8
- Rating 0.5/10 = 7 x PageRank share 0.07 + 3 x risk 0.00. Internal imports: 6.

## include: media_probe (`c16`, community, rating 0.3)

4 files under include (c 3, h 1), mostly utility. Core file include/media_probe.h (PageRank 0.0040, imported by 4 files). Key abstractions: mpr_container, mpr_info, mpr_status, FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES. Used by src: tab (1).

- `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- `src/media_probe.c` ranks 3 by PageRank, 0 importers, 15 symbols: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double d) { if (isfinite(d) && d > 0.0 && d <= MPR_MAX_DURATION_S) o->duration_s = d; } static void set_dims(mpr_info...
- Hotspot `tests/test_media_probe.c`: 9 symbols, 8 connections (score 0.03).
- Hotspot `include/media_probe.h`: 9 symbols, 6 connections (score 0.02).
- Surprising bridge: fuzz_media_probe.c <-> pq_seal.c (9 hops across communities).
- Key entities: file:src/media_probe.c, file:tests/test_media_probe.c, file:include/media_probe.h, file:fuzz/fuzz_media_probe.c, sym:src/media_probe.c::be32@9, sym:src/media_probe.c::be64@12, sym:src/media_probe.c::boxes@13, sym:src/media_probe.c::ebml_float@107
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 3.

## include: scroll_req (`c17`, community, rating 0.3)

4 files under include (c 3, h 1), mostly utility. Core file include/scroll_req.h (PageRank 0.0044, imported by 6 files): srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub. Key abstractions: srq_kind, srq_behavior, srq_block, srq_req, srq_view, FREEDOM_SCROLL_REQ_H. Used by include: browser_ui (1), src: tab (1), include: page_view (1).

- `include/scroll_req.h` ranks 1 by PageRank, 6 importers, 14 symbols: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- `fuzz/fuzz_scroll_req.c` ranks 2 by PageRank, 0 importers, 1 symbols: fuzz_scroll_req -- spec/scroll_req.md: a hostile wire record either decodes to an
- `src/scroll_req.c` ranks 3 by PageRank, 0 importers, 8 symbols: element_scroll: The element's scroll for one block alignment inside the optimal viewing region * [scroll + pt, scroll + h - pb] (CSSOM View 4.3 "determine the scroll-into-view position").
- Hotspot `tests/test_scroll_req.c`: 10 symbols, 9 connections (score 0.03).
- Hotspot `include/scroll_req.h`: 14 symbols, 8 connections (score 0.03).
- Key entities: file:include/scroll_req.h, file:tests/test_scroll_req.c, file:src/scroll_req.c, file:fuzz/fuzz_scroll_req.c, sym:src/scroll_req.c::clamp_coord@10, sym:src/scroll_req.c::clamp_count@17, sym:src/scroll_req.c::coord_ok@33, sym:src/scroll_req.c::element_scroll@60
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 3.

## include: sha2 (`c18`, community, rating 0.2)

3 files under include (c 2, h 1), mostly utility. Core file include/sha2.h (PageRank 0.0031, imported by 3 files): sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free. Key abstractions: sha_alg, FREEDOM_SHA2_H, SHA_MAX_DIGEST, sha_digest_len, sha_alg_from_name, sha_digest. Used by src: tab (1).

- `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `tests/test_sha2.c` ranks 3 by PageRank, 0 importers, 7 symbols: test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors).
- Hotspot `tests/test_sha2.c`: 7 symbols, 10 connections (score 0.04).
- Hotspot `include/sha2.h`: 6 symbols, 5 connections (score 0.02).
- Surprising bridge: pq_seal.c <-> sha2.c (9 hops across communities).
- Key entities: file:src/sha2.c, file:include/sha2.h, file:tests/test_sha2.c, sym:src/sha2.c::ROL32@9, sym:src/sha2.c::ROR32@8, sym:src/sha2.c::ROR64@10, sym:src/sha2.c::be32@40, sym:src/sha2.c::be64@43
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 2.

## include: subreq_batch (`c19`, community, rating 0.2)

3 files under include (c 2, h 1), mostly utility. Core file include/subreq_batch.h (PageRank 0.0029, imported by 3 files): sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by... Key abstractions: sqb_req, sqb_res, SUBREQ_BATCH_H, SQB_MAX_JOBS, ok, sqb. Used by src: tab (1).

- `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by...
- `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- `tests/test_subreq_batch.c` ranks 3 by PageRank, 0 importers, 13 symbols: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Hotspot `tests/test_subreq_batch.c`: 13 symbols, 12 connections (score 0.04).
- Hotspot `src/subreq_batch.c`: 20 symbols, 7 connections (score 0.03).
- Key entities: file:src/subreq_batch.c, file:include/subreq_batch.h, file:tests/test_subreq_batch.c, sym:src/subreq_batch.c::_GNU_SOURCE@2, sym:src/subreq_batch.c::all_done_locked@164, sym:src/subreq_batch.c::batch_destroy@58, sym:src/subreq_batch.c::dup_n@37, sym:src/subreq_batch.c::job_free@51
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 2.

## tools (`c20`, community, rating 0.2)

3 files under tools (py 3), mostly utility. Core file tools/guitime.py (PageRank 0.0029, imported by 2 files): guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". Key abstractions: start_display, one_run, main, phase_ms, one_page, main.

- `tools/guitime.py` ranks 1 by PageRank, 2 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- `tools/guishot.py` ranks 3 by PageRank, 0 importers, 2 symbols: guishot -- a picture of the REAL Freedom window for the README.
- Hotspot `tools/guitime.py`: 3 symbols, 10 connections (score 0.03).
- Hotspot `tools/guiscroll.py`: 4 symbols, 9 connections (score 0.03).
- Taint: 5 paths reach this group via subprocess.
- Key entities: file:tools/guitime.py, file:tools/guishot.py, file:tools/guiscroll.py, sym:tools/guiscroll.py::one_page@48, sym:tools/guiscroll.py::main@95, sym:tools/guitime.py::main@96, sym:tools/guiscroll.py::phase_ms@38, sym:tools/guishot.py::main@43
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 2.
