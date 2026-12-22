# Symbols (page 5 of 33)
Previous: [SYMBOLS_p4.md](SYMBOLS_p4.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `on_tab_async` | function | `gui/bui_shared.h:890` | `void on_tab_async(browser_window *w);` |
| `one` | function | `gui/bui_shared.h:491` | `* not one (the one-line atoms of reconcile_boxes_below are cheaper and stay there). */ size_t flow_line_atom(cairo_t...` |
| `oof_static_note` | function | `gui/bui_shared.h:520` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y);` |
| `oof_static_shift` | function | `gui/bui_shared.h:525` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy);` |
| `oof_static_xy` | function | `gui/bui_shared.h:526` | `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w, const pv_box_def *root, double *x...` |
| `open_internal` | function | `gui/bui_shared.h:792` | `void open_internal(browser_window *w, const char *url);` |
| `open_line` | function | `gui/bui_shared.h:318` | `void open_line(rc_layout *L, rc_state *s);` |
| `open_line_height` | function | `gui/bui_shared.h:317` | `double open_line_height(const rc_state *s, const ui_theme *th);` |
| `open_link_background` | function | `gui/bui_shared.h:793` | `void open_link_background(browser_window *w, const char *href);` |
| `open_site_panel` | function | `gui/bui_shared.h:911` | `void open_site_panel(browser_window *w);` |
| `ov_box_bounds` | function | `gui/bui_shared.h:683` | `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out);` |
| `ov_box_clips` | function | `gui/bui_shared.h:613` | `int ov_box_clips(const pv_box_def *d);` |
| `ov_collect_chain` | function | `gui/bui_shared.h:642` | `int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap);` |
| `ov_reconcile` | function | `gui/bui_shared.h:680` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int stop...` |
| `page_gutter` | function | `gui/bui_shared.h:259` | `double page_gutter(const browser_window *w);` |
| `page_host_allowlisted` | function | `gui/bui_shared.h:129` | `int page_host_allowlisted(const browser_window *w);` |
| `page_js_host_allowlisted` | function | `gui/bui_shared.h:218` | `int page_js_host_allowlisted(const browser_window *w);` |
| `page_key_default` | function | `gui/bui_shared.h:962` | `void page_key_default(browser_window *w, xkb_keysym_t sym);` |
| `page_layout_at` | function | `gui/bui_shared.h:654` | `rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy);` |
| `page_layout_count` | function | `gui/bui_shared.h:653` | `size_t page_layout_count(const rc_layout *L);` |
| `page_leave` | function | `gui/bui_shared.h:235` | `void page_leave(browser_window *w);` |
| `page_policy_host` | function | `gui/bui_shared.h:128` | `int page_policy_host(const browser_window *w, char *out, size_t cap);` |
| `page_trusted` | function | `gui/bui_shared.h:220` | `int page_trusted(const browser_window *w);` |
| `pagemenu_allowed` | function | `gui/bui_shared.h:989` | `void pagemenu_allowed(browser_window *w, int prevented);` |
| `pagemenu_close` | function | `gui/bui_shared.h:991` | `void pagemenu_close(browser_window *w);` |
| `pagemenu_key` | function | `gui/bui_shared.h:996` | `int pagemenu_key(browser_window *w, xkb_keysym_t sym);` |
| `pagemenu_motion` | function | `gui/bui_shared.h:995` | `int pagemenu_motion(browser_window *w, double x, double y);` |
| `pagemenu_open` | function | `gui/bui_shared.h:987` | `void pagemenu_open(browser_window *w, double x, double y, int force);` |
| `pagemenu_paint` | function | `gui/bui_shared.h:997` | `void pagemenu_paint(cairo_t *cr, browser_window *w);` |
| `pagemenu_press` | function | `gui/bui_shared.h:994` | `int pagemenu_press(browser_window *w, double x, double y);` |
| `pagemenu_release` | function | `gui/bui_shared.h:988` | `void pagemenu_release(browser_window *w, double x, double y);` |
| `pagemenu_shown` | function | `gui/bui_shared.h:992` | `int pagemenu_shown(const browser_window *w);` |
| `pagemenu_step` | function | `gui/bui_shared.h:990` | `int pagemenu_step(browser_window *w, uint64_t now);` |
| `paint_box_and_direct_rows` | function | `gui/bui_shared.h:709` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left...` |
| `paint_box_borders` | function | `gui/bui_shared.h:599` | `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h, double rad, const...` |
| `paint_box_decoration` | function | `gui/bui_shared.h:601` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy, const ui_bg_image *bgimg, const...` |
| `paint_box_decoration_grouped` | function | `gui/bui_shared.h:707` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w, const rc_box *bx, double ox, double oy);` |
| `paint_canvas_background` | function | `gui/bui_shared.h:741` | `void paint_canvas_background(cairo_t *cr, rc_layout *L);` |
| `paint_content_row` | function | `gui/bui_shared.h:607` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry...` |
| `paint_content_row_ex` | function | `gui/bui_shared.h:610` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double...` |
| `paint_doc_layout` | function | `gui/bui_shared.h:876` | `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_w...` |
| `paint_image_row` | function | `gui/bui_shared.h:562` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `paint_mse_frame` | function | `gui/bui_shared.h:577` | `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h);` |
| `paint_nested_children` | function | `gui/bui_shared.h:734` | `void paint_nested_children(cairo_t *cr, browser_window *w, const rc_layout *L, int parent_id, double left, double...` |
| `paint_oof_sub` | function | `gui/bui_shared.h:724` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub, int anchor, double left, double origin...` |
| `paint_owned_negz` | function | `gui/bui_shared.h:731` | `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_top...` |
| `paint_positioned_layer` | function | `gui/bui_shared.h:742` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th, rc_layout *L, double left, double...` |
| `paint_positioned_one` | function | `gui/bui_shared.h:727` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th, const bt_positioned *pb, double left...` |
| `paint_replaced_frame` | function | `gui/bui_shared.h:82` | `void paint_replaced_frame(cairo_t *cr, const rd_doc *doc, const rd_block *b, const repl_edges *e, double x, double...` |
| `paint_structured` | function | `gui/bui_shared.h:751` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top, double content_h);` |
| `paint_svg_box` | function | `gui/bui_shared.h:640` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double ow, double oh...` |
| `paint_video_row` | function | `gui/bui_shared.h:583` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `pane_caret` | function | `gui/bui_shared.h:868` | `void pane_caret(doc_pane *p, int delta, int edge);` |
| `pane_focus` | function | `gui/bui_shared.h:866` | `void pane_focus(doc_pane *p, dom_node_id focus);` |
| `pane_free` | function | `gui/bui_shared.h:861` | `void pane_free(doc_pane *p);` |
| `pane_geometry` | function | `gui/bui_shared.h:873` | `void pane_geometry(const doc_pane *p, jg_table *g);` |
| `pane_height` | function | `gui/bui_shared.h:869` | `int pane_height(const doc_pane *p);` |
| `pane_hit` | function | `gui/bui_shared.h:871` | `void pane_hit(doc_pane *p, double x, double y, doc_hit *out);` |
| `pane_new` | function | `gui/bui_shared.h:860` | `doc_pane *pane_new(int view_w, int view_h);` |
| `pane_paint` | function | `gui/bui_shared.h:870` | `cairo_surface_t *pane_paint(doc_pane *p);` |
| `pane_ready` | function | `gui/bui_shared.h:865` | `int pane_ready(const doc_pane *p);` |
| `pane_select` | function | `gui/bui_shared.h:984` | `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh);` |
| `pane_set` | function | `gui/bui_shared.h:863` | `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx, dom_node_id...` |
| `pane_set_fonts` | function | `gui/bui_shared.h:862` | `void pane_set_fonts(doc_pane *p, pgl_fonts *f);` |
| `pane_wheel` | function | `gui/bui_shared.h:872` | `int pane_wheel(doc_pane *p, double x, double y, double delta);` |
| `panel_launch` | function | `gui/bui_shared.h:854` | `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh);` |
| `pinned_dy_at` | function | `gui/bui_shared.h:715` | `double pinned_dy_at(const browser_window *w, int box_index, double pin);` |
| `place_inline_replaced` | function | `gui/bui_shared.h:336` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const browser_window *w, const...` |
| `place_line_atom` | function | `gui/bui_shared.h:495` | `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row);` |
| `placeholder_display_size` | function | `gui/bui_shared.h:89` | `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `png_content_box` | function | `gui/bui_shared.h:754` | `void png_content_box(const browser_window *w, double page_w, double png_margin, double *left, double *content_w);` |
| `position_doc` | function | `gui/bui_shared.h:539` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w, double vp_h, rc_layout *L);` |
| `positioned_matrix` | function | `gui/bui_shared.h:717` | `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` |
| `positioned_unproject` | function | `gui/bui_shared.h:721` | `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double...` |
| `prepare_fetch` | function | `gui/bui_shared.h:202` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg, fetch_prep *pr);` |
| `preview_drop` | function | `gui/bui_shared.h:901` | `void preview_drop(browser_window *w);` |
| `preview_step` | function | `gui/bui_shared.h:902` | `int preview_step(browser_window *w, uint64_t now);` |
| `print_layout` | function | `gui/bui_shared.h:290` | `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w);` |
| `profile_sync` | function | `gui/bui_shared.h:64` | `void profile_sync(browser_window *w);` |
| `rc_add_box` | function | `gui/bui_shared.h:291` | `rc_box *rc_add_box(rc_layout *L);` |
| `rc_add_frag` | function | `gui/bui_shared.h:292` | `rc_frag *rc_add_frag(rc_layout *L);` |
| `rc_add_row` | function | `gui/bui_shared.h:297` | `rc_row *rc_add_row(rc_layout *L);` |
| `rc_box_context` | function | `gui/bui_shared.h:460` | `void rc_box_context(const rc_state *s, double content_w, double *ctx_left, double *ctx_w);` |
| `rc_box_copy_decoration` | function | `gui/bui_shared.h:355` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def);` |
| `rc_box_is_open` | function | `gui/bui_shared.h:274` | `int rc_box_is_open(const rc_state *s, int block_id);` |
| `rc_float_band` | function | `gui/bui_shared.h:280` | `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail, double *l, double *r);` |
| `rc_float_bottom` | function | `gui/bui_shared.h:272` | `double rc_float_bottom(const rc_state *s);` |
| `rc_float_clear` | function | `gui/bui_shared.h:273` | `void rc_float_clear(rc_state *s);` |
| `rc_float_clear_side` | function | `gui/bui_shared.h:283` | `int rc_float_clear_side(rc_state *s, int clear, double margin);` |
| `rc_float_next` | function | `gui/bui_shared.h:282` | `double rc_float_next(const rc_state *s, double y);` |
| `rc_free` | function | `gui/bui_shared.h:288` | `void rc_free(rc_layout *L);` |
| `read_file` | function | `gui/bui_shared.h:16` | `char *read_file(const char *path, size_t *out_len);` |
| `read_file_bounded` | function | `gui/bui_shared.h:17` | `uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len);` |
| `rebuild_inputs` | function | `gui/bui_shared.h:91` | `void rebuild_inputs(browser_window *w);` |
| `reconcile_boxes` | function | `gui/bui_shared.h:515` | `void reconcile_boxes(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `reconcile_boxes_below` | function | `gui/bui_shared.h:508` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th...` |
| `reconcile_nested_run` | function | `gui/bui_shared.h:512` | `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `redraw` | function | `gui/bui_shared.h:917` | `void redraw(browser_window *w);` |
| `refresh_canvas_slots` | function | `gui/bui_shared.h:760` | `void refresh_canvas_slots(browser_window *w);` |
| `refresh_frame_images` | function | `gui/bui_shared.h:762` | `void refresh_frame_images(browser_window *w);` |
| `refresh_inputs` | function | `gui/bui_shared.h:92` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc);` |
| `remember_visit` | function | `gui/bui_shared.h:65` | `void remember_visit(browser_window *w, const char *url);` |
| `render_apply` | function | `gui/bui_shared.h:237` | `void render_apply(browser_window *w, gui_load *g, int allow_js_nav, int keep);` |
| `render_current` | function | `gui/bui_shared.h:240` | `void render_current(browser_window *w);` |
| `render_current_ex` | function | `gui/bui_shared.h:238` | `void render_current_ex(browser_window *w, int allow_js_nav);` |
| `reopen_closed_tab` | function | `gui/bui_shared.h:910` | `void reopen_closed_tab(browser_window *w);` |
| `repaint_frames_of` | function | `gui/bui_shared.h:765` | `void repaint_frames_of(browser_window *w, const void *engine);` |
| `repl_ascent` | function | `gui/bui_shared.h:639` | `double repl_ascent(const rd_block *b, double h, double font_px);` |
| `repl_avail` | function | `gui/bui_shared.h:626` | `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, int flexed);` |
| `repl_edges_x` | function | `gui/bui_shared.h:79` | `double repl_edges_x(const repl_edges *e);` |
| `repl_edges_y` | function | `gui/bui_shared.h:80` | `double repl_edges_y(const repl_edges *e);` |
| `repl_fx` | struct | `gui/bui_shared.h:618` | `` |
| `repl_fx_begin` | function | `gui/bui_shared.h:619` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e, double x, double y, double...` |
| `repl_fx_end` | function | `gui/bui_shared.h:621` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx);` |
| `repl_row_shift` | function | `gui/bui_shared.h:627` | `double repl_row_shift(const rd_doc *doc, const rd_block *b, double slack);` |
| `replaced_is_inline_level` | function | `gui/bui_shared.h:333` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b);` |
| `replaced_opens_inline_line` | function | `gui/bui_shared.h:335` | `size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end);` |
| `resize_edge_at` | function | `gui/bui_shared.h:268` | `uint32_t resize_edge_at(const browser_window *w, double x, double y);` |
| `root_cap` | function | `gui/bui_shared.h:286` | `double root_cap(const rd_doc *doc);` |
| `root_cont_in` | function | `gui/bui_shared.h:443` | `int root_cont_in(const rd_doc *doc, int cid, int float_box);` |
| `root_cont_of` | function | `gui/bui_shared.h:438` | `int root_cont_of(const rd_doc *doc, int cid);` |
| `row_align_offset` | function | `gui/bui_shared.h:586` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_justify_gap` | function | `gui/bui_shared.h:588` | `double row_justify_gap(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_line_slack` | function | `gui/bui_shared.h:585` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_owner_block_id` | function | `gui/bui_shared.h:679` | `int row_owner_block_id(const rc_layout *L, const rc_row *r);` |
| `row_span` | type_alias | `gui/bui_shared.h:396` | `typedef struct grid_cell { int col, col_span, row, row_span;` |
| `run_cap_in_box` | function | `gui/bui_shared.h:373` | `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w);` |
| `run_width_cap` | function | `gui/bui_shared.h:374` | `double run_width_cap(const rd_block *b, double avail_w);` |
| `run_width_in_float` | function | `gui/bui_shared.h:475` | `int run_width_in_float(const rd_doc *doc, const rd_block *b);` |
| `runs_share_float` | function | `gui/bui_shared.h:531` | `int runs_share_float(const rd_doc *doc, size_t i, size_t j, int fid);` |
| `save_current_page` | function | `gui/bui_shared.h:900` | `void save_current_page(browser_window *w);` |
| `save_url_as` | function | `gui/bui_shared.h:1006` | `void save_url_as(browser_window *w, const char *url);` |
| `schedule_js_tick` | function | `gui/bui_shared.h:232` | `void schedule_js_tick(browser_window *w, int next_ms);` |
| `scroll_animate_to` | function | `gui/bui_shared.h:946` | `void scroll_animate_to(browser_window *w, double target);` |
| `scroll_animate_to_ms` | function | `gui/bui_shared.h:945` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);` |
| `scroll_apply_request` | function | `gui/bui_shared.h:784` | `int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);` |
| `scroll_goal` | function | `gui/bui_shared.h:944` | `double scroll_goal(browser_window *w);` |
| `scroll_line_px` | function | `gui/bui_shared.h:942` | `double scroll_line_px(const browser_window *w);` |
| `scroll_max` | function | `gui/bui_shared.h:943` | `double scroll_max(const browser_window *w);` |
| `scroll_to_url_fragment` | function | `gui/bui_shared.h:787` | `void scroll_to_url_fragment(browser_window *w);` |
| `scrollbar_drag_to` | function | `gui/bui_shared.h:266` | `void scrollbar_drag_to(browser_window *w);` |
| `scrollbar_metrics` | function | `gui/bui_shared.h:264` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y, double *track_h, double *thumb_y...` |
| `seed_local_storage` | function | `gui/bui_shared.h:225` | `void seed_local_storage(browser_window *w, tab *t, int trusted);` |
| `seed_session_cookies` | function | `gui/bui_shared.h:222` | `void seed_session_cookies(tab *t, int trusted, const char *url);` |
| `select_box_width` | function | `gui/bui_shared.h:547` | `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `select_close` | function | `gui/bui_shared.h:971` | `void select_close(browser_window *w);` |
| `select_key` | function | `gui/bui_shared.h:979` | `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n);` |
| `select_motion` | function | `gui/bui_shared.h:977` | `int select_motion(browser_window *w, double x, double y);` |
| `select_open` | function | `gui/bui_shared.h:969` | `void select_open(browser_window *w, const rd_block *b);` |
| `select_open_focused` | function | `gui/bui_shared.h:973` | `int select_open_focused(browser_window *w, xkb_keysym_t sym);` |
| `select_open_panel` | function | `gui/bui_shared.h:970` | `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh);` |
| `select_paint` | function | `gui/bui_shared.h:980` | `void select_paint(cairo_t *cr, browser_window *w);` |
| `select_press` | function | `gui/bui_shared.h:975` | `int select_press(browser_window *w, double x, double y);` |
| `select_release` | function | `gui/bui_shared.h:976` | `int select_release(browser_window *w);` |
| `select_rows` | function | `gui/bui_shared.h:968` | `size_t select_rows(const char *opts, sm_opt **out);` |
| `select_wheel` | function | `gui/bui_shared.h:978` | `int select_wheel(browser_window *w, double delta);` |
| `set_cache` | function | `gui/bui_shared.h:115` | `void set_cache(browser_window *w, char *html, size_t len, const char *top);` |
| `set_doc` | function | `gui/bui_shared.h:112` | `void set_doc(browser_window *w, rd_doc *d);` |
| `set_fg_packed` | function | `gui/bui_shared.h:97` | `void set_fg_packed(cairo_t *cr, int fg);` |
| `set_packed_rgba` | function | `gui/bui_shared.h:81` | `void set_packed_rgba(cairo_t *cr, int col);` |
| `set_page_url` | function | `gui/bui_shared.h:794` | `void set_page_url(browser_window *w, const char *url);` |
| `set_rgb_alpha` | function | `gui/bui_shared.h:302` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity);` |
| `settings_field` | function | `gui/bui_shared.h:59` | `tf_field *settings_field(browser_window *w);` |
| `settings_field_changed` | function | `gui/bui_shared.h:60` | `void settings_field_changed(browser_window *w);` |
| `settings_focus_search` | function | `gui/bui_shared.h:58` | `void settings_focus_search(browser_window *w);` |
| `settings_free` | function | `gui/bui_shared.h:48` | `void settings_free(browser_window *w);` |
| `settings_hover` | function | `gui/bui_shared.h:56` | `int settings_hover(browser_window *w, double x, double y);` |
| `settings_key` | function | `gui/bui_shared.h:57` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);` |
| `settings_offer_extension` | function | `gui/bui_shared.h:52` | `int settings_offer_extension(browser_window *w, const char *url, char *bytes, size_t len, char *why, size_t why_cap);` |
| `settings_open` | function | `gui/bui_shared.h:47` | `int settings_open(browser_window *w, const char *query);` |
| `settings_paint` | function | `gui/bui_shared.h:54` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h);` |
| `settings_press` | function | `gui/bui_shared.h:55` | `void settings_press(browser_window *w, double x, double y);` |
| `settings_shown` | function | `gui/bui_shared.h:53` | `int settings_shown(const browser_window *w);` |
| `settle_page` | function | `gui/bui_shared.h:891` | `void settle_page(browser_window *w);` |
| `shift_relative_images` | function | `gui/bui_shared.h:339` | `void shift_relative_images(rc_layout *L, const rd_doc *doc, double content_w);` |
| `show_busy` | function | `gui/bui_shared.h:241` | `void show_busy(browser_window *w);` |
| `show_fetch_error` | function | `gui/bui_shared.h:242` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss, int allowlisted);` |
| `show_images` | function | `gui/bui_shared.h:236` | `void show_images(browser_window *w);` |
| `site_panel_act` | function | `gui/bui_shared.h:914` | `void site_panel_act(browser_window *w, sp_action a);` |
| `site_panel_now` | function | `gui/bui_shared.h:913` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);` |
| `snap_to_device` | function | `gui/bui_shared.h:289` | `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h);` |
| `sticky_apply` | function | `gui/bui_shared.h:657` | `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h);` |
| `stop_loading` | function | `gui/bui_shared.h:939` | `int stop_loading(browser_window *w);` |
| `styled_advance` | function | `gui/bui_shared.h:307` | `double styled_advance(cairo_t *cr, const rc_frag *f);` |
| `styled_draw` | function | `gui/bui_shared.h:308` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f);` |
| `submit_form` | function | `gui/bui_shared.h:907` | `void submit_form(browser_window *w, const rd_block *rep);` |
| `submit_form_now` | function | `gui/bui_shared.h:908` | `void submit_form_now(browser_window *w, const rd_block *rep);` |
| `submit_proxy_for_box` | function | `gui/bui_shared.h:776` | `const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);` |
| `surface_from_pixels` | function | `gui/bui_shared.h:118` | `cairo_surface_t *surface_from_pixels(const tab_image *img);` |
| `svg_intrinsic_size` | function | `gui/bui_shared.h:331` | `void svg_intrinsic_size(const rd_block *b, double *out_w, double *out_h);` |
| `svg_pct_height` | function | `gui/bui_shared.h:332` | `int svg_pct_height(const rd_doc *doc, const rd_block *b);` |
| `tab_ctx_release` | function | `gui/bui_shared.h:249` | `void tab_ctx_release(tab_ctx *c);` |
| `tab_drag_motion` | function | `gui/bui_shared.h:255` | `void tab_drag_motion(browser_window *w);` |
| `tab_index_of_uid` | function | `gui/bui_shared.h:801` | `int tab_index_of_uid(const browser_window *w, uint32_t uid);` |
| `tab_move` | function | `gui/bui_shared.h:254` | `void tab_move(browser_window *w, int from, int to);` |
| `tab_new` | function | `gui/bui_shared.h:251` | `void tab_new(browser_window *w, const char *url);` |
| `tab_restore` | function | `gui/bui_shared.h:248` | `void tab_restore(browser_window *w);` |
| `tab_save` | function | `gui/bui_shared.h:247` | `void tab_save(browser_window *w);` |
| `tab_switch` | function | `gui/bui_shared.h:250` | `void tab_switch(browser_window *w, int idx);` |
| `tab_title` | function | `gui/bui_shared.h:256` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap);` |
| `table_solve` | function | `gui/bui_shared.h:450` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `text_atom_continues_line` | function | `gui/bui_shared.h:431` | `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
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
| `toggle_choice` | function | `gui/bui_shared.h:906` | `void toggle_choice(browser_window *w, const rd_block *ctl);` |
| `toggle_fullscreen` | function | `gui/bui_shared.h:72` | `void toggle_fullscreen(browser_window *w);` |
| `toggle_reader` | function | `gui/bui_shared.h:909` | `void toggle_reader(browser_window *w);` |
| `toolbar_top` | function | `gui/bui_shared.h:257` | `double toolbar_top(const browser_window *w);` |
| `toplevel_listener` | variable | `gui/bui_shared.h:920` | `extern const struct xdg_toplevel_listener toplevel_listener;` |
| `uitab_close` | function | `gui/bui_shared.h:252` | `void uitab_close(browser_window *w, int idx);` |
| `update_hover` | function | `gui/bui_shared.h:922` | `void update_hover(browser_window *w);` |
| `url_fragment` | function | `gui/bui_shared.h:786` | `const char *url_fragment(const char *url);` |
| `utf8_clen` | function | `gui/bui_shared.h:303` | `size_t utf8_clen(const char *s, size_t n);` |
| `valign_extend_line` | function | `gui/bui_shared.h:630` | `void valign_extend_line(const rc_state *s, double *h, double *baseline_off);` |
| `valign_feed_parent` | function | `gui/bui_shared.h:633` | `int valign_feed_parent(rc_state *s, const rc_ibox *ib);` |
| `valign_half_ex` | function | `gui/bui_shared.h:634` | `double valign_half_ex(const rc_state *s);` |
| `valign_ibox_offset` | function | `gui/bui_shared.h:636` | `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y);` |
| `valign_ibox_raise` | function | `gui/bui_shared.h:638` | `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib);` |
| `valign_in_atom` | function | `gui/bui_shared.h:632` | `int valign_in_atom(const rc_state *s);` |
| `valign_note_frag` | function | `gui/bui_shared.h:628` | `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap, double size, const...` |
| `valign_offset_line` | function | `gui/bui_shared.h:637` | `void valign_offset_line(rc_layout *L, const rc_state *s);` |
| `valign_place_line` | function | `gui/bui_shared.h:631` | `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off);` |
| `valign_raise_atom` | function | `gui/bui_shared.h:635` | `void valign_raise_atom(const rc_state *s, rc_ibox *ib);` |
| `video_at_point` | function | `gui/bui_shared.h:772` | `const char *video_at_point(browser_window *w, double px, double py, const char **host_out);` |
| `video_display_size` | function | `gui/bui_shared.h:573` | `void video_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `video_play` | function | `gui/bui_shared.h:566` | `int video_play(browser_window *w, const char *m3u8_url);` |
| `video_position_s` | function | `gui/bui_shared.h:568` | `double video_position_s(const browser_window *w);` |
| `video_read_frame` | function | `gui/bui_shared.h:565` | `int video_read_frame(browser_window *w);` |
| `video_row_rect` | function | `gui/bui_shared.h:575` | `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, double...` |
| `video_seek_to` | function | `gui/bui_shared.h:567` | `void video_seek_to(browser_window *w, double t);` |
| `video_stop` | function | `gui/bui_shared.h:564` | `void video_stop(browser_window *w);` |
| `video_toggle_pause` | function | `gui/bui_shared.h:569` | `void video_toggle_pause(browser_window *w);` |
| `width` | function | `gui/bui_shared.h:623` | `* percentage width of it is its content width (CSS 2.1 10.3.2, box-sizing honoured). flexed: content_w is * already...` |
| `win_background_ticks` | function | `gui/bui_shared.h:804` | `int win_background_ticks(browser_window *w, uint64_t now);` |
| `win_drain` | function | `gui/bui_shared.h:805` | `void win_drain(browser_window *w);` |
| `win_enqueue` | function | `gui/bui_shared.h:802` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len);` |
| `wm_base_listener` | variable | `gui/bui_shared.h:918` | `extern const struct xdg_wm_base_listener wm_base_listener;` |
| `ws_apply_ops` | function | `gui/bui_shared.h:797` | `void ws_apply_ops(browser_window *w, const tab_page *page);` |
| `xdg_surface_listener` | variable | `gui/bui_shared.h:919` | `extern const struct xdg_surface_listener xdg_surface_listener;` |
| `H2R` | macro | `gui/bui_stack.c:661` | `#define H2R(p,q,t)` |
| `_GNU_SOURCE` | macro | `gui/bui_stack.c:6` | `#define _GNU_SOURCE` |
| `ancestor_alpha` | function | `gui/bui_stack.c:489` | `static double ancestor_alpha(const browser_window *w, int box, int stop)` |
| `box` | function | `gui/bui_stack.c:1309` | `* content belongs to that box (painted by its own positioned entry). */     if (sub == NULL)` |
| `box_alpha_now` | function | `gui/bui_stack.c:441` | `static double box_alpha_now(const pv_box_def *def, uint64_t elapsed_ms)` |
| `box_forms_stacking_context` | function | `gui/bui_stack.c:151` | `int box_forms_stacking_context(const pv_box_def *def)` |
| `box_transform_matrix` | function | `gui/bui_stack.c:902` | `&& box_transform_matrix(def, left + bx->x, origin + bx->top, bx->w, bx->h, &m, elapsed);` |
| `box_within` | function | `gui/bui_stack.c:1039` | `int box_within(const rd_doc *doc, int box, int root)` |
| `bui_blend_operator` | function | `gui/bui_stack.c:187` | `static cairo_operator_t bui_blend_operator(int mix_blend)` |
| `bui_build_mask` | function | `gui/bui_stack.c:328` | `static cairo_surface_t *bui_build_mask(const pv_box_def *def, const rc_box *bx_in,               ...` |
| `bui_gaussian_blur_surface` | function | `gui/bui_stack.c:213` | `static void bui_gaussian_blur_surface(cairo_surface_t *surf, double sigma)` |
| `bui_mask_ref_rect` | function | `gui/bui_stack.c:312` | `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` |
| `bui_paint_backdrop_blur` | function | `gui/bui_stack.c:256` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,                                 ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:536` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,            ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:958` | `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,              ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:1464` | `bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin,   ...` |
| `compositing` | function | `gui/bui_stack.c:974` | `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...` |
| `corner` | function | `gui/bui_stack.c:569` | `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);` |
| `fill` | function | `gui/bui_stack.c:854` | `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...` |
| `flow_group_close` | function | `gui/bui_stack.c:526` | `void flow_group_close(cairo_t *cr, double alpha)` |
| `flow_group_open` | function | `gui/bui_stack.c:519` | `int flow_group_open(cairo_t *cr, const browser_window *w, int box, int stop, double *alpha)` |
| `flow_group_open_self` | function | `gui/bui_stack.c:511` | `int flow_group_open_self(cairo_t *cr, const pv_box_def *def, const browser_window *w, double *alpha)` |
| `flow_row_transparent` | function | `gui/bui_stack.c:503` | `int flow_row_transparent(const browser_window *w, int box, int stop)` |
| `fragment` | function | `gui/bui_stack.c:78` | `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using  * blk->block_id alo...` |
| `limits` | function | `gui/bui_stack.c:755` | `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box  * grouped this w...` |
| `made` | function | `gui/bui_stack.c:605` | `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...` |
| `ov_box_bounds` | function | `gui/bui_stack.c:19` | `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)` |
| `ov_content_rect` | function | `gui/bui_stack.c:62` | `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,                             do...` |
| `ov_reconcile` | function | `gui/bui_stack.c:141` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int blo...` |
| `ov_reconcile_at` | function | `gui/bui_stack.c:97` | `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,                       ...` |
| `paint_box_and_direct_rows` | function | `gui/bui_stack.c:865` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,               ...` |
| `paint_box_decoration_grouped` | function | `gui/bui_stack.c:824` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,                                ...` |
| `paint_nested_children` | function | `gui/bui_stack.c:1441` | `void paint_nested_children(cairo_t *cr, browser_window *w,                                    con...` |
| `paint_oof_sub` | function | `gui/bui_stack.c:1065` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,                        ...` |
| `paint_owned_negz` | function | `gui/bui_stack.c:1425` | `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,                 ...` |
| `paint_positioned_one` | function | `gui/bui_stack.c:1135` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,                    ...` |
| `paint_positioned_placed` | function | `gui/bui_stack.c:1173` | `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,          ...` |
| `pinned_dy` | function | `gui/bui_stack.c:1020` | `static double pinned_dy(const browser_window *w, int box_index)` |
| `pinned_dy_at` | function | `gui/bui_stack.c:1015` | `double pinned_dy_at(const browser_window *w, int box_index, double pin)` |
| `rows` | function | `gui/bui_stack.c:77` | `* RC_IMAGE rows (see its declaration);` |
| `sub_defer_root` | function | `gui/bui_stack.c:1027` | `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` |
| `the` | function | `gui/bui_stack.c:709` | `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...` |
| `box_of` | function | `gui/bui_sticky.c:30` | `static const rc_box *box_of(const rc_layout *S, int bid)` |
| `carried` | function | `gui/bui_sticky.c:19` | `static double carried(const stick_ctx *c, int bid)` |
| `inset_px` | function | `gui/bui_sticky.c:61` | `static double inset_px(int px, int pct, double h)` |
| `scrollport` | function | `gui/bui_sticky.c:38` | `static int scrollport(const rd_doc *doc, const rc_layout *S, const pv_box_def *d, double view[2])` |
| `settle` | function | `gui/bui_sticky.c:66` | `static void settle(const browser_window *w, stick_ctx *c, rc_layout *L, rc_layout *S, double dy, ...` |
| `stick_ctx` | struct | `gui/bui_sticky.c:12` | `` |
| `sticky_apply` | function | `gui/bui_sticky.c:90` | `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h)` |
| `_GNU_SOURCE` | macro | `gui/bui_tabs.c:6` | `#define _GNU_SOURCE` |
| `arrives` | function | `gui/bui_tabs.c:29` | `* on screen until the result arrives (deliver_fetch_result renders it). about:blank  * and local ...` |
| `chrome_hot_at` | function | `gui/bui_tabs.c:697` | `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` |
| `chrome_of` | function | `gui/bui_tabs.c:460` | `chl_layout chrome_of(const browser_window *w)` |
| `content_geometry` | function | `gui/bui_tabs.c:530` | `void content_geometry(const browser_window *w, double *top, double *height)` |
| `content_left` | function | `gui/bui_tabs.c:605` | `double content_left(const browser_window *w)` |
| `content_margin_x` | function | `gui/bui_tabs.c:564` | `double content_margin_x(const browser_window *w)` |
| `content_margins_x` | function | `gui/bui_tabs.c:575` | `static double content_margins_x(const browser_window *w)` |
| `content_width` | function | `gui/bui_tabs.c:585` | `double content_width(const browser_window *w)` |
| `draw_scrollbar` | function | `gui/bui_tabs.c:658` | `void draw_scrollbar(cairo_t *cr, const browser_window *w)` |
| `free_live_page` | function | `gui/bui_tabs.c:286` | `static void free_live_page(browser_window *w)` |
| `hot_actionable` | function | `gui/bui_tabs.c:709` | `int hot_actionable(const browser_window *w, ui_hot hot)` |
| `html_center_offset` | function | `gui/bui_tabs.c:595` | `double html_center_offset(const browser_window *w)` |
| `load_settings_page` | function | `gui/bui_tabs.c:12` | `static void load_settings_page(browser_window *w, const char *query)` |
| `menu_layout_of` | function | `gui/bui_tabs.c:721` | `am_layout menu_layout_of(const browser_window *w)` |
| `page_side` | function | `gui/bui_tabs.c:560` | `static double page_side(const browser_window *w, int side)` |
| `resolve` | function | `gui/bui_tabs.c:179` | `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...` |
| `root_cap` | function | `gui/bui_tabs.c:580` | `double root_cap(const rd_doc *doc)` |
| `scrollbar_drag_to` | function | `gui/bui_tabs.c:641` | `void scrollbar_drag_to(browser_window *w)` |
| `scrollbar_metrics` | function | `gui/bui_tabs.c:613` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,                 ...` |
| `strcmp` | function | `gui/bui_tabs.c:111` | `&& strcmp(auth_host_buf, w->auth_host) != 0)` |
| `tab_ctx_release` | function | `gui/bui_tabs.c:297` | `void tab_ctx_release(tab_ctx *c)` |
| `tab_move` | function | `gui/bui_tabs.c:472` | `void tab_move(browser_window *w, int from, int to)` |
| `tab_restore` | function | `gui/bui_tabs.c:258` | `void tab_restore(browser_window *w)` |
| `tab_save` | function | `gui/bui_tabs.c:228` | `void tab_save(browser_window *w)` |
| `tab_show_ready` | function | `gui/bui_tabs.c:326` | `static void tab_show_ready(browser_window *w)` |
| `tab_switch` | function | `gui/bui_tabs.c:335` | `void tab_switch(browser_window *w, int idx)` |
| `tab_title` | function | `gui/bui_tabs.c:499` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` |
| `tabbar_top` | function | `gui/bui_tabs.c:519` | `static double tabbar_top(const browser_window *w)` |
| `toolbar_top` | function | `gui/bui_tabs.c:526` | `double toolbar_top(const browser_window *w)` |
| `uitab_close` | function | `gui/bui_tabs.c:403` | `void uitab_close(browser_window *w, int idx)` |
| `HarfBuzz` | function | `gui/bui_text.c:213` | `* descriptor via HarfBuzz (text_shape);` |
| `_GNU_SOURCE` | macro | `gui/bui_text.c:6` | `#define _GNU_SOURCE` |
| `area` | function | `gui/bui_text.c:441` | `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding  * and border...` |
| `atoms_extend_line` | function | `gui/bui_text.c:531` | `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,                        ...` |
| `block_margins` | function | `gui/bui_text.c:393` | `void block_margins(const ui_theme *th, const rd_block *b,                           double cb_w, ...` |
| `block_style` | function | `gui/bui_text.c:365` | `void block_style(const ui_theme *th, const rd_block *b,                         double *size, int...` |
| `break_line` | function | `gui/bui_text.c:716` | `void break_line(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `content_font` | function | `gui/bui_text.c:246` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family,                    ...` |
| `content_font_ex` | function | `gui/bui_text.c:224` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,                 ...` |
| `draw_slice` | function | `gui/bui_text.c:295` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` |
| `family_face` | function | `gui/bui_text.c:202` | `static const char *family_face(int family)` |
| `flow_emit_frag` | function | `gui/bui_text.c:778` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,                         ...` |
| `flow_smallcaps_word` | function | `gui/bui_text.c:851` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,                               ...` |
| `flush_line` | function | `gui/bui_text.c:620` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `frag_styled` | function | `gui/bui_text.c:313` | `int frag_styled(const rc_frag *f)` |
| `it` | function | `gui/bui_text.c:768` | `* it (a default strut for an atom): a gap lower than the line, between two floats, does not * hold it. */...` |
| `leave_inline_box` | function | `gui/bui_text.c:502` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)` |
| `line_limit` | function | `gui/bui_text.c:125` | `double line_limit(const rc_state *s, double content_w)` |
| `line_owner` | function | `gui/bui_text.c:609` | `static int line_owner(const rc_layout *L, const rc_state *s)` |
| `open_line` | function | `gui/bui_text.c:758` | `void open_line(rc_layout *L, rc_state *s)` |
| `open_line_height` | function | `gui/bui_text.c:701` | `double open_line_height(const rc_state *s, const ui_theme *th)` |
| `rc_add_box` | function | `gui/bui_text.c:157` | `rc_box *rc_add_box(rc_layout *L)` |
| `rc_add_frag` | function | `gui/bui_text.c:171` | `rc_frag *rc_add_frag(rc_layout *L)` |
| `rc_add_row` | function | `gui/bui_text.c:186` | `rc_row *rc_add_row(rc_layout *L)` |
| `rc_float_band` | function | `gui/bui_text.c:56` | `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail,         ...` |
| `rc_float_bottom` | function | `gui/bui_text.c:12` | `double rc_float_bottom(const rc_state *s)` |
| `rc_float_clear` | function | `gui/bui_text.c:21` | `void rc_float_clear(rc_state *s)` |
| `rc_float_clear_side` | function | `gui/bui_text.c:31` | `int rc_float_clear_side(rc_state *s, int clear, double margin)` |
| `rc_float_fit_line` | function | `gui/bui_text.c:110` | `static void rc_float_fit_line(rc_state *s, double line_h)` |
| `rc_float_next` | function | `gui/bui_text.c:69` | `double rc_float_next(const rc_state *s, double y)` |
| `rc_float_refresh` | function | `gui/bui_text.c:81` | `static void rc_float_refresh(rc_state *s, double line_h)` |
| `rc_free` | function | `gui/bui_text.c:133` | `void rc_free(rc_layout *L)` |
| `set_rgb_alpha` | function | `gui/bui_text.c:253` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` |
| `sites` | function | `gui/bui_text.c:237` | `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */     if (wfh != 0u ...` |
| `slice_box_side` | function | `gui/bui_text.c:426` | `static void slice_box_side(rc_box *bx, int right)` |
| `styled_advance` | function | `gui/bui_text.c:320` | `double styled_advance(cairo_t *cr, const rc_frag *f)` |
| `styled_draw` | function | `gui/bui_text.c:342` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` |
| `utf8_clen` | function | `gui/bui_text.c:262` | `size_t utf8_clen(const char *s, size_t n)` |
| `TSEL_CONTEXT` | macro | `gui/bui_textsel.c:16` | `#define TSEL_CONTEXT` |
| `TSEL_PAGE_MAX` | macro | `gui/bui_textsel.c:17` | `#define TSEL_PAGE_MAX` |
| `TSEL_SCROLL_MS` | macro | `gui/bui_textsel.c:15` | `#define TSEL_SCROLL_MS` |
| `TSEL_SLOP` | macro | `gui/bui_textsel.c:14` | `#define TSEL_SLOP` |
| `_GNU_SOURCE` | macro | `gui/bui_textsel.c:6` | `#define _GNU_SOURCE` |
| `block_of` | function | `gui/bui_textsel.c:143` | `static size_t block_of(const struct text_sel *t, const char *addr)` |
| `by_text` | function | `gui/bui_textsel.c:40` | `static int by_text(const void *a, const void *c)` |
| `bytes_before` | function | `gui/bui_textsel.c:204` | `static size_t bytes_before(cairo_t *cr, const rc_frag *f, double dx)` |
| `collect` | function | `gui/bui_textsel.c:177` | `static void collect(const struct text_sel *t, const rc_layout *L, double left, double origin,    ...` |
| `drop_blocks` | function | `gui/bui_textsel.c:49` | `static void drop_blocks(struct text_sel *t)` |
| `drop_text` | function | `gui/bui_textsel.c:57` | `static void drop_text(struct text_sel *t)` |
| `extend_to` | function | `gui/bui_textsel.c:318` | `static void extend_to(struct text_sel *t, txs_pos p)` |
| `is_text` | function | `gui/bui_textsel.c:45` | `static int is_text(const rd_block *b)` |
| `keep_text` | function | `gui/bui_textsel.c:72` | `static void keep_text(struct text_sel *t)` |
| `piece_room` | function | `gui/bui_textsel.c:164` | `static int piece_room(pieces *q)` |
| `pieces` | struct | `gui/bui_textsel.c:162` | `` |
| `pos_at` | function | `gui/bui_textsel.c:222` | `static int pos_at(browser_window *w, double px, double py, int exact, txs_pos *out)` |
| `source_of` | function | `gui/bui_textsel.c:157` | `static const char *source_of(const rc_frag *f, size_t *len)` |
| `synced` | function | `gui/bui_textsel.c:89` | `static struct text_sel *synced(browser_window *w)` |
| `tell_page` | function | `gui/bui_textsel.c:269` | `static void tell_page(browser_window *w)` |
| `text_sel` | struct | `gui/bui_textsel.c:19` | `` |
| `textsel_all` | function | `gui/bui_textsel.c:307` | `void textsel_all(browser_window *w)` |
| `textsel_cancel_press` | function | `gui/bui_textsel.c:303` | `void textsel_cancel_press(browser_window *w)` |
| `textsel_clear` | function | `gui/bui_textsel.c:293` | `void textsel_clear(browser_window *w)` |
| `textsel_free` | function | `gui/bui_textsel.c:63` | `void textsel_free(browser_window *w)` |
| `textsel_motion` | function | `gui/bui_textsel.c:357` | `int textsel_motion(browser_window *w, double x, double y)` |
| `textsel_over_text` | function | `gui/bui_textsel.c:255` | `int textsel_over_text(browser_window *w, double x, double y)` |
| `textsel_paint_frag` | function | `gui/bui_textsel.c:400` | `void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,                  ...` |
| `textsel_press` | function | `gui/bui_textsel.c:327` | `void textsel_press(browser_window *w, double x, double y, int shift)` |
| `textsel_release` | function | `gui/bui_textsel.c:372` | `int textsel_release(browser_window *w)` |
| `textsel_step` | function | `gui/bui_textsel.c:381` | `int textsel_step(browser_window *w)` |
| `textsel_sync` | function | `gui/bui_textsel.c:395` | `void textsel_sync(browser_window *w)` |
| `textsel_text` | function | `gui/bui_textsel.c:260` | `const char *textsel_text(browser_window *w, size_t *len)` |
| `rgb_from_packed` | function | `gui/bui_theme.c:199` | `ui_rgb rgb_from_packed(int packed)` |
| `set_rgb` | function | `gui/bui_theme.c:204` | `void set_rgb(cairo_t *cr, ui_rgb c)` |
| `ui_theme_dark` | function | `gui/bui_theme.c:92` | `ui_theme ui_theme_dark(void)` |
| `ui_theme_default` | function | `gui/bui_theme.c:15` | `ui_theme ui_theme_default(void)` |
| `ui_theme_for` | function | `gui/bui_theme.c:190` | `ui_theme ui_theme_for(int mode)` |
| `ui_theme_sepia` | function | `gui/bui_theme.c:138` | `ui_theme ui_theme_sepia(void)` |
| `valign_extend_line` | function | `gui/bui_valign.c:28` | `void valign_extend_line(const rc_state *s, double *h, double *baseline_off)` |
| `valign_half_ex` | function | `gui/bui_valign.c:61` | `double valign_half_ex(const rc_state *s)` |
| `valign_ibox_offset` | function | `gui/bui_valign.c:92` | `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y)` |
| `valign_ibox_raise` | function | `gui/bui_valign.c:80` | `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)` |
| `valign_in_atom` | function | `gui/bui_valign.c:125` | `int valign_in_atom(const rc_state *s)` |
| `valign_note_frag` | function | `gui/bui_valign.c:11` | `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,  ...` |
| `valign_offset_line` | function | `gui/bui_valign.c:104` | `void valign_offset_line(rc_layout *L, const rc_state *s)` |
| `valign_place_line` | function | `gui/bui_valign.c:44` | `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off)` |
| `valign_raise_atom` | function | `gui/bui_valign.c:67` | `void valign_raise_atom(const rc_state *s, rc_ibox *ib)` |
| `_GNU_SOURCE` | macro | `gui/bui_webreq.c:6` | `#define _GNU_SOURCE` |
| `ask_wait` | function | `gui/bui_webreq.c:57` | `static unsigned ask_wait(void)` |
| `describe` | function | `gui/bui_webreq.c:38` | `static wr_request describe(ext_req *q, int status)` |
| `ext_gate_set` | function | `gui/bui_webreq.c:19` | `void ext_gate_set(xh_group *g)` |
| `ext_hop` | function | `gui/bui_webreq.c:113` | `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const cha...` |
| `ext_request_ask` | function | `gui/bui_webreq.c:63` | `wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap)` |
| `ext_request_done` | function | `gui/bui_webreq.c:70` | `void ext_request_done(ext_req *q, int status)` |
| `ext_request_file` | function | `gui/bui_webreq.c:192` | `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const cha...` |
| `ext_request_headers` | function | `gui/bui_webreq.c:76` | `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...` |
| `ext_response_judge` | function | `gui/bui_webreq.c:162` | `wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap)` |
| `frame_of` | function | `gui/bui_webreq.c:26` | `static int frame_of(const char *url)` |
| `hop_ends` | function | `gui/bui_webreq.c:106` | `static int hop_ends(ext_hdr_ask *h, wr_verdict v, const char *method)` |
| `refresh` | function | `gui/bui_webreq.c:155` | `static void refresh(char **field, const char *lines, const char *name)` |
| `same_document` | function | `gui/bui_webreq.c:33` | `static int same_document(const char *a, const char *b)` |
| `AA_QUEUE_MAX` | macro | `gui/bui_window.h:205` | `#define AA_QUEUE_MAX` |
| `FREEDOM_BUI_WINDOW_H` | macro | `gui/bui_window.h:7` | `#define FREEDOM_BUI_WINDOW_H` |
| `HIST_STEP_DEPTH_MAX` | macro | `gui/bui_window.h:964` | `#define HIST_STEP_DEPTH_MAX` |
| `JS_NAV_MAX` | macro | `gui/bui_window.h:962` | `#define JS_NAV_MAX` |
| `OMNI_MAX_SUGG` | macro | `gui/bui_window.h:156` | `#define OMNI_MAX_SUGG` |
| `UI_ACTIVATION_MS` | macro | `gui/bui_window.h:133` | `#define UI_ACTIVATION_MS` |
| `UI_AREA_ROWS` | macro | `gui/bui_window.h:168` | `#define UI_AREA_ROWS` |
| `UI_AREA_SCROLL_W` | macro | `gui/bui_window.h:169` | `#define UI_AREA_SCROLL_W` |
| `UI_BTN_LEFT` | macro | `gui/bui_window.h:131` | `#define UI_BTN_LEFT` |
| `UI_BTN_MIDDLE` | macro | `gui/bui_window.h:132` | `#define UI_BTN_MIDDLE` |
| `UI_BTN_RIGHT` | macro | `gui/bui_window.h:135` | `#define UI_BTN_RIGHT` |
| `UI_BUTTON_HPAD` | macro | `gui/bui_window.h:188` | `#define UI_BUTTON_HPAD` |
| `UI_COLOR_H` | macro | `gui/bui_window.h:170` | `#define UI_COLOR_H` |
| `UI_CONTROL_FONT` | macro | `gui/bui_window.h:180` | `#define UI_CONTROL_FONT` |
| `UI_CURSOR_SIZE` | macro | `gui/bui_window.h:154` | `#define UI_CURSOR_SIZE` |
| `UI_DBLCLICK_MS` | macro | `gui/bui_window.h:134` | `#define UI_DBLCLICK_MS` |
| `UI_FIELD_AVG_ADVANCE` | macro | `gui/bui_window.h:166` | `#define UI_FIELD_AVG_ADVANCE` |
| `UI_FIELD_AVG_SERIF` | macro | `gui/bui_window.h:167` | `#define UI_FIELD_AVG_SERIF` |
| `UI_FIELD_COLS` | macro | `gui/bui_window.h:165` | `#define UI_FIELD_COLS` |
| `UI_FIELD_RADIUS` | macro | `gui/bui_window.h:172` | `#define UI_FIELD_RADIUS` |
| `UI_FORM_FIELDS_MAX` | macro | `gui/bui_window.h:189` | `#define UI_FORM_FIELDS_MAX` |
| `UI_HOT_NONE` | macro | `gui/bui_window.h:212` | `#define UI_HOT_NONE` |
| `UI_HOT_PART` | macro | `gui/bui_window.h:213` | `#define UI_HOT_PART(h)` |
| `UI_HOT_TAB` | macro | `gui/bui_window.h:214` | `#define UI_HOT_TAB(h)` |
| `UI_IMAGE_MAX_BODY` | macro | `gui/bui_window.h:241` | `#define UI_IMAGE_MAX_BODY` |
| `UI_INPUT_MEASURE_W` | macro | `gui/bui_window.h:186` | `#define UI_INPUT_MEASURE_W` |
| `UI_INPUT_PAD` | macro | `gui/bui_window.h:177` | `#define UI_INPUT_PAD` |
| `UI_INPUT_WIDTH` | macro | `gui/bui_window.h:187` | `#define UI_INPUT_WIDTH` |
| `UI_ISCROLL_W` | macro | `gui/bui_window.h:146` | `#define UI_ISCROLL_W` |
| `UI_LIST_INDENT` | macro | `gui/bui_window.h:139` | `#define UI_LIST_INDENT` |
| `UI_MARGIN` | macro | `gui/bui_window.h:130` | `#define UI_MARGIN` |
| `UI_MAX_TABS` | macro | `gui/bui_window.h:286` | `#define UI_MAX_TABS` |
| `UI_OMNI_ROW_H` | macro | `gui/bui_window.h:157` | `#define UI_OMNI_ROW_H` |
| `UI_OVERLINE_OFFSET` | macro | `gui/bui_window.h:197` | `#define UI_OVERLINE_OFFSET` |
| `UI_PLACEHOLDER_OPACITY` | macro | `gui/bui_window.h:162` | `#define UI_PLACEHOLDER_OPACITY` |
| `UI_READER_COLUMN_W` | macro | `gui/bui_window.h:829` | `#define UI_READER_COLUMN_W` |
| `UI_RESIZE_MARGIN` | macro | `gui/bui_window.h:151` | `#define UI_RESIZE_MARGIN` |
| `UI_SCROLLBAR_MIN` | macro | `gui/bui_window.h:145` | `#define UI_SCROLLBAR_MIN` |
| `UI_SCROLLBAR_PAD` | macro | `gui/bui_window.h:147` | `#define UI_SCROLLBAR_PAD` |
| `UI_SCROLLBAR_W` | macro | `gui/bui_window.h:144` | `#define UI_SCROLLBAR_W` |
| `UI_SELECT_ARROW_W` | macro | `gui/bui_window.h:174` | `#define UI_SELECT_ARROW_W` |
| `UI_SELECT_BOX_ARROW_W` | macro | `gui/bui_window.h:175` | `#define UI_SELECT_BOX_ARROW_W` |
| `UI_SELECT_CHEVRON_W` | macro | `gui/bui_window.h:176` | `#define UI_SELECT_CHEVRON_W` |
| `UI_SELECT_PAD_L` | macro | `gui/bui_window.h:173` | `#define UI_SELECT_PAD_L` |
| `UI_SLICE_MAX` | macro | `gui/bui_window.h:201` | `#define UI_SLICE_MAX` |
| `UI_STRIKE_OFFSET` | macro | `gui/bui_window.h:196` | `#define UI_STRIKE_OFFSET` |
| `UI_TICK_SIZE` | macro | `gui/bui_window.h:171` | `#define UI_TICK_SIZE` |
| `UI_TOAST_PAD` | macro | `gui/bui_window.h:155` | `#define UI_TOAST_PAD` |
| `UI_TOOLBAR_H` | macro | `gui/bui_window.h:129` | `#define UI_TOOLBAR_H` |
| `UI_TWO_PI` | macro | `gui/bui_window.h:158` | `#define UI_TWO_PI` |
| `UI_UNDERLINE_OFFSET` | macro | `gui/bui_window.h:194` | `#define UI_UNDERLINE_OFFSET` |
| `UI_UNDERLINE_THICK` | macro | `gui/bui_window.h:195` | `#define UI_UNDERLINE_THICK` |
| `addr` | type_alias | `gui/bui_window.h:807` | `typedef struct fip_hit { uintptr_t addr;` |
| `allowlisted` | type_alias | `gui/bui_window.h:896` | `typedef struct fetch_prep { int allowlisted;` |
| `asc` | type_alias | `gui/bui_window.h:220` | `typedef struct field_box { double x, y, w, h, lh, asc;` |
| `browser_window` | struct | `gui/bui_window.h:375` | `` |
| `bs` | type_alias | `gui/bui_window.h:345` | `typedef struct tab_ctx { browser_state bs;` |
| `delay` | function | `gui/bui_window.h:529` | `* timer delay (tab_page.next_timer_ms);` |
| `fetch_job` | struct | `gui/bui_window.h:907` | `` |
| `fetch_prep` | struct | `gui/bui_window.h:896` | `` |
| `field_box` | struct | `gui/bui_window.h:220` | `` |
| `fields` | function | `gui/bui_window.h:290` | `* fields (so the 200+ render/event call sites stay unchanged);` |
| `fip_hit` | struct | `gui/bui_window.h:808` | `` |
| `freebug_window` | type_alias | `gui/bui_window.h:817` | `typedef struct freebug_window freebug_window;` |

Next: [SYMBOLS_p6.md](SYMBOLS_p6.md)
