# Symbols (page 4 of 41)
Previous: [SYMBOLS_p3.md](SYMBOLS_p3.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `rc_box` | struct | `gui/bui_layout.h:135` | `` |
| `rc_defer` | struct | `gui/bui_layout.h:704` | `` |
| `rc_defer_col` | struct | `gui/bui_layout.h:697` | `` |
| `rc_ext` | struct | `gui/bui_layout.h:589` | `` |
| `rc_frag` | struct | `gui/bui_layout.h:25` | `` |
| `rc_grow_cont` | struct | `gui/bui_layout.h:239` | `` |
| `rc_grow_item` | struct | `gui/bui_layout.h:227` | `` |
| `rc_ibox` | struct | `gui/bui_layout.h:405` | `` |
| `rc_layout` | struct | `gui/bui_layout.h:249` | `` |
| `rc_layout_reset` | function | `gui/bui_layout.h:326` | `static inline void rc_layout_reset(rc_layout *L, int measure)` |
| `rc_oof_sub` | struct | `gui/bui_layout.h:212` | `` |
| `rc_oof_sub` | struct | `gui/bui_layout.h:331` | `` |
| `rc_open_box` | struct | `gui/bui_layout.h:341` | `` |
| `rc_row` | struct | `gui/bui_layout.h:103` | `` |
| `rc_rowkind` | enum | `gui/bui_layout.h:98` | `` |
| `rc_state` | struct | `gui/bui_layout.h:464` | `` |
| `rc_state_reset` | function | `gui/bui_layout.h:585` | `static inline void rc_state_reset(rc_state *s)` |
| `rc_table_ctx` | struct | `gui/bui_layout.h:216` | `` |
| `rc_view` | struct | `gui/bui_layout.h:101` | `` |
| `screen_flow_ctx` | struct | `gui/bui_layout.h:768` | `` |
| `smaller` | function | `gui/bui_layout.h:169` | `* size when the content is smaller (height) or wider (min-width);` |
| `uid` | type_alias | `gui/bui_layout.h:831` | `typedef struct frame_tgt { uint32_t uid;` |
| `EXT_INITIATOR` | macro | `gui/bui_load.c:1080` | `#define EXT_INITIATOR` |
| `SUB_REDIRECT` | macro | `gui/bui_load.c:1199` | `#define SUB_REDIRECT` |
| `_GNU_SOURCE` | macro | `gui/bui_load.c:6` | `#define _GNU_SOURCE` |
| `aa_note` | function | `gui/bui_load.c:991` | `static void aa_note(browser_window *w, const char *abs, const char *host)` |
| `add_current_host_to_list` | function | `gui/bui_load.c:315` | `int add_current_host_to_list(browser_window *w, int sel)` |
| `apply_operator_override` | function | `gui/bui_load.c:981` | `void apply_operator_override(sf_config *cfg)` |
| `bookmark_star_state` | function | `gui/bui_load.c:449` | `int bookmark_star_state(const browser_window *w)` |
| `bui_picture_ratio_only` | function | `gui/bui_load.c:904` | `int bui_picture_ratio_only(cairo_surface_t *s)` |
| `build_file_origin` | function | `gui/bui_load.c:53` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz)` |
| `build_host_filter` | function | `gui/bui_load.c:67` | `hb_set *build_host_filter(void)` |
| `build_impersonate_optin` | function | `gui/bui_load.c:86` | `int build_impersonate_optin(void)` |
| `build_js_filter` | function | `gui/bui_load.c:83` | `hb_set *build_js_filter(void)` |
| `clear_doc` | function | `gui/bui_load.c:829` | `void clear_doc(browser_window *w)` |
| `ext_net_perform` | function | `gui/bui_load.c:1175` | `static int ext_net_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` |
| `ext_net_prepare` | function | `gui/bui_load.c:1084` | `static int ext_net_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` |
| `ext_page_prepare` | function | `gui/bui_load.c:1069` | `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` |
| `ext_sub_redirected` | function | `gui/bui_load.c:1203` | `static int ext_sub_redirected(const gui_sub_prep *p, uint16_t by, ext_req *q, const char *to,    ...` |
| `fetch_follow_navigable` | function | `gui/bui_load.c:941` | `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,                                ...` |
| `fetch_post_navigable` | function | `gui/bui_load.c:947` | `sf_status fetch_post_navigable(const char *url, sf_config *cfg,                                  ...` |
| `find_bg_image` | function | `gui/bui_load.c:577` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)` |
| `find_input_state` | function | `gui/bui_load.c:813` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)` |
| `frame_auto_height` | function | `gui/bui_load.c:598` | `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...` |
| `free_images` | function | `gui/bui_load.c:538` | `void free_images(browser_window *w)` |
| `free_inputs` | function | `gui/bui_load.c:530` | `static void free_inputs(browser_window *w)` |
| `freedom_write_dir` | function | `gui/bui_load.c:95` | `int freedom_write_dir(char *out, size_t cap)` |
| `gui_async_fetch` | function | `gui/bui_load.c:1419` | `int gui_async_fetch(void *vctx, const char *method, const char *url,                            c...` |
| `gui_ext_fetch` | function | `gui/bui_load.c:1378` | `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *me...` |
| `gui_image_fetch` | function | `gui/bui_load.c:1472` | `int gui_image_fetch(void *vctx, const char *method, const char *url,                            c...` |
| `gui_image_fetch_bg` | function | `gui/bui_load.c:1485` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,                          ...` |
| `gui_image_prepare` | function | `gui/bui_load.c:1327` | `static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p);` |
| `gui_net_ctx_free` | function | `gui/bui_load.c:1390` | `void gui_net_ctx_free(void *p)` |
| `gui_net_ctx_new` | function | `gui/bui_load.c:1397` | `gui_net_ctx *gui_net_ctx_new(browser_window *w)` |
| `gui_net_ctx_retire` | function | `gui/bui_load.c:1412` | `void gui_net_ctx_retire(gui_net_ctx *c)` |
| `gui_sub_deliver` | function | `gui/bui_load.c:1159` | `static int gui_sub_deliver(sf_response *resp, int *out_status, char **out_body, size_t *out_body_...` |
| `gui_sub_fetch` | function | `gui/bui_load.c:1332` | `static int gui_sub_fetch(browser_window *w, gui_net_ctx *c, int image, const char *method, const ...` |
| `gui_sub_from` | function | `gui/bui_load.c:1052` | `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)` |
| `gui_sub_own` | function | `gui/bui_load.c:1037` | `static int gui_sub_own(gui_sub_prep *p)` |
| `gui_sub_perform` | function | `gui/bui_load.c:1221` | `static int gui_sub_perform(gui_sub_prep *p, const char *top, uint64_t *id, char *to, size_t to_ca...` |
| `gui_sub_prepare` | function | `gui/bui_load.c:1112` | `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,     ...` |
| `gui_subresource_fetch` | function | `gui/bui_load.c:1367` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url,                       ...` |
| `hb_is_allowlisted` | function | `gui/bui_load.c:1456` | `&& hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);` |
| `host_from_url` | function | `gui/bui_load.c:497` | `int host_from_url(const char *url, char *out, size_t outsz)` |
| `host_list_edit` | function | `gui/bui_load.c:217` | `int host_list_edit(browser_window *w, int sel, const char *host, int add)` |
| `host_list_ensure` | function | `gui/bui_load.c:236` | `int host_list_ensure(browser_window *w, int sel, const char *host, int *added)` |
| `host_list_uncover` | function | `gui/bui_load.c:248` | `static int host_list_uncover(browser_window *w, int sel, const char *host)` |
| `image_display_size` | function | `gui/bui_load.c:618` | `int image_display_size(const browser_window *w, const rd_block *blk,                             ...` |
| `image_floor_height` | function | `gui/bui_load.c:611` | `static void image_floor_height(const rd_doc *doc, const rd_block *blk, double *dw, double *dh)` |
| `image_min_width` | function | `gui/bui_load.c:605` | `double image_min_width(const rd_doc *doc, const rd_block *blk)` |
| `img_css_h` | function | `gui/bui_load.c:872` | `uint32_t img_css_h(const tab_image *img)` |
| `img_css_w` | function | `gui/bui_load.c:871` | `uint32_t img_css_w(const tab_image *img)` |
| `init_net_config` | function | `gui/bui_load.c:472` | `void init_net_config(browser_window *w)` |
| `input_is_editable` | function | `gui/bui_load.c:524` | `int input_is_editable(int input_type)` |
| `input_is_interactive` | function | `gui/bui_load.c:517` | `static int input_is_interactive(int input_type)` |
| `is_http_url` | function | `gui/bui_load.c:486` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `gui/bui_load.c:482` | `int is_https_url(const char *s)` |
| `list_append_host` | function | `gui/bui_load.c:117` | `static int list_append_host(const char *filename, const char *host)` |
| `list_replace` | function | `gui/bui_load.c:162` | `static int list_replace(const char *path, const char *txt)` |
| `list_text` | function | `gui/bui_load.c:148` | `static char *list_text(const char *path)` |
| `load_favorites` | function | `gui/bui_load.c:348` | `void load_favorites(browser_window *w)` |
| `load_requests_reset` | function | `gui/bui_load.c:843` | `void load_requests_reset(browser_window *w)` |
| `net_ctx_lock` | function | `gui/bui_load.c:1023` | `void net_ctx_lock(browser_window *w)` |
| `net_ctx_unlock` | function | `gui/bui_load.c:1024` | `void net_ctx_unlock(browser_window *w)` |
| `net_host_refused` | function | `gui/bui_load.c:1026` | `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted)` |
| `omni_refresh` | function | `gui/bui_load.c:385` | `void omni_refresh(browser_window *w)` |
| `page_host_allowlisted` | function | `gui/bui_load.c:971` | `int page_host_allowlisted(const browser_window *w)` |
| `page_listable_host` | function | `gui/bui_load.c:274` | `int page_listable_host(const browser_window *w, char *host, size_t cap)` |
| `placeholder_display_size` | function | `gui/bui_load.c:709` | `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,               ...` |
| `prepare_fetch` | function | `gui/bui_load.c:1505` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,                          fe...` |
| `proceed` | function | `gui/bui_load.c:1502` | `* may proceed (cfg and pr->allowlisted are then set);` |
| `profile_sync` | function | `gui/bui_load.c:423` | `void profile_sync(browser_window *w)` |
| `proxy` | function | `gui/bui_load.c:469` | `* and enable each proxy ("1" => the default port);` |
| `proxy_addr_from_env` | function | `gui/bui_load.c:458` | `static int proxy_addr_from_env(const char *envname, const char *deflt,                           ...` |
| `rebuild_inputs` | function | `gui/bui_load.c:743` | `void rebuild_inputs(browser_window *w)` |
| `refresh_inputs` | function | `gui/bui_load.c:775` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc)` |
| `reload_host_list` | function | `gui/bui_load.c:184` | `static void reload_host_list(browser_window *w, int sel)` |
| `remember_visit` | function | `gui/bui_load.c:440` | `void remember_visit(browser_window *w, const char *url)` |
| `rewrite_list` | function | `gui/bui_load.c:198` | `static int rewrite_list(const char *file, const char *host, he_edit op)` |
| `select_opts_of` | function | `gui/bui_load.c:770` | `static const char *select_opts_of(const rd_block *b)` |
| `set_cache` | function | `gui/bui_load.c:851` | `void set_cache(browser_window *w, char *html, size_t len, const char *top)` |
| `set_doc` | function | `gui/bui_load.c:821` | `void set_doc(browser_window *w, rd_doc *d)` |
| `set_packed_rgba` | function | `gui/bui_load.c:590` | `void set_packed_rgba(cairo_t *cr, int col)` |
| `site_trust` | function | `gui/bui_load.c:258` | `int site_trust(browser_window *w, const char *host, int on)` |
| `site_trusted` | function | `gui/bui_load.c:243` | `int site_trusted(const browser_window *w, const char *host)` |
| `surface_from_pixels` | function | `gui/bui_load.c:877` | `cairo_surface_t *surface_from_pixels(const tab_image *img)` |
| `ui_set_operator_insecure` | function | `gui/bui_load.c:980` | `void ui_set_operator_insecure(int on)` |
| `bui_paint_mask_image` | function | `gui/bui_mask_img.c:17` | `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,                 ...` |
| `MEASURE_POLL_MS` | macro | `gui/bui_measure.c:16` | `#define MEASURE_POLL_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_measure.c:8` | `#define _GNU_SOURCE` |
| `ask_new` | function | `gui/bui_measure.c:153` | `static layout_ask *ask_new(fetch_job **job)` |
| `ask_settle` | function | `gui/bui_measure.c:38` | `static void ask_settle(layout_ask *a, int state)` |
| `ask_unref` | function | `gui/bui_measure.c:28` | `static void ask_unref(layout_ask *a)` |
| `ask_window` | function | `gui/bui_measure.c:167` | `static int ask_window(layout_ask *a, fetch_job *j, int ready, int fd, const nt_token *nav, jg_tab...` |
| `frame_block` | function | `gui/bui_measure.c:79` | `static const rd_block *frame_block(const rd_doc *doc, int token)` |
| `frame_box` | function | `gui/bui_measure.c:110` | `static int frame_box(browser_window *w, const char *name, int *bw, int *bh)` |
| `inner_frame_box` | function | `gui/bui_measure.c:88` | `static int inner_frame_box(const browser_window *w, const char *name, int token, int *bw, int *bh)` |
| `layout_ask` | struct | `gui/bui_measure.c:18` | `` |
| `measure_answer` | function | `gui/bui_measure.c:139` | `void measure_answer(browser_window *w, layout_ask *a)` |
| `measure_doc` | function | `gui/bui_measure.c:52` | `static int measure_doc(browser_window *w, rd_doc *doc, jg_table *out)` |
| `measure_drop` | function | `gui/bui_measure.c:45` | `void measure_drop(layout_ask *a)` |
| `measure_frame` | function | `gui/bui_measure.c:202` | `int measure_frame(void *ctx, const char *src, const pv_view *view, jg_table *out)` |
| `measure_here` | function | `gui/bui_measure.c:143` | `int measure_here(void *ctx, const pv_view *view, jg_table *out)` |
| `measure_in_frame` | function | `gui/bui_measure.c:129` | `static int measure_in_frame(browser_window *w, layout_ask *a)` |
| `measure_page` | function | `gui/bui_measure.c:191` | `int measure_page(void *ctx, const pv_view *view, jg_table *out)` |
| `measure_wanted` | function | `gui/bui_measure.c:137` | `int measure_wanted(const fetch_job *j)` |
| `refs` | type_alias | `gui/bui_measure.c:17` | `typedef struct layout_ask { atomic_int refs;` |
| `_GNU_SOURCE` | macro | `gui/bui_media.c:6` | `#define _GNU_SOURCE` |
| `bar` | function | `gui/bui_media.c:3` | `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int...` |
| `blit_video_frame` | function | `gui/bui_media.c:538` | `int blit_video_frame(cairo_t *cr, browser_window *w,                             double x, double...` |
| `blocking` | function | `gui/bui_media.c:376` | `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);` |
| `hb_is_allowlisted` | function | `gui/bui_media.c:238` | `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);` |
| `paint_video_row` | function | `gui/bui_media.c:566` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,                        ...` |
| `row_line_slack` | function | `gui/bui_media.c:642` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` |
| `v_read` | function | `gui/bui_media.c:34` | `static int v_read(int fd, void *buf, size_t n)` |
| `video_draw_rect` | function | `gui/bui_media.c:498` | `static void video_draw_rect(const browser_window *w, double *x, double *y,                       ...` |
| `video_feed_cancelled` | function | `gui/bui_media.c:246` | `static int video_feed_cancelled(void *ctx)` |
| `video_feeder_thread` | function | `gui/bui_media.c:11` | `static void *video_feeder_thread(void *arg);` |
| `video_fetch` | function | `gui/bui_media.c:267` | `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)` |
| `video_fetch_ex` | function | `gui/bui_media.c:252` | `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,           ...` |
| `video_pipeline_up` | function | `gui/bui_media.c:353` | `static int video_pipeline_up(browser_window *w, size_t start_seg)` |
| `video_play` | function | `gui/bui_media.c:277` | `int video_play(browser_window *w, const char *m3u8_url)` |
| `video_position_s` | function | `gui/bui_media.c:400` | `double video_position_s(const browser_window *w)` |
| `video_seek_to` | function | `gui/bui_media.c:392` | `void video_seek_to(browser_window *w, double t)` |
| `video_stop` | function | `gui/bui_media.c:90` | `void video_stop(browser_window *w)` |
| `video_stop` | function | `gui/bui_media.c:422` | `* each segment loop so a video_stop() in the main thread (which sets it to 0  * then calls pthrea...` |
| `video_toggle_pause` | function | `gui/bui_media.c:407` | `void video_toggle_pause(browser_window *w)` |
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
| `box_edges_x` | function | `gui/bui_minsize.c:6` | `static double box_edges_x(const pv_box_def *d)` |
| `box_min_content_w` | function | `gui/bui_minsize.c:165` | `double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,               ...` |
| `cont_min_content_w` | function | `gui/bui_minsize.c:120` | `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `flex_item_min_main` | function | `gui/bui_minsize.c:183` | `double flex_item_min_main(cairo_t *cr, const browser_window *w,                                  ...` |
| `float_under` | function | `gui/bui_minsize.c:326` | `static int float_under(const rd_doc *doc, const rd_block *b, int root, int *box)` |
| `flow_min_content_w` | function | `gui/bui_minsize.c:34` | `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `grid_flow_columns` | function | `gui/bui_minsize.c:243` | `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n)` |
| `grid_intrinsic_w` | function | `gui/bui_minsize.c:301` | `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *d...` |
| `grid_item_cell` | function | `gui/bui_minsize.c:229` | `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out)` |
| `grid_solve_columns` | function | `gui/bui_minsize.c:264` | `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc ...` |
| `grid_template` | function | `gui/bui_minsize.c:255` | `static void grid_template(const pv_cont_def *cd, size_t ncols, int *track, int *minv)` |
| `item_max_content_outer` | function | `gui/bui_minsize.c:85` | `double item_max_content_outer(cairo_t *cr, const browser_window *w, const ui_theme *th,          ...` |
| `item_min_content_w` | function | `gui/bui_minsize.c:145` | `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `item_min_contribution` | function | `gui/bui_minsize.c:95` | `double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,           ...` |
| `measure_float_lines_w` | function | `gui/bui_minsize.c:336` | `double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_d...` |
| `run_compressible` | function | `gui/bui_minsize.c:27` | `static int run_compressible(const rd_doc *doc, const rd_block *bk)` |
| `sized_box_below` | function | `gui/bui_minsize.c:13` | `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)` |
| `_GNU_SOURCE` | macro | `gui/bui_motion.c:6` | `#define _GNU_SOURCE` |
| `motion_background` | function | `gui/bui_motion.c:34` | `void motion_background(const pv_box_def *def, rc_box *bx)` |
| `motion_document` | function | `gui/bui_motion.c:10` | `void motion_document(browser_window *w)` |
| `motion_forget` | function | `gui/bui_motion.c:21` | `void motion_forget(browser_window *w)` |
| `motion_frame` | function | `gui/bui_motion.c:27` | `int motion_frame(browser_window *w)` |
| `MSE_MIN_GAP_MS` | macro | `gui/bui_mse.c:12` | `#define MSE_MIN_GAP_MS` |
| `MSE_PAINT_SHARE` | macro | `gui/bui_mse.c:11` | `#define MSE_PAINT_SHARE` |
| `_GNU_SOURCE` | macro | `gui/bui_mse.c:5` | `#define _GNU_SOURCE` |
| `media_bar_press` | function | `gui/bui_mse.c:129` | `int media_bar_press(browser_window *w, double px, double py)` |
| `media_bars_stale` | function | `gui/bui_mse.c:116` | `int media_bars_stale(browser_window *w)` |
| `mse_answer` | function | `gui/bui_mse.c:14` | `static void mse_answer(void *ctx, const mw_req *q, mw_rep *rep)` |
| `mse_close_frame` | function | `gui/bui_mse.c:27` | `void mse_close_frame(void *engine)` |
| `mse_for_frame` | function | `gui/bui_mse.c:26` | `void *mse_for_frame(tab *t)` |
| `mse_for_tab` | function | `gui/bui_mse.c:19` | `msp_hub *mse_for_tab(tab *t)` |
| `mse_gap` | function | `gui/bui_mse.c:61` | `static uint64_t mse_gap(const browser_window *w)` |
| `mse_release` | function | `gui/bui_mse.c:15` | `static void mse_release(void *ctx)` |
| `mse_step` | function | `gui/bui_mse.c:149` | `void mse_step(browser_window *w)` |
| `mse_timeout` | function | `gui/bui_mse.c:67` | `int mse_timeout(browser_window *w, uint64_t now)` |
| `paint_media_bar` | function | `gui/bui_mse.c:83` | `void paint_media_bar(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, dou...` |
| `paint_mse_frame` | function | `gui/bui_mse.c:33` | `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,                     doub...` |
| `video_display_size` | function | `gui/bui_mse.c:167` | `void video_display_size(const browser_window *w, const rd_block *blk, double box_w,              ...` |
| `video_row_rect` | function | `gui/bui_mse.c:194` | `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,        ...` |
| `GET` | function | `gui/bui_nav.c:1168` | `* the network under weaker rules than a GET (Zero Trust). */ void do_submit_post(browser_window *...` |
| `WIN_WAIT_MS` | macro | `gui/bui_nav.c:743` | `#define WIN_WAIT_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_nav.c:6` | `#define _GNU_SOURCE` |
| `apply_click_result` | function | `gui/bui_nav.c:821` | `int apply_click_result(browser_window *w, tab_page *page)` |
| `apply_history_ops` | function | `gui/bui_nav.c:254` | `void apply_history_ops(browser_window *w, const tab_page *page)` |
| `control_of_node` | function | `gui/bui_nav.c:902` | `static const rd_block *control_of_node(const browser_window *w, int node, int type)` |
| `coop_adopt` | function | `gui/bui_nav.c:392` | `void coop_adopt(browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url)` |
| `coop_keeps` | function | `gui/bui_nav.c:386` | `int coop_keeps(const browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const cha...` |
| `do_load_as` | function | `gui/bui_nav.c:31` | `void do_load_as(browser_window *w, const char *url, nav_cause why)` |
| `focus_follow_page` | function | `gui/bui_nav.c:805` | `void focus_follow_page(browser_window *w, dom_node_id node)` |
| `follow_link` | function | `gui/bui_nav.c:62` | `static void follow_link(browser_window *w, const char *href)` |
| `form_has_password` | function | `gui/bui_nav.c:910` | `static int form_has_password(const browser_window *w, int node)` |
| `frame_owner_tab` | function | `gui/bui_nav.c:378` | `static int frame_owner_tab(const browser_window *w, uint32_t uid)` |
| `frames_apply` | function | `gui/bui_nav.c:187` | `static void frames_apply(browser_window *w, const tab_page *page)` |
| `frames_drain` | function | `gui/bui_nav.c:173` | `void frames_drain(browser_window *w)` |
| `gesture` | function | `gui/bui_nav.c:591` | `* gesture (HTML 7.4.2.1), as in Firefox */ int owner = frame_owner_tab(w, self);` |
| `gui_frame_top_msg` | function | `gui/bui_nav.c:160` | `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` |
| `gui_frame_uid` | function | `gui/bui_nav.c:471` | `static uint32_t gui_frame_uid(void *ctx)` |
| `gui_frame_win` | function | `gui/bui_nav.c:479` | `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` |
| `gui_navigate` | function | `gui/bui_nav.c:325` | `browser_status gui_navigate(browser_window *w, const char *url)` |
| `gui_port_hook` | function | `gui/bui_nav.c:506` | `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` |
| `gui_ws_emit` | function | `gui/bui_nav.c:129` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)` |
| `has_live_popup` | function | `gui/bui_nav.c:717` | `static int has_live_popup(const browser_window *w, uint32_t uid)` |
| `history_step` | function | `gui/bui_nav.c:266` | `void history_step(browser_window *w, int steps)` |
| `input_at_point` | function | `gui/bui_nav.c:1139` | `const rd_block *input_at_point(browser_window *w, double px, double py)` |
| `input_default` | function | `gui/bui_nav.c:940` | `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` |
| `input_post` | function | `gui/bui_nav.c:930` | `void input_post(browser_window *w, iq_item *it)` |
| `input_pump` | function | `gui/bui_nav.c:920` | `void input_pump(browser_window *w)` |
| `key_wait_step` | function | `gui/bui_nav.c:983` | `int key_wait_step(browser_window *w, uint64_t now)` |
| `load` | function | `gui/bui_nav.c:71` | `* without a load (spec/anchor.md);` |
| `more` | function | `gui/bui_nav.c:756` | `* more (a reply, a close);` |
| `nav_by` | function | `gui/bui_nav.c:42` | `void nav_by(browser_window *w, const char *from, int trusted)` |
| `on_tab_async` | function | `gui/bui_nav.c:999` | `void on_tab_async(browser_window *w)` |
| `open_link_background` | function | `gui/bui_nav.c:99` | `void open_link_background(browser_window *w, const char *href)` |
| `page_render_caps` | function | `gui/bui_nav.c:333` | `static rdp_caps page_render_caps(const browser_window *w)` |
| `popup_open` | function | `gui/bui_nav.c:406` | `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token, const char...` |
| `reference` | function | `gui/bui_nav.c:23` | `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:  * hostile content...` |
| `refresh_fragment_target` | function | `gui/bui_nav.c:308` | `static void refresh_fragment_target(browser_window *w)` |
| `set_page_url` | function | `gui/bui_nav.c:122` | `void set_page_url(browser_window *w, const char *url)` |
| `settle_page` | function | `gui/bui_nav.c:1039` | `void settle_page(browser_window *w)` |
| `sf_ws_url_check` | function | `gui/bui_nav.c:224` | `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...` |
| `split3` | function | `gui/bui_nav.c:525` | `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,              ...` |
| `tab_index_of_uid` | function | `gui/bui_nav.c:339` | `int tab_index_of_uid(const browser_window *w, uint32_t uid)` |
| `tab_new_from_page` | function | `gui/bui_nav.c:49` | `static void tab_new_from_page(browser_window *w, const char *url, nav_cause why, const char *by)` |
| `tab_top_url` | function | `gui/bui_nav.c:349` | `static const char *tab_top_url(const browser_window *w, int idx)` |
| `url_trusted` | function | `gui/bui_nav.c:37` | `static int url_trusted(const browser_window *w, const char *url)` |
| `vcl_layout` | function | `gui/bui_nav.c:1057` | `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);` |
| `win_act_waits` | function | `gui/bui_nav.c:748` | `static int win_act_waits(browser_window *w, size_t i, int filling)` |
| `win_apply_ops` | function | `gui/bui_nav.c:441` | `static void win_apply_ops(browser_window *w, const tab_page *page)` |
| `win_apply_ops_as` | function | `gui/bui_nav.c:556` | `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...` |
| `win_background_ticks` | function | `gui/bui_nav.c:726` | `int win_background_ticks(browser_window *w, uint64_t now)` |
| `win_drain` | function | `gui/bui_nav.c:757` | `int win_drain(browser_window *w)` |
| `win_enqueue` | function | `gui/bui_nav.c:373` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, s...` |
| `win_enqueue_from` | function | `gui/bui_nav.c:355` | `static void win_enqueue_from(browser_window *w, int act, uint32_t dest, int kind, int id,        ...` |
| `win_enqueue_msg` | function | `gui/bui_nav.c:540` | `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` |
| `window_url` | function | `gui/bui_nav.c:430` | `static const char *window_url(const browser_window *w, uint32_t uid)` |
| `ws_apply_ops` | function | `gui/bui_nav.c:213` | `void ws_apply_ops(browser_window *w, const tab_page *page)` |
| `OUTER` | function | `gui/bui_oof.c:796` | `* are OUTER (margin) edges (fx_float_rect contract): outx is the border x, * so the right outer edge adds the right...` |
| `_GNU_SOURCE` | macro | `gui/bui_oof.c:6` | `#define _GNU_SOURCE` |
| `anchor` | function | `gui/bui_oof.c:1158` | `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...` |
| `band_common_box` | function | `gui/bui_oof.c:189` | `int band_common_box(const rd_doc *doc, size_t start, size_t end)` |
| `band_common_box_ex` | function | `gui/bui_oof.c:164` | `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)` |
| `band_is_one_float` | function | `gui/bui_oof.c:846` | `static int band_is_one_float(const rd_doc *doc, size_t i, size_t j)` |
| `band_parent_box` | function | `gui/bui_oof.c:157` | `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` |
| `block_box_around` | function | `gui/bui_oof.c:942` | `static int block_box_around(const rd_doc *doc, int id)` |
| `box_path_of` | function | `gui/bui_oof.c:20` | `int box_path_of(const rd_doc *doc, int block_id, int *out)` |
| `chain` | function | `gui/bui_oof.c:1024` | `* chain (the box that left the normal flow at this pen position);` |
| `cont_in_outer_float` | function | `gui/bui_oof.c:832` | `static int cont_in_outer_float(const rd_doc *doc, size_t i, size_t j, int cid)` |
| `context` | function | `gui/bui_oof.c:266` | `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...` |
| `first` | function | `gui/bui_oof.c:1328` | `* flush first (no-op when nothing is deferred). */ defer_flush(cr, w, L, &s, th, content_w, doc, &df);` |
| `flex_container_of` | function | `gui/bui_oof.c:90` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)` |
| `float_band_begin` | function | `gui/bui_oof.c:866` | `int float_band_begin(rc_state *s, const rd_doc *doc, size_t i, size_t j)` |
| `float_band_place` | function | `gui/bui_oof.c:873` | `void float_band_place(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_t...` |
| `float_goes_under` | function | `gui/bui_oof.c:856` | `static int float_goes_under(const rc_state *s, const rd_block *b)` |
| `float_leads_with_child` | function | `gui/bui_oof.c:276` | `static int float_leads_with_child(const rd_doc *doc, const rd_block *b)` |
| `flow` | function | `gui/bui_oof.c:701` | `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);` |
| `have` | function | `gui/bui_oof.c:1316` | `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...` |
| `inline` | function | `gui/bui_oof.c:1266` | `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...` |
| `inline_box_is_open` | function | `gui/bui_oof.c:84` | `int inline_box_is_open(const rc_state *s, int bid)` |
| `it` | function | `gui/bui_oof.c:720` | `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...` |
| `key` | function | `gui/bui_oof.c:1264` | `* founders splits by key (stories, rail, footer nav each take * their column);` |
| `layout_doc` | function | `gui/bui_oof.c:952` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,                        rc...` |
| `layout_float_band` | function | `gui/bui_oof.c:282` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,                       ...` |
| `oof_static_note` | function | `gui/bui_oof.c:98` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y)` |
| `oof_static_shift` | function | `gui/bui_oof.c:106` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)` |
| `oof_static_xy` | function | `gui/bui_oof.c:44` | `void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w,   ...` |
| `opens_bfc` | function | `gui/bui_oof.c:906` | `static int opens_bfc(const rd_doc *doc, const rc_state *s, int id)` |
| `opens_inline_block` | function | `gui/bui_oof.c:145` | `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)` |
| `rc_box_is_open` | function | `gui/bui_oof.c:77` | `int rc_box_is_open(const rc_state *s, int bid)` |
| `row` | function | `gui/bui_oof.c:270` | `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...` |
| `several` | function | `gui/bui_oof.c:783` | `* several (float_many 0), a band of more than one keeps advancing. spec/float.md 6b.3. */     if ...` |
| `standalone` | function | `gui/bui_oof.c:1332` | `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...` |
| `table_outer_box` | function | `gui/bui_oof.c:195` | `int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end)` |
| `trim_trailing_oof` | function | `gui/bui_oof.c:132` | `static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont)` |
| `whole` | function | `gui/bui_oof.c:499` | `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...` |
| `yet` | function | `gui/bui_oof.c:815` | `* does not carry yet (WPT flex-abspos-staticpos-*). */ int runs_share_float(const rd_doc *doc, si...` |
| `PMU_CHECK_W` | macro | `gui/bui_pagemenu.c:16` | `#define PMU_CHECK_W` |
| `PMU_EXT_ROWS` | macro | `gui/bui_pagemenu.c:20` | `#define PMU_EXT_ROWS` |
| `PMU_FONT` | macro | `gui/bui_pagemenu.c:14` | `#define PMU_FONT` |
| `PMU_INDENT` | macro | `gui/bui_pagemenu.c:17` | `#define PMU_INDENT` |
| `PMU_MAX_W` | macro | `gui/bui_pagemenu.c:19` | `#define PMU_MAX_W` |
| `PMU_MIN_W` | macro | `gui/bui_pagemenu.c:18` | `#define PMU_MIN_W` |
| `PMU_PAD` | macro | `gui/bui_pagemenu.c:15` | `#define PMU_PAD` |
| `_GNU_SOURCE` | macro | `gui/bui_pagemenu.c:5` | `#define _GNU_SOURCE` |
| `click_of` | function | `gui/bui_pagemenu.c:48` | `static xu_ctx click_of(const struct page_menu *m)` |
| `fetchable` | function | `gui/bui_pagemenu.c:105` | `static int fetchable(const char *url)` |
| `field_focus` | function | `gui/bui_pagemenu.c:107` | `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was)` |
| `fill` | function | `gui/bui_pagemenu.c:53` | `static void fill(browser_window *w, struct page_menu *m, pm_ctx *c, size_t only)` |
| `image_address` | function | `gui/bui_pagemenu.c:98` | `static char *image_address(const browser_window *w, const char *src)` |
| `link_address` | function | `gui/bui_pagemenu.c:89` | `static char *link_address(const browser_window *w, const char *href)` |
| `open_chrome` | function | `gui/bui_pagemenu.c:133` | `static void open_chrome(browser_window *w, struct page_menu *m)` |
| `page_hears` | function | `gui/bui_pagemenu.c:130` | `static int page_hears(const browser_window *w)` |
| `page_menu` | struct | `gui/bui_pagemenu.c:22` | `` |
| `pagemenu_allowed` | function | `gui/bui_pagemenu.c:231` | `void pagemenu_allowed(browser_window *w, int prevented)` |
| `pagemenu_close` | function | `gui/bui_pagemenu.c:36` | `void pagemenu_close(browser_window *w)` |
| `pagemenu_key` | function | `gui/bui_pagemenu.c:323` | `int pagemenu_key(browser_window *w, xkb_keysym_t sym)` |
| `pagemenu_motion` | function | `gui/bui_pagemenu.c:313` | `int pagemenu_motion(browser_window *w, double x, double y)` |
| `pagemenu_open` | function | `gui/bui_pagemenu.c:159` | `void pagemenu_open(browser_window *w, double x, double y, int force)` |
| `pagemenu_paint` | function | `gui/bui_pagemenu.c:341` | `void pagemenu_paint(cairo_t *cr, browser_window *w)` |
| `pagemenu_press` | function | `gui/bui_pagemenu.c:300` | `int pagemenu_press(browser_window *w, double x, double y)` |
| `pagemenu_release` | function | `gui/bui_pagemenu.c:224` | `void pagemenu_release(browser_window *w, double x, double y)` |
| `pagemenu_shown` | function | `gui/bui_pagemenu.c:298` | `int pagemenu_shown(const browser_window *w)` |
| `pagemenu_step` | function | `gui/bui_pagemenu.c:238` | `int pagemenu_step(browser_window *w, uint64_t now)` |
| `place` | function | `gui/bui_pagemenu.c:83` | `static void place(const browser_window *w, const struct page_menu *m, pm_box *b)` |
| `search_for` | function | `gui/bui_pagemenu.c:245` | `static void search_for(browser_window *w, const char *text)` |
| `take` | function | `gui/bui_pagemenu.c:254` | `static void take(browser_window *w, int row)` |
| `tell_page` | function | `gui/bui_pagemenu.c:118` | `static void tell_page(browser_window *w, dom_node_id node, const char *type, double x, double y)` |
| `_GNU_SOURCE` | macro | `gui/bui_paint.c:6` | `#define _GNU_SOURCE` |
| `align_inline_boxes` | function | `gui/bui_paint.c:36` | `void align_inline_boxes(rc_layout *L, double content_w)` |
| `atom_hosts_offset` | function | `gui/bui_paint.c:24` | `static double atom_hosts_offset(const rc_layout *L, int row, double content_w)` |
| `bg` | function | `gui/bui_paint.c:974` | `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);` |
| `box_path` | function | `gui/bui_paint.c:108` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `box_shadow_layers` | function | `gui/bui_paint.c:121` | `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` |
| `bui_grad_color_at` | function | `gui/bui_paint.c:333` | `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,                    ...` |
| `bui_paint_conic` | function | `gui/bui_paint.c:376` | `static void bui_paint_conic(cairo_t *cr, double x, double y, double w, double h,                 ...` |
| `cairo_set_dash` | function | `gui/bui_paint.c:651` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:654` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:724` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:726` | `cairo_set_dash(cr, (double[])` |
| `conic_turn` | function | `gui/bui_paint.c:362` | `static double conic_turn(double dx, double dy)` |
| `cr_mask_cache` | function | `gui/bui_paint.c:145` | `static mkc_cache *cr_mask_cache(cairo_t *cr)` |
| `exactly` | function | `gui/bui_paint.c:747` | `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...` |
| `fip_clear_hits` | function | `gui/bui_paint.c:812` | `void fip_clear_hits(browser_window *w)` |
| `fip_collect` | function | `gui/bui_paint.c:829` | `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,      ...` |
| `fip_hit_cmp` | function | `gui/bui_paint.c:823` | `static int fip_hit_cmp(const void *a, const void *b)` |
| `fip_lower` | function | `gui/bui_paint.c:780` | `static size_t fip_lower(const browser_window *w, uintptr_t addr)` |
| `fip_paint_frag` | function | `gui/bui_paint.c:791` | `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,               ...` |
| `fip_reveal` | function | `gui/bui_paint.c:901` | `void fip_reveal(browser_window *w, double content_h)` |
| `fip_sync` | function | `gui/bui_paint.c:851` | `void fip_sync(browser_window *w, const rc_layout *L)` |
| `first_layer_geo` | function | `gui/bui_paint.c:418` | `static void first_layer_geo(const rc_box *bx, int geo[CSS_MASK_GEO_N])` |
| `grad_stop` | function | `gui/bui_paint.c:318` | `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` |
| `ov_box_clips` | function | `gui/bui_paint.c:1145` | `int ov_box_clips(const pv_box_def *d)` |
| `paint_bg_layer` | function | `gui/bui_paint.c:429` | `static void paint_bg_layer(cairo_t *cr, const int geo[CSS_MASK_GEO_N], const ui_bg_image *img,   ...` |
| `paint_box_decoration` | function | `gui/bui_paint.c:561` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,                   ...` |
| `paint_box_shadow_layer` | function | `gui/bui_paint.c:223` | `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,          ...` |
| `paint_content_row` | function | `gui/bui_paint.c:911` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,                       ...` |
| `paint_content_row_ex` | function | `gui/bui_paint.c:917` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,                    ...` |
| `paint_deco_line` | function | `gui/bui_paint.c:690` | `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,                        ...` |
| `paint_gradient_fill` | function | `gui/bui_paint.c:475` | `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,               ...` |
| `paint_gradient_tiled` | function | `gui/bui_paint.c:520` | `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, const int geo[CSS_MASK_GEO_N], do...` |
| `paint_inline_replaced` | function | `gui/bui_paint.c:736` | `static void paint_inline_replaced(cairo_t *cr, browser_window *w,                                ...` |
| `rect` | function | `gui/bui_paint.c:287` | `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...` |
| `row_align_offset` | function | `gui/bui_paint.c:17` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` |
| `shadow_mask_surface` | function | `gui/bui_paint.c:183` | `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` |
| `snap_to_device` | function | `gui/bui_paint.c:549` | `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)` |
| `text` | function | `gui/bui_paint.c:291` | `* fill and gradient text (2026-07-19). */ cairo_pattern_t *bui_linear_grad(double x, double y, do...` |
| `upstream` | function | `gui/bui_paint.c:78` | `* upstream (see spec/css.md). */ void box_path4(cairo_t *cr, double x, double y, double w, double...` |
| `_GNU_SOURCE` | macro | `gui/bui_pane.c:5` | `#define _GNU_SOURCE` |
| `doc_pane` | struct | `gui/bui_pane.c:12` | `` |
| `drop_layout` | function | `gui/bui_pane.c:37` | `static void drop_layout(doc_pane *p)` |
| `focused_field` | function | `gui/bui_pane.c:100` | `static tf_field *focused_field(doc_pane *p)` |
| `follow_focus` | function | `gui/bui_pane.c:87` | `static void follow_focus(doc_pane *p, dom_node_id focus, size_t tail)` |
| `lay_out` | function | `gui/bui_pane.c:66` | `static void lay_out(doc_pane *p)` |
| `paint_thumb` | function | `gui/bui_pane.c:143` | `static void paint_thumb(cairo_t *cr, const doc_pane *p)` |
| `pane_caret` | function | `gui/bui_pane.c:129` | `void pane_caret(doc_pane *p, int delta, int edge)` |
| `pane_focus` | function | `gui/bui_pane.c:126` | `void pane_focus(doc_pane *p, dom_node_id focus)` |
| `pane_focused` | function | `gui/bui_pane.c:127` | `dom_node_id pane_focused(const doc_pane *p)` |
| `pane_free` | function | `gui/bui_pane.c:44` | `void pane_free(doc_pane *p)` |
| `pane_geometry` | function | `gui/bui_pane.c:212` | `void pane_geometry(const doc_pane *p, jg_table *g)` |
| `pane_height` | function | `gui/bui_pane.c:137` | `int pane_height(const doc_pane *p)` |
| `pane_hit` | function | `gui/bui_pane.c:168` | `void pane_hit(doc_pane *p, double x, double y, doc_hit *out)` |
| `pane_new` | function | `gui/bui_pane.c:22` | `doc_pane *pane_new(int view_w, int view_h)` |
| `pane_paint` | function | `gui/bui_pane.c:151` | `cairo_surface_t *pane_paint(doc_pane *p)` |
| `pane_ready` | function | `gui/bui_pane.c:64` | `int pane_ready(const doc_pane *p)` |
| `pane_select` | function | `gui/bui_pane.c:180` | `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw...` |
| `pane_set` | function | `gui/bui_pane.c:105` | `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void ...` |
| `pane_set_fonts` | function | `gui/bui_pane.c:55` | `void pane_set_fonts(doc_pane *p, pgl_fonts *f)` |
| `pane_wheel` | function | `gui/bui_pane.c:195` | `int pane_wheel(doc_pane *p, double x, double y, double delta)` |
| `SET_CARET_W` | macro | `gui/bui_panel.c:18` | `#define SET_CARET_W` |
| `SET_CTL_R` | macro | `gui/bui_panel.c:16` | `#define SET_CTL_R` |
| `SET_DIM` | macro | `gui/bui_panel.c:17` | `#define SET_DIM` |
| `SET_FIELD_PAD` | macro | `gui/bui_panel.c:19` | `#define SET_FIELD_PAD` |
| `SET_PI` | macro | `gui/bui_panel.c:20` | `#define SET_PI` |
| `SET_RADIUS` | macro | `gui/bui_panel.c:15` | `#define SET_RADIUS` |
| `_GNU_SOURCE` | macro | `gui/bui_panel.c:7` | `#define _GNU_SOURCE` |
| `advance` | function | `gui/bui_panel.c:32` | `static double advance(cairo_t *cr, const char *s, size_t n)` |
| `check_mark` | function | `gui/bui_panel.c:153` | `static void check_mark(cairo_t *cr, double x, double cy)` |
| `draw_label` | function | `gui/bui_panel.c:138` | `static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align)` |
| `draw_label` | function | `gui/bui_panel.c:308` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_panel.c:359` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_panel.c:375` | `draw_label(cr, it->sub, (stp_rect)` |
| `draw_label` | function | `gui/bui_panel.c:378` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_panel.c:414` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_panel.c:416` | `draw_label(cr, it->sub, (stp_rect)` |
| `draw_text` | function | `gui/bui_panel.c:118` | `static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f)` |
| `field_shift` | function | `gui/bui_panel.c:52` | `static double field_shift(cairo_t *cr, const tf_field *f, double room)` |
| `ink` | function | `gui/bui_panel.c:115` | `static void ink(cairo_t *cr, ui_rgb c, double a)` |
| `line_icon` | function | `gui/bui_panel.c:165` | `static void line_icon(cairo_t *cr, int c, double x, double y)` |
| `paint_field` | function | `gui/bui_panel.c:248` | `static void paint_field(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_item *it)` |
| `paint_item` | function | `gui/bui_panel.c:283` | `static void paint_item(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_item *it)` |
| `panel_caret` | function | `gui/bui_panel.c:63` | `void panel_caret(browser_window *w, panel_ui *p, const stp_item *it, double x)` |
| `panel_edit` | function | `gui/bui_panel.c:87` | `int panel_edit(tf_field *f, xkb_keysym_t sym, const char *utf8, int n)` |
| `panel_field` | function | `gui/bui_panel.c:478` | `tf_field *panel_field(browser_window *w)` |
| `panel_field_changed` | function | `gui/bui_panel.c:485` | `void panel_field_changed(browser_window *w)` |
| `panel_focus` | function | `gui/bui_panel.c:57` | `void panel_focus(panel_ui *p, int act, int arg, int ring)` |
| `panel_focus_search` | function | `gui/bui_panel.c:474` | `void panel_focus_search(browser_window *w)` |
| `panel_hover` | function | `gui/bui_panel.c:466` | `int panel_hover(browser_window *w, double x, double y)` |
| `panel_items` | function | `gui/bui_panel.c:428` | `void panel_items(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l)` |
| `panel_key` | function | `gui/bui_panel.c:470` | `int panel_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)` |
| `panel_measure` | function | `gui/bui_panel.c:43` | `double panel_measure(void *ctx, const char *s, size_t n, stp_font f)` |
| `panel_page` | function | `gui/bui_panel.c:432` | `void panel_page(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l, dou...` |
| `panel_paint` | function | `gui/bui_panel.c:458` | `void panel_paint(cairo_t *cr, browser_window *w, double top, double h)` |
| `panel_point` | function | `gui/bui_panel.c:81` | `int panel_point(browser_window *w, panel_ui *p, const stp_item *it)` |
| `panel_press` | function | `gui/bui_panel.c:462` | `void panel_press(browser_window *w, double x, double y)` |
| `panel_reveal` | function | `gui/bui_panel.c:102` | `void panel_reveal(browser_window *w, const panel_ui *p, const stp_layout *l)` |
| `panel_shown` | function | `gui/bui_panel.c:454` | `int panel_shown(const browser_window *w)` |
| `set_rgb` | function | `gui/bui_panel.c:349` | `set_rgb(cr, strong ? (ui_rgb)` |
| `use_font` | function | `gui/bui_panel.c:26` | `static void use_font(cairo_t *cr, stp_font f)` |
| `PK_FONT` | macro | `gui/bui_picker.c:15` | `#define PK_FONT` |
| `PK_MAX_ENTRIES` | macro | `gui/bui_picker.c:12` | `#define PK_MAX_ENTRIES` |
| `PK_MAX_PICKED` | macro | `gui/bui_picker.c:13` | `#define PK_MAX_PICKED` |
| `PK_MAX_PLACES` | macro | `gui/bui_picker.c:14` | `#define PK_MAX_PLACES` |
| `PK_TWICE_MS` | macro | `gui/bui_picker.c:17` | `#define PK_TWICE_MS` |
| `PK_TYPE_MS` | macro | `gui/bui_picker.c:16` | `#define PK_TYPE_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_picker.c:5` | `#define _GNU_SOURCE` |
| `accept_selection` | function | `gui/bui_picker.c:192` | `static void accept_selection(browser_window *w)` |
| `add_place` | function | `gui/bui_picker.c:100` | `static void add_place(struct picker_ui *p, const char *label, const char *path)` |
| `by_order` | function | `gui/bui_picker.c:58` | `static int by_order(const void *a, const void *b)` |
| `drop_entries` | function | `gui/bui_picker.c:47` | `static void drop_entries(struct picker_ui *p)` |
| `find_places` | function | `gui/bui_picker.c:111` | `static void find_places(struct picker_ui *p)` |
| `finish` | function | `gui/bui_picker.c:153` | `static void finish(browser_window *w, char **paths, size_t n)` |
| `free_picker` | function | `gui/bui_picker.c:140` | `static void free_picker(browser_window *w)` |
| `go` | function | `gui/bui_picker.c:61` | `static int go(browser_window *w, const char *dir)` |
| `go_up` | function | `gui/bui_picker.c:212` | `static void go_up(browser_window *w)` |
| `icon` | function | `gui/bui_picker.c:376` | `static void icon(cairo_t *cr, const ui_theme *th, double x, double cy, int dir)` |
| `ink` | function | `gui/bui_picker.c:346` | `static void ink(cairo_t *cr, const ui_theme *th, double a)` |
| `label` | type_alias | `gui/bui_picker.c:18` | `typedef struct pk_place { char label[64];` |
| `layout_of` | function | `gui/bui_picker.c:42` | `static int layout_of(const browser_window *w, fpk_layout *l)` |
| `open_file_dialog` | function | `gui/bui_picker.c:541` | `void open_file_dialog(browser_window *w)` |
| `open_picked` | function | `gui/bui_picker.c:530` | `static void open_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` |
| `paint_rows` | function | `gui/bui_picker.c:411` | `static void paint_rows(cairo_t *cr, const ui_theme *th, const struct picker_ui *p, const fpk_layo...` |
| `picker_cancel` | function | `gui/bui_picker.c:166` | `void picker_cancel(browser_window *w)` |
| `picker_free` | function | `gui/bui_picker.c:148` | `void picker_free(browser_window *w)` |
| `picker_hover` | function | `gui/bui_picker.c:277` | `int picker_hover(browser_window *w, double x, double y)` |
| `picker_key` | function | `gui/bui_picker.c:307` | `int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)` |
| `picker_open` | function | `gui/bui_picker.c:168` | `void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int mu...` |
| `picker_paint` | function | `gui/bui_picker.c:449` | `void picker_paint(cairo_t *cr, browser_window *w)` |
| `picker_press` | function | `gui/bui_picker.c:243` | `int picker_press(browser_window *w, double x, double y, int ctrl, int shift)` |
| `picker_shown` | function | `gui/bui_picker.c:150` | `int picker_shown(const browser_window *w)` |
| `picker_ui` | struct | `gui/bui_picker.c:21` | `` |
| `picker_wheel` | function | `gui/bui_picker.c:295` | `int picker_wheel(browser_window *w, double delta)` |
| `pk_place` | struct | `gui/bui_picker.c:19` | `` |
| `push_button` | function | `gui/bui_picker.c:398` | `static void push_button(cairo_t *cr, const ui_theme *th, chl_rect r, const char *s, int primary, ...` |
| `put` | function | `gui/bui_picker.c:351` | `static void put(cairo_t *cr, chl_rect r, const char *s, int at_start)` |
| `put` | function | `gui/bui_picker.c:408` | `put(cr, (chl_rect)` |
| `put` | function | `gui/bui_picker.c:427` | `put(cr, (chl_rect)` |
| `put` | function | `gui/bui_picker.c:432` | `put(cr, (chl_rect)` |
| `put` | function | `gui/bui_picker.c:485` | `put(cr, (chl_rect)` |
| `put` | function | `gui/bui_picker.c:494` | `put(cr, (chl_rect)` |
| `put` | function | `gui/bui_picker.c:518` | `put(cr, (chl_rect)` |
| `take` | function | `gui/bui_picker.c:225` | `static void take(browser_window *w, long row, int ctrl, int shift)` |
| `_GNU_SOURCE` | macro | `gui/bui_popup.c:7` | `#define _GNU_SOURCE` |
| `action_ext` | function | `gui/bui_popup.c:39` | `size_t action_ext(const browser_window *w, int k)` |
| `ext_action_count` | function | `gui/bui_popup.c:49` | `int ext_action_count(const browser_window *w)` |
| `ext_action_name` | function | `gui/bui_popup.c:55` | `const char *ext_action_name(const browser_window *w, int k)` |
| `ext_panel` | struct | `gui/bui_popup.c:15` | `` |
| `ext_panel_action` | function | `gui/bui_popup.c:60` | `int ext_panel_action(const browser_window *w)` |
| `ext_panel_async` | function | `gui/bui_popup.c:348` | `void ext_panel_async(browser_window *w)` |
| `ext_panel_close` | function | `gui/bui_popup.c:195` | `void ext_panel_close(browser_window *w)` |
| `ext_panel_cursor` | function | `gui/bui_popup.c:476` | `int ext_panel_cursor(const browser_window *w)` |
| `ext_panel_deliver` | function | `gui/bui_popup.c:250` | `int ext_panel_deliver(browser_window *w, fetch_job *j)` |
| `ext_panel_editing` | function | `gui/bui_popup.c:519` | `int ext_panel_editing(const browser_window *w)` |
| `ext_panel_event` | function | `gui/bui_popup.c:322` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)` |
| `ext_panel_fd` | function | `gui/bui_popup.c:336` | `int ext_panel_fd(const browser_window *w)` |
| `ext_panel_key` | function | `gui/bui_popup.c:494` | `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text)` |
| `ext_panel_motion` | function | `gui/bui_popup.c:455` | `int ext_panel_motion(browser_window *w, double px, double py)` |
| `ext_panel_open` | function | `gui/bui_popup.c:217` | `void ext_panel_open(browser_window *w, int action)` |
| `ext_panel_owns` | function | `gui/bui_popup.c:276` | `int ext_panel_owns(const browser_window *w, uint32_t uid)` |
| `ext_panel_paint` | function | `gui/bui_popup.c:523` | `void ext_panel_paint(cairo_t *cr, browser_window *w)` |
| `ext_panel_press` | function | `gui/bui_popup.c:407` | `int ext_panel_press(browser_window *w, double px, double py)` |
| `ext_panel_release` | function | `gui/bui_popup.c:434` | `int ext_panel_release(browser_window *w, double px, double py)` |
| `ext_panel_select` | function | `gui/bui_popup.c:313` | `void ext_panel_select(browser_window *w, dom_node_id node, int option)` |
| `ext_panel_step` | function | `gui/bui_popup.c:383` | `void ext_panel_step(browser_window *w)` |
| `ext_panel_timeout` | function | `gui/bui_popup.c:377` | `int ext_panel_timeout(const browser_window *w, uint64_t now)` |
| `ext_panel_uid` | function | `gui/bui_popup.c:272` | `uint32_t ext_panel_uid(const browser_window *w, size_t ext)` |

Next: [SYMBOLS_p5.md](SYMBOLS_p5.md)
