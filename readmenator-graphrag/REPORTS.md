# GraphRAG Community Reports

Entities: 13959 | Relationships: 26226 | Communities: 25 | Themes: 6 | Text units: 13159

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

680 files in 25 communities and 6 themes. Highest-impact communities: src: tab_internal (7.0), src: page_view_internal (5.9), include: tab (5.7). God nodes: gui/bui_window.h, src/tab_internal.h, include/css.h, gui/bui_shared.h, include/js_sandbox.h.

- [src: tab_internal] rating 7.0: `include/js_sandbox.h` ranks 1 by PageRank, 38 importers, 38 symbols: js_limits: Per-evaluation resource limits.
- [src: page_view_internal] rating 5.9: `include/css.h` ranks 1 by PageRank, 44 importers, 152 symbols: css_style: A resolved presentation.
- [include: tab] rating 5.7: `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 76 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [src: css_internal] rating 3.2: `include/css_color.h` ranks 1 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [src: secure_fetch] rating 2.5: `include/secure_fetch.h` ranks 1 by PageRank, 8 importers, 50 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [gui] rating 2.2: `gui/bui_shared.h` ranks 1 by PageRank, 29 importers, 423 symbols: repl_fx: void fip_clear_hits(browser_window *w); void fip_sync(browser_window *w, const rc_layout *L); void fip_reveal(browser_window *w, double content_h); void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L...
- [include: http_cache] rating 2.0: `include/local_store.h` ranks 1 by PageRank, 9 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [src: frame_host] rating 1.6: `include/freebug.h` ranks 1 by PageRank, 15 importers, 18 symbols: fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *...
- Key entities: file:tests/test_js_dom.c, file:src/tab_internal.h, file:tests/test_css.c, file:tests/test_page_view.c, file:gui/bui_window.h, file:include/tab.h
- Children: t0, t1, t2, t3, t4, t5
- Root rating = highest community rating.

## src: tab_internal + include: mse_player +6 (`t1`, theme, rating 7.0)

Theme of 8 communities and 179 files: src: tab_internal (104 files, rating 7.0); include: mse_player (28 files, rating 1.5); src: tab_parent (26 files, rating 1.2); src: tab_child_ev (7 files, rating 0.3); include: media_probe (4 files, rating 0.2); include: sel_syntax (4 files, rating 0.2); include: sha2 (3 files, rating 0.1); include: subreq_batch (3 files, rating 0.1).

- [src: tab_internal] `include/js_sandbox.h` ranks 1 by PageRank, 38 importers, 38 symbols: js_limits: Per-evaluation resource limits.
- [src: tab_internal] `include/html_parse.h` ranks 2 by PageRank, 28 importers, 26 symbols: hp_script: One executable <script>.
- [include: mse_player] `include/mse_store.h` ranks 1 by PageRank, 4 importers, 20 symbols: mst_remove: Copies a media segment in.
- [include: mse_player] `include/mse_wire.h` ranks 2 by PageRank, 6 importers, 22 symbols: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t  flags; int64_t   pos_us; uint64_t  bytes;              /* held by the named...
- [src: tab_parent] `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- [src: tab_parent] `include/media_convert.h` ranks 2 by PageRank, 4 importers, 8 symbols: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on. * 0 when a dimension is out of 1..MCV_MAX_DIM.
- [src: tab_child_ev] `include/webcrypto.h` ranks 1 by PageRank, 5 importers, 26 symbols: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- [src: tab_child_ev] `include/js_crypto.h` ranks 2 by PageRank, 2 importers, 2 symbols: js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).
- Key entities: file:tests/test_js_dom.c, file:src/tab_internal.h, file:tests/test_tab.c, file:src/mse_player.c, file:src/tab_parent.c, file:src/tab.c, file:src/webcrypto.c, file:src/tab_child_ev.c
- Children: c0, c8, c10, c17, c19, c20, c22, c23
- Theme rating = highest child community rating.

## src: page_view_internal + src: css_internal +3 (`t2`, theme, rating 5.9)

Theme of 5 communities and 149 files: src: page_view_internal (76 files, rating 5.9); src: css_internal (46 files, rating 3.2); src: svg_render (15 files, rating 0.8); include: pres_hints (7 files, rating 0.3); src: page_view (5 files, rating 0.2).

- [src: page_view_internal] `include/css.h` ranks 1 by PageRank, 44 importers, 152 symbols: css_style: A resolved presentation.
- [src: page_view_internal] `include/css_counter.h` ranks 2 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- [src: css_internal] `include/css_color.h` ranks 1 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [src: css_internal] `include/css_mq.h` ranks 2 by PageRank, 5 importers, 12 symbols: cmq_container: @container condition s[0,len) (optionally led by a container name) is SURELY true for every container no wider than max_width: it must be a pure width interval (width/inline-size comparisons joined by `and`) true at width...
- [src: svg_render] `include/image_decode.h` ranks 1 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- [src: svg_render] `include/svg_render.h` ranks 2 by PageRank, 7 importers, 19 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- [include: pres_hints] `include/table_layout.h` ranks 1 by PageRank, 4 importers, 8 symbols: table_layout (tl_) -- used column widths of a table (automatic table layout).
- [include: pres_hints] `include/pres_hints.h` ranks 2 by PageRank, 4 importers, 10 symbols: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- Key entities: file:tests/test_css.c, file:tests/test_page_view.c, file:src/css_internal.h, file:src/css.c, file:tests/test_freedom.c, file:src/svg_render.c, file:tests/test_table_layout.c, file:include/pres_hints.h
- Children: c2, c3, c14, c16, c18
- Theme rating = highest child community rating.

## include: tab + src: secure_fetch +3 (`t0`, theme, rating 5.7)

Theme of 5 communities and 214 files: include: tab (99 files, rating 5.7); src: secure_fetch (45 files, rating 2.5); gui (30 files, rating 2.2); include: http_cache (32 files, rating 2.0); include: download (8 files, rating 0.4).

- [include: tab] `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 76 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [include: tab] `include/tab.h` ranks 2 by PageRank, 13 importers, 80 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- [src: secure_fetch] `include/secure_fetch.h` ranks 1 by PageRank, 8 importers, 50 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [src: secure_fetch] `include/anti_fp.h` ranks 2 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- [gui] `gui/bui_shared.h` ranks 1 by PageRank, 29 importers, 423 symbols: repl_fx: void fip_clear_hits(browser_window *w); void fip_sync(browser_window *w, const rc_layout *L); void fip_reveal(browser_window *w, double content_h); void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L...
- [gui] `gui/bui_layout.h` ranks 2 by PageRank, 1 importers, 82 symbols: rc_box: One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with its author decoration, painted behind the rows it encloses.
- [include: http_cache] `include/local_store.h` ranks 1 by PageRank, 9 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- [include: http_cache] `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- Key entities: file:gui/bui_window.h, file:include/tab.h, file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:gui/bui_shared.h, file:gui/bui_layout.h, file:src/http_cache.c, file:gui/ui_render.c
- Children: c1, c4, c6, c5, c15
- Theme rating = highest child community rating.

## src: frame_host + include: bui_chrome +3 (`t3`, theme, rating 1.6)

Theme of 5 communities and 109 files: src: frame_host (29 files, rating 1.6); include: bui_chrome (26 files, rating 1.4); src: ext_api (20 files, rating 1.0); src: text_shape (17 files, rating 0.9); src: prefetch (17 files, rating 0.8).

- [src: frame_host] `include/freebug.h` ranks 1 by PageRank, 15 importers, 18 symbols: fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *...
- [src: frame_host] `include/req_meta.h` ranks 2 by PageRank, 10 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- [include: bui_chrome] `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- [include: bui_chrome] `include/request_policy.h` ranks 2 by PageRank, 12 importers, 11 symbols: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).
- [src: ext_api] `include/json_lite.h` ranks 1 by PageRank, 9 importers, 22 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- [src: ext_api] `include/dnr.h` ranks 2 by PageRank, 4 importers, 17 symbols: dnr_finish: Adds one rule-resource file (a JSON array of rules) of extension ext (0-based, the load order).
- [src: text_shape] `include/data_url.h` ranks 1 by PageRank, 13 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- [src: text_shape] `include/webfont.h` ranks 2 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- Key entities: file:src/frame_host.c, file:src/req_meta.c, file:gui/bui_chrome.c, file:include/chrome_layout.h, file:src/ext_api.c, file:src/dnr.c, file:src/text_shape.c, file:tests/test_text_shape.c
- Children: c7, c9, c11, c12, c13
- Theme rating = highest child community rating.

## unassigned files (`t4`, theme, rating 0.7)

Theme of 1 communities and 25 files: unassigned files (25 files, rating 0.7).

- [unassigned files] `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- [unassigned files] `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c
- Children: c24
- Theme rating = highest child community rating.

## tools (`t5`, theme, rating 0.2)

Theme of 1 communities and 4 files: tools (4 files, rating 0.2).

- [tools] `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- [tools] `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- Key entities: file:tools/guitime.py, file:tools/guishot.py
- Children: c21
- Theme rating = highest child community rating.

## src: tab_internal (`c0`, community, rating 7.0)

104 files under src (c 62, h 39, inc 3), mostly utility. Core file include/js_sandbox.h (PageRank 0.0206, imported by 38 files): js_limits: Per-evaluation resource limits. Key abstractions: js_status, js_limits, js_result, FREEDOM_JS_SANDBOX_H, max_source_bytes, js_context. Depends on src: page_view_internal (13), src: frame_host (10), include: mse_player (5). Used by src: page_view_internal (14), include: tab (7), src: tab_parent (6).

- `include/js_sandbox.h` ranks 1 by PageRank, 38 importers, 38 symbols: js_limits: Per-evaluation resource limits.
- `include/html_parse.h` ranks 2 by PageRank, 28 importers, 26 symbols: hp_script: One executable <script>.
- `include/dom.h` ranks 3 by PageRank, 26 importers, 35 symbols: dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: * "after this node" and "first" cannot be expressed by an element-only reference).
- Hotspot `src/tab_internal.h`: 111 symbols, 112 connections (score 0.43).
- Hotspot `tests/test_js_dom.c`: 316 symbols, 34 connections (score 0.40).
- Dependency cycle: js_dom.h -> js_location.h -> js_dom.h.
- Taint: 3 paths reach this group via input.
- Key entities: file:tests/test_js_dom.c, file:src/tab_internal.h, file:src/js_dom.c, file:src/js_sandbox.c, file:include/js_sandbox.h, file:tests/test_js_sandbox.c, file:include/dom.h, file:tests/test_url.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 240.

## src: page_view_internal (`c2`, community, rating 5.9)

76 files under src (c 53, h 23), mostly utility. Core file include/css.h (PageRank 0.0299, imported by 44 files): css_style: A resolved presentation. Key abstractions: css_status, css_align, css_display, css_justify, css_font_family, css_text_transform. Depends on src: tab_internal (14), include: tab (8), src: css_internal (6). Used by src: css_internal (21), src: tab_internal (13), include: tab (13).

- `include/css.h` ranks 1 by PageRank, 44 importers, 152 symbols: css_style: A resolved presentation.
- `include/css_counter.h` ranks 2 by PageRank, 4 importers, 20 symbols: cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- `include/css_select.h` ranks 3 by PageRank, 16 importers, 45 symbols: css_attr_match: Sub-selector for :not()/:is()/:where(): simple compounds with only * tag/.class/#id/[attr]/simple pseudo-classes, joined by descendant/child combinators.
- Hotspot `tests/test_css.c`: 381 symbols, 19 connections (score 0.42).
- Hotspot `src/page_view_internal.h`: 201 symbols, 52 connections (score 0.34).
- 16 layer violations, e.g. render_doc.c (presentation) -> data_url.h (data_access).
- Taint: 3 paths reach this group via input.
- Key entities: file:tests/test_css.c, file:tests/test_page_view.c, file:src/page_view_internal.h, file:include/css.h, file:include/page_view.h, file:src/dom.c, file:tests/test_box_tree.c, file:tests/test_flex_layout.c
- Rating 5.9/10 = 7 x PageRank share 0.84 + 3 x risk 0.00. Internal imports: 141.

## include: tab (`c1`, community, rating 5.7)

99 files under include (c 68, h 31), mostly utility. Core file gui/bui_window.h (PageRank 0.0146, imported by 1 files): ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced). Key abstractions: ui_input_state, ui_image, ui_bg_image, page_live, tab_ctx, browser_window. Depends on src: page_view_internal (13), src: frame_host (9), src: secure_fetch (8). Used by src: page_view_internal (8), src: tab_internal (2), src: frame_host (2).

- `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 76 symbols: ui_input_state: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- `include/tab.h` ranks 2 by PageRank, 13 importers, 80 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- `include/hostblock.h` ranks 3 by PageRank, 5 importers, 10 symbols: hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) } hb_decision; typedef enum hb_status { HB_OK = 0, HB_ERR_NULL_ARG,  /* set or...
- Hotspot `gui/bui_window.h`: 76 symbols, 204 connections (score 0.67).
- Hotspot `include/tab.h`: 80 symbols, 28 connections (score 0.16).
- 2 layer violations, e.g. test_js_adopt.c (testing) -> page_view.h (presentation).
- Taint: 8 paths reach this group via input.
- Key entities: file:gui/bui_window.h, file:include/tab.h, file:tests/test_frame_host.c, file:include/frame_host.h, file:tests/test_webext.c, file:include/ext_msg.h, file:include/webext_store.h, file:include/tls_impersonate.h
- Rating 5.7/10 = 7 x PageRank share 0.81 + 3 x risk 0.00. Internal imports: 113.

## src: css_internal (`c3`, community, rating 3.2)

46 files under src (c 32, h 14), mostly utility. Core file include/css_color.h (PageRank 0.0126, imported by 15 files): cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1). Key abstractions: cc_rgb, cc_status, FREEDOM_CSS_COLOR_H, b, cc_pack, CC_COLOR_CURRENT. Depends on src: page_view_internal (21), src: text_shape (1). Used by src: page_view_internal (6), include: tab (5), src: svg_render (3).

- `include/css_color.h` ranks 1 by PageRank, 15 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- `include/css_mq.h` ranks 2 by PageRank, 5 importers, 12 symbols: cmq_container: @container condition s[0,len) (optionally led by a container name) is SURELY true for every container no wider than max_width: it must be a pure width interval (width/inline-size comparisons joined by `and`) true at width...
- `include/css_decl.h` ranks 3 by PageRank, 12 importers, 15 symbols: The sheet's two string pools -- background url()s, and the ::before/::after
- Hotspot `src/css_internal.h`: 198 symbols, 48 connections (score 0.33).
- Hotspot `src/canvas2d.c`: 80 symbols, 12 connections (score 0.11).
- Taint: 2 paths reach this group via input.
- Key entities: file:src/css_internal.h, file:src/css.c, file:src/canvas2d.c, file:src/css_box.c, file:include/canvas2d.h, file:src/css_expand.c, file:src/css_expand_fx.c, file:src/css_mq.c
- Rating 3.2/10 = 7 x PageRank share 0.46 + 3 x risk 0.00. Internal imports: 71.

## src: secure_fetch (`c4`, community, rating 2.5)

45 files under src (c 32, h 13), mostly utility. Core file include/secure_fetch.h (PageRank 0.0049, imported by 8 files): sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function. Key abstractions: sf_status, sf_policy, sf_chain_info, sf_proxy_type, sf_config, sf_response. Depends on src: tab_internal (1), src: page_view_internal (1), include: http_cache (1). Used by include: tab (8), src: tab_internal (4), src: page_view_internal (2).

- `include/secure_fetch.h` ranks 1 by PageRank, 8 importers, 50 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- `include/anti_fp.h` ranks 2 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- `include/identity.h` ranks 3 by PageRank, 7 importers, 22 symbols: idn_defaults: typedef struct idn_config { char   user_agent[IDN_UA_MAX];  /* "" = FP_USER_AGENT char   languages[IDN_LANG_MAX]; /* "" = the anti_fp default; comma-separated tags int    geo_mode;                /* idn_geo_mode double...
- Hotspot `src/secure_fetch.c`: 91 symbols, 27 connections (score 0.17).
- Hotspot `tests/test_secure_fetch.c`: 64 symbols, 19 connections (score 0.12).
- 2 layer violations, e.g. test_about_page.c (testing) -> about_page.h (presentation).
- Surprising bridge: fuzz_style_set.c <-> fuzz_wire_identity.c (11 hops across communities).
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:include/secure_fetch.h, file:src/browser.c, file:include/anti_fp.h, file:include/browser.h, file:src/settings_page.c, file:tests/test_browser.c
- Rating 2.5/10 = 7 x PageRank share 0.35 + 3 x risk 0.00. Internal imports: 46.

## gui (`c6`, community, rating 2.2)

30 files under gui (c 28, h 2), mostly utility. Core file gui/bui_shared.h (PageRank 0.0184, imported by 29 files): repl_fx: void fip_clear_hits(browser_window *w); void fip_sync(browser_window *w, const rc_layout *L); void fip_reveal(browser_window *w, double content_h); void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L... Key abstractions: repl_fx, FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. Depends on include: tab (1). Used by include: http_cache (1).

- `gui/bui_shared.h` ranks 1 by PageRank, 29 importers, 423 symbols: repl_fx: void fip_clear_hits(browser_window *w); void fip_sync(browser_window *w, const rc_layout *L); void fip_reveal(browser_window *w, double content_h); void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L...
- `gui/bui_layout.h` ranks 2 by PageRank, 1 importers, 82 symbols: rc_box: One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with its author decoration, painted behind the rows it encloses.
- `gui/browser_ui.c` ranks 3 by PageRank, 0 importers, 47 symbols: now_ms: Owns the window lifecycle: shm buffers, the redraw entry point, the pointer, the seat/registry wiring and the public API (include/ui.h).
- Hotspot `gui/bui_shared.h`: 423 symbols, 31 connections (score 0.49).
- Hotspot `gui/bui_layout.h`: 82 symbols, 3 connections (score 0.09).
- Dataflow: 48 INFERRED issues (first: DEAD_STORE in paint_box_borders).
- Key entities: file:gui/bui_shared.h, file:gui/bui_layout.h, file:gui/bui_load.c, file:gui/bui_items.c, file:gui/bui_fetch.c, file:gui/bui_nav.c, file:gui/bui_keys.c, file:gui/browser_ui.c
- Rating 2.2/10 = 7 x PageRank share 0.32 + 3 x risk 0.00. Internal imports: 29.

## include: http_cache (`c5`, community, rating 2.0)

32 files under include (c 22, h 10), mostly utility. Core file include/local_store.h (PageRank 0.0105, imported by 9 files): ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len... Key abstractions: ls_aead, ls_status, FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN. Depends on src: page_view_internal (2), src: tab_internal (1), gui (1). Used by include: tab (5), src: page_view_internal (1), src: secure_fetch (1).

- `include/local_store.h` ranks 1 by PageRank, 9 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `include/zoom.h` ranks 3 by PageRank, 5 importers, 10 symbols: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Hotspot `src/http_cache.c`: 38 symbols, 20 connections (score 0.09).
- Hotspot `gui/ui_render.c`: 29 symbols, 13 connections (score 0.07).
- 4 layer violations, e.g. http_cache.h (presentation) -> local_store.h (data_access).
- Key entities: file:src/http_cache.c, file:gui/ui_render.c, file:src/local_store.c, file:src/prefs.c, file:include/ui.h, file:include/prefs.h, file:include/http_cache.h, file:tests/test_profile.c
- Rating 2.0/10 = 7 x PageRank share 0.28 + 3 x risk 0.00. Internal imports: 39.

## src: frame_host (`c7`, community, rating 1.6)

29 files under src (c 21, h 8), mostly utility. Core file include/freebug.h (PageRank 0.0054, imported by 15 files): fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *... Key abstractions: fb_level, fb_entry, fb_buffer, FREEDOM_FREEBUG_H, level, FB_MAX_ENTRIES. Depends on include: tab (2), src: page_view_internal (1), include: bui_chrome (1). Used by src: tab_internal (10), include: tab (9), src: page_view_internal (2).

- `include/freebug.h` ranks 1 by PageRank, 15 importers, 18 symbols: fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated). file/line/col are an optional source location (developer aid): file is NULL and line/col 0 when the location is unknown (e.g. a plain *...
- `include/req_meta.h` ranks 2 by PageRank, 10 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- `include/frame_broker.h` ranks 3 by PageRank, 8 importers, 22 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- Hotspot `src/frame_host.c`: 54 symbols, 17 connections (score 0.10).
- Hotspot `include/freebug.h`: 18 symbols, 16 connections (score 0.06).
- Taint: 1 paths reach this group via input.
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in LLVMFuzzerTestOneInput).
- Key entities: file:src/frame_host.c, file:src/req_meta.c, file:include/freebug.h, file:include/frame_broker.h, file:include/req_meta.h, file:include/fb_cmdline.h, file:include/popup_link.h, file:include/fb_panes.h
- Rating 1.6/10 = 7 x PageRank share 0.23 + 3 x risk 0.00. Internal imports: 30.

## include: mse_player (`c8`, community, rating 1.5)

28 files under include (c 18, h 10), mostly utility. Core file include/mse_store.h (PageRank 0.0054, imported by 4 files): mst_remove: Copies a media segment in. Key abstractions: mst_init, mst_seg, mst_store, mst_status, mst_range, FREEDOM_MSE_STORE_H. Depends on src: tab_internal (5), src: page_view_internal (3), include: tab (1). Used by include: tab (7), src: tab_internal (5), src: page_view_internal (1).

- `include/mse_store.h` ranks 1 by PageRank, 4 importers, 20 symbols: mst_remove: Copies a media segment in.
- `include/mse_wire.h` ranks 2 by PageRank, 6 importers, 22 symbols: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t  flags; int64_t   pos_us; uint64_t  bytes;              /* held by the named...
- `include/media_frames.h` ranks 3 by PageRank, 9 importers, 20 symbols: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md).
- Hotspot `tests/test_tab.c`: 233 symbols, 35 connections (score 0.32).
- Hotspot `src/mse_player.c`: 51 symbols, 15 connections (score 0.09).
- Taint: 2 paths reach this group via input.
- Key entities: file:tests/test_tab.c, file:src/mse_player.c, file:src/fmp4.c, file:include/media_frames.h, file:include/mse_wire.h, file:tests/test_css_import.c, file:include/css_import.h, file:include/mse_store.h
- Rating 1.5/10 = 7 x PageRank share 0.22 + 3 x risk 0.00. Internal imports: 31.

## include: bui_chrome (`c9`, community, rating 1.4)

26 files under include (c 19, h 7), mostly utility. Core file include/hls.h (PageRank 0.0048, imported by 6 files): hls_segment: or variant info. Key abstractions: hls_status, hls_segment, hls_variant, hls_playlist, FREEDOM_HLS_H, hls_select_variant. Depends on src: page_view_internal (3), src: css_internal (1), src: text_shape (1). Used by include: tab (5), src: page_view_internal (3), src: tab_internal (1).

- `include/hls.h` ranks 1 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- `include/request_policy.h` ranks 2 by PageRank, 12 importers, 11 symbols: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).
- `include/app_menu.h` ranks 3 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- Hotspot `gui/bui_chrome.c`: 71 symbols, 5 connections (score 0.08).
- Hotspot `gui/browser_ui_internal.h`: 28 symbols, 18 connections (score 0.08).
- 2 layer violations, e.g. render_policy.c (presentation) -> data_url.h (data_access).
- Key entities: file:gui/bui_chrome.c, file:include/chrome_layout.h, file:gui/browser_ui_internal.h, file:include/app_menu.h, file:include/video_controls.h, file:tests/test_hls.c, file:src/chrome_layout.c, file:src/hls.c
- Rating 1.4/10 = 7 x PageRank share 0.21 + 3 x risk 0.00. Internal imports: 26.

## src: tab_parent (`c10`, community, rating 1.2)

26 files under src (c 19, h 7), mostly utility. Core file include/gl_wire.h (PageRank 0.0043, imported by 10 files): glw_reply: or GLW_ERR_SIZE on allocation failure. Key abstractions: glw_status, glw_op, glw_ukind, glw_cmd, glw_hdr, glw_reply. Depends on src: tab_internal (6), src: page_view_internal (2), include: mse_player (1). Used by src: tab_internal (2), src: page_view_internal (1).

- `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- `include/media_convert.h` ranks 2 by PageRank, 4 importers, 8 symbols: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on. * 0 when a dimension is out of 1..MCV_MAX_DIM.
- `include/os_sandbox.h` ranks 3 by PageRank, 6 importers, 15 symbols: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0, OS_ERR_UNSUPPORTED, /* not Linux/x86_64, or seccomp-bpf / Landlock / namespaces unavailable OS_ERR_PRCTL,       /* prctl(NO_NEW_PRIVS) or...
- Hotspot `src/os_sandbox.c`: 49 symbols, 18 connections (score 0.10).
- Hotspot `tests/test_os_sandbox.c`: 24 symbols, 23 connections (score 0.09).
- 1 layer violations, e.g. test_renderer.c (testing) -> renderer.h (presentation).
- Key entities: file:src/tab_parent.c, file:src/tab.c, file:src/os_sandbox.c, file:include/gl_wire.h, file:tests/test_os_sandbox.c, file:src/media_decoder.c, file:src/gpu_exec.c, file:src/gl_wire.c
- Rating 1.2/10 = 7 x PageRank share 0.17 + 3 x risk 0.00. Internal imports: 29.

## src: ext_api (`c11`, community, rating 1.0)

20 files under src (c 15, h 5), mostly utility. Core file include/json_lite.h (PageRank 0.0037, imported by 9 files): jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else). Key abstractions: FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH, JSL_COMMENTS. Depends on include: tab (1), src: page_view_internal (1), src: frame_host (1). Used by include: tab (4), src: tab_internal (2), src: page_view_internal (1).

- `include/json_lite.h` ranks 1 by PageRank, 9 importers, 22 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- `include/dnr.h` ranks 2 by PageRank, 4 importers, 17 symbols: dnr_finish: Adds one rule-resource file (a JSON array of rules) of extension ext (0-based, the load order).
- `include/webext.h` ranks 3 by PageRank, 9 importers, 37 symbols: wx_cscript: WX_OK = 0, WX_ERR_NULL, WX_ERR_JSON, WX_ERR_VERSION, WX_ERR_SHAPE, WX_ERR_OOM } wx_status; /* WX_RUN_BG: a background script (spec/ext_background.md), run in the extension's own worker. typedef enum { WX_RUN_START = 0...
- Hotspot `src/webext_store.c`: 51 symbols, 21 connections (score 0.11).
- Hotspot `src/ext_api.c`: 72 symbols, 9 connections (score 0.09).
- 1 layer violations, e.g. test_ext_api.c (testing) -> ext_api.h (presentation).
- Key entities: file:src/ext_api.c, file:src/dnr.c, file:src/webext_store.c, file:src/webext.c, file:include/webext.h, file:src/json_lite.c, file:include/ext_api.h, file:include/json_lite.h
- Rating 1.0/10 = 7 x PageRank share 0.14 + 3 x risk 0.00. Internal imports: 25.

## src: text_shape (`c12`, community, rating 0.9)

17 files under src (c 13, h 4), mostly utility. Core file include/data_url.h (PageRank 0.0041, imported by 13 files): du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN... Key abstractions: du_status, FREEDOM_DATA_URL_H, allocation, DU_MAX_ENCODED_LEN, du_is_data_url, worker. Depends on src: page_view_internal (4), src: tab_internal (1), include: tab (1). Used by src: page_view_internal (6), include: tab (4), src: tab_internal (2).

- `include/data_url.h` ranks 1 by PageRank, 13 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- `include/webfont.h` ranks 2 by PageRank, 13 importers, 17 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- `include/text_shape.h` ranks 3 by PageRank, 8 importers, 25 symbols: tsh_font: Font selector: a css_font_family bucket (CSS_FF_*) plus weight/slant flags.
- Hotspot `src/text_shape.c`: 82 symbols, 16 connections (score 0.12).
- Hotspot `tests/test_text_shape.c`: 30 symbols, 15 connections (score 0.07).
- Key entities: file:src/text_shape.c, file:tests/test_text_shape.c, file:include/text_shape.h, file:include/webfont.h, file:tests/test_data_url.c, file:tests/test_webfont_load.c, file:src/webfont.c, file:src/webfont_load.c
- Rating 0.9/10 = 7 x PageRank share 0.12 + 3 x risk 0.00. Internal imports: 22.

## src: prefetch (`c13`, community, rating 0.8)

17 files under src (c 13, h 4), mostly utility. Core file include/link_nav.h (PageRank 0.0029, imported by 9 files): ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for * agent-friendly structured output. Key abstractions: ln_action, ln_target_kind, ln_block_reason, ln_result, ln_status, FREEDOM_LINK_NAV_H. Depends on src: tab_internal (4), include: tab (1), src: frame_host (1). Used by src: tab_internal (2), include: tab (2), src: page_view_internal (2).

- `include/link_nav.h` ranks 1 by PageRank, 9 importers, 11 symbols: ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for * agent-friendly structured output.
- `include/import_map.h` ranks 2 by PageRank, 5 importers, 10 symbols: im_resolve: Resolves specifier as imported from base (the importing module's URL).
- `include/prefetch.h` ranks 3 by PageRank, 6 importers, 28 symbols: pf_ref: One scanned reference. url is the RAW attribute value (the policy-gated fetcher * resolves and validates it, exactly as it does for the worker's own request).
- Hotspot `src/prefetch.c`: 30 symbols, 11 connections (score 0.06).
- Hotspot `src/page_load.c`: 16 symbols, 12 connections (score 0.05).
- Key entities: file:include/prefetch.h, file:src/prefetch.c, file:tests/test_prefetch.c, file:src/import_map.c, file:tests/test_link_nav.c, file:src/page_load.c, file:include/link_nav.h, file:tests/test_link_preview.c
- Rating 0.8/10 = 7 x PageRank share 0.12 + 3 x risk 0.00. Internal imports: 17.

## src: svg_render (`c14`, community, rating 0.8)

15 files under src (c 11, h 4), mostly utility. Core file include/image_decode.h (PageRank 0.0048, imported by 8 files): img_pixels: A decoded bitmap that owns its pixel buffer. Key abstractions: img_format, img_status, img_pixels, FREEDOM_IMAGE_DECODE_H, guards, width. Depends on src: tab_internal (3), src: css_internal (3), src: page_view_internal (2). Used by include: tab (3), src: tab_internal (2), src: page_view_internal (1).

- `include/image_decode.h` ranks 1 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- `include/svg_render.h` ranks 2 by PageRank, 7 importers, 19 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- `include/svg_raster.h` ranks 3 by PageRank, 5 importers, 5 symbols: sr_sniff: 1 when the first element of the document (after BOM, whitespace, the XML * declaration, comments and a doctype) is <svg; 0 otherwise.
- Hotspot `tests/test_freedom.c`: 121 symbols, 13 connections (score 0.15).
- Hotspot `src/js_canvas.c`: 43 symbols, 21 connections (score 0.10).
- 1 layer violations, e.g. test_svg_render.c (testing) -> svg_render.h (presentation).
- Key entities: file:tests/test_freedom.c, file:src/svg_render.c, file:src/js_canvas.c, file:tests/test_image_decode.c, file:src/image_decode.c, file:tests/test_svg_render.c, file:include/svg_render.h, file:include/image_decode.h
- Rating 0.8/10 = 7 x PageRank share 0.12 + 3 x risk 0.00. Internal imports: 17.

## unassigned files (`c24`, community, rating 0.7)

25 files under tools (py 15, sh 5, c 4, js 1), mostly utility. Core file app.py (PageRank 0.0007, imported by 0 files): Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode. Key abstractions: read_fuzz_stats, list_unique_crashes, run_freedom_headless, take_double, check_text, check_rect.

- `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- `docker_run.sh` ranks 3 by PageRank, 0 importers, 0 symbols: Thin wrapper.
- Hotspot `tools/idl_dump.js`: 1 symbols, 13 connections (score 0.04).
- Hotspot `tests/test_site_panel.c`: 13 symbols, 7 connections (score 0.03).
- Taint: 1 paths reach this group via subprocess.
- Key entities: file:tools/pngdiff.c, file:tests/test_site_panel.c, file:tools/ffgeom.py, file:tools/gen_psl.c, file:tools/fbench.py, file:tools/mutate.py, file:tools/snapshot.py, file:tools/csplit.py
- Rating 0.7/10 = 7 x PageRank share 0.11 + 3 x risk 0.00. Internal imports: 0.

## include: download (`c15`, community, rating 0.4)

8 files under include (c 6, h 2), mostly utility. Core file include/pdf_export.h (PageRank 0.0030, imported by 5 files): pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row. Key abstractions: pe_status, FREEDOM_PDF_EXPORT_H, PE_NAME_MAX, PE_EXT, PE_EXT_PNG, PE_FALLBACK_NAME. Used by include: tab (2).

- `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- `include/download.h` ranks 2 by PageRank, 4 importers, 9 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `fuzz/fuzz_download.c` ranks 3 by PageRank, 0 importers, 1 symbols.
- Hotspot `tests/test_pdf_export.c`: 30 symbols, 8 connections (score 0.05).
- Hotspot `tests/test_download.c`: 21 symbols, 8 connections (score 0.04).
- Key entities: file:tests/test_pdf_export.c, file:tests/test_download.c, file:src/download.c, file:include/pdf_export.h, file:include/download.h, file:src/pdf_export.c, file:fuzz/fuzz_pdf_export.c, file:fuzz/fuzz_download.c
- Rating 0.4/10 = 7 x PageRank share 0.06 + 3 x risk 0.00. Internal imports: 7.

## include: pres_hints (`c16`, community, rating 0.3)

7 files under include (c 5, h 2), mostly presentation. Core file include/table_layout.h (PageRank 0.0024, imported by 4 files): table_layout (tl_) -- used column widths of a table (automatic table layout). Key abstractions: tl_cell, FREEDOM_TABLE_LAYOUT_H, TL_MAX_COLS, TL_WIDTH_MAX, TL_PER_MILLE, col. Depends on src: page_view_internal (1), src: css_internal (1). Used by include: tab (1), src: page_view_internal (1).

- `include/table_layout.h` ranks 1 by PageRank, 4 importers, 8 symbols: table_layout (tl_) -- used column widths of a table (automatic table layout).
- `include/pres_hints.h` ranks 2 by PageRank, 4 importers, 10 symbols: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- `fuzz/fuzz_table_layout.c` ranks 3 by PageRank, 0 importers, 3 symbols: libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md).
- Hotspot `tests/test_pres_hints.c`: 14 symbols, 8 connections (score 0.04).
- Hotspot `tests/test_table_layout.c`: 14 symbols, 8 connections (score 0.04).
- 1 layer violations, e.g. test_table_layout.c (testing) -> table_layout.h (presentation).
- Key entities: file:tests/test_table_layout.c, file:include/pres_hints.h, file:tests/test_pres_hints.c, file:src/pres_hints.c, file:include/table_layout.h, file:src/table_layout.c, file:fuzz/fuzz_table_layout.c, sym:src/pres_hints.c::PH_PER_MILLE_MAX@8
- Rating 0.3/10 = 7 x PageRank share 0.05 + 3 x risk 0.00. Internal imports: 6.

## src: tab_child_ev (`c17`, community, rating 0.3)

7 files under src (c 5, h 2), mostly utility. Core file include/webcrypto.h (PageRank 0.0031, imported by 5 files): webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes. Key abstractions: FREEDOM_WEBCRYPTO_H, WCR_MAX_SCALAR, WCR_MAX_POINT, WCR_MAX_DER, WCR_MAX_DIGEST, wcr_scalar_len. Depends on src: tab_internal (2). Used by src: tab_internal (1).

- `include/webcrypto.h` ranks 1 by PageRank, 5 importers, 26 symbols: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- `include/js_crypto.h` ranks 2 by PageRank, 2 importers, 2 symbols: js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).
- `fuzz/fuzz_webcrypto.c` ranks 3 by PageRank, 0 importers, 4 symbols: webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to
- Hotspot `src/webcrypto.c`: 26 symbols, 12 connections (score 0.06).
- Hotspot `src/js_crypto.c`: 22 symbols, 9 connections (score 0.05).
- Key entities: file:src/webcrypto.c, file:src/tab_child_ev.c, file:include/webcrypto.h, file:src/js_crypto.c, file:tests/test_webcrypto.c, file:fuzz/fuzz_webcrypto.c, file:include/js_crypto.h, sym:include/webcrypto.h::FREEDOM_WEBCRYPTO_H@4
- Rating 0.3/10 = 7 x PageRank share 0.05 + 3 x risk 0.00. Internal imports: 6.

## src: page_view (`c18`, community, rating 0.2)

5 files under src (c 4, h 1), mostly utility. Core file include/style_set.h (PageRank 0.0029, imported by 4 files): Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER Key abstractions: FREEDOM_STYLE_SET_H, sts_keep_mask, lower_ascii, oracle_layer, LLVMFuzzerTestOneInput, round_pct. Depends on src: page_view_internal (1).

- `include/style_set.h` ranks 1 by PageRank, 4 importers, 2 symbols: Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER
- `fuzz/fuzz_style_set.c` ranks 2 by PageRank, 0 importers, 3 symbols: libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md).
- `src/page_view.c` ranks 3 by PageRank, 0 importers, 112 symbols: round_pct: Rounds a font-size percent to int, clamped to the same window one declaration gets.
- Hotspot `src/page_view.c`: 112 symbols, 4 connections (score 0.12).
- Hotspot `tests/test_style_set.c`: 6 symbols, 9 connections (score 0.03).
- Surprising bridge: fuzz_style_set.c <-> fuzz_wire_identity.c (11 hops across communities).
- Key entities: file:src/page_view.c, file:tests/test_style_set.c, file:src/style_set.c, file:include/style_set.h, file:fuzz/fuzz_style_set.c, sym:src/page_view.c::_POSIX_C_SOURCE@7, sym:src/page_view.c::adopted_tail@1603, sym:src/page_view.c::annotate_replaced_run@1507
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 4.

## include: media_probe (`c19`, community, rating 0.2)

4 files under include (c 3, h 1), mostly utility. Core file include/media_probe.h (PageRank 0.0027, imported by 4 files). Key abstractions: mpr_container, mpr_info, mpr_status, FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES. Used by src: tab_internal (1).

- `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- `src/media_probe.c` ranks 3 by PageRank, 0 importers, 15 symbols: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double d) { if (isfinite(d) && d > 0.0 && d <= MPR_MAX_DURATION_S) o->duration_s = d; } static void set_dims(mpr_info...
- Hotspot `tests/test_media_probe.c`: 9 symbols, 8 connections (score 0.03).
- Hotspot `include/media_probe.h`: 9 symbols, 6 connections (score 0.03).
- Key entities: file:src/media_probe.c, file:tests/test_media_probe.c, file:include/media_probe.h, file:fuzz/fuzz_media_probe.c, sym:src/media_probe.c::be32@9, sym:src/media_probe.c::be64@12, sym:src/media_probe.c::boxes@13, sym:src/media_probe.c::ebml_float@107
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 3.

## include: sel_syntax (`c20`, community, rating 0.2)

4 files under include (c 3, h 1), mostly utility. Core file include/sel_syntax.h (PageRank 0.0026, imported by 4 files): sel_syntax (sx_) -- is a selectors string well formed? Key abstractions: FREEDOM_SEL_SYNTAX_H, SX_MAX_DEPTH, sx_valid, LLVMFuzzerTestOneInput, sx_in, FAIL. Used by src: tab_internal (1).

- `include/sel_syntax.h` ranks 1 by PageRank, 4 importers, 3 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- `fuzz/fuzz_sel_syntax.c` ranks 2 by PageRank, 0 importers, 1 symbols: sel_syntax (spec/sel_syntax.md) over hostile selector strings.
- `src/sel_syntax.c` ranks 3 by PageRank, 0 importers, 20 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- Hotspot `tests/test_sel_syntax.c`: 8 symbols, 8 connections (score 0.03).
- Hotspot `src/sel_syntax.c`: 20 symbols, 3 connections (score 0.03).
- Key entities: file:src/sel_syntax.c, file:tests/test_sel_syntax.c, file:include/sel_syntax.h, file:fuzz/fuzz_sel_syntax.c, sym:src/sel_syntax.c::escape@37, sym:src/sel_syntax.c::FAIL@9, sym:src/sel_syntax.c::attribute@139, sym:src/sel_syntax.c::balanced@86
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 3.

## tools (`c21`, community, rating 0.2)

4 files under tools (py 4), mostly utility. Core file tools/guitime.py (PageRank 0.0026, imported by 3 files): guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". Key abstractions: start_display, one_run, main, phase_ms, one_page, main.

- `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- `tools/guishot.py` ranks 3 by PageRank, 0 importers, 2 symbols: guishot -- a picture of the REAL Freedom window for the README.
- Hotspot `tools/guitime.py`: 3 symbols, 11 connections (score 0.04).
- Hotspot `tools/guistall.py`: 5 symbols, 10 connections (score 0.03).
- Key entities: file:tools/guitime.py, file:tools/guishot.py, file:tools/guistall.py, file:tools/guiscroll.py, sym:tools/guiscroll.py::one_page@48, sym:tools/guiscroll.py::main@95, sym:tools/guistall.py::main@95, sym:tools/guitime.py::main@96
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 3.

## include: sha2 (`c22`, community, rating 0.1)

3 files under include (c 2, h 1), mostly utility. Core file include/sha2.h (PageRank 0.0021, imported by 3 files): sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free. Key abstractions: sha_alg, FREEDOM_SHA2_H, SHA_MAX_DIGEST, sha_digest_len, sha_alg_from_name, sha_digest. Used by src: tab_internal (1).

- `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `tests/test_sha2.c` ranks 3 by PageRank, 0 importers, 7 symbols: test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors).
- Hotspot `tests/test_sha2.c`: 7 symbols, 10 connections (score 0.04).
- Hotspot `src/sha2.c`: 15 symbols, 3 connections (score 0.02).
- Key entities: file:src/sha2.c, file:include/sha2.h, file:tests/test_sha2.c, sym:src/sha2.c::ROL32@9, sym:src/sha2.c::ROR32@8, sym:src/sha2.c::ROR64@10, sym:src/sha2.c::be32@40, sym:src/sha2.c::be64@43
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.

## include: subreq_batch (`c23`, community, rating 0.1)

3 files under include (c 2, h 1), mostly utility. Core file include/subreq_batch.h (PageRank 0.0020, imported by 3 files): sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest... Key abstractions: sqb_req, sqb_res, SUBREQ_BATCH_H, SQB_MAX_JOBS, ok, sqb. Used by src: tab_internal (1).

- `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest...
- `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- `tests/test_subreq_batch.c` ranks 3 by PageRank, 0 importers, 13 symbols: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Hotspot `tests/test_subreq_batch.c`: 13 symbols, 12 connections (score 0.05).
- Hotspot `src/subreq_batch.c`: 20 symbols, 7 connections (score 0.04).
- Key entities: file:include/subreq_batch.h, file:src/subreq_batch.c, file:tests/test_subreq_batch.c, sym:src/subreq_batch.c::_GNU_SOURCE@2, sym:src/subreq_batch.c::all_done_locked@170, sym:src/subreq_batch.c::batch_destroy@59, sym:src/subreq_batch.c::dup_n@38, sym:src/subreq_batch.c::job_free@52
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.
