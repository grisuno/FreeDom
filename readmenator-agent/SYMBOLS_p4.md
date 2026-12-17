# Symbols (page 4 of 27)
Previous: [SYMBOLS_p3.md](SYMBOLS_p3.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `seed_session_cookies` | function | `gui/bui_shared.h:119` | `void seed_session_cookies(tab *t, int trusted, const char *url);` |
| `select_box_width` | function | `gui/bui_shared.h:352` | `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `set_cache` | function | `gui/bui_shared.h:60` | `void set_cache(browser_window *w, char *html, size_t len, const char *top);` |
| `set_doc` | function | `gui/bui_shared.h:57` | `void set_doc(browser_window *w, rd_doc *d);` |
| `set_packed_rgba` | function | `gui/bui_shared.h:44` | `void set_packed_rgba(cairo_t *cr, int col);` |
| `set_page_url` | function | `gui/bui_shared.h:532` | `void set_page_url(browser_window *w, const char *url);` |
| `set_rgb_alpha` | function | `gui/bui_shared.h:181` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity);` |
| `settle_page` | function | `gui/bui_shared.h:582` | `void settle_page(browser_window *w);` |
| `shift_relative_images` | function | `gui/bui_shared.h:215` | `void shift_relative_images(rc_layout *L, const rd_doc *doc, double content_w);` |
| `show_busy` | function | `gui/bui_shared.h:138` | `void show_busy(browser_window *w);` |
| `show_fetch_error` | function | `gui/bui_shared.h:139` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss, int allowlisted);` |
| `show_images` | function | `gui/bui_shared.h:133` | `void show_images(browser_window *w);` |
| `site_panel_act` | function | `gui/bui_shared.h:605` | `void site_panel_act(browser_window *w, sp_action a);` |
| `site_panel_now` | function | `gui/bui_shared.h:604` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);` |
| `stop_loading` | function | `gui/bui_shared.h:630` | `int stop_loading(browser_window *w);` |
| `styled_advance` | function | `gui/bui_shared.h:186` | `double styled_advance(cairo_t *cr, const rc_frag *f);` |
| `styled_draw` | function | `gui/bui_shared.h:187` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f);` |
| `submit_form` | function | `gui/bui_shared.h:598` | `void submit_form(browser_window *w, const rd_block *rep);` |
| `submit_form_now` | function | `gui/bui_shared.h:599` | `void submit_form_now(browser_window *w, const rd_block *rep);` |
| `submit_proxy_for_box` | function | `gui/bui_shared.h:514` | `const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);` |
| `surface_from_pixels` | function | `gui/bui_shared.h:63` | `cairo_surface_t *surface_from_pixels(const tab_image *img);` |
| `svg_intrinsic_size` | function | `gui/bui_shared.h:208` | `void svg_intrinsic_size(const rd_block *b, double *out_w, double *out_h);` |
| `tab_ctx_release` | function | `gui/bui_shared.h:146` | `void tab_ctx_release(tab_ctx *c);` |
| `tab_drag_motion` | function | `gui/bui_shared.h:152` | `void tab_drag_motion(browser_window *w);` |
| `tab_index_of_uid` | function | `gui/bui_shared.h:539` | `int tab_index_of_uid(const browser_window *w, uint32_t uid);` |
| `tab_move` | function | `gui/bui_shared.h:151` | `void tab_move(browser_window *w, int from, int to);` |
| `tab_new` | function | `gui/bui_shared.h:148` | `void tab_new(browser_window *w, const char *url);` |
| `tab_restore` | function | `gui/bui_shared.h:145` | `void tab_restore(browser_window *w);` |
| `tab_save` | function | `gui/bui_shared.h:144` | `void tab_save(browser_window *w);` |
| `tab_switch` | function | `gui/bui_shared.h:147` | `void tab_switch(browser_window *w, int idx);` |
| `tab_title` | function | `gui/bui_shared.h:153` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap);` |
| `table_solve` | function | `gui/bui_shared.h:294` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `text_atom_continues_line` | function | `gui/bui_shared.h:279` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `toggle_choice` | function | `gui/bui_shared.h:597` | `void toggle_choice(browser_window *w, const rd_block *ctl);` |
| `toggle_fullscreen` | function | `gui/bui_shared.h:35` | `void toggle_fullscreen(browser_window *w);` |
| `toggle_reader` | function | `gui/bui_shared.h:600` | `void toggle_reader(browser_window *w);` |
| `toolbar_top` | function | `gui/bui_shared.h:154` | `double toolbar_top(const browser_window *w);` |
| `toplevel_listener` | variable | `gui/bui_shared.h:611` | `extern const struct xdg_toplevel_listener toplevel_listener;` |
| `uitab_close` | function | `gui/bui_shared.h:149` | `void uitab_close(browser_window *w, int idx);` |
| `update_hover` | function | `gui/bui_shared.h:613` | `void update_hover(browser_window *w);` |
| `url_fragment` | function | `gui/bui_shared.h:524` | `const char *url_fragment(const char *url);` |
| `utf8_clen` | function | `gui/bui_shared.h:182` | `size_t utf8_clen(const char *s, size_t n);` |
| `valign_extend_line` | function | `gui/bui_shared.h:430` | `void valign_extend_line(const rc_state *s, double *h, double *baseline_off);` |
| `valign_feed_parent` | function | `gui/bui_shared.h:433` | `int valign_feed_parent(rc_state *s, const rc_ibox *ib);` |
| `valign_ibox_offset` | function | `gui/bui_shared.h:435` | `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y);` |
| `valign_ibox_raise` | function | `gui/bui_shared.h:437` | `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib);` |
| `valign_in_atom` | function | `gui/bui_shared.h:432` | `int valign_in_atom(const rc_state *s);` |
| `valign_note_frag` | function | `gui/bui_shared.h:428` | `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap, double size, const...` |
| `valign_offset_line` | function | `gui/bui_shared.h:436` | `void valign_offset_line(rc_layout *L, const rc_state *s);` |
| `valign_place_line` | function | `gui/bui_shared.h:431` | `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off);` |
| `valign_raise_atom` | function | `gui/bui_shared.h:434` | `void valign_raise_atom(const rc_state *s, rc_ibox *ib);` |
| `video_at_point` | function | `gui/bui_shared.h:510` | `const char *video_at_point(browser_window *w, double px, double py, const char **host_out);` |
| `video_display_size` | function | `gui/bui_shared.h:378` | `void video_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `video_play` | function | `gui/bui_shared.h:371` | `int video_play(browser_window *w, const char *m3u8_url);` |
| `video_position_s` | function | `gui/bui_shared.h:373` | `double video_position_s(const browser_window *w);` |
| `video_read_frame` | function | `gui/bui_shared.h:370` | `int video_read_frame(browser_window *w);` |
| `video_row_rect` | function | `gui/bui_shared.h:380` | `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, double...` |
| `video_seek_to` | function | `gui/bui_shared.h:372` | `void video_seek_to(browser_window *w, double t);` |
| `video_stop` | function | `gui/bui_shared.h:369` | `void video_stop(browser_window *w);` |
| `video_toggle_pause` | function | `gui/bui_shared.h:374` | `void video_toggle_pause(browser_window *w);` |
| `win_background_ticks` | function | `gui/bui_shared.h:542` | `int win_background_ticks(browser_window *w, uint64_t now);` |
| `win_drain` | function | `gui/bui_shared.h:543` | `void win_drain(browser_window *w);` |
| `win_enqueue` | function | `gui/bui_shared.h:540` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len);` |
| `wm_base_listener` | variable | `gui/bui_shared.h:609` | `extern const struct xdg_wm_base_listener wm_base_listener;` |
| `ws_apply_ops` | function | `gui/bui_shared.h:535` | `void ws_apply_ops(browser_window *w, const tab_page *page);` |
| `xdg_surface_listener` | variable | `gui/bui_shared.h:610` | `extern const struct xdg_surface_listener xdg_surface_listener;` |
| `H2R` | macro | `gui/bui_stack.c:695` | `#define H2R(p,q,t)` |
| `_GNU_SOURCE` | macro | `gui/bui_stack.c:6` | `#define _GNU_SOURCE` |
| `apply_ancestor_transforms` | function | `gui/bui_stack.c:1186` | `static int apply_ancestor_transforms(cairo_t *cr, const browser_window *w, const rc_layout *L,   ...` |
| `box` | function | `gui/bui_stack.c:1376` | `* content belongs to that box (painted by its own positioned entry). */     if (sub == NULL)` |
| `box_forms_stacking_context` | function | `gui/bui_stack.c:134` | `int box_forms_stacking_context(const pv_box_def *def)` |
| `box_is_transformed` | function | `gui/bui_stack.c:1175` | `int box_is_transformed(const pv_box_def *d)` |
| `box_transform_matrix` | function | `gui/bui_stack.c:185` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,                      ...` |
| `box_within` | function | `gui/bui_stack.c:1097` | `int box_within(const rd_doc *doc, int box, int root)` |
| `bui_blend_operator` | function | `gui/bui_stack.c:313` | `static cairo_operator_t bui_blend_operator(int mix_blend)` |
| `bui_build_mask` | function | `gui/bui_stack.c:454` | `static cairo_surface_t *bui_build_mask(const pv_box_def *def, const rc_box *bx_in,               ...` |
| `bui_gaussian_blur_surface` | function | `gui/bui_stack.c:339` | `static void bui_gaussian_blur_surface(cairo_surface_t *surf, double sigma)` |
| `bui_mask_ref_rect` | function | `gui/bui_stack.c:438` | `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` |
| `bui_paint_backdrop_blur` | function | `gui/bui_stack.c:382` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,                                 ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:570` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,            ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:1016` | `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,              ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:1532` | `bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin,   ...` |
| `bui_skew_tan` | function | `gui/bui_stack.c:178` | `static double bui_skew_tan(int deg)` |
| `compositing` | function | `gui/bui_stack.c:1032` | `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...` |
| `corner` | function | `gui/bui_stack.c:603` | `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);` |
| `fill` | function | `gui/bui_stack.c:928` | `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...` |
| `fragment` | function | `gui/bui_stack.c:78` | `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using  * blk->block_id alo...` |
| `limits` | function | `gui/bui_stack.c:829` | `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box  * grouped this w...` |
| `made` | function | `gui/bui_stack.c:639` | `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...` |
| `ov_box_bounds` | function | `gui/bui_stack.c:19` | `static int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)` |
| `ov_content_rect` | function | `gui/bui_stack.c:62` | `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,                             do...` |
| `paint_box_and_direct_rows` | function | `gui/bui_stack.c:939` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,               ...` |
| `paint_box_decoration_grouped` | function | `gui/bui_stack.c:898` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,                                ...` |
| `paint_nested_children` | function | `gui/bui_stack.c:1509` | `void paint_nested_children(cairo_t *cr, browser_window *w,                                    con...` |
| `paint_oof_sub` | function | `gui/bui_stack.c:1108` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,                        ...` |
| `paint_owned_negz` | function | `gui/bui_stack.c:1493` | `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,                 ...` |
| `paint_positioned_one` | function | `gui/bui_stack.c:1215` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,                    ...` |
| `paint_positioned_placed` | function | `gui/bui_stack.c:1239` | `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,          ...` |
| `pinned_dy` | function | `gui/bui_stack.c:1078` | `static double pinned_dy(const browser_window *w, int box_index)` |
| `pinned_dy_at` | function | `gui/bui_stack.c:1073` | `double pinned_dy_at(const browser_window *w, int box_index, double pin)` |
| `rows` | function | `gui/bui_stack.c:77` | `* RC_IMAGE rows (see its declaration);` |
| `sub_defer_root` | function | `gui/bui_stack.c:1085` | `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` |
| `the` | function | `gui/bui_stack.c:743` | `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...` |
| `_GNU_SOURCE` | macro | `gui/bui_tabs.c:6` | `#define _GNU_SOURCE` |
| `apply_settings` | function | `gui/bui_tabs.c:27` | `static void apply_settings(browser_window *w, const stp_changes *c)` |
| `arrives` | function | `gui/bui_tabs.c:120` | `* on screen until the result arrives (deliver_fetch_result renders it). about:blank  * and local ...` |
| `chrome_hot_at` | function | `gui/bui_tabs.c:765` | `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` |
| `chrome_of` | function | `gui/bui_tabs.c:537` | `chl_layout chrome_of(const browser_window *w)` |
| `content_geometry` | function | `gui/bui_tabs.c:607` | `void content_geometry(const browser_window *w, double *top, double *height)` |
| `content_margin_x` | function | `gui/bui_tabs.c:641` | `double content_margin_x(const browser_window *w)` |
| `content_margins_x` | function | `gui/bui_tabs.c:652` | `static double content_margins_x(const browser_window *w)` |
| `content_width` | function | `gui/bui_tabs.c:657` | `double content_width(const browser_window *w)` |
| `draw_scrollbar` | function | `gui/bui_tabs.c:726` | `void draw_scrollbar(cairo_t *cr, const browser_window *w)` |
| `forget_history` | function | `gui/bui_tabs.c:19` | `static void forget_history(browser_window *w)` |
| `free_live_page` | function | `gui/bui_tabs.c:364` | `static void free_live_page(browser_window *w)` |
| `hot_actionable` | function | `gui/bui_tabs.c:777` | `int hot_actionable(const browser_window *w, ui_hot hot)` |
| `html_center_offset` | function | `gui/bui_tabs.c:667` | `double html_center_offset(const browser_window *w)` |
| `load_settings_page` | function | `gui/bui_tabs.c:73` | `static void load_settings_page(browser_window *w, const char *query, double keep_scroll)` |
| `menu_layout_of` | function | `gui/bui_tabs.c:789` | `am_layout menu_layout_of(const browser_window *w)` |
| `page_side` | function | `gui/bui_tabs.c:637` | `static double page_side(const browser_window *w, int side)` |
| `resolve` | function | `gui/bui_tabs.c:274` | `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...` |
| `scrollbar_drag_to` | function | `gui/bui_tabs.c:709` | `void scrollbar_drag_to(browser_window *w)` |
| `scrollbar_metrics` | function | `gui/bui_tabs.c:681` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,                 ...` |
| `settings_state_of` | function | `gui/bui_tabs.c:49` | `static void settings_state_of(const browser_window *w, stp_state *st)` |
| `strcmp` | function | `gui/bui_tabs.c:207` | `&& strcmp(auth_host_buf, w->auth_host) != 0)` |
| `tab_ctx_release` | function | `gui/bui_tabs.c:375` | `void tab_ctx_release(tab_ctx *c)` |
| `tab_move` | function | `gui/bui_tabs.c:549` | `void tab_move(browser_window *w, int from, int to)` |
| `tab_restore` | function | `gui/bui_tabs.c:339` | `void tab_restore(browser_window *w)` |
| `tab_save` | function | `gui/bui_tabs.c:311` | `void tab_save(browser_window *w)` |
| `tab_show_ready` | function | `gui/bui_tabs.c:404` | `static void tab_show_ready(browser_window *w)` |
| `tab_switch` | function | `gui/bui_tabs.c:413` | `void tab_switch(browser_window *w, int idx)` |
| `tab_title` | function | `gui/bui_tabs.c:576` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` |
| `tabbar_top` | function | `gui/bui_tabs.c:596` | `static double tabbar_top(const browser_window *w)` |
| `toolbar_top` | function | `gui/bui_tabs.c:603` | `double toolbar_top(const browser_window *w)` |
| `uitab_close` | function | `gui/bui_tabs.c:480` | `void uitab_close(browser_window *w, int idx)` |
| `HarfBuzz` | function | `gui/bui_text.c:178` | `* descriptor via HarfBuzz (text_shape);` |
| `_GNU_SOURCE` | macro | `gui/bui_text.c:6` | `#define _GNU_SOURCE` |
| `area` | function | `gui/bui_text.c:393` | `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding  * and border...` |
| `atoms_extend_line` | function | `gui/bui_text.c:478` | `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,                        ...` |
| `block_margins` | function | `gui/bui_text.c:358` | `void block_margins(const ui_theme *th, const rd_block *b,                           double cb_w, ...` |
| `block_style` | function | `gui/bui_text.c:330` | `void block_style(const ui_theme *th, const rd_block *b,                         double *size, int...` |
| `content_font` | function | `gui/bui_text.c:211` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family,                    ...` |
| `content_font_ex` | function | `gui/bui_text.c:189` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,                 ...` |
| `draw_slice` | function | `gui/bui_text.c:260` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` |
| `family_face` | function | `gui/bui_text.c:167` | `static const char *family_face(int family)` |
| `flow_emit_frag` | function | `gui/bui_text.c:660` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,                         ...` |
| `flow_smallcaps_word` | function | `gui/bui_text.c:733` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,                               ...` |
| `flush_line` | function | `gui/bui_text.c:545` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `frag_styled` | function | `gui/bui_text.c:278` | `int frag_styled(const rc_frag *f)` |
| `leave_inline_box` | function | `gui/bui_text.c:449` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)` |
| `line_limit` | function | `gui/bui_text.c:99` | `double line_limit(const rc_state *s, double content_w)` |
| `line_owner` | function | `gui/bui_text.c:534` | `static int line_owner(const rc_layout *L, const rc_state *s)` |
| `open_line` | function | `gui/bui_text.c:641` | `void open_line(rc_layout *L, rc_state *s)` |
| `open_line_height` | function | `gui/bui_text.c:626` | `double open_line_height(const rc_state *s, const ui_theme *th)` |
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
| `styled_advance` | function | `gui/bui_text.c:285` | `double styled_advance(cairo_t *cr, const rc_frag *f)` |
| `styled_draw` | function | `gui/bui_text.c:307` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` |
| `utf8_clen` | function | `gui/bui_text.c:227` | `size_t utf8_clen(const char *s, size_t n)` |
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
| `AA_QUEUE_MAX` | macro | `gui/bui_window.h:194` | `#define AA_QUEUE_MAX` |
| `FREEDOM_BUI_WINDOW_H` | macro | `gui/bui_window.h:7` | `#define FREEDOM_BUI_WINDOW_H` |
| `HIST_STEP_DEPTH_MAX` | macro | `gui/bui_window.h:893` | `#define HIST_STEP_DEPTH_MAX` |
| `JS_NAV_MAX` | macro | `gui/bui_window.h:891` | `#define JS_NAV_MAX` |
| `OMNI_MAX_SUGG` | macro | `gui/bui_window.h:147` | `#define OMNI_MAX_SUGG` |
| `UI_AREA_ROWS` | macro | `gui/bui_window.h:159` | `#define UI_AREA_ROWS` |
| `UI_AREA_SCROLL_W` | macro | `gui/bui_window.h:160` | `#define UI_AREA_SCROLL_W` |
| `UI_BTN_LEFT` | macro | `gui/bui_window.h:126` | `#define UI_BTN_LEFT` |
| `UI_BTN_MIDDLE` | macro | `gui/bui_window.h:127` | `#define UI_BTN_MIDDLE` |
| `UI_BUTTON_HPAD` | macro | `gui/bui_window.h:177` | `#define UI_BUTTON_HPAD` |
| `UI_CONTROL_FONT` | macro | `gui/bui_window.h:169` | `#define UI_CONTROL_FONT` |
| `UI_CURSOR_SIZE` | macro | `gui/bui_window.h:145` | `#define UI_CURSOR_SIZE` |
| `UI_FIELD_AVG_ADVANCE` | macro | `gui/bui_window.h:157` | `#define UI_FIELD_AVG_ADVANCE` |
| `UI_FIELD_COLS` | macro | `gui/bui_window.h:156` | `#define UI_FIELD_COLS` |
| `UI_FIELD_MAX_ADVANCE` | macro | `gui/bui_window.h:158` | `#define UI_FIELD_MAX_ADVANCE` |
| `UI_FIELD_PAD_X` | macro | `gui/bui_window.h:162` | `#define UI_FIELD_PAD_X` |
| `UI_FIELD_PAD_Y` | macro | `gui/bui_window.h:163` | `#define UI_FIELD_PAD_Y` |
| `UI_FIELD_RADIUS` | macro | `gui/bui_window.h:161` | `#define UI_FIELD_RADIUS` |
| `UI_FORM_FIELDS_MAX` | macro | `gui/bui_window.h:178` | `#define UI_FORM_FIELDS_MAX` |
| `UI_HOT_NONE` | macro | `gui/bui_window.h:201` | `#define UI_HOT_NONE` |
| `UI_HOT_PART` | macro | `gui/bui_window.h:202` | `#define UI_HOT_PART(h)` |
| `UI_HOT_TAB` | macro | `gui/bui_window.h:203` | `#define UI_HOT_TAB(h)` |
| `UI_IMAGE_MAX_BODY` | macro | `gui/bui_window.h:216` | `#define UI_IMAGE_MAX_BODY` |
| `UI_INPUT_MEASURE_W` | macro | `gui/bui_window.h:175` | `#define UI_INPUT_MEASURE_W` |
| `UI_INPUT_PAD` | macro | `gui/bui_window.h:166` | `#define UI_INPUT_PAD` |
| `UI_INPUT_WIDTH` | macro | `gui/bui_window.h:176` | `#define UI_INPUT_WIDTH` |
| `UI_LIST_INDENT` | macro | `gui/bui_window.h:131` | `#define UI_LIST_INDENT` |
| `UI_MARGIN` | macro | `gui/bui_window.h:125` | `#define UI_MARGIN` |
| `UI_MAX_TABS` | macro | `gui/bui_window.h:261` | `#define UI_MAX_TABS` |
| `UI_OMNI_ROW_H` | macro | `gui/bui_window.h:148` | `#define UI_OMNI_ROW_H` |
| `UI_OVERLINE_OFFSET` | macro | `gui/bui_window.h:186` | `#define UI_OVERLINE_OFFSET` |
| `UI_PLACEHOLDER_OPACITY` | macro | `gui/bui_window.h:153` | `#define UI_PLACEHOLDER_OPACITY` |
| `UI_READER_COLUMN_W` | macro | `gui/bui_window.h:775` | `#define UI_READER_COLUMN_W` |
| `UI_RESIZE_MARGIN` | macro | `gui/bui_window.h:142` | `#define UI_RESIZE_MARGIN` |
| `UI_SCROLLBAR_MIN` | macro | `gui/bui_window.h:137` | `#define UI_SCROLLBAR_MIN` |
| `UI_SCROLLBAR_PAD` | macro | `gui/bui_window.h:138` | `#define UI_SCROLLBAR_PAD` |
| `UI_SCROLLBAR_W` | macro | `gui/bui_window.h:136` | `#define UI_SCROLLBAR_W` |
| `UI_SELECT_ARROW_W` | macro | `gui/bui_window.h:165` | `#define UI_SELECT_ARROW_W` |
| `UI_SELECT_PAD_L` | macro | `gui/bui_window.h:164` | `#define UI_SELECT_PAD_L` |
| `UI_SLICE_MAX` | macro | `gui/bui_window.h:190` | `#define UI_SLICE_MAX` |
| `UI_STRIKE_OFFSET` | macro | `gui/bui_window.h:185` | `#define UI_STRIKE_OFFSET` |
| `UI_TOAST_PAD` | macro | `gui/bui_window.h:146` | `#define UI_TOAST_PAD` |
| `UI_TOOLBAR_H` | macro | `gui/bui_window.h:124` | `#define UI_TOOLBAR_H` |
| `UI_TWO_PI` | macro | `gui/bui_window.h:149` | `#define UI_TWO_PI` |
| `UI_UNDERLINE_OFFSET` | macro | `gui/bui_window.h:183` | `#define UI_UNDERLINE_OFFSET` |
| `UI_UNDERLINE_THICK` | macro | `gui/bui_window.h:184` | `#define UI_UNDERLINE_THICK` |
| `addr` | type_alias | `gui/bui_window.h:753` | `typedef struct fip_hit { uintptr_t addr;` |
| `allowlisted` | type_alias | `gui/bui_window.h:833` | `typedef struct fetch_prep { int allowlisted;` |
| `browser_window` | struct | `gui/bui_window.h:347` | `` |
| `bs` | type_alias | `gui/bui_window.h:319` | `typedef struct tab_ctx { browser_state bs;` |
| `delay` | function | `gui/bui_window.h:487` | `* timer delay (tab_page.next_timer_ms);` |
| `fetch_job` | struct | `gui/bui_window.h:844` | `` |
| `fetch_prep` | struct | `gui/bui_window.h:833` | `` |
| `fields` | function | `gui/bui_window.h:265` | `* fields (so the 200+ render/event call sites stay unchanged);` |
| `fip_hit` | struct | `gui/bui_window.h:754` | `` |
| `freebug_window` | type_alias | `gui/bui_window.h:763` | `typedef struct freebug_window freebug_window;` |
| `gui_load` | struct | `gui/bui_window.h:842` | `` |
| `gui_load` | struct | `gui/bui_window.h:896` | `` |
| `gui_net_ctx` | struct | `gui/bui_window.h:822` | `` |
| `gui_sub_prep` | struct | `gui/bui_window.h:807` | `` |
| `l` | type_alias | `gui/bui_window.h:896` | `typedef struct gui_load { pgl_load l;` |
| `landed` | function | `gui/bui_window.h:470` | `* yet when the document landed (spec/anchor.md);` |
| `ln` | type_alias | `gui/bui_window.h:806` | `typedef struct gui_sub_prep { ln_result ln;` |
| `main` | function | `gui/bui_window.h:667` | `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...` |
| `page_live` | struct | `gui/bui_window.h:273` | `` |
| `pl` | type_alias | `gui/bui_window.h:798` | `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;` |
| `repl_edges` | struct | `gui/bui_window.h:798` | `` |
| `sub_defer_item` | struct | `gui/bui_window.h:510` | `` |
| `tab_ctx` | struct | `gui/bui_window.h:320` | `` |
| `tab_page` | struct | `gui/bui_window.h:766` | `` |
| `ui_bg_image` | struct | `gui/bui_window.h:250` | `` |
| `ui_hot` | type_alias | `gui/bui_window.h:200` | `typedef int ui_hot;` |
| `ui_image` | struct | `gui/bui_window.h:235` | `` |
| `ui_input_state` | struct | `gui/bui_window.h:208` | `` |
| `win_act` | struct | `gui/bui_window.h:639` | `` |
| `write_fd` | type_alias | `gui/bui_window.h:843` | `typedef struct fetch_job { int write_fd;` |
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
| `FP_TIMER_RESOLUTION_MS` | macro | `include/anti_fp.h:22` | `#define FP_TIMER_RESOLUTION_MS` |
| `FP_USER_AGENT` | macro | `include/anti_fp.h:31` | `#define FP_USER_AGENT` |
| `FREEDOM_ANTI_FP_H` | macro | `include/anti_fp.h:2` | `#define FREEDOM_ANTI_FP_H` |
| `domain` | function | `include/anti_fp.h:77` | `* registrable domain (eTLD+1). Same (session_key, domain) => same key (poisoning * is stable within a site);` |
| `fp_accept_language` | function | `include/anti_fp.h:44` | `const char *fp_accept_language(void);` |
| `fp_accept_language_header` | function | `include/anti_fp.h:45` | `const char *fp_accept_language_header(void);` |
| `fp_app_code_name` | function | `include/anti_fp.h:57` | `const char *fp_app_code_name(void);` |
| `fp_app_name` | function | `include/anti_fp.h:59` | `const char *fp_app_name(void);` |
| `fp_bucket_screen` | function | `include/anti_fp.h:69` | `void fp_bucket_screen(int w, int h, int *out_w, int *out_h);` |
| `fp_build_id` | function | `include/anti_fp.h:62` | `const char *fp_build_id(void);` |
| `fp_coarsen_time_ms` | function | `include/anti_fp.h:39` | `uint64_t fp_coarsen_time_ms(uint64_t raw_ms);` |
| `fp_cookie_enabled` | function | `include/anti_fp.h:65` | `int fp_cookie_enabled(void);` |
| `fp_device_memory_gb` | function | `include/anti_fp.h:50` | `int fp_device_memory_gb(void);` |
| `fp_hardware_concurrency` | function | `include/anti_fp.h:49` | `int fp_hardware_concurrency(void);` |
| `fp_max_touch_points` | function | `include/anti_fp.h:63` | `int fp_max_touch_points(void);` |
| `fp_on_line` | function | `include/anti_fp.h:64` | `int fp_on_line(void);` |
| `fp_origin_key` | function | `include/anti_fp.h:84` | `uint64_t fp_origin_key(uint64_t session_key, const char *registrable_domain);` |
| `fp_oscpu` | function | `include/anti_fp.h:61` | `const char *fp_oscpu(void);` |
| `fp_perturb` | function | `include/anti_fp.h:74` | `void fp_perturb(uint8_t *buf, size_t len, uint64_t session_key);` |
| `fp_platform` | function | `include/anti_fp.h:47` | `const char *fp_platform(void);` |
| `fp_product` | function | `include/anti_fp.h:58` | `const char *fp_product(void);` |
| `fp_product_sub` | function | `include/anti_fp.h:60` | `const char *fp_product_sub(void);` |
| `fp_timer_resolution_ms` | function | `include/anti_fp.h:38` | `uint64_t fp_timer_resolution_ms(void);` |
| `fp_timezone` | function | `include/anti_fp.h:46` | `const char *fp_timezone(void);` |
| `fp_user_agent` | function | `include/anti_fp.h:43` | `const char *fp_user_agent(void);` |
| `fp_vendor` | function | `include/anti_fp.h:48` | `const char *fp_vendor(void);` |
| `probability` | function | `include/anti_fp.h:79` | `* keys with overwhelming probability (canvas/audio noise is not linkable across * sites, defeating cross-origin...` |
| `properties` | function | `include/anti_fp.h:53` | `* Legacy navigator properties (Hito 30b): normalized Firefox values shared by * js_env and the network layer so JS...` |
| `AM_GAP_Y` | macro | `include/app_menu.h:21` | `#define AM_GAP_Y` |
| `AM_MAX_ROWS` | macro | `include/app_menu.h:24` | `#define AM_MAX_ROWS` |
| `AM_PAD` | macro | `include/app_menu.h:20` | `#define AM_PAD` |
| `AM_PANEL_W` | macro | `include/app_menu.h:15` | `#define AM_PANEL_W` |
| `AM_ROW_H` | macro | `include/app_menu.h:16` | `#define AM_ROW_H` |
| `AM_ROW_MIN_H` | macro | `include/app_menu.h:17` | `#define AM_ROW_MIN_H` |
| `AM_SEP_H` | macro | `include/app_menu.h:19` | `#define AM_SEP_H` |
| `AM_ZOOM_BTN_W` | macro | `include/app_menu.h:22` | `#define AM_ZOOM_BTN_W` |
| `AM_ZOOM_H` | macro | `include/app_menu.h:18` | `#define AM_ZOOM_H` |
| `AM_ZOOM_LABEL_W` | macro | `include/app_menu.h:23` | `#define AM_ZOOM_LABEL_W` |
| `FREEDOM_APP_MENU_H` | macro | `include/app_menu.h:2` | `#define FREEDOM_APP_MENU_H` |
| `action` | type_alias | `include/app_menu.h:50` | `typedef struct am_item { am_action action;` |
| `am_action` | enum | `include/app_menu.h:26` | `` |
| `am_count` | function | `include/app_menu.h:68` | `int am_count(void);` |
| `am_hit` | function | `include/app_menu.h:84` | `int am_hit(const am_layout *l, double x, double y, am_part *part);` |
| `am_item` | struct | `include/app_menu.h:51` | `` |
| `am_item_at` | function | `include/app_menu.h:71` | `const am_item *am_item_at(int row);` |
| `am_layout` | struct | `include/app_menu.h:60` | `` |
| `am_part` | enum | `include/app_menu.h:43` | `` |
| `am_rect` | struct | `include/app_menu.h:58` | `` |
| `am_row_of` | function | `include/app_menu.h:74` | `int am_row_of(am_action a);` |
| `am_step` | function | `include/app_menu.h:88` | `int am_step(int row, int dir);` |
| `h` | type_alias | `include/app_menu.h:57` | `typedef struct am_rect { double x, y, w, h;` |
| `height` | function | `include/app_menu.h:77` | `* bounds the panel height (rows compress down to AM_ROW_MIN_H, never beyond the * panel). Non-finite inputs are...` |
| `panel` | type_alias | `include/app_menu.h:59` | `typedef struct am_layout { am_rect panel;` |
| `AUS_PIPE_HLS` | macro | `include/audio_sink.h:19` | `#define AUS_PIPE_HLS` |
| `AUS_PIPE_LIVE` | macro | `include/audio_sink.h:20` | `#define AUS_PIPE_LIVE` |
| `FREEDOM_AUDIO_SINK_H` | macro | `include/audio_sink.h:2` | `#define FREEDOM_AUDIO_SINK_H` |
| `aus_init` | function | `include/audio_sink.h:31` | `void aus_init(aus_sink *s, int pipe_bytes);` |
| `aus_play` | function | `include/audio_sink.h:33` | `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms);` |
| `aus_sink` | struct | `include/audio_sink.h:22` | `` |
| `aus_stop` | function | `include/audio_sink.h:35` | `void aus_stop(aus_sink *s);` |
| `pid` | type_alias | `include/audio_sink.h:21` | `typedef struct aus_sink { pid_t pid;` |
| `ABSENT` | function | `include/block_flow.h:26` | `* as ABSENT (0) rather than propagated: a poisoned length must not spread into * the geometry of the rest of the...` |
| `FREEDOM_BLOCK_FLOW_H` | macro | `include/block_flow.h:11` | `#define FREEDOM_BLOCK_FLOW_H` |
| `bf_collapse_n` | function | `include/block_flow.h:33` | `* bf_collapse_n((double[])` |
| `bf_margins_adjoin` | function | `include/block_flow.h:43` | `int bf_margins_adjoin(double border_px, double padding_px);` |
| `BB_MAX_PIXELS` | macro | `include/box_blur.h:12` | `#define BB_MAX_PIXELS` |
| `FREEDOM_BOX_BLUR_H` | macro | `include/box_blur.h:2` | `#define FREEDOM_BOX_BLUR_H` |
| `alpha` | function | `include/box_blur.h:27` | `* no pixel has alpha (nothing to blur), 1 otherwise. Everything outside rect stays 0 after the blur, * so blurring...` |
| `bb_box_sizes` | function | `include/box_blur.h:16` | `int bb_box_sizes(double sigma, int sizes[3]);` |
| `wider` | function | `include/box_blur.h:21` | `* BB_BOX_MAX px or wider (buffer untouched). One scratch copy of w x h bytes. */ int bb_blur_a8(unsigned char *buf...` |
| `FREEDOM_BOX_HIT_H` | macro | `include/box_hit.h:2` | `#define FREEDOM_BOX_HIT_H` |
| `bh_rect` | struct | `include/box_hit.h:17` | `` |
| `h` | type_alias | `include/box_hit.h:16` | `typedef struct bh_rect { double x, y, w, h;` |
| `BX_TAG_NAME_MAX` | macro | `include/box_style.h:33` | `#define BX_TAG_NAME_MAX` |
| `BX_TROLE_NONE` | function | `include/box_style.h:144` | `* BX_TROLE_NONE (an unrecognised element joins no table -- fail closed). */ bx_table_role bx_table_role_of(const...` |
| `FREEDOM_BOX_STYLE_H` | macro | `include/box_style.h:2` | `#define FREEDOM_BOX_STYLE_H` |
| `block` | function | `include/box_style.h:227` | `* indefinite containing block (cb_h < 0) the value behaves as auto: -1. * Without a percentage it is px_val...` |
| `box` | function | `include/box_style.h:115` | `* in_list nonzero when the block sits inside a list item: it then takes * the <li> box (zero margin), keeping items...` |
| `bx_background_layer` | function | `include/box_style.h:338` | `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h, double *out_x, double *out_y);` |
| `bx_bg_layer` | struct | `include/box_style.h:328` | `` |
| `bx_border_box_h` | function | `include/box_style.h:221` | `double bx_border_box_h(double declared_h, int border_box, double pad_t, double pad_b, double bord_t, double bord_b);` |
| `bx_border_span` | function | `include/box_style.h:293` | `double bx_border_span(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` |
| `bx_box` | struct | `include/box_style.h:50` | `` |
| `bx_content_cap` | function | `include/box_style.h:282` | `double bx_content_cap(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` |
| `bx_definite_content_h` | function | `include/box_style.h:242` | `double bx_definite_content_h(double h, double min_h, double max_h, int border_box, double v_edges);` |
| `bx_display` | enum | `include/box_style.h:35` | `` |
| `bx_display_name` | function | `include/box_style.h:156` | `const char *bx_display_name(bx_display d);` |
| `bx_edges` | struct | `include/box_style.h:46` | `` |
| `bx_flex_max_clamp` | function | `include/box_style.h:299` | `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box, double pad_bord_h, double margin_h);` |
| `bx_flex_min_clamp` | function | `include/box_style.h:305` | `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box, double pad_bord_h, double margin_h);` |
| `bx_hplace` | struct | `include/box_style.h:63` | `` |
| `bx_line_height_px` | function | `include/box_style.h:240` | `double bx_line_height_px(int line_scale, double font_px);` |
| `bx_lp_px` | function | `include/box_style.h:268` | `double bx_lp_px(int px_val, int pct_pm, double basis);` |
| `bx_rel_shift` | function | `include/box_style.h:274` | `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis);` |
| `bx_replaced_box` | function | `include/box_style.h:207` | `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den, double avail_w, double *out_w, double *out_h);` |
| `bx_status` | enum | `include/box_style.h:56` | `` |
| `bx_table_role` | enum | `include/box_style.h:127` | `` |
| `bx_ua_tag` | enum | `include/box_style.h:84` | `` |
| `bx_width_cap` | function | `include/box_style.h:183` | `double bx_width_cap(int w_px, int w_pct, double avail_w);` |
| `bx_width_cap2` | function | `include/box_style.h:188` | `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w);` |
| `display` | type_alias | `include/box_style.h:49` | `typedef struct bx_box { bx_display display;` |
| `left` | type_alias | `include/box_style.h:46` | `typedef struct bx_edges { double top, right, bottom, left;` |
| `nat_h` | type_alias | `include/box_style.h:328` | `typedef struct bx_bg_layer { double nat_w, nat_h;` |
| `page` | function | `include/box_style.h:246` | `* instead of letting it extend the page (CSS 2.1 section 10.7 + 11.1.1). That * is the case unless BOTH overflow...` |
| `x_off` | type_alias | `include/box_style.h:63` | `typedef struct bx_hplace { double x_off;` |
| `BT_ALIGN_CENTER` | macro | `include/box_tree.h:59` | `#define BT_ALIGN_CENTER` |
| `BT_ALIGN_END` | macro | `include/box_tree.h:60` | `#define BT_ALIGN_END` |
| `BT_ALIGN_START` | macro | `include/box_tree.h:58` | `#define BT_ALIGN_START` |
| `BT_ALIGN_STRETCH` | macro | `include/box_tree.h:61` | `#define BT_ALIGN_STRETCH` |
| `BT_MAUTO_LEFT` | macro | `include/box_tree.h:64` | `#define BT_MAUTO_LEFT` |
| `BT_MAUTO_RIGHT` | macro | `include/box_tree.h:65` | `#define BT_MAUTO_RIGHT` |
| `BT_MAX_CHILDREN` | macro | `include/box_tree.h:36` | `#define BT_MAX_CHILDREN` |
| `BT_MAX_DEPTH` | macro | `include/box_tree.h:35` | `#define BT_MAX_DEPTH` |
| `BT_MAX_POSITIONED` | macro | `include/box_tree.h:42` | `#define BT_MAX_POSITIONED` |
| `BT_POS_ABSOLUTE` | macro | `include/box_tree.h:49` | `#define BT_POS_ABSOLUTE` |
| `BT_POS_FIXED` | macro | `include/box_tree.h:50` | `#define BT_POS_FIXED` |
| `BT_POS_RELATIVE` | macro | `include/box_tree.h:48` | `#define BT_POS_RELATIVE` |
| `BT_POS_STATIC` | macro | `include/box_tree.h:47` | `#define BT_POS_STATIC` |
| `BT_POS_STICKY` | macro | `include/box_tree.h:51` | `#define BT_POS_STICKY` |
| `FREEDOM_BOX_TREE_H` | macro | `include/box_tree.h:2` | `#define FREEDOM_BOX_TREE_H` |
| `bottom` | function | `include/box_tree.h:220` | `* bottom with auto top still anchors bottom (R8). * `placed` (may be NULL) marks which boxes have an in-flow rect in...` |
| `box_index` | type_alias | `include/box_tree.h:149` | `typedef struct bt_positioned { size_t box_index;` |
| `bt_box_hidden` | function | `include/box_tree.h:245` | `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid);` |
| `bt_containing_block` | function | `include/box_tree.h:292` | `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y...` |
| `bt_defer_roots` | function | `include/box_tree.h:315` | `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos, const char...` |
| `bt_fixed_pinned` | function | `include/box_tree.h:278` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_in_subtree` | function | `include/box_tree.h:251` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid);` |
| `bt_node` | struct | `include/box_tree.h:67` | `` |
| `bt_oof_anchor` | function | `include/box_tree.h:265` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_oof_root` | function | `include/box_tree.h:266` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_position_of` | function | `include/box_tree.h:205` | `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y, const...` |
| `bt_positioned` | struct | `include/box_tree.h:149` | `` |
| `bt_status` | enum | `include/box_tree.h:156` | `` |
| `closed` | function | `include/box_tree.h:34` | `* fails closed (BT_ERR_RANGE) instead of overflowing the stack. */ #define BT_MAX_DEPTH 64u #define BT_MAX_CHILDREN...` |
| `display` | type_alias | `include/box_tree.h:66` | `typedef struct bt_node { bx_display display;` |
| `flow` | function | `include/box_tree.h:213` | `* position is where the box would have started in flow (CSS 2.2 §10.3.7/§10.6.4);` |
| `insets` | function | `include/box_tree.h:282` | `* minus the two insets (px half + per-mille half of cb), an auto/unset inset * counting 0, never below 0. *both (may...` |
| `line` | function | `include/box_tree.h:118` | `* its line (already resolved from align-self / the * container's align-items by the caller). */ /* this node as a...` |
| `node` | function | `include/box_tree.h:165` | `* node (x/y parent-relative, w/h border-box). display:none nodes get a zero rect and * take no space. The caller...` |
| `one` | function | `include/box_tree.h:101` | `* of forcing them all onto one (flex-wrap);` |
| `placed` | function | `include/box_tree.h:227` | `* box counts as placed (legacy behaviour). * bt_resolve_positioning delegates with NULL arrays (legacy behaviour)....` |
| `BROWSER_CLOSED_MAX` | macro | `include/browser.h:185` | `#define BROWSER_CLOSED_MAX` |
| `BROWSER_STATUS_DURATION_MS` | macro | `include/browser.h:25` | `#define BROWSER_STATUS_DURATION_MS` |
| `BROWSER_STATUS_MAX` | macro | `include/browser.h:24` | `#define BROWSER_STATUS_MAX` |
| `BROWSER_URL_MAX` | macro | `include/browser.h:21` | `#define BROWSER_URL_MAX` |
| `FREEDOM_BROWSER_H` | macro | `include/browser.h:2` | `#define FREEDOM_BROWSER_H` |
| `browser_abort_pending` | function | `include/browser.h:108` | `int browser_abort_pending(browser_state *bs);` |
| `browser_can_back` | function | `include/browser.h:126` | `int browser_can_back(const browser_state *bs);` |
| `browser_can_forward` | function | `include/browser.h:127` | `int browser_can_forward(const browser_state *bs);` |
| `browser_closed` | struct | `include/browser.h:186` | `` |
| `browser_closed_pop` | function | `include/browser.h:197` | `int browser_closed_pop(browser_closed *c, char *out, size_t cap);` |
| `browser_commit_pending` | function | `include/browser.h:107` | `void browser_commit_pending(browser_state *bs);` |
| `browser_current_url` | function | `include/browser.h:128` | `const char *browser_current_url(const browser_state *bs);` |
| `browser_doc_index` | function | `include/browser.h:116` | `int browser_doc_index(const browser_state *bs);` |
| `browser_entry_doc` | function | `include/browser.h:112` | `int browser_entry_doc(const browser_state *bs, size_t pos);` |
| `browser_entry_scroll` | function | `include/browser.h:123` | `double browser_entry_scroll(const browser_state *bs);` |
| `browser_free` | function | `include/browser.h:80` | `void browser_free(browser_state *bs);` |
| `browser_has_pending` | function | `include/browser.h:109` | `int browser_has_pending(const browser_state *bs);` |
| `browser_is_exception` | function | `include/browser.h:131` | `int browser_is_exception(const browser_state *bs, const char *host);` |
| `browser_set_entry_scroll` | function | `include/browser.h:122` | `void browser_set_entry_scroll(browser_state *bs, double scroll);` |
| `browser_set_page` | function | `include/browser.h:85` | `* browser_set_page() with the result. */ browser_status browser_navigate(browser_state *bs, const char *url);` |
| `browser_state` | struct | `include/browser.h:27` | `` |
| `browser_status` | enum | `include/browser.h:65` | `` |
| `browser_status_text` | function | `include/browser.h:182` | `const char *browser_status_text(const browser_state *bs, uint64_t now_ms);` |
| `browser_url_bar_delete_selection` | function | `include/browser.h:167` | `int browser_url_bar_delete_selection(browser_state *bs);` |
| `browser_url_bar_selection` | function | `include/browser.h:163` | `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len);` |
| `copied` | function | `include/browser.h:175` | `* copied (truncated to fit) and shown until now_ms reaches the expiry * (now_ms + BROWSER_STATUS_DURATION_MS). A...` |
| `one` | function | `include/browser.h:104` | `* A navigate while pending first aborts the pending one (the new one replaces it);` |
| `state` | function | `include/browser.h:76` | `* state (frees old history and page buffers). */ browser_status browser_init(browser_state *bs);` |
| `FREEDOM_CACHED_FETCH_H` | macro | `include/cached_fetch.h:2` | `#define FREEDOM_CACHED_FETCH_H` |
| `cf_attach_redirect_memory` | function | `include/cached_fetch.h:38` | `void cf_attach_redirect_memory(hc_store *store);` |
| `cf_set_store` | function | `include/cached_fetch.h:30` | `void cf_set_store(hc_store *store);` |
| `cf_store` | function | `include/cached_fetch.h:31` | `hc_store *cf_store(void);` |
| `C2D_MAX_CLIPS` | macro | `include/canvas2d.h:33` | `#define C2D_MAX_CLIPS` |
| `C2D_MAX_CLIP_DATA` | macro | `include/canvas2d.h:34` | `#define C2D_MAX_CLIP_DATA` |
| `C2D_MAX_DASH` | macro | `include/canvas2d.h:25` | `#define C2D_MAX_DASH` |
| `C2D_MAX_DASH_SEGMENTS` | macro | `include/canvas2d.h:30` | `#define C2D_MAX_DASH_SEGMENTS` |
| `C2D_MAX_PIXELS` | macro | `include/canvas2d.h:22` | `#define C2D_MAX_PIXELS` |
| `C2D_MAX_SCALE` | macro | `include/canvas2d.h:28` | `#define C2D_MAX_SCALE` |
| `C2D_MAX_SIDE` | macro | `include/canvas2d.h:23` | `#define C2D_MAX_SIDE` |
| `C2D_MAX_STATE` | macro | `include/canvas2d.h:24` | `#define C2D_MAX_STATE` |
| `C2D_MAX_STOPS` | macro | `include/canvas2d.h:26` | `#define C2D_MAX_STOPS` |
| `FREEDOM_CANVAS2D_H` | macro | `include/canvas2d.h:2` | `#define FREEDOM_CANVAS2D_H` |
| `c2d_begin_path` | function | `include/canvas2d.h:88` | `void c2d_begin_path(c2d_canvas *c);` |
| `c2d_bezier_to` | function | `include/canvas2d.h:93` | `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, double y);` |
| `c2d_canvas` | type_alias | `include/canvas2d.h:35` | `typedef struct c2d_canvas c2d_canvas;` |
| `c2d_cap` | enum | `include/canvas2d.h:46` | `` |
| `c2d_clear_rect` | function | `include/canvas2d.h:113` | `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_clip` | function | `include/canvas2d.h:102` | `void c2d_clip(c2d_canvas *c, int evenodd);` |
| `c2d_close_path` | function | `include/canvas2d.h:91` | `void c2d_close_path(c2d_canvas *c);` |

Next: [SYMBOLS_p5.md](SYMBOLS_p5.md)
