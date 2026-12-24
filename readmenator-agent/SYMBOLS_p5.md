# Symbols (page 5 of 36)
Previous: [SYMBOLS_p4.md](SYMBOLS_p4.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `ext_panel_motion` | function | `gui/bui_shared.h:912` | `int ext_panel_motion(browser_window *w, double px, double py);` |
| `ext_panel_open` | function | `gui/bui_shared.h:899` | `void ext_panel_open(browser_window *w, int action);` |
| `ext_panel_owns` | function | `gui/bui_shared.h:901` | `int ext_panel_owns(const browser_window *w, uint32_t uid);` |
| `ext_panel_paint` | function | `gui/bui_shared.h:906` | `void ext_panel_paint(cairo_t *cr, browser_window *w);` |
| `ext_panel_press` | function | `gui/bui_shared.h:905` | `int ext_panel_press(browser_window *w, double px, double py);` |
| `ext_panel_release` | function | `gui/bui_shared.h:911` | `int ext_panel_release(browser_window *w, double px, double py);` |
| `ext_panel_select` | function | `gui/bui_shared.h:1076` | `void ext_panel_select(browser_window *w, dom_node_id node, int option);` |
| `ext_panel_step` | function | `gui/bui_shared.h:904` | `void ext_panel_step(browser_window *w);` |
| `ext_panel_timeout` | function | `gui/bui_shared.h:903` | `int ext_panel_timeout(const browser_window *w, uint64_t now);` |
| `ext_panel_uid` | function | `gui/bui_shared.h:883` | `uint32_t ext_panel_uid(const browser_window *w, size_t ext);` |
| `ext_panel_wheel` | function | `gui/bui_shared.h:913` | `int ext_panel_wheel(browser_window *w, double px, double py, double delta);` |
| `ext_reload` | function | `gui/bui_shared.h:874` | `int ext_reload(browser_window *w);` |
| `ext_req` | struct | `gui/bui_shared.h:183` | `` |
| `ext_request_done` | function | `gui/bui_shared.h:195` | `void ext_request_done(ext_req *q, int status);` |
| `ext_request_file` | function | `gui/bui_shared.h:224` | `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const char **mime);` |
| `ext_request_headers` | function | `gui/bui_shared.h:214` | `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);` |
| `ext_route_page` | function | `gui/bui_shared.h:878` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...` |
| `ext_storage_flush` | function | `gui/bui_shared.h:877` | `int ext_storage_flush(browser_window *w, uint64_t now, int force);` |
| `ext_tabs_sync` | function | `gui/bui_shared.h:881` | `void ext_tabs_sync(browser_window *w);` |
| `ext_window_gone` | function | `gui/bui_shared.h:944` | `void ext_window_gone(browser_window *w, uint32_t uid);` |
| `fb_buffer_listener` | variable | `gui/bui_shared.h:15` | `extern const struct wl_buffer_listener fb_buffer_listener;` |
| `fetch_job_free` | function | `gui/bui_shared.h:228` | `void fetch_job_free(fetch_job *j);` |
| `fetch_launch` | function | `gui/bui_shared.h:230` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg, int allowlisted, int is_post, const void...` |
| `field_chars_width` | function | `gui/bui_shared.h:594` | `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `field_cut` | function | `gui/bui_shared.h:128` | `void field_cut(browser_window *w);` |
| `field_focus` | function | `gui/bui_shared.h:1095` | `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);` |
| `field_focused` | function | `gui/bui_shared.h:124` | `ui_input_state *field_focused(const browser_window *w);` |
| `field_key` | function | `gui/bui_shared.h:130` | `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `field_motion` | function | `gui/bui_shared.h:132` | `int field_motion(browser_window *w, double x, double y);` |
| `field_paint` | function | `gui/bui_shared.h:125` | `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face, field_box f);` |
| `field_paste` | function | `gui/bui_shared.h:126` | `int field_paste(browser_window *w, const char *text, size_t len);` |
| `field_press` | function | `gui/bui_shared.h:131` | `void field_press(browser_window *w, double x, double y, int shift);` |
| `field_release` | function | `gui/bui_shared.h:133` | `void field_release(browser_window *w);` |
| `field_select_all` | function | `gui/bui_shared.h:129` | `void field_select_all(browser_window *w);` |
| `field_selected` | function | `gui/bui_shared.h:127` | `char *field_selected(const browser_window *w);` |
| `field_state_free` | function | `gui/bui_shared.h:122` | `void field_state_free(ui_input_state *st);` |
| `field_states_free` | function | `gui/bui_shared.h:123` | `void field_states_free(ui_input_state *st, size_t n);` |
| `field_text_height` | function | `gui/bui_shared.h:595` | `double field_text_height(const rd_block *b, double line_h);` |
| `field_wheel` | function | `gui/bui_shared.h:134` | `int field_wheel(browser_window *w, double x, double y, double dy);` |
| `files_forget` | function | `gui/bui_shared.h:1031` | `void files_forget(ui_input_state *st);` |
| `files_form_multipart` | function | `gui/bui_shared.h:1035` | `int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len);` |
| `files_from_page` | function | `gui/bui_shared.h:1034` | `void files_from_page(browser_window *w, uint32_t uid, const tab_page *page);` |
| `files_move` | function | `gui/bui_shared.h:1032` | `void files_move(ui_input_state *to, ui_input_state *from);` |
| `files_paint` | function | `gui/bui_shared.h:1037` | `void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double width, double...` |
| `files_press` | function | `gui/bui_shared.h:1033` | `void files_press(browser_window *w, const rd_block *b);` |
| `files_width` | function | `gui/bui_shared.h:1036` | `double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail);` |
| `fill_canvas_slot` | function | `gui/bui_shared.h:236` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot);` |
| `fill_frame_slot` | function | `gui/bui_shared.h:822` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx);` |
| `find_bg_image` | function | `gui/bui_shared.h:99` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url);` |
| `find_image` | function | `gui/bui_shared.h:97` | `const ui_image *find_image(const browser_window *w, const char *href);` |
| `find_input_state` | function | `gui/bui_shared.h:117` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk);` |
| `fip_clear_hits` | function | `gui/bui_shared.h:654` | `void fip_clear_hits(browser_window *w);` |
| `fip_click` | function | `gui/bui_shared.h:1024` | `int fip_click(browser_window *w, double x, double y);` |
| `fip_close_bar` | function | `gui/bui_shared.h:1023` | `void fip_close_bar(browser_window *w);` |
| `fip_open_bar` | function | `gui/bui_shared.h:1022` | `void fip_open_bar(browser_window *w);` |
| `fip_reveal` | function | `gui/bui_shared.h:656` | `void fip_reveal(browser_window *w, double content_h);` |
| `fip_sync` | function | `gui/bui_shared.h:655` | `void fip_sync(browser_window *w, const rc_layout *L);` |
| `fit_container` | function | `gui/bui_shared.h:464` | `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth);` |
| `flex_container_of` | function | `gui/bui_shared.h:571` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box);` |
| `flex_item_basis` | function | `gui/bui_shared.h:417` | `double flex_item_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `flex_item_min_main` | function | `gui/bui_shared.h:446` | `double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `float_content_w` | function | `gui/bui_shared.h:515` | `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);` |
| `float_declared_w` | function | `gui/bui_shared.h:514` | `double float_declared_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);` |
| `float_founder_box` | function | `gui/bui_shared.h:508` | `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key);` |
| `float_founder_edges` | function | `gui/bui_shared.h:513` | `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w);` |
| `float_gap_end` | function | `gui/bui_shared.h:523` | `size_t float_gap_end(const rd_doc *doc, size_t k);` |
| `float_group_pref_w` | function | `gui/bui_shared.h:512` | `double float_group_pref_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t g0...` |
| `float_in_pulled_column` | function | `gui/bui_shared.h:505` | `int float_in_pulled_column(const rd_block *bk, int founder_key);` |
| `float_item_stop` | function | `gui/bui_shared.h:506` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop);` |
| `float_place_whole` | function | `gui/bui_shared.h:544` | `size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `flow_emit_frag` | function | `gui/bui_shared.h:346` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *text, size_t len, double width...` |
| `flow_fade` | struct | `gui/bui_shared.h:752` | `` |
| `flow_group_close` | function | `gui/bui_shared.h:762` | `void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f);` |
| `flow_group_open` | function | `gui/bui_shared.h:759` | `int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f);` |
| `flow_group_open_self` | function | `gui/bui_shared.h:760` | `int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f);` |
| `flow_matrix` | function | `gui/bui_shared.h:736` | `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...` |
| `flow_nested_block` | function | `gui/bui_shared.h:376` | `void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_root_open` | function | `gui/bui_shared.h:761` | `int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f);` |
| `flow_row_close` | function | `gui/bui_shared.h:764` | `void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f);` |
| `flow_row_open` | function | `gui/bui_shared.h:763` | `int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, flow_fade *f);` |
| `flow_smallcaps_word` | function | `gui/bui_shared.h:351` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *w, size_t...` |
| `flow_span_shown` | function | `gui/bui_shared.h:743` | `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...` |
| `flow_text_block` | function | `gui/bui_shared.h:373` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_unproject` | function | `gui/bui_shared.h:738` | `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double...` |
| `flush_line` | function | `gui/bui_shared.h:343` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `focus_follow_page` | function | `gui/bui_shared.h:950` | `void focus_follow_page(browser_window *w, dom_node_id node);` |
| `fonts_drop` | function | `gui/bui_shared.h:256` | `void fonts_drop(pgl_fonts *f);` |
| `fonts_sync` | function | `gui/bui_shared.h:257` | `void fonts_sync(browser_window *w);` |
| `form_fields` | function | `gui/bui_shared.h:1040` | `size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from);` |
| `frag_hold_check` | function | `gui/bui_shared.h:852` | `void frag_hold_check(browser_window *w);` |
| `frag_matrix` | function | `gui/bui_shared.h:740` | `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double...` |
| `frag_styled` | function | `gui/bui_shared.h:333` | `int frag_styled(const rc_frag *f);` |
| `frame_capture_move` | function | `gui/bui_shared.h:845` | `int frame_capture_move(browser_window *w, double px, double py);` |
| `frame_capture_release` | function | `gui/bui_shared.h:847` | `int frame_capture_release(browser_window *w, double px, double py);` |
| `frame_hover` | function | `gui/bui_shared.h:846` | `void frame_hover(browser_window *w, double px, double py);` |
| `frame_press` | function | `gui/bui_shared.h:844` | `int frame_press(browser_window *w, double px, double py);` |
| `frame_view_size` | function | `gui/bui_shared.h:827` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);` |
| `frames_after_input` | function | `gui/bui_shared.h:843` | `void frames_after_input(browser_window *w);` |
| `frames_drain` | function | `gui/bui_shared.h:860` | `void frames_drain(browser_window *w);` |
| `free_bg_images` | function | `gui/bui_shared.h:98` | `void free_bg_images(browser_window *w);` |
| `free_images` | function | `gui/bui_shared.h:96` | `void free_images(browser_window *w);` |
| `freebug_copy_console` | function | `gui/bui_shared.h:1012` | `void freebug_copy_console(browser_window *w);` |
| `freebug_destroy` | function | `gui/bui_shared.h:993` | `void freebug_destroy(browser_window *w);` |
| `freebug_handle_key` | function | `gui/bui_shared.h:997` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `freebug_is_open` | function | `gui/bui_shared.h:995` | `int freebug_is_open(const browser_window *w);` |
| `freebug_owns_surface` | function | `gui/bui_shared.h:994` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);` |
| `freebug_panes_invalidate` | function | `gui/bui_shared.h:996` | `void freebug_panes_invalidate(browser_window *w);` |
| `freebug_pointer_axis` | function | `gui/bui_shared.h:1002` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);` |
| `freebug_pointer_button` | function | `gui/bui_shared.h:999` | `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);` |
| `freebug_pointer_motion` | function | `gui/bui_shared.h:1001` | `void freebug_pointer_motion(browser_window *w);` |
| `freebug_redraw` | function | `gui/bui_shared.h:990` | `void freebug_redraw(browser_window *w);` |
| `freebug_show` | function | `gui/bui_shared.h:991` | `void freebug_show(browser_window *w);` |
| `freebug_toggle` | function | `gui/bui_shared.h:992` | `void freebug_toggle(browser_window *w);` |
| `freedom_write_dir` | function | `gui/bui_shared.h:23` | `int freedom_write_dir(char *out, size_t cap);` |
| `g_net_closed` | variable | `gui/bui_shared.h:156` | `extern int g_net_closed;` |
| `g_operator_insecure` | variable | `gui/bui_shared.h:154` | `extern int g_operator_insecure;` |
| `geom_from_layout` | function | `gui/bui_shared.h:803` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w...` |
| `go_omnibox` | function | `gui/bui_shared.h:1005` | `void go_omnibox(browser_window *w);` |
| `grid_cell` | struct | `gui/bui_shared.h:431` | `` |
| `grid_flow_columns` | function | `gui/bui_shared.h:435` | `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n);` |
| `grid_intrinsic_w` | function | `gui/bui_shared.h:443` | `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `grid_item_cell` | function | `gui/bui_shared.h:432` | `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out);` |
| `grid_solve_columns` | function | `gui/bui_shared.h:438` | `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const...` |
| `grow_container` | function | `gui/bui_shared.h:459` | `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth);` |
| `grow_record` | function | `gui/bui_shared.h:456` | `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items);` |
| `gui_async_fetch` | function | `gui/bui_shared.h:169` | `int gui_async_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_ext_fetch` | function | `gui/bui_shared.h:159` | `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *method, const char...` |
| `gui_image_fetch` | function | `gui/bui_shared.h:173` | `int gui_image_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch_bg` | function | `gui/bui_shared.h:177` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_load_free` | function | `gui/bui_shared.h:919` | `void gui_load_free(gui_load *g);` |
| `gui_net_ctx_free` | function | `gui/bui_shared.h:166` | `void gui_net_ctx_free(void *p);` |
| `gui_net_ctx_new` | function | `gui/bui_shared.h:167` | `gui_net_ctx *gui_net_ctx_new(browser_window *w);` |
| `gui_net_ctx_retire` | function | `gui/bui_shared.h:168` | `void gui_net_ctx_retire(gui_net_ctx *c);` |
| `gui_prof_log` | function | `gui/bui_shared.h:811` | `void gui_prof_log(const char *what, double ms);` |
| `gui_prof_now_ms` | function | `gui/bui_shared.h:810` | `double gui_prof_now_ms(void);` |
| `gui_seed_extensions` | function | `gui/bui_shared.h:247` | `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup);` |
| `gui_subresource_fetch` | function | `gui/bui_shared.h:162` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_viewport_h` | function | `gui/bui_shared.h:254` | `int gui_viewport_h(const browser_window *w);` |
| `gui_viewport_w` | function | `gui/bui_shared.h:253` | `int gui_viewport_w(const browser_window *w);` |
| `gui_ws_emit` | function | `gui/bui_shared.h:859` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);` |
| `held` | function | `gui/bui_shared.h:1020` | `* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id...` |
| `history_step` | function | `gui/bui_shared.h:863` | `void history_step(browser_window *w, int steps);` |
| `hit_layout` | function | `gui/bui_shared.h:831` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int...` |
| `hit_layout_done` | function | `gui/bui_shared.h:833` | `void hit_layout_done(rc_layout *own, int owned);` |
| `hit_scroll` | function | `gui/bui_shared.h:834` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);` |
| `holds` | function | `gui/bui_shared.h:549` | `* beside what the line already holds (CSS 2.1 9.5.1). 0 with nothing changed when it does not. */ int...` |
| `host_from_url` | function | `gui/bui_shared.h:93` | `int host_from_url(const char *url, char *out, size_t outsz);` |
| `host_list_edit` | function | `gui/bui_shared.h:26` | `int host_list_edit(browser_window *w, int sel, const char *host, int add);` |
| `hot_actionable` | function | `gui/bui_shared.h:296` | `int hot_actionable(const browser_window *w, ui_hot hot);` |
| `html_center_offset` | function | `gui/bui_shared.h:287` | `double html_center_offset(const browser_window *w);` |
| `http_cache_enable` | function | `gui/bui_shared.h:27` | `void http_cache_enable(browser_window *w, int on);` |
| `icon_atom_box` | function | `gui/bui_shared.h:465` | `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate);` |
| `identity_commit` | function | `gui/bui_shared.h:267` | `void identity_commit(browser_window *w);` |
| `identity_load` | function | `gui/bui_shared.h:268` | `void identity_load(browser_window *w);` |
| `image_alt_flows` | function | `gui/bui_shared.h:112` | `int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w);` |
| `image_ask` | function | `gui/bui_shared.h:237` | `void image_ask(browser_window *w, const char *href, int *state);` |
| `image_at_point` | function | `gui/bui_shared.h:1093` | `const rd_block *image_at_point(browser_window *w, double px, double py);` |
| `image_display_size` | function | `gui/bui_shared.h:109` | `int image_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `image_is_alt_text` | function | `gui/bui_shared.h:111` | `int image_is_alt_text(const rd_block *blk);` |
| `image_min_width` | function | `gui/bui_shared.h:108` | `double image_min_width(const rd_doc *doc, const rd_block *blk);` |
| `image_row_rect` | function | `gui/bui_shared.h:610` | `int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, int...` |
| `images_land` | function | `gui/bui_shared.h:825` | `void images_land(browser_window *w);` |
| `img_css_h` | function | `gui/bui_shared.h:141` | `uint32_t img_css_h(const tab_image *img);` |
| `img_css_w` | function | `gui/bui_shared.h:140` | `uint32_t img_css_w(const tab_image *img);` |
| `init_net_config` | function | `gui/bui_shared.h:90` | `void init_net_config(browser_window *w);` |
| `input_at_point` | function | `gui/bui_shared.h:960` | `const rd_block *input_at_point(browser_window *w, double px, double py);` |
| `input_box_width` | function | `gui/bui_shared.h:592` | `double input_box_width(double content_w);` |
| `input_field_width` | function | `gui/bui_shared.h:593` | `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b, double content_w);` |
| `input_in_layout` | function | `gui/bui_shared.h:957` | `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...` |
| `input_is_editable` | function | `gui/bui_shared.h:95` | `int input_is_editable(int input_type);` |
| `input_post` | function | `gui/bui_shared.h:952` | `void input_post(browser_window *w, iq_item *it);` |
| `input_pump` | function | `gui/bui_shared.h:951` | `void input_pump(browser_window *w);` |
| `is_canvas_href` | function | `gui/bui_shared.h:235` | `int is_canvas_href(const char *href);` |
| `is_frame_href` | function | `gui/bui_shared.h:234` | `int is_frame_href(const char *href);` |
| `is_https_url` | function | `gui/bui_shared.h:91` | `int is_https_url(const char *s);` |
| `is_overlay_http_url` | function | `gui/bui_shared.h:92` | `int is_overlay_http_url(const char *s);` |
| `iscroll_apply` | function | `gui/bui_shared.h:699` | `int iscroll_apply(const browser_window *w, rc_layout *L, int fresh);` |
| `iscroll_by` | function | `gui/bui_shared.h:709` | `int iscroll_by(browser_window *w, double px, double py, double delta, int animate);` |
| `iscroll_container` | function | `gui/bui_shared.h:693` | `int iscroll_container(const pv_box_def *d);` |
| `iscroll_drag_to` | function | `gui/bui_shared.h:725` | `void iscroll_drag_to(browser_window *w);` |
| `iscroll_misses` | function | `gui/bui_shared.h:696` | `int iscroll_misses(const rc_view *v, double y);` |
| `iscroll_move` | function | `gui/bui_shared.h:711` | `int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta);` |
| `iscroll_out_of_view` | function | `gui/bui_shared.h:695` | `int iscroll_out_of_view(const rc_view *v, double top, double h);` |
| `iscroll_page` | function | `gui/bui_shared.h:714` | `void iscroll_page(browser_window *w);` |
| `iscroll_paint_thumb` | function | `gui/bui_shared.h:726` | `void iscroll_paint_thumb(cairo_t *cr, browser_window *w);` |
| `iscroll_press` | function | `gui/bui_shared.h:724` | `int iscroll_press(browser_window *w);` |
| `iscroll_request` | function | `gui/bui_shared.h:718` | `void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n);` |
| `iscroll_reveal` | function | `gui/bui_shared.h:721` | `int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h, double *top, double...` |
| `iscroll_settle` | function | `gui/bui_shared.h:716` | `void iscroll_settle(browser_window *w, const rc_layout *L);` |
| `iscroll_step` | function | `gui/bui_shared.h:712` | `void iscroll_step(browser_window *w);` |
| `iscroll_views` | function | `gui/bui_shared.h:701` | `void iscroll_views(const browser_window *w, rc_layout *L);` |
| `item_at_level` | function | `gui/bui_shared.h:468` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `item_child_cont` | function | `gui/bui_shared.h:472` | `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid);` |
| `item_declared_basis` | function | `gui/bui_shared.h:410` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd, double content_w);` |
| `item_least_w` | function | `gui/bui_shared.h:409` | `double item_least_w(const item_sides *sd);` |
| `item_max_contribution` | function | `gui/bui_shared.h:427` | `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k...` |
| `item_min_contribution` | function | `gui/bui_shared.h:422` | `double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k...` |
| `item_order_at` | function | `gui/bui_shared.h:480` | `int item_order_at(const rd_doc *doc, size_t b0, int cid);` |
| `item_segment_end` | function | `gui/bui_shared.h:451` | `size_t item_segment_end(const rd_doc *doc, size_t k, size_t end, int cid, int *seg_cont);` |
| `item_segments_basis` | function | `gui/bui_shared.h:482` | `double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `js_same_doc_fragment` | function | `gui/bui_shared.h:855` | `const char *js_same_doc_fragment(browser_window *w, const tab_page *p);` |
| `key_repeat_fire` | function | `gui/bui_shared.h:1027` | `void key_repeat_fire(browser_window *w);` |
| `key_sym_to_js_key` | function | `gui/bui_shared.h:118` | `const char *key_sym_to_js_key(xkb_keysym_t sym);` |
| `key_sym_to_keycode` | function | `gui/bui_shared.h:119` | `int key_sym_to_keycode(xkb_keysym_t sym);` |
| `key_wait_step` | function | `gui/bui_shared.h:953` | `int key_wait_step(browser_window *w, uint64_t now);` |
| `keyboard_listener` | variable | `gui/bui_shared.h:1028` | `extern const struct wl_keyboard_listener keyboard_listener;` |
| `layout_bfc` | function | `gui/bui_shared.h:528` | `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc, size_t start, size_t end...` |
| `layout_cache_free` | function | `gui/bui_shared.h:814` | `void layout_cache_free(browser_window *w);` |
| `layout_container` | function | `gui/bui_shared.h:494` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_doc` | function | `gui/bui_shared.h:586` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w, rc_layout *L);` |
| `layout_float_band` | function | `gui/bui_shared.h:581` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_for_frame` | function | `gui/bui_shared.h:812` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w, double content_h);` |
| `leave_inline_box` | function | `gui/bui_shared.h:342` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id);` |
| `line_limit` | function | `gui/bui_shared.h:314` | `double line_limit(const rc_state *s, double content_w);` |
| `line_mate_box` | function | `gui/bui_shared.h:361` | `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align);` |
| `link_at_point` | function | `gui/bui_shared.h:835` | `const char *link_at_point(browser_window *w, double px, double py);` |
| `live_frame_view` | function | `gui/bui_shared.h:820` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft, char abs[URL_MAX_LEN + 1]);` |
| `live_release` | function | `gui/bui_shared.h:250` | `void live_release(page_live *l);` |
| `load_bg_images` | function | `gui/bui_shared.h:240` | `void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy);` |
| `load_current` | function | `gui/bui_shared.h:1004` | `void load_current(browser_window *w);` |
| `load_favorites` | function | `gui/bui_shared.h:84` | `void load_favorites(browser_window *w);` |
| `load_images` | function | `gui/bui_shared.h:238` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int defer);` |
| `load_launch` | function | `gui/bui_shared.h:262` | `int load_launch(browser_window *w, fetch_job *j);` |
| `load_requests_reset` | function | `gui/bui_shared.h:138` | `void load_requests_reset(browser_window *w);` |
| `measure_cell_w` | function | `gui/bui_shared.h:391` | `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `measure_float_lines_w` | function | `gui/bui_shared.h:397` | `double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_flow` | function | `gui/bui_shared.h:452` | `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root);` |
| `measure_inner_w` | function | `gui/bui_shared.h:399` | `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_slice` | function | `gui/bui_shared.h:331` | `double measure_slice(cairo_t *cr, const char *s, size_t n);` |
| `memo_surface_free` | function | `gui/bui_shared.h:233` | `void memo_surface_free(void *v);` |
| `menu_activate` | function | `gui/bui_shared.h:976` | `void menu_activate(browser_window *w, int row, am_part part);` |
| `motion_background` | function | `gui/bui_shared.h:757` | `void motion_background(const pv_box_def *def, rc_box *bx);` |
| `motion_document` | function | `gui/bui_shared.h:754` | `void motion_document(browser_window *w);` |
| `motion_forget` | function | `gui/bui_shared.h:755` | `void motion_forget(browser_window *w);` |
| `motion_frame` | function | `gui/bui_shared.h:756` | `int motion_frame(browser_window *w);` |
| `mse_close_frame` | function | `gui/bui_shared.h:622` | `void mse_close_frame(void *engine);` |
| `mse_for_frame` | function | `gui/bui_shared.h:621` | `void *mse_for_frame(tab *t);` |
| `mse_for_tab` | function | `gui/bui_shared.h:620` | `msp_hub *mse_for_tab(tab *t);` |
| `mse_step` | function | `gui/bui_shared.h:630` | `void mse_step(browser_window *w);` |
| `mse_timeout` | function | `gui/bui_shared.h:629` | `int mse_timeout(browser_window *w, uint64_t now);` |
| `nav_supersede` | function | `gui/bui_shared.h:229` | `void nav_supersede(browser_window *w);` |
| `navigate_fragment` | function | `gui/bui_shared.h:854` | `void navigate_fragment(browser_window *w, const char *fragment);` |
| `navigate_fragment_ex` | function | `gui/bui_shared.h:853` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);` |
| `negz_owner_box` | function | `gui/bui_shared.h:778` | `int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);` |
| `nested_cont_basis` | function | `gui/bui_shared.h:413` | `double nested_cont_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `nested_stop` | function | `gui/bui_shared.h:552` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at);` |
| `nested_wrap_outer` | function | `gui/bui_shared.h:384` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box, int outer_box, double inner);` |
| `net_ctx_lock` | function | `gui/bui_shared.h:157` | `void net_ctx_lock(browser_window *w);` |
| `net_ctx_unlock` | function | `gui/bui_shared.h:158` | `void net_ctx_unlock(browser_window *w);` |
| `net_host_refused` | function | `gui/bui_shared.h:219` | `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted);` |
| `node` | type_alias | `gui/bui_shared.h:923` | `typedef struct doc_hit { dom_node_id node;` |
| `now_ms` | function | `gui/bui_shared.h:12` | `uint64_t now_ms(void);` |
| `omni_refresh` | function | `gui/bui_shared.h:85` | `void omni_refresh(browser_window *w);` |
| `on_tab_async` | function | `gui/bui_shared.h:954` | `void on_tab_async(browser_window *w);` |
| `one` | function | `gui/bui_shared.h:532` | `* not one (the one-line atoms of reconcile_boxes_below are cheaper and stay there). */ size_t flow_line_atom(cairo_t...` |
| `oof_static_note` | function | `gui/bui_shared.h:568` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y);` |
| `oof_static_shift` | function | `gui/bui_shared.h:573` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy);` |
| `oof_static_xy` | function | `gui/bui_shared.h:574` | `void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w, const pv_box_def...` |
| `open_file_dialog` | function | `gui/bui_shared.h:1058` | `void open_file_dialog(browser_window *w);` |
| `open_internal` | function | `gui/bui_shared.h:856` | `void open_internal(browser_window *w, const char *url);` |
| `open_line` | function | `gui/bui_shared.h:345` | `void open_line(rc_layout *L, rc_state *s);` |
| `open_line_height` | function | `gui/bui_shared.h:344` | `double open_line_height(const rc_state *s, const ui_theme *th);` |
| `open_link_background` | function | `gui/bui_shared.h:857` | `void open_link_background(browser_window *w, const char *href);` |
| `open_site_panel` | function | `gui/bui_shared.h:975` | `void open_site_panel(browser_window *w);` |
| `ov_box_bounds` | function | `gui/bui_shared.h:733` | `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out);` |
| `ov_box_clips` | function | `gui/bui_shared.h:663` | `int ov_box_clips(const pv_box_def *d);` |
| `ov_collect_chain` | function | `gui/bui_shared.h:692` | `int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap);` |
| `ov_reconcile` | function | `gui/bui_shared.h:730` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int stop...` |
| `page_gutter` | function | `gui/bui_shared.h:284` | `double page_gutter(const browser_window *w);` |
| `page_host_allowlisted` | function | `gui/bui_shared.h:153` | `int page_host_allowlisted(const browser_window *w);` |
| `page_js_host_allowlisted` | function | `gui/bui_shared.h:242` | `int page_js_host_allowlisted(const browser_window *w);` |
| `page_key_default` | function | `gui/bui_shared.h:1026` | `void page_key_default(browser_window *w, xkb_keysym_t sym);` |
| `page_layout_at` | function | `gui/bui_shared.h:704` | `rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy);` |
| `page_layout_count` | function | `gui/bui_shared.h:703` | `size_t page_layout_count(const rc_layout *L);` |
| `page_leave` | function | `gui/bui_shared.h:258` | `void page_leave(browser_window *w);` |
| `page_policy_host` | function | `gui/bui_shared.h:152` | `int page_policy_host(const browser_window *w, char *out, size_t cap);` |
| `page_trusted` | function | `gui/bui_shared.h:244` | `int page_trusted(const browser_window *w);` |
| `pagemenu_allowed` | function | `gui/bui_shared.h:1083` | `void pagemenu_allowed(browser_window *w, int prevented);` |
| `pagemenu_close` | function | `gui/bui_shared.h:1085` | `void pagemenu_close(browser_window *w);` |
| `pagemenu_key` | function | `gui/bui_shared.h:1090` | `int pagemenu_key(browser_window *w, xkb_keysym_t sym);` |
| `pagemenu_motion` | function | `gui/bui_shared.h:1089` | `int pagemenu_motion(browser_window *w, double x, double y);` |
| `pagemenu_open` | function | `gui/bui_shared.h:1081` | `void pagemenu_open(browser_window *w, double x, double y, int force);` |
| `pagemenu_paint` | function | `gui/bui_shared.h:1091` | `void pagemenu_paint(cairo_t *cr, browser_window *w);` |
| `pagemenu_press` | function | `gui/bui_shared.h:1088` | `int pagemenu_press(browser_window *w, double x, double y);` |
| `pagemenu_release` | function | `gui/bui_shared.h:1082` | `void pagemenu_release(browser_window *w, double x, double y);` |
| `pagemenu_shown` | function | `gui/bui_shared.h:1086` | `int pagemenu_shown(const browser_window *w);` |
| `pagemenu_step` | function | `gui/bui_shared.h:1084` | `int pagemenu_step(browser_window *w, uint64_t now);` |
| `paint_box_and_direct_rows` | function | `gui/bui_shared.h:773` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left...` |
| `paint_box_borders` | function | `gui/bui_shared.h:649` | `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h, double rad, const...` |
| `paint_box_decoration` | function | `gui/bui_shared.h:651` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy, const ui_bg_image *bgimg, const...` |
| `paint_box_decoration_grouped` | function | `gui/bui_shared.h:771` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w, const rc_box *bx, double ox, double oy);` |
| `paint_button_face` | function | `gui/bui_shared.h:1041` | `void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y, double bw, double bh);` |
| `paint_canvas_background` | function | `gui/bui_shared.h:805` | `void paint_canvas_background(cairo_t *cr, rc_layout *L);` |
| `paint_content_row` | function | `gui/bui_shared.h:657` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry...` |
| `paint_content_row_ex` | function | `gui/bui_shared.h:660` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double...` |
| `paint_doc_layout` | function | `gui/bui_shared.h:940` | `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_w...` |
| `paint_image_row` | function | `gui/bui_shared.h:612` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `paint_mse_frame` | function | `gui/bui_shared.h:627` | `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h);` |
| `paint_nested_children` | function | `gui/bui_shared.h:798` | `void paint_nested_children(cairo_t *cr, browser_window *w, const rc_layout *L, int parent_id, double left, double...` |
| `paint_oof_sub` | function | `gui/bui_shared.h:788` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub, int anchor, double left, double origin...` |
| `paint_owned_negz` | function | `gui/bui_shared.h:795` | `void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left, double origin, double...` |
| `paint_positioned_layer` | function | `gui/bui_shared.h:806` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th, rc_layout *L, double left, double...` |
| `paint_positioned_one` | function | `gui/bui_shared.h:791` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th, const bt_positioned *pb, double left...` |
| `paint_replaced_frame` | function | `gui/bui_shared.h:104` | `void paint_replaced_frame(cairo_t *cr, const browser_window *w, const rd_block *b, const repl_edges *e, double x...` |
| `paint_structured` | function | `gui/bui_shared.h:815` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top, double content_h);` |
| `paint_svg_box` | function | `gui/bui_shared.h:690` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double ow, double oh...` |
| `paint_video_row` | function | `gui/bui_shared.h:633` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `pane_caret` | function | `gui/bui_shared.h:932` | `void pane_caret(doc_pane *p, int delta, int edge);` |
| `pane_focus` | function | `gui/bui_shared.h:930` | `void pane_focus(doc_pane *p, dom_node_id focus);` |
| `pane_free` | function | `gui/bui_shared.h:925` | `void pane_free(doc_pane *p);` |
| `pane_geometry` | function | `gui/bui_shared.h:937` | `void pane_geometry(const doc_pane *p, jg_table *g);` |
| `pane_height` | function | `gui/bui_shared.h:933` | `int pane_height(const doc_pane *p);` |
| `pane_hit` | function | `gui/bui_shared.h:935` | `void pane_hit(doc_pane *p, double x, double y, doc_hit *out);` |
| `pane_new` | function | `gui/bui_shared.h:924` | `doc_pane *pane_new(int view_w, int view_h);` |
| `pane_paint` | function | `gui/bui_shared.h:934` | `cairo_surface_t *pane_paint(doc_pane *p);` |
| `pane_ready` | function | `gui/bui_shared.h:929` | `int pane_ready(const doc_pane *p);` |
| `pane_select` | function | `gui/bui_shared.h:1078` | `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh);` |
| `pane_set` | function | `gui/bui_shared.h:927` | `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx, dom_node_id...` |
| `pane_set_fonts` | function | `gui/bui_shared.h:926` | `void pane_set_fonts(doc_pane *p, pgl_fonts *f);` |
| `pane_wheel` | function | `gui/bui_shared.h:936` | `int pane_wheel(doc_pane *p, double x, double y, double delta);` |
| `panel_launch` | function | `gui/bui_shared.h:918` | `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh);` |
| `picker_cancel` | function | `gui/bui_shared.h:1050` | `void picker_cancel(browser_window *w);` |
| `picker_for` | struct | `gui/bui_shared.h:1046` | `` |
| `picker_free` | function | `gui/bui_shared.h:1051` | `void picker_free(browser_window *w);` |
| `picker_hover` | function | `gui/bui_shared.h:1054` | `int picker_hover(browser_window *w, double x, double y);` |
| `picker_key` | function | `gui/bui_shared.h:1056` | `int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `picker_open` | function | `gui/bui_shared.h:1048` | `void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi, picker_done...` |
| `picker_paint` | function | `gui/bui_shared.h:1057` | `void picker_paint(cairo_t *cr, browser_window *w);` |
| `picker_press` | function | `gui/bui_shared.h:1053` | `int picker_press(browser_window *w, double x, double y, int ctrl, int shift);` |
| `picker_shown` | function | `gui/bui_shared.h:1052` | `int picker_shown(const browser_window *w);` |
| `picker_wheel` | function | `gui/bui_shared.h:1055` | `int picker_wheel(browser_window *w, double delta);` |
| `pinned_dy_at` | function | `gui/bui_shared.h:779` | `double pinned_dy_at(const browser_window *w, int box_index, double pin);` |
| `place_inline_replaced` | function | `gui/bui_shared.h:363` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const browser_window *w, const...` |
| `place_line_atom` | function | `gui/bui_shared.h:536` | `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row);` |
| `placeholder_display_size` | function | `gui/bui_shared.h:113` | `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `png_content_box` | function | `gui/bui_shared.h:818` | `void png_content_box(const browser_window *w, double page_w, double png_margin, double *left, double *content_w);` |
| `position_doc` | function | `gui/bui_shared.h:588` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w, double vp_h, rc_layout *L);` |
| `positioned_matrix` | function | `gui/bui_shared.h:781` | `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` |
| `positioned_unproject` | function | `gui/bui_shared.h:785` | `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` |
| `prepare_fetch` | function | `gui/bui_shared.h:226` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg, fetch_prep *pr);` |
| `preview_drop` | function | `gui/bui_shared.h:965` | `void preview_drop(browser_window *w);` |
| `preview_step` | function | `gui/bui_shared.h:966` | `int preview_step(browser_window *w, uint64_t now);` |
| `print_layout` | function | `gui/bui_shared.h:317` | `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w);` |
| `profile_sync` | function | `gui/bui_shared.h:86` | `void profile_sync(browser_window *w);` |
| `rc_add_box` | function | `gui/bui_shared.h:318` | `rc_box *rc_add_box(rc_layout *L);` |
| `rc_add_frag` | function | `gui/bui_shared.h:319` | `rc_frag *rc_add_frag(rc_layout *L);` |
| `rc_add_row` | function | `gui/bui_shared.h:324` | `rc_row *rc_add_row(rc_layout *L);` |
| `rc_box_context` | function | `gui/bui_shared.h:500` | `void rc_box_context(const rc_state *s, double content_w, double *ctx_left, double *ctx_w);` |
| `rc_box_copy_decoration` | function | `gui/bui_shared.h:383` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def);` |
| `rc_box_is_open` | function | `gui/bui_shared.h:300` | `int rc_box_is_open(const rc_state *s, int block_id);` |
| `rc_clear_before` | function | `gui/bui_shared.h:310` | `void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b, int stop_at);` |
| `rc_float_band` | function | `gui/bui_shared.h:306` | `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail, double *l, double *r);` |
| `rc_float_bottom` | function | `gui/bui_shared.h:298` | `double rc_float_bottom(const rc_state *s);` |
| `rc_float_clear` | function | `gui/bui_shared.h:299` | `void rc_float_clear(rc_state *s);` |
| `rc_float_clear_side` | function | `gui/bui_shared.h:309` | `int rc_float_clear_side(rc_state *s, int clear, double margin);` |
| `rc_float_next` | function | `gui/bui_shared.h:308` | `double rc_float_next(const rc_state *s, double y);` |
| `rc_free` | function | `gui/bui_shared.h:315` | `void rc_free(rc_layout *L);` |
| `read_file` | function | `gui/bui_shared.h:17` | `char *read_file(const char *path, size_t *out_len);` |
| `read_file_bounded` | function | `gui/bui_shared.h:18` | `uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len);` |
| `rebuild_inputs` | function | `gui/bui_shared.h:115` | `void rebuild_inputs(browser_window *w);` |
| `reconcile_boxes` | function | `gui/bui_shared.h:563` | `void reconcile_boxes(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `reconcile_boxes_below` | function | `gui/bui_shared.h:556` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th...` |
| `reconcile_nested_run` | function | `gui/bui_shared.h:560` | `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `redraw` | function | `gui/bui_shared.h:981` | `void redraw(browser_window *w);` |
| `refresh_canvas_slots` | function | `gui/bui_shared.h:824` | `void refresh_canvas_slots(browser_window *w);` |
| `refresh_frame_images` | function | `gui/bui_shared.h:826` | `void refresh_frame_images(browser_window *w);` |
| `refresh_inputs` | function | `gui/bui_shared.h:116` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc);` |
| `remember_visit` | function | `gui/bui_shared.h:87` | `void remember_visit(browser_window *w, const char *url);` |
| `render_apply` | function | `gui/bui_shared.h:260` | `void render_apply(browser_window *w, gui_load *g, int allow_js_nav, int keep);` |
| `render_current` | function | `gui/bui_shared.h:263` | `void render_current(browser_window *w);` |
| `render_current_ex` | function | `gui/bui_shared.h:261` | `void render_current_ex(browser_window *w, int allow_js_nav);` |
| `reopen_closed_tab` | function | `gui/bui_shared.h:974` | `void reopen_closed_tab(browser_window *w);` |
| `repaint_frames_of` | function | `gui/bui_shared.h:829` | `void repaint_frames_of(browser_window *w, const void *engine);` |
| `repl_ascent` | function | `gui/bui_shared.h:689` | `double repl_ascent(const rd_block *b, double h, double font_px);` |
| `repl_avail` | function | `gui/bui_shared.h:676` | `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, int flexed);` |
| `repl_edges_x` | function | `gui/bui_shared.h:101` | `double repl_edges_x(const repl_edges *e);` |
| `repl_edges_y` | function | `gui/bui_shared.h:102` | `double repl_edges_y(const repl_edges *e);` |
| `repl_fx` | struct | `gui/bui_shared.h:668` | `` |
| `repl_fx_begin` | function | `gui/bui_shared.h:669` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e, double x, double y, double...` |
| `repl_fx_end` | function | `gui/bui_shared.h:671` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx);` |
| `repl_picture_clip` | function | `gui/bui_shared.h:106` | `void repl_picture_clip(cairo_t *cr, const rd_doc *doc, const rd_block *b, const repl_edges *e, double x, double y...` |
| `repl_row_shift` | function | `gui/bui_shared.h:677` | `double repl_row_shift(const rd_doc *doc, const rd_block *b, double slack);` |
| `replaced_is_inline_level` | function | `gui/bui_shared.h:360` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b);` |
| `replaced_opens_inline_line` | function | `gui/bui_shared.h:362` | `size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end);` |
| `resize_edge_at` | function | `gui/bui_shared.h:294` | `uint32_t resize_edge_at(const browser_window *w, double x, double y);` |
| `root_cap` | function | `gui/bui_shared.h:313` | `double root_cap(const rd_doc *doc);` |
| `root_cont_in` | function | `gui/bui_shared.h:479` | `int root_cont_in(const rd_doc *doc, int cid, int float_box);` |
| `root_cont_of` | function | `gui/bui_shared.h:474` | `int root_cont_of(const rd_doc *doc, int cid);` |
| `row_align_offset` | function | `gui/bui_shared.h:636` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_justify_gap` | function | `gui/bui_shared.h:638` | `double row_justify_gap(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_line_slack` | function | `gui/bui_shared.h:635` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_owner_block_id` | function | `gui/bui_shared.h:729` | `int row_owner_block_id(const rc_layout *L, const rc_row *r);` |
| `row_span` | type_alias | `gui/bui_shared.h:431` | `typedef struct grid_cell { int col, col_span, row, row_span;` |
| `run_cap_in_box` | function | `gui/bui_shared.h:403` | `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w);` |
| `run_width_cap` | function | `gui/bui_shared.h:404` | `double run_width_cap(const rd_block *b, double avail_w);` |
| `run_width_in_float` | function | `gui/bui_shared.h:516` | `int run_width_in_float(const rd_doc *doc, const rd_block *b);` |
| `runs_share_float` | function | `gui/bui_shared.h:580` | `int runs_share_float(const rd_doc *doc, size_t i, size_t j, int fid);` |
| `save_current_page` | function | `gui/bui_shared.h:964` | `void save_current_page(browser_window *w);` |
| `save_url_as` | function | `gui/bui_shared.h:1100` | `void save_url_as(browser_window *w, const char *url);` |
| `schedule_js_tick` | function | `gui/bui_shared.h:255` | `void schedule_js_tick(browser_window *w, int next_ms);` |
| `scroll_animate_to` | function | `gui/bui_shared.h:1010` | `void scroll_animate_to(browser_window *w, double target);` |
| `scroll_animate_to_ms` | function | `gui/bui_shared.h:1009` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);` |
| `scroll_apply_request` | function | `gui/bui_shared.h:848` | `int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);` |
| `scroll_goal` | function | `gui/bui_shared.h:1008` | `double scroll_goal(browser_window *w);` |
| `scroll_line_px` | function | `gui/bui_shared.h:1006` | `double scroll_line_px(const browser_window *w);` |
| `scroll_max` | function | `gui/bui_shared.h:1007` | `double scroll_max(const browser_window *w);` |
| `scroll_to_url_fragment` | function | `gui/bui_shared.h:851` | `void scroll_to_url_fragment(browser_window *w);` |
| `scrollbar_drag_to` | function | `gui/bui_shared.h:291` | `void scrollbar_drag_to(browser_window *w);` |
| `scrollbar_hot` | function | `gui/bui_shared.h:293` | `int scrollbar_hot(const browser_window *w);` |
| `scrollbar_metrics` | function | `gui/bui_shared.h:289` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y, double *track_h, double *thumb_y...` |
| `seed_local_storage` | function | `gui/bui_shared.h:248` | `void seed_local_storage(browser_window *w, tab *t, int trusted);` |
| `select_box_width` | function | `gui/bui_shared.h:596` | `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `select_close` | function | `gui/bui_shared.h:1065` | `void select_close(browser_window *w);` |
| `select_key` | function | `gui/bui_shared.h:1073` | `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n);` |
| `select_motion` | function | `gui/bui_shared.h:1071` | `int select_motion(browser_window *w, double x, double y);` |
| `select_open` | function | `gui/bui_shared.h:1063` | `void select_open(browser_window *w, const rd_block *b);` |
| `select_open_focused` | function | `gui/bui_shared.h:1067` | `int select_open_focused(browser_window *w, xkb_keysym_t sym);` |
| `select_open_panel` | function | `gui/bui_shared.h:1064` | `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh);` |
| `select_paint` | function | `gui/bui_shared.h:1074` | `void select_paint(cairo_t *cr, browser_window *w);` |
| `select_press` | function | `gui/bui_shared.h:1069` | `int select_press(browser_window *w, double x, double y);` |
| `select_release` | function | `gui/bui_shared.h:1070` | `int select_release(browser_window *w);` |
| `select_rows` | function | `gui/bui_shared.h:1062` | `size_t select_rows(const char *opts, sm_opt **out);` |
| `select_wheel` | function | `gui/bui_shared.h:1072` | `int select_wheel(browser_window *w, double delta);` |
| `set_cache` | function | `gui/bui_shared.h:139` | `void set_cache(browser_window *w, char *html, size_t len, const char *top);` |
| `set_doc` | function | `gui/bui_shared.h:136` | `void set_doc(browser_window *w, rd_doc *d);` |
| `set_fg_packed` | function | `gui/bui_shared.h:121` | `void set_fg_packed(cairo_t *cr, int fg);` |
| `set_packed_rgba` | function | `gui/bui_shared.h:103` | `void set_packed_rgba(cairo_t *cr, int col);` |
| `set_page_url` | function | `gui/bui_shared.h:858` | `void set_page_url(browser_window *w, const char *url);` |
| `set_rgb_alpha` | function | `gui/bui_shared.h:329` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity);` |
| `settings_exts_changed` | function | `gui/bui_shared.h:74` | `void settings_exts_changed(browser_window *w);` |
| `settings_field` | function | `gui/bui_shared.h:81` | `tf_field *settings_field(browser_window *w);` |
| `settings_field_changed` | function | `gui/bui_shared.h:82` | `void settings_field_changed(browser_window *w);` |
| `settings_focus_search` | function | `gui/bui_shared.h:80` | `void settings_focus_search(browser_window *w);` |
| `settings_free` | function | `gui/bui_shared.h:73` | `void settings_free(browser_window *w);` |
| `settings_hover` | function | `gui/bui_shared.h:78` | `int settings_hover(browser_window *w, double x, double y);` |
| `settings_key` | function | `gui/bui_shared.h:79` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);` |
| `settings_open` | function | `gui/bui_shared.h:72` | `int settings_open(browser_window *w, const char *query);` |
| `settings_paint` | function | `gui/bui_shared.h:76` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h);` |
| `settings_press` | function | `gui/bui_shared.h:77` | `void settings_press(browser_window *w, double x, double y);` |
| `settings_shown` | function | `gui/bui_shared.h:75` | `int settings_shown(const browser_window *w);` |
| `settle_page` | function | `gui/bui_shared.h:955` | `void settle_page(browser_window *w);` |
| `shift_relative_images` | function | `gui/bui_shared.h:366` | `void shift_relative_images(rc_layout *L, const rd_doc *doc, double content_w);` |
| `show_busy` | function | `gui/bui_shared.h:264` | `void show_busy(browser_window *w);` |
| `show_fetch_error` | function | `gui/bui_shared.h:265` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss, int allowlisted);` |
| `show_images` | function | `gui/bui_shared.h:259` | `void show_images(browser_window *w);` |
| `site_panel_act` | function | `gui/bui_shared.h:978` | `void site_panel_act(browser_window *w, sp_action a);` |
| `site_panel_now` | function | `gui/bui_shared.h:977` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);` |
| `snap_to_device` | function | `gui/bui_shared.h:316` | `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h);` |
| `sticky_apply` | function | `gui/bui_shared.h:707` | `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h);` |
| `stop_loading` | function | `gui/bui_shared.h:1003` | `int stop_loading(browser_window *w);` |
| `styled_advance` | function | `gui/bui_shared.h:334` | `double styled_advance(cairo_t *cr, const rc_frag *f);` |
| `styled_draw` | function | `gui/bui_shared.h:335` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f);` |
| `submit_form` | function | `gui/bui_shared.h:971` | `void submit_form(browser_window *w, const rd_block *rep);` |
| `submit_form_now` | function | `gui/bui_shared.h:972` | `void submit_form_now(browser_window *w, const rd_block *rep);` |
| `submit_proxy_for_box` | function | `gui/bui_shared.h:840` | `const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);` |
| `surface_from_pixels` | function | `gui/bui_shared.h:142` | `cairo_surface_t *surface_from_pixels(const tab_image *img);` |
| `svg_intrinsic_size` | function | `gui/bui_shared.h:358` | `void svg_intrinsic_size(const rd_block *b, double *out_w, double *out_h);` |
| `svg_pct_height` | function | `gui/bui_shared.h:359` | `int svg_pct_height(const rd_doc *doc, const rd_block *b);` |
| `tab_ctx_release` | function | `gui/bui_shared.h:272` | `void tab_ctx_release(tab_ctx *c);` |
| `tab_drag_motion` | function | `gui/bui_shared.h:280` | `void tab_drag_motion(browser_window *w);` |
| `tab_index_of_uid` | function | `gui/bui_shared.h:865` | `int tab_index_of_uid(const browser_window *w, uint32_t uid);` |
| `tab_move` | function | `gui/bui_shared.h:279` | `void tab_move(browser_window *w, int from, int to);` |
| `tab_new` | function | `gui/bui_shared.h:274` | `void tab_new(browser_window *w, const char *url);` |
| `tab_new_as` | function | `gui/bui_shared.h:276` | `void tab_new_as(browser_window *w, const char *url, uint32_t uid);` |
| `tab_restore` | function | `gui/bui_shared.h:271` | `void tab_restore(browser_window *w);` |
| `tab_save` | function | `gui/bui_shared.h:270` | `void tab_save(browser_window *w);` |
| `tab_switch` | function | `gui/bui_shared.h:273` | `void tab_switch(browser_window *w, int idx);` |
| `tab_title` | function | `gui/bui_shared.h:281` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap);` |
| `table_grown_w` | function | `gui/bui_shared.h:492` | `double table_grown_w(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, const rd_doc *doc, int...` |
| `table_outer_box` | function | `gui/bui_shared.h:577` | `int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end);` |
| `table_solve` | function | `gui/bui_shared.h:486` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `text_atom_continues_line` | function | `gui/bui_shared.h:466` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `textsel_all` | function | `gui/bui_shared.h:35` | `void textsel_all(browser_window *w);` |
| `textsel_cancel_press` | function | `gui/bui_shared.h:37` | `void textsel_cancel_press(browser_window *w);` |
| `textsel_clear` | function | `gui/bui_shared.h:34` | `void textsel_clear(browser_window *w);` |
| `textsel_free` | function | `gui/bui_shared.h:33` | `void textsel_free(browser_window *w);` |
| `textsel_motion` | function | `gui/bui_shared.h:38` | `int textsel_motion(browser_window *w, double x, double y);` |
| `textsel_over_text` | function | `gui/bui_shared.h:41` | `int textsel_over_text(browser_window *w, double x, double y);` |
| `textsel_paint_frag` | function | `gui/bui_shared.h:44` | `void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f, double fx, double ry, double rh...` |
| `textsel_press` | function | `gui/bui_shared.h:36` | `void textsel_press(browser_window *w, double x, double y, int shift);` |
| `textsel_release` | function | `gui/bui_shared.h:39` | `int textsel_release(browser_window *w);` |
| `textsel_step` | function | `gui/bui_shared.h:40` | `int textsel_step(browser_window *w);` |
| `textsel_sync` | function | `gui/bui_shared.h:42` | `void textsel_sync(browser_window *w);` |
| `textsel_text` | function | `gui/bui_shared.h:43` | `const char *textsel_text(browser_window *w, size_t *len);` |
| `toggle_choice` | function | `gui/bui_shared.h:970` | `void toggle_choice(browser_window *w, const rd_block *ctl);` |
| `toggle_fullscreen` | function | `gui/bui_shared.h:94` | `void toggle_fullscreen(browser_window *w);` |
| `toggle_reader` | function | `gui/bui_shared.h:973` | `void toggle_reader(browser_window *w);` |
| `toolbar_top` | function | `gui/bui_shared.h:282` | `double toolbar_top(const browser_window *w);` |
| `toplevel_listener` | variable | `gui/bui_shared.h:984` | `extern const struct xdg_toplevel_listener toplevel_listener;` |
| `uid` | type_alias | `gui/bui_shared.h:1046` | `typedef struct picker_for { uint32_t uid;` |
| `uitab_close` | function | `gui/bui_shared.h:277` | `void uitab_close(browser_window *w, int idx);` |
| `update_hover` | function | `gui/bui_shared.h:986` | `void update_hover(browser_window *w);` |
| `url_fragment` | function | `gui/bui_shared.h:850` | `const char *url_fragment(const char *url);` |

Next: [SYMBOLS_p6.md](SYMBOLS_p6.md)
