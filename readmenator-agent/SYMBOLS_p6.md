# Symbols (page 6 of 33)
Previous: [SYMBOLS_p5.md](SYMBOLS_p5.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `gui_load` | struct | `gui/bui_window.h:905` | `` |
| `gui_load` | struct | `gui/bui_window.h:967` | `` |
| `gui_net_ctx` | struct | `gui/bui_window.h:882` | `` |
| `gui_sub_prep` | struct | `gui/bui_window.h:861` | `` |
| `l` | type_alias | `gui/bui_window.h:967` | `typedef struct gui_load { pgl_load l;` |
| `landed` | function | `gui/bui_window.h:512` | `* yet when the document landed (spec/anchor.md);` |
| `ln` | type_alias | `gui/bui_window.h:860` | `typedef struct gui_sub_prep { ln_result ln;` |
| `main` | function | `gui/bui_window.h:720` | `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...` |
| `page_live` | struct | `gui/bui_window.h:298` | `` |
| `painter` | function | `gui/bui_window.h:128` | `* truth for the painter (gui/bui_chrome.c) and every pointer hit-test. */ #define UI_TOOLBAR_H CHL_TOOLBAR_H #define...` |
| `pl` | type_alias | `gui/bui_window.h:852` | `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;` |
| `repl_edges` | struct | `gui/bui_window.h:852` | `` |
| `sub_defer_item` | struct | `gui/bui_window.h:560` | `` |
| `tab_ctx` | struct | `gui/bui_window.h:346` | `` |
| `tab_page` | struct | `gui/bui_window.h:820` | `` |
| `ui_bg_image` | struct | `gui/bui_window.h:275` | `` |
| `ui_hot` | type_alias | `gui/bui_window.h:211` | `typedef int ui_hot;` |
| `ui_image` | struct | `gui/bui_window.h:260` | `` |
| `ui_input_state` | struct | `gui/bui_window.h:222` | `` |
| `win_act` | struct | `gui/bui_window.h:692` | `` |
| `write_fd` | type_alias | `gui/bui_window.h:906` | `typedef struct fetch_job { int write_fd;` |
| `_GNU_SOURCE` | macro | `gui/bui_xform.c:7` | `#define _GNU_SOURCE` |
| `box_is_transformed` | function | `gui/bui_xform.c:13` | `int box_is_transformed(const pv_box_def *d)` |
| `box_transform_matrix` | function | `gui/bui_xform.c:41` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,                      ...` |
| `bui_skew_tan` | function | `gui/bui_xform.c:34` | `static double bui_skew_tan(int deg)` |
| `cull_band` | function | `gui/bui_xform.c:195` | `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)` |
| `flow_matrix` | function | `gui/bui_xform.c:168` | `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left,      ...` |
| `flow_span_shown` | function | `gui/bui_xform.c:211` | `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left,  ...` |
| `flow_unproject` | function | `gui/bui_xform.c:269` | `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left,   ...` |
| `frag_matrix` | function | `gui/bui_xform.c:256` | `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f,  ...` |
| `positioned_matrix` | function | `gui/bui_xform.c:223` | `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,      ...` |
| `positioned_unproject` | function | `gui/bui_xform.c:243` | `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,   ...` |
| `_POSIX_C_SOURCE` | macro | `gui/freedom_view.c:10` | `#define _POSIX_C_SOURCE` |
| `main` | function | `gui/freedom_view.c:37` | `int main(int argc, char **argv)` |
| `UI_BTN_LEFT` | macro | `gui/ui_render.c:32` | `#define UI_BTN_LEFT` |
| `UI_BTN_W` | macro | `gui/ui_render.c:31` | `#define UI_BTN_W` |
| `UI_FONT_SIZE` | macro | `gui/ui_render.c:28` | `#define UI_FONT_SIZE` |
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
| `FREEDOM_ABOUT_PAGE_H` | macro | `include/about_page.h:2` | `#define FREEDOM_ABOUT_PAGE_H` |
| `ab_canonical` | function | `include/about_page.h:31` | `const char *ab_canonical(ab_page p);` |
| `ab_page` | enum | `include/about_page.h:14` | `` |
| `ab_query_len` | function | `include/about_page.h:28` | `unsigned long ab_query_len(const char *query);` |
| `ANC_MAX_FRAGMENT` | macro | `include/anchor.h:23` | `#define ANC_MAX_FRAGMENT` |
| `ANC_MAX_HANDLES` | macro | `include/anchor.h:24` | `#define ANC_MAX_HANDLES` |
| `FREEDOM_ANCHOR_H` | macro | `include/anchor.h:2` | `#define FREEDOM_ANCHOR_H` |
| `anc_collect` | function | `include/anchor.h:50` | `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, size_t cap, size_t *nsub);` |
| `anc_kind` | enum | `include/anchor.h:26` | `` |
| `anc_scroll_for` | function | `include/anchor.h:68` | `double anc_scroll_for(double top, double max_scroll);` |
| `anc_target_box` | function | `include/anchor.h:63` | `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub, double *top, double *bottom);` |
| `anc_target_top` | function | `include/anchor.h:57` | `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub, double *top);` |
| `fit` | function | `include/anchor.h:35` | `* result does not fit (out is then "" when cap > 0). */ size_t anc_percent_decode(const char *in, char *out, size_t...` |
| `FP_ACCEPT_LANGUAGE` | macro | `include/anti_fp.h:33` | `#define FP_ACCEPT_LANGUAGE` |
| `FP_ACCEPT_LANGUAGE_HEADER` | macro | `include/anti_fp.h:34` | `#define FP_ACCEPT_LANGUAGE_HEADER` |
| `FP_TIMER_RESOLUTION_MS` | macro | `include/anti_fp.h:22` | `#define FP_TIMER_RESOLUTION_MS` |
| `FP_USER_AGENT` | macro | `include/anti_fp.h:31` | `#define FP_USER_AGENT` |
| `FREEDOM_ANTI_FP_H` | macro | `include/anti_fp.h:2` | `#define FREEDOM_ANTI_FP_H` |
| `domain` | function | `include/anti_fp.h:77` | `* registrable domain (eTLD+1). Same (session_key, domain) => same key (poisoning * is stable within a site);` |
| `fp_accept_language` | function | `include/anti_fp.h:44` | `const char *fp_accept_language(void);` |
| `fp_accept_language_header` | function | `include/anti_fp.h:45` | `const char *fp_accept_language_header(void);` |
| `fp_app_code_name` | function | `include/anti_fp.h:57` | `const char *fp_app_code_name(void);` |
| `fp_app_name` | function | `include/anti_fp.h:59` | `const char *fp_app_name(void);` |
| `fp_bucket_screen` | function | `include/anti_fp.h:69` | `void fp_bucket_screen(int w, int h, int *out_w, int *out_h);` |
| `fp_build_id` | function | `include/anti_fp.h:62` | `const char *fp_build_id(void);` |
| `fp_coarsen_time_ms` | function | `include/anti_fp.h:39` | `uint64_t fp_coarsen_time_ms(uint64_t raw_ms);` |
| `fp_cookie_enabled` | function | `include/anti_fp.h:65` | `int fp_cookie_enabled(void);` |
| `fp_device_memory_gb` | function | `include/anti_fp.h:50` | `int fp_device_memory_gb(void);` |
| `fp_hardware_concurrency` | function | `include/anti_fp.h:49` | `int fp_hardware_concurrency(void);` |
| `fp_max_touch_points` | function | `include/anti_fp.h:63` | `int fp_max_touch_points(void);` |
| `fp_on_line` | function | `include/anti_fp.h:64` | `int fp_on_line(void);` |
| `fp_origin_key` | function | `include/anti_fp.h:84` | `uint64_t fp_origin_key(uint64_t session_key, const char *registrable_domain);` |
| `fp_oscpu` | function | `include/anti_fp.h:61` | `const char *fp_oscpu(void);` |
| `fp_perturb` | function | `include/anti_fp.h:74` | `void fp_perturb(uint8_t *buf, size_t len, uint64_t session_key);` |
| `fp_platform` | function | `include/anti_fp.h:47` | `const char *fp_platform(void);` |
| `fp_product` | function | `include/anti_fp.h:58` | `const char *fp_product(void);` |
| `fp_product_sub` | function | `include/anti_fp.h:60` | `const char *fp_product_sub(void);` |
| `fp_timer_resolution_ms` | function | `include/anti_fp.h:38` | `uint64_t fp_timer_resolution_ms(void);` |
| `fp_timezone` | function | `include/anti_fp.h:46` | `const char *fp_timezone(void);` |
| `fp_user_agent` | function | `include/anti_fp.h:43` | `const char *fp_user_agent(void);` |
| `fp_vendor` | function | `include/anti_fp.h:48` | `const char *fp_vendor(void);` |
| `probability` | function | `include/anti_fp.h:79` | `* keys with overwhelming probability (canvas/audio noise is not linkable across * sites, defeating cross-origin...` |
| `properties` | function | `include/anti_fp.h:53` | `* Legacy navigator properties (Hito 30b): normalized Firefox values shared by * js_env and the network layer so JS...` |
| `AM_GAP_Y` | macro | `include/app_menu.h:21` | `#define AM_GAP_Y` |
| `AM_MAX_ROWS` | macro | `include/app_menu.h:24` | `#define AM_MAX_ROWS` |
| `AM_PAD` | macro | `include/app_menu.h:20` | `#define AM_PAD` |
| `AM_PANEL_W` | macro | `include/app_menu.h:15` | `#define AM_PANEL_W` |
| `AM_ROW_H` | macro | `include/app_menu.h:16` | `#define AM_ROW_H` |
| `AM_ROW_MIN_H` | macro | `include/app_menu.h:17` | `#define AM_ROW_MIN_H` |
| `AM_SEP_H` | macro | `include/app_menu.h:19` | `#define AM_SEP_H` |
| `AM_ZOOM_BTN_W` | macro | `include/app_menu.h:22` | `#define AM_ZOOM_BTN_W` |
| `AM_ZOOM_H` | macro | `include/app_menu.h:18` | `#define AM_ZOOM_H` |
| `AM_ZOOM_LABEL_W` | macro | `include/app_menu.h:23` | `#define AM_ZOOM_LABEL_W` |
| `FREEDOM_APP_MENU_H` | macro | `include/app_menu.h:2` | `#define FREEDOM_APP_MENU_H` |
| `action` | type_alias | `include/app_menu.h:50` | `typedef struct am_item { am_action action;` |
| `am_action` | enum | `include/app_menu.h:26` | `` |
| `am_count` | function | `include/app_menu.h:68` | `int am_count(void);` |
| `am_hit` | function | `include/app_menu.h:84` | `int am_hit(const am_layout *l, double x, double y, am_part *part);` |
| `am_item` | struct | `include/app_menu.h:51` | `` |
| `am_item_at` | function | `include/app_menu.h:71` | `const am_item *am_item_at(int row);` |
| `am_layout` | struct | `include/app_menu.h:60` | `` |
| `am_part` | enum | `include/app_menu.h:43` | `` |
| `am_rect` | struct | `include/app_menu.h:58` | `` |
| `am_row_of` | function | `include/app_menu.h:74` | `int am_row_of(am_action a);` |
| `am_step` | function | `include/app_menu.h:88` | `int am_step(int row, int dir);` |
| `h` | type_alias | `include/app_menu.h:57` | `typedef struct am_rect { double x, y, w, h;` |
| `height` | function | `include/app_menu.h:77` | `* bounds the panel height (rows compress down to AM_ROW_MIN_H, never beyond the * panel). Non-finite inputs are...` |
| `panel` | type_alias | `include/app_menu.h:59` | `typedef struct am_layout { am_rect panel;` |
| `AUS_PIPE_HLS` | macro | `include/audio_sink.h:19` | `#define AUS_PIPE_HLS` |
| `AUS_PIPE_LIVE` | macro | `include/audio_sink.h:20` | `#define AUS_PIPE_LIVE` |
| `FREEDOM_AUDIO_SINK_H` | macro | `include/audio_sink.h:2` | `#define FREEDOM_AUDIO_SINK_H` |
| `aus_init` | function | `include/audio_sink.h:31` | `void aus_init(aus_sink *s, int pipe_bytes);` |
| `aus_play` | function | `include/audio_sink.h:33` | `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms);` |
| `aus_sink` | struct | `include/audio_sink.h:22` | `` |
| `aus_stop` | function | `include/audio_sink.h:35` | `void aus_stop(aus_sink *s);` |
| `pid` | type_alias | `include/audio_sink.h:21` | `typedef struct aus_sink { pid_t pid;` |
| `ABSENT` | function | `include/block_flow.h:26` | `* as ABSENT (0) rather than propagated: a poisoned length must not spread into * the geometry of the rest of the...` |
| `FREEDOM_BLOCK_FLOW_H` | macro | `include/block_flow.h:11` | `#define FREEDOM_BLOCK_FLOW_H` |
| `bf_collapse_n` | function | `include/block_flow.h:33` | `* bf_collapse_n((double[])` |
| `bf_margins_adjoin` | function | `include/block_flow.h:43` | `int bf_margins_adjoin(double border_px, double padding_px);` |
| `BCL_MAX_SLOTS` | macro | `include/border_collapse.h:19` | `#define BCL_MAX_SLOTS` |
| `BORDER_COLLAPSE_H` | macro | `include/border_collapse.h:7` | `#define BORDER_COLLAPSE_H` |
| `bcl_cell` | struct | `include/border_collapse.h:27` | `` |
| `bcl_resolve` | function | `include/border_collapse.h:38` | `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_side table[4]);` |
| `bcl_side` | struct | `include/border_collapse.h:21` | `` |
| `BB_MAX_PIXELS` | macro | `include/box_blur.h:12` | `#define BB_MAX_PIXELS` |
| `FREEDOM_BOX_BLUR_H` | macro | `include/box_blur.h:2` | `#define FREEDOM_BOX_BLUR_H` |
| `alpha` | function | `include/box_blur.h:27` | `* no pixel has alpha (nothing to blur), 1 otherwise. Everything outside rect stays 0 after the blur, * so blurring...` |
| `bb_box_sizes` | function | `include/box_blur.h:16` | `int bb_box_sizes(double sigma, int sizes[3]);` |
| `wider` | function | `include/box_blur.h:21` | `* BB_BOX_MAX px or wider (buffer untouched). One scratch copy of w x h bytes. */ int bb_blur_a8(unsigned char *buf...` |
| `FREEDOM_BOX_HIT_H` | macro | `include/box_hit.h:2` | `#define FREEDOM_BOX_HIT_H` |
| `bh_pick_rect` | function | `include/box_hit.h:36` | `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py, const int *parent, size_t nparent);` |
| `bh_rect` | struct | `include/box_hit.h:17` | `` |
| `h` | type_alias | `include/box_hit.h:16` | `typedef struct bh_rect { double x, y, w, h;` |
| `BX_TAG_NAME_MAX` | macro | `include/box_style.h:33` | `#define BX_TAG_NAME_MAX` |
| `BX_TROLE_NONE` | function | `include/box_style.h:144` | `* BX_TROLE_NONE (an unrecognised element joins no table -- fail closed). */ bx_table_role bx_table_role_of(const...` |
| `FREEDOM_BOX_STYLE_H` | macro | `include/box_style.h:2` | `#define FREEDOM_BOX_STYLE_H` |
| `block` | function | `include/box_style.h:227` | `* indefinite containing block (cb_h < 0) the value behaves as auto: -1. * Without a percentage it is px_val...` |
| `box` | function | `include/box_style.h:115` | `* in_list nonzero when the block sits inside a list item: it then takes * the <li> box (zero margin), keeping items...` |
| `bx_background_layer` | function | `include/box_style.h:338` | `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h, double *out_x, double *out_y);` |
| `bx_bg_layer` | struct | `include/box_style.h:328` | `` |
| `bx_border_box_h` | function | `include/box_style.h:221` | `double bx_border_box_h(double declared_h, int border_box, double pad_t, double pad_b, double bord_t, double bord_b);` |
| `bx_border_span` | function | `include/box_style.h:293` | `double bx_border_span(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` |
| `bx_box` | struct | `include/box_style.h:50` | `` |
| `bx_content_cap` | function | `include/box_style.h:282` | `double bx_content_cap(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` |
| `bx_definite_content_h` | function | `include/box_style.h:242` | `double bx_definite_content_h(double h, double min_h, double max_h, int border_box, double v_edges);` |
| `bx_display` | enum | `include/box_style.h:35` | `` |
| `bx_display_name` | function | `include/box_style.h:156` | `const char *bx_display_name(bx_display d);` |
| `bx_edges` | struct | `include/box_style.h:46` | `` |
| `bx_flex_max_clamp` | function | `include/box_style.h:299` | `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box, double pad_bord_h, double margin_h);` |
| `bx_flex_min_clamp` | function | `include/box_style.h:305` | `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box, double pad_bord_h, double margin_h);` |
| `bx_hplace` | struct | `include/box_style.h:63` | `` |
| `bx_line_height_px` | function | `include/box_style.h:240` | `double bx_line_height_px(int line_scale, double font_px);` |
| `bx_lp_px` | function | `include/box_style.h:268` | `double bx_lp_px(int px_val, int pct_pm, double basis);` |
| `bx_rel_shift` | function | `include/box_style.h:274` | `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis);` |
| `bx_replaced_box` | function | `include/box_style.h:207` | `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den, double avail_w, double *out_w, double *out_h);` |
| `bx_status` | enum | `include/box_style.h:56` | `` |
| `bx_table_role` | enum | `include/box_style.h:127` | `` |
| `bx_ua_tag` | enum | `include/box_style.h:84` | `` |
| `bx_width_cap` | function | `include/box_style.h:183` | `double bx_width_cap(int w_px, int w_pct, double avail_w);` |
| `bx_width_cap2` | function | `include/box_style.h:188` | `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w);` |
| `display` | type_alias | `include/box_style.h:49` | `typedef struct bx_box { bx_display display;` |
| `left` | type_alias | `include/box_style.h:46` | `typedef struct bx_edges { double top, right, bottom, left;` |
| `nat_h` | type_alias | `include/box_style.h:328` | `typedef struct bx_bg_layer { double nat_w, nat_h;` |
| `page` | function | `include/box_style.h:246` | `* instead of letting it extend the page (CSS 2.1 section 10.7 + 11.1.1). That * is the case unless BOTH overflow...` |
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
| `bottom` | function | `include/box_tree.h:243` | `* bottom with auto top still anchors bottom (R8). * `placed` (may be NULL) marks which boxes have an in-flow rect in...` |
| `box_index` | type_alias | `include/box_tree.h:167` | `typedef struct bt_positioned { size_t box_index;` |
| `bt_abs_auto_shift` | function | `include/box_tree.h:223` | `double bt_abs_auto_shift(double avail, double size, int horizontal);` |
| `bt_box_hidden` | function | `include/box_tree.h:268` | `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid);` |
| `bt_containing_block` | function | `include/box_tree.h:315` | `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y...` |
| `bt_defer_roots` | function | `include/box_tree.h:338` | `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos, const char...` |
| `bt_fixed_pinned` | function | `include/box_tree.h:301` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_in_subtree` | function | `include/box_tree.h:274` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid);` |
| `bt_node` | struct | `include/box_tree.h:74` | `` |
| `bt_oof_anchor` | function | `include/box_tree.h:288` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_oof_root` | function | `include/box_tree.h:289` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_position_of` | function | `include/box_tree.h:228` | `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y, const...` |
| `bt_positioned` | struct | `include/box_tree.h:167` | `` |
| `bt_size` | struct | `include/box_tree.h:68` | `` |
| `bt_status` | enum | `include/box_tree.h:174` | `` |
| `closed` | function | `include/box_tree.h:34` | `* fails closed (BT_ERR_RANGE) instead of overflowing the stack. */ #define BT_MAX_DEPTH 64u #define BT_MAX_CHILDREN...` |
| `display` | type_alias | `include/box_tree.h:73` | `typedef struct bt_node { bx_display display;` |
| `flow` | function | `include/box_tree.h:236` | `* position is where the box would have started in flow (CSS 2.2 §10.3.7/§10.6.4);` |
| `insets` | function | `include/box_tree.h:305` | `* minus the two insets (px half + per-mille half of cb), an auto/unset inset * counting 0, never below 0. *both (may...` |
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
| `CHL_ACTIONS_MIN_URL` | macro | `include/chrome_layout.h:38` | `#define CHL_ACTIONS_MIN_URL` |
| `CHL_BTN` | macro | `include/chrome_layout.h:29` | `#define CHL_BTN` |
| `CHL_BTN_GAP` | macro | `include/chrome_layout.h:30` | `#define CHL_BTN_GAP` |
| `CHL_DRAG_MIN` | macro | `include/chrome_layout.h:28` | `#define CHL_DRAG_MIN` |
| `CHL_DRAG_THRESHOLD` | macro | `include/chrome_layout.h:36` | `#define CHL_DRAG_THRESHOLD` |
| `CHL_FIND_BTN` | macro | `include/chrome_layout.h:128` | `#define CHL_FIND_BTN` |
| `CHL_FIND_COUNT_W` | macro | `include/chrome_layout.h:129` | `#define CHL_FIND_COUNT_W` |
| `CHL_FIND_FIELD_H` | macro | `include/chrome_layout.h:127` | `#define CHL_FIND_FIELD_H` |
| `CHL_FIND_FIELD_W` | macro | `include/chrome_layout.h:126` | `#define CHL_FIND_FIELD_W` |
| `CHL_FIND_H` | macro | `include/chrome_layout.h:125` | `#define CHL_FIND_H` |
| `CHL_ID_W` | macro | `include/chrome_layout.h:32` | `#define CHL_ID_W` |
| `CHL_MAX_ACTIONS` | macro | `include/chrome_layout.h:37` | `#define CHL_MAX_ACTIONS` |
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
| `chl_find_part` | enum | `include/chrome_layout.h:131` | `` |
| `chl_findbar` | struct | `include/chrome_layout.h:140` | `` |
| `chl_identity` | enum | `include/chrome_layout.h:153` | `` |
| `chl_identity_label` | function | `include/chrome_layout.h:172` | `const char *chl_identity_label(chl_identity id);` |
| `chl_layout` | struct | `include/chrome_layout.h:66` | `` |
| `chl_move_index` | function | `include/chrome_layout.h:113` | `int chl_move_index(int i, int from, int to);` |
| `chl_part` | enum | `include/chrome_layout.h:44` | `` |
| `chl_rect` | struct | `include/chrome_layout.h:42` | `` |
| `chl_rect_has` | function | `include/chrome_layout.h:101` | `int chl_rect_has(chl_rect r, double x, double y);` |
| `chl_set_actions` | function | `include/chrome_layout.h:94` | `void chl_set_actions(chl_layout *l, int n);` |
| `chl_status` | enum | `include/chrome_layout.h:40` | `` |
| `chl_tab_close_rect` | function | `include/chrome_layout.h:98` | `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r);` |
| `chl_tab_drop_index` | function | `include/chrome_layout.h:109` | `int chl_tab_drop_index(const chl_layout *l, double x);` |
| `chl_tab_fallback_title` | function | `include/chrome_layout.h:121` | `void chl_tab_fallback_title(const char *url, char *out, size_t cap);` |
| `chl_tab_for_digit` | function | `include/chrome_layout.h:116` | `int chl_tab_for_digit(int digit, int tab_count);` |
| `chl_tab_rect` | function | `include/chrome_layout.h:97` | `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r);` |
| `close` | type_alias | `include/chrome_layout.h:139` | `typedef struct chl_findbar { chl_rect bar, field, prev, next, count, close;` |
| `h` | type_alias | `include/chrome_layout.h:41` | `typedef struct chl_rect { double x, y, w, h;` |
| `width` | type_alias | `include/chrome_layout.h:65` | `typedef struct chl_layout { double width;` |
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
| `CSS_BORDER_SPACING_MAX` | macro | `include/css.h:495` | `#define CSS_BORDER_SPACING_MAX` |
| `CSS_BORDER_W_MAX` | macro | `include/css.h:494` | `#define CSS_BORDER_W_MAX` |
| `CSS_BSHADOW_LAYERS` | macro | `include/css.h:507` | `#define CSS_BSHADOW_LAYERS` |
| `CSS_COLUMN_COUNT_MAX` | macro | `include/css.h:586` | `#define CSS_COLUMN_COUNT_MAX` |
| `CSS_CONTAIN_LAYOUT` | macro | `include/css.h:394` | `#define CSS_CONTAIN_LAYOUT` |
| `CSS_CONTAIN_PAINT` | macro | `include/css.h:396` | `#define CSS_CONTAIN_PAINT` |
| `CSS_CONTAIN_SIZE` | macro | `include/css.h:393` | `#define CSS_CONTAIN_SIZE` |
| `CSS_CONTAIN_STYLE` | macro | `include/css.h:395` | `#define CSS_CONTAIN_STYLE` |
| `CSS_DECO_LINE_THROUGH` | macro | `include/css.h:145` | `#define CSS_DECO_LINE_THROUGH` |
| `CSS_DECO_OVERLINE` | macro | `include/css.h:146` | `#define CSS_DECO_OVERLINE` |
| `CSS_DECO_UNDERLINE` | macro | `include/css.h:144` | `#define CSS_DECO_UNDERLINE` |
| `CSS_DISP_INLINE_OUTER` | macro | `include/css.h:82` | `#define CSS_DISP_INLINE_OUTER` |
| `CSS_DISP_INNER_MASK` | macro | `include/css.h:83` | `#define CSS_DISP_INNER_MASK` |
| `CSS_DISP_LEGACY_BOX` | macro | `include/css.h:87` | `#define CSS_DISP_LEGACY_BOX` |
| `CSS_DROP_PROP_MAX` | macro | `include/css.h:1195` | `#define CSS_DROP_PROP_MAX` |
| `CSS_DROP_VAL_MAX` | macro | `include/css.h:1196` | `#define CSS_DROP_VAL_MAX` |
| `CSS_EM_MILLI_MAX` | macro | `include/css.h:569` | `#define CSS_EM_MILLI_MAX` |
| `CSS_FLEX_FACTOR_MAX` | macro | `include/css.h:496` | `#define CSS_FLEX_FACTOR_MAX` |
| `CSS_FONT_LIST_MAX` | macro | `include/css.h:131` | `#define CSS_FONT_LIST_MAX` |
| `CSS_FONT_ONE` | macro | `include/css.h:578` | `#define CSS_FONT_ONE` |
| `CSS_FONT_SCALE_MAX` | macro | `include/css.h:582` | `#define CSS_FONT_SCALE_MAX` |
| `CSS_FONT_SCALE_MIN` | macro | `include/css.h:581` | `#define CSS_FONT_SCALE_MIN` |
| `CSS_FONT_SIZE_MAX` | macro | `include/css.h:575` | `#define CSS_FONT_SIZE_MAX` |
| `CSS_GAP_MAX` | macro | `include/css.h:100` | `#define CSS_GAP_MAX` |
| `CSS_GRAD_STOPS_MAX` | macro | `include/css.h:109` | `#define CSS_GRAD_STOPS_MAX` |
| `CSS_GRID_AREAS_MAX` | macro | `include/css.h:108` | `#define CSS_GRID_AREAS_MAX` |
| `CSS_GRID_COLS_MAX` | macro | `include/css.h:101` | `#define CSS_GRID_COLS_MAX` |
| `CSS_GRID_SPAN_MAX` | macro | `include/css.h:497` | `#define CSS_GRID_SPAN_MAX` |
| `CSS_GRID_TRACKS_MAX` | macro | `include/css.h:102` | `#define CSS_GRID_TRACKS_MAX` |
| `CSS_LEN_AUTO` | macro | `include/css.h:527` | `#define CSS_LEN_AUTO` |
| `CSS_LEN_END` | macro | `include/css.h:528` | `#define CSS_LEN_END` |
| `CSS_LEN_FIT_CONTENT` | macro | `include/css.h:537` | `#define CSS_LEN_FIT_CONTENT` |
| `CSS_LEN_IS_INTRINSIC` | macro | `include/css.h:540` | `#define CSS_LEN_IS_INTRINSIC(v)` |
| `CSS_LEN_MAX` | macro | `include/css.h:512` | `#define CSS_LEN_MAX` |
| `CSS_LEN_MAX_CONTENT` | macro | `include/css.h:536` | `#define CSS_LEN_MAX_CONTENT` |
| `CSS_LEN_MIN_CONTENT` | macro | `include/css.h:535` | `#define CSS_LEN_MIN_CONTENT` |
| `CSS_LEN_UNSET` | macro | `include/css.h:526` | `#define CSS_LEN_UNSET` |
| `CSS_LINE_ABS_BASE` | macro | `include/css.h:117` | `#define CSS_LINE_ABS_BASE` |
| `CSS_LINE_ABS_MAX_PX` | macro | `include/css.h:118` | `#define CSS_LINE_ABS_MAX_PX` |
| `CSS_LINE_MAX` | macro | `include/css.h:112` | `#define CSS_LINE_MAX` |
| `CSS_LINE_MIN` | macro | `include/css.h:110` | `#define CSS_LINE_MIN` |
| `CSS_LINE_NORMAL` | macro | `include/css.h:111` | `#define CSS_LINE_NORMAL` |
| `CSS_MAX_ATTR_SEL` | macro | `include/css.h:645` | `#define CSS_MAX_ATTR_SEL` |
| `CSS_MAX_COMPOUNDS` | macro | `include/css.h:641` | `#define CSS_MAX_COMPOUNDS` |
| `CSS_MAX_KF_STOPS` | macro | `include/css.h:1023` | `#define CSS_MAX_KF_STOPS` |
| `CSS_MAX_PSEUDO_SEL` | macro | `include/css.h:649` | `#define CSS_MAX_PSEUDO_SEL` |
| `CSS_MEDIA_DEFAULT_HEIGHT` | macro | `include/css.h:1145` | `#define CSS_MEDIA_DEFAULT_HEIGHT` |
| `CSS_MEDIA_DEFAULT_WIDTH` | macro | `include/css.h:1140` | `#define CSS_MEDIA_DEFAULT_WIDTH` |
| `CSS_NTH_MAX` | macro | `include/css.h:653` | `#define CSS_NTH_MAX` |
| `CSS_OBJPOS_PACK` | macro | `include/css.h:438` | `#define CSS_OBJPOS_PACK(x_pm, y_pm)` |
| `CSS_OBJPOS_X` | macro | `include/css.h:439` | `#define CSS_OBJPOS_X(p)` |
| `CSS_OBJPOS_Y` | macro | `include/css.h:440` | `#define CSS_OBJPOS_Y(p)` |
| `CSS_PCT_MAX` | macro | `include/css.h:563` | `#define CSS_PCT_MAX` |
| `CSS_PSEUDO_AFTER` | macro | `include/css.h:1357` | `#define CSS_PSEUDO_AFTER` |
| `CSS_PSEUDO_BEFORE` | macro | `include/css.h:1356` | `#define CSS_PSEUDO_BEFORE` |
| `CSS_PSEUDO_PLACEHOLDER` | macro | `include/css.h:1358` | `#define CSS_PSEUDO_PLACEHOLDER` |
| `CSS_SHADOW_MAX` | macro | `include/css.h:506` | `#define CSS_SHADOW_MAX` |
| `CSS_SPACING_MAX` | macro | `include/css.h:501` | `#define CSS_SPACING_MAX` |
| `CSS_SPACING_ONE` | macro | `include/css.h:505` | `#define CSS_SPACING_ONE` |
| `CSS_SVG_PAINT_NONE` | macro | `include/css.h:130` | `#define CSS_SVG_PAINT_NONE` |
| `CSS_TMIN_AUTO` | macro | `include/css.h:521` | `#define CSS_TMIN_AUTO` |
| `CSS_TMIN_CALC` | macro | `include/css.h:524` | `#define CSS_TMIN_CALC` |
| `CSS_TMIN_MAX` | macro | `include/css.h:525` | `#define CSS_TMIN_MAX` |
| `CSS_TMIN_MAX_CONTENT` | macro | `include/css.h:520` | `#define CSS_TMIN_MAX_CONTENT` |
| `CSS_TMIN_MIN_CONTENT` | macro | `include/css.h:519` | `#define CSS_TMIN_MIN_CONTENT` |
| `CSS_TRACK_MAX_CONTENT` | macro | `include/css.h:516` | `#define CSS_TRACK_MAX_CONTENT` |
| `CSS_TRACK_MIN_CONTENT` | macro | `include/css.h:515` | `#define CSS_TRACK_MIN_CONTENT` |
| `CSS_TRACK_PCT` | macro | `include/css.h:517` | `#define CSS_TRACK_PCT` |
| `CSS_TRACK_PCT_MAX` | macro | `include/css.h:518` | `#define CSS_TRACK_PCT_MAX` |
| `CSS_UA_LAYER` | macro | `include/css.h:1230` | `#define CSS_UA_LAYER` |
| `CSS_URL_MAX` | macro | `include/css.h:132` | `#define CSS_URL_MAX` |
| `CSS_USER_ORIGIN_AT` | macro | `include/css.h:1236` | `#define CSS_USER_ORIGIN_AT` |
| `CSS_WEIGHT_BOLD` | macro | `include/css.h:503` | `#define CSS_WEIGHT_BOLD` |
| `CSS_WEIGHT_BOLD_MIN` | macro | `include/css.h:504` | `#define CSS_WEIGHT_BOLD_MIN` |
| `CSS_WEIGHT_NORMAL` | macro | `include/css.h:502` | `#define CSS_WEIGHT_NORMAL` |
| `FREEDOM_CSS_H` | macro | `include/css.h:2` | `#define FREEDOM_CSS_H` |
| `POINTER` | function | `include/css.h:259` | `* POINTER (shows the hand cursor already used for links) from every other value * (shows the default arrow);` |
| `color` | type_alias | `include/css.h:674` | `typedef struct css_style { int color;` |
| `container` | function | `include/css.h:747` | `* container (Display 3 section 2);` |
| `css_align` | enum | `include/css.h:36` | `` |
| `css_align_kw` | enum | `include/css.h:218` | `` |
| `css_appearance` | enum | `include/css.h:356` | `` |
| `css_attr` | struct | `include/css.h:1257` | `` |
| `css_backface` | enum | `include/css.h:487` | `` |
| `css_bg_attachment` | enum | `include/css.h:385` | `` |
| `css_bg_clip` | enum | `include/css.h:376` | `` |
| `css_bg_origin` | enum | `include/css.h:381` | `` |
| `css_bg_repeat` | enum | `include/css.h:367` | `` |
| `css_bg_size` | enum | `include/css.h:372` | `` |
| `css_border_collapse` | enum | `include/css.h:314` | `` |
| `css_border_style` | enum | `include/css.h:199` | `` |
| `css_box_sizing` | enum | `include/css.h:192` | `` |
| `css_caption_side` | enum | `include/css.h:326` | `` |
| `css_clear` | enum | `include/css.h:237` | `` |
| `css_color_scheme` | enum | `include/css.h:406` | `` |
| `css_column_fill` | enum | `include/css.h:478` | `` |
| `css_column_span` | enum | `include/css.h:483` | `` |
| `css_content_visibility` | enum | `include/css.h:398` | `` |
| `css_cursor` | enum | `include/css.h:264` | `` |
| `css_custom_value` | function | `include/css.h:1344` | `int css_custom_value(const css_sheet *sheet, const struct cvr_chain *vars, const char *name, char *out, size_t cap);` |
| `css_direction` | enum | `include/css.h:308` | `` |
| `css_display` | enum | `include/css.h:44` | `` |
| `css_drop` | struct | `include/css.h:1203` | `` |
| `css_drop_cause` | enum | `include/css.h:1190` | `` |
| `css_drop_log` | struct | `include/css.h:1215` | `` |
| `css_element` | struct | `include/css.h:1267` | `` |
| `css_empty_cells` | enum | `include/css.h:320` | `` |
| `css_flex_direction` | enum | `include/css.h:206` | `` |
| `css_flex_wrap` | enum | `include/css.h:212` | `` |
| `css_float` | enum | `include/css.h:231` | `` |
| `css_font_face_at` | function | `include/css.h:1398` | `int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap);` |
| `css_font_face_count` | function | `include/css.h:1397` | `size_t css_font_face_count(const css_sheet *sheet);` |
| `css_font_family` | enum | `include/css.h:150` | `` |
| `css_font_kerning` | enum | `include/css.h:446` | `` |
| `css_font_stretch` | enum | `include/css.h:455` | `` |
| `css_font_variant` | enum | `include/css.h:338` | `` |
| `css_forced_color_adjust` | enum | `include/css.h:417` | `` |
| `css_free` | function | `include/css.h:1243` | `void css_free(css_sheet *s);` |
| `css_grid_flow` | enum | `include/css.h:225` | `` |
| `css_hyphens` | enum | `include/css.h:344` | `` |
| `css_image_rendering` | enum | `include/css.h:402` | `` |
| `css_isolation` | enum | `include/css.h:389` | `` |
| `css_justify` | enum | `include/css.h:89` | `` |

Next: [SYMBOLS_p7.md](SYMBOLS_p7.md)
