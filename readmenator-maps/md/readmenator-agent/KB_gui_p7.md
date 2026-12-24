# Subsystem: gui (page 7 of 8)
Previous: [KB_gui_p6.md](KB_gui_p6.md)

## gui/bui_shared.h (continued)
  - `refresh_canvas_slots` (function, line 824) `void refresh_canvas_slots(browser_window *w);`
  - `images_land` (function, line 825) `void images_land(browser_window *w);`
  - `refresh_frame_images` (function, line 826) `void refresh_frame_images(browser_window *w);`
  - `frame_view_size` (function, line 827) `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);`
  - `blit_frame_box` (function, line 828) `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh);`
  - `repaint_frames_of` (function, line 829) `void repaint_frames_of(browser_window *w, const void *engine);`
  - `export_png` (function, line 830) `void export_png(browser_window *w);`
  - `hit_layout` (function, line 831) `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int...`
  - `hit_layout_done` (function, line 833) `void hit_layout_done(rc_layout *own, int owned);`
  - `hit_scroll` (function, line 834) `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);`
  - `link_at_point` (function, line 835) `const char *link_at_point(browser_window *w, double px, double py);`
  - `video_at_point` (function, line 836) `const char *video_at_point(browser_window *w, double px, double py, const char **host_out);`
  - `cursor_at_point` (function, line 838) `int cursor_at_point(browser_window *w, double px, double py);`
  - `submit_proxy_for_box` (function, line 840) `const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);`
  - `frames_after_input` (function, line 843) `void frames_after_input(browser_window *w);`
  - `frame_press` (function, line 844) `int frame_press(browser_window *w, double px, double py);`
  - `frame_capture_move` (function, line 845) `int frame_capture_move(browser_window *w, double px, double py);`
  - `frame_hover` (function, line 846) `void frame_hover(browser_window *w, double px, double py);`
  - `frame_capture_release` (function, line 847) `int frame_capture_release(browser_window *w, double px, double py);`
  - `scroll_apply_request` (function, line 848) `int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);`
  - `url_fragment` (function, line 850) `const char *url_fragment(const char *url);`
  - `scroll_to_url_fragment` (function, line 851) `void scroll_to_url_fragment(browser_window *w);`
  - `frag_hold_check` (function, line 852) `void frag_hold_check(browser_window *w);`
  - `navigate_fragment_ex` (function, line 853) `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);`
  - `navigate_fragment` (function, line 854) `void navigate_fragment(browser_window *w, const char *fragment);`
  - `js_same_doc_fragment` (function, line 855) `const char *js_same_doc_fragment(browser_window *w, const tab_page *p);`
  - `open_internal` (function, line 856) `void open_internal(browser_window *w, const char *url);`
  - `open_link_background` (function, line 857) `void open_link_background(browser_window *w, const char *href);`
  - `set_page_url` (function, line 858) `void set_page_url(browser_window *w, const char *url);`
  - `gui_ws_emit` (function, line 859) `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);`
  - `frames_drain` (function, line 860) `void frames_drain(browser_window *w);`
  - `ws_apply_ops` (function, line 861) `void ws_apply_ops(browser_window *w, const tab_page *page);`
  - `apply_history_ops` (function, line 862) `void apply_history_ops(browser_window *w, const tab_page *page);`
  - `history_step` (function, line 863) `void history_step(browser_window *w, int steps);`
  - `tab_index_of_uid` (function, line 865) `int tab_index_of_uid(const browser_window *w, uint32_t uid);`
  - `win_enqueue` (function, line 866) `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len);`
  - `win_background_ticks` (function, line 868) `int win_background_ticks(browser_window *w, uint64_t now);`
  - `win_drain` (function, line 869) `int win_drain(browser_window *w);`
  - `ext_bg_start` (function, line 871) `void ext_bg_start(browser_window *w);`
  - `ext_bg_stop` (function, line 872) `void ext_bg_stop(browser_window *w);`
  - `ext_reload` (function, line 874) `int ext_reload(browser_window *w);`
  - `ext_storage_flush` (function, line 877) `int ext_storage_flush(browser_window *w, uint64_t now, int force);`
  - `ext_route_page` (function, line 878) `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...`
  - `ext_from_bg` (function, line 880) `void ext_from_bg(browser_window *w);`
  - `ext_tabs_sync` (function, line 881) `void ext_tabs_sync(browser_window *w);`
  - `ext_action_clicked` (function, line 882) `void ext_action_clicked(browser_window *w, size_t ext);`
  - `ext_panel_uid` (function, line 883) `uint32_t ext_panel_uid(const browser_window *w, size_t ext);`
  - `ext_action_count` (function, line 886) `int ext_action_count(const browser_window *w);`
  - `ext_grant_active` (function, line 888) `void ext_grant_active(browser_window *w, size_t ext);`
  - `ext_action_name` (function, line 889) `const char *ext_action_name(const browser_window *w, int k);`
  - `action_ext` (function, line 890) `size_t action_ext(const browser_window *w, int k);`
  - `ext_action_fill` (function, line 892) `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v);`
  - `ext_action_tip` (function, line 894) `int ext_action_tip(browser_window *w, lp_preview *p);`
  - `ext_icon_land` (function, line 896) `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf);`
  - `ext_icons_free` (function, line 897) `void ext_icons_free(browser_window *w);`
  - `ext_panel_action` (function, line 898) `int ext_panel_action(const browser_window *w);`
  - `ext_panel_open` (function, line 899) `void ext_panel_open(browser_window *w, int action);`
  - `ext_panel_close` (function, line 900) `void ext_panel_close(browser_window *w);`
  - `ext_panel_owns` (function, line 901) `int ext_panel_owns(const browser_window *w, uint32_t uid);`
  - `ext_panel_event` (function, line 902) `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);`
  - `ext_panel_timeout` (function, line 903) `int ext_panel_timeout(const browser_window *w, uint64_t now);`
  - `ext_panel_step` (function, line 904) `void ext_panel_step(browser_window *w);`
  - `ext_panel_press` (function, line 905) `int ext_panel_press(browser_window *w, double px, double py);`
  - `ext_panel_paint` (function, line 906) `void ext_panel_paint(cairo_t *cr, browser_window *w);`
  - `ext_panel_deliver` (function, line 907) `int ext_panel_deliver(browser_window *w, fetch_job *j);`
  - `ext_panel_fd` (function, line 908) `int ext_panel_fd(const browser_window *w);`
  - `ext_panel_async` (function, line 909) `void ext_panel_async(browser_window *w);`
  - `ext_panel_release` (function, line 911) `int ext_panel_release(browser_window *w, double px, double py);`
  - `ext_panel_motion` (function, line 912) `int ext_panel_motion(browser_window *w, double px, double py);`
  - `ext_panel_wheel` (function, line 913) `int ext_panel_wheel(browser_window *w, double px, double py, double delta);`
  - `ext_panel_key` (function, line 914) `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);`
  - `ext_panel_editing` (function, line 915) `int ext_panel_editing(const browser_window *w);`
  - `ext_panel_cursor` (function, line 916) `int ext_panel_cursor(const browser_window *w);`
  - `panel_launch` (function, line 918) `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh);`
  - `gui_load_free` (function, line 919) `void gui_load_free(gui_load *g);`
  - `pane_new` (function, line 924) `doc_pane *pane_new(int view_w, int view_h);`
  - `pane_free` (function, line 925) `void pane_free(doc_pane *p);`
  - `pane_set_fonts` (function, line 926) `void pane_set_fonts(doc_pane *p, pgl_fonts *f);`
  - `pane_set` (function, line 927) `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx, dom_node_id...`
  - `pane_ready` (function, line 929) `int pane_ready(const doc_pane *p);`
  - `pane_focus` (function, line 930) `void pane_focus(doc_pane *p, dom_node_id focus);`
  - `pane_caret` (function, line 932) `void pane_caret(doc_pane *p, int delta, int edge);`
  - `pane_height` (function, line 933) `int pane_height(const doc_pane *p);`
  - `pane_paint` (function, line 934) `cairo_surface_t *pane_paint(doc_pane *p);`
  - `pane_hit` (function, line 935) `void pane_hit(doc_pane *p, double x, double y, doc_hit *out);`
  - `pane_wheel` (function, line 936) `int pane_wheel(doc_pane *p, double x, double y, double delta);`
  - `pane_geometry` (function, line 937) `void pane_geometry(const doc_pane *p, jg_table *g);`
  - `doc_hit_at` (function, line 938) `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double...`
  - `paint_doc_layout` (function, line 940) `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_w...`
  - `ext_window_gone` (function, line 944) `void ext_window_gone(browser_window *w, uint32_t uid);`
  - `ext_inject_drop` (function, line 945) `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);`
  - `ext_inject_lost` (function, line 946) `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);`
  - `ext_page_index` (function, line 948) `size_t ext_page_index(const browser_window *w, const char *url);`
  - `apply_click_result` (function, line 949) `int apply_click_result(browser_window *w, tab_page *page);`
  - `focus_follow_page` (function, line 950) `void focus_follow_page(browser_window *w, dom_node_id node);`
  - `input_pump` (function, line 951) `void input_pump(browser_window *w);`
  - `input_post` (function, line 952) `void input_post(browser_window *w, iq_item *it);`
  - `key_wait_step` (function, line 953) `int key_wait_step(browser_window *w, uint64_t now);`
  - `on_tab_async` (function, line 954) `void on_tab_async(browser_window *w);`
  - `settle_page` (function, line 955) `void settle_page(browser_window *w);`
  - `dispatch_click` (function, line 956) `void dispatch_click(browser_window *w, double px, double py, int submit_node);`
  - `input_in_layout` (function, line 957) `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...`
  - `input_at_point` (function, line 960) `const rd_block *input_at_point(browser_window *w, double px, double py);`
  - `do_submit_post` (function, line 961) `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...`
  - `do_load_as` (function, line 963) `void do_load_as(browser_window *w, const char *url, nav_cause why);`
  - `save_current_page` (function, line 964) `void save_current_page(browser_window *w);`
  - `preview_drop` (function, line 965) `void preview_drop(browser_window *w);`
  - `preview_step` (function, line 966) `int preview_step(browser_window *w, uint64_t now);`
  - `deliver_fetch_result` (function, line 967) `void deliver_fetch_result(browser_window *w, fetch_job *j);`
  - `drain_fetch_results` (function, line 968) `void drain_fetch_results(browser_window *w);`
  - `click_control` (function, line 969) `void click_control(browser_window *w, const rd_block *ctl);`
  - `toggle_choice` (function, line 970) `void toggle_choice(browser_window *w, const rd_block *ctl);`
  - `submit_form` (function, line 971) `void submit_form(browser_window *w, const rd_block *rep);`
  - `submit_form_now` (function, line 972) `void submit_form_now(browser_window *w, const rd_block *rep);`
  - `toggle_reader` (function, line 973) `void toggle_reader(browser_window *w);`
  - `reopen_closed_tab` (function, line 974) `void reopen_closed_tab(browser_window *w);`
  - `open_site_panel` (function, line 975) `void open_site_panel(browser_window *w);`
  - `menu_activate` (function, line 976) `void menu_activate(browser_window *w, int row, am_part part);`
  - `site_panel_now` (function, line 977) `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);`
  - `site_panel_act` (function, line 978) `void site_panel_act(browser_window *w, sp_action a);`
  - `chrome_view_fill` (function, line 979) `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);`
  - `redraw` (function, line 981) `void redraw(browser_window *w);`
  - `update_hover` (function, line 986) `void update_hover(browser_window *w);`
  - `con_count` (function, line 987) `size_t con_count(const browser_window *w);`
  - `con_at` (function, line 988) `const fb_entry *con_at(const browser_window *w, size_t i);`
  - `con_overflow` (function, line 989) `int con_overflow(const browser_window *w);`
  - `freebug_redraw` (function, line 990) `void freebug_redraw(browser_window *w);`
  - `freebug_show` (function, line 991) `void freebug_show(browser_window *w);`
  - `freebug_toggle` (function, line 992) `void freebug_toggle(browser_window *w);`
  - `freebug_destroy` (function, line 993) `void freebug_destroy(browser_window *w);`
  - `freebug_owns_surface` (function, line 994) `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);`
  - `freebug_is_open` (function, line 995) `int freebug_is_open(const browser_window *w);`
  - `freebug_panes_invalidate` (function, line 996) `void freebug_panes_invalidate(browser_window *w);`
  - `freebug_handle_key` (function, line 997) `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);`
  - `freebug_pointer_button` (function, line 999) `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);`
  - `freebug_pointer_motion` (function, line 1001) `void freebug_pointer_motion(browser_window *w);`
  - `freebug_pointer_axis` (function, line 1002) `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);`
  - `stop_loading` (function, line 1003) `int stop_loading(browser_window *w);`
  - `load_current` (function, line 1004) `void load_current(browser_window *w);`
  - `go_omnibox` (function, line 1005) `void go_omnibox(browser_window *w);`
  - `scroll_line_px` (function, line 1006) `double scroll_line_px(const browser_window *w);`
  - `scroll_max` (function, line 1007) `double scroll_max(const browser_window *w);`
  - `scroll_goal` (function, line 1008) `double scroll_goal(browser_window *w);`
  - `scroll_animate_to_ms` (function, line 1009) `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);`
  - `scroll_animate_to` (function, line 1010) `void scroll_animate_to(browser_window *w, double target);`
  - `freebug_copy_console` (function, line 1012) `void freebug_copy_console(browser_window *w);`
  - `dispatch_js_event` (function, line 1013) `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...`
  - `dispatch_mouse_event` (function, line 1016) `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...`
  - `held` (function, line 1020) `* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id...`
  - `fip_open_bar` (function, line 1022) `void fip_open_bar(browser_window *w);`
  - `fip_close_bar` (function, line 1023) `void fip_close_bar(browser_window *w);`
  - `fip_click` (function, line 1024) `int fip_click(browser_window *w, double x, double y);`
  - `page_key_default` (function, line 1026) `void page_key_default(browser_window *w, xkb_keysym_t sym);`
  - `key_repeat_fire` (function, line 1027) `void key_repeat_fire(browser_window *w);`
  - `files_forget` (function, line 1031) `void files_forget(ui_input_state *st);`
  - `files_move` (function, line 1032) `void files_move(ui_input_state *to, ui_input_state *from);`
  - `files_press` (function, line 1033) `void files_press(browser_window *w, const rd_block *b);`
  - `files_from_page` (function, line 1034) `void files_from_page(browser_window *w, uint32_t uid, const tab_page *page);`
  - `files_form_multipart` (function, line 1035) `int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len);`
  - `files_width` (function, line 1036) `double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail);`
  - `files_paint` (function, line 1037) `void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double width, double...`
  - `form_fields` (function, line 1040) `size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from);`
  - `paint_button_face` (function, line 1041) `void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y, double bw, double bh);`
  - `picker_open` (function, line 1048) `void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi, picker_done...`
  - `picker_cancel` (function, line 1050) `void picker_cancel(browser_window *w);`
  - `picker_free` (function, line 1051) `void picker_free(browser_window *w);`
  - `picker_shown` (function, line 1052) `int picker_shown(const browser_window *w);`
  - `picker_press` (function, line 1053) `int picker_press(browser_window *w, double x, double y, int ctrl, int shift);`
  - `picker_hover` (function, line 1054) `int picker_hover(browser_window *w, double x, double y);`
  - `picker_wheel` (function, line 1055) `int picker_wheel(browser_window *w, double delta);`
  - `picker_key` (function, line 1056) `int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);`
  - `picker_paint` (function, line 1057) `void picker_paint(cairo_t *cr, browser_window *w);`
  - `open_file_dialog` (function, line 1058) `void open_file_dialog(browser_window *w);`
  - `select_rows` (function, line 1062) `size_t select_rows(const char *opts, sm_opt **out);`
  - `select_open` (function, line 1063) `void select_open(browser_window *w, const rd_block *b);`
  - `select_open_panel` (function, line 1064) `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh);`
  - `select_close` (function, line 1065) `void select_close(browser_window *w);`
  - `select_open_focused` (function, line 1067) `int select_open_focused(browser_window *w, xkb_keysym_t sym);`
  - `select_press` (function, line 1069) `int select_press(browser_window *w, double x, double y);`
  - `select_release` (function, line 1070) `int select_release(browser_window *w);`
  - `select_motion` (function, line 1071) `int select_motion(browser_window *w, double x, double y);`
  - `select_wheel` (function, line 1072) `int select_wheel(browser_window *w, double delta);`
  - `select_key` (function, line 1073) `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n);`
  - `select_paint` (function, line 1074) `void select_paint(cairo_t *cr, browser_window *w);`
  - `ext_panel_select` (function, line 1076) `void ext_panel_select(browser_window *w, dom_node_id node, int option);`
  - `pane_select` (function, line 1078) `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh);`
  - `pagemenu_open` (function, line 1081) `void pagemenu_open(browser_window *w, double x, double y, int force);`
  - `pagemenu_release` (function, line 1082) `void pagemenu_release(browser_window *w, double x, double y);`
  - `pagemenu_allowed` (function, line 1083) `void pagemenu_allowed(browser_window *w, int prevented);`
  - `pagemenu_step` (function, line 1084) `int pagemenu_step(browser_window *w, uint64_t now);`
  - `pagemenu_close` (function, line 1085) `void pagemenu_close(browser_window *w);`
  - `pagemenu_shown` (function, line 1086) `int pagemenu_shown(const browser_window *w);`
  - `pagemenu_press` (function, line 1088) `int pagemenu_press(browser_window *w, double x, double y);`
  - `pagemenu_motion` (function, line 1089) `int pagemenu_motion(browser_window *w, double x, double y);`
  - `pagemenu_key` (function, line 1090) `int pagemenu_key(browser_window *w, xkb_keysym_t sym);`
  - `pagemenu_paint` (function, line 1091) `void pagemenu_paint(cairo_t *cr, browser_window *w);`
  - `image_at_point` (function, line 1093) `const rd_block *image_at_point(browser_window *w, double px, double py);`
  - `field_focus` (function, line 1095) `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);`
  - `clipboard_copy` (function, line 1096) `void clipboard_copy(browser_window *w);`
  - `clipboard_cut` (function, line 1097) `void clipboard_cut(browser_window *w);`
  - `clipboard_paste` (function, line 1098) `void clipboard_paste(browser_window *w);`
  - `save_url_as` (function, line 1100) `void save_url_as(browser_window *w, const char *url);`
  - `ext_menu_clicked` (function, line 1104) `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);`
  - `fb_buffer_listener` (variable, line 15) `extern const struct wl_buffer_listener fb_buffer_listener;`
  - `g_operator_insecure` (variable, line 154) `extern int g_operator_insecure;`
  - `g_net_closed` (variable, line 156) `extern int g_net_closed;`
  - `FLOW_ELLIPSIS` (variable, line 357) `extern const char FLOW_ELLIPSIS[4];`
  - `bui_blur_cache_key` (variable, line 643) `extern const cairo_user_data_key_t bui_mask_cache_key, bui_blur_cache_key;`
  - `wm_base_listener` (variable, line 982) `extern const struct xdg_wm_base_listener wm_base_listener;`
  - `xdg_surface_listener` (variable, line 983) `extern const struct xdg_surface_listener xdg_surface_listener;`
  - `toplevel_listener` (variable, line 984) `extern const struct xdg_toplevel_listener toplevel_listener;`
  - `deco_listener` (variable, line 985) `extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;`
  - `data_device_listener` (variable, line 1011) `extern const struct wl_data_device_listener data_device_listener;`
  - `keyboard_listener` (variable, line 1028) `extern const struct wl_keyboard_listener keyboard_listener;`
  - `FREEDOM_BUI_SHARED_H` (macro, line 7) `#define FREEDOM_BUI_SHARED_H`
  - `ADDONS_MAX` (macro, line 48) `#define ADDONS_MAX`
  - `UI_FADE_REACH` (macro, line 751) `#define UI_FADE_REACH`
  - `PICKER_MAX_FILES` (macro, line 1044) `#define PICKER_MAX_FILES`
- Depends on: `gui/bui_layout.h`, `include/file_picker.h`
- Imported by: `gui/browser_ui.c`, `gui/bui_action.c`, `gui/bui_addons.c`, `gui/bui_bfc.c`, `gui/bui_border.c`, `gui/bui_boxes.c`, `gui/bui_caption.c`, `gui/bui_clamp.c`, `gui/bui_container.c`, `gui/bui_control.c`, `gui/bui_defer.c`, `gui/bui_docflow.c`, `gui/bui_events.c`, `gui/bui_export.c`, `gui/bui_ext.c`, `gui/bui_fade.c`, `gui/bui_fetch.c`, `gui/bui_field.c`, `gui/bui_files.c`, `gui/bui_flow.c`, `gui/bui_frame.c`, `gui/bui_freebug.c`, `gui/bui_grow.c`, `gui/bui_hit.c`, `gui/bui_iscroll.c`, `gui/bui_items.c`, `gui/bui_keys.c`, `gui/bui_load.c`, `gui/bui_media.c`, `gui/bui_minsize.c`, `gui/bui_motion.c`, `gui/bui_mse.c`, `gui/bui_nav.c`, `gui/bui_oof.c`, `gui/bui_pagemenu.c`, `gui/bui_paint.c`, `gui/bui_pane.c`, `gui/bui_picker.c`, `gui/bui_popup.c`, `gui/bui_replaced.c`, `gui/bui_select.c`, `gui/bui_settings.c`, `gui/bui_stack.c`, `gui/bui_sticky.c`, `gui/bui_tabs.c`, `gui/bui_text.c`, `gui/bui_textsel.c`, `gui/bui_valign.c`, `gui/bui_webreq.c`, `gui/bui_xform.c`

## gui/bui_stack.c
- Doc: ov_box_bounds: Fills *out (x/top/w/h only) with the UNION of every rc_box fragment carrying...
- Layer: utility
- Language: c
- Symbols:
  - `ov_box_bounds` (function, line 19) `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)`
  - `ov_content_rect` (function, line 62) `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,
                            do...`
  - `ov_clip_to` (function, line 78) `static void ov_clip_to(cairo_t *cr, const pv_box_def *d, double bw, double bh,
                  ...`
  - `fragment` (function, line 94) `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using
 * blk->block_id alo...`
  - `ov_reconcile_at` (function, line 113) `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,
                      ...`
  - `ov_reconcile` (function, line 157) `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int blo...`
  - `box_forms_stacking_context` (function, line 167) `int box_forms_stacking_context(const pv_box_def *def)`
  - `bui_blend_operator` (function, line 203) `static cairo_operator_t bui_blend_operator(int mix_blend)`
  - `bui_gaussian_blur_surface` (function, line 231) `static void bui_gaussian_blur_surface(cairo_t *cr, cairo_surface_t *surf, double sigma)`
  - `bui_paint_backdrop_blur` (function, line 261) `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                                ...`
  - `bui_mask_ref_rect` (function, line 317) `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)`
  - `bui_build_mask` (function, line 333) `static cairo_surface_t *bui_build_mask(cairo_t *cr, const pv_box_def *def, const rc_box *bx_in,
 ...`
  - `bui_pop_group_composite` (function, line 462) `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, d...`
  - `limits` (function, line 680) `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box
 * grouped this w...`
  - `paint_box_and_direct_rows` (function, line 725) `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
              ...`
  - `bui_group_end` (function, line 819) `bui_group_end(cr, w, group, bx, left, origin,
                             &(bui_mask_ctx)`
  - `pinned_dy_at` (function, line 876) `double pinned_dy_at(const browser_window *w, int box_index, double pin)`
  - `pinned_dy` (function, line 881) `static double pinned_dy(const browser_window *w, int box_index)`
  - `sub_defer_root` (function, line 888) `static int sub_defer_root(const rd_doc *doc, int box, int anchor)`
  - `box_within` (function, line 901) `int box_within(const rd_doc *doc, int box, int root)`
  - `paint_oof_sub` (function, line 927) `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                       ...`
  - `paint_positioned_one` (function, line 1003) `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
                   ...`
  - `paint_positioned_placed` (function, line 1041) `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,
         ...`
  - `box` (function, line 1176) `* content belongs to that box (painted by its own positioned entry). */
    if (sub == NULL)`
  - `paint_owned_negz` (function, line 1292) `void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left,
          ...`
  - `paint_nested_children` (function, line 1308) `void paint_nested_children(cairo_t *cr, browser_window *w,
                                   con...`
  - `bui_group_end` (function, line 1331) `bui_group_end(cr, w, group, &L->boxes[j], left, origin,
                                    &(bui...`
  - `rows` (function, line 93) `* RC_IMAGE rows (see its declaration);`
  - `corner` (function, line 494) `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);`
  - `made` (function, line 530) `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...`
  - `the` (function, line 634) `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...`
  - `fill` (function, line 714) `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...`
  - `box_transform_matrix` (function, line 760) `&& box_transform_matrix(def, left + bx->x, origin + bx->top, bx->w, bx->h, &m);`
  - `compositing` (function, line 835) `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `H2R` (macro, line 586) `#define H2R(p,q,t)`
- Depends on: `gui/bui_shared.h`

## gui/bui_sticky.c
- Doc: carried: #include "bui_shared.h" #include <math.h> #include <stdlib.h> typedef struct stick_ctx...
- Layer: utility
- Language: c
- Symbols:
  - `stick_ctx` (struct, line 12)
  - `carried` (function, line 19) `static double carried(const stick_ctx *c, int bid)`
  - `box_of` (function, line 30) `static const rc_box *box_of(const rc_layout *S, int bid)`
  - `scrollport` (function, line 38) `static int scrollport(const rd_doc *doc, const rc_layout *S, const pv_box_def *d, double view[2])`
  - `inset_px` (function, line 61) `static double inset_px(int px, int pct, double h)`
  - `settle` (function, line 66) `static void settle(const browser_window *w, stick_ctx *c, rc_layout *L, rc_layout *S, double dy,
...`
  - `sticky_apply` (function, line 90) `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h)`
- Depends on: `gui/bui_shared.h`

## gui/bui_tabs.c
- Doc: load_settings_page: bui_tabs — navigation entry (do_load), the tab strip state and the frame...
- Layer: utility
- Language: c
- Symbols:
  - `load_settings_page` (function, line 12) `static void load_settings_page(browser_window *w, const char *query)`
  - `arrives` (function, line 29) `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
  - `strcmp` (function, line 111) `&& strcmp(auth_host_buf, w->auth_host) != 0)`
  - `tab_save` (function, line 227) `void tab_save(browser_window *w)`
  - `tab_restore` (function, line 257) `void tab_restore(browser_window *w)`
  - `free_live_page` (function, line 285) `static void free_live_page(browser_window *w)`
  - `tab_ctx_release` (function, line 296) `void tab_ctx_release(tab_ctx *c)`
  - `tab_show_ready` (function, line 325) `static void tab_show_ready(browser_window *w)`
  - `tab_switch` (function, line 334) `void tab_switch(browser_window *w, int idx)`
  - `tab_new_as` (function, line 361) `void tab_new_as(browser_window *w, const char *url, uint32_t uid)`
  - `uitab_close` (function, line 406) `void uitab_close(browser_window *w, int idx)`
  - `chrome_of` (function, line 463) `chl_layout chrome_of(const browser_window *w)`
  - `tab_move` (function, line 476) `void tab_move(browser_window *w, int from, int to)`
  - `tab_title` (function, line 503) `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)`
  - `tabbar_top` (function, line 523) `static double tabbar_top(const browser_window *w)`
  - `toolbar_top` (function, line 530) `double toolbar_top(const browser_window *w)`
  - `content_geometry` (function, line 534) `void content_geometry(const browser_window *w, double *top, double *height)`
  - `page_side` (function, line 564) `static double page_side(const browser_window *w, int side)`
  - `content_margin_x` (function, line 568) `double content_margin_x(const browser_window *w)`
  - `content_margins_x` (function, line 579) `static double content_margins_x(const browser_window *w)`
  - `root_cap` (function, line 584) `double root_cap(const rd_doc *doc)`
  - `content_width` (function, line 589) `double content_width(const browser_window *w)`
  - `html_center_offset` (function, line 599) `double html_center_offset(const browser_window *w)`
  - `content_left` (function, line 609) `double content_left(const browser_window *w)`
  - `scrollbar_metrics` (function, line 617) `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
                ...`
  - `scrollbar_drag_to` (function, line 645) `void scrollbar_drag_to(browser_window *w)`
  - `scrollbar_hot` (function, line 661) `int scrollbar_hot(const browser_window *w)`
  - `draw_scrollbar` (function, line 669) `void draw_scrollbar(cairo_t *cr, browser_window *w)`
  - `chrome_hot_at` (function, line 712) `ui_hot chrome_hot_at(const browser_window *w, double px, double py)`
  - `hot_actionable` (function, line 724) `int hot_actionable(const browser_window *w, ui_hot hot)`
  - `menu_layout_of` (function, line 736) `am_layout menu_layout_of(const browser_window *w)`
  - `resolve` (function, line 178) `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_text.c
- Doc: rc_float_bottom: bui_text — text primitives of the content layout: fonts, shaped slices...
- Layer: utility
- Language: c
- Symbols:
  - `rc_float_bottom` (function, line 12) `double rc_float_bottom(const rc_state *s)`
  - `rc_float_clear` (function, line 21) `void rc_float_clear(rc_state *s)`
  - `rc_float_clear_side` (function, line 31) `int rc_float_clear_side(rc_state *s, int clear, double margin)`
  - `rc_clear_before` (function, line 57) `void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_b...`
  - `rc_float_band` (function, line 68) `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail,
        ...`
  - `rc_float_next` (function, line 81) `double rc_float_next(const rc_state *s, double y)`
  - `rc_float_refresh` (function, line 93) `static void rc_float_refresh(rc_state *s, double line_h)`
  - `rc_float_fit_line` (function, line 122) `static void rc_float_fit_line(rc_state *s, double line_h)`
  - `line_limit` (function, line 137) `double line_limit(const rc_state *s, double content_w)`
  - `rc_free` (function, line 145) `void rc_free(rc_layout *L)`
  - `rc_add_box` (function, line 169) `rc_box *rc_add_box(rc_layout *L)`
  - `rc_add_frag` (function, line 183) `rc_frag *rc_add_frag(rc_layout *L)`
  - `rc_add_row` (function, line 198) `rc_row *rc_add_row(rc_layout *L)`
  - `family_face` (function, line 214) `static const char *family_face(int family)`
  - `content_font_ex` (function, line 236) `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
                ...`
  - `sites` (function, line 249) `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
  - `content_font` (function, line 258) `void content_font(cairo_t *cr, double size, int bold, int italic, int family,
                   ...`
  - `set_rgb_alpha` (function, line 265) `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)`
  - `utf8_clen` (function, line 274) `size_t utf8_clen(const char *s, size_t n)`
  - `draw_slice` (function, line 307) `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)`
  - `frag_styled` (function, line 325) `int frag_styled(const rc_frag *f)`
  - `styled_advance` (function, line 332) `double styled_advance(cairo_t *cr, const rc_frag *f)`
  - `styled_draw` (function, line 354) `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)`
  - `block_style` (function, line 377) `void block_style(const ui_theme *th, const rd_block *b,
                        double *size, int...`
  - `block_margins` (function, line 405) `void block_margins(const ui_theme *th, const rd_block *b,
                          double cb_w, ...`
  - `slice_box_side` (function, line 438) `static void slice_box_side(rc_box *bx, int right)`
  - `area` (function, line 453) `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
  - `leave_inline_box` (function, line 513) `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
  - `atoms_extend_line` (function, line 542) `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...`
  - `line_owner` (function, line 621) `static int line_owner(const rc_layout *L, const rc_state *s)`
  - `flush_line` (function, line 632) `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `open_line_height` (function, line 716) `double open_line_height(const rc_state *s, const ui_theme *th)`
  - `break_line` (function, line 731) `void break_line(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `open_line` (function, line 773) `void open_line(rc_layout *L, rc_state *s)`
  - `flow_emit_frag` (function, line 793) `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                        ...`
  - `flow_smallcaps_word` (function, line 870) `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                              ...`
  - `HarfBuzz` (function, line 225) `* descriptor via HarfBuzz (text_shape);`
  - `it` (function, line 783) `* it (a default strut for an atom): a gap lower than the line, between two floats, does not * hold it. */...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_textsel.c
- Doc: keep_text: free(t->text); t->text = NULL; t->tlen = 0; } void textsel_free(browser_window *w) {...
- Layer: utility
- Language: c
- Symbols:
  - `text_sel` (struct, line 19)
  - `pieces` (struct, line 162)
  - `by_text` (function, line 40) `static int by_text(const void *a, const void *c)`
  - `is_text` (function, line 45) `static int is_text(const rd_block *b)`
  - `drop_blocks` (function, line 49) `static void drop_blocks(struct text_sel *t)`
  - `drop_text` (function, line 57) `static void drop_text(struct text_sel *t)`
  - `textsel_free` (function, line 63) `void textsel_free(browser_window *w)`
  - `keep_text` (function, line 72) `static void keep_text(struct text_sel *t)`
  - `synced` (function, line 89) `static struct text_sel *synced(browser_window *w)`
  - `block_of` (function, line 143) `static size_t block_of(const struct text_sel *t, const char *addr)`
  - `source_of` (function, line 157) `static const char *source_of(const rc_frag *f, size_t *len)`
  - `piece_room` (function, line 164) `static int piece_room(pieces *q)`
  - `collect` (function, line 177) `static void collect(const struct text_sel *t, const rc_layout *L, double left, double origin,
   ...`
  - `bytes_before` (function, line 204) `static size_t bytes_before(cairo_t *cr, const rc_frag *f, double dx)`
  - `pos_at` (function, line 222) `static int pos_at(browser_window *w, double px, double py, int exact, txs_pos *out)`
  - `textsel_over_text` (function, line 255) `int textsel_over_text(browser_window *w, double x, double y)`
  - `textsel_text` (function, line 260) `const char *textsel_text(browser_window *w, size_t *len)`
  - `tell_page` (function, line 269) `static void tell_page(browser_window *w)`
  - `textsel_clear` (function, line 293) `void textsel_clear(browser_window *w)`
  - `textsel_cancel_press` (function, line 303) `void textsel_cancel_press(browser_window *w)`
  - `textsel_all` (function, line 307) `void textsel_all(browser_window *w)`
  - `extend_to` (function, line 318) `static void extend_to(struct text_sel *t, txs_pos p)`
  - `textsel_press` (function, line 327) `void textsel_press(browser_window *w, double x, double y, int shift)`
  - `textsel_motion` (function, line 357) `int textsel_motion(browser_window *w, double x, double y)`
  - `textsel_release` (function, line 372) `int textsel_release(browser_window *w)`
  - `textsel_step` (function, line 381) `int textsel_step(browser_window *w)`
  - `textsel_sync` (function, line 395) `void textsel_sync(browser_window *w)`
  - `textsel_paint_frag` (function, line 400) `void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
                 ...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `TSEL_SLOP` (macro, line 14) `#define TSEL_SLOP`
  - `TSEL_SCROLL_MS` (macro, line 15) `#define TSEL_SCROLL_MS`
  - `TSEL_CONTEXT` (macro, line 16) `#define TSEL_CONTEXT`
  - `TSEL_PAGE_MAX` (macro, line 17) `#define TSEL_PAGE_MAX`
- Depends on: `gui/bui_shared.h`, `include/text_select.h`

## gui/bui_theme.c
- Doc: ui_theme_default: bui_theme — presentation palettes for the Wayland/Cairo GUI.
- Layer: utility
- Language: c
- Symbols:
  - `ui_theme_default` (function, line 15) `ui_theme ui_theme_default(void)`
  - `ui_theme_dark` (function, line 92) `ui_theme ui_theme_dark(void)`
  - `ui_theme_sepia` (function, line 138) `ui_theme ui_theme_sepia(void)`
  - `ui_theme_for` (function, line 190) `ui_theme ui_theme_for(int mode)`
  - `rgb_from_packed` (function, line 199) `ui_rgb rgb_from_packed(int packed)`
  - `set_rgb` (function, line 204) `void set_rgb(cairo_t *cr, ui_rgb c)`
- Depends on: `gui/browser_ui_internal.h`, `include/css.h`, `include/css_color.h`

## gui/bui_valign.c
- Doc: Freedom - vertical-align inside one line box (CSS 2.1 10.8.1, spec/page_view.md).
- Layer: utility
- Language: c
- Symbols:
  - `valign_note_frag` (function, line 11) `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,
 ...`
  - `valign_extend_line` (function, line 28) `void valign_extend_line(const rc_state *s, double *h, double *baseline_off)`
  - `valign_place_line` (function, line 44) `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off)`
  - `valign_half_ex` (function, line 61) `double valign_half_ex(const rc_state *s)`
  - `valign_raise_atom` (function, line 67) `void valign_raise_atom(const rc_state *s, rc_ibox *ib)`
  - `valign_ibox_raise` (function, line 80) `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)`
  - `valign_ibox_offset` (function, line 92) `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y)`
  - `valign_offset_line` (function, line 104) `void valign_offset_line(rc_layout *L, const rc_state *s)`
  - `valign_in_atom` (function, line 125) `int valign_in_atom(const rc_state *s)`
- Depends on: `gui/bui_shared.h`, `include/css_length.h`

## gui/bui_webreq.c
- Doc: frame_of: A frame has no number of its own on the network side: its document's address names it...
- Layer: utility
- Language: c
- Symbols:
  - `ext_gate_set` (function, line 19) `void ext_gate_set(xh_group *g)`
  - `frame_of` (function, line 26) `static int frame_of(const char *url)`
  - `same_document` (function, line 33) `static int same_document(const char *a, const char *b)`
  - `describe` (function, line 38) `static wr_request describe(ext_req *q, int status)`
  - `ask_wait` (function, line 57) `static unsigned ask_wait(void)`
  - `ext_request_ask` (function, line 63) `wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap)`
  - `ext_request_done` (function, line 70) `void ext_request_done(ext_req *q, int status)`
  - `ext_request_headers` (function, line 76) `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...`
  - `hop_ends` (function, line 106) `static int hop_ends(ext_hdr_ask *h, wr_verdict v, const char *method)`
  - `ext_hop` (function, line 113) `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const cha...`
  - `refresh` (function, line 155) `static void refresh(char **field, const char *lines, const char *name)`
  - `ext_response_judge` (function, line 162) `wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap)`
  - `ext_request_file` (function, line 193) `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const cha...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`, `include/freedom_config.h`


Next: [KB_gui_p8.md](KB_gui_p8.md)
