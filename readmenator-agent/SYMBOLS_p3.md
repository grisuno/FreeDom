# Symbols (page 3 of 27)
Previous: [SYMBOLS_p2.md](SYMBOLS_p2.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `reference` | function | `gui/bui_nav.c:23` | `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:  * hostile content...` |
| `refresh_fragment_target` | function | `gui/bui_nav.c:294` | `static void refresh_fragment_target(browser_window *w)` |
| `set_page_url` | function | `gui/bui_nav.c:111` | `void set_page_url(browser_window *w, const char *url)` |
| `settle_page` | function | `gui/bui_nav.c:913` | `void settle_page(browser_window *w)` |
| `sf_ws_url_check` | function | `gui/bui_nav.c:210` | `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...` |
| `split3` | function | `gui/bui_nav.c:477` | `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,              ...` |
| `tab_index_of_uid` | function | `gui/bui_nav.c:325` | `int tab_index_of_uid(const browser_window *w, uint32_t uid)` |
| `tab_new_from_page` | function | `gui/bui_nav.c:38` | `static void tab_new_from_page(browser_window *w, const char *url, nav_cause why)` |
| `tab_top_url` | function | `gui/bui_nav.c:335` | `static const char *tab_top_url(const browser_window *w, int idx)` |
| `vcl_layout` | function | `gui/bui_nav.c:931` | `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);` |
| `win_apply_ops` | function | `gui/bui_nav.c:394` | `static void win_apply_ops(browser_window *w, const tab_page *page)` |
| `win_apply_ops_as` | function | `gui/bui_nav.c:508` | `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...` |
| `win_background_ticks` | function | `gui/bui_nav.c:635` | `int win_background_ticks(browser_window *w, uint64_t now)` |
| `win_drain` | function | `gui/bui_nav.c:654` | `void win_drain(browser_window *w)` |
| `win_enqueue` | function | `gui/bui_nav.c:341` | `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,                    ...` |
| `win_enqueue_msg` | function | `gui/bui_nav.c:492` | `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` |
| `window_url` | function | `gui/bui_nav.c:374` | `static const char *window_url(const browser_window *w, uint32_t uid)` |
| `ws_apply_ops` | function | `gui/bui_nav.c:199` | `void ws_apply_ops(browser_window *w, const tab_page *page)` |
| `_GNU_SOURCE` | macro | `gui/bui_oof.c:6` | `#define _GNU_SOURCE` |
| `anchor` | function | `gui/bui_oof.c:1568` | `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...` |
| `band_common_box` | function | `gui/bui_oof.c:145` | `int band_common_box(const rd_doc *doc, size_t start, size_t end)` |
| `band_common_box_ex` | function | `gui/bui_oof.c:120` | `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)` |
| `band_parent_box` | function | `gui/bui_oof.c:113` | `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` |
| `beside` | function | `gui/bui_oof.c:372` | `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...` |
| `block_in_table_caption` | function | `gui/bui_oof.c:215` | `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` |
| `box_path_of` | function | `gui/bui_oof.c:24` | `static int box_path_of(const rd_doc *doc, int block_id, int *out)` |
| `chain` | function | `gui/bui_oof.c:1441` | `* chain (the box that left the normal flow at this pen position);` |
| `context` | function | `gui/bui_oof.c:204` | `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...` |
| `defer_append` | function | `gui/bui_oof.c:418` | `static int defer_append(rc_defer *d, int key, int side,                         int ml, int mlpct...` |
| `defer_col_shrink_w` | function | `gui/bui_oof.c:498` | `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `defer_flush` | function | `gui/bui_oof.c:581` | `static void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,                      ...` |
| `defer_key_block` | function | `gui/bui_oof.c:230` | `static int defer_key_block(const rd_block *bk)` |
| `defer_split` | function | `gui/bui_oof.c:262` | `static int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,                 ...` |
| `first` | function | `gui/bui_oof.c:1535` | `* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE...` |
| `flex_container_of` | function | `gui/bui_oof.c:77` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)` |
| `float_founder_edges` | function | `gui/bui_oof.c:483` | `static double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` |
| `flow` | function | `gui/bui_oof.c:1264` | `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);` |
| `have` | function | `gui/bui_oof.c:1674` | `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...` |
| `inline` | function | `gui/bui_oof.c:1639` | `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...` |
| `it` | function | `gui/bui_oof.c:1282` | `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...` |
| `key` | function | `gui/bui_oof.c:1637` | `* founders splits by key (stories, rail, footer nav each take * their column);` |
| `layout_doc` | function | `gui/bui_oof.c:1385` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,                        rc...` |
| `layout_float_band` | function | `gui/bui_oof.c:878` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,                       ...` |
| `line` | function | `gui/bui_oof.c:1742` | `* line (a dash at the top, a stray box after the last word). */ atom_first = (abd != NULL && ((abd->display ==...` |
| `oof_static_note` | function | `gui/bui_oof.c:85` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y)` |
| `oof_static_shift` | function | `gui/bui_oof.c:93` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)` |
| `oof_static_xy` | function | `gui/bui_oof.c:44` | `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,                      ...` |
| `opens_inline_block` | function | `gui/bui_oof.c:101` | `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)` |
| `rc_box_is_open` | function | `gui/bui_oof.c:71` | `static int rc_box_is_open(const rc_state *s, int bid)` |
| `row` | function | `gui/bui_oof.c:208` | `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...` |
| `run_width_in_float` | function | `gui/bui_oof.c:544` | `static int run_width_in_float(const rd_doc *doc, const rd_block *b)` |
| `standalone` | function | `gui/bui_oof.c:1695` | `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...` |
| `whole` | function | `gui/bui_oof.c:1078` | `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...` |
| `width` | function | `gui/bui_oof.c:611` | `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...` |
| `x` | function | `gui/bui_oof.c:663` | `* reported x is already the BORDER x (the §7c.2 rule);` |
| `yet` | function | `gui/bui_oof.c:1370` | `* does not carry yet (WPT flex-abspos-staticpos-*). */ static int runs_share_float(const rd_doc *...` |
| `_GNU_SOURCE` | macro | `gui/bui_paint.c:6` | `#define _GNU_SOURCE` |
| `align_inline_boxes` | function | `gui/bui_paint.c:23` | `void align_inline_boxes(rc_layout *L, double content_w)` |
| `bg` | function | `gui/bui_paint.c:943` | `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);` |
| `box_path` | function | `gui/bui_paint.c:88` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `box_shadow_layers` | function | `gui/bui_paint.c:101` | `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` |
| `bui_grad_color_at` | function | `gui/bui_paint.c:313` | `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,                    ...` |
| `cairo_set_dash` | function | `gui/bui_paint.c:603` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:606` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:698` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:700` | `cairo_set_dash(cr, (double[])` |
| `cr_mask_cache` | function | `gui/bui_paint.c:125` | `static mkc_cache *cr_mask_cache(cairo_t *cr)` |
| `exactly` | function | `gui/bui_paint.c:721` | `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...` |
| `fip_clear_hits` | function | `gui/bui_paint.c:783` | `void fip_clear_hits(browser_window *w)` |
| `fip_collect` | function | `gui/bui_paint.c:800` | `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,      ...` |
| `fip_hit_cmp` | function | `gui/bui_paint.c:794` | `static int fip_hit_cmp(const void *a, const void *b)` |
| `fip_lower` | function | `gui/bui_paint.c:751` | `static size_t fip_lower(const browser_window *w, uintptr_t addr)` |
| `fip_paint_frag` | function | `gui/bui_paint.c:762` | `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,               ...` |
| `fip_reveal` | function | `gui/bui_paint.c:872` | `void fip_reveal(browser_window *w, double content_h)` |
| `fip_sync` | function | `gui/bui_paint.c:822` | `void fip_sync(browser_window *w, const rc_layout *L)` |
| `grad_stop` | function | `gui/bui_paint.c:298` | `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` |
| `layer` | function | `gui/bui_paint.c:567` | `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...` |
| `ov_box_clips` | function | `gui/bui_paint.c:1101` | `int ov_box_clips(const pv_box_def *d)` |
| `paint_bg_layer` | function | `gui/bui_paint.c:377` | `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,                ...` |
| `paint_box_decoration` | function | `gui/bui_paint.c:497` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,                   ...` |
| `paint_box_shadow_layer` | function | `gui/bui_paint.c:203` | `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,          ...` |
| `paint_content_row` | function | `gui/bui_paint.c:882` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,                       ...` |
| `paint_content_row_ex` | function | `gui/bui_paint.c:888` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,                    ...` |
| `paint_deco_line` | function | `gui/bui_paint.c:664` | `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,                        ...` |
| `paint_gradient_fill` | function | `gui/bui_paint.c:423` | `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,               ...` |
| `paint_gradient_tiled` | function | `gui/bui_paint.c:470` | `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,              ...` |
| `paint_inline_replaced` | function | `gui/bui_paint.c:710` | `static void paint_inline_replaced(cairo_t *cr, browser_window *w,                                ...` |
| `rect` | function | `gui/bui_paint.c:267` | `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...` |
| `row_align_offset` | function | `gui/bui_paint.c:17` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` |
| `shadow_mask_surface` | function | `gui/bui_paint.c:163` | `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` |
| `spaced` | function | `gui/bui_paint.c:344` | `* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...` |
| `text` | function | `gui/bui_paint.c:271` | `* fill and gradient text (2026-07-19). */ cairo_pattern_t *bui_linear_grad(double x, double y, do...` |
| `upstream` | function | `gui/bui_paint.c:60` | `* upstream (see spec/css.md). */ void box_path4(cairo_t *cr, double x, double y, double w, double...` |
| `_GNU_SOURCE` | macro | `gui/bui_popup.c:7` | `#define _GNU_SOURCE` |
| `action_ext` | function | `gui/bui_popup.c:31` | `static size_t action_ext(const browser_window *w, int k)` |
| `ext_action_count` | function | `gui/bui_popup.c:41` | `int ext_action_count(const browser_window *w)` |
| `ext_action_name` | function | `gui/bui_popup.c:47` | `const char *ext_action_name(const browser_window *w, int k)` |
| `ext_panel` | struct | `gui/bui_popup.c:15` | `` |
| `ext_panel_action` | function | `gui/bui_popup.c:52` | `int ext_panel_action(const browser_window *w)` |
| `ext_panel_close` | function | `gui/bui_popup.c:121` | `void ext_panel_close(browser_window *w)` |
| `ext_panel_event` | function | `gui/bui_popup.c:188` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)` |
| `ext_panel_open` | function | `gui/bui_popup.c:134` | `void ext_panel_open(browser_window *w, int action)` |
| `ext_panel_owns` | function | `gui/bui_popup.c:184` | `int ext_panel_owns(const browser_window *w, uint32_t uid)` |
| `ext_panel_paint` | function | `gui/bui_popup.c:239` | `void ext_panel_paint(cairo_t *cr, browser_window *w)` |
| `ext_panel_press` | function | `gui/bui_popup.c:216` | `int ext_panel_press(browser_window *w, double px, double py)` |
| `ext_panel_step` | function | `gui/bui_popup.c:203` | `void ext_panel_step(browser_window *w)` |
| `ext_panel_timeout` | function | `gui/bui_popup.c:197` | `int ext_panel_timeout(const browser_window *w, uint64_t now)` |
| `painted_width` | function | `gui/bui_popup.c:71` | `static int painted_width(cairo_surface_t *s)` |
| `panel_apply` | function | `gui/bui_popup.c:106` | `static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg)` |
| `panel_rect` | function | `gui/bui_popup.c:57` | `static void panel_rect(const browser_window *w, const struct ext_panel *p,                       ...` |
| `panel_repaint` | function | `gui/bui_popup.c:91` | `static void panel_repaint(browser_window *w, struct ext_panel *p)` |
| `_GNU_SOURCE` | macro | `gui/bui_replaced.c:8` | `#define _GNU_SOURCE` |
| `paint_svg_at` | function | `gui/bui_replaced.c:131` | `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,                          doub...` |
| `paint_svg_box` | function | `gui/bui_replaced.c:158` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,                          ...` |
| `repl_ascent` | function | `gui/bui_replaced.c:88` | `double repl_ascent(const rd_block *b, double h, double font_px)` |
| `repl_edges_x` | function | `gui/bui_replaced.c:36` | `double repl_edges_x(const repl_edges *e)` |
| `repl_edges_y` | function | `gui/bui_replaced.c:40` | `double repl_edges_y(const repl_edges *e)` |
| `repl_fx_begin` | function | `gui/bui_replaced.c:99` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,        ...` |
| `repl_fx_end` | function | `gui/bui_replaced.c:122` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)` |
| `replaced_current_color` | function | `gui/bui_replaced.c:149` | `static int replaced_current_color(const browser_window *w, const rd_block *blk)` |
| `replaced_edges` | function | `gui/bui_replaced.c:12` | `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)` |
| `FLOW_ELLIPSIS` | variable | `gui/bui_shared.h:207` | `extern const char FLOW_ELLIPSIS[4];` |
| `FREEDOM_BUI_SHARED_H` | macro | `gui/bui_shared.h:7` | `#define FREEDOM_BUI_SHARED_H` |
| `aa_commit` | function | `gui/bui_shared.h:23` | `void aa_commit(browser_window *w);` |
| `add_current_host_to_list` | function | `gui/bui_shared.h:24` | `int add_current_host_to_list(browser_window *w, int sel);` |
| `align_inline_boxes` | function | `gui/bui_shared.h:392` | `void align_inline_boxes(rc_layout *L, double content_w);` |
| `apply_auth` | function | `gui/bui_shared.h:65` | `void apply_auth(const browser_window *w, const char *url, sf_config *cfg);` |
| `apply_click_result` | function | `gui/bui_shared.h:576` | `int apply_click_result(browser_window *w, tab_page *page);` |
| `apply_history_ops` | function | `gui/bui_shared.h:536` | `void apply_history_ops(browser_window *w, const tab_page *page);` |
| `apply_operator_override` | function | `gui/bui_shared.h:76` | `void apply_operator_override(sf_config *cfg);` |
| `apply_theme` | function | `gui/bui_shared.h:12` | `void apply_theme(browser_window *w);` |
| `apply_zoom` | function | `gui/bui_shared.h:13` | `void apply_zoom(browser_window *w);` |
| `balanced_wrap_width` | function | `gui/bui_shared.h:247` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b, double W);` |
| `band_common_box` | function | `gui/bui_shared.h:334` | `int band_common_box(const rd_doc *doc, size_t start, size_t end);` |
| `band_shared_box` | function | `gui/bui_shared.h:335` | `int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);` |
| `blit_frame_box` | function | `gui/bui_shared.h:502` | `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh);` |
| `blit_image_box` | function | `gui/bui_shared.h:363` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double dw, double dh);` |
| `blit_video_frame` | function | `gui/bui_shared.h:386` | `int blit_video_frame(cairo_t *cr, browser_window *w, double x, double y, double wd, double h);` |
| `block_leaves_flow` | function | `gui/bui_shared.h:289` | `int block_leaves_flow(const rd_doc *doc, const rd_block *bk);` |
| `block_margins` | function | `gui/bui_shared.h:190` | `void block_margins(const ui_theme *th, const rd_block *b, double cb_w, double *top_px, double *bottom_px);` |
| `block_style` | function | `gui/bui_shared.h:188` | `void block_style(const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb...` |
| `block_text_style` | function | `gui/bui_shared.h:219` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b, double *size, int *bold, int...` |
| `bookmark_star_state` | function | `gui/bui_shared.h:29` | `int bookmark_star_state(const browser_window *w);` |
| `bookmark_toggle_current` | function | `gui/bui_shared.h:30` | `void bookmark_toggle_current(browser_window *w);` |
| `border_default_color` | function | `gui/bui_shared.h:403` | `int border_default_color(const ui_theme *th);` |
| `box_declared_content_w` | function | `gui/bui_shared.h:273` | `double box_declared_content_w(const pv_box_def *d);` |
| `box_edge_px` | function | `gui/bui_shared.h:229` | `double box_edge_px(int wpx);` |
| `box_forms_stacking_context` | function | `gui/bui_shared.h:446` | `int box_forms_stacking_context(const pv_box_def *def);` |
| `box_ink_reach` | function | `gui/bui_shared.h:397` | `double box_ink_reach(const rc_box *bx);` |
| `box_inside_item` | function | `gui/bui_shared.h:286` | `int box_inside_item(const rd_doc *doc, int bid, int cbox);` |
| `box_is_transformed` | function | `gui/bui_shared.h:419` | `int box_is_transformed(const pv_box_def *d);` |
| `box_line_visible` | function | `gui/bui_shared.h:302` | `int box_line_visible(int style);` |
| `box_pad_px` | function | `gui/bui_shared.h:230` | `double box_pad_px(int px_val, int pct_pm, double cb_w);` |
| `box_path` | function | `gui/bui_shared.h:396` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `box_path4` | function | `gui/bui_shared.h:394` | `void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);` |
| `box_path_has` | function | `gui/bui_shared.h:306` | `int box_path_has(const rd_doc *doc, int block_id, int want);` |
| `box_shrink_width` | function | `gui/bui_shared.h:311` | `double box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t start...` |
| `box_transform_matrix` | function | `gui/bui_shared.h:420` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w, double box_h...` |
| `box_under` | function | `gui/bui_shared.h:284` | `int box_under(const rd_doc *doc, int child, int anc);` |
| `box_within` | function | `gui/bui_shared.h:461` | `int box_within(const rd_doc *doc, int box, int root);` |
| `bui_linear_grad` | function | `gui/bui_shared.h:399` | `cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h, int angle_deg, const int *cols, const int...` |
| `bui_mask_cache_key` | variable | `gui/bui_shared.h:398` | `extern const cairo_user_data_key_t bui_mask_cache_key;` |
| `bui_paint_backdrop_blur` | function | `gui/bui_shared.h:447` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh);` |
| `bui_pop_group_composite` | function | `gui/bui_shared.h:449` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms, const rc_box *mbx, double mox...` |
| `build_file_origin` | function | `gui/bui_shared.h:18` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz);` |
| `build_host_filter` | function | `gui/bui_shared.h:19` | `hb_set *build_host_filter(void);` |
| `build_impersonate_optin` | function | `gui/bui_shared.h:21` | `int build_impersonate_optin(void);` |
| `build_js_filter` | function | `gui/bui_shared.h:20` | `hb_set *build_js_filter(void);` |
| `button_box_width` | function | `gui/bui_shared.h:358` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `child_cont_at_level` | function | `gui/bui_shared.h:281` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `chrome_view_fill` | function | `gui/bui_shared.h:606` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);` |
| `clamp_lines` | function | `gui/bui_shared.h:175` | `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right);` |
| `clear_doc` | function | `gui/bui_shared.h:58` | `void clear_doc(browser_window *w);` |
| `click_control` | function | `gui/bui_shared.h:596` | `void click_control(browser_window *w, const rd_block *ctl);` |
| `close_all_boxes` | function | `gui/bui_shared.h:303` | `void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `close_page_worker` | function | `gui/bui_shared.h:125` | `void close_page_worker(browser_window *w);` |
| `close_top_box` | function | `gui/bui_shared.h:277` | `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `collect_local_storage` | function | `gui/bui_shared.h:123` | `void collect_local_storage(browser_window *w, const tab_page *page);` |
| `compute_page_js` | function | `gui/bui_shared.h:116` | `int compute_page_js(const browser_window *w);` |
| `con_at` | function | `gui/bui_shared.h:615` | `const fb_entry *con_at(const browser_window *w, size_t i);` |
| `con_count` | function | `gui/bui_shared.h:614` | `size_t con_count(const browser_window *w);` |
| `con_overflow` | function | `gui/bui_shared.h:616` | `int con_overflow(const browser_window *w);` |
| `cont_gap_px` | function | `gui/bui_shared.h:257` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def...` |
| `cont_in_view` | function | `gui/bui_shared.h:282` | `int cont_in_view(const rd_doc *doc, int cid);` |
| `cont_next_item` | function | `gui/bui_shared.h:275` | `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e);` |
| `container_box_of` | function | `gui/bui_shared.h:237` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid);` |
| `content_font` | function | `gui/bui_shared.h:179` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh);` |
| `content_font_ex` | function | `gui/bui_shared.h:177` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh, int local);` |
| `content_geometry` | function | `gui/bui_shared.h:155` | `void content_geometry(const browser_window *w, double *top, double *height);` |
| `content_margin_x` | function | `gui/bui_shared.h:157` | `double content_margin_x(const browser_window *w);` |
| `content_width` | function | `gui/bui_shared.h:158` | `double content_width(const browser_window *w);` |
| `control_atom_box` | function | `gui/bui_shared.h:354` | `int control_atom_box(const rd_doc *doc, const rd_block *b);` |
| `control_atom_width` | function | `gui/bui_shared.h:355` | `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_content_width` | function | `gui/bui_shared.h:353` | `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_font` | function | `gui/bui_shared.h:357` | `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `control_pad` | function | `gui/bui_shared.h:356` | `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py);` |
| `css_align_to_bt` | function | `gui/bui_shared.h:228` | `int css_align_to_bt(int align_kw);` |
| `cursor_at_point` | function | `gui/bui_shared.h:512` | `int cursor_at_point(browser_window *w, double px, double py);` |
| `data_device_listener` | variable | `gui/bui_shared.h:638` | `extern const struct wl_data_device_listener data_device_listener;` |
| `deco_listener` | variable | `gui/bui_shared.h:612` | `extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;` |
| `deepest_open_on_path` | function | `gui/bui_shared.h:307` | `int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);` |
| `def_declared_width` | function | `gui/bui_shared.h:256` | `double def_declared_width(const pv_box_def *d, double avail_w);` |
| `def_width_cap` | function | `gui/bui_shared.h:255` | `double def_width_cap(const pv_box_def *d, double avail_w);` |
| `defer_root_of` | function | `gui/bui_shared.h:346` | `int defer_root_of(const rc_layout *L, int bid);` |
| `defer_wants` | function | `gui/bui_shared.h:347` | `int defer_wants(const rc_layout *L, int bid, int only_root);` |
| `deliver_fetch_result` | function | `gui/bui_shared.h:594` | `void deliver_fetch_result(browser_window *w, fetch_job *j);` |
| `dispatch_click` | function | `gui/bui_shared.h:583` | `void dispatch_click(browser_window *w, double px, double py, int submit_node);` |
| `dispatch_js_event` | function | `gui/bui_shared.h:640` | `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...` |
| `dispatch_mouse_event` | function | `gui/bui_shared.h:643` | `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...` |
| `do_load` | function | `gui/bui_shared.h:143` | `void do_load(browser_window *w, const char *url);` |
| `do_load_as` | function | `gui/bui_shared.h:590` | `void do_load_as(browser_window *w, const char *url, nav_cause why);` |
| `do_submit_post` | function | `gui/bui_shared.h:588` | `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...` |
| `drain_fetch_results` | function | `gui/bui_shared.h:595` | `void drain_fetch_results(browser_window *w);` |
| `draw_input_row` | function | `gui/bui_shared.h:360` | `void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b, double left, double content_w, double ry...` |
| `draw_scrollbar` | function | `gui/bui_shared.h:163` | `void draw_scrollbar(cairo_t *cr, const browser_window *w);` |
| `draw_slice` | function | `gui/bui_shared.h:184` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n);` |
| `drop_repl_worker` | function | `gui/bui_shared.h:126` | `void drop_repl_worker(browser_window *w);` |
| `emit_replaced_row` | function | `gui/bui_shared.h:216` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `empty_atom_continues_line` | function | `gui/bui_shared.h:276` | `int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `empty_atom_outer_w` | function | `gui/bui_shared.h:238` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk);` |
| `ensure_buffer` | function | `gui/bui_shared.h:15` | `int ensure_buffer(browser_window *w);` |
| `export_pdf` | function | `gui/bui_shared.h:491` | `void export_pdf(browser_window *w);` |
| `export_png` | function | `gui/bui_shared.h:504` | `void export_png(browser_window *w);` |
| `ext_action_count` | function | `gui/bui_shared.h:555` | `int ext_action_count(const browser_window *w);` |
| `ext_action_name` | function | `gui/bui_shared.h:558` | `const char *ext_action_name(const browser_window *w, int k);` |
| `ext_bg_start` | function | `gui/bui_shared.h:545` | `void ext_bg_start(browser_window *w);` |
| `ext_bg_stop` | function | `gui/bui_shared.h:546` | `void ext_bg_stop(browser_window *w);` |
| `ext_from_bg` | function | `gui/bui_shared.h:552` | `void ext_from_bg(browser_window *w);` |
| `ext_grant_active` | function | `gui/bui_shared.h:557` | `void ext_grant_active(browser_window *w, size_t ext);` |
| `ext_page_index` | function | `gui/bui_shared.h:575` | `size_t ext_page_index(const browser_window *w, const char *url);` |
| `ext_panel_action` | function | `gui/bui_shared.h:559` | `int ext_panel_action(const browser_window *w);` |
| `ext_panel_close` | function | `gui/bui_shared.h:561` | `void ext_panel_close(browser_window *w);` |
| `ext_panel_event` | function | `gui/bui_shared.h:563` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);` |
| `ext_panel_open` | function | `gui/bui_shared.h:560` | `void ext_panel_open(browser_window *w, int action);` |
| `ext_panel_owns` | function | `gui/bui_shared.h:562` | `int ext_panel_owns(const browser_window *w, uint32_t uid);` |
| `ext_panel_paint` | function | `gui/bui_shared.h:567` | `void ext_panel_paint(cairo_t *cr, browser_window *w);` |
| `ext_panel_press` | function | `gui/bui_shared.h:566` | `int ext_panel_press(browser_window *w, double px, double py);` |
| `ext_panel_step` | function | `gui/bui_shared.h:565` | `void ext_panel_step(browser_window *w);` |
| `ext_panel_timeout` | function | `gui/bui_shared.h:564` | `int ext_panel_timeout(const browser_window *w, uint64_t now);` |
| `ext_route_page` | function | `gui/bui_shared.h:550` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...` |
| `ext_storage_flush` | function | `gui/bui_shared.h:549` | `int ext_storage_flush(browser_window *w, uint64_t now, int force);` |
| `ext_view_surface` | function | `gui/bui_shared.h:569` | `cairo_surface_t *ext_view_surface(const pv_view *view, tab *t, const char *url, tab_fetch_fn fetch, void *ctx, int...` |
| `ext_window_gone` | function | `gui/bui_shared.h:573` | `void ext_window_gone(browser_window *w, uint32_t uid);` |
| `fb_buffer_listener` | variable | `gui/bui_shared.h:14` | `extern const struct wl_buffer_listener fb_buffer_listener;` |
| `fetch_job_free` | function | `gui/bui_shared.h:101` | `void fetch_job_free(fetch_job *j);` |
| `fetch_launch` | function | `gui/bui_shared.h:103` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg, int allowlisted, int is_post, const void...` |
| `field_chars_width` | function | `gui/bui_shared.h:350` | `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `field_text_height` | function | `gui/bui_shared.h:351` | `double field_text_height(const rd_block *b, double line_h);` |
| `fill_canvas_slot` | function | `gui/bui_shared.h:109` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot);` |
| `fill_frame_slot` | function | `gui/bui_shared.h:496` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx);` |
| `find_bg_image` | function | `gui/bui_shared.h:40` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url);` |
| `find_image` | function | `gui/bui_shared.h:38` | `const ui_image *find_image(const browser_window *w, const char *href);` |
| `find_input_state` | function | `gui/bui_shared.h:56` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk);` |
| `fip_clear_hits` | function | `gui/bui_shared.h:409` | `void fip_clear_hits(browser_window *w);` |
| `fip_click` | function | `gui/bui_shared.h:651` | `int fip_click(browser_window *w, double x, double y);` |
| `fip_close_bar` | function | `gui/bui_shared.h:650` | `void fip_close_bar(browser_window *w);` |
| `fip_open_bar` | function | `gui/bui_shared.h:649` | `void fip_open_bar(browser_window *w);` |
| `fip_reveal` | function | `gui/bui_shared.h:411` | `void fip_reveal(browser_window *w, double content_h);` |
| `fip_sync` | function | `gui/bui_shared.h:410` | `void fip_sync(browser_window *w, const rc_layout *L);` |
| `flex_container_of` | function | `gui/bui_shared.h:329` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box);` |
| `flex_item_basis` | function | `gui/bui_shared.h:265` | `double flex_item_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `flex_item_min_main` | function | `gui/bui_shared.h:269` | `double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `float_in_pulled_column` | function | `gui/bui_shared.h:308` | `int float_in_pulled_column(const rd_block *bk, int founder_key);` |
| `float_item_stop` | function | `gui/bui_shared.h:309` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop);` |
| `flow_emit_frag` | function | `gui/bui_shared.h:196` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *text, size_t len, double width...` |
| `flow_nested_block` | function | `gui/bui_shared.h:225` | `void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_smallcaps_word` | function | `gui/bui_shared.h:201` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *w, size_t...` |
| `flow_text_block` | function | `gui/bui_shared.h:222` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flush_line` | function | `gui/bui_shared.h:193` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `focus_follow_page` | function | `gui/bui_shared.h:577` | `void focus_follow_page(browser_window *w, dom_node_id node);` |
| `fonts_drop` | function | `gui/bui_shared.h:130` | `void fonts_drop(pgl_fonts *f);` |
| `fonts_sync` | function | `gui/bui_shared.h:131` | `void fonts_sync(browser_window *w);` |
| `frag_hold_check` | function | `gui/bui_shared.h:526` | `void frag_hold_check(browser_window *w);` |
| `frag_styled` | function | `gui/bui_shared.h:185` | `int frag_styled(const rc_frag *f);` |
| `frame_capture_move` | function | `gui/bui_shared.h:519` | `int frame_capture_move(browser_window *w, double px, double py);` |
| `frame_capture_release` | function | `gui/bui_shared.h:521` | `int frame_capture_release(browser_window *w, double px, double py);` |
| `frame_hover` | function | `gui/bui_shared.h:520` | `void frame_hover(browser_window *w, double px, double py);` |
| `frame_press` | function | `gui/bui_shared.h:518` | `int frame_press(browser_window *w, double px, double py);` |
| `frame_view_size` | function | `gui/bui_shared.h:501` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);` |
| `frames_after_input` | function | `gui/bui_shared.h:517` | `void frames_after_input(browser_window *w);` |
| `frames_drain` | function | `gui/bui_shared.h:534` | `void frames_drain(browser_window *w);` |
| `free_bg_images` | function | `gui/bui_shared.h:39` | `void free_bg_images(browser_window *w);` |
| `free_images` | function | `gui/bui_shared.h:37` | `void free_images(browser_window *w);` |
| `freebug_copy_console` | function | `gui/bui_shared.h:639` | `void freebug_copy_console(browser_window *w);` |
| `freebug_destroy` | function | `gui/bui_shared.h:620` | `void freebug_destroy(browser_window *w);` |
| `freebug_handle_key` | function | `gui/bui_shared.h:624` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `freebug_is_open` | function | `gui/bui_shared.h:622` | `int freebug_is_open(const browser_window *w);` |
| `freebug_owns_surface` | function | `gui/bui_shared.h:621` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);` |
| `freebug_panes_invalidate` | function | `gui/bui_shared.h:623` | `void freebug_panes_invalidate(browser_window *w);` |
| `freebug_pointer_axis` | function | `gui/bui_shared.h:629` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);` |
| `freebug_pointer_button` | function | `gui/bui_shared.h:626` | `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);` |
| `freebug_pointer_motion` | function | `gui/bui_shared.h:628` | `void freebug_pointer_motion(browser_window *w);` |
| `freebug_redraw` | function | `gui/bui_shared.h:617` | `void freebug_redraw(browser_window *w);` |
| `freebug_show` | function | `gui/bui_shared.h:618` | `void freebug_show(browser_window *w);` |
| `freebug_toggle` | function | `gui/bui_shared.h:619` | `void freebug_toggle(browser_window *w);` |
| `freedom_write_dir` | function | `gui/bui_shared.h:22` | `int freedom_write_dir(char *out, size_t cap);` |
| `g_net_closed` | variable | `gui/bui_shared.h:77` | `extern int g_net_closed;` |
| `g_operator_insecure` | variable | `gui/bui_shared.h:75` | `extern int g_operator_insecure;` |
| `geom_from_layout` | function | `gui/bui_shared.h:477` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w...` |
| `go_omnibox` | function | `gui/bui_shared.h:632` | `void go_omnibox(browser_window *w);` |
| `gui_async_fetch` | function | `gui/bui_shared.h:87` | `int gui_async_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch` | function | `gui/bui_shared.h:91` | `int gui_image_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_image_fetch_bg` | function | `gui/bui_shared.h:95` | `int gui_image_fetch_bg(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_net_ctx_free` | function | `gui/bui_shared.h:84` | `void gui_net_ctx_free(void *p);` |
| `gui_net_ctx_new` | function | `gui/bui_shared.h:85` | `gui_net_ctx *gui_net_ctx_new(browser_window *w);` |
| `gui_net_ctx_retire` | function | `gui/bui_shared.h:86` | `void gui_net_ctx_retire(gui_net_ctx *c);` |
| `gui_prof_log` | function | `gui/bui_shared.h:485` | `void gui_prof_log(const char *what, double ms);` |
| `gui_prof_now_ms` | function | `gui/bui_shared.h:484` | `double gui_prof_now_ms(void);` |
| `gui_seed_extensions` | function | `gui/bui_shared.h:121` | `void gui_seed_extensions(browser_window *w, tab *t, const char *url);` |
| `gui_subresource_fetch` | function | `gui/bui_shared.h:80` | `int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `gui_viewport_h` | function | `gui/bui_shared.h:128` | `int gui_viewport_h(const browser_window *w);` |
| `gui_viewport_w` | function | `gui/bui_shared.h:127` | `int gui_viewport_w(const browser_window *w);` |
| `gui_ws_emit` | function | `gui/bui_shared.h:533` | `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);` |
| `held` | function | `gui/bui_shared.h:647` | `* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id...` |
| `history_step` | function | `gui/bui_shared.h:537` | `void history_step(browser_window *w, int steps);` |
| `hit_layout` | function | `gui/bui_shared.h:505` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int...` |
| `hit_layout_done` | function | `gui/bui_shared.h:507` | `void hit_layout_done(rc_layout *own, int owned);` |
| `hit_scroll` | function | `gui/bui_shared.h:508` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);` |
| `host_from_url` | function | `gui/bui_shared.h:34` | `int host_from_url(const char *url, char *out, size_t outsz);` |
| `hot_actionable` | function | `gui/bui_shared.h:166` | `int hot_actionable(const browser_window *w, ui_hot hot);` |
| `html_center_offset` | function | `gui/bui_shared.h:159` | `double html_center_offset(const browser_window *w);` |
| `icon_atom_box` | function | `gui/bui_shared.h:278` | `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate);` |
| `identity_commit` | function | `gui/bui_shared.h:141` | `void identity_commit(browser_window *w);` |
| `identity_load` | function | `gui/bui_shared.h:142` | `void identity_load(browser_window *w);` |
| `image_alt_flows` | function | `gui/bui_shared.h:51` | `int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w);` |
| `image_ask` | function | `gui/bui_shared.h:110` | `void image_ask(browser_window *w, const char *href, int *state);` |
| `image_display_size` | function | `gui/bui_shared.h:48` | `int image_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `image_is_alt_text` | function | `gui/bui_shared.h:50` | `int image_is_alt_text(const rd_block *blk);` |
| `image_row_rect` | function | `gui/bui_shared.h:365` | `int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, double...` |
| `images_land` | function | `gui/bui_shared.h:499` | `void images_land(browser_window *w);` |
| `img_css_h` | function | `gui/bui_shared.h:62` | `uint32_t img_css_h(const tab_image *img);` |
| `img_css_w` | function | `gui/bui_shared.h:61` | `uint32_t img_css_w(const tab_image *img);` |
| `init_net_config` | function | `gui/bui_shared.h:31` | `void init_net_config(browser_window *w);` |
| `input_at_point` | function | `gui/bui_shared.h:587` | `const rd_block *input_at_point(browser_window *w, double px, double py);` |
| `input_box_width` | function | `gui/bui_shared.h:348` | `double input_box_width(double content_w);` |
| `input_field_width` | function | `gui/bui_shared.h:349` | `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b, double content_w);` |
| `input_in_layout` | function | `gui/bui_shared.h:584` | `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...` |
| `input_is_editable` | function | `gui/bui_shared.h:36` | `int input_is_editable(int input_type);` |
| `input_post` | function | `gui/bui_shared.h:579` | `void input_post(browser_window *w, iq_item *it);` |
| `input_pump` | function | `gui/bui_shared.h:578` | `void input_pump(browser_window *w);` |
| `is_canvas_href` | function | `gui/bui_shared.h:108` | `int is_canvas_href(const char *href);` |
| `is_frame_href` | function | `gui/bui_shared.h:107` | `int is_frame_href(const char *href);` |
| `is_https_url` | function | `gui/bui_shared.h:32` | `int is_https_url(const char *s);` |
| `is_overlay_http_url` | function | `gui/bui_shared.h:33` | `int is_overlay_http_url(const char *s);` |
| `item_at_level` | function | `gui/bui_shared.h:280` | `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `item_declared_basis` | function | `gui/bui_shared.h:259` | `double item_declared_basis(const rd_doc *doc, const item_sides *sd, double content_w);` |
| `item_inner_inset` | function | `gui/bui_shared.h:249` | `double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root);` |
| `item_inner_inset_max` | function | `gui/bui_shared.h:250` | `double item_inner_inset_max(const rd_doc *doc, size_t b0, size_t b1, int root);` |
| `item_order_at` | function | `gui/bui_shared.h:288` | `int item_order_at(const rd_doc *doc, size_t b0, int cid);` |
| `item_segment_end` | function | `gui/bui_shared.h:274` | `size_t item_segment_end(const rd_doc *doc, size_t k, size_t end, int cid, int *seg_cont);` |
| `item_segments_basis` | function | `gui/bui_shared.h:290` | `double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `js_same_doc_fragment` | function | `gui/bui_shared.h:529` | `const char *js_same_doc_fragment(browser_window *w, const tab_page *p);` |
| `key_repeat_fire` | function | `gui/bui_shared.h:654` | `void key_repeat_fire(browser_window *w);` |
| `key_wait_step` | function | `gui/bui_shared.h:580` | `int key_wait_step(browser_window *w, uint64_t now);` |
| `keyboard_listener` | variable | `gui/bui_shared.h:655` | `extern const struct wl_keyboard_listener keyboard_listener;` |
| `layout_cache_free` | function | `gui/bui_shared.h:488` | `void layout_cache_free(browser_window *w);` |
| `layout_container` | function | `gui/bui_shared.h:298` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_doc` | function | `gui/bui_shared.h:342` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w, rc_layout *L);` |
| `layout_float_band` | function | `gui/bui_shared.h:337` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `layout_for_frame` | function | `gui/bui_shared.h:486` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w, double content_h);` |
| `leave_inline_box` | function | `gui/bui_shared.h:192` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id);` |
| `line_limit` | function | `gui/bui_shared.h:169` | `double line_limit(const rc_state *s, double content_w);` |
| `line_mate_box` | function | `gui/bui_shared.h:210` | `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align);` |
| `link_at_point` | function | `gui/bui_shared.h:509` | `const char *link_at_point(browser_window *w, double px, double py);` |
| `live_frame_view` | function | `gui/bui_shared.h:494` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft, char abs[URL_MAX_LEN + 1]);` |
| `live_release` | function | `gui/bui_shared.h:124` | `void live_release(page_live *l);` |
| `load_bg_images` | function | `gui/bui_shared.h:113` | `void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy);` |
| `load_current` | function | `gui/bui_shared.h:631` | `void load_current(browser_window *w);` |
| `load_favorites` | function | `gui/bui_shared.h:25` | `void load_favorites(browser_window *w);` |
| `load_images` | function | `gui/bui_shared.h:111` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int defer);` |
| `load_launch` | function | `gui/bui_shared.h:136` | `int load_launch(browser_window *w, fetch_job *j);` |
| `load_requests_reset` | function | `gui/bui_shared.h:59` | `void load_requests_reset(browser_window *w);` |
| `measure_cell_w` | function | `gui/bui_shared.h:239` | `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t...` |
| `measure_item_content_w` | function | `gui/bui_shared.h:251` | `double measure_item_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t...` |
| `measure_item_w_at` | function | `gui/bui_shared.h:244` | `double measure_item_w_at(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_item_w_ex` | function | `gui/bui_shared.h:241` | `double measure_item_w_ex(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `measure_slice` | function | `gui/bui_shared.h:183` | `double measure_slice(cairo_t *cr, const char *s, size_t n);` |
| `memo_surface_free` | function | `gui/bui_shared.h:106` | `void memo_surface_free(void *v);` |
| `menu_activate` | function | `gui/bui_shared.h:603` | `void menu_activate(browser_window *w, int row, am_part part);` |
| `mse_close_frame` | function | `gui/bui_shared.h:377` | `void mse_close_frame(void *engine);` |
| `mse_for_frame` | function | `gui/bui_shared.h:376` | `void *mse_for_frame(tab *t);` |
| `mse_for_tab` | function | `gui/bui_shared.h:375` | `msp_hub *mse_for_tab(tab *t);` |
| `mse_step` | function | `gui/bui_shared.h:385` | `void mse_step(browser_window *w);` |
| `mse_timeout` | function | `gui/bui_shared.h:384` | `int mse_timeout(browser_window *w, uint64_t now);` |
| `nav_supersede` | function | `gui/bui_shared.h:102` | `void nav_supersede(browser_window *w);` |
| `navigate_fragment` | function | `gui/bui_shared.h:528` | `void navigate_fragment(browser_window *w, const char *fragment);` |
| `navigate_fragment_ex` | function | `gui/bui_shared.h:527` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);` |
| `negz_owner_box` | function | `gui/bui_shared.h:459` | `int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);` |
| `nested_cont_basis` | function | `gui/bui_shared.h:261` | `double nested_cont_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `nested_stop` | function | `gui/bui_shared.h:310` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at);` |
| `nested_wrap_outer` | function | `gui/bui_shared.h:232` | `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box, int outer_box, double inner);` |
| `net_ctx_lock` | function | `gui/bui_shared.h:78` | `void net_ctx_lock(browser_window *w);` |
| `net_ctx_unlock` | function | `gui/bui_shared.h:79` | `void net_ctx_unlock(browser_window *w);` |
| `now_ms` | function | `gui/bui_shared.h:11` | `uint64_t now_ms(void);` |
| `omni_refresh` | function | `gui/bui_shared.h:26` | `void omni_refresh(browser_window *w);` |
| `on_tab_async` | function | `gui/bui_shared.h:581` | `void on_tab_async(browser_window *w);` |
| `oof_static_note` | function | `gui/bui_shared.h:326` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y);` |
| `oof_static_shift` | function | `gui/bui_shared.h:331` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy);` |
| `oof_static_xy` | function | `gui/bui_shared.h:332` | `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w, const pv_box_def *root, double *x...` |
| `open_internal` | function | `gui/bui_shared.h:530` | `void open_internal(browser_window *w, const char *url);` |
| `open_line` | function | `gui/bui_shared.h:195` | `void open_line(rc_layout *L, rc_state *s);` |
| `open_line_height` | function | `gui/bui_shared.h:194` | `double open_line_height(const rc_state *s, const ui_theme *th);` |
| `open_link_background` | function | `gui/bui_shared.h:531` | `void open_link_background(browser_window *w, const char *href);` |
| `open_site_panel` | function | `gui/bui_shared.h:602` | `void open_site_panel(browser_window *w);` |
| `ov_box_clips` | function | `gui/bui_shared.h:418` | `int ov_box_clips(const pv_box_def *d);` |
| `ov_collect_chain` | function | `gui/bui_shared.h:441` | `int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap);` |
| `ov_reconcile` | function | `gui/bui_shared.h:443` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const rd_doc *doc, int block_id, const rc_layout...` |
| `page_gutter` | function | `gui/bui_shared.h:156` | `double page_gutter(const browser_window *w);` |
| `page_host_allowlisted` | function | `gui/bui_shared.h:74` | `int page_host_allowlisted(const browser_window *w);` |
| `page_js_host_allowlisted` | function | `gui/bui_shared.h:115` | `int page_js_host_allowlisted(const browser_window *w);` |
| `page_key_default` | function | `gui/bui_shared.h:653` | `void page_key_default(browser_window *w, xkb_keysym_t sym);` |
| `page_leave` | function | `gui/bui_shared.h:132` | `void page_leave(browser_window *w);` |
| `page_policy_host` | function | `gui/bui_shared.h:73` | `int page_policy_host(const browser_window *w, char *out, size_t cap);` |
| `page_trusted` | function | `gui/bui_shared.h:117` | `int page_trusted(const browser_window *w);` |
| `paint_box_and_direct_rows` | function | `gui/bui_shared.h:454` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left...` |
| `paint_box_borders` | function | `gui/bui_shared.h:404` | `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h, double rad, const...` |
| `paint_box_decoration` | function | `gui/bui_shared.h:406` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy, const ui_bg_image *bgimg, const...` |
| `paint_box_decoration_grouped` | function | `gui/bui_shared.h:452` | `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w, const rc_box *bx, double ox, double oy);` |
| `paint_canvas_background` | function | `gui/bui_shared.h:479` | `void paint_canvas_background(cairo_t *cr, rc_layout *L);` |
| `paint_content_row` | function | `gui/bui_shared.h:412` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry...` |
| `paint_content_row_ex` | function | `gui/bui_shared.h:415` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double...` |
| `paint_image_row` | function | `gui/bui_shared.h:367` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `paint_mse_frame` | function | `gui/bui_shared.h:382` | `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h);` |
| `paint_nested_children` | function | `gui/bui_shared.h:472` | `void paint_nested_children(cairo_t *cr, browser_window *w, const rc_layout *L, int parent_id, double left, double...` |
| `paint_oof_sub` | function | `gui/bui_shared.h:462` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub, int anchor, double left, double origin...` |
| `paint_owned_negz` | function | `gui/bui_shared.h:469` | `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_top...` |
| `paint_positioned_layer` | function | `gui/bui_shared.h:480` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th, rc_layout *L, double left, double...` |
| `paint_positioned_one` | function | `gui/bui_shared.h:465` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th, const bt_positioned *pb, double left...` |
| `paint_replaced_frame` | function | `gui/bui_shared.h:45` | `void paint_replaced_frame(cairo_t *cr, const rd_doc *doc, const rd_block *b, const repl_edges *e, double x, double...` |
| `paint_structured` | function | `gui/bui_shared.h:489` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top, double content_h);` |
| `paint_svg_box` | function | `gui/bui_shared.h:439` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double ow, double oh...` |
| `paint_video_row` | function | `gui/bui_shared.h:388` | `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w...` |
| `pinned_dy_at` | function | `gui/bui_shared.h:460` | `double pinned_dy_at(const browser_window *w, int box_index, double pin);` |
| `place_inline_replaced` | function | `gui/bui_shared.h:212` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const browser_window *w, const...` |
| `placeholder_display_size` | function | `gui/bui_shared.h:52` | `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w, double *dw, double *dh);` |
| `png_content_box` | function | `gui/bui_shared.h:492` | `void png_content_box(const browser_window *w, double page_w, double png_margin, double *left, double *content_w);` |
| `position_doc` | function | `gui/bui_shared.h:344` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w, double vp_h, rc_layout *L);` |
| `prepare_fetch` | function | `gui/bui_shared.h:99` | `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg, fetch_prep *pr);` |
| `preview_drop` | function | `gui/bui_shared.h:592` | `void preview_drop(browser_window *w);` |
| `preview_step` | function | `gui/bui_shared.h:593` | `int preview_step(browser_window *w, uint64_t now);` |
| `profile_sync` | function | `gui/bui_shared.h:27` | `void profile_sync(browser_window *w);` |
| `rc_add_box` | function | `gui/bui_shared.h:171` | `rc_box *rc_add_box(rc_layout *L);` |
| `rc_add_frag` | function | `gui/bui_shared.h:172` | `rc_frag *rc_add_frag(rc_layout *L);` |
| `rc_add_row` | function | `gui/bui_shared.h:176` | `rc_row *rc_add_row(rc_layout *L);` |
| `rc_box_context` | function | `gui/bui_shared.h:304` | `void rc_box_context(const rc_state *s, double content_w, double *ctx_left, double *ctx_w);` |
| `rc_box_copy_decoration` | function | `gui/bui_shared.h:231` | `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def);` |
| `rc_float_clear` | function | `gui/bui_shared.h:168` | `void rc_float_clear(rc_state *s);` |
| `rc_free` | function | `gui/bui_shared.h:170` | `void rc_free(rc_layout *L);` |
| `read_file` | function | `gui/bui_shared.h:16` | `char *read_file(const char *path, size_t *out_len);` |
| `read_file_bounded` | function | `gui/bui_shared.h:17` | `uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len);` |
| `rebuild_inputs` | function | `gui/bui_shared.h:54` | `void rebuild_inputs(browser_window *w);` |
| `reconcile_boxes` | function | `gui/bui_shared.h:321` | `void reconcile_boxes(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `reconcile_boxes_below` | function | `gui/bui_shared.h:314` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th...` |
| `reconcile_nested_run` | function | `gui/bui_shared.h:318` | `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `redraw` | function | `gui/bui_shared.h:608` | `void redraw(browser_window *w);` |
| `refresh_canvas_slots` | function | `gui/bui_shared.h:498` | `void refresh_canvas_slots(browser_window *w);` |
| `refresh_frame_images` | function | `gui/bui_shared.h:500` | `void refresh_frame_images(browser_window *w);` |
| `refresh_inputs` | function | `gui/bui_shared.h:55` | `void refresh_inputs(browser_window *w, const rd_doc *old_doc);` |
| `remember_visit` | function | `gui/bui_shared.h:28` | `void remember_visit(browser_window *w, const char *url);` |
| `render_apply` | function | `gui/bui_shared.h:134` | `void render_apply(browser_window *w, gui_load *g, int allow_js_nav, int keep);` |
| `render_current` | function | `gui/bui_shared.h:137` | `void render_current(browser_window *w);` |
| `render_current_ex` | function | `gui/bui_shared.h:135` | `void render_current_ex(browser_window *w, int allow_js_nav);` |
| `reopen_closed_tab` | function | `gui/bui_shared.h:601` | `void reopen_closed_tab(browser_window *w);` |
| `repaint_frames_of` | function | `gui/bui_shared.h:503` | `void repaint_frames_of(browser_window *w, const void *engine);` |
| `repl_ascent` | function | `gui/bui_shared.h:438` | `double repl_ascent(const rd_block *b, double h, double font_px);` |
| `repl_edges_x` | function | `gui/bui_shared.h:42` | `double repl_edges_x(const repl_edges *e);` |
| `repl_edges_y` | function | `gui/bui_shared.h:43` | `double repl_edges_y(const repl_edges *e);` |
| `repl_fx` | struct | `gui/bui_shared.h:423` | `` |
| `repl_fx_begin` | function | `gui/bui_shared.h:424` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e, double x, double y, double...` |
| `repl_fx_end` | function | `gui/bui_shared.h:426` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx);` |
| `repl_row_shift` | function | `gui/bui_shared.h:427` | `double repl_row_shift(const rd_doc *doc, const rd_block *b, double slack);` |
| `replaced_is_inline_level` | function | `gui/bui_shared.h:209` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b);` |
| `replaced_opens_inline_line` | function | `gui/bui_shared.h:211` | `size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end);` |
| `resize_edge_at` | function | `gui/bui_shared.h:164` | `uint32_t resize_edge_at(const browser_window *w, double x, double y);` |
| `root_cont_in` | function | `gui/bui_shared.h:287` | `int root_cont_in(const rd_doc *doc, int cid, int float_box);` |
| `root_cont_of` | function | `gui/bui_shared.h:283` | `int root_cont_of(const rd_doc *doc, int cid);` |
| `row_align_offset` | function | `gui/bui_shared.h:391` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_justify_gap` | function | `gui/bui_shared.h:393` | `double row_justify_gap(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_line_slack` | function | `gui/bui_shared.h:390` | `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w);` |
| `row_owner_block_id` | function | `gui/bui_shared.h:442` | `int row_owner_block_id(const rc_layout *L, const rc_row *r);` |
| `run_width_cap` | function | `gui/bui_shared.h:254` | `double run_width_cap(const rd_block *b, double avail_w);` |
| `save_current_page` | function | `gui/bui_shared.h:591` | `void save_current_page(browser_window *w);` |
| `schedule_js_tick` | function | `gui/bui_shared.h:129` | `void schedule_js_tick(browser_window *w, int next_ms);` |
| `scroll_animate_to` | function | `gui/bui_shared.h:637` | `void scroll_animate_to(browser_window *w, double target);` |
| `scroll_animate_to_ms` | function | `gui/bui_shared.h:636` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);` |
| `scroll_apply_request` | function | `gui/bui_shared.h:522` | `int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);` |
| `scroll_goal` | function | `gui/bui_shared.h:635` | `double scroll_goal(browser_window *w);` |
| `scroll_line_px` | function | `gui/bui_shared.h:633` | `double scroll_line_px(const browser_window *w);` |
| `scroll_max` | function | `gui/bui_shared.h:634` | `double scroll_max(const browser_window *w);` |
| `scroll_to_url_fragment` | function | `gui/bui_shared.h:525` | `void scroll_to_url_fragment(browser_window *w);` |
| `scrollbar_drag_to` | function | `gui/bui_shared.h:162` | `void scrollbar_drag_to(browser_window *w);` |
| `scrollbar_metrics` | function | `gui/bui_shared.h:160` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y, double *track_h, double *thumb_y...` |
| `seed_local_storage` | function | `gui/bui_shared.h:122` | `void seed_local_storage(browser_window *w, tab *t, int trusted);` |

Next: [SYMBOLS_p4.md](SYMBOLS_p4.md)
