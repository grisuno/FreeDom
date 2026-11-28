# Symbols (page 3 of 19)
Previous: [SYMBOLS_p2.md](SYMBOLS_p2.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `UI_MARGIN` | macro | `gui/ui_render.c:29` | `#define UI_MARGIN` |
| `UI_TITLEBAR_H` | macro | `gui/ui_render.c:30` | `#define UI_TITLEBAR_H` |
| `_GNU_SOURCE` | macro | `gui/ui_render.c:10` | `#define _GNU_SOURCE` |
| `buffer_release` | function | `gui/ui_render.c:115` | `static void buffer_release(void *data, struct wl_buffer *wl_buffer)` |
| `button_rects` | function | `gui/ui_render.c:107` | `static void button_rects(const ui_window *w, double *min_x, double *max_x, double *close_x)` |
| `deco_configure` | function | `gui/ui_render.c:294` | `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)` |
| `destroy_buffer` | function | `gui/ui_render.c:122` | `static void destroy_buffer(ui_window *w)` |
| `ensure_buffer` | function | `gui/ui_render.c:128` | `static int ensure_buffer(ui_window *w)` |
| `paint` | function | `gui/ui_render.c:159` | `static void paint(ui_window *w)` |
| `ptr_axis` | function | `gui/ui_render.c:344` | `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,                      uint32...` |
| `ptr_button` | function | `gui/ui_render.c:322` | `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,               ...` |
| `ptr_enter` | function | `gui/ui_render.c:305` | `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,                       struct wl_...` |
| `ptr_leave` | function | `gui/ui_render.c:312` | `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)` |
| `ptr_motion` | function | `gui/ui_render.c:315` | `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)` |
| `redraw` | function | `gui/ui_render.c:245` | `static void redraw(ui_window *w)` |
| `registry_global` | function | `gui/ui_render.c:383` | `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,                  ...` |
| `registry_remove` | function | `gui/ui_render.c:401` | `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)` |
| `sanitize_utf8_inplace` | function | `gui/ui_render.c:39` | `static void sanitize_utf8_inplace(char *s)` |
| `seat_caps` | function | `gui/ui_render.c:367` | `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)` |
| `seat_name` | function | `gui/ui_render.c:376` | `static void seat_name(void *d, struct wl_seat *s, const char *name)` |
| `toplevel_close` | function | `gui/ui_render.c:283` | `static void toplevel_close(void *data, struct xdg_toplevel *t)` |
| `toplevel_configure` | function | `gui/ui_render.c:274` | `static void toplevel_configure(void *data, struct xdg_toplevel *t,                               ...` |
| `ui_run_text_view` | function | `gui/ui_render.c:410` | `ui_status ui_run_text_view(const char *title, const char *text, size_t text_len)` |
| `ui_window` | struct | `gui/ui_render.c:67` | `` |
| `wm_base_ping` | function | `gui/ui_render.c:260` | `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)` |
| `xdg_surface_configure` | function | `gui/ui_render.c:266` | `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `ANC_MAX_FRAGMENT` | macro | `include/anchor.h:23` | `#define ANC_MAX_FRAGMENT` |
| `ANC_MAX_HANDLES` | macro | `include/anchor.h:24` | `#define ANC_MAX_HANDLES` |
| `FREEDOM_ANCHOR_H` | macro | `include/anchor.h:2` | `#define FREEDOM_ANCHOR_H` |
| `anc_collect` | function | `include/anchor.h:50` | `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, size_t cap, size_t *nsub);` |
| `anc_kind` | enum | `include/anchor.h:26` | `` |
| `anc_scroll_for` | function | `include/anchor.h:68` | `double anc_scroll_for(double top, double max_scroll);` |
| `anc_target_box` | function | `include/anchor.h:63` | `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub, double *top, double *bottom);` |
| `anc_target_top` | function | `include/anchor.h:57` | `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub, double *top);` |
| `fit` | function | `include/anchor.h:35` | `* result does not fit (out is then "" when cap > 0). */ size_t anc_percent_decode(const char *in, char *out, size_t...` |
| `FP_ACCEPT_HEADER_NAV` | macro | `include/anti_fp.h:40` | `#define FP_ACCEPT_HEADER_NAV` |
| `FP_ACCEPT_LANGUAGE` | macro | `include/anti_fp.h:33` | `#define FP_ACCEPT_LANGUAGE` |
| `FP_ACCEPT_LANGUAGE_HEADER` | macro | `include/anti_fp.h:34` | `#define FP_ACCEPT_LANGUAGE_HEADER` |
| `FP_SEC_FETCH_DEST_NAV` | macro | `include/anti_fp.h:45` | `#define FP_SEC_FETCH_DEST_NAV` |
| `FP_SEC_FETCH_MODE_NAV` | macro | `include/anti_fp.h:46` | `#define FP_SEC_FETCH_MODE_NAV` |
| `FP_SEC_FETCH_SITE_NONE` | macro | `include/anti_fp.h:47` | `#define FP_SEC_FETCH_SITE_NONE` |
| `FP_SEC_FETCH_USER_ON` | macro | `include/anti_fp.h:48` | `#define FP_SEC_FETCH_USER_ON` |
| `FP_TIMER_RESOLUTION_MS` | macro | `include/anti_fp.h:22` | `#define FP_TIMER_RESOLUTION_MS` |
| `FP_USER_AGENT` | macro | `include/anti_fp.h:31` | `#define FP_USER_AGENT` |
| `FREEDOM_ANTI_FP_H` | macro | `include/anti_fp.h:2` | `#define FREEDOM_ANTI_FP_H` |
| `domain` | function | `include/anti_fp.h:91` | `* registrable domain (eTLD+1). Same (session_key, domain) => same key (poisoning * is stable within a site);` |
| `fp_accept_language` | function | `include/anti_fp.h:58` | `const char *fp_accept_language(void);` |
| `fp_accept_language_header` | function | `include/anti_fp.h:59` | `const char *fp_accept_language_header(void);` |
| `fp_app_code_name` | function | `include/anti_fp.h:71` | `const char *fp_app_code_name(void);` |
| `fp_app_name` | function | `include/anti_fp.h:73` | `const char *fp_app_name(void);` |
| `fp_bucket_screen` | function | `include/anti_fp.h:83` | `void fp_bucket_screen(int w, int h, int *out_w, int *out_h);` |
| `fp_build_id` | function | `include/anti_fp.h:76` | `const char *fp_build_id(void);` |
| `fp_coarsen_time_ms` | function | `include/anti_fp.h:53` | `uint64_t fp_coarsen_time_ms(uint64_t raw_ms);` |
| `fp_cookie_enabled` | function | `include/anti_fp.h:79` | `int fp_cookie_enabled(void);` |
| `fp_device_memory_gb` | function | `include/anti_fp.h:64` | `int fp_device_memory_gb(void);` |
| `fp_hardware_concurrency` | function | `include/anti_fp.h:63` | `int fp_hardware_concurrency(void);` |
| `fp_max_touch_points` | function | `include/anti_fp.h:77` | `int fp_max_touch_points(void);` |
| `fp_on_line` | function | `include/anti_fp.h:78` | `int fp_on_line(void);` |
| `fp_origin_key` | function | `include/anti_fp.h:98` | `uint64_t fp_origin_key(uint64_t session_key, const char *registrable_domain);` |
| `fp_oscpu` | function | `include/anti_fp.h:75` | `const char *fp_oscpu(void);` |
| `fp_perturb` | function | `include/anti_fp.h:88` | `void fp_perturb(uint8_t *buf, size_t len, uint64_t session_key);` |
| `fp_platform` | function | `include/anti_fp.h:61` | `const char *fp_platform(void);` |
| `fp_product` | function | `include/anti_fp.h:72` | `const char *fp_product(void);` |
| `fp_product_sub` | function | `include/anti_fp.h:74` | `const char *fp_product_sub(void);` |
| `fp_timer_resolution_ms` | function | `include/anti_fp.h:52` | `uint64_t fp_timer_resolution_ms(void);` |
| `fp_timezone` | function | `include/anti_fp.h:60` | `const char *fp_timezone(void);` |
| `fp_user_agent` | function | `include/anti_fp.h:57` | `const char *fp_user_agent(void);` |
| `fp_vendor` | function | `include/anti_fp.h:62` | `const char *fp_vendor(void);` |
| `probability` | function | `include/anti_fp.h:93` | `* keys with overwhelming probability (canvas/audio noise is not linkable across * sites, defeating cross-origin...` |
| `properties` | function | `include/anti_fp.h:67` | `* Legacy navigator properties (Hito 30b): normalized Firefox values shared by * js_env and the network layer so JS...` |
| `ABSENT` | function | `include/block_flow.h:26` | `* as ABSENT (0) rather than propagated: a poisoned length must not spread into * the geometry of the rest of the...` |
| `FREEDOM_BLOCK_FLOW_H` | macro | `include/block_flow.h:11` | `#define FREEDOM_BLOCK_FLOW_H` |
| `bf_collapse_n` | function | `include/block_flow.h:33` | `* bf_collapse_n((double[])` |
| `bf_margins_adjoin` | function | `include/block_flow.h:43` | `int bf_margins_adjoin(double border_px, double padding_px);` |
| `BB_MAX_PIXELS` | macro | `include/box_blur.h:12` | `#define BB_MAX_PIXELS` |
| `FREEDOM_BOX_BLUR_H` | macro | `include/box_blur.h:2` | `#define FREEDOM_BOX_BLUR_H` |
| `alpha` | function | `include/box_blur.h:27` | `* no pixel has alpha (nothing to blur), 1 otherwise. Everything outside rect stays 0 after the blur, * so blurring...` |
| `bb_box_sizes` | function | `include/box_blur.h:16` | `int bb_box_sizes(double sigma, int sizes[3]);` |
| `wider` | function | `include/box_blur.h:21` | `* BB_BOX_MAX px or wider (buffer untouched). One scratch copy of w x h bytes. */ int bb_blur_a8(unsigned char *buf...` |
| `BX_TAG_NAME_MAX` | macro | `include/box_style.h:33` | `#define BX_TAG_NAME_MAX` |
| `BX_TROLE_NONE` | function | `include/box_style.h:144` | `* BX_TROLE_NONE (an unrecognised element joins no table -- fail closed). */ bx_table_role bx_table_role_of(const...` |
| `FREEDOM_BOX_STYLE_H` | macro | `include/box_style.h:2` | `#define FREEDOM_BOX_STYLE_H` |
| `block` | function | `include/box_style.h:226` | `* indefinite containing block (cb_h < 0) the value behaves as auto: -1. * Without a percentage it is px_val...` |
| `box` | function | `include/box_style.h:115` | `* in_list nonzero when the block sits inside a list item: it then takes * the <li> box (zero margin), keeping items...` |
| `bx_background_layer` | function | `include/box_style.h:331` | `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h, double *out_x, double *out_y);` |
| `bx_bg_layer` | struct | `include/box_style.h:321` | `` |
| `bx_border_box_h` | function | `include/box_style.h:220` | `double bx_border_box_h(double declared_h, int border_box, double pad_t, double pad_b, double bord_t, double bord_b);` |
| `bx_border_span` | function | `include/box_style.h:286` | `double bx_border_span(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` |
| `bx_box` | struct | `include/box_style.h:50` | `` |
| `bx_content_cap` | function | `include/box_style.h:275` | `double bx_content_cap(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` |
| `bx_definite_content_h` | function | `include/box_style.h:241` | `double bx_definite_content_h(double h, double min_h, double max_h, int border_box, double v_edges);` |
| `bx_display` | enum | `include/box_style.h:35` | `` |
| `bx_display_name` | function | `include/box_style.h:156` | `const char *bx_display_name(bx_display d);` |
| `bx_edges` | struct | `include/box_style.h:46` | `` |
| `bx_flex_max_clamp` | function | `include/box_style.h:292` | `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box, double pad_bord_h, double margin_h);` |
| `bx_flex_min_clamp` | function | `include/box_style.h:298` | `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box, double pad_bord_h, double margin_h);` |
| `bx_hplace` | struct | `include/box_style.h:63` | `` |
| `bx_line_height_px` | function | `include/box_style.h:239` | `double bx_line_height_px(int line_scale, double font_px);` |
| `bx_lp_px` | function | `include/box_style.h:267` | `double bx_lp_px(int px_val, int pct_pm, double basis);` |
| `bx_replaced_box` | function | `include/box_style.h:206` | `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den, double avail_w, double *out_w, double *out_h);` |
| `bx_status` | enum | `include/box_style.h:56` | `` |
| `bx_table_role` | enum | `include/box_style.h:127` | `` |
| `bx_ua_tag` | enum | `include/box_style.h:84` | `` |
| `bx_width_cap` | function | `include/box_style.h:182` | `double bx_width_cap(int w_px, int w_pct, double avail_w);` |
| `bx_width_cap2` | function | `include/box_style.h:187` | `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w);` |
| `display` | type_alias | `include/box_style.h:49` | `typedef struct bx_box { bx_display display;` |
| `left` | type_alias | `include/box_style.h:46` | `typedef struct bx_edges { double top, right, bottom, left;` |
| `nat_h` | type_alias | `include/box_style.h:321` | `typedef struct bx_bg_layer { double nat_w, nat_h;` |
| `page` | function | `include/box_style.h:245` | `* instead of letting it extend the page (CSS 2.1 section 10.7 + 11.1.1). That * is the case unless BOTH overflow...` |
| `x_off` | type_alias | `include/box_style.h:63` | `typedef struct bx_hplace { double x_off;` |
| `BT_ALIGN_CENTER` | macro | `include/box_tree.h:59` | `#define BT_ALIGN_CENTER` |
| `BT_ALIGN_END` | macro | `include/box_tree.h:60` | `#define BT_ALIGN_END` |
| `BT_ALIGN_START` | macro | `include/box_tree.h:58` | `#define BT_ALIGN_START` |
| `BT_ALIGN_STRETCH` | macro | `include/box_tree.h:61` | `#define BT_ALIGN_STRETCH` |
| `BT_MAUTO_LEFT` | macro | `include/box_tree.h:64` | `#define BT_MAUTO_LEFT` |
| `BT_MAUTO_RIGHT` | macro | `include/box_tree.h:65` | `#define BT_MAUTO_RIGHT` |
| `BT_MAX_CHILDREN` | macro | `include/box_tree.h:36` | `#define BT_MAX_CHILDREN` |
| `BT_MAX_DEPTH` | macro | `include/box_tree.h:35` | `#define BT_MAX_DEPTH` |
| `BT_MAX_POSITIONED` | macro | `include/box_tree.h:42` | `#define BT_MAX_POSITIONED` |
| `BT_POS_ABSOLUTE` | macro | `include/box_tree.h:49` | `#define BT_POS_ABSOLUTE` |
| `BT_POS_FIXED` | macro | `include/box_tree.h:50` | `#define BT_POS_FIXED` |
| `BT_POS_RELATIVE` | macro | `include/box_tree.h:48` | `#define BT_POS_RELATIVE` |
| `BT_POS_STATIC` | macro | `include/box_tree.h:47` | `#define BT_POS_STATIC` |
| `BT_POS_STICKY` | macro | `include/box_tree.h:51` | `#define BT_POS_STICKY` |
| `FREEDOM_BOX_TREE_H` | macro | `include/box_tree.h:2` | `#define FREEDOM_BOX_TREE_H` |
| `bottom` | function | `include/box_tree.h:210` | `* bottom with auto top still anchors bottom (R8). * `placed` (may be NULL) marks which boxes have an in-flow rect in...` |
| `box_index` | type_alias | `include/box_tree.h:148` | `typedef struct bt_positioned { size_t box_index;` |
| `bt_box_hidden` | function | `include/box_tree.h:235` | `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid);` |
| `bt_containing_block` | function | `include/box_tree.h:282` | `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y...` |
| `bt_defer_roots` | function | `include/box_tree.h:305` | `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos, const char...` |
| `bt_fixed_pinned` | function | `include/box_tree.h:268` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_in_subtree` | function | `include/box_tree.h:241` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid);` |
| `bt_node` | struct | `include/box_tree.h:67` | `` |
| `bt_oof_anchor` | function | `include/box_tree.h:255` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_oof_root` | function | `include/box_tree.h:256` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_positioned` | struct | `include/box_tree.h:148` | `` |
| `bt_status` | enum | `include/box_tree.h:155` | `` |
| `closed` | function | `include/box_tree.h:34` | `* fails closed (BT_ERR_RANGE) instead of overflowing the stack. */ #define BT_MAX_DEPTH 64u #define BT_MAX_CHILDREN...` |
| `display` | type_alias | `include/box_tree.h:66` | `typedef struct bt_node { bx_display display;` |
| `flow` | function | `include/box_tree.h:203` | `* position is where the box would have started in flow (CSS 2.2 §10.3.7/§10.6.4);` |
| `insets` | function | `include/box_tree.h:272` | `* minus the two insets (px half + per-mille half of cb), an auto/unset inset * counting 0, never below 0. *both (may...` |
| `line` | function | `include/box_tree.h:117` | `* its line (already resolved from align-self / the * container's align-items by the caller). */ /* this node as a...` |
| `node` | function | `include/box_tree.h:164` | `* node (x/y parent-relative, w/h border-box). display:none nodes get a zero rect and * take no space. The caller...` |
| `one` | function | `include/box_tree.h:101` | `* of forcing them all onto one (flex-wrap);` |
| `placed` | function | `include/box_tree.h:217` | `* box counts as placed (legacy behaviour). * bt_resolve_positioning delegates with NULL arrays (legacy behaviour)....` |
| `BROWSER_CLOSED_MAX` | macro | `include/browser.h:185` | `#define BROWSER_CLOSED_MAX` |
| `BROWSER_STATUS_DURATION_MS` | macro | `include/browser.h:25` | `#define BROWSER_STATUS_DURATION_MS` |
| `BROWSER_STATUS_MAX` | macro | `include/browser.h:24` | `#define BROWSER_STATUS_MAX` |
| `BROWSER_URL_MAX` | macro | `include/browser.h:21` | `#define BROWSER_URL_MAX` |
| `FREEDOM_BROWSER_H` | macro | `include/browser.h:2` | `#define FREEDOM_BROWSER_H` |
| `browser_abort_pending` | function | `include/browser.h:108` | `int browser_abort_pending(browser_state *bs);` |
| `browser_can_back` | function | `include/browser.h:126` | `int browser_can_back(const browser_state *bs);` |
| `browser_can_forward` | function | `include/browser.h:127` | `int browser_can_forward(const browser_state *bs);` |
| `browser_closed` | struct | `include/browser.h:186` | `` |
| `browser_closed_pop` | function | `include/browser.h:197` | `int browser_closed_pop(browser_closed *c, char *out, size_t cap);` |
| `browser_commit_pending` | function | `include/browser.h:107` | `void browser_commit_pending(browser_state *bs);` |
| `browser_current_url` | function | `include/browser.h:128` | `const char *browser_current_url(const browser_state *bs);` |
| `browser_doc_index` | function | `include/browser.h:116` | `int browser_doc_index(const browser_state *bs);` |
| `browser_entry_doc` | function | `include/browser.h:112` | `int browser_entry_doc(const browser_state *bs, size_t pos);` |
| `browser_entry_scroll` | function | `include/browser.h:123` | `double browser_entry_scroll(const browser_state *bs);` |
| `browser_free` | function | `include/browser.h:80` | `void browser_free(browser_state *bs);` |
| `browser_has_pending` | function | `include/browser.h:109` | `int browser_has_pending(const browser_state *bs);` |
| `browser_is_exception` | function | `include/browser.h:131` | `int browser_is_exception(const browser_state *bs, const char *host);` |
| `browser_set_entry_scroll` | function | `include/browser.h:122` | `void browser_set_entry_scroll(browser_state *bs, double scroll);` |
| `browser_set_page` | function | `include/browser.h:85` | `* browser_set_page() with the result. */ browser_status browser_navigate(browser_state *bs, const char *url);` |
| `browser_state` | struct | `include/browser.h:27` | `` |
| `browser_status` | enum | `include/browser.h:65` | `` |
| `browser_status_text` | function | `include/browser.h:182` | `const char *browser_status_text(const browser_state *bs, uint64_t now_ms);` |
| `browser_url_bar_delete_selection` | function | `include/browser.h:167` | `int browser_url_bar_delete_selection(browser_state *bs);` |
| `browser_url_bar_selection` | function | `include/browser.h:163` | `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len);` |
| `copied` | function | `include/browser.h:175` | `* copied (truncated to fit) and shown until now_ms reaches the expiry * (now_ms + BROWSER_STATUS_DURATION_MS). A...` |
| `one` | function | `include/browser.h:104` | `* A navigate while pending first aborts the pending one (the new one replaces it);` |
| `state` | function | `include/browser.h:76` | `* state (frees old history and page buffers). */ browser_status browser_init(browser_state *bs);` |
| `FREEDOM_CACHED_FETCH_H` | macro | `include/cached_fetch.h:2` | `#define FREEDOM_CACHED_FETCH_H` |
| `cf_attach_redirect_memory` | function | `include/cached_fetch.h:38` | `void cf_attach_redirect_memory(hc_store *store);` |
| `cf_set_store` | function | `include/cached_fetch.h:30` | `void cf_set_store(hc_store *store);` |
| `cf_store` | function | `include/cached_fetch.h:31` | `hc_store *cf_store(void);` |
| `CHL_BTN` | macro | `include/chrome_layout.h:29` | `#define CHL_BTN` |
| `CHL_BTN_GAP` | macro | `include/chrome_layout.h:30` | `#define CHL_BTN_GAP` |
| `CHL_DRAG_MIN` | macro | `include/chrome_layout.h:28` | `#define CHL_DRAG_MIN` |
| `CHL_DRAG_THRESHOLD` | macro | `include/chrome_layout.h:36` | `#define CHL_DRAG_THRESHOLD` |
| `CHL_FIND_BTN` | macro | `include/chrome_layout.h:118` | `#define CHL_FIND_BTN` |
| `CHL_FIND_COUNT_W` | macro | `include/chrome_layout.h:119` | `#define CHL_FIND_COUNT_W` |
| `CHL_FIND_FIELD_H` | macro | `include/chrome_layout.h:117` | `#define CHL_FIND_FIELD_H` |
| `CHL_FIND_FIELD_W` | macro | `include/chrome_layout.h:116` | `#define CHL_FIND_FIELD_W` |
| `CHL_FIND_H` | macro | `include/chrome_layout.h:115` | `#define CHL_FIND_H` |
| `CHL_ID_W` | macro | `include/chrome_layout.h:32` | `#define CHL_ID_W` |
| `CHL_MORE_W` | macro | `include/chrome_layout.h:35` | `#define CHL_MORE_W` |
| `CHL_NEWTAB_W` | macro | `include/chrome_layout.h:26` | `#define CHL_NEWTAB_W` |
| `CHL_PAD` | macro | `include/chrome_layout.h:19` | `#define CHL_PAD` |
| `CHL_STAR_MIN_URL` | macro | `include/chrome_layout.h:34` | `#define CHL_STAR_MIN_URL` |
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
| `chl_find_part` | enum | `include/chrome_layout.h:121` | `` |
| `chl_findbar` | struct | `include/chrome_layout.h:130` | `` |
| `chl_identity` | enum | `include/chrome_layout.h:143` | `` |
| `chl_identity_label` | function | `include/chrome_layout.h:162` | `const char *chl_identity_label(chl_identity id);` |
| `chl_layout` | struct | `include/chrome_layout.h:63` | `` |
| `chl_move_index` | function | `include/chrome_layout.h:103` | `int chl_move_index(int i, int from, int to);` |
| `chl_part` | enum | `include/chrome_layout.h:42` | `` |
| `chl_rect` | struct | `include/chrome_layout.h:40` | `` |
| `chl_rect_has` | function | `include/chrome_layout.h:91` | `int chl_rect_has(chl_rect r, double x, double y);` |
| `chl_status` | enum | `include/chrome_layout.h:38` | `` |
| `chl_tab_close_rect` | function | `include/chrome_layout.h:88` | `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r);` |
| `chl_tab_drop_index` | function | `include/chrome_layout.h:99` | `int chl_tab_drop_index(const chl_layout *l, double x);` |
| `chl_tab_fallback_title` | function | `include/chrome_layout.h:111` | `void chl_tab_fallback_title(const char *url, char *out, size_t cap);` |
| `chl_tab_for_digit` | function | `include/chrome_layout.h:106` | `int chl_tab_for_digit(int digit, int tab_count);` |
| `chl_tab_rect` | function | `include/chrome_layout.h:87` | `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r);` |
| `close` | type_alias | `include/chrome_layout.h:129` | `typedef struct chl_findbar { chl_rect bar, field, prev, next, count, close;` |
| `h` | type_alias | `include/chrome_layout.h:39` | `typedef struct chl_rect { double x, y, w, h;` |
| `width` | type_alias | `include/chrome_layout.h:62` | `typedef struct chl_layout { double width;` |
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
| `CSS_BORDER_SPACING_MAX` | macro | `include/css.h:473` | `#define CSS_BORDER_SPACING_MAX` |
| `CSS_BORDER_W_MAX` | macro | `include/css.h:472` | `#define CSS_BORDER_W_MAX` |
| `CSS_BSHADOW_LAYERS` | macro | `include/css.h:481` | `#define CSS_BSHADOW_LAYERS` |
| `CSS_COLUMN_COUNT_MAX` | macro | `include/css.h:540` | `#define CSS_COLUMN_COUNT_MAX` |
| `CSS_CONTAIN_LAYOUT` | macro | `include/css.h:375` | `#define CSS_CONTAIN_LAYOUT` |
| `CSS_CONTAIN_PAINT` | macro | `include/css.h:377` | `#define CSS_CONTAIN_PAINT` |
| `CSS_CONTAIN_SIZE` | macro | `include/css.h:374` | `#define CSS_CONTAIN_SIZE` |
| `CSS_CONTAIN_STYLE` | macro | `include/css.h:376` | `#define CSS_CONTAIN_STYLE` |
| `CSS_DECO_LINE_THROUGH` | macro | `include/css.h:129` | `#define CSS_DECO_LINE_THROUGH` |
| `CSS_DECO_OVERLINE` | macro | `include/css.h:130` | `#define CSS_DECO_OVERLINE` |
| `CSS_DECO_UNDERLINE` | macro | `include/css.h:128` | `#define CSS_DECO_UNDERLINE` |
| `CSS_DISP_INLINE_OUTER` | macro | `include/css.h:82` | `#define CSS_DISP_INLINE_OUTER` |
| `CSS_DISP_INNER_MASK` | macro | `include/css.h:83` | `#define CSS_DISP_INNER_MASK` |
| `CSS_DROP_PROP_MAX` | macro | `include/css.h:1106` | `#define CSS_DROP_PROP_MAX` |
| `CSS_DROP_VAL_MAX` | macro | `include/css.h:1107` | `#define CSS_DROP_VAL_MAX` |
| `CSS_EM_MILLI_MAX` | macro | `include/css.h:530` | `#define CSS_EM_MILLI_MAX` |
| `CSS_FLEX_FACTOR_MAX` | macro | `include/css.h:474` | `#define CSS_FLEX_FACTOR_MAX` |
| `CSS_FONT_LIST_MAX` | macro | `include/css.h:115` | `#define CSS_FONT_LIST_MAX` |
| `CSS_FONT_SIZE_MAX` | macro | `include/css.h:536` | `#define CSS_FONT_SIZE_MAX` |
| `CSS_GAP_MAX` | macro | `include/css.h:96` | `#define CSS_GAP_MAX` |
| `CSS_GRAD_STOPS_MAX` | macro | `include/css.h:105` | `#define CSS_GRAD_STOPS_MAX` |
| `CSS_GRID_AREAS_MAX` | macro | `include/css.h:104` | `#define CSS_GRID_AREAS_MAX` |
| `CSS_GRID_COLS_MAX` | macro | `include/css.h:97` | `#define CSS_GRID_COLS_MAX` |
| `CSS_GRID_SPAN_MAX` | macro | `include/css.h:475` | `#define CSS_GRID_SPAN_MAX` |
| `CSS_GRID_TRACKS_MAX` | macro | `include/css.h:98` | `#define CSS_GRID_TRACKS_MAX` |
| `CSS_LEN_AUTO` | macro | `include/css.h:488` | `#define CSS_LEN_AUTO` |
| `CSS_LEN_END` | macro | `include/css.h:489` | `#define CSS_LEN_END` |
| `CSS_LEN_FIT_CONTENT` | macro | `include/css.h:498` | `#define CSS_LEN_FIT_CONTENT` |
| `CSS_LEN_IS_INTRINSIC` | macro | `include/css.h:501` | `#define CSS_LEN_IS_INTRINSIC(v)` |
| `CSS_LEN_MAX` | macro | `include/css.h:486` | `#define CSS_LEN_MAX` |
| `CSS_LEN_MAX_CONTENT` | macro | `include/css.h:497` | `#define CSS_LEN_MAX_CONTENT` |
| `CSS_LEN_MIN_CONTENT` | macro | `include/css.h:496` | `#define CSS_LEN_MIN_CONTENT` |
| `CSS_LEN_UNSET` | macro | `include/css.h:487` | `#define CSS_LEN_UNSET` |
| `CSS_LINE_ABS_BASE` | macro | `include/css.h:112` | `#define CSS_LINE_ABS_BASE` |
| `CSS_LINE_ABS_MAX_PX` | macro | `include/css.h:113` | `#define CSS_LINE_ABS_MAX_PX` |
| `CSS_LINE_MAX` | macro | `include/css.h:107` | `#define CSS_LINE_MAX` |
| `CSS_LINE_MIN` | macro | `include/css.h:106` | `#define CSS_LINE_MIN` |
| `CSS_MAX_ATTR_SEL` | macro | `include/css.h:599` | `#define CSS_MAX_ATTR_SEL` |
| `CSS_MAX_COMPOUNDS` | macro | `include/css.h:595` | `#define CSS_MAX_COMPOUNDS` |
| `CSS_MAX_KF_STOPS` | macro | `include/css.h:948` | `#define CSS_MAX_KF_STOPS` |
| `CSS_MAX_PSEUDO_SEL` | macro | `include/css.h:603` | `#define CSS_MAX_PSEUDO_SEL` |
| `CSS_MEDIA_DEFAULT_HEIGHT` | macro | `include/css.h:1059` | `#define CSS_MEDIA_DEFAULT_HEIGHT` |
| `CSS_MEDIA_DEFAULT_WIDTH` | macro | `include/css.h:1054` | `#define CSS_MEDIA_DEFAULT_WIDTH` |
| `CSS_NTH_MAX` | macro | `include/css.h:607` | `#define CSS_NTH_MAX` |
| `CSS_OBJPOS_PACK` | macro | `include/css.h:416` | `#define CSS_OBJPOS_PACK(x_pm, y_pm)` |
| `CSS_OBJPOS_X` | macro | `include/css.h:417` | `#define CSS_OBJPOS_X(p)` |
| `CSS_OBJPOS_Y` | macro | `include/css.h:418` | `#define CSS_OBJPOS_Y(p)` |
| `CSS_PCT_MAX` | macro | `include/css.h:524` | `#define CSS_PCT_MAX` |
| `CSS_PSEUDO_AFTER` | macro | `include/css.h:1248` | `#define CSS_PSEUDO_AFTER` |
| `CSS_PSEUDO_BEFORE` | macro | `include/css.h:1247` | `#define CSS_PSEUDO_BEFORE` |
| `CSS_PSEUDO_PLACEHOLDER` | macro | `include/css.h:1249` | `#define CSS_PSEUDO_PLACEHOLDER` |
| `CSS_SHADOW_MAX` | macro | `include/css.h:480` | `#define CSS_SHADOW_MAX` |
| `CSS_SPACING_MAX` | macro | `include/css.h:479` | `#define CSS_SPACING_MAX` |
| `CSS_SVG_PAINT_NONE` | macro | `include/css.h:114` | `#define CSS_SVG_PAINT_NONE` |
| `CSS_URL_MAX` | macro | `include/css.h:116` | `#define CSS_URL_MAX` |
| `FREEDOM_CSS_H` | macro | `include/css.h:2` | `#define FREEDOM_CSS_H` |
| `POINTER` | function | `include/css.h:243` | `* POINTER (shows the hand cursor already used for links) from every other value * (shows the default arrow);` |
| `color` | type_alias | `include/css.h:614` | `typedef struct css_style { int color;` |
| `container` | function | `include/css.h:686` | `* container (Display 3 section 2);` |
| `css_align` | enum | `include/css.h:36` | `` |
| `css_align_kw` | enum | `include/css.h:202` | `` |
| `css_appearance` | enum | `include/css.h:337` | `` |
| `css_attr` | struct | `include/css.h:1155` | `` |
| `css_backface` | enum | `include/css.h:465` | `` |
| `css_bg_attachment` | enum | `include/css.h:366` | `` |
| `css_bg_clip` | enum | `include/css.h:357` | `` |
| `css_bg_origin` | enum | `include/css.h:362` | `` |
| `css_bg_repeat` | enum | `include/css.h:348` | `` |
| `css_bg_size` | enum | `include/css.h:353` | `` |
| `css_border_collapse` | enum | `include/css.h:295` | `` |
| `css_border_style` | enum | `include/css.h:183` | `` |
| `css_box_sizing` | enum | `include/css.h:176` | `` |
| `css_caption_side` | enum | `include/css.h:307` | `` |
| `css_clear` | enum | `include/css.h:221` | `` |
| `css_color_scheme` | enum | `include/css.h:387` | `` |
| `css_column_fill` | enum | `include/css.h:456` | `` |
| `css_column_span` | enum | `include/css.h:461` | `` |
| `css_content_visibility` | enum | `include/css.h:379` | `` |
| `css_cursor` | enum | `include/css.h:248` | `` |
| `css_direction` | enum | `include/css.h:289` | `` |
| `css_display` | enum | `include/css.h:44` | `` |
| `css_drop` | struct | `include/css.h:1114` | `` |
| `css_drop_cause` | enum | `include/css.h:1101` | `` |
| `css_drop_log` | struct | `include/css.h:1126` | `` |
| `css_element` | struct | `include/css.h:1165` | `` |
| `css_empty_cells` | enum | `include/css.h:301` | `` |
| `css_flex_direction` | enum | `include/css.h:190` | `` |
| `css_flex_wrap` | enum | `include/css.h:196` | `` |
| `css_float` | enum | `include/css.h:215` | `` |
| `css_font_face_at` | function | `include/css.h:1289` | `int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap);` |
| `css_font_face_count` | function | `include/css.h:1288` | `size_t css_font_face_count(const css_sheet *sheet);` |
| `css_font_family` | enum | `include/css.h:134` | `` |
| `css_font_kerning` | enum | `include/css.h:424` | `` |
| `css_font_stretch` | enum | `include/css.h:433` | `` |
| `css_font_variant` | enum | `include/css.h:319` | `` |
| `css_forced_color_adjust` | enum | `include/css.h:395` | `` |
| `css_free` | function | `include/css.h:1141` | `void css_free(css_sheet *s);` |
| `css_grid_flow` | enum | `include/css.h:209` | `` |
| `css_hyphens` | enum | `include/css.h:325` | `` |
| `css_image_rendering` | enum | `include/css.h:383` | `` |
| `css_isolation` | enum | `include/css.h:370` | `` |
| `css_justify` | enum | `include/css.h:85` | `` |
| `css_list_pos` | enum | `include/css.h:420` | `` |
| `css_list_style` | enum | `include/css.h:157` | `` |
| `css_media` | struct | `include/css.h:1042` | `` |
| `css_mix_blend` | enum | `include/css.h:400` | `` |
| `css_object_fit` | enum | `include/css.h:408` | `` |
| `css_overflow` | enum | `include/css.h:238` | `` |
| `css_overscroll` | enum | `include/css.h:451` | `` |
| `css_pct_slot` | enum | `include/css.h:542` | `` |
| `css_pointer_events` | enum | `include/css.h:343` | `` |
| `css_position` | enum | `include/css.h:169` | `` |
| `css_print_color_adjust` | enum | `include/css.h:391` | `` |
| `css_resize` | enum | `include/css.h:439` | `` |
| `css_resolve_anim_keyframes` | function | `include/css.h:1297` | `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);` |
| `css_scroll_behavior` | enum | `include/css.h:443` | `` |
| `css_sel` | struct | `include/css.h:1040` | `` |
| `css_sheet` | type_alias | `include/css.h:1034` | `typedef struct css_sheet css_sheet;` |
| `css_sheet_uses_containers` | function | `include/css.h:1074` | `int css_sheet_uses_containers(const css_sheet *sheet);` |
| `css_sheet_uses_counters` | function | `include/css.h:1070` | `int css_sheet_uses_counters(const css_sheet *sheet);` |
| `css_status` | enum | `include/css.h:30` | `` |
| `css_style` | struct | `include/css.h:614` | `` |
| `css_table_layout` | enum | `include/css.h:313` | `` |
| `css_text_decoration_style` | enum | `include/css.h:282` | `` |
| `css_text_overflow` | enum | `include/css.h:261` | `` |
| `css_text_rendering` | enum | `include/css.h:428` | `` |
| `css_text_transform` | enum | `include/css.h:140` | `` |
| `css_touch_action` | enum | `include/css.h:447` | `` |
| `css_ua_heading_em` | function | `include/css.h:1273` | `double css_ua_heading_em(int level);` |
| `css_user_select` | enum | `include/css.h:331` | `` |
| `css_valign` | enum | `include/css.h:145` | `` |
| `css_visibility` | enum | `include/css.h:229` | `` |
| `css_white_space` | enum | `include/css.h:151` | `` |
| `css_word_break` | enum | `include/css.h:275` | `` |
| `cvr_table` | struct | `include/css.h:1237` | `` |
| `declared` | function | `include/css.h:913` | `* function was not declared (identity: 0 offset / 100% scale / 0deg). * Percentage translate arguments are not...` |
| `element` | function | `include/css.h:918` | `* so two different rules matching the same element (e.g. one setting * translate, a more specific one setting...` |
| `family` | function | `include/css.h:734` | `* LOCAL family (spec/text_shape.md section 7);` |
| `inherited_px` | function | `include/css.h:1261` | `* whose PARENT computes to inherited_px (<= 0 = unknown -> the CSS initial). * * Exported because the caller that...` |
| `name` | function | `include/css.h:1278` | `* name (NULL = not a heading). */ double css_computed_font_size_for_tag(const css_style *o, double inherited_px...` |
| `order` | function | `include/css.h:1144` | `* cascade order (specificity, then document order), then the element's own * inline_style (which wins)....` |
| `palette` | function | `include/css.h:1091` | `* so an inactive theme * palette (a dark palette in a light render) can never clobber the active one. *...` |
| `prefers_dark` | type_alias | `include/css.h:1041` | `typedef struct css_media { int prefers_dark;` |
| `prop` | type_alias | `include/css.h:1114` | `typedef struct css_drop { char prop[CSS_DROP_PROP_MAX];` |
| `scaleY` | function | `include/css.h:909` | `* scaleY() as a PERCENT of identity (100 = scale(1), matching font_scale's * convention);` |
| `slots` | function | `include/css.h:925` | `* parse time into ALL seven slots (singular matrices fail closed);` |
| `translate` | function | `include/css.h:908` | `* translate()/translateX()/translateY();` |
| `verbatim` | function | `include/css.h:100` | `* the quoted row strings verbatim (flex_layout parses them);` |
| `CAR_INLINE_SPEC` | macro | `include/css_atrule.h:18` | `#define CAR_INLINE_SPEC` |
| `CAR_LAYER_NAME_MAX` | macro | `include/css_atrule.h:17` | `#define CAR_LAYER_NAME_MAX` |
| `CAR_MAX_DEPTH` | macro | `include/css_atrule.h:15` | `#define CAR_MAX_DEPTH` |
| `CAR_MAX_LAYERS` | macro | `include/css_atrule.h:16` | `#define CAR_MAX_LAYERS` |
| `FREEDOM_CSS_ATRULE_H` | macro | `include/css_atrule.h:2` | `#define FREEDOM_CSS_ATRULE_H` |
| `car_effective_spec` | function | `include/css_atrule.h:44` | `int car_effective_spec(int spec, int layer, int important);` |
| `car_layer_rank` | function | `include/css_atrule.h:40` | `int car_layer_rank(car_layers *L, const char *name, size_t len);` |
| `car_layers` | struct | `include/css_atrule.h:31` | `` |
| `car_ops` | struct | `include/css_atrule.h:22` | `` |
| `car_supports` | function | `include/css_atrule.h:29` | `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops);` |
| `CB_AUTO_REJECT` | macro | `include/css_box.h:10` | `#define CB_AUTO_REJECT` |
| `CB_AUTO_RESET` | macro | `include/css_box.h:12` | `#define CB_AUTO_RESET` |
| `CB_AUTO_RESET_NONE` | macro | `include/css_box.h:13` | `#define CB_AUTO_RESET_NONE` |
| `CB_AUTO_VALUE` | macro | `include/css_box.h:11` | `#define CB_AUTO_VALUE` |
| `FREEDOM_CSS_BOX_H` | macro | `include/css_box.h:2` | `#define FREEDOM_CSS_BOX_H` |
| `block` | function | `include/css_box.h:19` | `* For contexts with no element and no containing block (media query values). */ int cb_math_length_px(const char *v...` |
| `cb_emit_len` | function | `include/css_box.h:22` | `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);` |
| `cb_expand_box2` | function | `include/css_box.h:26` | `int cb_expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int...` |
| `cb_expand_box4` | function | `include/css_box.h:24` | `int cb_expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);` |
| `cb_expand_grid_template_cols` | function | `include/css_box.h:48` | `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap);` |
| `cb_interp_align` | function | `include/css_box.h:38` | `int cb_interp_align(const char *v);` |
| `cb_interp_display` | function | `include/css_box.h:44` | `int cb_interp_display(const char *v);` |
| `cb_interp_fontsize_ex` | function | `include/css_box.h:39` | `int cb_interp_fontsize_ex(const char *v, int *abs_out);` |
| `cb_interp_gap` | function | `include/css_box.h:45` | `int cb_interp_gap(const char *v);` |
| `cb_interp_gridcols` | function | `include/css_box.h:47` | `int cb_interp_gridcols(const char *v);` |
| `cb_interp_justify` | function | `include/css_box.h:46` | `int cb_interp_justify(const char *v);` |
| `cb_interp_len` | function | `include/css_box.h:21` | `int cb_interp_len(const char *v, int allow_auto, int *out);` |
| `cb_interp_lineheight` | function | `include/css_box.h:40` | `int cb_interp_lineheight(const char *v);` |
| `cb_interp_lp` | function | `include/css_box.h:28` | `int cb_interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);` |
| `cb_interp_style` | function | `include/css_box.h:42` | `int cb_interp_style(const char *v);` |
| `cb_interp_textdeco` | function | `include/css_box.h:43` | `int cb_interp_textdeco(const char *v);` |
| `cb_interp_weight` | function | `include/css_box.h:41` | `int cb_interp_weight(const char *v);` |
| `cb_length_px` | function | `include/css_box.h:15` | `int cb_length_px(const char *v, double *px);` |
| `cb_lp_can_be_nonneg` | function | `include/css_box.h:36` | `int cb_lp_can_be_nonneg(int px_val, int pct_pm);` |
| `cb_next_ws_token` | function | `include/css_box.h:37` | `int cb_next_ws_token(const char **p, char *tok, size_t cap);` |
| `cb_value_em_milli` | function | `include/css_box.h:30` | `int cb_value_em_milli(const char *v);` |
| `rectangle` | function | `include/css_box.h:32` | `* rectangle (top, right, bottom, left): px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for...` |
| `strings` | function | `include/css_box.h:50` | `* Quoted area strings (the grid-template shorthand's row half) are skipped. */ int...` |
| `CCH_CHAIN_MAX` | macro | `include/css_chain.h:26` | `#define CCH_CHAIN_MAX` |
| `CCH_NTH_MAX` | macro | `include/css_chain.h:28` | `#define CCH_NTH_MAX` |
| `CCH_SIB_MAX` | macro | `include/css_chain.h:27` | `#define CCH_SIB_MAX` |
| `COMPARED` | function | `include/css_chain.h:94` | `* pointer is only ever COMPARED (a detached element is never freed while the document * lives). Returns 1 when the...` |
| `FREEDOM_CSS_CHAIN_H` | macro | `include/css_chain.h:2` | `#define FREEDOM_CSS_CHAIN_H` |
| `box` | function | `include/css_chain.h:99` | `* generated box (css_resolve_pseudo) against the same element context. * font_size is el's own COMPUTED font-size...` |
| `cch_element_matches` | function | `include/css_chain.h:82` | `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel);` |
| `cch_path` | type_alias | `include/css_chain.h:69` | `typedef struct cch_path cch_path;` |
| `cch_path_free` | function | `include/css_chain.h:71` | `void cch_path_free(cch_path *pa);` |
| `cch_path_new` | function | `include/css_chain.h:70` | `cch_path *cch_path_new(void);` |
| `cvr_chain` | struct | `include/css_chain.h:51` | `` |
| `cvr_table` | struct | `include/css_chain.h:52` | `` |
| `lacks` | function | `include/css_chain.h:86` | `* the element lacks (csel's subj_req) is rejected before the ancestor chain is built: on a * query that scans a...` |
| `CC_COLOR_CURRENT` | macro | `include/css_color.h:59` | `#define CC_COLOR_CURRENT` |
| `CC_COLOR_TRANSPARENT` | macro | `include/css_color.h:60` | `#define CC_COLOR_TRANSPARENT` |
| `FREEDOM_CSS_COLOR_H` | macro | `include/css_color.h:2` | `#define FREEDOM_CSS_COLOR_H` |
| `b` | type_alias | `include/css_color.h:26` | `typedef struct cc_rgb { unsigned char r, g, b;` |
| `cc_pack` | function | `include/css_color.h:49` | `int cc_pack(cc_rgb c);` |
| `cc_rgb` | struct | `include/css_color.h:27` | `` |
| `cc_status` | enum | `include/css_color.h:31` | `` |
| `CCM_VALUE_MAX` | macro | `include/css_computed.h:17` | `#define CCM_VALUE_MAX` |
| `FREEDOM_CSS_COMPUTED_H` | macro | `include/css_computed.h:2` | `#define FREEDOM_CSS_COMPUTED_H` |
| `ccm_get` | function | `include/css_computed.h:29` | `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap);` |
| `ccm_input` | struct | `include/css_computed.h:19` | `` |
| `ccm_property_count` | function | `include/css_computed.h:32` | `size_t ccm_property_count(void);` |
| `ccm_property_name` | function | `include/css_computed.h:33` | `const char *ccm_property_name(size_t i);` |
| `CNT_MAX_DECL` | macro | `include/css_counter.h:17` | `#define CNT_MAX_DECL` |
| `CNT_MAX_INSTANCES` | macro | `include/css_counter.h:18` | `#define CNT_MAX_INSTANCES` |
| `CNT_NAME_MAX` | macro | `include/css_counter.h:19` | `#define CNT_NAME_MAX` |
| `FREEDOM_CSS_COUNTER_H` | macro | `include/css_counter.h:9` | `#define FREEDOM_CSS_COUNTER_H` |
| `cnt_decl` | struct | `include/css_counter.h:21` | `` |
| `cnt_format` | function | `include/css_counter.h:49` | `size_t cnt_format(int style, long value, char *out, size_t cap);` |
| `cnt_hash` | function | `include/css_counter.h:34` | `unsigned cnt_hash(const char *name, size_t len);` |
| `cnt_increment` | function | `include/css_counter.h:59` | `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_is_marker` | function | `include/css_counter.h:45` | `int cnt_is_marker(const char *s);` |
| `cnt_leave` | function | `include/css_counter.h:63` | `void cnt_leave(cnt_state *s, int depth);` |
| `cnt_parse_content` | function | `include/css_counter.h:44` | `int cnt_parse_content(const char *val, char *out, size_t cap);` |
| `cnt_reset` | function | `include/css_counter.h:58` | `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_resolve` | function | `include/css_counter.h:70` | `size_t cnt_resolve(const cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx, char *out, size_t cap);` |
| `cnt_set` | function | `include/css_counter.h:60` | `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_state` | type_alias | `include/css_counter.h:50` | `typedef struct cnt_state cnt_state;` |
| `cnt_state_free` | function | `include/css_counter.h:53` | `void cnt_state_free(cnt_state *s);` |
| `cnt_state_new` | function | `include/css_counter.h:52` | `cnt_state *cnt_state_new(void);` |
| `cnt_style` | enum | `include/css_counter.h:26` | `` |
| `name` | type_alias | `include/css_counter.h:20` | `typedef struct cnt_decl { unsigned name;` |
| `written` | function | `include/css_counter.h:37` | `* written (0 for `none`) or -1 when invalid. `dflt` is the value of an entry with no * integer: 0 for reset, 1 for...` |
| `CSS_INLINE_BG_URLS` | macro | `include/css_decl.h:28` | `#define CSS_INLINE_BG_URLS` |
| `CSS_MAX_BG_URLS` | macro | `include/css_decl.h:22` | `#define CSS_MAX_BG_URLS` |
| `CSS_MAX_CONTENT_URLS` | macro | `include/css_decl.h:23` | `#define CSS_MAX_CONTENT_URLS` |
| `CSS_MAX_KEYFRAMES` | macro | `include/css_decl.h:25` | `#define CSS_MAX_KEYFRAMES` |
| `CSS_MAX_KEYFRAME_DECLS` | macro | `include/css_decl.h:27` | `#define CSS_MAX_KEYFRAME_DECLS` |
| `CSS_MAX_KEYFRAME_STOPS` | macro | `include/css_decl.h:26` | `#define CSS_MAX_KEYFRAME_STOPS` |
| `CSS_POOL_HEADROOM` | macro | `include/css_decl.h:21` | `#define CSS_POOL_HEADROOM` |
| `CSS_POOL_INIT` | macro | `include/css_decl.h:20` | `#define CSS_POOL_INIT` |
| `CSS_WIDE_PROBE_DECLS` | macro | `include/css_decl.h:35` | `#define CSS_WIDE_PROBE_DECLS` |
| `FREEDOM_CSS_DECL_H` | macro | `include/css_decl.h:2` | `#define FREEDOM_CSS_DECL_H` |
| `contiguous` | function | `include/css_decl.h:65` | `* contiguous (dx,dy,color) so expand_shadow writes them as a group. */ P_FONTFAMILY, P_TEXTTRANSFORM...` |
| `css_decl` | struct | `include/css_decl.h:249` | `` |
| `order` | function | `include/css_decl.h:50` | `* The four margin slots are contiguous in CSS shorthand order (top,right,bottom, * left);` |
| `part` | function | `include/css_decl.h:220` | `* each P_CLIP_* edge adds to its px part (the other half of a <length-percentage>). */ P_CLIP_TOP_PM...` |
| `prop` | type_alias | `include/css_decl.h:248` | `typedef struct css_decl { int prop;` |
| `CG_LEN_UNSET` | macro | `include/css_gradient.h:22` | `#define CG_LEN_UNSET` |
| `FREEDOM_CSS_GRADIENT_H` | macro | `include/css_gradient.h:2` | `#define FREEDOM_CSS_GRADIENT_H` |
| `cg_expand_background` | function | `include/css_gradient.h:17` | `int cg_expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...` |
| `cg_expand_bg_image` | function | `include/css_gradient.h:15` | `int cg_expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...` |
| `cg_first_url` | function | `include/css_gradient.h:13` | `int cg_first_url(const char *val, char *out, size_t outcap);` |
| `cg_parse_linear` | function | `include/css_gradient.h:55` | `int cg_parse_linear(const char *fn, int *angle, int *colors, int *positions);` |
| `cg_radial` | struct | `include/css_gradient.h:28` | `` |
| `cg_radial_len_px` | function | `include/css_gradient.h:41` | `double cg_radial_len_px(int enc, double dim);` |
| `cg_radial_shape` | enum | `include/css_gradient.h:23` | `` |
| `cg_radial_size` | enum | `include/css_gradient.h:24` | `` |
| `out` | function | `include/css_gradient.h:36` | `* Returns 1 and fills *out (defaults first) when seg is a valid prelude, 0 when seg is not * one (it is a colour...` |
| `shape` | type_alias | `include/css_gradient.h:28` | `typedef struct cg_radial { int shape;` |
| `width` | function | `include/css_gradient.h:21` | `* width (x, rx) or height (y, ry);` |
| `zero` | function | `include/css_gradient.h:45` | `* floored at a hair above zero (the spec paints the last colour for a degenerate size) and * never non-finite. Pure....` |

Next: [SYMBOLS_p4.md](SYMBOLS_p4.md)
