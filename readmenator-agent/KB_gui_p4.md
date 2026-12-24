# Subsystem: gui (page 4 of 8)
Previous: [KB_gui_p3.md](KB_gui_p3.md)

## gui/bui_load.c
- Doc: build_file_origin: Builds a "file:///<canonical absolute path>" origin from a local path (or...
- Layer: utility
- Language: c
- Symbols:
  - `build_file_origin` (function, line 53) `int build_file_origin(const char *path_or_url, char *out, size_t outsz)`
  - `build_host_filter` (function, line 67) `hb_set *build_host_filter(void)`
  - `build_js_filter` (function, line 83) `hb_set *build_js_filter(void)`
  - `build_impersonate_optin` (function, line 86) `int build_impersonate_optin(void)`
  - `freedom_write_dir` (function, line 95) `int freedom_write_dir(char *out, size_t cap)`
  - `list_append_host` (function, line 117) `static int list_append_host(const char *filename, const char *host)`
  - `list_text` (function, line 148) `static char *list_text(const char *path)`
  - `list_replace` (function, line 162) `static int list_replace(const char *path, const char *txt)`
  - `reload_host_list` (function, line 184) `static void reload_host_list(browser_window *w, int sel)`
  - `rewrite_list` (function, line 197) `static int rewrite_list(const char *file, const char *host, he_edit op)`
  - `host_list_edit` (function, line 216) `int host_list_edit(browser_window *w, int sel, const char *host, int add)`
  - `add_current_host_to_list` (function, line 271) `int add_current_host_to_list(browser_window *w, int sel)`
  - `load_favorites` (function, line 304) `void load_favorites(browser_window *w)`
  - `omni_refresh` (function, line 341) `void omni_refresh(browser_window *w)`
  - `profile_sync` (function, line 372) `void profile_sync(browser_window *w)`
  - `remember_visit` (function, line 389) `void remember_visit(browser_window *w, const char *url)`
  - `bookmark_star_state` (function, line 398) `int bookmark_star_state(const browser_window *w)`
  - `bookmark_toggle_current` (function, line 405) `void bookmark_toggle_current(browser_window *w)`
  - `proxy_addr_from_env` (function, line 429) `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...`
  - `init_net_config` (function, line 443) `void init_net_config(browser_window *w)`
  - `is_https_url` (function, line 453) `int is_https_url(const char *s)`
  - `is_http_url` (function, line 457) `static int is_http_url(const char *s)`
  - `host_from_url` (function, line 468) `int host_from_url(const char *url, char *out, size_t outsz)`
  - `toggle_fullscreen` (function, line 486) `void toggle_fullscreen(browser_window *w)`
  - `input_is_interactive` (function, line 501) `static int input_is_interactive(int input_type)`
  - `input_is_editable` (function, line 508) `int input_is_editable(int input_type)`
  - `free_inputs` (function, line 514) `static void free_inputs(browser_window *w)`
  - `free_images` (function, line 522) `void free_images(browser_window *w)`
  - `find_bg_image` (function, line 561) `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)`
  - `set_packed_rgba` (function, line 574) `void set_packed_rgba(cairo_t *cr, int col)`
  - `frame_auto_height` (function, line 582) `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...`
  - `image_min_width` (function, line 589) `double image_min_width(const rd_doc *doc, const rd_block *blk)`
  - `image_display_size` (function, line 594) `int image_display_size(const browser_window *w, const rd_block *blk,
                            ...`
  - `placeholder_display_size` (function, line 683) `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
              ...`
  - `rebuild_inputs` (function, line 715) `void rebuild_inputs(browser_window *w)`
  - `select_opts_of` (function, line 742) `static const char *select_opts_of(const rd_block *b)`
  - `refresh_inputs` (function, line 747) `void refresh_inputs(browser_window *w, const rd_doc *old_doc)`
  - `find_input_state` (function, line 785) `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)`
  - `set_doc` (function, line 793) `void set_doc(browser_window *w, rd_doc *d)`
  - `clear_doc` (function, line 801) `void clear_doc(browser_window *w)`
  - `load_requests_reset` (function, line 815) `void load_requests_reset(browser_window *w)`
  - `set_cache` (function, line 823) `void set_cache(browser_window *w, char *html, size_t len, const char *top)`
  - `img_css_w` (function, line 840) `uint32_t img_css_w(const tab_image *img)`
  - `img_css_h` (function, line 841) `uint32_t img_css_h(const tab_image *img)`
  - `surface_from_pixels` (function, line 843) `cairo_surface_t *surface_from_pixels(const tab_image *img)`
  - `fetch_follow_navigable` (function, line 902) `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                               ...`
  - `fetch_post_navigable` (function, line 908) `sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                 ...`
  - `page_host_allowlisted` (function, line 932) `int page_host_allowlisted(const browser_window *w)`
  - `ui_set_operator_insecure` (function, line 941) `void ui_set_operator_insecure(int on)`
  - `apply_operator_override` (function, line 942) `void apply_operator_override(sf_config *cfg)`
  - `aa_note` (function, line 952) `static void aa_note(browser_window *w, const char *abs, const char *host)`
  - `net_ctx_lock` (function, line 984) `void net_ctx_lock(browser_window *w)`
  - `net_ctx_unlock` (function, line 985) `void net_ctx_unlock(browser_window *w)`
  - `net_host_refused` (function, line 987) `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted)`
  - `gui_sub_own` (function, line 998) `static int gui_sub_own(gui_sub_prep *p)`
  - `gui_sub_from` (function, line 1013) `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)`
  - `ext_page_prepare` (function, line 1028) `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)`
  - `ext_net_prepare` (function, line 1043) `static int ext_net_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)`
  - `gui_sub_prepare` (function, line 1071) `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
  - `gui_sub_deliver` (function, line 1118) `static int gui_sub_deliver(sf_response *resp, int *out_status, char **out_body, size_t *out_body_...`
  - `ext_net_perform` (function, line 1134) `static int ext_net_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...`
  - `ext_sub_redirected` (function, line 1162) `static int ext_sub_redirected(const gui_sub_prep *p, uint16_t by, ext_req *q, const char *to,
   ...`
  - `gui_sub_perform` (function, line 1180) `static int gui_sub_perform(gui_sub_prep *p, const char *top, uint64_t *id, char *to, size_t to_ca...`
  - `gui_sub_fetch` (function, line 1285) `static int gui_sub_fetch(browser_window *w, gui_net_ctx *c, int image, const char *method, const ...`
  - `gui_subresource_fetch` (function, line 1320) `int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                      ...`
  - `gui_ext_fetch` (function, line 1331) `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *me...`
  - `gui_net_ctx_free` (function, line 1343) `void gui_net_ctx_free(void *p)`
  - `gui_net_ctx_new` (function, line 1350) `gui_net_ctx *gui_net_ctx_new(browser_window *w)`
  - `gui_net_ctx_retire` (function, line 1365) `void gui_net_ctx_retire(gui_net_ctx *c)`
  - `gui_async_fetch` (function, line 1372) `int gui_async_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch` (function, line 1425) `int gui_image_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch_bg` (function, line 1438) `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                         ...`
  - `prepare_fetch` (function, line 1458) `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fe...`
  - `proxy` (function, line 440) `* and enable each proxy ("1" => the default port);`
  - `gui_image_prepare` (function, line 1280) `static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p);`
  - `hb_is_allowlisted` (function, line 1409) `&& hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);`
  - `proceed` (function, line 1455) `* may proceed (cfg and pr->allowlisted are then set);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `EXT_INITIATOR` (macro, line 1039) `#define EXT_INITIATOR`
  - `SUB_REDIRECT` (macro, line 1158) `#define SUB_REDIRECT`
- Depends on: `gui/bui_shared.h`, `include/header_ops.h`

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
  - `box_edges_x` (function, line 6) `static double box_edges_x(const pv_box_def *d)`
  - `sized_box_below` (function, line 13) `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)`
  - `run_compressible` (function, line 27) `static int run_compressible(const rd_block *bk)`
  - `flow_min_content_w` (function, line 32) `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `item_min_contribution` (function, line 77) `double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
  - `cont_min_content_w` (function, line 98) `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `item_min_content_w` (function, line 123) `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `box_min_content_w` (function, line 143) `double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
              ...`
  - `flex_item_min_main` (function, line 161) `double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 ...`
  - `grid_item_cell` (function, line 202) `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out)`
  - `grid_flow_columns` (function, line 216) `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n)`
  - `grid_template` (function, line 228) `static void grid_template(const pv_cont_def *cd, size_t ncols, int *track, int *minv)`
  - `grid_solve_columns` (function, line 237) `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc ...`
  - `grid_intrinsic_w` (function, line 274) `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *d...`
  - `float_under` (function, line 299) `static int float_under(const rd_doc *doc, const rd_block *b, int root, int *box)`
  - `measure_float_lines_w` (function, line 309) `double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_d...`
- Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`

## gui/bui_motion.c
- Layer: utility
- Language: c
- Symbols:
  - `motion_document` (function, line 10) `void motion_document(browser_window *w)`
  - `motion_forget` (function, line 21) `void motion_forget(browser_window *w)`
  - `motion_frame` (function, line 27) `int motion_frame(browser_window *w)`
  - `motion_background` (function, line 34) `void motion_background(const pv_box_def *def, rc_box *bx)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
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
  - `open_link_background` (function, line 86) `void open_link_background(browser_window *w, const char *href)`
  - `set_page_url` (function, line 109) `void set_page_url(browser_window *w, const char *url)`
  - `gui_ws_emit` (function, line 116) `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `gui_frame_top_msg` (function, line 147) `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)`
  - `frames_drain` (function, line 160) `void frames_drain(browser_window *w)`
  - `frames_apply` (function, line 174) `static void frames_apply(browser_window *w, const tab_page *page)`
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
  - `gui_frame_uid` (function, line 424) `static uint32_t gui_frame_uid(void *ctx)`
  - `gui_frame_win` (function, line 432) `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)`
  - `gui_port_hook` (function, line 459) `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...`
  - `split3` (function, line 478) `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...`
  - `win_enqueue_msg` (function, line 493) `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...`
  - `win_apply_ops_as` (function, line 509) `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
  - `has_live_popup` (function, line 664) `static int has_live_popup(const browser_window *w, uint32_t uid)`
  - `win_background_ticks` (function, line 673) `int win_background_ticks(browser_window *w, uint64_t now)`
  - `win_act_waits` (function, line 695) `static int win_act_waits(browser_window *w, size_t i, int filling)`
  - `win_drain` (function, line 704) `int win_drain(browser_window *w)`
  - `focus_follow_page` (function, line 750) `void focus_follow_page(browser_window *w, dom_node_id node)`
  - `apply_click_result` (function, line 766) `int apply_click_result(browser_window *w, tab_page *page)`
  - `control_of_node` (function, line 845) `static const rd_block *control_of_node(const browser_window *w, int node, int type)`
  - `form_has_password` (function, line 853) `static int form_has_password(const browser_window *w, int node)`
  - `input_pump` (function, line 863) `void input_pump(browser_window *w)`
  - `input_post` (function, line 873) `void input_post(browser_window *w, iq_item *it)`
  - `input_default` (function, line 883) `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)`
  - `key_wait_step` (function, line 926) `int key_wait_step(browser_window *w, uint64_t now)`
  - `on_tab_async` (function, line 942) `void on_tab_async(browser_window *w)`
  - `settle_page` (function, line 982) `void settle_page(browser_window *w)`
  - `input_at_point` (function, line 1078) `const rd_block *input_at_point(browser_window *w, double px, double py)`
  - `GET` (function, line 1107) `* the network under weaker rules than a GET (Zero Trust). */
void do_submit_post(browser_window *...`
  - `load` (function, line 58) `* without a load (spec/anchor.md);`
  - `sf_ws_url_check` (function, line 210) `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...`
  - `gesture` (function, line 542) `* gesture (HTML 7.4.2.1), as in Firefox */ int owner = frame_owner_tab(w, self);`
  - `more` (function, line 703) `* more (a reply, a close);`
  - `vcl_layout` (function, line 1000) `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `WIN_WAIT_MS` (macro, line 690) `#define WIN_WAIT_MS`
- Depends on: `gui/bui_shared.h`

## gui/bui_oof.c
- Doc: box_path_of: Box path root..block_id via the box-def parent_id chain (root first), written into...
- Layer: utility
- Language: c
- Symbols:
  - `box_path_of` (function, line 20) `int box_path_of(const rd_doc *doc, int block_id, int *out)`
  - `oof_static_xy` (function, line 44) `void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w,
  ...`
  - `rc_box_is_open` (function, line 77) `int rc_box_is_open(const rc_state *s, int bid)`
  - `flex_container_of` (function, line 83) `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)`
  - `oof_static_note` (function, line 91) `void oof_static_note(rc_layout *L, size_t bid, double x, double y)`
  - `oof_static_shift` (function, line 99) `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)`
  - `trim_trailing_oof` (function, line 125) `static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont)`
  - `opens_inline_block` (function, line 138) `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)`
  - `band_parent_box` (function, line 150) `static int band_parent_box(const rd_doc *doc, const rd_block *bk)`
  - `band_common_box_ex` (function, line 157) `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
  - `band_common_box` (function, line 182) `int band_common_box(const rd_doc *doc, size_t start, size_t end)`
  - `table_outer_box` (function, line 188) `int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end)`
  - `float_leads_with_child` (function, line 262) `static int float_leads_with_child(const rd_doc *doc, const rd_block *b)`
  - `layout_float_band` (function, line 268) `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                      ...`
  - `several` (function, line 766) `* several (float_many 0), a band of more than one keeps advancing. spec/float.md 6b.3. */
    if ...`
  - `yet` (function, line 798) `* does not carry yet (WPT flex-abspos-staticpos-*). */
int runs_share_float(const rd_doc *doc, si...`
  - `cont_in_outer_float` (function, line 815) `static int cont_in_outer_float(const rd_doc *doc, size_t i, size_t j, int cid)`
  - `band_is_one_float` (function, line 829) `static int band_is_one_float(const rd_doc *doc, size_t i, size_t j)`
  - `float_goes_under` (function, line 839) `static int float_goes_under(const rc_state *s, const rd_block *b)`
  - `opens_bfc` (function, line 849) `static int opens_bfc(const rd_doc *doc, const rc_state *s, int id)`
  - `layout_doc` (function, line 884) `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc...`
  - `context` (function, line 252) `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
  - `row` (function, line 256) `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...`
  - `whole` (function, line 484) `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...`
  - `flow` (function, line 684) `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);`
  - `it` (function, line 703) `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...`
  - `OUTER` (function, line 779) `* are OUTER (margin) edges (fx_float_rect contract): outx is the border x, * so the right outer edge adds the right...`
  - `chain` (function, line 956) `* chain (the box that left the normal flow at this pen position);`
  - `anchor` (function, line 1081) `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
  - `key` (function, line 1186) `* founders splits by key (stories, rail, footer nav each take * their column);`
  - `inline` (function, line 1188) `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
  - `have` (function, line 1238) `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
  - `first` (function, line 1275) `* flush first (no-op when nothing is deferred). */ defer_flush(cr, w, L, &s, th, content_w, doc, &df);`
  - `standalone` (function, line 1279) `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_pagemenu.c
- Doc: fill: w->pmenu = NULL; if (m == NULL) return; free(m->link); free(m->image); free(m->selection)...
- Layer: presentation
- Language: c
- Symbols:
  - `page_menu` (struct, line 22)
  - `pagemenu_close` (function, line 34) `void pagemenu_close(browser_window *w)`
  - `click_of` (function, line 45) `static xu_ctx click_of(const struct page_menu *m)`
  - `fill` (function, line 50) `static void fill(browser_window *w, struct page_menu *m, pm_ctx *c, size_t only)`
  - `place` (function, line 80) `static void place(const browser_window *w, const struct page_menu *m, pm_box *b)`
  - `link_address` (function, line 86) `static char *link_address(const browser_window *w, const char *href)`
  - `image_address` (function, line 95) `static char *image_address(const browser_window *w, const char *src)`
  - `fetchable` (function, line 102) `static int fetchable(const char *url)`
  - `field_focus` (function, line 104) `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was)`
  - `tell_page` (function, line 115) `static void tell_page(browser_window *w, dom_node_id node, const char *type, double x, double y)`
  - `page_hears` (function, line 127) `static int page_hears(const browser_window *w)`
  - `open_chrome` (function, line 130) `static void open_chrome(browser_window *w, struct page_menu *m)`
  - `pagemenu_open` (function, line 156) `void pagemenu_open(browser_window *w, double x, double y, int force)`
  - `pagemenu_release` (function, line 216) `void pagemenu_release(browser_window *w, double x, double y)`
  - `pagemenu_allowed` (function, line 223) `void pagemenu_allowed(browser_window *w, int prevented)`
  - `pagemenu_step` (function, line 230) `int pagemenu_step(browser_window *w, uint64_t now)`
  - `search_for` (function, line 237) `static void search_for(browser_window *w, const char *text)`
  - `take` (function, line 246) `static void take(browser_window *w, int row)`
  - `pagemenu_shown` (function, line 285) `int pagemenu_shown(const browser_window *w)`
  - `pagemenu_press` (function, line 287) `int pagemenu_press(browser_window *w, double x, double y)`
  - `pagemenu_motion` (function, line 300) `int pagemenu_motion(browser_window *w, double x, double y)`
  - `pagemenu_key` (function, line 310) `int pagemenu_key(browser_window *w, xkb_keysym_t sym)`
  - `pagemenu_paint` (function, line 328) `void pagemenu_paint(cairo_t *cr, browser_window *w)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
  - `PMU_FONT` (macro, line 14) `#define PMU_FONT`
  - `PMU_PAD` (macro, line 15) `#define PMU_PAD`
  - `PMU_CHECK_W` (macro, line 16) `#define PMU_CHECK_W`
  - `PMU_INDENT` (macro, line 17) `#define PMU_INDENT`
  - `PMU_MIN_W` (macro, line 18) `#define PMU_MIN_W`
  - `PMU_MAX_W` (macro, line 19) `#define PMU_MAX_W`
  - `PMU_EXT_ROWS` (macro, line 20) `#define PMU_EXT_ROWS`
- Depends on: `gui/bui_shared.h`, `include/data_url.h`, `include/page_menu.h`

## gui/bui_paint.c
- Doc: row_align_offset: Horizontal shift a row's text gets from author text-align (center/right): the...
- Layer: utility
- Language: c
- Symbols:
  - `row_align_offset` (function, line 17) `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)`
  - `atom_hosts_offset` (function, line 24) `static double atom_hosts_offset(const rc_layout *L, int row, double content_w)`
  - `align_inline_boxes` (function, line 36) `void align_inline_boxes(rc_layout *L, double content_w)`
  - `upstream` (function, line 78) `* upstream (see spec/css.md). */
void box_path4(cairo_t *cr, double x, double y, double w, double...`
  - `box_path` (function, line 108) `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)`
  - `box_shadow_layers` (function, line 121) `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])`
  - `cr_mask_cache` (function, line 145) `static mkc_cache *cr_mask_cache(cairo_t *cr)`
  - `shadow_mask_surface` (function, line 183) `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)`
  - `paint_box_shadow_layer` (function, line 223) `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
  - `text` (function, line 291) `* fill and gradient text (2026-07-19). */
cairo_pattern_t *bui_linear_grad(double x, double y, do...`
  - `grad_stop` (function, line 318) `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)`
  - `bui_grad_color_at` (function, line 333) `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...`
  - `spaced` (function, line 364) `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
  - `paint_bg_layer` (function, line 397) `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...`
  - `paint_gradient_fill` (function, line 443) `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...`
  - `paint_gradient_tiled` (function, line 490) `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...`
  - `snap_to_device` (function, line 519) `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)`
  - `paint_box_decoration` (function, line 531) `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                  ...`
  - `cairo_set_dash` (function, line 635) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 638) `cairo_set_dash(cr, (double[])`
  - `paint_deco_line` (function, line 674) `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...`
  - `cairo_set_dash` (function, line 708) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 710) `cairo_set_dash(cr, (double[])`
  - `paint_inline_replaced` (function, line 720) `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...`
  - `fip_lower` (function, line 763) `static size_t fip_lower(const browser_window *w, uintptr_t addr)`
  - `fip_paint_frag` (function, line 774) `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...`
  - `fip_clear_hits` (function, line 795) `void fip_clear_hits(browser_window *w)`
  - `fip_hit_cmp` (function, line 806) `static int fip_hit_cmp(const void *a, const void *b)`
  - `fip_collect` (function, line 812) `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...`
  - `fip_sync` (function, line 834) `void fip_sync(browser_window *w, const rc_layout *L)`
  - `fip_reveal` (function, line 884) `void fip_reveal(browser_window *w, double content_h)`
  - `paint_content_row` (function, line 894) `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                      ...`
  - `paint_content_row_ex` (function, line 900) `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                   ...`
  - `ov_box_clips` (function, line 1124) `int ov_box_clips(const pv_box_def *d)`
  - `rect` (function, line 287) `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
  - `layer` (function, line 599) `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...`
  - `exactly` (function, line 731) `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
  - `bg` (function, line 957) `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_pane.c
- Doc: follow_focus: The control of the focused element; its caret keeps its distance to the end of the...
- Layer: utility
- Language: c
- Symbols:
  - `doc_pane` (struct, line 12)
  - `pane_new` (function, line 22) `doc_pane *pane_new(int view_w, int view_h)`
  - `drop_layout` (function, line 37) `static void drop_layout(doc_pane *p)`
  - `pane_free` (function, line 44) `void pane_free(doc_pane *p)`
  - `pane_set_fonts` (function, line 55) `void pane_set_fonts(doc_pane *p, pgl_fonts *f)`
  - `pane_ready` (function, line 64) `int pane_ready(const doc_pane *p)`
  - `lay_out` (function, line 66) `static void lay_out(doc_pane *p)`
  - `follow_focus` (function, line 87) `static void follow_focus(doc_pane *p, dom_node_id focus, size_t tail)`
  - `focused_field` (function, line 100) `static tf_field *focused_field(doc_pane *p)`
  - `pane_set` (function, line 105) `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void ...`
  - `pane_focus` (function, line 126) `void pane_focus(doc_pane *p, dom_node_id focus)`
  - `pane_focused` (function, line 127) `dom_node_id pane_focused(const doc_pane *p)`
  - `pane_caret` (function, line 129) `void pane_caret(doc_pane *p, int delta, int edge)`
  - `pane_height` (function, line 137) `int pane_height(const doc_pane *p)`
  - `paint_thumb` (function, line 143) `static void paint_thumb(cairo_t *cr, const doc_pane *p)`
  - `pane_paint` (function, line 151) `cairo_surface_t *pane_paint(doc_pane *p)`
  - `pane_hit` (function, line 168) `void pane_hit(doc_pane *p, double x, double y, doc_hit *out)`
  - `pane_select` (function, line 180) `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw...`
  - `pane_wheel` (function, line 195) `int pane_wheel(doc_pane *p, double x, double y, double delta)`
  - `pane_geometry` (function, line 212) `void pane_geometry(const doc_pane *p, jg_table *g)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p5.md](KB_gui_p5.md)
