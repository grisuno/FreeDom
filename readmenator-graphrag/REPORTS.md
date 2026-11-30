# GraphRAG Community Reports

Entities: 9774 | Relationships: 17637 | Communities: 19 | Themes: 7 | Text units: 9224

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

432 files in 19 communities and 7 themes. Highest-impact communities: src: css (7.0), src: tab (6.3), include: browser_ui (5.2). God nodes: gui/browser_ui.c, include/css.h, src/tab.c, src/page_view.c, src/css.c.

- [src: css] rating 7.0: `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- [src: tab] rating 6.3: `include/html_parse.h` ranks 1 by PageRank, 26 importers, 25 symbols: hp_script: One executable <script>.
- [include: browser_ui] rating 5.2: `include/scroll_req.h` ranks 1 by PageRank, 6 importers, 14 symbols: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- [include: page_view] rating 3.5: `include/page_view.h` ranks 1 by PageRank, 16 importers, 103 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- [include: http_cache] rating 2.5: `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [include: bui_chrome] rating 2.3: `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- [include: secure_fetch] rating 2.1: `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- [include: browser] rating 1.5: `include/hostblock.h` ranks 1 by PageRank, 5 importers, 10 symbols: hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) } hb_decision; typedef enum hb_status { HB_OK = 0, HB_ERR_NULL_ARG,  /* set or...
- Key entities: file:tests/test_css.c, file:src/css.c, file:tests/test_js_dom.c, file:src/tab.c, file:gui/browser_ui.c, file:include/tab.h
- Children: t0, t1, t2, t3, t4, t5, t6
- Root rating = highest community rating.

## src: css + include: svg_render +2 (`t2`, theme, rating 7.0)

Theme of 4 communities and 84 files: src: css (59 files, rating 7.0); include: svg_render (14 files, rating 1.1); include: css_counter (4 files, rating 0.8); include: pres_hints (7 files, rating 0.5).

- [src: css] `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- [src: css] `include/css_color.h` ranks 2 by PageRank, 14 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [include: svg_render] `include/image_decode.h` ranks 1 by PageRank, 7 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- [include: svg_render] `include/svg_render.h` ranks 2 by PageRank, 7 importers, 19 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- [include: css_counter] `include/css_counter.h` ranks 1 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- [include: css_counter] `fuzz/fuzz_css_counter.c` ranks 2 by PageRank, 0 importers, 1 symbols: libFuzzer harness for css_counter (spec/css_counter.md): hostile `content` and counter
- [include: pres_hints] `include/table_layout.h` ranks 1 by PageRank, 4 importers, 8 symbols: table_layout (tl_) -- used column widths of a table (automatic table layout).
- [include: pres_hints] `include/pres_hints.h` ranks 2 by PageRank, 4 importers, 10 symbols: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- Key entities: file:tests/test_css.c, file:src/css.c, file:tests/test_freedom.c, file:tests/test_image_decode.c, file:src/css_counter.c, file:include/css_counter.h, file:tests/test_table_layout.c, file:include/pres_hints.h
- Children: c2, c9, c14, c13
- Theme rating = highest child community rating.

## src: tab + include: prefetch +2 (`t3`, theme, rating 6.3)

Theme of 4 communities and 77 files: src: tab (63 files, rating 6.3); include: prefetch (8 files, rating 0.6); include: sha2 (3 files, rating 0.2); include: subreq_batch (3 files, rating 0.2).

- [src: tab] `include/html_parse.h` ranks 1 by PageRank, 26 importers, 25 symbols: hp_script: One executable <script>.
- [src: tab] `include/dom.h` ranks 2 by PageRank, 23 importers, 33 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- [include: prefetch] `include/import_map.h` ranks 1 by PageRank, 5 importers, 10 symbols: im_resolve: Resolves specifier as imported from base (the importing module's URL).
- [include: prefetch] `include/prefetch.h` ranks 2 by PageRank, 5 importers, 28 symbols: pf_ref: One scanned reference. url is the RAW attribute value (the policy-gated fetcher * resolves and validates it, exactly as it does for the worker's own request).
- [include: sha2] `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- [include: sha2] `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- [include: subreq_batch] `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by...
- [include: subreq_batch] `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- Key entities: file:tests/test_js_dom.c, file:src/tab.c, file:include/prefetch.h, file:src/prefetch.c, file:src/sha2.c, file:include/sha2.h, file:src/subreq_batch.c, file:include/subreq_batch.h
- Children: c1, c11, c15, c16
- Theme rating = highest child community rating.

## include: browser_ui + include: download +1 (`t1`, theme, rating 5.2)

Theme of 3 communities and 87 files: include: browser_ui (72 files, rating 5.2); include: download (8 files, rating 0.6); include: fb_cmdline (7 files, rating 0.5).

- [include: browser_ui] `include/scroll_req.h` ranks 1 by PageRank, 6 importers, 14 symbols: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- [include: browser_ui] `include/frame_broker.h` ranks 2 by PageRank, 4 importers, 17 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- [include: download] `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- [include: download] `include/download.h` ranks 2 by PageRank, 4 importers, 9 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- [include: fb_cmdline] `include/fb_panes.h` ranks 1 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- [include: fb_cmdline] `include/fb_cmdline.h` ranks 2 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- Key entities: file:gui/browser_ui.c, file:include/tab.h, file:tests/test_pdf_export.c, file:tests/test_download.c, file:include/fb_cmdline.h, file:include/fb_panes.h
- Children: c0, c10, c12
- Theme rating = highest child community rating.

## include: page_view + include: http_cache +2 (`t0`, theme, rating 3.5)

Theme of 4 communities and 115 files: include: page_view (43 files, rating 3.5); include: http_cache (28 files, rating 2.5); include: secure_fetch (24 files, rating 2.1); include: browser (20 files, rating 1.5).

- [include: page_view] `include/page_view.h` ranks 1 by PageRank, 16 importers, 103 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- [include: page_view] `include/flex_layout.h` ranks 2 by PageRank, 13 importers, 47 symbols: fx_item: Upper bound on items per flex line / grid columns.
- [include: http_cache] `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [include: http_cache] `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- [include: secure_fetch] `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- [include: secure_fetch] `include/secure_fetch.h` ranks 2 by PageRank, 8 importers, 48 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [include: browser] `include/hostblock.h` ranks 1 by PageRank, 5 importers, 10 symbols: hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) } hb_decision; typedef enum hb_status { HB_OK = 0, HB_ERR_NULL_ARG,  /* set or...
- [include: browser] `include/util.h` ranks 2 by PageRank, 10 importers, 6 symbols: — shared pure helpers (no I/O except where noted).
- Key entities: file:src/page_view.c, file:tests/test_page_view.c, file:src/http_cache.c, file:gui/ui_render.c, file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:src/browser.c, file:src/os_sandbox.c
- Children: c3, c5, c6, c7
- Theme rating = highest child community rating.

## include: bui_chrome + include: text_shape (`t4`, theme, rating 2.3)

Theme of 2 communities and 46 files: include: bui_chrome (30 files, rating 2.3); include: text_shape (16 files, rating 1.2).

- [include: bui_chrome] `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- [include: bui_chrome] `include/request_policy.h` ranks 2 by PageRank, 10 importers, 11 symbols: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).
- [include: text_shape] `include/webfont.h` ranks 1 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- [include: text_shape] `include/data_url.h` ranks 2 by PageRank, 9 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- Key entities: file:gui/bui_chrome.c, file:include/chrome_layout.h, file:src/text_shape.c, file:tests/test_text_shape.c
- Children: c4, c8
- Theme rating = highest child community rating.

## unassigned files (`t5`, theme, rating 0.9)

Theme of 1 communities and 20 files: unassigned files (20 files, rating 0.9).

- [unassigned files] `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- [unassigned files] `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c
- Children: c18
- Theme rating = highest child community rating.

## tools (`t6`, theme, rating 0.2)

Theme of 1 communities and 3 files: tools (3 files, rating 0.2).

- [tools] `tools/guitime.py` ranks 1 by PageRank, 2 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- [tools] `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- Key entities: file:tools/guitime.py, file:tools/guishot.py
- Children: c17
- Theme rating = highest child community rating.

## src: css (`c2`, community, rating 7.0)

59 files under src (c 40, h 19), mostly utility. Core file include/css.h (PageRank 0.0439, imported by 42 files): css_style: A resolved presentation. Key abstractions: css_status, css_align, css_display, css_justify, css_font_family, css_text_transform. Depends on include: page_view (5), src: tab (2), include: text_shape (2). Used by include: page_view (17), include: browser_ui (7), src: tab (7).

- `include/css.h` ranks 1 by PageRank, 42 importers, 148 symbols: css_style: A resolved presentation.
- `include/css_color.h` ranks 2 by PageRank, 14 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- `include/css_mq.h` ranks 3 by PageRank, 5 importers, 12 symbols: cmq_container: @container condition s[0,len) (optionally led by a container name) is SURELY true for every container no wider than max_width: it must be a pure width interval (width/inline-size comparisons joined by `and`) true at width...
- Hotspot `src/css.c`: 276 symbols, 42 connections (score 0.29).
- Hotspot `tests/test_css.c`: 374 symbols, 19 connections (score 0.26).
- 1 layer violations, e.g. test_css.c (testing) -> flex_layout.h (presentation).
- Dataflow: 6 INFERRED issues (first: DEAD_STORE in layout_grid).
- Key entities: file:tests/test_css.c, file:src/css.c, file:include/css.h, file:src/css_select.c, file:include/css_select.h, file:src/css_box.c, file:src/css_computed.c, file:src/css_mq.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 113.

## src: tab (`c1`, community, rating 6.3)

63 files under src (c 43, h 20), mostly utility. Core file include/html_parse.h (PageRank 0.0241, imported by 26 files): hp_script: One executable <script>. Key abstractions: hp_status, hp_config, hp_script, hp_stylesheet, FREEDOM_HTML_PARSE_H, max_bytes. Depends on src: css (7), include: page_view (6), include: secure_fetch (4). Used by include: page_view (12), include: browser_ui (7), src: css (2).

- `include/html_parse.h` ranks 1 by PageRank, 26 importers, 25 symbols: hp_script: One executable <script>.
- `include/dom.h` ranks 2 by PageRank, 23 importers, 33 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- `include/js_sandbox.h` ranks 3 by PageRank, 21 importers, 37 symbols: js_limits: Per-evaluation resource limits.
- Hotspot `src/tab.c`: 220 symbols, 85 connections (score 0.42).
- Hotspot `tests/test_js_dom.c`: 280 symbols, 30 connections (score 0.25).
- Dependency cycle: js_dom.h -> js_location.h -> js_dom.h.
- Dataflow: 1 INFERRED issues (first: UNCHECKED_ALLOC in fz_resolve).
- Key entities: file:tests/test_js_dom.c, file:src/tab.c, file:tests/test_tab.c, file:src/dom.c, file:src/js_dom.c, file:src/js_sandbox.c, file:tests/test_url.c, file:include/js_sandbox.h
- Rating 6.3/10 = 7 x PageRank share 0.89 + 3 x risk 0.00. Internal imports: 156.

## include: browser_ui (`c0`, community, rating 5.2)

72 files under include (c 51, h 21), mostly utility. Core file include/scroll_req.h (PageRank 0.0049, imported by 6 files): srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub. Key abstractions: srq_kind, srq_behavior, srq_block, srq_req, srq_view, FREEDOM_SCROLL_REQ_H. Depends on include: page_view (9), src: tab (7), src: css (7). Used by include: page_view (4), src: tab (3), src: css (1).

- `include/scroll_req.h` ranks 1 by PageRank, 6 importers, 14 symbols: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- `include/frame_broker.h` ranks 2 by PageRank, 4 importers, 17 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- `include/tls_impersonate.h` ranks 3 by PageRank, 5 importers, 23 symbols: ti_req: Request: parent -> helper.
- Hotspot `gui/browser_ui.c`: 784 symbols, 168 connections (score 1.00).
- Hotspot `include/tab.h`: 62 symbols, 17 connections (score 0.09).
- 2 layer violations, e.g. browser_ui.c (presentation) -> data_url.h (data_access).
- Dataflow: 41 INFERRED issues (first: UNCHECKED_ALLOC in gui_sub_perform).
- Surprising bridge: fuzz_frame_broker.c <-> sha2.c (9 hops across communities).
- Key entities: file:gui/browser_ui.c, file:include/tab.h, file:tests/test_interp.c, file:src/frame_host.c, file:include/tls_impersonate.h, file:include/interp.h, file:include/find_text.h, file:src/tls_impersonate.c
- Rating 5.2/10 = 7 x PageRank share 0.74 + 3 x risk 0.00. Internal imports: 74.

## include: page_view (`c3`, community, rating 3.5)

43 files under include (c 29, h 14), mostly utility. Core file include/page_view.h (PageRank 0.0098, imported by 16 files): pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for... Key abstractions: pv_status, pv_kind, pv_input_type, pv_form_method, pv_run, pv_box_def. Depends on src: css (17), src: tab (12), include: browser (5). Used by include: browser_ui (9), src: tab (6), src: css (5).

- `include/page_view.h` ranks 1 by PageRank, 16 importers, 103 symbols: pv_run: One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for...
- `include/flex_layout.h` ranks 2 by PageRank, 13 importers, 47 symbols: fx_item: Upper bound on items per flex line / grid columns.
- `include/render_policy.h` ranks 3 by PageRank, 9 importers, 9 symbols: rdp_caps: Render capabilities for a page.
- Hotspot `src/page_view.c`: 297 symbols, 44 connections (score 0.31).
- Hotspot `src/freedom.c`: 50 symbols, 64 connections (score 0.25).
- 14 layer violations, e.g. render_doc.c (presentation) -> data_url.h (data_access).
- Key entities: file:src/page_view.c, file:tests/test_page_view.c, file:include/page_view.h, file:tests/test_box_tree.c, file:tests/test_flex_layout.c, file:src/freedom.c, file:include/flex_layout.h, file:tests/test_box_style.c
- Rating 3.5/10 = 7 x PageRank share 0.50 + 3 x risk 0.00. Internal imports: 75.

## include: http_cache (`c5`, community, rating 2.5)

28 files under include (c 19, h 9), mostly utility. Core file include/local_store.h (PageRank 0.0139, imported by 8 files): ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len... Key abstractions: ls_aead, ls_status, FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN. Depends on src: tab (1), include: page_view (1), include: browser (1). Used by include: browser_ui (5), include: page_view (1), include: secure_fetch (1).

- `include/local_store.h` ranks 1 by PageRank, 8 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `include/zoom.h` ranks 3 by PageRank, 5 importers, 10 symbols: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Hotspot `src/http_cache.c`: 38 symbols, 20 connections (score 0.09).
- Hotspot `tests/test_profile.c`: 17 symbols, 16 connections (score 0.07).
- 4 layer violations, e.g. http_cache.h (presentation) -> local_store.h (data_access).
- Surprising bridge: pq_seal.c <-> sha2.c (9 hops across communities).
- Key entities: file:src/http_cache.c, file:gui/ui_render.c, file:src/local_store.c, file:src/prefs.c, file:include/ui.h, file:include/prefs.h, file:include/http_cache.h, file:tests/test_profile.c
- Rating 2.5/10 = 7 x PageRank share 0.36 + 3 x risk 0.00. Internal imports: 34.

## include: bui_chrome (`c4`, community, rating 2.3)

30 files under include (c 22, h 8), mostly utility. Core file include/hls.h (PageRank 0.0075, imported by 6 files): hls_segment: or variant info. Key abstractions: hls_status, hls_segment, hls_variant, hls_playlist, FREEDOM_HLS_H, hls_select_variant. Depends on src: css (3), include: page_view (3), src: tab (2). Used by include: browser_ui (5), include: page_view (3), src: tab (2).

- `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- `include/request_policy.h` ranks 2 by PageRank, 10 importers, 11 symbols: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).
- `include/video_controls.h` ranks 3 by PageRank, 5 importers, 23 symbols: vcl_layout: Lays out the bar inside the video rect (x,y,w,h).
- Hotspot `gui/browser_ui_internal.h`: 26 symbols, 15 connections (score 0.07).
- Hotspot `gui/bui_chrome.c`: 71 symbols, 5 connections (score 0.05).
- 2 layer violations, e.g. render_policy.c (presentation) -> data_url.h (data_access).
- Key entities: file:gui/bui_chrome.c, file:include/chrome_layout.h, file:gui/browser_ui_internal.h, file:include/video_controls.h, file:tests/test_hls.c, file:src/hls.c, file:src/chrome_layout.c, file:tests/test_link_nav.c
- Rating 2.3/10 = 7 x PageRank share 0.33 + 3 x risk 0.00. Internal imports: 31.

## include: secure_fetch (`c6`, community, rating 2.1)

24 files under tests (c 17, h 7), mostly utility. Core file include/anti_fp.h (PageRank 0.0112, imported by 8 files): fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against... Key abstractions: FREEDOM_ANTI_FP_H, FP_TIMER_RESOLUTION_MS, FP_USER_AGENT, FP_ACCEPT_LANGUAGE, FP_ACCEPT_LANGUAGE_HEADER, FP_ACCEPT_HEADER_NAV. Depends on src: tab (1), include: bui_chrome (1), include: http_cache (1). Used by include: browser_ui (5), src: tab (4), include: page_view (2).

- `include/anti_fp.h` ranks 1 by PageRank, 8 importers, 35 symbols: fp_accept_language_header: #define FP_SEC_FETCH_DEST_NAV  "document" #define FP_SEC_FETCH_MODE_NAV  "navigate" #define FP_SEC_FETCH_SITE_NONE "none" #define FP_SEC_FETCH_USER_ON   "?1" /* --- clocks: coarse granularity against...
- `include/secure_fetch.h` ranks 2 by PageRank, 8 importers, 48 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- `include/net_guard.h` ranks 3 by PageRank, 4 importers, 9 symbols: ng_request: #ifndef __STDC_VERSION__ #error "net_guard requires C11" #endif #ifdef __cplusplus #error "net_guard is C only" #endif typedef enum ng_verdict { NG_ALLOW = 0, NG_DENY = 1 } ng_verdict; #define NG_FAMILY_V4 4 #define...
- Hotspot `src/secure_fetch.c`: 82 symbols, 23 connections (score 0.12).
- Hotspot `include/secure_fetch.h`: 48 symbols, 13 connections (score 0.07).
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:include/secure_fetch.h, file:include/anti_fp.h, file:src/ws_hub.c, file:include/identity.h, file:src/identity.c, file:src/anti_fp.c
- Rating 2.1/10 = 7 x PageRank share 0.30 + 3 x risk 0.00. Internal imports: 25.

## include: browser (`c7`, community, rating 1.5)

20 files under include (c 13, h 7), mostly utility. Core file include/hostblock.h (PageRank 0.0056, imported by 5 files): hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) } hb_decision; typedef enum hb_status { HB_OK = 0, HB_ERR_NULL_ARG,  /* set or... Key abstractions: hb_list, hb_decision, hb_status, FREEDOM_HOSTBLOCK_H, hb_set, hb_new. Depends on src: tab (1). Used by include: page_view (5), include: browser_ui (4), src: tab (4).

- `include/hostblock.h` ranks 1 by PageRank, 5 importers, 10 symbols: hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) } hb_decision; typedef enum hb_status { HB_OK = 0, HB_ERR_NULL_ARG,  /* set or...
- `include/util.h` ranks 2 by PageRank, 10 importers, 6 symbols: — shared pure helpers (no I/O except where noted).
- `include/browser.h` ranks 3 by PageRank, 4 importers, 28 symbols: browser_closed: Transient status line (a toast, e.g. "blocked: insecure http link"). msg is copied (truncated to fit) and shown until now_ms reaches the expiry (now_ms + BROWSER_STATUS_DURATION_MS).
- Hotspot `tests/test_os_sandbox.c`: 19 symbols, 23 connections (score 0.09).
- Hotspot `src/os_sandbox.c`: 31 symbols, 17 connections (score 0.08).
- 1 layer violations, e.g. test_renderer.c (testing) -> renderer.h (presentation).
- Key entities: file:src/browser.c, file:src/os_sandbox.c, file:include/browser.h, file:tests/test_os_sandbox.c, file:tests/test_browser.c, file:tests/test_hostblock.c, file:src/media_decoder.c, file:src/hostblock.c
- Rating 1.5/10 = 7 x PageRank share 0.22 + 3 x risk 0.00. Internal imports: 19.

## include: text_shape (`c8`, community, rating 1.2)

16 files under include (c 12, h 4), mostly utility. Core file include/webfont.h (PageRank 0.0058, imported by 13 files): wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names. Key abstractions: wf_ref, wf_list, FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX. Depends on src: css (3), src: tab (1). Used by include: page_view (5), include: browser_ui (4), src: css (2).

- `include/webfont.h` ranks 1 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- `include/data_url.h` ranks 2 by PageRank, 9 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- `include/text_shape.h` ranks 3 by PageRank, 8 importers, 25 symbols: tsh_font: Font selector: a css_font_family bucket (CSS_FF_*) plus weight/slant flags.
- Hotspot `src/text_shape.c`: 75 symbols, 16 connections (score 0.10).
- Hotspot `tests/test_text_shape.c`: 28 symbols, 15 connections (score 0.07).
- Key entities: file:src/text_shape.c, file:tests/test_text_shape.c, file:include/text_shape.h, file:include/webfont.h, file:tests/test_data_url.c, file:tests/test_webfont_load.c, file:src/webfont.c, file:src/webfont_load.c
- Rating 1.2/10 = 7 x PageRank share 0.17 + 3 x risk 0.00. Internal imports: 21.

## include: svg_render (`c9`, community, rating 1.1)

14 files under include (c 10, h 4), mostly utility. Core file include/image_decode.h (PageRank 0.0075, imported by 7 files): img_pixels: A decoded bitmap that owns its pixel buffer. Key abstractions: img_format, img_status, img_pixels, FREEDOM_IMAGE_DECODE_H, guards, width. Depends on src: css (2), include: page_view (1). Used by include: browser_ui (3), src: tab (2), include: page_view (1).

- `include/image_decode.h` ranks 1 by PageRank, 7 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- `include/svg_render.h` ranks 2 by PageRank, 7 importers, 19 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- `include/svg_raster.h` ranks 3 by PageRank, 4 importers, 5 symbols: sr_sniff: 1 when the first element of the document (after BOM, whitespace, the XML * declaration, comments and a doctype) is <svg; 0 otherwise.
- Hotspot `tests/test_freedom.c`: 121 symbols, 12 connections (score 0.10).
- Hotspot `tests/test_svg_render.c`: 17 symbols, 11 connections (score 0.05).
- 1 layer violations, e.g. test_svg_render.c (testing) -> svg_render.h (presentation).
- Key entities: file:tests/test_freedom.c, file:tests/test_image_decode.c, file:src/svg_render.c, file:src/image_decode.c, file:tests/test_svg_render.c, file:include/svg_render.h, file:include/image_decode.h, file:tests/test_svg_raster.c
- Rating 1.1/10 = 7 x PageRank share 0.16 + 3 x risk 0.00. Internal imports: 15.

## unassigned files (`c18`, community, rating 0.9)

20 files under tools (py 11, sh 5, c 4), mostly utility. Core file app.py (PageRank 0.0012, imported by 0 files): Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode. Key abstractions: read_fuzz_stats, list_unique_crashes, run_freedom_headless, take_double, check_text, check_rect.

- `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- `docker_run.sh` ranks 3 by PageRank, 0 importers, 0 symbols: Thin wrapper.
- Hotspot `tests/test_site_panel.c`: 13 symbols, 7 connections (score 0.03).
- Hotspot `tools/fftime.py`: 1 symbols, 8 connections (score 0.03).
- Taint: 5 paths reach this group via subprocess, urllib.request.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c, file:tools/gen_psl.c, file:tools/ffgeom.py, file:tools/fbench.py, file:fuzz/fuzz_site_panel.c, file:tools/mutate.py, file:tools/snapshot.py
- Rating 0.9/10 = 7 x PageRank share 0.13 + 3 x risk 0.00. Internal imports: 0.

## include: css_counter (`c14`, community, rating 0.8)

4 files under include (c 3, h 1), mostly utility. Core file include/css_counter.h (PageRank 0.0167, imported by 4 files): cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive). Key abstractions: cnt_decl, cnt_style, FREEDOM_CSS_COUNTER_H, CNT_MAX_DECL, CNT_MAX_INSTANCES, CNT_NAME_MAX. Used by src: css (1).

- `include/css_counter.h` ranks 1 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- `fuzz/fuzz_css_counter.c` ranks 2 by PageRank, 0 importers, 1 symbols: libFuzzer harness for css_counter (spec/css_counter.md): hostile `content` and counter
- `src/css_counter.c` ranks 3 by PageRank, 0 importers, 35 symbols: valid_name: A <custom-ident> usable as a counter name: identifier syntax, not a CSS-wide * keyword or `none`, and short enough to be a name.
- Hotspot `src/css_counter.c`: 35 symbols, 6 connections (score 0.04).
- Hotspot `tests/test_css_counter.c`: 14 symbols, 7 connections (score 0.03).
- Key entities: file:src/css_counter.c, file:include/css_counter.h, file:tests/test_css_counter.c, file:fuzz/fuzz_css_counter.c, sym:src/css_counter.c::CNT_FIELD_SEP@14, sym:src/css_counter.c::CNT_ITEM_END@13, sym:src/css_counter.c::CNT_SEQ_MARK@12, sym:src/css_counter.c::CNT_STR_MAX@16
- Rating 0.8/10 = 7 x PageRank share 0.11 + 3 x risk 0.00. Internal imports: 3.

## include: download (`c10`, community, rating 0.6)

8 files under include (c 6, h 2), mostly utility. Core file include/pdf_export.h (PageRank 0.0048, imported by 5 files): pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row. Key abstractions: pe_status, FREEDOM_PDF_EXPORT_H, PE_NAME_MAX, PE_EXT, PE_EXT_PNG, PE_FALLBACK_NAME. Used by include: browser_ui (2).

- `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- `include/download.h` ranks 2 by PageRank, 4 importers, 9 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `fuzz/fuzz_download.c` ranks 3 by PageRank, 0 importers, 1 symbols.
- Hotspot `tests/test_pdf_export.c`: 30 symbols, 8 connections (score 0.04).
- Hotspot `tests/test_download.c`: 21 symbols, 8 connections (score 0.04).
- Key entities: file:tests/test_pdf_export.c, file:tests/test_download.c, file:src/download.c, file:include/pdf_export.h, file:include/download.h, file:src/pdf_export.c, file:fuzz/fuzz_pdf_export.c, file:fuzz/fuzz_download.c
- Rating 0.6/10 = 7 x PageRank share 0.08 + 3 x risk 0.00. Internal imports: 7.

## include: prefetch (`c11`, community, rating 0.6)

8 files under include (c 6, h 2), mostly utility. Core file include/import_map.h (PageRank 0.0046, imported by 5 files): im_resolve: Resolves specifier as imported from base (the importing module's URL). Key abstractions: FREEDOM_IMPORT_MAP_H, algorithm, IM_MAX_TEXT, IM_MAX_ENTRIES, IM_MAX_SCOPES, im_map. Depends on src: tab (1). Used by include: browser_ui (1), src: tab (1), include: page_view (1).

- `include/import_map.h` ranks 1 by PageRank, 5 importers, 10 symbols: im_resolve: Resolves specifier as imported from base (the importing module's URL).
- `include/prefetch.h` ranks 2 by PageRank, 5 importers, 28 symbols: pf_ref: One scanned reference. url is the RAW attribute value (the policy-gated fetcher * resolves and validates it, exactly as it does for the worker's own request).
- `fuzz/fuzz_import_map.c` ranks 3 by PageRank, 0 importers, 2 symbols.
- Hotspot `tests/test_prefetch.c`: 19 symbols, 11 connections (score 0.05).
- Hotspot `src/prefetch.c`: 30 symbols, 9 connections (score 0.05).
- Key entities: file:include/prefetch.h, file:src/prefetch.c, file:tests/test_prefetch.c, file:src/import_map.c, file:include/import_map.h, file:tests/test_import_map.c, file:fuzz/fuzz_import_map.c, file:fuzz/fuzz_prefetch.c
- Rating 0.6/10 = 7 x PageRank share 0.08 + 3 x risk 0.00. Internal imports: 7.

## include: fb_cmdline (`c12`, community, rating 0.5)

7 files under include (c 5, h 2), mostly utility. Core file include/fb_panes.h (PageRank 0.0037, imported by 6 files): fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties... Key abstractions: fbp_tab, FREEDOM_FB_PANES_H, FBP_SELECTOR_MAX, FBP_EXPR_MAX, fbp_tab_label, fbp_tab_from_name. Depends on src: tab (2). Used by include: browser_ui (2), src: tab (2), include: page_view (1).

- `include/fb_panes.h` ranks 1 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- `include/fb_cmdline.h` ranks 2 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- `fuzz/fuzz_fb_cmdline.c` ranks 3 by PageRank, 0 importers, 1 symbols: LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h> include "fb_cmdline.h"
- Hotspot `tests/test_fb_cmdline.c`: 7 symbols, 10 connections (score 0.04).
- Hotspot `src/fb_cmdline.c`: 13 symbols, 9 connections (score 0.04).
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in LLVMFuzzerTestOneInput).
- Key entities: file:include/fb_cmdline.h, file:include/fb_panes.h, file:tests/test_fb_panes.c, file:src/fb_cmdline.c, file:src/fb_panes.c, file:tests/test_fb_cmdline.c, file:fuzz/fuzz_fb_cmdline.c, sym:src/fb_panes.c::fbp_expr@186
- Rating 0.5/10 = 7 x PageRank share 0.07 + 3 x risk 0.00. Internal imports: 6.

## include: pres_hints (`c13`, community, rating 0.5)

7 files under include (c 5, h 2), mostly presentation. Core file include/table_layout.h (PageRank 0.0038, imported by 4 files): table_layout (tl_) -- used column widths of a table (automatic table layout). Key abstractions: tl_cell, FREEDOM_TABLE_LAYOUT_H, TL_MAX_COLS, TL_WIDTH_MAX, TL_PER_MILLE, col. Depends on src: css (2). Used by include: browser_ui (1), include: page_view (1).

- `include/table_layout.h` ranks 1 by PageRank, 4 importers, 8 symbols: table_layout (tl_) -- used column widths of a table (automatic table layout).
- `include/pres_hints.h` ranks 2 by PageRank, 4 importers, 10 symbols: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- `fuzz/fuzz_table_layout.c` ranks 3 by PageRank, 0 importers, 3 symbols: libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md).
- Hotspot `tests/test_pres_hints.c`: 14 symbols, 8 connections (score 0.04).
- Hotspot `tests/test_table_layout.c`: 14 symbols, 8 connections (score 0.04).
- 1 layer violations, e.g. test_table_layout.c (testing) -> table_layout.h (presentation).
- Key entities: file:tests/test_table_layout.c, file:include/pres_hints.h, file:tests/test_pres_hints.c, file:src/pres_hints.c, file:include/table_layout.h, file:src/table_layout.c, file:fuzz/fuzz_table_layout.c, sym:src/pres_hints.c::PH_PER_MILLE_MAX@8
- Rating 0.5/10 = 7 x PageRank share 0.07 + 3 x risk 0.00. Internal imports: 6.

## include: sha2 (`c15`, community, rating 0.2)

3 files under include (c 2, h 1), mostly utility. Core file include/sha2.h (PageRank 0.0035, imported by 3 files): sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free. Key abstractions: sha_alg, FREEDOM_SHA2_H, SHA_MAX_DIGEST, sha_digest_len, sha_alg_from_name, sha_digest. Used by src: tab (1).

- `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `tests/test_sha2.c` ranks 3 by PageRank, 0 importers, 7 symbols: test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors).
- Hotspot `tests/test_sha2.c`: 7 symbols, 10 connections (score 0.04).
- Hotspot `include/sha2.h`: 6 symbols, 5 connections (score 0.02).
- Surprising bridge: fuzz_frame_broker.c <-> sha2.c (9 hops across communities).
- Key entities: file:src/sha2.c, file:include/sha2.h, file:tests/test_sha2.c, sym:src/sha2.c::ROL32@9, sym:src/sha2.c::ROR32@8, sym:src/sha2.c::ROR64@10, sym:src/sha2.c::be32@40, sym:src/sha2.c::be64@43
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 2.

## include: subreq_batch (`c16`, community, rating 0.2)

3 files under include (c 2, h 1), mostly utility. Core file include/subreq_batch.h (PageRank 0.0033, imported by 3 files): sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by... Key abstractions: sqb_req, sqb_res, SUBREQ_BATCH_H, SQB_MAX_JOBS, ok, sqb. Used by src: tab (1).

- `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by...
- `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- `tests/test_subreq_batch.c` ranks 3 by PageRank, 0 importers, 13 symbols: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Hotspot `tests/test_subreq_batch.c`: 13 symbols, 12 connections (score 0.05).
- Hotspot `src/subreq_batch.c`: 20 symbols, 7 connections (score 0.04).
- Key entities: file:src/subreq_batch.c, file:include/subreq_batch.h, file:tests/test_subreq_batch.c, sym:src/subreq_batch.c::_GNU_SOURCE@2, sym:src/subreq_batch.c::all_done_locked@164, sym:src/subreq_batch.c::batch_destroy@58, sym:src/subreq_batch.c::dup_n@37, sym:src/subreq_batch.c::job_free@51
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 2.

## tools (`c17`, community, rating 0.2)

3 files under tools (py 3), mostly utility. Core file tools/guitime.py (PageRank 0.0032, imported by 2 files): guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". Key abstractions: start_display, one_run, main, phase_ms, one_page, main.

- `tools/guitime.py` ranks 1 by PageRank, 2 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- `tools/guishot.py` ranks 3 by PageRank, 0 importers, 2 symbols: guishot -- a picture of the REAL Freedom window for the README.
- Hotspot `tools/guitime.py`: 3 symbols, 10 connections (score 0.04).
- Hotspot `tools/guiscroll.py`: 4 symbols, 9 connections (score 0.03).
- Taint: 5 paths reach this group via subprocess.
- Key entities: file:tools/guitime.py, file:tools/guishot.py, file:tools/guiscroll.py, sym:tools/guiscroll.py::one_page@48, sym:tools/guiscroll.py::main@95, sym:tools/guitime.py::main@96, sym:tools/guiscroll.py::phase_ms@38, sym:tools/guishot.py::main@43
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 2.
