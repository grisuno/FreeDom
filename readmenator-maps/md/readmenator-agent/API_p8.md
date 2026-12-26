# API (page 8 of 32)
Previous: [API_p7.md](API_p7.md)

## gui/bui_shared.h (continued)
- `iscroll_press` (function) `gui/bui_shared.h:824` `int iscroll_press(browser_window *w);` -- Brings [*top, *bottom] of the element the request names into view inside every container around * it, and moves both...
- `iscroll_drag_to` (function) `gui/bui_shared.h:825` `void iscroll_drag_to(browser_window *w);`
- `iscroll_paint_thumb` (function) `gui/bui_shared.h:826` `void iscroll_paint_thumb(cairo_t *cr, browser_window *w);`
- `box_at_point` (function) `gui/bui_shared.h:828` `int box_at_point(browser_window *w, double px, double py);` -- Brings [*top, *bottom] of the element the request names into view inside every container around * it, and moves both...
- `row_owner_block_id` (function) `gui/bui_shared.h:829` `int row_owner_block_id(const rc_layout *L, const rc_row *r);`
- `ov_reconcile_box` (function) `gui/bui_shared.h:831` `void ov_reconcile_box(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int...` -- Brings [*top, *bottom] of the element the request names into view inside every container around * it, and moves both...
- `ov_reconcile` (function) `gui/bui_shared.h:833` `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int stop...`
- `ov_box_bounds` (function) `gui/bui_shared.h:836` `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out);`
- `flow_matrix` (function) `gui/bui_shared.h:839` `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...`
- `flow_unproject` (function) `gui/bui_shared.h:841` `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double...`
- `frag_matrix` (function) `gui/bui_shared.h:843` `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double...`
- `cull_band` (function) `gui/bui_shared.h:845` `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h);`
- `flow_span_shown` (function) `gui/bui_shared.h:846` `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...`
- `box_forms_stacking_context` (function) `gui/bui_shared.h:849` `int box_forms_stacking_context(const pv_box_def *def);`
- `bui_paint_backdrop_blur` (function) `gui/bui_shared.h:850` `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh);`
- `motion_document` (function) `gui/bui_shared.h:857` `void motion_document(browser_window *w);` -- int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double...
- `motion_forget` (function) `gui/bui_shared.h:858` `void motion_forget(browser_window *w);` -- double left, double origin, cairo_matrix_t *m); void cull_band(const cairo_matrix_t *m, double left, double page_w...
- `motion_frame` (function) `gui/bui_shared.h:859` `int motion_frame(browser_window *w);` -- void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h); int flow_span_shown(const...
- `motion_background` (function) `gui/bui_shared.h:860` `void motion_background(const pv_box_def *def, rc_box *bx);` -- int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...
- `box_alpha_now` (function) `gui/bui_shared.h:861` `double box_alpha_now(const pv_box_def *def);` -- double origin, double page_w, double y, double h, double ink, double top, double band_h, cairo_matrix_t *m); int...
- `flow_group_open` (function) `gui/bui_shared.h:862` `int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f);`
- `flow_group_open_self` (function) `gui/bui_shared.h:863` `int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f);`
- `flow_root_open` (function) `gui/bui_shared.h:864` `int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f);`
- `flow_group_close` (function) `gui/bui_shared.h:865` `void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f);`
- `flow_row_open` (function) `gui/bui_shared.h:866` `int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, flow_fade *f);`
- `flow_row_close` (function) `gui/bui_shared.h:867` `void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f);`
- `bui_group_begin` (function) `gui/bui_shared.h:868` `int bui_group_begin(cairo_t *cr, browser_window *w, int bid);`
- `bui_group_end` (function) `gui/bui_shared.h:869` `void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx, double ox, double oy, const...`
- `bui_pop_group_composite` (function) `gui/bui_shared.h:871` `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, double moy, const...`
- `paint_box_decoration_grouped` (function) `gui/bui_shared.h:874` `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w, const rc_box *bx, double ox, double oy);`
- `paint_box_and_direct_rows` (function) `gui/bui_shared.h:876` `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left...`
- `behind_count` (function) `gui/bui_shared.h:882` `size_t behind_count(const browser_window *w, const rc_layout *L);` -- int bui_group_begin(cairo_t *cr, browser_window *w, int bid); void bui_group_end(cairo_t *cr, browser_window *w, int...
- `negz_owner_box` (function) `gui/bui_shared.h:883` `int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);`
- `pinned_dy_at` (function) `gui/bui_shared.h:884` `double pinned_dy_at(const browser_window *w, int box_index, double pin);`
- `positioned_matrix` (function) `gui/bui_shared.h:886` `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` -- const rc_box *mbx, double mox, double moy, const bui_mask_ctx *mc); void paint_box_decoration_grouped(cairo_t *cr...
- `positioned_unproject` (function) `gui/bui_shared.h:890` `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` -- (*px, *py) mapped into positioned box pb's untransformed layout space, through the transforms the * painter applies...
- `frag_in_pass` (function) `gui/bui_shared.h:893` `int frag_in_pass(const browser_window *w, const rc_layout *L, const rc_frag *f);` -- (*px, *py) mapped into positioned box pb's untransformed layout space, through the transforms the * painter applies...
- `row_in_pass` (function) `gui/bui_shared.h:894` `int row_in_pass(const browser_window *w, const rc_layout *L, const rc_row *r);`
- `box_within` (function) `gui/bui_shared.h:895` `int box_within(const rd_doc *doc, int box, int root);`
- `paint_oof_sub` (function) `gui/bui_shared.h:896` `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub, int anchor, double left, double origin...`
- `paint_positioned_one` (function) `gui/bui_shared.h:899` `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th, const bt_positioned *pb, double left...`
- `paint_owned_negz` (function) `gui/bui_shared.h:903` `void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left, double origin, double...`
- `paint_nested_children` (function) `gui/bui_shared.h:906` `void paint_nested_children(cairo_t *cr, browser_window *w, const rc_layout *L, int parent_id, double left, double...`
- `geom_from_layout` (function) `gui/bui_shared.h:911` `void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w...`
- `paint_canvas_background` (function) `gui/bui_shared.h:913` `void paint_canvas_background(cairo_t *cr, rc_layout *L);`
- `paint_positioned_layer` (function) `gui/bui_shared.h:914` `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th, rc_layout *L, double left, double...`
- `gui_prof_now_ms` (function) `gui/bui_shared.h:918` `double gui_prof_now_ms(void);`
- `gui_prof_log` (function) `gui/bui_shared.h:919` `void gui_prof_log(const char *what, double ms);`
- `layout_for_frame` (function) `gui/bui_shared.h:920` `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w, double content_h);`
- `layout_cache_free` (function) `gui/bui_shared.h:922` `void layout_cache_free(browser_window *w);`
- `paint_structured` (function) `gui/bui_shared.h:923` `void paint_structured(cairo_t *cr, browser_window *w, double content_top, double content_h);`
- `export_pdf` (function) `gui/bui_shared.h:925` `void export_pdf(browser_window *w);`
- `png_content_box` (function) `gui/bui_shared.h:926` `void png_content_box(const browser_window *w, double page_w, double png_margin, double *left, double *content_w);`
- `live_frame_view` (function) `gui/bui_shared.h:928` `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft, char abs[URL_MAX_LEN + 1]);`
- `fill_frame_slot` (function) `gui/bui_shared.h:930` `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx);`
- `refresh_canvas_slots` (function) `gui/bui_shared.h:932` `void refresh_canvas_slots(browser_window *w);`
- `images_land` (function) `gui/bui_shared.h:933` `void images_land(browser_window *w);`
- `refresh_frame_images` (function) `gui/bui_shared.h:934` `void refresh_frame_images(browser_window *w);`
- `box_on_window` (function) `gui/bui_shared.h:936` `int box_on_window(browser_window *w, dom_node_id node, double *x, double *y, double *bw, double *bh);` -- void layout_cache_free(browser_window *w); void paint_structured(cairo_t *cr, browser_window *w, double content_top...
- `frame_doc_geometry` (function) `gui/bui_shared.h:938` `int frame_doc_geometry(rd_doc *doc, int bw, int bh, jg_table *out);` -- double content_h); void export_pdf(browser_window *w); void png_content_box(const browser_window *w, double page_w...
- `frame_window_in` (function) `gui/bui_shared.h:941` `void frame_window_in(browser_window *fw, const browser_window *outer, rd_doc *doc, const char *name);` -- fw = the private window of the frame `name` of outer's page, able to reach the frames inside it. * The caller frees...
- `frame_href_token` (function) `gui/bui_shared.h:943` `int frame_href_token(const char *href);` -- fw = the private window of the frame `name` of outer's page, able to reach the frames inside it. * The caller frees...
- `frame_href_abs` (function) `gui/bui_shared.h:945` `int frame_href_abs(const browser_window *w, const char *href, char abs[URL_MAX_LEN + 1]);` -- fw = the private window of the frame `name` of outer's page, able to reach the frames inside it. * The caller frees...
- `svg_embedded` (function) `gui/bui_shared.h:948` `int svg_embedded(const rd_block *b, char *url[SVG_EMBEDDED_MAX]);` -- fw = the private window of the frame `name` of outer's page, able to reach the frames inside it. * The caller frees...
- `svg_picture_slots` (function) `gui/bui_shared.h:950` `void svg_picture_slots(browser_window *w);` -- fw = the private window of the frame `name` of outer's page, able to reach the frames inside it. * The caller frees...
- `frame_view_size` (function) `gui/bui_shared.h:951` `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);`
- `blit_frame_box` (function) `gui/bui_shared.h:952` `void blit_frame_box(cairo_t *cr, browser_window *w, const rd_block *b, const ui_image *im, double dw, double dh);`
- `repaint_frames_of` (function) `gui/bui_shared.h:953` `void repaint_frames_of(browser_window *w, const void *engine);`
- `export_png` (function) `gui/bui_shared.h:954` `void export_png(browser_window *w);`
- `hit_layout` (function) `gui/bui_shared.h:955` `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int...`
- `hit_layout_done` (function) `gui/bui_shared.h:957` `void hit_layout_done(rc_layout *own, int owned);`
- `hit_scroll` (function) `gui/bui_shared.h:958` `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);`
- `link_at_point` (function) `gui/bui_shared.h:959` `const char *link_at_point(browser_window *w, double px, double py);`
- `video_at_point` (function) `gui/bui_shared.h:960` `const char *video_at_point(browser_window *w, double px, double py, const char **host_out);`
- `cursor_at_point` (function) `gui/bui_shared.h:962` `int cursor_at_point(browser_window *w, double px, double py);`
- `submit_proxy_for_box` (function) `gui/bui_shared.h:965` `const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);`
- `frames_after_input` (function) `gui/bui_shared.h:968` `void frames_after_input(browser_window *w);`
- `frame_press` (function) `gui/bui_shared.h:969` `int frame_press(browser_window *w, double px, double py);`
- `frame_capture_move` (function) `gui/bui_shared.h:970` `int frame_capture_move(browser_window *w, double px, double py);`
- `frame_hover` (function) `gui/bui_shared.h:971` `void frame_hover(browser_window *w, double px, double py);`
- `frame_capture_release` (function) `gui/bui_shared.h:972` `int frame_capture_release(browser_window *w, double px, double py);`
- `scroll_apply_request` (function) `gui/bui_shared.h:973` `int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);`
- `url_fragment` (function) `gui/bui_shared.h:975` `const char *url_fragment(const char *url);`
- `scroll_to_url_fragment` (function) `gui/bui_shared.h:976` `void scroll_to_url_fragment(browser_window *w);`
- `frag_hold_check` (function) `gui/bui_shared.h:977` `void frag_hold_check(browser_window *w);`
- `navigate_fragment_ex` (function) `gui/bui_shared.h:978` `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);`
- `navigate_fragment` (function) `gui/bui_shared.h:979` `void navigate_fragment(browser_window *w, const char *fragment);`
- `js_same_doc_fragment` (function) `gui/bui_shared.h:980` `const char *js_same_doc_fragment(browser_window *w, const tab_page *p);`
- `open_internal` (function) `gui/bui_shared.h:981` `void open_internal(browser_window *w, const char *url);`
- `coop_keeps` (function) `gui/bui_shared.h:984` `int coop_keeps(const browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url);` -- Cross-Origin-Opener-Policy (spec/resource_gate.md): whether the tab on screen stays linked to the other windows when...
- `coop_adopt` (function) `gui/bui_shared.h:985` `void coop_adopt(browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url);`
- `open_link_background` (function) `gui/bui_shared.h:986` `void open_link_background(browser_window *w, const char *href);`
- `set_page_url` (function) `gui/bui_shared.h:987` `void set_page_url(browser_window *w, const char *url);`
- `gui_ws_emit` (function) `gui/bui_shared.h:988` `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);`
- `frames_drain` (function) `gui/bui_shared.h:989` `void frames_drain(browser_window *w);`
- `ws_apply_ops` (function) `gui/bui_shared.h:990` `void ws_apply_ops(browser_window *w, const tab_page *page);`
- `apply_history_ops` (function) `gui/bui_shared.h:991` `void apply_history_ops(browser_window *w, const tab_page *page);`
- `history_step` (function) `gui/bui_shared.h:992` `void history_step(browser_window *w, int steps);`
- `tab_index_of_uid` (function) `gui/bui_shared.h:994` `int tab_index_of_uid(const browser_window *w, uint32_t uid);`
- `win_enqueue` (function) `gui/bui_shared.h:995` `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len);`
- `nav_by` (function) `gui/bui_shared.h:998` `* from is borrowed until nav_by(w, NULL, 0). */ void nav_by(browser_window *w, const char *from, int trusted);`
- `win_background_ticks` (function) `gui/bui_shared.h:1000` `int win_background_ticks(browser_window *w, uint64_t now);`
- `win_drain` (function) `gui/bui_shared.h:1001` `int win_drain(browser_window *w);`
- `ext_bg_start` (function) `gui/bui_shared.h:1003` `void ext_bg_start(browser_window *w);` -- The document the next navigation is asked by, when it is not the page of w (SameSite, Referer). * from is borrowed...
- `ext_bg_stop` (function) `gui/bui_shared.h:1004` `void ext_bg_stop(browser_window *w);`
- `ext_reload` (function) `gui/bui_shared.h:1006` `int ext_reload(browser_window *w);` -- The document the next navigation is asked by, when it is not the page of w (SameSite, Referer). * from is borrowed...
- `ext_storage_flush` (function) `gui/bui_shared.h:1009` `int ext_storage_flush(browser_window *w, uint64_t now, int force);` -- Saves the extensions' changed storage.local/sync, sealed (spec/ext_background.md 4b): at most once * per...
- `ext_route_page` (function) `gui/bui_shared.h:1010` `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...`
- `ext_from_bg` (function) `gui/bui_shared.h:1012` `void ext_from_bg(browser_window *w);`
- `ext_tabs_sync` (function) `gui/bui_shared.h:1013` `void ext_tabs_sync(browser_window *w);`
- `ext_action_clicked` (function) `gui/bui_shared.h:1014` `void ext_action_clicked(browser_window *w, size_t ext);`
- `ext_panel_uid` (function) `gui/bui_shared.h:1015` `uint32_t ext_panel_uid(const browser_window *w, size_t ext);`
- `ext_action_count` (function) `gui/bui_shared.h:1018` `int ext_action_count(const browser_window *w);` -- Saves the extensions' changed storage.local/sync, sealed (spec/ext_background.md 4b): at most once * per...
- `ext_grant_active` (function) `gui/bui_shared.h:1020` `void ext_grant_active(browser_window *w, size_t ext);` -- Saves the extensions' changed storage.local/sync, sealed (spec/ext_background.md 4b): at most once * per...
- `ext_action_name` (function) `gui/bui_shared.h:1021` `const char *ext_action_name(const browser_window *w, int k);`
- `action_ext` (function) `gui/bui_shared.h:1022` `size_t action_ext(const browser_window *w, int k);`
- `ext_action_fill` (function) `gui/bui_shared.h:1024` `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v);` -- void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...
- `ext_action_tip` (function) `gui/bui_shared.h:1026` `int ext_action_tip(browser_window *w, lp_preview *p);` -- void ext_from_bg(browser_window *w); void ext_tabs_sync(browser_window *w); void ext_action_clicked(browser_window...
- `ext_icon_land` (function) `gui/bui_shared.h:1028` `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf);` -- void ext_action_clicked(browser_window *w, size_t ext); uint32_t ext_panel_uid(const browser_window *w, size_t ext)...
- `ext_icons_free` (function) `gui/bui_shared.h:1029` `void ext_icons_free(browser_window *w);`
- `ext_panel_action` (function) `gui/bui_shared.h:1030` `int ext_panel_action(const browser_window *w);`
- `ext_panel_open` (function) `gui/bui_shared.h:1031` `void ext_panel_open(browser_window *w, int action);` -- /* Extension action buttons and their popup panel (gui/bui_popup.c, spec/ext_pages.md 7). int ext_action_count(const...
- `ext_panel_close` (function) `gui/bui_shared.h:1032` `void ext_panel_close(browser_window *w);`
- `ext_panel_owns` (function) `gui/bui_shared.h:1033` `int ext_panel_owns(const browser_window *w, uint32_t uid);`
- `ext_panel_event` (function) `gui/bui_shared.h:1034` `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);`
- `ext_panel_timeout` (function) `gui/bui_shared.h:1035` `int ext_panel_timeout(const browser_window *w, uint64_t now);`
- `ext_panel_step` (function) `gui/bui_shared.h:1036` `void ext_panel_step(browser_window *w);`
- `ext_panel_press` (function) `gui/bui_shared.h:1037` `int ext_panel_press(browser_window *w, double px, double py);`
- `ext_panel_paint` (function) `gui/bui_shared.h:1038` `void ext_panel_paint(cairo_t *cr, browser_window *w);`
- `ext_panel_deliver` (function) `gui/bui_shared.h:1039` `int ext_panel_deliver(browser_window *w, fetch_job *j);`
- `ext_panel_fd` (function) `gui/bui_shared.h:1040` `int ext_panel_fd(const browser_window *w);` -- int  ext_action_tip(browser_window *w, lp_preview *p); /* A decoded icon (images_land): 1 when it was one of them....
- `ext_panel_async` (function) `gui/bui_shared.h:1041` `void ext_panel_async(browser_window *w);` -- /* A decoded icon (images_land): 1 when it was one of them. int  ext_icon_land(browser_window *w, const il_result...
- `ext_panel_release` (function) `gui/bui_shared.h:1043` `int ext_panel_release(browser_window *w, double px, double py);` -- void ext_icons_free(browser_window *w); int ext_panel_action(const browser_window *w);   /* slot of the open popup...
- `ext_panel_motion` (function) `gui/bui_shared.h:1044` `int ext_panel_motion(browser_window *w, double px, double py);`
- `ext_panel_wheel` (function) `gui/bui_shared.h:1045` `int ext_panel_wheel(browser_window *w, double px, double py, double delta);`
- `ext_panel_key` (function) `gui/bui_shared.h:1046` `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);`
- `ext_panel_editing` (function) `gui/bui_shared.h:1047` `int ext_panel_editing(const browser_window *w);` -- int ext_panel_owns(const browser_window *w, uint32_t uid); void ext_panel_event(browser_window *w, int kind, int id...
- `ext_panel_cursor` (function) `gui/bui_shared.h:1048` `int ext_panel_cursor(const browser_window *w);` -- void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len); int ext_panel_timeout(const...
- `panel_launch` (function) `gui/bui_shared.h:1050` `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh);` -- void ext_panel_step(browser_window *w); int ext_panel_press(browser_window *w, double px, double py); void...
- `gui_load_free` (function) `gui/bui_shared.h:1051` `void gui_load_free(gui_load *g);`
- `pane_new` (function) `gui/bui_shared.h:1056` `doc_pane *pane_new(int view_w, int view_h);` -- /* Input over the open popup; 1 when it was the popup's. int ext_panel_release(browser_window *w, double px, double...
- `pane_free` (function) `gui/bui_shared.h:1057` `void pane_free(doc_pane *p);`
- `pane_set_fonts` (function) `gui/bui_shared.h:1058` `void pane_set_fonts(doc_pane *p, pgl_fonts *f);`
- `pane_set` (function) `gui/bui_shared.h:1059` `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx, dom_node_id...` -- int ext_panel_wheel(browser_window *w, double px, double py, double delta); int ext_panel_key(browser_window *w...
- `pane_ready` (function) `gui/bui_shared.h:1061` `int pane_ready(const doc_pane *p);`
- `pane_focus` (function) `gui/bui_shared.h:1062` `void pane_focus(doc_pane *p, dom_node_id focus);`
- `pane_caret` (function) `gui/bui_shared.h:1064` `void pane_caret(doc_pane *p, int delta, int edge);`
- `pane_height` (function) `gui/bui_shared.h:1065` `int pane_height(const doc_pane *p);`
- `pane_paint` (function) `gui/bui_shared.h:1066` `cairo_surface_t *pane_paint(doc_pane *p);`
- `pane_hit` (function) `gui/bui_shared.h:1067` `void pane_hit(doc_pane *p, double x, double y, doc_hit *out);`
- `pane_wheel` (function) `gui/bui_shared.h:1068` `int pane_wheel(doc_pane *p, double x, double y, double delta);`
- `pane_geometry` (function) `gui/bui_shared.h:1069` `void pane_geometry(const doc_pane *p, jg_table *g);` -- typedef struct doc_hit { dom_node_id node; int box; const char *href; int cursor; } doc_hit;   /* href borrowed...
- `doc_hit_at` (function) `gui/bui_shared.h:1070` `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double...`
- `paint_doc_layout` (function) `gui/bui_shared.h:1072` `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_w...`
- `ext_window_gone` (function) `gui/bui_shared.h:1075` `void ext_window_gone(browser_window *w, uint32_t uid);` -- int  pane_ready(const doc_pane *p); void pane_focus(doc_pane *p, dom_node_id focus); dom_node_id pane_focused(const...
- `ext_inject_drop` (function) `gui/bui_shared.h:1076` `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);`
- `ext_inject_lost` (function) `gui/bui_shared.h:1077` `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);`
- `ext_page_index` (function) `gui/bui_shared.h:1079` `size_t ext_page_index(const browser_window *w, const char *url);` -- int  pane_height(const doc_pane *p); cairo_surface_t *pane_paint(doc_pane *p); void pane_hit(doc_pane *p, double x...
- `apply_click_result` (function) `gui/bui_shared.h:1080` `int apply_click_result(browser_window *w, tab_page *page);`
- `focus_follow_page` (function) `gui/bui_shared.h:1081` `void focus_follow_page(browser_window *w, dom_node_id node);`
- `input_pump` (function) `gui/bui_shared.h:1082` `void input_pump(browser_window *w);`
- `input_post` (function) `gui/bui_shared.h:1083` `void input_post(browser_window *w, iq_item *it);`
- `key_wait_step` (function) `gui/bui_shared.h:1084` `int key_wait_step(browser_window *w, uint64_t now);`
- `on_tab_async` (function) `gui/bui_shared.h:1085` `void on_tab_async(browser_window *w);`
- `settle_page` (function) `gui/bui_shared.h:1086` `void settle_page(browser_window *w);`
- `dispatch_click` (function) `gui/bui_shared.h:1087` `void dispatch_click(browser_window *w, double px, double py, int submit_node);`
- `input_in_layout` (function) `gui/bui_shared.h:1088` `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...`
- `input_at_point` (function) `gui/bui_shared.h:1091` `const rd_block *input_at_point(browser_window *w, double px, double py);`
- `do_submit_post` (function) `gui/bui_shared.h:1092` `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...`
- `do_load_as` (function) `gui/bui_shared.h:1094` `void do_load_as(browser_window *w, const char *url, nav_cause why);`
- `save_current_page` (function) `gui/bui_shared.h:1095` `void save_current_page(browser_window *w);`
- `preview_drop` (function) `gui/bui_shared.h:1096` `void preview_drop(browser_window *w);`
- `preview_step` (function) `gui/bui_shared.h:1097` `int preview_step(browser_window *w, uint64_t now);`
- `deliver_fetch_result` (function) `gui/bui_shared.h:1098` `void deliver_fetch_result(browser_window *w, fetch_job *j);`
- `measure_here` (function) `gui/bui_shared.h:1103` `int measure_here(void *ctx, const pv_view *view, jg_table *out);`
- `measure_page` (function) `gui/bui_shared.h:1104` `int measure_page(void *ctx, const pv_view *view, jg_table *out);`
- `measure_frame` (function) `gui/bui_shared.h:1106` `int measure_frame(void *ctx, const char *src, const pv_view *view, jg_table *out);` -- gui/bui_measure.c: the page as a load script finds it, laid out (spec/js_geom.md 11). measure_page is the load...
- `measure_answer` (function) `gui/bui_shared.h:1107` `void measure_answer(browser_window *w, struct layout_ask *a);`
- `measure_wanted` (function) `gui/bui_shared.h:1109` `int measure_wanted(const fetch_job *j);` -- gui/bui_measure.c: the page as a load script finds it, laid out (spec/js_geom.md 11). measure_page is the load...
- `measure_drop` (function) `gui/bui_shared.h:1110` `void measure_drop(struct layout_ask *a);`
- `drain_fetch_results` (function) `gui/bui_shared.h:1111` `void drain_fetch_results(browser_window *w);`
- `click_control` (function) `gui/bui_shared.h:1112` `void click_control(browser_window *w, const rd_block *ctl);`
- `toggle_choice` (function) `gui/bui_shared.h:1113` `void toggle_choice(browser_window *w, const rd_block *ctl);`
- `submit_form` (function) `gui/bui_shared.h:1114` `void submit_form(browser_window *w, const rd_block *rep);`
- `submit_form_now` (function) `gui/bui_shared.h:1115` `void submit_form_now(browser_window *w, const rd_block *rep);`
- `toggle_reader` (function) `gui/bui_shared.h:1116` `void toggle_reader(browser_window *w);`
- `reopen_closed_tab` (function) `gui/bui_shared.h:1117` `void reopen_closed_tab(browser_window *w);`
- `open_site_panel` (function) `gui/bui_shared.h:1118` `void open_site_panel(browser_window *w);`
- `menu_activate` (function) `gui/bui_shared.h:1119` `void menu_activate(browser_window *w, int row, am_part part);`
- `site_panel_now` (function) `gui/bui_shared.h:1120` `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);`
- `site_panel_act` (function) `gui/bui_shared.h:1121` `void site_panel_act(browser_window *w, sp_action a);`
- `chrome_view_fill` (function) `gui/bui_shared.h:1122` `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);`
- `redraw` (function) `gui/bui_shared.h:1124` `void redraw(browser_window *w);`
- `update_hover` (function) `gui/bui_shared.h:1129` `void update_hover(browser_window *w);`
- `con_count` (function) `gui/bui_shared.h:1130` `size_t con_count(const browser_window *w);`
- `con_at` (function) `gui/bui_shared.h:1131` `const fb_entry *con_at(const browser_window *w, size_t i);`
- `con_overflow` (function) `gui/bui_shared.h:1132` `int con_overflow(const browser_window *w);`
- `freebug_redraw` (function) `gui/bui_shared.h:1133` `void freebug_redraw(browser_window *w);`
- `freebug_show` (function) `gui/bui_shared.h:1134` `void freebug_show(browser_window *w);`
- `freebug_toggle` (function) `gui/bui_shared.h:1135` `void freebug_toggle(browser_window *w);`
- `freebug_destroy` (function) `gui/bui_shared.h:1136` `void freebug_destroy(browser_window *w);`
- `freebug_owns_surface` (function) `gui/bui_shared.h:1137` `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);`
- `freebug_is_open` (function) `gui/bui_shared.h:1138` `int freebug_is_open(const browser_window *w);`
- `freebug_panes_invalidate` (function) `gui/bui_shared.h:1139` `void freebug_panes_invalidate(browser_window *w);`
- `freebug_geometry_sent` (function) `gui/bui_shared.h:1140` `void freebug_geometry_sent(browser_window *w);`
- `freebug_idle` (function) `gui/bui_shared.h:1141` `void freebug_idle(browser_window *w);`
- `freebug_touch_page` (function) `gui/bui_shared.h:1142` `void freebug_touch_page(browser_window *w);`
- `debug_fd` (function) `gui/bui_shared.h:1144` `int debug_fd(const browser_window *w);` -- size_t con_count(const browser_window *w); const fb_entry *con_at(const browser_window *w, size_t i); int...
- `debug_wake` (function) `gui/bui_shared.h:1145` `void debug_wake(browser_window *w);` -- const fb_entry *con_at(const browser_window *w, size_t i); int con_overflow(const browser_window *w); void...
- `debug_idle` (function) `gui/bui_shared.h:1146` `void debug_idle(browser_window *w);`
- `debug_reload` (function) `gui/bui_shared.h:1147` `void debug_reload(browser_window *w);` -- void freebug_redraw(browser_window *w); void freebug_show(browser_window *w); void freebug_toggle(browser_window...
- `debug_watch` (function) `gui/bui_shared.h:1148` `void debug_watch(browser_window *w, int open);` -- void freebug_show(browser_window *w); void freebug_toggle(browser_window *w); void freebug_destroy(browser_window...
- `debug_is_on` (function) `gui/bui_shared.h:1149` `int debug_is_on(const browser_window *w);` -- void freebug_toggle(browser_window *w); void freebug_destroy(browser_window *w); int freebug_owns_surface(const...
- `debug_arm` (function) `gui/bui_shared.h:1150` `void debug_arm(browser_window *w, tab *t);`
- `debug_on_screen` (function) `gui/bui_shared.h:1151` `void debug_on_screen(browser_window *w, const tab *t);` -- int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf); int freebug_is_open(const...
- `debug_stopped` (function) `gui/bui_shared.h:1152` `const char *debug_stopped(const browser_window *w);` -- int freebug_is_open(const browser_window *w); void freebug_panes_invalidate(browser_window *w); void...
- `debug_answer` (function) `gui/bui_shared.h:1153` `void debug_answer(browser_window *w, int cmd, const char *text, size_t n);` -- void freebug_panes_invalidate(browser_window *w); void freebug_geometry_sent(browser_window *w); void...
- `debug_key` (function) `gui/bui_shared.h:1154` `int debug_key(browser_window *w, xkb_keysym_t sym, int shift);` -- void freebug_geometry_sent(browser_window *w); void freebug_idle(browser_window *w); void...
- `debug_has_break` (function) `gui/bui_shared.h:1155` `int debug_has_break(const browser_window *w, const char *file, size_t flen, int line);` -- void freebug_idle(browser_window *w); void freebug_touch_page(browser_window *w); /* The debugger (bui_debug.c...
- `debug_toggle_break` (function) `gui/bui_shared.h:1156` `int debug_toggle_break(browser_window *w, const char *file, size_t flen, int line);`
- `freebug_debug_changed` (function) `gui/bui_shared.h:1157` `void freebug_debug_changed(browser_window *w, int was_stopped);` -- /* The debugger (bui_debug.c, spec/debugger.md). int  debug_fd(const browser_window *w);            /* poll it, then...
- `freebug_inspect` (function) `gui/bui_shared.h:1159` `void freebug_inspect(browser_window *w, dom_node_id node, double x, double y);` -- void debug_wake(browser_window *w); void debug_idle(browser_window *w);                /* once per turn of the loop...
- `freebug_peek` (function) `gui/bui_shared.h:1161` `int freebug_peek(browser_window *w, dom_node_id node, double x, double y);` -- void debug_reload(browser_window *w);              /* the page again, stoppable from its first script void...
- `set_cursor` (function) `gui/bui_shared.h:1164` `void set_cursor(browser_window *w, int kind);` -- void debug_arm(browser_window *w, tab *t);         /* before t loads void debug_on_screen(browser_window *w, const...
- `inspect_reset` (function) `gui/bui_shared.h:1165` `void inspect_reset(browser_window *w);`
- `inspect_node` (function) `gui/bui_shared.h:1166` `void inspect_node(browser_window *w, dom_node_id node, const int box[4], const char *label);`
- `inspect_over` (function) `gui/bui_shared.h:1167` `void inspect_over(browser_window *w, dom_node_id node, const int box[4], const char *label);`
- `inspect_pick_mode` (function) `gui/bui_shared.h:1168` `void inspect_pick_mode(browser_window *w, int on);`
- `inspect_motion` (function) `gui/bui_shared.h:1169` `int inspect_motion(browser_window *w, double x, double y);`
- `inspect_press` (function) `gui/bui_shared.h:1170` `int inspect_press(browser_window *w, double x, double y);`
- `inspect_paint` (function) `gui/bui_shared.h:1171` `void inspect_paint(cairo_t *cr, browser_window *w);`
- `freebug_handle_key` (function) `gui/bui_shared.h:1172` `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);`
- `freebug_pointer_button` (function) `gui/bui_shared.h:1174` `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);`
- `freebug_pointer_motion` (function) `gui/bui_shared.h:1176` `void freebug_pointer_motion(browser_window *w);`
- `freebug_pointer_axis` (function) `gui/bui_shared.h:1177` `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);`
- `stop_loading` (function) `gui/bui_shared.h:1178` `int stop_loading(browser_window *w);`
- `load_current` (function) `gui/bui_shared.h:1179` `void load_current(browser_window *w);`
- `go_omnibox` (function) `gui/bui_shared.h:1180` `void go_omnibox(browser_window *w);`
- `scroll_line_px` (function) `gui/bui_shared.h:1181` `double scroll_line_px(const browser_window *w);`
- `scroll_max` (function) `gui/bui_shared.h:1182` `double scroll_max(const browser_window *w);`
- `scroll_goal` (function) `gui/bui_shared.h:1183` `double scroll_goal(browser_window *w);`
- `scroll_animate_to_ms` (function) `gui/bui_shared.h:1184` `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);`
- `scroll_animate_to` (function) `gui/bui_shared.h:1185` `void scroll_animate_to(browser_window *w, double target);`
- `freebug_copy_console` (function) `gui/bui_shared.h:1187` `void freebug_copy_console(browser_window *w);`
- `dispatch_js_event` (function) `gui/bui_shared.h:1188` `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...`
- `dispatch_mouse_event` (function) `gui/bui_shared.h:1191` `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...`
- `held` (function) `gui/bui_shared.h:1195` `* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id...`
- `fip_open_bar` (function) `gui/bui_shared.h:1197` `void fip_open_bar(browser_window *w);`
- `fip_close_bar` (function) `gui/bui_shared.h:1198` `void fip_close_bar(browser_window *w);`
- `fip_click` (function) `gui/bui_shared.h:1199` `int fip_click(browser_window *w, double x, double y);`
- `page_key_default` (function) `gui/bui_shared.h:1201` `void page_key_default(browser_window *w, xkb_keysym_t sym);`
- `key_repeat_fire` (function) `gui/bui_shared.h:1202` `void key_repeat_fire(browser_window *w);`
- `files_forget` (function) `gui/bui_shared.h:1206` `void files_forget(ui_input_state *st);` -- The press ended: pointerup/mouseup on node_id (none = DOM_NODE_NONE), then the clicks the * press held...
- `files_move` (function) `gui/bui_shared.h:1207` `void files_move(ui_input_state *to, ui_input_state *from);`
- `files_press` (function) `gui/bui_shared.h:1208` `void files_press(browser_window *w, const rd_block *b);`
- `files_from_page` (function) `gui/bui_shared.h:1209` `void files_from_page(browser_window *w, uint32_t uid, const tab_page *page);` -- press held (spec/input_queue.md "Pulsación"). void dispatch_mouse_release(browser_window *w, dom_node_id node_id...
- `files_form_multipart` (function) `gui/bui_shared.h:1210` `int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len);` -- void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y); void...
- `files_width` (function) `gui/bui_shared.h:1211` `double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail);` -- void fip_open_bar(browser_window *w); void fip_close_bar(browser_window *w); int fip_click(browser_window *w, double...
- `files_paint` (function) `gui/bui_shared.h:1212` `void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double width, double...`
- `form_fields` (function) `gui/bui_shared.h:1215` `size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from);` -- void page_key_default(browser_window *w, xkb_keysym_t sym); void key_repeat_fire(browser_window *w); extern const...
- `paint_button_face` (function) `gui/bui_shared.h:1216` `void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y, double bw, double bh);`
- `picker_open` (function) `gui/bui_shared.h:1223` `void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi, picker_done...`
- `picker_cancel` (function) `gui/bui_shared.h:1225` `void picker_cancel(browser_window *w);` -- double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail); void files_paint(cairo_t *cr...
- `picker_free` (function) `gui/bui_shared.h:1226` `void picker_free(browser_window *w);`
- `picker_shown` (function) `gui/bui_shared.h:1227` `int picker_shown(const browser_window *w);`
- `picker_press` (function) `gui/bui_shared.h:1228` `int picker_press(browser_window *w, double x, double y, int ctrl, int shift);`
- `picker_hover` (function) `gui/bui_shared.h:1229` `int picker_hover(browser_window *w, double x, double y);` -- size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from)...
- `picker_wheel` (function) `gui/bui_shared.h:1230` `int picker_wheel(browser_window *w, double delta);` -- void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y, double bw, double bh); /* --- The...
- `picker_key` (function) `gui/bui_shared.h:1231` `int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);`
- `picker_paint` (function) `gui/bui_shared.h:1232` `void picker_paint(cairo_t *cr, browser_window *w);`
- `open_file_dialog` (function) `gui/bui_shared.h:1233` `void open_file_dialog(browser_window *w);`
- `select_rows` (function) `gui/bui_shared.h:1237` `size_t select_rows(const char *opts, sm_opt **out);` -- void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi, picker_done...
- `select_open` (function) `gui/bui_shared.h:1238` `void select_open(browser_window *w, const rd_block *b);`
- `select_open_panel` (function) `gui/bui_shared.h:1239` `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh);` -- void picker_cancel(browser_window *w); void picker_free(browser_window *w); int  picker_shown(const browser_window...
- `select_close` (function) `gui/bui_shared.h:1240` `void select_close(browser_window *w);`
- `select_open_focused` (function) `gui/bui_shared.h:1242` `int select_open_focused(browser_window *w, xkb_keysym_t sym);` -- int  picker_press(browser_window *w, double x, double y, int ctrl, int shift);   /* 1: the panel's int...
- `select_press` (function) `gui/bui_shared.h:1244` `int select_press(browser_window *w, double x, double y);` -- int  picker_wheel(browser_window *w, double delta); int  picker_key(browser_window *w, xkb_keysym_t sym, const char...
- `select_release` (function) `gui/bui_shared.h:1245` `int select_release(browser_window *w);`
- `select_motion` (function) `gui/bui_shared.h:1246` `int select_motion(browser_window *w, double x, double y);`
- `select_wheel` (function) `gui/bui_shared.h:1247` `int select_wheel(browser_window *w, double delta);`
- `select_key` (function) `gui/bui_shared.h:1248` `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n);`
- `select_paint` (function) `gui/bui_shared.h:1249` `void select_paint(cairo_t *cr, browser_window *w);`
- `ext_panel_select` (function) `gui/bui_shared.h:1251` `void ext_panel_select(browser_window *w, dom_node_id node, int option);` -- size_t select_rows(const char *opts, sm_opt **out); void select_open(browser_window *w, const rd_block *b)...
- `pane_select` (function) `gui/bui_shared.h:1253` `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh);` -- void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh); void...
- `pagemenu_open` (function) `gui/bui_shared.h:1256` `void pagemenu_open(browser_window *w, double x, double y, int force);` -- int  select_open_focused(browser_window *w, xkb_keysym_t sym); /* Each returns 1 when the open list took the event....
- `pagemenu_release` (function) `gui/bui_shared.h:1257` `void pagemenu_release(browser_window *w, double x, double y);` -- /* Each returns 1 when the open list took the event. int  select_press(browser_window *w, double x, double y); int...
- `pagemenu_allowed` (function) `gui/bui_shared.h:1258` `void pagemenu_allowed(browser_window *w, int prevented);` -- int  select_press(browser_window *w, double x, double y); int  select_release(browser_window *w); int...
- `pagemenu_step` (function) `gui/bui_shared.h:1259` `int pagemenu_step(browser_window *w, uint64_t now);` -- int  select_release(browser_window *w); int  select_motion(browser_window *w, double x, double y); int...
- `pagemenu_close` (function) `gui/bui_shared.h:1260` `void pagemenu_close(browser_window *w);` -- int  select_motion(browser_window *w, double x, double y); int  select_wheel(browser_window *w, double delta); int...
- `pagemenu_shown` (function) `gui/bui_shared.h:1261` `int pagemenu_shown(const browser_window *w);`
- `pagemenu_press` (function) `gui/bui_shared.h:1263` `int pagemenu_press(browser_window *w, double x, double y);` -- void select_paint(cairo_t *cr, browser_window *w); /* The popup's page hears that option of its select node was...
- `pagemenu_motion` (function) `gui/bui_shared.h:1264` `int pagemenu_motion(browser_window *w, double x, double y);`
- `pagemenu_key` (function) `gui/bui_shared.h:1265` `int pagemenu_key(browser_window *w, xkb_keysym_t sym);`
- `pagemenu_paint` (function) `gui/bui_shared.h:1266` `void pagemenu_paint(cairo_t *cr, browser_window *w);`
- `image_at_point` (function) `gui/bui_shared.h:1268` `const rd_block *image_at_point(browser_window *w, double px, double py);` -- /* --- The right-click menu (bui_pagemenu.c, spec/page_menu.md) --- void pagemenu_open(browser_window *w, double x...
- `field_focus` (function) `gui/bui_shared.h:1270` `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);` -- void pagemenu_open(browser_window *w, double x, double y, int force);   /* the right button went down void...
- `clipboard_copy` (function) `gui/bui_shared.h:1271` `void clipboard_copy(browser_window *w);`
- `clipboard_cut` (function) `gui/bui_shared.h:1272` `void clipboard_cut(browser_window *w);`
- `clipboard_paste` (function) `gui/bui_shared.h:1273` `void clipboard_paste(browser_window *w);`
- `save_url_as` (function) `gui/bui_shared.h:1275` `void save_url_as(browser_window *w, const char *url);` -- int  pagemenu_shown(const browser_window *w); /* Each returns 1 when the open menu took the event. int...
- `ext_menu_clicked` (function) `gui/bui_shared.h:1279` `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);` -- int  pagemenu_key(browser_window *w, xkb_keysym_t sym); void pagemenu_paint(cairo_t *cr, browser_window *w); /* The...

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
- `shape_path` (function) `gui/bui_stack.c:106` `static int shape_path(cairo_t *cr, const pv_box_def *def, double x, double y, double bw, double bh)` -- (M1.1 increment 4) stacking-context grouping. rc_row.blk is populated ONLY for RC_IMAGE rows (see its declaration)...
- `clip_to_shape` (function) `gui/bui_stack.c:140` `static int clip_to_shape(cairo_t *cr, const pv_box_def *def, double x, double y, double bw, doubl...` -- } cairo_close_path(cr); } else if (p.rx > 0.0 && p.ry > 0.0) { cairo_save(cr); cairo_translate(cr, x + p.cx, y +...
- `clip_chain` (function) `gui/bui_stack.c:158` `static int clip_chain(const rd_doc *doc, int bid, int own, int out[OV_MAX_DEPTH])` -- The clips around box `bid`, outermost first: overflow ones as ov_collect_chain finds them, and the * clip-path of...
- `ov_reconcile_at` (function) `gui/bui_stack.c:184` `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,
                      ...` -- Reconciles the cairo overflow clip stack: pops clips that are no longer ancestors of block_id (common-prefix rule)...
- `ov_reconcile` (function) `gui/bui_stack.c:230` `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int blo...`
- `ov_reconcile_box` (function) `gui/bui_stack.c:235` `void ov_reconcile_box(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int...`
- `box_forms_stacking_context` (function) `gui/bui_stack.c:245` `int box_forms_stacking_context(const pv_box_def *def)` -- Does this box need its own offscreen compositing group?
- `bui_blend_operator` (function) `gui/bui_stack.c:281` `static cairo_operator_t bui_blend_operator(int mix_blend)` -- Maps CSS mix-blend-mode to the Cairo compositing operator used when a box's offscreen group is blended back over its...
- `bui_gaussian_blur_surface` (function) `gui/bui_stack.c:309` `static void bui_gaussian_blur_surface(cairo_t *cr, cairo_surface_t *surf, double sigma)`
- `bui_paint_backdrop_blur` (function) `gui/bui_stack.c:339` `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                                ...` -- backdrop-filter: blur (2026-07-19, glassmorphism v1).
- `bui_mask_ref_rect` (function) `gui/bui_stack.c:395` `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` -- The layout rect (x, y, w, h) and rc_box of box `ref`, found among the in-flow boxes or the * positioned ones; 0 when...
- `bui_build_mask` (function) `gui/bui_stack.c:411` `static cairo_surface_t *bui_build_mask(cairo_t *cr, const pv_box_def *def, const rc_box *bx_in,
 ...`
- `bui_pop_group_composite` (function) `gui/bui_stack.c:540` `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, d...` -- Composites the currently-pushed group back onto cr using def's opacity/mix-blend (the group must already be open via...
- `corner` (function) `gui/bui_stack.c:572` `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);`
- `made` (function) `gui/bui_stack.c:608` `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...`
- `the` (function) `gui/bui_stack.c:712` `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...`
- `limits` (function) `gui/bui_stack.c:772` `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box
 * grouped this w...`
- `row_holds_boxes` (function) `gui/bui_stack.c:804` `static int row_holds_boxes(const rc_layout *L, const rc_row *r, int owner)` -- Whether the line holds text of a box inside `owner` (a button's label): that box is painted after * its owner, so a...
- `fill` (function) `gui/bui_stack.c:814` `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...`
- `paint_box_and_direct_rows` (function) `gui/bui_stack.c:825` `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
              ...` -- (blk->block_id match), together, when the box forms a stacking context -- so a translucent/blended box's background...
- `box_transform_matrix` (function) `gui/bui_stack.c:850` `&& box_transform_matrix(def, left + bx->x, origin + bx->top, bx->w, bx->h, &m);`
- `bui_group_end` (function) `gui/bui_stack.c:912` `bui_group_end(cr, w, group, bx, left, origin,
                             &(bui_mask_ctx)`
- `compositing` (function) `gui/bui_stack.c:928` `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...`
- `behind_count` (function) `gui/bui_stack.c:964` `size_t behind_count(const browser_window *w, const rc_layout *L)`
- `pinned_dy_at` (function) `gui/bui_stack.c:975` `double pinned_dy_at(const browser_window *w, int box_index, double pin)` -- The scroll a viewport-pinned box adds back to the page origin in this frame: the window's pin_dy for a box...
- `pinned_dy` (function) `gui/bui_stack.c:980` `static double pinned_dy(const browser_window *w, int box_index)`
- `sub_defer_root` (function) `gui/bui_stack.c:987` `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` -- The outermost box between `box` (inclusive) and `anchor` (exclusive) that is an in-flow positioned box with a...
- `box_within` (function) `gui/bui_stack.c:1000` `int box_within(const rd_doc *doc, int box, int root)`
- `sub_is_queued` (function) `gui/bui_stack.c:1010` `static int sub_is_queued(const browser_window *w, const rc_oof_sub *sub, int box, int anchor)` -- } return (box == anchor) ? found : -1; } int box_within(const rd_doc *doc, int box, int root) { size_t nbox =...
- `frag_in_pass` (function) `gui/bui_stack.c:1017` `int frag_in_pass(const browser_window *w, const rc_layout *L, const rc_frag *f)`
- `row_in_pass` (function) `gui/bui_stack.c:1024` `int row_in_pass(const browser_window *w, const rc_layout *L, const rc_row *r)`
- `paint_oof_sub` (function) `gui/bui_stack.c:1047` `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                       ...` -- only_root < 0: the whole sub-layout, except (when the layer is collecting, sub_defer_on) the * positive-z subtrees...
- `paint_positioned_one` (function) `gui/bui_stack.c:1122` `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
                   ...`
- `paint_positioned_placed` (function) `gui/bui_stack.c:1160` `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,
         ...` -- /* The ancestors' transforms move this box too: what is on screen is judged after them. cairo_matrix_t above, undo =...
- `box` (function) `gui/bui_stack.c:1300` `* content belongs to that box (painted by its own positioned entry). */
    if (sub == NULL)`
- `paint_owned_negz` (function) `gui/bui_stack.c:1417` `void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left,
          ...` -- Paints the negative-z positioned boxes owned by stacking-context box `owner`, right after * that box's own...
- `paint_nested_children` (function) `gui/bui_stack.c:1434` `void paint_nested_children(cairo_t *cr, browser_window *w,
                                   con...` -- R6: recursively paints child boxes of `parent_id` that form stacking contexts, inside the parent's already-open...
- `bui_group_end` (function) `gui/bui_stack.c:1459` `bui_group_end(cr, w, group, &L->boxes[j], left, origin,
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
- `load_bookmarks_page` (function) `gui/bui_tabs.c:27` `static void load_bookmarks_page(browser_window *w, const char *url)` -- clear_doc(w); set_cache(w, NULL, 0, NULL); w->scroll = 0.0; w->focused_input = -1; w->loading = 0; if...
- `arrives` (function) `gui/bui_tabs.c:44` `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
- `strcmp` (function) `gui/bui_tabs.c:111` `&& strcmp(auth_host_buf, w->auth_host) != 0)`
- `resolve` (function) `gui/bui_tabs.c:192` `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...`
- `tab_save` (function) `gui/bui_tabs.c:241` `void tab_save(browser_window *w)` -- Parks the active tab's live state into its slot (a shallow move: the slot and the live fields briefly alias the same...
- `tab_restore` (function) `gui/bui_tabs.c:274` `void tab_restore(browser_window *w)` -- The page's JS realm moves with its tab (spec/popup_link.md 1): a full move, the window * keeps none of it.
- `free_live_page` (function) `gui/bui_tabs.c:305` `static void free_live_page(browser_window *w)` -- memcpy(w->conn_tls, c->conn_tls, sizeof w->conn_tls); memcpy(w->conn_group, c->conn_group, sizeof w->conn_group)...
- `tab_ctx_release` (function) `gui/bui_tabs.c:317` `void tab_ctx_release(tab_ctx *c)` -- /* Frees the LIVE page's owned state (used when closing the foreground tab). static void...
- `tab_show_ready` (function) `gui/bui_tabs.c:347` `static void tab_show_ready(browser_window *w)` -- free(c->bg_images[i].url); } free(c->bg_images); } field_states_free(c->inputs, c->input_count); if (c->doc != NULL)...
- `tab_switch` (function) `gui/bui_tabs.c:356` `void tab_switch(browser_window *w, int idx)` -- browser_free(&c->bs); memset(c, 0, sizeof *c); } /* The tab just brought to the foreground finished loading while...
- `tab_new_as` (function) `gui/bui_tabs.c:384` `void tab_new_as(browser_window *w, const char *url, uint32_t uid)`
- `uitab_close` (function) `gui/bui_tabs.c:430` `void uitab_close(browser_window *w, int idx)`
- `chrome_of` (function) `gui/bui_tabs.c:488` `chl_layout chrome_of(const browser_window *w)` -- browser_set_url_bar(&w->bs, (u != NULL) ? u : ""); w->menu_open = 0; w->url_bar_focused = 0; tab_show_ready(w); }...
- `tab_move` (function) `gui/bui_tabs.c:502` `void tab_move(browser_window *w, int from, int to)` -- Moves tab `from` to slot `to`; the others shift (chl_move_index is the one remapping).
- `tab_title` (function) `gui/bui_tabs.c:529` `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` -- void tab_drag_motion(browser_window *w) { if (!w->tab_dragging) { if (fabs(w->ptr_x - w->tab_press_x) <...
- `tabbar_top` (function) `gui/bui_tabs.c:549` `static double tabbar_top(const browser_window *w)` -- Top of the tab strip: directly under the client-side titlebar (or at the surface * top under server-side decorations).
- `toolbar_top` (function) `gui/bui_tabs.c:556` `double toolbar_top(const browser_window *w)` -- Top of the toolbar: under the tab strip, which is always reserved.
- `content_geometry` (function) `gui/bui_tabs.c:561` `void content_geometry(const browser_window *w, double *top, double *height)`
- `page_side` (function) `gui/bui_tabs.c:591` `static double page_side(const browser_window *w, int side)`
- `content_margin_x` (function) `gui/bui_tabs.c:595` `double content_margin_x(const browser_window *w)`
- `content_margins_x` (function) `gui/bui_tabs.c:606` `static double content_margins_x(const browser_window *w)` -- return (w->doc != NULL) ?
- `root_cap` (function) `gui/bui_tabs.c:611` `double root_cap(const rd_doc *doc)`
- `content_width` (function) `gui/bui_tabs.c:616` `double content_width(const browser_window *w)`
- `html_center_offset` (function) `gui/bui_tabs.c:626` `double html_center_offset(const browser_window *w)`
- `content_left` (function) `gui/bui_tabs.c:636` `double content_left(const browser_window *w)`
- `scrollbar_metrics` (function) `gui/bui_tabs.c:644` `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
                ...` -- Geometry of the vertical scrollbar in surface coordinates, plus the current thumb position.
- `scrollbar_drag_to` (function) `gui/bui_tabs.c:672` `void scrollbar_drag_to(browser_window *w)` -- Maps the current pointer Y (less the grab offset) to a scroll offset while the * thumb is being dragged, then repaints.
- `scrollbar_hot` (function) `gui/bui_tabs.c:688` `int scrollbar_hot(const browser_window *w)` -- if (!scrollbar_metrics(w, &tx, &ty, &trh, &thy, &thh)) return; double content_top, content_h; content_geometry(w...
- `draw_scrollbar` (function) `gui/bui_tabs.c:696` `void draw_scrollbar(cairo_t *cr, browser_window *w)` -- Over the page, taking no width from it (as Firefox does here): a thin mark of where one is, which * opens into a...
- `chrome_hot_at` (function) `gui/bui_tabs.c:739` `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` -- The chrome part under (px, py), packed with its tab (ui_hot).
- `hot_actionable` (function) `gui/bui_tabs.c:751` `int hot_actionable(const browser_window *w, ui_hot hot)` -- A hovered chrome part is "actionable" (gets the hand cursor) when clicking it would * do something: Back/Forward...
- `menu_layout_of` (function) `gui/bui_tabs.c:763` `am_layout menu_layout_of(const browser_window *w)` -- The application menu's geometry (spec/app_menu.md): one am_layout for the painter, * the pointer and the keyboard...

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
- `line_limit` (function) `gui/bui_text.c:138` `double line_limit(const rc_state *s, double content_w)` -- The right edge available to the open line: the block's content width minus what a float steals from the right at...
- `rc_free` (function) `gui/bui_text.c:148` `void rc_free(rc_layout *L)`
- `rc_add_box` (function) `gui/bui_text.c:175` `rc_box *rc_add_box(rc_layout *L)`
- `rc_add_frag` (function) `gui/bui_text.c:189` `rc_frag *rc_add_frag(rc_layout *L)`
- `rc_add_row` (function) `gui/bui_text.c:204` `rc_row *rc_add_row(rc_layout *L)`
- `family_face` (function) `gui/bui_text.c:220` `static const char *family_face(int family)` -- Maps an author font-family bucket (css_font_family) to a Cairo toy-font family. * The engine matches no exact...
- `HarfBuzz` (function) `gui/bui_text.c:231` `* descriptor via HarfBuzz (text_shape);`
- `content_font_ex` (function) `gui/bui_text.c:242` `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
                ...` -- Selects the slice font: the toy face (for the fallback path and chrome) plus the HarfBuzz descriptor the shapers...
- `sites` (function) `gui/bui_text.c:255` `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
- `content_font` (function) `gui/bui_text.c:264` `void content_font(cairo_t *cr, double size, int bold, int italic, int family,
                   ...`
- `set_rgb_alpha` (function) `gui/bui_text.c:271` `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` -- Sets the source color, applying an author opacity (0..100) as an alpha when set * (-1 = fully opaque).
- `utf8_clen` (function) `gui/bui_text.c:280` `size_t utf8_clen(const char *s, size_t n)` -- Bytes in the UTF-8 cluster starting at s[0] (1 for a stray/continuation byte), * clamped to n.
- `draw_slice` (function) `gui/bui_text.c:313` `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` -- Draws a text slice at (x, baseline) in the current content font/source.
- `frag_styled` (function) `gui/bui_text.c:331` `int frag_styled(const rc_frag *f)` -- True if a fragment needs the per-cluster path (text-transform other than none/unset, or a non-zero letter-spacing).
- `styled_advance` (function) `gui/bui_text.c:338` `double styled_advance(cairo_t *cr, const rc_frag *f)` -- Advance (px) of a fragment's text under its text-transform + letter-spacing.
- `draw_bullet` (function) `gui/bui_text.c:361` `static void draw_bullet(cairo_t *cr, double x, double baseline, const rc_frag *f)` -- Draws a fragment's text starting at (x, baseline) under its text-transform + * letter-spacing.
- `styled_draw` (function) `gui/bui_text.c:377` `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)`
- `block_style` (function) `gui/bui_text.c:401` `void block_style(const ui_theme *th, const rd_block *b,
                        double *size, int...`
- `block_margins` (function) `gui/bui_text.c:429` `void block_margins(const ui_theme *th, const rd_block *b,
                          double cb_w, ...` -- cb_w is the containing block's content width: a PERCENTAGE vertical margin * resolves against it, not against any...
- `slice_box_side` (function) `gui/bui_text.c:462` `static void slice_box_side(rc_box *bx, int right)` -- `box-decoration-break: slice` (CSS Fragmentation 5.4): the side a line break cut has no border, padding * or round...
- `area` (function) `gui/bui_text.c:477` `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
- `leave_inline_box` (function) `gui/bui_text.c:537` `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
- `atoms_extend_line` (function) `gui/bui_text.c:566` `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...` -- A sized inline-block is part of the line box (CSS 2.1 10.8): the line grows to hold it, above the baseline for an...
- `line_owner` (function) `gui/bui_text.c:645` `static int line_owner(const rc_layout *L, const rc_state *s)` -- The box around every fragment of the line: the first fragment's, or the parent of the outermost * inline-level box...
- `line_note_box` (function) `gui/bui_text.c:657` `void line_note_box(rc_state *s, double asc, double desc, double lead)` -- The box around every fragment of the line: the first fragment's, or the parent of the outermost * inline-level box...
- `line_note_strut` (function) `gui/bui_text.c:670` `void line_note_strut(cairo_t *cr, rc_state *s, const ui_theme *th, const rd_block *b)`
- `nothing` (function) `gui/bui_text.c:683` `* nothing (an empty block opening one) takes the block's own leading when `fallback`. */
static d...`
- `flush_line` (function) `gui/bui_text.c:705` `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
- `open_line_height` (function) `gui/bui_text.c:769` `double open_line_height(const rc_state *s, const ui_theme *th)` -- Height the currently open line WILL have when it flushes (same formula flush_line uses): an out-of-flow static...
- `break_line` (function) `gui/bui_text.c:776` `void break_line(rc_layout *L, rc_state *s, const ui_theme *th)`
- `end_line_before` (function) `gui/bui_text.c:818` `void end_line_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_b...`
- `open_line` (function) `gui/bui_text.c:824` `void open_line(rc_layout *L, rc_state *s)`
- `it` (function) `gui/bui_text.c:834` `* it (a default strut for an atom): a gap lower than the line, between two floats, does not * hold it. */...`
- `flow_emit_frag` (function) `gui/bui_text.c:844` `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                        ...`
- `flow_smallcaps_word` (function) `gui/bui_text.c:912` `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                              ...` -- One word under synthesized small caps (spec/text_case.md): its lowercase runs are capitals at TC_SMALLCAPS_SCALE of...


Next: [API_p9.md](API_p9.md)
