# Symbols (page 7 of 36)
Previous: [SYMBOLS_p6.md](SYMBOLS_p6.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `bt_abs_auto_shift` | function | `include/box_tree.h:223` | `double bt_abs_auto_shift(double avail, double size, int horizontal);` |
| `bt_box_hidden` | function | `include/box_tree.h:267` | `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid);` |
| `bt_containing_block` | function | `include/box_tree.h:314` | `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y...` |
| `bt_defer_roots` | function | `include/box_tree.h:340` | `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos, const char...` |
| `bt_fades` | function | `include/box_tree.h:350` | `int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i);` |
| `bt_fixed_pinned` | function | `include/box_tree.h:300` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_in_subtree` | function | `include/box_tree.h:273` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid);` |
| `bt_node` | struct | `include/box_tree.h:74` | `` |
| `bt_oof_anchor` | function | `include/box_tree.h:287` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_oof_root` | function | `include/box_tree.h:288` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_position_of` | function | `include/box_tree.h:228` | `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y, const...` |
| `bt_positioned` | struct | `include/box_tree.h:167` | `` |
| `bt_size` | struct | `include/box_tree.h:68` | `` |
| `bt_status` | enum | `include/box_tree.h:174` | `` |
| `closed` | function | `include/box_tree.h:34` | `* fails closed (BT_ERR_RANGE) instead of overflowing the stack. */ #define BT_MAX_DEPTH 64u #define BT_MAX_CHILDREN...` |
| `display` | type_alias | `include/box_tree.h:73` | `typedef struct bt_node { bx_display display;` |
| `flow` | function | `include/box_tree.h:236` | `* position is where the box would have started in flow (CSS 2.2 §10.3.7/§10.6.4);` |
| `higher` | function | `include/box_tree.h:345` | `* nested in when higher (its own z is local to their context). root_of is bt_defer_roots' output. */ int...` |
| `insets` | function | `include/box_tree.h:304` | `* minus the two insets (px half + per-mille half of cb), an auto/unset inset * counting 0, never below 0. *both (may...` |
| `line` | function | `include/box_tree.h:133` | `* its line (already resolved from align-self / the * container's align-items by the caller). */ /* this node as a...` |
| `node` | function | `include/box_tree.h:183` | `* node (x/y parent-relative, w/h border-box). display:none nodes get a zero rect and * take no space. The caller...` |
| `one` | function | `include/box_tree.h:112` | `* of forcing them all onto one (flex-wrap);` |
| `placed` | function | `include/box_tree.h:250` | `* box counts as placed (legacy behaviour). * bt_resolve_positioning delegates with NULL arrays (legacy behaviour)....` |
| `set` | type_alias | `include/box_tree.h:68` | `typedef struct bt_size { int set;` |
| `BROWSER_CLOSED_MAX` | macro | `include/browser.h:189` | `#define BROWSER_CLOSED_MAX` |
| `BROWSER_STATUS_DURATION_MS` | macro | `include/browser.h:25` | `#define BROWSER_STATUS_DURATION_MS` |
| `BROWSER_STATUS_MAX` | macro | `include/browser.h:24` | `#define BROWSER_STATUS_MAX` |
| `BROWSER_URL_MAX` | macro | `include/browser.h:21` | `#define BROWSER_URL_MAX` |
| `FREEDOM_BROWSER_H` | macro | `include/browser.h:2` | `#define FREEDOM_BROWSER_H` |
| `browser_abort_pending` | function | `include/browser.h:112` | `int browser_abort_pending(browser_state *bs);` |
| `browser_can_back` | function | `include/browser.h:130` | `int browser_can_back(const browser_state *bs);` |
| `browser_can_forward` | function | `include/browser.h:131` | `int browser_can_forward(const browser_state *bs);` |
| `browser_closed` | struct | `include/browser.h:190` | `` |
| `browser_closed_pop` | function | `include/browser.h:201` | `int browser_closed_pop(browser_closed *c, char *out, size_t cap);` |
| `browser_commit_pending` | function | `include/browser.h:111` | `void browser_commit_pending(browser_state *bs);` |
| `browser_current_url` | function | `include/browser.h:132` | `const char *browser_current_url(const browser_state *bs);` |
| `browser_doc_index` | function | `include/browser.h:120` | `int browser_doc_index(const browser_state *bs);` |
| `browser_entry_doc` | function | `include/browser.h:116` | `int browser_entry_doc(const browser_state *bs, size_t pos);` |
| `browser_entry_scroll` | function | `include/browser.h:127` | `double browser_entry_scroll(const browser_state *bs);` |
| `browser_free` | function | `include/browser.h:80` | `void browser_free(browser_state *bs);` |
| `browser_has_pending` | function | `include/browser.h:113` | `int browser_has_pending(const browser_state *bs);` |
| `browser_is_exception` | function | `include/browser.h:135` | `int browser_is_exception(const browser_state *bs, const char *host);` |
| `browser_set_entry_scroll` | function | `include/browser.h:126` | `void browser_set_entry_scroll(browser_state *bs, double scroll);` |
| `browser_set_page` | function | `include/browser.h:85` | `* browser_set_page() with the result. */ browser_status browser_navigate(browser_state *bs, const char *url);` |
| `browser_state` | struct | `include/browser.h:27` | `` |
| `browser_status` | enum | `include/browser.h:65` | `` |
| `browser_status_text` | function | `include/browser.h:186` | `const char *browser_status_text(const browser_state *bs, uint64_t now_ms);` |
| `browser_url_bar_delete_selection` | function | `include/browser.h:171` | `int browser_url_bar_delete_selection(browser_state *bs);` |
| `browser_url_bar_selection` | function | `include/browser.h:167` | `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len);` |
| `copied` | function | `include/browser.h:179` | `* copied (truncated to fit) and shown until now_ms reaches the expiry * (now_ms + BROWSER_STATUS_DURATION_MS). A...` |
| `one` | function | `include/browser.h:108` | `* A navigate while pending first aborts the pending one (the new one replaces it);` |
| `state` | function | `include/browser.h:76` | `* state (frees old history and page buffers). */ browser_status browser_init(browser_state *bs);` |
| `FREEDOM_CACHED_FETCH_H` | macro | `include/cached_fetch.h:2` | `#define FREEDOM_CACHED_FETCH_H` |
| `cf_attach_redirect_memory` | function | `include/cached_fetch.h:38` | `void cf_attach_redirect_memory(hc_store *store);` |
| `cf_set_store` | function | `include/cached_fetch.h:30` | `void cf_set_store(hc_store *store);` |
| `cf_store` | function | `include/cached_fetch.h:31` | `hc_store *cf_store(void);` |
| `C2D_MAX_CLIPS` | macro | `include/canvas2d.h:33` | `#define C2D_MAX_CLIPS` |
| `C2D_MAX_CLIP_DATA` | macro | `include/canvas2d.h:34` | `#define C2D_MAX_CLIP_DATA` |
| `C2D_MAX_DASH` | macro | `include/canvas2d.h:25` | `#define C2D_MAX_DASH` |
| `C2D_MAX_DASH_SEGMENTS` | macro | `include/canvas2d.h:30` | `#define C2D_MAX_DASH_SEGMENTS` |
| `C2D_MAX_PIXELS` | macro | `include/canvas2d.h:22` | `#define C2D_MAX_PIXELS` |
| `C2D_MAX_SCALE` | macro | `include/canvas2d.h:28` | `#define C2D_MAX_SCALE` |
| `C2D_MAX_SIDE` | macro | `include/canvas2d.h:23` | `#define C2D_MAX_SIDE` |
| `C2D_MAX_STATE` | macro | `include/canvas2d.h:24` | `#define C2D_MAX_STATE` |
| `C2D_MAX_STOPS` | macro | `include/canvas2d.h:26` | `#define C2D_MAX_STOPS` |
| `FREEDOM_CANVAS2D_H` | macro | `include/canvas2d.h:2` | `#define FREEDOM_CANVAS2D_H` |
| `c2d_begin_path` | function | `include/canvas2d.h:88` | `void c2d_begin_path(c2d_canvas *c);` |
| `c2d_bezier_to` | function | `include/canvas2d.h:93` | `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, double y);` |
| `c2d_canvas` | type_alias | `include/canvas2d.h:35` | `typedef struct c2d_canvas c2d_canvas;` |
| `c2d_cap` | enum | `include/canvas2d.h:46` | `` |
| `c2d_clear_rect` | function | `include/canvas2d.h:113` | `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_clip` | function | `include/canvas2d.h:102` | `void c2d_clip(c2d_canvas *c, int evenodd);` |
| `c2d_close_path` | function | `include/canvas2d.h:91` | `void c2d_close_path(c2d_canvas *c);` |
| `c2d_composite` | function | `include/canvas2d.h:69` | `const char *c2d_composite(const c2d_canvas *c);` |
| `c2d_fill` | function | `include/canvas2d.h:100` | `void c2d_fill(c2d_canvas *c, int evenodd);` |
| `c2d_fill_rect` | function | `include/canvas2d.h:111` | `void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_free` | function | `include/canvas2d.h:51` | `void c2d_free(c2d_canvas *c);` |
| `c2d_get_transform` | function | `include/canvas2d.h:63` | `void c2d_get_transform(const c2d_canvas *c, double m[6]);` |
| `c2d_global_alpha` | function | `include/canvas2d.h:65` | `double c2d_global_alpha(const c2d_canvas *c);` |
| `c2d_height` | function | `include/canvas2d.h:56` | `uint32_t c2d_height(const c2d_canvas *c);` |
| `c2d_is_point_in_path` | function | `include/canvas2d.h:103` | `int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd);` |
| `c2d_join` | enum | `include/canvas2d.h:47` | `` |
| `c2d_line_to` | function | `include/canvas2d.h:90` | `void c2d_line_to(c2d_canvas *c, double x, double y);` |
| `c2d_move_to` | function | `include/canvas2d.h:89` | `void c2d_move_to(c2d_canvas *c, double x, double y);` |
| `c2d_parse_color` | function | `include/canvas2d.h:141` | `int c2d_parse_color(const char *s, double rgba[4]);` |
| `c2d_path_stash` | function | `include/canvas2d.h:107` | `void c2d_path_stash(c2d_canvas *c);` |
| `c2d_path_unstash` | function | `include/canvas2d.h:108` | `void c2d_path_unstash(c2d_canvas *c);` |
| `c2d_pixels` | function | `include/canvas2d.h:135` | `const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride);` |
| `c2d_quad_to` | function | `include/canvas2d.h:92` | `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y);` |
| `c2d_rect` | function | `include/canvas2d.h:99` | `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_restore` | function | `include/canvas2d.h:60` | `void c2d_restore(c2d_canvas *c);` |
| `c2d_save` | function | `include/canvas2d.h:59` | `void c2d_save(c2d_canvas *c);` |
| `c2d_set_color` | function | `include/canvas2d.h:79` | `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4]);` |
| `c2d_set_global_alpha` | function | `include/canvas2d.h:64` | `void c2d_set_global_alpha(c2d_canvas *c, double a);` |
| `c2d_set_line_cap` | function | `include/canvas2d.h:71` | `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap);` |
| `c2d_set_line_join` | function | `include/canvas2d.h:72` | `void c2d_set_line_join(c2d_canvas *c, c2d_join join);` |
| `c2d_set_line_width` | function | `include/canvas2d.h:70` | `void c2d_set_line_width(c2d_canvas *c, double w);` |
| `c2d_set_miter_limit` | function | `include/canvas2d.h:73` | `void c2d_set_miter_limit(c2d_canvas *c, double m);` |
| `c2d_set_none` | function | `include/canvas2d.h:85` | `void c2d_set_none(c2d_canvas *c, int which);` |
| `c2d_set_smoothing` | function | `include/canvas2d.h:76` | `void c2d_set_smoothing(c2d_canvas *c, int on);` |
| `c2d_set_transform` | function | `include/canvas2d.h:61` | `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);` |
| `c2d_status` | enum | `include/canvas2d.h:38` | `` |
| `c2d_stroke` | function | `include/canvas2d.h:101` | `void c2d_stroke(c2d_canvas *c);` |
| `c2d_stroke_rect` | function | `include/canvas2d.h:112` | `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_take_dirty` | function | `include/canvas2d.h:137` | `int c2d_take_dirty(c2d_canvas *c);` |
| `c2d_transform` | function | `include/canvas2d.h:62` | `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);` |
| `c2d_width` | function | `include/canvas2d.h:55` | `uint32_t c2d_width(const c2d_canvas *c);` |
| `written` | function | `include/canvas2d.h:143` | `* written (cap >= 32 always suffices) or 0 when it does not fit. */ size_t c2d_serialize_color(const double rgba[4]...` |
| `CVT_MAX_FAMILY` | macro | `include/canvas_text.h:19` | `#define CVT_MAX_FAMILY` |
| `CVT_MAX_PATH` | macro | `include/canvas_text.h:24` | `#define CVT_MAX_PATH` |
| `CVT_MAX_PX` | macro | `include/canvas_text.h:22` | `#define CVT_MAX_PX` |
| `CVT_MAX_TEXT` | macro | `include/canvas_text.h:20` | `#define CVT_MAX_TEXT` |
| `CVT_MIN_PX` | macro | `include/canvas_text.h:21` | `#define CVT_MIN_PX` |
| `FREEDOM_CANVAS_TEXT_H` | macro | `include/canvas_text.h:10` | `#define FREEDOM_CANVAS_TEXT_H` |
| `advance` | type_alias | `include/canvas_text.h:35` | `typedef struct cvt_metrics { double advance;` |
| `cvt_check` | function | `include/canvas_text.h:49` | `int cvt_check(const float *path, size_t n);` |
| `cvt_layout` | function | `include/canvas_text.h:47` | `int cvt_layout(const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);` |
| `cvt_metrics` | struct | `include/canvas_text.h:36` | `` |
| `cvt_req` | struct | `include/canvas_text.h:29` | `` |
| `cvt_req_ok` | function | `include/canvas_text.h:45` | `int cvt_req_ok(const cvt_req *q);` |
| `letter_spacing` | type_alias | `include/canvas_text.h:28` | `typedef struct cvt_req { double px, letter_spacing;` |
| `CHL_ACTIONS_MIN_URL` | macro | `include/chrome_layout.h:40` | `#define CHL_ACTIONS_MIN_URL` |
| `CHL_BTN` | macro | `include/chrome_layout.h:29` | `#define CHL_BTN` |
| `CHL_BTN_GAP` | macro | `include/chrome_layout.h:30` | `#define CHL_BTN_GAP` |
| `CHL_DRAG_MIN` | macro | `include/chrome_layout.h:28` | `#define CHL_DRAG_MIN` |
| `CHL_DRAG_THRESHOLD` | macro | `include/chrome_layout.h:38` | `#define CHL_DRAG_THRESHOLD` |
| `CHL_FIND_BTN` | macro | `include/chrome_layout.h:135` | `#define CHL_FIND_BTN` |
| `CHL_FIND_COUNT_W` | macro | `include/chrome_layout.h:136` | `#define CHL_FIND_COUNT_W` |
| `CHL_FIND_FIELD_H` | macro | `include/chrome_layout.h:134` | `#define CHL_FIND_FIELD_H` |
| `CHL_FIND_FIELD_W` | macro | `include/chrome_layout.h:133` | `#define CHL_FIND_FIELD_W` |
| `CHL_FIND_H` | macro | `include/chrome_layout.h:132` | `#define CHL_FIND_H` |
| `CHL_ID_W` | macro | `include/chrome_layout.h:32` | `#define CHL_ID_W` |
| `CHL_MAX_ACTIONS` | macro | `include/chrome_layout.h:39` | `#define CHL_MAX_ACTIONS` |
| `CHL_MORE_W` | macro | `include/chrome_layout.h:37` | `#define CHL_MORE_W` |
| `CHL_NEWTAB_W` | macro | `include/chrome_layout.h:26` | `#define CHL_NEWTAB_W` |
| `CHL_OFFER_MIN_URL` | macro | `include/chrome_layout.h:35` | `#define CHL_OFFER_MIN_URL` |
| `CHL_OFFER_W` | macro | `include/chrome_layout.h:34` | `#define CHL_OFFER_W` |
| `CHL_PAD` | macro | `include/chrome_layout.h:19` | `#define CHL_PAD` |
| `CHL_STAR_MIN_URL` | macro | `include/chrome_layout.h:36` | `#define CHL_STAR_MIN_URL` |
| `CHL_STAR_W` | macro | `include/chrome_layout.h:33` | `#define CHL_STAR_W` |
| `CHL_TABBAR_H` | macro | `include/chrome_layout.h:17` | `#define CHL_TABBAR_H` |
| `CHL_TAB_CLOSE` | macro | `include/chrome_layout.h:24` | `#define CHL_TAB_CLOSE` |
| `CHL_TAB_CLOSE_MIN_W` | macro | `include/chrome_layout.h:25` | `#define CHL_TAB_CLOSE_MIN_W` |
| `CHL_TAB_GAP` | macro | `include/chrome_layout.h:23` | `#define CHL_TAB_GAP` |
| `CHL_TAB_MAX_W` | macro | `include/chrome_layout.h:22` | `#define CHL_TAB_MAX_W` |
| `CHL_TAB_MIN_W` | macro | `include/chrome_layout.h:21` | `#define CHL_TAB_MIN_W` |
| `CHL_TAB_TOP_GAP` | macro | `include/chrome_layout.h:20` | `#define CHL_TAB_TOP_GAP` |
| `CHL_TOOLBAR_H` | macro | `include/chrome_layout.h:18` | `#define CHL_TOOLBAR_H` |
| `CHL_URL_H` | macro | `include/chrome_layout.h:31` | `#define CHL_URL_H` |
| `CHL_WIN_BTN_W` | macro | `include/chrome_layout.h:27` | `#define CHL_WIN_BTN_W` |
| `FREEDOM_CHROME_LAYOUT_H` | macro | `include/chrome_layout.h:2` | `#define FREEDOM_CHROME_LAYOUT_H` |
| `chl_find_part` | enum | `include/chrome_layout.h:138` | `` |
| `chl_findbar` | struct | `include/chrome_layout.h:147` | `` |
| `chl_identity` | enum | `include/chrome_layout.h:160` | `` |
| `chl_identity_label` | function | `include/chrome_layout.h:179` | `const char *chl_identity_label(chl_identity id);` |
| `chl_layout` | struct | `include/chrome_layout.h:69` | `` |
| `chl_move_index` | function | `include/chrome_layout.h:120` | `int chl_move_index(int i, int from, int to);` |
| `chl_part` | enum | `include/chrome_layout.h:46` | `` |
| `chl_rect` | struct | `include/chrome_layout.h:44` | `` |
| `chl_rect_has` | function | `include/chrome_layout.h:108` | `int chl_rect_has(chl_rect r, double x, double y);` |
| `chl_set_actions` | function | `include/chrome_layout.h:98` | `void chl_set_actions(chl_layout *l, int n);` |
| `chl_set_offer` | function | `include/chrome_layout.h:101` | `void chl_set_offer(chl_layout *l, int on);` |
| `chl_status` | enum | `include/chrome_layout.h:42` | `` |
| `chl_tab_close_rect` | function | `include/chrome_layout.h:105` | `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r);` |
| `chl_tab_drop_index` | function | `include/chrome_layout.h:116` | `int chl_tab_drop_index(const chl_layout *l, double x);` |
| `chl_tab_fallback_title` | function | `include/chrome_layout.h:128` | `void chl_tab_fallback_title(const char *url, char *out, size_t cap);` |
| `chl_tab_for_digit` | function | `include/chrome_layout.h:123` | `int chl_tab_for_digit(int digit, int tab_count);` |
| `chl_tab_rect` | function | `include/chrome_layout.h:104` | `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r);` |
| `close` | type_alias | `include/chrome_layout.h:146` | `typedef struct chl_findbar { chl_rect bar, field, prev, next, count, close;` |
| `h` | type_alias | `include/chrome_layout.h:43` | `typedef struct chl_rect { double x, y, w, h;` |
| `width` | type_alias | `include/chrome_layout.h:68` | `typedef struct chl_layout { double width;` |
| `FREEDOM_COMPOSITOR_H` | macro | `include/compositor.h:2` | `#define FREEDOM_COMPOSITOR_H` |
| `cx_forms_stacking_context` | function | `include/compositor.h:60` | `int cx_forms_stacking_context(const cx_style *s);` |
| `cx_ink_reach` | function | `include/compositor.h:91` | `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset);` |
| `cx_item` | struct | `include/compositor.h:69` | `` |
| `cx_item_compare` | function | `include/compositor.h:80` | `int cx_item_compare(const cx_item *a, const cx_item *b);` |
| `cx_layer` | enum | `include/compositor.h:27` | `` |
| `cx_sort` | function | `include/compositor.h:84` | `void cx_sort(cx_item *items, size_t n);` |
| `cx_span_visible` | function | `include/compositor.h:95` | `int cx_span_visible(double top, double h, double reach, double view_top, double view_h);` |
| `cx_style` | struct | `include/compositor.h:46` | `` |
| `layer` | type_alias | `include/compositor.h:69` | `typedef struct cx_item { cx_layer layer;` |
| `position` | type_alias | `include/compositor.h:46` | `typedef struct cx_style { int position;` |
| `CK_EXPIRED` | macro | `include/cookie.h:18` | `#define CK_EXPIRED` |
| `CK_MAX_ATTR` | macro | `include/cookie.h:17` | `#define CK_MAX_ATTR` |
| `CK_MAX_LINE` | macro | `include/cookie.h:16` | `#define CK_MAX_LINE` |
| `CK_MAX_PAIR` | macro | `include/cookie.h:15` | `#define CK_MAX_PAIR` |
| `FREEDOM_COOKIE_H` | macro | `include/cookie.h:7` | `#define FREEDOM_COOKIE_H` |
| `ck_applies` | function | `include/cookie.h:48` | `int ck_applies(const ck_cookie *c, const char *host, const char *path);` |
| `ck_cookie` | struct | `include/cookie.h:22` | `` |
| `ck_date` | function | `include/cookie.h:56` | `long long ck_date(const char *s, size_t n);` |
| `ck_document` | function | `include/cookie.h:60` | `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long long now, int http_only);` |
| `ck_expired` | function | `include/cookie.h:49` | `int ck_expired(const ck_cookie *c, long long now);` |
| `ck_from_script` | function | `include/cookie.h:34` | `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie *out);` |
| `ck_line` | function | `include/cookie.h:45` | `size_t ck_line(const ck_cookie *c, char *out, size_t cap);` |
| `ck_make` | function | `include/cookie.h:38` | `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only, long long...` |
| `ck_parse_line` | function | `include/cookie.h:42` | `int ck_parse_line(const char *line, ck_cookie *out);` |
| `ck_same` | function | `include/cookie.h:53` | `int ck_same(const ck_cookie *a, const ck_cookie *b);` |
| `ck_shadowed` | function | `include/cookie.h:52` | `int ck_shadowed(const ck_cookie *c, const ck_cookie *old);` |
| `ck_str` | struct | `include/cookie.h:20` | `` |
| `value` | type_alias | `include/cookie.h:21` | `typedef struct ck_cookie { ck_str name, value;` |
| `CSS_BORDER_SPACING_MAX` | macro | `include/css.h:496` | `#define CSS_BORDER_SPACING_MAX` |
| `CSS_BORDER_W_MAX` | macro | `include/css.h:495` | `#define CSS_BORDER_W_MAX` |
| `CSS_BSHADOW_LAYERS` | macro | `include/css.h:508` | `#define CSS_BSHADOW_LAYERS` |
| `CSS_COLUMN_COUNT_MAX` | macro | `include/css.h:587` | `#define CSS_COLUMN_COUNT_MAX` |
| `CSS_CONTAIN_LAYOUT` | macro | `include/css.h:395` | `#define CSS_CONTAIN_LAYOUT` |
| `CSS_CONTAIN_PAINT` | macro | `include/css.h:397` | `#define CSS_CONTAIN_PAINT` |
| `CSS_CONTAIN_SIZE` | macro | `include/css.h:394` | `#define CSS_CONTAIN_SIZE` |
| `CSS_CONTAIN_STYLE` | macro | `include/css.h:396` | `#define CSS_CONTAIN_STYLE` |
| `CSS_DECO_LINE_THROUGH` | macro | `include/css.h:146` | `#define CSS_DECO_LINE_THROUGH` |
| `CSS_DECO_OVERLINE` | macro | `include/css.h:147` | `#define CSS_DECO_OVERLINE` |
| `CSS_DECO_UNDERLINE` | macro | `include/css.h:145` | `#define CSS_DECO_UNDERLINE` |
| `CSS_DISP_INLINE_OUTER` | macro | `include/css.h:83` | `#define CSS_DISP_INLINE_OUTER` |
| `CSS_DISP_INNER_MASK` | macro | `include/css.h:84` | `#define CSS_DISP_INNER_MASK` |
| `CSS_DISP_LEGACY_BOX` | macro | `include/css.h:88` | `#define CSS_DISP_LEGACY_BOX` |
| `CSS_DROP_PROP_MAX` | macro | `include/css.h:1176` | `#define CSS_DROP_PROP_MAX` |
| `CSS_DROP_VAL_MAX` | macro | `include/css.h:1177` | `#define CSS_DROP_VAL_MAX` |
| `CSS_EM_MILLI_MAX` | macro | `include/css.h:570` | `#define CSS_EM_MILLI_MAX` |
| `CSS_FLEX_FACTOR_MAX` | macro | `include/css.h:497` | `#define CSS_FLEX_FACTOR_MAX` |
| `CSS_FONT_LIST_MAX` | macro | `include/css.h:132` | `#define CSS_FONT_LIST_MAX` |
| `CSS_FONT_ONE` | macro | `include/css.h:579` | `#define CSS_FONT_ONE` |
| `CSS_FONT_SCALE_MAX` | macro | `include/css.h:583` | `#define CSS_FONT_SCALE_MAX` |
| `CSS_FONT_SCALE_MIN` | macro | `include/css.h:582` | `#define CSS_FONT_SCALE_MIN` |
| `CSS_FONT_SIZE_MAX` | macro | `include/css.h:576` | `#define CSS_FONT_SIZE_MAX` |
| `CSS_GAP_MAX` | macro | `include/css.h:101` | `#define CSS_GAP_MAX` |
| `CSS_GRAD_STOPS_MAX` | macro | `include/css.h:110` | `#define CSS_GRAD_STOPS_MAX` |
| `CSS_GRID_AREAS_MAX` | macro | `include/css.h:109` | `#define CSS_GRID_AREAS_MAX` |
| `CSS_GRID_COLS_MAX` | macro | `include/css.h:102` | `#define CSS_GRID_COLS_MAX` |
| `CSS_GRID_SPAN_MAX` | macro | `include/css.h:498` | `#define CSS_GRID_SPAN_MAX` |
| `CSS_GRID_TRACKS_MAX` | macro | `include/css.h:103` | `#define CSS_GRID_TRACKS_MAX` |
| `CSS_LEN_AUTO` | macro | `include/css.h:528` | `#define CSS_LEN_AUTO` |
| `CSS_LEN_END` | macro | `include/css.h:529` | `#define CSS_LEN_END` |
| `CSS_LEN_FIT_CONTENT` | macro | `include/css.h:538` | `#define CSS_LEN_FIT_CONTENT` |
| `CSS_LEN_IS_INTRINSIC` | macro | `include/css.h:541` | `#define CSS_LEN_IS_INTRINSIC(v)` |
| `CSS_LEN_MAX` | macro | `include/css.h:513` | `#define CSS_LEN_MAX` |
| `CSS_LEN_MAX_CONTENT` | macro | `include/css.h:537` | `#define CSS_LEN_MAX_CONTENT` |
| `CSS_LEN_MIN_CONTENT` | macro | `include/css.h:536` | `#define CSS_LEN_MIN_CONTENT` |
| `CSS_LEN_UNSET` | macro | `include/css.h:527` | `#define CSS_LEN_UNSET` |
| `CSS_LINE_ABS_BASE` | macro | `include/css.h:118` | `#define CSS_LINE_ABS_BASE` |
| `CSS_LINE_ABS_MAX_PX` | macro | `include/css.h:119` | `#define CSS_LINE_ABS_MAX_PX` |
| `CSS_LINE_MAX` | macro | `include/css.h:113` | `#define CSS_LINE_MAX` |
| `CSS_LINE_MIN` | macro | `include/css.h:111` | `#define CSS_LINE_MIN` |
| `CSS_LINE_NORMAL` | macro | `include/css.h:112` | `#define CSS_LINE_NORMAL` |
| `CSS_MAX_ATTR_SEL` | macro | `include/css.h:646` | `#define CSS_MAX_ATTR_SEL` |
| `CSS_MAX_COMPOUNDS` | macro | `include/css.h:642` | `#define CSS_MAX_COMPOUNDS` |
| `CSS_MAX_PSEUDO_SEL` | macro | `include/css.h:650` | `#define CSS_MAX_PSEUDO_SEL` |
| `CSS_MEDIA_DEFAULT_HEIGHT` | macro | `include/css.h:1126` | `#define CSS_MEDIA_DEFAULT_HEIGHT` |
| `CSS_MEDIA_DEFAULT_WIDTH` | macro | `include/css.h:1121` | `#define CSS_MEDIA_DEFAULT_WIDTH` |
| `CSS_NTH_MAX` | macro | `include/css.h:654` | `#define CSS_NTH_MAX` |
| `CSS_OBJPOS_PACK` | macro | `include/css.h:439` | `#define CSS_OBJPOS_PACK(x_pm, y_pm)` |
| `CSS_OBJPOS_X` | macro | `include/css.h:440` | `#define CSS_OBJPOS_X(p)` |
| `CSS_OBJPOS_Y` | macro | `include/css.h:441` | `#define CSS_OBJPOS_Y(p)` |
| `CSS_PCT_MAX` | macro | `include/css.h:564` | `#define CSS_PCT_MAX` |
| `CSS_PSEUDO_AFTER` | macro | `include/css.h:1346` | `#define CSS_PSEUDO_AFTER` |
| `CSS_PSEUDO_BACKDROP` | macro | `include/css.h:1348` | `#define CSS_PSEUDO_BACKDROP` |
| `CSS_PSEUDO_BEFORE` | macro | `include/css.h:1345` | `#define CSS_PSEUDO_BEFORE` |
| `CSS_PSEUDO_PLACEHOLDER` | macro | `include/css.h:1347` | `#define CSS_PSEUDO_PLACEHOLDER` |
| `CSS_SHADOW_MAX` | macro | `include/css.h:507` | `#define CSS_SHADOW_MAX` |
| `CSS_SPACING_MAX` | macro | `include/css.h:502` | `#define CSS_SPACING_MAX` |
| `CSS_SPACING_ONE` | macro | `include/css.h:506` | `#define CSS_SPACING_ONE` |
| `CSS_SVG_PAINT_NONE` | macro | `include/css.h:131` | `#define CSS_SVG_PAINT_NONE` |
| `CSS_TMIN_AUTO` | macro | `include/css.h:522` | `#define CSS_TMIN_AUTO` |
| `CSS_TMIN_CALC` | macro | `include/css.h:525` | `#define CSS_TMIN_CALC` |
| `CSS_TMIN_MAX` | macro | `include/css.h:526` | `#define CSS_TMIN_MAX` |
| `CSS_TMIN_MAX_CONTENT` | macro | `include/css.h:521` | `#define CSS_TMIN_MAX_CONTENT` |
| `CSS_TMIN_MIN_CONTENT` | macro | `include/css.h:520` | `#define CSS_TMIN_MIN_CONTENT` |
| `CSS_TRACK_MAX_CONTENT` | macro | `include/css.h:517` | `#define CSS_TRACK_MAX_CONTENT` |
| `CSS_TRACK_MIN_CONTENT` | macro | `include/css.h:516` | `#define CSS_TRACK_MIN_CONTENT` |
| `CSS_TRACK_PCT` | macro | `include/css.h:518` | `#define CSS_TRACK_PCT` |
| `CSS_TRACK_PCT_MAX` | macro | `include/css.h:519` | `#define CSS_TRACK_PCT_MAX` |
| `CSS_UA_LAYER` | macro | `include/css.h:1211` | `#define CSS_UA_LAYER` |
| `CSS_URL_MAX` | macro | `include/css.h:133` | `#define CSS_URL_MAX` |
| `CSS_USER_ORIGIN_AT` | macro | `include/css.h:1217` | `#define CSS_USER_ORIGIN_AT` |
| `CSS_WEIGHT_BOLD` | macro | `include/css.h:504` | `#define CSS_WEIGHT_BOLD` |
| `CSS_WEIGHT_BOLD_MIN` | macro | `include/css.h:505` | `#define CSS_WEIGHT_BOLD_MIN` |
| `CSS_WEIGHT_NORMAL` | macro | `include/css.h:503` | `#define CSS_WEIGHT_NORMAL` |
| `FREEDOM_CSS_H` | macro | `include/css.h:2` | `#define FREEDOM_CSS_H` |
| `POINTER` | function | `include/css.h:260` | `* POINTER (shows the hand cursor already used for links) from every other value * (shows the default arrow);` |
| `color` | type_alias | `include/css.h:675` | `typedef struct css_style { int color;` |
| `container` | function | `include/css.h:748` | `* container (Display 3 section 2);` |
| `css_align` | enum | `include/css.h:37` | `` |
| `css_align_kw` | enum | `include/css.h:219` | `` |
| `css_appearance` | enum | `include/css.h:357` | `` |
| `css_attr` | struct | `include/css.h:1238` | `` |
| `css_backface` | enum | `include/css.h:488` | `` |
| `css_bg_attachment` | enum | `include/css.h:386` | `` |
| `css_bg_clip` | enum | `include/css.h:377` | `` |
| `css_bg_origin` | enum | `include/css.h:382` | `` |
| `css_bg_repeat` | enum | `include/css.h:368` | `` |
| `css_bg_size` | enum | `include/css.h:373` | `` |
| `css_border_collapse` | enum | `include/css.h:315` | `` |
| `css_border_style` | enum | `include/css.h:200` | `` |
| `css_box_sizing` | enum | `include/css.h:193` | `` |
| `css_caption_side` | enum | `include/css.h:327` | `` |
| `css_clear` | enum | `include/css.h:238` | `` |
| `css_color_scheme` | enum | `include/css.h:407` | `` |
| `css_column_fill` | enum | `include/css.h:479` | `` |
| `css_column_span` | enum | `include/css.h:484` | `` |
| `css_content_visibility` | enum | `include/css.h:399` | `` |
| `css_cursor` | enum | `include/css.h:265` | `` |
| `css_custom_value` | function | `include/css.h:1333` | `int css_custom_value(const css_sheet *sheet, const struct cvr_chain *vars, const char *name, char *out, size_t cap);` |
| `css_direction` | enum | `include/css.h:309` | `` |
| `css_display` | enum | `include/css.h:45` | `` |
| `css_drop` | struct | `include/css.h:1184` | `` |
| `css_drop_cause` | enum | `include/css.h:1171` | `` |
| `css_drop_log` | struct | `include/css.h:1196` | `` |
| `css_element` | struct | `include/css.h:1248` | `` |
| `css_empty_cells` | enum | `include/css.h:321` | `` |
| `css_flex_direction` | enum | `include/css.h:207` | `` |
| `css_flex_wrap` | enum | `include/css.h:213` | `` |
| `css_float` | enum | `include/css.h:232` | `` |
| `css_font_face_at` | function | `include/css.h:1388` | `int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap);` |
| `css_font_face_count` | function | `include/css.h:1387` | `size_t css_font_face_count(const css_sheet *sheet);` |
| `css_font_family` | enum | `include/css.h:151` | `` |
| `css_font_kerning` | enum | `include/css.h:447` | `` |
| `css_font_stretch` | enum | `include/css.h:456` | `` |
| `css_font_variant` | enum | `include/css.h:339` | `` |
| `css_forced_color_adjust` | enum | `include/css.h:418` | `` |
| `css_free` | function | `include/css.h:1224` | `void css_free(css_sheet *s);` |
| `css_grid_flow` | enum | `include/css.h:226` | `` |
| `css_hyphens` | enum | `include/css.h:345` | `` |
| `css_image_rendering` | enum | `include/css.h:403` | `` |
| `css_isolation` | enum | `include/css.h:390` | `` |
| `css_justify` | enum | `include/css.h:90` | `` |
| `css_keyframes` | function | `include/css.h:1393` | `const cmo_kf *css_keyframes(const css_sheet *sheet, size_t *n);` |
| `css_line_height_px` | function | `include/css.h:121` | `static inline double css_line_height_px(int line_scale, double font_px)` |
| `css_list_pos` | enum | `include/css.h:443` | `` |
| `css_list_style` | enum | `include/css.h:174` | `` |
| `css_media` | struct | `include/css.h:1102` | `` |
| `css_mix_blend` | enum | `include/css.h:423` | `` |
| `css_motion_vals` | function | `include/css.h:1395` | `void css_motion_vals(const css_style *s, cmo_vals *out);` |
| `css_motion_x` | function | `include/css.h:1397` | `void css_motion_x(const css_style *s, int32_t out[CMO_NX]);` |
| `css_object_fit` | enum | `include/css.h:431` | `` |
| `css_overflow` | enum | `include/css.h:255` | `` |
| `css_overscroll` | enum | `include/css.h:474` | `` |
| `css_pct_slot` | enum | `include/css.h:589` | `` |
| `css_pointer_events` | enum | `include/css.h:363` | `` |
| `css_position` | enum | `include/css.h:186` | `` |
| `css_prev_element` | function | `include/css.h:1322` | `static inline const css_element *css_prev_element(const css_element *e)` |
| `css_print_color_adjust` | enum | `include/css.h:414` | `` |
| `css_resize` | enum | `include/css.h:462` | `` |
| `css_scroll_behavior` | enum | `include/css.h:466` | `` |
| `css_sel` | struct | `include/css.h:1100` | `` |
| `css_sheet` | type_alias | `include/css.h:1094` | `typedef struct css_sheet css_sheet;` |
| `css_sheet_state_hit` | function | `include/css.h:1402` | `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const struct css_element *el);` |
| `css_sheet_uses_containers` | function | `include/css.h:1144` | `int css_sheet_uses_containers(const css_sheet *sheet);` |
| `css_sheet_uses_counters` | function | `include/css.h:1137` | `int css_sheet_uses_counters(const css_sheet *sheet);` |
| `css_sheet_viewport_h` | function | `include/css.h:1140` | `double css_sheet_viewport_h(const css_sheet *sheet);` |
| `css_status` | enum | `include/css.h:31` | `` |
| `css_style` | struct | `include/css.h:675` | `` |
| `css_table_layout` | enum | `include/css.h:333` | `` |
| `css_text_decoration_style` | enum | `include/css.h:302` | `` |
| `css_text_overflow` | enum | `include/css.h:278` | `` |
| `css_text_rendering` | enum | `include/css.h:451` | `` |
| `css_text_transform` | enum | `include/css.h:157` | `` |
| `css_touch_action` | enum | `include/css.h:470` | `` |
| `css_ua_heading_em` | function | `include/css.h:1372` | `double css_ua_heading_em(int level);` |
| `css_user_select` | enum | `include/css.h:351` | `` |
| `css_valign` | enum | `include/css.h:162` | `` |
| `css_visibility` | enum | `include/css.h:246` | `` |
| `css_white_space` | enum | `include/css.h:168` | `` |
| `css_word_break` | enum | `include/css.h:293` | `` |
| `cvr_table` | struct | `include/css.h:1335` | `` |
| `declared` | function | `include/css.h:991` | `* function was not declared (identity: 0 offset / 100% scale / 0deg). * Percentage translate arguments are not...` |
| `family` | function | `include/css.h:808` | `* LOCAL family (spec/text_shape.md section 7);` |
| `inherited_px` | function | `include/css.h:1360` | `* whose PARENT computes to inherited_px (<= 0 = unknown -> the CSS initial). * * Exported because the caller that...` |
| `interp_color_scheme` | function | `include/css.h:412` | `int interp_color_scheme(const char *v);` |
| `name` | function | `include/css.h:1377` | `* name (NULL = not a heading). */ double css_computed_font_size_for_tag(const css_style *o, double inherited_px...` |
| `order` | function | `include/css.h:1227` | `* cascade order (specificity, then document order), then the element's own * inline_style (which wins)....` |
| `palette` | function | `include/css.h:1161` | `* so an inactive theme * palette (a dark palette in a light render) can never clobber the active one. *...` |
| `parent` | function | `include/css.h:1092` | `* parent (the root) leaves the initial values. */ void css_inherit_from(css_style *st, const css_style *parent);` |
| `prefers_dark` | type_alias | `include/css.h:1101` | `typedef struct css_media { int prefers_dark;` |
| `prop` | type_alias | `include/css.h:1184` | `typedef struct css_drop { char prop[CSS_DROP_PROP_MAX];` |
| `scaleY` | function | `include/css.h:987` | `* scaleY() as a PERCENT of identity (100 = scale(1) * convention);` |
| `slots` | function | `include/css.h:1000` | `* parse time into ALL seven slots (singular matrices fail closed);` |
| `them` | function | `include/css.h:1216` | `* all of them (CSS Cascade 5 section 6.2). Page text must pass through css_defang_origin first. */ #define...` |
| `translate` | function | `include/css.h:986` | `* translate()/translateX()/translateY();` |
| `verbatim` | function | `include/css.h:105` | `* the quoted row strings verbatim (flex_layout parses them);` |
| `CAR_INLINE_SPEC` | macro | `include/css_atrule.h:18` | `#define CAR_INLINE_SPEC` |
| `CAR_LAYER_NAME_MAX` | macro | `include/css_atrule.h:17` | `#define CAR_LAYER_NAME_MAX` |
| `CAR_LAYER_USER` | macro | `include/css_atrule.h:19` | `#define CAR_LAYER_USER` |
| `CAR_MAX_DEPTH` | macro | `include/css_atrule.h:15` | `#define CAR_MAX_DEPTH` |
| `CAR_MAX_LAYERS` | macro | `include/css_atrule.h:16` | `#define CAR_MAX_LAYERS` |
| `FREEDOM_CSS_ATRULE_H` | macro | `include/css_atrule.h:2` | `#define FREEDOM_CSS_ATRULE_H` |
| `car_effective_spec` | function | `include/css_atrule.h:45` | `int car_effective_spec(int spec, int layer, int important);` |
| `car_layer_rank` | function | `include/css_atrule.h:41` | `int car_layer_rank(car_layers *L, const char *name, size_t len);` |
| `car_layers` | struct | `include/css_atrule.h:32` | `` |
| `car_ops` | struct | `include/css_atrule.h:23` | `` |
| `car_supports` | function | `include/css_atrule.h:30` | `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops);` |
| `CB_AUTO_REJECT` | macro | `include/css_box.h:10` | `#define CB_AUTO_REJECT` |
| `CB_AUTO_RESET` | macro | `include/css_box.h:12` | `#define CB_AUTO_RESET` |
| `CB_AUTO_RESET_NONE` | macro | `include/css_box.h:13` | `#define CB_AUTO_RESET_NONE` |
| `CB_AUTO_VALUE` | macro | `include/css_box.h:11` | `#define CB_AUTO_VALUE` |
| `CB_BOUND_HI` | macro | `include/css_box.h:28` | `#define CB_BOUND_HI` |
| `CB_BOUND_LO` | macro | `include/css_box.h:27` | `#define CB_BOUND_LO` |
| `FREEDOM_CSS_BOX_H` | macro | `include/css_box.h:2` | `#define FREEDOM_CSS_BOX_H` |
| `block` | function | `include/css_box.h:21` | `* For contexts with no element and no containing block (media query values). */ int cb_math_length_px(const char *v...` |
| `cb_emit_len` | function | `include/css_box.h:36` | `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);` |
| `cb_expand_box2` | function | `include/css_box.h:40` | `int cb_expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int...` |
| `cb_expand_box4` | function | `include/css_box.h:38` | `int cb_expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);` |
| `cb_expand_grid_auto_cols` | function | `include/css_box.h:68` | `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap);` |
| `cb_expand_grid_template_cols` | function | `include/css_box.h:67` | `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap);` |
| `cb_interp_align` | function | `include/css_box.h:54` | `int cb_interp_align(const char *v);` |
| `cb_interp_display` | function | `include/css_box.h:63` | `int cb_interp_display(const char *v);` |
| `cb_interp_fontsize_ex` | function | `include/css_box.h:55` | `int cb_interp_fontsize_ex(const char *v, int *abs_out);` |
| `cb_interp_gap` | function | `include/css_box.h:64` | `int cb_interp_gap(const char *v);` |
| `cb_interp_gridcols` | function | `include/css_box.h:66` | `int cb_interp_gridcols(const char *v);` |
| `cb_interp_justify` | function | `include/css_box.h:65` | `int cb_interp_justify(const char *v);` |
| `cb_interp_len` | function | `include/css_box.h:23` | `int cb_interp_len(const char *v, int allow_auto, int *out);` |
| `cb_interp_len_px` | function | `include/css_box.h:17` | `int cb_interp_len_px(const char *v, double *px);` |
| `cb_interp_lineheight` | function | `include/css_box.h:56` | `int cb_interp_lineheight(const char *v);` |
| `cb_interp_lp` | function | `include/css_box.h:42` | `int cb_interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);` |
| `cb_interp_style` | function | `include/css_box.h:61` | `int cb_interp_style(const char *v);` |
| `cb_interp_textdeco` | function | `include/css_box.h:62` | `int cb_interp_textdeco(const char *v);` |
| `cb_interp_weight` | function | `include/css_box.h:60` | `int cb_interp_weight(const char *v);` |
| `cb_length_px` | function | `include/css_box.h:15` | `int cb_length_px(const char *v, double *px);` |
| `cb_lineheight_is_length` | function | `include/css_box.h:59` | `int cb_lineheight_is_length(const char *v, int line);` |
| `cb_lp3` | struct | `include/css_box.h:26` | `` |
| `cb_lp_can_be_nonneg` | function | `include/css_box.h:52` | `int cb_lp_can_be_nonneg(int px_val, int pct_pm);` |
| `cb_math_bounds` | function | `include/css_box.h:31` | `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi);` |
| `cb_next_ws_token` | function | `include/css_box.h:53` | `int cb_next_ws_token(const char **p, char *tok, size_t cap);` |
| `cb_value_em_milli` | function | `include/css_box.h:44` | `int cb_value_em_milli(const char *v);` |
| `cb_value_lh_milli` | function | `include/css_box.h:46` | `int cb_value_lh_milli(const char *v);` |
| `em` | type_alias | `include/css_box.h:26` | `typedef struct cb_lp3 { int px, pm, em;` |
| `rectangle` | function | `include/css_box.h:48` | `* rectangle (top, right, bottom, left): px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for...` |
| `strings` | function | `include/css_box.h:70` | `* Quoted area strings (the grid-template shorthand's row half) are skipped. */ int...` |
| `wide` | function | `include/css_box.h:33` | `* containing block is as wide (or tall) as the viewport vw x vh. Returns 1 with the new text in out, * 0 when v has...` |
| `CCH_CHAIN_MAX` | macro | `include/css_chain.h:26` | `#define CCH_CHAIN_MAX` |
| `CCH_NTH_MAX` | macro | `include/css_chain.h:28` | `#define CCH_NTH_MAX` |
| `CCH_SIB_MAX` | macro | `include/css_chain.h:27` | `#define CCH_SIB_MAX` |
| `COMPARED` | function | `include/css_chain.h:102` | `* pointer is only ever COMPARED (a detached element is never freed while the document * lives). Returns 1 when the...` |
| `FREEDOM_CSS_CHAIN_H` | macro | `include/css_chain.h:2` | `#define FREEDOM_CSS_CHAIN_H` |
| `box` | function | `include/css_chain.h:127` | `* generated box (css_resolve_pseudo) against the same element context. * font_size is el's own COMPUTED font-size...` |
| `cch_element_matches` | function | `include/css_chain.h:85` | `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel);` |
| `cch_element_matches_any_in` | function | `include/css_chain.h:96` | `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n, lxb_dom_element_t *scope);` |
| `cch_path` | type_alias | `include/css_chain.h:69` | `typedef struct cch_path cch_path;` |
| `cch_path_free` | function | `include/css_chain.h:74` | `void cch_path_free(cch_path *pa);` |
| `cch_path_new` | function | `include/css_chain.h:70` | `cch_path *cch_path_new(void);` |
| `cch_path_on_style` | function | `include/css_chain.h:73` | `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx);` |
| `cch_state` | struct | `include/css_chain.h:108` | `` |
| `cch_state_bits` | function | `include/css_chain.h:115` | `unsigned cch_state_bits(const cch_state *s, const void *dom_node);` |
| `cch_state_matters` | function | `include/css_chain.h:124` | `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now);` |
| `cch_state_of` | function | `include/css_chain.h:119` | `cch_state *cch_state_of(lxb_dom_node_t *doc_node);` |
| `cvr_chain` | struct | `include/css_chain.h:51` | `` |
| `cvr_table` | struct | `include/css_chain.h:52` | `` |
| `lacks` | function | `include/css_chain.h:89` | `* the element lacks (csel's subj_req) is rejected before the ancestor chain is built: on a * query that scans a...` |
| `CC_COLOR_CURRENT` | macro | `include/css_color.h:59` | `#define CC_COLOR_CURRENT` |
| `CC_COLOR_TRANSPARENT` | macro | `include/css_color.h:60` | `#define CC_COLOR_TRANSPARENT` |
| `FREEDOM_CSS_COLOR_H` | macro | `include/css_color.h:2` | `#define FREEDOM_CSS_COLOR_H` |
| `b` | type_alias | `include/css_color.h:26` | `typedef struct cc_rgb { unsigned char r, g, b;` |
| `cc_pack` | function | `include/css_color.h:49` | `int cc_pack(cc_rgb c);` |
| `cc_rgb` | struct | `include/css_color.h:27` | `` |
| `cc_status` | enum | `include/css_color.h:31` | `` |
| `CCM_VALUE_MAX` | macro | `include/css_computed.h:17` | `#define CCM_VALUE_MAX` |
| `FREEDOM_CSS_COMPUTED_H` | macro | `include/css_computed.h:2` | `#define FREEDOM_CSS_COMPUTED_H` |
| `ccm_get` | function | `include/css_computed.h:31` | `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap);` |
| `ccm_input` | struct | `include/css_computed.h:19` | `` |
| `ccm_matrix` | function | `include/css_computed.h:34` | `size_t ccm_matrix(char *out, size_t cap, const cmo_vals *v, double bw, double bh);` |
| `ccm_more` | function | `include/css_computed.h:36` | `size_t ccm_more(const ccm_input *in, const char *prop, char *out, size_t cap);` |
| `ccm_property_count` | function | `include/css_computed.h:42` | `size_t ccm_property_count(void);` |
| `ccm_property_name` | function | `include/css_computed.h:43` | `const char *ccm_property_name(size_t i);` |
| `ccm_ua_display` | function | `include/css_computed.h:39` | `const char *ccm_ua_display(const char *tag);` |
| `CNT_MAX_DECL` | macro | `include/css_counter.h:17` | `#define CNT_MAX_DECL` |
| `CNT_MAX_INSTANCES` | macro | `include/css_counter.h:18` | `#define CNT_MAX_INSTANCES` |
| `CNT_NAME_MAX` | macro | `include/css_counter.h:19` | `#define CNT_NAME_MAX` |
| `CNT_QUOTES_MAX` | macro | `include/css_counter.h:20` | `#define CNT_QUOTES_MAX` |
| `FREEDOM_CSS_COUNTER_H` | macro | `include/css_counter.h:9` | `#define FREEDOM_CSS_COUNTER_H` |
| `cnt_decl` | struct | `include/css_counter.h:22` | `` |
| `cnt_format` | function | `include/css_counter.h:54` | `size_t cnt_format(int style, long value, char *out, size_t cap);` |
| `cnt_hash` | function | `include/css_counter.h:35` | `unsigned cnt_hash(const char *name, size_t len);` |
| `cnt_increment` | function | `include/css_counter.h:64` | `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_is_marker` | function | `include/css_counter.h:50` | `int cnt_is_marker(const char *s);` |
| `cnt_leave` | function | `include/css_counter.h:68` | `void cnt_leave(cnt_state *s, int depth);` |
| `cnt_parse_content` | function | `include/css_counter.h:49` | `int cnt_parse_content(const char *val, char *out, size_t cap);` |
| `cnt_parse_quotes` | function | `include/css_counter.h:44` | `int cnt_parse_quotes(const char *val, char *out, size_t cap);` |
| `cnt_quotes` | function | `include/css_counter.h:75` | `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len);` |
| `cnt_reset` | function | `include/css_counter.h:63` | `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_resolve` | function | `include/css_counter.h:79` | `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx, char *out, size_t cap);` |
| `cnt_set` | function | `include/css_counter.h:65` | `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_state` | type_alias | `include/css_counter.h:55` | `typedef struct cnt_state cnt_state;` |
| `cnt_state_free` | function | `include/css_counter.h:58` | `void cnt_state_free(cnt_state *s);` |
| `cnt_state_new` | function | `include/css_counter.h:57` | `cnt_state *cnt_state_new(void);` |
| `cnt_style` | enum | `include/css_counter.h:27` | `` |
| `name` | type_alias | `include/css_counter.h:21` | `typedef struct cnt_decl { unsigned name;` |
| `written` | function | `include/css_counter.h:38` | `* written (0 for `none`) or -1 when invalid. `dflt` is the value of an entry with no * integer: 0 for reset, 1 for...` |
| `CSS_INLINE_BG_URLS` | macro | `include/css_decl.h:26` | `#define CSS_INLINE_BG_URLS` |
| `CSS_MAX_BG_URLS` | macro | `include/css_decl.h:22` | `#define CSS_MAX_BG_URLS` |
| `CSS_MAX_CONTENT_URLS` | macro | `include/css_decl.h:23` | `#define CSS_MAX_CONTENT_URLS` |
| `CSS_MAX_KEYFRAME_DECLS` | macro | `include/css_decl.h:25` | `#define CSS_MAX_KEYFRAME_DECLS` |
| `CSS_POOL_HEADROOM` | macro | `include/css_decl.h:21` | `#define CSS_POOL_HEADROOM` |
| `CSS_POOL_INIT` | macro | `include/css_decl.h:20` | `#define CSS_POOL_INIT` |
| `CSS_WIDE_PROBE_DECLS` | macro | `include/css_decl.h:33` | `#define CSS_WIDE_PROBE_DECLS` |
| `FREEDOM_CSS_DECL_H` | macro | `include/css_decl.h:2` | `#define FREEDOM_CSS_DECL_H` |
| `contiguous` | function | `include/css_decl.h:63` | `* contiguous (dx,dy,color) so expand_shadow writes them as a group. */ P_FONTFAMILY, P_TEXTTRANSFORM...` |

Next: [SYMBOLS_p8.md](SYMBOLS_p8.md)
