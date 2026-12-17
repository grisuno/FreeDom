# Subsystem: gui (page 3 of 5)
Previous: [KB_gui_p2.md](KB_gui_p2.md)

## gui/bui_load.c
- Doc: build_file_origin: Builds a "file:///<canonical absolute path>" origin from a local path (or...
- Layer: utility
- Language: c
- Symbols:
  - `build_file_origin` (function, line 52) `int build_file_origin(const char *path_or_url, char *out, size_t outsz)`
  - `build_host_filter` (function, line 66) `hb_set *build_host_filter(void)`
  - `build_js_filter` (function, line 82) `hb_set *build_js_filter(void)`
  - `build_impersonate_optin` (function, line 85) `int build_impersonate_optin(void)`
  - `freedom_write_dir` (function, line 94) `int freedom_write_dir(char *out, size_t cap)`
  - `list_append_host` (function, line 116) `static int list_append_host(const char *filename, const char *host)`
  - `reload_host_list` (function, line 146) `static void reload_host_list(browser_window *w, int sel)`
  - `add_current_host_to_list` (function, line 195) `int add_current_host_to_list(browser_window *w, int sel)`
  - `load_favorites` (function, line 229) `void load_favorites(browser_window *w)`
  - `omni_refresh` (function, line 266) `void omni_refresh(browser_window *w)`
  - `profile_sync` (function, line 297) `void profile_sync(browser_window *w)`
  - `remember_visit` (function, line 314) `void remember_visit(browser_window *w, const char *url)`
  - `bookmark_star_state` (function, line 323) `int bookmark_star_state(const browser_window *w)`
  - `bookmark_toggle_current` (function, line 330) `void bookmark_toggle_current(browser_window *w)`
  - `proxy_addr_from_env` (function, line 354) `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...`
  - `init_net_config` (function, line 368) `void init_net_config(browser_window *w)`
  - `is_https_url` (function, line 378) `int is_https_url(const char *s)`
  - `is_http_url` (function, line 382) `static int is_http_url(const char *s)`
  - `host_from_url` (function, line 393) `int host_from_url(const char *url, char *out, size_t outsz)`
  - `toggle_fullscreen` (function, line 411) `void toggle_fullscreen(browser_window *w)`
  - `input_is_interactive` (function, line 426) `static int input_is_interactive(int input_type)`
  - `input_is_editable` (function, line 432) `int input_is_editable(int input_type)`
  - `free_inputs` (function, line 438) `static void free_inputs(browser_window *w)`
  - `free_images` (function, line 446) `void free_images(browser_window *w)`
  - `find_bg_image` (function, line 485) `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)`
  - `set_packed_rgba` (function, line 498) `void set_packed_rgba(cairo_t *cr, int col)`
  - `frame_auto_height` (function, line 506) `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...`
  - `image_display_size` (function, line 513) `int image_display_size(const browser_window *w, const rd_block *blk,
                            ...`
  - `placeholder_display_size` (function, line 590) `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
              ...`
  - `rebuild_inputs` (function, line 622) `void rebuild_inputs(browser_window *w)`
  - `refresh_inputs` (function, line 650) `void refresh_inputs(browser_window *w, const rd_doc *old_doc)`
  - `find_input_state` (function, line 680) `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)`
  - `set_doc` (function, line 688) `void set_doc(browser_window *w, rd_doc *d)`
  - `clear_doc` (function, line 695) `void clear_doc(browser_window *w)`
  - `load_requests_reset` (function, line 705) `void load_requests_reset(browser_window *w)`
  - `set_cache` (function, line 713) `void set_cache(browser_window *w, char *html, size_t len, const char *top)`
  - `img_css_w` (function, line 730) `uint32_t img_css_w(const tab_image *img)`
  - `img_css_h` (function, line 731) `uint32_t img_css_h(const tab_image *img)`
  - `surface_from_pixels` (function, line 733) `cairo_surface_t *surface_from_pixels(const tab_image *img)`
  - `fetch_follow_navigable` (function, line 792) `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                               ...`
  - `fetch_post_navigable` (function, line 798) `sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                 ...`
  - `page_host_allowlisted` (function, line 822) `int page_host_allowlisted(const browser_window *w)`
  - `ui_set_operator_insecure` (function, line 831) `void ui_set_operator_insecure(int on)`
  - `apply_operator_override` (function, line 832) `void apply_operator_override(sf_config *cfg)`
  - `aa_note` (function, line 842) `static void aa_note(browser_window *w, const char *abs, const char *host)`
  - `net_ctx_lock` (function, line 874) `void net_ctx_lock(browser_window *w)`
  - `net_ctx_unlock` (function, line 875) `void net_ctx_unlock(browser_window *w)`
  - `gui_sub_own` (function, line 878) `static int gui_sub_own(gui_sub_prep *p)`
  - `gui_sub_from` (function, line 893) `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)`
  - `ext_page_prepare` (function, line 908) `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)`
  - `gui_sub_prepare` (function, line 917) `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
  - `gui_sub_perform` (function, line 961) `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...`
  - `gui_subresource_fetch` (function, line 1026) `int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                      ...`
  - `gui_net_ctx_free` (function, line 1040) `void gui_net_ctx_free(void *p)`
  - `gui_net_ctx_new` (function, line 1047) `gui_net_ctx *gui_net_ctx_new(browser_window *w)`
  - `gui_net_ctx_retire` (function, line 1061) `void gui_net_ctx_retire(gui_net_ctx *c)`
  - `gui_async_fetch` (function, line 1068) `int gui_async_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch` (function, line 1122) `int gui_image_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch_bg` (function, line 1137) `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                         ...`
  - `prepare_fetch` (function, line 1163) `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fe...`
  - `proxy` (function, line 365) `* and enable each proxy ("1" => the default port);`
  - `proceed` (function, line 1160) `* may proceed (cfg and pr->allowlisted are then set);`
  - `hb_is_allowlisted` (function, line 1217) `have_host && hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_mask_img.c
- Doc: bui_mask_img -- paints a mask-image: url() layer into a mask surface.
- Layer: utility
- Language: c
- Symbols:
  - `bui_paint_mask_image` (function, line 17) `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,
                ...`
- Depends on: `gui/browser_ui_internal.h`, `include/box_style.h`, `include/css.h`

## gui/bui_media.c
- Doc: v_read: EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error.
- Layer: utility
- Language: c
- Symbols:
  - `v_read` (function, line 34) `static int v_read(int fd, void *buf, size_t n)`
  - `video_stop` (function, line 90) `void video_stop(browser_window *w)`
  - `video_feed_cancelled` (function, line 244) `static int video_feed_cancelled(void *ctx)`
  - `video_fetch_ex` (function, line 250) `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...`
  - `video_fetch` (function, line 265) `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
  - `video_play` (function, line 275) `int video_play(browser_window *w, const char *m3u8_url)`
  - `video_pipeline_up` (function, line 351) `static int video_pipeline_up(browser_window *w, size_t start_seg)`
  - `video_seek_to` (function, line 390) `void video_seek_to(browser_window *w, double t)`
  - `video_position_s` (function, line 398) `double video_position_s(const browser_window *w)`
  - `video_toggle_pause` (function, line 405) `void video_toggle_pause(browser_window *w)`
  - `video_stop` (function, line 420) `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
  - `video_draw_rect` (function, line 497) `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...`
  - `blit_video_frame` (function, line 536) `int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x, double...`
  - `paint_video_row` (function, line 564) `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
  - `row_line_slack` (function, line 636) `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)`
  - `bar` (function, line 3) `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int...`
  - `video_feeder_thread` (function, line 11) `static void *video_feeder_thread(void *arg);`
  - `hb_is_allowlisted` (function, line 236) `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);`
  - `blocking` (function, line 374) `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_menu.c
- Layer: utility
- Language: c
- Symbols:
  - `text_baseline` (function, line 31) `static void text_baseline(cairo_t *cr, const am_rect *r, double *base)`
  - `zoom_button` (function, line 37) `static void zoom_button(cairo_t *cr, const ui_theme *th, const am_rect *b, int hot)`
  - `paint_zoom_row` (function, line 43) `static void paint_zoom_row(cairo_t *cr, const ui_theme *th, const bui_menu_view *v, const am_rect...`
  - `bui_paint_menu` (function, line 79) `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v)`
  - `BUI_MENU_RADIUS` (macro, line 12) `#define BUI_MENU_RADIUS`
  - `BUI_MENU_ROW_RADIUS` (macro, line 13) `#define BUI_MENU_ROW_RADIUS`
  - `BUI_MENU_CHECK_W` (macro, line 14) `#define BUI_MENU_CHECK_W`
  - `BUI_MENU_TEXT_PAD` (macro, line 15) `#define BUI_MENU_TEXT_PAD`
  - `BUI_MENU_SHADOW` (macro, line 16) `#define BUI_MENU_SHADOW`
  - `BUI_MENU_SHADOW_A` (macro, line 17) `#define BUI_MENU_SHADOW_A`
  - `BUI_MENU_DIM` (macro, line 18) `#define BUI_MENU_DIM`
  - `BUI_MENU_GLYPH` (macro, line 19) `#define BUI_MENU_GLYPH`
- Depends on: `gui/browser_ui_internal.h`

## gui/bui_minsize.c
- Doc: Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5...
- Layer: utility
- Language: c
- Symbols:
  - `box_edges_x` (function, line 5) `static double box_edges_x(const pv_box_def *d)`
  - `sized_box_below` (function, line 12) `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)`
  - `run_compressible` (function, line 26) `static int run_compressible(const rd_block *bk)`
  - `flow_min_content_w` (function, line 31) `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `cont_min_content_w` (function, line 72) `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `item_min_content_w` (function, line 102) `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `flex_item_min_main` (function, line 128) `double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 ...`
- Depends on: `gui/bui_shared.h`

## gui/bui_mse.c
- Doc: mse_for_tab: The player hub of a document about to load; the tab holds its own reference.
- Layer: utility
- Language: c
- Symbols:
  - `mse_answer` (function, line 14) `static void mse_answer(void *ctx, const mw_req *q, mw_rep *rep)`
  - `mse_release` (function, line 15) `static void mse_release(void *ctx)`
  - `mse_for_tab` (function, line 19) `msp_hub *mse_for_tab(tab *t)`
  - `mse_for_frame` (function, line 26) `void *mse_for_frame(tab *t)`
  - `mse_close_frame` (function, line 27) `void mse_close_frame(void *engine)`
  - `paint_mse_frame` (function, line 33) `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,
                    doub...`
  - `mse_gap` (function, line 62) `static uint64_t mse_gap(const browser_window *w)`
  - `mse_timeout` (function, line 68) `int mse_timeout(browser_window *w, uint64_t now)`
  - `mse_step` (function, line 79) `void mse_step(browser_window *w)`
  - `video_display_size` (function, line 97) `void video_display_size(const browser_window *w, const rd_block *blk, double box_w,
             ...`
  - `video_row_rect` (function, line 119) `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
       ...`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
  - `MSE_PAINT_SHARE` (macro, line 11) `#define MSE_PAINT_SHARE`
  - `MSE_MIN_GAP_MS` (macro, line 12) `#define MSE_MIN_GAP_MS`
- Depends on: `gui/bui_shared.h`

## gui/bui_nav.c
- Doc: do_load_as: Resolves a clicked link's raw href against the current page location through the...
- Layer: utility
- Language: c
- Symbols:
  - `reference` (function, line 23) `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:
 * hostile content...`
  - `do_load_as` (function, line 31) `void do_load_as(browser_window *w, const char *url, nav_cause why)`
  - `tab_new_from_page` (function, line 38) `static void tab_new_from_page(browser_window *w, const char *url, nav_cause why)`
  - `follow_link` (function, line 49) `static void follow_link(browser_window *w, const char *href)`
  - `open_link_background` (function, line 88) `void open_link_background(browser_window *w, const char *href)`
  - `set_page_url` (function, line 111) `void set_page_url(browser_window *w, const char *url)`
  - `gui_ws_emit` (function, line 118) `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `gui_frame_top_msg` (function, line 149) `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)`
  - `frames_drain` (function, line 162) `void frames_drain(browser_window *w)`
  - `frames_apply` (function, line 176) `static void frames_apply(browser_window *w, const tab_page *page)`
  - `ws_apply_ops` (function, line 199) `void ws_apply_ops(browser_window *w, const tab_page *page)`
  - `apply_history_ops` (function, line 240) `void apply_history_ops(browser_window *w, const tab_page *page)`
  - `history_step` (function, line 252) `void history_step(browser_window *w, int steps)`
  - `refresh_fragment_target` (function, line 294) `static void refresh_fragment_target(browser_window *w)`
  - `gui_navigate` (function, line 311) `browser_status gui_navigate(browser_window *w, const char *url)`
  - `page_render_caps` (function, line 319) `static rdp_caps page_render_caps(const browser_window *w)`
  - `tab_index_of_uid` (function, line 325) `int tab_index_of_uid(const browser_window *w, uint32_t uid)`
  - `tab_top_url` (function, line 335) `static const char *tab_top_url(const browser_window *w, int idx)`
  - `win_enqueue` (function, line 341) `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,
                   ...`
  - `popup_open` (function, line 358) `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)`
  - `window_url` (function, line 374) `static const char *window_url(const browser_window *w, uint32_t uid)`
  - `frame_owner_tab` (function, line 386) `static int frame_owner_tab(const browser_window *w, uint32_t uid)`
  - `win_apply_ops` (function, line 394) `static void win_apply_ops(browser_window *w, const tab_page *page)`
  - `gui_frame_uid` (function, line 423) `static uint32_t gui_frame_uid(void *ctx)`
  - `gui_frame_win` (function, line 431) `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)`
  - `gui_port_hook` (function, line 458) `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...`
  - `split3` (function, line 477) `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...`
  - `win_enqueue_msg` (function, line 492) `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...`
  - `win_apply_ops_as` (function, line 508) `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
  - `has_live_popup` (function, line 626) `static int has_live_popup(const browser_window *w, uint32_t uid)`
  - `win_background_ticks` (function, line 635) `int win_background_ticks(browser_window *w, uint64_t now)`
  - `win_drain` (function, line 654) `void win_drain(browser_window *w)`
  - `focus_follow_page` (function, line 689) `void focus_follow_page(browser_window *w, dom_node_id node)`
  - `apply_click_result` (function, line 705) `int apply_click_result(browser_window *w, tab_page *page)`
  - `control_of_node` (function, line 784) `static const rd_block *control_of_node(const browser_window *w, int node, int type)`
  - `form_has_password` (function, line 792) `static int form_has_password(const browser_window *w, int node)`
  - `input_pump` (function, line 802) `void input_pump(browser_window *w)`
  - `input_post` (function, line 812) `void input_post(browser_window *w, iq_item *it)`
  - `input_default` (function, line 820) `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)`
  - `key_wait_step` (function, line 857) `int key_wait_step(browser_window *w, uint64_t now)`
  - `on_tab_async` (function, line 873) `void on_tab_async(browser_window *w)`
  - `settle_page` (function, line 913) `void settle_page(browser_window *w)`
  - `input_at_point` (function, line 1009) `const rd_block *input_at_point(browser_window *w, double px, double py)`
  - `GET` (function, line 1038) `* the network under weaker rules than a GET (Zero Trust). */
void do_submit_post(browser_window *...`
  - `load` (function, line 64) `* without a load (spec/anchor.md);`
  - `sf_ws_url_check` (function, line 210) `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...`
  - `more` (function, line 653) `* more (a reply, a close);`
  - `vcl_layout` (function, line 931) `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_oof.c
- Doc: box_path_of: Box path root..block_id via the box-def parent_id chain (root first), written into...
- Layer: utility
- Language: c
- Symbols:
  - `box_path_of` (function, line 24) `static int box_path_of(const rd_doc *doc, int block_id, int *out)`
  - `oof_static_xy` (function, line 44) `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
                     ...`
  - `rc_box_is_open` (function, line 71) `static int rc_box_is_open(const rc_state *s, int bid)`
  - `flex_container_of` (function, line 77) `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)`
  - `oof_static_note` (function, line 85) `void oof_static_note(rc_layout *L, size_t bid, double x, double y)`
  - `oof_static_shift` (function, line 93) `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)`
  - `opens_inline_block` (function, line 101) `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)`
  - `band_parent_box` (function, line 113) `static int band_parent_box(const rd_doc *doc, const rd_block *bk)`
  - `band_common_box_ex` (function, line 120) `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
  - `band_common_box` (function, line 145) `int band_common_box(const rd_doc *doc, size_t start, size_t end)`
  - `block_in_table_caption` (function, line 215) `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)`
  - `defer_key_block` (function, line 230) `static int defer_key_block(const rd_block *bk)`
  - `defer_split` (function, line 262) `static int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,
                ...`
  - `defer_append` (function, line 418) `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
  - `float_founder_edges` (function, line 483) `static double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)`
  - `defer_col_shrink_w` (function, line 498) `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `run_width_in_float` (function, line 544) `static int run_width_in_float(const rd_doc *doc, const rd_block *b)`
  - `defer_flush` (function, line 581) `static void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                     ...`
  - `layout_float_band` (function, line 878) `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                      ...`
  - `yet` (function, line 1370) `* does not carry yet (WPT flex-abspos-staticpos-*). */
static int runs_share_float(const rd_doc *...`
  - `layout_doc` (function, line 1385) `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc...`
  - `context` (function, line 204) `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
  - `row` (function, line 208) `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...`
  - `beside` (function, line 372) `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
  - `width` (function, line 611) `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...`
  - `x` (function, line 663) `* reported x is already the BORDER x (the §7c.2 rule);`
  - `whole` (function, line 1078) `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...`
  - `flow` (function, line 1264) `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);`
  - `it` (function, line 1282) `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...`
  - `chain` (function, line 1441) `* chain (the box that left the normal flow at this pen position);`
  - `first` (function, line 1535) `* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE...`
  - `anchor` (function, line 1568) `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
  - `key` (function, line 1637) `* founders splits by key (stories, rail, footer nav each take * their column);`
  - `inline` (function, line 1639) `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
  - `have` (function, line 1674) `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
  - `standalone` (function, line 1695) `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`
  - `line` (function, line 1742) `* line (a dash at the top, a stray box after the last word). */ atom_first = (abd != NULL && ((abd->display ==...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_paint.c
- Doc: row_align_offset: Horizontal shift a row's text gets from author text-align (center/right): the...
- Layer: utility
- Language: c
- Symbols:
  - `row_align_offset` (function, line 17) `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)`
  - `align_inline_boxes` (function, line 23) `void align_inline_boxes(rc_layout *L, double content_w)`
  - `upstream` (function, line 60) `* upstream (see spec/css.md). */
void box_path4(cairo_t *cr, double x, double y, double w, double...`
  - `box_path` (function, line 88) `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)`
  - `box_shadow_layers` (function, line 101) `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])`
  - `cr_mask_cache` (function, line 125) `static mkc_cache *cr_mask_cache(cairo_t *cr)`
  - `shadow_mask_surface` (function, line 163) `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)`
  - `paint_box_shadow_layer` (function, line 203) `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
  - `text` (function, line 271) `* fill and gradient text (2026-07-19). */
cairo_pattern_t *bui_linear_grad(double x, double y, do...`
  - `grad_stop` (function, line 298) `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)`
  - `bui_grad_color_at` (function, line 313) `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...`
  - `spaced` (function, line 344) `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
  - `paint_bg_layer` (function, line 377) `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...`
  - `paint_gradient_fill` (function, line 423) `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...`
  - `paint_gradient_tiled` (function, line 470) `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...`
  - `paint_box_decoration` (function, line 497) `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                  ...`
  - `cairo_set_dash` (function, line 603) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 606) `cairo_set_dash(cr, (double[])`
  - `paint_deco_line` (function, line 664) `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...`
  - `cairo_set_dash` (function, line 698) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 700) `cairo_set_dash(cr, (double[])`
  - `paint_inline_replaced` (function, line 710) `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...`
  - `fip_lower` (function, line 751) `static size_t fip_lower(const browser_window *w, uintptr_t addr)`
  - `fip_paint_frag` (function, line 762) `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...`
  - `fip_clear_hits` (function, line 783) `void fip_clear_hits(browser_window *w)`
  - `fip_hit_cmp` (function, line 794) `static int fip_hit_cmp(const void *a, const void *b)`
  - `fip_collect` (function, line 800) `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...`
  - `fip_sync` (function, line 822) `void fip_sync(browser_window *w, const rc_layout *L)`
  - `fip_reveal` (function, line 872) `void fip_reveal(browser_window *w, double content_h)`
  - `paint_content_row` (function, line 882) `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                      ...`
  - `paint_content_row_ex` (function, line 888) `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                   ...`
  - `ov_box_clips` (function, line 1101) `int ov_box_clips(const pv_box_def *d)`
  - `rect` (function, line 267) `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
  - `layer` (function, line 567) `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...`
  - `exactly` (function, line 721) `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
  - `bg` (function, line 943) `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_popup.c
- Doc: action_ext: gui_net_ctx      net;      /* package-only fetcher context: top = the popup's own...
- Layer: utility
- Language: c
- Symbols:
  - `ext_panel` (struct, line 15)
  - `action_ext` (function, line 31) `static size_t action_ext(const browser_window *w, int k)`
  - `ext_action_count` (function, line 41) `int ext_action_count(const browser_window *w)`
  - `ext_action_name` (function, line 47) `const char *ext_action_name(const browser_window *w, int k)`
  - `ext_panel_action` (function, line 52) `int ext_panel_action(const browser_window *w)`
  - `panel_rect` (function, line 57) `static void panel_rect(const browser_window *w, const struct ext_panel *p,
                      ...`
  - `painted_width` (function, line 71) `static int painted_width(cairo_surface_t *s)`
  - `panel_repaint` (function, line 91) `static void panel_repaint(browser_window *w, struct ext_panel *p)`
  - `panel_apply` (function, line 106) `static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg)`
  - `ext_panel_close` (function, line 121) `void ext_panel_close(browser_window *w)`
  - `ext_panel_open` (function, line 134) `void ext_panel_open(browser_window *w, int action)`
  - `ext_panel_owns` (function, line 184) `int ext_panel_owns(const browser_window *w, uint32_t uid)`
  - `ext_panel_event` (function, line 188) `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)`
  - `ext_panel_timeout` (function, line 197) `int ext_panel_timeout(const browser_window *w, uint64_t now)`
  - `ext_panel_step` (function, line 203) `void ext_panel_step(browser_window *w)`
  - `ext_panel_press` (function, line 216) `int ext_panel_press(browser_window *w, double px, double py)`
  - `ext_panel_paint` (function, line 239) `void ext_panel_paint(cairo_t *cr, browser_window *w)`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_replaced.c
- Doc: repl_ascent: The part of an inline picture h px tall (margin box) above the baseline: all of it...
- Layer: utility
- Language: c
- Symbols:
  - `replaced_edges` (function, line 12) `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
  - `repl_edges_x` (function, line 36) `double repl_edges_x(const repl_edges *e)`
  - `repl_edges_y` (function, line 40) `double repl_edges_y(const repl_edges *e)`
  - `repl_ascent` (function, line 88) `double repl_ascent(const rd_block *b, double h, double font_px)`
  - `repl_fx_begin` (function, line 99) `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
       ...`
  - `repl_fx_end` (function, line 122) `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)`
  - `paint_svg_at` (function, line 131) `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...`
  - `replaced_current_color` (function, line 149) `static int replaced_current_color(const browser_window *w, const rd_block *blk)`
  - `paint_svg_box` (function, line 158) `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                         ...`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p4.md](KB_gui_p4.md)
