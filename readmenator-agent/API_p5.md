# API (page 5 of 28)
Previous: [API_p4.md](API_p4.md)

## gui/bui_paint.c
Depends on: `gui/bui_shared.h`
- `row_align_offset` (function) `gui/bui_paint.c:17` `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` -- Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and...
- `atom_hosts_offset` (function) `gui/bui_paint.c:24` `static double atom_hosts_offset(const rc_layout *L, int row, double content_w)` -- Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and...
- `align_inline_boxes` (function) `gui/bui_paint.c:36` `void align_inline_boxes(rc_layout *L, double content_w)`
- `upstream` (function) `gui/bui_paint.c:78` `* upstream (see spec/css.md). */
void box_path4(cairo_t *cr, double x, double y, double w, double...`
- `box_path` (function) `gui/bui_paint.c:108` `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` -- One radius for all four corners: the shape every non-border-radius caller * (shadow blur, backdrop clip) still wants.
- `box_shadow_layers` (function) `gui/bui_paint.c:121` `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` -- The box-shadow layers of a box as {dx, dy, blur, spread, color, inset} rows, first on * top; returns how many (0 =...
- `cr_mask_cache` (function) `gui/bui_paint.c:145` `static mkc_cache *cr_mask_cache(cairo_t *cr)`
- `shadow_mask_surface` (function) `gui/bui_paint.c:183` `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` -- The blurred mask for k as an A8 surface the caller masks with and destroys: from the window's cache when it holds k...
- `paint_box_shadow_layer` (function) `gui/bui_paint.c:223` `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
- `rect` (function) `gui/bui_paint.c:287` `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
- `text` (function) `gui/bui_paint.c:291` `* fill and gradient text (2026-07-19). */
cairo_pattern_t *bui_linear_grad(double x, double y, do...`
- `grad_stop` (function) `gui/bui_paint.c:318` `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` -- Stop k of a gradient (spec/css.md, stop alpha): its colour and opacity.
- `bui_grad_color_at` (function) `gui/bui_paint.c:333` `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...` -- Interpolated gradient color at fraction t (0..1) of the stop run.
- `spaced` (function) `gui/bui_paint.c:364` `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
- `paint_bg_layer` (function) `gui/bui_paint.c:397` `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...` -- Paints one background-image layer into the box rect (x,y,w,h) with `radius_c` corners.
- `paint_gradient_fill` (function) `gui/bui_paint.c:443` `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...` -- Fills (x,y,w,h) with the box's gradient (conic, radial or linear), clipped to the rounded * path.
- `paint_gradient_tiled` (function) `gui/bui_paint.c:490` `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...` -- A gradient with an explicit px background-size repeats as a tile (`radial-gradient(circle, #8a8a934d .8px, #0000...
- `snap_to_device` (function) `gui/bui_paint.c:519` `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)` -- Moves a rectangle's edges to whole device pixels, as Firefox does at paint time: a 1px border on a * fractional edge...
- `paint_box_decoration` (function) `gui/bui_paint.c:531` `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                  ...`
- `layer` (function) `gui/bui_paint.c:599` `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...`
- `cairo_set_dash` (function) `gui/bui_paint.c:635` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_paint.c:638` `cairo_set_dash(cr, (double[])`
- `paint_deco_line` (function) `gui/bui_paint.c:674` `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...` -- Paints one text-decoration line at a given y.
- `cairo_set_dash` (function) `gui/bui_paint.c:708` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_paint.c:710` `cairo_set_dash(cr, (double[])`
- `paint_inline_replaced` (function) `gui/bui_paint.c:720` `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...` -- if (style == CSS_TDS_DASHED) { double on = 4.0 * thick, off = 2.0 * thick; cairo_set_dash(cr, (double[]){ on, off }...
- `exactly` (function) `gui/bui_paint.c:731` `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
- `fip_lower` (function) `gui/bui_paint.c:763` `static size_t fip_lower(const browser_window *w, uintptr_t addr)` -- Row painting modes: the block-level BAND (a banner or the row's background) and the row's CONTENT.
- `fip_paint_frag` (function) `gui/bui_paint.c:774` `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...` -- Highlights the parts of fragment f that are matches, behind its glyphs.
- `fip_clear_hits` (function) `gui/bui_paint.c:795` `void fip_clear_hits(browser_window *w)`
- `fip_hit_cmp` (function) `gui/bui_paint.c:806` `static int fip_hit_cmp(const void *a, const void *b)`
- `fip_collect` (function) `gui/bui_paint.c:812` `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...` -- w->fip_hits = NULL; w->fip_y = NULL; w->fip_nhit = 0; w->fip_total = 0; w->fip_cur = -1; w->fip_trunc = 0; } static...
- `fip_sync` (function) `gui/bui_paint.c:834` `void fip_sync(browser_window *w, const rc_layout *L)` -- Recomputes the matches against layout L when the query, the layout or the document * changed.
- `fip_reveal` (function) `gui/bui_paint.c:884` `void fip_reveal(browser_window *w, double content_h)` -- } qsort(w->fip_hits, ns, sizeof *w->fip_hits, fip_hit_cmp); for (size_t i = 0; i < nm; ++i) w->fip_y[i] =...
- `paint_content_row` (function) `gui/bui_paint.c:894` `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                      ...`
- `paint_content_row_ex` (function) `gui/bui_paint.c:900` `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                   ...`
- `bg` (function) `gui/bui_paint.c:957` `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
- `ov_box_clips` (function) `gui/bui_paint.c:1124` `int ov_box_clips(const pv_box_def *d)` -- Returns nonzero if a box clips content on either axis (single predicate with * the layout path's close_top_box...

## gui/bui_pane.c
Depends on: `gui/bui_shared.h`
- `pane_new` (function) `gui/bui_pane.c:22` `doc_pane *pane_new(int view_w, int view_h)`
- `drop_layout` (function) `gui/bui_pane.c:37` `static void drop_layout(doc_pane *p)`
- `pane_free` (function) `gui/bui_pane.c:44` `void pane_free(doc_pane *p)`
- `pane_set_fonts` (function) `gui/bui_pane.c:55` `void pane_set_fonts(doc_pane *p, pgl_fonts *f)`
- `pane_ready` (function) `gui/bui_pane.c:64` `int pane_ready(const doc_pane *p)`
- `lay_out` (function) `gui/bui_pane.c:66` `static void lay_out(doc_pane *p)`
- `follow_focus` (function) `gui/bui_pane.c:87` `static void follow_focus(doc_pane *p, dom_node_id focus, size_t tail)` -- The control of the focused element; its caret keeps its distance to the end of the text, which is * what typing and...
- `focused_field` (function) `gui/bui_pane.c:100` `static tf_field *focused_field(doc_pane *p)`
- `pane_set` (function) `gui/bui_pane.c:105` `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void ...`
- `pane_focus` (function) `gui/bui_pane.c:126` `void pane_focus(doc_pane *p, dom_node_id focus)`
- `pane_focused` (function) `gui/bui_pane.c:127` `dom_node_id pane_focused(const doc_pane *p)`
- `pane_caret` (function) `gui/bui_pane.c:129` `void pane_caret(doc_pane *p, int delta, int edge)`
- `pane_height` (function) `gui/bui_pane.c:137` `int pane_height(const doc_pane *p)`
- `paint_thumb` (function) `gui/bui_pane.c:143` `static void paint_thumb(cairo_t *cr, const doc_pane *p)` -- void pane_caret(doc_pane *p, int delta, int edge) { tf_field *f = focused_field(p); if (f == NULL) return; if (edge...
- `pane_paint` (function) `gui/bui_pane.c:151` `cairo_surface_t *pane_paint(doc_pane *p)`
- `pane_hit` (function) `gui/bui_pane.c:168` `void pane_hit(doc_pane *p, double x, double y, doc_hit *out)`
- `pane_select` (function) `gui/bui_pane.c:180` `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw...`
- `pane_wheel` (function) `gui/bui_pane.c:195` `int pane_wheel(doc_pane *p, double x, double y, double delta)`
- `pane_geometry` (function) `gui/bui_pane.c:212` `void pane_geometry(const doc_pane *p, jg_table *g)`

## gui/bui_picker.c
Depends on: `gui/bui_shared.h`
- `layout_of` (function) `gui/bui_picker.c:42` `static int layout_of(const browser_window *w, fpk_layout *l)`
- `drop_entries` (function) `gui/bui_picker.c:47` `static void drop_entries(struct picker_ui *p)`
- `by_order` (function) `gui/bui_picker.c:58` `static int by_order(const void *a, const void *b)`
- `go` (function) `gui/bui_picker.c:61` `static int go(browser_window *w, const char *dir)` -- static void drop_entries(struct picker_ui *p) { for (size_t i = 0; i < p->n; ++i) free((void...
- `add_place` (function) `gui/bui_picker.c:100` `static void add_place(struct picker_ui *p, const char *label, const char *path)`
- `find_places` (function) `gui/bui_picker.c:111` `static void find_places(struct picker_ui *p)` -- return 0; } static void add_place(struct picker_ui *p, const char *label, const char *path) { struct stat st; if...
- `free_picker` (function) `gui/bui_picker.c:140` `static void free_picker(browser_window *w)`
- `picker_free` (function) `gui/bui_picker.c:148` `void picker_free(browser_window *w)`
- `picker_shown` (function) `gui/bui_picker.c:150` `int picker_shown(const browser_window *w)`
- `finish` (function) `gui/bui_picker.c:153` `static void finish(browser_window *w, char **paths, size_t n)` -- static void free_picker(browser_window *w) { struct picker_ui *p = w->picker; w->picker = NULL; if (p == NULL)...
- `picker_cancel` (function) `gui/bui_picker.c:166` `void picker_cancel(browser_window *w)`
- `picker_open` (function) `gui/bui_picker.c:168` `void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int mu...`
- `accept_selection` (function) `gui/bui_picker.c:192` `static void accept_selection(browser_window *w)`
- `go_up` (function) `gui/bui_picker.c:212` `static void go_up(browser_window *w)`
- `take` (function) `gui/bui_picker.c:225` `static void take(browser_window *w, long row, int ctrl, int shift)` -- static void go_up(browser_window *w) { char up[PATH_MAX], from[PATH_MAX]; struct picker_ui *p = w->picker...
- `picker_press` (function) `gui/bui_picker.c:243` `int picker_press(browser_window *w, double x, double y, int ctrl, int shift)`
- `picker_hover` (function) `gui/bui_picker.c:277` `int picker_hover(browser_window *w, double x, double y)`
- `picker_wheel` (function) `gui/bui_picker.c:295` `int picker_wheel(browser_window *w, double delta)`
- `picker_key` (function) `gui/bui_picker.c:307` `int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)`
- `ink` (function) `gui/bui_picker.c:346` `static void ink(cairo_t *cr, const ui_theme *th, double a)`
- `put` (function) `gui/bui_picker.c:351` `static void put(cairo_t *cr, chl_rect r, const char *s, int at_start)` -- } break; } redraw(w); return 1; } /* --- painting --- static void ink(cairo_t *cr, const ui_theme *th, double a) {...
- `icon` (function) `gui/bui_picker.c:376` `static void icon(cairo_t *cr, const ui_theme *th, double x, double cy, int dir)`
- `push_button` (function) `gui/bui_picker.c:398` `static void push_button(cairo_t *cr, const ui_theme *th, chl_rect r, const char *s, int primary, ...`
- `put` (function) `gui/bui_picker.c:408` `put(cr, (chl_rect)`
- `paint_rows` (function) `gui/bui_picker.c:411` `static void paint_rows(cairo_t *cr, const ui_theme *th, const struct picker_ui *p, const fpk_layo...`
- `put` (function) `gui/bui_picker.c:427` `put(cr, (chl_rect)`
- `put` (function) `gui/bui_picker.c:432` `put(cr, (chl_rect)`
- `picker_paint` (function) `gui/bui_picker.c:449` `void picker_paint(cairo_t *cr, browser_window *w)`
- `put` (function) `gui/bui_picker.c:485` `put(cr, (chl_rect)`
- `put` (function) `gui/bui_picker.c:494` `put(cr, (chl_rect)`
- `put` (function) `gui/bui_picker.c:518` `put(cr, (chl_rect)`
- `open_picked` (function) `gui/bui_picker.c:530` `static void open_picked(browser_window *w, const picker_for *who, char **paths, size_t n)`
- `open_file_dialog` (function) `gui/bui_picker.c:541` `void open_file_dialog(browser_window *w)`

## gui/bui_popup.c
Depends on: `gui/bui_shared.h`
- `action_ext` (function) `gui/bui_popup.c:39` `size_t action_ext(const browser_window *w, int k)` -- int              pw;       /* panel width: the painted content's, clamped int              x0;       /* blank...
- `ext_action_count` (function) `gui/bui_popup.c:49` `int ext_action_count(const browser_window *w)`
- `ext_action_name` (function) `gui/bui_popup.c:55` `const char *ext_action_name(const browser_window *w, int k)`
- `ext_panel_action` (function) `gui/bui_popup.c:60` `int ext_panel_action(const browser_window *w)`
- `panel_rect` (function) `gui/bui_popup.c:65` `static void panel_rect(const browser_window *w, const struct ext_panel *p,
                      ...` -- while (c < (int)CHL_MAX_ACTIONS && action_ext(w, c) != (size_t)-1) ++c; return c; } const char...
- `panel_tab` (function) `gui/bui_popup.c:110` `static tab *panel_tab(const struct ext_panel *p)`
- `panel_repaint` (function) `gui/bui_popup.c:112` `static void panel_repaint(browser_window *w, struct ext_panel *p)`
- `panel_navigate` (function) `gui/bui_popup.c:125` `static void panel_navigate(browser_window *w, struct ext_panel *p, const char *to)` -- static void panel_repaint(browser_window *w, struct ext_panel *p) { if (p->surf != NULL)...
- `panel_apply` (function) `gui/bui_popup.c:139` `static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg)` -- static void panel_navigate(browser_window *w, struct ext_panel *p, const char *to) { char id[256], path[1024]; const...
- `panel_unload` (function) `gui/bui_popup.c:177` `static void panel_unload(struct ext_panel *p)` -- memset(&an, 0, sizeof an); memset(&next, 0, sizeof next); memcpy(p->url, pg->nav_url, strlen(pg->nav_url) + 1); if...
- `ext_panel_close` (function) `gui/bui_popup.c:195` `void ext_panel_close(browser_window *w)`
- `panel_load` (function) `gui/bui_popup.c:207` `static int panel_load(browser_window *w, struct ext_panel *p)` -- } void ext_panel_close(browser_window *w) { select_close(w); struct ext_panel *p = w->xpanel; if (p == NULL) return...
- `ext_panel_open` (function) `gui/bui_popup.c:217` `void ext_panel_open(browser_window *w, int action)`
- `ext_panel_deliver` (function) `gui/bui_popup.c:250` `int ext_panel_deliver(browser_window *w, fetch_job *j)` -- if (p->uid == 0) p->uid = ++w->next_tab_uid; int r = snprintf(p->url, sizeof p->url, "moz-extension://%s/%s", id...
- `ext_panel_uid` (function) `gui/bui_popup.c:272` `uint32_t ext_panel_uid(const browser_window *w, size_t ext)`
- `ext_panel_owns` (function) `gui/bui_popup.c:276` `int ext_panel_owns(const browser_window *w, uint32_t uid)`
- `panel_pump` (function) `gui/bui_popup.c:281` `static void panel_pump(struct ext_panel *p)` -- tab_page_free(&pg); if (w->xpanel == p) panel_pump(p); return 1; } uint32_t ext_panel_uid(const browser_window *w...
- `panel_post` (function) `gui/bui_popup.c:308` `static void panel_post(struct ext_panel *p, iq_item *it)`
- `ext_panel_select` (function) `gui/bui_popup.c:313` `void ext_panel_select(browser_window *w, dom_node_id node, int option)`
- `ext_panel_event` (function) `gui/bui_popup.c:322` `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)`
- `ext_panel_fd` (function) `gui/bui_popup.c:336` `int ext_panel_fd(const browser_window *w)`
- `panel_follow` (function) `gui/bui_popup.c:342` `static void panel_follow(browser_window *w, struct ext_panel *p, const char *href)` -- it.msg_kind = kind; if ((it.value = (char *)malloc(len + 1)) == NULL) return; if (len != 0) memcpy(it.value, data...
- `ext_panel_async` (function) `gui/bui_popup.c:348` `void ext_panel_async(browser_window *w)`
- `ext_panel_timeout` (function) `gui/bui_popup.c:377` `int ext_panel_timeout(const browser_window *w, uint64_t now)`
- `ext_panel_step` (function) `gui/bui_popup.c:383` `void ext_panel_step(browser_window *w)`
- `panel_at` (function) `gui/bui_popup.c:388` `static int panel_at(const browser_window *w, const struct ext_panel *p, double px, double py, dou...` -- if (w->xpanel == p) panel_pump(p); } int ext_panel_timeout(const browser_window *w, uint64_t now) { const struct...
- `post_mouse` (function) `gui/bui_popup.c:396` `static void post_mouse(struct ext_panel *p, dom_node_id node, const char *types, double lx, doubl...`
- `ext_panel_press` (function) `gui/bui_popup.c:407` `int ext_panel_press(browser_window *w, double px, double py)`
- `ext_panel_release` (function) `gui/bui_popup.c:434` `int ext_panel_release(browser_window *w, double px, double py)`
- `ext_panel_motion` (function) `gui/bui_popup.c:455` `int ext_panel_motion(browser_window *w, double px, double py)`
- `ext_panel_cursor` (function) `gui/bui_popup.c:476` `int ext_panel_cursor(const browser_window *w)`
- `ext_panel_wheel` (function) `gui/bui_popup.c:480` `int ext_panel_wheel(browser_window *w, double px, double py, double delta)`
- `ext_panel_key` (function) `gui/bui_popup.c:494` `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text)`
- `ext_panel_editing` (function) `gui/bui_popup.c:519` `int ext_panel_editing(const browser_window *w)`
- `ext_panel_paint` (function) `gui/bui_popup.c:523` `void ext_panel_paint(cairo_t *cr, browser_window *w)`

## gui/bui_replaced.c
Depends on: `gui/bui_shared.h`
- `replaced_edges` (function) `gui/bui_replaced.c:12` `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
- `repl_is_oof_root` (function) `gui/bui_replaced.c:38` `int repl_is_oof_root(const rd_doc *doc, const rd_block *b)` -- Whether b is the root of the out-of-flow subtree doc lays out: the column it is given already is its * percentage of...
- `repl_avail` (function) `gui/bui_replaced.c:44` `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...`
- `repl_edges_x` (function) `gui/bui_replaced.c:56` `double repl_edges_x(const repl_edges *e)`
- `repl_edges_y` (function) `gui/bui_replaced.c:60` `double repl_edges_y(const repl_edges *e)`
- `repl_ascent` (function) `gui/bui_replaced.c:119` `double repl_ascent(const rd_block *b, double h, double font_px)` -- The part of an inline picture h px tall (margin box) above the baseline: all of it, unless its vertical-align says...
- `repl_fx_begin` (function) `gui/bui_replaced.c:130` `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
       ...` -- Opens the group a replaced element composes in; repl_fx_end closes it.
- `repl_fx_end` (function) `gui/bui_replaced.c:152` `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)`
- `paint_svg_at` (function) `gui/bui_replaced.c:161` `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...` -- Draws one SVG block into an arbitrary rect.
- `replaced_current_color` (function) `gui/bui_replaced.c:179` `static int replaced_current_color(const browser_window *w, const rd_block *blk)` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...
- `paint_svg_box` (function) `gui/bui_replaced.c:188` `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                         ...` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...

## gui/bui_select.c
Depends on: `gui/bui_shared.h`
- `select_rows` (function) `gui/bui_select.c:35` `size_t select_rows(const char *opts, sm_opt **out)`
- `select_close` (function) `gui/bui_select.c:41` `void select_close(browser_window *w)`
- `box_of` (function) `gui/bui_select.c:50` `static int box_of(const browser_window *w, const struct sel_menu *m, sm_box *b)`
- `show_row` (function) `gui/bui_select.c:56` `static void show_row(browser_window *w, int row)`
- `anchor_of` (function) `gui/bui_select.c:65` `static void anchor_of(browser_window *w, dom_node_id node, double *x, double *y, double *bw, doub...` -- double top = toolbar_top(w) + UI_TOOLBAR_H; return sm_place(m->ax, m->ay, m->aw, m->ah, m->want_w, m->n, SEL_ROW_H...
- `open_list` (function) `gui/bui_select.c:93` `static void open_list(browser_window *w, const rd_block *b, int choice, int panel, double ax, dou...`
- `select_open` (function) `gui/bui_select.c:121` `void select_open(browser_window *w, const rd_block *b)`
- `select_open_panel` (function) `gui/bui_select.c:130` `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, doubl...`
- `select_open_focused` (function) `gui/bui_select.c:134` `int select_open_focused(browser_window *w, xkb_keysym_t sym)`
- `pick` (function) `gui/bui_select.c:148` `static void pick(browser_window *w, int row)` -- The user took row: the page's own script changes the control and hears about it; without script * the window...
- `select_press` (function) `gui/bui_select.c:167` `int select_press(browser_window *w, double x, double y)`
- `select_release` (function) `gui/bui_select.c:180` `int select_release(browser_window *w)`
- `select_motion` (function) `gui/bui_select.c:186` `int select_motion(browser_window *w, double x, double y)`
- `select_wheel` (function) `gui/bui_select.c:198` `int select_wheel(browser_window *w, double delta)`
- `type_ahead` (function) `gui/bui_select.c:210` `static void type_ahead(browser_window *w, const char *utf8, size_t n)`
- `select_key` (function) `gui/bui_select.c:223` `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n)`
- `select_paint` (function) `gui/bui_select.c:248` `void select_paint(cairo_t *cr, browser_window *w)`

## gui/bui_settings.c
Depends on: `gui/bui_shared.h`, `include/utf8_step.h`
- `settings_page` (function) `gui/bui_settings.c:3` `* rectangle comes from settings_page (pure);`
- `use_font` (function) `gui/bui_settings.c:55` `static void use_font(cairo_t *cr, stp_font f)`
- `advance` (function) `gui/bui_settings.c:61` `static double advance(cairo_t *cr, const char *s, size_t n)`
- `measure` (function) `gui/bui_settings.c:72` `static double measure(void *ctx, const char *s, size_t n, stp_font f)`
- `list_set` (function) `gui/bui_settings.c:80` `static hb_set *list_set(const browser_window *w, stp_list l)`
- `list_side` (function) `gui/bui_settings.c:81` `static hb_list list_side(stp_list l)`
- `list_window_id` (function) `gui/bui_settings.c:82` `static int list_window_id(stp_list l)`
- `hosts_free` (function) `gui/bui_settings.c:86` `static void hosts_free(struct settings_panel *p)`
- `pick_host` (function) `gui/bui_settings.c:95` `static int pick_host(void *ctx, const char *domain)`
- `by_name` (function) `gui/bui_settings.c:102` `static int by_name(const void *a, const void *b)`
- `hosts_refresh` (function) `gui/bui_settings.c:105` `static void hosts_refresh(browser_window *w)` -- } typedef struct host_pick { const char *want; const char **v; size_t n, cap; } host_pick; static int pick_host(void...
- `exts_refresh` (function) `gui/bui_settings.c:127` `static void exts_refresh(browser_window *w)` -- if (k.v == NULL) return; hb_each(s, list_side(p->list), pick_host, &k); if (k.n > 1) qsort(k.v, k.n, sizeof *k.v...
- `settings_exts_changed` (function) `gui/bui_settings.c:142` `void settings_exts_changed(browser_window *w)`
- `identity_to_fields` (function) `gui/bui_settings.c:146` `static void identity_to_fields(browser_window *w)`
- `bit` (function) `gui/bui_settings.c:159` `static unsigned bit(stp_opt o, int on)`
- `panel_layout` (function) `gui/bui_settings.c:162` `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` -- const idn_config *id = &w->identity; char num[32]; (void)tf_set(&p->field[STP_F_UA], id->user_agent)...
- `panel_layout_now` (function) `gui/bui_settings.c:206` `static stp_layout *panel_layout_now(browser_window *w)` -- s.id_note = p->id_note[0] != '\0' ? p->id_note : NULL; s.list_note = p->list_note[0] != '\0' ? p->list_note : NULL...
- `forget_history` (function) `gui/bui_settings.c:217` `static void forget_history(browser_window *w)` -- } /* The layout for an input event: the state may have changed since the last paint. static stp_layout...
- `toggle_option` (function) `gui/bui_settings.c:224` `static void toggle_option(browser_window *w, stp_opt o)`
- `edit_host` (function) `gui/bui_settings.c:255` `static void edit_host(browser_window *w, const char *host, int add)`
- `ensure_listed` (function) `gui/bui_settings.c:273` `static int ensure_listed(browser_window *w, int sel, const char *host, int *added)` -- if (r == LIST_APPENDED) snprintf(p->list_note, sizeof p->list_note, "%s %s.
- `choose_engine` (function) `gui/bui_settings.c:284` `static void choose_engine(browser_window *w, int e)` -- The engine the address bar searches.
- `add_typed_host` (function) `gui/bui_settings.c:304` `static void add_typed_host(browser_window *w)` -- snprintf(p->engine_note, sizeof p->engine_note, "Not changed: %s could not be added to the site lists (the...
- `field_number` (function) `gui/bui_settings.c:319` `static int field_number(const tf_field *f, double *v)` -- struct settings_panel *p = w->settings; const char *t = tf_text(&p->field[STP_F_HOST]); char host[HE_MAX_HOST + 1]...
- `save_identity` (function) `gui/bui_settings.c:328` `static void save_identity(browser_window *w)`
- `toggle_ext` (function) `gui/bui_settings.c:352` `static void toggle_ext(browser_window *w, size_t i)`
- `remove_ext` (function) `gui/bui_settings.c:360` `static void remove_ext(browser_window *w, size_t i)`
- `open_ext_options` (function) `gui/bui_settings.c:379` `static void open_ext_options(browser_window *w, size_t i)`
- `install_picked` (function) `gui/bui_settings.c:390` `static void install_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` -- exts_refresh(w); } static void open_ext_options(browser_window *w, size_t i) { struct settings_panel *p =...
- `set_focus` (function) `gui/bui_settings.c:403` `static void set_focus(struct settings_panel *p, stp_act act, int arg, int ring)` -- /* The package the user chose, asked about in the same panel as one of a store. static void...
- `activate` (function) `gui/bui_settings.c:409` `static void activate(browser_window *w, stp_act act, int arg)`
- `settings_shown` (function) `gui/bui_settings.c:467` `int settings_shown(const browser_window *w)`
- `settings_free` (function) `gui/bui_settings.c:469` `void settings_free(browser_window *w)`
- `settings_open` (function) `gui/bui_settings.c:477` `int settings_open(browser_window *w, const char *query)`
- `settings_field` (function) `gui/bui_settings.c:494` `tf_field *settings_field(browser_window *w)`
- `settings_field_changed` (function) `gui/bui_settings.c:499` `void settings_field_changed(browser_window *w)`
- `field_shift` (function) `gui/bui_settings.c:507` `static double field_shift(cairo_t *cr, const tf_field *f, double room)` -- tf_field *settings_field(browser_window *w) { if (!settings_shown(w) || w->url_bar_focused || w->settings->focus !=...
- `settings_press` (function) `gui/bui_settings.c:512` `void settings_press(browser_window *w, double x, double y)`
- `settings_hover` (function) `gui/bui_settings.c:541` `int settings_hover(browser_window *w, double x, double y)`
- `reveal_focus` (function) `gui/bui_settings.c:553` `static void reveal_focus(browser_window *w)` -- } int settings_hover(browser_window *w, double x, double y) { struct settings_panel *p = w->settings; double top, h...
- `settings_focus_search` (function) `gui/bui_settings.c:566` `void settings_focus_search(browser_window *w)`
- `settings_key` (function) `gui/bui_settings.c:573` `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
- `ink` (function) `gui/bui_settings.c:611` `static void ink(cairo_t *cr, ui_rgb c, double a)`
- `draw_text` (function) `gui/bui_settings.c:614` `static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f)` -- else if (sym == XKB_KEY_Home)  tf_home(f); else if (sym == XKB_KEY_End)   tf_end(f); else if (n > 0 && (unsigned...
- `draw_label` (function) `gui/bui_settings.c:634` `static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align)` -- memcpy(line, s, len); line[len] = '\0'; use_font(cr, f); cairo_font_extents_t fe; cairo_font_extents(cr, &fe)...
- `check_mark` (function) `gui/bui_settings.c:649` `static void check_mark(cairo_t *cr, double x, double cy)`
- `cat_icon` (function) `gui/bui_settings.c:661` `static void cat_icon(cairo_t *cr, stp_cat c, double x, double y)` -- } static void check_mark(cairo_t *cr, double x, double cy) { cairo_new_path(cr); cairo_set_line_width(cr, 2.0)...
- `paint_field` (function) `gui/bui_settings.c:714` `static void paint_field(cairo_t *cr, browser_window *w, const stp_item *it)`
- `paint_item` (function) `gui/bui_settings.c:750` `static void paint_item(cairo_t *cr, browser_window *w, const stp_item *it)`
- `draw_label` (function) `gui/bui_settings.c:776` `draw_label(cr, it->label, (stp_rect)`
- `set_rgb` (function) `gui/bui_settings.c:817` `set_rgb(cr, strong ? (ui_rgb)`
- `draw_label` (function) `gui/bui_settings.c:827` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_settings.c:853` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_settings.c:855` `draw_label(cr, it->sub, (stp_rect)`
- `settings_paint` (function) `gui/bui_settings.c:867` `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)`


Next: [API_p6.md](API_p6.md)
