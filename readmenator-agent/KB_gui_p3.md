# Subsystem: gui (page 3 of 5)
Previous: [KB_gui_p2.md](KB_gui_p2.md)

## gui/bui_media.c
- Doc: v_read: EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error.
- Layer: utility
- Language: c
- Symbols:
  - `v_read` (function, line 35) `static int v_read(int fd, void *buf, size_t n)`
  - `dies` (function, line 63) `* child dies (exec failed, device busy, daemon absent) is detected on the
 * next PCM write (EPIP...`
  - `audio_spawn` (function, line 72) `static void audio_spawn(browser_window *w, int rate, int channels)`
  - `audio_mark_dead` (function, line 126) `static void audio_mark_dead(browser_window *w)`
  - `audio_write` (function, line 143) `static void audio_write(browser_window *w, const uint8_t *data, size_t len)`
  - `audio_stop` (function, line 158) `static void audio_stop(browser_window *w)`
  - `video_stop` (function, line 214) `void video_stop(browser_window *w)`
  - `video_feed_cancelled` (function, line 368) `static int video_feed_cancelled(void *ctx)`
  - `video_fetch_ex` (function, line 374) `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...`
  - `video_fetch` (function, line 389) `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
  - `video_play` (function, line 399) `int video_play(browser_window *w, const char *m3u8_url)`
  - `video_pipeline_up` (function, line 473) `static int video_pipeline_up(browser_window *w, size_t start_seg)`
  - `video_seek_to` (function, line 512) `void video_seek_to(browser_window *w, double t)`
  - `video_position_s` (function, line 520) `double video_position_s(const browser_window *w)`
  - `video_toggle_pause` (function, line 527) `void video_toggle_pause(browser_window *w)`
  - `video_stop` (function, line 542) `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
  - `video_draw_rect` (function, line 619) `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...`
  - `blit_video_frame` (function, line 658) `int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x, double...`
  - `paint_video_row` (function, line 686) `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
  - `row_line_slack` (function, line 757) `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)`
  - `bar` (function, line 3) `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...`
  - `video_feeder_thread` (function, line 12) `static void *video_feeder_thread(void *arg);`
  - `descriptors` (function, line 86) `* descriptors (especially the Wayland display fd) so the sink does * not corrupt the Wayland protocol connection —...`
  - `again` (function, line 167) `* before a respawn opens it again (the WNOHANG reap left the old * process alive long enough to make the new one...`
  - `hb_is_allowlisted` (function, line 360) `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);`
  - `blocking` (function, line 496) `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);`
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

## gui/bui_nav.c
- Doc: open_link_background: Middle-click / Ctrl+click on a link (Firefox): the target opens in a new...
- Layer: utility
- Language: c
- Symbols:
  - `reference` (function, line 23) `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:
 * hostile content...`
  - `follow_link` (function, line 30) `static void follow_link(browser_window *w, const char *href)`
  - `open_link_background` (function, line 69) `void open_link_background(browser_window *w, const char *href)`
  - `set_page_url` (function, line 92) `void set_page_url(browser_window *w, const char *url)`
  - `gui_ws_emit` (function, line 99) `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `gui_frame_top_msg` (function, line 130) `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)`
  - `frames_drain` (function, line 143) `void frames_drain(browser_window *w)`
  - `frames_apply` (function, line 157) `static void frames_apply(browser_window *w, const tab_page *page)`
  - `ws_apply_ops` (function, line 178) `void ws_apply_ops(browser_window *w, const tab_page *page)`
  - `apply_history_ops` (function, line 216) `void apply_history_ops(browser_window *w, const tab_page *page)`
  - `history_step` (function, line 228) `void history_step(browser_window *w, int steps)`
  - `refresh_fragment_target` (function, line 270) `static void refresh_fragment_target(browser_window *w)`
  - `gui_navigate` (function, line 287) `browser_status gui_navigate(browser_window *w, const char *url)`
  - `page_render_caps` (function, line 295) `static rdp_caps page_render_caps(const browser_window *w)`
  - `tab_index_of_uid` (function, line 301) `int tab_index_of_uid(const browser_window *w, uint32_t uid)`
  - `tab_top_url` (function, line 311) `static const char *tab_top_url(const browser_window *w, int idx)`
  - `win_enqueue` (function, line 317) `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,
                   ...`
  - `popup_open` (function, line 334) `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)`
  - `window_url` (function, line 350) `static const char *window_url(const browser_window *w, uint32_t uid)`
  - `frame_owner_tab` (function, line 362) `static int frame_owner_tab(const browser_window *w, uint32_t uid)`
  - `win_apply_ops` (function, line 370) `static void win_apply_ops(browser_window *w, const tab_page *page)`
  - `gui_frame_uid` (function, line 398) `static uint32_t gui_frame_uid(void *ctx)`
  - `gui_frame_win` (function, line 406) `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)`
  - `gui_port_hook` (function, line 427) `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...`
  - `split3` (function, line 446) `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...`
  - `win_enqueue_msg` (function, line 461) `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...`
  - `win_apply_ops_as` (function, line 477) `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
  - `has_live_popup` (function, line 593) `static int has_live_popup(const browser_window *w, uint32_t uid)`
  - `win_background_ticks` (function, line 602) `int win_background_ticks(browser_window *w, uint64_t now)`
  - `win_drain` (function, line 621) `void win_drain(browser_window *w)`
  - `apply_click_result` (function, line 645) `int apply_click_result(browser_window *w, tab_page *page)`
  - `control_of_node` (function, line 723) `static const rd_block *control_of_node(const browser_window *w, int node, int type)`
  - `form_has_password` (function, line 731) `static int form_has_password(const browser_window *w, int node)`
  - `input_pump` (function, line 741) `void input_pump(browser_window *w)`
  - `input_post` (function, line 751) `void input_post(browser_window *w, iq_item *it)`
  - `input_default` (function, line 759) `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)`
  - `key_wait_step` (function, line 786) `int key_wait_step(browser_window *w, uint64_t now)`
  - `on_tab_async` (function, line 802) `void on_tab_async(browser_window *w)`
  - `settle_page` (function, line 842) `void settle_page(browser_window *w)`
  - `input_at_point` (function, line 938) `const rd_block *input_at_point(browser_window *w, double px, double py)`
  - `GET` (function, line 962) `* the network under weaker rules than a GET (Zero Trust). */
void do_submit_post(browser_window *...`
  - `load` (function, line 45) `* without a load (spec/anchor.md);`
  - `sf_ws_url_check` (function, line 189) `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...`
  - `more` (function, line 620) `* more (a reply, a close);`
  - `vcl_layout` (function, line 860) `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_oof.c
- Doc: box_path_of: Box path root..block_id via the box-def parent_id chain (root first), written into...
- Layer: utility
- Language: c
- Symbols:
  - `box_path_of` (function, line 17) `static int box_path_of(const rd_doc *doc, int block_id, int *out)`
  - `oof_static_xy` (function, line 37) `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
                     ...`
  - `rc_box_is_open` (function, line 64) `static int rc_box_is_open(const rc_state *s, int bid)`
  - `band_parent_box` (function, line 72) `static int band_parent_box(const rd_doc *doc, const rd_block *bk)`
  - `band_common_box_ex` (function, line 79) `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
  - `band_common_box` (function, line 104) `int band_common_box(const rd_doc *doc, size_t start, size_t end)`
  - `block_in_table_caption` (function, line 174) `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)`
  - `defer_key_block` (function, line 189) `static int defer_key_block(const rd_block *bk)`
  - `defer_split` (function, line 221) `static int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,
                ...`
  - `defer_append` (function, line 377) `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
  - `float_founder_edges` (function, line 442) `static double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)`
  - `defer_col_shrink_w` (function, line 457) `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `defer_flush` (function, line 512) `static void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                     ...`
  - `layout_float_band` (function, line 815) `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                      ...`
  - `yet` (function, line 1301) `* does not carry yet (WPT flex-abspos-staticpos-*). */
static int runs_share_float(const rd_doc *...`
  - `layout_doc` (function, line 1316) `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc...`
  - `subtrees` (function, line 3) `* float bands and deferred subtrees (spec/float.md, spec/box_engine.md). */ #define _GNU_SOURCE #include...`
  - `context` (function, line 163) `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
  - `row` (function, line 167) `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...`
  - `beside` (function, line 331) `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
  - `width` (function, line 542) `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...`
  - `x` (function, line 594) `* reported x is already the BORDER x (the §7c.2 rule);`
  - `flow` (function, line 1190) `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);`
  - `it` (function, line 1208) `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...`
  - `chain` (function, line 1372) `* chain (the box that left the normal flow at this pen position);`
  - `first` (function, line 1458) `* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE...`
  - `anchor` (function, line 1491) `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
  - `key` (function, line 1560) `* founders splits by key (stories, rail, footer nav each take * their column);`
  - `inline` (function, line 1562) `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
  - `have` (function, line 1597) `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
  - `standalone` (function, line 1618) `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`
  - `line` (function, line 1647) `* line (a dash at the top, a stray box after the last word). */ atom_first = (abd != NULL && ((abd->display ==...`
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
  - `widths` (function, line 615) `* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight
     * per-sid...`
  - `cairo_set_dash` (function, line 651) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 654) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 700) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 703) `cairo_set_dash(cr, (double[])`
  - `set_rgb` (function, line 737) `set_rgb(cr, (ui_rgb)`
  - `cairo_set_dash` (function, line 761) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 764) `cairo_set_dash(cr, (double[])`
  - `paint_deco_line` (function, line 822) `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...`
  - `cairo_set_dash` (function, line 856) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 858) `cairo_set_dash(cr, (double[])`
  - `paint_svg_at` (function, line 870) `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...`
  - `replaced_current_color` (function, line 890) `static int replaced_current_color(const browser_window *w, const rd_block *blk)`
  - `paint_inline_replaced` (function, line 899) `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...`
  - `fip_lower` (function, line 938) `static size_t fip_lower(const browser_window *w, uintptr_t addr)`
  - `fip_paint_frag` (function, line 949) `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...`
  - `fip_clear_hits` (function, line 970) `void fip_clear_hits(browser_window *w)`
  - `fip_hit_cmp` (function, line 981) `static int fip_hit_cmp(const void *a, const void *b)`
  - `fip_collect` (function, line 987) `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...`
  - `fip_sync` (function, line 1009) `void fip_sync(browser_window *w, const rc_layout *L)`
  - `fip_reveal` (function, line 1059) `void fip_reveal(browser_window *w, double content_h)`
  - `paint_content_row` (function, line 1069) `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                      ...`
  - `paint_content_row_ex` (function, line 1075) `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                   ...`
  - `ov_box_clips` (function, line 1286) `int ov_box_clips(const pv_box_def *d)`
  - `ov_collect_chain` (function, line 1293) `int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap)`
  - `rect` (function, line 267) `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
  - `layer` (function, line 567) `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...`
  - `convention` (function, line 723) `* on the 3D bevel convention (light top/left, dark right/bottom). */ int is_3d = (style == CSS_BST_GROOVE || style...`
  - `exactly` (function, line 911) `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
  - `bg` (function, line 1132) `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p4.md](KB_gui_p4.md)
