# Symbols (page 5 of 34)
Previous: [SYMBOLS_p4.md](SYMBOLS_p4.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `freebug_owns_surface` | function | `gui/bui_shared.h:973` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);` |
| `freebug_panes_invalidate` | function | `gui/bui_shared.h:975` | `void freebug_panes_invalidate(browser_window *w);` |
| `freebug_pointer_axis` | function | `gui/bui_shared.h:981` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);` |
| `freebug_pointer_button` | function | `gui/bui_shared.h:978` | `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);` |
| `freebug_pointer_motion` | function | `gui/bui_shared.h:980` | `void freebug_pointer_motion(browser_window *w);` |
| `freebug_redraw` | function | `gui/bui_shared.h:969` | `void freebug_redraw(browser_window *w);` |
| `freebug_show` | function | `gui/bui_shared.h:970` | `void freebug_show(browser_window *w);` |
| `freebug_toggle` | function | `gui/bui_shared.h:971` | `void freebug_toggle(browser_window *w);` |
| `freedom_write_dir` | function | `gui/bui_shared.h:22` | `int freedom_write_dir(char *out, size_t cap);` |
| `g_net_closed` | variable | `gui/bui_shared.h:153` | `extern int g_net_closed;` |
| `g_operator_insecure` | variable | `gui/bui_shared.h:151` | `extern int g_operator_insecure;` |
| `geom_from_layout` | function | `gui/bui_shared.h:782` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w...` |
| `go_omnibox` | function | `gui/bui_shared.h:984` | `void go_omnibox(browser_window *w);` |
| `grid_cell` | struct | `gui/bui_shared.h:427` | `` |
| `grid_flow_columns` | function | `gui/bui_shared.h:431` | `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n);` |
| `grid_intrinsic_w` | function | `gui/bui_shared.h:439` | `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `grid_item_cell` | function | `gui/bui_shared.h:428` | `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out);` |
| `grid_solve_columns` | function | `gui/bui_shared.h:434` | `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const...` |
| `grow_container` | function | `gui/bui_shared.h:455` | `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth);` |
| `grow_record` | function | `gui/bui_shared.h:452` | `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items);` |
| `gui_async_fetch` | function | `gui/bui_shared.h:166` | `int gui_async_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_ext_fetch` | function | `gui/bui_shared.h:156` | `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *method, const char...` |
| `gui_image_fetch` | function | `gui/bui_shared.h:170` | `int gui_image_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch_bg` | function | `gui/bui_shared.h:174` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_load_free` | function | `gui/bui_shared.h:898` | `void gui_load_free(gui_load *g);` |
| `gui_net_ctx_free` | function | `gui/bui_shared.h:163` | `void gui_net_ctx_free(void *p);` |
| `gui_net_ctx_new` | function | `gui/bui_shared.h:164` | `gui_net_ctx *gui_net_ctx_new(browser_window *w);` |
| `gui_net_ctx_retire` | function | `gui/bui_shared.h:165` | `void gui_net_ctx_retire(gui_net_ctx *c);` |
| `gui_prof_log` | function | `gui/bui_shared.h:790` | `void gui_prof_log(const char *what, double ms);` |
| `gui_prof_now_ms` | function | `gui/bui_shared.h:789` | `double gui_prof_now_ms(void);` |
| `gui_seed_extensions` | function | `gui/bui_shared.h:244` | `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup);` |
| `gui_subresource_fetch` | function | `gui/bui_shared.h:159` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_viewport_h` | function | `gui/bui_shared.h:251` | `int gui_viewport_h(const browser_window *w);` |
| `gui_viewport_w` | function | `gui/bui_shared.h:250` | `int gui_viewport_w(const browser_window *w);` |
| `gui_ws_emit` | function | `gui/bui_shared.h:838` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);` |
| `held` | function | `gui/bui_shared.h:999` | `* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id...` |
| `history_step` | function | `gui/bui_shared.h:842` | `void history_step(browser_window *w, int steps);` |
| `hit_layout` | function | `gui/bui_shared.h:810` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int...` |
| `hit_layout_done` | function | `gui/bui_shared.h:812` | `void hit_layout_done(rc_layout *own, int owned);` |
| `hit_scroll` | function | `gui/bui_shared.h:813` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);` |
| `holds` | function | `gui/bui_shared.h:534` | `* beside what the line already holds (CSS 2.1 9.5.1). 0 with nothing changed when it does not. */ int...` |
| `host_from_url` | function | `gui/bui_shared.h:91` | `int host_from_url(const char *url, char *out, size_t outsz);` |
| `host_list_edit` | function | `gui/bui_shared.h:25` | `int host_list_edit(browser_window *w, int sel, const char *host, int add);` |
| `hot_actionable` | function | `gui/bui_shared.h:292` | `int hot_actionable(const browser_window *w, ui_hot hot);` |
| `html_center_offset` | function | `gui/bui_shared.h:284` | `double html_center_offset(const browser_window *w);` |
| `http_cache_enable` | function | `gui/bui_shared.h:26` | `void http_cache_enable(browser_window *w, int on);` |
| `icon_atom_box` | function | `gui/bui_shared.h:461` | `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate);` |
| `identity_commit` | function | `gui/bui_shared.h:264` | `void identity_commit(browser_window *w);` |
| `identity_load` | function | `gui/bui_shared.h:265` | `void identity_load(browser_window *w);` |
| `image_alt_flows` | function | `gui/bui_shared.h:109` | `int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w);` |
| `image_ask` | function | `gui/bui_shared.h:234` | `void image_ask(browser_window *w, const char *href, int *state);` |
| `image_at_point` | function | `gui/bui_shared.h:1042` | `const rd_block *image_at_point(browser_window *w, double px, double py);` |
| `image_display_size` | function | `gui/bui_shared.h:106` | `int image_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `image_is_alt_text` | function | `gui/bui_shared.h:108` | `int image_is_alt_text(const rd_block *blk);` |
| `image_min_width` | function | `gui/bui_shared.h:105` | `double image_min_width(const rd_doc *doc, const rd_block *blk);` |
| `image_row_rect` | function | `gui/bui_shared.h:594` | `int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, int...` |
| `images_land` | function | `gui/bui_shared.h:804` | `void images_land(browser_window *w);` |
| `img_css_h` | function | `gui/bui_shared.h:138` | `uint32_t img_css_h(const tab_image *img);` |
| `img_css_w` | function | `gui/bui_shared.h:137` | `uint32_t img_css_w(const tab_image *img);` |
| `init_net_config` | function | `gui/bui_shared.h:88` | `void init_net_config(browser_window *w);` |
| `input_at_point` | function | `gui/bui_shared.h:939` | `const rd_block *input_at_point(browser_window *w, double px, double py);` |
| `input_box_width` | function | `gui/bui_shared.h:576` | `double input_box_width(double content_w);` |
| `input_field_width` | function | `gui/bui_shared.h:577` | `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b, double content_w);` |
| `input_in_layout` | function | `gui/bui_shared.h:936` | `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...` |
| `input_is_editable` | function | `gui/bui_shared.h:93` | `int input_is_editable(int input_type);` |
| `input_post` | function | `gui/bui_shared.h:931` | `void input_post(browser_window *w, iq_item *it);` |
| `input_pump` | function | `gui/bui_shared.h:930` | `void input_pump(browser_window *w);` |
| `is_canvas_href` | function | `gui/bui_shared.h:232` | `int is_canvas_href(const char *href);` |
| `is_frame_href` | function | `gui/bui_shared.h:231` | `int is_frame_href(const char *href);` |
| `is_https_url` | function | `gui/bui_shared.h:89` | `int is_https_url(const char *s);` |
| `is_overlay_http_url` | function | `gui/bui_shared.h:90` | `int is_overlay_http_url(const char *s);` |
| `iscroll_apply` | function | `gui/bui_shared.h:683` | `int iscroll_apply(const browser_window *w, rc_layout *L, int fresh);` |
| `iscroll_by` | function | `gui/bui_shared.h:693` | `int iscroll_by(browser_window *w, double px, double py, double delta, int animate);` |
| `iscroll_container` | function | `gui/bui_shared.h:677` | `int iscroll_container(const pv_box_def *d);` |
| `iscroll_drag_to` | function | `gui/bui_shared.h:709` | `void iscroll_drag_to(browser_window *w);` |
| `iscroll_misses` | function | `gui/bui_shared.h:680` | `int iscroll_misses(const rc_view *v, double y);` |
| `iscroll_move` | function | `gui/bui_shared.h:695` | `int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta);` |
| `iscroll_out_of_view` | function | `gui/bui_shared.h:679` | `int iscroll_out_of_view(const rc_view *v, double top, double h);` |
| `iscroll_page` | function | `gui/bui_shared.h:698` | `void iscroll_page(browser_window *w);` |
| `iscroll_paint_thumb` | function | `gui/bui_shared.h:710` | `void iscroll_paint_thumb(cairo_t *cr, browser_window *w);` |
| `iscroll_press` | function | `gui/bui_shared.h:708` | `int iscroll_press(browser_window *w);` |
| `iscroll_request` | function | `gui/bui_shared.h:702` | `void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n);` |
| `iscroll_reveal` | function | `gui/bui_shared.h:705` | `int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h, double *top, double...` |
| `iscroll_settle` | function | `gui/bui_shared.h:700` | `void iscroll_settle(browser_window *w, const rc_layout *L);` |
| `iscroll_step` | function | `gui/bui_shared.h:696` | `void iscroll_step(browser_window *w);` |
| `iscroll_views` | function | `gui/bui_shared.h:685` | `void iscroll_views(const browser_window *w, rc_layout *L);` |
| `item_at_level` | function | `gui/bui_shared.h:464` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `item_child_cont` | function | `gui/bui_shared.h:468` | `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid);` |
| `item_declared_basis` | function | `gui/bui_shared.h:406` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd, double content_w);` |
| `item_least_w` | function | `gui/bui_shared.h:405` | `double item_least_w(const item_sides *sd);` |
| `item_max_contribution` | function | `gui/bui_shared.h:423` | `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k...` |
| `item_min_contribution` | function | `gui/bui_shared.h:418` | `double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k...` |
| `item_order_at` | function | `gui/bui_shared.h:476` | `int item_order_at(const rd_doc *doc, size_t b0, int cid);` |
| `item_segment_end` | function | `gui/bui_shared.h:447` | `size_t item_segment_end(const rd_doc *doc, size_t k, size_t end, int cid, int *seg_cont);` |
| `item_segments_basis` | function | `gui/bui_shared.h:478` | `double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `js_same_doc_fragment` | function | `gui/bui_shared.h:834` | `const char *js_same_doc_fragment(browser_window *w, const tab_page *p);` |
| `key_repeat_fire` | function | `gui/bui_shared.h:1006` | `void key_repeat_fire(browser_window *w);` |
| `key_sym_to_js_key` | function | `gui/bui_shared.h:115` | `const char *key_sym_to_js_key(xkb_keysym_t sym);` |
| `key_sym_to_keycode` | function | `gui/bui_shared.h:116` | `int key_sym_to_keycode(xkb_keysym_t sym);` |
| `key_wait_step` | function | `gui/bui_shared.h:932` | `int key_wait_step(browser_window *w, uint64_t now);` |
| `keyboard_listener` | variable | `gui/bui_shared.h:1007` | `extern const struct wl_keyboard_listener keyboard_listener;` |
| `layout_bfc` | function | `gui/bui_shared.h:520` | `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc, size_t start, size_t end...` |
| `layout_cache_free` | function | `gui/bui_shared.h:793` | `void layout_cache_free(browser_window *w);` |
| `layout_container` | function | `gui/bui_shared.h:486` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_doc` | function | `gui/bui_shared.h:570` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w, rc_layout *L);` |
| `layout_float_band` | function | `gui/bui_shared.h:565` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_for_frame` | function | `gui/bui_shared.h:791` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w, double content_h);` |
| `leave_inline_box` | function | `gui/bui_shared.h:338` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id);` |
| `line_limit` | function | `gui/bui_shared.h:310` | `double line_limit(const rc_state *s, double content_w);` |
| `line_mate_box` | function | `gui/bui_shared.h:357` | `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align);` |
| `link_at_point` | function | `gui/bui_shared.h:814` | `const char *link_at_point(browser_window *w, double px, double py);` |
| `live_frame_view` | function | `gui/bui_shared.h:799` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft, char abs[URL_MAX_LEN + 1]);` |
| `live_release` | function | `gui/bui_shared.h:247` | `void live_release(page_live *l);` |
| `load_bg_images` | function | `gui/bui_shared.h:237` | `void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy);` |
| `load_current` | function | `gui/bui_shared.h:983` | `void load_current(browser_window *w);` |
| `load_favorites` | function | `gui/bui_shared.h:82` | `void load_favorites(browser_window *w);` |
| `load_images` | function | `gui/bui_shared.h:235` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int defer);` |
| `load_launch` | function | `gui/bui_shared.h:259` | `int load_launch(browser_window *w, fetch_job *j);` |
| `load_requests_reset` | function | `gui/bui_shared.h:135` | `void load_requests_reset(browser_window *w);` |
| `measure_cell_w` | function | `gui/bui_shared.h:387` | `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `measure_float_lines_w` | function | `gui/bui_shared.h:393` | `double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_flow` | function | `gui/bui_shared.h:448` | `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root);` |
| `measure_inner_w` | function | `gui/bui_shared.h:395` | `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_slice` | function | `gui/bui_shared.h:327` | `double measure_slice(cairo_t *cr, const char *s, size_t n);` |
| `memo_surface_free` | function | `gui/bui_shared.h:230` | `void memo_surface_free(void *v);` |
| `menu_activate` | function | `gui/bui_shared.h:955` | `void menu_activate(browser_window *w, int row, am_part part);` |
| `mse_close_frame` | function | `gui/bui_shared.h:606` | `void mse_close_frame(void *engine);` |
| `mse_for_frame` | function | `gui/bui_shared.h:605` | `void *mse_for_frame(tab *t);` |
| `mse_for_tab` | function | `gui/bui_shared.h:604` | `msp_hub *mse_for_tab(tab *t);` |
| `mse_step` | function | `gui/bui_shared.h:614` | `void mse_step(browser_window *w);` |
| `mse_timeout` | function | `gui/bui_shared.h:613` | `int mse_timeout(browser_window *w, uint64_t now);` |
| `nav_supersede` | function | `gui/bui_shared.h:226` | `void nav_supersede(browser_window *w);` |
| `navigate_fragment` | function | `gui/bui_shared.h:833` | `void navigate_fragment(browser_window *w, const char *fragment);` |
| `navigate_fragment_ex` | function | `gui/bui_shared.h:832` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);` |
| `negz_owner_box` | function | `gui/bui_shared.h:757` | `int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);` |
| `nested_cont_basis` | function | `gui/bui_shared.h:409` | `double nested_cont_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `nested_stop` | function | `gui/bui_shared.h:537` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at);` |
| `nested_wrap_outer` | function | `gui/bui_shared.h:380` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box, int outer_box, double inner);` |
| `net_ctx_lock` | function | `gui/bui_shared.h:154` | `void net_ctx_lock(browser_window *w);` |
| `net_ctx_unlock` | function | `gui/bui_shared.h:155` | `void net_ctx_unlock(browser_window *w);` |
| `net_host_refused` | function | `gui/bui_shared.h:216` | `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted);` |
| `node` | type_alias | `gui/bui_shared.h:902` | `typedef struct doc_hit { dom_node_id node;` |
| `now_ms` | function | `gui/bui_shared.h:11` | `uint64_t now_ms(void);` |
| `omni_refresh` | function | `gui/bui_shared.h:83` | `void omni_refresh(browser_window *w);` |
| `on_tab_async` | function | `gui/bui_shared.h:933` | `void on_tab_async(browser_window *w);` |
| `one` | function | `gui/bui_shared.h:524` | `* not one (the one-line atoms of reconcile_boxes_below are cheaper and stay there). */ size_t flow_line_atom(cairo_t...` |
| `oof_static_note` | function | `gui/bui_shared.h:553` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y);` |
| `oof_static_shift` | function | `gui/bui_shared.h:558` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy);` |
| `oof_static_xy` | function | `gui/bui_shared.h:559` | `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w, const pv_box_def *root, double *x...` |
| `open_internal` | function | `gui/bui_shared.h:835` | `void open_internal(browser_window *w, const char *url);` |
| `open_line` | function | `gui/bui_shared.h:341` | `void open_line(rc_layout *L, rc_state *s);` |
| `open_line_height` | function | `gui/bui_shared.h:340` | `double open_line_height(const rc_state *s, const ui_theme *th);` |
| `open_link_background` | function | `gui/bui_shared.h:836` | `void open_link_background(browser_window *w, const char *href);` |
| `open_site_panel` | function | `gui/bui_shared.h:954` | `void open_site_panel(browser_window *w);` |
| `ov_box_bounds` | function | `gui/bui_shared.h:717` | `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out);` |
| `ov_box_clips` | function | `gui/bui_shared.h:647` | `int ov_box_clips(const pv_box_def *d);` |
| `ov_collect_chain` | function | `gui/bui_shared.h:676` | `int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap);` |
| `ov_reconcile` | function | `gui/bui_shared.h:714` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int stop...` |
| `page_gutter` | function | `gui/bui_shared.h:281` | `double page_gutter(const browser_window *w);` |
| `page_host_allowlisted` | function | `gui/bui_shared.h:150` | `int page_host_allowlisted(const browser_window *w);` |
| `page_js_host_allowlisted` | function | `gui/bui_shared.h:239` | `int page_js_host_allowlisted(const browser_window *w);` |
| `page_key_default` | function | `gui/bui_shared.h:1005` | `void page_key_default(browser_window *w, xkb_keysym_t sym);` |
| `page_layout_at` | function | `gui/bui_shared.h:688` | `rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy);` |
| `page_layout_count` | function | `gui/bui_shared.h:687` | `size_t page_layout_count(const rc_layout *L);` |
| `page_leave` | function | `gui/bui_shared.h:255` | `void page_leave(browser_window *w);` |
| `page_policy_host` | function | `gui/bui_shared.h:149` | `int page_policy_host(const browser_window *w, char *out, size_t cap);` |
| `page_trusted` | function | `gui/bui_shared.h:241` | `int page_trusted(const browser_window *w);` |
| `pagemenu_allowed` | function | `gui/bui_shared.h:1032` | `void pagemenu_allowed(browser_window *w, int prevented);` |
| `pagemenu_close` | function | `gui/bui_shared.h:1034` | `void pagemenu_close(browser_window *w);` |
| `pagemenu_key` | function | `gui/bui_shared.h:1039` | `int pagemenu_key(browser_window *w, xkb_keysym_t sym);` |
| `pagemenu_motion` | function | `gui/bui_shared.h:1038` | `int pagemenu_motion(browser_window *w, double x, double y);` |
| `pagemenu_open` | function | `gui/bui_shared.h:1030` | `void pagemenu_open(browser_window *w, double x, double y, int force);` |
| `pagemenu_paint` | function | `gui/bui_shared.h:1040` | `void pagemenu_paint(cairo_t *cr, browser_window *w);` |
| `pagemenu_press` | function | `gui/bui_shared.h:1037` | `int pagemenu_press(browser_window *w, double x, double y);` |
| `pagemenu_release` | function | `gui/bui_shared.h:1031` | `void pagemenu_release(browser_window *w, double x, double y);` |
| `pagemenu_shown` | function | `gui/bui_shared.h:1035` | `int pagemenu_shown(const browser_window *w);` |
| `pagemenu_step` | function | `gui/bui_shared.h:1033` | `int pagemenu_step(browser_window *w, uint64_t now);` |
| `paint_box_and_direct_rows` | function | `gui/bui_shared.h:752` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left...` |
| `paint_box_borders` | function | `gui/bui_shared.h:633` | `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h, double rad, const...` |
| `paint_box_decoration` | function | `gui/bui_shared.h:635` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy, const ui_bg_image *bgimg, const...` |
| `paint_box_decoration_grouped` | function | `gui/bui_shared.h:750` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w, const rc_box *bx, double ox, double oy);` |
| `paint_canvas_background` | function | `gui/bui_shared.h:784` | `void paint_canvas_background(cairo_t *cr, rc_layout *L);` |
| `paint_content_row` | function | `gui/bui_shared.h:641` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry...` |
| `paint_content_row_ex` | function | `gui/bui_shared.h:644` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double...` |
| `paint_doc_layout` | function | `gui/bui_shared.h:919` | `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_w...` |
| `paint_image_row` | function | `gui/bui_shared.h:596` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `paint_mse_frame` | function | `gui/bui_shared.h:611` | `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h);` |
| `paint_nested_children` | function | `gui/bui_shared.h:777` | `void paint_nested_children(cairo_t *cr, browser_window *w, const rc_layout *L, int parent_id, double left, double...` |
| `paint_oof_sub` | function | `gui/bui_shared.h:767` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub, int anchor, double left, double origin...` |
| `paint_owned_negz` | function | `gui/bui_shared.h:774` | `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_top...` |
| `paint_positioned_layer` | function | `gui/bui_shared.h:785` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th, rc_layout *L, double left, double...` |
| `paint_positioned_one` | function | `gui/bui_shared.h:770` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th, const bt_positioned *pb, double left...` |
| `paint_replaced_frame` | function | `gui/bui_shared.h:102` | `void paint_replaced_frame(cairo_t *cr, const rd_doc *doc, const rd_block *b, const repl_edges *e, double x, double...` |
| `paint_structured` | function | `gui/bui_shared.h:794` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top, double content_h);` |
| `paint_svg_box` | function | `gui/bui_shared.h:674` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double ow, double oh...` |
| `paint_video_row` | function | `gui/bui_shared.h:617` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `pane_caret` | function | `gui/bui_shared.h:911` | `void pane_caret(doc_pane *p, int delta, int edge);` |
| `pane_focus` | function | `gui/bui_shared.h:909` | `void pane_focus(doc_pane *p, dom_node_id focus);` |
| `pane_free` | function | `gui/bui_shared.h:904` | `void pane_free(doc_pane *p);` |
| `pane_geometry` | function | `gui/bui_shared.h:916` | `void pane_geometry(const doc_pane *p, jg_table *g);` |
| `pane_height` | function | `gui/bui_shared.h:912` | `int pane_height(const doc_pane *p);` |
| `pane_hit` | function | `gui/bui_shared.h:914` | `void pane_hit(doc_pane *p, double x, double y, doc_hit *out);` |
| `pane_new` | function | `gui/bui_shared.h:903` | `doc_pane *pane_new(int view_w, int view_h);` |
| `pane_paint` | function | `gui/bui_shared.h:913` | `cairo_surface_t *pane_paint(doc_pane *p);` |
| `pane_ready` | function | `gui/bui_shared.h:908` | `int pane_ready(const doc_pane *p);` |
| `pane_select` | function | `gui/bui_shared.h:1027` | `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh);` |
| `pane_set` | function | `gui/bui_shared.h:906` | `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx, dom_node_id...` |
| `pane_set_fonts` | function | `gui/bui_shared.h:905` | `void pane_set_fonts(doc_pane *p, pgl_fonts *f);` |
| `pane_wheel` | function | `gui/bui_shared.h:915` | `int pane_wheel(doc_pane *p, double x, double y, double delta);` |
| `panel_launch` | function | `gui/bui_shared.h:897` | `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh);` |
| `pinned_dy_at` | function | `gui/bui_shared.h:758` | `double pinned_dy_at(const browser_window *w, int box_index, double pin);` |
| `place_inline_replaced` | function | `gui/bui_shared.h:359` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const browser_window *w, const...` |
| `place_line_atom` | function | `gui/bui_shared.h:528` | `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row);` |
| `placeholder_display_size` | function | `gui/bui_shared.h:110` | `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `png_content_box` | function | `gui/bui_shared.h:797` | `void png_content_box(const browser_window *w, double page_w, double png_margin, double *left, double *content_w);` |
| `position_doc` | function | `gui/bui_shared.h:572` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w, double vp_h, rc_layout *L);` |
| `positioned_matrix` | function | `gui/bui_shared.h:760` | `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` |
| `positioned_unproject` | function | `gui/bui_shared.h:764` | `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` |
| `prepare_fetch` | function | `gui/bui_shared.h:223` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg, fetch_prep *pr);` |
| `preview_drop` | function | `gui/bui_shared.h:944` | `void preview_drop(browser_window *w);` |
| `preview_step` | function | `gui/bui_shared.h:945` | `int preview_step(browser_window *w, uint64_t now);` |
| `print_layout` | function | `gui/bui_shared.h:313` | `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w);` |
| `profile_sync` | function | `gui/bui_shared.h:84` | `void profile_sync(browser_window *w);` |
| `rc_add_box` | function | `gui/bui_shared.h:314` | `rc_box *rc_add_box(rc_layout *L);` |
| `rc_add_frag` | function | `gui/bui_shared.h:315` | `rc_frag *rc_add_frag(rc_layout *L);` |
| `rc_add_row` | function | `gui/bui_shared.h:320` | `rc_row *rc_add_row(rc_layout *L);` |
| `rc_box_context` | function | `gui/bui_shared.h:492` | `void rc_box_context(const rc_state *s, double content_w, double *ctx_left, double *ctx_w);` |
| `rc_box_copy_decoration` | function | `gui/bui_shared.h:379` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def);` |
| `rc_box_is_open` | function | `gui/bui_shared.h:296` | `int rc_box_is_open(const rc_state *s, int block_id);` |
| `rc_clear_before` | function | `gui/bui_shared.h:306` | `void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b, int stop_at);` |
| `rc_float_band` | function | `gui/bui_shared.h:302` | `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail, double *l, double *r);` |
| `rc_float_bottom` | function | `gui/bui_shared.h:294` | `double rc_float_bottom(const rc_state *s);` |
| `rc_float_clear` | function | `gui/bui_shared.h:295` | `void rc_float_clear(rc_state *s);` |
| `rc_float_clear_side` | function | `gui/bui_shared.h:305` | `int rc_float_clear_side(rc_state *s, int clear, double margin);` |
| `rc_float_next` | function | `gui/bui_shared.h:304` | `double rc_float_next(const rc_state *s, double y);` |
| `rc_free` | function | `gui/bui_shared.h:311` | `void rc_free(rc_layout *L);` |
| `read_file` | function | `gui/bui_shared.h:16` | `char *read_file(const char *path, size_t *out_len);` |
| `read_file_bounded` | function | `gui/bui_shared.h:17` | `uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len);` |
| `rebuild_inputs` | function | `gui/bui_shared.h:112` | `void rebuild_inputs(browser_window *w);` |
| `reconcile_boxes` | function | `gui/bui_shared.h:548` | `void reconcile_boxes(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `reconcile_boxes_below` | function | `gui/bui_shared.h:541` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th...` |
| `reconcile_nested_run` | function | `gui/bui_shared.h:545` | `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `redraw` | function | `gui/bui_shared.h:960` | `void redraw(browser_window *w);` |
| `refresh_canvas_slots` | function | `gui/bui_shared.h:803` | `void refresh_canvas_slots(browser_window *w);` |
| `refresh_frame_images` | function | `gui/bui_shared.h:805` | `void refresh_frame_images(browser_window *w);` |
| `refresh_inputs` | function | `gui/bui_shared.h:113` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc);` |
| `remember_visit` | function | `gui/bui_shared.h:85` | `void remember_visit(browser_window *w, const char *url);` |
| `render_apply` | function | `gui/bui_shared.h:257` | `void render_apply(browser_window *w, gui_load *g, int allow_js_nav, int keep);` |
| `render_current` | function | `gui/bui_shared.h:260` | `void render_current(browser_window *w);` |
| `render_current_ex` | function | `gui/bui_shared.h:258` | `void render_current_ex(browser_window *w, int allow_js_nav);` |
| `reopen_closed_tab` | function | `gui/bui_shared.h:953` | `void reopen_closed_tab(browser_window *w);` |
| `repaint_frames_of` | function | `gui/bui_shared.h:808` | `void repaint_frames_of(browser_window *w, const void *engine);` |
| `repl_ascent` | function | `gui/bui_shared.h:673` | `double repl_ascent(const rd_block *b, double h, double font_px);` |
| `repl_avail` | function | `gui/bui_shared.h:660` | `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, int flexed);` |
| `repl_edges_x` | function | `gui/bui_shared.h:99` | `double repl_edges_x(const repl_edges *e);` |
| `repl_edges_y` | function | `gui/bui_shared.h:100` | `double repl_edges_y(const repl_edges *e);` |
| `repl_fx` | struct | `gui/bui_shared.h:652` | `` |
| `repl_fx_begin` | function | `gui/bui_shared.h:653` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e, double x, double y, double...` |
| `repl_fx_end` | function | `gui/bui_shared.h:655` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx);` |
| `repl_row_shift` | function | `gui/bui_shared.h:661` | `double repl_row_shift(const rd_doc *doc, const rd_block *b, double slack);` |
| `replaced_is_inline_level` | function | `gui/bui_shared.h:356` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b);` |
| `replaced_opens_inline_line` | function | `gui/bui_shared.h:358` | `size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end);` |
| `resize_edge_at` | function | `gui/bui_shared.h:290` | `uint32_t resize_edge_at(const browser_window *w, double x, double y);` |
| `root_cap` | function | `gui/bui_shared.h:309` | `double root_cap(const rd_doc *doc);` |
| `root_cont_in` | function | `gui/bui_shared.h:475` | `int root_cont_in(const rd_doc *doc, int cid, int float_box);` |
| `root_cont_of` | function | `gui/bui_shared.h:470` | `int root_cont_of(const rd_doc *doc, int cid);` |
| `row_align_offset` | function | `gui/bui_shared.h:620` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_justify_gap` | function | `gui/bui_shared.h:622` | `double row_justify_gap(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_line_slack` | function | `gui/bui_shared.h:619` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_owner_block_id` | function | `gui/bui_shared.h:713` | `int row_owner_block_id(const rc_layout *L, const rc_row *r);` |
| `row_span` | type_alias | `gui/bui_shared.h:427` | `typedef struct grid_cell { int col, col_span, row, row_span;` |
| `run_cap_in_box` | function | `gui/bui_shared.h:399` | `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w);` |
| `run_width_cap` | function | `gui/bui_shared.h:400` | `double run_width_cap(const rd_block *b, double avail_w);` |
| `run_width_in_float` | function | `gui/bui_shared.h:508` | `int run_width_in_float(const rd_doc *doc, const rd_block *b);` |
| `runs_share_float` | function | `gui/bui_shared.h:564` | `int runs_share_float(const rd_doc *doc, size_t i, size_t j, int fid);` |
| `save_current_page` | function | `gui/bui_shared.h:943` | `void save_current_page(browser_window *w);` |
| `save_url_as` | function | `gui/bui_shared.h:1049` | `void save_url_as(browser_window *w, const char *url);` |
| `schedule_js_tick` | function | `gui/bui_shared.h:252` | `void schedule_js_tick(browser_window *w, int next_ms);` |
| `scroll_animate_to` | function | `gui/bui_shared.h:989` | `void scroll_animate_to(browser_window *w, double target);` |
| `scroll_animate_to_ms` | function | `gui/bui_shared.h:988` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);` |
| `scroll_apply_request` | function | `gui/bui_shared.h:827` | `int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);` |
| `scroll_goal` | function | `gui/bui_shared.h:987` | `double scroll_goal(browser_window *w);` |
| `scroll_line_px` | function | `gui/bui_shared.h:985` | `double scroll_line_px(const browser_window *w);` |
| `scroll_max` | function | `gui/bui_shared.h:986` | `double scroll_max(const browser_window *w);` |
| `scroll_to_url_fragment` | function | `gui/bui_shared.h:830` | `void scroll_to_url_fragment(browser_window *w);` |
| `scrollbar_drag_to` | function | `gui/bui_shared.h:288` | `void scrollbar_drag_to(browser_window *w);` |
| `scrollbar_metrics` | function | `gui/bui_shared.h:286` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y, double *track_h, double *thumb_y...` |
| `seed_local_storage` | function | `gui/bui_shared.h:245` | `void seed_local_storage(browser_window *w, tab *t, int trusted);` |
| `select_box_width` | function | `gui/bui_shared.h:580` | `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `select_close` | function | `gui/bui_shared.h:1014` | `void select_close(browser_window *w);` |
| `select_key` | function | `gui/bui_shared.h:1022` | `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n);` |
| `select_motion` | function | `gui/bui_shared.h:1020` | `int select_motion(browser_window *w, double x, double y);` |
| `select_open` | function | `gui/bui_shared.h:1012` | `void select_open(browser_window *w, const rd_block *b);` |
| `select_open_focused` | function | `gui/bui_shared.h:1016` | `int select_open_focused(browser_window *w, xkb_keysym_t sym);` |
| `select_open_panel` | function | `gui/bui_shared.h:1013` | `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh);` |
| `select_paint` | function | `gui/bui_shared.h:1023` | `void select_paint(cairo_t *cr, browser_window *w);` |
| `select_press` | function | `gui/bui_shared.h:1018` | `int select_press(browser_window *w, double x, double y);` |
| `select_release` | function | `gui/bui_shared.h:1019` | `int select_release(browser_window *w);` |
| `select_rows` | function | `gui/bui_shared.h:1011` | `size_t select_rows(const char *opts, sm_opt **out);` |
| `select_wheel` | function | `gui/bui_shared.h:1021` | `int select_wheel(browser_window *w, double delta);` |
| `set_cache` | function | `gui/bui_shared.h:136` | `void set_cache(browser_window *w, char *html, size_t len, const char *top);` |
| `set_doc` | function | `gui/bui_shared.h:133` | `void set_doc(browser_window *w, rd_doc *d);` |
| `set_fg_packed` | function | `gui/bui_shared.h:118` | `void set_fg_packed(cairo_t *cr, int fg);` |
| `set_packed_rgba` | function | `gui/bui_shared.h:101` | `void set_packed_rgba(cairo_t *cr, int col);` |
| `set_page_url` | function | `gui/bui_shared.h:837` | `void set_page_url(browser_window *w, const char *url);` |
| `set_rgb_alpha` | function | `gui/bui_shared.h:325` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity);` |
| `settings_exts_changed` | function | `gui/bui_shared.h:72` | `void settings_exts_changed(browser_window *w);` |
| `settings_field` | function | `gui/bui_shared.h:79` | `tf_field *settings_field(browser_window *w);` |
| `settings_field_changed` | function | `gui/bui_shared.h:80` | `void settings_field_changed(browser_window *w);` |
| `settings_focus_search` | function | `gui/bui_shared.h:78` | `void settings_focus_search(browser_window *w);` |
| `settings_free` | function | `gui/bui_shared.h:71` | `void settings_free(browser_window *w);` |
| `settings_hover` | function | `gui/bui_shared.h:76` | `int settings_hover(browser_window *w, double x, double y);` |
| `settings_key` | function | `gui/bui_shared.h:77` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);` |
| `settings_open` | function | `gui/bui_shared.h:70` | `int settings_open(browser_window *w, const char *query);` |
| `settings_paint` | function | `gui/bui_shared.h:74` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h);` |
| `settings_press` | function | `gui/bui_shared.h:75` | `void settings_press(browser_window *w, double x, double y);` |
| `settings_shown` | function | `gui/bui_shared.h:73` | `int settings_shown(const browser_window *w);` |
| `settle_page` | function | `gui/bui_shared.h:934` | `void settle_page(browser_window *w);` |
| `shift_relative_images` | function | `gui/bui_shared.h:362` | `void shift_relative_images(rc_layout *L, const rd_doc *doc, double content_w);` |
| `show_busy` | function | `gui/bui_shared.h:261` | `void show_busy(browser_window *w);` |
| `show_fetch_error` | function | `gui/bui_shared.h:262` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss, int allowlisted);` |
| `show_images` | function | `gui/bui_shared.h:256` | `void show_images(browser_window *w);` |
| `site_panel_act` | function | `gui/bui_shared.h:957` | `void site_panel_act(browser_window *w, sp_action a);` |
| `site_panel_now` | function | `gui/bui_shared.h:956` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);` |
| `snap_to_device` | function | `gui/bui_shared.h:312` | `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h);` |
| `sticky_apply` | function | `gui/bui_shared.h:691` | `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h);` |
| `stop_loading` | function | `gui/bui_shared.h:982` | `int stop_loading(browser_window *w);` |
| `styled_advance` | function | `gui/bui_shared.h:330` | `double styled_advance(cairo_t *cr, const rc_frag *f);` |
| `styled_draw` | function | `gui/bui_shared.h:331` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f);` |
| `submit_form` | function | `gui/bui_shared.h:950` | `void submit_form(browser_window *w, const rd_block *rep);` |
| `submit_form_now` | function | `gui/bui_shared.h:951` | `void submit_form_now(browser_window *w, const rd_block *rep);` |
| `submit_proxy_for_box` | function | `gui/bui_shared.h:819` | `const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);` |
| `surface_from_pixels` | function | `gui/bui_shared.h:139` | `cairo_surface_t *surface_from_pixels(const tab_image *img);` |
| `svg_intrinsic_size` | function | `gui/bui_shared.h:354` | `void svg_intrinsic_size(const rd_block *b, double *out_w, double *out_h);` |
| `svg_pct_height` | function | `gui/bui_shared.h:355` | `int svg_pct_height(const rd_doc *doc, const rd_block *b);` |
| `tab_ctx_release` | function | `gui/bui_shared.h:269` | `void tab_ctx_release(tab_ctx *c);` |
| `tab_drag_motion` | function | `gui/bui_shared.h:277` | `void tab_drag_motion(browser_window *w);` |
| `tab_index_of_uid` | function | `gui/bui_shared.h:844` | `int tab_index_of_uid(const browser_window *w, uint32_t uid);` |
| `tab_move` | function | `gui/bui_shared.h:276` | `void tab_move(browser_window *w, int from, int to);` |
| `tab_new` | function | `gui/bui_shared.h:271` | `void tab_new(browser_window *w, const char *url);` |
| `tab_new_as` | function | `gui/bui_shared.h:273` | `void tab_new_as(browser_window *w, const char *url, uint32_t uid);` |
| `tab_restore` | function | `gui/bui_shared.h:268` | `void tab_restore(browser_window *w);` |
| `tab_save` | function | `gui/bui_shared.h:267` | `void tab_save(browser_window *w);` |
| `tab_switch` | function | `gui/bui_shared.h:270` | `void tab_switch(browser_window *w, int idx);` |
| `tab_title` | function | `gui/bui_shared.h:278` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap);` |
| `table_solve` | function | `gui/bui_shared.h:482` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `text_atom_continues_line` | function | `gui/bui_shared.h:462` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `textsel_all` | function | `gui/bui_shared.h:34` | `void textsel_all(browser_window *w);` |
| `textsel_cancel_press` | function | `gui/bui_shared.h:36` | `void textsel_cancel_press(browser_window *w);` |
| `textsel_clear` | function | `gui/bui_shared.h:33` | `void textsel_clear(browser_window *w);` |
| `textsel_free` | function | `gui/bui_shared.h:32` | `void textsel_free(browser_window *w);` |
| `textsel_motion` | function | `gui/bui_shared.h:37` | `int textsel_motion(browser_window *w, double x, double y);` |
| `textsel_over_text` | function | `gui/bui_shared.h:40` | `int textsel_over_text(browser_window *w, double x, double y);` |
| `textsel_paint_frag` | function | `gui/bui_shared.h:43` | `void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f, double fx, double ry, double rh...` |
| `textsel_press` | function | `gui/bui_shared.h:35` | `void textsel_press(browser_window *w, double x, double y, int shift);` |
| `textsel_release` | function | `gui/bui_shared.h:38` | `int textsel_release(browser_window *w);` |
| `textsel_step` | function | `gui/bui_shared.h:39` | `int textsel_step(browser_window *w);` |
| `textsel_sync` | function | `gui/bui_shared.h:41` | `void textsel_sync(browser_window *w);` |
| `textsel_text` | function | `gui/bui_shared.h:42` | `const char *textsel_text(browser_window *w, size_t *len);` |
| `toggle_choice` | function | `gui/bui_shared.h:949` | `void toggle_choice(browser_window *w, const rd_block *ctl);` |
| `toggle_fullscreen` | function | `gui/bui_shared.h:92` | `void toggle_fullscreen(browser_window *w);` |
| `toggle_reader` | function | `gui/bui_shared.h:952` | `void toggle_reader(browser_window *w);` |
| `toolbar_top` | function | `gui/bui_shared.h:279` | `double toolbar_top(const browser_window *w);` |
| `toplevel_listener` | variable | `gui/bui_shared.h:963` | `extern const struct xdg_toplevel_listener toplevel_listener;` |
| `uitab_close` | function | `gui/bui_shared.h:274` | `void uitab_close(browser_window *w, int idx);` |
| `update_hover` | function | `gui/bui_shared.h:965` | `void update_hover(browser_window *w);` |
| `url_fragment` | function | `gui/bui_shared.h:829` | `const char *url_fragment(const char *url);` |
| `utf8_clen` | function | `gui/bui_shared.h:326` | `size_t utf8_clen(const char *s, size_t n);` |
| `valign_extend_line` | function | `gui/bui_shared.h:664` | `void valign_extend_line(const rc_state *s, double *h, double *baseline_off);` |
| `valign_feed_parent` | function | `gui/bui_shared.h:667` | `int valign_feed_parent(rc_state *s, const rc_ibox *ib);` |
| `valign_half_ex` | function | `gui/bui_shared.h:668` | `double valign_half_ex(const rc_state *s);` |
| `valign_ibox_offset` | function | `gui/bui_shared.h:670` | `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y);` |
| `valign_ibox_raise` | function | `gui/bui_shared.h:672` | `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib);` |
| `valign_in_atom` | function | `gui/bui_shared.h:666` | `int valign_in_atom(const rc_state *s);` |
| `valign_note_frag` | function | `gui/bui_shared.h:662` | `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap, double size, const...` |
| `valign_offset_line` | function | `gui/bui_shared.h:671` | `void valign_offset_line(rc_layout *L, const rc_state *s);` |
| `valign_place_line` | function | `gui/bui_shared.h:665` | `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off);` |
| `valign_raise_atom` | function | `gui/bui_shared.h:669` | `void valign_raise_atom(const rc_state *s, rc_ibox *ib);` |
| `video_at_point` | function | `gui/bui_shared.h:815` | `const char *video_at_point(browser_window *w, double px, double py, const char **host_out);` |
| `video_display_size` | function | `gui/bui_shared.h:607` | `void video_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `video_play` | function | `gui/bui_shared.h:600` | `int video_play(browser_window *w, const char *m3u8_url);` |
| `video_position_s` | function | `gui/bui_shared.h:602` | `double video_position_s(const browser_window *w);` |
| `video_read_frame` | function | `gui/bui_shared.h:599` | `int video_read_frame(browser_window *w);` |
| `video_row_rect` | function | `gui/bui_shared.h:609` | `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, double...` |
| `video_seek_to` | function | `gui/bui_shared.h:601` | `void video_seek_to(browser_window *w, double t);` |
| `video_stop` | function | `gui/bui_shared.h:598` | `void video_stop(browser_window *w);` |
| `video_toggle_pause` | function | `gui/bui_shared.h:603` | `void video_toggle_pause(browser_window *w);` |
| `width` | function | `gui/bui_shared.h:657` | `* percentage width of it is its content width (CSS 2.1 10.3.2, box-sizing honoured). flexed: content_w is * already...` |
| `win_background_ticks` | function | `gui/bui_shared.h:847` | `int win_background_ticks(browser_window *w, uint64_t now);` |
| `win_drain` | function | `gui/bui_shared.h:848` | `int win_drain(browser_window *w);` |
| `win_enqueue` | function | `gui/bui_shared.h:845` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len);` |
| `wm_base_listener` | variable | `gui/bui_shared.h:961` | `extern const struct xdg_wm_base_listener wm_base_listener;` |
| `ws_apply_ops` | function | `gui/bui_shared.h:840` | `void ws_apply_ops(browser_window *w, const tab_page *page);` |
| `xdg_surface_listener` | variable | `gui/bui_shared.h:962` | `extern const struct xdg_surface_listener xdg_surface_listener;` |
| `H2R` | macro | `gui/bui_stack.c:572` | `#define H2R(p,q,t)` |
| `_GNU_SOURCE` | macro | `gui/bui_stack.c:6` | `#define _GNU_SOURCE` |
| `box` | function | `gui/bui_stack.c:1227` | `* content belongs to that box (painted by its own positioned entry). */     if (sub == NULL)` |
| `box_forms_stacking_context` | function | `gui/bui_stack.c:151` | `int box_forms_stacking_context(const pv_box_def *def)` |
| `box_transform_matrix` | function | `gui/bui_stack.c:813` | `&& box_transform_matrix(def, left + bx->x, origin + bx->top, bx->w, bx->h, &m, elapsed);` |
| `box_within` | function | `gui/bui_stack.c:951` | `int box_within(const rd_doc *doc, int box, int root)` |
| `bui_blend_operator` | function | `gui/bui_stack.c:187` | `static cairo_operator_t bui_blend_operator(int mix_blend)` |
| `bui_build_mask` | function | `gui/bui_stack.c:317` | `static cairo_surface_t *bui_build_mask(cairo_t *cr, const pv_box_def *def, const rc_box *bx_in,  ...` |
| `bui_gaussian_blur_surface` | function | `gui/bui_stack.c:215` | `static void bui_gaussian_blur_surface(cairo_t *cr, cairo_surface_t *surf, double sigma)` |
| `bui_group_end` | function | `gui/bui_stack.c:869` | `bui_group_end(cr, w, group, bx, left, origin,                              &(bui_mask_ctx)` |
| `bui_group_end` | function | `gui/bui_stack.c:1382` | `bui_group_end(cr, w, group, &L->boxes[j], left, origin,                                     &(bui...` |
| `bui_mask_ref_rect` | function | `gui/bui_stack.c:301` | `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` |
| `bui_paint_backdrop_blur` | function | `gui/bui_stack.c:245` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,                                 ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:447` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,            ...` |
| `compositing` | function | `gui/bui_stack.c:885` | `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...` |
| `corner` | function | `gui/bui_stack.c:480` | `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);` |
| `fill` | function | `gui/bui_stack.c:765` | `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...` |
| `fragment` | function | `gui/bui_stack.c:78` | `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using  * blk->block_id alo...` |
| `limits` | function | `gui/bui_stack.c:666` | `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box  * grouped this w...` |
| `made` | function | `gui/bui_stack.c:516` | `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...` |
| `ov_box_bounds` | function | `gui/bui_stack.c:19` | `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)` |
| `ov_content_rect` | function | `gui/bui_stack.c:62` | `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,                             do...` |
| `ov_reconcile` | function | `gui/bui_stack.c:141` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int blo...` |
| `ov_reconcile_at` | function | `gui/bui_stack.c:97` | `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,                       ...` |
| `paint_box_and_direct_rows` | function | `gui/bui_stack.c:776` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,               ...` |
| `paint_box_decoration_grouped` | function | `gui/bui_stack.c:735` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,                                ...` |
| `paint_nested_children` | function | `gui/bui_stack.c:1359` | `void paint_nested_children(cairo_t *cr, browser_window *w,                                    con...` |
| `paint_oof_sub` | function | `gui/bui_stack.c:977` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,                        ...` |
| `paint_owned_negz` | function | `gui/bui_stack.c:1343` | `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,                 ...` |
| `paint_positioned_one` | function | `gui/bui_stack.c:1053` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,                    ...` |
| `paint_positioned_placed` | function | `gui/bui_stack.c:1091` | `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,          ...` |
| `pinned_dy` | function | `gui/bui_stack.c:931` | `static double pinned_dy(const browser_window *w, int box_index)` |
| `pinned_dy_at` | function | `gui/bui_stack.c:926` | `double pinned_dy_at(const browser_window *w, int box_index, double pin)` |
| `rows` | function | `gui/bui_stack.c:77` | `* RC_IMAGE rows (see its declaration);` |
| `sub_defer_root` | function | `gui/bui_stack.c:938` | `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` |
| `the` | function | `gui/bui_stack.c:620` | `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...` |
| `box_of` | function | `gui/bui_sticky.c:30` | `static const rc_box *box_of(const rc_layout *S, int bid)` |
| `carried` | function | `gui/bui_sticky.c:19` | `static double carried(const stick_ctx *c, int bid)` |
| `inset_px` | function | `gui/bui_sticky.c:61` | `static double inset_px(int px, int pct, double h)` |
| `scrollport` | function | `gui/bui_sticky.c:38` | `static int scrollport(const rd_doc *doc, const rc_layout *S, const pv_box_def *d, double view[2])` |
| `settle` | function | `gui/bui_sticky.c:66` | `static void settle(const browser_window *w, stick_ctx *c, rc_layout *L, rc_layout *S, double dy, ...` |
| `stick_ctx` | struct | `gui/bui_sticky.c:12` | `` |
| `sticky_apply` | function | `gui/bui_sticky.c:90` | `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h)` |
| `_GNU_SOURCE` | macro | `gui/bui_tabs.c:6` | `#define _GNU_SOURCE` |
| `arrives` | function | `gui/bui_tabs.c:29` | `* on screen until the result arrives (deliver_fetch_result renders it). about:blank  * and local ...` |
| `chrome_hot_at` | function | `gui/bui_tabs.c:699` | `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` |
| `chrome_of` | function | `gui/bui_tabs.c:461` | `chl_layout chrome_of(const browser_window *w)` |
| `content_geometry` | function | `gui/bui_tabs.c:532` | `void content_geometry(const browser_window *w, double *top, double *height)` |
| `content_left` | function | `gui/bui_tabs.c:607` | `double content_left(const browser_window *w)` |
| `content_margin_x` | function | `gui/bui_tabs.c:566` | `double content_margin_x(const browser_window *w)` |
| `content_margins_x` | function | `gui/bui_tabs.c:577` | `static double content_margins_x(const browser_window *w)` |
| `content_width` | function | `gui/bui_tabs.c:587` | `double content_width(const browser_window *w)` |
| `draw_scrollbar` | function | `gui/bui_tabs.c:660` | `void draw_scrollbar(cairo_t *cr, const browser_window *w)` |
| `free_live_page` | function | `gui/bui_tabs.c:285` | `static void free_live_page(browser_window *w)` |
| `hot_actionable` | function | `gui/bui_tabs.c:711` | `int hot_actionable(const browser_window *w, ui_hot hot)` |
| `html_center_offset` | function | `gui/bui_tabs.c:597` | `double html_center_offset(const browser_window *w)` |
| `load_settings_page` | function | `gui/bui_tabs.c:12` | `static void load_settings_page(browser_window *w, const char *query)` |
| `menu_layout_of` | function | `gui/bui_tabs.c:723` | `am_layout menu_layout_of(const browser_window *w)` |
| `page_side` | function | `gui/bui_tabs.c:562` | `static double page_side(const browser_window *w, int side)` |
| `resolve` | function | `gui/bui_tabs.c:178` | `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...` |
| `root_cap` | function | `gui/bui_tabs.c:582` | `double root_cap(const rd_doc *doc)` |
| `scrollbar_drag_to` | function | `gui/bui_tabs.c:643` | `void scrollbar_drag_to(browser_window *w)` |
| `scrollbar_metrics` | function | `gui/bui_tabs.c:615` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,                 ...` |
| `strcmp` | function | `gui/bui_tabs.c:111` | `&& strcmp(auth_host_buf, w->auth_host) != 0)` |
| `tab_ctx_release` | function | `gui/bui_tabs.c:296` | `void tab_ctx_release(tab_ctx *c)` |
| `tab_move` | function | `gui/bui_tabs.c:474` | `void tab_move(browser_window *w, int from, int to)` |
| `tab_new_as` | function | `gui/bui_tabs.c:360` | `void tab_new_as(browser_window *w, const char *url, uint32_t uid)` |
| `tab_restore` | function | `gui/bui_tabs.c:257` | `void tab_restore(browser_window *w)` |
| `tab_save` | function | `gui/bui_tabs.c:227` | `void tab_save(browser_window *w)` |
| `tab_show_ready` | function | `gui/bui_tabs.c:325` | `static void tab_show_ready(browser_window *w)` |
| `tab_switch` | function | `gui/bui_tabs.c:334` | `void tab_switch(browser_window *w, int idx)` |
| `tab_title` | function | `gui/bui_tabs.c:501` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` |
| `tabbar_top` | function | `gui/bui_tabs.c:521` | `static double tabbar_top(const browser_window *w)` |
| `toolbar_top` | function | `gui/bui_tabs.c:528` | `double toolbar_top(const browser_window *w)` |
| `uitab_close` | function | `gui/bui_tabs.c:404` | `void uitab_close(browser_window *w, int idx)` |
| `HarfBuzz` | function | `gui/bui_text.c:225` | `* descriptor via HarfBuzz (text_shape);` |
| `_GNU_SOURCE` | macro | `gui/bui_text.c:6` | `#define _GNU_SOURCE` |
| `area` | function | `gui/bui_text.c:453` | `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding  * and border...` |
| `atoms_extend_line` | function | `gui/bui_text.c:542` | `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,                        ...` |
| `block_margins` | function | `gui/bui_text.c:405` | `void block_margins(const ui_theme *th, const rd_block *b,                           double cb_w, ...` |
| `block_style` | function | `gui/bui_text.c:377` | `void block_style(const ui_theme *th, const rd_block *b,                         double *size, int...` |
| `break_line` | function | `gui/bui_text.c:731` | `void break_line(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `content_font` | function | `gui/bui_text.c:258` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family,                    ...` |
| `content_font_ex` | function | `gui/bui_text.c:236` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,                 ...` |
| `draw_slice` | function | `gui/bui_text.c:307` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` |
| `family_face` | function | `gui/bui_text.c:214` | `static const char *family_face(int family)` |
| `flow_emit_frag` | function | `gui/bui_text.c:793` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,                         ...` |
| `flow_smallcaps_word` | function | `gui/bui_text.c:870` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,                               ...` |
| `flush_line` | function | `gui/bui_text.c:632` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `frag_styled` | function | `gui/bui_text.c:325` | `int frag_styled(const rc_frag *f)` |
| `it` | function | `gui/bui_text.c:783` | `* it (a default strut for an atom): a gap lower than the line, between two floats, does not * hold it. */...` |
| `leave_inline_box` | function | `gui/bui_text.c:513` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)` |
| `line_limit` | function | `gui/bui_text.c:137` | `double line_limit(const rc_state *s, double content_w)` |
| `line_owner` | function | `gui/bui_text.c:621` | `static int line_owner(const rc_layout *L, const rc_state *s)` |
| `open_line` | function | `gui/bui_text.c:773` | `void open_line(rc_layout *L, rc_state *s)` |
| `open_line_height` | function | `gui/bui_text.c:716` | `double open_line_height(const rc_state *s, const ui_theme *th)` |
| `rc_add_box` | function | `gui/bui_text.c:169` | `rc_box *rc_add_box(rc_layout *L)` |
| `rc_add_frag` | function | `gui/bui_text.c:183` | `rc_frag *rc_add_frag(rc_layout *L)` |
| `rc_add_row` | function | `gui/bui_text.c:198` | `rc_row *rc_add_row(rc_layout *L)` |

Next: [SYMBOLS_p6.md](SYMBOLS_p6.md)
