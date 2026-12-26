# GraphRAG Community Reports

Entities: 21043 | Relationships: 40201 | Communities: 27 | Themes: 7 | Text units: 19983

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

996 files in 27 communities and 7 themes. Highest-impact communities: src: tab_internal (7.0), src: css_internal (5.3), include: bui_window (4.7). God nodes: gui/bui_window.h, gui/bui_shared.h, src/tab_internal.h, include/css.h, include/js_sandbox.h.

- [src: tab_internal] rating 7.0: `include/js_sandbox.h` ranks 1 by PageRank, 55 importers, 45 symbols: js_limits: Per-evaluation resource limits.
- [src: css_internal] rating 5.3: `include/css.h` ranks 1 by PageRank, 50 importers, 179 symbols: css_style: A resolved presentation.
- [include: bui_window] rating 4.7: `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 97 symbols: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [src: page_view_internal] rating 4.6: `include/flex_layout.h` ranks 1 by PageRank, 16 importers, 57 symbols: fx_item: void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx, double *dy); typedef enum fx_justify { FX_JUSTIFY_START = 0, FX_JUSTIFY_END, FX_JUSTIFY_CENTER...
- [include: ext_api] rating 3.8: `include/json_lite.h` ranks 1 by PageRank, 20 importers, 23 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- [gui: bui_shared] rating 3.2: `gui/bui_shared.h` ranks 1 by PageRank, 58 importers, 826 symbols: ext_entry: void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x, double y, int shift); void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown int...
- [src: secure_fetch] rating 2.3: `include/secure_fetch.h` ranks 1 by PageRank, 10 importers, 53 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- [src: bui_addons] rating 1.7: `include/chrome_layout.h` ranks 1 by PageRank, 7 importers, 51 symbols: chl_set_actions: Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- Key entities: file:tests/test_js_dom.c, file:src/tab_internal.h, file:tests/test_css.c, file:src/css_internal.h, file:tests/test_tab.c, file:gui/bui_window.h
- Children: t0, t1, t2, t3, t4, t5, t6
- Root rating = highest community rating.

## src: tab_internal + include: mp4_remux +6 (`t1`, theme, rating 7.0)

Theme of 8 communities and 189 files: src: tab_internal (139 files, rating 7.0); include: mp4_remux (14 files, rating 0.7); src: wa_nodes (10 files, rating 0.4); src: tab_child_ev (9 files, rating 0.4); include: media_probe (6 files, rating 0.2); include: sel_syntax (4 files, rating 0.1); include: text_codec (4 files, rating 0.1); include: subreq_batch (3 files, rating 0.1).

- [src: tab_internal] `include/js_sandbox.h` ranks 1 by PageRank, 55 importers, 45 symbols: js_limits: Per-evaluation resource limits.
- [src: tab_internal] `include/html_parse.h` ranks 2 by PageRank, 28 importers, 27 symbols: hp_script: One executable <script>.
- [include: mp4_remux] `include/mse_store.h` ranks 1 by PageRank, 4 importers, 21 symbols: mst_remove: Copies a media segment in.
- [include: mp4_remux] `include/mse_wire.h` ranks 2 by PageRank, 6 importers, 24 symbols: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t  flags; int64_t   pos_us; uint64_t  bytes;              /* held by the named...
- [src: wa_nodes] `src/web_audio_internal.h` ranks 1 by PageRank, 5 importers, 38 symbols: Shared by the units of web_audio: web_audio.c (graph, sources, render), wa_param.c (AudioParam) and wa_nodes.c (the nodes that transform).
- [src: wa_nodes] `include/wa_dsp.h` ranks 2 by PageRank, 4 importers, 14 symbols: wad_log2: wa_dsp -- the arithmetic of web_audio (spec/web_audio.md): elementary functions, FFT and filter design with one answer on every machine.
- [src: tab_child_ev] `include/webcrypto.h` ranks 1 by PageRank, 6 importers, 26 symbols: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- [src: tab_child_ev] `include/webcrypto_rsa.h` ranks 2 by PageRank, 5 importers, 19 symbols: webcrypto_rsa (wrs_) -- the RSA half of crypto.subtle (spec/webcrypto.md, "RSA"), over bytes.
- Key entities: file:tests/test_js_dom.c, file:src/tab_internal.h, file:src/mp4_remux.c, file:src/fmp4.c, file:src/wa_nodes.c, file:src/web_audio_internal.h, file:src/tab_child_ev.c, file:src/js_crypto.c
- Children: c0, c14, c15, c16, c19, c21, c22, c23
- Theme rating = highest child community rating.

## src: css_internal + src: text_shape +1 (`t2`, theme, rating 5.3)

Theme of 3 communities and 148 files: src: css_internal (96 files, rating 5.3); src: text_shape (31 files, rating 1.1); src: svg_render (21 files, rating 0.8).

- [src: css_internal] `include/css.h` ranks 1 by PageRank, 50 importers, 179 symbols: css_style: A resolved presentation.
- [src: css_internal] `include/css_select.h` ranks 2 by PageRank, 18 importers, 57 symbols: css_attr_match: Sub-selector for :not()/:is()/:where(): simple compounds with only * tag/.class/#id/[attr]/simple pseudo-classes, joined by descendant/child combinators.
- [src: text_shape] `include/data_url.h` ranks 1 by PageRank, 17 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- [src: text_shape] `include/webfont.h` ranks 2 by PageRank, 16 importers, 27 symbols: wf_seen: The @font-face blocks of css that `seen` does not know yet, one after another, NUL-terminated and owned by the caller in *out (NULL for none); returns their length.
- [src: svg_render] `include/image_decode.h` ranks 1 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- [src: svg_render] `include/svg_render.h` ranks 2 by PageRank, 8 importers, 35 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- Key entities: file:tests/test_css.c, file:src/css_internal.h, file:src/text_shape.c, file:tests/test_text_shape.c, file:tests/test_freedom.c, file:src/svg_render.c
- Children: c3, c8, c13
- Theme rating = highest child community rating.

## include: bui_window + src: page_view_internal +10 (`t0`, theme, rating 4.7)

Theme of 12 communities and 596 files: include: bui_window (118 files, rating 4.7); src: page_view_internal (100 files, rating 4.6); include: ext_api (89 files, rating 3.8); gui: bui_shared (75 files, rating 3.2); src: secure_fetch (60 files, rating 2.3); src: bui_addons (27 files, rating 1.7); include: http_cache (32 files, rating 1.4); src: frame_host (30 files, rating 1.0); src: tab_parent (28 files, rating 0.9); gui: bui_chrome (21 files, rating 0.8); include: fb_panes (8 files, rating 0.3); include: download (8 files, rating 0.3).

- [include: bui_window] `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 97 symbols: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- [include: bui_window] `include/tab.h` ranks 2 by PageRank, 21 importers, 97 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- [src: page_view_internal] `include/flex_layout.h` ranks 1 by PageRank, 16 importers, 57 symbols: fx_item: void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx, double *dy); typedef enum fx_justify { FX_JUSTIFY_START = 0, FX_JUSTIFY_END, FX_JUSTIFY_CENTER...
- [src: page_view_internal] `include/css_motion.h` ranks 2 by PageRank, 5 importers, 42 symbols: cmo_css: uint32_t mask;              /* CMO_G_* set here float    v[CMO_NV]; } cmo_vals; enum { CMO_E_BEZIER, CMO_E_LINEAR, CMO_E_STEPS }; enum { CMO_S_END, CMO_S_START, CMO_S_NONE, CMO_S_BOTH }; typedef struct cmo_ease { uint8_t kind...
- [include: ext_api] `include/json_lite.h` ranks 1 by PageRank, 20 importers, 23 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- [include: ext_api] `include/req_meta.h` ranks 2 by PageRank, 14 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- [gui: bui_shared] `gui/bui_shared.h` ranks 1 by PageRank, 58 importers, 826 symbols: ext_entry: void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x, double y, int shift); void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown int...
- [gui: bui_shared] `gui/bui_layout.h` ranks 2 by PageRank, 2 importers, 90 symbols: rc_view: on the baseline instead of glyphs, and text/len are unused.
- Key entities: file:tests/test_tab.c, file:gui/bui_window.h, file:tests/test_page_view.c, file:src/page_view_internal.h, file:src/ext_api.c, file:gui/bui_load.c, file:gui/bui_shared.h, file:gui/bui_layout.h
- Children: c1, c2, c4, c5, c6, c11, c7, c9, c10, c12, c17, c18
- Theme rating = highest child community rating.

## unassigned files (`t3`, theme, rating 1.1)

Theme of 1 communities and 53 files: unassigned files (53 files, rating 1.1).

- [unassigned files] `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- [unassigned files] `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- Key entities: file:src/shims/web_audio.js, file:src/shims/svg_dom.js
- Children: c26
- Theme rating = highest child community rating.

## src/shims: platform (`t5`, theme, rating 0.4)

Theme of 1 communities and 3 files: src/shims: platform (3 files, rating 0.4).

- [src/shims: platform] `src/shims/clone.js` ranks 1 by PageRank, 4 importers, 12 symbols: Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and windows.
- [src/shims: platform] `src/shims/platform.js` ranks 2 by PageRank, 2 importers, 70 symbols: Smaller interfaces a page expects from a current browser (spec/js_web.md 7).
- Key entities: file:src/shims/platform.js, file:src/shims/worker.js
- Children: c24
- Theme rating = highest child community rating.

## tools (`t4`, theme, rating 0.2)

Theme of 1 communities and 5 files: tools (5 files, rating 0.2).

- [tools] `tools/guitime.py` ranks 1 by PageRank, 4 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- [tools] `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- Key entities: file:tools/guitime.py, file:tools/hitparity.py
- Children: c20
- Theme rating = highest child community rating.

## src/shims: members (`t6`, theme, rating 0.1)

Theme of 1 communities and 2 files: src/shims: members (2 files, rating 0.1).

- [src/shims: members] `src/shims/fullscreen.js` ranks 1 by PageRank, 1 importers, 10 symbols: The Fullscreen API's page half (spec/fullscreen.md).
- [src/shims: members] `src/shims/members.js` ranks 2 by PageRank, 0 importers, 18 symbols: Members of the platform's interfaces that need no engine (spec/js_web.md 14): legacy reflections, constants, prefixed aliases and what a browser answers when the thing behind them is not there.
- Key entities: file:src/shims/members.js, file:src/shims/fullscreen.js
- Children: c25
- Theme rating = highest child community rating.

## src: tab_internal (`c0`, community, rating 7.0)

139 files under src (c 83, h 53, inc 3), mostly utility. Core file include/js_sandbox.h (PageRank 0.0231, imported by 55 files): js_limits: Per-evaluation resource limits. Key abstractions: js_status, js_limits, js_result, FREEDOM_JS_SANDBOX_H, max_source_bytes, js_context. Depends on src: page_view_internal (13), include: bui_window (8), src: secure_fetch (7). Used by src: page_view_internal (16), include: bui_window (14), src: tab_parent (6).

- `include/js_sandbox.h` ranks 1 by PageRank, 55 importers, 45 symbols: js_limits: Per-evaluation resource limits.
- `include/html_parse.h` ranks 2 by PageRank, 28 importers, 27 symbols: hp_script: One executable <script>.
- `include/dom.h` ranks 3 by PageRank, 28 importers, 48 symbols: dom_ns: /* Node at the given document-order position, or DOM_NODE_NONE if out of range. dom_node_id dom_node_at(const dom_index *idx, size_t position); /* --- navigation (element-only; DOM_NODE_NONE at boundaries) --- dom_node_id...
- Hotspot `src/tab_internal.h`: 141 symbols, 149 connections (score 0.26).
- Hotspot `tests/test_js_dom.c`: 364 symbols, 42 connections (score 0.23).
- Dependency cycle: js_dom.h -> js_location.h -> js_dom.h.
- Taint: 5 paths reach this group via input.
- Key entities: file:tests/test_js_dom.c, file:src/tab_internal.h, file:src/js_dom.c, file:src/js_sandbox.c, file:include/js_sandbox.h, file:include/dom.h, file:tests/test_js_native.c, file:tests/test_url.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 325.

## src: css_internal (`c3`, community, rating 5.3)

96 files under src (c 70, h 26), mostly utility. Core file include/css.h (PageRank 0.0231, imported by 50 files): css_style: A resolved presentation. Key abstractions: css_status, css_align, css_display, css_justify, css_font_family, css_text_transform. Depends on src: page_view_internal (12), src: tab_internal (3), src: text_shape (2). Used by src: page_view_internal (18), include: bui_window (9), src: tab_internal (6).

- `include/css.h` ranks 1 by PageRank, 50 importers, 179 symbols: css_style: A resolved presentation.
- `include/css_select.h` ranks 2 by PageRank, 18 importers, 57 symbols: css_attr_match: Sub-selector for :not()/:is()/:where(): simple compounds with only * tag/.class/#id/[attr]/simple pseudo-classes, joined by descendant/child combinators.
- `include/css_color.h` ranks 3 by PageRank, 16 importers, 7 symbols: cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color" sentinel of -1).
- Hotspot `tests/test_css.c`: 398 symbols, 21 connections (score 0.22).
- Hotspot `include/css.h`: 179 symbols, 63 connections (score 0.17).
- 2 layer violations, e.g. test_css.c (testing) -> flex_layout.h (presentation).
- Taint: 3 paths reach this group via input.
- Key entities: file:tests/test_css.c, file:src/css_internal.h, file:include/css.h, file:src/dom.c, file:src/css.c, file:src/canvas2d.c, file:src/css_select.c, file:src/css_box.c
- Rating 5.3/10 = 7 x PageRank share 0.76 + 3 x risk 0.00. Internal imports: 161.

## include: bui_window (`c1`, community, rating 4.7)

118 files under tests (c 81, h 37), mostly utility. Core file gui/bui_window.h (PageRank 0.0083, imported by 1 files): field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced). Key abstractions: field_box, ui_input_state, ui_media_bar, ui_image, ui_bg_image, page_live. Depends on include: ext_api (18), src: page_view_internal (17), src: tab_internal (14). Used by src: tab_internal (8), src: page_view_internal (7), src: frame_host (4).

- `gui/bui_window.h` ranks 1 by PageRank, 1 importers, 97 symbols: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).
- `include/tab.h` ranks 2 by PageRank, 21 importers, 97 symbols: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL * the parent re-validated against the page URL.
- `include/media_frames.h` ranks 3 by PageRank, 10 importers, 20 symbols: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages (spec/media_frames.md).
- Hotspot `gui/bui_window.h`: 97 symbols, 228 connections (score 0.34).
- Hotspot `tests/test_tab.c`: 279 symbols, 39 connections (score 0.18).
- 2 layer violations, e.g. test_ext_host.c (testing) -> ext_api.h (presentation).
- Taint: 5 paths reach this group via input.
- Key entities: file:tests/test_tab.c, file:gui/bui_window.h, file:include/tab.h, file:tests/test_frame_host.c, file:tests/test_webext.c, file:src/mse_player.c, file:include/webext_store.h, file:include/frame_host.h
- Rating 4.7/10 = 7 x PageRank share 0.67 + 3 x risk 0.00. Internal imports: 150.

## src: page_view_internal (`c2`, community, rating 4.6)

100 files under src (c 73, h 27), mostly utility. Core file include/flex_layout.h (PageRank 0.0083, imported by 16 files): fx_item: void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx, double *dy); typedef enum fx_justify { FX_JUSTIFY_START = 0, FX_JUSTIFY_END, FX_JUSTIFY_CENTER... Key abstractions: fx_justify, fx_item, fx_result, fx_status, fx_area_map, fx_line_names. Depends on src: css_internal (18), src: tab_internal (16), include: bui_window (7). Used by include: bui_window (17), src: tab_internal (13), src: css_internal (12).

- `include/flex_layout.h` ranks 1 by PageRank, 16 importers, 57 symbols: fx_item: void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx, double *dy); typedef enum fx_justify { FX_JUSTIFY_START = 0, FX_JUSTIFY_END, FX_JUSTIFY_CENTER...
- `include/css_motion.h` ranks 2 by PageRank, 5 importers, 42 symbols: cmo_css: uint32_t mask;              /* CMO_G_* set here float    v[CMO_NV]; } cmo_vals; enum { CMO_E_BEZIER, CMO_E_LINEAR, CMO_E_STEPS }; enum { CMO_S_END, CMO_S_START, CMO_S_NONE, CMO_S_BOTH }; typedef struct cmo_ease { uint8_t kind...
- `include/page_view.h` ranks 3 by PageRank, 21 importers, 176 symbols: Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md).
- Hotspot `src/page_view_internal.h`: 254 symbols, 58 connections (score 0.20).
- Hotspot `tests/test_page_view.c`: 306 symbols, 32 connections (score 0.19).
- 19 layer violations, e.g. page_view.h (presentation) -> data_refs.h (data_access).
- Taint: 4 paths reach this group via input.
- Dataflow: 1 INFERRED issues (first: DEAD_STORE in shorthand).
- Key entities: file:tests/test_page_view.c, file:src/page_view_internal.h, file:include/page_view.h, file:src/page_view.c, file:tests/test_box_tree.c, file:tests/test_flex_layout.c, file:src/freedom.c, file:src/pv_style.c
- Rating 4.6/10 = 7 x PageRank share 0.66 + 3 x risk 0.00. Internal imports: 145.

## include: ext_api (`c4`, community, rating 3.8)

89 files under include (c 64, h 25), mostly utility. Core file include/json_lite.h (PageRank 0.0088, imported by 20 files): jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else). Key abstractions: FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH, JSL_COMMENTS. Depends on src: tab_internal (5), src: secure_fetch (3), src: css_internal (2). Used by include: bui_window (18), src: secure_fetch (3), src: text_shape (3).

- `include/json_lite.h` ranks 1 by PageRank, 20 importers, 23 symbols: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- `include/req_meta.h` ranks 2 by PageRank, 14 importers, 18 symbols: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- `include/ext_menu.h` ranks 3 by PageRank, 6 importers, 23 symbols: xu_ctx: #define XU_ID_MAX       256u    /* bytes of an id, as JSON #define XU_LABEL_MAX    160u /* Contexts of an item, and what a click is on. enum { XU_PAGE = 1, XU_SELECTION = 2, XU_LINK = 4, XU_EDITABLE = 8, XU_IMAGE = 16, XU_VIDEO...
- Hotspot `src/ext_api.c`: 115 symbols, 16 connections (score 0.08).
- Hotspot `src/webext_store.c`: 69 symbols, 25 connections (score 0.07).
- 6 layer violations, e.g. ext_action.c (presentation) -> data_url.h (data_access).
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in gui_sub_deliver).
- Key entities: file:src/ext_api.c, file:gui/bui_load.c, file:src/webext_store.c, file:src/webext.c, file:src/dnr.c, file:src/dnr_regex.c, file:include/webext.h, file:src/settings_page.c
- Rating 3.8/10 = 7 x PageRank share 0.55 + 3 x risk 0.00. Internal imports: 124.

## gui: bui_shared (`c5`, community, rating 3.2)

75 files under gui (c 66, h 9), mostly utility. Core file gui/bui_shared.h (PageRank 0.0202, imported by 58 files): ext_entry: void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x, double y, int shift); void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown int... Key abstractions: ext_entry, addons_removed, panel_ui, ext_req, ext_hdr_ask, grid_cell. Depends on src: tab_internal (4), src: css_internal (3), src: page_view_internal (2). Used by src: tab_internal (3), include: bui_window (3), src: page_view_internal (2).

- `gui/bui_shared.h` ranks 1 by PageRank, 58 importers, 826 symbols: ext_entry: void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x, double y, int shift); void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown int...
- `gui/bui_layout.h` ranks 2 by PageRank, 2 importers, 90 symbols: rc_view: on the baseline instead of glyphs, and text/len are unused.
- `include/dbg_core.h` ranks 3 by PageRank, 10 importers, 23 symbols: dbg_breaks_has: typedef struct dbg_break { char    *file;                  /* owned int      line;                  /* from 1 uint32_t id;                    /* the engine's name for file (dbg_stmt); 0 = not set } dbg_break; typedef...
- Hotspot `gui/bui_shared.h`: 826 symbols, 62 connections (score 0.48).
- Hotspot `gui/bui_layout.h`: 90 symbols, 6 connections (score 0.05).
- Dataflow: 43 INFERRED issues (first: DEAD_STORE in from_rgba).
- Surprising bridge: fuzz_text_select.c <-> media_probe_audio.c (12 hops across communities).
- Key entities: file:gui/bui_shared.h, file:gui/bui_layout.h, file:gui/bui_items.c, file:gui/bui_hit.c, file:gui/bui_keys.c, file:gui/bui_nav.c, file:gui/bui_freebug.c, file:gui/bui_bookmarks.c
- Rating 3.2/10 = 7 x PageRank share 0.46 + 3 x risk 0.00. Internal imports: 78.

## src: secure_fetch (`c6`, community, rating 2.3)

60 files under src (c 43, h 17), mostly utility. Core file include/secure_fetch.h (PageRank 0.0036, imported by 10 files): sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function. Key abstractions: sf_status, sf_policy, sf_chain_info, sf_proxy_type, sf_xfer_phase, sf_config. Depends on include: ext_api (3), src: tab_internal (2), src: page_view_internal (2). Used by include: bui_window (8), src: tab_internal (7), src: page_view_internal (5).

- `include/secure_fetch.h` ranks 1 by PageRank, 10 importers, 53 symbols: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. * Kept as plain data so the policy check is a pure, directly testable function.
- `include/anti_fp.h` ranks 2 by PageRank, 8 importers, 30 symbols: fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- `include/hls.h` ranks 3 by PageRank, 6 importers, 11 symbols: hls_segment: or variant info.
- Hotspot `src/secure_fetch.c`: 103 symbols, 34 connections (score 0.09).
- Hotspot `tests/test_secure_fetch.c`: 65 symbols, 19 connections (score 0.06).
- 1 layer violations, e.g. render_policy.c (presentation) -> data_url.h (data_access).
- Surprising bridge: fuzz_wire_identity.c <-> media_probe_audio.c (12 hops across communities).
- Key entities: file:src/secure_fetch.c, file:tests/test_secure_fetch.c, file:include/secure_fetch.h, file:src/cookie_jar.c, file:tests/test_request_flow.c, file:include/anti_fp.h, file:src/ws_hub.c, file:include/wire_identity.h
- Rating 2.3/10 = 7 x PageRank share 0.34 + 3 x risk 0.00. Internal imports: 66.

## src: bui_addons (`c11`, community, rating 1.7)

27 files under src (c 20, h 7), mostly utility. Core file include/chrome_layout.h (PageRank 0.0119, imported by 7 files): chl_set_actions: Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width. Key abstractions: chl_status, chl_rect, chl_part, chl_layout, chl_find_part, chl_findbar. Depends on include: ext_api (3), include: bui_window (1), src: css_internal (1). Used by src: tab_internal (1), include: bui_window (1), gui: bui_shared (1).

- `include/chrome_layout.h` ranks 1 by PageRank, 7 importers, 51 symbols: chl_set_actions: Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `include/file_picker.h` ranks 2 by PageRank, 5 importers, 17 symbols: fpk_accepts: } fpk_entry; typedef enum fpk_part { FPK_OUTSIDE = 0, FPK_PANEL, FPK_UP, FPK_PATH, FPK_PLACE, FPK_ROW, FPK_ALL, FPK_CANCEL, FPK_OPEN } fpk_part; typedef struct fpk_layout { chl_rect panel, title, up, path, places, list...
- `include/web_store.h` ranks 3 by PageRank, 4 importers, 8 symbols: cws_item_id: #include <stddef.h> #include <stdint.h> #define CWS_ID_LEN      32u #define CWS_URL_MAX     320u #define CWS_MAX_PROOFS  16u     /* signatures looked at in one package typedef enum cws_status { CWS_OK = 0, CWS_ERR_FORMAT...
- Hotspot `gui/bui_addons.c`: 56 symbols, 17 connections (score 0.05).
- Hotspot `include/chrome_layout.h`: 51 symbols, 8 connections (score 0.03).
- 3 layer violations, e.g. test_chrome_layout.c (testing) -> chrome_layout.h (presentation).
- Key entities: file:gui/bui_addons.c, file:include/chrome_layout.h, file:src/ext_prompt.c, file:src/file_picker.c, file:src/chrome_layout.c, file:include/ext_pin.h, file:include/ext_prompt.h, file:include/file_picker.h
- Rating 1.7/10 = 7 x PageRank share 0.24 + 3 x risk 0.00. Internal imports: 29.

## include: http_cache (`c7`, community, rating 1.4)

32 files under include (c 22, h 10), mostly utility. Core file include/local_store.h (PageRank 0.0072, imported by 9 files): ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len... Key abstractions: ls_aead, ls_status, FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN. Depends on src: tab_internal (2), src: page_view_internal (2), gui: bui_shared (1). Used by include: bui_window (5), src: page_view_internal (1), src: secure_fetch (1).

- `include/local_store.h` ranks 1 by PageRank, 9 importers, 11 symbols: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container so ls_open_passphrase can re-derive. ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len...
- `include/prefs.h` ranks 2 by PageRank, 7 importers, 19 symbols: prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `include/zoom.h` ranks 3 by PageRank, 5 importers, 10 symbols: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Hotspot `src/http_cache.c`: 38 symbols, 20 connections (score 0.04).
- Hotspot `gui/ui_render.c`: 29 symbols, 13 connections (score 0.03).
- 4 layer violations, e.g. http_cache.h (presentation) -> local_store.h (data_access).
- Key entities: file:src/http_cache.c, file:gui/ui_render.c, file:src/local_store.c, file:include/ui.h, file:gui/bui_ext.c, file:include/prefs.h, file:src/prefs.c, file:include/http_cache.h
- Rating 1.4/10 = 7 x PageRank share 0.20 + 3 x risk 0.00. Internal imports: 39.

## unassigned files (`c26`, community, rating 1.1)

53 files under tools (py 22, js 20, c 6, sh 5), mostly utility. Core file app.py (PageRank 0.0005, imported by 0 files): Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode. Key abstractions: read_fuzz_stats, list_unique_crashes, run_freedom_headless, take_double, check_text, check_rect.

- `app.py` ranks 1 by PageRank, 0 importers, 3 symbols: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL v3  Description: MCP server to monitor AFL++ fuzzing sessions and execute FreeDom in headless mode.
- `docker-entrypoint.sh` ranks 2 by PageRank, 0 importers, 0 symbols.
- `docker_run.sh` ranks 3 by PageRank, 0 importers, 0 symbols: Thin wrapper.
- Hotspot `src/shims/web_audio.js`: 141 symbols, 467 connections (score 0.67).
- Hotspot `src/shims/svg_dom.js`: 94 symbols, 469 connections (score 0.65).
- Taint: 1 paths reach this group via subprocess.
- Key entities: file:src/shims/web_audio.js, file:src/shims/svg_dom.js, file:src/shims/waapi.js, file:src/shims/tracks.js, file:src/shims/svg_attrs.js, file:src/shims/font_face.js, file:src/shims/perf.js, file:src/shims/top_layer.js
- Rating 1.1/10 = 7 x PageRank share 0.16 + 3 x risk 0.00. Internal imports: 0.

## src: text_shape (`c8`, community, rating 1.1)

31 files under src (c 23, h 7, inc 1), mostly utility. Core file include/data_url.h (PageRank 0.0031, imported by 17 files): du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN... Key abstractions: du_status, FREEDOM_DATA_URL_H, allocation, DU_MAX_ENCODED_LEN, du_is_data_url, worker. Depends on src: tab_internal (3), src: css_internal (3), include: ext_api (3). Used by src: page_view_internal (7), include: bui_window (6), src: tab_internal (3).

- `include/data_url.h` ranks 1 by PageRank, 17 importers, 7 symbols: du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation before decoding a payload whose size a * remote, hostile document controls. #define DU_MAX_ENCODED_LEN...
- `include/webfont.h` ranks 2 by PageRank, 16 importers, 27 symbols: wf_seen: The @font-face blocks of css that `seen` does not know yet, one after another, NUL-terminated and owned by the caller in *out (NULL for none); returns their length.
- `include/import_map.h` ranks 3 by PageRank, 5 importers, 10 symbols: im_resolve: Resolves specifier as imported from base (the importing module's URL).
- Hotspot `src/text_shape.c`: 105 symbols, 18 connections (score 0.07).
- Hotspot `tests/test_text_shape.c`: 36 symbols, 16 connections (score 0.04).
- 2 layer violations, e.g. bui_pagemenu.c (presentation) -> data_url.h (data_access).
- Key entities: file:src/text_shape.c, file:tests/test_text_shape.c, file:include/webfont.h, file:include/text_shape.h, file:src/prefetch.c, file:gui/bui_pagemenu.c, file:include/prefetch.h, file:src/webfont.c
- Rating 1.1/10 = 7 x PageRank share 0.16 + 3 x risk 0.00. Internal imports: 37.

## src: frame_host (`c9`, community, rating 1.0)

30 files under src (c 21, h 9), mostly utility. Core file include/csp.h (PageRank 0.0018, imported by 7 files): csp_inline_attr_ok: csp -- whether a document's Content-Security-Policy lets its inline event handlers run (spec/csp.md). Key abstractions: FREEDOM_CSP_H, csp_inline_attr_ok, csp_headers_inline_attr_ok, FREEDOM_SRI_H, SRI_REFUSED, sri_hash_ok. Depends on src: tab_internal (4), include: bui_window (4), src: page_view_internal (1). Used by src: tab_internal (6), src: page_view_internal (2), include: bui_window (1).

- `include/csp.h` ranks 1 by PageRank, 7 importers, 3 symbols: csp_inline_attr_ok: csp -- whether a document's Content-Security-Policy lets its inline event handlers run (spec/csp.md).
- `include/sri.h` ranks 2 by PageRank, 6 importers, 4 symbols: sri_hash_ok: sri -- Subresource Integrity (spec/sri.md): whether bytes are the ones an integrity attribute names.
- `include/sha2.h` ranks 3 by PageRank, 5 importers, 6 symbols: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- Hotspot `src/frame_host.c`: 72 symbols, 28 connections (score 0.07).
- Hotspot `gui/bui_fetch.c`: 59 symbols, 6 connections (score 0.04).
- Dataflow: 1 INFERRED issues (first: DEAD_STORE in gui_load_new).
- Key entities: file:src/frame_host.c, file:gui/bui_fetch.c, file:src/csp_match.c, file:tests/test_tab_sri.c, file:include/csp_match.h, file:src/sha2.c, file:tests/test_csp_match.c, file:src/csp_internal.h
- Rating 1.0/10 = 7 x PageRank share 0.14 + 3 x risk 0.00. Internal imports: 34.

## src: tab_parent (`c10`, community, rating 0.9)

28 files under src (c 20, h 8), mostly utility. Core file include/gl_wire.h (PageRank 0.0028, imported by 10 files): glw_reply: /* Bytes of d such images one after another; 0 also past GLW_MAX_DEPTH or GLW_MAX_TEXELS. size_t glw_volume_bytes(uint32_t w, uint32_t h, uint32_t d, uint32_t format, uint32_t type); /* The (format, type) a sized internal... Key abstractions: glw_status, glw_op, glw_ukind, glw_cmd, glw_hdr, glw_reply. Depends on src: tab_internal (6), src: page_view_internal (2), include: bui_window (1). Used by src: tab_internal (2), src: page_view_internal (1), src: bui_addons (1).

- `include/gl_wire.h` ranks 1 by PageRank, 10 importers, 42 symbols: glw_reply: /* Bytes of d such images one after another; 0 also past GLW_MAX_DEPTH or GLW_MAX_TEXELS. size_t glw_volume_bytes(uint32_t w, uint32_t h, uint32_t d, uint32_t format, uint32_t type); /* The (format, type) a sized internal...
- `include/media_convert.h` ranks 2 by PageRank, 4 importers, 8 symbols: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on. * 0 when a dimension is out of 1..MCV_MAX_DIM.
- `include/os_sandbox.h` ranks 3 by PageRank, 6 importers, 17 symbols: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0, OS_ERR_UNSUPPORTED, /* not Linux/x86_64, or seccomp-bpf / Landlock / namespaces unavailable OS_ERR_PRCTL,       /* prctl(NO_NEW_PRIVS) or...
- Hotspot `src/tab_parent.c`: 89 symbols, 11 connections (score 0.06).
- Hotspot `src/os_sandbox.c`: 52 symbols, 18 connections (score 0.05).
- 1 layer violations, e.g. test_renderer.c (testing) -> renderer.h (presentation).
- Key entities: file:src/tab_parent.c, file:src/tab.c, file:src/os_sandbox.c, file:src/gpu_exec.c, file:include/gl_wire.h, file:src/tab_child_js.c, file:tests/test_os_sandbox.c, file:src/media_decoder.c
- Rating 0.9/10 = 7 x PageRank share 0.13 + 3 x risk 0.00. Internal imports: 32.

## gui: bui_chrome (`c12`, community, rating 0.8)

21 files under gui (c 16, h 5), mostly utility. Core file include/app_menu.h (PageRank 0.0021, imported by 5 files): am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel... Key abstractions: am_action, am_part, am_item, am_rect, am_layout, FREEDOM_APP_MENU_H. Depends on src: css_internal (3), src: tab_internal (2), src: page_view_internal (2). Used by include: bui_window (4), src: tab_internal (1), src: page_view_internal (1).

- `include/app_menu.h` ranks 1 by PageRank, 5 importers, 25 symbols: am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on } am_item; typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel...
- `include/video_controls.h` ranks 2 by PageRank, 5 importers, 30 symbols: vcl_layout: Lays out the bar inside the video rect (x,y,w,h).
- `include/link_nav.h` ranks 3 by PageRank, 10 importers, 11 symbols: ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for * agent-friendly structured output.
- Hotspot `gui/bui_chrome.c`: 84 symbols, 5 connections (score 0.05).
- Hotspot `gui/browser_ui_internal.h`: 30 symbols, 19 connections (score 0.04).
- Key entities: file:gui/bui_chrome.c, file:gui/browser_ui_internal.h, file:include/video_controls.h, file:include/app_menu.h, file:tests/test_link_nav.c, file:src/video_controls.c, file:include/link_nav.h, file:tests/test_link_preview.c
- Rating 0.8/10 = 7 x PageRank share 0.11 + 3 x risk 0.00. Internal imports: 21.

## src: svg_render (`c13`, community, rating 0.8)

21 files under src (c 15, h 6), mostly utility. Core file include/image_decode.h (PageRank 0.0033, imported by 8 files): img_pixels: A decoded bitmap that owns its pixel buffer. Key abstractions: img_format, img_status, img_pixels, FREEDOM_IMAGE_DECODE_H, guards, width. Depends on src: css_internal (4), src: tab_internal (3), src: page_view_internal (2). Used by include: bui_window (4), src: tab_internal (3), src: page_view_internal (2).

- `include/image_decode.h` ranks 1 by PageRank, 8 importers, 14 symbols: img_pixels: A decoded bitmap that owns its pixel buffer.
- `include/svg_render.h` ranks 2 by PageRank, 8 importers, 35 symbols: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).
- `include/canvas_text.h` ranks 3 by PageRank, 6 importers, 13 symbols: cvt_req_ok: uint32_t bold, italic, outline;          /* outline 0: metrics only uint32_t rtl, pad;                       /* the base direction uint32_t family_len, text_len; } cvt_req; typedef struct cvt_metrics { double advance; double...
- Hotspot `tests/test_freedom.c`: 157 symbols, 13 connections (score 0.09).
- Hotspot `src/js_canvas.c`: 47 symbols, 21 connections (score 0.05).
- 1 layer violations, e.g. test_svg_render.c (testing) -> svg_render.h (presentation).
- Key entities: file:tests/test_freedom.c, file:src/svg_render.c, file:src/js_canvas.c, file:include/svg_render.h, file:tests/test_image_decode.c, file:src/canvas_text.c, file:tests/test_svg_render.c, file:src/image_decode.c
- Rating 0.8/10 = 7 x PageRank share 0.12 + 3 x risk 0.00. Internal imports: 23.

## include: mp4_remux (`c14`, community, rating 0.7)

14 files under include (c 9, h 5), mostly utility. Core file include/mse_store.h (PageRank 0.0039, imported by 4 files): mst_remove: Copies a media segment in. Key abstractions: mst_init, mst_seg, mst_store, mst_status, mst_range, FREEDOM_MSE_STORE_H. Used by src: tab_internal (3), include: bui_window (2).

- `include/mse_store.h` ranks 1 by PageRank, 4 importers, 21 symbols: mst_remove: Copies a media segment in.
- `include/mse_wire.h` ranks 2 by PageRank, 6 importers, 24 symbols: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t  flags; int64_t   pos_us; uint64_t  bytes;              /* held by the named...
- `include/fmp4.h` ranks 3 by PageRank, 6 importers, 14 symbols: default_dur: fmp4 -- cuts an ISO BMFF byte stream (Media Source Extensions) into initialization and media segments and reads their times (spec/mse.md).
- Hotspot `tests/test_mse.c`: 20 symbols, 12 connections (score 0.03).
- Hotspot `include/mse_wire.h`: 24 symbols, 10 connections (score 0.02).
- Taint: 2 paths reach this group via input.
- Key entities: file:src/mp4_remux.c, file:src/fmp4.c, file:include/mse_wire.h, file:include/mse_store.h, file:tests/test_mse.c, file:include/fmp4.h, file:src/mse_store.c, file:tests/test_mp4_remux.c
- Rating 0.7/10 = 7 x PageRank share 0.09 + 3 x risk 0.00. Internal imports: 16.

## src: wa_nodes (`c15`, community, rating 0.4)

10 files under src (c 7, h 3), mostly utility. Core file src/web_audio_internal.h (PageRank 0.0026, imported by 5 files): Shared by the units of web_audio: web_audio.c (graph, sources, render), wa_param.c (AudioParam) and wa_nodes.c (the nodes that transform). Key abstractions: wa_buf, wa_bus, wa_ev, wa_param, wa_conn, wa_node. Used by src: tab_internal (2).

- `src/web_audio_internal.h` ranks 1 by PageRank, 5 importers, 38 symbols: Shared by the units of web_audio: web_audio.c (graph, sources, render), wa_param.c (AudioParam) and wa_nodes.c (the nodes that transform).
- `include/wa_dsp.h` ranks 2 by PageRank, 4 importers, 14 symbols: wad_log2: wa_dsp -- the arithmetic of web_audio (spec/web_audio.md): elementary functions, FFT and filter design with one answer on every machine.
- `include/web_audio.h` ranks 3 by PageRank, 3 importers, 40 symbols: wau_new: WAU_K_DISCRETE, WAU_K_FFT, WAU_K_SMOOTH, WAU_K_MIN_DB, WAU_K_MAX_DB, WAU_K_NORMALIZE, WAU_K_DIST_MODEL,      /* 0 linear 1 inverse 2 exponential WAU_K_REF_DIST, WAU_K_MAX_DIST, WAU_K_ROLLOFF, WAU_K_CONE_IN, WAU_K_CONE_OUT...
- Hotspot `src/web_audio_internal.h`: 38 symbols, 9 connections (score 0.03).
- Hotspot `src/wa_nodes.c`: 45 symbols, 5 connections (score 0.03).
- Key entities: file:src/wa_nodes.c, file:src/web_audio_internal.h, file:include/web_audio.h, file:src/web_audio.c, file:tests/test_web_audio.c, file:src/wa_param.c, file:src/wa_dsp.c, file:include/wa_dsp.h
- Rating 0.4/10 = 7 x PageRank share 0.06 + 3 x risk 0.00. Internal imports: 10.

## src: tab_child_ev (`c16`, community, rating 0.4)

9 files under src (c 6, h 3), mostly utility. Core file include/webcrypto.h (PageRank 0.0029, imported by 6 files): webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes. Key abstractions: FREEDOM_WEBCRYPTO_H, WCR_MAX_SCALAR, WCR_MAX_POINT, WCR_MAX_DER, WCR_MAX_DIGEST, wcr_scalar_len. Depends on src: tab_internal (2). Used by src: tab_internal (1).

- `include/webcrypto.h` ranks 1 by PageRank, 6 importers, 26 symbols: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- `include/webcrypto_rsa.h` ranks 2 by PageRank, 5 importers, 19 symbols: webcrypto_rsa (wrs_) -- the RSA half of crypto.subtle (spec/webcrypto.md, "RSA"), over bytes.
- `include/js_crypto.h` ranks 3 by PageRank, 2 importers, 2 symbols: js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).
- Hotspot `src/webcrypto.c`: 26 symbols, 14 connections (score 0.03).
- Hotspot `src/js_crypto.c`: 31 symbols, 11 connections (score 0.03).
- Key entities: file:src/tab_child_ev.c, file:src/js_crypto.c, file:src/webcrypto.c, file:include/webcrypto.h, file:include/webcrypto_rsa.h, file:src/webcrypto_rsa.c, file:tests/test_webcrypto.c, file:fuzz/fuzz_webcrypto.c
- Rating 0.4/10 = 7 x PageRank share 0.05 + 3 x risk 0.00. Internal imports: 12.

## src/shims: platform (`c24`, community, rating 0.4)

3 files under src/shims (js 3), mostly utility. Core file src/shims/clone.js (PageRank 0.0048, imported by 4 files): Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and windows. Key abstractions: of, fail, plain, platform, kind, transfers.

- `src/shims/clone.js` ranks 1 by PageRank, 4 importers, 12 symbols: Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and windows.
- `src/shims/platform.js` ranks 2 by PageRank, 2 importers, 70 symbols: Smaller interfaces a page expects from a current browser (spec/js_web.md 7).
- `src/shims/worker.js` ranks 3 by PageRank, 0 importers, 25 symbols: Dedicated workers (HTML 10, spec/js_worker.md).
- Hotspot `src/shims/platform.js`: 70 symbols, 363 connections (score 0.50).
- Hotspot `src/shims/worker.js`: 25 symbols, 155 connections (score 0.21).
- Dependency cycle: clone.js -> platform.js -> clone.js.
- Key entities: file:src/shims/platform.js, file:src/shims/worker.js, file:src/shims/clone.js, sym:src/shims/platform.js::reject@6, sym:src/shims/clone.js::clone@63, sym:src/shims/platform.js::clock@41, sym:src/shims/platform.js::register@36, sym:src/shims/worker.js::data@29
- Rating 0.4/10 = 7 x PageRank share 0.06 + 3 x risk 0.00. Internal imports: 6.

## include: fb_panes (`c17`, community, rating 0.3)

8 files under include (c 6, h 2), mostly utility. Core file include/fb_panes.h (PageRank 0.0020, imported by 8 files): fbp_css_kind: Live CSS editing: what line `line` of the CSS panel's text stands for. Key abstractions: fbp_tab, fbp_css_kind, fbp_pick, FREEDOM_FB_PANES_H, FBP_SELECTOR_MAX, FBP_EXPR_MAX. Depends on src: tab_internal (2), gui: bui_shared (1). Used by src: tab_internal (2), include: bui_window (2), src: page_view_internal (1).

- `include/fb_panes.h` ranks 1 by PageRank, 8 importers, 25 symbols: fbp_css_kind: Live CSS editing: what line `line` of the CSS panel's text stands for.
- `include/fb_cmdline.h` ranks 2 by PageRank, 5 importers, 18 symbols: fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown when a completion is ambiguous typedef struct fbc_history { char  *items[FBC_HIST_MAX];  /* oldest...
- `fuzz/fuzz_dbg_core.c` ranks 3 by PageRank, 0 importers, 2 symbols: The debugger's list of breakpoints crosses a pipe as text (spec/debugger.md): what is read writes back the same, a refused text changes nothing, and the panel's line reader stays inside what it is given.
- Hotspot `include/fb_panes.h`: 25 symbols, 9 connections (score 0.02).
- Hotspot `src/fb_cmdline.c`: 13 symbols, 9 connections (score 0.02).
- Dataflow: 2 INFERRED issues (first: UNCHECKED_ALLOC in LLVMFuzzerTestOneInput).
- Key entities: file:include/fb_panes.h, file:include/fb_cmdline.h, file:src/fb_panes.c, file:tests/test_fb_panes.c, file:src/fb_cmdline.c, file:tests/test_fb_cmdline.c, file:fuzz/fuzz_dbg_core.c, file:fuzz/fuzz_fb_cmdline.c
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 8.

## include: download (`c18`, community, rating 0.3)

8 files under include (c 6, h 2), mostly utility. Core file include/pdf_export.h (PageRank 0.0020, imported by 5 files): pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row. Key abstractions: pe_status, FREEDOM_PDF_EXPORT_H, PE_NAME_MAX, PE_EXT, PE_EXT_PNG, PE_FALLBACK_NAME. Used by include: bui_window (2), src: page_view_internal (1).

- `include/pdf_export.h` ranks 1 by PageRank, 5 importers, 10 symbols: pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h without ever splitting a row.
- `include/download.h` ranks 2 by PageRank, 5 importers, 15 symbols: dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `fuzz/fuzz_download.c` ranks 3 by PageRank, 0 importers, 1 symbols.
- Hotspot `tests/test_pdf_export.c`: 30 symbols, 8 connections (score 0.02).
- Hotspot `tests/test_download.c`: 24 symbols, 10 connections (score 0.02).
- Key entities: file:tests/test_pdf_export.c, file:tests/test_download.c, file:src/download.c, file:include/download.h, file:include/pdf_export.h, file:src/pdf_export.c, file:fuzz/fuzz_pdf_export.c, file:fuzz/fuzz_download.c
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 7.

## include: media_probe (`c19`, community, rating 0.2)

6 files under include (c 4, h 2), mostly utility. Core file include/media_probe.h (PageRank 0.0017, imported by 4 files). Key abstractions: mpr_container, mpr_info, mpr_status, FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES. Used by src: tab_internal (1).

- `include/media_probe.h` ranks 1 by PageRank, 4 importers, 9 symbols.
- `include/media_probe_audio.h` ranks 2 by PageRank, 2 importers, 2 symbols: mpra_probe: 1 when it is one of them, with *seconds its length (0 = unknown, may be not finite: the caller * bounds it); 0 otherwise.
- `fuzz/fuzz_media_probe.c` ranks 3 by PageRank, 0 importers, 1 symbols.
- Hotspot `tests/test_media_probe.c`: 11 symbols, 8 connections (score 0.02).
- Hotspot `src/media_probe.c`: 15 symbols, 6 connections (score 0.01).
- Surprising bridge: fuzz_text_select.c <-> media_probe_audio.c (12 hops across communities).
- Key entities: file:src/media_probe.c, file:src/media_probe_audio.c, file:tests/test_media_probe.c, file:include/media_probe.h, file:include/media_probe_audio.h, file:fuzz/fuzz_media_probe.c, sym:src/media_probe_audio.c::OGG_PAGE@40, sym:src/media_probe_audio.c::OGG_TAIL@41
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 5.

## tools (`c20`, community, rating 0.2)

5 files under tools (py 5), mostly utility. Core file tools/guitime.py (PageRank 0.0022, imported by 4 files): guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". Key abstractions: start_display, one_run, main, phase_ms, one_page, main.

- `tools/guitime.py` ranks 1 by PageRank, 4 importers, 3 symbols: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- `tools/guiscroll.py` ranks 2 by PageRank, 0 importers, 4 symbols: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames AFTER that: the page is loaded in a nested weston (Xvfb + weston, pixman...
- `tools/guishot.py` ranks 3 by PageRank, 0 importers, 4 symbols: guishot -- a picture of the REAL Freedom window for the README.
- Hotspot `tools/hitparity.py`: 6 symbols, 13 connections (score 0.02).
- Hotspot `tools/guitime.py`: 3 symbols, 12 connections (score 0.02).
- Key entities: file:tools/guitime.py, file:tools/hitparity.py, file:tools/guishot.py, file:tools/guiscroll.py, file:tools/guistall.py, sym:tools/guiscroll.py::main@95, sym:tools/guitime.py::main@96, sym:tools/guiscroll.py::one_page@48
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 4.

## include: sel_syntax (`c21`, community, rating 0.1)

4 files under include (c 3, h 1), mostly utility. Core file include/sel_syntax.h (PageRank 0.0018, imported by 4 files): sel_syntax (sx_) -- is a selectors string well formed? Key abstractions: FREEDOM_SEL_SYNTAX_H, SX_MAX_DEPTH, sx_valid, LLVMFuzzerTestOneInput, sx_in, FAIL. Used by src: tab_internal (1).

- `include/sel_syntax.h` ranks 1 by PageRank, 4 importers, 3 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- `fuzz/fuzz_sel_syntax.c` ranks 2 by PageRank, 0 importers, 1 symbols: sel_syntax (spec/sel_syntax.md) over hostile selector strings.
- `src/sel_syntax.c` ranks 3 by PageRank, 0 importers, 20 symbols: sel_syntax (sx_) -- is a selectors string well formed?
- Hotspot `tests/test_sel_syntax.c`: 8 symbols, 8 connections (score 0.01).
- Hotspot `src/sel_syntax.c`: 20 symbols, 3 connections (score 0.01).
- Key entities: file:src/sel_syntax.c, file:tests/test_sel_syntax.c, file:include/sel_syntax.h, file:fuzz/fuzz_sel_syntax.c, sym:src/sel_syntax.c::FAIL@9, sym:src/sel_syntax.c::attribute@139, sym:src/sel_syntax.c::balanced@86, sym:src/sel_syntax.c::complex_sel@207
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 3.

## include: text_codec (`c22`, community, rating 0.1)

4 files under include (c 3, h 1), mostly utility. Core file include/text_codec.h (PageRank 0.0019, imported by 4 files): tcd_state: #ifndef FREEDOM_TEXT_CODEC_H #define FREEDOM_TEXT_CODEC_H #ifdef __cplusplus #error "Freedom is pure C." #endif #include <stddef.h> #include <stdint.h> typedef enum tcd_encoding { TCD_NONE = 0, TCD_UTF8, TCD_UTF16LE... Key abstractions: tcd_encoding, tcd_status, tcd_state, FREEDOM_TEXT_CODEC_H, ignore_bom, tcd_name. Used by src: tab_internal (1).

- `include/text_codec.h` ranks 1 by PageRank, 4 importers, 7 symbols: tcd_state: #ifndef FREEDOM_TEXT_CODEC_H #define FREEDOM_TEXT_CODEC_H #ifdef __cplusplus #error "Freedom is pure C." #endif #include <stddef.h> #include <stdint.h> typedef enum tcd_encoding { TCD_NONE = 0, TCD_UTF8, TCD_UTF16LE...
- `fuzz/fuzz_text_codec.c` ranks 2 by PageRank, 0 importers, 2 symbols.
- `src/text_codec.c` ranks 3 by PageRank, 0 importers, 11 symbols: text_codec -- Encoding Standard decoders (spec/text_codec.md).
- Hotspot `tests/test_text_codec.c`: 7 symbols, 9 connections (score 0.01).
- Hotspot `include/text_codec.h`: 7 symbols, 6 connections (score 0.01).
- Dataflow: 1 INFERRED issues (first: DEAD_STORE in LLVMFuzzerTestOneInput).
- Key entities: file:src/text_codec.c, file:include/text_codec.h, file:tests/test_text_codec.c, file:fuzz/fuzz_text_codec.c, sym:src/text_codec.c::is_space@29, sym:src/text_codec.c::label_row@7, sym:src/text_codec.c::put_cp@49, sym:src/text_codec.c::restart@95
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 3.

## include: subreq_batch (`c23`, community, rating 0.1)

3 files under include (c 2, h 1), mostly utility. Core file include/subreq_batch.h (PageRank 0.0014, imported by 3 files): sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest... Key abstractions: sqb_req, sqb_res, SUBREQ_BATCH_H, SQB_MAX_JOBS, ok, sqb. Used by src: tab_internal (1).

- `include/subreq_batch.h` ranks 1 by PageRank, 3 importers, 17 symbols: sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char *method, *url, *body; size_t      body_len; const char *headers;            /* already sanitized by the caller; may be "" int         dest...
- `src/subreq_batch.c` ranks 2 by PageRank, 0 importers, 20 symbols: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- `tests/test_subreq_batch.c` ranks 3 by PageRank, 0 importers, 13 symbols: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Hotspot `tests/test_subreq_batch.c`: 13 symbols, 12 connections (score 0.02).
- Hotspot `src/subreq_batch.c`: 20 symbols, 7 connections (score 0.02).
- Key entities: file:src/subreq_batch.c, file:include/subreq_batch.h, file:tests/test_subreq_batch.c, sym:src/subreq_batch.c::_GNU_SOURCE@2, sym:src/subreq_batch.c::all_done_locked@170, sym:src/subreq_batch.c::batch_destroy@59, sym:src/subreq_batch.c::dup_n@38, sym:src/subreq_batch.c::job_free@52
- Rating 0.1/10 = 7 x PageRank share 0.01 + 3 x risk 0.00. Internal imports: 2.

## src/shims: members (`c25`, community, rating 0.1)

2 files under src/shims (js 2), mostly utility. Core file src/shims/fullscreen.js (PageRank 0.0009, imported by 1 files): The Fullscreen API's page half (spec/fullscreen.md). Key abstractions: allowed, fire, top, refuse, laid, enter.

- `src/shims/fullscreen.js` ranks 1 by PageRank, 1 importers, 10 symbols: The Fullscreen API's page half (spec/fullscreen.md).
- `src/shims/members.js` ranks 2 by PageRank, 0 importers, 18 symbols: Members of the platform's interfaces that need no engine (spec/js_web.md 14): legacy reflections, constants, prefixed aliases and what a browser answers when the thing behind them is not there.
- Hotspot `src/shims/members.js`: 18 symbols, 179 connections (score 0.24).
- Hotspot `src/shims/fullscreen.js`: 10 symbols, 57 connections (score 0.08).
- Key entities: file:src/shims/members.js, file:src/shims/fullscreen.js, sym:src/shims/fullscreen.js::exitFullscreen@54, sym:src/shims/fullscreen.js::requestFullscreen@45, sym:src/shims/fullscreen.js::allowed@10, sym:src/shims/fullscreen.js::enter@24, sym:src/shims/fullscreen.js::fire@13, sym:src/shims/fullscreen.js::laid@20
- Rating 0.1/10 = 7 x PageRank share 0.01 + 3 x risk 0.00. Internal imports: 1.
