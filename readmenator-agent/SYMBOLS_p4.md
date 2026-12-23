# Symbols (page 4 of 34)
Previous: [SYMBOLS_p3.md](SYMBOLS_p3.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `page_menu` | struct | `gui/bui_pagemenu.c:22` | `` |
| `pagemenu_allowed` | function | `gui/bui_pagemenu.c:223` | `void pagemenu_allowed(browser_window *w, int prevented)` |
| `pagemenu_close` | function | `gui/bui_pagemenu.c:34` | `void pagemenu_close(browser_window *w)` |
| `pagemenu_key` | function | `gui/bui_pagemenu.c:310` | `int pagemenu_key(browser_window *w, xkb_keysym_t sym)` |
| `pagemenu_motion` | function | `gui/bui_pagemenu.c:300` | `int pagemenu_motion(browser_window *w, double x, double y)` |
| `pagemenu_open` | function | `gui/bui_pagemenu.c:156` | `void pagemenu_open(browser_window *w, double x, double y, int force)` |
| `pagemenu_paint` | function | `gui/bui_pagemenu.c:328` | `void pagemenu_paint(cairo_t *cr, browser_window *w)` |
| `pagemenu_press` | function | `gui/bui_pagemenu.c:287` | `int pagemenu_press(browser_window *w, double x, double y)` |
| `pagemenu_release` | function | `gui/bui_pagemenu.c:216` | `void pagemenu_release(browser_window *w, double x, double y)` |
| `pagemenu_shown` | function | `gui/bui_pagemenu.c:285` | `int pagemenu_shown(const browser_window *w)` |
| `pagemenu_step` | function | `gui/bui_pagemenu.c:230` | `int pagemenu_step(browser_window *w, uint64_t now)` |
| `place` | function | `gui/bui_pagemenu.c:80` | `static void place(const browser_window *w, const struct page_menu *m, pm_box *b)` |
| `search_for` | function | `gui/bui_pagemenu.c:237` | `static void search_for(browser_window *w, const char *text)` |
| `take` | function | `gui/bui_pagemenu.c:246` | `static void take(browser_window *w, int row)` |
| `tell_page` | function | `gui/bui_pagemenu.c:115` | `static void tell_page(browser_window *w, dom_node_id node, const char *type, double x, double y)` |
| `_GNU_SOURCE` | macro | `gui/bui_paint.c:6` | `#define _GNU_SOURCE` |
| `align_inline_boxes` | function | `gui/bui_paint.c:36` | `void align_inline_boxes(rc_layout *L, double content_w)` |
| `atom_hosts_offset` | function | `gui/bui_paint.c:24` | `static double atom_hosts_offset(const rc_layout *L, int row, double content_w)` |
| `bg` | function | `gui/bui_paint.c:951` | `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);` |
| `box_path` | function | `gui/bui_paint.c:106` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `box_shadow_layers` | function | `gui/bui_paint.c:119` | `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` |
| `bui_grad_color_at` | function | `gui/bui_paint.c:331` | `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,                    ...` |
| `cairo_set_dash` | function | `gui/bui_paint.c:633` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:636` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:706` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:708` | `cairo_set_dash(cr, (double[])` |
| `cr_mask_cache` | function | `gui/bui_paint.c:143` | `static mkc_cache *cr_mask_cache(cairo_t *cr)` |
| `exactly` | function | `gui/bui_paint.c:729` | `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...` |
| `fip_clear_hits` | function | `gui/bui_paint.c:791` | `void fip_clear_hits(browser_window *w)` |
| `fip_collect` | function | `gui/bui_paint.c:808` | `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,      ...` |
| `fip_hit_cmp` | function | `gui/bui_paint.c:802` | `static int fip_hit_cmp(const void *a, const void *b)` |
| `fip_lower` | function | `gui/bui_paint.c:759` | `static size_t fip_lower(const browser_window *w, uintptr_t addr)` |
| `fip_paint_frag` | function | `gui/bui_paint.c:770` | `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,               ...` |
| `fip_reveal` | function | `gui/bui_paint.c:880` | `void fip_reveal(browser_window *w, double content_h)` |
| `fip_sync` | function | `gui/bui_paint.c:830` | `void fip_sync(browser_window *w, const rc_layout *L)` |
| `grad_stop` | function | `gui/bui_paint.c:316` | `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` |
| `layer` | function | `gui/bui_paint.c:597` | `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...` |
| `ov_box_clips` | function | `gui/bui_paint.c:1118` | `int ov_box_clips(const pv_box_def *d)` |
| `paint_bg_layer` | function | `gui/bui_paint.c:395` | `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,                ...` |
| `paint_box_decoration` | function | `gui/bui_paint.c:529` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,                   ...` |
| `paint_box_shadow_layer` | function | `gui/bui_paint.c:221` | `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,          ...` |
| `paint_content_row` | function | `gui/bui_paint.c:890` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,                       ...` |
| `paint_content_row_ex` | function | `gui/bui_paint.c:896` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,                    ...` |
| `paint_deco_line` | function | `gui/bui_paint.c:672` | `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,                        ...` |
| `paint_gradient_fill` | function | `gui/bui_paint.c:441` | `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,               ...` |
| `paint_gradient_tiled` | function | `gui/bui_paint.c:488` | `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,              ...` |
| `paint_inline_replaced` | function | `gui/bui_paint.c:718` | `static void paint_inline_replaced(cairo_t *cr, browser_window *w,                                ...` |
| `rect` | function | `gui/bui_paint.c:285` | `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...` |
| `row_align_offset` | function | `gui/bui_paint.c:17` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` |
| `shadow_mask_surface` | function | `gui/bui_paint.c:181` | `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` |
| `snap_to_device` | function | `gui/bui_paint.c:517` | `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)` |
| `spaced` | function | `gui/bui_paint.c:362` | `* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...` |
| `text` | function | `gui/bui_paint.c:289` | `* fill and gradient text (2026-07-19). */ cairo_pattern_t *bui_linear_grad(double x, double y, do...` |
| `upstream` | function | `gui/bui_paint.c:78` | `* upstream (see spec/css.md). */ void box_path4(cairo_t *cr, double x, double y, double w, double...` |
| `_GNU_SOURCE` | macro | `gui/bui_pane.c:5` | `#define _GNU_SOURCE` |
| `doc_pane` | struct | `gui/bui_pane.c:12` | `` |
| `drop_layout` | function | `gui/bui_pane.c:37` | `static void drop_layout(doc_pane *p)` |
| `focused_field` | function | `gui/bui_pane.c:100` | `static tf_field *focused_field(doc_pane *p)` |
| `follow_focus` | function | `gui/bui_pane.c:87` | `static void follow_focus(doc_pane *p, dom_node_id focus, size_t tail)` |
| `lay_out` | function | `gui/bui_pane.c:66` | `static void lay_out(doc_pane *p)` |
| `paint_thumb` | function | `gui/bui_pane.c:143` | `static void paint_thumb(cairo_t *cr, const doc_pane *p)` |
| `pane_caret` | function | `gui/bui_pane.c:129` | `void pane_caret(doc_pane *p, int delta, int edge)` |
| `pane_focus` | function | `gui/bui_pane.c:126` | `void pane_focus(doc_pane *p, dom_node_id focus)` |
| `pane_focused` | function | `gui/bui_pane.c:127` | `dom_node_id pane_focused(const doc_pane *p)` |
| `pane_free` | function | `gui/bui_pane.c:44` | `void pane_free(doc_pane *p)` |
| `pane_geometry` | function | `gui/bui_pane.c:212` | `void pane_geometry(const doc_pane *p, jg_table *g)` |
| `pane_height` | function | `gui/bui_pane.c:137` | `int pane_height(const doc_pane *p)` |
| `pane_hit` | function | `gui/bui_pane.c:168` | `void pane_hit(doc_pane *p, double x, double y, doc_hit *out)` |
| `pane_new` | function | `gui/bui_pane.c:22` | `doc_pane *pane_new(int view_w, int view_h)` |
| `pane_paint` | function | `gui/bui_pane.c:151` | `cairo_surface_t *pane_paint(doc_pane *p)` |
| `pane_ready` | function | `gui/bui_pane.c:64` | `int pane_ready(const doc_pane *p)` |
| `pane_select` | function | `gui/bui_pane.c:180` | `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw...` |
| `pane_set` | function | `gui/bui_pane.c:105` | `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void ...` |
| `pane_set_fonts` | function | `gui/bui_pane.c:55` | `void pane_set_fonts(doc_pane *p, pgl_fonts *f)` |
| `pane_wheel` | function | `gui/bui_pane.c:195` | `int pane_wheel(doc_pane *p, double x, double y, double delta)` |
| `_GNU_SOURCE` | macro | `gui/bui_popup.c:7` | `#define _GNU_SOURCE` |
| `action_ext` | function | `gui/bui_popup.c:39` | `size_t action_ext(const browser_window *w, int k)` |
| `ext_action_count` | function | `gui/bui_popup.c:49` | `int ext_action_count(const browser_window *w)` |
| `ext_action_name` | function | `gui/bui_popup.c:55` | `const char *ext_action_name(const browser_window *w, int k)` |
| `ext_panel` | struct | `gui/bui_popup.c:15` | `` |
| `ext_panel_action` | function | `gui/bui_popup.c:60` | `int ext_panel_action(const browser_window *w)` |
| `ext_panel_async` | function | `gui/bui_popup.c:348` | `void ext_panel_async(browser_window *w)` |
| `ext_panel_close` | function | `gui/bui_popup.c:195` | `void ext_panel_close(browser_window *w)` |
| `ext_panel_cursor` | function | `gui/bui_popup.c:476` | `int ext_panel_cursor(const browser_window *w)` |
| `ext_panel_deliver` | function | `gui/bui_popup.c:250` | `int ext_panel_deliver(browser_window *w, fetch_job *j)` |
| `ext_panel_editing` | function | `gui/bui_popup.c:519` | `int ext_panel_editing(const browser_window *w)` |
| `ext_panel_event` | function | `gui/bui_popup.c:322` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)` |
| `ext_panel_fd` | function | `gui/bui_popup.c:336` | `int ext_panel_fd(const browser_window *w)` |
| `ext_panel_key` | function | `gui/bui_popup.c:494` | `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text)` |
| `ext_panel_motion` | function | `gui/bui_popup.c:455` | `int ext_panel_motion(browser_window *w, double px, double py)` |
| `ext_panel_open` | function | `gui/bui_popup.c:217` | `void ext_panel_open(browser_window *w, int action)` |
| `ext_panel_owns` | function | `gui/bui_popup.c:276` | `int ext_panel_owns(const browser_window *w, uint32_t uid)` |
| `ext_panel_paint` | function | `gui/bui_popup.c:523` | `void ext_panel_paint(cairo_t *cr, browser_window *w)` |
| `ext_panel_press` | function | `gui/bui_popup.c:407` | `int ext_panel_press(browser_window *w, double px, double py)` |
| `ext_panel_release` | function | `gui/bui_popup.c:434` | `int ext_panel_release(browser_window *w, double px, double py)` |
| `ext_panel_select` | function | `gui/bui_popup.c:313` | `void ext_panel_select(browser_window *w, dom_node_id node, int option)` |
| `ext_panel_step` | function | `gui/bui_popup.c:383` | `void ext_panel_step(browser_window *w)` |
| `ext_panel_timeout` | function | `gui/bui_popup.c:377` | `int ext_panel_timeout(const browser_window *w, uint64_t now)` |
| `ext_panel_uid` | function | `gui/bui_popup.c:272` | `uint32_t ext_panel_uid(const browser_window *w, size_t ext)` |
| `ext_panel_wheel` | function | `gui/bui_popup.c:480` | `int ext_panel_wheel(browser_window *w, double px, double py, double delta)` |
| `panel_apply` | function | `gui/bui_popup.c:139` | `static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg)` |
| `panel_at` | function | `gui/bui_popup.c:388` | `static int panel_at(const browser_window *w, const struct ext_panel *p, double px, double py, dou...` |
| `panel_follow` | function | `gui/bui_popup.c:342` | `static void panel_follow(browser_window *w, struct ext_panel *p, const char *href)` |
| `panel_load` | function | `gui/bui_popup.c:207` | `static int panel_load(browser_window *w, struct ext_panel *p)` |
| `panel_navigate` | function | `gui/bui_popup.c:125` | `static void panel_navigate(browser_window *w, struct ext_panel *p, const char *to)` |
| `panel_post` | function | `gui/bui_popup.c:308` | `static void panel_post(struct ext_panel *p, iq_item *it)` |
| `panel_pump` | function | `gui/bui_popup.c:281` | `static void panel_pump(struct ext_panel *p)` |
| `panel_rect` | function | `gui/bui_popup.c:65` | `static void panel_rect(const browser_window *w, const struct ext_panel *p,                       ...` |
| `panel_repaint` | function | `gui/bui_popup.c:112` | `static void panel_repaint(browser_window *w, struct ext_panel *p)` |
| `panel_tab` | function | `gui/bui_popup.c:110` | `static tab *panel_tab(const struct ext_panel *p)` |
| `panel_unload` | function | `gui/bui_popup.c:177` | `static void panel_unload(struct ext_panel *p)` |
| `post_mouse` | function | `gui/bui_popup.c:396` | `static void post_mouse(struct ext_panel *p, dom_node_id node, const char *types, double lx, doubl...` |
| `_GNU_SOURCE` | macro | `gui/bui_replaced.c:8` | `#define _GNU_SOURCE` |
| `paint_svg_at` | function | `gui/bui_replaced.c:151` | `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,                          doub...` |
| `paint_svg_box` | function | `gui/bui_replaced.c:178` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,                          ...` |
| `repl_ascent` | function | `gui/bui_replaced.c:108` | `double repl_ascent(const rd_block *b, double h, double font_px)` |
| `repl_avail` | function | `gui/bui_replaced.c:44` | `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...` |
| `repl_edges_x` | function | `gui/bui_replaced.c:56` | `double repl_edges_x(const repl_edges *e)` |
| `repl_edges_y` | function | `gui/bui_replaced.c:60` | `double repl_edges_y(const repl_edges *e)` |
| `repl_fx_begin` | function | `gui/bui_replaced.c:119` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,        ...` |
| `repl_fx_end` | function | `gui/bui_replaced.c:142` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)` |
| `repl_is_oof_root` | function | `gui/bui_replaced.c:38` | `int repl_is_oof_root(const rd_doc *doc, const rd_block *b)` |
| `replaced_current_color` | function | `gui/bui_replaced.c:169` | `static int replaced_current_color(const browser_window *w, const rd_block *blk)` |
| `replaced_edges` | function | `gui/bui_replaced.c:12` | `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)` |
| `SEL_FONT` | macro | `gui/bui_select.c:14` | `#define SEL_FONT` |
| `SEL_INDENT` | macro | `gui/bui_select.c:16` | `#define SEL_INDENT` |
| `SEL_MARGIN` | macro | `gui/bui_select.c:17` | `#define SEL_MARGIN` |
| `SEL_PAD` | macro | `gui/bui_select.c:15` | `#define SEL_PAD` |
| `SEL_ROW_H` | macro | `gui/bui_select.c:13` | `#define SEL_ROW_H` |
| `SEL_TYPE_MS` | macro | `gui/bui_select.c:18` | `#define SEL_TYPE_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_select.c:6` | `#define _GNU_SOURCE` |
| `anchor_of` | function | `gui/bui_select.c:65` | `static void anchor_of(browser_window *w, dom_node_id node, double *x, double *y, double *bw, doub...` |
| `box_of` | function | `gui/bui_select.c:50` | `static int box_of(const browser_window *w, const struct sel_menu *m, sm_box *b)` |
| `open_list` | function | `gui/bui_select.c:93` | `static void open_list(browser_window *w, const rd_block *b, int choice, int panel, double ax, dou...` |
| `pick` | function | `gui/bui_select.c:148` | `static void pick(browser_window *w, int row)` |
| `sel_menu` | struct | `gui/bui_select.c:20` | `` |
| `select_close` | function | `gui/bui_select.c:41` | `void select_close(browser_window *w)` |
| `select_key` | function | `gui/bui_select.c:223` | `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n)` |
| `select_motion` | function | `gui/bui_select.c:186` | `int select_motion(browser_window *w, double x, double y)` |
| `select_open` | function | `gui/bui_select.c:121` | `void select_open(browser_window *w, const rd_block *b)` |
| `select_open_focused` | function | `gui/bui_select.c:134` | `int select_open_focused(browser_window *w, xkb_keysym_t sym)` |
| `select_open_panel` | function | `gui/bui_select.c:130` | `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, doubl...` |
| `select_paint` | function | `gui/bui_select.c:248` | `void select_paint(cairo_t *cr, browser_window *w)` |
| `select_press` | function | `gui/bui_select.c:167` | `int select_press(browser_window *w, double x, double y)` |
| `select_release` | function | `gui/bui_select.c:180` | `int select_release(browser_window *w)` |
| `select_rows` | function | `gui/bui_select.c:35` | `size_t select_rows(const char *opts, sm_opt **out)` |
| `select_wheel` | function | `gui/bui_select.c:198` | `int select_wheel(browser_window *w, double delta)` |
| `show_row` | function | `gui/bui_select.c:56` | `static void show_row(browser_window *w, int row)` |
| `type_ahead` | function | `gui/bui_select.c:210` | `static void type_ahead(browser_window *w, const char *utf8, size_t n)` |
| `SET_CARET_W` | macro | `gui/bui_settings.c:17` | `#define SET_CARET_W` |
| `SET_CTL_R` | macro | `gui/bui_settings.c:15` | `#define SET_CTL_R` |
| `SET_DIM` | macro | `gui/bui_settings.c:16` | `#define SET_DIM` |
| `SET_FIELD_PAD` | macro | `gui/bui_settings.c:18` | `#define SET_FIELD_PAD` |
| `SET_NOTE_MAX` | macro | `gui/bui_settings.c:19` | `#define SET_NOTE_MAX` |
| `SET_PI` | macro | `gui/bui_settings.c:20` | `#define SET_PI` |
| `SET_RADIUS` | macro | `gui/bui_settings.c:14` | `#define SET_RADIUS` |
| `_GNU_SOURCE` | macro | `gui/bui_settings.c:8` | `#define _GNU_SOURCE` |
| `activate` | function | `gui/bui_settings.c:396` | `static void activate(browser_window *w, stp_act act, int arg)` |
| `add_typed_host` | function | `gui/bui_settings.c:304` | `static void add_typed_host(browser_window *w)` |
| `advance` | function | `gui/bui_settings.c:61` | `static double advance(cairo_t *cr, const char *s, size_t n)` |
| `bit` | function | `gui/bui_settings.c:159` | `static unsigned bit(stp_opt o, int on)` |
| `by_name` | function | `gui/bui_settings.c:102` | `static int by_name(const void *a, const void *b)` |
| `cat_icon` | function | `gui/bui_settings.c:644` | `static void cat_icon(cairo_t *cr, stp_cat c, double x, double y)` |
| `check_mark` | function | `gui/bui_settings.c:632` | `static void check_mark(cairo_t *cr, double x, double cy)` |
| `choose_engine` | function | `gui/bui_settings.c:284` | `static void choose_engine(browser_window *w, int e)` |
| `draw_label` | function | `gui/bui_settings.c:617` | `static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align)` |
| `draw_label` | function | `gui/bui_settings.c:759` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:810` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:836` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:838` | `draw_label(cr, it->sub, (stp_rect)` |
| `draw_text` | function | `gui/bui_settings.c:597` | `static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f)` |
| `edit_host` | function | `gui/bui_settings.c:255` | `static void edit_host(browser_window *w, const char *host, int add)` |
| `ensure_listed` | function | `gui/bui_settings.c:273` | `static int ensure_listed(browser_window *w, int sel, const char *host, int *added)` |
| `exts_refresh` | function | `gui/bui_settings.c:127` | `static void exts_refresh(browser_window *w)` |
| `field_number` | function | `gui/bui_settings.c:319` | `static int field_number(const tf_field *f, double *v)` |
| `field_shift` | function | `gui/bui_settings.c:490` | `static double field_shift(cairo_t *cr, const tf_field *f, double room)` |
| `forget_history` | function | `gui/bui_settings.c:217` | `static void forget_history(browser_window *w)` |
| `host_pick` | struct | `gui/bui_settings.c:93` | `` |
| `hosts_free` | function | `gui/bui_settings.c:86` | `static void hosts_free(struct settings_panel *p)` |
| `hosts_refresh` | function | `gui/bui_settings.c:105` | `static void hosts_refresh(browser_window *w)` |
| `identity_to_fields` | function | `gui/bui_settings.c:146` | `static void identity_to_fields(browser_window *w)` |
| `ink` | function | `gui/bui_settings.c:594` | `static void ink(cairo_t *cr, ui_rgb c, double a)` |
| `list_set` | function | `gui/bui_settings.c:80` | `static hb_set *list_set(const browser_window *w, stp_list l)` |
| `list_side` | function | `gui/bui_settings.c:81` | `static hb_list list_side(stp_list l)` |
| `list_window_id` | function | `gui/bui_settings.c:82` | `static int list_window_id(stp_list l)` |
| `measure` | function | `gui/bui_settings.c:72` | `static double measure(void *ctx, const char *s, size_t n, stp_font f)` |
| `open_ext_options` | function | `gui/bui_settings.c:379` | `static void open_ext_options(browser_window *w, size_t i)` |
| `paint_field` | function | `gui/bui_settings.c:697` | `static void paint_field(cairo_t *cr, browser_window *w, const stp_item *it)` |
| `paint_item` | function | `gui/bui_settings.c:733` | `static void paint_item(cairo_t *cr, browser_window *w, const stp_item *it)` |
| `panel_layout` | function | `gui/bui_settings.c:162` | `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` |
| `panel_layout_now` | function | `gui/bui_settings.c:206` | `static stp_layout *panel_layout_now(browser_window *w)` |
| `pick_host` | function | `gui/bui_settings.c:95` | `static int pick_host(void *ctx, const char *domain)` |
| `remove_ext` | function | `gui/bui_settings.c:360` | `static void remove_ext(browser_window *w, size_t i)` |
| `reveal_focus` | function | `gui/bui_settings.c:536` | `static void reveal_focus(browser_window *w)` |
| `save_identity` | function | `gui/bui_settings.c:328` | `static void save_identity(browser_window *w)` |
| `set_focus` | function | `gui/bui_settings.c:390` | `static void set_focus(struct settings_panel *p, stp_act act, int arg, int ring)` |
| `settings_exts_changed` | function | `gui/bui_settings.c:142` | `void settings_exts_changed(browser_window *w)` |
| `settings_field` | function | `gui/bui_settings.c:477` | `tf_field *settings_field(browser_window *w)` |
| `settings_field_changed` | function | `gui/bui_settings.c:482` | `void settings_field_changed(browser_window *w)` |
| `settings_focus_search` | function | `gui/bui_settings.c:549` | `void settings_focus_search(browser_window *w)` |
| `settings_free` | function | `gui/bui_settings.c:452` | `void settings_free(browser_window *w)` |
| `settings_hover` | function | `gui/bui_settings.c:524` | `int settings_hover(browser_window *w, double x, double y)` |
| `settings_key` | function | `gui/bui_settings.c:556` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)` |
| `settings_open` | function | `gui/bui_settings.c:460` | `int settings_open(browser_window *w, const char *query)` |
| `settings_page` | function | `gui/bui_settings.c:3` | `* rectangle comes from settings_page (pure);` |
| `settings_paint` | function | `gui/bui_settings.c:850` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)` |
| `settings_panel` | struct | `gui/bui_settings.c:22` | `` |
| `settings_press` | function | `gui/bui_settings.c:495` | `void settings_press(browser_window *w, double x, double y)` |
| `settings_shown` | function | `gui/bui_settings.c:450` | `int settings_shown(const browser_window *w)` |
| `toggle_ext` | function | `gui/bui_settings.c:352` | `static void toggle_ext(browser_window *w, size_t i)` |
| `toggle_option` | function | `gui/bui_settings.c:224` | `static void toggle_option(browser_window *w, stp_opt o)` |
| `use_font` | function | `gui/bui_settings.c:55` | `static void use_font(cairo_t *cr, stp_font f)` |
| `ADDONS_MAX` | macro | `gui/bui_shared.h:47` | `#define ADDONS_MAX` |
| `FLOW_ELLIPSIS` | variable | `gui/bui_shared.h:353` | `extern const char FLOW_ELLIPSIS[4];` |
| `FREEDOM_BUI_SHARED_H` | macro | `gui/bui_shared.h:7` | `#define FREEDOM_BUI_SHARED_H` |
| `UI_FADE_REACH` | macro | `gui/bui_shared.h:735` | `#define UI_FADE_REACH` |
| `aa_commit` | function | `gui/bui_shared.h:23` | `void aa_commit(browser_window *w);` |
| `action_ext` | function | `gui/bui_shared.h:869` | `size_t action_ext(const browser_window *w, int k);` |
| `add_current_host_to_list` | function | `gui/bui_shared.h:24` | `int add_current_host_to_list(browser_window *w, int sel);` |
| `addon_launch` | function | `gui/bui_shared.h:67` | `nt_token *addon_launch(browser_window *w, const char *url);` |
| `addons_arm_wait` | function | `gui/bui_shared.h:62` | `int addons_arm_wait(const browser_window *w, uint64_t now);` |
| `addons_deliver` | function | `gui/bui_shared.h:57` | `int addons_deliver(browser_window *w, fetch_job *j);` |
| `addons_enable` | function | `gui/bui_shared.h:51` | `int addons_enable(browser_window *w, const ext_entry *e, int on);` |
| `addons_escape` | function | `gui/bui_shared.h:60` | `int addons_escape(browser_window *w);` |
| `addons_free` | function | `gui/bui_shared.h:64` | `void addons_free(browser_window *w);` |
| `addons_from_page` | function | `gui/bui_shared.h:56` | `void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page);` |
| `addons_hover` | function | `gui/bui_shared.h:59` | `int addons_hover(browser_window *w, double x, double y);` |
| `addons_list` | function | `gui/bui_shared.h:50` | `size_t addons_list(browser_window *w, ext_entry *out, size_t cap);` |
| `addons_offer` | function | `gui/bui_shared.h:55` | `int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why);` |
| `addons_paint` | function | `gui/bui_shared.h:63` | `void addons_paint(cairo_t *cr, browser_window *w);` |
| `addons_press` | function | `gui/bui_shared.h:58` | `int addons_press(browser_window *w, double x, double y);` |
| `addons_removed` | enum | `gui/bui_shared.h:49` | `` |
| `addons_step` | function | `gui/bui_shared.h:61` | `int addons_step(browser_window *w, uint64_t now);` |
| `addons_store_click` | function | `gui/bui_shared.h:66` | `void addons_store_click(browser_window *w);` |
| `addons_store_state` | function | `gui/bui_shared.h:65` | `int addons_store_state(const browser_window *w);` |
| `align_inline_boxes` | function | `gui/bui_shared.h:621` | `void align_inline_boxes(rc_layout *L, double content_w);` |
| `alpha` | type_alias | `gui/bui_shared.h:736` | `typedef struct flow_fade { double alpha;` |
| `apply_auth` | function | `gui/bui_shared.h:141` | `void apply_auth(const browser_window *w, const char *url, sf_config *cfg);` |
| `apply_click_result` | function | `gui/bui_shared.h:928` | `int apply_click_result(browser_window *w, tab_page *page);` |
| `apply_history_ops` | function | `gui/bui_shared.h:841` | `void apply_history_ops(browser_window *w, const tab_page *page);` |
| `apply_operator_override` | function | `gui/bui_shared.h:152` | `void apply_operator_override(sf_config *cfg);` |
| `apply_theme` | function | `gui/bui_shared.h:12` | `void apply_theme(browser_window *w);` |
| `apply_zoom` | function | `gui/bui_shared.h:13` | `void apply_zoom(browser_window *w);` |
| `atom_edges` | function | `gui/bui_shared.h:530` | `double atom_edges(const pv_box_def *d, double cb_w);` |
| `atom_opens_line` | function | `gui/bui_shared.h:463` | `int atom_opens_line(const rd_doc *doc, size_t i);` |
| `atom_outer_width` | function | `gui/bui_shared.h:531` | `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t run_i...` |
| `balanced_wrap_width` | function | `gui/bui_shared.h:389` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b, double W);` |
| `band_common_box` | function | `gui/bui_shared.h:561` | `int band_common_box(const rd_doc *doc, size_t start, size_t end);` |
| `band_shared_box` | function | `gui/bui_shared.h:562` | `int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);` |
| `blank_gap_run` | function | `gui/bui_shared.h:513` | `int blank_gap_run(const rd_block *b);` |
| `blit_frame_box` | function | `gui/bui_shared.h:807` | `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh);` |
| `blit_image_box` | function | `gui/bui_shared.h:592` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double dw, double dh);` |
| `blit_video_frame` | function | `gui/bui_shared.h:615` | `int blit_video_frame(cairo_t *cr, browser_window *w, double x, double y, double wd, double h);` |
| `block_leaves_flow` | function | `gui/bui_shared.h:477` | `int block_leaves_flow(const rd_doc *doc, const rd_block *bk);` |
| `block_margins` | function | `gui/bui_shared.h:334` | `void block_margins(const ui_theme *th, const rd_block *b, double cb_w, double *top_px, double *bottom_px);` |
| `block_style` | function | `gui/bui_shared.h:332` | `void block_style(const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb...` |
| `block_text_style` | function | `gui/bui_shared.h:366` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b, double *size, int *bold, int...` |
| `bookmark_star_state` | function | `gui/bui_shared.h:86` | `int bookmark_star_state(const browser_window *w);` |
| `bookmark_toggle_current` | function | `gui/bui_shared.h:87` | `void bookmark_toggle_current(browser_window *w);` |
| `border_default_color` | function | `gui/bui_shared.h:632` | `int border_default_color(const ui_theme *th);` |
| `box_alpha_now` | function | `gui/bui_shared.h:737` | `double box_alpha_now(const pv_box_def *def, uint64_t elapsed_ms);` |
| `box_at_point` | function | `gui/bui_shared.h:712` | `int box_at_point(browser_window *w, double px, double py);` |
| `box_declared_content_w` | function | `gui/bui_shared.h:446` | `double box_declared_content_w(const pv_box_def *d);` |
| `box_edge_px` | function | `gui/bui_shared.h:376` | `double box_edge_px(int wpx);` |
| `box_forms_stacking_context` | function | `gui/bui_shared.h:730` | `int box_forms_stacking_context(const pv_box_def *def);` |
| `box_ink_reach` | function | `gui/bui_shared.h:626` | `double box_ink_reach(const rc_box *bx);` |
| `box_inside_item` | function | `gui/bui_shared.h:474` | `int box_inside_item(const rd_doc *doc, int bid, int cbox);` |
| `box_is_transformed` | function | `gui/bui_shared.h:648` | `int box_is_transformed(const pv_box_def *d);` |
| `box_line_visible` | function | `gui/bui_shared.h:490` | `int box_line_visible(int style);` |
| `box_min_content_w` | function | `gui/bui_shared.h:421` | `double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `box_min_width` | function | `gui/bui_shared.h:378` | `double box_min_width(const pv_box_def *d, double cb_w);` |
| `box_pad_px` | function | `gui/bui_shared.h:377` | `double box_pad_px(int px_val, int pct_pm, double cb_w);` |
| `box_path` | function | `gui/bui_shared.h:625` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `box_path4` | function | `gui/bui_shared.h:623` | `void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);` |
| `box_path_has` | function | `gui/bui_shared.h:495` | `int box_path_has(const rd_doc *doc, int block_id, int want);` |
| `box_path_of` | function | `gui/bui_shared.h:494` | `int box_path_of(const rd_doc *doc, int block_id, int *out);` |
| `box_shrink_width` | function | `gui/bui_shared.h:538` | `double box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t start...` |
| `box_transform_matrix` | function | `gui/bui_shared.h:649` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w, double box_h...` |
| `box_under` | function | `gui/bui_shared.h:472` | `int box_under(const rd_doc *doc, int child, int anc);` |
| `box_within` | function | `gui/bui_shared.h:766` | `int box_within(const rd_doc *doc, int box, int root);` |
| `break_line` | function | `gui/bui_shared.h:337` | `void break_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `bui_blur_cache_key` | variable | `gui/bui_shared.h:627` | `extern const cairo_user_data_key_t bui_mask_cache_key, bui_blur_cache_key;` |
| `bui_group_begin` | function | `gui/bui_shared.h:744` | `int bui_group_begin(cairo_t *cr, browser_window *w, int bid);` |
| `bui_group_end` | function | `gui/bui_shared.h:745` | `void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx, double ox, double oy, const...` |
| `bui_linear_grad` | function | `gui/bui_shared.h:628` | `cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h, int angle_deg, const int *cols, const int...` |
| `bui_paint_backdrop_blur` | function | `gui/bui_shared.h:731` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh);` |
| `bui_pop_group_composite` | function | `gui/bui_shared.h:747` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms, const rc_box *mbx, double mox...` |
| `build_file_origin` | function | `gui/bui_shared.h:18` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz);` |
| `build_host_filter` | function | `gui/bui_shared.h:19` | `hb_set *build_host_filter(void);` |
| `build_impersonate_optin` | function | `gui/bui_shared.h:21` | `int build_impersonate_optin(void);` |
| `build_js_filter` | function | `gui/bui_shared.h:20` | `hb_set *build_js_filter(void);` |
| `button_box_width` | function | `gui/bui_shared.h:587` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `cap_outer_w` | function | `gui/bui_shared.h:417` | `double cap_outer_w(double v, const pv_box_def *d, double edges, double margins);` |
| `caption_note` | function | `gui/bui_shared.h:300` | `void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom);` |
| `caption_place` | function | `gui/bui_shared.h:301` | `void caption_place(rc_layout *L, const rc_open_box *tbl);` |
| `child_cont_at_level` | function | `gui/bui_shared.h:465` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `chrome_view_fill` | function | `gui/bui_shared.h:958` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);` |
| `clamp_lines` | function | `gui/bui_shared.h:319` | `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right);` |
| `clear_doc` | function | `gui/bui_shared.h:134` | `void clear_doc(browser_window *w);` |
| `click_control` | function | `gui/bui_shared.h:948` | `void click_control(browser_window *w, const rd_block *ctl);` |
| `clipboard_copy` | function | `gui/bui_shared.h:1045` | `void clipboard_copy(browser_window *w);` |
| `clipboard_cut` | function | `gui/bui_shared.h:1046` | `void clipboard_cut(browser_window *w);` |
| `clipboard_from_page` | function | `gui/bui_shared.h:29` | `void clipboard_from_page(browser_window *w, const tab_page *page);` |
| `clipboard_paste` | function | `gui/bui_shared.h:1047` | `void clipboard_paste(browser_window *w);` |
| `clipboard_set` | function | `gui/bui_shared.h:28` | `void clipboard_set(browser_window *w, const char *text);` |
| `close_all_boxes` | function | `gui/bui_shared.h:491` | `void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `close_page_worker` | function | `gui/bui_shared.h:248` | `void close_page_worker(browser_window *w);` |
| `close_top_box` | function | `gui/bui_shared.h:451` | `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `collapse_into_parent` | function | `gui/bui_shared.h:471` | `int collapse_into_parent(rc_layout *L, rc_state *s, double mt);` |
| `collect_local_storage` | function | `gui/bui_shared.h:246` | `void collect_local_storage(browser_window *w, const tab_page *page);` |
| `compute_page_js` | function | `gui/bui_shared.h:240` | `int compute_page_js(const browser_window *w);` |
| `con_at` | function | `gui/bui_shared.h:967` | `const fb_entry *con_at(const browser_window *w, size_t i);` |
| `con_count` | function | `gui/bui_shared.h:966` | `size_t con_count(const browser_window *w);` |
| `con_overflow` | function | `gui/bui_shared.h:968` | `int con_overflow(const browser_window *w);` |
| `cont_bound_box` | function | `gui/bui_shared.h:408` | `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1);` |
| `cont_gap_px` | function | `gui/bui_shared.h:403` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def...` |
| `cont_in_view` | function | `gui/bui_shared.h:469` | `int cont_in_view(const rd_doc *doc, int cid);` |
| `cont_next_item` | function | `gui/bui_shared.h:449` | `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e);` |
| `container_box_of` | function | `gui/bui_shared.h:385` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid);` |
| `content_font` | function | `gui/bui_shared.h:323` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh);` |
| `content_font_ex` | function | `gui/bui_shared.h:321` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh, int local);` |
| `content_geometry` | function | `gui/bui_shared.h:280` | `void content_geometry(const browser_window *w, double *top, double *height);` |
| `content_left` | function | `gui/bui_shared.h:285` | `double content_left(const browser_window *w);` |
| `content_margin_x` | function | `gui/bui_shared.h:282` | `double content_margin_x(const browser_window *w);` |
| `content_width` | function | `gui/bui_shared.h:283` | `double content_width(const browser_window *w);` |
| `control_atom_box` | function | `gui/bui_shared.h:582` | `int control_atom_box(const rd_doc *doc, const rd_block *b);` |
| `control_atom_width` | function | `gui/bui_shared.h:584` | `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_content_width` | function | `gui/bui_shared.h:581` | `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_font` | function | `gui/bui_shared.h:586` | `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `control_on_line` | function | `gui/bui_shared.h:583` | `int control_on_line(const rc_state *s, const rd_doc *doc, size_t i, size_t end);` |
| `control_pad` | function | `gui/bui_shared.h:585` | `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py);` |
| `css_align_to_bt` | function | `gui/bui_shared.h:375` | `int css_align_to_bt(int align_kw);` |
| `cull_band` | function | `gui/bui_shared.h:726` | `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h);` |
| `cursor_at_point` | function | `gui/bui_shared.h:817` | `int cursor_at_point(browser_window *w, double px, double py);` |
| `data_device_listener` | variable | `gui/bui_shared.h:990` | `extern const struct wl_data_device_listener data_device_listener;` |
| `deco_listener` | variable | `gui/bui_shared.h:964` | `extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;` |
| `deepest_open_on_path` | function | `gui/bui_shared.h:496` | `int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);` |
| `def_declared_width` | function | `gui/bui_shared.h:402` | `double def_declared_width(const pv_box_def *d, double avail_w);` |
| `def_width_cap` | function | `gui/bui_shared.h:401` | `double def_width_cap(const pv_box_def *d, double avail_w);` |
| `defer_anchor_floor` | function | `gui/bui_shared.h:509` | `void defer_anchor_floor(rc_defer *d, const rc_layout *L, const rc_state *s, const rd_doc *doc, int shared);` |
| `defer_flush` | function | `gui/bui_shared.h:510` | `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `defer_key_block` | function | `gui/bui_shared.h:502` | `int defer_key_block(const rd_block *bk);` |
| `defer_root_of` | function | `gui/bui_shared.h:574` | `int defer_root_of(const rc_layout *L, int bid);` |
| `defer_split` | function | `gui/bui_shared.h:503` | `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end, const int *outer, int nouter);` |
| `defer_wants` | function | `gui/bui_shared.h:575` | `int defer_wants(const rc_layout *L, int bid, int only_root);` |
| `deliver_fetch_result` | function | `gui/bui_shared.h:946` | `void deliver_fetch_result(browser_window *w, fetch_job *j);` |
| `dir` | type_alias | `gui/bui_shared.h:48` | `typedef struct ext_entry { char dir[PATH_MAX];` |
| `dispatch_click` | function | `gui/bui_shared.h:935` | `void dispatch_click(browser_window *w, double px, double py, int submit_node);` |
| `dispatch_js_event` | function | `gui/bui_shared.h:992` | `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...` |
| `dispatch_key` | function | `gui/bui_shared.h:132` | `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *text);` |
| `dispatch_mouse_event` | function | `gui/bui_shared.h:995` | `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...` |
| `do_load` | function | `gui/bui_shared.h:266` | `void do_load(browser_window *w, const char *url);` |
| `do_load_as` | function | `gui/bui_shared.h:942` | `void do_load_as(browser_window *w, const char *url, nav_cause why);` |
| `do_submit_post` | function | `gui/bui_shared.h:940` | `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...` |
| `doc_hit` | struct | `gui/bui_shared.h:902` | `` |
| `doc_hit_at` | function | `gui/bui_shared.h:917` | `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double...` |
| `doc_pane` | type_alias | `gui/bui_shared.h:901` | `typedef struct doc_pane doc_pane;` |
| `drain_fetch_results` | function | `gui/bui_shared.h:947` | `void drain_fetch_results(browser_window *w);` |
| `draw_input_row` | function | `gui/bui_shared.h:589` | `void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b, double left, double content_w, double ry...` |
| `draw_scrollbar` | function | `gui/bui_shared.h:289` | `void draw_scrollbar(cairo_t *cr, const browser_window *w);` |
| `draw_slice` | function | `gui/bui_shared.h:328` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n);` |
| `drop_repl_worker` | function | `gui/bui_shared.h:249` | `void drop_repl_worker(browser_window *w);` |
| `drop_rows_past` | function | `gui/bui_shared.h:318` | `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom);` |
| `emit_replaced_row` | function | `gui/bui_shared.h:363` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `empty_atom_continues_line` | function | `gui/bui_shared.h:450` | `int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `empty_atom_outer_w` | function | `gui/bui_shared.h:386` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk);` |
| `ensure_buffer` | function | `gui/bui_shared.h:15` | `int ensure_buffer(browser_window *w);` |
| `export_pdf` | function | `gui/bui_shared.h:796` | `void export_pdf(browser_window *w);` |
| `export_png` | function | `gui/bui_shared.h:809` | `void export_png(browser_window *w);` |
| `ext_action_clicked` | function | `gui/bui_shared.h:861` | `void ext_action_clicked(browser_window *w, size_t ext);` |
| `ext_action_count` | function | `gui/bui_shared.h:865` | `int ext_action_count(const browser_window *w);` |
| `ext_action_fill` | function | `gui/bui_shared.h:871` | `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v);` |
| `ext_action_name` | function | `gui/bui_shared.h:868` | `const char *ext_action_name(const browser_window *w, int k);` |
| `ext_action_tip` | function | `gui/bui_shared.h:873` | `int ext_action_tip(browser_window *w, lp_preview *p);` |
| `ext_bg_start` | function | `gui/bui_shared.h:850` | `void ext_bg_start(browser_window *w);` |
| `ext_bg_stop` | function | `gui/bui_shared.h:851` | `void ext_bg_stop(browser_window *w);` |
| `ext_entry` | struct | `gui/bui_shared.h:48` | `` |
| `ext_from_bg` | function | `gui/bui_shared.h:859` | `void ext_from_bg(browser_window *w);` |
| `ext_gate_set` | function | `gui/bui_shared.h:188` | `void ext_gate_set(xh_group *g);` |
| `ext_grant_active` | function | `gui/bui_shared.h:867` | `void ext_grant_active(browser_window *w, size_t ext);` |
| `ext_hdr_ask` | struct | `gui/bui_shared.h:194` | `` |
| `ext_hop` | function | `gui/bui_shared.h:214` | `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers);` |
| `ext_icon_land` | function | `gui/bui_shared.h:875` | `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf);` |
| `ext_icons_free` | function | `gui/bui_shared.h:876` | `void ext_icons_free(browser_window *w);` |
| `ext_inject_drop` | function | `gui/bui_shared.h:924` | `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);` |
| `ext_inject_lost` | function | `gui/bui_shared.h:925` | `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);` |
| `ext_menu_clicked` | function | `gui/bui_shared.h:1053` | `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);` |
| `ext_page_index` | function | `gui/bui_shared.h:927` | `size_t ext_page_index(const browser_window *w, const char *url);` |
| `ext_panel_action` | function | `gui/bui_shared.h:877` | `int ext_panel_action(const browser_window *w);` |
| `ext_panel_async` | function | `gui/bui_shared.h:888` | `void ext_panel_async(browser_window *w);` |
| `ext_panel_close` | function | `gui/bui_shared.h:879` | `void ext_panel_close(browser_window *w);` |
| `ext_panel_cursor` | function | `gui/bui_shared.h:895` | `int ext_panel_cursor(const browser_window *w);` |
| `ext_panel_deliver` | function | `gui/bui_shared.h:886` | `int ext_panel_deliver(browser_window *w, fetch_job *j);` |
| `ext_panel_editing` | function | `gui/bui_shared.h:894` | `int ext_panel_editing(const browser_window *w);` |
| `ext_panel_event` | function | `gui/bui_shared.h:881` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);` |
| `ext_panel_fd` | function | `gui/bui_shared.h:887` | `int ext_panel_fd(const browser_window *w);` |
| `ext_panel_key` | function | `gui/bui_shared.h:893` | `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);` |
| `ext_panel_motion` | function | `gui/bui_shared.h:891` | `int ext_panel_motion(browser_window *w, double px, double py);` |
| `ext_panel_open` | function | `gui/bui_shared.h:878` | `void ext_panel_open(browser_window *w, int action);` |
| `ext_panel_owns` | function | `gui/bui_shared.h:880` | `int ext_panel_owns(const browser_window *w, uint32_t uid);` |
| `ext_panel_paint` | function | `gui/bui_shared.h:885` | `void ext_panel_paint(cairo_t *cr, browser_window *w);` |
| `ext_panel_press` | function | `gui/bui_shared.h:884` | `int ext_panel_press(browser_window *w, double px, double py);` |
| `ext_panel_release` | function | `gui/bui_shared.h:890` | `int ext_panel_release(browser_window *w, double px, double py);` |
| `ext_panel_select` | function | `gui/bui_shared.h:1025` | `void ext_panel_select(browser_window *w, dom_node_id node, int option);` |
| `ext_panel_step` | function | `gui/bui_shared.h:883` | `void ext_panel_step(browser_window *w);` |
| `ext_panel_timeout` | function | `gui/bui_shared.h:882` | `int ext_panel_timeout(const browser_window *w, uint64_t now);` |
| `ext_panel_uid` | function | `gui/bui_shared.h:862` | `uint32_t ext_panel_uid(const browser_window *w, size_t ext);` |
| `ext_panel_wheel` | function | `gui/bui_shared.h:892` | `int ext_panel_wheel(browser_window *w, double px, double py, double delta);` |
| `ext_reload` | function | `gui/bui_shared.h:853` | `int ext_reload(browser_window *w);` |
| `ext_req` | struct | `gui/bui_shared.h:180` | `` |
| `ext_request_done` | function | `gui/bui_shared.h:192` | `void ext_request_done(ext_req *q, int status);` |
| `ext_request_file` | function | `gui/bui_shared.h:221` | `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const char **mime);` |
| `ext_request_headers` | function | `gui/bui_shared.h:211` | `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);` |
| `ext_route_page` | function | `gui/bui_shared.h:857` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int...` |
| `ext_storage_flush` | function | `gui/bui_shared.h:856` | `int ext_storage_flush(browser_window *w, uint64_t now, int force);` |
| `ext_tabs_sync` | function | `gui/bui_shared.h:860` | `void ext_tabs_sync(browser_window *w);` |
| `ext_window_gone` | function | `gui/bui_shared.h:923` | `void ext_window_gone(browser_window *w, uint32_t uid);` |
| `fb_buffer_listener` | variable | `gui/bui_shared.h:14` | `extern const struct wl_buffer_listener fb_buffer_listener;` |
| `fetch_job_free` | function | `gui/bui_shared.h:225` | `void fetch_job_free(fetch_job *j);` |
| `fetch_launch` | function | `gui/bui_shared.h:227` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg, int allowlisted, int is_post, const void...` |
| `field_chars_width` | function | `gui/bui_shared.h:578` | `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `field_cut` | function | `gui/bui_shared.h:125` | `void field_cut(browser_window *w);` |
| `field_focus` | function | `gui/bui_shared.h:1044` | `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);` |
| `field_focused` | function | `gui/bui_shared.h:121` | `ui_input_state *field_focused(const browser_window *w);` |
| `field_key` | function | `gui/bui_shared.h:127` | `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `field_motion` | function | `gui/bui_shared.h:129` | `int field_motion(browser_window *w, double x, double y);` |
| `field_paint` | function | `gui/bui_shared.h:122` | `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face, field_box f);` |
| `field_paste` | function | `gui/bui_shared.h:123` | `int field_paste(browser_window *w, const char *text, size_t len);` |
| `field_press` | function | `gui/bui_shared.h:128` | `void field_press(browser_window *w, double x, double y, int shift);` |
| `field_release` | function | `gui/bui_shared.h:130` | `void field_release(browser_window *w);` |
| `field_select_all` | function | `gui/bui_shared.h:126` | `void field_select_all(browser_window *w);` |
| `field_selected` | function | `gui/bui_shared.h:124` | `char *field_selected(const browser_window *w);` |
| `field_state_free` | function | `gui/bui_shared.h:119` | `void field_state_free(ui_input_state *st);` |
| `field_states_free` | function | `gui/bui_shared.h:120` | `void field_states_free(ui_input_state *st, size_t n);` |
| `field_text_height` | function | `gui/bui_shared.h:579` | `double field_text_height(const rd_block *b, double line_h);` |
| `field_wheel` | function | `gui/bui_shared.h:131` | `int field_wheel(browser_window *w, double x, double y, double dy);` |
| `fill_canvas_slot` | function | `gui/bui_shared.h:233` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot);` |
| `fill_frame_slot` | function | `gui/bui_shared.h:801` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx);` |
| `find_bg_image` | function | `gui/bui_shared.h:97` | `const ui_bg_image *find_bg_image(const browser_window *w, const char *url);` |
| `find_image` | function | `gui/bui_shared.h:95` | `const ui_image *find_image(const browser_window *w, const char *href);` |
| `find_input_state` | function | `gui/bui_shared.h:114` | `ui_input_state *find_input_state(browser_window *w, const rd_block *blk);` |
| `fip_clear_hits` | function | `gui/bui_shared.h:638` | `void fip_clear_hits(browser_window *w);` |
| `fip_click` | function | `gui/bui_shared.h:1003` | `int fip_click(browser_window *w, double x, double y);` |
| `fip_close_bar` | function | `gui/bui_shared.h:1002` | `void fip_close_bar(browser_window *w);` |
| `fip_open_bar` | function | `gui/bui_shared.h:1001` | `void fip_open_bar(browser_window *w);` |
| `fip_reveal` | function | `gui/bui_shared.h:640` | `void fip_reveal(browser_window *w, double content_h);` |
| `fip_sync` | function | `gui/bui_shared.h:639` | `void fip_sync(browser_window *w, const rc_layout *L);` |
| `fit_container` | function | `gui/bui_shared.h:460` | `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth);` |
| `flex_container_of` | function | `gui/bui_shared.h:556` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box);` |
| `flex_item_basis` | function | `gui/bui_shared.h:413` | `double flex_item_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `flex_item_min_main` | function | `gui/bui_shared.h:442` | `double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `float_content_w` | function | `gui/bui_shared.h:507` | `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);` |
| `float_declared_w` | function | `gui/bui_shared.h:506` | `double float_declared_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);` |
| `float_founder_box` | function | `gui/bui_shared.h:500` | `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key);` |
| `float_founder_edges` | function | `gui/bui_shared.h:505` | `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w);` |
| `float_gap_end` | function | `gui/bui_shared.h:515` | `size_t float_gap_end(const rd_doc *doc, size_t k);` |
| `float_group_pref_w` | function | `gui/bui_shared.h:504` | `double float_group_pref_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t g0...` |
| `float_in_pulled_column` | function | `gui/bui_shared.h:497` | `int float_in_pulled_column(const rd_block *bk, int founder_key);` |
| `float_item_stop` | function | `gui/bui_shared.h:498` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop);` |
| `flow_emit_frag` | function | `gui/bui_shared.h:342` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *text, size_t len, double width...` |
| `flow_fade` | struct | `gui/bui_shared.h:736` | `` |
| `flow_group_close` | function | `gui/bui_shared.h:741` | `void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f);` |
| `flow_group_open` | function | `gui/bui_shared.h:738` | `int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f);` |
| `flow_group_open_self` | function | `gui/bui_shared.h:739` | `int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f);` |
| `flow_matrix` | function | `gui/bui_shared.h:720` | `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...` |
| `flow_nested_block` | function | `gui/bui_shared.h:372` | `void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_root_open` | function | `gui/bui_shared.h:740` | `int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f);` |
| `flow_row_close` | function | `gui/bui_shared.h:743` | `void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f);` |
| `flow_row_open` | function | `gui/bui_shared.h:742` | `int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, flow_fade *f);` |
| `flow_smallcaps_word` | function | `gui/bui_shared.h:347` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *w, size_t...` |
| `flow_span_shown` | function | `gui/bui_shared.h:727` | `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin...` |
| `flow_text_block` | function | `gui/bui_shared.h:369` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `flow_unproject` | function | `gui/bui_shared.h:722` | `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double...` |
| `flush_line` | function | `gui/bui_shared.h:339` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `focus_follow_page` | function | `gui/bui_shared.h:929` | `void focus_follow_page(browser_window *w, dom_node_id node);` |
| `fonts_drop` | function | `gui/bui_shared.h:253` | `void fonts_drop(pgl_fonts *f);` |
| `fonts_sync` | function | `gui/bui_shared.h:254` | `void fonts_sync(browser_window *w);` |
| `frag_hold_check` | function | `gui/bui_shared.h:831` | `void frag_hold_check(browser_window *w);` |
| `frag_matrix` | function | `gui/bui_shared.h:724` | `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double...` |
| `frag_styled` | function | `gui/bui_shared.h:329` | `int frag_styled(const rc_frag *f);` |
| `frame_capture_move` | function | `gui/bui_shared.h:824` | `int frame_capture_move(browser_window *w, double px, double py);` |
| `frame_capture_release` | function | `gui/bui_shared.h:826` | `int frame_capture_release(browser_window *w, double px, double py);` |
| `frame_hover` | function | `gui/bui_shared.h:825` | `void frame_hover(browser_window *w, double px, double py);` |
| `frame_press` | function | `gui/bui_shared.h:823` | `int frame_press(browser_window *w, double px, double py);` |
| `frame_view_size` | function | `gui/bui_shared.h:806` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);` |
| `frames_after_input` | function | `gui/bui_shared.h:822` | `void frames_after_input(browser_window *w);` |
| `frames_drain` | function | `gui/bui_shared.h:839` | `void frames_drain(browser_window *w);` |
| `free_bg_images` | function | `gui/bui_shared.h:96` | `void free_bg_images(browser_window *w);` |
| `free_images` | function | `gui/bui_shared.h:94` | `void free_images(browser_window *w);` |
| `freebug_copy_console` | function | `gui/bui_shared.h:991` | `void freebug_copy_console(browser_window *w);` |
| `freebug_destroy` | function | `gui/bui_shared.h:972` | `void freebug_destroy(browser_window *w);` |
| `freebug_handle_key` | function | `gui/bui_shared.h:976` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);` |
| `freebug_is_open` | function | `gui/bui_shared.h:974` | `int freebug_is_open(const browser_window *w);` |

Next: [SYMBOLS_p5.md](SYMBOLS_p5.md)
