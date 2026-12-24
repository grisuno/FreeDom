# GraphRAG Community Reports

Entities: 18547 | Relationships: 35115 | Communities: 24 | Themes: 6 | Text units: 17580

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

879 files in 24 communities and 6 themes. Highest-impact communities: src: tab_internal (7.0), src: css_internal (5.4), include: bui_window (4.7). God nodes: gui/bui_window.h, gui/bui_shared.h, src/tab_internal.h, include/css.h, include/js_sandbox.h.

- [src: tab_internal] rating 7.0: `include/js_sandbox.h` ranks 1 by PageRank, 49 importers, 42 symbols: js_limits: Per-evaluation resource limits.
- [src: css_internal] rating 5.4: `include/css.h` ranks 1 by PageRank, 50 importers, 177 symbols: css_style: A resolved presentation.
- [include: bui_window] rating 4.7: `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 87 symbols: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [gui] rating 4.0: `gui/bui_shared.h` ranks 1 by PageRank, 50 importers, 708 symbols: ext_entry: void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x, double y, int shift); void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown int...
- [src: page_view_internal] rating 3.8: `include/css_motion.h` ranks 1 by PageRank, 5 importers, 42 symbols: cmo_css: uint32_t mask;              /* CMO_G_* set here float    v[CMO_NV]; } cmo_vals; enum { CMO_E_BEZIER, CMO_E_LINEAR, CMO_E_STEPS }; enum { CMO_S_END, CMO_S_START, CMO_S_NONE, CMO_S_BOTH }; typedef struct cmo_ease { uint8_t kind...
- [src: ext_api] rating 2.8: `include/json_lite.h` ranks 1 by PageRank, 19 importers, 23 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- [src: secure_fetch] rating 2.3: `include/secure_fetch.h` ranks 1 by PageRank, 9 importers, 54 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [src: svg_render] rating 1.6: `include/freedom_config.h` ranks 1 by PageRank, 18 importers, 65 symbols.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:tests/test_css.c, file:src/css_internal.h, file:gui/bui_window.h, file:include/tab.h
- Children: t0, t1, t2, t3, t4, t5
- Root rating = highest community rating.

## src: tab_internal + src: js_crypto +5 (`t1`, theme, rating 7.0)

Theme of 7 communities and 158 files: src: tab_internal (131 files, rating 7.0); src: js_crypto (9 files, rating 0.4); include: media_probe (4 files, rating 0.2); include: sel_syntax (4 files, rating 0.2); include: text_codec (4 files, rating 0.2); include: sha2 (3 files, rating 0.1); include: subreq_batch (3 files, rating 0.1).

- [src: tab_internal] `include/js_sandbox.h` ranks 1 by PageRank, 49 importers, 42 symbols: js_limits: Per-evaluation resource limits.
- [src: tab_internal] `include/html_parse.h` ranks 2 by PageRank, 28 importers, 26 symbols: hp_script: One executable <script>.
- [src: js_crypto] `include/webcrypto.h` ranks 1 by PageRank, 6 importers, 26 symbols: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- [src: js_crypto] `include/webcrypto_rsa.h` ranks 2 by PageRank, 5 importers, 19 symbols: webcrypto_rsa (wrs_) -- the RSA half of crypto.subtle (spec/webcrypto.md, "RSA"), over bytes.
- [include: media_probe] `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- [include: media_probe] `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- [include: sel_syntax] `include/sel_syntax.h` ranks 1 by PageRank, 4 importers, 3 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- [include: sel_syntax] `fuzz/fuzz_sel_syntax.c` ranks 2 by PageRank, 0 importers, 1 symbols: sel_syntax (spec/sel_syntax.md) over hostile selector strings.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:src/js_crypto.c, file:src/webcrypto.c, file:src/media_probe.c, file:tests/test_media_probe.c, file:src/sel_syntax.c, file:tests/test_sel_syntax.c
- Children: c0, c14, c16, c17, c18, c20, c21
- Theme rating = highest child community rating.

## src: css_internal + include: bui_window +8 (`t0`, theme, rating 5.4)

Theme of 10 communities and 542 files: src: css_internal (87 files, rating 5.4); include: bui_window (112 files, rating 4.7); gui (81 files, rating 4.0); src: ext_api (58 files, rating 2.8); src: secure_fetch (53 files, rating 2.3); src: svg_render (37 files, rating 1.6); src: bui_chrome (28 files, rating 1.5); include: http_cache (32 files, rating 1.5); src: page_view (32 files, rating 1.2); src: frame_host (22 files, rating 0.8).

- [src: css_internal] `include/css.h` ranks 1 by PageRank, 50 importers, 177 symbols: css_style: A resolved presentation.
- [src: css_internal] `include/css_color.h` ranks 2 by PageRank, 16 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- [include: bui_window] `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 87 symbols: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [include: bui_window] `include/tab.h` ranks 2 by PageRank, 16 importers, 86 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- [gui] `gui/bui_shared.h` ranks 1 by PageRank, 50 importers, 708 symbols: ext_entry: void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x, double y, int shift); void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown int...
- [gui] `include/file_picker.h` ranks 2 by PageRank, 5 importers, 17 symbols: fpk_accepts: } fpk_entry; typedef enum fpk_part { FPK_OUTSIDE = 0, FPK_PANEL, FPK_UP, FPK_PATH, FPK_PLACE, FPK_ROW, FPK_ALL, FPK_CANCEL, FPK_OPEN } fpk_part; typedef struct fpk_layout { chl_rect panel, title, up, path, places, list...
- [src: ext_api] `include/json_lite.h` ranks 1 by PageRank, 19 importers, 23 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- [src: ext_api] `include/req_meta.h` ranks 2 by PageRank, 13 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- Key entities: file:tests/test_css.c, file:src/css_internal.h, file:gui/bui_window.h, file:include/tab.h, file:gui/bui_shared.h, file:gui/bui_layout.h, file:src/ext_api.c, file:gui/bui_load.c
- Children: c2, c1, c3, c5, c6, c7, c10, c9, c8, c13
- Theme rating = highest child community rating.

## src: page_view_internal + src: mse_player +2 (`t2`, theme, rating 3.8)

Theme of 4 communities and 129 files: src: page_view_internal (75 files, rating 3.8); src: mse_player (24 files, rating 1.0); src: tab_parent (23 files, rating 0.8); include: fb_cmdline (7 files, rating 0.3).

- [src: page_view_internal] `include/css_motion.h` ranks 1 by PageRank, 5 importers, 42 symbols: cmo_css: uint32_t mask;              /* CMO_G_* set here float    v[CMO_NV]; } cmo_vals; enum { CMO_E_BEZIER, CMO_E_LINEAR, CMO_E_STEPS }; enum { CMO_S_END, CMO_S_START, CMO_S_NONE, CMO_S_BOTH }; typedef struct cmo_ease { uint8_t kind...
- [src: page_view_internal] `include/page_view.h` ranks 2 by PageRank, 20 importers, 169 symbols: Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md).
- [src: mse_player] `include/mse_store.h` ranks 1 by PageRank, 4 importers, 20 symbols: mst_remove: Copies a media segment in.
- [src: mse_player] `include/mse_wire.h` ranks 2 by PageRank, 6 importers, 22 symbols: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t  flags; int64_t   pos_us; uint64_t  bytes;              /* held by the named...
- [src: tab_parent] `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- [src: tab_parent] `include/os_sandbox.h` ranks 2 by PageRank, 6 importers, 15 symbols: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0, OS_ERR_UNSUPPORTED, /* not Linux/x86_64, or seccomp-bpf / Landlock / namespaces unavailable OS_ERR_PRCTL,       /* prctl(NO_NEW_PRIVS) or...
- [include: fb_cmdline] `include/fb_panes.h` ranks 1 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- [include: fb_cmdline] `include/fb_cmdline.h` ranks 2 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- Key entities: file:tests/test_page_view.c, file:src/page_view_internal.h, file:src/mse_player.c, file:src/media_decoder.c, file:src/tab_parent.c, file:src/tab.c, file:include/fb_cmdline.h, file:include/fb_panes.h
- Children: c4, c11, c12, c15
- Theme rating = highest child community rating.

## unassigned files (`t3`, theme, rating 1.0)

Theme of 1 communities and 43 files: unassigned files (43 files, rating 1.0).

- [unassigned files] `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- [unassigned files] `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- Key entities: file:src/shims/svg_dom.js, file:src/shims/waapi.js
- Children: c23
- Theme rating = highest child community rating.

## src/shims (`t5`, theme, rating 0.5)

Theme of 1 communities and 3 files: src/shims (3 files, rating 0.5).

- [src/shims] `src/shims/clone.js` ranks 1 by PageRank, 4 importers, 12 symbols: Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and windows.
- [src/shims] `src/shims/platform.js` ranks 2 by PageRank, 2 importers, 69 symbols: Smaller interfaces a page expects from a current browser (spec/js_web.md 7).
- Key entities: file:src/shims/platform.js, file:src/shims/worker.js
- Children: c22
- Theme rating = highest child community rating.

## tools (`t4`, theme, rating 0.2)

Theme of 1 communities and 4 files: tools (4 files, rating 0.2).

- [tools] `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- [tools] `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- Key entities: file:tools/guitime.py, file:tools/guishot.py
- Children: c19
- Theme rating = highest child community rating.

## src: tab_internal (`c0`, community, rating 7.0)

131 files under src (c 76, h 52, inc 3), mostly utility. Core file include/js_sandbox.h (PageRank 0.0231, imported by 49 files): js_limits: Per-evaluation resource limits. Key abstractions: js_status, js_limits, js_result, FREEDOM_JS_SANDBOX_H, max_source_bytes, js_context. Depends on include: bui_window (7), src: css_internal (7), src: svg_render (7). Used by include: bui_window (11), src: page_view_internal (11), src: svg_render (6).

- `include/js_sandbox.h` ranks 1 by PageRank, 49 importers, 42 symbols: js_limits: Per-evaluation resource limits.
- `include/html_parse.h` ranks 2 by PageRank, 28 importers, 26 symbols: hp_script: One executable <script>.
- `include/dom.h` ranks 3 by PageRank, 28 importers, 46 symbols: dom_ns: /* Node at the given document-order position, or DOM_NODE_NONE if out of range. dom_node_id dom_node_at(const dom_index *idx, size_t position); /* --- navigation (element-only; DOM_NODE_NONE at boundaries) --- dom_node_id...
- Hotspot `tests/test_js_dom.c`: 354 symbols, 40 connections (score 0.25).
- Hotspot `src/tab_internal.h`: 123 symbols, 129 connections (score 0.23).
- Dependency cycle: js_dom.h -> js_location.h -> js_dom.h.
- Taint: 4 paths reach this group via input.
- Key entities: file:tests/test_js_dom.c, file:tests/test_tab.c, file:src/tab_internal.h, file:src/js_dom.c, file:src/js_sandbox.c, file:include/js_sandbox.h, file:include/dom.h, file:tests/test_js_native.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 303.

## src: css_internal (`c2`, community, rating 5.4)

87 files under src (c 63, h 24), mostly utility. Core file include/css.h (PageRank 0.0253, imported by 50 files): css_style: A resolved presentation. Key abstractions: css_status, css_align, css_display, css_justify, css_font_family, css_text_transform. Depends on src: page_view_internal (10), src: tab_internal (3), src: page_view (2). Used by src: page_view_internal (16), include: bui_window (8), src: tab_internal (7).

- `include/css.h` ranks 1 by PageRank, 50 importers, 177 symbols: css_style: A resolved presentation.
- `include/css_color.h` ranks 2 by PageRank, 16 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- `include/css_select.h` ranks 3 by PageRank, 17 importers, 57 symbols: css_attr_match: Sub-selector for :not()/:is()/:where(): simple compounds with only * tag/.class/#id/[attr]/simple pseudo-classes, joined by descendant/child combinators.
- Hotspot `tests/test_css.c`: 395 symbols, 19 connections (score 0.25).
- Hotspot `include/css.h`: 177 symbols, 59 connections (score 0.18).
- 1 layer violations, e.g. test_css.c (testing) -> flex_layout.h (presentation).
- Taint: 4 paths reach this group via input.
- Surprising bridge: fuzz_css_nest.c <-> fuzz_wire_identity.c (10 hops across communities).
- Key entities: file:tests/test_css.c, file:src/css_internal.h, file:include/css.h, file:src/css.c, file:src/dom.c, file:src/canvas2d.c, file:src/css_select.c, file:src/css_box.c
- Rating 5.4/10 = 7 x PageRank share 0.77 + 3 x risk 0.00. Internal imports: 148.

## include: bui_window (`c1`, community, rating 4.7)

112 files under include (c 79, h 33), mostly utility. Core file gui/bui_window.h (PageRank 0.0085, imported by 1 files): field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced). Key abstractions: field_box, ui_input_state, ui_image, ui_bg_image, page_live, tab_ctx. Depends on src: page_view_internal (13), src: tab_internal (11), src: ext_api (11). Used by src: tab_internal (7), src: page_view_internal (7), src: frame_host (2).

- `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 87 symbols: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- `include/tab.h` ranks 2 by PageRank, 16 importers, 86 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- `include/scroll_req.h` ranks 3 by PageRank, 8 importers, 14 symbols: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- Hotspot `gui/bui_window.h`: 87 symbols, 220 connections (score 0.33).
- Hotspot `include/tab.h`: 86 symbols, 31 connections (score 0.09).
- 3 layer violations, e.g. test_ext_host.c (testing) -> ext_api.h (presentation).
- Taint: 6 paths reach this group via input.
- Key entities: file:gui/bui_window.h, file:include/tab.h, file:tests/test_webext.c, file:tests/test_frame_host.c, file:include/webext_store.h, file:include/frame_host.h, file:src/ext_host.c, file:src/canvas_text.c
- Rating 4.7/10 = 7 x PageRank share 0.68 + 3 x risk 0.00. Internal imports: 129.

## gui (`c3`, community, rating 4.0)

81 files under gui (c 69, h 12), mostly utility. Core file gui/bui_shared.h (PageRank 0.0207, imported by 50 files): ext_entry: void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x, double y, int shift); void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown int... Key abstractions: ext_entry, addons_removed, ext_req, ext_hdr_ask, grid_cell, repl_fx. Depends on src: css_internal (3), src: page_view_internal (3), src: tab_internal (2). Used by include: bui_window (6), src: svg_render (2), src: bui_chrome (2).

- `gui/bui_shared.h` ranks 1 by PageRank, 50 importers, 708 symbols: ext_entry: void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x, double y, int shift); void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown int...
- `include/file_picker.h` ranks 2 by PageRank, 5 importers, 17 symbols: fpk_accepts: } fpk_entry; typedef enum fpk_part { FPK_OUTSIDE = 0, FPK_PANEL, FPK_UP, FPK_PATH, FPK_PLACE, FPK_ROW, FPK_ALL, FPK_CANCEL, FPK_OPEN } fpk_part; typedef struct fpk_layout { chl_rect panel, title, up, path, places, list...
- `gui/bui_layout.h` ranks 3 by PageRank, 1 importers, 90 symbols: rc_view: on the baseline instead of glyphs, and text/len are unused.
- Hotspot `gui/bui_shared.h`: 708 symbols, 54 connections (score 0.47).
- Hotspot `gui/bui_layout.h`: 90 symbols, 5 connections (score 0.06).
- 2 layer violations, e.g. test_about_page.c (testing) -> about_page.h (presentation).
- Dataflow: 44 INFERRED issues (first: DEAD_STORE in from_rgba).
- Key entities: file:gui/bui_shared.h, file:gui/bui_layout.h, file:gui/bui_items.c, file:gui/bui_settings.c, file:src/settings_page.c, file:gui/bui_hit.c, file:gui/bui_fetch.c, file:src/browser.c
- Rating 4.0/10 = 7 x PageRank share 0.57 + 3 x risk 0.00. Internal imports: 85.

## src: page_view_internal (`c4`, community, rating 3.8)

75 files under src (c 54, h 21), mostly utility. Core file include/css_motion.h (PageRank 0.0100, imported by 5 files): cmo_css: uint32_t mask;              /* CMO_G_* set here float    v[CMO_NV]; } cmo_vals; enum { CMO_E_BEZIER, CMO_E_LINEAR, CMO_E_STEPS }; enum { CMO_S_END, CMO_S_START, CMO_S_NONE, CMO_S_BOTH }; typedef struct cmo_ease { uint8_t kind... Key abstractions: cmo_vals, cmo_ease, cmo_css, cmo_stop, cmo_kf, cmo_node. Depends on src: css_internal (16), src: tab_internal (11), include: bui_window (7). Used by include: bui_window (13), src: css_internal (10), src: tab_internal (6).

- `include/css_motion.h` ranks 1 by PageRank, 5 importers, 42 symbols: cmo_css: uint32_t mask;              /* CMO_G_* set here float    v[CMO_NV]; } cmo_vals; enum { CMO_E_BEZIER, CMO_E_LINEAR, CMO_E_STEPS }; enum { CMO_S_END, CMO_S_START, CMO_S_NONE, CMO_S_BOTH }; typedef struct cmo_ease { uint8_t kind...
- `include/page_view.h` ranks 2 by PageRank, 20 importers, 169 symbols: Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md).
- `src/page_view_internal.h` ranks 3 by PageRank, 14 importers, 249 symbols: pv_ptrmap: A small open-addressed map pointer -> int: the per-element verdict on a generated box (-2 display:none, -1 no box, >= 0 its box id), so the pseudo's cascade runs ONCE per element even though every text node of it asks.
- Hotspot `src/page_view_internal.h`: 249 symbols, 58 connections (score 0.21).
- Hotspot `tests/test_page_view.c`: 297 symbols, 32 connections (score 0.21).
- 18 layer violations, e.g. page_view.h (presentation) -> data_refs.h (data_access).
- Taint: 3 paths reach this group via input.
- Dataflow: 1 INFERRED issues (first: DEAD_STORE in shorthand).
- Key entities: file:tests/test_page_view.c, file:src/page_view_internal.h, file:include/page_view.h, file:tests/test_box_tree.c, file:tests/test_flex_layout.c, file:src/freedom.c, file:src/pv_style.c, file:src/pv_container.c
- Rating 3.8/10 = 7 x PageRank share 0.54 + 3 x risk 0.00. Internal imports: 108.

## src: ext_api (`c5`, community, rating 2.8)

58 files under src (c 42, h 16), mostly utility. Core file include/json_lite.h (PageRank 0.0098, imported by 19 files): jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else). Key abstractions: FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH, JSL_COMMENTS. Depends on src: tab_internal (4), src: secure_fetch (3), src: css_internal (2). Used by include: bui_window (11), src: tab_internal (2), src: secure_fetch (2).

- `include/json_lite.h` ranks 1 by PageRank, 19 importers, 23 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- `include/req_meta.h` ranks 2 by PageRank, 13 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- `include/ext_menu.h` ranks 3 by PageRank, 6 importers, 23 symbols: xu_ctx: #define XU_ID_MAX       256u    /* bytes of an id, as JSON #define XU_LABEL_MAX    160u /* Contexts of an item, and what a click is on. enum { XU_PAGE = 1, XU_SELECTION = 2, XU_LINK = 4, XU_EDITABLE = 8, XU_IMAGE = 16, XU_VIDEO...
- Hotspot `src/ext_api.c`: 115 symbols, 16 connections (score 0.09).
- Hotspot `src/webext_store.c`: 69 symbols, 25 connections (score 0.07).
- 3 layer violations, e.g. ext_action.c (presentation) -> data_url.h (data_access).
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in gui_sub_deliver).
- Key entities: file:src/ext_api.c, file:gui/bui_load.c, file:src/webext_store.c, file:src/webext.c, file:src/dnr.c, file:src/dnr_regex.c, file:include/webext.h, file:src/web_request.c
- Rating 2.8/10 = 7 x PageRank share 0.40 + 3 x risk 0.00. Internal imports: 88.

## src: secure_fetch (`c6`, community, rating 2.3)

53 files under src (c 38, h 15), mostly utility. Core file include/secure_fetch.h (PageRank 0.0040, imported by 9 files): sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function. Key abstractions: sf_status, sf_policy, sf_chain_info, sf_proxy_type, sf_xfer_phase, sf_config. Depends on src: tab_internal (3), src: ext_api (2), src: page_view_internal (1). Used by include: bui_window (8), src: tab_internal (6), src: page_view_internal (4).

- `include/secure_fetch.h` ranks 1 by PageRank, 9 importers, 54 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- `include/anti_fp.h` ranks 2 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- `include/hls.h` ranks 3 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- Hotspot `src/secure_fetch.c`: 107 symbols, 31 connections (score 0.10).
- Hotspot `tests/test_secure_fetch.c`: 64 symbols, 19 connections (score 0.06).
- 1 layer violations, e.g. render_policy.c (presentation) -> data_url.h (data_access).
- Surprising bridge: fuzz_css_nest.c <-> fuzz_wire_identity.c (10 hops across communities).
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:include/secure_fetch.h, file:include/anti_fp.h, file:src/ws_hub.c, file:include/wire_identity.h, file:tests/test_request_flow.c, file:include/request_policy.h
- Rating 2.3/10 = 7 x PageRank share 0.32 + 3 x risk 0.00. Internal imports: 57.

## src: svg_render (`c7`, community, rating 1.6)

37 files under src (c 28, h 9), mostly utility. Core file include/freedom_config.h (PageRank 0.0052, imported by 18 files). Key abstractions: FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS, FC_MOTION_GEOM_MS. Depends on src: tab_internal (6), src: css_internal (6), src: page_view_internal (4). Used by src: tab_internal (7), src: page_view_internal (6), include: bui_window (5).

- `include/freedom_config.h` ranks 1 by PageRank, 18 importers, 65 symbols.
- `include/image_decode.h` ranks 2 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- `include/data_url.h` ranks 3 by PageRank, 17 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- Hotspot `tests/test_freedom.c`: 153 symbols, 13 connections (score 0.10).
- Hotspot `include/freedom_config.h`: 65 symbols, 18 connections (score 0.06).
- 3 layer violations, e.g. bui_pagemenu.c (presentation) -> data_url.h (data_access).
- Key entities: file:tests/test_freedom.c, file:src/svg_render.c, file:include/freedom_config.h, file:src/js_canvas.c, file:tests/test_image_decode.c, file:include/svg_render.h, file:src/js_wasm.c, file:tests/test_svg_render.c
- Rating 1.6/10 = 7 x PageRank share 0.22 + 3 x risk 0.00. Internal imports: 45.

## src: bui_chrome (`c10`, community, rating 1.5)

28 files under src (c 21, h 7), mostly utility. Core file include/chrome_layout.h (PageRank 0.0126, imported by 6 files): chl_set_actions: Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width. Key abstractions: chl_status, chl_rect, chl_part, chl_layout, chl_find_part, chl_findbar. Depends on src: css_internal (3), src: tab_internal (2), gui (2). Used by include: bui_window (3), gui (1).

- `include/chrome_layout.h` ranks 1 by PageRank, 6 importers, 50 symbols: chl_set_actions: Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `include/app_menu.h` ranks 2 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- `include/web_store.h` ranks 3 by PageRank, 4 importers, 8 symbols: cws_item_id: #include <stddef.h> #include <stdint.h> #define CWS_ID_LEN      32u #define CWS_URL_MAX     320u #define CWS_MAX_PROOFS  16u     /* signatures looked at in one package typedef enum cws_status { CWS_OK = 0, CWS_ERR_FORMAT...
- Hotspot `gui/bui_chrome.c`: 82 symbols, 5 connections (score 0.05).
- Hotspot `gui/bui_addons.c`: 49 symbols, 13 connections (score 0.04).
- 2 layer violations, e.g. test_chrome_layout.c (testing) -> chrome_layout.h (presentation).
- Key entities: file:gui/bui_chrome.c, file:gui/bui_addons.c, file:include/chrome_layout.h, file:gui/browser_ui_internal.h, file:src/ext_prompt.c, file:include/app_menu.h, file:src/chrome_layout.c, file:include/ext_prompt.h
- Rating 1.5/10 = 7 x PageRank share 0.21 + 3 x risk 0.00. Internal imports: 29.

## include: http_cache (`c9`, community, rating 1.5)

32 files under include (c 22, h 10), mostly utility. Core file include/local_store.h (PageRank 0.0080, imported by 9 files): ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len... Key abstractions: ls_aead, ls_status, FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN. Depends on src: tab_internal (2), gui (1), src: page_view_internal (1). Used by include: bui_window (5), src: page_view_internal (1), src: secure_fetch (1).

- `include/local_store.h` ranks 1 by PageRank, 9 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- `include/prefs.h` ranks 2 by PageRank, 7 importers, 18 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `include/zoom.h` ranks 3 by PageRank, 5 importers, 10 symbols: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Hotspot `src/http_cache.c`: 38 symbols, 20 connections (score 0.05).
- Hotspot `gui/ui_render.c`: 29 symbols, 13 connections (score 0.03).
- 4 layer violations, e.g. http_cache.h (presentation) -> local_store.h (data_access).
- Key entities: file:src/http_cache.c, file:gui/ui_render.c, file:src/local_store.c, file:src/prefs.c, file:include/ui.h, file:gui/bui_ext.c, file:include/prefs.h, file:include/http_cache.h
- Rating 1.5/10 = 7 x PageRank share 0.22 + 3 x risk 0.00. Internal imports: 39.

## src: page_view (`c8`, community, rating 1.2)

32 files under src (c 24, h 7, inc 1), mostly utility. Core file include/webfont.h (PageRank 0.0031, imported by 15 files): wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names. Key abstractions: wf_ref, wf_list, FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX. Depends on src: tab_internal (4), src: css_internal (3), src: page_view_internal (2). Used by src: page_view_internal (5), include: bui_window (4), src: tab_internal (3).

- `include/webfont.h` ranks 1 by PageRank, 15 importers, 19 symbols: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- `include/css_import.h` ranks 2 by PageRank, 7 importers, 17 symbols: ci_scan: Reads the leading @import rules of css[0,len) into out (at most cap).
- `include/import_map.h` ranks 3 by PageRank, 5 importers, 10 symbols: im_resolve: Resolves specifier as imported from base (the importing module's URL).
- Hotspot `src/text_shape.c`: 104 symbols, 18 connections (score 0.08).
- Hotspot `src/page_view.c`: 122 symbols, 10 connections (score 0.08).
- Key entities: file:src/page_view.c, file:src/text_shape.c, file:tests/test_text_shape.c, file:include/text_shape.h, file:include/prefetch.h, file:src/prefetch.c, file:include/webfont.h, file:tests/test_prefetch.c
- Rating 1.2/10 = 7 x PageRank share 0.17 + 3 x risk 0.00. Internal imports: 37.

## src: mse_player (`c11`, community, rating 1.0)

24 files under src (c 15, h 9), mostly utility. Core file include/mse_store.h (PageRank 0.0042, imported by 4 files): mst_remove: Copies a media segment in. Key abstractions: mst_init, mst_seg, mst_store, mst_status, mst_range, FREEDOM_MSE_STORE_H. Depends on src: tab_internal (2), src: page_view_internal (2), src: tab_parent (1). Used by include: bui_window (5), src: tab_internal (3), src: page_view_internal (1).

- `include/mse_store.h` ranks 1 by PageRank, 4 importers, 20 symbols: mst_remove: Copies a media segment in.
- `include/mse_wire.h` ranks 2 by PageRank, 6 importers, 22 symbols: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t  flags; int64_t   pos_us; uint64_t  bytes;              /* held by the named...
- `include/media_convert.h` ranks 3 by PageRank, 4 importers, 8 symbols: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on. * 0 when a dimension is out of 1..MCV_MAX_DIM.
- Hotspot `src/mse_player.c`: 51 symbols, 15 connections (score 0.05).
- Hotspot `src/media_decoder.c`: 26 symbols, 20 connections (score 0.04).
- Taint: 2 paths reach this group via input.
- Surprising bridge: fuzz_fmp4.c <-> fuzz_wire_identity.c (10 hops across communities).
- Key entities: file:src/mse_player.c, file:src/media_decoder.c, file:src/fmp4.c, file:include/mse_wire.h, file:include/mse_store.h, file:tests/test_mse.c, file:tests/test_media_frames.c, file:include/media_decoder.h
- Rating 1.0/10 = 7 x PageRank share 0.15 + 3 x risk 0.00. Internal imports: 25.

## unassigned files (`c23`, community, rating 1.0)

43 files under tools (py 19, js 13, c 6, sh 5), mostly utility. Core file app.py (PageRank 0.0006, imported by 0 files): Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode. Key abstractions: read_fuzz_stats, list_unique_crashes, run_freedom_headless, take_double, check_text, check_rect.

- `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- `docker_run.sh` ranks 3 by PageRank, 0 importers, 0 symbols: Thin wrapper.
- Hotspot `src/shims/svg_dom.js`: 94 symbols, 469 connections (score 0.65).
- Hotspot `src/shims/waapi.js`: 77 symbols, 310 connections (score 0.44).
- Taint: 1 paths reach this group via subprocess.
- Key entities: file:src/shims/svg_dom.js, file:src/shims/waapi.js, file:src/shims/tracks.js, file:src/shims/top_layer.js, file:src/shims/perf.js, file:src/shims/xpath.js, file:tests/test_flow_details.c, file:tools/pngdiff.c
- Rating 1.0/10 = 7 x PageRank share 0.14 + 3 x risk 0.00. Internal imports: 0.

## src: tab_parent (`c12`, community, rating 0.8)

23 files under src (c 16, h 7), mostly utility. Core file include/gl_wire.h (PageRank 0.0033, imported by 10 files): glw_reply: or GLW_ERR_SIZE on allocation failure. Key abstractions: glw_status, glw_op, glw_ukind, glw_cmd, glw_hdr, glw_reply. Depends on src: tab_internal (6), src: page_view_internal (1), src: ext_api (1). Used by src: tab_internal (2), gui (1), src: page_view_internal (1).

- `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 34 symbols: glw_reply: or GLW_ERR_SIZE on allocation failure.
- `include/os_sandbox.h` ranks 2 by PageRank, 6 importers, 15 symbols: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0, OS_ERR_UNSUPPORTED, /* not Linux/x86_64, or seccomp-bpf / Landlock / namespaces unavailable OS_ERR_PRCTL,       /* prctl(NO_NEW_PRIVS) or...
- `include/gpu_proc.h` ranks 3 by PageRank, 7 importers, 12 symbols: gpu_status: Parent side: gpu_client spawns the process lazily (fork + exec of this binary with --gpu-process, so it inherits none of the browser's memory), sends one validated stream (gl_wire) per call and reads the replies under a...
- Hotspot `src/tab_parent.c`: 78 symbols, 8 connections (score 0.05).
- Hotspot `src/os_sandbox.c`: 49 symbols, 18 connections (score 0.05).
- 1 layer violations, e.g. test_renderer.c (testing) -> renderer.h (presentation).
- Key entities: file:src/tab_parent.c, file:src/tab.c, file:src/os_sandbox.c, file:include/gl_wire.h, file:src/tab_child_js.c, file:tests/test_os_sandbox.c, file:src/gpu_exec.c, file:src/gl_wire.c
- Rating 0.8/10 = 7 x PageRank share 0.12 + 3 x risk 0.00. Internal imports: 27.

## src: frame_host (`c13`, community, rating 0.8)

22 files under src (c 16, h 6), mostly utility. Core file include/frame_broker.h (PageRank 0.0027, imported by 8 files): fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL. Key abstractions: fbk_rel, fbk_verdict, fbk_frame, fbk_table, FREEDOM_FRAME_BROKER_H, FBK_MAX_FRAMES. Depends on src: tab_internal (4), include: bui_window (2), src: page_view_internal (1). Used by include: bui_window (5), src: tab_internal (2), src: page_view_internal (1).

- `include/frame_broker.h` ranks 1 by PageRank, 8 importers, 22 symbols: fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1 if out does not fit or args are NULL.
- `include/link_nav.h` ranks 2 by PageRank, 10 importers, 11 symbols: ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for * agent-friendly structured output.
- `include/link_preview.h` ranks 3 by PageRank, 4 importers, 6 symbols.
- Hotspot `src/frame_host.c`: 63 symbols, 21 connections (score 0.06).
- Hotspot `include/frame_broker.h`: 22 symbols, 9 connections (score 0.02).
- Key entities: file:src/frame_host.c, file:include/frame_broker.h, file:tests/test_link_nav.c, file:include/popup_link.h, file:include/link_nav.h, file:tests/test_link_preview.c, file:tests/test_video_pick.c, file:src/link_nav.c
- Rating 0.8/10 = 7 x PageRank share 0.12 + 3 x risk 0.00. Internal imports: 23.

## src/shims (`c22`, community, rating 0.5)

3 files under src/shims (js 3), mostly utility. Core file src/shims/clone.js (PageRank 0.0055, imported by 4 files): Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and windows. Key abstractions: of, fail, plain, platform, kind, transfers.

- `src/shims/clone.js` ranks 1 by PageRank, 4 importers, 12 symbols: Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and windows.
- `src/shims/platform.js` ranks 2 by PageRank, 2 importers, 69 symbols: Smaller interfaces a page expects from a current browser (spec/js_web.md 7).
- `src/shims/worker.js` ranks 3 by PageRank, 0 importers, 25 symbols: Dedicated workers (HTML 10, spec/js_worker.md).
- Hotspot `src/shims/platform.js`: 69 symbols, 351 connections (score 0.49).
- Hotspot `src/shims/clone.js`: 12 symbols, 158 connections (score 0.21).
- Dependency cycle: clone.js -> platform.js -> clone.js.
- Key entities: file:src/shims/platform.js, file:src/shims/worker.js, file:src/shims/clone.js, sym:src/shims/platform.js::delete@79, sym:src/shims/platform.js::keys@80, sym:src/shims/clone.js::clone@63, sym:src/shims/worker.js::terminate@54, sym:src/shims/platform.js::add@77
- Rating 0.5/10 = 7 x PageRank share 0.07 + 3 x risk 0.00. Internal imports: 6.

## src: js_crypto (`c14`, community, rating 0.4)

9 files under src (c 6, h 3), mostly utility. Core file include/webcrypto.h (PageRank 0.0032, imported by 6 files): webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes. Key abstractions: FREEDOM_WEBCRYPTO_H, WCR_MAX_SCALAR, WCR_MAX_POINT, WCR_MAX_DER, WCR_MAX_DIGEST, wcr_scalar_len. Depends on src: tab_internal (2). Used by src: tab_internal (1).

- `include/webcrypto.h` ranks 1 by PageRank, 6 importers, 26 symbols: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- `include/webcrypto_rsa.h` ranks 2 by PageRank, 5 importers, 19 symbols: webcrypto_rsa (wrs_) -- the RSA half of crypto.subtle (spec/webcrypto.md, "RSA"), over bytes.
- `include/js_crypto.h` ranks 3 by PageRank, 2 importers, 2 symbols: js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).
- Hotspot `src/webcrypto.c`: 26 symbols, 14 connections (score 0.03).
- Hotspot `src/js_crypto.c`: 31 symbols, 11 connections (score 0.03).
- Key entities: file:src/js_crypto.c, file:src/webcrypto.c, file:src/tab_child_ev.c, file:include/webcrypto.h, file:include/webcrypto_rsa.h, file:src/webcrypto_rsa.c, file:tests/test_webcrypto.c, file:fuzz/fuzz_webcrypto.c
- Rating 0.4/10 = 7 x PageRank share 0.05 + 3 x risk 0.00. Internal imports: 12.

## include: fb_cmdline (`c15`, community, rating 0.3)

7 files under include (c 5, h 2), mostly utility. Core file include/fb_panes.h (PageRank 0.0018, imported by 6 files): fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties... Key abstractions: fbp_tab, FREEDOM_FB_PANES_H, FBP_SELECTOR_MAX, FBP_EXPR_MAX, fbp_tab_label, fbp_tab_from_name. Depends on src: tab_internal (2). Used by src: tab_internal (2), include: bui_window (2), src: page_view_internal (1).

- `include/fb_panes.h` ranks 1 by PageRank, 6 importers, 12 symbols: fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) FBP_DOM,       /* properties...
- `include/fb_cmdline.h` ranks 2 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- `fuzz/fuzz_fb_cmdline.c` ranks 3 by PageRank, 0 importers, 1 symbols: LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h> include "fb_cmdline.h"
- Hotspot `src/fb_cmdline.c`: 13 symbols, 9 connections (score 0.02).
- Hotspot `include/fb_cmdline.h`: 18 symbols, 6 connections (score 0.02).
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in LLVMFuzzerTestOneInput).
- Key entities: file:include/fb_cmdline.h, file:include/fb_panes.h, file:tests/test_fb_panes.c, file:src/fb_cmdline.c, file:src/fb_panes.c, file:tests/test_fb_cmdline.c, file:fuzz/fuzz_fb_cmdline.c, sym:src/fb_panes.c::fbp_expr@186
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 6.

## include: media_probe (`c16`, community, rating 0.2)

4 files under include (c 3, h 1), mostly utility. Core file include/media_probe.h (PageRank 0.0021, imported by 4 files). Key abstractions: mpr_container, mpr_info, mpr_status, FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES. Used by src: tab_internal (1).

- `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- `fuzz/fuzz_media_probe.c` ranks 2 by PageRank, 0 importers, 1 symbols.
- `src/media_probe.c` ranks 3 by PageRank, 0 importers, 15 symbols: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double d) { if (isfinite(d) && d > 0.0 && d <= MPR_MAX_DURATION_S) o->duration_s = d; } static void set_dims(mpr_info...
- Hotspot `tests/test_media_probe.c`: 9 symbols, 8 connections (score 0.02).
- Hotspot `src/media_probe.c`: 15 symbols, 4 connections (score 0.01).
- Key entities: file:src/media_probe.c, file:tests/test_media_probe.c, file:include/media_probe.h, file:fuzz/fuzz_media_probe.c, sym:include/media_probe.h::FREEDOM_MEDIA_PROBE_H@2, sym:include/media_probe.h::MPR_MAX_BOXES@17, sym:include/media_probe.h::MPR_MAX_DEPTH@16, sym:include/media_probe.h::MPR_MAX_DIM@18
- Rating 0.2/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 3.

## include: sel_syntax (`c17`, community, rating 0.2)

4 files under include (c 3, h 1), mostly utility. Core file include/sel_syntax.h (PageRank 0.0020, imported by 4 files): sel_syntax (sx_) -- is a selectors string well formed? Key abstractions: FREEDOM_SEL_SYNTAX_H, SX_MAX_DEPTH, sx_valid, LLVMFuzzerTestOneInput, sx_in, FAIL. Used by src: tab_internal (1).

- `include/sel_syntax.h` ranks 1 by PageRank, 4 importers, 3 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- `fuzz/fuzz_sel_syntax.c` ranks 2 by PageRank, 0 importers, 1 symbols: sel_syntax (spec/sel_syntax.md) over hostile selector strings.
- `src/sel_syntax.c` ranks 3 by PageRank, 0 importers, 20 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- Hotspot `src/sel_syntax.c`: 20 symbols, 3 connections (score 0.02).
- Hotspot `tests/test_sel_syntax.c`: 8 symbols, 8 connections (score 0.01).
- Key entities: file:src/sel_syntax.c, file:tests/test_sel_syntax.c, file:include/sel_syntax.h, file:fuzz/fuzz_sel_syntax.c, sym:src/sel_syntax.c::FAIL@9, sym:src/sel_syntax.c::attribute@139, sym:src/sel_syntax.c::balanced@86, sym:src/sel_syntax.c::complex_sel@207
- Rating 0.2/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 3.

## include: text_codec (`c18`, community, rating 0.2)

4 files under include (c 3, h 1), mostly utility. Core file include/text_codec.h (PageRank 0.0022, imported by 4 files): tcd_state: #ifndef FREEDOM_TEXT_CODEC_H #define FREEDOM_TEXT_CODEC_H #ifdef __cplusplus #error "Freedom is pure C." #endif #include <stddef.h> #include <stdint.h> typedef enum tcd_encoding { TCD_NONE = 0, TCD_UTF8, TCD_UTF16LE... Key abstractions: tcd_encoding, tcd_status, tcd_state, FREEDOM_TEXT_CODEC_H, ignore_bom, tcd_name. Used by src: tab_internal (1).

- `include/text_codec.h` ranks 1 by PageRank, 4 importers, 7 symbols: tcd_state: #ifndef FREEDOM_TEXT_CODEC_H #define FREEDOM_TEXT_CODEC_H #ifdef __cplusplus #error "Freedom is pure C." #endif #include <stddef.h> #include <stdint.h> typedef enum tcd_encoding { TCD_NONE = 0, TCD_UTF8, TCD_UTF16LE...
- `fuzz/fuzz_text_codec.c` ranks 2 by PageRank, 0 importers, 2 symbols.
- `src/text_codec.c` ranks 3 by PageRank, 0 importers, 11 symbols: text_codec -- Encoding Standard decoders (spec/text_codec.md).
- Hotspot `tests/test_text_codec.c`: 7 symbols, 9 connections (score 0.02).
- Hotspot `include/text_codec.h`: 7 symbols, 6 connections (score 0.01).
- Dataflow: 1 INFERRED issues (first: DEAD_STORE in LLVMFuzzerTestOneInput).
- Key entities: file:src/text_codec.c, file:include/text_codec.h, file:tests/test_text_codec.c, file:fuzz/fuzz_text_codec.c, sym:src/text_codec.c::is_space@29, sym:src/text_codec.c::label_row@7, sym:src/text_codec.c::put_cp@49, sym:src/text_codec.c::restart@95
- Rating 0.2/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 3.

## tools (`c19`, community, rating 0.2)

4 files under tools (py 4), mostly utility. Core file tools/guitime.py (PageRank 0.0020, imported by 3 files): guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". Key abstractions: start_display, one_run, main, phase_ms, one_page, main.

- `tools/guitime.py` ranks 1 by PageRank, 3 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- `tools/guishot.py` ranks 3 by PageRank, 0 importers, 4 symbols: guishot -- a picture of the REAL Freedom window for the README.
- Hotspot `tools/guitime.py`: 3 symbols, 11 connections (score 0.02).
- Hotspot `tools/guistall.py`: 5 symbols, 10 connections (score 0.02).
- Key entities: file:tools/guitime.py, file:tools/guishot.py, file:tools/guistall.py, file:tools/guiscroll.py, sym:tools/guiscroll.py::one_page@48, sym:tools/guiscroll.py::main@95, sym:tools/guistall.py::main@95, sym:tools/guishot.py::main@89
- Rating 0.2/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 3.

## include: sha2 (`c20`, community, rating 0.1)

3 files under include (c 2, h 1), mostly utility. Core file include/sha2.h (PageRank 0.0016, imported by 3 files): sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free. Key abstractions: sha_alg, FREEDOM_SHA2_H, SHA_MAX_DIGEST, sha_digest_len, sha_alg_from_name, sha_digest. Used by src: tab_internal (1).

- `include/sha2.h` ranks 1 by PageRank, 3 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `src/sha2.c` ranks 2 by PageRank, 0 importers, 15 symbols: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `tests/test_sha2.c` ranks 3 by PageRank, 0 importers, 7 symbols: test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors).
- Hotspot `tests/test_sha2.c`: 7 symbols, 10 connections (score 0.02).
- Hotspot `src/sha2.c`: 15 symbols, 3 connections (score 0.01).
- Key entities: file:src/sha2.c, file:include/sha2.h, file:tests/test_sha2.c, sym:src/sha2.c::ROL32@9, sym:src/sha2.c::ROR32@8, sym:src/sha2.c::ROR64@10, sym:src/sha2.c::be32@40, sym:src/sha2.c::be64@43
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.

## include: subreq_batch (`c21`, community, rating 0.1)

3 files under include (c 2, h 1), mostly utility. Core file include/subreq_batch.h (PageRank 0.0016, imported by 3 files): sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest... Key abstractions: sqb_req, sqb_res, SUBREQ_BATCH_H, SQB_MAX_JOBS, ok, sqb. Used by src: tab_internal (1).

- `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest...
- `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- `tests/test_subreq_batch.c` ranks 3 by PageRank, 0 importers, 13 symbols: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Hotspot `tests/test_subreq_batch.c`: 13 symbols, 12 connections (score 0.02).
- Hotspot `src/subreq_batch.c`: 20 symbols, 7 connections (score 0.02).
- Key entities: file:src/subreq_batch.c, file:include/subreq_batch.h, file:tests/test_subreq_batch.c, sym:src/subreq_batch.c::_GNU_SOURCE@2, sym:src/subreq_batch.c::all_done_locked@170, sym:src/subreq_batch.c::batch_destroy@59, sym:src/subreq_batch.c::dup_n@38, sym:src/subreq_batch.c::job_free@52
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.
