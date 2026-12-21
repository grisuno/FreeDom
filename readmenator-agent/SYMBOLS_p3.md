# Symbols (page 3 of 29)
Previous: [SYMBOLS_p2.md](SYMBOLS_p2.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `video_feeder_thread` | function | `gui/bui_media.c:11` | `static void *video_feeder_thread(void *arg);` |
| `video_fetch` | function | `gui/bui_media.c:265` | `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)` |
| `video_fetch_ex` | function | `gui/bui_media.c:250` | `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,           ...` |
| `video_pipeline_up` | function | `gui/bui_media.c:351` | `static int video_pipeline_up(browser_window *w, size_t start_seg)` |
| `video_play` | function | `gui/bui_media.c:275` | `int video_play(browser_window *w, const char *m3u8_url)` |
| `video_position_s` | function | `gui/bui_media.c:398` | `double video_position_s(const browser_window *w)` |
| `video_seek_to` | function | `gui/bui_media.c:390` | `void video_seek_to(browser_window *w, double t)` |
| `video_stop` | function | `gui/bui_media.c:90` | `void video_stop(browser_window *w)` |
| `video_stop` | function | `gui/bui_media.c:420` | `* each segment loop so a video_stop() in the main thread (which sets it to 0  * then calls pthrea...` |
| `video_toggle_pause` | function | `gui/bui_media.c:405` | `void video_toggle_pause(browser_window *w)` |
| `BUI_MENU_CHECK_W` | macro | `gui/bui_menu.c:14` | `#define BUI_MENU_CHECK_W` |
| `BUI_MENU_DIM` | macro | `gui/bui_menu.c:18` | `#define BUI_MENU_DIM` |
| `BUI_MENU_GLYPH` | macro | `gui/bui_menu.c:19` | `#define BUI_MENU_GLYPH` |
| `BUI_MENU_RADIUS` | macro | `gui/bui_menu.c:12` | `#define BUI_MENU_RADIUS` |
| `BUI_MENU_ROW_RADIUS` | macro | `gui/bui_menu.c:13` | `#define BUI_MENU_ROW_RADIUS` |
| `BUI_MENU_SHADOW` | macro | `gui/bui_menu.c:16` | `#define BUI_MENU_SHADOW` |
| `BUI_MENU_SHADOW_A` | macro | `gui/bui_menu.c:17` | `#define BUI_MENU_SHADOW_A` |
| `BUI_MENU_TEXT_PAD` | macro | `gui/bui_menu.c:15` | `#define BUI_MENU_TEXT_PAD` |
| `bui_paint_menu` | function | `gui/bui_menu.c:79` | `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v)` |
| `paint_zoom_row` | function | `gui/bui_menu.c:43` | `static void paint_zoom_row(cairo_t *cr, const ui_theme *th, const bui_menu_view *v, const am_rect...` |
| `text_baseline` | function | `gui/bui_menu.c:31` | `static void text_baseline(cairo_t *cr, const am_rect *r, double *base)` |
| `zoom_button` | function | `gui/bui_menu.c:37` | `static void zoom_button(cairo_t *cr, const ui_theme *th, const am_rect *b, int hot)` |
| `box_edges_x` | function | `gui/bui_minsize.c:5` | `static double box_edges_x(const pv_box_def *d)` |
| `cont_min_content_w` | function | `gui/bui_minsize.c:72` | `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `flex_item_min_main` | function | `gui/bui_minsize.c:128` | `double flex_item_min_main(cairo_t *cr, const browser_window *w,                                  ...` |
| `flow_min_content_w` | function | `gui/bui_minsize.c:31` | `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `item_min_content_w` | function | `gui/bui_minsize.c:102` | `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `run_compressible` | function | `gui/bui_minsize.c:26` | `static int run_compressible(const rd_block *bk)` |
| `sized_box_below` | function | `gui/bui_minsize.c:12` | `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)` |
| `MSE_MIN_GAP_MS` | macro | `gui/bui_mse.c:12` | `#define MSE_MIN_GAP_MS` |
| `MSE_PAINT_SHARE` | macro | `gui/bui_mse.c:11` | `#define MSE_PAINT_SHARE` |
| `_GNU_SOURCE` | macro | `gui/bui_mse.c:5` | `#define _GNU_SOURCE` |
| `mse_answer` | function | `gui/bui_mse.c:14` | `static void mse_answer(void *ctx, const mw_req *q, mw_rep *rep)` |
| `mse_close_frame` | function | `gui/bui_mse.c:27` | `void mse_close_frame(void *engine)` |
| `mse_for_frame` | function | `gui/bui_mse.c:26` | `void *mse_for_frame(tab *t)` |
| `mse_for_tab` | function | `gui/bui_mse.c:19` | `msp_hub *mse_for_tab(tab *t)` |
| `mse_gap` | function | `gui/bui_mse.c:62` | `static uint64_t mse_gap(const browser_window *w)` |
| `mse_release` | function | `gui/bui_mse.c:15` | `static void mse_release(void *ctx)` |
| `mse_step` | function | `gui/bui_mse.c:79` | `void mse_step(browser_window *w)` |
| `mse_timeout` | function | `gui/bui_mse.c:68` | `int mse_timeout(browser_window *w, uint64_t now)` |
| `paint_mse_frame` | function | `gui/bui_mse.c:33` | `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,                     doub...` |
| `video_display_size` | function | `gui/bui_mse.c:97` | `void video_display_size(const browser_window *w, const rd_block *blk, double box_w,              ...` |
| `video_row_rect` | function | `gui/bui_mse.c:119` | `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,        ...` |
| `GET` | function | `gui/bui_nav.c:1032` | `* the network under weaker rules than a GET (Zero Trust). */ void do_submit_post(browser_window *...` |
| `_GNU_SOURCE` | macro | `gui/bui_nav.c:6` | `#define _GNU_SOURCE` |
| `apply_click_result` | function | `gui/bui_nav.c:699` | `int apply_click_result(browser_window *w, tab_page *page)` |
| `apply_history_ops` | function | `gui/bui_nav.c:234` | `void apply_history_ops(browser_window *w, const tab_page *page)` |
| `control_of_node` | function | `gui/bui_nav.c:778` | `static const rd_block *control_of_node(const browser_window *w, int node, int type)` |
| `do_load_as` | function | `gui/bui_nav.c:31` | `void do_load_as(browser_window *w, const char *url, nav_cause why)` |
| `focus_follow_page` | function | `gui/bui_nav.c:683` | `void focus_follow_page(browser_window *w, dom_node_id node)` |
| `follow_link` | function | `gui/bui_nav.c:49` | `static void follow_link(browser_window *w, const char *href)` |
| `form_has_password` | function | `gui/bui_nav.c:786` | `static int form_has_password(const browser_window *w, int node)` |
| `frame_owner_tab` | function | `gui/bui_nav.c:380` | `static int frame_owner_tab(const browser_window *w, uint32_t uid)` |
| `frames_apply` | function | `gui/bui_nav.c:170` | `static void frames_apply(browser_window *w, const tab_page *page)` |
| `frames_drain` | function | `gui/bui_nav.c:156` | `void frames_drain(browser_window *w)` |
| `gui_frame_top_msg` | function | `gui/bui_nav.c:143` | `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` |
| `gui_frame_uid` | function | `gui/bui_nav.c:417` | `static uint32_t gui_frame_uid(void *ctx)` |
| `gui_frame_win` | function | `gui/bui_nav.c:425` | `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` |
| `gui_navigate` | function | `gui/bui_nav.c:305` | `browser_status gui_navigate(browser_window *w, const char *url)` |
| `gui_port_hook` | function | `gui/bui_nav.c:452` | `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` |
| `gui_ws_emit` | function | `gui/bui_nav.c:112` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)` |
| `has_live_popup` | function | `gui/bui_nav.c:620` | `static int has_live_popup(const browser_window *w, uint32_t uid)` |
| `history_step` | function | `gui/bui_nav.c:246` | `void history_step(browser_window *w, int steps)` |
| `input_at_point` | function | `gui/bui_nav.c:1003` | `const rd_block *input_at_point(browser_window *w, double px, double py)` |
| `input_default` | function | `gui/bui_nav.c:814` | `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` |
| `input_post` | function | `gui/bui_nav.c:806` | `void input_post(browser_window *w, iq_item *it)` |
| `input_pump` | function | `gui/bui_nav.c:796` | `void input_pump(browser_window *w)` |
| `key_wait_step` | function | `gui/bui_nav.c:851` | `int key_wait_step(browser_window *w, uint64_t now)` |
| `load` | function | `gui/bui_nav.c:58` | `* without a load (spec/anchor.md);` |
| `more` | function | `gui/bui_nav.c:647` | `* more (a reply, a close);` |
| `on_tab_async` | function | `gui/bui_nav.c:867` | `void on_tab_async(browser_window *w)` |
| `open_link_background` | function | `gui/bui_nav.c:82` | `void open_link_background(browser_window *w, const char *href)` |
| `page_render_caps` | function | `gui/bui_nav.c:313` | `static rdp_caps page_render_caps(const browser_window *w)` |
| `popup_open` | function | `gui/bui_nav.c:352` | `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)` |
| `reference` | function | `gui/bui_nav.c:23` | `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:  * hostile content...` |
| `refresh_fragment_target` | function | `gui/bui_nav.c:288` | `static void refresh_fragment_target(browser_window *w)` |
| `set_page_url` | function | `gui/bui_nav.c:105` | `void set_page_url(browser_window *w, const char *url)` |
| `settle_page` | function | `gui/bui_nav.c:907` | `void settle_page(browser_window *w)` |
| `sf_ws_url_check` | function | `gui/bui_nav.c:204` | `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...` |
| `split3` | function | `gui/bui_nav.c:471` | `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,              ...` |
| `tab_index_of_uid` | function | `gui/bui_nav.c:319` | `int tab_index_of_uid(const browser_window *w, uint32_t uid)` |
| `tab_new_from_page` | function | `gui/bui_nav.c:38` | `static void tab_new_from_page(browser_window *w, const char *url, nav_cause why)` |
| `tab_top_url` | function | `gui/bui_nav.c:329` | `static const char *tab_top_url(const browser_window *w, int idx)` |
| `vcl_layout` | function | `gui/bui_nav.c:925` | `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);` |
| `win_apply_ops` | function | `gui/bui_nav.c:388` | `static void win_apply_ops(browser_window *w, const tab_page *page)` |
| `win_apply_ops_as` | function | `gui/bui_nav.c:502` | `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...` |
| `win_background_ticks` | function | `gui/bui_nav.c:629` | `int win_background_ticks(browser_window *w, uint64_t now)` |
| `win_drain` | function | `gui/bui_nav.c:648` | `void win_drain(browser_window *w)` |
| `win_enqueue` | function | `gui/bui_nav.c:335` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,                    ...` |
| `win_enqueue_msg` | function | `gui/bui_nav.c:486` | `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` |
| `window_url` | function | `gui/bui_nav.c:368` | `static const char *window_url(const browser_window *w, uint32_t uid)` |
| `ws_apply_ops` | function | `gui/bui_nav.c:193` | `void ws_apply_ops(browser_window *w, const tab_page *page)` |
| `OUTER` | function | `gui/bui_oof.c:747` | `* are OUTER (margin) edges (fx_float_rect contract): outx is the border x, * so the right outer edge adds the right...` |
| `_GNU_SOURCE` | macro | `gui/bui_oof.c:6` | `#define _GNU_SOURCE` |
| `anchor` | function | `gui/bui_oof.c:972` | `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...` |
| `band_common_box` | function | `gui/bui_oof.c:174` | `int band_common_box(const rd_doc *doc, size_t start, size_t end)` |
| `band_common_box_ex` | function | `gui/bui_oof.c:149` | `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)` |
| `band_parent_box` | function | `gui/bui_oof.c:142` | `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` |
| `box_path_of` | function | `gui/bui_oof.c:19` | `static int box_path_of(const rd_doc *doc, int block_id, int *out)` |
| `chain` | function | `gui/bui_oof.c:843` | `* chain (the box that left the normal flow at this pen position);` |
| `context` | function | `gui/bui_oof.c:236` | `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...` |
| `first` | function | `gui/bui_oof.c:939` | `* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE...` |
| `flex_container_of` | function | `gui/bui_oof.c:75` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)` |
| `float_leads_with_child` | function | `gui/bui_oof.c:246` | `static int float_leads_with_child(const rd_doc *doc, const rd_block *b)` |
| `flow` | function | `gui/bui_oof.c:658` | `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);` |
| `have` | function | `gui/bui_oof.c:1104` | `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...` |
| `inline` | function | `gui/bui_oof.c:1063` | `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...` |
| `it` | function | `gui/bui_oof.c:677` | `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...` |
| `key` | function | `gui/bui_oof.c:1061` | `* founders splits by key (stories, rail, footer nav each take * their column);` |
| `layout_doc` | function | `gui/bui_oof.c:780` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,                        rc...` |
| `layout_float_band` | function | `gui/bui_oof.c:252` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,                       ...` |
| `line` | function | `gui/bui_oof.c:1180` | `* line (a dash at the top, a stray box after the last word). */ atom_first = (abd != NULL && ((abd->display ==...` |
| `oof_static_note` | function | `gui/bui_oof.c:83` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y)` |
| `oof_static_shift` | function | `gui/bui_oof.c:91` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)` |
| `oof_static_xy` | function | `gui/bui_oof.c:39` | `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,                      ...` |
| `opens_inline_block` | function | `gui/bui_oof.c:130` | `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)` |
| `rc_box_is_open` | function | `gui/bui_oof.c:69` | `int rc_box_is_open(const rc_state *s, int bid)` |
| `row` | function | `gui/bui_oof.c:240` | `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...` |
| `standalone` | function | `gui/bui_oof.c:1126` | `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...` |
| `trim_trailing_oof` | function | `gui/bui_oof.c:117` | `static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont)` |
| `whole` | function | `gui/bui_oof.c:459` | `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...` |
| `yet` | function | `gui/bui_oof.c:765` | `* does not carry yet (WPT flex-abspos-staticpos-*). */ int runs_share_float(const rd_doc *doc, si...` |
| `_GNU_SOURCE` | macro | `gui/bui_paint.c:6` | `#define _GNU_SOURCE` |
| `align_inline_boxes` | function | `gui/bui_paint.c:36` | `void align_inline_boxes(rc_layout *L, double content_w)` |
| `atom_hosts_offset` | function | `gui/bui_paint.c:24` | `static double atom_hosts_offset(const rc_layout *L, int row, double content_w)` |
| `bg` | function | `gui/bui_paint.c:976` | `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);` |
| `box_path` | function | `gui/bui_paint.c:106` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `box_shadow_layers` | function | `gui/bui_paint.c:119` | `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` |
| `bui_grad_color_at` | function | `gui/bui_paint.c:331` | `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,                    ...` |
| `cairo_set_dash` | function | `gui/bui_paint.c:636` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:639` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:731` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:733` | `cairo_set_dash(cr, (double[])` |
| `cr_mask_cache` | function | `gui/bui_paint.c:143` | `static mkc_cache *cr_mask_cache(cairo_t *cr)` |
| `exactly` | function | `gui/bui_paint.c:754` | `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...` |
| `fip_clear_hits` | function | `gui/bui_paint.c:816` | `void fip_clear_hits(browser_window *w)` |
| `fip_collect` | function | `gui/bui_paint.c:833` | `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,      ...` |
| `fip_hit_cmp` | function | `gui/bui_paint.c:827` | `static int fip_hit_cmp(const void *a, const void *b)` |
| `fip_lower` | function | `gui/bui_paint.c:784` | `static size_t fip_lower(const browser_window *w, uintptr_t addr)` |
| `fip_paint_frag` | function | `gui/bui_paint.c:795` | `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,               ...` |
| `fip_reveal` | function | `gui/bui_paint.c:905` | `void fip_reveal(browser_window *w, double content_h)` |
| `fip_sync` | function | `gui/bui_paint.c:855` | `void fip_sync(browser_window *w, const rc_layout *L)` |
| `grad_stop` | function | `gui/bui_paint.c:316` | `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` |
| `layer` | function | `gui/bui_paint.c:600` | `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...` |
| `ov_box_clips` | function | `gui/bui_paint.c:1134` | `int ov_box_clips(const pv_box_def *d)` |
| `paint_bg_layer` | function | `gui/bui_paint.c:395` | `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,                ...` |
| `paint_box_decoration` | function | `gui/bui_paint.c:529` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,                   ...` |
| `paint_box_shadow_layer` | function | `gui/bui_paint.c:221` | `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,          ...` |
| `paint_content_row` | function | `gui/bui_paint.c:915` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,                       ...` |
| `paint_content_row_ex` | function | `gui/bui_paint.c:921` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,                    ...` |
| `paint_deco_line` | function | `gui/bui_paint.c:697` | `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,                        ...` |
| `paint_gradient_fill` | function | `gui/bui_paint.c:441` | `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,               ...` |
| `paint_gradient_tiled` | function | `gui/bui_paint.c:488` | `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,              ...` |
| `paint_inline_replaced` | function | `gui/bui_paint.c:743` | `static void paint_inline_replaced(cairo_t *cr, browser_window *w,                                ...` |
| `rect` | function | `gui/bui_paint.c:285` | `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...` |
| `row_align_offset` | function | `gui/bui_paint.c:17` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` |
| `shadow_mask_surface` | function | `gui/bui_paint.c:181` | `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` |
| `snap_to_device` | function | `gui/bui_paint.c:517` | `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)` |
| `spaced` | function | `gui/bui_paint.c:362` | `* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...` |
| `text` | function | `gui/bui_paint.c:289` | `* fill and gradient text (2026-07-19). */ cairo_pattern_t *bui_linear_grad(double x, double y, do...` |
| `upstream` | function | `gui/bui_paint.c:78` | `* upstream (see spec/css.md). */ void box_path4(cairo_t *cr, double x, double y, double w, double...` |
| `_GNU_SOURCE` | macro | `gui/bui_popup.c:7` | `#define _GNU_SOURCE` |
| `action_ext` | function | `gui/bui_popup.c:31` | `static size_t action_ext(const browser_window *w, int k)` |
| `ext_action_count` | function | `gui/bui_popup.c:41` | `int ext_action_count(const browser_window *w)` |
| `ext_action_name` | function | `gui/bui_popup.c:47` | `const char *ext_action_name(const browser_window *w, int k)` |
| `ext_panel` | struct | `gui/bui_popup.c:15` | `` |
| `ext_panel_action` | function | `gui/bui_popup.c:52` | `int ext_panel_action(const browser_window *w)` |
| `ext_panel_close` | function | `gui/bui_popup.c:121` | `void ext_panel_close(browser_window *w)` |
| `ext_panel_event` | function | `gui/bui_popup.c:188` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)` |
| `ext_panel_open` | function | `gui/bui_popup.c:134` | `void ext_panel_open(browser_window *w, int action)` |
| `ext_panel_owns` | function | `gui/bui_popup.c:184` | `int ext_panel_owns(const browser_window *w, uint32_t uid)` |
| `ext_panel_paint` | function | `gui/bui_popup.c:239` | `void ext_panel_paint(cairo_t *cr, browser_window *w)` |
| `ext_panel_press` | function | `gui/bui_popup.c:216` | `int ext_panel_press(browser_window *w, double px, double py)` |
| `ext_panel_step` | function | `gui/bui_popup.c:203` | `void ext_panel_step(browser_window *w)` |
| `ext_panel_timeout` | function | `gui/bui_popup.c:197` | `int ext_panel_timeout(const browser_window *w, uint64_t now)` |
| `painted_width` | function | `gui/bui_popup.c:71` | `static int painted_width(cairo_surface_t *s)` |
| `panel_apply` | function | `gui/bui_popup.c:106` | `static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg)` |
| `panel_rect` | function | `gui/bui_popup.c:57` | `static void panel_rect(const browser_window *w, const struct ext_panel *p,                       ...` |
| `panel_repaint` | function | `gui/bui_popup.c:91` | `static void panel_repaint(browser_window *w, struct ext_panel *p)` |
| `_GNU_SOURCE` | macro | `gui/bui_replaced.c:8` | `#define _GNU_SOURCE` |
| `paint_svg_at` | function | `gui/bui_replaced.c:143` | `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,                          doub...` |
| `paint_svg_box` | function | `gui/bui_replaced.c:170` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,                          ...` |
| `repl_ascent` | function | `gui/bui_replaced.c:100` | `double repl_ascent(const rd_block *b, double h, double font_px)` |
| `repl_avail` | function | `gui/bui_replaced.c:36` | `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...` |
| `repl_edges_x` | function | `gui/bui_replaced.c:48` | `double repl_edges_x(const repl_edges *e)` |
| `repl_edges_y` | function | `gui/bui_replaced.c:52` | `double repl_edges_y(const repl_edges *e)` |
| `repl_fx_begin` | function | `gui/bui_replaced.c:111` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,        ...` |
| `repl_fx_end` | function | `gui/bui_replaced.c:134` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)` |
| `replaced_current_color` | function | `gui/bui_replaced.c:161` | `static int replaced_current_color(const browser_window *w, const rd_block *blk)` |
| `replaced_edges` | function | `gui/bui_replaced.c:12` | `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)` |
| `SET_CARET_W` | macro | `gui/bui_settings.c:19` | `#define SET_CARET_W` |
| `SET_CTL_R` | macro | `gui/bui_settings.c:17` | `#define SET_CTL_R` |
| `SET_DIM` | macro | `gui/bui_settings.c:18` | `#define SET_DIM` |
| `SET_FIELD_PAD` | macro | `gui/bui_settings.c:20` | `#define SET_FIELD_PAD` |
| `SET_NOTE_MAX` | macro | `gui/bui_settings.c:21` | `#define SET_NOTE_MAX` |
| `SET_PI` | macro | `gui/bui_settings.c:22` | `#define SET_PI` |
| `SET_RADIUS` | macro | `gui/bui_settings.c:16` | `#define SET_RADIUS` |
| `_GNU_SOURCE` | macro | `gui/bui_settings.c:8` | `#define _GNU_SOURCE` |
| `activate` | function | `gui/bui_settings.c:402` | `static void activate(browser_window *w, stp_act act, int arg)` |
| `add_typed_host` | function | `gui/bui_settings.c:324` | `static void add_typed_host(browser_window *w)` |
| `advance` | function | `gui/bui_settings.c:64` | `static double advance(cairo_t *cr, const char *s, size_t n)` |
| `bit` | function | `gui/bui_settings.c:180` | `static unsigned bit(stp_opt o, int on)` |
| `by_name` | function | `gui/bui_settings.c:105` | `static int by_name(const void *a, const void *b)` |
| `cat_icon` | function | `gui/bui_settings.c:647` | `static void cat_icon(cairo_t *cr, stp_cat c, double x, double y)` |
| `check_mark` | function | `gui/bui_settings.c:635` | `static void check_mark(cairo_t *cr, double x, double cy)` |
| `choose_engine` | function | `gui/bui_settings.c:304` | `static void choose_engine(browser_window *w, int e)` |
| `dir` | type_alias | `gui/bui_settings.c:23` | `typedef struct ext_entry { char dir[PATH_MAX];` |
| `draw_label` | function | `gui/bui_settings.c:620` | `static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align)` |
| `draw_label` | function | `gui/bui_settings.c:762` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:813` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:839` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:841` | `draw_label(cr, it->sub, (stp_rect)` |
| `draw_text` | function | `gui/bui_settings.c:600` | `static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f)` |
| `edit_host` | function | `gui/bui_settings.c:275` | `static void edit_host(browser_window *w, const char *host, int add)` |
| `ensure_listed` | function | `gui/bui_settings.c:293` | `static int ensure_listed(browser_window *w, int sel, const char *host, int *added)` |
| `ext_cmp` | function | `gui/bui_settings.c:129` | `static int ext_cmp(const void *a, const void *b)` |
| `ext_entry` | struct | `gui/bui_settings.c:24` | `` |
| `exts_refresh` | function | `gui/bui_settings.c:134` | `static void exts_refresh(browser_window *w)` |
| `field_number` | function | `gui/bui_settings.c:339` | `static int field_number(const tf_field *f, double *v)` |
| `field_shift` | function | `gui/bui_settings.c:493` | `static double field_shift(cairo_t *cr, const tf_field *f, double room)` |
| `forget_history` | function | `gui/bui_settings.c:237` | `static void forget_history(browser_window *w)` |
| `host_pick` | struct | `gui/bui_settings.c:96` | `` |
| `hosts_free` | function | `gui/bui_settings.c:89` | `static void hosts_free(struct settings_panel *p)` |
| `hosts_refresh` | function | `gui/bui_settings.c:108` | `static void hosts_refresh(browser_window *w)` |
| `identity_to_fields` | function | `gui/bui_settings.c:167` | `static void identity_to_fields(browser_window *w)` |
| `ink` | function | `gui/bui_settings.c:597` | `static void ink(cairo_t *cr, ui_rgb c, double a)` |
| `list_set` | function | `gui/bui_settings.c:83` | `static hb_set *list_set(const browser_window *w, stp_list l)` |
| `list_side` | function | `gui/bui_settings.c:84` | `static hb_list list_side(stp_list l)` |
| `list_window_id` | function | `gui/bui_settings.c:85` | `static int list_window_id(stp_list l)` |
| `measure` | function | `gui/bui_settings.c:75` | `static double measure(void *ctx, const char *s, size_t n, stp_font f)` |
| `open_ext_options` | function | `gui/bui_settings.c:385` | `static void open_ext_options(browser_window *w, size_t i)` |
| `paint_field` | function | `gui/bui_settings.c:700` | `static void paint_field(cairo_t *cr, browser_window *w, const stp_item *it)` |
| `paint_item` | function | `gui/bui_settings.c:736` | `static void paint_item(cairo_t *cr, browser_window *w, const stp_item *it)` |
| `panel_layout` | function | `gui/bui_settings.c:183` | `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` |
| `panel_layout_now` | function | `gui/bui_settings.c:226` | `static stp_layout *panel_layout_now(browser_window *w)` |
| `pick_host` | function | `gui/bui_settings.c:98` | `static int pick_host(void *ctx, const char *domain)` |
| `reveal_focus` | function | `gui/bui_settings.c:539` | `static void reveal_focus(browser_window *w)` |
| `save_identity` | function | `gui/bui_settings.c:348` | `static void save_identity(browser_window *w)` |
| `set_focus` | function | `gui/bui_settings.c:396` | `static void set_focus(struct settings_panel *p, stp_act act, int arg, int ring)` |
| `settings_field` | function | `gui/bui_settings.c:480` | `tf_field *settings_field(browser_window *w)` |
| `settings_field_changed` | function | `gui/bui_settings.c:485` | `void settings_field_changed(browser_window *w)` |
| `settings_focus_search` | function | `gui/bui_settings.c:552` | `void settings_focus_search(browser_window *w)` |
| `settings_free` | function | `gui/bui_settings.c:457` | `void settings_free(browser_window *w)` |
| `settings_hover` | function | `gui/bui_settings.c:527` | `int settings_hover(browser_window *w, double x, double y)` |
| `settings_key` | function | `gui/bui_settings.c:559` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)` |
| `settings_open` | function | `gui/bui_settings.c:464` | `int settings_open(browser_window *w, const char *query)` |
| `settings_page` | function | `gui/bui_settings.c:3` | `* rectangle comes from settings_page (pure);` |
| `settings_paint` | function | `gui/bui_settings.c:853` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)` |
| `settings_panel` | struct | `gui/bui_settings.c:26` | `` |
| `settings_press` | function | `gui/bui_settings.c:498` | `void settings_press(browser_window *w, double x, double y)` |
| `settings_shown` | function | `gui/bui_settings.c:455` | `int settings_shown(const browser_window *w)` |
| `toggle_ext` | function | `gui/bui_settings.c:372` | `static void toggle_ext(browser_window *w, size_t i)` |
| `toggle_option` | function | `gui/bui_settings.c:244` | `static void toggle_option(browser_window *w, stp_opt o)` |
| `use_font` | function | `gui/bui_settings.c:58` | `static void use_font(cairo_t *cr, stp_font f)` |
| `FLOW_ELLIPSIS` | variable | `gui/bui_shared.h:230` | `extern const char FLOW_ELLIPSIS[4];` |
| `FREEDOM_BUI_SHARED_H` | macro | `gui/bui_shared.h:7` | `#define FREEDOM_BUI_SHARED_H` |
| `aa_commit` | function | `gui/bui_shared.h:23` | `void aa_commit(browser_window *w);` |
| `add_current_host_to_list` | function | `gui/bui_shared.h:24` | `int add_current_host_to_list(browser_window *w, int sel);` |
| `align_inline_boxes` | function | `gui/bui_shared.h:461` | `void align_inline_boxes(rc_layout *L, double content_w);` |
| `apply_auth` | function | `gui/bui_shared.h:80` | `void apply_auth(const browser_window *w, const char *url, sf_config *cfg);` |
| `apply_click_result` | function | `gui/bui_shared.h:661` | `int apply_click_result(browser_window *w, tab_page *page);` |
| `apply_history_ops` | function | `gui/bui_shared.h:621` | `void apply_history_ops(browser_window *w, const tab_page *page);` |
| `apply_operator_override` | function | `gui/bui_shared.h:91` | `void apply_operator_override(sf_config *cfg);` |
| `apply_theme` | function | `gui/bui_shared.h:12` | `void apply_theme(browser_window *w);` |
| `apply_zoom` | function | `gui/bui_shared.h:13` | `void apply_zoom(browser_window *w);` |
| `atom_edges` | function | `gui/bui_shared.h:371` | `double atom_edges(const pv_box_def *d, double cb_w);` |
| `atom_outer_width` | function | `gui/bui_shared.h:372` | `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t run_i...` |
| `balanced_wrap_width` | function | `gui/bui_shared.h:271` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b, double W);` |
| `band_common_box` | function | `gui/bui_shared.h:402` | `int band_common_box(const rd_doc *doc, size_t start, size_t end);` |
| `band_shared_box` | function | `gui/bui_shared.h:403` | `int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);` |
| `blank_gap_run` | function | `gui/bui_shared.h:354` | `int blank_gap_run(const rd_block *b);` |
| `blit_frame_box` | function | `gui/bui_shared.h:587` | `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh);` |
| `blit_image_box` | function | `gui/bui_shared.h:432` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double dw, double dh);` |
| `blit_video_frame` | function | `gui/bui_shared.h:455` | `int blit_video_frame(cairo_t *cr, browser_window *w, double x, double y, double wd, double h);` |
| `block_leaves_flow` | function | `gui/bui_shared.h:322` | `int block_leaves_flow(const rd_doc *doc, const rd_block *bk);` |
| `block_margins` | function | `gui/bui_shared.h:213` | `void block_margins(const ui_theme *th, const rd_block *b, double cb_w, double *top_px, double *bottom_px);` |
| `block_style` | function | `gui/bui_shared.h:211` | `void block_style(const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb...` |
| `block_text_style` | function | `gui/bui_shared.h:243` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b, double *size, int *bold, int...` |
| `bookmark_star_state` | function | `gui/bui_shared.h:44` | `int bookmark_star_state(const browser_window *w);` |
| `bookmark_toggle_current` | function | `gui/bui_shared.h:45` | `void bookmark_toggle_current(browser_window *w);` |
| `border_default_color` | function | `gui/bui_shared.h:472` | `int border_default_color(const ui_theme *th);` |
| `box_declared_content_w` | function | `gui/bui_shared.h:301` | `double box_declared_content_w(const pv_box_def *d);` |
| `box_edge_px` | function | `gui/bui_shared.h:253` | `double box_edge_px(int wpx);` |
| `box_forms_stacking_context` | function | `gui/bui_shared.h:519` | `int box_forms_stacking_context(const pv_box_def *def);` |
| `box_ink_reach` | function | `gui/bui_shared.h:466` | `double box_ink_reach(const rc_box *bx);` |
| `box_inside_item` | function | `gui/bui_shared.h:319` | `int box_inside_item(const rd_doc *doc, int bid, int cbox);` |
| `box_is_transformed` | function | `gui/bui_shared.h:488` | `int box_is_transformed(const pv_box_def *d);` |
| `box_line_visible` | function | `gui/bui_shared.h:335` | `int box_line_visible(int style);` |
| `box_pad_px` | function | `gui/bui_shared.h:254` | `double box_pad_px(int px_val, int pct_pm, double cb_w);` |
| `box_path` | function | `gui/bui_shared.h:465` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `box_path4` | function | `gui/bui_shared.h:463` | `void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);` |
| `box_path_has` | function | `gui/bui_shared.h:339` | `int box_path_has(const rd_doc *doc, int block_id, int want);` |
| `box_shrink_width` | function | `gui/bui_shared.h:379` | `double box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t start...` |
| `box_transform_matrix` | function | `gui/bui_shared.h:489` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w, double box_h...` |
| `box_under` | function | `gui/bui_shared.h:317` | `int box_under(const rd_doc *doc, int child, int anc);` |
| `box_within` | function | `gui/bui_shared.h:546` | `int box_within(const rd_doc *doc, int box, int root);` |
| `bui_linear_grad` | function | `gui/bui_shared.h:468` | `cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h, int angle_deg, const int *cols, const int...` |
| `bui_mask_cache_key` | variable | `gui/bui_shared.h:467` | `extern const cairo_user_data_key_t bui_mask_cache_key;` |
| `bui_paint_backdrop_blur` | function | `gui/bui_shared.h:520` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh);` |
| `bui_pop_group_composite` | function | `gui/bui_shared.h:527` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms, const rc_box *mbx, double mox...` |
| `build_file_origin` | function | `gui/bui_shared.h:18` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz);` |
| `build_host_filter` | function | `gui/bui_shared.h:19` | `hb_set *build_host_filter(void);` |
| `build_impersonate_optin` | function | `gui/bui_shared.h:21` | `int build_impersonate_optin(void);` |
| `build_js_filter` | function | `gui/bui_shared.h:20` | `hb_set *build_js_filter(void);` |
| `button_box_width` | function | `gui/bui_shared.h:427` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `child_cont_at_level` | function | `gui/bui_shared.h:313` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `chrome_view_fill` | function | `gui/bui_shared.h:691` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);` |
| `clamp_lines` | function | `gui/bui_shared.h:198` | `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right);` |
| `clear_doc` | function | `gui/bui_shared.h:73` | `void clear_doc(browser_window *w);` |
| `click_control` | function | `gui/bui_shared.h:681` | `void click_control(browser_window *w, const rd_block *ctl);` |
| `close_all_boxes` | function | `gui/bui_shared.h:336` | `void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `close_page_worker` | function | `gui/bui_shared.h:140` | `void close_page_worker(browser_window *w);` |
| `close_top_box` | function | `gui/bui_shared.h:305` | `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `collapse_into_parent` | function | `gui/bui_shared.h:316` | `int collapse_into_parent(rc_layout *L, rc_state *s, double mt);` |
| `collect_local_storage` | function | `gui/bui_shared.h:138` | `void collect_local_storage(browser_window *w, const tab_page *page);` |
| `compute_page_js` | function | `gui/bui_shared.h:131` | `int compute_page_js(const browser_window *w);` |
| `con_at` | function | `gui/bui_shared.h:700` | `const fb_entry *con_at(const browser_window *w, size_t i);` |
| `con_count` | function | `gui/bui_shared.h:699` | `size_t con_count(const browser_window *w);` |
| `con_overflow` | function | `gui/bui_shared.h:701` | `int con_overflow(const browser_window *w);` |
| `cont_gap_px` | function | `gui/bui_shared.h:284` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def...` |
| `cont_in_view` | function | `gui/bui_shared.h:314` | `int cont_in_view(const rd_doc *doc, int cid);` |
| `cont_next_item` | function | `gui/bui_shared.h:303` | `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e);` |
| `container_box_of` | function | `gui/bui_shared.h:261` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid);` |
| `content_font` | function | `gui/bui_shared.h:202` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh);` |
| `content_font_ex` | function | `gui/bui_shared.h:200` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh, int local);` |
| `content_geometry` | function | `gui/bui_shared.h:170` | `void content_geometry(const browser_window *w, double *top, double *height);` |
| `content_margin_x` | function | `gui/bui_shared.h:172` | `double content_margin_x(const browser_window *w);` |
| `content_width` | function | `gui/bui_shared.h:173` | `double content_width(const browser_window *w);` |
| `control_atom_box` | function | `gui/bui_shared.h:423` | `int control_atom_box(const rd_doc *doc, const rd_block *b);` |
| `control_atom_width` | function | `gui/bui_shared.h:424` | `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_content_width` | function | `gui/bui_shared.h:422` | `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_font` | function | `gui/bui_shared.h:426` | `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `control_pad` | function | `gui/bui_shared.h:425` | `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py);` |
| `css_align_to_bt` | function | `gui/bui_shared.h:252` | `int css_align_to_bt(int align_kw);` |
| `cursor_at_point` | function | `gui/bui_shared.h:597` | `int cursor_at_point(browser_window *w, double px, double py);` |
| `data_device_listener` | variable | `gui/bui_shared.h:723` | `extern const struct wl_data_device_listener data_device_listener;` |
| `deco_listener` | variable | `gui/bui_shared.h:697` | `extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;` |
| `deepest_open_on_path` | function | `gui/bui_shared.h:340` | `int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);` |
| `def_declared_width` | function | `gui/bui_shared.h:283` | `double def_declared_width(const pv_box_def *d, double avail_w);` |
| `def_width_cap` | function | `gui/bui_shared.h:282` | `double def_width_cap(const pv_box_def *d, double avail_w);` |
| `defer_flush` | function | `gui/bui_shared.h:351` | `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `defer_key_block` | function | `gui/bui_shared.h:346` | `int defer_key_block(const rd_block *bk);` |
| `defer_root_of` | function | `gui/bui_shared.h:415` | `int defer_root_of(const rc_layout *L, int bid);` |
| `defer_split` | function | `gui/bui_shared.h:347` | `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end, const int *outer, int nouter);` |
| `defer_wants` | function | `gui/bui_shared.h:416` | `int defer_wants(const rc_layout *L, int bid, int only_root);` |
| `deliver_fetch_result` | function | `gui/bui_shared.h:679` | `void deliver_fetch_result(browser_window *w, fetch_job *j);` |
| `dispatch_click` | function | `gui/bui_shared.h:668` | `void dispatch_click(browser_window *w, double px, double py, int submit_node);` |
| `dispatch_js_event` | function | `gui/bui_shared.h:725` | `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...` |
| `dispatch_mouse_event` | function | `gui/bui_shared.h:728` | `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...` |
| `do_load` | function | `gui/bui_shared.h:158` | `void do_load(browser_window *w, const char *url);` |
| `do_load_as` | function | `gui/bui_shared.h:675` | `void do_load_as(browser_window *w, const char *url, nav_cause why);` |
| `do_submit_post` | function | `gui/bui_shared.h:673` | `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...` |
| `drain_fetch_results` | function | `gui/bui_shared.h:680` | `void drain_fetch_results(browser_window *w);` |
| `draw_input_row` | function | `gui/bui_shared.h:429` | `void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b, double left, double content_w, double ry...` |
| `draw_scrollbar` | function | `gui/bui_shared.h:178` | `void draw_scrollbar(cairo_t *cr, const browser_window *w);` |
| `draw_slice` | function | `gui/bui_shared.h:207` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n);` |
| `drop_repl_worker` | function | `gui/bui_shared.h:141` | `void drop_repl_worker(browser_window *w);` |
| `drop_rows_past` | function | `gui/bui_shared.h:197` | `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom);` |
| `emit_replaced_row` | function | `gui/bui_shared.h:240` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `empty_atom_continues_line` | function | `gui/bui_shared.h:304` | `int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `empty_atom_outer_w` | function | `gui/bui_shared.h:262` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk);` |
| `ensure_buffer` | function | `gui/bui_shared.h:15` | `int ensure_buffer(browser_window *w);` |
| `export_pdf` | function | `gui/bui_shared.h:576` | `void export_pdf(browser_window *w);` |
| `export_png` | function | `gui/bui_shared.h:589` | `void export_png(browser_window *w);` |
| `ext_action_count` | function | `gui/bui_shared.h:640` | `int ext_action_count(const browser_window *w);` |
| `ext_action_name` | function | `gui/bui_shared.h:643` | `const char *ext_action_name(const browser_window *w, int k);` |
| `ext_bg_start` | function | `gui/bui_shared.h:630` | `void ext_bg_start(browser_window *w);` |
| `ext_bg_stop` | function | `gui/bui_shared.h:631` | `void ext_bg_stop(browser_window *w);` |
| `ext_from_bg` | function | `gui/bui_shared.h:637` | `void ext_from_bg(browser_window *w);` |
| `ext_grant_active` | function | `gui/bui_shared.h:642` | `void ext_grant_active(browser_window *w, size_t ext);` |
| `ext_page_index` | function | `gui/bui_shared.h:660` | `size_t ext_page_index(const browser_window *w, const char *url);` |
| `ext_panel_action` | function | `gui/bui_shared.h:644` | `int ext_panel_action(const browser_window *w);` |
| `ext_panel_close` | function | `gui/bui_shared.h:646` | `void ext_panel_close(browser_window *w);` |
| `ext_panel_event` | function | `gui/bui_shared.h:648` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);` |
| `ext_panel_open` | function | `gui/bui_shared.h:645` | `void ext_panel_open(browser_window *w, int action);` |
| `ext_panel_owns` | function | `gui/bui_shared.h:647` | `int ext_panel_owns(const browser_window *w, uint32_t uid);` |
| `ext_panel_paint` | function | `gui/bui_shared.h:652` | `void ext_panel_paint(cairo_t *cr, browser_window *w);` |
| `ext_panel_press` | function | `gui/bui_shared.h:651` | `int ext_panel_press(browser_window *w, double px, double py);` |
| `ext_panel_step` | function | `gui/bui_shared.h:650` | `void ext_panel_step(browser_window *w);` |
| `ext_panel_timeout` | function | `gui/bui_shared.h:649` | `int ext_panel_timeout(const browser_window *w, uint64_t now);` |
| `ext_route_page` | function | `gui/bui_shared.h:635` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...` |
| `ext_storage_flush` | function | `gui/bui_shared.h:634` | `int ext_storage_flush(browser_window *w, uint64_t now, int force);` |
| `ext_view_surface` | function | `gui/bui_shared.h:654` | `cairo_surface_t *ext_view_surface(const pv_view *view, tab *t, const char *url, tab_fetch_fn fetch, void *ctx, int...` |
| `ext_window_gone` | function | `gui/bui_shared.h:658` | `void ext_window_gone(browser_window *w, uint32_t uid);` |
| `fb_buffer_listener` | variable | `gui/bui_shared.h:14` | `extern const struct wl_buffer_listener fb_buffer_listener;` |
| `fetch_job_free` | function | `gui/bui_shared.h:116` | `void fetch_job_free(fetch_job *j);` |
| `fetch_launch` | function | `gui/bui_shared.h:118` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg, int allowlisted, int is_post, const void...` |
| `field_chars_width` | function | `gui/bui_shared.h:419` | `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `field_text_height` | function | `gui/bui_shared.h:420` | `double field_text_height(const rd_block *b, double line_h);` |
| `fill_canvas_slot` | function | `gui/bui_shared.h:124` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot);` |
| `fill_frame_slot` | function | `gui/bui_shared.h:581` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx);` |
| `find_bg_image` | function | `gui/bui_shared.h:55` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url);` |
| `find_image` | function | `gui/bui_shared.h:53` | `const ui_image *find_image(const browser_window *w, const char *href);` |
| `find_input_state` | function | `gui/bui_shared.h:71` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk);` |
| `fip_clear_hits` | function | `gui/bui_shared.h:478` | `void fip_clear_hits(browser_window *w);` |
| `fip_click` | function | `gui/bui_shared.h:736` | `int fip_click(browser_window *w, double x, double y);` |
| `fip_close_bar` | function | `gui/bui_shared.h:735` | `void fip_close_bar(browser_window *w);` |
| `fip_open_bar` | function | `gui/bui_shared.h:734` | `void fip_open_bar(browser_window *w);` |
| `fip_reveal` | function | `gui/bui_shared.h:480` | `void fip_reveal(browser_window *w, double content_h);` |
| `fip_sync` | function | `gui/bui_shared.h:479` | `void fip_sync(browser_window *w, const rc_layout *L);` |
| `flex_container_of` | function | `gui/bui_shared.h:397` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box);` |
| `flex_item_basis` | function | `gui/bui_shared.h:293` | `double flex_item_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `flex_item_min_main` | function | `gui/bui_shared.h:297` | `double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `float_founder_box` | function | `gui/bui_shared.h:344` | `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key);` |
| `float_founder_edges` | function | `gui/bui_shared.h:349` | `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w);` |
| `float_gap_end` | function | `gui/bui_shared.h:356` | `size_t float_gap_end(const rd_doc *doc, size_t k);` |
| `float_group_pref_w` | function | `gui/bui_shared.h:348` | `double float_group_pref_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t g0...` |
| `float_in_pulled_column` | function | `gui/bui_shared.h:341` | `int float_in_pulled_column(const rd_block *bk, int founder_key);` |
| `float_item_stop` | function | `gui/bui_shared.h:342` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop);` |
| `flow_emit_frag` | function | `gui/bui_shared.h:219` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *text, size_t len, double width...` |
| `flow_group_close` | function | `gui/bui_shared.h:526` | `void flow_group_close(cairo_t *cr, double alpha);` |
| `flow_group_open` | function | `gui/bui_shared.h:524` | `int flow_group_open(cairo_t *cr, const browser_window *w, int box, int stop, double *alpha);` |
| `flow_group_open_self` | function | `gui/bui_shared.h:525` | `int flow_group_open_self(cairo_t *cr, const pv_box_def *def, const browser_window *w, double *alpha);` |
| `flow_nested_block` | function | `gui/bui_shared.h:249` | `void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_row_transparent` | function | `gui/bui_shared.h:523` | `int flow_row_transparent(const browser_window *w, int box, int stop);` |
| `flow_smallcaps_word` | function | `gui/bui_shared.h:224` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *w, size_t...` |
| `flow_text_block` | function | `gui/bui_shared.h:246` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flush_line` | function | `gui/bui_shared.h:216` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `focus_follow_page` | function | `gui/bui_shared.h:662` | `void focus_follow_page(browser_window *w, dom_node_id node);` |
| `fonts_drop` | function | `gui/bui_shared.h:145` | `void fonts_drop(pgl_fonts *f);` |
| `fonts_sync` | function | `gui/bui_shared.h:146` | `void fonts_sync(browser_window *w);` |
| `frag_hold_check` | function | `gui/bui_shared.h:611` | `void frag_hold_check(browser_window *w);` |
| `frag_styled` | function | `gui/bui_shared.h:208` | `int frag_styled(const rc_frag *f);` |
| `frame_capture_move` | function | `gui/bui_shared.h:604` | `int frame_capture_move(browser_window *w, double px, double py);` |
| `frame_capture_release` | function | `gui/bui_shared.h:606` | `int frame_capture_release(browser_window *w, double px, double py);` |
| `frame_hover` | function | `gui/bui_shared.h:605` | `void frame_hover(browser_window *w, double px, double py);` |
| `frame_press` | function | `gui/bui_shared.h:603` | `int frame_press(browser_window *w, double px, double py);` |
| `frame_view_size` | function | `gui/bui_shared.h:586` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);` |
| `frames_after_input` | function | `gui/bui_shared.h:602` | `void frames_after_input(browser_window *w);` |
| `frames_drain` | function | `gui/bui_shared.h:619` | `void frames_drain(browser_window *w);` |
| `free_bg_images` | function | `gui/bui_shared.h:54` | `void free_bg_images(browser_window *w);` |
| `free_images` | function | `gui/bui_shared.h:52` | `void free_images(browser_window *w);` |
| `freebug_copy_console` | function | `gui/bui_shared.h:724` | `void freebug_copy_console(browser_window *w);` |
| `freebug_destroy` | function | `gui/bui_shared.h:705` | `void freebug_destroy(browser_window *w);` |
| `freebug_handle_key` | function | `gui/bui_shared.h:709` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `freebug_is_open` | function | `gui/bui_shared.h:707` | `int freebug_is_open(const browser_window *w);` |
| `freebug_owns_surface` | function | `gui/bui_shared.h:706` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);` |
| `freebug_panes_invalidate` | function | `gui/bui_shared.h:708` | `void freebug_panes_invalidate(browser_window *w);` |
| `freebug_pointer_axis` | function | `gui/bui_shared.h:714` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);` |
| `freebug_pointer_button` | function | `gui/bui_shared.h:711` | `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);` |
| `freebug_pointer_motion` | function | `gui/bui_shared.h:713` | `void freebug_pointer_motion(browser_window *w);` |
| `freebug_redraw` | function | `gui/bui_shared.h:702` | `void freebug_redraw(browser_window *w);` |
| `freebug_show` | function | `gui/bui_shared.h:703` | `void freebug_show(browser_window *w);` |
| `freebug_toggle` | function | `gui/bui_shared.h:704` | `void freebug_toggle(browser_window *w);` |
| `freedom_write_dir` | function | `gui/bui_shared.h:22` | `int freedom_write_dir(char *out, size_t cap);` |
| `g_net_closed` | variable | `gui/bui_shared.h:92` | `extern int g_net_closed;` |
| `g_operator_insecure` | variable | `gui/bui_shared.h:90` | `extern int g_operator_insecure;` |
| `geom_from_layout` | function | `gui/bui_shared.h:562` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w...` |
| `go_omnibox` | function | `gui/bui_shared.h:717` | `void go_omnibox(browser_window *w);` |
| `grow_container` | function | `gui/bui_shared.h:309` | `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth);` |
| `grow_record` | function | `gui/bui_shared.h:306` | `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items);` |
| `gui_async_fetch` | function | `gui/bui_shared.h:102` | `int gui_async_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch` | function | `gui/bui_shared.h:106` | `int gui_image_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch_bg` | function | `gui/bui_shared.h:110` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_net_ctx_free` | function | `gui/bui_shared.h:99` | `void gui_net_ctx_free(void *p);` |
| `gui_net_ctx_new` | function | `gui/bui_shared.h:100` | `gui_net_ctx *gui_net_ctx_new(browser_window *w);` |
| `gui_net_ctx_retire` | function | `gui/bui_shared.h:101` | `void gui_net_ctx_retire(gui_net_ctx *c);` |
| `gui_prof_log` | function | `gui/bui_shared.h:570` | `void gui_prof_log(const char *what, double ms);` |
| `gui_prof_now_ms` | function | `gui/bui_shared.h:569` | `double gui_prof_now_ms(void);` |
| `gui_seed_extensions` | function | `gui/bui_shared.h:136` | `void gui_seed_extensions(browser_window *w, tab *t, const char *url);` |
| `gui_subresource_fetch` | function | `gui/bui_shared.h:95` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_viewport_h` | function | `gui/bui_shared.h:143` | `int gui_viewport_h(const browser_window *w);` |
| `gui_viewport_w` | function | `gui/bui_shared.h:142` | `int gui_viewport_w(const browser_window *w);` |
| `gui_ws_emit` | function | `gui/bui_shared.h:618` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);` |
| `held` | function | `gui/bui_shared.h:732` | `* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id...` |
| `history_step` | function | `gui/bui_shared.h:622` | `void history_step(browser_window *w, int steps);` |
| `hit_layout` | function | `gui/bui_shared.h:590` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int...` |
| `hit_layout_done` | function | `gui/bui_shared.h:592` | `void hit_layout_done(rc_layout *own, int owned);` |
| `hit_scroll` | function | `gui/bui_shared.h:593` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);` |
| `holds` | function | `gui/bui_shared.h:375` | `* beside what the line already holds (CSS 2.1 9.5.1). 0 with nothing changed when it does not. */ int...` |
| `host_from_url` | function | `gui/bui_shared.h:49` | `int host_from_url(const char *url, char *out, size_t outsz);` |
| `host_list_edit` | function | `gui/bui_shared.h:25` | `int host_list_edit(browser_window *w, int sel, const char *host, int add);` |
| `hot_actionable` | function | `gui/bui_shared.h:181` | `int hot_actionable(const browser_window *w, ui_hot hot);` |
| `html_center_offset` | function | `gui/bui_shared.h:174` | `double html_center_offset(const browser_window *w);` |
| `http_cache_enable` | function | `gui/bui_shared.h:26` | `void http_cache_enable(browser_window *w, int on);` |
| `icon_atom_box` | function | `gui/bui_shared.h:310` | `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate);` |
| `identity_commit` | function | `gui/bui_shared.h:156` | `void identity_commit(browser_window *w);` |
| `identity_load` | function | `gui/bui_shared.h:157` | `void identity_load(browser_window *w);` |
| `image_alt_flows` | function | `gui/bui_shared.h:66` | `int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w);` |
| `image_ask` | function | `gui/bui_shared.h:125` | `void image_ask(browser_window *w, const char *href, int *state);` |
| `image_display_size` | function | `gui/bui_shared.h:63` | `int image_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `image_is_alt_text` | function | `gui/bui_shared.h:65` | `int image_is_alt_text(const rd_block *blk);` |
| `image_row_rect` | function | `gui/bui_shared.h:434` | `int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, int...` |
| `images_land` | function | `gui/bui_shared.h:584` | `void images_land(browser_window *w);` |
| `img_css_h` | function | `gui/bui_shared.h:77` | `uint32_t img_css_h(const tab_image *img);` |
| `img_css_w` | function | `gui/bui_shared.h:76` | `uint32_t img_css_w(const tab_image *img);` |
| `init_net_config` | function | `gui/bui_shared.h:46` | `void init_net_config(browser_window *w);` |
| `input_at_point` | function | `gui/bui_shared.h:672` | `const rd_block *input_at_point(browser_window *w, double px, double py);` |
| `input_box_width` | function | `gui/bui_shared.h:417` | `double input_box_width(double content_w);` |
| `input_field_width` | function | `gui/bui_shared.h:418` | `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b, double content_w);` |
| `input_in_layout` | function | `gui/bui_shared.h:669` | `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...` |
| `input_is_editable` | function | `gui/bui_shared.h:51` | `int input_is_editable(int input_type);` |
| `input_post` | function | `gui/bui_shared.h:664` | `void input_post(browser_window *w, iq_item *it);` |

Next: [SYMBOLS_p4.md](SYMBOLS_p4.md)
