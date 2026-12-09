# Symbols (page 3 of 23)
Previous: [SYMBOLS_p2.md](SYMBOLS_p2.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `box_ink_reach` | function | `gui/bui_shared.h:352` | `double box_ink_reach(const rc_box *bx);` |
| `box_line_visible` | function | `gui/bui_shared.h:286` | `int box_line_visible(int style);` |
| `box_pad_px` | function | `gui/bui_shared.h:223` | `double box_pad_px(int px_val, int pct_pm, double cb_w);` |
| `box_path` | function | `gui/bui_shared.h:351` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `box_path4` | function | `gui/bui_shared.h:349` | `void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);` |
| `box_path_has` | function | `gui/bui_shared.h:290` | `int box_path_has(const rd_doc *doc, int block_id, int want);` |
| `box_shrink_width` | function | `gui/bui_shared.h:294` | `double box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t start...` |
| `box_under` | function | `gui/bui_shared.h:270` | `int box_under(const rd_doc *doc, int child, int anc);` |
| `box_within` | function | `gui/bui_shared.h:390` | `int box_within(const rd_doc *doc, int box, int root);` |
| `bui_linear_grad` | function | `gui/bui_shared.h:354` | `cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h, int angle_deg, const int *cols, const int...` |
| `bui_mask_cache_key` | variable | `gui/bui_shared.h:353` | `extern const cairo_user_data_key_t bui_mask_cache_key;` |
| `bui_paint_backdrop_blur` | function | `gui/bui_shared.h:376` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh);` |
| `bui_pop_group_composite` | function | `gui/bui_shared.h:378` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms, const rc_box *mbx, double mox...` |
| `build_file_origin` | function | `gui/bui_shared.h:18` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz);` |
| `build_host_filter` | function | `gui/bui_shared.h:19` | `hb_set *build_host_filter(void);` |
| `build_impersonate_optin` | function | `gui/bui_shared.h:21` | `int build_impersonate_optin(void);` |
| `build_js_filter` | function | `gui/bui_shared.h:20` | `hb_set *build_js_filter(void);` |
| `button_box_width` | function | `gui/bui_shared.h:324` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `child_cont_at_level` | function | `gui/bui_shared.h:267` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `chrome_view_fill` | function | `gui/bui_shared.h:498` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);` |
| `clear_doc` | function | `gui/bui_shared.h:58` | `void clear_doc(browser_window *w);` |
| `click_control` | function | `gui/bui_shared.h:488` | `void click_control(browser_window *w, const rd_block *ctl);` |
| `close_all_boxes` | function | `gui/bui_shared.h:287` | `void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `close_page_worker` | function | `gui/bui_shared.h:123` | `void close_page_worker(browser_window *w);` |
| `collect_local_storage` | function | `gui/bui_shared.h:121` | `void collect_local_storage(browser_window *w, const tab_page *page);` |
| `compute_page_js` | function | `gui/bui_shared.h:116` | `int compute_page_js(const browser_window *w);` |
| `con_at` | function | `gui/bui_shared.h:507` | `const fb_entry *con_at(const browser_window *w, size_t i);` |
| `con_count` | function | `gui/bui_shared.h:506` | `size_t con_count(const browser_window *w);` |
| `con_overflow` | function | `gui/bui_shared.h:508` | `int con_overflow(const browser_window *w);` |
| `cont_gap_px` | function | `gui/bui_shared.h:248` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def...` |
| `cont_in_view` | function | `gui/bui_shared.h:268` | `int cont_in_view(const rd_doc *doc, int cid);` |
| `container_box_of` | function | `gui/bui_shared.h:230` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid);` |
| `content_font` | function | `gui/bui_shared.h:173` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh);` |
| `content_font_ex` | function | `gui/bui_shared.h:171` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh, int local);` |
| `content_geometry` | function | `gui/bui_shared.h:152` | `void content_geometry(const browser_window *w, double *top, double *height);` |
| `content_margin_x` | function | `gui/bui_shared.h:154` | `double content_margin_x(const browser_window *w);` |
| `content_width` | function | `gui/bui_shared.h:155` | `double content_width(const browser_window *w);` |
| `css_align_to_bt` | function | `gui/bui_shared.h:221` | `int css_align_to_bt(int align_kw);` |
| `cursor_at_point` | function | `gui/bui_shared.h:438` | `int cursor_at_point(browser_window *w, double px, double py);` |
| `data_device_listener` | variable | `gui/bui_shared.h:530` | `extern const struct wl_data_device_listener data_device_listener;` |
| `deco_listener` | variable | `gui/bui_shared.h:504` | `extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;` |
| `deepest_open_on_path` | function | `gui/bui_shared.h:291` | `int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);` |
| `def_declared_width` | function | `gui/bui_shared.h:247` | `double def_declared_width(const pv_box_def *d, double avail_w);` |
| `def_width_cap` | function | `gui/bui_shared.h:246` | `double def_width_cap(const pv_box_def *d, double avail_w);` |
| `defer_root_of` | function | `gui/bui_shared.h:319` | `int defer_root_of(const rc_layout *L, int bid);` |
| `defer_wants` | function | `gui/bui_shared.h:320` | `int defer_wants(const rc_layout *L, int bid, int only_root);` |
| `deliver_fetch_result` | function | `gui/bui_shared.h:486` | `void deliver_fetch_result(browser_window *w, fetch_job *j);` |
| `dispatch_click` | function | `gui/bui_shared.h:476` | `void dispatch_click(browser_window *w, double px, double py, int submit_node);` |
| `dispatch_js_event` | function | `gui/bui_shared.h:532` | `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...` |
| `dispatch_mouse_event` | function | `gui/bui_shared.h:535` | `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...` |
| `do_load` | function | `gui/bui_shared.h:140` | `void do_load(browser_window *w, const char *url);` |
| `do_submit_post` | function | `gui/bui_shared.h:481` | `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type);` |
| `drain_fetch_results` | function | `gui/bui_shared.h:487` | `void drain_fetch_results(browser_window *w);` |
| `draw_input_row` | function | `gui/bui_shared.h:326` | `void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b, double left, double content_w, double ry...` |
| `draw_scrollbar` | function | `gui/bui_shared.h:160` | `void draw_scrollbar(cairo_t *cr, const browser_window *w);` |
| `draw_slice` | function | `gui/bui_shared.h:178` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n);` |
| `drop_repl_worker` | function | `gui/bui_shared.h:124` | `void drop_repl_worker(browser_window *w);` |
| `emit_replaced_row` | function | `gui/bui_shared.h:209` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `empty_atom_continues_line` | function | `gui/bui_shared.h:264` | `int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `empty_atom_outer_w` | function | `gui/bui_shared.h:231` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk);` |
| `ensure_buffer` | function | `gui/bui_shared.h:15` | `int ensure_buffer(browser_window *w);` |
| `export_pdf` | function | `gui/bui_shared.h:420` | `void export_pdf(browser_window *w);` |
| `export_png` | function | `gui/bui_shared.h:430` | `void export_png(browser_window *w);` |
| `fb_buffer_listener` | variable | `gui/bui_shared.h:14` | `extern const struct wl_buffer_listener fb_buffer_listener;` |
| `fetch_job_free` | function | `gui/bui_shared.h:101` | `void fetch_job_free(fetch_job *j);` |
| `fetch_launch` | function | `gui/bui_shared.h:103` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg, int allowlisted, int is_post, const void...` |
| `fill_canvas_slot` | function | `gui/bui_shared.h:109` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot);` |
| `fill_frame_slot` | function | `gui/bui_shared.h:425` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx);` |
| `find_bg_image` | function | `gui/bui_shared.h:40` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url);` |
| `find_image` | function | `gui/bui_shared.h:38` | `const ui_image *find_image(const browser_window *w, const char *href);` |
| `find_input_state` | function | `gui/bui_shared.h:56` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk);` |
| `fip_clear_hits` | function | `gui/bui_shared.h:360` | `void fip_clear_hits(browser_window *w);` |
| `fip_click` | function | `gui/bui_shared.h:540` | `int fip_click(browser_window *w, double x, double y);` |
| `fip_close_bar` | function | `gui/bui_shared.h:539` | `void fip_close_bar(browser_window *w);` |
| `fip_open_bar` | function | `gui/bui_shared.h:538` | `void fip_open_bar(browser_window *w);` |
| `fip_reveal` | function | `gui/bui_shared.h:362` | `void fip_reveal(browser_window *w, double content_h);` |
| `fip_sync` | function | `gui/bui_shared.h:361` | `void fip_sync(browser_window *w, const rc_layout *L);` |
| `flex_item_basis` | function | `gui/bui_shared.h:256` | `double flex_item_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `flex_item_min_main` | function | `gui/bui_shared.h:260` | `double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `float_item_stop` | function | `gui/bui_shared.h:292` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop);` |
| `flow_emit_frag` | function | `gui/bui_shared.h:190` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *text, size_t len, double width...` |
| `flow_nested_block` | function | `gui/bui_shared.h:218` | `void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_smallcaps_word` | function | `gui/bui_shared.h:195` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *w, size_t...` |
| `flow_text_block` | function | `gui/bui_shared.h:215` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flush_line` | function | `gui/bui_shared.h:187` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `fonts_drop` | function | `gui/bui_shared.h:127` | `void fonts_drop(pgl_fonts *f);` |
| `fonts_sync` | function | `gui/bui_shared.h:128` | `void fonts_sync(browser_window *w);` |
| `frag_hold_check` | function | `gui/bui_shared.h:452` | `void frag_hold_check(browser_window *w);` |
| `frag_styled` | function | `gui/bui_shared.h:179` | `int frag_styled(const rc_frag *f);` |
| `frame_capture_move` | function | `gui/bui_shared.h:445` | `int frame_capture_move(browser_window *w, double px, double py);` |
| `frame_capture_release` | function | `gui/bui_shared.h:447` | `int frame_capture_release(browser_window *w, double px, double py);` |
| `frame_hover` | function | `gui/bui_shared.h:446` | `void frame_hover(browser_window *w, double px, double py);` |
| `frame_press` | function | `gui/bui_shared.h:444` | `int frame_press(browser_window *w, double px, double py);` |
| `frames_after_input` | function | `gui/bui_shared.h:443` | `void frames_after_input(browser_window *w);` |
| `frames_drain` | function | `gui/bui_shared.h:460` | `void frames_drain(browser_window *w);` |
| `free_bg_images` | function | `gui/bui_shared.h:39` | `void free_bg_images(browser_window *w);` |
| `free_images` | function | `gui/bui_shared.h:37` | `void free_images(browser_window *w);` |
| `freebug_copy_console` | function | `gui/bui_shared.h:531` | `void freebug_copy_console(browser_window *w);` |
| `freebug_destroy` | function | `gui/bui_shared.h:512` | `void freebug_destroy(browser_window *w);` |
| `freebug_handle_key` | function | `gui/bui_shared.h:516` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `freebug_is_open` | function | `gui/bui_shared.h:514` | `int freebug_is_open(const browser_window *w);` |
| `freebug_owns_surface` | function | `gui/bui_shared.h:513` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);` |
| `freebug_panes_invalidate` | function | `gui/bui_shared.h:515` | `void freebug_panes_invalidate(browser_window *w);` |
| `freebug_pointer_axis` | function | `gui/bui_shared.h:521` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);` |
| `freebug_pointer_button` | function | `gui/bui_shared.h:518` | `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);` |
| `freebug_pointer_motion` | function | `gui/bui_shared.h:520` | `void freebug_pointer_motion(browser_window *w);` |
| `freebug_redraw` | function | `gui/bui_shared.h:509` | `void freebug_redraw(browser_window *w);` |
| `freebug_show` | function | `gui/bui_shared.h:510` | `void freebug_show(browser_window *w);` |
| `freebug_toggle` | function | `gui/bui_shared.h:511` | `void freebug_toggle(browser_window *w);` |
| `freedom_write_dir` | function | `gui/bui_shared.h:22` | `int freedom_write_dir(char *out, size_t cap);` |
| `g_net_closed` | variable | `gui/bui_shared.h:77` | `extern int g_net_closed;` |
| `g_operator_insecure` | variable | `gui/bui_shared.h:75` | `extern int g_operator_insecure;` |
| `geom_from_layout` | function | `gui/bui_shared.h:406` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w...` |
| `go_omnibox` | function | `gui/bui_shared.h:524` | `void go_omnibox(browser_window *w);` |
| `gui_async_fetch` | function | `gui/bui_shared.h:87` | `int gui_async_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch` | function | `gui/bui_shared.h:91` | `int gui_image_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch_bg` | function | `gui/bui_shared.h:95` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_net_ctx_free` | function | `gui/bui_shared.h:84` | `void gui_net_ctx_free(void *p);` |
| `gui_net_ctx_new` | function | `gui/bui_shared.h:85` | `gui_net_ctx *gui_net_ctx_new(browser_window *w);` |
| `gui_net_ctx_retire` | function | `gui/bui_shared.h:86` | `void gui_net_ctx_retire(gui_net_ctx *c);` |
| `gui_prof_log` | function | `gui/bui_shared.h:414` | `void gui_prof_log(const char *what, double ms);` |
| `gui_prof_now_ms` | function | `gui/bui_shared.h:413` | `double gui_prof_now_ms(void);` |
| `gui_subresource_fetch` | function | `gui/bui_shared.h:80` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_viewport_w` | function | `gui/bui_shared.h:125` | `int gui_viewport_w(const browser_window *w);` |
| `gui_ws_emit` | function | `gui/bui_shared.h:459` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);` |
| `history_step` | function | `gui/bui_shared.h:463` | `void history_step(browser_window *w, int steps);` |
| `hit_layout` | function | `gui/bui_shared.h:431` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int...` |
| `hit_layout_done` | function | `gui/bui_shared.h:433` | `void hit_layout_done(rc_layout *own, int owned);` |
| `hit_scroll` | function | `gui/bui_shared.h:434` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);` |
| `host_from_url` | function | `gui/bui_shared.h:34` | `int host_from_url(const char *url, char *out, size_t outsz);` |
| `hot_actionable` | function | `gui/bui_shared.h:163` | `int hot_actionable(const browser_window *w, ui_hot hot);` |
| `html_center_offset` | function | `gui/bui_shared.h:156` | `double html_center_offset(const browser_window *w);` |
| `identity_commit` | function | `gui/bui_shared.h:138` | `void identity_commit(browser_window *w);` |
| `identity_load` | function | `gui/bui_shared.h:139` | `void identity_load(browser_window *w);` |
| `image_alt_flows` | function | `gui/bui_shared.h:51` | `int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w);` |
| `image_ask` | function | `gui/bui_shared.h:110` | `void image_ask(browser_window *w, const char *href, int *state);` |
| `image_display_size` | function | `gui/bui_shared.h:48` | `int image_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `image_is_alt_text` | function | `gui/bui_shared.h:50` | `int image_is_alt_text(const rd_block *blk);` |
| `image_row_rect` | function | `gui/bui_shared.h:331` | `int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, double...` |
| `images_land` | function | `gui/bui_shared.h:428` | `void images_land(browser_window *w);` |
| `img_css_h` | function | `gui/bui_shared.h:62` | `uint32_t img_css_h(const tab_image *img);` |
| `img_css_w` | function | `gui/bui_shared.h:61` | `uint32_t img_css_w(const tab_image *img);` |
| `init_net_config` | function | `gui/bui_shared.h:31` | `void init_net_config(browser_window *w);` |
| `input_at_point` | function | `gui/bui_shared.h:480` | `const rd_block *input_at_point(browser_window *w, double px, double py);` |
| `input_box_width` | function | `gui/bui_shared.h:321` | `double input_box_width(double content_w);` |
| `input_field_width` | function | `gui/bui_shared.h:322` | `double input_field_width(const browser_window *w, const rd_block *b, double content_w);` |
| `input_in_layout` | function | `gui/bui_shared.h:477` | `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...` |
| `input_is_editable` | function | `gui/bui_shared.h:36` | `int input_is_editable(int input_type);` |
| `input_post` | function | `gui/bui_shared.h:472` | `void input_post(browser_window *w, iq_item *it);` |
| `input_pump` | function | `gui/bui_shared.h:471` | `void input_pump(browser_window *w);` |
| `is_canvas_href` | function | `gui/bui_shared.h:108` | `int is_canvas_href(const char *href);` |
| `is_frame_href` | function | `gui/bui_shared.h:107` | `int is_frame_href(const char *href);` |
| `is_https_url` | function | `gui/bui_shared.h:32` | `int is_https_url(const char *s);` |
| `is_overlay_http_url` | function | `gui/bui_shared.h:33` | `int is_overlay_http_url(const char *s);` |
| `item_at_level` | function | `gui/bui_shared.h:266` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `item_declared_basis` | function | `gui/bui_shared.h:250` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd, double content_w);` |
| `item_inner_inset` | function | `gui/bui_shared.h:240` | `double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root);` |
| `item_inner_inset_max` | function | `gui/bui_shared.h:241` | `double item_inner_inset_max(const rd_doc *doc, size_t b0, size_t b1, int root);` |
| `item_order_at` | function | `gui/bui_shared.h:272` | `int item_order_at(const rd_doc *doc, size_t b0, int cid);` |
| `item_segments_basis` | function | `gui/bui_shared.h:274` | `double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `js_same_doc_fragment` | function | `gui/bui_shared.h:455` | `const char *js_same_doc_fragment(browser_window *w, const tab_page *p);` |
| `key_repeat_fire` | function | `gui/bui_shared.h:543` | `void key_repeat_fire(browser_window *w);` |
| `key_wait_step` | function | `gui/bui_shared.h:473` | `int key_wait_step(browser_window *w, uint64_t now);` |
| `keyboard_listener` | variable | `gui/bui_shared.h:544` | `extern const struct wl_keyboard_listener keyboard_listener;` |
| `layout_cache_free` | function | `gui/bui_shared.h:417` | `void layout_cache_free(browser_window *w);` |
| `layout_container` | function | `gui/bui_shared.h:282` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_doc` | function | `gui/bui_shared.h:315` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w, rc_layout *L);` |
| `layout_float_band` | function | `gui/bui_shared.h:310` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_for_frame` | function | `gui/bui_shared.h:415` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w, double content_h);` |
| `leave_inline_box` | function | `gui/bui_shared.h:186` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id);` |
| `line_limit` | function | `gui/bui_shared.h:166` | `double line_limit(const rc_state *s, double content_w);` |
| `link_at_point` | function | `gui/bui_shared.h:435` | `const char *link_at_point(browser_window *w, double px, double py);` |
| `live_frame_view` | function | `gui/bui_shared.h:423` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft, char abs[URL_MAX_LEN + 1]);` |
| `live_release` | function | `gui/bui_shared.h:122` | `void live_release(page_live *l);` |
| `load_bg_images` | function | `gui/bui_shared.h:113` | `void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy);` |
| `load_current` | function | `gui/bui_shared.h:523` | `void load_current(browser_window *w);` |
| `load_favorites` | function | `gui/bui_shared.h:25` | `void load_favorites(browser_window *w);` |
| `load_images` | function | `gui/bui_shared.h:111` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int defer);` |
| `load_launch` | function | `gui/bui_shared.h:133` | `int load_launch(browser_window *w, fetch_job *j);` |
| `load_requests_reset` | function | `gui/bui_shared.h:59` | `void load_requests_reset(browser_window *w);` |
| `measure_item_content_w` | function | `gui/bui_shared.h:242` | `double measure_item_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t...` |
| `measure_item_w_at` | function | `gui/bui_shared.h:235` | `double measure_item_w_at(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_item_w_ex` | function | `gui/bui_shared.h:232` | `double measure_item_w_ex(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_slice` | function | `gui/bui_shared.h:177` | `double measure_slice(cairo_t *cr, const char *s, size_t n);` |
| `memo_surface_free` | function | `gui/bui_shared.h:106` | `void memo_surface_free(void *v);` |
| `menu_activate` | function | `gui/bui_shared.h:495` | `void menu_activate(browser_window *w, int row, am_part part);` |
| `nav_supersede` | function | `gui/bui_shared.h:102` | `void nav_supersede(browser_window *w);` |
| `navigate_fragment` | function | `gui/bui_shared.h:454` | `void navigate_fragment(browser_window *w, const char *fragment);` |
| `navigate_fragment_ex` | function | `gui/bui_shared.h:453` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);` |
| `negz_owner_box` | function | `gui/bui_shared.h:388` | `int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);` |
| `nested_cont_basis` | function | `gui/bui_shared.h:252` | `double nested_cont_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `nested_stop` | function | `gui/bui_shared.h:293` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at);` |
| `nested_wrap_outer` | function | `gui/bui_shared.h:225` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box, int outer_box, double inner);` |
| `net_ctx_lock` | function | `gui/bui_shared.h:78` | `void net_ctx_lock(browser_window *w);` |
| `net_ctx_unlock` | function | `gui/bui_shared.h:79` | `void net_ctx_unlock(browser_window *w);` |
| `now_ms` | function | `gui/bui_shared.h:11` | `uint64_t now_ms(void);` |
| `omni_refresh` | function | `gui/bui_shared.h:26` | `void omni_refresh(browser_window *w);` |
| `on_tab_async` | function | `gui/bui_shared.h:474` | `void on_tab_async(browser_window *w);` |
| `oof_static_xy` | function | `gui/bui_shared.h:305` | `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w, const pv_box_def *root, double *x...` |
| `open_internal` | function | `gui/bui_shared.h:456` | `void open_internal(browser_window *w, const char *url);` |
| `open_line` | function | `gui/bui_shared.h:189` | `void open_line(rc_layout *L, rc_state *s);` |
| `open_line_height` | function | `gui/bui_shared.h:188` | `double open_line_height(const rc_state *s, const ui_theme *th);` |
| `open_link_background` | function | `gui/bui_shared.h:457` | `void open_link_background(browser_window *w, const char *href);` |
| `open_site_panel` | function | `gui/bui_shared.h:494` | `void open_site_panel(browser_window *w);` |
| `ov_box_clips` | function | `gui/bui_shared.h:369` | `int ov_box_clips(const pv_box_def *d);` |
| `ov_collect_chain` | function | `gui/bui_shared.h:370` | `int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap);` |
| `ov_reconcile` | function | `gui/bui_shared.h:372` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const rd_doc *doc, int block_id, const rc_layout...` |
| `page_gutter` | function | `gui/bui_shared.h:153` | `double page_gutter(const browser_window *w);` |
| `page_host_allowlisted` | function | `gui/bui_shared.h:74` | `int page_host_allowlisted(const browser_window *w);` |
| `page_js_host_allowlisted` | function | `gui/bui_shared.h:115` | `int page_js_host_allowlisted(const browser_window *w);` |
| `page_key_default` | function | `gui/bui_shared.h:542` | `void page_key_default(browser_window *w, xkb_keysym_t sym);` |
| `page_leave` | function | `gui/bui_shared.h:129` | `void page_leave(browser_window *w);` |
| `page_policy_host` | function | `gui/bui_shared.h:73` | `int page_policy_host(const browser_window *w, char *out, size_t cap);` |
| `page_trusted` | function | `gui/bui_shared.h:117` | `int page_trusted(const browser_window *w);` |
| `paint_box_and_direct_rows` | function | `gui/bui_shared.h:383` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left...` |
| `paint_box_decoration` | function | `gui/bui_shared.h:357` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy, const ui_bg_image *bgimg, const...` |
| `paint_box_decoration_grouped` | function | `gui/bui_shared.h:381` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w, const rc_box *bx, double ox, double oy);` |
| `paint_canvas_background` | function | `gui/bui_shared.h:408` | `void paint_canvas_background(cairo_t *cr, rc_layout *L);` |
| `paint_content_row` | function | `gui/bui_shared.h:363` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry...` |
| `paint_content_row_ex` | function | `gui/bui_shared.h:366` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double...` |
| `paint_image_row` | function | `gui/bui_shared.h:333` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `paint_nested_children` | function | `gui/bui_shared.h:401` | `void paint_nested_children(cairo_t *cr, browser_window *w, const rc_layout *L, int parent_id, double left, double...` |
| `paint_oof_sub` | function | `gui/bui_shared.h:391` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub, int anchor, double left, double origin...` |
| `paint_owned_negz` | function | `gui/bui_shared.h:398` | `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_top...` |
| `paint_positioned_layer` | function | `gui/bui_shared.h:409` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th, rc_layout *L, double left, double...` |
| `paint_positioned_one` | function | `gui/bui_shared.h:394` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th, const bt_positioned *pb, double left...` |
| `paint_replaced_frame` | function | `gui/bui_shared.h:45` | `void paint_replaced_frame(cairo_t *cr, const rd_doc *doc, const rd_block *b, const repl_edges *e, double x, double...` |
| `paint_structured` | function | `gui/bui_shared.h:418` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top, double content_h);` |
| `paint_video_row` | function | `gui/bui_shared.h:343` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `pinned_dy_at` | function | `gui/bui_shared.h:389` | `double pinned_dy_at(const browser_window *w, int box_index, double pin);` |
| `place_inline_replaced` | function | `gui/bui_shared.h:205` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const browser_window *w, const...` |
| `placeholder_display_size` | function | `gui/bui_shared.h:52` | `int placeholder_display_size(const rd_block *blk, double box_w, double *dw, double *dh);` |
| `png_content_box` | function | `gui/bui_shared.h:421` | `void png_content_box(const browser_window *w, double page_w, double png_margin, double *left, double *content_w);` |
| `position_doc` | function | `gui/bui_shared.h:317` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w, double vp_h, rc_layout *L);` |
| `prepare_fetch` | function | `gui/bui_shared.h:99` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg, fetch_prep *pr);` |
| `preview_drop` | function | `gui/bui_shared.h:484` | `void preview_drop(browser_window *w);` |
| `preview_step` | function | `gui/bui_shared.h:485` | `int preview_step(browser_window *w, uint64_t now);` |
| `profile_sync` | function | `gui/bui_shared.h:27` | `void profile_sync(browser_window *w);` |
| `rc_add_box` | function | `gui/bui_shared.h:168` | `rc_box *rc_add_box(rc_layout *L);` |
| `rc_add_frag` | function | `gui/bui_shared.h:169` | `rc_frag *rc_add_frag(rc_layout *L);` |
| `rc_add_row` | function | `gui/bui_shared.h:170` | `rc_row *rc_add_row(rc_layout *L);` |
| `rc_box_context` | function | `gui/bui_shared.h:288` | `void rc_box_context(const rc_state *s, double content_w, double *ctx_left, double *ctx_w);` |
| `rc_box_copy_decoration` | function | `gui/bui_shared.h:224` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def);` |
| `rc_float_clear` | function | `gui/bui_shared.h:165` | `void rc_float_clear(rc_state *s);` |
| `rc_free` | function | `gui/bui_shared.h:167` | `void rc_free(rc_layout *L);` |
| `read_file` | function | `gui/bui_shared.h:16` | `char *read_file(const char *path, size_t *out_len);` |
| `read_file_bounded` | function | `gui/bui_shared.h:17` | `uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len);` |
| `rebuild_inputs` | function | `gui/bui_shared.h:54` | `void rebuild_inputs(browser_window *w);` |
| `reconcile_boxes` | function | `gui/bui_shared.h:301` | `void reconcile_boxes(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `reconcile_boxes_below` | function | `gui/bui_shared.h:297` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th...` |
| `redraw` | function | `gui/bui_shared.h:500` | `void redraw(browser_window *w);` |
| `refresh_canvas_slots` | function | `gui/bui_shared.h:427` | `void refresh_canvas_slots(browser_window *w);` |
| `refresh_frame_images` | function | `gui/bui_shared.h:429` | `void refresh_frame_images(browser_window *w);` |
| `refresh_inputs` | function | `gui/bui_shared.h:55` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc);` |
| `remember_visit` | function | `gui/bui_shared.h:28` | `void remember_visit(browser_window *w, const char *url);` |
| `render_apply` | function | `gui/bui_shared.h:131` | `void render_apply(browser_window *w, gui_load *g, int allow_js_nav, int keep);` |
| `render_current` | function | `gui/bui_shared.h:134` | `void render_current(browser_window *w);` |
| `render_current_ex` | function | `gui/bui_shared.h:132` | `void render_current_ex(browser_window *w, int allow_js_nav);` |
| `reopen_closed_tab` | function | `gui/bui_shared.h:493` | `void reopen_closed_tab(browser_window *w);` |
| `repl_edges_x` | function | `gui/bui_shared.h:42` | `double repl_edges_x(const repl_edges *e);` |
| `repl_edges_y` | function | `gui/bui_shared.h:43` | `double repl_edges_y(const repl_edges *e);` |
| `replaced_is_inline_level` | function | `gui/bui_shared.h:203` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b);` |
| `replaced_opens_inline_line` | function | `gui/bui_shared.h:204` | `size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end);` |
| `resize_edge_at` | function | `gui/bui_shared.h:161` | `uint32_t resize_edge_at(const browser_window *w, double x, double y);` |
| `root_cont_in` | function | `gui/bui_shared.h:271` | `int root_cont_in(const rd_doc *doc, int cid, int float_box);` |
| `root_cont_of` | function | `gui/bui_shared.h:269` | `int root_cont_of(const rd_doc *doc, int cid);` |
| `row_align_offset` | function | `gui/bui_shared.h:346` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_justify_gap` | function | `gui/bui_shared.h:348` | `double row_justify_gap(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_line_slack` | function | `gui/bui_shared.h:345` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_owner_block_id` | function | `gui/bui_shared.h:371` | `int row_owner_block_id(const rc_layout *L, const rc_row *r);` |
| `run_width_cap` | function | `gui/bui_shared.h:245` | `double run_width_cap(const rd_block *b, double avail_w);` |
| `save_current_page` | function | `gui/bui_shared.h:483` | `void save_current_page(browser_window *w);` |
| `schedule_js_tick` | function | `gui/bui_shared.h:126` | `void schedule_js_tick(browser_window *w, int next_ms);` |
| `scroll_animate_to` | function | `gui/bui_shared.h:529` | `void scroll_animate_to(browser_window *w, double target);` |
| `scroll_animate_to_ms` | function | `gui/bui_shared.h:528` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);` |
| `scroll_apply_request` | function | `gui/bui_shared.h:448` | `int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);` |
| `scroll_goal` | function | `gui/bui_shared.h:527` | `double scroll_goal(browser_window *w);` |
| `scroll_line_px` | function | `gui/bui_shared.h:525` | `double scroll_line_px(const browser_window *w);` |
| `scroll_max` | function | `gui/bui_shared.h:526` | `double scroll_max(const browser_window *w);` |
| `scroll_to_url_fragment` | function | `gui/bui_shared.h:451` | `void scroll_to_url_fragment(browser_window *w);` |
| `scrollbar_drag_to` | function | `gui/bui_shared.h:159` | `void scrollbar_drag_to(browser_window *w);` |
| `scrollbar_metrics` | function | `gui/bui_shared.h:157` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y, double *track_h, double *thumb_y...` |
| `seed_local_storage` | function | `gui/bui_shared.h:120` | `void seed_local_storage(browser_window *w, tab *t, int trusted);` |
| `seed_session_cookies` | function | `gui/bui_shared.h:119` | `void seed_session_cookies(tab *t, int trusted, const char *url);` |
| `select_box_width` | function | `gui/bui_shared.h:323` | `double select_box_width(double content_w);` |
| `set_cache` | function | `gui/bui_shared.h:60` | `void set_cache(browser_window *w, char *html, size_t len, const char *top);` |
| `set_doc` | function | `gui/bui_shared.h:57` | `void set_doc(browser_window *w, rd_doc *d);` |
| `set_packed_rgba` | function | `gui/bui_shared.h:44` | `void set_packed_rgba(cairo_t *cr, int col);` |
| `set_page_url` | function | `gui/bui_shared.h:458` | `void set_page_url(browser_window *w, const char *url);` |
| `set_rgb_alpha` | function | `gui/bui_shared.h:175` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity);` |
| `settle_page` | function | `gui/bui_shared.h:475` | `void settle_page(browser_window *w);` |
| `shift_relative_images` | function | `gui/bui_shared.h:208` | `void shift_relative_images(rc_layout *L, const rd_doc *doc, double content_w);` |
| `show_busy` | function | `gui/bui_shared.h:135` | `void show_busy(browser_window *w);` |
| `show_fetch_error` | function | `gui/bui_shared.h:136` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss, int allowlisted);` |
| `show_images` | function | `gui/bui_shared.h:130` | `void show_images(browser_window *w);` |
| `site_panel_act` | function | `gui/bui_shared.h:497` | `void site_panel_act(browser_window *w, sp_action a);` |
| `site_panel_now` | function | `gui/bui_shared.h:496` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);` |
| `stop_loading` | function | `gui/bui_shared.h:522` | `int stop_loading(browser_window *w);` |
| `styled_advance` | function | `gui/bui_shared.h:180` | `double styled_advance(cairo_t *cr, const rc_frag *f);` |
| `styled_draw` | function | `gui/bui_shared.h:181` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f);` |
| `submit_form` | function | `gui/bui_shared.h:490` | `void submit_form(browser_window *w, const rd_block *rep);` |
| `submit_form_now` | function | `gui/bui_shared.h:491` | `void submit_form_now(browser_window *w, const rd_block *rep);` |
| `submit_proxy_for_box` | function | `gui/bui_shared.h:440` | `const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);` |
| `surface_from_pixels` | function | `gui/bui_shared.h:63` | `cairo_surface_t *surface_from_pixels(const tab_image *img);` |
| `svg_intrinsic_size` | function | `gui/bui_shared.h:202` | `void svg_intrinsic_size(const rd_block *b, double *out_w, double *out_h);` |
| `tab_ctx_release` | function | `gui/bui_shared.h:143` | `void tab_ctx_release(tab_ctx *c);` |
| `tab_drag_motion` | function | `gui/bui_shared.h:149` | `void tab_drag_motion(browser_window *w);` |
| `tab_index_of_uid` | function | `gui/bui_shared.h:465` | `int tab_index_of_uid(const browser_window *w, uint32_t uid);` |
| `tab_move` | function | `gui/bui_shared.h:148` | `void tab_move(browser_window *w, int from, int to);` |
| `tab_new` | function | `gui/bui_shared.h:145` | `void tab_new(browser_window *w, const char *url);` |
| `tab_restore` | function | `gui/bui_shared.h:142` | `void tab_restore(browser_window *w);` |
| `tab_save` | function | `gui/bui_shared.h:141` | `void tab_save(browser_window *w);` |
| `tab_switch` | function | `gui/bui_shared.h:144` | `void tab_switch(browser_window *w, int idx);` |
| `tab_title` | function | `gui/bui_shared.h:150` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap);` |
| `table_solve` | function | `gui/bui_shared.h:278` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `text_atom_continues_line` | function | `gui/bui_shared.h:265` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `toggle_choice` | function | `gui/bui_shared.h:489` | `void toggle_choice(browser_window *w, const rd_block *ctl);` |
| `toggle_fullscreen` | function | `gui/bui_shared.h:35` | `void toggle_fullscreen(browser_window *w);` |
| `toggle_reader` | function | `gui/bui_shared.h:492` | `void toggle_reader(browser_window *w);` |
| `toolbar_top` | function | `gui/bui_shared.h:151` | `double toolbar_top(const browser_window *w);` |
| `toplevel_listener` | variable | `gui/bui_shared.h:503` | `extern const struct xdg_toplevel_listener toplevel_listener;` |
| `uitab_close` | function | `gui/bui_shared.h:146` | `void uitab_close(browser_window *w, int idx);` |
| `update_hover` | function | `gui/bui_shared.h:505` | `void update_hover(browser_window *w);` |
| `url_fragment` | function | `gui/bui_shared.h:450` | `const char *url_fragment(const char *url);` |
| `utf8_clen` | function | `gui/bui_shared.h:176` | `size_t utf8_clen(const char *s, size_t n);` |
| `video_at_point` | function | `gui/bui_shared.h:436` | `const char *video_at_point(browser_window *w, double px, double py, const char **host_out);` |
| `video_play` | function | `gui/bui_shared.h:337` | `int video_play(browser_window *w, const char *m3u8_url);` |
| `video_position_s` | function | `gui/bui_shared.h:339` | `double video_position_s(const browser_window *w);` |
| `video_read_frame` | function | `gui/bui_shared.h:336` | `int video_read_frame(browser_window *w);` |
| `video_seek_to` | function | `gui/bui_shared.h:338` | `void video_seek_to(browser_window *w, double t);` |
| `video_stop` | function | `gui/bui_shared.h:335` | `void video_stop(browser_window *w);` |
| `video_toggle_pause` | function | `gui/bui_shared.h:340` | `void video_toggle_pause(browser_window *w);` |
| `win_background_ticks` | function | `gui/bui_shared.h:468` | `int win_background_ticks(browser_window *w, uint64_t now);` |
| `win_drain` | function | `gui/bui_shared.h:469` | `void win_drain(browser_window *w);` |
| `win_enqueue` | function | `gui/bui_shared.h:466` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len);` |
| `wm_base_listener` | variable | `gui/bui_shared.h:501` | `extern const struct xdg_wm_base_listener wm_base_listener;` |
| `ws_apply_ops` | function | `gui/bui_shared.h:461` | `void ws_apply_ops(browser_window *w, const tab_page *page);` |
| `xdg_surface_listener` | variable | `gui/bui_shared.h:502` | `extern const struct xdg_surface_listener xdg_surface_listener;` |
| `H2R` | macro | `gui/bui_stack.c:673` | `#define H2R(p,q,t)` |
| `_GNU_SOURCE` | macro | `gui/bui_stack.c:6` | `#define _GNU_SOURCE` |
| `box` | function | `gui/bui_stack.c:1302` | `* content belongs to that box (painted by its own positioned entry). */     if (sub == NULL)` |
| `box_forms_stacking_context` | function | `gui/bui_stack.c:116` | `int box_forms_stacking_context(const pv_box_def *def)` |
| `box_transform_matrix` | function | `gui/bui_stack.c:167` | `static int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,               ...` |
| `box_within` | function | `gui/bui_stack.c:1075` | `int box_within(const rd_doc *doc, int box, int root)` |
| `bui_blend_operator` | function | `gui/bui_stack.c:295` | `static cairo_operator_t bui_blend_operator(int mix_blend)` |
| `bui_build_mask` | function | `gui/bui_stack.c:436` | `static cairo_surface_t *bui_build_mask(const pv_box_def *def, const rc_box *bx_in,               ...` |
| `bui_gaussian_blur_surface` | function | `gui/bui_stack.c:321` | `static void bui_gaussian_blur_surface(cairo_surface_t *surf, double sigma)` |
| `bui_mask_ref_rect` | function | `gui/bui_stack.c:420` | `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` |
| `bui_paint_backdrop_blur` | function | `gui/bui_stack.c:364` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,                                 ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:552` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,            ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:994` | `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,              ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:1446` | `bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin,   ...` |
| `bui_skew_tan` | function | `gui/bui_stack.c:160` | `static double bui_skew_tan(int deg)` |
| `compositing` | function | `gui/bui_stack.c:1010` | `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...` |
| `fill` | function | `gui/bui_stack.c:906` | `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...` |
| `fragment` | function | `gui/bui_stack.c:61` | `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using  * blk->block_id alo...` |
| `limits` | function | `gui/bui_stack.c:807` | `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box  * grouped this w...` |
| `made` | function | `gui/bui_stack.c:617` | `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...` |
| `ov_box_bounds` | function | `gui/bui_stack.c:19` | `static int ov_box_bounds(const rc_layout *L, int bid, rc_box *out)` |
| `ov_content_rect` | function | `gui/bui_stack.c:45` | `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,                             do...` |
| `paint_box_and_direct_rows` | function | `gui/bui_stack.c:917` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,               ...` |
| `paint_box_decoration_grouped` | function | `gui/bui_stack.c:876` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,                                ...` |
| `paint_nested_children` | function | `gui/bui_stack.c:1423` | `void paint_nested_children(cairo_t *cr, browser_window *w,                                    con...` |
| `paint_oof_sub` | function | `gui/bui_stack.c:1086` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,                        ...` |
| `paint_owned_negz` | function | `gui/bui_stack.c:1407` | `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,                 ...` |
| `paint_positioned_one` | function | `gui/bui_stack.c:1153` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,                    ...` |
| `pinned_dy` | function | `gui/bui_stack.c:1056` | `static double pinned_dy(const browser_window *w, int box_index)` |
| `pinned_dy_at` | function | `gui/bui_stack.c:1051` | `double pinned_dy_at(const browser_window *w, int box_index, double pin)` |
| `rows` | function | `gui/bui_stack.c:60` | `* RC_IMAGE rows (see its declaration);` |
| `sub_defer_root` | function | `gui/bui_stack.c:1063` | `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` |
| `the` | function | `gui/bui_stack.c:721` | `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...` |
| `_GNU_SOURCE` | macro | `gui/bui_tabs.c:6` | `#define _GNU_SOURCE` |
| `apply_settings` | function | `gui/bui_tabs.c:27` | `static void apply_settings(browser_window *w, const stp_changes *c)` |
| `arrives` | function | `gui/bui_tabs.c:120` | `* on screen until the result arrives (deliver_fetch_result renders it). about:blank  * and local ...` |
| `chrome_hot_at` | function | `gui/bui_tabs.c:730` | `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` |
| `chrome_of` | function | `gui/bui_tabs.c:503` | `chl_layout chrome_of(const browser_window *w)` |
| `content_geometry` | function | `gui/bui_tabs.c:572` | `void content_geometry(const browser_window *w, double *top, double *height)` |
| `content_margin_x` | function | `gui/bui_tabs.c:606` | `double content_margin_x(const browser_window *w)` |
| `content_margins_x` | function | `gui/bui_tabs.c:617` | `static double content_margins_x(const browser_window *w)` |
| `content_width` | function | `gui/bui_tabs.c:622` | `double content_width(const browser_window *w)` |
| `draw_scrollbar` | function | `gui/bui_tabs.c:691` | `void draw_scrollbar(cairo_t *cr, const browser_window *w)` |
| `forget_history` | function | `gui/bui_tabs.c:19` | `static void forget_history(browser_window *w)` |
| `free_live_page` | function | `gui/bui_tabs.c:332` | `static void free_live_page(browser_window *w)` |
| `hot_actionable` | function | `gui/bui_tabs.c:742` | `int hot_actionable(const browser_window *w, ui_hot hot)` |
| `html_center_offset` | function | `gui/bui_tabs.c:632` | `double html_center_offset(const browser_window *w)` |
| `load_settings_page` | function | `gui/bui_tabs.c:73` | `static void load_settings_page(browser_window *w, const char *query, double keep_scroll)` |
| `menu_layout_of` | function | `gui/bui_tabs.c:754` | `am_layout menu_layout_of(const browser_window *w)` |
| `page_side` | function | `gui/bui_tabs.c:602` | `static double page_side(const browser_window *w, int side)` |
| `resolve` | function | `gui/bui_tabs.c:244` | `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...` |
| `scrollbar_drag_to` | function | `gui/bui_tabs.c:674` | `void scrollbar_drag_to(browser_window *w)` |
| `scrollbar_metrics` | function | `gui/bui_tabs.c:646` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,                 ...` |
| `settings_state_of` | function | `gui/bui_tabs.c:49` | `static void settings_state_of(const browser_window *w, stp_state *st)` |
| `strcmp` | function | `gui/bui_tabs.c:207` | `&& strcmp(auth_host_buf, w->auth_host) != 0)` |
| `tab_ctx_release` | function | `gui/bui_tabs.c:343` | `void tab_ctx_release(tab_ctx *c)` |
| `tab_move` | function | `gui/bui_tabs.c:514` | `void tab_move(browser_window *w, int from, int to)` |
| `tab_restore` | function | `gui/bui_tabs.c:308` | `void tab_restore(browser_window *w)` |
| `tab_save` | function | `gui/bui_tabs.c:281` | `void tab_save(browser_window *w)` |
| `tab_show_ready` | function | `gui/bui_tabs.c:372` | `static void tab_show_ready(browser_window *w)` |
| `tab_switch` | function | `gui/bui_tabs.c:381` | `void tab_switch(browser_window *w, int idx)` |
| `tab_title` | function | `gui/bui_tabs.c:541` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` |
| `tabbar_top` | function | `gui/bui_tabs.c:561` | `static double tabbar_top(const browser_window *w)` |
| `toolbar_top` | function | `gui/bui_tabs.c:568` | `double toolbar_top(const browser_window *w)` |
| `uitab_close` | function | `gui/bui_tabs.c:447` | `void uitab_close(browser_window *w, int idx)` |
| `HarfBuzz` | function | `gui/bui_text.c:178` | `* descriptor via HarfBuzz (text_shape);` |
| `_GNU_SOURCE` | macro | `gui/bui_text.c:6` | `#define _GNU_SOURCE` |
| `area` | function | `gui/bui_text.c:388` | `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding  * and border...` |
| `atoms_extend_line` | function | `gui/bui_text.c:465` | `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,                        ...` |
| `block_margins` | function | `gui/bui_text.c:353` | `void block_margins(const ui_theme *th, const rd_block *b,                           double cb_w, ...` |
| `block_style` | function | `gui/bui_text.c:325` | `void block_style(const ui_theme *th, const rd_block *b,                         double *size, int...` |
| `content_font` | function | `gui/bui_text.c:211` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family,                    ...` |
| `content_font_ex` | function | `gui/bui_text.c:189` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,                 ...` |
| `draw_slice` | function | `gui/bui_text.c:260` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` |
| `family_face` | function | `gui/bui_text.c:167` | `static const char *family_face(int family)` |
| `flow_emit_frag` | function | `gui/bui_text.c:612` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,                         ...` |
| `flow_smallcaps_word` | function | `gui/bui_text.c:677` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,                               ...` |
| `flush_line` | function | `gui/bui_text.c:507` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `frag_styled` | function | `gui/bui_text.c:273` | `int frag_styled(const rc_frag *f)` |
| `leave_inline_box` | function | `gui/bui_text.c:443` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)` |
| `line_limit` | function | `gui/bui_text.c:99` | `double line_limit(const rc_state *s, double content_w)` |
| `open_line` | function | `gui/bui_text.c:593` | `void open_line(rc_layout *L, rc_state *s)` |
| `open_line_height` | function | `gui/bui_text.c:578` | `double open_line_height(const rc_state *s, const ui_theme *th)` |
| `rc_add_box` | function | `gui/bui_text.c:127` | `rc_box *rc_add_box(rc_layout *L)` |
| `rc_add_frag` | function | `gui/bui_text.c:140` | `rc_frag *rc_add_frag(rc_layout *L)` |
| `rc_add_row` | function | `gui/bui_text.c:155` | `rc_row *rc_add_row(rc_layout *L)` |
| `rc_float_bottom` | function | `gui/bui_text.c:12` | `static double rc_float_bottom(const rc_state *s)` |
| `rc_float_clear` | function | `gui/bui_text.c:21` | `void rc_float_clear(rc_state *s)` |
| `rc_float_fit_line` | function | `gui/bui_text.c:80` | `static void rc_float_fit_line(rc_state *s, double line_h)` |
| `rc_float_refresh` | function | `gui/bui_text.c:34` | `static void rc_float_refresh(rc_state *s, double line_h)` |
| `rc_free` | function | `gui/bui_text.c:107` | `void rc_free(rc_layout *L)` |
| `set_rgb_alpha` | function | `gui/bui_text.c:218` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` |
| `sites` | function | `gui/bui_text.c:202` | `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */     if (wfh != 0u ...` |
| `styled_advance` | function | `gui/bui_text.c:280` | `double styled_advance(cairo_t *cr, const rc_frag *f)` |
| `styled_draw` | function | `gui/bui_text.c:302` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` |
| `utf8_clen` | function | `gui/bui_text.c:227` | `size_t utf8_clen(const char *s, size_t n)` |
| `rgb_from_packed` | function | `gui/bui_theme.c:198` | `ui_rgb rgb_from_packed(int packed)` |
| `set_rgb` | function | `gui/bui_theme.c:203` | `void set_rgb(cairo_t *cr, ui_rgb c)` |
| `ui_theme_dark` | function | `gui/bui_theme.c:91` | `ui_theme ui_theme_dark(void)` |
| `ui_theme_default` | function | `gui/bui_theme.c:15` | `ui_theme ui_theme_default(void)` |
| `ui_theme_for` | function | `gui/bui_theme.c:189` | `ui_theme ui_theme_for(int mode)` |
| `ui_theme_sepia` | function | `gui/bui_theme.c:137` | `ui_theme ui_theme_sepia(void)` |
| `AA_QUEUE_MAX` | macro | `gui/bui_window.h:175` | `#define AA_QUEUE_MAX` |
| `FREEDOM_BUI_WINDOW_H` | macro | `gui/bui_window.h:7` | `#define FREEDOM_BUI_WINDOW_H` |
| `HIST_STEP_DEPTH_MAX` | macro | `gui/bui_window.h:848` | `#define HIST_STEP_DEPTH_MAX` |
| `JS_NAV_MAX` | macro | `gui/bui_window.h:846` | `#define JS_NAV_MAX` |
| `OMNI_MAX_SUGG` | macro | `gui/bui_window.h:141` | `#define OMNI_MAX_SUGG` |
| `UI_BTN_LEFT` | macro | `gui/bui_window.h:120` | `#define UI_BTN_LEFT` |
| `UI_BTN_MIDDLE` | macro | `gui/bui_window.h:121` | `#define UI_BTN_MIDDLE` |
| `UI_BUTTON_HPAD` | macro | `gui/bui_window.h:158` | `#define UI_BUTTON_HPAD` |
| `UI_CONTROL_FONT` | macro | `gui/bui_window.h:150` | `#define UI_CONTROL_FONT` |
| `UI_CURSOR_SIZE` | macro | `gui/bui_window.h:139` | `#define UI_CURSOR_SIZE` |
| `UI_FORM_FIELDS_MAX` | macro | `gui/bui_window.h:159` | `#define UI_FORM_FIELDS_MAX` |
| `UI_HOT_NONE` | macro | `gui/bui_window.h:182` | `#define UI_HOT_NONE` |
| `UI_HOT_PART` | macro | `gui/bui_window.h:183` | `#define UI_HOT_PART(h)` |
| `UI_HOT_TAB` | macro | `gui/bui_window.h:184` | `#define UI_HOT_TAB(h)` |
| `UI_IMAGE_MAX_BODY` | macro | `gui/bui_window.h:197` | `#define UI_IMAGE_MAX_BODY` |
| `UI_INPUT_MEASURE_W` | macro | `gui/bui_window.h:156` | `#define UI_INPUT_MEASURE_W` |
| `UI_INPUT_PAD` | macro | `gui/bui_window.h:147` | `#define UI_INPUT_PAD` |
| `UI_INPUT_WIDTH` | macro | `gui/bui_window.h:157` | `#define UI_INPUT_WIDTH` |
| `UI_LIST_INDENT` | macro | `gui/bui_window.h:125` | `#define UI_LIST_INDENT` |
| `UI_MARGIN` | macro | `gui/bui_window.h:119` | `#define UI_MARGIN` |
| `UI_MAX_TABS` | macro | `gui/bui_window.h:241` | `#define UI_MAX_TABS` |
| `UI_OMNI_ROW_H` | macro | `gui/bui_window.h:142` | `#define UI_OMNI_ROW_H` |
| `UI_OVERLINE_OFFSET` | macro | `gui/bui_window.h:167` | `#define UI_OVERLINE_OFFSET` |
| `UI_READER_COLUMN_W` | macro | `gui/bui_window.h:737` | `#define UI_READER_COLUMN_W` |
| `UI_RESIZE_MARGIN` | macro | `gui/bui_window.h:136` | `#define UI_RESIZE_MARGIN` |
| `UI_SCROLLBAR_MIN` | macro | `gui/bui_window.h:131` | `#define UI_SCROLLBAR_MIN` |
| `UI_SCROLLBAR_PAD` | macro | `gui/bui_window.h:132` | `#define UI_SCROLLBAR_PAD` |
| `UI_SCROLLBAR_W` | macro | `gui/bui_window.h:130` | `#define UI_SCROLLBAR_W` |
| `UI_SLICE_MAX` | macro | `gui/bui_window.h:171` | `#define UI_SLICE_MAX` |
| `UI_STRIKE_OFFSET` | macro | `gui/bui_window.h:166` | `#define UI_STRIKE_OFFSET` |
| `UI_TOAST_PAD` | macro | `gui/bui_window.h:140` | `#define UI_TOAST_PAD` |
| `UI_TOOLBAR_H` | macro | `gui/bui_window.h:118` | `#define UI_TOOLBAR_H` |
| `UI_TWO_PI` | macro | `gui/bui_window.h:143` | `#define UI_TWO_PI` |
| `UI_UNDERLINE_OFFSET` | macro | `gui/bui_window.h:164` | `#define UI_UNDERLINE_OFFSET` |
| `UI_UNDERLINE_THICK` | macro | `gui/bui_window.h:165` | `#define UI_UNDERLINE_THICK` |
| `addr` | type_alias | `gui/bui_window.h:715` | `typedef struct fip_hit { uintptr_t addr;` |
| `allowlisted` | type_alias | `gui/bui_window.h:791` | `typedef struct fetch_prep { int allowlisted;` |
| `browser_window` | struct | `gui/bui_window.h:320` | `` |
| `bs` | type_alias | `gui/bui_window.h:296` | `typedef struct tab_ctx { browser_state bs;` |
| `delay` | function | `gui/bui_window.h:453` | `* timer delay (tab_page.next_timer_ms);` |
| `fetch_job` | struct | `gui/bui_window.h:802` | `` |
| `fetch_prep` | struct | `gui/bui_window.h:791` | `` |
| `fields` | function | `gui/bui_window.h:245` | `* fields (so the 200+ render/event call sites stay unchanged);` |
| `fip_hit` | struct | `gui/bui_window.h:716` | `` |
| `freebug_window` | type_alias | `gui/bui_window.h:725` | `typedef struct freebug_window freebug_window;` |
| `gui_load` | struct | `gui/bui_window.h:800` | `` |
| `gui_load` | struct | `gui/bui_window.h:851` | `` |
| `gui_net_ctx` | struct | `gui/bui_window.h:780` | `` |
| `gui_sub_prep` | struct | `gui/bui_window.h:769` | `` |
| `l` | type_alias | `gui/bui_window.h:851` | `typedef struct gui_load { pgl_load l;` |
| `landed` | function | `gui/bui_window.h:436` | `* yet when the document landed (spec/anchor.md);` |
| `ln` | type_alias | `gui/bui_window.h:768` | `typedef struct gui_sub_prep { ln_result ln;` |
| `main` | function | `gui/bui_window.h:626` | `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...` |

Next: [SYMBOLS_p4.md](SYMBOLS_p4.md)
