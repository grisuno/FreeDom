# Symbols (page 6 of 41)
Previous: [SYMBOLS_p5.md](SYMBOLS_p5.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `http_cache_enable` | function | `gui/bui_shared.h:27` | `void http_cache_enable(browser_window *w, int on);` |
| `icon_atom_box` | function | `gui/bui_shared.h:550` | `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate);` |
| `identity_commit` | function | `gui/bui_shared.h:339` | `void identity_commit(browser_window *w);` |
| `identity_load` | function | `gui/bui_shared.h:340` | `void identity_load(browser_window *w);` |
| `image_alt_flows` | function | `gui/bui_shared.h:178` | `int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w);` |
| `image_ask` | function | `gui/bui_shared.h:307` | `void image_ask(browser_window *w, const char *href, int *state);` |
| `image_at_point` | function | `gui/bui_shared.h:1268` | `const rd_block *image_at_point(browser_window *w, double px, double py);` |
| `image_display_size` | function | `gui/bui_shared.h:175` | `int image_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `image_is_alt_text` | function | `gui/bui_shared.h:177` | `int image_is_alt_text(const rd_block *blk);` |
| `image_min_width` | function | `gui/bui_shared.h:174` | `double image_min_width(const rd_doc *doc, const rd_block *blk);` |
| `image_row_rect` | function | `gui/bui_shared.h:706` | `int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, int...` |
| `image_save_png` | function | `gui/bui_shared.h:33` | `void image_save_png(browser_window *w, cairo_surface_t *s);` |
| `images_land` | function | `gui/bui_shared.h:933` | `void images_land(browser_window *w);` |
| `img_css_h` | function | `gui/bui_shared.h:207` | `uint32_t img_css_h(const tab_image *img);` |
| `img_css_w` | function | `gui/bui_shared.h:206` | `uint32_t img_css_w(const tab_image *img);` |
| `init_net_config` | function | `gui/bui_shared.h:148` | `void init_net_config(browser_window *w);` |
| `inline_box_is_open` | function | `gui/bui_shared.h:665` | `int inline_box_is_open(const rc_state *s, int bid);` |
| `input_at_point` | function | `gui/bui_shared.h:1091` | `const rd_block *input_at_point(browser_window *w, double px, double py);` |
| `input_box_width` | function | `gui/bui_shared.h:684` | `double input_box_width(double content_w);` |
| `input_field_width` | function | `gui/bui_shared.h:685` | `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b, double content_w);` |
| `input_in_layout` | function | `gui/bui_shared.h:1088` | `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...` |
| `input_is_editable` | function | `gui/bui_shared.h:161` | `int input_is_editable(int input_type);` |
| `input_post` | function | `gui/bui_shared.h:1083` | `void input_post(browser_window *w, iq_item *it);` |
| `input_pump` | function | `gui/bui_shared.h:1082` | `void input_pump(browser_window *w);` |
| `inspect_motion` | function | `gui/bui_shared.h:1169` | `int inspect_motion(browser_window *w, double x, double y);` |
| `inspect_node` | function | `gui/bui_shared.h:1166` | `void inspect_node(browser_window *w, dom_node_id node, const int box[4], const char *label);` |
| `inspect_over` | function | `gui/bui_shared.h:1167` | `void inspect_over(browser_window *w, dom_node_id node, const int box[4], const char *label);` |
| `inspect_paint` | function | `gui/bui_shared.h:1171` | `void inspect_paint(cairo_t *cr, browser_window *w);` |
| `inspect_pick_mode` | function | `gui/bui_shared.h:1168` | `void inspect_pick_mode(browser_window *w, int on);` |
| `inspect_press` | function | `gui/bui_shared.h:1170` | `int inspect_press(browser_window *w, double x, double y);` |
| `inspect_reset` | function | `gui/bui_shared.h:1165` | `void inspect_reset(browser_window *w);` |
| `is_canvas_href` | function | `gui/bui_shared.h:305` | `int is_canvas_href(const char *href);` |
| `is_frame_href` | function | `gui/bui_shared.h:304` | `int is_frame_href(const char *href);` |
| `is_https_url` | function | `gui/bui_shared.h:149` | `int is_https_url(const char *s);` |
| `is_overlay_http_url` | function | `gui/bui_shared.h:150` | `int is_overlay_http_url(const char *s);` |
| `is_picture` | function | `gui/bui_shared.h:423` | `int is_picture(const rd_block *b);` |
| `iscroll_apply` | function | `gui/bui_shared.h:799` | `int iscroll_apply(const browser_window *w, rc_layout *L, int fresh);` |
| `iscroll_by` | function | `gui/bui_shared.h:809` | `int iscroll_by(browser_window *w, double px, double py, double delta, int animate);` |
| `iscroll_container` | function | `gui/bui_shared.h:793` | `int iscroll_container(const pv_box_def *d);` |
| `iscroll_drag_to` | function | `gui/bui_shared.h:825` | `void iscroll_drag_to(browser_window *w);` |
| `iscroll_misses` | function | `gui/bui_shared.h:796` | `int iscroll_misses(const rc_view *v, double y);` |
| `iscroll_move` | function | `gui/bui_shared.h:811` | `int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta);` |
| `iscroll_out_of_view` | function | `gui/bui_shared.h:795` | `int iscroll_out_of_view(const rc_view *v, double top, double h);` |
| `iscroll_page` | function | `gui/bui_shared.h:814` | `void iscroll_page(browser_window *w);` |
| `iscroll_paint_thumb` | function | `gui/bui_shared.h:826` | `void iscroll_paint_thumb(cairo_t *cr, browser_window *w);` |
| `iscroll_press` | function | `gui/bui_shared.h:824` | `int iscroll_press(browser_window *w);` |
| `iscroll_request` | function | `gui/bui_shared.h:818` | `void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n);` |
| `iscroll_reveal` | function | `gui/bui_shared.h:821` | `int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h, double *top, double...` |
| `iscroll_settle` | function | `gui/bui_shared.h:816` | `void iscroll_settle(browser_window *w, const rc_layout *L);` |
| `iscroll_step` | function | `gui/bui_shared.h:812` | `void iscroll_step(browser_window *w);` |
| `iscroll_views` | function | `gui/bui_shared.h:801` | `void iscroll_views(const browser_window *w, rc_layout *L);` |
| `item_at_level` | function | `gui/bui_shared.h:553` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `item_child_cont` | function | `gui/bui_shared.h:557` | `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid);` |
| `item_declared_basis` | function | `gui/bui_shared.h:495` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd, double content_w);` |
| `item_least_w` | function | `gui/bui_shared.h:493` | `double item_least_w(const item_sides *sd);` |
| `item_max_content_outer` | function | `gui/bui_shared.h:567` | `double item_max_content_outer(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k...` |
| `item_max_contribution` | function | `gui/bui_shared.h:512` | `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k...` |
| `item_min_contribution` | function | `gui/bui_shared.h:507` | `double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k...` |
| `item_order_at` | function | `gui/bui_shared.h:565` | `int item_order_at(const rd_doc *doc, size_t b0, int cid);` |
| `item_row_base` | function | `gui/bui_shared.h:494` | `double item_row_base(const rd_doc *doc, const item_sides *sd, double content_w);` |
| `item_segment_end` | function | `gui/bui_shared.h:536` | `size_t item_segment_end(const rd_doc *doc, size_t k, size_t end, int cid, int *seg_cont);` |
| `item_segments_basis` | function | `gui/bui_shared.h:570` | `double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `js_same_doc_fragment` | function | `gui/bui_shared.h:980` | `const char *js_same_doc_fragment(browser_window *w, const tab_page *p);` |
| `key_repeat_fire` | function | `gui/bui_shared.h:1202` | `void key_repeat_fire(browser_window *w);` |
| `key_sym_to_js_key` | function | `gui/bui_shared.h:184` | `const char *key_sym_to_js_key(xkb_keysym_t sym);` |
| `key_sym_to_keycode` | function | `gui/bui_shared.h:185` | `int key_sym_to_keycode(xkb_keysym_t sym);` |
| `key_wait_step` | function | `gui/bui_shared.h:1084` | `int key_wait_step(browser_window *w, uint64_t now);` |
| `keyboard_listener` | variable | `gui/bui_shared.h:1203` | `extern const struct wl_keyboard_listener keyboard_listener;` |
| `layout_bfc` | function | `gui/bui_shared.h:616` | `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc, size_t start, size_t end...` |
| `layout_cache_free` | function | `gui/bui_shared.h:922` | `void layout_cache_free(browser_window *w);` |
| `layout_container` | function | `gui/bui_shared.h:582` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_doc` | function | `gui/bui_shared.h:678` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w, rc_layout *L);` |
| `layout_float_band` | function | `gui/bui_shared.h:673` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_for_frame` | function | `gui/bui_shared.h:920` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w, double content_h);` |
| `leave_inline_box` | function | `gui/bui_shared.h:418` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id);` |
| `line_limit` | function | `gui/bui_shared.h:386` | `double line_limit(const rc_state *s, double content_w);` |
| `line_mate_box` | function | `gui/bui_shared.h:445` | `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align);` |
| `line_note_box` | function | `gui/bui_shared.h:419` | `void line_note_box(rc_state *s, double asc, double desc, double lead);` |
| `line_note_strut` | function | `gui/bui_shared.h:426` | `void line_note_strut(cairo_t *cr, rc_state *s, const ui_theme *th, const rd_block *b);` |
| `link_at_point` | function | `gui/bui_shared.h:959` | `const char *link_at_point(browser_window *w, double px, double py);` |
| `live_frame_view` | function | `gui/bui_shared.h:928` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft, char abs[URL_MAX_LEN + 1]);` |
| `live_release` | function | `gui/bui_shared.h:320` | `void live_release(page_live *l);` |
| `load_bg_images` | function | `gui/bui_shared.h:310` | `void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy);` |
| `load_current` | function | `gui/bui_shared.h:1179` | `void load_current(browser_window *w);` |
| `load_favorites` | function | `gui/bui_shared.h:136` | `void load_favorites(browser_window *w);` |
| `load_images` | function | `gui/bui_shared.h:308` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int defer);` |
| `load_launch` | function | `gui/bui_shared.h:334` | `int load_launch(browser_window *w, fetch_job *j);` |
| `load_requests_reset` | function | `gui/bui_shared.h:204` | `void load_requests_reset(browser_window *w);` |
| `measure_answer` | function | `gui/bui_shared.h:1107` | `void measure_answer(browser_window *w, struct layout_ask *a);` |
| `measure_cell_w` | function | `gui/bui_shared.h:475` | `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `measure_drop` | function | `gui/bui_shared.h:1110` | `void measure_drop(struct layout_ask *a);` |
| `measure_float_lines_w` | function | `gui/bui_shared.h:481` | `double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_flow` | function | `gui/bui_shared.h:537` | `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root);` |
| `measure_frame` | function | `gui/bui_shared.h:1106` | `int measure_frame(void *ctx, const char *src, const pv_view *view, jg_table *out);` |
| `measure_here` | function | `gui/bui_shared.h:1103` | `int measure_here(void *ctx, const pv_view *view, jg_table *out);` |
| `measure_inner_w` | function | `gui/bui_shared.h:483` | `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_local` | struct | `gui/bui_shared.h:1102` | `` |
| `measure_page` | function | `gui/bui_shared.h:1104` | `int measure_page(void *ctx, const pv_view *view, jg_table *out);` |
| `measure_slice` | function | `gui/bui_shared.h:404` | `double measure_slice(cairo_t *cr, const char *s, size_t n);` |
| `measure_wanted` | function | `gui/bui_shared.h:1109` | `int measure_wanted(const fetch_job *j);` |
| `media_bar_press` | function | `gui/bui_shared.h:728` | `int media_bar_press(browser_window *w, double px, double py);` |
| `media_bars_stale` | function | `gui/bui_shared.h:729` | `int media_bars_stale(browser_window *w);` |
| `memo_surface_free` | function | `gui/bui_shared.h:303` | `void memo_surface_free(void *v);` |
| `menu_activate` | function | `gui/bui_shared.h:1119` | `void menu_activate(browser_window *w, int row, am_part part);` |
| `motion_background` | function | `gui/bui_shared.h:860` | `void motion_background(const pv_box_def *def, rc_box *bx);` |
| `motion_document` | function | `gui/bui_shared.h:857` | `void motion_document(browser_window *w);` |
| `motion_forget` | function | `gui/bui_shared.h:858` | `void motion_forget(browser_window *w);` |
| `motion_frame` | function | `gui/bui_shared.h:859` | `int motion_frame(browser_window *w);` |
| `mse_close_frame` | function | `gui/bui_shared.h:718` | `void mse_close_frame(void *engine);` |
| `mse_for_frame` | function | `gui/bui_shared.h:717` | `void *mse_for_frame(tab *t);` |
| `mse_for_tab` | function | `gui/bui_shared.h:716` | `msp_hub *mse_for_tab(tab *t);` |
| `mse_step` | function | `gui/bui_shared.h:726` | `void mse_step(browser_window *w);` |
| `mse_timeout` | function | `gui/bui_shared.h:725` | `int mse_timeout(browser_window *w, uint64_t now);` |
| `nav_by` | function | `gui/bui_shared.h:998` | `* from is borrowed until nav_by(w, NULL, 0). */ void nav_by(browser_window *w, const char *from, int trusted);` |
| `nav_supersede` | function | `gui/bui_shared.h:299` | `void nav_supersede(browser_window *w);` |
| `navigate_fragment` | function | `gui/bui_shared.h:979` | `void navigate_fragment(browser_window *w, const char *fragment);` |
| `navigate_fragment_ex` | function | `gui/bui_shared.h:978` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);` |
| `negz_owner_box` | function | `gui/bui_shared.h:883` | `int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);` |
| `nested_cont_basis` | function | `gui/bui_shared.h:498` | `double nested_cont_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `nested_stop` | function | `gui/bui_shared.h:643` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at);` |
| `nested_wrap_outer` | function | `gui/bui_shared.h:468` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box, int outer_box, double inner);` |
| `net_ctx_lock` | function | `gui/bui_shared.h:223` | `void net_ctx_lock(browser_window *w);` |
| `net_ctx_unlock` | function | `gui/bui_shared.h:224` | `void net_ctx_unlock(browser_window *w);` |
| `net_host_refused` | function | `gui/bui_shared.h:289` | `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted);` |
| `node` | type_alias | `gui/bui_shared.h:1055` | `typedef struct doc_hit { dom_node_id node;` |
| `now_ms` | function | `gui/bui_shared.h:12` | `uint64_t now_ms(void);` |
| `omni_refresh` | function | `gui/bui_shared.h:137` | `void omni_refresh(browser_window *w);` |
| `on_tab_async` | function | `gui/bui_shared.h:1085` | `void on_tab_async(browser_window *w);` |
| `one` | function | `gui/bui_shared.h:620` | `* not one (the one-line atoms of reconcile_boxes_below are cheaper and stay there). */ size_t flow_line_atom(cairo_t...` |
| `oof_static_note` | function | `gui/bui_shared.h:659` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y);` |
| `oof_static_shift` | function | `gui/bui_shared.h:664` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy);` |
| `oof_static_xy` | function | `gui/bui_shared.h:666` | `void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w, const pv_box_def...` |
| `open_file_dialog` | function | `gui/bui_shared.h:1233` | `void open_file_dialog(browser_window *w);` |
| `open_internal` | function | `gui/bui_shared.h:981` | `void open_internal(browser_window *w, const char *url);` |
| `open_line` | function | `gui/bui_shared.h:429` | `void open_line(rc_layout *L, rc_state *s);` |
| `open_line_height` | function | `gui/bui_shared.h:428` | `double open_line_height(const rc_state *s, const ui_theme *th);` |
| `open_link_background` | function | `gui/bui_shared.h:986` | `void open_link_background(browser_window *w, const char *href);` |
| `open_site_panel` | function | `gui/bui_shared.h:1118` | `void open_site_panel(browser_window *w);` |
| `ov_box_bounds` | function | `gui/bui_shared.h:836` | `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out);` |
| `ov_box_clips` | function | `gui/bui_shared.h:763` | `int ov_box_clips(const pv_box_def *d);` |
| `ov_collect_chain` | function | `gui/bui_shared.h:792` | `int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap);` |
| `ov_reconcile` | function | `gui/bui_shared.h:833` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int stop...` |
| `ov_reconcile_box` | function | `gui/bui_shared.h:831` | `void ov_reconcile_box(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int...` |
| `page_gutter` | function | `gui/bui_shared.h:356` | `double page_gutter(const browser_window *w);` |
| `page_host_allowlisted` | function | `gui/bui_shared.h:219` | `int page_host_allowlisted(const browser_window *w);` |
| `page_js_host_allowlisted` | function | `gui/bui_shared.h:312` | `int page_js_host_allowlisted(const browser_window *w);` |
| `page_key_default` | function | `gui/bui_shared.h:1201` | `void page_key_default(browser_window *w, xkb_keysym_t sym);` |
| `page_layout_at` | function | `gui/bui_shared.h:804` | `rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy);` |
| `page_layout_count` | function | `gui/bui_shared.h:803` | `size_t page_layout_count(const rc_layout *L);` |
| `page_leave` | function | `gui/bui_shared.h:330` | `void page_leave(browser_window *w);` |
| `page_listable_host` | function | `gui/bui_shared.h:142` | `int page_listable_host(const browser_window *w, char *host, size_t cap);` |
| `page_policy_host` | function | `gui/bui_shared.h:218` | `int page_policy_host(const browser_window *w, char *out, size_t cap);` |
| `page_trusted` | function | `gui/bui_shared.h:314` | `int page_trusted(const browser_window *w);` |
| `pagemenu_allowed` | function | `gui/bui_shared.h:1258` | `void pagemenu_allowed(browser_window *w, int prevented);` |
| `pagemenu_close` | function | `gui/bui_shared.h:1260` | `void pagemenu_close(browser_window *w);` |
| `pagemenu_key` | function | `gui/bui_shared.h:1265` | `int pagemenu_key(browser_window *w, xkb_keysym_t sym);` |
| `pagemenu_motion` | function | `gui/bui_shared.h:1264` | `int pagemenu_motion(browser_window *w, double x, double y);` |
| `pagemenu_open` | function | `gui/bui_shared.h:1256` | `void pagemenu_open(browser_window *w, double x, double y, int force);` |
| `pagemenu_paint` | function | `gui/bui_shared.h:1266` | `void pagemenu_paint(cairo_t *cr, browser_window *w);` |
| `pagemenu_press` | function | `gui/bui_shared.h:1263` | `int pagemenu_press(browser_window *w, double x, double y);` |
| `pagemenu_release` | function | `gui/bui_shared.h:1257` | `void pagemenu_release(browser_window *w, double x, double y);` |
| `pagemenu_shown` | function | `gui/bui_shared.h:1261` | `int pagemenu_shown(const browser_window *w);` |
| `pagemenu_step` | function | `gui/bui_shared.h:1259` | `int pagemenu_step(browser_window *w, uint64_t now);` |
| `paint_box_and_direct_rows` | function | `gui/bui_shared.h:876` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left...` |
| `paint_box_borders` | function | `gui/bui_shared.h:749` | `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h, double rad, const...` |
| `paint_box_decoration` | function | `gui/bui_shared.h:751` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy, const ui_bg_image *bgimg, const...` |
| `paint_box_decoration_grouped` | function | `gui/bui_shared.h:874` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w, const rc_box *bx, double ox, double oy);` |
| `paint_button_face` | function | `gui/bui_shared.h:1216` | `void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y, double bw, double bh);` |
| `paint_canvas_background` | function | `gui/bui_shared.h:913` | `void paint_canvas_background(cairo_t *cr, rc_layout *L);` |
| `paint_content_row` | function | `gui/bui_shared.h:757` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry...` |
| `paint_content_row_ex` | function | `gui/bui_shared.h:760` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double...` |
| `paint_doc_layout` | function | `gui/bui_shared.h:1072` | `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_w...` |
| `paint_image_row` | function | `gui/bui_shared.h:708` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `paint_media_bar` | function | `gui/bui_shared.h:727` | `void paint_media_bar(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h);` |
| `paint_mse_frame` | function | `gui/bui_shared.h:723` | `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h);` |
| `paint_nested_children` | function | `gui/bui_shared.h:906` | `void paint_nested_children(cairo_t *cr, browser_window *w, const rc_layout *L, int parent_id, double left, double...` |
| `paint_oof_sub` | function | `gui/bui_shared.h:896` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub, int anchor, double left, double origin...` |
| `paint_owned_negz` | function | `gui/bui_shared.h:903` | `void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left, double origin, double...` |
| `paint_positioned_layer` | function | `gui/bui_shared.h:914` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th, rc_layout *L, double left, double...` |
| `paint_positioned_one` | function | `gui/bui_shared.h:899` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th, const bt_positioned *pb, double left...` |
| `paint_replaced_frame` | function | `gui/bui_shared.h:170` | `void paint_replaced_frame(cairo_t *cr, const browser_window *w, const rd_block *b, const repl_edges *e, double x...` |
| `paint_structured` | function | `gui/bui_shared.h:923` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top, double content_h);` |
| `paint_svg_box` | function | `gui/bui_shared.h:790` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double ow, double oh...` |
| `paint_video_row` | function | `gui/bui_shared.h:733` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `pane_caret` | function | `gui/bui_shared.h:1064` | `void pane_caret(doc_pane *p, int delta, int edge);` |
| `pane_focus` | function | `gui/bui_shared.h:1062` | `void pane_focus(doc_pane *p, dom_node_id focus);` |
| `pane_free` | function | `gui/bui_shared.h:1057` | `void pane_free(doc_pane *p);` |
| `pane_geometry` | function | `gui/bui_shared.h:1069` | `void pane_geometry(const doc_pane *p, jg_table *g);` |
| `pane_height` | function | `gui/bui_shared.h:1065` | `int pane_height(const doc_pane *p);` |
| `pane_hit` | function | `gui/bui_shared.h:1067` | `void pane_hit(doc_pane *p, double x, double y, doc_hit *out);` |
| `pane_new` | function | `gui/bui_shared.h:1056` | `doc_pane *pane_new(int view_w, int view_h);` |
| `pane_paint` | function | `gui/bui_shared.h:1066` | `cairo_surface_t *pane_paint(doc_pane *p);` |
| `pane_ready` | function | `gui/bui_shared.h:1061` | `int pane_ready(const doc_pane *p);` |
| `pane_select` | function | `gui/bui_shared.h:1253` | `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh);` |
| `pane_set` | function | `gui/bui_shared.h:1059` | `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx, dom_node_id...` |
| `pane_set_fonts` | function | `gui/bui_shared.h:1058` | `void pane_set_fonts(doc_pane *p, pgl_fonts *f);` |
| `pane_wheel` | function | `gui/bui_shared.h:1068` | `int pane_wheel(doc_pane *p, double x, double y, double delta);` |
| `panel_caret` | function | `gui/bui_shared.h:120` | `void panel_caret(browser_window *w, panel_ui *p, const stp_item *it, double x);` |
| `panel_edit` | function | `gui/bui_shared.h:122` | `int panel_edit(tf_field *f, xkb_keysym_t sym, const char *utf8, int n);` |
| `panel_field` | function | `gui/bui_shared.h:133` | `tf_field *panel_field(browser_window *w);` |
| `panel_field_changed` | function | `gui/bui_shared.h:134` | `void panel_field_changed(browser_window *w);` |
| `panel_focus` | function | `gui/bui_shared.h:119` | `void panel_focus(panel_ui *p, int act, int arg, int ring);` |
| `panel_focus_search` | function | `gui/bui_shared.h:132` | `void panel_focus_search(browser_window *w);` |
| `panel_hover` | function | `gui/bui_shared.h:130` | `int panel_hover(browser_window *w, double x, double y);` |
| `panel_items` | function | `gui/bui_shared.h:124` | `void panel_items(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l);` |
| `panel_key` | function | `gui/bui_shared.h:131` | `int panel_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);` |
| `panel_launch` | function | `gui/bui_shared.h:1050` | `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh);` |
| `panel_measure` | function | `gui/bui_shared.h:118` | `double panel_measure(void *ctx, const char *s, size_t n, stp_font f);` |
| `panel_page` | function | `gui/bui_shared.h:125` | `void panel_page(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l, double top, double h);` |
| `panel_paint` | function | `gui/bui_shared.h:128` | `void panel_paint(cairo_t *cr, browser_window *w, double top, double h);` |
| `panel_point` | function | `gui/bui_shared.h:121` | `int panel_point(browser_window *w, panel_ui *p, const stp_item *it);` |
| `panel_press` | function | `gui/bui_shared.h:129` | `void panel_press(browser_window *w, double x, double y);` |
| `panel_reveal` | function | `gui/bui_shared.h:123` | `void panel_reveal(browser_window *w, const panel_ui *p, const stp_layout *l);` |
| `panel_shown` | function | `gui/bui_shared.h:127` | `int panel_shown(const browser_window *w);` |
| `panel_ui` | struct | `gui/bui_shared.h:112` | `` |
| `picker_cancel` | function | `gui/bui_shared.h:1225` | `void picker_cancel(browser_window *w);` |
| `picker_for` | struct | `gui/bui_shared.h:1221` | `` |
| `picker_free` | function | `gui/bui_shared.h:1226` | `void picker_free(browser_window *w);` |
| `picker_hover` | function | `gui/bui_shared.h:1229` | `int picker_hover(browser_window *w, double x, double y);` |
| `picker_key` | function | `gui/bui_shared.h:1231` | `int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `picker_open` | function | `gui/bui_shared.h:1223` | `void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi, picker_done...` |
| `picker_paint` | function | `gui/bui_shared.h:1232` | `void picker_paint(cairo_t *cr, browser_window *w);` |
| `picker_press` | function | `gui/bui_shared.h:1228` | `int picker_press(browser_window *w, double x, double y, int ctrl, int shift);` |
| `picker_shown` | function | `gui/bui_shared.h:1227` | `int picker_shown(const browser_window *w);` |
| `picker_wheel` | function | `gui/bui_shared.h:1230` | `int picker_wheel(browser_window *w, double delta);` |
| `pinned_dy_at` | function | `gui/bui_shared.h:884` | `double pinned_dy_at(const browser_window *w, int box_index, double pin);` |
| `place_inline_replaced` | function | `gui/bui_shared.h:447` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const browser_window *w, const...` |
| `place_line_atom` | function | `gui/bui_shared.h:624` | `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row);` |
| `place_object` | function | `gui/bui_shared.h:732` | `void place_object(cairo_t *cr, const rd_block *blk, int unset, double nw, double nh, double dw, double dh);` |
| `placeholder_display_size` | function | `gui/bui_shared.h:179` | `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `png_content_box` | function | `gui/bui_shared.h:926` | `void png_content_box(const browser_window *w, double page_w, double png_margin, double *left, double *content_w);` |
| `png_encode` | function | `gui/bui_shared.h:34` | `int png_encode(cairo_surface_t *s, char **out, size_t *len);` |
| `position_doc` | function | `gui/bui_shared.h:680` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w, double vp_h, rc_layout *L);` |
| `positioned_matrix` | function | `gui/bui_shared.h:886` | `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` |
| `positioned_unproject` | function | `gui/bui_shared.h:890` | `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` |
| `prepare_fetch` | function | `gui/bui_shared.h:296` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg, fetch_prep *pr);` |
| `preview_drop` | function | `gui/bui_shared.h:1096` | `void preview_drop(browser_window *w);` |
| `preview_step` | function | `gui/bui_shared.h:1097` | `int preview_step(browser_window *w, uint64_t now);` |
| `print_layout` | function | `gui/bui_shared.h:390` | `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w);` |
| `profile_sync` | function | `gui/bui_shared.h:138` | `void profile_sync(browser_window *w);` |
| `rc_add_box` | function | `gui/bui_shared.h:391` | `rc_box *rc_add_box(rc_layout *L);` |
| `rc_add_frag` | function | `gui/bui_shared.h:392` | `rc_frag *rc_add_frag(rc_layout *L);` |
| `rc_add_row` | function | `gui/bui_shared.h:397` | `rc_row *rc_add_row(rc_layout *L);` |
| `rc_box_context` | function | `gui/bui_shared.h:588` | `void rc_box_context(const rc_state *s, double content_w, double *ctx_left, double *ctx_w);` |
| `rc_box_copy_decoration` | function | `gui/bui_shared.h:467` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def);` |
| `rc_box_is_open` | function | `gui/bui_shared.h:372` | `int rc_box_is_open(const rc_state *s, int block_id);` |
| `rc_clear_before` | function | `gui/bui_shared.h:382` | `void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b, int stop_at);` |
| `rc_float_band` | function | `gui/bui_shared.h:378` | `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail, double *l, double *r);` |
| `rc_float_bottom` | function | `gui/bui_shared.h:370` | `double rc_float_bottom(const rc_state *s);` |
| `rc_float_clear` | function | `gui/bui_shared.h:371` | `void rc_float_clear(rc_state *s);` |
| `rc_float_clear_side` | function | `gui/bui_shared.h:381` | `int rc_float_clear_side(rc_state *s, int clear, double margin);` |
| `rc_float_next` | function | `gui/bui_shared.h:380` | `double rc_float_next(const rc_state *s, double y);` |
| `rc_free` | function | `gui/bui_shared.h:388` | `void rc_free(rc_layout *L);` |
| `read_file` | function | `gui/bui_shared.h:17` | `char *read_file(const char *path, size_t *out_len);` |
| `read_file_bounded` | function | `gui/bui_shared.h:18` | `uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len);` |
| `rebuild_inputs` | function | `gui/bui_shared.h:181` | `void rebuild_inputs(browser_window *w);` |
| `reconcile_boxes` | function | `gui/bui_shared.h:654` | `void reconcile_boxes(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `reconcile_boxes_below` | function | `gui/bui_shared.h:647` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th...` |
| `reconcile_nested_run` | function | `gui/bui_shared.h:651` | `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `redraw` | function | `gui/bui_shared.h:1124` | `void redraw(browser_window *w);` |
| `refresh_canvas_slots` | function | `gui/bui_shared.h:932` | `void refresh_canvas_slots(browser_window *w);` |
| `refresh_frame_images` | function | `gui/bui_shared.h:934` | `void refresh_frame_images(browser_window *w);` |
| `refresh_inputs` | function | `gui/bui_shared.h:182` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc);` |
| `remember_visit` | function | `gui/bui_shared.h:139` | `void remember_visit(browser_window *w, const char *url);` |
| `render_apply` | function | `gui/bui_shared.h:332` | `void render_apply(browser_window *w, gui_load *g, int allow_js_nav, int keep);` |
| `render_current` | function | `gui/bui_shared.h:335` | `void render_current(browser_window *w);` |
| `render_current_ex` | function | `gui/bui_shared.h:333` | `void render_current_ex(browser_window *w, int allow_js_nav);` |
| `reopen_closed_tab` | function | `gui/bui_shared.h:1117` | `void reopen_closed_tab(browser_window *w);` |
| `repaint_frames_of` | function | `gui/bui_shared.h:953` | `void repaint_frames_of(browser_window *w, const void *engine);` |
| `repl_ascent` | function | `gui/bui_shared.h:789` | `double repl_ascent(const rd_block *b, double h, double font_px);` |
| `repl_avail` | function | `gui/bui_shared.h:776` | `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, int flexed);` |
| `repl_edges_x` | function | `gui/bui_shared.h:167` | `double repl_edges_x(const repl_edges *e);` |
| `repl_edges_y` | function | `gui/bui_shared.h:168` | `double repl_edges_y(const repl_edges *e);` |
| `repl_fx` | struct | `gui/bui_shared.h:768` | `` |
| `repl_fx_begin` | function | `gui/bui_shared.h:769` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e, double x, double y, double...` |
| `repl_fx_end` | function | `gui/bui_shared.h:771` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx);` |
| `repl_picture_clip` | function | `gui/bui_shared.h:172` | `void repl_picture_clip(cairo_t *cr, const rd_doc *doc, const rd_block *b, const repl_edges *e, double x, double y...` |
| `repl_row_shift` | function | `gui/bui_shared.h:777` | `double repl_row_shift(const rd_doc *doc, const rd_block *b, double slack);` |
| `replaced_is_inline_level` | function | `gui/bui_shared.h:444` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b);` |
| `replaced_opens_inline_line` | function | `gui/bui_shared.h:446` | `size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end);` |
| `resize_edge_at` | function | `gui/bui_shared.h:366` | `uint32_t resize_edge_at(const browser_window *w, double x, double y);` |
| `root_cap` | function | `gui/bui_shared.h:385` | `double root_cap(const rd_doc *doc);` |
| `root_cont_in` | function | `gui/bui_shared.h:564` | `int root_cont_in(const rd_doc *doc, int cid, int float_box);` |
| `root_cont_of` | function | `gui/bui_shared.h:559` | `int root_cont_of(const rd_doc *doc, int cid);` |
| `row_align_offset` | function | `gui/bui_shared.h:736` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_in_pass` | function | `gui/bui_shared.h:894` | `int row_in_pass(const browser_window *w, const rc_layout *L, const rc_row *r);` |
| `row_justify_gap` | function | `gui/bui_shared.h:738` | `double row_justify_gap(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_line_slack` | function | `gui/bui_shared.h:735` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_owner_block_id` | function | `gui/bui_shared.h:829` | `int row_owner_block_id(const rc_layout *L, const rc_row *r);` |
| `row_span` | type_alias | `gui/bui_shared.h:516` | `typedef struct grid_cell { int col, col_span, row, row_span;` |
| `run_cap_in_box` | function | `gui/bui_shared.h:487` | `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w);` |
| `run_width_cap` | function | `gui/bui_shared.h:488` | `double run_width_cap(const rd_block *b, double avail_w);` |
| `run_width_in_float` | function | `gui/bui_shared.h:604` | `int run_width_in_float(const rd_doc *doc, const rd_block *b);` |
| `runs_share_float` | function | `gui/bui_shared.h:672` | `int runs_share_float(const rd_doc *doc, size_t i, size_t j, int fid);` |
| `save_current_page` | function | `gui/bui_shared.h:1095` | `void save_current_page(browser_window *w);` |
| `save_download` | function | `gui/bui_shared.h:32` | `void save_download(browser_window *w, const char *url, const char *bytes, size_t len, const char *ctype, const char...` |
| `save_url_as` | function | `gui/bui_shared.h:1275` | `void save_url_as(browser_window *w, const char *url);` |
| `schedule_js_tick` | function | `gui/bui_shared.h:325` | `void schedule_js_tick(browser_window *w, int next_ms);` |
| `scroll_animate_to` | function | `gui/bui_shared.h:1185` | `void scroll_animate_to(browser_window *w, double target);` |
| `scroll_animate_to_ms` | function | `gui/bui_shared.h:1184` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);` |
| `scroll_apply_request` | function | `gui/bui_shared.h:973` | `int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);` |
| `scroll_goal` | function | `gui/bui_shared.h:1183` | `double scroll_goal(browser_window *w);` |
| `scroll_line_px` | function | `gui/bui_shared.h:1181` | `double scroll_line_px(const browser_window *w);` |
| `scroll_max` | function | `gui/bui_shared.h:1182` | `double scroll_max(const browser_window *w);` |
| `scroll_to_url_fragment` | function | `gui/bui_shared.h:976` | `void scroll_to_url_fragment(browser_window *w);` |
| `scrollbar_drag_to` | function | `gui/bui_shared.h:363` | `void scrollbar_drag_to(browser_window *w);` |
| `scrollbar_hot` | function | `gui/bui_shared.h:365` | `int scrollbar_hot(const browser_window *w);` |
| `scrollbar_metrics` | function | `gui/bui_shared.h:361` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y, double *track_h, double *thumb_y...` |
| `seed_page_storage` | function | `gui/bui_shared.h:318` | `void seed_page_storage(browser_window *w, tab *t, int trusted);` |
| `select_box_width` | function | `gui/bui_shared.h:688` | `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `select_close` | function | `gui/bui_shared.h:1240` | `void select_close(browser_window *w);` |
| `select_key` | function | `gui/bui_shared.h:1248` | `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n);` |
| `select_motion` | function | `gui/bui_shared.h:1246` | `int select_motion(browser_window *w, double x, double y);` |
| `select_open` | function | `gui/bui_shared.h:1238` | `void select_open(browser_window *w, const rd_block *b);` |
| `select_open_focused` | function | `gui/bui_shared.h:1242` | `int select_open_focused(browser_window *w, xkb_keysym_t sym);` |
| `select_open_panel` | function | `gui/bui_shared.h:1239` | `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh);` |
| `select_paint` | function | `gui/bui_shared.h:1249` | `void select_paint(cairo_t *cr, browser_window *w);` |
| `select_press` | function | `gui/bui_shared.h:1244` | `int select_press(browser_window *w, double x, double y);` |
| `select_release` | function | `gui/bui_shared.h:1245` | `int select_release(browser_window *w);` |
| `select_rows` | function | `gui/bui_shared.h:1237` | `size_t select_rows(const char *opts, sm_opt **out);` |
| `select_wheel` | function | `gui/bui_shared.h:1247` | `int select_wheel(browser_window *w, double delta);` |
| `set_cache` | function | `gui/bui_shared.h:205` | `void set_cache(browser_window *w, char *html, size_t len, const char *top);` |
| `set_cursor` | function | `gui/bui_shared.h:1164` | `void set_cursor(browser_window *w, int kind);` |
| `set_doc` | function | `gui/bui_shared.h:202` | `void set_doc(browser_window *w, rd_doc *d);` |
| `set_fg_packed` | function | `gui/bui_shared.h:187` | `void set_fg_packed(cairo_t *cr, int fg);` |
| `set_packed_rgba` | function | `gui/bui_shared.h:169` | `void set_packed_rgba(cairo_t *cr, int col);` |
| `set_page_url` | function | `gui/bui_shared.h:987` | `void set_page_url(browser_window *w, const char *url);` |
| `set_rgb_alpha` | function | `gui/bui_shared.h:402` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity);` |
| `settings_exts_changed` | function | `gui/bui_shared.h:79` | `void settings_exts_changed(browser_window *w);` |
| `settings_field` | function | `gui/bui_shared.h:85` | `tf_field *settings_field(browser_window *w);` |
| `settings_field_changed` | function | `gui/bui_shared.h:86` | `void settings_field_changed(browser_window *w);` |
| `settings_focus_search` | function | `gui/bui_shared.h:84` | `void settings_focus_search(browser_window *w);` |
| `settings_free` | function | `gui/bui_shared.h:78` | `void settings_free(browser_window *w);` |
| `settings_hover` | function | `gui/bui_shared.h:82` | `int settings_hover(browser_window *w, double x, double y);` |
| `settings_key` | function | `gui/bui_shared.h:83` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);` |
| `settings_open` | function | `gui/bui_shared.h:77` | `int settings_open(browser_window *w, const char *query);` |
| `settings_paint` | function | `gui/bui_shared.h:80` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h);` |
| `settings_press` | function | `gui/bui_shared.h:81` | `void settings_press(browser_window *w, double x, double y);` |
| `settle_page` | function | `gui/bui_shared.h:1086` | `void settle_page(browser_window *w);` |
| `shift_relative_images` | function | `gui/bui_shared.h:450` | `void shift_relative_images(rc_layout *L, const rd_doc *doc, double content_w);` |
| `show_busy` | function | `gui/bui_shared.h:336` | `void show_busy(browser_window *w);` |
| `show_fetch_error` | function | `gui/bui_shared.h:337` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss, int allowlisted);` |
| `show_images` | function | `gui/bui_shared.h:331` | `void show_images(browser_window *w);` |
| `site_panel_act` | function | `gui/bui_shared.h:1121` | `void site_panel_act(browser_window *w, sp_action a);` |
| `site_panel_now` | function | `gui/bui_shared.h:1120` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);` |
| `site_trust` | function | `gui/bui_shared.h:146` | `int site_trust(browser_window *w, const char *host, int on);` |
| `site_trusted` | function | `gui/bui_shared.h:143` | `int site_trusted(const browser_window *w, const char *host);` |
| `snap_to_device` | function | `gui/bui_shared.h:389` | `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h);` |
| `spend_last_margin` | function | `gui/bui_shared.h:387` | `void spend_last_margin(rc_state *s, double top);` |
| `star_close` | function | `gui/bui_shared.h:103` | `void star_close(browser_window *w);` |
| `star_field` | function | `gui/bui_shared.h:108` | `tf_field *star_field(browser_window *w);` |
| `star_field_changed` | function | `gui/bui_shared.h:109` | `void star_field_changed(browser_window *w);` |
| `star_hover` | function | `gui/bui_shared.h:105` | `int star_hover(browser_window *w, double x, double y);` |
| `star_key` | function | `gui/bui_shared.h:106` | `int star_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);` |
| `star_open` | function | `gui/bui_shared.h:102` | `void star_open(browser_window *w);` |
| `star_paint` | function | `gui/bui_shared.h:107` | `void star_paint(cairo_t *cr, browser_window *w);` |
| `star_press` | function | `gui/bui_shared.h:104` | `int star_press(browser_window *w, double x, double y);` |
| `star_shown` | function | `gui/bui_shared.h:101` | `int star_shown(const browser_window *w);` |
| `sticky_apply` | function | `gui/bui_shared.h:807` | `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h);` |
| `stop_loading` | function | `gui/bui_shared.h:1178` | `int stop_loading(browser_window *w);` |
| `storage_forget_note` | function | `gui/bui_shared.h:286` | `void storage_forget_note(char **list, const char *url, const char *headers);` |
| `strut_extents` | function | `gui/bui_shared.h:424` | `int strut_extents(cairo_t *cr, const ui_theme *th, const rd_block *b, double *up, double *down);` |
| `styled_advance` | function | `gui/bui_shared.h:407` | `double styled_advance(cairo_t *cr, const rc_frag *f);` |
| `styled_draw` | function | `gui/bui_shared.h:408` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f);` |
| `submit_form` | function | `gui/bui_shared.h:1114` | `void submit_form(browser_window *w, const rd_block *rep);` |
| `submit_form_now` | function | `gui/bui_shared.h:1115` | `void submit_form_now(browser_window *w, const rd_block *rep);` |
| `submit_proxy_for_box` | function | `gui/bui_shared.h:965` | `const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);` |
| `surface_from_pixels` | function | `gui/bui_shared.h:208` | `cairo_surface_t *surface_from_pixels(const tab_image *img);` |
| `svg_embedded` | function | `gui/bui_shared.h:948` | `int svg_embedded(const rd_block *b, char *url[SVG_EMBEDDED_MAX]);` |
| `svg_intrinsic_size` | function | `gui/bui_shared.h:442` | `void svg_intrinsic_size(const rd_block *b, double *out_w, double *out_h);` |
| `svg_pct_height` | function | `gui/bui_shared.h:443` | `int svg_pct_height(const rd_doc *doc, const rd_block *b);` |
| `svg_picture_slots` | function | `gui/bui_shared.h:950` | `void svg_picture_slots(browser_window *w);` |
| `tab_ctx_release` | function | `gui/bui_shared.h:344` | `void tab_ctx_release(tab_ctx *c);` |
| `tab_drag_motion` | function | `gui/bui_shared.h:352` | `void tab_drag_motion(browser_window *w);` |
| `tab_index_of_uid` | function | `gui/bui_shared.h:994` | `int tab_index_of_uid(const browser_window *w, uint32_t uid);` |
| `tab_move` | function | `gui/bui_shared.h:351` | `void tab_move(browser_window *w, int from, int to);` |
| `tab_new` | function | `gui/bui_shared.h:346` | `void tab_new(browser_window *w, const char *url);` |
| `tab_new_as` | function | `gui/bui_shared.h:348` | `void tab_new_as(browser_window *w, const char *url, uint32_t uid);` |
| `tab_restore` | function | `gui/bui_shared.h:343` | `void tab_restore(browser_window *w);` |
| `tab_save` | function | `gui/bui_shared.h:342` | `void tab_save(browser_window *w);` |
| `tab_switch` | function | `gui/bui_shared.h:345` | `void tab_switch(browser_window *w, int idx);` |
| `tab_title` | function | `gui/bui_shared.h:353` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap);` |
| `table_grown_w` | function | `gui/bui_shared.h:580` | `double table_grown_w(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, const rd_doc *doc, int...` |
| `table_outer_box` | function | `gui/bui_shared.h:669` | `int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end);` |
| `table_solve` | function | `gui/bui_shared.h:574` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `text_atom_continues_line` | function | `gui/bui_shared.h:551` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `textsel_all` | function | `gui/bui_shared.h:40` | `void textsel_all(browser_window *w);` |
| `textsel_cancel_press` | function | `gui/bui_shared.h:42` | `void textsel_cancel_press(browser_window *w);` |
| `textsel_clear` | function | `gui/bui_shared.h:39` | `void textsel_clear(browser_window *w);` |
| `textsel_free` | function | `gui/bui_shared.h:38` | `void textsel_free(browser_window *w);` |
| `textsel_motion` | function | `gui/bui_shared.h:43` | `int textsel_motion(browser_window *w, double x, double y);` |
| `textsel_over_text` | function | `gui/bui_shared.h:46` | `int textsel_over_text(browser_window *w, double x, double y);` |
| `textsel_paint_frag` | function | `gui/bui_shared.h:49` | `void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f, double fx, double ry, double rh...` |
| `textsel_press` | function | `gui/bui_shared.h:41` | `void textsel_press(browser_window *w, double x, double y, int shift);` |
| `textsel_release` | function | `gui/bui_shared.h:44` | `int textsel_release(browser_window *w);` |
| `textsel_step` | function | `gui/bui_shared.h:45` | `int textsel_step(browser_window *w);` |
| `textsel_sync` | function | `gui/bui_shared.h:47` | `void textsel_sync(browser_window *w);` |
| `textsel_text` | function | `gui/bui_shared.h:48` | `const char *textsel_text(browser_window *w, size_t *len);` |
| `toggle_choice` | function | `gui/bui_shared.h:1113` | `void toggle_choice(browser_window *w, const rd_block *ctl);` |
| `toggle_fullscreen` | function | `gui/bui_shared.h:153` | `void toggle_fullscreen(browser_window *w, int video);` |
| `toggle_reader` | function | `gui/bui_shared.h:1116` | `void toggle_reader(browser_window *w);` |
| `toolbar_top` | function | `gui/bui_shared.h:354` | `double toolbar_top(const browser_window *w);` |
| `toplevel_listener` | variable | `gui/bui_shared.h:1127` | `extern const struct xdg_toplevel_listener toplevel_listener;` |
| `uid` | type_alias | `gui/bui_shared.h:1221` | `typedef struct picker_for { uint32_t uid;` |
| `uitab_close` | function | `gui/bui_shared.h:349` | `void uitab_close(browser_window *w, int idx);` |
| `update_hover` | function | `gui/bui_shared.h:1129` | `void update_hover(browser_window *w);` |
| `url_fragment` | function | `gui/bui_shared.h:975` | `const char *url_fragment(const char *url);` |
| `utf8_clen` | function | `gui/bui_shared.h:403` | `size_t utf8_clen(const char *s, size_t n);` |
| `valign_extend_line` | function | `gui/bui_shared.h:780` | `void valign_extend_line(const rc_state *s, double *h, double *baseline_off);` |
| `valign_feed_parent` | function | `gui/bui_shared.h:783` | `int valign_feed_parent(rc_state *s, const rc_ibox *ib);` |
| `valign_half_ex` | function | `gui/bui_shared.h:784` | `double valign_half_ex(const rc_state *s);` |
| `valign_ibox_offset` | function | `gui/bui_shared.h:786` | `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y);` |
| `valign_ibox_raise` | function | `gui/bui_shared.h:788` | `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib);` |
| `valign_in_atom` | function | `gui/bui_shared.h:782` | `int valign_in_atom(const rc_state *s);` |
| `valign_note_frag` | function | `gui/bui_shared.h:778` | `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap, double size, const...` |
| `valign_offset_line` | function | `gui/bui_shared.h:787` | `void valign_offset_line(rc_layout *L, const rc_state *s);` |
| `valign_place_line` | function | `gui/bui_shared.h:781` | `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off);` |
| `valign_raise_atom` | function | `gui/bui_shared.h:785` | `void valign_raise_atom(const rc_state *s, rc_ibox *ib);` |
| `video_at_point` | function | `gui/bui_shared.h:960` | `const char *video_at_point(browser_window *w, double px, double py, const char **host_out);` |
| `video_display_size` | function | `gui/bui_shared.h:719` | `void video_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `video_play` | function | `gui/bui_shared.h:712` | `int video_play(browser_window *w, const char *m3u8_url);` |
| `video_position_s` | function | `gui/bui_shared.h:714` | `double video_position_s(const browser_window *w);` |
| `video_read_frame` | function | `gui/bui_shared.h:711` | `int video_read_frame(browser_window *w);` |
| `video_row_rect` | function | `gui/bui_shared.h:721` | `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, double...` |
| `video_seek_to` | function | `gui/bui_shared.h:713` | `void video_seek_to(browser_window *w, double t);` |
| `video_stop` | function | `gui/bui_shared.h:710` | `void video_stop(browser_window *w);` |
| `video_toggle_pause` | function | `gui/bui_shared.h:715` | `void video_toggle_pause(browser_window *w);` |
| `viewport_step` | function | `gui/bui_shared.h:158` | `int viewport_step(browser_window *w);` |
| `width` | function | `gui/bui_shared.h:773` | `* percentage width of it is its content width (CSS 2.1 10.3.2, box-sizing honoured). flexed: content_w is * already...` |
| `win_background_ticks` | function | `gui/bui_shared.h:1000` | `int win_background_ticks(browser_window *w, uint64_t now);` |
| `win_drain` | function | `gui/bui_shared.h:1001` | `int win_drain(browser_window *w);` |
| `win_enqueue` | function | `gui/bui_shared.h:995` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len);` |
| `wm_base_listener` | variable | `gui/bui_shared.h:1125` | `extern const struct xdg_wm_base_listener wm_base_listener;` |
| `ws_apply_ops` | function | `gui/bui_shared.h:990` | `void ws_apply_ops(browser_window *w, const tab_page *page);` |
| `xdg_surface_listener` | variable | `gui/bui_shared.h:1126` | `extern const struct xdg_surface_listener xdg_surface_listener;` |
| `CLIP_BY_PATH` | macro | `gui/bui_stack.c:149` | `#define CLIP_BY_PATH` |
| `H2R` | macro | `gui/bui_stack.c:664` | `#define H2R(p,q,t)` |
| `_GNU_SOURCE` | macro | `gui/bui_stack.c:6` | `#define _GNU_SOURCE` |
| `behind_count` | function | `gui/bui_stack.c:964` | `size_t behind_count(const browser_window *w, const rc_layout *L)` |
| `box` | function | `gui/bui_stack.c:1300` | `* content belongs to that box (painted by its own positioned entry). */     if (sub == NULL)` |
| `box_forms_stacking_context` | function | `gui/bui_stack.c:245` | `int box_forms_stacking_context(const pv_box_def *def)` |
| `box_transform_matrix` | function | `gui/bui_stack.c:850` | `&& box_transform_matrix(def, left + bx->x, origin + bx->top, bx->w, bx->h, &m);` |
| `box_within` | function | `gui/bui_stack.c:1000` | `int box_within(const rd_doc *doc, int box, int root)` |
| `bui_blend_operator` | function | `gui/bui_stack.c:281` | `static cairo_operator_t bui_blend_operator(int mix_blend)` |
| `bui_build_mask` | function | `gui/bui_stack.c:411` | `static cairo_surface_t *bui_build_mask(cairo_t *cr, const pv_box_def *def, const rc_box *bx_in,  ...` |
| `bui_gaussian_blur_surface` | function | `gui/bui_stack.c:309` | `static void bui_gaussian_blur_surface(cairo_t *cr, cairo_surface_t *surf, double sigma)` |
| `bui_group_end` | function | `gui/bui_stack.c:912` | `bui_group_end(cr, w, group, bx, left, origin,                              &(bui_mask_ctx)` |
| `bui_group_end` | function | `gui/bui_stack.c:1459` | `bui_group_end(cr, w, group, &L->boxes[j], left, origin,                                     &(bui...` |
| `bui_mask_ref_rect` | function | `gui/bui_stack.c:395` | `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` |
| `bui_paint_backdrop_blur` | function | `gui/bui_stack.c:339` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,                                 ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:540` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, d...` |
| `clip_chain` | function | `gui/bui_stack.c:158` | `static int clip_chain(const rd_doc *doc, int bid, int own, int out[OV_MAX_DEPTH])` |
| `clip_to_shape` | function | `gui/bui_stack.c:140` | `static int clip_to_shape(cairo_t *cr, const pv_box_def *def, double x, double y, double bw, doubl...` |
| `compositing` | function | `gui/bui_stack.c:928` | `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...` |
| `corner` | function | `gui/bui_stack.c:572` | `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);` |
| `fill` | function | `gui/bui_stack.c:814` | `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...` |
| `frag_in_pass` | function | `gui/bui_stack.c:1017` | `int frag_in_pass(const browser_window *w, const rc_layout *L, const rc_frag *f)` |
| `fragment` | function | `gui/bui_stack.c:94` | `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using  * blk->block_id alo...` |
| `limits` | function | `gui/bui_stack.c:772` | `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box  * grouped this w...` |
| `made` | function | `gui/bui_stack.c:608` | `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...` |
| `ov_box_bounds` | function | `gui/bui_stack.c:19` | `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)` |
| `ov_clip_to` | function | `gui/bui_stack.c:78` | `static void ov_clip_to(cairo_t *cr, const pv_box_def *d, double bw, double bh,                   ...` |
| `ov_content_rect` | function | `gui/bui_stack.c:62` | `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,                             do...` |
| `ov_reconcile` | function | `gui/bui_stack.c:230` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int blo...` |
| `ov_reconcile_at` | function | `gui/bui_stack.c:184` | `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,                       ...` |
| `ov_reconcile_box` | function | `gui/bui_stack.c:235` | `void ov_reconcile_box(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int...` |
| `paint_box_and_direct_rows` | function | `gui/bui_stack.c:825` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,               ...` |
| `paint_nested_children` | function | `gui/bui_stack.c:1434` | `void paint_nested_children(cairo_t *cr, browser_window *w,                                    con...` |
| `paint_oof_sub` | function | `gui/bui_stack.c:1047` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,                        ...` |
| `paint_owned_negz` | function | `gui/bui_stack.c:1417` | `void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left,           ...` |
| `paint_positioned_one` | function | `gui/bui_stack.c:1122` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,                    ...` |
| `paint_positioned_placed` | function | `gui/bui_stack.c:1160` | `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,          ...` |
| `pinned_dy` | function | `gui/bui_stack.c:980` | `static double pinned_dy(const browser_window *w, int box_index)` |
| `pinned_dy_at` | function | `gui/bui_stack.c:975` | `double pinned_dy_at(const browser_window *w, int box_index, double pin)` |
| `row_holds_boxes` | function | `gui/bui_stack.c:804` | `static int row_holds_boxes(const rc_layout *L, const rc_row *r, int owner)` |
| `row_in_pass` | function | `gui/bui_stack.c:1024` | `int row_in_pass(const browser_window *w, const rc_layout *L, const rc_row *r)` |
| `rows` | function | `gui/bui_stack.c:93` | `* RC_IMAGE rows (see its declaration);` |
| `shape_path` | function | `gui/bui_stack.c:106` | `static int shape_path(cairo_t *cr, const pv_box_def *def, double x, double y, double bw, double bh)` |
| `sub_defer_root` | function | `gui/bui_stack.c:987` | `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` |
| `sub_is_queued` | function | `gui/bui_stack.c:1010` | `static int sub_is_queued(const browser_window *w, const rc_oof_sub *sub, int box, int anchor)` |
| `the` | function | `gui/bui_stack.c:712` | `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...` |
| `box_of` | function | `gui/bui_sticky.c:30` | `static const rc_box *box_of(const rc_layout *S, int bid)` |
| `carried` | function | `gui/bui_sticky.c:19` | `static double carried(const stick_ctx *c, int bid)` |
| `inset_px` | function | `gui/bui_sticky.c:61` | `static double inset_px(int px, int pct, double h)` |
| `scrollport` | function | `gui/bui_sticky.c:38` | `static int scrollport(const rd_doc *doc, const rc_layout *S, const pv_box_def *d, double view[2])` |
| `settle` | function | `gui/bui_sticky.c:66` | `static void settle(const browser_window *w, stick_ctx *c, rc_layout *L, rc_layout *S, double dy, ...` |
| `stick_ctx` | struct | `gui/bui_sticky.c:12` | `` |
| `sticky_apply` | function | `gui/bui_sticky.c:90` | `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h)` |
| `_GNU_SOURCE` | macro | `gui/bui_tabs.c:6` | `#define _GNU_SOURCE` |
| `arrives` | function | `gui/bui_tabs.c:44` | `* on screen until the result arrives (deliver_fetch_result renders it). about:blank  * and local ...` |
| `chrome_hot_at` | function | `gui/bui_tabs.c:739` | `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` |
| `chrome_of` | function | `gui/bui_tabs.c:488` | `chl_layout chrome_of(const browser_window *w)` |
| `content_geometry` | function | `gui/bui_tabs.c:561` | `void content_geometry(const browser_window *w, double *top, double *height)` |

Next: [SYMBOLS_p7.md](SYMBOLS_p7.md)
