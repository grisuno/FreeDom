# Subsystem: gui (page 3 of 6)
Previous: [KB_gui_p2.md](KB_gui_p2.md)

## gui/bui_layout.h
- Doc: rc_box: One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with...
- Layer: presentation
- Language: h
- Symbols:
  - `rc_frag` (struct, line 23)
  - `rc_row` (struct, line 94)
  - `rc_box` (struct, line 124)
  - `rc_oof_sub` (struct, line 193)
  - `rc_table_ctx` (struct, line 197)
  - `rc_grow_item` (struct, line 207)
  - `rc_grow_cont` (struct, line 214)
  - `rc_layout` (struct, line 222)
  - `rc_oof_sub` (struct, line 288)
  - `rc_open_box` (struct, line 298)
  - `rc_ibox` (struct, line 354)
  - `rc_state` (struct, line 410)
  - `rc_ext` (struct, line 516)
  - `item_sides` (struct, line 558)
  - `rc_defer_col` (struct, line 623)
  - `rc_defer` (struct, line 630)
  - `bui_mask_ctx` (struct, line 680)
  - `screen_flow_ctx` (struct, line 693)
  - `frame_undo` (struct, line 710)
  - `png_flow_ctx` (struct, line 742)
  - `frag_hit` (struct, line 757)
  - `frame_tgt` (struct, line 766)
  - `freebug_window` (struct, line 795)
  - `rc_rowkind` (enum, line 92)
  - `font_size` (type_alias, line 22) `typedef struct rc_frag { double x, width, font_size;`
  - `kind` (type_alias, line 93) `typedef struct rc_row { rc_rowkind kind;`
  - `h` (type_alias, line 124) `typedef struct rc_box { double x, top, w, h;`
  - `cid` (type_alias, line 197) `typedef struct rc_table_ctx { int cid;`
  - `noof` (type_alias, line 207) `typedef struct rc_grow_item { size_t row0, nrow, box0, nbox, oof0, noof;`
  - `cont_id` (type_alias, line 214) `typedef struct rc_grow_cont { int cont_id;`
  - `block_id` (type_alias, line 298) `typedef struct rc_open_box { int block_id;`
  - `col_founder_box` (type_alias, line 409) `typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box...`
  - `family` (type_alias, line 516) `typedef struct rc_ext { int family;`
  - `mr` (type_alias, line 558) `typedef struct item_sides { double ml, mr;`
  - `key` (type_alias, line 623) `typedef struct rc_defer_col { int key;`
  - `col` (type_alias, line 630) `typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];`
  - `node` (type_alias, line 756) `typedef struct frag_hit { dom_node_id node;`
  - `uid` (type_alias, line 766) `typedef struct frame_tgt { uint32_t uid;`
  - `smaller` (function, line 153) `* size when the content is smaller (height) or wider (min-width);`
  - `it` (function, line 582) `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);`
  - `FREEDOM_BUI_LAYOUT_H` (macro, line 7) `#define FREEDOM_BUI_LAYOUT_H`
  - `RC_TABLE_SOLVED_N` (macro, line 204) `#define RC_TABLE_SOLVED_N`
  - `RC_IBOX_MAX` (macro, line 395) `#define RC_IBOX_MAX`
  - `RC_BOX_STACK_MAX` (macro, line 397) `#define RC_BOX_STACK_MAX`
  - `RC_FLOAT_MAX` (macro, line 401) `#define RC_FLOAT_MAX`
  - `RC_FLOAT_FIT_MIN` (macro, line 408) `#define RC_FLOAT_FIT_MIN`
  - `RC_GLUE_TAIL_MAX` (macro, line 552) `#define RC_GLUE_TAIL_MAX`
  - `FLEX_MEASURE_W` (macro, line 568) `#define FLEX_MEASURE_W`
  - `FLEX_MIN_MEASURE_W` (macro, line 573) `#define FLEX_MIN_MEASURE_W`
  - `BALANCE_MAX_LINES` (macro, line 578) `#define BALANCE_MAX_LINES`
  - `RC_ATOM_SCAN` (macro, line 586) `#define RC_ATOM_SCAN`
  - `RC_COL_FREE_MAX` (macro, line 597) `#define RC_COL_FREE_MAX`
  - `RC_MAX_OUT_OF_FLOW` (macro, line 602) `#define RC_MAX_OUT_OF_FLOW`
  - `RC_OOF_PENDING` (macro, line 607) `#define RC_OOF_PENDING`
  - `RC_DEFER_COLS` (macro, line 621) `#define RC_DEFER_COLS`
  - `RC_DEFER_RANGES` (macro, line 622) `#define RC_DEFER_RANGES`
  - `RC_DEFER_BAND_RUNS` (macro, line 655) `#define RC_DEFER_BAND_RUNS`
  - `RC_IBOX_ALIGN_SLACK` (macro, line 661) `#define RC_IBOX_ALIGN_SLACK`
  - `BUI_CONIC_SLICES` (macro, line 663) `#define BUI_CONIC_SLICES`
  - `ROW_PAINT_ALL` (macro, line 665) `#define ROW_PAINT_ALL`
  - `ROW_PAINT_BAND` (macro, line 666) `#define ROW_PAINT_BAND`
  - `ROW_PAINT_CONTENT` (macro, line 667) `#define ROW_PAINT_CONTENT`
  - `OV_MAX_DEPTH` (macro, line 670) `#define OV_MAX_DEPTH`
  - `PDF_PAGE_W` (macro, line 718) `#define PDF_PAGE_W`
  - `PDF_PAGE_H` (macro, line 719) `#define PDF_PAGE_H`
  - `PDF_MARGIN` (macro, line 720) `#define PDF_MARGIN`
  - `PNG_PAGE_W` (macro, line 726) `#define PNG_PAGE_W`
  - `PNG_MARGIN` (macro, line 737) `#define PNG_MARGIN`
  - `PNG_MAX_H` (macro, line 738) `#define PNG_MAX_H`
  - `FRAME_BOX_MAX` (macro, line 751) `#define FRAME_BOX_MAX`
  - `BOX_HIT_MAX` (macro, line 762) `#define BOX_HIT_MAX`
  - `FBW_W` (macro, line 781) `#define FBW_W`
  - `FBW_H` (macro, line 782) `#define FBW_H`
  - `FBW_HEADER` (macro, line 783) `#define FBW_HEADER`
  - `FBW_TABBAR` (macro, line 784) `#define FBW_TABBAR`
  - `FBW_TOP` (macro, line 785) `#define FBW_TOP`
  - `FBW_TAB_PAD` (macro, line 786) `#define FBW_TAB_PAD`
  - `FBW_PAD` (macro, line 787) `#define FBW_PAD`
  - `FBW_LINE` (macro, line 788) `#define FBW_LINE`
  - `FBW_GUTTER` (macro, line 789) `#define FBW_GUTTER`
  - `FBW_MIN_SPLIT` (macro, line 790) `#define FBW_MIN_SPLIT`
  - `FBW_MAX_SPLIT` (macro, line 791) `#define FBW_MAX_SPLIT`
  - `FBW_COPY_BTN_W` (macro, line 792) `#define FBW_COPY_BTN_W`
  - `FBW_COPY_BTN_H` (macro, line 793) `#define FBW_COPY_BTN_H`
  - `TIMING_QUIET_MS` (macro, line 826) `#define TIMING_QUIET_MS`
  - `GUI_EVAL_DEFAULT_AFTER_MS` (macro, line 834) `#define GUI_EVAL_DEFAULT_AFTER_MS`
- Depends on: `gui/bui_window.h`
- Imported by: `gui/bui_shared.h`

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
  - `list_text` (function, line 147) `static char *list_text(const char *path)`
  - `list_replace` (function, line 161) `static int list_replace(const char *path, const char *txt)`
  - `reload_host_list` (function, line 183) `static void reload_host_list(browser_window *w, int sel)`
  - `rewrite_list` (function, line 196) `static int rewrite_list(const char *file, const char *host, he_edit op)`
  - `host_list_edit` (function, line 215) `int host_list_edit(browser_window *w, int sel, const char *host, int add)`
  - `add_current_host_to_list` (function, line 270) `int add_current_host_to_list(browser_window *w, int sel)`
  - `load_favorites` (function, line 303) `void load_favorites(browser_window *w)`
  - `omni_refresh` (function, line 340) `void omni_refresh(browser_window *w)`
  - `profile_sync` (function, line 371) `void profile_sync(browser_window *w)`
  - `remember_visit` (function, line 388) `void remember_visit(browser_window *w, const char *url)`
  - `bookmark_star_state` (function, line 397) `int bookmark_star_state(const browser_window *w)`
  - `bookmark_toggle_current` (function, line 404) `void bookmark_toggle_current(browser_window *w)`
  - `proxy_addr_from_env` (function, line 428) `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...`
  - `init_net_config` (function, line 442) `void init_net_config(browser_window *w)`
  - `is_https_url` (function, line 452) `int is_https_url(const char *s)`
  - `is_http_url` (function, line 456) `static int is_http_url(const char *s)`
  - `host_from_url` (function, line 467) `int host_from_url(const char *url, char *out, size_t outsz)`
  - `toggle_fullscreen` (function, line 485) `void toggle_fullscreen(browser_window *w)`
  - `input_is_interactive` (function, line 500) `static int input_is_interactive(int input_type)`
  - `input_is_editable` (function, line 506) `int input_is_editable(int input_type)`
  - `free_inputs` (function, line 512) `static void free_inputs(browser_window *w)`
  - `free_images` (function, line 520) `void free_images(browser_window *w)`
  - `find_bg_image` (function, line 559) `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)`
  - `set_packed_rgba` (function, line 572) `void set_packed_rgba(cairo_t *cr, int col)`
  - `frame_auto_height` (function, line 580) `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...`
  - `image_display_size` (function, line 587) `int image_display_size(const browser_window *w, const rd_block *blk,
                            ...`
  - `placeholder_display_size` (function, line 664) `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
              ...`
  - `rebuild_inputs` (function, line 696) `void rebuild_inputs(browser_window *w)`
  - `refresh_inputs` (function, line 724) `void refresh_inputs(browser_window *w, const rd_doc *old_doc)`
  - `find_input_state` (function, line 754) `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)`
  - `set_doc` (function, line 762) `void set_doc(browser_window *w, rd_doc *d)`
  - `clear_doc` (function, line 769) `void clear_doc(browser_window *w)`
  - `load_requests_reset` (function, line 779) `void load_requests_reset(browser_window *w)`
  - `set_cache` (function, line 787) `void set_cache(browser_window *w, char *html, size_t len, const char *top)`
  - `img_css_w` (function, line 804) `uint32_t img_css_w(const tab_image *img)`
  - `img_css_h` (function, line 805) `uint32_t img_css_h(const tab_image *img)`
  - `surface_from_pixels` (function, line 807) `cairo_surface_t *surface_from_pixels(const tab_image *img)`
  - `fetch_follow_navigable` (function, line 866) `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                               ...`
  - `fetch_post_navigable` (function, line 872) `sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                 ...`
  - `page_host_allowlisted` (function, line 896) `int page_host_allowlisted(const browser_window *w)`
  - `ui_set_operator_insecure` (function, line 905) `void ui_set_operator_insecure(int on)`
  - `apply_operator_override` (function, line 906) `void apply_operator_override(sf_config *cfg)`
  - `aa_note` (function, line 916) `static void aa_note(browser_window *w, const char *abs, const char *host)`
  - `net_ctx_lock` (function, line 948) `void net_ctx_lock(browser_window *w)`
  - `net_ctx_unlock` (function, line 949) `void net_ctx_unlock(browser_window *w)`
  - `gui_sub_own` (function, line 952) `static int gui_sub_own(gui_sub_prep *p)`
  - `gui_sub_from` (function, line 967) `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)`
  - `ext_page_prepare` (function, line 982) `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)`
  - `gui_sub_prepare` (function, line 991) `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
  - `gui_sub_perform` (function, line 1035) `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...`
  - `gui_subresource_fetch` (function, line 1100) `int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                      ...`
  - `gui_net_ctx_free` (function, line 1114) `void gui_net_ctx_free(void *p)`
  - `gui_net_ctx_new` (function, line 1121) `gui_net_ctx *gui_net_ctx_new(browser_window *w)`
  - `gui_net_ctx_retire` (function, line 1135) `void gui_net_ctx_retire(gui_net_ctx *c)`
  - `gui_async_fetch` (function, line 1142) `int gui_async_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch` (function, line 1196) `int gui_image_fetch(void *vctx, const char *method, const char *url,
                           c...`
  - `gui_image_fetch_bg` (function, line 1211) `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                         ...`
  - `prepare_fetch` (function, line 1237) `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fe...`
  - `proxy` (function, line 439) `* and enable each proxy ("1" => the default port);`
  - `proceed` (function, line 1234) `* may proceed (cfg and pr->allowlisted are then set);`
  - `hb_is_allowlisted` (function, line 1291) `have_host && hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);`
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
  - `open_link_background` (function, line 82) `void open_link_background(browser_window *w, const char *href)`
  - `set_page_url` (function, line 105) `void set_page_url(browser_window *w, const char *url)`
  - `gui_ws_emit` (function, line 112) `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `gui_frame_top_msg` (function, line 143) `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)`
  - `frames_drain` (function, line 156) `void frames_drain(browser_window *w)`
  - `frames_apply` (function, line 170) `static void frames_apply(browser_window *w, const tab_page *page)`
  - `ws_apply_ops` (function, line 193) `void ws_apply_ops(browser_window *w, const tab_page *page)`
  - `apply_history_ops` (function, line 234) `void apply_history_ops(browser_window *w, const tab_page *page)`
  - `history_step` (function, line 246) `void history_step(browser_window *w, int steps)`
  - `refresh_fragment_target` (function, line 288) `static void refresh_fragment_target(browser_window *w)`
  - `gui_navigate` (function, line 305) `browser_status gui_navigate(browser_window *w, const char *url)`
  - `page_render_caps` (function, line 313) `static rdp_caps page_render_caps(const browser_window *w)`
  - `tab_index_of_uid` (function, line 319) `int tab_index_of_uid(const browser_window *w, uint32_t uid)`
  - `tab_top_url` (function, line 329) `static const char *tab_top_url(const browser_window *w, int idx)`
  - `win_enqueue` (function, line 335) `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,
                   ...`
  - `popup_open` (function, line 352) `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)`
  - `window_url` (function, line 368) `static const char *window_url(const browser_window *w, uint32_t uid)`
  - `frame_owner_tab` (function, line 380) `static int frame_owner_tab(const browser_window *w, uint32_t uid)`
  - `win_apply_ops` (function, line 388) `static void win_apply_ops(browser_window *w, const tab_page *page)`
  - `gui_frame_uid` (function, line 417) `static uint32_t gui_frame_uid(void *ctx)`
  - `gui_frame_win` (function, line 425) `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)`
  - `gui_port_hook` (function, line 452) `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...`
  - `split3` (function, line 471) `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...`
  - `win_enqueue_msg` (function, line 486) `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...`
  - `win_apply_ops_as` (function, line 502) `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
  - `has_live_popup` (function, line 620) `static int has_live_popup(const browser_window *w, uint32_t uid)`
  - `win_background_ticks` (function, line 629) `int win_background_ticks(browser_window *w, uint64_t now)`
  - `win_drain` (function, line 648) `void win_drain(browser_window *w)`
  - `focus_follow_page` (function, line 683) `void focus_follow_page(browser_window *w, dom_node_id node)`
  - `apply_click_result` (function, line 699) `int apply_click_result(browser_window *w, tab_page *page)`
  - `control_of_node` (function, line 778) `static const rd_block *control_of_node(const browser_window *w, int node, int type)`
  - `form_has_password` (function, line 786) `static int form_has_password(const browser_window *w, int node)`
  - `input_pump` (function, line 796) `void input_pump(browser_window *w)`
  - `input_post` (function, line 806) `void input_post(browser_window *w, iq_item *it)`
  - `input_default` (function, line 814) `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)`
  - `key_wait_step` (function, line 851) `int key_wait_step(browser_window *w, uint64_t now)`
  - `on_tab_async` (function, line 867) `void on_tab_async(browser_window *w)`
  - `settle_page` (function, line 907) `void settle_page(browser_window *w)`
  - `input_at_point` (function, line 1003) `const rd_block *input_at_point(browser_window *w, double px, double py)`
  - `GET` (function, line 1032) `* the network under weaker rules than a GET (Zero Trust). */
void do_submit_post(browser_window *...`
  - `load` (function, line 58) `* without a load (spec/anchor.md);`
  - `sf_ws_url_check` (function, line 204) `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...`
  - `more` (function, line 647) `* more (a reply, a close);`
  - `vcl_layout` (function, line 925) `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_oof.c
- Doc: box_path_of: Box path root..block_id via the box-def parent_id chain (root first), written into...
- Layer: utility
- Language: c
- Symbols:
  - `box_path_of` (function, line 19) `static int box_path_of(const rd_doc *doc, int block_id, int *out)`
  - `oof_static_xy` (function, line 39) `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
                     ...`
  - `rc_box_is_open` (function, line 69) `int rc_box_is_open(const rc_state *s, int bid)`
  - `flex_container_of` (function, line 75) `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)`
  - `oof_static_note` (function, line 83) `void oof_static_note(rc_layout *L, size_t bid, double x, double y)`
  - `oof_static_shift` (function, line 91) `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)`
  - `trim_trailing_oof` (function, line 117) `static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont)`
  - `opens_inline_block` (function, line 130) `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)`
  - `band_parent_box` (function, line 142) `static int band_parent_box(const rd_doc *doc, const rd_block *bk)`
  - `band_common_box_ex` (function, line 149) `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
  - `band_common_box` (function, line 174) `int band_common_box(const rd_doc *doc, size_t start, size_t end)`
  - `float_leads_with_child` (function, line 246) `static int float_leads_with_child(const rd_doc *doc, const rd_block *b)`
  - `layout_float_band` (function, line 252) `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                      ...`
  - `yet` (function, line 765) `* does not carry yet (WPT flex-abspos-staticpos-*). */
int runs_share_float(const rd_doc *doc, si...`
  - `layout_doc` (function, line 780) `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc...`
  - `context` (function, line 236) `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
  - `row` (function, line 240) `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...`
  - `whole` (function, line 459) `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...`
  - `flow` (function, line 658) `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);`
  - `it` (function, line 677) `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...`
  - `OUTER` (function, line 747) `* are OUTER (margin) edges (fx_float_rect contract): outx is the border x, * so the right outer edge adds the right...`
  - `chain` (function, line 843) `* chain (the box that left the normal flow at this pen position);`
  - `first` (function, line 939) `* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE...`
  - `anchor` (function, line 972) `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
  - `key` (function, line 1061) `* founders splits by key (stories, rail, footer nav each take * their column);`
  - `inline` (function, line 1063) `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
  - `have` (function, line 1104) `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
  - `standalone` (function, line 1126) `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`
  - `line` (function, line 1180) `* line (a dash at the top, a stray box after the last word). */ atom_first = (abd != NULL && ((abd->display ==...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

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
  - `box_path` (function, line 106) `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)`
  - `box_shadow_layers` (function, line 119) `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])`
  - `cr_mask_cache` (function, line 143) `static mkc_cache *cr_mask_cache(cairo_t *cr)`
  - `shadow_mask_surface` (function, line 181) `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)`
  - `paint_box_shadow_layer` (function, line 221) `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
  - `text` (function, line 289) `* fill and gradient text (2026-07-19). */
cairo_pattern_t *bui_linear_grad(double x, double y, do...`
  - `grad_stop` (function, line 316) `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)`
  - `bui_grad_color_at` (function, line 331) `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...`
  - `spaced` (function, line 362) `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
  - `paint_bg_layer` (function, line 395) `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...`
  - `paint_gradient_fill` (function, line 441) `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...`
  - `paint_gradient_tiled` (function, line 488) `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...`
  - `snap_to_device` (function, line 517) `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)`
  - `paint_box_decoration` (function, line 529) `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                  ...`
  - `cairo_set_dash` (function, line 636) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 639) `cairo_set_dash(cr, (double[])`
  - `paint_deco_line` (function, line 697) `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...`
  - `cairo_set_dash` (function, line 731) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 733) `cairo_set_dash(cr, (double[])`
  - `paint_inline_replaced` (function, line 743) `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...`
  - `fip_lower` (function, line 784) `static size_t fip_lower(const browser_window *w, uintptr_t addr)`
  - `fip_paint_frag` (function, line 795) `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...`
  - `fip_clear_hits` (function, line 816) `void fip_clear_hits(browser_window *w)`
  - `fip_hit_cmp` (function, line 827) `static int fip_hit_cmp(const void *a, const void *b)`
  - `fip_collect` (function, line 833) `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...`
  - `fip_sync` (function, line 855) `void fip_sync(browser_window *w, const rc_layout *L)`
  - `fip_reveal` (function, line 905) `void fip_reveal(browser_window *w, double content_h)`
  - `paint_content_row` (function, line 915) `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                      ...`
  - `paint_content_row_ex` (function, line 921) `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                   ...`
  - `ov_box_clips` (function, line 1134) `int ov_box_clips(const pv_box_def *d)`
  - `rect` (function, line 285) `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
  - `layer` (function, line 600) `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...`
  - `exactly` (function, line 754) `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
  - `bg` (function, line 976) `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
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
  - `repl_avail` (function, line 36) `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...`
  - `repl_edges_x` (function, line 48) `double repl_edges_x(const repl_edges *e)`
  - `repl_edges_y` (function, line 52) `double repl_edges_y(const repl_edges *e)`
  - `repl_ascent` (function, line 100) `double repl_ascent(const rd_block *b, double h, double font_px)`
  - `repl_fx_begin` (function, line 111) `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
       ...`
  - `repl_fx_end` (function, line 134) `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)`
  - `paint_svg_at` (function, line 143) `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...`
  - `replaced_current_color` (function, line 161) `static int replaced_current_color(const browser_window *w, const rd_block *blk)`
  - `paint_svg_box` (function, line 170) `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                         ...`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p4.md](KB_gui_p4.md)
