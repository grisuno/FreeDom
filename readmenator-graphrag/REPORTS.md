# GraphRAG Community Reports

Entities: 10856 | Relationships: 19648 | Communities: 19 | Themes: 5 | Text units: 10231

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

495 files in 19 communities and 5 themes. Highest-impact communities: src: css (7.0), src: tab (6.8), include: browser_ui (5.7). God nodes: gui/browser_ui.c, src/tab.c, include/css.h, src/page_view.c, src/css.c.

- [src: css] rating 7.0: `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- [src: tab] rating 6.8: `include/html_parse.h` ranks 1 by PageRank, 26 importers, 25 symbols: hp_script: One executable <script>.
- [include: browser_ui] rating 5.7: `include/tab.h` ranks 1 by PageRank, 10 importers, 71 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- [src: text_shape] rating 3.5: `include/data_url.h` ranks 1 by PageRank, 11 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- [include: page_view] rating 2.8: `include/page_view.h` ranks 1 by PageRank, 17 importers, 113 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- [include: secure_fetch] rating 2.7: `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- [include: bui_chrome] rating 2.5: `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- [include: http_cache] rating 2.3: `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- Key entities: file:tests/test_css.c, file:src/css.c, file:tests/test_js_dom.c, file:src/tab.c, file:gui/browser_ui.c, file:include/tab.h
- Children: t0, t1, t2, t3, t4
- Root rating = highest community rating.

## src: css + include: page_view +2 (`t1`, theme, rating 7.0)

Theme of 4 communities and 121 files: src: css (61 files, rating 7.0); include: page_view (35 files, rating 2.8); include: canvas2d (18 files, rating 1.3); include: pres_hints (7 files, rating 0.4).

- [src: css] `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- [src: css] `include/css_color.h` ranks 2 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [include: page_view] `include/page_view.h` ranks 1 by PageRank, 17 importers, 113 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- [include: page_view] `include/freedom_config.h` ranks 2 by PageRank, 15 importers, 48 symbols.
- [include: canvas2d] `include/image_decode.h` ranks 1 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- [include: canvas2d] `include/svg_render.h` ranks 2 by PageRank, 7 importers, 19 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- [include: pres_hints] `include/table_layout.h` ranks 1 by PageRank, 4 importers, 8 symbols: table_layout (tl_) -- used column widths of a table (automatic table layout).
- [include: pres_hints] `include/pres_hints.h` ranks 2 by PageRank, 4 importers, 10 symbols: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- Key entities: file:tests/test_css.c, file:src/css.c, file:src/page_view.c, file:tests/test_page_view.c, file:tests/test_freedom.c, file:include/canvas2d.h, file:tests/test_table_layout.c, file:include/pres_hints.h
- Children: c2, c5, c8, c12
- Theme rating = highest child community rating.

## src: tab + include: os_sandbox +3 (`t2`, theme, rating 6.8)

Theme of 5 communities and 87 files: src: tab (71 files, rating 6.8); include: os_sandbox (6 files, rating 0.4); include: media_probe (4 files, rating 0.3); include: sha2 (3 files, rating 0.2); include: subreq_batch (3 files, rating 0.2).

- [src: tab] `include/html_parse.h` ranks 1 by PageRank, 26 importers, 25 symbols: hp_script: One executable <script>.
- [src: tab] `include/dom.h` ranks 2 by PageRank, 24 importers, 34 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- [include: os_sandbox] `include/os_sandbox.h` ranks 1 by PageRank, 4 importers, 12 symbols: os_violation: function (os_policy_allows) that mirrors the installed BPF program.
- [include: os_sandbox] `include/renderer.h` ranks 2 by PageRank, 2 importers, 7 symbols: rd_result_free: Renders untrusted HTML out-of-process and returns an inert title + text. html == NULL or out == NULL => RD_ERR_NULL_ARG.
- [include: media_probe] `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- [include: media_probe] `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- [include: sha2] `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- [include: sha2] `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- Key entities: file:tests/test_js_dom.c, file:src/tab.c, file:src/os_sandbox.c, file:tests/test_os_sandbox.c, file:src/media_probe.c, file:tests/test_media_probe.c, file:src/sha2.c, file:include/sha2.h
- Children: c1, c13, c14, c16, c17
- Theme rating = highest child community rating.

## include: browser_ui + src: text_shape +6 (`t0`, theme, rating 5.7)

Theme of 8 communities and 263 files: include: browser_ui (84 files, rating 5.7); src: text_shape (52 files, rating 3.5); include: secure_fetch (35 files, rating 2.7); include: bui_chrome (35 files, rating 2.5); include: http_cache (28 files, rating 2.3); src: media_decoder (14 files, rating 0.9); include: download (8 files, rating 0.5); include: fb_cmdline (7 files, rating 0.4).

- [include: browser_ui] `include/tab.h` ranks 1 by PageRank, 10 importers, 71 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- [include: browser_ui] `include/frame_broker.h` ranks 2 by PageRank, 7 importers, 18 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- [src: text_shape] `include/data_url.h` ranks 1 by PageRank, 11 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- [src: text_shape] `include/webfont.h` ranks 2 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- [include: secure_fetch] `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- [include: secure_fetch] `include/secure_fetch.h` ranks 2 by PageRank, 8 importers, 48 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [include: bui_chrome] `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- [include: bui_chrome] `include/request_policy.h` ranks 2 by PageRank, 10 importers, 11 symbols: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).
- Key entities: file:gui/browser_ui.c, file:include/tab.h, file:src/text_shape.c, file:src/freedom.c, file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:gui/bui_chrome.c, file:include/chrome_layout.h
- Children: c0, c3, c6, c4, c7, c9, c10, c11
- Theme rating = highest child community rating.

## unassigned files (`t3`, theme, rating 0.8)

Theme of 1 communities and 20 files: unassigned files (20 files, rating 0.8).

- [unassigned files] `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- [unassigned files] `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c
- Children: c18
- Theme rating = highest child community rating.

## tools (`t4`, theme, rating 0.3)

Theme of 1 communities and 4 files: tools (4 files, rating 0.3).

- [tools] `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- [tools] `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- Key entities: file:tools/guitime.py, file:tools/guistall.py
- Children: c15
- Theme rating = highest child community rating.

## src: css (`c2`, community, rating 7.0)

61 files under src (c 42, h 19), mostly utility. Core file include/css.h (PageRank 0.0382, imported by 42 files): css_style: A resolved presentation. Key abstractions: css_status, css_align, css_display, css_justify, css_font_family, css_text_transform. Depends on include: page_view (4), src: text_shape (2), include: browser_ui (1). Used by include: page_view (20), include: browser_ui (7), src: tab (5).

- `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- `include/css_color.h` ranks 2 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- `include/css_counter.h` ranks 3 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- Hotspot `src/css.c`: 276 symbols, 42 connections (score 0.26).
- Hotspot `tests/test_css.c`: 374 symbols, 19 connections (score 0.23).
- 1 layer violations, e.g. test_css.c (testing) -> flex_layout.h (presentation).
- Taint: 4 paths reach this group via input.
- Key entities: file:tests/test_css.c, file:src/css.c, file:include/css.h, file:src/canvas2d.c, file:src/css_select.c, file:include/css_select.h, file:src/css_box.c, file:src/css_computed.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 113.

## src: tab (`c1`, community, rating 6.8)

71 files under src (c 47, h 24), mostly utility. Core file include/html_parse.h (PageRank 0.0251, imported by 26 files): hp_script: One executable <script>. Key abstractions: hp_status, hp_config, hp_script, hp_stylesheet, FREEDOM_HTML_PARSE_H, max_bytes. Depends on include: page_view (11), src: css (5), include: secure_fetch (4). Used by include: page_view (12), include: browser_ui (10), src: text_shape (6).

- `include/html_parse.h` ranks 1 by PageRank, 26 importers, 25 symbols: hp_script: One executable <script>.
- `include/dom.h` ranks 2 by PageRank, 24 importers, 34 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- `include/js_sandbox.h` ranks 3 by PageRank, 23 importers, 38 symbols: js_limits: Per-evaluation resource limits.
- Hotspot `src/tab.c`: 252 symbols, 96 connections (score 0.42).
- Hotspot `tests/test_js_dom.c`: 283 symbols, 30 connections (score 0.23).
- Dependency cycle: js_dom.h -> js_location.h -> js_dom.h.
- Taint: 4 paths reach this group via input.
- Key entities: file:tests/test_js_dom.c, file:src/tab.c, file:tests/test_tab.c, file:src/js_dom.c, file:src/js_sandbox.c, file:include/js_sandbox.h, file:tests/test_url.c, file:tests/test_js_sandbox.c
- Rating 6.8/10 = 7 x PageRank share 0.97 + 3 x risk 0.00. Internal imports: 170.

## include: browser_ui (`c0`, community, rating 5.7)

84 files under include (c 59, h 25), mostly utility. Core file include/tab.h (PageRank 0.0057, imported by 10 files): tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL. Key abstractions: tab_status, tab_hist_op, tab_ws_kind, tab_ws_event_kind, tab_ws_op, tab_page. Depends on src: text_shape (11), src: tab (10), include: secure_fetch (8). Used by src: text_shape (4), src: tab (3), src: media_decoder (2).

- `include/tab.h` ranks 1 by PageRank, 10 importers, 71 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- `include/frame_broker.h` ranks 2 by PageRank, 7 importers, 18 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- `include/scroll_req.h` ranks 3 by PageRank, 6 importers, 14 symbols: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- Hotspot `gui/browser_ui.c`: 860 symbols, 191 connections (score 1.00).
- Hotspot `include/tab.h`: 71 symbols, 23 connections (score 0.11).
- 3 layer violations, e.g. browser_ui.c (presentation) -> data_url.h (data_access).
- Taint: 9 paths reach this group via input.
- Dataflow: 42 INFERRED issues (first: UNCHECKED_ALLOC in gui_sub_perform).
- Key entities: file:gui/browser_ui.c, file:include/tab.h, file:src/frame_host.c, file:tests/test_interp.c, file:include/frame_host.h, file:tests/test_page_load.c, file:include/interp.h, file:include/frame_broker.h
- Rating 5.7/10 = 7 x PageRank share 0.81 + 3 x risk 0.00. Internal imports: 92.

## src: text_shape (`c3`, community, rating 3.5)

52 files under src (c 38, h 14), mostly utility. Core file include/data_url.h (PageRank 0.0052, imported by 11 files): du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN... Key abstractions: du_status, FREEDOM_DATA_URL_H, allocation, DU_MAX_ENCODED_LEN, du_is_data_url, worker. Depends on include: page_view (7), src: tab (6), include: browser_ui (4). Used by include: browser_ui (11), src: tab (2), src: css (2).

- `include/data_url.h` ranks 1 by PageRank, 11 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- `include/webfont.h` ranks 2 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- `include/hostblock.h` ranks 3 by PageRank, 5 importers, 10 symbols: hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) } hb_decision; typedef enum hb_status { HB_OK = 0, HB_ERR_NULL_ARG,  /* set or...
- Hotspot `src/freedom.c`: 50 symbols, 64 connections (score 0.22).
- Hotspot `src/text_shape.c`: 82 symbols, 16 connections (score 0.09).
- Key entities: file:src/text_shape.c, file:src/freedom.c, file:tests/test_text_shape.c, file:include/prefetch.h, file:include/text_shape.h, file:src/prefetch.c, file:include/webfont.h, file:include/tls_impersonate.h
- Rating 3.5/10 = 7 x PageRank share 0.50 + 3 x risk 0.00. Internal imports: 62.

## include: page_view (`c5`, community, rating 2.8)

35 files under include (c 23, h 12), mostly utility. Core file include/page_view.h (PageRank 0.0090, imported by 17 files): pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for... Key abstractions: pv_status, pv_kind, pv_input_type, pv_form_method, pv_run, pv_box_def. Depends on src: css (20), src: tab (12), src: text_shape (2). Used by src: tab (11), include: browser_ui (7), src: text_shape (7).

- `include/page_view.h` ranks 1 by PageRank, 17 importers, 113 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- `include/freedom_config.h` ranks 2 by PageRank, 15 importers, 48 symbols.
- `include/flex_layout.h` ranks 3 by PageRank, 13 importers, 47 symbols: fx_item: Upper bound on items per flex line / grid columns.
- Hotspot `src/page_view.c`: 297 symbols, 44 connections (score 0.28).
- Hotspot `tests/test_page_view.c`: 244 symbols, 26 connections (score 0.20).
- 14 layer violations, e.g. render_doc.c (presentation) -> data_url.h (data_access).
- Taint: 1 paths reach this group via input.
- Dataflow: 6 INFERRED issues (first: DEAD_STORE in layout_grid).
- Key entities: file:src/page_view.c, file:tests/test_page_view.c, file:include/page_view.h, file:src/dom.c, file:tests/test_box_tree.c, file:tests/test_flex_layout.c, file:include/flex_layout.h, file:include/freedom_config.h
- Rating 2.8/10 = 7 x PageRank share 0.41 + 3 x risk 0.00. Internal imports: 67.

## include: secure_fetch (`c6`, community, rating 2.7)

35 files under tests (c 25, h 10), mostly utility. Core file include/anti_fp.h (PageRank 0.0098, imported by 8 files): fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against... Key abstractions: FREEDOM_ANTI_FP_H, FP_TIMER_RESOLUTION_MS, FP_USER_AGENT, FP_ACCEPT_LANGUAGE, FP_ACCEPT_LANGUAGE_HEADER, FP_ACCEPT_HEADER_NAV. Depends on src: tab (1), include: bui_chrome (1), include: page_view (1). Used by include: browser_ui (8), src: tab (4), src: text_shape (2).

- `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- `include/secure_fetch.h` ranks 2 by PageRank, 8 importers, 48 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- `include/identity.h` ranks 3 by PageRank, 7 importers, 22 symbols: idn_defaults: typedef struct idn_config { char   user_agent[IDN_UA_MAX];  /* "" = FP_USER_AGENT char   languages[IDN_LANG_MAX]; /* "" = the anti_fp default; comma-separated tags int    geo_mode;                /* idn_geo_mode double...
- Hotspot `src/secure_fetch.c`: 82 symbols, 23 connections (score 0.11).
- Hotspot `include/secure_fetch.h`: 48 symbols, 13 connections (score 0.06).
- 2 layer violations, e.g. test_about_page.c (testing) -> about_page.h (presentation).
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:include/secure_fetch.h, file:src/browser.c, file:include/anti_fp.h, file:include/browser.h, file:src/settings_page.c, file:src/ws_hub.c
- Rating 2.7/10 = 7 x PageRank share 0.39 + 3 x risk 0.00. Internal imports: 36.

## include: bui_chrome (`c4`, community, rating 2.5)

35 files under include (c 26, h 9), mostly utility. Core file include/hls.h (PageRank 0.0065, imported by 6 files): hls_segment: or variant info. Key abstractions: hls_status, hls_segment, hls_variant, hls_playlist, FREEDOM_HLS_H, hls_select_variant. Depends on src: css (3), include: page_view (3), src: tab (2). Used by include: browser_ui (6), src: text_shape (4), src: tab (2).

- `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- `include/request_policy.h` ranks 2 by PageRank, 10 importers, 11 symbols: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).
- `include/app_menu.h` ranks 3 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- Hotspot `gui/browser_ui_internal.h`: 28 symbols, 18 connections (score 0.07).
- Hotspot `gui/bui_chrome.c`: 71 symbols, 5 connections (score 0.05).
- 2 layer violations, e.g. render_policy.c (presentation) -> data_url.h (data_access).
- Key entities: file:gui/bui_chrome.c, file:include/chrome_layout.h, file:gui/browser_ui_internal.h, file:include/app_menu.h, file:include/video_controls.h, file:tests/test_hls.c, file:src/chrome_layout.c, file:src/hls.c
- Rating 2.5/10 = 7 x PageRank share 0.35 + 3 x risk 0.00. Internal imports: 36.

## include: http_cache (`c7`, community, rating 2.3)

28 files under include (c 19, h 9), mostly utility. Core file include/local_store.h (PageRank 0.0121, imported by 8 files): ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len... Key abstractions: ls_aead, ls_status, FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN. Depends on include: page_view (2), src: tab (1). Used by include: browser_ui (5), src: text_shape (1), include: secure_fetch (1).

- `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `include/zoom.h` ranks 3 by PageRank, 5 importers, 10 symbols: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Hotspot `src/http_cache.c`: 38 symbols, 20 connections (score 0.08).
- Hotspot `tests/test_profile.c`: 17 symbols, 16 connections (score 0.06).
- 4 layer violations, e.g. http_cache.h (presentation) -> local_store.h (data_access).
- Surprising bridge: fuzz_media_probe.c <-> pq_seal.c (9 hops across communities).
- Key entities: file:src/http_cache.c, file:gui/ui_render.c, file:src/local_store.c, file:src/prefs.c, file:include/ui.h, file:include/prefs.h, file:include/http_cache.h, file:tests/test_profile.c
- Rating 2.3/10 = 7 x PageRank share 0.32 + 3 x risk 0.00. Internal imports: 34.

## include: canvas2d (`c8`, community, rating 1.3)

18 files under include (c 13, h 5), mostly utility. Core file include/image_decode.h (PageRank 0.0067, imported by 8 files): img_pixels: A decoded bitmap that owns its pixel buffer. Key abstractions: img_format, img_status, img_pixels, FREEDOM_IMAGE_DECODE_H, guards, width. Depends on src: tab (3), include: page_view (3), src: css (2). Used by include: browser_ui (3), src: tab (2), src: css (1).

- `include/image_decode.h` ranks 1 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- `include/svg_render.h` ranks 2 by PageRank, 7 importers, 19 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- `include/canvas2d.h` ranks 3 by PageRank, 4 importers, 52 symbols: c2d_save: Setting width/height: cleared to transparent and the context state reset (also for the * same size).
- Hotspot `tests/test_freedom.c`: 121 symbols, 12 connections (score 0.09).
- Hotspot `src/js_canvas.c`: 43 symbols, 21 connections (score 0.09).
- 1 layer violations, e.g. test_svg_render.c (testing) -> svg_render.h (presentation).
- Key entities: file:tests/test_freedom.c, file:include/canvas2d.h, file:src/js_canvas.c, file:tests/test_image_decode.c, file:src/svg_render.c, file:src/image_decode.c, file:tests/test_canvas2d.c, file:tests/test_svg_render.c
- Rating 1.3/10 = 7 x PageRank share 0.18 + 3 x risk 0.00. Internal imports: 20.

## src: media_decoder (`c9`, community, rating 0.9)

14 files under tests (c 10, h 4), mostly utility. Core file include/media_frames.h (PageRank 0.0044, imported by 9 files): mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md). Key abstractions: mf_frame, mf_set, FREEDOM_MEDIA_FRAMES_H, MF_MAX_INPUT, MF_MAX_FRAMES, MF_STEP_US. Depends on include: browser_ui (2), include: page_view (1). Used by src: tab (4), include: browser_ui (3), src: text_shape (1).

- `include/media_frames.h` ranks 1 by PageRank, 9 importers, 20 symbols: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md).
- `include/msg_port.h` ranks 2 by PageRank, 5 importers, 16 symbols: mp_transfer: End `side` of channel gid moves from window `from` to window `to` (registers a new channel whose * other end stays with `from`).
- `include/media_decoder.h` ranks 3 by PageRank, 6 importers, 12 symbols: md_cmd: Communicates with the parent over two pipes: out_fd: decoder → parent (frames, stream info, errors) cmd_fd: parent → decoder (commands + segment data)  The decoder runs as a separate process (fork+exec, see media_decoder_spawn)...
- Hotspot `tests/test_frame_host.c`: 37 symbols, 19 connections (score 0.08).
- Hotspot `src/media_decoder.c`: 21 symbols, 16 connections (score 0.06).
- Key entities: file:tests/test_frame_host.c, file:src/media_decoder.c, file:include/media_frames.h, file:include/msg_port.h, file:include/media_decoder.h, file:tests/test_media_frames.c, file:src/media_frames_run.c, file:tests/test_media_decoder.c
- Rating 0.9/10 = 7 x PageRank share 0.13 + 3 x risk 0.00. Internal imports: 15.

## unassigned files (`c18`, community, rating 0.8)

20 files under tools (py 11, sh 5, c 4), mostly utility. Core file app.py (PageRank 0.0010, imported by 0 files): Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode. Key abstractions: read_fuzz_stats, list_unique_crashes, run_freedom_headless, take_double, check_text, check_rect.

- `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- `docker_run.sh` ranks 3 by PageRank, 0 importers, 0 symbols: Thin wrapper.
- Hotspot `tests/test_site_panel.c`: 13 symbols, 7 connections (score 0.03).
- Hotspot `tools/fftime.py`: 1 symbols, 8 connections (score 0.03).
- Taint: 2 paths reach this group via subprocess.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c, file:tools/gen_psl.c, file:tools/ffgeom.py, file:tools/fbench.py, file:fuzz/fuzz_site_panel.c, file:tools/mutate.py, file:tools/snapshot.py
- Rating 0.8/10 = 7 x PageRank share 0.12 + 3 x risk 0.00. Internal imports: 0.

## include: download (`c10`, community, rating 0.5)

8 files under include (c 6, h 2), mostly utility. Core file include/pdf_export.h (PageRank 0.0042, imported by 5 files): pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row. Key abstractions: pe_status, FREEDOM_PDF_EXPORT_H, PE_NAME_MAX, PE_EXT, PE_EXT_PNG, PE_FALLBACK_NAME. Used by include: browser_ui (2).

- `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- `include/download.h` ranks 2 by PageRank, 4 importers, 9 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `fuzz/fuzz_download.c` ranks 3 by PageRank, 0 importers, 1 symbols.
- Hotspot `tests/test_pdf_export.c`: 30 symbols, 8 connections (score 0.04).
- Hotspot `tests/test_download.c`: 21 symbols, 8 connections (score 0.03).
- Key entities: file:tests/test_pdf_export.c, file:tests/test_download.c, file:src/download.c, file:include/pdf_export.h, file:include/download.h, file:src/pdf_export.c, file:fuzz/fuzz_pdf_export.c, file:fuzz/fuzz_download.c
- Rating 0.5/10 = 7 x PageRank share 0.08 + 3 x risk 0.00. Internal imports: 7.

## include: fb_cmdline (`c11`, community, rating 0.4)

7 files under include (c 5, h 2), mostly utility. Core file include/fb_panes.h (PageRank 0.0032, imported by 6 files): fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties... Key abstractions: fbp_tab, FREEDOM_FB_PANES_H, FBP_SELECTOR_MAX, FBP_EXPR_MAX, fbp_tab_label, fbp_tab_from_name. Depends on src: tab (2). Used by include: browser_ui (2), src: tab (2), src: text_shape (1).

- `include/fb_panes.h` ranks 1 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- `include/fb_cmdline.h` ranks 2 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- `fuzz/fuzz_fb_cmdline.c` ranks 3 by PageRank, 0 importers, 1 symbols: LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h> include "fb_cmdline.h"
- Hotspot `tests/test_fb_cmdline.c`: 7 symbols, 10 connections (score 0.03).
- Hotspot `src/fb_cmdline.c`: 13 symbols, 9 connections (score 0.03).
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in LLVMFuzzerTestOneInput).
- Key entities: file:include/fb_cmdline.h, file:include/fb_panes.h, file:tests/test_fb_panes.c, file:src/fb_cmdline.c, file:src/fb_panes.c, file:tests/test_fb_cmdline.c, file:fuzz/fuzz_fb_cmdline.c, sym:src/fb_panes.c::fbp_expr@186
- Rating 0.4/10 = 7 x PageRank share 0.06 + 3 x risk 0.00. Internal imports: 6.

## include: pres_hints (`c12`, community, rating 0.4)

7 files under include (c 5, h 2), mostly presentation. Core file include/table_layout.h (PageRank 0.0033, imported by 4 files): table_layout (tl_) -- used column widths of a table (automatic table layout). Key abstractions: tl_cell, FREEDOM_TABLE_LAYOUT_H, TL_MAX_COLS, TL_WIDTH_MAX, TL_PER_MILLE, col. Depends on src: css (2). Used by include: browser_ui (1), include: page_view (1).

- `include/table_layout.h` ranks 1 by PageRank, 4 importers, 8 symbols: table_layout (tl_) -- used column widths of a table (automatic table layout).
- `include/pres_hints.h` ranks 2 by PageRank, 4 importers, 10 symbols: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- `fuzz/fuzz_table_layout.c` ranks 3 by PageRank, 0 importers, 3 symbols: libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md).
- Hotspot `tests/test_pres_hints.c`: 14 symbols, 8 connections (score 0.03).
- Hotspot `tests/test_table_layout.c`: 14 symbols, 8 connections (score 0.03).
- 1 layer violations, e.g. test_table_layout.c (testing) -> table_layout.h (presentation).
- Key entities: file:tests/test_table_layout.c, file:include/pres_hints.h, file:tests/test_pres_hints.c, file:src/pres_hints.c, file:include/table_layout.h, file:src/table_layout.c, file:fuzz/fuzz_table_layout.c, sym:src/pres_hints.c::PH_PER_MILLE_MAX@8
- Rating 0.4/10 = 7 x PageRank share 0.06 + 3 x risk 0.00. Internal imports: 6.

## include: os_sandbox (`c13`, community, rating 0.4)

6 files under include (c 4, h 2), mostly presentation. Core file include/os_sandbox.h (PageRank 0.0031, imported by 4 files): os_violation: function (os_policy_allows) that mirrors the installed BPF program. Key abstractions: os_status, os_violation, os_fs_access, os_fs_rule, FREEDOM_OS_SANDBOX_H, flags. Depends on src: tab (1), include: page_view (1). Used by src: tab (1).

- `include/os_sandbox.h` ranks 1 by PageRank, 4 importers, 12 symbols: os_violation: function (os_policy_allows) that mirrors the installed BPF program.
- `include/renderer.h` ranks 2 by PageRank, 2 importers, 7 symbols: rd_result_free: Renders untrusted HTML out-of-process and returns an inert title + text. html == NULL or out == NULL => RD_ERR_NULL_ARG.
- `src/os_sandbox.c` ranks 3 by PageRank, 0 importers, 31 symbols: os_prot_allowed: W^X mirror: mmap/mprotect keep their membership but lose any request that asks * for executable memory.
- Hotspot `tests/test_os_sandbox.c`: 19 symbols, 23 connections (score 0.08).
- Hotspot `src/os_sandbox.c`: 31 symbols, 17 connections (score 0.07).
- 1 layer violations, e.g. test_renderer.c (testing) -> renderer.h (presentation).
- Key entities: file:src/os_sandbox.c, file:tests/test_os_sandbox.c, file:include/os_sandbox.h, file:tests/test_renderer.c, file:src/renderer.c, file:include/renderer.h, sym:src/os_sandbox.c::LL_FS_BASE@254, sym:src/os_sandbox.c::OS_ALLOWED_N@50
- Rating 0.4/10 = 7 x PageRank share 0.05 + 3 x risk 0.00. Internal imports: 5.

## include: media_probe (`c14`, community, rating 0.3)

4 files under include (c 3, h 1), mostly utility. Core file include/media_probe.h (PageRank 0.0039, imported by 4 files). Key abstractions: mpr_container, mpr_info, mpr_status, FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES. Used by src: tab (1).

- `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- `src/media_probe.c` ranks 3 by PageRank, 0 importers, 15 symbols: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double d) { if (isfinite(d) && d > 0.0 && d <= MPR_MAX_DURATION_S) o->duration_s = d; } static void set_dims(mpr_info...
- Hotspot `tests/test_media_probe.c`: 9 symbols, 8 connections (score 0.03).
- Hotspot `include/media_probe.h`: 9 symbols, 6 connections (score 0.02).
- Surprising bridge: fuzz_media_probe.c <-> pq_seal.c (9 hops across communities).
- Key entities: file:src/media_probe.c, file:tests/test_media_probe.c, file:include/media_probe.h, file:fuzz/fuzz_media_probe.c, sym:src/media_probe.c::be32@9, sym:src/media_probe.c::be64@12, sym:src/media_probe.c::boxes@13, sym:src/media_probe.c::ebml_float@107
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 3.

## tools (`c15`, community, rating 0.3)

4 files under tools (py 4), mostly utility. Core file tools/guitime.py (PageRank 0.0037, imported by 3 files): guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". Key abstractions: start_display, one_run, main, phase_ms, one_page, main.

- `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- `tools/guishot.py` ranks 3 by PageRank, 0 importers, 2 symbols: guishot -- a picture of the REAL Freedom window for the README.
- Hotspot `tools/guitime.py`: 3 symbols, 11 connections (score 0.04).
- Hotspot `tools/guistall.py`: 5 symbols, 10 connections (score 0.03).
- Key entities: file:tools/guitime.py, file:tools/guistall.py, file:tools/guiscroll.py, file:tools/guishot.py, sym:tools/guiscroll.py::one_page@48, sym:tools/guiscroll.py::main@95, sym:tools/guistall.py::main@95, sym:tools/guitime.py::main@96
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 3.

## include: sha2 (`c16`, community, rating 0.2)

3 files under include (c 2, h 1), mostly utility. Core file include/sha2.h (PageRank 0.0030, imported by 3 files): sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free. Key abstractions: sha_alg, FREEDOM_SHA2_H, SHA_MAX_DIGEST, sha_digest_len, sha_alg_from_name, sha_digest. Used by src: tab (1).

- `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `tests/test_sha2.c` ranks 3 by PageRank, 0 importers, 7 symbols: test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors).
- Hotspot `tests/test_sha2.c`: 7 symbols, 10 connections (score 0.03).
- Hotspot `include/sha2.h`: 6 symbols, 5 connections (score 0.02).
- Surprising bridge: pq_seal.c <-> sha2.c (9 hops across communities).
- Key entities: file:src/sha2.c, file:include/sha2.h, file:tests/test_sha2.c, sym:src/sha2.c::ROL32@9, sym:src/sha2.c::ROR32@8, sym:src/sha2.c::ROR64@10, sym:src/sha2.c::be32@40, sym:src/sha2.c::be64@43
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 2.

## include: subreq_batch (`c17`, community, rating 0.2)

3 files under include (c 2, h 1), mostly utility. Core file include/subreq_batch.h (PageRank 0.0028, imported by 3 files): sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by... Key abstractions: sqb_req, sqb_res, SUBREQ_BATCH_H, SQB_MAX_JOBS, ok, sqb. Used by src: tab (1).

- `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by...
- `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- `tests/test_subreq_batch.c` ranks 3 by PageRank, 0 importers, 13 symbols: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Hotspot `tests/test_subreq_batch.c`: 13 symbols, 12 connections (score 0.04).
- Hotspot `src/subreq_batch.c`: 20 symbols, 7 connections (score 0.03).
- Key entities: file:src/subreq_batch.c, file:include/subreq_batch.h, file:tests/test_subreq_batch.c, sym:src/subreq_batch.c::_GNU_SOURCE@2, sym:src/subreq_batch.c::all_done_locked@164, sym:src/subreq_batch.c::batch_destroy@58, sym:src/subreq_batch.c::dup_n@37, sym:src/subreq_batch.c::job_free@51
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 2.
