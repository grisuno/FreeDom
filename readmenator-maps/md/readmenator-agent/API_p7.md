# API (page 7 of 28)
Previous: [API_p6.md](API_p6.md)

## gui/bui_shared.h (continued)
- `frame_hover` (function) `gui/bui_shared.h:846` `void frame_hover(browser_window *w, double px, double py);`
- `frame_capture_release` (function) `gui/bui_shared.h:847` `int frame_capture_release(browser_window *w, double px, double py);`
- `scroll_apply_request` (function) `gui/bui_shared.h:848` `int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);`
- `url_fragment` (function) `gui/bui_shared.h:850` `const char *url_fragment(const char *url);`
- `scroll_to_url_fragment` (function) `gui/bui_shared.h:851` `void scroll_to_url_fragment(browser_window *w);`
- `frag_hold_check` (function) `gui/bui_shared.h:852` `void frag_hold_check(browser_window *w);`
- `navigate_fragment_ex` (function) `gui/bui_shared.h:853` `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);`
- `navigate_fragment` (function) `gui/bui_shared.h:854` `void navigate_fragment(browser_window *w, const char *fragment);`
- `js_same_doc_fragment` (function) `gui/bui_shared.h:855` `const char *js_same_doc_fragment(browser_window *w, const tab_page *p);`
- `open_internal` (function) `gui/bui_shared.h:856` `void open_internal(browser_window *w, const char *url);`
- `open_link_background` (function) `gui/bui_shared.h:857` `void open_link_background(browser_window *w, const char *href);`
- `set_page_url` (function) `gui/bui_shared.h:858` `void set_page_url(browser_window *w, const char *url);`
- `gui_ws_emit` (function) `gui/bui_shared.h:859` `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);`
- `frames_drain` (function) `gui/bui_shared.h:860` `void frames_drain(browser_window *w);`
- `ws_apply_ops` (function) `gui/bui_shared.h:861` `void ws_apply_ops(browser_window *w, const tab_page *page);`
- `apply_history_ops` (function) `gui/bui_shared.h:862` `void apply_history_ops(browser_window *w, const tab_page *page);`
- `history_step` (function) `gui/bui_shared.h:863` `void history_step(browser_window *w, int steps);`
- `tab_index_of_uid` (function) `gui/bui_shared.h:865` `int tab_index_of_uid(const browser_window *w, uint32_t uid);`
- `win_enqueue` (function) `gui/bui_shared.h:866` `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len);`
- `win_background_ticks` (function) `gui/bui_shared.h:868` `int win_background_ticks(browser_window *w, uint64_t now);`
- `win_drain` (function) `gui/bui_shared.h:869` `int win_drain(browser_window *w);`
- `ext_bg_start` (function) `gui/bui_shared.h:871` `void ext_bg_start(browser_window *w);` -- void open_link_background(browser_window *w, const char *href); void set_page_url(browser_window *w, const char...
- `ext_bg_stop` (function) `gui/bui_shared.h:872` `void ext_bg_stop(browser_window *w);`
- `ext_reload` (function) `gui/bui_shared.h:874` `int ext_reload(browser_window *w);` -- void frames_drain(browser_window *w); void ws_apply_ops(browser_window *w, const tab_page *page); void...
- `ext_storage_flush` (function) `gui/bui_shared.h:877` `int ext_storage_flush(browser_window *w, uint64_t now, int force);` -- Saves the extensions' changed storage.local/sync, sealed (spec/ext_background.md 4b): at most once * per...
- `ext_route_page` (function) `gui/bui_shared.h:878` `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...`
- `ext_from_bg` (function) `gui/bui_shared.h:880` `void ext_from_bg(browser_window *w);`
- `ext_tabs_sync` (function) `gui/bui_shared.h:881` `void ext_tabs_sync(browser_window *w);`
- `ext_action_clicked` (function) `gui/bui_shared.h:882` `void ext_action_clicked(browser_window *w, size_t ext);`
- `ext_panel_uid` (function) `gui/bui_shared.h:883` `uint32_t ext_panel_uid(const browser_window *w, size_t ext);`
- `ext_action_count` (function) `gui/bui_shared.h:886` `int ext_action_count(const browser_window *w);` -- Saves the extensions' changed storage.local/sync, sealed (spec/ext_background.md 4b): at most once * per...
- `ext_grant_active` (function) `gui/bui_shared.h:888` `void ext_grant_active(browser_window *w, size_t ext);` -- Saves the extensions' changed storage.local/sync, sealed (spec/ext_background.md 4b): at most once * per...
- `ext_action_name` (function) `gui/bui_shared.h:889` `const char *ext_action_name(const browser_window *w, int k);`
- `action_ext` (function) `gui/bui_shared.h:890` `size_t action_ext(const browser_window *w, int k);`
- `ext_action_fill` (function) `gui/bui_shared.h:892` `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v);` -- void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...
- `ext_action_tip` (function) `gui/bui_shared.h:894` `int ext_action_tip(browser_window *w, lp_preview *p);` -- void ext_from_bg(browser_window *w); void ext_tabs_sync(browser_window *w); void ext_action_clicked(browser_window...
- `ext_icon_land` (function) `gui/bui_shared.h:896` `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf);` -- void ext_action_clicked(browser_window *w, size_t ext); uint32_t ext_panel_uid(const browser_window *w, size_t ext)...
- `ext_icons_free` (function) `gui/bui_shared.h:897` `void ext_icons_free(browser_window *w);`
- `ext_panel_action` (function) `gui/bui_shared.h:898` `int ext_panel_action(const browser_window *w);`
- `ext_panel_open` (function) `gui/bui_shared.h:899` `void ext_panel_open(browser_window *w, int action);` -- /* Extension action buttons and their popup panel (gui/bui_popup.c, spec/ext_pages.md 7). int ext_action_count(const...
- `ext_panel_close` (function) `gui/bui_shared.h:900` `void ext_panel_close(browser_window *w);`
- `ext_panel_owns` (function) `gui/bui_shared.h:901` `int ext_panel_owns(const browser_window *w, uint32_t uid);`
- `ext_panel_event` (function) `gui/bui_shared.h:902` `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);`
- `ext_panel_timeout` (function) `gui/bui_shared.h:903` `int ext_panel_timeout(const browser_window *w, uint64_t now);`
- `ext_panel_step` (function) `gui/bui_shared.h:904` `void ext_panel_step(browser_window *w);`
- `ext_panel_press` (function) `gui/bui_shared.h:905` `int ext_panel_press(browser_window *w, double px, double py);`
- `ext_panel_paint` (function) `gui/bui_shared.h:906` `void ext_panel_paint(cairo_t *cr, browser_window *w);`
- `ext_panel_deliver` (function) `gui/bui_shared.h:907` `int ext_panel_deliver(browser_window *w, fetch_job *j);`
- `ext_panel_fd` (function) `gui/bui_shared.h:908` `int ext_panel_fd(const browser_window *w);` -- int  ext_action_tip(browser_window *w, lp_preview *p); /* A decoded icon (images_land): 1 when it was one of them....
- `ext_panel_async` (function) `gui/bui_shared.h:909` `void ext_panel_async(browser_window *w);` -- /* A decoded icon (images_land): 1 when it was one of them. int  ext_icon_land(browser_window *w, const il_result...
- `ext_panel_release` (function) `gui/bui_shared.h:911` `int ext_panel_release(browser_window *w, double px, double py);` -- void ext_icons_free(browser_window *w); int ext_panel_action(const browser_window *w);   /* slot of the open popup...
- `ext_panel_motion` (function) `gui/bui_shared.h:912` `int ext_panel_motion(browser_window *w, double px, double py);`
- `ext_panel_wheel` (function) `gui/bui_shared.h:913` `int ext_panel_wheel(browser_window *w, double px, double py, double delta);`
- `ext_panel_key` (function) `gui/bui_shared.h:914` `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);`
- `ext_panel_editing` (function) `gui/bui_shared.h:915` `int ext_panel_editing(const browser_window *w);` -- int ext_panel_owns(const browser_window *w, uint32_t uid); void ext_panel_event(browser_window *w, int kind, int id...
- `ext_panel_cursor` (function) `gui/bui_shared.h:916` `int ext_panel_cursor(const browser_window *w);` -- void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len); int ext_panel_timeout(const...
- `panel_launch` (function) `gui/bui_shared.h:918` `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh);` -- void ext_panel_step(browser_window *w); int ext_panel_press(browser_window *w, double px, double py); void...
- `gui_load_free` (function) `gui/bui_shared.h:919` `void gui_load_free(gui_load *g);`
- `pane_new` (function) `gui/bui_shared.h:924` `doc_pane *pane_new(int view_w, int view_h);` -- /* Input over the open popup; 1 when it was the popup's. int ext_panel_release(browser_window *w, double px, double...
- `pane_free` (function) `gui/bui_shared.h:925` `void pane_free(doc_pane *p);`
- `pane_set_fonts` (function) `gui/bui_shared.h:926` `void pane_set_fonts(doc_pane *p, pgl_fonts *f);`
- `pane_set` (function) `gui/bui_shared.h:927` `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx, dom_node_id...` -- int ext_panel_wheel(browser_window *w, double px, double py, double delta); int ext_panel_key(browser_window *w...
- `pane_ready` (function) `gui/bui_shared.h:929` `int pane_ready(const doc_pane *p);`
- `pane_focus` (function) `gui/bui_shared.h:930` `void pane_focus(doc_pane *p, dom_node_id focus);`
- `pane_caret` (function) `gui/bui_shared.h:932` `void pane_caret(doc_pane *p, int delta, int edge);`
- `pane_height` (function) `gui/bui_shared.h:933` `int pane_height(const doc_pane *p);`
- `pane_paint` (function) `gui/bui_shared.h:934` `cairo_surface_t *pane_paint(doc_pane *p);`
- `pane_hit` (function) `gui/bui_shared.h:935` `void pane_hit(doc_pane *p, double x, double y, doc_hit *out);`
- `pane_wheel` (function) `gui/bui_shared.h:936` `int pane_wheel(doc_pane *p, double x, double y, double delta);`
- `pane_geometry` (function) `gui/bui_shared.h:937` `void pane_geometry(const doc_pane *p, jg_table *g);` -- typedef struct doc_hit { dom_node_id node; int box; const char *href; int cursor; } doc_hit;   /* href borrowed...
- `doc_hit_at` (function) `gui/bui_shared.h:938` `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double...`
- `paint_doc_layout` (function) `gui/bui_shared.h:940` `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_w...`
- `ext_window_gone` (function) `gui/bui_shared.h:944` `void ext_window_gone(browser_window *w, uint32_t uid);`
- `ext_inject_drop` (function) `gui/bui_shared.h:945` `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);`
- `ext_inject_lost` (function) `gui/bui_shared.h:946` `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);`
- `ext_page_index` (function) `gui/bui_shared.h:948` `size_t ext_page_index(const browser_window *w, const char *url);` -- cairo_surface_t *pane_paint(doc_pane *p); void pane_hit(doc_pane *p, double x, double y, doc_hit *out); int...
- `apply_click_result` (function) `gui/bui_shared.h:949` `int apply_click_result(browser_window *w, tab_page *page);`
- `focus_follow_page` (function) `gui/bui_shared.h:950` `void focus_follow_page(browser_window *w, dom_node_id node);`
- `input_pump` (function) `gui/bui_shared.h:951` `void input_pump(browser_window *w);`
- `input_post` (function) `gui/bui_shared.h:952` `void input_post(browser_window *w, iq_item *it);`
- `key_wait_step` (function) `gui/bui_shared.h:953` `int key_wait_step(browser_window *w, uint64_t now);`
- `on_tab_async` (function) `gui/bui_shared.h:954` `void on_tab_async(browser_window *w);`
- `settle_page` (function) `gui/bui_shared.h:955` `void settle_page(browser_window *w);`
- `dispatch_click` (function) `gui/bui_shared.h:956` `void dispatch_click(browser_window *w, double px, double py, int submit_node);`
- `input_in_layout` (function) `gui/bui_shared.h:957` `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...`
- `input_at_point` (function) `gui/bui_shared.h:960` `const rd_block *input_at_point(browser_window *w, double px, double py);`
- `do_submit_post` (function) `gui/bui_shared.h:961` `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...`
- `do_load_as` (function) `gui/bui_shared.h:963` `void do_load_as(browser_window *w, const char *url, nav_cause why);`
- `save_current_page` (function) `gui/bui_shared.h:964` `void save_current_page(browser_window *w);`
- `preview_drop` (function) `gui/bui_shared.h:965` `void preview_drop(browser_window *w);`
- `preview_step` (function) `gui/bui_shared.h:966` `int preview_step(browser_window *w, uint64_t now);`
- `deliver_fetch_result` (function) `gui/bui_shared.h:967` `void deliver_fetch_result(browser_window *w, fetch_job *j);`
- `drain_fetch_results` (function) `gui/bui_shared.h:968` `void drain_fetch_results(browser_window *w);`
- `click_control` (function) `gui/bui_shared.h:969` `void click_control(browser_window *w, const rd_block *ctl);`
- `toggle_choice` (function) `gui/bui_shared.h:970` `void toggle_choice(browser_window *w, const rd_block *ctl);`
- `submit_form` (function) `gui/bui_shared.h:971` `void submit_form(browser_window *w, const rd_block *rep);`
- `submit_form_now` (function) `gui/bui_shared.h:972` `void submit_form_now(browser_window *w, const rd_block *rep);`
- `toggle_reader` (function) `gui/bui_shared.h:973` `void toggle_reader(browser_window *w);`
- `reopen_closed_tab` (function) `gui/bui_shared.h:974` `void reopen_closed_tab(browser_window *w);`
- `open_site_panel` (function) `gui/bui_shared.h:975` `void open_site_panel(browser_window *w);`
- `menu_activate` (function) `gui/bui_shared.h:976` `void menu_activate(browser_window *w, int row, am_part part);`
- `site_panel_now` (function) `gui/bui_shared.h:977` `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);`
- `site_panel_act` (function) `gui/bui_shared.h:978` `void site_panel_act(browser_window *w, sp_action a);`
- `chrome_view_fill` (function) `gui/bui_shared.h:979` `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);`
- `redraw` (function) `gui/bui_shared.h:981` `void redraw(browser_window *w);`
- `update_hover` (function) `gui/bui_shared.h:986` `void update_hover(browser_window *w);`
- `con_count` (function) `gui/bui_shared.h:987` `size_t con_count(const browser_window *w);`
- `con_at` (function) `gui/bui_shared.h:988` `const fb_entry *con_at(const browser_window *w, size_t i);`
- `con_overflow` (function) `gui/bui_shared.h:989` `int con_overflow(const browser_window *w);`
- `freebug_redraw` (function) `gui/bui_shared.h:990` `void freebug_redraw(browser_window *w);`
- `freebug_show` (function) `gui/bui_shared.h:991` `void freebug_show(browser_window *w);`
- `freebug_toggle` (function) `gui/bui_shared.h:992` `void freebug_toggle(browser_window *w);`
- `freebug_destroy` (function) `gui/bui_shared.h:993` `void freebug_destroy(browser_window *w);`
- `freebug_owns_surface` (function) `gui/bui_shared.h:994` `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);`
- `freebug_is_open` (function) `gui/bui_shared.h:995` `int freebug_is_open(const browser_window *w);`
- `freebug_panes_invalidate` (function) `gui/bui_shared.h:996` `void freebug_panes_invalidate(browser_window *w);`
- `freebug_handle_key` (function) `gui/bui_shared.h:997` `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);`
- `freebug_pointer_button` (function) `gui/bui_shared.h:999` `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);`
- `freebug_pointer_motion` (function) `gui/bui_shared.h:1001` `void freebug_pointer_motion(browser_window *w);`
- `freebug_pointer_axis` (function) `gui/bui_shared.h:1002` `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);`
- `stop_loading` (function) `gui/bui_shared.h:1003` `int stop_loading(browser_window *w);`
- `load_current` (function) `gui/bui_shared.h:1004` `void load_current(browser_window *w);`
- `go_omnibox` (function) `gui/bui_shared.h:1005` `void go_omnibox(browser_window *w);`
- `scroll_line_px` (function) `gui/bui_shared.h:1006` `double scroll_line_px(const browser_window *w);`
- `scroll_max` (function) `gui/bui_shared.h:1007` `double scroll_max(const browser_window *w);`
- `scroll_goal` (function) `gui/bui_shared.h:1008` `double scroll_goal(browser_window *w);`
- `scroll_animate_to_ms` (function) `gui/bui_shared.h:1009` `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);`
- `scroll_animate_to` (function) `gui/bui_shared.h:1010` `void scroll_animate_to(browser_window *w, double target);`
- `freebug_copy_console` (function) `gui/bui_shared.h:1012` `void freebug_copy_console(browser_window *w);`
- `dispatch_js_event` (function) `gui/bui_shared.h:1013` `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...`
- `dispatch_mouse_event` (function) `gui/bui_shared.h:1016` `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...`
- `held` (function) `gui/bui_shared.h:1020` `* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id...`
- `fip_open_bar` (function) `gui/bui_shared.h:1022` `void fip_open_bar(browser_window *w);`
- `fip_close_bar` (function) `gui/bui_shared.h:1023` `void fip_close_bar(browser_window *w);`
- `fip_click` (function) `gui/bui_shared.h:1024` `int fip_click(browser_window *w, double x, double y);`
- `page_key_default` (function) `gui/bui_shared.h:1026` `void page_key_default(browser_window *w, xkb_keysym_t sym);`
- `key_repeat_fire` (function) `gui/bui_shared.h:1027` `void key_repeat_fire(browser_window *w);`
- `files_forget` (function) `gui/bui_shared.h:1031` `void files_forget(ui_input_state *st);` -- The press ended: pointerup/mouseup on node_id (none = DOM_NODE_NONE), then the clicks the * press held...
- `files_move` (function) `gui/bui_shared.h:1032` `void files_move(ui_input_state *to, ui_input_state *from);`
- `files_press` (function) `gui/bui_shared.h:1033` `void files_press(browser_window *w, const rd_block *b);`
- `files_from_page` (function) `gui/bui_shared.h:1034` `void files_from_page(browser_window *w, uint32_t uid, const tab_page *page);` -- press held (spec/input_queue.md "Pulsación"). void dispatch_mouse_release(browser_window *w, dom_node_id node_id...
- `files_form_multipart` (function) `gui/bui_shared.h:1035` `int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len);` -- void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y); void...
- `files_width` (function) `gui/bui_shared.h:1036` `double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail);` -- void fip_open_bar(browser_window *w); void fip_close_bar(browser_window *w); int fip_click(browser_window *w, double...
- `files_paint` (function) `gui/bui_shared.h:1037` `void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double width, double...`
- `form_fields` (function) `gui/bui_shared.h:1040` `size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from);` -- void page_key_default(browser_window *w, xkb_keysym_t sym); void key_repeat_fire(browser_window *w); extern const...
- `paint_button_face` (function) `gui/bui_shared.h:1041` `void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y, double bw, double bh);`
- `picker_open` (function) `gui/bui_shared.h:1048` `void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi, picker_done...`
- `picker_cancel` (function) `gui/bui_shared.h:1050` `void picker_cancel(browser_window *w);` -- double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail); void files_paint(cairo_t *cr...
- `picker_free` (function) `gui/bui_shared.h:1051` `void picker_free(browser_window *w);`
- `picker_shown` (function) `gui/bui_shared.h:1052` `int picker_shown(const browser_window *w);`
- `picker_press` (function) `gui/bui_shared.h:1053` `int picker_press(browser_window *w, double x, double y, int ctrl, int shift);`
- `picker_hover` (function) `gui/bui_shared.h:1054` `int picker_hover(browser_window *w, double x, double y);` -- size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from)...
- `picker_wheel` (function) `gui/bui_shared.h:1055` `int picker_wheel(browser_window *w, double delta);` -- void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y, double bw, double bh); /* --- The...
- `picker_key` (function) `gui/bui_shared.h:1056` `int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);`
- `picker_paint` (function) `gui/bui_shared.h:1057` `void picker_paint(cairo_t *cr, browser_window *w);`
- `open_file_dialog` (function) `gui/bui_shared.h:1058` `void open_file_dialog(browser_window *w);`
- `select_rows` (function) `gui/bui_shared.h:1062` `size_t select_rows(const char *opts, sm_opt **out);` -- void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi, picker_done...
- `select_open` (function) `gui/bui_shared.h:1063` `void select_open(browser_window *w, const rd_block *b);`
- `select_open_panel` (function) `gui/bui_shared.h:1064` `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh);` -- void picker_cancel(browser_window *w); void picker_free(browser_window *w); int  picker_shown(const browser_window...
- `select_close` (function) `gui/bui_shared.h:1065` `void select_close(browser_window *w);`
- `select_open_focused` (function) `gui/bui_shared.h:1067` `int select_open_focused(browser_window *w, xkb_keysym_t sym);` -- int  picker_press(browser_window *w, double x, double y, int ctrl, int shift);   /* 1: the panel's int...
- `select_press` (function) `gui/bui_shared.h:1069` `int select_press(browser_window *w, double x, double y);` -- int  picker_wheel(browser_window *w, double delta); int  picker_key(browser_window *w, xkb_keysym_t sym, const char...
- `select_release` (function) `gui/bui_shared.h:1070` `int select_release(browser_window *w);`
- `select_motion` (function) `gui/bui_shared.h:1071` `int select_motion(browser_window *w, double x, double y);`
- `select_wheel` (function) `gui/bui_shared.h:1072` `int select_wheel(browser_window *w, double delta);`
- `select_key` (function) `gui/bui_shared.h:1073` `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n);`
- `select_paint` (function) `gui/bui_shared.h:1074` `void select_paint(cairo_t *cr, browser_window *w);`
- `ext_panel_select` (function) `gui/bui_shared.h:1076` `void ext_panel_select(browser_window *w, dom_node_id node, int option);` -- size_t select_rows(const char *opts, sm_opt **out); void select_open(browser_window *w, const rd_block *b)...
- `pane_select` (function) `gui/bui_shared.h:1078` `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh);` -- void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh); void...
- `pagemenu_open` (function) `gui/bui_shared.h:1081` `void pagemenu_open(browser_window *w, double x, double y, int force);` -- int  select_open_focused(browser_window *w, xkb_keysym_t sym); /* Each returns 1 when the open list took the event....
- `pagemenu_release` (function) `gui/bui_shared.h:1082` `void pagemenu_release(browser_window *w, double x, double y);` -- /* Each returns 1 when the open list took the event. int  select_press(browser_window *w, double x, double y); int...
- `pagemenu_allowed` (function) `gui/bui_shared.h:1083` `void pagemenu_allowed(browser_window *w, int prevented);` -- int  select_press(browser_window *w, double x, double y); int  select_release(browser_window *w); int...
- `pagemenu_step` (function) `gui/bui_shared.h:1084` `int pagemenu_step(browser_window *w, uint64_t now);` -- int  select_release(browser_window *w); int  select_motion(browser_window *w, double x, double y); int...
- `pagemenu_close` (function) `gui/bui_shared.h:1085` `void pagemenu_close(browser_window *w);` -- int  select_motion(browser_window *w, double x, double y); int  select_wheel(browser_window *w, double delta); int...
- `pagemenu_shown` (function) `gui/bui_shared.h:1086` `int pagemenu_shown(const browser_window *w);`
- `pagemenu_press` (function) `gui/bui_shared.h:1088` `int pagemenu_press(browser_window *w, double x, double y);` -- void select_paint(cairo_t *cr, browser_window *w); /* The popup's page hears that option of its select node was...
- `pagemenu_motion` (function) `gui/bui_shared.h:1089` `int pagemenu_motion(browser_window *w, double x, double y);`
- `pagemenu_key` (function) `gui/bui_shared.h:1090` `int pagemenu_key(browser_window *w, xkb_keysym_t sym);`
- `pagemenu_paint` (function) `gui/bui_shared.h:1091` `void pagemenu_paint(cairo_t *cr, browser_window *w);`
- `image_at_point` (function) `gui/bui_shared.h:1093` `const rd_block *image_at_point(browser_window *w, double px, double py);` -- /* --- The right-click menu (bui_pagemenu.c, spec/page_menu.md) --- void pagemenu_open(browser_window *w, double x...
- `field_focus` (function) `gui/bui_shared.h:1095` `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);` -- void pagemenu_open(browser_window *w, double x, double y, int force);   /* the right button went down void...
- `clipboard_copy` (function) `gui/bui_shared.h:1096` `void clipboard_copy(browser_window *w);`
- `clipboard_cut` (function) `gui/bui_shared.h:1097` `void clipboard_cut(browser_window *w);`
- `clipboard_paste` (function) `gui/bui_shared.h:1098` `void clipboard_paste(browser_window *w);`
- `save_url_as` (function) `gui/bui_shared.h:1100` `void save_url_as(browser_window *w, const char *url);` -- int  pagemenu_shown(const browser_window *w); /* Each returns 1 when the open menu took the event. int...
- `ext_menu_clicked` (function) `gui/bui_shared.h:1104` `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);` -- int  pagemenu_key(browser_window *w, xkb_keysym_t sym); void pagemenu_paint(cairo_t *cr, browser_window *w); /* The...

## gui/bui_stack.c
Depends on: `gui/bui_shared.h`
- `ov_box_bounds` (function) `gui/bui_stack.c:19` `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)` -- Fills *out (x/top/w/h only) with the UNION of every rc_box fragment carrying block_id bid, returning 1 if any exists.
- `ov_content_rect` (function) `gui/bui_stack.c:62` `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,
                            do...` -- Computes the PADDING-box rect (in page coords: y, x, w, h) of a box: the region overflow clips to (CSS Overflow 3...
- `ov_clip_to` (function) `gui/bui_stack.c:78` `static void ov_clip_to(cairo_t *cr, const pv_box_def *d, double bw, double bh,
                  ...` -- Clips to the padding edge (cx, cy, cw, ch) of a box whose border box is bw x bh.
- `rows` (function) `gui/bui_stack.c:93` `* RC_IMAGE rows (see its declaration);`
- `fragment` (function) `gui/bui_stack.c:94` `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using
 * blk->block_id alo...`
- `ov_reconcile_at` (function) `gui/bui_stack.c:113` `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,
                      ...` -- Reconciles the cairo overflow clip stack: pops clips that are no longer ancestors of block_id (common-prefix rule)...
- `ov_reconcile` (function) `gui/bui_stack.c:157` `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int blo...`
- `box_forms_stacking_context` (function) `gui/bui_stack.c:167` `int box_forms_stacking_context(const pv_box_def *def)` -- Does this box need its own offscreen compositing group?
- `bui_blend_operator` (function) `gui/bui_stack.c:203` `static cairo_operator_t bui_blend_operator(int mix_blend)` -- Maps CSS mix-blend-mode to the Cairo compositing operator used when a box's offscreen group is blended back over its...
- `bui_gaussian_blur_surface` (function) `gui/bui_stack.c:231` `static void bui_gaussian_blur_surface(cairo_t *cr, cairo_surface_t *surf, double sigma)`
- `bui_paint_backdrop_blur` (function) `gui/bui_stack.c:261` `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                                ...` -- backdrop-filter: blur (2026-07-19, glassmorphism v1).
- `bui_mask_ref_rect` (function) `gui/bui_stack.c:317` `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` -- The layout rect (x, y, w, h) and rc_box of box `ref`, found among the in-flow boxes or the * positioned ones; 0 when...
- `bui_build_mask` (function) `gui/bui_stack.c:333` `static cairo_surface_t *bui_build_mask(cairo_t *cr, const pv_box_def *def, const rc_box *bx_in,
 ...`
- `bui_pop_group_composite` (function) `gui/bui_stack.c:462` `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, d...` -- Composites the currently-pushed group back onto cr using def's opacity/mix-blend (the group must already be open via...
- `corner` (function) `gui/bui_stack.c:494` `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);`
- `made` (function) `gui/bui_stack.c:530` `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...`
- `the` (function) `gui/bui_stack.c:634` `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...`
- `limits` (function) `gui/bui_stack.c:680` `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box
 * grouped this w...`
- `fill` (function) `gui/bui_stack.c:714` `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...`
- `paint_box_and_direct_rows` (function) `gui/bui_stack.c:725` `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
              ...` -- (blk->block_id match), together, when the box forms a stacking context -- so a translucent/blended box's background...
- `box_transform_matrix` (function) `gui/bui_stack.c:760` `&& box_transform_matrix(def, left + bx->x, origin + bx->top, bx->w, bx->h, &m);`
- `bui_group_end` (function) `gui/bui_stack.c:819` `bui_group_end(cr, w, group, bx, left, origin,
                             &(bui_mask_ctx)`
- `compositing` (function) `gui/bui_stack.c:835` `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...`
- `pinned_dy_at` (function) `gui/bui_stack.c:876` `double pinned_dy_at(const browser_window *w, int box_index, double pin)` -- The scroll a viewport-pinned box adds back to the page origin in this frame: the window's pin_dy for a box...
- `pinned_dy` (function) `gui/bui_stack.c:881` `static double pinned_dy(const browser_window *w, int box_index)`
- `sub_defer_root` (function) `gui/bui_stack.c:888` `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` -- The outermost box between `box` (inclusive) and `anchor` (exclusive) that is an in-flow positioned box with a...
- `box_within` (function) `gui/bui_stack.c:901` `int box_within(const rd_doc *doc, int box, int root)`
- `paint_oof_sub` (function) `gui/bui_stack.c:927` `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                       ...` -- only_root < 0: the whole sub-layout, except (when the layer is collecting, sub_defer_on) the * positive-z subtrees...
- `paint_positioned_one` (function) `gui/bui_stack.c:1003` `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
                   ...`
- `paint_positioned_placed` (function) `gui/bui_stack.c:1041` `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,
         ...` -- /* The ancestors' transforms move this box too: what is on screen is judged after them. cairo_matrix_t above, undo =...
- `box` (function) `gui/bui_stack.c:1176` `* content belongs to that box (painted by its own positioned entry). */
    if (sub == NULL)`
- `paint_owned_negz` (function) `gui/bui_stack.c:1292` `void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left,
          ...` -- Paints the negative-z positioned boxes owned by stacking-context box `owner`, right after * that box's own...
- `paint_nested_children` (function) `gui/bui_stack.c:1308` `void paint_nested_children(cairo_t *cr, browser_window *w,
                                   con...` -- R6: recursively paints child boxes of `parent_id` that form stacking contexts, inside the parent's already-open...
- `bui_group_end` (function) `gui/bui_stack.c:1331` `bui_group_end(cr, w, group, &L->boxes[j], left, origin,
                                    &(bui...`

## gui/bui_sticky.c
Depends on: `gui/bui_shared.h`
- `carried` (function) `gui/bui_sticky.c:19` `static double carried(const stick_ctx *c, int bid)` -- #include "bui_shared.h" #include <math.h> #include <stdlib.h> typedef struct stick_ctx { const rd_doc *doc; double...
- `box_of` (function) `gui/bui_sticky.c:30` `static const rc_box *box_of(const rc_layout *S, int bid)`
- `scrollport` (function) `gui/bui_sticky.c:38` `static int scrollport(const rd_doc *doc, const rc_layout *S, const pv_box_def *d, double view[2])` -- The scrollport of sticky box `d` in S's coordinates: its nearest scroll container, else the window (`view`, in the...
- `inset_px` (function) `gui/bui_sticky.c:61` `static double inset_px(int px, int pct, double h)` -- if (bx != NULL && bx->scroll_max > 0.0) { view[0] = bx->top + box_edge_px(bx->bord_tw); view[1] = bx->top + bx->h...
- `settle` (function) `gui/bui_sticky.c:66` `static void settle(const browser_window *w, stick_ctx *c, rc_layout *L, rc_layout *S, double dy,
...`
- `sticky_apply` (function) `gui/bui_sticky.c:90` `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h)`

## gui/bui_tabs.c
Depends on: `gui/bui_shared.h`
- `load_settings_page` (function) `gui/bui_tabs.c:12` `static void load_settings_page(browser_window *w, const char *query)` -- bui_tabs — navigation entry (do_load), the tab strip state and the frame painting entry that composes chrome and...
- `arrives` (function) `gui/bui_tabs.c:29` `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
- `strcmp` (function) `gui/bui_tabs.c:111` `&& strcmp(auth_host_buf, w->auth_host) != 0)`
- `resolve` (function) `gui/bui_tabs.c:178` `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...`
- `tab_save` (function) `gui/bui_tabs.c:227` `void tab_save(browser_window *w)` -- Parks the active tab's live state into its slot (a shallow move: the slot and the live fields briefly alias the same...
- `tab_restore` (function) `gui/bui_tabs.c:257` `void tab_restore(browser_window *w)` -- The page's JS realm moves with its tab (spec/popup_link.md 1): a full move, the window * keeps none of it.
- `free_live_page` (function) `gui/bui_tabs.c:285` `static void free_live_page(browser_window *w)` -- w->conn_known = c->conn_known; w->conn_downgrade = c->conn_downgrade; memcpy(w->conn_tls, c->conn_tls, sizeof...
- `tab_ctx_release` (function) `gui/bui_tabs.c:296` `void tab_ctx_release(tab_ctx *c)` -- } /* Frees the LIVE page's owned state (used when closing the foreground tab). static void...
- `tab_show_ready` (function) `gui/bui_tabs.c:325` `static void tab_show_ready(browser_window *w)` -- if (c->bg_images[i].surface != NULL) cairo_surface_destroy(c->bg_images[i].surface); free(c->bg_images[i].url); }...
- `tab_switch` (function) `gui/bui_tabs.c:334` `void tab_switch(browser_window *w, int idx)` -- browser_free(&c->bs); memset(c, 0, sizeof *c); } /* The tab just brought to the foreground finished loading while...
- `tab_new_as` (function) `gui/bui_tabs.c:361` `void tab_new_as(browser_window *w, const char *url, uint32_t uid)`
- `uitab_close` (function) `gui/bui_tabs.c:406` `void uitab_close(browser_window *w, int idx)`
- `chrome_of` (function) `gui/bui_tabs.c:463` `chl_layout chrome_of(const browser_window *w)` -- browser_set_url_bar(&w->bs, (u != NULL) ? u : ""); w->menu_open = 0; w->url_bar_focused = 0; tab_show_ready(w); }...
- `tab_move` (function) `gui/bui_tabs.c:476` `void tab_move(browser_window *w, int from, int to)` -- Moves tab `from` to slot `to`; the others shift (chl_move_index is the one remapping).
- `tab_title` (function) `gui/bui_tabs.c:503` `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` -- void tab_drag_motion(browser_window *w) { if (!w->tab_dragging) { if (fabs(w->ptr_x - w->tab_press_x) <...
- `tabbar_top` (function) `gui/bui_tabs.c:523` `static double tabbar_top(const browser_window *w)` -- Top of the tab strip: directly under the client-side titlebar (or at the surface * top under server-side decorations).
- `toolbar_top` (function) `gui/bui_tabs.c:530` `double toolbar_top(const browser_window *w)` -- Top of the toolbar: under the tab strip, which is always reserved.
- `content_geometry` (function) `gui/bui_tabs.c:534` `void content_geometry(const browser_window *w, double *top, double *height)`
- `page_side` (function) `gui/bui_tabs.c:564` `static double page_side(const browser_window *w, int side)`
- `content_margin_x` (function) `gui/bui_tabs.c:568` `double content_margin_x(const browser_window *w)`
- `content_margins_x` (function) `gui/bui_tabs.c:579` `static double content_margins_x(const browser_window *w)` -- return (w->doc != NULL) ?
- `root_cap` (function) `gui/bui_tabs.c:584` `double root_cap(const rd_doc *doc)`
- `content_width` (function) `gui/bui_tabs.c:589` `double content_width(const browser_window *w)`
- `html_center_offset` (function) `gui/bui_tabs.c:599` `double html_center_offset(const browser_window *w)`
- `content_left` (function) `gui/bui_tabs.c:609` `double content_left(const browser_window *w)`
- `scrollbar_metrics` (function) `gui/bui_tabs.c:617` `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
                ...` -- Geometry of the vertical scrollbar in surface coordinates, plus the current thumb position.
- `scrollbar_drag_to` (function) `gui/bui_tabs.c:645` `void scrollbar_drag_to(browser_window *w)` -- Maps the current pointer Y (less the grab offset) to a scroll offset while the * thumb is being dragged, then repaints.
- `scrollbar_hot` (function) `gui/bui_tabs.c:661` `int scrollbar_hot(const browser_window *w)` -- if (!scrollbar_metrics(w, &tx, &ty, &trh, &thy, &thh)) return; double content_top, content_h; content_geometry(w...
- `draw_scrollbar` (function) `gui/bui_tabs.c:669` `void draw_scrollbar(cairo_t *cr, browser_window *w)` -- Over the page, taking no width from it (as Firefox does here): a thin mark of where one is, which * opens into a...
- `chrome_hot_at` (function) `gui/bui_tabs.c:712` `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` -- The chrome part under (px, py), packed with its tab (ui_hot).
- `hot_actionable` (function) `gui/bui_tabs.c:724` `int hot_actionable(const browser_window *w, ui_hot hot)` -- A hovered chrome part is "actionable" (gets the hand cursor) when clicking it would * do something: Back/Forward...
- `menu_layout_of` (function) `gui/bui_tabs.c:736` `am_layout menu_layout_of(const browser_window *w)` -- The application menu's geometry (spec/app_menu.md): one am_layout for the painter, * the pointer and the keyboard...

## gui/bui_text.c
Depends on: `gui/bui_shared.h`
- `rc_float_bottom` (function) `gui/bui_text.c:12` `double rc_float_bottom(const rc_state *s)` -- bui_text — text primitives of the content layout: fonts, shaped slices, fragments, the open line, float exclusions...
- `rc_float_clear` (function) `gui/bui_text.c:21` `void rc_float_clear(rc_state *s)` -- Ends the float context: drops every exclusion and moves cur_top below the tallest one.
- `rc_float_clear_side` (function) `gui/bui_text.c:31` `int rc_float_clear_side(rc_state *s, int clear, double margin)`
- `rc_clear_before` (function) `gui/bui_text.c:57` `void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_b...` -- The empty elements before run b (rd_block.clear_before) cleared the floats above it: the boxes b is * not in end...
- `rc_float_band` (function) `gui/bui_text.c:68` `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail,
        ...` -- The empty elements before run b (rd_block.clear_before) cleared the floats above it: the boxes b is * not in end...
- `rc_float_next` (function) `gui/bui_text.c:81` `double rc_float_next(const rc_state *s, double y)` -- /* What the live floats take from the sides of [ctx_left, ctx_left + avail) over [y, y + h). void...
- `rc_float_refresh` (function) `gui/bui_text.c:93` `static void rc_float_refresh(rc_state *s, double line_h)` -- Recomputes the open line's float insets for its own cur_top, discarding exclusions the flow has already passed.
- `rc_float_fit_line` (function) `gui/bui_text.c:122` `static void rc_float_fit_line(rc_state *s, double line_h)` -- CSS 2.1 9.5: "if there is not enough horizontal room for the line box beside the float, it is shifted downward until...
- `line_limit` (function) `gui/bui_text.c:137` `double line_limit(const rc_state *s, double content_w)` -- The right edge available to the open line: the block's content width minus what a float steals from the right at...
- `rc_free` (function) `gui/bui_text.c:145` `void rc_free(rc_layout *L)`
- `rc_add_box` (function) `gui/bui_text.c:169` `rc_box *rc_add_box(rc_layout *L)`
- `rc_add_frag` (function) `gui/bui_text.c:183` `rc_frag *rc_add_frag(rc_layout *L)`
- `rc_add_row` (function) `gui/bui_text.c:198` `rc_row *rc_add_row(rc_layout *L)`
- `family_face` (function) `gui/bui_text.c:214` `static const char *family_face(int family)` -- Maps an author font-family bucket (css_font_family) to a Cairo toy-font family. * The engine matches no exact...
- `HarfBuzz` (function) `gui/bui_text.c:225` `* descriptor via HarfBuzz (text_shape);`
- `content_font_ex` (function) `gui/bui_text.c:236` `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
                ...` -- Selects the slice font: the toy face (for the fallback path and chrome) plus the HarfBuzz descriptor the shapers...
- `sites` (function) `gui/bui_text.c:249` `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
- `content_font` (function) `gui/bui_text.c:258` `void content_font(cairo_t *cr, double size, int bold, int italic, int family,
                   ...`
- `set_rgb_alpha` (function) `gui/bui_text.c:265` `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` -- Sets the source color, applying an author opacity (0..100) as an alpha when set * (-1 = fully opaque).
- `utf8_clen` (function) `gui/bui_text.c:274` `size_t utf8_clen(const char *s, size_t n)` -- Bytes in the UTF-8 cluster starting at s[0] (1 for a stray/continuation byte), * clamped to n.
- `draw_slice` (function) `gui/bui_text.c:307` `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` -- Draws a text slice at (x, baseline) in the current content font/source.
- `frag_styled` (function) `gui/bui_text.c:325` `int frag_styled(const rc_frag *f)` -- True if a fragment needs the per-cluster path (text-transform other than none/unset, or a non-zero letter-spacing).
- `styled_advance` (function) `gui/bui_text.c:332` `double styled_advance(cairo_t *cr, const rc_frag *f)` -- Advance (px) of a fragment's text under its text-transform + letter-spacing.
- `styled_draw` (function) `gui/bui_text.c:354` `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` -- Draws a fragment's text starting at (x, baseline) under its text-transform + * letter-spacing.
- `block_style` (function) `gui/bui_text.c:377` `void block_style(const ui_theme *th, const rd_block *b,
                        double *size, int...`
- `block_margins` (function) `gui/bui_text.c:405` `void block_margins(const ui_theme *th, const rd_block *b,
                          double cb_w, ...` -- cb_w is the containing block's content width: a PERCENTAGE vertical margin * resolves against it, not against any...
- `slice_box_side` (function) `gui/bui_text.c:438` `static void slice_box_side(rc_box *bx, int right)` -- `box-decoration-break: slice` (CSS Fragmentation 5.4): the side a line break cut has no border, padding * or round...
- `area` (function) `gui/bui_text.c:453` `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
- `leave_inline_box` (function) `gui/bui_text.c:513` `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
- `atoms_extend_line` (function) `gui/bui_text.c:542` `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...` -- A sized inline-block is part of the line box (CSS 2.1 10.8): the line grows to hold it, above the baseline for an...
- `line_owner` (function) `gui/bui_text.c:621` `static int line_owner(const rc_layout *L, const rc_state *s)` -- The box around every fragment of the line: the first fragment's, or the parent of the outermost * inline-level box...
- `flush_line` (function) `gui/bui_text.c:632` `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
- `open_line_height` (function) `gui/bui_text.c:716` `double open_line_height(const rc_state *s, const ui_theme *th)` -- Height the currently open line WILL have when it flushes (same formula flush_line uses): an out-of-flow static...
- `break_line` (function) `gui/bui_text.c:731` `void break_line(rc_layout *L, rc_state *s, const ui_theme *th)`
- `open_line` (function) `gui/bui_text.c:773` `void open_line(rc_layout *L, rc_state *s)`
- `it` (function) `gui/bui_text.c:783` `* it (a default strut for an atom): a gap lower than the line, between two floats, does not * hold it. */...`
- `flow_emit_frag` (function) `gui/bui_text.c:793` `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                        ...`
- `flow_smallcaps_word` (function) `gui/bui_text.c:870` `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                              ...` -- One word under synthesized small caps (spec/text_case.md): its lowercase runs are capitals at TC_SMALLCAPS_SCALE of...

## gui/bui_textsel.c
Depends on: `gui/bui_shared.h`, `include/text_select.h`
- `by_text` (function) `gui/bui_textsel.c:40` `static int by_text(const void *a, const void *c)`
- `is_text` (function) `gui/bui_textsel.c:45` `static int is_text(const rd_block *b)`
- `drop_blocks` (function) `gui/bui_textsel.c:49` `static void drop_blocks(struct text_sel *t)`
- `drop_text` (function) `gui/bui_textsel.c:57` `static void drop_text(struct text_sel *t)`
- `textsel_free` (function) `gui/bui_textsel.c:63` `void textsel_free(browser_window *w)`
- `keep_text` (function) `gui/bui_textsel.c:72` `static void keep_text(struct text_sel *t)` -- free(t->text); t->text = NULL; t->tlen = 0; } void textsel_free(browser_window *w) { if (w->tsel == NULL) return...
- `synced` (function) `gui/bui_textsel.c:89` `static struct text_sel *synced(browser_window *w)` -- t->on = 0; if (!txs_order(&t->sel, &s, &e) || s.block >= t->n) return; size_t need = txs_text(t->b, t->n, s, e...
- `block_of` (function) `gui/bui_textsel.c:143` `static size_t block_of(const struct text_sel *t, const char *addr)` -- } else { t->on = t->down = 0; drop_text(t); return t; } } t->sel.anchor = back ? e : s; t->sel.focus = back ? s : e...
- `source_of` (function) `gui/bui_textsel.c:157` `static const char *source_of(const rc_frag *f, size_t *len)` -- static size_t block_of(const struct text_sel *t, const char *addr) { size_t lo = 0, hi = t->n; while (lo < hi) {...
- `piece_room` (function) `gui/bui_textsel.c:164` `static int piece_room(pieces *q)`
- `collect` (function) `gui/bui_textsel.c:177` `static void collect(const struct text_sel *t, const rc_layout *L, double left, double origin,
   ...` -- static int piece_room(pieces *q) { if (q->n < q->cap) return 1; size_t cap = q->cap ? q->cap * 2 : 256; txs_piece *p...
- `bytes_before` (function) `gui/bui_textsel.c:204` `static size_t bytes_before(cairo_t *cr, const rc_frag *f, double dx)` -- if (f->text[j] == ' ') jdx += jgap; if (f->hidden || f->repl != NULL || f->text == NULL || f->len == 0) continue...
- `pos_at` (function) `gui/bui_textsel.c:222` `static int pos_at(browser_window *w, double px, double py, int exact, txs_pos *out)` -- double was = 0.0; for (size_t at = 0; at < f->len;) { size_t next = at + utf8_clen(f->text + at, f->len - at)...
- `textsel_over_text` (function) `gui/bui_textsel.c:255` `int textsel_over_text(browser_window *w, double x, double y)`
- `textsel_text` (function) `gui/bui_textsel.c:260` `const char *textsel_text(browser_window *w, size_t *len)`
- `tell_page` (function) `gui/bui_textsel.c:269` `static void tell_page(browser_window *w)` -- Tells the page what the user selected (getSelection, selectionchange): the characters and some * before them, never...
- `textsel_clear` (function) `gui/bui_textsel.c:293` `void textsel_clear(browser_window *w)`
- `textsel_cancel_press` (function) `gui/bui_textsel.c:303` `void textsel_cancel_press(browser_window *w)` -- t->told = t->on; input_post(w, &it); } void textsel_clear(browser_window *w) { struct text_sel *t = w->tsel; if (t...
- `textsel_all` (function) `gui/bui_textsel.c:307` `void textsel_all(browser_window *w)`
- `extend_to` (function) `gui/bui_textsel.c:318` `static void extend_to(struct text_sel *t, txs_pos p)` -- if (w->tsel != NULL && w->tsel->down) { w->tsel->down = 0; textsel_clear(w); } } void textsel_all(browser_window *w)...
- `textsel_press` (function) `gui/bui_textsel.c:327` `void textsel_press(browser_window *w, double x, double y, int shift)`
- `textsel_motion` (function) `gui/bui_textsel.c:357` `int textsel_motion(browser_window *w, double x, double y)`
- `textsel_release` (function) `gui/bui_textsel.c:372` `int textsel_release(browser_window *w)`
- `textsel_step` (function) `gui/bui_textsel.c:381` `int textsel_step(browser_window *w)` -- redraw(w); } return 1; } int textsel_release(browser_window *w) { struct text_sel *t = w->tsel; if (t == NULL ||...
- `textsel_sync` (function) `gui/bui_textsel.c:395` `void textsel_sync(browser_window *w)`
- `textsel_paint_frag` (function) `gui/bui_textsel.c:400` `void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
                 ...` -- double past = w->ptr_y < top ? w->ptr_y - top : w->ptr_y > top + h - 1.0 ? w->ptr_y - top - h + 1.0 : 0.0; double to...

## gui/bui_theme.c
Depends on: `gui/browser_ui_internal.h`, `include/css.h`, `include/css_color.h`
- `ui_theme_default` (function) `gui/bui_theme.c:15` `ui_theme ui_theme_default(void)` -- bui_theme — presentation palettes for the Wayland/Cairo GUI.
- `ui_theme_dark` (function) `gui/bui_theme.c:92` `ui_theme ui_theme_dark(void)` -- Dark reading palette.
- `ui_theme_sepia` (function) `gui/bui_theme.c:138` `ui_theme ui_theme_sepia(void)` -- Sepia reading palette: warm paper background and dark-brown ink, easier on the eyes for long-form text.
- `ui_theme_for` (function) `gui/bui_theme.c:190` `ui_theme ui_theme_for(int mode)` -- t.menu_bg        = (ui_rgb){ 0.95, 0.90, 0.80 }; t.menu_border    = (ui_rgb){ 0.55, 0.46, 0.32 }; t.menu_text      =...
- `rgb_from_packed` (function) `gui/bui_theme.c:199` `ui_rgb rgb_from_packed(int packed)` -- t.scrollbar_thumb_hot = (ui_rgb){ 0.44, 0.35, 0.22 }; return t; } /* The single place that maps the theme mode to a...
- `set_rgb` (function) `gui/bui_theme.c:204` `void set_rgb(cairo_t *cr, ui_rgb c)`

## gui/bui_valign.c
Depends on: `gui/bui_shared.h`, `include/css_length.h`
- `valign_note_frag` (function) `gui/bui_valign.c:11` `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,
 ...` -- A shifted fragment never sets the line's own ascent/descent/leading: its line-height box counts * where it ends up...
- `valign_extend_line` (function) `gui/bui_valign.c:28` `void valign_extend_line(const rc_state *s, double *h, double *baseline_off)` -- : fe->ascent + fe->descent + 2.0 * half_gap; double half = (lead - fe->ascent - fe->descent) / 2.0; double up =...
- `valign_place_line` (function) `gui/bui_valign.c:44` `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off)` -- The line box is final: the fragments that hang from its edges get their shift, and the ones * inside a raised atom...
- `valign_half_ex` (function) `gui/bui_valign.c:61` `double valign_half_ex(const rc_state *s)` -- Half the x-height `middle` centres on.
- `valign_raise_atom` (function) `gui/bui_valign.c:67` `void valign_raise_atom(const rc_state *s, rc_ibox *ib)` -- An atom with text stands with its first baseline on the line's unless vertical-align says * otherwise. up/down are...
- `valign_ibox_raise` (function) `gui/bui_valign.c:80` `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)` -- otherwise. up/down are its border box around that baseline, and come back moved. void valign_raise_atom(const...
- `valign_ibox_offset` (function) `gui/bui_valign.c:92` `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y)` -- position:relative of an inline-level box and of the ones it sits in (CSS 2.1 9.4.3): the rect is * painted off its...
- `valign_offset_line` (function) `gui/bui_valign.c:104` `void valign_offset_line(rc_layout *L, const rc_state *s)` -- position:relative of an inline-level box and of the ones it sits in (CSS 2.1 9.4.3): the rect is * painted off its...
- `valign_in_atom` (function) `gui/bui_valign.c:125` `int valign_in_atom(const rc_state *s)` -- An atom directly inside another one (an icon in a button) is a line of THAT box: it sets the * outer baseline (CSS...

## gui/bui_webreq.c
Depends on: `gui/bui_shared.h`, `include/freedom_config.h`
- `ext_gate_set` (function) `gui/bui_webreq.c:19` `void ext_gate_set(xh_group *g)`
- `frame_of` (function) `gui/bui_webreq.c:26` `static int frame_of(const char *url)` -- A frame has no number of its own on the network side: its document's address names it, so every * request of one...
- `same_document` (function) `gui/bui_webreq.c:33` `static int same_document(const char *a, const char *b)` -- A frame has no number of its own on the network side: its document's address names it, so every * request of one...
- `describe` (function) `gui/bui_webreq.c:38` `static wr_request describe(ext_req *q, int status)`
- `ask_wait` (function) `gui/bui_webreq.c:57` `static unsigned ask_wait(void)`
- `ext_request_ask` (function) `gui/bui_webreq.c:63` `wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap)`
- `ext_request_done` (function) `gui/bui_webreq.c:70` `void ext_request_done(ext_req *q, int status)`
- `ext_request_headers` (function) `gui/bui_webreq.c:76` `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...`
- `hop_ends` (function) `gui/bui_webreq.c:106` `static int hop_ends(ext_hdr_ask *h, wr_verdict v, const char *method)` -- ho_merge(out, cap, ops, 0); free(now); now = ho_apply(lines, out); } r.headers = now; r.ops = NULL...
- `ext_hop` (function) `gui/bui_webreq.c:113` `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const cha...`
- `refresh` (function) `gui/bui_webreq.c:155` `static void refresh(char **field, const char *lines, const char *name)` -- if (v != WR_PASS) h->by = (uint16_t)d.ext; if (v == WR_PASS) { ext_req q = *h->q; q.url = to; q.method = method; v =...
- `ext_response_judge` (function) `gui/bui_webreq.c:162` `wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap)`
- `ext_request_file` (function) `gui/bui_webreq.c:193` `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const cha...`

## gui/bui_window.h
Depends on: `gui/browser_ui_internal.h`, `include/about_page.h`, `include/anchor.h`, `include/app_menu.h`, `include/audio_sink.h`, `include/block_flow.h`, `include/blur_cache.h`, `include/box_blur.h`, `include/box_hit.h`, `include/box_style.h`, `include/box_tree.h`, `include/browser.h`, `include/cached_fetch.h`, `include/canvas_text.h`, `include/compositor.h`, `include/css.h`, `include/css_color.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_values.h`, `include/data_url.h`, `include/doc_title.h`, `include/download.h`, `include/exact_key.h`, `include/ext_api.h`, `include/ext_host.h`, `include/ext_inject.h`, `include/ext_install.h`, `include/ext_msg.h`, `include/fb_cmdline.h`, `include/fb_panes.h`, `include/find_text.h`, `include/form.h`, `include/frame_broker.h`, `include/frame_clock.h`, `include/frame_host.h`, `include/freebug.h`, `include/group_index.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/hostedit.h`, `include/identity.h`, `include/image_decode.h`, `include/image_loader.h`, `include/img_memo.h`, `include/inner_scroll.h`, `include/js_policy.h`, `include/lazy_load.h`, `include/line_break.h`, `include/link_nav.h`, `include/load_status.h`, `include/mask_cache.h`, `include/media_decoder.h`, `include/media_frames.h`, `include/mse_player.h`, `include/msg_port.h`, `include/nav_token.h`, `include/net_realm.h`, `include/page_load.h`, `include/pdf_export.h`, `include/popup_link.h`, `include/prefetch.h`, `include/prefs.h`, `include/profile.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/select_menu.h`, `include/settings_page.h`, `include/shm_slots.h`, `include/smooth_scroll.h`, `include/svg_paint.h`, `include/svg_render.h`, `include/tab.h`, `include/table_layout.h`, `include/text_case.h`, `include/text_shape.h`, `include/textfield.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/video_controls.h`, `include/video_pick.h`, `include/web_storage.h`, `include/webcaps.h`, `include/webext.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_guard.h`, `include/ws_hub.h`, `include/zoom.h`
Imported by: `gui/bui_layout.h`
- `fields` (function) `gui/bui_window.h:294` `* fields (so the 200+ render/event call sites stay unchanged);`
- `landed` (function) `gui/bui_window.h:526` `* yet when the document landed (spec/anchor.md);`
- `delay` (function) `gui/bui_window.h:543` `* timer delay (tab_page.next_timer_ms);`
- `main` (function) `gui/bui_window.h:739` `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...`

## gui/bui_xform.c
Depends on: `gui/bui_shared.h`
- `box_is_transformed` (function) `gui/bui_xform.c:13` `int box_is_transformed(const pv_box_def *d)`
- `bui_skew_tan` (function) `gui/bui_xform.c:35` `static double bui_skew_tan(double deg)` -- transform (M1.2 translate; M1.2b scale/rotate; M1.2c skew + origin): builds the box's full 2D affine transform...
- `box_transform_matrix` (function) `gui/bui_xform.c:42` `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,
                     ...`
- `flow_matrix` (function) `gui/bui_xform.c:102` `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left,
     ...` -- The matrix the transforms of box `id` and of the boxes around it (up to `stop`, exclusive; -1 = the page) put on...
- `cull_band` (function) `gui/bui_xform.c:128` `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)` -- The visible band [*y, *y + *h) as content painted under m sees it: the bounding box of the viewport taken back...
- `flow_span_shown` (function) `gui/bui_xform.c:144` `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left,
 ...` -- Whether the span [y, y + h) of box `id`, grown by `ink`, shows in the band [top, top + band_h) once * the transforms...
- `positioned_matrix` (function) `gui/bui_xform.c:156` `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
     ...` -- The transform paint_positioned_one puts on positioned box pb (its ancestors', then its own when it forms a group)...
- `positioned_unproject` (function) `gui/bui_xform.c:175` `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
  ...` -- Maps the window point (*px, *py) into positioned box pb's untransformed layout space, so a hit lands on * what is...
- `frag_matrix` (function) `gui/bui_xform.c:188` `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f,
 ...` -- The transforms a fragment has beyond its row's: those of the inline-level boxes it sits in, up to * the box that...
- `flow_unproject` (function) `gui/bui_xform.c:201` `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left,
  ...` -- Maps (*px, *py) into the space box `id`'s content was laid out in, back through its transforms and * those around it...

## gui/freedom_view.c
Depends on: `include/html_parse.h`, `include/ui.h`
- `main` (function) `gui/freedom_view.c:37` `int main(int argc, char **argv)`

## gui/ui_render.c
Depends on: `include/freedom_config.h`, `include/ui.h`
- `sanitize_utf8_inplace` (function) `gui/ui_render.c:39` `static void sanitize_utf8_inplace(char *s)` -- Rewrites s in place to well-formed UTF-8, replacing any byte that is not part of a valid sequence with '?'....
- `button_rects` (function) `gui/ui_render.c:107` `static void button_rects(const ui_window *w, double *min_x, double *max_x, double *close_x)` -- int    use_csd;    /* draw our own titlebar/controls (compositor has no SSD) int    maximized; double ptr_x, ptr_y...
- `buffer_release` (function) `gui/ui_render.c:115` `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
- `destroy_buffer` (function) `gui/ui_render.c:122` `static void destroy_buffer(ui_window *w)`
- `ensure_buffer` (function) `gui/ui_render.c:128` `static int ensure_buffer(ui_window *w)`
- `paint` (function) `gui/ui_render.c:159` `static void paint(ui_window *w)`
- `redraw` (function) `gui/ui_render.c:245` `static void redraw(ui_window *w)`
- `wm_base_ping` (function) `gui/ui_render.c:260` `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
- `xdg_surface_configure` (function) `gui/ui_render.c:266` `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
- `toplevel_configure` (function) `gui/ui_render.c:274` `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
- `toplevel_close` (function) `gui/ui_render.c:283` `static void toplevel_close(void *data, struct xdg_toplevel *t)`
- `deco_configure` (function) `gui/ui_render.c:294` `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)` -- The compositor tells us the actual decoration mode it granted.
- `ptr_enter` (function) `gui/ui_render.c:305` `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
- `ptr_leave` (function) `gui/ui_render.c:312` `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
- `ptr_motion` (function) `gui/ui_render.c:315` `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
- `ptr_button` (function) `gui/ui_render.c:322` `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...` -- ui_window *w = (ui_window *)d; w->ptr_x = wl_fixed_to_double(x); w->ptr_y = wl_fixed_to_double(y); } static void...
- `ptr_axis` (function) `gui/ui_render.c:344` `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
- `seat_caps` (function) `gui/ui_render.c:367` `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
- `seat_name` (function) `gui/ui_render.c:376` `static void seat_name(void *d, struct wl_seat *s, const char *name)`
- `registry_global` (function) `gui/ui_render.c:383` `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
- `registry_remove` (function) `gui/ui_render.c:401` `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
- `ui_run_text_view` (function) `gui/ui_render.c:410` `ui_status ui_run_text_view(const char *title, const char *text, size_t text_len)`

## include/about_page.h
Imported by: `fuzz/fuzz_settings_page.c`, `gui/bui_window.h`, `src/about_page.c`, `src/browser.c`, `tests/test_about_page.c`
- `ab_query_len` (function) `include/about_page.h:28` `unsigned long ab_query_len(const char *query);` -- Classifies url (case-insensitive name).
- `ab_canonical` (function) `include/about_page.h:31` `const char *ab_canonical(ab_page p);` -- Classifies url (case-insensitive name).

## include/addon_api.h
Imported by: `fuzz/fuzz_ext_prompt.c`, `gui/bui_addons.c`, `src/addon_api.c`, `src/js_addons.c`, `tests/test_ext_prompt.c`
- `aap_origin_ok` (function) `include/addon_api.h:32` `int aap_origin_ok(const char *url);` -- #define AAP_URL_MAX   2048u #define AAP_HASH_HEX  64u typedef enum aap_verb { AAP_NONE = 0, AAP_GET, AAP_INSTALL...
- `aap_parse` (function) `include/addon_api.h:35` `int aap_parse(const char *data, size_t len, aap_req *out);` -- typedef enum aap_verb { AAP_NONE = 0, AAP_GET, AAP_INSTALL, AAP_ENABLE, AAP_UNINSTALL } aap_verb; typedef struct...

## include/anchor.h
Depends on: `include/dom.h`, `include/js_geom.h`
Imported by: `fuzz/fuzz_anchor.c`, `gui/bui_window.h`, `src/anchor.c`, `src/tab_internal.h`, `tests/test_anchor.c`, `tests/test_tab.c`
- `fit` (function) `include/anchor.h:35` `* result does not fit (out is then "" when cap > 0). */ size_t anc_percent_decode(const char *in, char *out, size_t...`
- `anc_collect` (function) `include/anchor.h:50` `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, size_t cap, size_t *nsub);` -- Writes target and its element subtree in preorder (*nsub handles), then the elements that follow the subtree in tree...
- `anc_target_top` (function) `include/anchor.h:57` `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub, double *top);` -- The document offset of the target from a FINISHED geometry table (jg_finish): the smallest y among the rects of h[0...
- `anc_target_box` (function) `include/anchor.h:63` `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub, double *top, double *bottom);` -- As anc_target_top, plus the target's bottom: the largest y + h among the subtree's rects (= *top when the position...
- `anc_scroll_for` (function) `include/anchor.h:68` `double anc_scroll_for(double top, double max_scroll);` -- The scroll offset that puts top at the top of the viewport, clamped to * [0, max_scroll].


Next: [API_p8.md](API_p8.md)
