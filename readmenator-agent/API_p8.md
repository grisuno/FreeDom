# API (page 8 of 25)
Previous: [API_p7.md](API_p7.md)

## include/box_style.h
Depends on: `include/css.h`
Imported by: `gui/bui_mask_img.c`, `gui/bui_window.h`, `include/box_tree.h`, `src/box_style.c`, `src/box_tree.c`, `src/dom_debug.c`, `src/page_view_internal.h`, `src/render_doc.c`, `tests/test_box_style.c`, `tests/test_dom_debug.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`
- `box` (function) `include/box_style.h:115` `* in_list nonzero when the block sits inside a list item: it then takes * the <li> box (zero margin), keeping items...`
- `BX_TROLE_NONE` (function) `include/box_style.h:144` `* BX_TROLE_NONE (an unrecognised element joins no table -- fail closed). */ bx_table_role bx_table_role_of(const...`
- `bx_display_name` (function) `include/box_style.h:156` `const char *bx_display_name(bx_display d);` -- Stable, short English name of a display type for structured/agent output.
- `bx_width_cap` (function) `include/box_style.h:183` `double bx_width_cap(int w_px, int w_pct, double avail_w);` -- Effective width cap combining the px cap (w_px, 0 = none) with a symbolic per-mille cap (w_pct, 0 = none; Hito 32)...
- `bx_width_cap2` (function) `include/box_style.h:188` `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w);` -- The used width cap of an element: the tighter of its `width` (w_px, w_pct) and its `max-width` (mw_px, mw_pct), each...
- `bx_replaced_box` (function) `include/box_style.h:207` `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den, double avail_w, double *out_w, double *out_h);` -- CSS Sizing 4 section 4: when one axis is definite and an aspect-ratio is present, the ratio supplies the other.
- `bx_border_box_h` (function) `include/box_style.h:221` `double bx_border_box_h(double declared_h, int border_box, double pad_t, double pad_b, double bord_t, double bord_b);` -- Border-box height for a DECLARED height under box-sizing (CSS 2.1 10.6.3, CSS Box Sizing 3 section 4).
- `block` (function) `include/box_style.h:227` `* indefinite containing block (cb_h < 0) the value behaves as auto: -1. * Without a percentage it is px_val...`
- `bx_line_height_px` (function) `include/box_style.h:240` `double bx_line_height_px(int line_scale, double font_px);` -- The used line-height in px of text at font_px for a css line_scale value (spec/box_style.md 4c): 0 = normal (returns...
- `bx_definite_content_h` (function) `include/box_style.h:242` `double bx_definite_content_h(double h, double min_h, double max_h, int border_box, double v_edges);`
- `page` (function) `include/box_style.h:246` `* instead of letting it extend the page (CSS 2.1 section 10.7 + 11.1.1). That * is the case unless BOTH overflow...`
- `bx_lp_px` (function) `include/box_style.h:268` `double bx_lp_px(int px_val, int pct_pm, double basis);` -- half plus pct_pm per-mille of `basis`.
- `bx_rel_shift` (function) `include/box_style.h:274` `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis);` -- position:relative (CSS 2.1 9.4.3): the shift of one axis from its two insets (px + per-mille, the pair of a...
- `bx_content_cap` (function) `include/box_style.h:282` `double bx_content_cap(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` -- Content-width cap adjusted for box-sizing (2026-07-11).
- `bx_border_span` (function) `include/box_style.h:293` `double bx_border_span(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` -- The border-inclusive span the painter lays a box out with (its content plus left/right border; padding sits outside it).
- `bx_flex_max_clamp` (function) `include/box_style.h:299` `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box, double pad_bord_h, double margin_h);` -- Flexbox 1 9.2.3: an item's OUTER flex base size clamped by its max-width (the hypothetical main size). mw_cap <= 0 =...
- `bx_flex_min_clamp` (function) `include/box_style.h:305` `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box, double pad_bord_h, double margin_h);` -- The min-width half of the same clamp (Flexbox 9.2.3): an outer base below the item's min-width (converted to the...
- `bx_background_layer` (function) `include/box_style.h:338` `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h, double *out_x, double *out_y);`

## include/box_tree.h
Depends on: `include/box_style.h`, `include/flex_layout.h`, `include/page_view.h`
Imported by: `fuzz/fuzz_box_tree.c`, `gui/bui_window.h`, `src/box_tree.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_box_tree.c`
- `closed` (function) `include/box_tree.h:34` `* fails closed (BT_ERR_RANGE) instead of overflowing the stack. */ #define BT_MAX_DEPTH 64u #define BT_MAX_CHILDREN...`
- `one` (function) `include/box_tree.h:112` `* of forcing them all onto one (flex-wrap);`
- `line` (function) `include/box_tree.h:133` `* its line (already resolved from align-self / the * container's align-items by the caller). */ /* this node as a...`
- `node` (function) `include/box_tree.h:183` `* node (x/y parent-relative, w/h border-box). display:none nodes get a zero rect and * take no space. The caller...`
- `bt_abs_auto_shift` (function) `include/box_tree.h:223` `double bt_abs_auto_shift(double avail, double size, int horizontal);` -- Offset of an absolutely positioned box between two declared insets when BOTH its margins on that axis are auto (CSS...
- `bt_position_of` (function) `include/box_tree.h:228` `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y, const...` -- Border-box origin of the single positioned box i, by the rules of bt_resolve_positioning_ex and without its paint...
- `flow` (function) `include/box_tree.h:236` `* position is where the box would have started in flow (CSS 2.2 §10.3.7/§10.6.4);`
- `bottom` (function) `include/box_tree.h:243` `* bottom with auto top still anchors bottom (R8). * `placed` (may be NULL) marks which boxes have an in-flow rect in...`
- `placed` (function) `include/box_tree.h:250` `* box counts as placed (legacy behaviour). * bt_resolve_positioning delegates with NULL arrays (legacy behaviour)....`
- `bt_box_hidden` (function) `include/box_tree.h:268` `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid);` -- Stage 2b visibility gate: 1 when the box at `bid` or any ancestor on the parent_id chain has visibility...
- `bt_in_subtree` (function) `include/box_tree.h:274` `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid);` -- 1 when box `bid` is `root` or a descendant of it on the parent_id chain, else 0 (ancestors, siblings, out-of-range...
- `bt_oof_anchor` (function) `include/box_tree.h:288` `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid);` -- Stage 2d out-of-flow subtree classification (spec/box_engine.md).
- `bt_oof_root` (function) `include/box_tree.h:289` `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid);`
- `bt_fixed_pinned` (function) `include/box_tree.h:301` `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid);` -- Viewport pinning (spec/box_engine.md "Fixed pinned to the viewport"): 1 when box `bid` is position:fixed or lies...
- `insets` (function) `include/box_tree.h:305` `* minus the two insets (px half + per-mille half of cb), an auto/unset inset * counting 0, never below 0. *both (may...`
- `bt_containing_block` (function) `include/box_tree.h:315` `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y...` -- The containing block of box i as the positioning solver resolves it: the viewport for FIXED (and for ABSOLUTE with...
- `bt_defer_roots` (function) `include/box_tree.h:338` `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos, const char...` -- (an absolute backdrop, say) comes EARLIER in the tree than S, S must paint above it -- but the painter draws all...

## include/browser.h
Imported by: `fuzz/fuzz_browser.c`, `gui/bui_window.h`, `src/browser.c`, `tests/test_browser.c`
- `state` (function) `include/browser.h:76` `* state (frees old history and page buffers). */ browser_status browser_init(browser_state *bs);`
- `browser_free` (function) `include/browser.h:80` `void browser_free(browser_state *bs);` -- Zero-initialise or reset a state.
- `browser_set_page` (function) `include/browser.h:85` `* browser_set_page() with the result. */ browser_status browser_navigate(browser_state *bs, const char *url);`
- `one` (function) `include/browser.h:108` `* A navigate while pending first aborts the pending one (the new one replaces it);`
- `browser_commit_pending` (function) `include/browser.h:111` `void browser_commit_pending(browser_state *bs);` -- Provisional navigation (spec/browser.md 3c). commit: the document (or its error page) landed -- the entry stays and...
- `browser_abort_pending` (function) `include/browser.h:112` `int browser_abort_pending(browser_state *bs);`
- `browser_has_pending` (function) `include/browser.h:113` `int browser_has_pending(const browser_state *bs);`
- `browser_entry_doc` (function) `include/browser.h:116` `int browser_entry_doc(const browser_state *bs, size_t pos);` -- Provisional navigation (spec/browser.md 3c). commit: the document (or its error page) landed -- the entry stays and...
- `browser_doc_index` (function) `include/browser.h:120` `int browser_doc_index(const browser_state *bs);` -- Index of the current entry within its document's contiguous run of entries (0 for * the entry the document was...
- `browser_set_entry_scroll` (function) `include/browser.h:126` `void browser_set_entry_scroll(browser_state *bs, double scroll);` -- Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a same-document...
- `browser_entry_scroll` (function) `include/browser.h:127` `double browser_entry_scroll(const browser_state *bs);`
- `browser_can_back` (function) `include/browser.h:130` `int browser_can_back(const browser_state *bs);` -- Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a same-document...
- `browser_can_forward` (function) `include/browser.h:131` `int browser_can_forward(const browser_state *bs);`
- `browser_current_url` (function) `include/browser.h:132` `const char *browser_current_url(const browser_state *bs);`
- `browser_is_exception` (function) `include/browser.h:135` `int browser_is_exception(const browser_state *bs, const char *host);` -- Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a same-document...
- `browser_url_bar_selection` (function) `include/browser.h:167` `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len);` -- If a selection exists, writes its start offset and length and returns 1; else 0. * Lets the GUI copy/cut the...
- `browser_url_bar_delete_selection` (function) `include/browser.h:171` `int browser_url_bar_delete_selection(browser_state *bs);` -- Removes the selected range (if any), placing the cursor at its start; returns 1 if * something was removed, else 0.
- `copied` (function) `include/browser.h:179` `* copied (truncated to fit) and shown until now_ms reaches the expiry * (now_ms + BROWSER_STATUS_DURATION_MS). A...`
- `browser_status_text` (function) `include/browser.h:186` `const char *browser_status_text(const browser_state *bs, uint64_t now_ms);` -- Transient status line (a toast, e.g. "blocked: insecure http link"). msg is copied (truncated to fit) and shown...
- `browser_closed_pop` (function) `include/browser.h:201` `int browser_closed_pop(browser_closed *c, char *out, size_t cap);` -- Takes the most recently closed URL into out[cap].

## include/cached_fetch.h
Depends on: `include/http_cache.h`, `include/secure_fetch.h`
Imported by: `gui/bui_window.h`, `src/cached_fetch.c`, `tests/test_cached_fetch.c`
- `cf_set_store` (function) `include/cached_fetch.h:30` `void cf_set_store(hc_store *store);` -- Cache-aware GET.
- `cf_store` (function) `include/cached_fetch.h:31` `hc_store *cf_store(void);`
- `cf_attach_redirect_memory` (function) `include/cached_fetch.h:38` `void cf_attach_redirect_memory(hc_store *store);` -- conditional GET is sent to the stored FINAL url and a 304 serves the stored body. sf_status cf_get_with(hc_store...

## include/canvas2d.h
Depends on: `include/freedom_config.h`
Imported by: `fuzz/fuzz_canvas2d.c`, `src/canvas2d.c`, `src/js_canvas.c`, `tests/test_canvas2d.c`
- `c2d_free` (function) `include/canvas2d.h:51` `void c2d_free(c2d_canvas *c);`
- `c2d_width` (function) `include/canvas2d.h:55` `uint32_t c2d_width(const c2d_canvas *c);`
- `c2d_height` (function) `include/canvas2d.h:56` `uint32_t c2d_height(const c2d_canvas *c);`
- `c2d_save` (function) `include/canvas2d.h:59` `void c2d_save(c2d_canvas *c);` -- Setting width/height: cleared to transparent and the context state reset (also for the * same size).
- `c2d_restore` (function) `include/canvas2d.h:60` `void c2d_restore(c2d_canvas *c);`
- `c2d_set_transform` (function) `include/canvas2d.h:61` `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);`
- `c2d_transform` (function) `include/canvas2d.h:62` `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);`
- `c2d_get_transform` (function) `include/canvas2d.h:63` `void c2d_get_transform(const c2d_canvas *c, double m[6]);`
- `c2d_set_global_alpha` (function) `include/canvas2d.h:64` `void c2d_set_global_alpha(c2d_canvas *c, double a);`
- `c2d_global_alpha` (function) `include/canvas2d.h:65` `double c2d_global_alpha(const c2d_canvas *c);`
- `c2d_composite` (function) `include/canvas2d.h:69` `const char *c2d_composite(const c2d_canvas *c);`
- `c2d_set_line_width` (function) `include/canvas2d.h:70` `void c2d_set_line_width(c2d_canvas *c, double w);`
- `c2d_set_line_cap` (function) `include/canvas2d.h:71` `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap);`
- `c2d_set_line_join` (function) `include/canvas2d.h:72` `void c2d_set_line_join(c2d_canvas *c, c2d_join join);`
- `c2d_set_miter_limit` (function) `include/canvas2d.h:73` `void c2d_set_miter_limit(c2d_canvas *c, double m);`
- `c2d_set_smoothing` (function) `include/canvas2d.h:76` `void c2d_set_smoothing(c2d_canvas *c, int on);`
- `c2d_set_color` (function) `include/canvas2d.h:79` `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4]);` -- A Compositing 1 operation name ("source-over", "multiply", ...).
- `c2d_set_none` (function) `include/canvas2d.h:85` `void c2d_set_none(c2d_canvas *c, int which);` -- Gradients: stops are (offset, r, g, b, a) quintuples, offsets in [0,1], n <= C2D_MAX_STOPS. * kind 0 = linear...
- `c2d_begin_path` (function) `include/canvas2d.h:88` `void c2d_begin_path(c2d_canvas *c);` -- Gradients: stops are (offset, r, g, b, a) quintuples, offsets in [0,1], n <= C2D_MAX_STOPS. * kind 0 = linear...
- `c2d_move_to` (function) `include/canvas2d.h:89` `void c2d_move_to(c2d_canvas *c, double x, double y);`
- `c2d_line_to` (function) `include/canvas2d.h:90` `void c2d_line_to(c2d_canvas *c, double x, double y);`
- `c2d_close_path` (function) `include/canvas2d.h:91` `void c2d_close_path(c2d_canvas *c);`
- `c2d_quad_to` (function) `include/canvas2d.h:92` `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y);`
- `c2d_bezier_to` (function) `include/canvas2d.h:93` `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, double y);`
- `c2d_rect` (function) `include/canvas2d.h:99` `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h);`
- `c2d_fill` (function) `include/canvas2d.h:100` `void c2d_fill(c2d_canvas *c, int evenodd);`
- `c2d_stroke` (function) `include/canvas2d.h:101` `void c2d_stroke(c2d_canvas *c);`
- `c2d_clip` (function) `include/canvas2d.h:102` `void c2d_clip(c2d_canvas *c, int evenodd);`
- `c2d_is_point_in_path` (function) `include/canvas2d.h:103` `int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd);`
- `c2d_path_stash` (function) `include/canvas2d.h:107` `void c2d_path_stash(c2d_canvas *c);` -- Path2D support: set the current path aside (one level), replay another, then bring it back.
- `c2d_path_unstash` (function) `include/canvas2d.h:108` `void c2d_path_unstash(c2d_canvas *c);`
- `c2d_fill_rect` (function) `include/canvas2d.h:111` `void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h);` -- Path2D support: set the current path aside (one level), replay another, then bring it back.
- `c2d_stroke_rect` (function) `include/canvas2d.h:112` `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h);`
- `c2d_clear_rect` (function) `include/canvas2d.h:113` `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h);`
- `c2d_pixels` (function) `include/canvas2d.h:135` `const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride);` -- The surface as premultiplied ARGB32 (flushed), valid until the next operation.
- `c2d_take_dirty` (function) `include/canvas2d.h:137` `int c2d_take_dirty(c2d_canvas *c);` -- The surface as premultiplied ARGB32 (flushed), valid until the next operation.
- `c2d_parse_color` (function) `include/canvas2d.h:141` `int c2d_parse_color(const char *s, double rgba[4]);` -- The surface as premultiplied ARGB32 (flushed), valid until the next operation.
- `written` (function) `include/canvas2d.h:143` `* written (cap >= 32 always suffices) or 0 when it does not fit. */ size_t c2d_serialize_color(const double rgba[4]...`

## include/chrome_layout.h
Imported by: `fuzz/fuzz_chrome_layout.c`, `gui/browser_ui_internal.h`, `src/chrome_layout.c`, `tests/test_chrome_layout.c`
- `chl_set_actions` (function) `include/chrome_layout.h:94` `void chl_set_actions(chl_layout *l, int n);` -- Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `chl_tab_rect` (function) `include/chrome_layout.h:97` `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r);` -- Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `chl_tab_close_rect` (function) `include/chrome_layout.h:98` `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r);`
- `chl_rect_has` (function) `include/chrome_layout.h:101` `int chl_rect_has(chl_rect r, double x, double y);` -- Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `chl_tab_drop_index` (function) `include/chrome_layout.h:109` `int chl_tab_drop_index(const chl_layout *l, double x);` -- Absolute index of the visible tab slot under x (clamped to the visible tabs): where a * dragged tab dropped at x...
- `chl_move_index` (function) `include/chrome_layout.h:113` `int chl_move_index(int i, int from, int to);` -- Where element i ends up after the element at `from` moves to `to` (the others shift to * close the gap and open the...
- `chl_tab_for_digit` (function) `include/chrome_layout.h:116` `int chl_tab_for_digit(int digit, int tab_count);` -- Where element i ends up after the element at `from` moves to `to` (the others shift to * close the gap and open the...
- `chl_tab_fallback_title` (function) `include/chrome_layout.h:121` `void chl_tab_fallback_title(const char *url, char *out, size_t cap);` -- A tab label for a page without <title> (Firefox): a file's name for file: URLs and local paths, otherwise the URL...
- `chl_identity_label` (function) `include/chrome_layout.h:172` `const char *chl_identity_label(chl_identity id);` -- CHL_ID_CLASSICAL,   /* https, TLS 1.3 classical key exchange CHL_ID_WEAK,        /* https under the per-host...

## include/compositor.h
Imported by: `gui/bui_window.h`, `src/box_tree.c`, `src/compositor.c`, `tests/test_compositor.c`
- `cx_forms_stacking_context` (function) `include/compositor.h:60` `int cx_forms_stacking_context(const cx_style *s);` -- Does this box establish a stacking context?
- `cx_item_compare` (function) `include/compositor.h:80` `int cx_item_compare(const cx_item *a, const cx_item *b);` -- Total paint order: layer ascending, then z-index ascending (auto == 0), then document order ascending.
- `cx_sort` (function) `include/compositor.h:84` `void cx_sort(cx_item *items, size_t n);` -- Stable in-place sort of `items` into paint order (uses cx_item_compare).
- `cx_ink_reach` (function) `include/compositor.h:91` `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset);` -- How far (px, >= 0) a box's paint may reach beyond its border box (spec/compositor.md, tanda 95): each outset...
- `cx_span_visible` (function) `include/compositor.h:95` `int cx_span_visible(double top, double h, double reach, double view_top, double view_h);` -- 1 when [top - reach, top + h + reach] touches [view_top, view_top + view_h] (edges * included), else 0.

## include/css.h
Depends on: `include/css_color.h`, `include/css_counter.h`, `include/css_mq.h`
Imported by: `fuzz/fuzz_border_collapse.c`, `fuzz/fuzz_css.c`, `fuzz/fuzz_ext_api.c`, `fuzz/fuzz_grid_tracks.c`, `fuzz/fuzz_text_case.c`, `gui/bui_mask_img.c`, `gui/bui_theme.c`, `gui/bui_window.h`, `include/box_style.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_decl.h`, `include/css_select.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `src/border_collapse.c`, `src/box_tree.c`, `src/compositor.c`, `src/css_atrule.c`, `src/css_box.c`, `src/css_internal.h`, `src/css_length.c`, `src/css_text.c`, `src/css_values.c`, `src/dom_debug.c`, `src/grid_tracks.c`, `src/js_native.c`, `src/page_view_internal.h`, `src/render_doc.c`, `src/tab_internal.h`, `src/text_case.c`, `src/text_shape.c`, `tests/test_border_collapse.c`, `tests/test_box_tree.c`, `tests/test_compositor.c`, `tests/test_css.c`, `tests/test_css_drops.c`, `tests/test_css_gradient.c`, `tests/test_css_length.c`, `tests/test_css_text.c`, `tests/test_css_values.c`, `tests/test_dom_debug.c`, `tests/test_grid_tracks.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`, `tests/test_tab.c`, `tests/test_text_case.c`, `tests/test_text_shape.c`, `tests/test_webfont_load.c`
- `verbatim` (function) `include/css.h:104` `* the quoted row strings verbatim (flex_layout parses them);`
- `css_line_height_px` (function) `include/css.h:120` `static inline double css_line_height_px(int line_scale, double font_px)` -- A line-height that is an absolute <length> (px, pt, rem, ...) is NOT a multiple of the font-size (CSS 2.1 10.8.1)...
- `POINTER` (function) `include/css.h:259` `* POINTER (shows the hand cursor already used for links) from every other value * (shows the default arrow);`
- `interp_color_scheme` (function) `include/css.h:411` `int interp_color_scheme(const char *v);` -- /* content-visibility.
- `container` (function) `include/css.h:747` `* container (Display 3 section 2);`
- `family` (function) `include/css.h:804` `* LOCAL family (spec/text_shape.md section 7);`
- `translate` (function) `include/css.h:982` `* translate()/translateX()/translateY();`
- `scaleY` (function) `include/css.h:983` `* scaleY() as a PERCENT of identity (100 = scale(1) * convention);`
- `declared` (function) `include/css.h:987` `* function was not declared (identity: 0 offset / 100% scale / 0deg). * Percentage translate arguments are not...`
- `slots` (function) `include/css.h:996` `* parse time into ALL seven slots (singular matrices fail closed);`
- `parent` (function) `include/css.h:1111` `* parent (the root) leaves the initial values. */ void css_inherit_from(css_style *st, const css_style *parent);`
- `css_sheet_uses_counters` (function) `include/css.h:1156` `int css_sheet_uses_counters(const css_sheet *sheet);` -- 1 when any rule of the sheet declares counter-reset / counter-increment. page_view * runs its document-order counter...
- `css_sheet_viewport_h` (function) `include/css.h:1159` `double css_sheet_viewport_h(const css_sheet *sheet);` -- 1 when any rule of the sheet declares counter-reset / counter-increment. page_view * runs its document-order counter...
- `css_sheet_uses_containers` (function) `include/css.h:1163` `int css_sheet_uses_containers(const css_sheet *sheet);` -- 1 when the sheet holds any rule gated by an @container condition: only then does * the engine need to track query...
- `palette` (function) `include/css.h:1180` `* so an inactive theme * palette (a dark palette in a light render) can never clobber the active one. *...`
- `them` (function) `include/css.h:1235` `* all of them (CSS Cascade 5 section 6.2). Page text must pass through css_defang_origin first. */ #define...`
- `css_free` (function) `include/css.h:1243` `void css_free(css_sheet *s);` -- Replaces every U+FFFF in s[0,n) (UTF-8 EF BF BF) by U+FFFD in place, so hostile text can never * spell...
- `order` (function) `include/css.h:1246` `* cascade order (specificity, then document order), then the element's own * inline_style (which wins)....`
- `css_custom_value` (function) `include/css.h:1344` `int css_custom_value(const css_sheet *sheet, const struct cvr_chain *vars, const char *name, char *out, size_t cap);` -- As css_resolve, but matches descendant (`A B`) and child (`A > B`) combinators against el's ancestor chain. el ==...
- `inherited_px` (function) `include/css.h:1370` `* whose PARENT computes to inherited_px (<= 0 = unknown -> the CSS initial). * * Exported because the caller that...`
- `css_ua_heading_em` (function) `include/css.h:1382` `double css_ua_heading_em(int level);` -- The user-agent sheet's font-size of <h1>..<h6> as a multiple of the parent's (HTML Rendering 15.3.6: 2em, 1.5em...
- `name` (function) `include/css.h:1387` `* name (NULL = not a heading). */ double css_computed_font_size_for_tag(const css_style *o, double inherited_px...`
- `css_font_face_count` (function) `include/css.h:1397` `size_t css_font_face_count(const css_sheet *sheet);` -- Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th...
- `css_font_face_at` (function) `include/css.h:1398` `int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap);`
- `css_resolve_anim_keyframes` (function) `include/css.h:1406` `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);` -- Resolve @keyframes: scans sheet->keyframes[] for a name matching s->anim_name (first-char match).
- `css_sheet_state_hit` (function) `include/css.h:1411` `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const struct css_element *el);` -- True when a compound of some selector asks for one of the CSEL_STATE_* bits (also inside :not() and the like) and...

## include/css_atrule.h
Imported by: `src/css_atrule.c`, `src/css_internal.h`, `tests/test_css_atrule.c`
- `car_supports` (function) `include/css_atrule.h:30` `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops);` -- The questions @supports asks the caller's own engine. prop is lowercased and * both strings are trimmed and...
- `car_layer_rank` (function) `include/css_atrule.h:41` `int car_layer_rank(car_layers *L, const char *name, size_t len);` -- Rank (1..CAR_MAX_LAYERS) of the layer whose full dotted name is name[0,len), registering it on first sight. len == 0...
- `car_effective_spec` (function) `include/css_atrule.h:45` `int car_effective_spec(int spec, int layer, int important);` -- Folds layer rank and specificity into one comparable value (layer first). layer * 0 = unlayered.

## include/css_box.h
Depends on: `include/css_decl.h`
Imported by: `src/css_box.c`, `src/css_internal.h`, `src/css_mq.c`, `src/css_text.c`, `tests/test_css_box.c`
- `cb_length_px` (function) `include/css_box.h:15` `int cb_length_px(const char *v, double *px);`
- `cb_interp_len_px` (function) `include/css_box.h:17` `int cb_interp_len_px(const char *v, double *px);` -- #ifdef __cplusplus #error "Freedom is pure C (C11).
- `block` (function) `include/css_box.h:21` `* For contexts with no element and no containing block (media query values). */ int cb_math_length_px(const char *v...`
- `cb_interp_len` (function) `include/css_box.h:23` `int cb_interp_len(const char *v, int allow_auto, int *out);`
- `cb_emit_len` (function) `include/css_box.h:24` `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);`
- `cb_expand_box4` (function) `include/css_box.h:26` `int cb_expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);`
- `cb_expand_box2` (function) `include/css_box.h:28` `int cb_expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int...`
- `cb_interp_lp` (function) `include/css_box.h:30` `int cb_interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);`
- `cb_value_em_milli` (function) `include/css_box.h:32` `int cb_value_em_milli(const char *v);`
- `cb_value_lh_milli` (function) `include/css_box.h:34` `int cb_value_lh_milli(const char *v);` -- result, a syntax error or a value that is not a math function: 0, *px untouched. * For contexts with no element and...
- `rectangle` (function) `include/css_box.h:36` `* rectangle (top, right, bottom, left): px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for...`
- `cb_lp_can_be_nonneg` (function) `include/css_box.h:40` `int cb_lp_can_be_nonneg(int px_val, int pct_pm);`
- `cb_next_ws_token` (function) `include/css_box.h:41` `int cb_next_ws_token(const char **p, char *tok, size_t cap);`
- `cb_interp_align` (function) `include/css_box.h:42` `int cb_interp_align(const char *v);`
- `cb_interp_fontsize_ex` (function) `include/css_box.h:43` `int cb_interp_fontsize_ex(const char *v, int *abs_out);`
- `cb_interp_lineheight` (function) `include/css_box.h:44` `int cb_interp_lineheight(const char *v);`
- `cb_lineheight_is_length` (function) `include/css_box.h:47` `int cb_lineheight_is_length(const char *v, int line);` -- 1 when `line` (cb_interp_lineheight of v) came from an em or %: its computed value is a length * of the declaring...
- `cb_interp_weight` (function) `include/css_box.h:48` `int cb_interp_weight(const char *v);`
- `cb_interp_style` (function) `include/css_box.h:49` `int cb_interp_style(const char *v);`
- `cb_interp_textdeco` (function) `include/css_box.h:50` `int cb_interp_textdeco(const char *v);`
- `cb_interp_display` (function) `include/css_box.h:51` `int cb_interp_display(const char *v);`
- `cb_interp_gap` (function) `include/css_box.h:52` `int cb_interp_gap(const char *v);`
- `cb_interp_justify` (function) `include/css_box.h:53` `int cb_interp_justify(const char *v);`
- `cb_interp_gridcols` (function) `include/css_box.h:54` `int cb_interp_gridcols(const char *v);`
- `cb_expand_grid_template_cols` (function) `include/css_box.h:55` `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap);`
- `cb_expand_grid_auto_cols` (function) `include/css_box.h:56` `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap);`
- `strings` (function) `include/css_box.h:58` `* Quoted area strings (the grid-template shorthand's row half) are skipped. */ int...`

## include/css_chain.h
Depends on: `include/css.h`, `include/css_select.h`
Imported by: `src/css_chain.c`, `src/css_has.c`, `src/dom.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_page_view.c`
- `cch_path_new` (function) `include/css_chain.h:70` `cch_path *cch_path_new(void);`
- `cch_path_on_style` (function) `include/css_chain.h:73` `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx);`
- `cch_path_free` (function) `include/css_chain.h:74` `void cch_path_free(cch_path *pa);`
- `cch_element_matches` (function) `include/css_chain.h:85` `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel);` -- Nonzero iff the parsed selector *sel matches element `el`, built against the same bounded ancestor/sibling/attribute...
- `lacks` (function) `include/css_chain.h:89` `* the element lacks (csel's subj_req) is rejected before the ancestor chain is built: on a * query that scans a...`
- `cch_element_matches_any_in` (function) `include/css_chain.h:96` `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n, lxb_dom_element_t *scope);` -- As cch_element_matches_any, with :scope bound to `scope` (Element.querySelector/matches/closest); * NULL keeps the...
- `COMPARED` (function) `include/css_chain.h:102` `* pointer is only ever COMPARED (a detached element is never freed while the document * lives). Returns 1 when the...`
- `cch_state_bits` (function) `include/css_chain.h:115` `unsigned cch_state_bits(const cch_state *s, const void *dom_node);` -- The document's dynamic state (spec/css_select.md "Estado dinamico"): what :hover, :active and * :focus* match.
- `cch_state_of` (function) `include/css_chain.h:119` `cch_state *cch_state_of(lxb_dom_node_t *doc_node);` -- doc_node's state, created zeroed on the first call (it lives as long as the document).
- `cch_state_matters` (function) `include/css_chain.h:124` `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now);` -- True when some rule of sheet could style the document differently in *now than in *was: an element that gained or...
- `box` (function) `include/css_chain.h:127` `* generated box (css_resolve_pseudo) against the same element context. * font_size is el's own COMPUTED font-size...`

## include/css_color.h
Imported by: `gui/bui_theme.c`, `gui/bui_window.h`, `include/css.h`, `src/canvas2d.c`, `src/css_box.c`, `src/css_color.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_text.c`, `src/css_values.c`, `src/ext_action.c`, `src/page_view_internal.h`, `src/pres_hints.c`, `src/svg_paint.c`, `src/svg_render.c`, `tests/test_css_color.c`
- `cc_pack` (function) `include/css_color.h:49` `int cc_pack(cc_rgb c);` -- Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color"...

## include/css_computed.h
Depends on: `include/css.h`
Imported by: `src/css_computed.c`, `src/js_cssom.c`, `src/tab_internal.h`, `tests/test_css_computed.c`
- `ccm_get` (function) `include/css_computed.h:30` `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_ua_display` (function) `include/css_computed.h:33` `const char *ccm_ua_display(const char *tag);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_property_count` (function) `include/css_computed.h:36` `size_t ccm_property_count(void);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_property_name` (function) `include/css_computed.h:37` `const char *ccm_property_name(size_t i);`

## include/css_counter.h
Imported by: `fuzz/fuzz_css_counter.c`, `include/css.h`, `src/css_counter.c`, `tests/test_css_counter.c`
- `cnt_hash` (function) `include/css_counter.h:35` `unsigned cnt_hash(const char *name, size_t len);` -- FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- `written` (function) `include/css_counter.h:38` `* written (0 for `none`) or -1 when invalid. `dflt` is the value of an entry with no * integer: 0 for reset, 1 for...`
- `cnt_parse_quotes` (function) `include/css_counter.h:44` `int cnt_parse_quotes(const char *val, char *out, size_t cap);` -- Normalizes a `quotes` value into `out`: "n" (none), "a" (auto) or 'l' followed by the strings, * each closed by a...
- `cnt_parse_content` (function) `include/css_counter.h:49` `int cnt_parse_content(const char *val, char *out, size_t cap);` -- Parses a `content` value that uses counter()/counters() or a quote keyword.
- `cnt_is_marker` (function) `include/css_counter.h:50` `int cnt_is_marker(const char *s);`
- `cnt_format` (function) `include/css_counter.h:54` `size_t cnt_format(int style, long value, char *out, size_t cap);` -- Formats `value` in `style` (unknown or unrepresentable falls back to decimal). * Returns the length written; always...
- `cnt_state_new` (function) `include/css_counter.h:57` `cnt_state *cnt_state_new(void);`
- `cnt_state_free` (function) `include/css_counter.h:58` `void cnt_state_free(cnt_state *s);`
- `cnt_reset` (function) `include/css_counter.h:63` `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n);` -- An element at tree depth `depth` runs these in order: reset, increment, then set (CSS Lists 3 section 4.3)....
- `cnt_increment` (function) `include/css_counter.h:64` `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n);`
- `cnt_set` (function) `include/css_counter.h:65` `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n);`
- `cnt_leave` (function) `include/css_counter.h:68` `void cnt_leave(cnt_state *s, int depth);` -- The children of an element have all been walked: drop what they created * (instances created at depth >= `depth`...
- `cnt_quotes` (function) `include/css_counter.h:75` `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len);` -- The quotation marks the next cnt_resolve writes: a normalized `quotes` value (NULL or "" is * auto) and, for auto...
- `cnt_resolve` (function) `include/css_counter.h:79` `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx, char *out, size_t cap);` -- Expands a marker against the live state, moving its quote depth.

## include/css_decl.h
Depends on: `include/css.h`, `include/css_select.h`
Imported by: `include/css_box.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_text.h`, `src/css_box.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_text.c`, `src/css_values.c`, `src/page_view_internal.h`, `tests/test_css_box.c`, `tests/test_css_text.c`
- `order` (function) `include/css_decl.h:50` `* The four margin slots are contiguous in CSS shorthand order (top,right,bottom, * left);`
- `contiguous` (function) `include/css_decl.h:65` `* contiguous (dx,dy,color) so expand_shadow writes them as a group. */ P_FONTFAMILY, P_TEXTTRANSFORM...`
- `part` (function) `include/css_decl.h:224` `* each P_CLIP_* edge adds to its px part (the other half of a <length-percentage>). */ P_CLIP_TOP_PM...`

## include/css_gradient.h
Depends on: `include/css_decl.h`
Imported by: `gui/bui_window.h`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_mask.c`, `src/tab_internal.h`, `tests/test_css_gradient.c`
- `cg_first_url` (function) `include/css_gradient.h:13` `int cg_first_url(const char *val, char *out, size_t outcap);` -- The first url(...) token of val, unquoted and trimmed, into out.
- `cg_expand_bg_image` (function) `include/css_gradient.h:15` `int cg_expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...`
- `cg_expand_background` (function) `include/css_gradient.h:17` `int cg_expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...`
- `width` (function) `include/css_gradient.h:21` `* width (x, rx) or height (y, ry);`
- `out` (function) `include/css_gradient.h:36` `* Returns 1 and fills *out (defaults first) when seg is a valid prelude, 0 when seg is not * one (it is a colour...`
- `cg_radial_len_px` (function) `include/css_gradient.h:41` `double cg_radial_len_px(int enc, double dim);` -- The first comma segment of a radial-gradient() argument list, when it is a prelude.
- `zero` (function) `include/css_gradient.h:45` `* floored at a hair above zero (the spec paints the last colour for a degenerate size) and * never non-finite. Pure....`
- `cg_parse_linear` (function) `include/css_gradient.h:55` `int cg_parse_linear(const char *fn, int *angle, int *colors, int *positions);` -- Parses one `linear-gradient(...)` function (the whole text, nothing around it) into its angle (CSS degrees), packed...

## include/css_import.h
Imported by: `fuzz/fuzz_css_import.c`, `fuzz/fuzz_html_parse.c`, `src/css_import.c`, `src/page_view.c`, `src/tab_internal.h`, `tests/test_css_import.c`, `tests/test_tab.c`
- `ci_scan` (function) `include/css_import.h:36` `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap);` -- Reads the leading @import rules of css[0,len) into out (at most cap).
- `ci_wrap` (function) `include/css_import.h:41` `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap);` -- Builds the wrapper for one import: open = "@layer N {@supports (S) {@media M {" (only the parts present) and close =...
- `ci_link_media` (function) `include/css_import.h:53` `int ci_link_media(const char *m, size_t len, char *out, size_t cap);` -- Classifies a <link media> attribute m[0,len) and, for CI_LM_WRAP, copies the whitespace-trimmed list into out...
- `ci_balanced` (function) `include/css_import.h:57` `int ci_balanced(const char *css, size_t len);` -- 1 iff every comment and string in css[0,len) terminates and the braces outside * them never go negative and end at...
- `zero` (function) `include/css_import.h:60` `* outside comments and strings that would take the depth below zero (a stray closer, which * the parser folds into...`
- `url` (function) `include/css_import.h:75` `* rewritten to url("ABS"), ABS = resolve(base, ref) (spec/css_import.md, "Rebase"). * Fragment-only, schemed, empty...`

## include/css_index.h
Depends on: `include/css_select.h`
Imported by: `src/css_index.c`, `src/css_internal.h`, `tests/test_css_index.c`
- `selector` (function) `include/css_index.h:5` `* selective simple selector (id, else first class, else tag, else universal). * cix_candidates returns, in ascending...`
- `cix_build` (function) `include/css_index.h:38` `void cix_build(const css_sel *sels, size_t n, cix_index *idx);` -- Builds the index over sels[0,n) into *idx, overwriting it (a built index must be * cix_free'd first).
- `cix_build_ptrs` (function) `include/css_index.h:41` `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx);` -- Builds the index over sels[0,n) into *idx, overwriting it (a built index must be * cix_free'd first).
- `cix_free` (function) `include/css_index.h:44` `void cix_free(cix_index *idx);` -- Builds the index over sels[0,n) into *idx, overwriting it (a built index must be * cix_free'd first).
- `index` (function) `include/css_index.h:48` `* index (the caller then scans linearly). */ size_t cix_candidates(const cix_index *idx, const css_element *el...`

## include/css_length.h
Imported by: `gui/bui_valign.c`, `src/css_box.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_length.c`, `src/css_mq.c`, `src/css_text.c`, `src/css_values.c`, `src/page_view_internal.h`, `src/svg_render.c`, `tests/test_css_length.c`
- `font` (function) `include/css_length.h:43` `* painter measures it per font (gui/bui_text.c);`
- `prelude` (function) `include/css_length.h:108` `* correct context for a media query prelude (whose `em` is defined to use the * initial font size, never the...`
- `cl_unit_is_font_relative` (function) `include/css_length.h:169` `* cl_unit_is_font_relative() draws. */ /* * Re-fits a resolved length to a different font-size: * * used = px + em *...`
- `cl_unit_font_ratio` (function) `include/css_length.h:194` `double cl_unit_font_ratio(const char *unit, size_t unit_len);` -- How many px one of `unit` is worth per 1px of font-size -- the per-unit derivative behind cl_lp.em.
- `here` (function) `include/css_length.h:198` `* Every input cl_resolve accepts resolves identically here (with has_pct 0);`
- `length` (function) `include/css_length.h:218` `* * A basis that is not a usable length (negative, zero, non-finite) contributes * nothing, but the absolute...`
- `cl_number` (function) `include/css_length.h:242` `int cl_number(const char *s, double *out, const char **endp);` -- Returns 1 on success, writing *out and pointing *endp at the first unconsumed character; 0 if there is no number there.
- `cl_is_length_unit` (function) `include/css_length.h:258` `int cl_is_length_unit(const char *unit, size_t unit_len);` -- Non-zero when `unit` names a <length> unit at all (any of the three families * plus px).
- `cl_cq_rewrite` (function) `include/css_length.h:280` `size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh, char *out, size_t cap);` -- Container query length units (CSS Contain 3 section 6; spec/css_length.md section 12).
- `cl_has_cq_units` (function) `include/css_length.h:284` `int cl_has_cq_units(const char *s);` -- Container query length units (CSS Contain 3 section 6; spec/css_length.md section 12).

## include/css_mask.h
Depends on: `include/css_decl.h`
Imported by: `gui/bui_window.h`, `src/css_internal.h`, `src/css_mask.c`, `tests/test_css_mask.c`
- `cm_is_mask_prop` (function) `include/css_mask.h:28` `int cm_is_mask_prop(const char *prop);` -- One decoded layer. angle is CSS degrees; alpha[] is 0..255; pos[] is per-mille, -1 = evenly * spaced. kind 0 = no...
- `malformed` (function) `include/css_mask.h:31` `* the value is unsupported or malformed (the caller drops the declaration). */ int cm_expand(const char *prop, const...`
- `cm_encode_layer` (function) `include/css_mask.h:35` `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss);` -- Expands one mask declaration into cascade slots.
- `cm_decode_layer` (function) `include/css_mask.h:36` `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out);`

## include/css_mq.h
Imported by: `fuzz/fuzz_css.c`, `include/css.h`, `src/css_internal.h`, `src/css_mq.c`, `tests/test_css_mq.c`
- `cmq_matches` (function) `include/css_mq.h:28` `int cmq_matches(const char *s, size_t len, const cmq_env *env);` -- 1 iff the media query list s[0,len) matches env; malformed/unknown parts fail * closed.
- `cmq_container_surely` (function) `include/css_mq.h:34` `int cmq_container_surely(const char *s, size_t len, int max_width);` -- @container condition s[0,len) (optionally led by a container name) is SURELY true for every container no wider than...
- `cmq_name_hash` (function) `include/css_mq.h:50` `unsigned cmq_name_hash(const char *s, size_t n);` -- Case-sensitive hash of a container name (custom-ident); never 0 for a non-empty * name, 0 for NULL/empty.
- `cmq_container_decl` (function) `include/css_mq.h:63` `int cmq_container_decl(const char *prop, const char *val, int *type, unsigned names[CMQ_CONTAINER_NAMES], int...` -- Interprets a `container-type`, `container-name` or `container` declaration value. *type (CMQ_CT_*) is written when...

## include/css_nest.h
Imported by: `fuzz/fuzz_css_nest.c`, `src/css_internal.h`, `src/css_nest.c`, `tests/test_css_nest.c`
- `cn_has_nesting` (function) `include/css_nest.h:27` `int cn_has_nesting(const char *css, size_t len);` -- 1 iff some style rule's block holds a nested block (a rule or a conditional at-rule). * Linear, allocation-free.

## include/css_select.h
Depends on: `include/css.h`
Imported by: `fuzz/fuzz_css.c`, `include/css_chain.h`, `include/css_decl.h`, `include/css_index.h`, `src/css_atrule.c`, `src/css_box.c`, `src/css_chain.c`, `src/css_gradient.c`, `src/css_has.c`, `src/css_internal.h`, `src/css_select.c`, `src/css_text.c`, `src/css_values.c`, `src/css_vars.c`, `src/dom.c`, `src/sheet_cache.c`, `tests/test_css.c`
- `csel_sub_class` (function) `include/css_select.h:128` `int csel_sub_class(const css_sub_sel *sub, int k, char *out);` -- One functional pseudo-class of its own (`:where(:not([hidden="x"]))`): fn_kind is PSEUDO_NOT, PSEUDO_IS...
- `csel_compact_size` (function) `include/css_select.h:195` `size_t csel_compact_size(int nparts);` -- Bytes a selector with `nparts` compounds needs: the header plus the compounds it uses.
- `csel_compact_dup` (function) `include/css_select.h:200` `css_sel *csel_compact_dup(const css_sel *sel);` -- Heap copy of *sel holding only the compounds in use (free()d by the caller); NULL on OOM or a selector with nparts...
- `csel_parse` (function) `include/css_select.h:204` `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel);` -- Parses the complex selector s[a,b) into *sel (spec computed; order/rule left to * the caller).
- `csel_expand_is` (function) `include/css_select.h:225` `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap, size_t *nout);`
- `csel_is_shadow_scoped` (function) `include/css_select.h:229` `int csel_is_shadow_scoped(const css_sel *sel);` -- repeatedly while the result still qualifies (nested :is()).
- `document` (function) `include/css_select.h:232` `* of the document (css_sel.pierces == 0) does not style it. */ int csel_in_shadow(const css_element *el);`
- `csel_state_hit` (function) `include/css_select.h:236` `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el);` -- True when el belongs to a shadow tree whose root is encapsulated (CSS Scoping 1 section 3): a rule * of the document...
- `csel_matches` (function) `include/css_select.h:245` `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id, int allow_pseudo_el, int...` -- True if *sel matches element *el against its ancestor chain. target_id (optional) is the URL fragment for :target...
- `csel_element_feature_bits` (function) `include/css_select.h:253` `unsigned long long csel_element_feature_bits(const css_element *e);` -- Ancestor filter. csel_element_feature_bits: the bits of one element's tag, id and classes (two bits per feature...
- `csel_element_attr_bits` (function) `include/css_select.h:257` `unsigned long long csel_element_attr_bits(const css_element *e);` -- The element's attribute names, one bit each, plus CSEL_ATTRS_KNOWN: css_element.own_attrs.
- `csel_anc_reject` (function) `include/css_select.h:258` `static inline int csel_anc_reject(const css_sel *sel, const css_element *el)`
- `conservative` (function) `include/css_select.h:266` `* Pure and conservative (anything unrecognised answers 1). A selector that answers 0 matches * from the element's...`
- `identifier` (function) `include/css_select.h:272` `* A selector identifier (tag, .class, #id) is read with CSS escapes decoded * (`.md\:flex` is the class "md:flex")...`
- `csel_emit_utf8` (function) `include/css_select.h:284` `size_t csel_emit_utf8(unsigned int cp, char *out);`
- `csel_unescape` (function) `include/css_select.h:286` `void csel_unescape(char *dst, size_t cap, const char *src, size_t n);` -- A selector identifier (tag, .class, #id) is read with CSS escapes decoded (`.md\:flex` is the class "md:flex") and...
- `csel_escape_len` (function) `include/css_select.h:288` `size_t csel_escape_len(const char *s, size_t i, size_t b);` -- does not fit is FOLDED: its first CSEL_FOLD_PREFIX bytes, CSEL_FOLD_MARK (a byte no identifier contains) and 16 hex...
- `csel_ident_fold` (function) `include/css_select.h:290` `void csel_ident_fold(const char *src, size_t len, char *dst);` -- csel_ident_eq folds the element's token the same way, so a CSS Modules name such as...
- `csel_ident_eq` (function) `include/css_select.h:292` `int csel_ident_eq(const char *stored, const char *tok, size_t tlen);` -- instead of being truncated and never matching. #define CSEL_FOLD_PREFIX   40u #define CSEL_FOLD_MARK     '\x1f'...
- `csel_read_ident` (function) `include/css_select.h:295` `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower);` -- Reads an identifier at s[*ip] (escapes decoded, non-ASCII kept, lowercased when * lower != 0) into dst (CSS_TOK_MAX).
- `csel_attr_value_ok` (function) `include/css_select.h:298` `int csel_attr_value_ok(const css_attr_match *am, const char *v);` -- Reads an identifier at s[*ip] (escapes decoded, non-ASCII kept, lowercased when * lower != 0) into dst (CSS_TOK_MAX).
- `csel_has_matches` (function) `include/css_select.h:303` `int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node);` -- Reads an identifier at s[*ip] (escapes decoded, non-ASCII kept, lowercased when * lower != 0) into dst (CSS_TOK_MAX).
- `csel_node_state` (function) `include/css_select.h:305` `unsigned csel_node_state(const void *dom_node);` -- Reads an identifier at s[*ip] (escapes decoded, non-ASCII kept, lowercased when * lower != 0) into dst (CSS_TOK_MAX).
- `csel_decl_end` (function) `include/css_select.h:310` `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace);` -- Index of the ';' ending the declaration that starts at s[i] (or of a '}' when stop_brace), or b: separators inside...
- `csel_lower_ch` (function) `include/css_select.h:314` `static inline char csel_lower_ch(char c)`
- `csel_ci_eq` (function) `include/css_select.h:318` `static inline int csel_ci_eq(const char *a, const char *b)`
- `csel_ci_starts` (function) `include/css_select.h:327` `static inline int csel_ci_starts(const char *a, const char *p)` -- static inline char csel_lower_ch(char c) { return (c >= 'A' && c <= 'Z') ?
- `csel_span_eq` (function) `include/css_select.h:336` `static inline int csel_span_eq(const char *a, const char *b, size_t n, int ci)` -- } return *a == '\0' && *b == '\0'; } /* True if a starts with the (lowercase) prefix p, case-insensitively. static...
- `csel_substr` (function) `include/css_select.h:347` `static inline int csel_substr(const char *hay, const char *needle, int ci)` -- Substring test (used both to drop any value carrying url() — always ci — and by * the attribute `*=` operator).
- `csel_ident_ch` (function) `include/css_select.h:355` `static inline int csel_ident_ch(char c)`

## include/css_text.h
Depends on: `include/css_decl.h`
Imported by: `src/css_internal.h`, `src/css_text.c`, `tests/test_css_text.c`
- `ct_interp_fontfamily` (function) `include/css_text.h:10` `int ct_interp_fontfamily(const char *v);`
- `ct_interp_texttransform` (function) `include/css_text.h:11` `int ct_interp_texttransform(const char *v);`
- `ct_interp_opacity` (function) `include/css_text.h:12` `int ct_interp_opacity(const char *v);`
- `ct_interp_valign` (function) `include/css_text.h:13` `int ct_interp_valign(const char *v);`
- `ct_expand_valign` (function) `include/css_text.h:14` `int ct_expand_valign(const char *val, css_decl *dst, int cap);`
- `ct_interp_transition_property` (function) `include/css_text.h:15` `int ct_interp_transition_property(const char *v);`
- `ct_interp_whitespace` (function) `include/css_text.h:16` `int ct_interp_whitespace(const char *v);`
- `ct_interp_tabsize` (function) `include/css_text.h:17` `int ct_interp_tabsize(const char *v);`
- `ct_interp_textdeco_style` (function) `include/css_text.h:18` `int ct_interp_textdeco_style(const char *v);`
- `ct_interp_textdeco_thickness` (function) `include/css_text.h:19` `int ct_interp_textdeco_thickness(const char *v);`
- `ct_interp_aspect_ratio` (function) `include/css_text.h:20` `int ct_interp_aspect_ratio(const char *v, int *num, int *den);`
- `ct_interp_direction` (function) `include/css_text.h:21` `int ct_interp_direction(const char *v);`
- `ct_interp_liststyle` (function) `include/css_text.h:22` `int ct_interp_liststyle(const char *v);`
- `ct_interp_spacing` (function) `include/css_text.h:23` `int ct_interp_spacing(const char *v, int *out);`
- `ct_emit_spacing` (function) `include/css_text.h:24` `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val);`
- `ct_expand_shadow` (function) `include/css_text.h:25` `int ct_expand_shadow(const char *val, css_decl *dst, int cap);`

## include/css_values.h
Imported by: `gui/bui_window.h`, `src/canvas2d.c`, `src/css_box.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_text.c`, `src/css_values.c`, `tests/test_css_values.c`
- `cv_parse_color` (function) `include/css_values.h:12` `int cv_parse_color(const char *v);`
- `cv_interp_color` (function) `include/css_values.h:13` `int cv_interp_color(const char *v);`
- `cv_color_ok` (function) `include/css_values.h:14` `int cv_color_ok(int c);`
- `cv_bg_alpha_of` (function) `include/css_values.h:15` `int cv_bg_alpha_of(const char *v);`
- `cv_filter_scale` (function) `include/css_values.h:20` `double cv_filter_scale(int pct);` -- The multiplier a filter() brightness/contrast/saturate percentage means (150 -> 1.5).
- `cv_parse_color_t7` (function) `include/css_values.h:24` `int cv_parse_color_t7(const char *v);` -- cv_parse_color with the color's alpha as TRANSPARENCY in bits 24..30 (0 opaque, 127 clear): an opaque color is...
- `black` (function) `include/css_values.h:27` `* transparent black (127 << 24) -- text that paints nothing, not an absent * value. CC_COLOR_CURRENT and -1...`
- `cv_interp_bg` (function) `include/css_values.h:30` `int cv_interp_bg(const char *v);`

## include/css_vars.h
Imported by: `src/css_internal.h`, `src/css_vars.c`, `src/page_view_internal.h`, `tests/test_css.c`, `tests/test_css_vars.c`
- `name` (function) `include/css_vars.h:62` `* name (last declaration wins). Returns 1 when stored, 0 when dropped: a name that * is not "--" + at least one...`
- `cvr_get` (function) `include/css_vars.h:69` `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen);` -- The stored value for name[0,nlen), or NULL.
- `cvr_count` (function) `include/css_vars.h:71` `size_t cvr_count(const cvr_table *t);`
- `cvr_reset` (function) `include/css_vars.h:75` `void cvr_reset(cvr_table *t);` -- Frees every stored string and empties the table, keeping its arrays for reuse. * NULL-safe.
- `cvr_free` (function) `include/css_vars.h:78` `void cvr_free(cvr_table *t);` -- Frees every stored string and empties the table, keeping its arrays for reuse. * NULL-safe. void cvr_reset(cvr_table...
- `cvr_collect_decls` (function) `include/css_vars.h:83` `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b);` -- Scans the declaration span s[a,b) for `--ident : value` pairs and stores each (a trailing !important is stripped).
- `declaration` (function) `include/css_vars.h:91` `* then drops the whole declaration (CSS Variables 1: invalid at computed time). */ int cvr_resolve(const char *val...`
- `cvr_lookup` (function) `include/css_vars.h:96` `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen);` -- The value name[0,nlen) has in scope sc (same lookup order as cvr_resolve), or * NULL.

## include/data_refs.h
Imported by: `fuzz/fuzz_data_refs.c`, `include/page_view.h`, `src/data_refs.c`, `tests/test_data_refs.c`
- `dr_add` (function) `include/data_refs.h:33` `const char *dr_add(dr_table *t, const char *url, size_t len);` -- Stores url[0, len) once.
- `dr_find` (function) `include/data_refs.h:36` `const char *dr_find(const dr_table *t, const char *ref);` -- Stores url[0, len) once.
- `dr_is_ref` (function) `include/data_refs.h:37` `int dr_is_ref(const char *s);`
- `dr_clear` (function) `include/data_refs.h:38` `void dr_clear(dr_table *t);`
- `dr_lift` (function) `include/data_refs.h:42` `char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen);` -- css with every long url(data:image/...) replaced by its reference: a new NUL-terminated text * (*outlen bytes), or...
- `dr_expand` (function) `include/data_refs.h:45` `int dr_expand(const dr_table *t, const char *text, char *out, size_t cap);` -- css with every long url(data:image/...) replaced by its reference: a new NUL-terminated text * (*outlen bytes), or...

## include/data_url.h
Imported by: `fuzz/fuzz_data_url.c`, `gui/bui_pagemenu.c`, `gui/bui_window.h`, `src/data_url.c`, `src/ext_action.c`, `src/image_loader.c`, `src/js_canvas.c`, `src/render_doc.c`, `src/render_policy.c`, `src/svg_raster.c`, `src/tab_child_css.c`, `src/tab_child_js.c`, `src/tab_internal.h`, `src/webfont.c`, `src/webfont_load.c`, `tests/test_data_url.c`
- `allocation` (function) `include/data_url.h:21` `* * du_base64_payload does no allocation (it only slices the caller's url string);`
- `du_is_data_url` (function) `include/data_url.h:46` `int du_is_data_url(const char *url);` -- 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation...
- `worker` (function) `include/data_url.h:59` `* the confined worker (du_decode). */ du_status du_shape_ok(const char *url);`
- `closed` (function) `include/data_url.h:65` `* 4 fails closed (DU_ERR_BAD_BASE64) -- never decodes a partial prefix. * b64/out/out_len == NULL (with b64_len !=...`

## include/disk_store.h
Depends on: `include/local_store.h`
Imported by: `src/disk_store.c`, `src/ext_persist.c`, `src/http_cache.c`, `src/profile.c`, `tests/test_disk_store.c`
- `ds_free` (function) `include/disk_store.h:47` `void ds_free(uint8_t *buf, size_t len);` -- Reads and decrypts path.

## include/dnr.h
Depends on: `include/dnr_redirect.h`
Imported by: `fuzz/fuzz_dnr.c`, `include/webext_store.h`, `src/dnr.c`, `tests/test_dnr.c`
- `dnr_new` (function) `include/dnr.h:55` `dnr_engine *dnr_new(void);`
- `exceeded` (function) `include/dnr.h:60` `* file is not a JSON array or a bound would be exceeded (nothing of it is kept then). */ long...`
- `dnr_finish` (function) `include/dnr.h:64` `int dnr_finish(dnr_engine *e);` -- Adds one rule-resource file (a JSON array of rules) of extension ext (0-based, the load order).
- `dnr_rule_count` (function) `include/dnr.h:66` `size_t dnr_rule_count(const dnr_engine *e);`
- `dnr_header_ops` (function) `include/dnr.h:75` `size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx, char...` -- What the matching modifyHeaders rules do to the request (response 0) or its response (1), as a header_ops block in out.
- `dnr_header_ops_slow` (function) `include/dnr.h:77` `size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx...`
- `dnr_redirect_paths` (function) `include/dnr.h:82` `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap);` -- The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the engine, valid until...
- `dnr_url_filter_match` (function) `include/dnr.h:88` `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url);` -- The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the engine, valid until...
- `dnr_type_from_name` (function) `include/dnr.h:91` `int dnr_type_from_name(const char *name);` -- The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the engine, valid until...
- `dnr_free` (function) `include/dnr.h:93` `void dnr_free(dnr_engine *e);`

## include/dnr_redirect.h
Depends on: `include/dnr_regex.h`, `include/json_lite.h`
Imported by: `include/dnr.h`, `src/dnr_redirect.c`
- `drd_parse` (function) `include/dnr_redirect.h:27` `int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap);` -- Compiles the action.redirect object `node` into a NUL-terminated plan (never holding a NUL inside). re: the compiled...
- `drd_apply` (function) `include/dnr_redirect.h:31` `int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t cap);` -- The address the plan gives for url, NUL-terminated into out.

## include/dnr_regex.h
Imported by: `fuzz/fuzz_dnr_regex.c`, `include/dnr_redirect.h`, `src/dnr.c`, `src/dnr_regex.c`, `src/ext_api.c`, `tests/test_dnr_regex.c`
- `drx_groups` (function) `include/dnr_regex.h:38` `int drx_groups(const drx *r);` -- DRX_OK = 0, DRX_ERR_SYNTAX,   /* outside the accepted subset (isRegexSupported: syntaxError) DRX_ERR_MEMORY    /*...
- `drx_match` (function) `include/dnr_regex.h:42` `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS]);` -- The leftmost match and its groups, preferring earlier alternatives as RE2 does.
- `drx_search` (function) `include/dnr_regex.h:45` `int drx_search(const drx *r, const char *text, size_t len);` -- The leftmost match and its groups, preferring earlier alternatives as RE2 does.
- `drx_search_slow` (function) `include/dnr_regex.h:50` `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at);` -- Reference search by backtracking over the parsed tree (the fuzz oracle): 1, 0, or -1 when its step budget ran out....
- `drx_free` (function) `include/dnr_regex.h:52` `void drx_free(drx *r);`

## include/doc_title.h
Imported by: `fuzz/fuzz_doc_title.c`, `gui/bui_window.h`, `src/doc_title.c`, `tests/test_doc_title.c`
- `dt_scan` (function) `include/doc_title.h:20` `int dt_scan(const char *html, size_t len, char *out, size_t cap);` -- Writes the text of the document's first <title> into out (NUL-terminated, valid UTF-8, whitespace collapsed and...

## include/dom.h
Depends on: `include/html_parse.h`
Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_dom.c`, `fuzz/fuzz_js_dom.c`, `include/anchor.h`, `include/box_hit.h`, `include/hit_stack.h`, `include/js_dom.h`, `include/js_geom.h`, `include/page_view.h`, `src/dom.c`, `src/html_parse.c`, `src/js_dom.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_named.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_anchor.c`, `tests/test_dom.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_page_view.c`
- `dom_free` (function) `include/dom.h:48` `void dom_free(dom_index *idx);` -- Builds the index over an already-parsed document. doc must outlive *out. doc == NULL / out == NULL =>...
- `dom_node_count` (function) `include/dom.h:51` `size_t dom_node_count(const dom_index *idx);` -- Builds the index over an already-parsed document. doc must outlive *out. doc == NULL / out == NULL =>...
- `tree` (function) `include/dom.h:59` `* tree (the index only grows, so a node a script removed is still registered and must not be * found);`
- `dom_is_connected` (function) `include/dom.h:67` `int dom_is_connected(const dom_index *idx, dom_node_id node);` -- Nonzero iff node is a valid element that is IN the document tree (a node a script * detached stays indexed but is...
- `count` (function) `include/dom.h:70` `* match count (which may exceed cap, so the caller can size a buffer). */ /* getElementsByTagName: the elements IN...`
- `dom_get_by_tag` (function) `include/dom.h:75` `size_t dom_get_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap);`
- `dom_get_by_class` (function) `include/dom.h:77` `size_t dom_get_by_class(const dom_index *idx, const char *cls, dom_node_id *out, size_t cap);`
- `element` (function) `include/dom.h:108` `* every custom element (Reddit's login sent each field twice). The engine's own walks keep the * piercing variants...`
- `dom_tree_query_selector_all` (function) `include/dom.h:111` `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root, const char *selector, dom_node_id *out...`
- `dom_in_shadow_tree` (function) `include/dom.h:115` `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node);` -- The same, within root's own TREE (DOM 4.2.6 "descendant"): never past a shadow root's top-level node below root...
- `dom_matches` (function) `include/dom.h:118` `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector);` -- The same, within root's own TREE (DOM 4.2.6 "descendant"): never past a shadow root's top-level node below root...
- `dom_document_position` (function) `include/dom.h:128` `size_t dom_document_position(const dom_index *idx, dom_node_id node);` -- Nearest element at or above node matching the selector list, or DOM_NODE_NONE * (Element.closest). dom_node_id...
- `dom_precedes` (function) `include/dom.h:131` `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);` -- Nearest element at or above node matching the selector list, or DOM_NODE_NONE * (Element.closest). dom_node_id...
- `dom_tag_name` (function) `include/dom.h:145` `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);` -- int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b); /* Node at the given document-order position...
- `dom_get_attribute` (function) `include/dom.h:148` `const char *dom_get_attribute(const dom_index *idx, dom_node_id node, const char *name, size_t *len);` -- dom_node_id dom_node_at(const dom_index *idx, size_t position); /* --- navigation (element-only; DOM_NODE_NONE at...
- `dom_attribute_names` (function) `include/dom.h:155` `size_t dom_attribute_names(const dom_index *idx, dom_node_id node, const char **names, size_t *lens, size_t cap);` -- Qualified names of node's attributes, in document order, written to names[] (borrowed, valid while idx/doc are...
- `document` (function) `include/dom.h:161` `* repeated reads never grow the document (spec/dom.md 12). Copy it to keep it. */ const char...`
- `dom_document_title` (function) `include/dom.h:165` `const char *dom_document_title(const dom_index *idx, size_t *len);` -- Concatenated text content of node's subtree, or NULL. *len (optional) excludes the NUL.
- `valid` (function) `include/dom.h:170` `* detached node stays valid (it just becomes unreachable from the root and is no * longer rendered). These never...`
- `DOM` (function) `include/dom.h:181` `* DOM (a <canvas>'s pixels, spec/js_canvas.md 3), so the next derivation must not be skipped. */ void...`
- `dom_set_sheet_off` (function) `include/dom.h:186` `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off);` -- The sheet of <style>/<link> node is out of the cascade by script (`sheet.disabled`).
- `dom_sheet_off` (function) `include/dom.h:187` `int dom_sheet_off(const dom_index *idx, dom_node_id node);`
- `dom_set_focus` (function) `include/dom.h:191` `void dom_set_focus(dom_index *idx, dom_node_id node, int visible);` -- Records node as the focused element the :focus* pseudo-classes match (DOM_NODE_NONE: none); * visible...
- `dom_set_shadow_top` (function) `include/dom.h:195` `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on);` -- node is (on) or stops being a direct child of its parent's shadow root (spec/flat_tree.md).
- `cycle` (function) `include/dom.h:217` `* Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle * => DOM_ERR_NULL_ARG. */...`
- `parent` (function) `include/dom.h:244` `* child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */ dom_status...`
- `dom_node_kind` (function) `include/dom.h:269` `int dom_node_kind(const dom_index *idx, dom_node_id node);` -- -- text and comment nodes (spec/dom.md 9) --- Character-data nodes get LAZY handles in the same arena: registered...
- `dom_tree_text_content` (function) `include/dom.h:285` `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len);` -- The same navigation inside the node's own tree (spec/js_dom.md 7k.3): a shadow root's top-level nodes, mirrored...
- `index` (function) `include/dom.h:294` `* stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */ dom_status...`
- `length` (function) `include/dom.h:319` `* length (no children => an owned empty string). Uses a chain of fixed-size * blocks internally so there is no hard...`
- `process` (function) `include/dom.h:326` `* modules in the same process (style resolution). NULL for a bad or non-element * handle. Valid until the next...`
- `sight` (function) `include/dom.h:331` `* first sight (an innerHTML subtree has no handles until something asks). Registration * is not a tree change...`

## include/dom_debug.h
Depends on: `include/render_doc.h`
Imported by: `fuzz/fuzz_dom_debug.c`, `gui/browser_ui.c`, `src/dom_debug.c`, `src/freedom.c`, `tests/test_dom_debug.c`
- `dd_format` (function) `include/dom_debug.h:36` `size_t dd_format(const rd_doc *doc, char *out, size_t cap);` -- Formats doc into out[0..cap) as a NUL-terminated, line-oriented dump (see the spec for the stable format).
- `dd_format_css` (function) `include/dom_debug.h:41` `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap);` -- CSS inspector: dumps every block with its FULL resolved css_style fields as a compact property list.


Next: [API_p9.md](API_p9.md)
