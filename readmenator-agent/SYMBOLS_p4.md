# Symbols (page 4 of 36)
Previous: [SYMBOLS_p3.md](SYMBOLS_p3.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `band_common_box` | function | `gui/bui_oof.c:182` | `int band_common_box(const rd_doc *doc, size_t start, size_t end)` |
| `band_common_box_ex` | function | `gui/bui_oof.c:157` | `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)` |
| `band_is_one_float` | function | `gui/bui_oof.c:829` | `static int band_is_one_float(const rd_doc *doc, size_t i, size_t j)` |
| `band_parent_box` | function | `gui/bui_oof.c:150` | `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` |
| `box_path_of` | function | `gui/bui_oof.c:20` | `int box_path_of(const rd_doc *doc, int block_id, int *out)` |
| `chain` | function | `gui/bui_oof.c:956` | `* chain (the box that left the normal flow at this pen position);` |
| `cont_in_outer_float` | function | `gui/bui_oof.c:815` | `static int cont_in_outer_float(const rd_doc *doc, size_t i, size_t j, int cid)` |
| `context` | function | `gui/bui_oof.c:252` | `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...` |
| `first` | function | `gui/bui_oof.c:1275` | `* flush first (no-op when nothing is deferred). */ defer_flush(cr, w, L, &s, th, content_w, doc, &df);` |
| `flex_container_of` | function | `gui/bui_oof.c:83` | `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)` |
| `float_goes_under` | function | `gui/bui_oof.c:839` | `static int float_goes_under(const rc_state *s, const rd_block *b)` |
| `float_leads_with_child` | function | `gui/bui_oof.c:262` | `static int float_leads_with_child(const rd_doc *doc, const rd_block *b)` |
| `flow` | function | `gui/bui_oof.c:684` | `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);` |
| `have` | function | `gui/bui_oof.c:1238` | `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...` |
| `inline` | function | `gui/bui_oof.c:1188` | `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...` |
| `it` | function | `gui/bui_oof.c:703` | `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...` |
| `key` | function | `gui/bui_oof.c:1186` | `* founders splits by key (stories, rail, footer nav each take * their column);` |
| `layout_doc` | function | `gui/bui_oof.c:884` | `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,                        rc...` |
| `layout_float_band` | function | `gui/bui_oof.c:268` | `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,                       ...` |
| `oof_static_note` | function | `gui/bui_oof.c:91` | `void oof_static_note(rc_layout *L, size_t bid, double x, double y)` |
| `oof_static_shift` | function | `gui/bui_oof.c:99` | `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)` |
| `oof_static_xy` | function | `gui/bui_oof.c:44` | `void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w,   ...` |
| `opens_bfc` | function | `gui/bui_oof.c:849` | `static int opens_bfc(const rd_doc *doc, const rc_state *s, int id)` |
| `opens_inline_block` | function | `gui/bui_oof.c:138` | `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)` |
| `rc_box_is_open` | function | `gui/bui_oof.c:77` | `int rc_box_is_open(const rc_state *s, int bid)` |
| `row` | function | `gui/bui_oof.c:256` | `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...` |
| `several` | function | `gui/bui_oof.c:766` | `* several (float_many 0), a band of more than one keeps advancing. spec/float.md 6b.3. */     if ...` |
| `standalone` | function | `gui/bui_oof.c:1279` | `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...` |
| `table_outer_box` | function | `gui/bui_oof.c:188` | `int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end)` |
| `trim_trailing_oof` | function | `gui/bui_oof.c:125` | `static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont)` |
| `whole` | function | `gui/bui_oof.c:484` | `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...` |
| `yet` | function | `gui/bui_oof.c:798` | `* does not carry yet (WPT flex-abspos-staticpos-*). */ int runs_share_float(const rd_doc *doc, si...` |
| `PMU_CHECK_W` | macro | `gui/bui_pagemenu.c:16` | `#define PMU_CHECK_W` |
| `PMU_EXT_ROWS` | macro | `gui/bui_pagemenu.c:20` | `#define PMU_EXT_ROWS` |
| `PMU_FONT` | macro | `gui/bui_pagemenu.c:14` | `#define PMU_FONT` |
| `PMU_INDENT` | macro | `gui/bui_pagemenu.c:17` | `#define PMU_INDENT` |
| `PMU_MAX_W` | macro | `gui/bui_pagemenu.c:19` | `#define PMU_MAX_W` |
| `PMU_MIN_W` | macro | `gui/bui_pagemenu.c:18` | `#define PMU_MIN_W` |
| `PMU_PAD` | macro | `gui/bui_pagemenu.c:15` | `#define PMU_PAD` |
| `_GNU_SOURCE` | macro | `gui/bui_pagemenu.c:5` | `#define _GNU_SOURCE` |
| `click_of` | function | `gui/bui_pagemenu.c:45` | `static xu_ctx click_of(const struct page_menu *m)` |
| `fetchable` | function | `gui/bui_pagemenu.c:102` | `static int fetchable(const char *url)` |
| `field_focus` | function | `gui/bui_pagemenu.c:104` | `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was)` |
| `fill` | function | `gui/bui_pagemenu.c:50` | `static void fill(browser_window *w, struct page_menu *m, pm_ctx *c, size_t only)` |
| `image_address` | function | `gui/bui_pagemenu.c:95` | `static char *image_address(const browser_window *w, const char *src)` |
| `link_address` | function | `gui/bui_pagemenu.c:86` | `static char *link_address(const browser_window *w, const char *href)` |
| `open_chrome` | function | `gui/bui_pagemenu.c:130` | `static void open_chrome(browser_window *w, struct page_menu *m)` |
| `page_hears` | function | `gui/bui_pagemenu.c:127` | `static int page_hears(const browser_window *w)` |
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
| `bg` | function | `gui/bui_paint.c:957` | `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);` |
| `box_path` | function | `gui/bui_paint.c:108` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `box_shadow_layers` | function | `gui/bui_paint.c:121` | `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` |
| `bui_grad_color_at` | function | `gui/bui_paint.c:333` | `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,                    ...` |
| `cairo_set_dash` | function | `gui/bui_paint.c:635` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:638` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:708` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_paint.c:710` | `cairo_set_dash(cr, (double[])` |
| `cr_mask_cache` | function | `gui/bui_paint.c:145` | `static mkc_cache *cr_mask_cache(cairo_t *cr)` |
| `exactly` | function | `gui/bui_paint.c:731` | `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...` |
| `fip_clear_hits` | function | `gui/bui_paint.c:795` | `void fip_clear_hits(browser_window *w)` |
| `fip_collect` | function | `gui/bui_paint.c:812` | `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,      ...` |
| `fip_hit_cmp` | function | `gui/bui_paint.c:806` | `static int fip_hit_cmp(const void *a, const void *b)` |
| `fip_lower` | function | `gui/bui_paint.c:763` | `static size_t fip_lower(const browser_window *w, uintptr_t addr)` |
| `fip_paint_frag` | function | `gui/bui_paint.c:774` | `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,               ...` |
| `fip_reveal` | function | `gui/bui_paint.c:884` | `void fip_reveal(browser_window *w, double content_h)` |
| `fip_sync` | function | `gui/bui_paint.c:834` | `void fip_sync(browser_window *w, const rc_layout *L)` |
| `grad_stop` | function | `gui/bui_paint.c:318` | `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` |
| `layer` | function | `gui/bui_paint.c:599` | `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...` |
| `ov_box_clips` | function | `gui/bui_paint.c:1124` | `int ov_box_clips(const pv_box_def *d)` |
| `paint_bg_layer` | function | `gui/bui_paint.c:397` | `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,                ...` |
| `paint_box_decoration` | function | `gui/bui_paint.c:531` | `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,                   ...` |
| `paint_box_shadow_layer` | function | `gui/bui_paint.c:223` | `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,          ...` |
| `paint_content_row` | function | `gui/bui_paint.c:894` | `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,                       ...` |
| `paint_content_row_ex` | function | `gui/bui_paint.c:900` | `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,                    ...` |
| `paint_deco_line` | function | `gui/bui_paint.c:674` | `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,                        ...` |
| `paint_gradient_fill` | function | `gui/bui_paint.c:443` | `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,               ...` |
| `paint_gradient_tiled` | function | `gui/bui_paint.c:490` | `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,              ...` |
| `paint_inline_replaced` | function | `gui/bui_paint.c:720` | `static void paint_inline_replaced(cairo_t *cr, browser_window *w,                                ...` |
| `rect` | function | `gui/bui_paint.c:287` | `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...` |
| `row_align_offset` | function | `gui/bui_paint.c:17` | `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` |
| `shadow_mask_surface` | function | `gui/bui_paint.c:183` | `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` |
| `snap_to_device` | function | `gui/bui_paint.c:519` | `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)` |
| `spaced` | function | `gui/bui_paint.c:364` | `* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...` |
| `text` | function | `gui/bui_paint.c:291` | `* fill and gradient text (2026-07-19). */ cairo_pattern_t *bui_linear_grad(double x, double y, do...` |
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
| `PK_FONT` | macro | `gui/bui_picker.c:15` | `#define PK_FONT` |
| `PK_MAX_ENTRIES` | macro | `gui/bui_picker.c:12` | `#define PK_MAX_ENTRIES` |
| `PK_MAX_PICKED` | macro | `gui/bui_picker.c:13` | `#define PK_MAX_PICKED` |
| `PK_MAX_PLACES` | macro | `gui/bui_picker.c:14` | `#define PK_MAX_PLACES` |
| `PK_TWICE_MS` | macro | `gui/bui_picker.c:17` | `#define PK_TWICE_MS` |
| `PK_TYPE_MS` | macro | `gui/bui_picker.c:16` | `#define PK_TYPE_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_picker.c:5` | `#define _GNU_SOURCE` |
| `accept_selection` | function | `gui/bui_picker.c:192` | `static void accept_selection(browser_window *w)` |
| `add_place` | function | `gui/bui_picker.c:100` | `static void add_place(struct picker_ui *p, const char *label, const char *path)` |
| `by_order` | function | `gui/bui_picker.c:58` | `static int by_order(const void *a, const void *b)` |
| `drop_entries` | function | `gui/bui_picker.c:47` | `static void drop_entries(struct picker_ui *p)` |
| `find_places` | function | `gui/bui_picker.c:111` | `static void find_places(struct picker_ui *p)` |
| `finish` | function | `gui/bui_picker.c:153` | `static void finish(browser_window *w, char **paths, size_t n)` |
| `free_picker` | function | `gui/bui_picker.c:140` | `static void free_picker(browser_window *w)` |
| `go` | function | `gui/bui_picker.c:61` | `static int go(browser_window *w, const char *dir)` |
| `go_up` | function | `gui/bui_picker.c:212` | `static void go_up(browser_window *w)` |
| `icon` | function | `gui/bui_picker.c:376` | `static void icon(cairo_t *cr, const ui_theme *th, double x, double cy, int dir)` |
| `ink` | function | `gui/bui_picker.c:346` | `static void ink(cairo_t *cr, const ui_theme *th, double a)` |
| `label` | type_alias | `gui/bui_picker.c:18` | `typedef struct pk_place { char label[64];` |
| `layout_of` | function | `gui/bui_picker.c:42` | `static int layout_of(const browser_window *w, fpk_layout *l)` |
| `open_file_dialog` | function | `gui/bui_picker.c:541` | `void open_file_dialog(browser_window *w)` |
| `open_picked` | function | `gui/bui_picker.c:530` | `static void open_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` |
| `paint_rows` | function | `gui/bui_picker.c:411` | `static void paint_rows(cairo_t *cr, const ui_theme *th, const struct picker_ui *p, const fpk_layo...` |
| `picker_cancel` | function | `gui/bui_picker.c:166` | `void picker_cancel(browser_window *w)` |
| `picker_free` | function | `gui/bui_picker.c:148` | `void picker_free(browser_window *w)` |
| `picker_hover` | function | `gui/bui_picker.c:277` | `int picker_hover(browser_window *w, double x, double y)` |
| `picker_key` | function | `gui/bui_picker.c:307` | `int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)` |
| `picker_open` | function | `gui/bui_picker.c:168` | `void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int mu...` |
| `picker_paint` | function | `gui/bui_picker.c:449` | `void picker_paint(cairo_t *cr, browser_window *w)` |
| `picker_press` | function | `gui/bui_picker.c:243` | `int picker_press(browser_window *w, double x, double y, int ctrl, int shift)` |
| `picker_shown` | function | `gui/bui_picker.c:150` | `int picker_shown(const browser_window *w)` |
| `picker_ui` | struct | `gui/bui_picker.c:21` | `` |
| `picker_wheel` | function | `gui/bui_picker.c:295` | `int picker_wheel(browser_window *w, double delta)` |
| `pk_place` | struct | `gui/bui_picker.c:19` | `` |
| `push_button` | function | `gui/bui_picker.c:398` | `static void push_button(cairo_t *cr, const ui_theme *th, chl_rect r, const char *s, int primary, ...` |
| `put` | function | `gui/bui_picker.c:351` | `static void put(cairo_t *cr, chl_rect r, const char *s, int at_start)` |
| `put` | function | `gui/bui_picker.c:408` | `put(cr, (chl_rect)` |
| `put` | function | `gui/bui_picker.c:427` | `put(cr, (chl_rect)` |
| `put` | function | `gui/bui_picker.c:432` | `put(cr, (chl_rect)` |
| `put` | function | `gui/bui_picker.c:485` | `put(cr, (chl_rect)` |
| `put` | function | `gui/bui_picker.c:494` | `put(cr, (chl_rect)` |
| `put` | function | `gui/bui_picker.c:518` | `put(cr, (chl_rect)` |
| `take` | function | `gui/bui_picker.c:225` | `static void take(browser_window *w, long row, int ctrl, int shift)` |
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
| `paint_svg_at` | function | `gui/bui_replaced.c:161` | `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,                          doub...` |
| `paint_svg_box` | function | `gui/bui_replaced.c:188` | `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,                          ...` |
| `repl_ascent` | function | `gui/bui_replaced.c:119` | `double repl_ascent(const rd_block *b, double h, double font_px)` |
| `repl_avail` | function | `gui/bui_replaced.c:44` | `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...` |
| `repl_edges_x` | function | `gui/bui_replaced.c:56` | `double repl_edges_x(const repl_edges *e)` |
| `repl_edges_y` | function | `gui/bui_replaced.c:60` | `double repl_edges_y(const repl_edges *e)` |
| `repl_fx_begin` | function | `gui/bui_replaced.c:130` | `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,        ...` |
| `repl_fx_end` | function | `gui/bui_replaced.c:152` | `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)` |
| `repl_is_oof_root` | function | `gui/bui_replaced.c:38` | `int repl_is_oof_root(const rd_doc *doc, const rd_block *b)` |
| `replaced_current_color` | function | `gui/bui_replaced.c:179` | `static int replaced_current_color(const browser_window *w, const rd_block *blk)` |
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
| `activate` | function | `gui/bui_settings.c:409` | `static void activate(browser_window *w, stp_act act, int arg)` |
| `add_typed_host` | function | `gui/bui_settings.c:304` | `static void add_typed_host(browser_window *w)` |
| `advance` | function | `gui/bui_settings.c:61` | `static double advance(cairo_t *cr, const char *s, size_t n)` |
| `bit` | function | `gui/bui_settings.c:159` | `static unsigned bit(stp_opt o, int on)` |
| `by_name` | function | `gui/bui_settings.c:102` | `static int by_name(const void *a, const void *b)` |
| `cat_icon` | function | `gui/bui_settings.c:661` | `static void cat_icon(cairo_t *cr, stp_cat c, double x, double y)` |
| `check_mark` | function | `gui/bui_settings.c:649` | `static void check_mark(cairo_t *cr, double x, double cy)` |
| `choose_engine` | function | `gui/bui_settings.c:284` | `static void choose_engine(browser_window *w, int e)` |
| `draw_label` | function | `gui/bui_settings.c:634` | `static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align)` |
| `draw_label` | function | `gui/bui_settings.c:776` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:827` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:853` | `draw_label(cr, it->label, (stp_rect)` |
| `draw_label` | function | `gui/bui_settings.c:855` | `draw_label(cr, it->sub, (stp_rect)` |
| `draw_text` | function | `gui/bui_settings.c:614` | `static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f)` |
| `edit_host` | function | `gui/bui_settings.c:255` | `static void edit_host(browser_window *w, const char *host, int add)` |
| `ensure_listed` | function | `gui/bui_settings.c:273` | `static int ensure_listed(browser_window *w, int sel, const char *host, int *added)` |
| `exts_refresh` | function | `gui/bui_settings.c:127` | `static void exts_refresh(browser_window *w)` |
| `field_number` | function | `gui/bui_settings.c:319` | `static int field_number(const tf_field *f, double *v)` |
| `field_shift` | function | `gui/bui_settings.c:507` | `static double field_shift(cairo_t *cr, const tf_field *f, double room)` |
| `forget_history` | function | `gui/bui_settings.c:217` | `static void forget_history(browser_window *w)` |
| `host_pick` | struct | `gui/bui_settings.c:93` | `` |
| `hosts_free` | function | `gui/bui_settings.c:86` | `static void hosts_free(struct settings_panel *p)` |
| `hosts_refresh` | function | `gui/bui_settings.c:105` | `static void hosts_refresh(browser_window *w)` |
| `identity_to_fields` | function | `gui/bui_settings.c:146` | `static void identity_to_fields(browser_window *w)` |
| `ink` | function | `gui/bui_settings.c:611` | `static void ink(cairo_t *cr, ui_rgb c, double a)` |
| `install_picked` | function | `gui/bui_settings.c:390` | `static void install_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` |
| `list_set` | function | `gui/bui_settings.c:80` | `static hb_set *list_set(const browser_window *w, stp_list l)` |
| `list_side` | function | `gui/bui_settings.c:81` | `static hb_list list_side(stp_list l)` |
| `list_window_id` | function | `gui/bui_settings.c:82` | `static int list_window_id(stp_list l)` |
| `measure` | function | `gui/bui_settings.c:72` | `static double measure(void *ctx, const char *s, size_t n, stp_font f)` |
| `open_ext_options` | function | `gui/bui_settings.c:379` | `static void open_ext_options(browser_window *w, size_t i)` |
| `paint_field` | function | `gui/bui_settings.c:714` | `static void paint_field(cairo_t *cr, browser_window *w, const stp_item *it)` |
| `paint_item` | function | `gui/bui_settings.c:750` | `static void paint_item(cairo_t *cr, browser_window *w, const stp_item *it)` |
| `panel_layout` | function | `gui/bui_settings.c:162` | `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` |
| `panel_layout_now` | function | `gui/bui_settings.c:206` | `static stp_layout *panel_layout_now(browser_window *w)` |
| `pick_host` | function | `gui/bui_settings.c:95` | `static int pick_host(void *ctx, const char *domain)` |
| `remove_ext` | function | `gui/bui_settings.c:360` | `static void remove_ext(browser_window *w, size_t i)` |
| `reveal_focus` | function | `gui/bui_settings.c:553` | `static void reveal_focus(browser_window *w)` |
| `save_identity` | function | `gui/bui_settings.c:328` | `static void save_identity(browser_window *w)` |
| `set_focus` | function | `gui/bui_settings.c:403` | `static void set_focus(struct settings_panel *p, stp_act act, int arg, int ring)` |
| `set_rgb` | function | `gui/bui_settings.c:817` | `set_rgb(cr, strong ? (ui_rgb)` |
| `settings_exts_changed` | function | `gui/bui_settings.c:142` | `void settings_exts_changed(browser_window *w)` |
| `settings_field` | function | `gui/bui_settings.c:494` | `tf_field *settings_field(browser_window *w)` |
| `settings_field_changed` | function | `gui/bui_settings.c:499` | `void settings_field_changed(browser_window *w)` |
| `settings_focus_search` | function | `gui/bui_settings.c:566` | `void settings_focus_search(browser_window *w)` |
| `settings_free` | function | `gui/bui_settings.c:469` | `void settings_free(browser_window *w)` |
| `settings_hover` | function | `gui/bui_settings.c:541` | `int settings_hover(browser_window *w, double x, double y)` |
| `settings_key` | function | `gui/bui_settings.c:573` | `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)` |
| `settings_open` | function | `gui/bui_settings.c:477` | `int settings_open(browser_window *w, const char *query)` |
| `settings_page` | function | `gui/bui_settings.c:3` | `* rectangle comes from settings_page (pure);` |
| `settings_paint` | function | `gui/bui_settings.c:867` | `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)` |
| `settings_panel` | struct | `gui/bui_settings.c:22` | `` |
| `settings_press` | function | `gui/bui_settings.c:512` | `void settings_press(browser_window *w, double x, double y)` |
| `settings_shown` | function | `gui/bui_settings.c:467` | `int settings_shown(const browser_window *w)` |
| `toggle_ext` | function | `gui/bui_settings.c:352` | `static void toggle_ext(browser_window *w, size_t i)` |
| `toggle_option` | function | `gui/bui_settings.c:224` | `static void toggle_option(browser_window *w, stp_opt o)` |
| `use_font` | function | `gui/bui_settings.c:55` | `static void use_font(cairo_t *cr, stp_font f)` |
| `ADDONS_MAX` | macro | `gui/bui_shared.h:48` | `#define ADDONS_MAX` |
| `FLOW_ELLIPSIS` | variable | `gui/bui_shared.h:357` | `extern const char FLOW_ELLIPSIS[4];` |
| `FREEDOM_BUI_SHARED_H` | macro | `gui/bui_shared.h:7` | `#define FREEDOM_BUI_SHARED_H` |
| `PICKER_MAX_FILES` | macro | `gui/bui_shared.h:1044` | `#define PICKER_MAX_FILES` |
| `UI_FADE_REACH` | macro | `gui/bui_shared.h:751` | `#define UI_FADE_REACH` |
| `aa_commit` | function | `gui/bui_shared.h:24` | `void aa_commit(browser_window *w);` |
| `action_ext` | function | `gui/bui_shared.h:890` | `size_t action_ext(const browser_window *w, int k);` |
| `add_current_host_to_list` | function | `gui/bui_shared.h:25` | `int add_current_host_to_list(browser_window *w, int sel);` |
| `addon_launch` | function | `gui/bui_shared.h:69` | `nt_token *addon_launch(browser_window *w, const char *url);` |
| `addons_arm_wait` | function | `gui/bui_shared.h:64` | `int addons_arm_wait(const browser_window *w, uint64_t now);` |
| `addons_deliver` | function | `gui/bui_shared.h:59` | `int addons_deliver(browser_window *w, fetch_job *j);` |
| `addons_enable` | function | `gui/bui_shared.h:52` | `int addons_enable(browser_window *w, const ext_entry *e, int on);` |
| `addons_escape` | function | `gui/bui_shared.h:62` | `int addons_escape(browser_window *w);` |
| `addons_free` | function | `gui/bui_shared.h:66` | `void addons_free(browser_window *w);` |
| `addons_from_page` | function | `gui/bui_shared.h:58` | `void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page);` |
| `addons_hover` | function | `gui/bui_shared.h:61` | `int addons_hover(browser_window *w, double x, double y);` |
| `addons_list` | function | `gui/bui_shared.h:51` | `size_t addons_list(browser_window *w, ext_entry *out, size_t cap);` |
| `addons_offer` | function | `gui/bui_shared.h:56` | `int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why);` |
| `addons_offer_file` | function | `gui/bui_shared.h:57` | `int addons_offer_file(browser_window *w, const char *path, const char **why);` |
| `addons_paint` | function | `gui/bui_shared.h:65` | `void addons_paint(cairo_t *cr, browser_window *w);` |
| `addons_press` | function | `gui/bui_shared.h:60` | `int addons_press(browser_window *w, double x, double y);` |
| `addons_removed` | enum | `gui/bui_shared.h:50` | `` |
| `addons_step` | function | `gui/bui_shared.h:63` | `int addons_step(browser_window *w, uint64_t now);` |
| `addons_store_click` | function | `gui/bui_shared.h:68` | `void addons_store_click(browser_window *w);` |
| `addons_store_state` | function | `gui/bui_shared.h:67` | `int addons_store_state(const browser_window *w);` |
| `align_inline_boxes` | function | `gui/bui_shared.h:637` | `void align_inline_boxes(rc_layout *L, double content_w);` |
| `alpha` | type_alias | `gui/bui_shared.h:752` | `typedef struct flow_fade { double alpha;` |
| `apply_auth` | function | `gui/bui_shared.h:144` | `void apply_auth(const browser_window *w, const char *url, sf_config *cfg);` |
| `apply_click_result` | function | `gui/bui_shared.h:949` | `int apply_click_result(browser_window *w, tab_page *page);` |
| `apply_history_ops` | function | `gui/bui_shared.h:862` | `void apply_history_ops(browser_window *w, const tab_page *page);` |
| `apply_operator_override` | function | `gui/bui_shared.h:155` | `void apply_operator_override(sf_config *cfg);` |
| `apply_theme` | function | `gui/bui_shared.h:13` | `void apply_theme(browser_window *w);` |
| `apply_zoom` | function | `gui/bui_shared.h:14` | `void apply_zoom(browser_window *w);` |
| `atom_edges` | function | `gui/bui_shared.h:538` | `double atom_edges(const pv_box_def *d, double cb_w);` |
| `atom_opens_line` | function | `gui/bui_shared.h:467` | `int atom_opens_line(const rd_doc *doc, size_t i);` |
| `atom_outer_width` | function | `gui/bui_shared.h:539` | `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t run_i...` |
| `balanced_wrap_width` | function | `gui/bui_shared.h:393` | `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b, double W);` |
| `band_common_box` | function | `gui/bui_shared.h:576` | `int band_common_box(const rd_doc *doc, size_t start, size_t end);` |
| `band_shared_box` | function | `gui/bui_shared.h:578` | `int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);` |
| `blank_gap_run` | function | `gui/bui_shared.h:521` | `int blank_gap_run(const rd_block *b);` |
| `blit_frame_box` | function | `gui/bui_shared.h:828` | `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh);` |
| `blit_image_box` | function | `gui/bui_shared.h:608` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double dw, double dh);` |
| `blit_video_frame` | function | `gui/bui_shared.h:631` | `int blit_video_frame(cairo_t *cr, browser_window *w, double x, double y, double wd, double h);` |
| `block_leaves_flow` | function | `gui/bui_shared.h:481` | `int block_leaves_flow(const rd_doc *doc, const rd_block *bk);` |
| `block_margins` | function | `gui/bui_shared.h:338` | `void block_margins(const ui_theme *th, const rd_block *b, double cb_w, double *top_px, double *bottom_px);` |
| `block_style` | function | `gui/bui_shared.h:336` | `void block_style(const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb...` |
| `block_text_style` | function | `gui/bui_shared.h:370` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b, double *size, int *bold, int...` |
| `bookmark_star_state` | function | `gui/bui_shared.h:88` | `int bookmark_star_state(const browser_window *w);` |
| `bookmark_toggle_current` | function | `gui/bui_shared.h:89` | `void bookmark_toggle_current(browser_window *w);` |
| `border_default_color` | function | `gui/bui_shared.h:648` | `int border_default_color(const ui_theme *th);` |
| `box_alpha_now` | function | `gui/bui_shared.h:758` | `double box_alpha_now(const pv_box_def *def);` |
| `box_at_point` | function | `gui/bui_shared.h:728` | `int box_at_point(browser_window *w, double px, double py);` |
| `box_declared_content_w` | function | `gui/bui_shared.h:450` | `double box_declared_content_w(const pv_box_def *d);` |
| `box_edge_px` | function | `gui/bui_shared.h:380` | `double box_edge_px(int wpx);` |
| `box_forms_stacking_context` | function | `gui/bui_shared.h:746` | `int box_forms_stacking_context(const pv_box_def *def);` |
| `box_ink_reach` | function | `gui/bui_shared.h:642` | `double box_ink_reach(const rc_box *bx);` |
| `box_inside_item` | function | `gui/bui_shared.h:478` | `int box_inside_item(const rd_doc *doc, int bid, int cbox);` |
| `box_is_transformed` | function | `gui/bui_shared.h:664` | `int box_is_transformed(const pv_box_def *d);` |
| `box_line_visible` | function | `gui/bui_shared.h:498` | `int box_line_visible(int style);` |
| `box_min_content_w` | function | `gui/bui_shared.h:425` | `double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0...` |
| `box_min_width` | function | `gui/bui_shared.h:382` | `double box_min_width(const pv_box_def *d, double cb_w);` |
| `box_pad_px` | function | `gui/bui_shared.h:381` | `double box_pad_px(int px_val, int pct_pm, double cb_w);` |
| `box_path` | function | `gui/bui_shared.h:641` | `void box_path(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `box_path4` | function | `gui/bui_shared.h:639` | `void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);` |
| `box_path_has` | function | `gui/bui_shared.h:503` | `int box_path_has(const rd_doc *doc, int block_id, int want);` |
| `box_path_of` | function | `gui/bui_shared.h:502` | `int box_path_of(const rd_doc *doc, int block_id, int *out);` |
| `box_shrink_width` | function | `gui/bui_shared.h:553` | `double box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t start...` |
| `box_transform_matrix` | function | `gui/bui_shared.h:665` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w, double box_h...` |
| `box_under` | function | `gui/bui_shared.h:476` | `int box_under(const rd_doc *doc, int child, int anc);` |
| `box_within` | function | `gui/bui_shared.h:787` | `int box_within(const rd_doc *doc, int box, int root);` |
| `break_line` | function | `gui/bui_shared.h:341` | `void break_line(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `bui_blur_cache_key` | variable | `gui/bui_shared.h:643` | `extern const cairo_user_data_key_t bui_mask_cache_key, bui_blur_cache_key;` |
| `bui_group_begin` | function | `gui/bui_shared.h:765` | `int bui_group_begin(cairo_t *cr, browser_window *w, int bid);` |
| `bui_group_end` | function | `gui/bui_shared.h:766` | `void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx, double ox, double oy, const...` |
| `bui_linear_grad` | function | `gui/bui_shared.h:644` | `cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h, int angle_deg, const int *cols, const int...` |
| `bui_paint_backdrop_blur` | function | `gui/bui_shared.h:747` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh);` |
| `bui_pop_group_composite` | function | `gui/bui_shared.h:768` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, double moy, const...` |
| `build_file_origin` | function | `gui/bui_shared.h:19` | `int build_file_origin(const char *path_or_url, char *out, size_t outsz);` |
| `build_host_filter` | function | `gui/bui_shared.h:20` | `hb_set *build_host_filter(void);` |
| `build_impersonate_optin` | function | `gui/bui_shared.h:22` | `int build_impersonate_optin(void);` |
| `build_js_filter` | function | `gui/bui_shared.h:21` | `hb_set *build_js_filter(void);` |
| `button_box_width` | function | `gui/bui_shared.h:603` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);` |
| `cap_outer_w` | function | `gui/bui_shared.h:421` | `double cap_outer_w(double v, const pv_box_def *d, double edges, double margins);` |
| `caption_note` | function | `gui/bui_shared.h:304` | `void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom);` |
| `caption_place` | function | `gui/bui_shared.h:305` | `void caption_place(rc_layout *L, const rc_open_box *tbl);` |
| `child_cont_at_level` | function | `gui/bui_shared.h:469` | `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid);` |
| `chrome_view_fill` | function | `gui/bui_shared.h:979` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);` |
| `clamp_lines` | function | `gui/bui_shared.h:323` | `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right);` |
| `clear_doc` | function | `gui/bui_shared.h:137` | `void clear_doc(browser_window *w);` |
| `click_control` | function | `gui/bui_shared.h:969` | `void click_control(browser_window *w, const rd_block *ctl);` |
| `clipboard_copy` | function | `gui/bui_shared.h:1096` | `void clipboard_copy(browser_window *w);` |
| `clipboard_cut` | function | `gui/bui_shared.h:1097` | `void clipboard_cut(browser_window *w);` |
| `clipboard_from_page` | function | `gui/bui_shared.h:30` | `void clipboard_from_page(browser_window *w, const tab_page *page);` |
| `clipboard_paste` | function | `gui/bui_shared.h:1098` | `void clipboard_paste(browser_window *w);` |
| `clipboard_set` | function | `gui/bui_shared.h:29` | `void clipboard_set(browser_window *w, const char *text);` |
| `close_all_boxes` | function | `gui/bui_shared.h:499` | `void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `close_page_worker` | function | `gui/bui_shared.h:251` | `void close_page_worker(browser_window *w);` |
| `close_top_box` | function | `gui/bui_shared.h:455` | `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);` |
| `collapse_into_parent` | function | `gui/bui_shared.h:475` | `int collapse_into_parent(rc_layout *L, rc_state *s, double mt);` |
| `collect_local_storage` | function | `gui/bui_shared.h:249` | `void collect_local_storage(browser_window *w, const tab_page *page);` |
| `compute_page_js` | function | `gui/bui_shared.h:243` | `int compute_page_js(const browser_window *w);` |
| `con_at` | function | `gui/bui_shared.h:988` | `const fb_entry *con_at(const browser_window *w, size_t i);` |
| `con_count` | function | `gui/bui_shared.h:987` | `size_t con_count(const browser_window *w);` |
| `con_overflow` | function | `gui/bui_shared.h:989` | `int con_overflow(const browser_window *w);` |
| `cont_bound_box` | function | `gui/bui_shared.h:412` | `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1);` |
| `cont_gap_px` | function | `gui/bui_shared.h:407` | `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def...` |
| `cont_in_view` | function | `gui/bui_shared.h:473` | `int cont_in_view(const rd_doc *doc, int cid);` |
| `cont_next_item` | function | `gui/bui_shared.h:453` | `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e);` |
| `container_box_of` | function | `gui/bui_shared.h:389` | `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid);` |
| `content_font` | function | `gui/bui_shared.h:327` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh);` |
| `content_font_ex` | function | `gui/bui_shared.h:325` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh, int local);` |
| `content_geometry` | function | `gui/bui_shared.h:283` | `void content_geometry(const browser_window *w, double *top, double *height);` |
| `content_left` | function | `gui/bui_shared.h:288` | `double content_left(const browser_window *w);` |
| `content_margin_x` | function | `gui/bui_shared.h:285` | `double content_margin_x(const browser_window *w);` |
| `content_width` | function | `gui/bui_shared.h:286` | `double content_width(const browser_window *w);` |
| `control_atom_box` | function | `gui/bui_shared.h:598` | `int control_atom_box(const rd_doc *doc, const rd_block *b);` |
| `control_atom_width` | function | `gui/bui_shared.h:600` | `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_content_width` | function | `gui/bui_shared.h:597` | `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);` |
| `control_font` | function | `gui/bui_shared.h:602` | `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);` |
| `control_on_line` | function | `gui/bui_shared.h:599` | `int control_on_line(const rc_state *s, const rd_doc *doc, size_t i, size_t end);` |
| `control_pad` | function | `gui/bui_shared.h:601` | `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py);` |
| `css_align_to_bt` | function | `gui/bui_shared.h:379` | `int css_align_to_bt(int align_kw);` |
| `cull_band` | function | `gui/bui_shared.h:742` | `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h);` |
| `cursor_at_point` | function | `gui/bui_shared.h:838` | `int cursor_at_point(browser_window *w, double px, double py);` |
| `data_device_listener` | variable | `gui/bui_shared.h:1011` | `extern const struct wl_data_device_listener data_device_listener;` |
| `deco_listener` | variable | `gui/bui_shared.h:985` | `extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;` |
| `deepest_open_on_path` | function | `gui/bui_shared.h:504` | `int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);` |
| `def_declared_width` | function | `gui/bui_shared.h:406` | `double def_declared_width(const pv_box_def *d, double avail_w);` |
| `def_width_cap` | function | `gui/bui_shared.h:405` | `double def_width_cap(const pv_box_def *d, double avail_w);` |
| `defer_anchor_floor` | function | `gui/bui_shared.h:517` | `void defer_anchor_floor(rc_defer *d, const rc_layout *L, const rc_state *s, const rd_doc *doc, int shared);` |
| `defer_col_shrink_w` | function | `gui/bui_shared.h:546` | `double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const...` |
| `defer_flush` | function | `gui/bui_shared.h:518` | `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double...` |
| `defer_key_block` | function | `gui/bui_shared.h:510` | `int defer_key_block(const rd_block *bk);` |
| `defer_root_of` | function | `gui/bui_shared.h:590` | `int defer_root_of(const rc_layout *L, int bid);` |
| `defer_split` | function | `gui/bui_shared.h:511` | `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end, const int *outer, int nouter);` |
| `defer_wants` | function | `gui/bui_shared.h:591` | `int defer_wants(const rc_layout *L, int bid, int only_root);` |
| `deliver_fetch_result` | function | `gui/bui_shared.h:967` | `void deliver_fetch_result(browser_window *w, fetch_job *j);` |
| `dir` | type_alias | `gui/bui_shared.h:49` | `typedef struct ext_entry { char dir[PATH_MAX];` |
| `dispatch_click` | function | `gui/bui_shared.h:956` | `void dispatch_click(browser_window *w, double px, double py, int submit_node);` |
| `dispatch_js_event` | function | `gui/bui_shared.h:1013` | `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...` |
| `dispatch_key` | function | `gui/bui_shared.h:135` | `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *text);` |
| `dispatch_mouse_event` | function | `gui/bui_shared.h:1016` | `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...` |
| `do_load` | function | `gui/bui_shared.h:269` | `void do_load(browser_window *w, const char *url);` |
| `do_load_as` | function | `gui/bui_shared.h:963` | `void do_load_as(browser_window *w, const char *url, nav_cause why);` |
| `do_submit_post` | function | `gui/bui_shared.h:961` | `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...` |
| `doc_hit` | struct | `gui/bui_shared.h:923` | `` |
| `doc_hit_at` | function | `gui/bui_shared.h:938` | `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double...` |
| `doc_pane` | type_alias | `gui/bui_shared.h:922` | `typedef struct doc_pane doc_pane;` |
| `drain_fetch_results` | function | `gui/bui_shared.h:968` | `void drain_fetch_results(browser_window *w);` |
| `draw_input_row` | function | `gui/bui_shared.h:605` | `void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b, double left, double content_w, double ry...` |
| `draw_scrollbar` | function | `gui/bui_shared.h:292` | `void draw_scrollbar(cairo_t *cr, browser_window *w);` |
| `draw_slice` | function | `gui/bui_shared.h:332` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n);` |
| `drop_repl_worker` | function | `gui/bui_shared.h:252` | `void drop_repl_worker(browser_window *w);` |
| `drop_rows_past` | function | `gui/bui_shared.h:322` | `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom);` |
| `emit_replaced_row` | function | `gui/bui_shared.h:367` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const...` |
| `empty_atom_continues_line` | function | `gui/bui_shared.h:454` | `int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);` |
| `empty_atom_outer_w` | function | `gui/bui_shared.h:390` | `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk);` |
| `ensure_buffer` | function | `gui/bui_shared.h:16` | `int ensure_buffer(browser_window *w);` |
| `export_pdf` | function | `gui/bui_shared.h:817` | `void export_pdf(browser_window *w);` |
| `export_png` | function | `gui/bui_shared.h:830` | `void export_png(browser_window *w);` |
| `ext_action_clicked` | function | `gui/bui_shared.h:882` | `void ext_action_clicked(browser_window *w, size_t ext);` |
| `ext_action_count` | function | `gui/bui_shared.h:886` | `int ext_action_count(const browser_window *w);` |
| `ext_action_fill` | function | `gui/bui_shared.h:892` | `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v);` |
| `ext_action_name` | function | `gui/bui_shared.h:889` | `const char *ext_action_name(const browser_window *w, int k);` |
| `ext_action_tip` | function | `gui/bui_shared.h:894` | `int ext_action_tip(browser_window *w, lp_preview *p);` |
| `ext_bg_start` | function | `gui/bui_shared.h:871` | `void ext_bg_start(browser_window *w);` |
| `ext_bg_stop` | function | `gui/bui_shared.h:872` | `void ext_bg_stop(browser_window *w);` |
| `ext_entry` | struct | `gui/bui_shared.h:49` | `` |
| `ext_from_bg` | function | `gui/bui_shared.h:880` | `void ext_from_bg(browser_window *w);` |
| `ext_gate_set` | function | `gui/bui_shared.h:191` | `void ext_gate_set(xh_group *g);` |
| `ext_grant_active` | function | `gui/bui_shared.h:888` | `void ext_grant_active(browser_window *w, size_t ext);` |
| `ext_hdr_ask` | struct | `gui/bui_shared.h:197` | `` |
| `ext_hop` | function | `gui/bui_shared.h:217` | `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers);` |
| `ext_icon_land` | function | `gui/bui_shared.h:896` | `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf);` |
| `ext_icons_free` | function | `gui/bui_shared.h:897` | `void ext_icons_free(browser_window *w);` |
| `ext_inject_drop` | function | `gui/bui_shared.h:945` | `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);` |
| `ext_inject_lost` | function | `gui/bui_shared.h:946` | `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);` |
| `ext_menu_clicked` | function | `gui/bui_shared.h:1104` | `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);` |
| `ext_page_index` | function | `gui/bui_shared.h:948` | `size_t ext_page_index(const browser_window *w, const char *url);` |
| `ext_panel_action` | function | `gui/bui_shared.h:898` | `int ext_panel_action(const browser_window *w);` |
| `ext_panel_async` | function | `gui/bui_shared.h:909` | `void ext_panel_async(browser_window *w);` |
| `ext_panel_close` | function | `gui/bui_shared.h:900` | `void ext_panel_close(browser_window *w);` |
| `ext_panel_cursor` | function | `gui/bui_shared.h:916` | `int ext_panel_cursor(const browser_window *w);` |
| `ext_panel_deliver` | function | `gui/bui_shared.h:907` | `int ext_panel_deliver(browser_window *w, fetch_job *j);` |
| `ext_panel_editing` | function | `gui/bui_shared.h:915` | `int ext_panel_editing(const browser_window *w);` |
| `ext_panel_event` | function | `gui/bui_shared.h:902` | `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);` |
| `ext_panel_fd` | function | `gui/bui_shared.h:908` | `int ext_panel_fd(const browser_window *w);` |
| `ext_panel_key` | function | `gui/bui_shared.h:914` | `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);` |

Next: [SYMBOLS_p5.md](SYMBOLS_p5.md)
