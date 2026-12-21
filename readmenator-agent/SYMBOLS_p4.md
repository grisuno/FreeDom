# Symbols (page 4 of 29)
Previous: [SYMBOLS_p3.md](SYMBOLS_p3.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `input_pump` | function | `gui/bui_shared.h:663` | `void input_pump(browser_window *w);` |
| `is_canvas_href` | function | `gui/bui_shared.h:123` | `int is_canvas_href(const char *href);` |
| `is_frame_href` | function | `gui/bui_shared.h:122` | `int is_frame_href(const char *href);` |
| `is_https_url` | function | `gui/bui_shared.h:47` | `int is_https_url(const char *s);` |
| `is_overlay_http_url` | function | `gui/bui_shared.h:48` | `int is_overlay_http_url(const char *s);` |
| `item_at_level` | function | `gui/bui_shared.h:312` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `item_declared_basis` | function | `gui/bui_shared.h:287` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd, double content_w);` |
| `item_inner_inset` | function | `gui/bui_shared.h:273` | `double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root);` |
| `item_inner_inset_max` | function | `gui/bui_shared.h:274` | `double item_inner_inset_max(const rd_doc *doc, size_t b0, size_t b1, int root);` |
| `item_least_w` | function | `gui/bui_shared.h:286` | `double item_least_w(const item_sides *sd);` |
| `item_order_at` | function | `gui/bui_shared.h:321` | `int item_order_at(const rd_doc *doc, size_t b0, int cid);` |
| `item_segment_end` | function | `gui/bui_shared.h:302` | `size_t item_segment_end(const rd_doc *doc, size_t k, size_t end, int cid, int *seg_cont);` |
| `item_segments_basis` | function | `gui/bui_shared.h:323` | `double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `js_same_doc_fragment` | function | `gui/bui_shared.h:614` | `const char *js_same_doc_fragment(browser_window *w, const tab_page *p);` |
| `key_repeat_fire` | function | `gui/bui_shared.h:739` | `void key_repeat_fire(browser_window *w);` |
| `key_wait_step` | function | `gui/bui_shared.h:665` | `int key_wait_step(browser_window *w, uint64_t now);` |
| `keyboard_listener` | variable | `gui/bui_shared.h:740` | `extern const struct wl_keyboard_listener keyboard_listener;` |
| `layout_bfc` | function | `gui/bui_shared.h:361` | `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc, size_t start, size_t end...` |
| `layout_cache_free` | function | `gui/bui_shared.h:573` | `void layout_cache_free(browser_window *w);` |
| `layout_container` | function | `gui/bui_shared.h:331` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_doc` | function | `gui/bui_shared.h:411` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w, rc_layout *L);` |
| `layout_float_band` | function | `gui/bui_shared.h:406` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_for_frame` | function | `gui/bui_shared.h:571` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w, double content_h);` |
| `leave_inline_box` | function | `gui/bui_shared.h:215` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id);` |
| `line_limit` | function | `gui/bui_shared.h:189` | `double line_limit(const rc_state *s, double content_w);` |
| `line_mate_box` | function | `gui/bui_shared.h:234` | `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align);` |
| `link_at_point` | function | `gui/bui_shared.h:594` | `const char *link_at_point(browser_window *w, double px, double py);` |
| `live_frame_view` | function | `gui/bui_shared.h:579` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft, char abs[URL_MAX_LEN + 1]);` |
| `live_release` | function | `gui/bui_shared.h:139` | `void live_release(page_live *l);` |
| `load_bg_images` | function | `gui/bui_shared.h:128` | `void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy);` |
| `load_current` | function | `gui/bui_shared.h:716` | `void load_current(browser_window *w);` |
| `load_favorites` | function | `gui/bui_shared.h:40` | `void load_favorites(browser_window *w);` |
| `load_images` | function | `gui/bui_shared.h:126` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int defer);` |
| `load_launch` | function | `gui/bui_shared.h:151` | `int load_launch(browser_window *w, fetch_job *j);` |
| `load_requests_reset` | function | `gui/bui_shared.h:74` | `void load_requests_reset(browser_window *w);` |
| `measure_cell_w` | function | `gui/bui_shared.h:263` | `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `measure_item_content_w` | function | `gui/bui_shared.h:275` | `double measure_item_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t...` |
| `measure_item_w_at` | function | `gui/bui_shared.h:268` | `double measure_item_w_at(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_item_w_ex` | function | `gui/bui_shared.h:265` | `double measure_item_w_ex(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_slice` | function | `gui/bui_shared.h:206` | `double measure_slice(cairo_t *cr, const char *s, size_t n);` |
| `memo_surface_free` | function | `gui/bui_shared.h:121` | `void memo_surface_free(void *v);` |
| `menu_activate` | function | `gui/bui_shared.h:688` | `void menu_activate(browser_window *w, int row, am_part part);` |
| `mse_close_frame` | function | `gui/bui_shared.h:446` | `void mse_close_frame(void *engine);` |
| `mse_for_frame` | function | `gui/bui_shared.h:445` | `void *mse_for_frame(tab *t);` |
| `mse_for_tab` | function | `gui/bui_shared.h:444` | `msp_hub *mse_for_tab(tab *t);` |
| `mse_step` | function | `gui/bui_shared.h:454` | `void mse_step(browser_window *w);` |
| `mse_timeout` | function | `gui/bui_shared.h:453` | `int mse_timeout(browser_window *w, uint64_t now);` |
| `nav_supersede` | function | `gui/bui_shared.h:117` | `void nav_supersede(browser_window *w);` |
| `navigate_fragment` | function | `gui/bui_shared.h:613` | `void navigate_fragment(browser_window *w, const char *fragment);` |
| `navigate_fragment_ex` | function | `gui/bui_shared.h:612` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);` |
| `negz_owner_box` | function | `gui/bui_shared.h:537` | `int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);` |
| `nested_cont_basis` | function | `gui/bui_shared.h:289` | `double nested_cont_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `nested_stop` | function | `gui/bui_shared.h:378` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at);` |
| `nested_wrap_outer` | function | `gui/bui_shared.h:256` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box, int outer_box, double inner);` |
| `net_ctx_lock` | function | `gui/bui_shared.h:93` | `void net_ctx_lock(browser_window *w);` |
| `net_ctx_unlock` | function | `gui/bui_shared.h:94` | `void net_ctx_unlock(browser_window *w);` |
| `now_ms` | function | `gui/bui_shared.h:11` | `uint64_t now_ms(void);` |
| `omni_refresh` | function | `gui/bui_shared.h:41` | `void omni_refresh(browser_window *w);` |
| `on_tab_async` | function | `gui/bui_shared.h:666` | `void on_tab_async(browser_window *w);` |
| `one` | function | `gui/bui_shared.h:365` | `* not one (the one-line atoms of reconcile_boxes_below are cheaper and stay there). */ size_t flow_line_atom(cairo_t...` |
| `oof_static_note` | function | `gui/bui_shared.h:394` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y);` |
| `oof_static_shift` | function | `gui/bui_shared.h:399` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy);` |
| `oof_static_xy` | function | `gui/bui_shared.h:400` | `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w, const pv_box_def *root, double *x...` |
| `open_internal` | function | `gui/bui_shared.h:615` | `void open_internal(browser_window *w, const char *url);` |
| `open_line` | function | `gui/bui_shared.h:218` | `void open_line(rc_layout *L, rc_state *s);` |
| `open_line_height` | function | `gui/bui_shared.h:217` | `double open_line_height(const rc_state *s, const ui_theme *th);` |
| `open_link_background` | function | `gui/bui_shared.h:616` | `void open_link_background(browser_window *w, const char *href);` |
| `open_site_panel` | function | `gui/bui_shared.h:687` | `void open_site_panel(browser_window *w);` |
| `ov_box_clips` | function | `gui/bui_shared.h:487` | `int ov_box_clips(const pv_box_def *d);` |
| `ov_collect_chain` | function | `gui/bui_shared.h:514` | `int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap);` |
| `ov_reconcile` | function | `gui/bui_shared.h:516` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const rd_doc *doc, int block_id, const rc_layout...` |
| `page_gutter` | function | `gui/bui_shared.h:171` | `double page_gutter(const browser_window *w);` |
| `page_host_allowlisted` | function | `gui/bui_shared.h:89` | `int page_host_allowlisted(const browser_window *w);` |
| `page_js_host_allowlisted` | function | `gui/bui_shared.h:130` | `int page_js_host_allowlisted(const browser_window *w);` |
| `page_key_default` | function | `gui/bui_shared.h:738` | `void page_key_default(browser_window *w, xkb_keysym_t sym);` |
| `page_leave` | function | `gui/bui_shared.h:147` | `void page_leave(browser_window *w);` |
| `page_policy_host` | function | `gui/bui_shared.h:88` | `int page_policy_host(const browser_window *w, char *out, size_t cap);` |
| `page_trusted` | function | `gui/bui_shared.h:132` | `int page_trusted(const browser_window *w);` |
| `paint_box_and_direct_rows` | function | `gui/bui_shared.h:532` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left...` |
| `paint_box_borders` | function | `gui/bui_shared.h:473` | `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h, double rad, const...` |
| `paint_box_decoration` | function | `gui/bui_shared.h:475` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy, const ui_bg_image *bgimg, const...` |
| `paint_box_decoration_grouped` | function | `gui/bui_shared.h:530` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w, const rc_box *bx, double ox, double oy);` |
| `paint_canvas_background` | function | `gui/bui_shared.h:564` | `void paint_canvas_background(cairo_t *cr, rc_layout *L);` |
| `paint_content_row` | function | `gui/bui_shared.h:481` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry...` |
| `paint_content_row_ex` | function | `gui/bui_shared.h:484` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double...` |
| `paint_image_row` | function | `gui/bui_shared.h:436` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `paint_mse_frame` | function | `gui/bui_shared.h:451` | `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h);` |
| `paint_nested_children` | function | `gui/bui_shared.h:557` | `void paint_nested_children(cairo_t *cr, browser_window *w, const rc_layout *L, int parent_id, double left, double...` |
| `paint_oof_sub` | function | `gui/bui_shared.h:547` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub, int anchor, double left, double origin...` |
| `paint_owned_negz` | function | `gui/bui_shared.h:554` | `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_top...` |
| `paint_positioned_layer` | function | `gui/bui_shared.h:565` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th, rc_layout *L, double left, double...` |
| `paint_positioned_one` | function | `gui/bui_shared.h:550` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th, const bt_positioned *pb, double left...` |
| `paint_replaced_frame` | function | `gui/bui_shared.h:60` | `void paint_replaced_frame(cairo_t *cr, const rd_doc *doc, const rd_block *b, const repl_edges *e, double x, double...` |
| `paint_structured` | function | `gui/bui_shared.h:574` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top, double content_h);` |
| `paint_svg_box` | function | `gui/bui_shared.h:512` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double ow, double oh...` |
| `paint_video_row` | function | `gui/bui_shared.h:457` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `pinned_dy_at` | function | `gui/bui_shared.h:538` | `double pinned_dy_at(const browser_window *w, int box_index, double pin);` |
| `place_inline_replaced` | function | `gui/bui_shared.h:236` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const browser_window *w, const...` |
| `place_line_atom` | function | `gui/bui_shared.h:369` | `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row);` |
| `placeholder_display_size` | function | `gui/bui_shared.h:67` | `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `png_content_box` | function | `gui/bui_shared.h:577` | `void png_content_box(const browser_window *w, double page_w, double png_margin, double *left, double *content_w);` |
| `position_doc` | function | `gui/bui_shared.h:413` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w, double vp_h, rc_layout *L);` |
| `positioned_matrix` | function | `gui/bui_shared.h:540` | `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` |
| `positioned_unproject` | function | `gui/bui_shared.h:544` | `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` |
| `prepare_fetch` | function | `gui/bui_shared.h:114` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg, fetch_prep *pr);` |
| `preview_drop` | function | `gui/bui_shared.h:677` | `void preview_drop(browser_window *w);` |
| `preview_step` | function | `gui/bui_shared.h:678` | `int preview_step(browser_window *w, uint64_t now);` |
| `print_layout` | function | `gui/bui_shared.h:192` | `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w);` |
| `profile_sync` | function | `gui/bui_shared.h:42` | `void profile_sync(browser_window *w);` |
| `rc_add_box` | function | `gui/bui_shared.h:193` | `rc_box *rc_add_box(rc_layout *L);` |
| `rc_add_frag` | function | `gui/bui_shared.h:194` | `rc_frag *rc_add_frag(rc_layout *L);` |
| `rc_add_row` | function | `gui/bui_shared.h:199` | `rc_row *rc_add_row(rc_layout *L);` |
| `rc_box_context` | function | `gui/bui_shared.h:337` | `void rc_box_context(const rc_state *s, double content_w, double *ctx_left, double *ctx_w);` |
| `rc_box_copy_decoration` | function | `gui/bui_shared.h:255` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def);` |
| `rc_box_is_open` | function | `gui/bui_shared.h:184` | `int rc_box_is_open(const rc_state *s, int block_id);` |
| `rc_float_clear` | function | `gui/bui_shared.h:183` | `void rc_float_clear(rc_state *s);` |
| `rc_float_clear_side` | function | `gui/bui_shared.h:188` | `int rc_float_clear_side(rc_state *s, int clear, double margin);` |
| `rc_free` | function | `gui/bui_shared.h:190` | `void rc_free(rc_layout *L);` |
| `read_file` | function | `gui/bui_shared.h:16` | `char *read_file(const char *path, size_t *out_len);` |
| `read_file_bounded` | function | `gui/bui_shared.h:17` | `uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len);` |
| `rebuild_inputs` | function | `gui/bui_shared.h:69` | `void rebuild_inputs(browser_window *w);` |
| `reconcile_boxes` | function | `gui/bui_shared.h:389` | `void reconcile_boxes(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `reconcile_boxes_below` | function | `gui/bui_shared.h:382` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th...` |
| `reconcile_nested_run` | function | `gui/bui_shared.h:386` | `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `redraw` | function | `gui/bui_shared.h:693` | `void redraw(browser_window *w);` |
| `refresh_canvas_slots` | function | `gui/bui_shared.h:583` | `void refresh_canvas_slots(browser_window *w);` |
| `refresh_frame_images` | function | `gui/bui_shared.h:585` | `void refresh_frame_images(browser_window *w);` |
| `refresh_inputs` | function | `gui/bui_shared.h:70` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc);` |
| `remember_visit` | function | `gui/bui_shared.h:43` | `void remember_visit(browser_window *w, const char *url);` |
| `render_apply` | function | `gui/bui_shared.h:149` | `void render_apply(browser_window *w, gui_load *g, int allow_js_nav, int keep);` |
| `render_current` | function | `gui/bui_shared.h:152` | `void render_current(browser_window *w);` |
| `render_current_ex` | function | `gui/bui_shared.h:150` | `void render_current_ex(browser_window *w, int allow_js_nav);` |
| `reopen_closed_tab` | function | `gui/bui_shared.h:686` | `void reopen_closed_tab(browser_window *w);` |
| `repaint_frames_of` | function | `gui/bui_shared.h:588` | `void repaint_frames_of(browser_window *w, const void *engine);` |
| `repl_ascent` | function | `gui/bui_shared.h:511` | `double repl_ascent(const rd_block *b, double h, double font_px);` |
| `repl_edges_x` | function | `gui/bui_shared.h:57` | `double repl_edges_x(const repl_edges *e);` |
| `repl_edges_y` | function | `gui/bui_shared.h:58` | `double repl_edges_y(const repl_edges *e);` |
| `repl_fx` | struct | `gui/bui_shared.h:492` | `` |
| `repl_fx_begin` | function | `gui/bui_shared.h:493` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e, double x, double y, double...` |
| `repl_fx_end` | function | `gui/bui_shared.h:495` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx);` |
| `repl_row_shift` | function | `gui/bui_shared.h:500` | `double repl_row_shift(const rd_doc *doc, const rd_block *b, double slack);` |
| `replaced_is_inline_level` | function | `gui/bui_shared.h:233` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b);` |
| `replaced_opens_inline_line` | function | `gui/bui_shared.h:235` | `size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end);` |
| `resize_edge_at` | function | `gui/bui_shared.h:179` | `uint32_t resize_edge_at(const browser_window *w, double x, double y);` |
| `root_cont_in` | function | `gui/bui_shared.h:320` | `int root_cont_in(const rd_doc *doc, int cid, int float_box);` |
| `root_cont_of` | function | `gui/bui_shared.h:315` | `int root_cont_of(const rd_doc *doc, int cid);` |
| `row_align_offset` | function | `gui/bui_shared.h:460` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_justify_gap` | function | `gui/bui_shared.h:462` | `double row_justify_gap(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_line_slack` | function | `gui/bui_shared.h:459` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_owner_block_id` | function | `gui/bui_shared.h:515` | `int row_owner_block_id(const rc_layout *L, const rc_row *r);` |
| `run_cap_in_box` | function | `gui/bui_shared.h:280` | `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w);` |
| `run_width_cap` | function | `gui/bui_shared.h:281` | `double run_width_cap(const rd_block *b, double avail_w);` |
| `run_width_in_float` | function | `gui/bui_shared.h:350` | `int run_width_in_float(const rd_doc *doc, const rd_block *b);` |
| `runs_share_float` | function | `gui/bui_shared.h:405` | `int runs_share_float(const rd_doc *doc, size_t i, size_t j, int fid);` |
| `save_current_page` | function | `gui/bui_shared.h:676` | `void save_current_page(browser_window *w);` |
| `schedule_js_tick` | function | `gui/bui_shared.h:144` | `void schedule_js_tick(browser_window *w, int next_ms);` |
| `scroll_animate_to` | function | `gui/bui_shared.h:722` | `void scroll_animate_to(browser_window *w, double target);` |
| `scroll_animate_to_ms` | function | `gui/bui_shared.h:721` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);` |
| `scroll_apply_request` | function | `gui/bui_shared.h:607` | `int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);` |
| `scroll_goal` | function | `gui/bui_shared.h:720` | `double scroll_goal(browser_window *w);` |
| `scroll_line_px` | function | `gui/bui_shared.h:718` | `double scroll_line_px(const browser_window *w);` |
| `scroll_max` | function | `gui/bui_shared.h:719` | `double scroll_max(const browser_window *w);` |
| `scroll_to_url_fragment` | function | `gui/bui_shared.h:610` | `void scroll_to_url_fragment(browser_window *w);` |
| `scrollbar_drag_to` | function | `gui/bui_shared.h:177` | `void scrollbar_drag_to(browser_window *w);` |
| `scrollbar_metrics` | function | `gui/bui_shared.h:175` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y, double *track_h, double *thumb_y...` |
| `seed_local_storage` | function | `gui/bui_shared.h:137` | `void seed_local_storage(browser_window *w, tab *t, int trusted);` |
| `seed_session_cookies` | function | `gui/bui_shared.h:134` | `void seed_session_cookies(tab *t, int trusted, const char *url);` |
| `select_box_width` | function | `gui/bui_shared.h:421` | `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `set_cache` | function | `gui/bui_shared.h:75` | `void set_cache(browser_window *w, char *html, size_t len, const char *top);` |
| `set_doc` | function | `gui/bui_shared.h:72` | `void set_doc(browser_window *w, rd_doc *d);` |
| `set_packed_rgba` | function | `gui/bui_shared.h:59` | `void set_packed_rgba(cairo_t *cr, int col);` |
| `set_page_url` | function | `gui/bui_shared.h:617` | `void set_page_url(browser_window *w, const char *url);` |
| `set_rgb_alpha` | function | `gui/bui_shared.h:204` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity);` |
| `settings_field` | function | `gui/bui_shared.h:37` | `tf_field *settings_field(browser_window *w);` |
| `settings_field_changed` | function | `gui/bui_shared.h:38` | `void settings_field_changed(browser_window *w);` |
| `settings_focus_search` | function | `gui/bui_shared.h:36` | `void settings_focus_search(browser_window *w);` |
| `settings_free` | function | `gui/bui_shared.h:30` | `void settings_free(browser_window *w);` |
| `settings_hover` | function | `gui/bui_shared.h:34` | `int settings_hover(browser_window *w, double x, double y);` |
| `settings_key` | function | `gui/bui_shared.h:35` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);` |
| `settings_open` | function | `gui/bui_shared.h:29` | `int settings_open(browser_window *w, const char *query);` |
| `settings_paint` | function | `gui/bui_shared.h:32` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h);` |
| `settings_press` | function | `gui/bui_shared.h:33` | `void settings_press(browser_window *w, double x, double y);` |
| `settings_shown` | function | `gui/bui_shared.h:31` | `int settings_shown(const browser_window *w);` |
| `settle_page` | function | `gui/bui_shared.h:667` | `void settle_page(browser_window *w);` |
| `shift_relative_images` | function | `gui/bui_shared.h:239` | `void shift_relative_images(rc_layout *L, const rd_doc *doc, double content_w);` |
| `show_busy` | function | `gui/bui_shared.h:153` | `void show_busy(browser_window *w);` |
| `show_fetch_error` | function | `gui/bui_shared.h:154` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss, int allowlisted);` |
| `show_images` | function | `gui/bui_shared.h:148` | `void show_images(browser_window *w);` |
| `site_panel_act` | function | `gui/bui_shared.h:690` | `void site_panel_act(browser_window *w, sp_action a);` |
| `site_panel_now` | function | `gui/bui_shared.h:689` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);` |
| `snap_to_device` | function | `gui/bui_shared.h:191` | `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h);` |
| `stop_loading` | function | `gui/bui_shared.h:715` | `int stop_loading(browser_window *w);` |
| `styled_advance` | function | `gui/bui_shared.h:209` | `double styled_advance(cairo_t *cr, const rc_frag *f);` |
| `styled_draw` | function | `gui/bui_shared.h:210` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f);` |
| `submit_form` | function | `gui/bui_shared.h:683` | `void submit_form(browser_window *w, const rd_block *rep);` |
| `submit_form_now` | function | `gui/bui_shared.h:684` | `void submit_form_now(browser_window *w, const rd_block *rep);` |
| `submit_proxy_for_box` | function | `gui/bui_shared.h:599` | `const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);` |
| `surface_from_pixels` | function | `gui/bui_shared.h:78` | `cairo_surface_t *surface_from_pixels(const tab_image *img);` |
| `svg_intrinsic_size` | function | `gui/bui_shared.h:231` | `void svg_intrinsic_size(const rd_block *b, double *out_w, double *out_h);` |
| `svg_pct_height` | function | `gui/bui_shared.h:232` | `int svg_pct_height(const rd_doc *doc, const rd_block *b);` |
| `tab_ctx_release` | function | `gui/bui_shared.h:161` | `void tab_ctx_release(tab_ctx *c);` |
| `tab_drag_motion` | function | `gui/bui_shared.h:167` | `void tab_drag_motion(browser_window *w);` |
| `tab_index_of_uid` | function | `gui/bui_shared.h:624` | `int tab_index_of_uid(const browser_window *w, uint32_t uid);` |
| `tab_move` | function | `gui/bui_shared.h:166` | `void tab_move(browser_window *w, int from, int to);` |
| `tab_new` | function | `gui/bui_shared.h:163` | `void tab_new(browser_window *w, const char *url);` |
| `tab_restore` | function | `gui/bui_shared.h:160` | `void tab_restore(browser_window *w);` |
| `tab_save` | function | `gui/bui_shared.h:159` | `void tab_save(browser_window *w);` |
| `tab_switch` | function | `gui/bui_shared.h:162` | `void tab_switch(browser_window *w, int idx);` |
| `tab_title` | function | `gui/bui_shared.h:168` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap);` |
| `table_solve` | function | `gui/bui_shared.h:327` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `text_atom_continues_line` | function | `gui/bui_shared.h:311` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `toggle_choice` | function | `gui/bui_shared.h:682` | `void toggle_choice(browser_window *w, const rd_block *ctl);` |
| `toggle_fullscreen` | function | `gui/bui_shared.h:50` | `void toggle_fullscreen(browser_window *w);` |
| `toggle_reader` | function | `gui/bui_shared.h:685` | `void toggle_reader(browser_window *w);` |
| `toolbar_top` | function | `gui/bui_shared.h:169` | `double toolbar_top(const browser_window *w);` |
| `toplevel_listener` | variable | `gui/bui_shared.h:696` | `extern const struct xdg_toplevel_listener toplevel_listener;` |
| `uitab_close` | function | `gui/bui_shared.h:164` | `void uitab_close(browser_window *w, int idx);` |
| `update_hover` | function | `gui/bui_shared.h:698` | `void update_hover(browser_window *w);` |
| `url_fragment` | function | `gui/bui_shared.h:609` | `const char *url_fragment(const char *url);` |
| `utf8_clen` | function | `gui/bui_shared.h:205` | `size_t utf8_clen(const char *s, size_t n);` |
| `valign_extend_line` | function | `gui/bui_shared.h:503` | `void valign_extend_line(const rc_state *s, double *h, double *baseline_off);` |
| `valign_feed_parent` | function | `gui/bui_shared.h:506` | `int valign_feed_parent(rc_state *s, const rc_ibox *ib);` |
| `valign_ibox_offset` | function | `gui/bui_shared.h:508` | `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y);` |
| `valign_ibox_raise` | function | `gui/bui_shared.h:510` | `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib);` |
| `valign_in_atom` | function | `gui/bui_shared.h:505` | `int valign_in_atom(const rc_state *s);` |
| `valign_note_frag` | function | `gui/bui_shared.h:501` | `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap, double size, const...` |
| `valign_offset_line` | function | `gui/bui_shared.h:509` | `void valign_offset_line(rc_layout *L, const rc_state *s);` |
| `valign_place_line` | function | `gui/bui_shared.h:504` | `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off);` |
| `valign_raise_atom` | function | `gui/bui_shared.h:507` | `void valign_raise_atom(const rc_state *s, rc_ibox *ib);` |
| `video_at_point` | function | `gui/bui_shared.h:595` | `const char *video_at_point(browser_window *w, double px, double py, const char **host_out);` |
| `video_display_size` | function | `gui/bui_shared.h:447` | `void video_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `video_play` | function | `gui/bui_shared.h:440` | `int video_play(browser_window *w, const char *m3u8_url);` |
| `video_position_s` | function | `gui/bui_shared.h:442` | `double video_position_s(const browser_window *w);` |
| `video_read_frame` | function | `gui/bui_shared.h:439` | `int video_read_frame(browser_window *w);` |
| `video_row_rect` | function | `gui/bui_shared.h:449` | `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, double...` |
| `video_seek_to` | function | `gui/bui_shared.h:441` | `void video_seek_to(browser_window *w, double t);` |
| `video_stop` | function | `gui/bui_shared.h:438` | `void video_stop(browser_window *w);` |
| `video_toggle_pause` | function | `gui/bui_shared.h:443` | `void video_toggle_pause(browser_window *w);` |
| `width` | function | `gui/bui_shared.h:497` | `* percentage width of it is its content width (CSS 2.1 10.3.2, box-sizing honoured). flexed: content_w is * already...` |
| `win_background_ticks` | function | `gui/bui_shared.h:627` | `int win_background_ticks(browser_window *w, uint64_t now);` |
| `win_drain` | function | `gui/bui_shared.h:628` | `void win_drain(browser_window *w);` |
| `win_enqueue` | function | `gui/bui_shared.h:625` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len);` |
| `wm_base_listener` | variable | `gui/bui_shared.h:694` | `extern const struct xdg_wm_base_listener wm_base_listener;` |
| `ws_apply_ops` | function | `gui/bui_shared.h:620` | `void ws_apply_ops(browser_window *w, const tab_page *page);` |
| `xdg_surface_listener` | variable | `gui/bui_shared.h:695` | `extern const struct xdg_surface_listener xdg_surface_listener;` |
| `H2R` | macro | `gui/bui_stack.c:873` | `#define H2R(p,q,t)` |
| `_GNU_SOURCE` | macro | `gui/bui_stack.c:6` | `#define _GNU_SOURCE` |
| `ancestor_alpha` | function | `gui/bui_stack.c:701` | `static double ancestor_alpha(const browser_window *w, int box, int stop)` |
| `apply_transforms_from` | function | `gui/bui_stack.c:92` | `static int apply_transforms_from(cairo_t *cr, const browser_window *w, const rc_layout *L,       ...` |
| `box` | function | `gui/bui_stack.c:1518` | `* content belongs to that box (painted by its own positioned entry). */     if (sub == NULL)` |
| `box_alpha_now` | function | `gui/bui_stack.c:653` | `static double box_alpha_now(const pv_box_def *def, uint64_t elapsed_ms)` |
| `box_forms_stacking_context` | function | `gui/bui_stack.c:220` | `int box_forms_stacking_context(const pv_box_def *def)` |
| `box_is_transformed` | function | `gui/bui_stack.c:1335` | `int box_is_transformed(const pv_box_def *d)` |
| `box_transform_matrix` | function | `gui/bui_stack.c:271` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,                      ...` |
| `box_within` | function | `gui/bui_stack.c:1253` | `int box_within(const rd_doc *doc, int box, int root)` |
| `bui_blend_operator` | function | `gui/bui_stack.c:399` | `static cairo_operator_t bui_blend_operator(int mix_blend)` |
| `bui_build_mask` | function | `gui/bui_stack.c:540` | `static cairo_surface_t *bui_build_mask(const pv_box_def *def, const rc_box *bx_in,               ...` |
| `bui_gaussian_blur_surface` | function | `gui/bui_stack.c:425` | `static void bui_gaussian_blur_surface(cairo_surface_t *surf, double sigma)` |
| `bui_mask_ref_rect` | function | `gui/bui_stack.c:524` | `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` |
| `bui_paint_backdrop_blur` | function | `gui/bui_stack.c:468` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,                                 ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:748` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,            ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:1172` | `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,              ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:1673` | `bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin,   ...` |
| `bui_skew_tan` | function | `gui/bui_stack.c:264` | `static double bui_skew_tan(int deg)` |
| `compositing` | function | `gui/bui_stack.c:1188` | `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...` |
| `corner` | function | `gui/bui_stack.c:781` | `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);` |
| `cull_band` | function | `gui/bui_stack.c:1065` | `static void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)` |
| `fill` | function | `gui/bui_stack.c:1083` | `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...` |
| `flow_group_close` | function | `gui/bui_stack.c:738` | `void flow_group_close(cairo_t *cr, double alpha)` |
| `flow_group_open` | function | `gui/bui_stack.c:731` | `int flow_group_open(cairo_t *cr, const browser_window *w, int box, int stop, double *alpha)` |
| `flow_group_open_self` | function | `gui/bui_stack.c:723` | `int flow_group_open_self(cairo_t *cr, const pv_box_def *def, const browser_window *w, double *alpha)` |
| `flow_row_transparent` | function | `gui/bui_stack.c:715` | `int flow_row_transparent(const browser_window *w, int box, int stop)` |
| `fragment` | function | `gui/bui_stack.c:78` | `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using  * blk->block_id alo...` |
| `limits` | function | `gui/bui_stack.c:967` | `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box  * grouped this w...` |
| `made` | function | `gui/bui_stack.c:817` | `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...` |
| `ov_box_bounds` | function | `gui/bui_stack.c:19` | `static int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)` |
| `ov_content_rect` | function | `gui/bui_stack.c:62` | `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,                             do...` |
| `ov_reconcile` | function | `gui/bui_stack.c:210` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const rd_doc *doc, int block_id,...` |
| `ov_reconcile_at` | function | `gui/bui_stack.c:169` | `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,                       ...` |
| `paint_box_and_direct_rows` | function | `gui/bui_stack.c:1094` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,               ...` |
| `paint_box_decoration_grouped` | function | `gui/bui_stack.c:1036` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,                                ...` |
| `paint_nested_children` | function | `gui/bui_stack.c:1650` | `void paint_nested_children(cairo_t *cr, browser_window *w,                                    con...` |
| `paint_oof_sub` | function | `gui/bui_stack.c:1264` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,                        ...` |
| `paint_owned_negz` | function | `gui/bui_stack.c:1634` | `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,                 ...` |
| `paint_positioned_one` | function | `gui/bui_stack.c:1348` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,                    ...` |
| `paint_positioned_placed` | function | `gui/bui_stack.c:1383` | `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,          ...` |
| `pinned_dy` | function | `gui/bui_stack.c:1234` | `static double pinned_dy(const browser_window *w, int box_index)` |
| `pinned_dy_at` | function | `gui/bui_stack.c:1229` | `double pinned_dy_at(const browser_window *w, int box_index, double pin)` |
| `positioned_matrix` | function | `gui/bui_stack.c:118` | `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,      ...` |
| `positioned_unproject` | function | `gui/bui_stack.c:150` | `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,   ...` |
| `rows` | function | `gui/bui_stack.c:77` | `* RC_IMAGE rows (see its declaration);` |
| `sub_defer_root` | function | `gui/bui_stack.c:1241` | `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` |
| `the` | function | `gui/bui_stack.c:921` | `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...` |
| `_GNU_SOURCE` | macro | `gui/bui_tabs.c:6` | `#define _GNU_SOURCE` |
| `arrives` | function | `gui/bui_tabs.c:29` | `* on screen until the result arrives (deliver_fetch_result renders it). about:blank  * and local ...` |
| `chrome_hot_at` | function | `gui/bui_tabs.c:672` | `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` |
| `chrome_of` | function | `gui/bui_tabs.c:444` | `chl_layout chrome_of(const browser_window *w)` |
| `content_geometry` | function | `gui/bui_tabs.c:514` | `void content_geometry(const browser_window *w, double *top, double *height)` |
| `content_margin_x` | function | `gui/bui_tabs.c:548` | `double content_margin_x(const browser_window *w)` |
| `content_margins_x` | function | `gui/bui_tabs.c:559` | `static double content_margins_x(const browser_window *w)` |
| `content_width` | function | `gui/bui_tabs.c:564` | `double content_width(const browser_window *w)` |
| `draw_scrollbar` | function | `gui/bui_tabs.c:633` | `void draw_scrollbar(cairo_t *cr, const browser_window *w)` |
| `free_live_page` | function | `gui/bui_tabs.c:270` | `static void free_live_page(browser_window *w)` |
| `hot_actionable` | function | `gui/bui_tabs.c:684` | `int hot_actionable(const browser_window *w, ui_hot hot)` |
| `html_center_offset` | function | `gui/bui_tabs.c:574` | `double html_center_offset(const browser_window *w)` |
| `load_settings_page` | function | `gui/bui_tabs.c:12` | `static void load_settings_page(browser_window *w, const char *query)` |
| `menu_layout_of` | function | `gui/bui_tabs.c:696` | `am_layout menu_layout_of(const browser_window *w)` |
| `page_side` | function | `gui/bui_tabs.c:544` | `static double page_side(const browser_window *w, int side)` |
| `resolve` | function | `gui/bui_tabs.c:178` | `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...` |
| `scrollbar_drag_to` | function | `gui/bui_tabs.c:616` | `void scrollbar_drag_to(browser_window *w)` |
| `scrollbar_metrics` | function | `gui/bui_tabs.c:588` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,                 ...` |
| `strcmp` | function | `gui/bui_tabs.c:111` | `&& strcmp(auth_host_buf, w->auth_host) != 0)` |
| `tab_ctx_release` | function | `gui/bui_tabs.c:281` | `void tab_ctx_release(tab_ctx *c)` |
| `tab_move` | function | `gui/bui_tabs.c:456` | `void tab_move(browser_window *w, int from, int to)` |
| `tab_restore` | function | `gui/bui_tabs.c:244` | `void tab_restore(browser_window *w)` |
| `tab_save` | function | `gui/bui_tabs.c:215` | `void tab_save(browser_window *w)` |
| `tab_show_ready` | function | `gui/bui_tabs.c:310` | `static void tab_show_ready(browser_window *w)` |
| `tab_switch` | function | `gui/bui_tabs.c:319` | `void tab_switch(browser_window *w, int idx)` |
| `tab_title` | function | `gui/bui_tabs.c:483` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` |
| `tabbar_top` | function | `gui/bui_tabs.c:503` | `static double tabbar_top(const browser_window *w)` |
| `toolbar_top` | function | `gui/bui_tabs.c:510` | `double toolbar_top(const browser_window *w)` |
| `uitab_close` | function | `gui/bui_tabs.c:387` | `void uitab_close(browser_window *w, int idx)` |
| `HarfBuzz` | function | `gui/bui_text.c:189` | `* descriptor via HarfBuzz (text_shape);` |
| `_GNU_SOURCE` | macro | `gui/bui_text.c:6` | `#define _GNU_SOURCE` |
| `area` | function | `gui/bui_text.c:404` | `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding  * and border...` |
| `atoms_extend_line` | function | `gui/bui_text.c:493` | `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,                        ...` |
| `block_margins` | function | `gui/bui_text.c:369` | `void block_margins(const ui_theme *th, const rd_block *b,                           double cb_w, ...` |
| `block_style` | function | `gui/bui_text.c:341` | `void block_style(const ui_theme *th, const rd_block *b,                         double *size, int...` |
| `content_font` | function | `gui/bui_text.c:222` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family,                    ...` |
| `content_font_ex` | function | `gui/bui_text.c:200` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,                 ...` |
| `draw_slice` | function | `gui/bui_text.c:271` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` |
| `family_face` | function | `gui/bui_text.c:178` | `static const char *family_face(int family)` |
| `flow_emit_frag` | function | `gui/bui_text.c:697` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,                         ...` |
| `flow_smallcaps_word` | function | `gui/bui_text.c:770` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,                               ...` |
| `flush_line` | function | `gui/bui_text.c:582` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `frag_styled` | function | `gui/bui_text.c:289` | `int frag_styled(const rc_frag *f)` |
| `leave_inline_box` | function | `gui/bui_text.c:464` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)` |
| `line_limit` | function | `gui/bui_text.c:106` | `double line_limit(const rc_state *s, double content_w)` |
| `line_owner` | function | `gui/bui_text.c:571` | `static int line_owner(const rc_layout *L, const rc_state *s)` |
| `open_line` | function | `gui/bui_text.c:678` | `void open_line(rc_layout *L, rc_state *s)` |
| `open_line_height` | function | `gui/bui_text.c:663` | `double open_line_height(const rc_state *s, const ui_theme *th)` |
| `rc_add_box` | function | `gui/bui_text.c:138` | `rc_box *rc_add_box(rc_layout *L)` |
| `rc_add_frag` | function | `gui/bui_text.c:151` | `rc_frag *rc_add_frag(rc_layout *L)` |
| `rc_add_row` | function | `gui/bui_text.c:166` | `rc_row *rc_add_row(rc_layout *L)` |
| `rc_float_bottom` | function | `gui/bui_text.c:12` | `static double rc_float_bottom(const rc_state *s)` |
| `rc_float_clear` | function | `gui/bui_text.c:21` | `void rc_float_clear(rc_state *s)` |
| `rc_float_clear_side` | function | `gui/bui_text.c:31` | `int rc_float_clear_side(rc_state *s, int clear, double margin)` |
| `rc_float_fit_line` | function | `gui/bui_text.c:87` | `static void rc_float_fit_line(rc_state *s, double line_h)` |
| `rc_float_refresh` | function | `gui/bui_text.c:51` | `static void rc_float_refresh(rc_state *s, double line_h)` |
| `rc_free` | function | `gui/bui_text.c:114` | `void rc_free(rc_layout *L)` |
| `set_rgb_alpha` | function | `gui/bui_text.c:229` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` |
| `sites` | function | `gui/bui_text.c:213` | `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */     if (wfh != 0u ...` |
| `styled_advance` | function | `gui/bui_text.c:296` | `double styled_advance(cairo_t *cr, const rc_frag *f)` |
| `styled_draw` | function | `gui/bui_text.c:318` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` |
| `utf8_clen` | function | `gui/bui_text.c:238` | `size_t utf8_clen(const char *s, size_t n)` |
| `rgb_from_packed` | function | `gui/bui_theme.c:198` | `ui_rgb rgb_from_packed(int packed)` |
| `set_rgb` | function | `gui/bui_theme.c:203` | `void set_rgb(cairo_t *cr, ui_rgb c)` |
| `ui_theme_dark` | function | `gui/bui_theme.c:91` | `ui_theme ui_theme_dark(void)` |
| `ui_theme_default` | function | `gui/bui_theme.c:15` | `ui_theme ui_theme_default(void)` |
| `ui_theme_for` | function | `gui/bui_theme.c:189` | `ui_theme ui_theme_for(int mode)` |
| `ui_theme_sepia` | function | `gui/bui_theme.c:137` | `ui_theme ui_theme_sepia(void)` |
| `valign_extend_line` | function | `gui/bui_valign.c:27` | `void valign_extend_line(const rc_state *s, double *h, double *baseline_off)` |
| `valign_ibox_offset` | function | `gui/bui_valign.c:85` | `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y)` |
| `valign_ibox_raise` | function | `gui/bui_valign.c:73` | `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)` |
| `valign_in_atom` | function | `gui/bui_valign.c:118` | `int valign_in_atom(const rc_state *s)` |
| `valign_note_frag` | function | `gui/bui_valign.c:10` | `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,  ...` |
| `valign_offset_line` | function | `gui/bui_valign.c:97` | `void valign_offset_line(rc_layout *L, const rc_state *s)` |
| `valign_place_line` | function | `gui/bui_valign.c:43` | `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off)` |
| `valign_raise_atom` | function | `gui/bui_valign.c:60` | `void valign_raise_atom(const rc_state *s, rc_ibox *ib)` |
| `AA_QUEUE_MAX` | macro | `gui/bui_window.h:195` | `#define AA_QUEUE_MAX` |
| `FREEDOM_BUI_WINDOW_H` | macro | `gui/bui_window.h:7` | `#define FREEDOM_BUI_WINDOW_H` |
| `HIST_STEP_DEPTH_MAX` | macro | `gui/bui_window.h:894` | `#define HIST_STEP_DEPTH_MAX` |
| `JS_NAV_MAX` | macro | `gui/bui_window.h:892` | `#define JS_NAV_MAX` |
| `OMNI_MAX_SUGG` | macro | `gui/bui_window.h:147` | `#define OMNI_MAX_SUGG` |
| `UI_AREA_ROWS` | macro | `gui/bui_window.h:159` | `#define UI_AREA_ROWS` |
| `UI_AREA_SCROLL_W` | macro | `gui/bui_window.h:160` | `#define UI_AREA_SCROLL_W` |
| `UI_BTN_LEFT` | macro | `gui/bui_window.h:126` | `#define UI_BTN_LEFT` |
| `UI_BTN_MIDDLE` | macro | `gui/bui_window.h:127` | `#define UI_BTN_MIDDLE` |
| `UI_BUTTON_HPAD` | macro | `gui/bui_window.h:178` | `#define UI_BUTTON_HPAD` |
| `UI_CONTROL_FONT` | macro | `gui/bui_window.h:170` | `#define UI_CONTROL_FONT` |
| `UI_CURSOR_SIZE` | macro | `gui/bui_window.h:145` | `#define UI_CURSOR_SIZE` |
| `UI_FIELD_AVG_ADVANCE` | macro | `gui/bui_window.h:157` | `#define UI_FIELD_AVG_ADVANCE` |
| `UI_FIELD_AVG_SERIF` | macro | `gui/bui_window.h:158` | `#define UI_FIELD_AVG_SERIF` |
| `UI_FIELD_COLS` | macro | `gui/bui_window.h:156` | `#define UI_FIELD_COLS` |
| `UI_FIELD_RADIUS` | macro | `gui/bui_window.h:162` | `#define UI_FIELD_RADIUS` |
| `UI_FORM_FIELDS_MAX` | macro | `gui/bui_window.h:179` | `#define UI_FORM_FIELDS_MAX` |
| `UI_HOT_NONE` | macro | `gui/bui_window.h:202` | `#define UI_HOT_NONE` |
| `UI_HOT_PART` | macro | `gui/bui_window.h:203` | `#define UI_HOT_PART(h)` |
| `UI_HOT_TAB` | macro | `gui/bui_window.h:204` | `#define UI_HOT_TAB(h)` |
| `UI_IMAGE_MAX_BODY` | macro | `gui/bui_window.h:217` | `#define UI_IMAGE_MAX_BODY` |
| `UI_INPUT_MEASURE_W` | macro | `gui/bui_window.h:176` | `#define UI_INPUT_MEASURE_W` |
| `UI_INPUT_PAD` | macro | `gui/bui_window.h:167` | `#define UI_INPUT_PAD` |
| `UI_INPUT_WIDTH` | macro | `gui/bui_window.h:177` | `#define UI_INPUT_WIDTH` |
| `UI_LIST_INDENT` | macro | `gui/bui_window.h:131` | `#define UI_LIST_INDENT` |
| `UI_MARGIN` | macro | `gui/bui_window.h:125` | `#define UI_MARGIN` |
| `UI_MAX_TABS` | macro | `gui/bui_window.h:262` | `#define UI_MAX_TABS` |
| `UI_OMNI_ROW_H` | macro | `gui/bui_window.h:148` | `#define UI_OMNI_ROW_H` |
| `UI_OVERLINE_OFFSET` | macro | `gui/bui_window.h:187` | `#define UI_OVERLINE_OFFSET` |
| `UI_PLACEHOLDER_OPACITY` | macro | `gui/bui_window.h:153` | `#define UI_PLACEHOLDER_OPACITY` |
| `UI_READER_COLUMN_W` | macro | `gui/bui_window.h:776` | `#define UI_READER_COLUMN_W` |
| `UI_RESIZE_MARGIN` | macro | `gui/bui_window.h:142` | `#define UI_RESIZE_MARGIN` |
| `UI_SCROLLBAR_MIN` | macro | `gui/bui_window.h:137` | `#define UI_SCROLLBAR_MIN` |
| `UI_SCROLLBAR_PAD` | macro | `gui/bui_window.h:138` | `#define UI_SCROLLBAR_PAD` |
| `UI_SCROLLBAR_W` | macro | `gui/bui_window.h:136` | `#define UI_SCROLLBAR_W` |
| `UI_SELECT_ARROW_W` | macro | `gui/bui_window.h:164` | `#define UI_SELECT_ARROW_W` |
| `UI_SELECT_BOX_ARROW_W` | macro | `gui/bui_window.h:165` | `#define UI_SELECT_BOX_ARROW_W` |
| `UI_SELECT_CHEVRON_W` | macro | `gui/bui_window.h:166` | `#define UI_SELECT_CHEVRON_W` |
| `UI_SELECT_PAD_L` | macro | `gui/bui_window.h:163` | `#define UI_SELECT_PAD_L` |
| `UI_SLICE_MAX` | macro | `gui/bui_window.h:191` | `#define UI_SLICE_MAX` |
| `UI_STRIKE_OFFSET` | macro | `gui/bui_window.h:186` | `#define UI_STRIKE_OFFSET` |
| `UI_TICK_SIZE` | macro | `gui/bui_window.h:161` | `#define UI_TICK_SIZE` |
| `UI_TOAST_PAD` | macro | `gui/bui_window.h:146` | `#define UI_TOAST_PAD` |
| `UI_TOOLBAR_H` | macro | `gui/bui_window.h:124` | `#define UI_TOOLBAR_H` |
| `UI_TWO_PI` | macro | `gui/bui_window.h:149` | `#define UI_TWO_PI` |
| `UI_UNDERLINE_OFFSET` | macro | `gui/bui_window.h:184` | `#define UI_UNDERLINE_OFFSET` |
| `UI_UNDERLINE_THICK` | macro | `gui/bui_window.h:185` | `#define UI_UNDERLINE_THICK` |
| `addr` | type_alias | `gui/bui_window.h:754` | `typedef struct fip_hit { uintptr_t addr;` |
| `allowlisted` | type_alias | `gui/bui_window.h:834` | `typedef struct fetch_prep { int allowlisted;` |
| `browser_window` | struct | `gui/bui_window.h:349` | `` |
| `bs` | type_alias | `gui/bui_window.h:320` | `typedef struct tab_ctx { browser_state bs;` |
| `delay` | function | `gui/bui_window.h:489` | `* timer delay (tab_page.next_timer_ms);` |
| `fetch_job` | struct | `gui/bui_window.h:845` | `` |
| `fetch_prep` | struct | `gui/bui_window.h:834` | `` |
| `fields` | function | `gui/bui_window.h:266` | `* fields (so the 200+ render/event call sites stay unchanged);` |
| `fip_hit` | struct | `gui/bui_window.h:755` | `` |
| `freebug_window` | type_alias | `gui/bui_window.h:764` | `typedef struct freebug_window freebug_window;` |
| `gui_load` | struct | `gui/bui_window.h:843` | `` |
| `gui_load` | struct | `gui/bui_window.h:897` | `` |
| `gui_net_ctx` | struct | `gui/bui_window.h:823` | `` |
| `gui_sub_prep` | struct | `gui/bui_window.h:808` | `` |
| `l` | type_alias | `gui/bui_window.h:897` | `typedef struct gui_load { pgl_load l;` |
| `landed` | function | `gui/bui_window.h:472` | `* yet when the document landed (spec/anchor.md);` |
| `ln` | type_alias | `gui/bui_window.h:807` | `typedef struct gui_sub_prep { ln_result ln;` |
| `main` | function | `gui/bui_window.h:668` | `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...` |
| `page_live` | struct | `gui/bui_window.h:274` | `` |
| `painter` | function | `gui/bui_window.h:123` | `* truth for the painter (gui/bui_chrome.c) and every pointer hit-test. */ #define UI_TOOLBAR_H CHL_TOOLBAR_H #define...` |
| `pl` | type_alias | `gui/bui_window.h:799` | `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;` |
| `repl_edges` | struct | `gui/bui_window.h:799` | `` |
| `sub_defer_item` | struct | `gui/bui_window.h:512` | `` |
| `tab_ctx` | struct | `gui/bui_window.h:321` | `` |
| `tab_page` | struct | `gui/bui_window.h:767` | `` |
| `ui_bg_image` | struct | `gui/bui_window.h:251` | `` |
| `ui_hot` | type_alias | `gui/bui_window.h:201` | `typedef int ui_hot;` |
| `ui_image` | struct | `gui/bui_window.h:236` | `` |
| `ui_input_state` | struct | `gui/bui_window.h:209` | `` |
| `win_act` | struct | `gui/bui_window.h:640` | `` |
| `write_fd` | type_alias | `gui/bui_window.h:844` | `typedef struct fetch_job { int write_fd;` |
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

Next: [SYMBOLS_p5.md](SYMBOLS_p5.md)
