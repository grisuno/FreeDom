# Subsystem: gui (page 2 of 3)
Previous: [KB_gui.md](KB_gui.md)

## gui/browser_ui.c (continued)
                               ...`
  - `fip_lower` (function, line 14633) `static size_t fip_lower(const browser_window *w, uintptr_t addr)`
  - `fip_paint_frag` (function, line 14644) `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...`
  - `fip_clear_hits` (function, line 14665) `static void fip_clear_hits(browser_window *w)`
  - `fip_hit_cmp` (function, line 14676) `static int fip_hit_cmp(const void *a, const void *b)`
  - `fip_collect` (function, line 14682) `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...`
  - `fip_sync` (function, line 14704) `static void fip_sync(browser_window *w, const rc_layout *L)`
  - `fip_reveal` (function, line 14754) `static void fip_reveal(browser_window *w, double content_h)`
  - `paint_content_row` (function, line 14772) `static void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
               ...`
  - `paint_content_row_ex` (function, line 14778) `static void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
            ...`
  - `ov_box_clips` (function, line 14992) `static int ov_box_clips(const pv_box_def *d)`
  - `ov_collect_chain` (function, line 14999) `static int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap)`
  - `ov_box_bounds` (function, line 15025) `static int ov_box_bounds(const rc_layout *L, int bid, rc_box *out)`
  - `ov_content_rect` (function, line 15051) `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,
                            do...`
  - `fragment` (function, line 15067) `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using
 * blk->block_id alo...`
  - `box_forms_stacking_context` (function, line 15122) `static int box_forms_stacking_context(const pv_box_def *def)`
  - `bui_skew_tan` (function, line 15166) `static double bui_skew_tan(int deg)`
  - `box_transform_matrix` (function, line 15173) `static int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,
              ...`
  - `bui_blend_operator` (function, line 15301) `static cairo_operator_t bui_blend_operator(int mix_blend)`
  - `bui_gaussian_blur_surface` (function, line 15327) `static void bui_gaussian_blur_surface(cairo_surface_t *surf, double sigma)`
  - `bui_paint_backdrop_blur` (function, line 15370) `static void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                         ...`
  - `bui_mask_ref_rect` (function, line 15440) `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)`
  - `bui_build_mask` (function, line 15456) `static cairo_surface_t *bui_build_mask(const pv_box_def *def, const rc_box *bx_in,
              ...`
  - `bui_pop_group_composite` (function, line 15572) `static void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,
    ...`
  - `limits` (function, line 15827) `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box
 * grouped this w...`
  - `paint_box_decoration_grouped` (function, line 15896) `static void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,
                        ...`
  - `paint_box_and_direct_rows` (function, line 15937) `static void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
       ...`
  - `bui_pop_group_composite` (function, line 16014) `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
  - `pinned_dy_at` (function, line 16071) `static double pinned_dy_at(const browser_window *w, int box_index, double pin)`
  - `pinned_dy` (function, line 16076) `static double pinned_dy(const browser_window *w, int box_index)`
  - `sub_defer_root` (function, line 16083) `static int sub_defer_root(const rd_doc *doc, int box, int anchor)`
  - `box_within` (function, line 16095) `static int box_within(const rd_doc *doc, int box, int root)`
  - `paint_oof_sub` (function, line 16106) `static void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                ...`
  - `paint_positioned_one` (function, line 16173) `static void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
            ...`
  - `box` (function, line 16322) `* content belongs to that box (painted by its own positioned entry). */
    if (sub == NULL)`
  - `paint_owned_negz` (function, line 16427) `static void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,
         ...`
  - `paint_nested_children` (function, line 16443) `static void paint_nested_children(cairo_t *cr, browser_window *w,
                               ...`
  - `bui_pop_group_composite` (function, line 16466) `bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin,
  ...`
  - `geom_from_layout` (function, line 16488) `static void geom_from_layout(const rd_doc *doc, const rc_layout *L, double left,
                ...`
  - `publish_geometry` (function, line 16522) `static void publish_geometry(browser_window *w, const rc_layout *L, double left,
                ...`
  - `defer_root_z` (function, line 16584) `static int defer_root_z(const rd_doc *doc, size_t root)`
  - `defer_root_before` (function, line 16590) `static int defer_root_before(const rd_doc *doc, const rc_layout *L, size_t a, size_t b)`
  - `paint_positioned_layer` (function, line 16623) `static void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
          ...`
  - `flow_box_of` (function, line 16703) `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)`
  - `flow_index_build` (function, line 16717) `static void flow_index_build(screen_flow_ctx *c, void **blob)`
  - `flow_index_free` (function, line 16781) `static void flow_index_free(void **blob)`
  - `paint_screen_inflow` (function, line 16790) `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)`
  - `bui_pop_group_composite` (function, line 16875) `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
  - `lazy_slot` (function, line 16920) `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)`
  - `load_lazy_bg_images` (function, line 16973) `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,
           ...`
  - `paint_screen_deferred` (function, line 17005) `static void paint_screen_deferred(void *ctx, int root)`
  - `gui_prof_now_ms` (function, line 17010) `static double gui_prof_now_ms(void)`
  - `gui_prof_log` (function, line 17015) `static void gui_prof_log(const char *what, double ms)`
  - `layout_key_build` (function, line 17026) `static void layout_key_build(const browser_window *w, double content_w, double content_h,
       ...`
  - `layout_diff` (function, line 17070) `static const char *layout_diff(const rc_layout *a, const rc_layout *b)`
  - `layout_for_frame` (function, line 17110) `static rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
            ...`
  - `layout_cache_free` (function, line 17151) `static void layout_cache_free(browser_window *w)`
  - `frame_undo_restore` (function, line 17170) `static void frame_undo_restore(rc_layout *L, frame_undo *u)`
  - `paint_structured` (function, line 17181) `static void paint_structured(cairo_t *cr, browser_window *w, double content_top,
                ...`
  - `write_doc_pdf` (function, line 17343) `static long write_doc_pdf(browser_window *w, const char *path)`
  - `export_pdf` (function, line 17453) `static void export_pdf(browser_window *w)`
  - `ui_render_viewport_w` (function, line 17508) `int ui_render_viewport_w(void)`
  - `paint_png_inflow` (function, line 17537) `static void paint_png_inflow(const png_flow_ctx *c, int only_root)`
  - `paint_png_deferred` (function, line 17574) `static void paint_png_deferred(void *ctx, int root)`
  - `paint_doc_surface` (function, line 17605) `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
  ...`
  - `write_doc_png` (function, line 17694) `static long write_doc_png(browser_window *w, const char *path)`
  - `render_frame_surface` (function, line 17706) `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,
     ...`
  - `live_frame_view` (function, line 17757) `static const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
      ...`
  - `fill_frame_slot` (function, line 17771) `static void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
               ...`
  - `refresh_canvas_slots` (function, line 17804) `static void refresh_canvas_slots(browser_window *w)`
  - `ensure_image_slots` (function, line 17822) `static int ensure_image_slots(browser_window *w)`
  - `ensure_bg_slots` (function, line 17852) `static void ensure_bg_slots(browser_window *w)`
  - `image_fill` (function, line 17883) `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
     ...`
  - `frame_image_land` (function, line 17909) `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)`
  - `images_land` (function, line 17923) `static void images_land(browser_window *w)`
  - `refresh_frame_images` (function, line 17948) `static void refresh_frame_images(browser_window *w)`
  - `export_png` (function, line 17972) `static void export_png(browser_window *w)`
  - `caller` (function, line 18006) `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path ve...`
  - `ui_render_png` (function, line 18029) `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)`
  - `render_doc_images` (function, line 18089) `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
              ...`
  - `ui_render_png_images` (function, line 18122) `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_render_png_frames` (function, line 18128) `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_render_pdf_images` (function, line 18134) `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_dump_layout` (function, line 18149) `ui_status ui_dump_layout(const rd_doc *doc)`
  - `hit_layout` (function, line 18229) `static const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,
            ...`
  - `hit_layout_done` (function, line 18239) `static void hit_layout_done(rc_layout *own, int owned)`
  - `hit_scroll` (function, line 18245) `static double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)`
  - `hit_layout_rows` (function, line 18256) `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double px, double py,
   ...`
  - `hit_text_frags` (function, line 18295) `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,
    ...`
  - `hit_href` (function, line 18316) `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)`
  - `link_at_point` (function, line 18323) `static const char *link_at_point(browser_window *w, double px, double py)`
  - `video_at_point` (function, line 18369) `static const char *video_at_point(browser_window *w, double px, double py,
                      ...`
  - `resolve_box_cursor` (function, line 18417) `static int resolve_box_cursor(const rd_doc *doc, int block_id)`
  - `box_pointer_events_none` (function, line 18431) `static int box_pointer_events_none(const rd_doc *doc, int block_id)`
  - `hit_cursor` (function, line 18447) `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)`
  - `cursor_at_point` (function, line 18452) `static int cursor_at_point(browser_window *w, double px, double py)`
  - `node_at_point` (function, line 18497) `static dom_node_id node_at_point(browser_window *w, double px, double py)`
  - `Firefox` (function, line 18505) `* on its face does in Firefox (spec/page_view.md, tanda 40). */
static const rd_block *submit_pro...`
  - `hit_node` (function, line 18529) `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)`
  - `frag_at_point` (function, line 18538) `static dom_node_id frag_at_point(browser_window *w, double px, double py,
                       ...`
  - `box_rects` (function, line 18571) `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left,
...`
  - `frame_node_at` (function, line 18617) `static dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,
          ...`
  - `frame_row_hit` (function, line 18660) `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,
           ...`
  - `frame_box_above` (function, line 18690) `static int frame_box_above(const rd_doc *doc, int fbox, int occ)`
  - `frame_target_at` (function, line 18712) `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)`
  - `frames_after_input` (function, line 18750) `static void frames_after_input(browser_window *w)`
  - `frame_press` (function, line 18762) `static int frame_press(browser_window *w, double px, double py)`
  - `frame_capture_move` (function, line 18788) `static int frame_capture_move(browser_window *w, double px, double py)`
  - `frame_hover` (function, line 18802) `static void frame_hover(browser_window *w, double px, double py)`
  - `frame_capture_release` (function, line 18830) `static int frame_capture_release(browser_window *w, double px, double py)`
  - `SRQ_SMOOTH` (function, line 18852) `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when
 * the...`
  - `started` (function, line 18902) `* fragment navigation they started (the hash set again) supersedes this one. */
static void scrol...`
  - `scroll_to_fragment` (function, line 18935) `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,
   ...`
  - `url_fragment` (function, line 18941) `static const char *url_fragment(const char *url)`
  - `scroll_to_url_fragment_inner` (function, line 18962) `static void scroll_to_url_fragment_inner(browser_window *w)`
  - `frag_hold_check` (function, line 19000) `static void frag_hold_check(browser_window *w)`
  - `navigate_fragment_ex` (function, line 19024) `static void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)`
  - `navigate_fragment` (function, line 19050) `static void navigate_fragment(browser_window *w, const char *fragment)`
  - `reference` (function, line 19077) `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:
 * hostile content...`
  - `follow_link` (function, line 19084) `static void follow_link(browser_window *w, const char *href)`
  - `open_link_background` (function, line 19123) `static void open_link_background(browser_window *w, const char *href)`
  - `set_page_url` (function, line 19146) `static void set_page_url(browser_window *w, const char *url)`
  - `gui_ws_emit` (function, line 19157) `static void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `gui_frame_top_msg` (function, line 19188) `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)`
  - `frames_drain` (function, line 19201) `static void frames_drain(browser_window *w)`
  - `frames_apply` (function, line 19215) `static void frames_apply(browser_window *w, const tab_page *page)`
  - `ws_apply_ops` (function, line 19238) `static void ws_apply_ops(browser_window *w, const tab_page *page)`
  - `apply_history_ops` (function, line 19276) `static void apply_history_ops(browser_window *w, const tab_page *page)`
  - `history_step` (function, line 19288) `static void history_step(browser_window *w, int steps)`
  - `refresh_fragment_target` (function, line 19330) `static void refresh_fragment_target(browser_window *w)`
  - `gui_navigate` (function, line 19347) `static browser_status gui_navigate(browser_window *w, const char *url)`
  - `page_render_caps` (function, line 19355) `static rdp_caps page_render_caps(const browser_window *w)`
  - `tab_index_of_uid` (function, line 19361) `static int tab_index_of_uid(const browser_window *w, uint32_t uid)`
  - `tab_top_url` (function, line 19371) `static const char *tab_top_url(const browser_window *w, int idx)`
  - `win_enqueue` (function, line 19377) `static void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,
            ...`
  - `popup_open` (function, line 19394) `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)`
  - `window_url` (function, line 19410) `static const char *window_url(const browser_window *w, uint32_t uid)`
  - `frame_owner_tab` (function, line 19422) `static int frame_owner_tab(const browser_window *w, uint32_t uid)`
  - `win_apply_ops` (function, line 19433) `static void win_apply_ops(browser_window *w, const tab_page *page)`
  - `gui_frame_uid` (function, line 19461) `static uint32_t gui_frame_uid(void *ctx)`
  - `gui_frame_win` (function, line 19469) `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)`
  - `gui_port_hook` (function, line 19490) `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...`
  - `split3` (function, line 19509) `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...`
  - `win_enqueue_msg` (function, line 19524) `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...`
  - `win_apply_ops_as` (function, line 19540) `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
  - `has_live_popup` (function, line 19656) `static int has_live_popup(const browser_window *w, uint32_t uid)`
  - `win_background_ticks` (function, line 19665) `static int win_background_ticks(browser_window *w, uint64_t now)`
  - `win_drain` (function, line 19684) `static void win_drain(browser_window *w)`
  - `apply_click_result` (function, line 19718) `static int apply_click_result(browser_window *w, tab_page *page)`
  - `control_of_node` (function, line 19801) `static const rd_block *control_of_node(const browser_window *w, int node, int type)`
  - `form_has_password` (function, line 19809) `static int form_has_password(const browser_window *w, int node)`
  - `input_pump` (function, line 19819) `static void input_pump(browser_window *w)`
  - `input_post` (function, line 19829) `static void input_post(browser_window *w, iq_item *it)`
  - `input_default` (function, line 19837) `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)`
  - `key_wait_step` (function, line 19864) `static int key_wait_step(browser_window *w, uint64_t now)`
  - `on_tab_async` (function, line 19880) `static void on_tab_async(browser_window *w)`
  - `settle_page` (function, line 19920) `static void settle_page(browser_window *w)`
  - `input_at_point` (function, line 20016) `static const rd_block *input_at_point(browser_window *w, double px, double py)`
  - `GET` (function, line 20040) `* the network under weaker rules than a GET (Zero Trust). */
static void do_submit_post(browser_w...`
  - `ensure_download_dir` (function, line 20075) `static int ensure_download_dir(char *out, size_t outsz)`
  - `write_file_atomic` (function, line 20090) `static int write_file_atomic(const char *path, const void *bytes, size_t len)`
  - `save_download` (function, line 20112) `static void save_download(browser_window *w, const char *url, const char *bytes,
                ...`
  - `save_current_page` (function, line 20145) `static void save_current_page(browser_window *w)`
  - `adopt_document` (function, line 20156) `static void adopt_document(browser_window *w, fetch_job *j)`
  - `show_preview` (function, line 20177) `static void show_preview(browser_window *w, fetch_job *j)`
  - `preview_drop` (function, line 20191) `static void preview_drop(browser_window *w)`
  - `preview_step` (function, line 20197) `static int preview_step(browser_window *w, uint64_t now)`
  - `deliver_fetch_result` (function, line 20230) `static void deliver_fetch_result(browser_window *w, fetch_job *j)`
  - `drain_fetch_results` (function, line 20304) `static void drain_fetch_results(browser_window *w)`
  - `toggle_choice` (function, line 20351) `static void toggle_choice(browser_window *w, const rd_block *ctl)`
  - `submit_form_now` (function, line 20385) `static void submit_form_now(browser_window *w, const rd_block *rep)`
  - `toggle_reader` (function, line 20472) `static void toggle_reader(browser_window *w)`
  - `reopen_closed_tab` (function, line 20483) `static void reopen_closed_tab(browser_window *w)`
  - `open_site_panel` (function, line 20490) `static void open_site_panel(browser_window *w)`
  - `menu_checked_bits` (function, line 20498) `static unsigned menu_checked_bits(const browser_window *w)`
  - `menu_activate` (function, line 20512) `static void menu_activate(browser_window *w, int row, am_part part)`
  - `draw_menu` (function, line 20542) `static void draw_menu(cairo_t *cr, browser_window *w)`
  - `draw_toast` (function, line 20576) `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)`
  - `page_identity` (function, line 20602) `static chl_identity page_identity(const browser_window *w)`
  - `site_panel_now` (function, line 20608) `static int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)`
  - `draw_site_panel` (function, line 20628) `static void draw_site_panel(cairo_t *cr, browser_window *w)`
  - `site_panel_act` (function, line 20636) `static void site_panel_act(browser_window *w, sp_action a)`
  - `chrome_view_fill` (function, line 20643) `static void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
       ...`
  - `paint_chrome` (function, line 20674) `static void paint_chrome(cairo_t *cr, browser_window *w)`
  - `draw_omnibox` (function, line 20686) `static void draw_omnibox(cairo_t *cr, browser_window *w)`
  - `draw_findbar` (function, line 20721) `static void draw_findbar(cairo_t *cr, browser_window *w)`
  - `paint` (function, line 20736) `static void paint(browser_window *w)`
  - `redraw` (function, line 20841) `static void redraw(browser_window *w)`
  - `wm_base_ping` (function, line 20891) `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
  - `xdg_surface_configure` (function, line 20897) `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `toplevel_configure` (function, line 20905) `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
  - `wl_array_for_each` (function, line 20921) `wl_array_for_each(st, states)`
  - `toplevel_close` (function, line 20927) `static void toplevel_close(void *data, struct xdg_toplevel *t)`
  - `deco_configure` (function, line 20936) `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`
  - `set_cursor` (function, line 20948) `static void set_cursor(browser_window *w, int cur_kind)`
  - `element` (function, line 20978) `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand
 * even without...`
  - `update_hover` (function, line 20992) `static void update_hover(browser_window *w)`
  - `update_hover_inner` (function, line 20998) `static void update_hover_inner(browser_window *w)`
  - `fbw_split_y` (function, line 21092) `static double fbw_split_y(const freebug_window *fb)`
  - `freebug_ensure_buffer` (function, line 21101) `static int freebug_ensure_buffer(freebug_window *fb)`
  - `fbw_level_rgb` (function, line 21128) `static void fbw_level_rgb(int level, double *r, double *g, double *b)`
  - `con_count` (function, line 21140) `static size_t con_count(const browser_window *w)`
  - `con_at` (function, line 21144) `static const fb_entry *con_at(const browser_window *w, size_t i)`
  - `con_overflow` (function, line 21149) `static int con_overflow(const browser_window *w)`
  - `fbw_console_lines` (function, line 21155) `static size_t fbw_console_lines(const browser_window *w, int filter)`
  - `fbw_cell_w` (function, line 21170) `static double fbw_cell_w(cairo_t *cr)`
  - `fbw_text_lines` (function, line 21176) `static size_t fbw_text_lines(const char *t)`
  - `fbw_arg_hint` (function, line 21183) `static const char *fbw_arg_hint(int which)`
  - `fbw_paint_tabs` (function, line 21194) `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)`
  - `fbw_paint_pane` (function, line 21227) `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)`
  - `freebug_paint` (function, line 21258) `static void freebug_paint(freebug_window *fb)`
  - `freebug_redraw_fb` (function, line 21470) `static void freebug_redraw_fb(freebug_window *fb)`
  - `freebug_redraw` (function, line 21479) `static void freebug_redraw(browser_window *w)`
  - `freebug_hide` (function, line 21483) `static void freebug_hide(browser_window *w)`
  - `fbw_xdg_surface_configure` (function, line 21499) `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `fbw_toplevel_configure` (function, line 21507) `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,
                          ...`
  - `fbw_toplevel_close` (function, line 21516) `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)`
  - `freebug_show` (function, line 21526) `static void freebug_show(browser_window *w)`
  - `freebug_toggle` (function, line 21556) `static void freebug_toggle(browser_window *w)`
  - `freebug_destroy` (function, line 21561) `static void freebug_destroy(browser_window *w)`
  - `freebug_owns_surface` (function, line 21570) `static int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)`
  - `freebug_is_open` (function, line 21574) `static int freebug_is_open(const browser_window *w)`
  - `freebug_repl_worker` (function, line 21581) `static tab *freebug_repl_worker(browser_window *w)`
  - `freebug_pane_refresh` (function, line 21617) `static void freebug_pane_refresh(browser_window *w)`
  - `freebug_set_tab` (function, line 21654) `static void freebug_set_tab(browser_window *w, int which)`
  - `freebug_panes_invalidate` (function, line 21672) `static void freebug_panes_invalidate(browser_window *w)`
  - `freebug_eval` (function, line 21679) `static void freebug_eval(browser_window *w)`
  - `freebug_set_editor` (function, line 21722) `static void freebug_set_editor(freebug_window *fb, const char *s)`
  - `freebug_complete` (function, line 21730) `static void freebug_complete(browser_window *w)`
  - `freebug_handle_key` (function, line 21760) `static void freebug_handle_key(browser_window *w, xkb_keysym_t sym,
                             ...`
  - `freebug_pointer_button` (function, line 21813) `static void freebug_pointer_button(browser_window *w, uint32_t serial,
                          ...`
  - `freebug_pointer_motion` (function, line 21842) `static void freebug_pointer_motion(browser_window *w)`
  - `freebug_pointer_axis` (function, line 21864) `static void freebug_pointer_axis(browser_window *w, wl_fixed_t value)`
  - `ptr_enter` (function, line 21882) `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
  - `ptr_leave` (function, line 21900) `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
  - `ptr_motion` (function, line 21917) `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
  - `stop_loading` (function, line 21948) `static int stop_loading(browser_window *w)`
  - `load_current` (function, line 21960) `static void load_current(browser_window *w)`
  - `go_omnibox` (function, line 21973) `static void go_omnibox(browser_window *w)`
  - `ptr_button` (function, line 22020) `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...`
  - `scroll_line_px` (function, line 22294) `static double scroll_line_px(const browser_window *w)`
  - `scroll_max` (function, line 22299) `static double scroll_max(const browser_window *w)`
  - `smooth_scroll_step` (function, line 22315) `static int smooth_scroll_step(browser_window *w)`
  - `scroll_goal` (function, line 22326) `static double scroll_goal(browser_window *w)`
  - `scroll_animate_to_ms` (function, line 22333) `static void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)`
  - `scroll_animate_to` (function, line 22351) `static void scroll_animate_to(browser_window *w, double target)`
  - `ptr_axis` (function, line 22355) `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
  - `ptr_frame` (function, line 22388) `static void ptr_frame(void *d, struct wl_pointer *p)`
  - `ptr_axis_source` (function, line 22394) `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)`
  - `ptr_axis_stop` (function, line 22399) `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)`
  - `ptr_axis_discrete` (function, line 22403) `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)`
  - `mime_is_text` (function, line 22422) `static int mime_is_text(const char *mime)`
  - `data_offer_source_actions` (function, line 22440) `static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a)`
  - `data_offer_action` (function, line 22443) `static void data_offer_action(void *d, struct wl_data_offer *o, uint32_t a)`
  - `data_device_data_offer` (function, line 22453) `static void data_device_data_offer(void *data, struct wl_data_device *dev,
                      ...`
  - `data_device_selection` (function, line 22465) `static void data_device_selection(void *data, struct wl_data_device *dev,
                       ...`
  - `data_device_enter` (function, line 22484) `static void data_device_enter(void *d, struct wl_data_device *dev, uint32_t serial,
             ...`
  - `data_device_leave` (function, line 22489) `static void data_device_leave(void *d, struct wl_data_device *dev)`
  - `data_device_motion` (function, line 22490) `static void data_device_motion(void *d, struct wl_data_device *dev, uint32_t t,
                 ...`
  - `data_device_drop` (function, line 22494) `static void data_device_drop(void *d, struct wl_data_device *dev)`
  - `data_source_cancelled` (function, line 22505) `static void data_source_cancelled(void *data, struct wl_data_source *src)`
  - `data_source_send` (function, line 22511) `static void data_source_send(void *data, struct wl_data_source *src,
                            ...`
  - `data_source_target` (function, line 22524) `static void data_source_target(void *d, struct wl_data_source *s, const char *m)`
  - `freebug_copy_console` (function, line 22536) `static void freebug_copy_console(browser_window *w)`
  - `insert_pasted_text` (function, line 22604) `static void insert_pasted_text(browser_window *w, const char *text, size_t len)`
  - `clipboard_copy` (function, line 22668) `static void clipboard_copy(browser_window *w)`
  - `keyboard_keymap` (function, line 22716) `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,
                            uint...`
  - `keyboard_enter` (function, line 22737) `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,
                        ...`
  - `keyboard_leave` (function, line 22744) `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)`
  - `key_sym_to_js_key` (function, line 22752) `static const char *key_sym_to_js_key(xkb_keysym_t sym)`
  - `key_sym_to_keycode` (function, line 22778) `static int key_sym_to_keycode(xkb_keysym_t sym)`
  - `dispatch_js_event` (function, line 22799) `static void dispatch_js_event(browser_window *w, dom_node_id node_id,
                           ...`
  - `dispatch_mouse_event` (function, line 22817) `static void dispatch_mouse_event(browser_window *w, dom_node_id node_id,
                        ...`
  - `fip_focus` (function, line 22834) `static void fip_focus(browser_window *w)`
  - `fip_open_bar` (function, line 22843) `static void fip_open_bar(browser_window *w)`
  - `fip_close_bar` (function, line 22854) `static void fip_close_bar(browser_window *w)`
  - `fip_step` (function, line 22865) `static void fip_step(browser_window *w, int dir)`
  - `fip_edited` (function, line 22874) `static void fip_edited(browser_window *w)`
  - `fip_type` (function, line 22880) `static void fip_type(browser_window *w, const char *s, size_t n)`
  - `fip_key` (function, line 22891) `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,
      ...`
  - `fip_click` (function, line 22924) `static int fip_click(browser_window *w, double x, double y)`
  - `fip_hot_at` (function, line 22939) `static chl_find_part fip_hot_at(const browser_window *w, double x, double y)`
  - `page_key_default` (function, line 22947) `static void page_key_default(browser_window *w, xkb_keysym_t sym)`
  - `handle_key_press` (function, line 22992) `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,
             ...`
  - `key_is_repeatable` (function, line 23408) `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)`
  - `key_repeat_arm` (function, line 23424) `static void key_repeat_arm(browser_window *w, uint32_t key)`
  - `key_repeat_stop` (function, line 23437) `static void key_repeat_stop(browser_window *w)`
  - `key_repeat_fire` (function, line 23448) `static void key_repeat_fire(browser_window *w)`
  - `keyboard_key` (function, line 23462) `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,
                  ...`
  - `keyboard_modifiers` (function, line 23502) `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,
                 ...`
  - `keyboard_repeat_info` (function, line 23511) `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)`
  - `seat_caps` (function, line 23530) `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
  - `seat_name` (function, line 23541) `static void seat_name(void *d, struct wl_seat *s, const char *name)`
  - `registry_global` (function, line 23548) `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
  - `registry_remove` (function, line 23570) `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
  - `gui_is_idle` (function, line 23583) `static int gui_is_idle(const browser_window *w)`
  - `gui_timing_step` (function, line 23594) `static int gui_timing_step(browser_window *w, uint64_t now)`
  - `startup_abort_release` (function, line 23660) `static void startup_abort_release(browser_window *w)`
  - `absolute_start` (function, line 23675) `static const char *absolute_start(const char *start, char *abs, size_t cap)`
  - `ui_run_browser` (function, line 23681) `ui_status ui_run_browser(const char *start_url_arg)`
  - `cost` (function, line 24175) `* measured cost (floor 33 ms = the existing ~30 fps ceiling):
             * cheap pages paint at...`
  - `fields` (function, line 256) `* fields (so the 200+ render/event call sites stay unchanged);`
  - `landed` (function, line 447) `* yet when the document landed (spec/anchor.md);`
  - `delay` (function, line 464) `* timer delay (tab_page.next_timer_ms);`
  - `main` (function, line 637) `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...`
  - `do_submit_post` (function, line 758) `static void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char...`
  - `proxy` (function, line 1233) `* and enable each proxy ("1" => the default port);`
  - `video_feeder_thread` (function, line 1292) `static void *video_feeder_thread(void *arg);`
  - `video_pipeline_down` (function, line 1294) `static void video_pipeline_down(browser_window *w);`
  - `box_pad_px` (function, line 1397) `static double box_pad_px(int px_val, int pct_pm, double cb_w);`
  - `page_trusted` (function, line 1826) `static int page_trusted(const browser_window *w);`
  - `proceed` (function, line 2076) `* may proceed (cfg and pr->allowlisted are then set);`
  - `hb_is_allowlisted` (function, line 2119) `have_host && hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);`
  - `secure_fetch` (function, line 2348) `* through secure_fetch (Zero Trust);`
  - `loader` (function, line 2355) `* <img> loader (load_images) and the CSS background-image loader (load_bg_images, * 2026-07-16): from a trust...`
  - `string` (function, line 2617) `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...`
  - `do_load` (function, line 2678) `static void do_load(browser_window *w, const char *url);`
  - `scroll_to_url_fragment` (function, line 2680) `static void scroll_to_url_fragment(browser_window *w);`
  - `js_same_doc_fragment` (function, line 2681) `static const char *js_same_doc_fragment(browser_window *w, const tab_page *p);`
  - `tab_new` (function, line 2691) `static void tab_new(browser_window *w, const char *url);`
  - `toggle` (function, line 2705) `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...`
  - `it` (function, line 2820) `* never outlive the document that opened it (spec/js_dom.md 7f). */ static void fonts_drop(pgl_fonts *f);`
  - `window` (function, line 2923) `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...`
  - `ALIVE` (function, line 3135) `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...`
  - `resolve` (function, line 3573) `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...`
  - `page_gutter` (function, line 3906) `static double page_gutter(const browser_window *w);`
  - `smaller` (function, line 4229) `* size when the content is smaller (height) or wider (min-width);`
  - `HarfBuzz` (function, line 4712) `* descriptor via HarfBuzz (text_shape);`
  - `run` (function, line 4984) `* continuation run (block_id < 0 with no block break) deliberately skips reconcile * to stay on the line, and that...`
  - `align_inline_boxes` (function, line 5054) `static void align_inline_boxes(rc_layout *L, double content_w);`
  - `produced` (function, line 5298) `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...`
  - `line` (function, line 5398) `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...`
  - `box_path4` (function, line 5635) `static void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);`
  - `block_leaves_flow` (function, line 5717) `static int block_leaves_flow(const rd_doc *doc, const rd_block *bk);`
  - `alone` (function, line 6432) `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...`
  - `container` (function, line 6586) `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);`
  - `way` (function, line 6686) `* intrinsic box either way (it does not wrap below its own size). */ static int block_leaves_flow(const rd_doc *doc...`
  - `empty_atom_continues_line` (function, line 6689) `static int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);`
  - `width` (function, line 6811) `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...`
  - `item_segments_basis` (function, line 7027) `static double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...`
  - `layout` (function, line 7100) `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...`
  - `close_all_boxes` (function, line 7195) `static void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);`
  - `deepest_open_on_path` (function, line 7250) `static int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);`
  - `TABLE` (function, line 7365) `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...`
  - `band_shared_box` (function, line 7509) `static int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);`
  - `axis` (function, line 7928) `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...`
  - `struct` (function, line 8150) `* struct (0 = auto);`
  - `descriptor` (function, line 8159) `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);`
  - `builds` (function, line 8412) `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);`
  - `flow` (function, line 8508) `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...`
  - `own` (function, line 8556) `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...`
  - `items` (function, line 8640) `* items (Flexbox 4.2);`
  - `multicol_fragment` (function, line 8841) `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);`
  - `behind` (function, line 9139) `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...`
  - `picture` (function, line 9713) `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...`
  - `treatment` (function, line 9777) `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...`
  - `context` (function, line 10048) `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
  - `path` (function, line 10080) `* overflow degrades to the old inline path (fail-open: content overlaps or * stacks instead of vanishing). With no...`
  - `beside` (function, line 10279) `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
  - `x` (function, line 10542) `* reported x is already the BORDER x (the §7c.2 rule);`
  - `chain` (function, line 11320) `* chain (the box that left the normal flow at this pen position);`
  - `first` (function, line 11406) `* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE...`
  - `anchor` (function, line 11439) `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
  - `key` (function, line 11508) `* founders splits by key (stories, rail, footer nav each take * their column);`
  - `inline` (function, line 11510) `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
  - `have` (function, line 11545) `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
  - `standalone` (function, line 11566) `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`
  - `margin` (function, line 12003) `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...`
  - `one` (function, line 12178) `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...`
  - `rd_build` (function, line 12738) `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...`
  - `descriptors` (function, line 13005) `* descriptors (especially the Wayland display fd) so the sink does * not corrupt the Wayland protocol connection —...`
  - `again` (function, line 13086) `* before a respawn opens it again (the WNOHANG reap left the old * process alive long enough to make the new one...`
  - `blocking` (function, line 13415) `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);`
  - `rect` (function, line 13953) `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
  - `layer` (function, line 14255) `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...`
  - `convention` (function, line 14411) `* on the 3D bevel convention (light top/left, dark right/bottom). */ int is_3d = (style == CSS_BST_GROOVE || style...`
  - `identically` (function, line 14557) `* and the PDF exporter so both render identically (same fonts, colours, emphasis, * links and backgrounds). band_w...`
  - `exactly` (function, line 14606) `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
  - `bg` (function, line 14835) `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
  - `rows` (function, line 15066) `* RC_IMAGE rows (see its declaration);`
  - `made` (function, line 15637) `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...`
  - `the` (function, line 15741) `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...`
  - `fill` (function, line 15926) `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...`
  - `compositing` (function, line 16030) `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...`
  - `once` (function, line 16972) `* box the layout never placed loads at once (fail open);`
  - `origin` (function, line 18085) `* top_url is the page origin (https or file://);`
  - `in` (function, line 18171) `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);`
  - `box_node_at` (function, line 18494) `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py, double origin...`
  - `there` (function, line 18759) `* pointer there (the "Sign in with Google" button and the hCaptcha challenge are iframes). * Returns 1 when the...`
  - `scroll_apply_request` (function, line 18845) `static int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);`
  - `load` (function, line 19099) `* without a load (spec/anchor.md);`
  - `click` (function, line 19155) `* applied like a click (handlers may mutate the DOM, send, navigate). */ static void input_pump(browser_window *w);`
  - `sf_ws_url_check` (function, line 19249) `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...`
  - `more` (function, line 19683) `* more (a reply, a close);`
  - `submit_form` (function, line 19796) `static void submit_form(browser_window *w, const rd_block *rep);`
  - `vcl_layout` (function, line 19938) `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
  - `resizes` (function, line 20913) `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
  - `sees` (function, line 21588) `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);`
  - `down` (function, line 21876) `* defined further down (after dispatch_js_event) but called from ptr_enter/leave * /motion too. */ static void...`
  - `loop` (function, line 22595) `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...`
  - `saving` (function, line 23706) `* disables saving (never clobber);`
  - `redraws` (function, line 23812) `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...`
  - `moves` (function, line 23825) `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...`
  - `_GNU_SOURCE` (macro, line 12) `#define _GNU_SOURCE`
  - `UI_TOOLBAR_H` (macro, line 122) `#define UI_TOOLBAR_H`
  - `UI_MARGIN` (macro, line 123) `#define UI_MARGIN`
  - `UI_BTN_LEFT` (macro, line 124) `#define UI_BTN_LEFT`
  - `UI_BTN_MIDDLE` (macro, line 125) `#define UI_BTN_MIDDLE`
  - `UI_LIST_INDENT` (macro, line 129) `#define UI_LIST_INDENT`
  - `UI_SCROLLBAR_W` (macro, line 134) `#define UI_SCROLLBAR_W`
  - `UI_SCROLLBAR_MIN` (macro, line 135) `#define UI_SCROLLBAR_MIN`
  - `UI_SCROLLBAR_PAD` (macro, line 136) `#define UI_SCROLLBAR_PAD`
  - `UI_RESIZE_MARGIN` (macro, line 140) `#define UI_RESIZE_MARGIN`
  - `UI_CURSOR_SIZE` (macro, line 143) `#define UI_CURSOR_SIZE`
  - `UI_TOAST_PAD` (macro, line 144) `#define UI_TOAST_PAD`

Next: [KB_gui_p3.md](KB_gui_p3.md)
