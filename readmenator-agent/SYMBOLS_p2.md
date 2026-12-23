# Symbols (page 2 of 34)
Previous: [SYMBOLS.md](SYMBOLS.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `mix_rgb` | function | `gui/bui_chrome.c:899` | `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)` |
| `paint_action` | function | `gui/bui_chrome.c:565` | `static void paint_action(cairo_t *cr, const bui_chrome_view *v, int i)` |
| `paint_badge` | function | `gui/bui_chrome.c:503` | `static void paint_badge(cairo_t *cr, chl_rect r, const char *text, unsigned bg, unsigned fg)` |
| `paint_find_field` | function | `gui/bui_chrome.c:777` | `static void paint_find_field(cairo_t *cr, const bui_find_view *v)` |
| `paint_icon` | function | `gui/bui_chrome.c:534` | `static void paint_icon(cairo_t *cr, chl_rect r, cairo_surface_t *s, double alpha)` |
| `paint_identity` | function | `gui/bui_chrome.c:220` | `static void paint_identity(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_letter` | function | `gui/bui_chrome.c:548` | `static void paint_letter(cairo_t *cr, const bui_chrome_view *v, chl_rect r, const char *nm, doubl...` |
| `paint_offer` | function | `gui/bui_chrome.c:302` | `static void paint_offer(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_star` | function | `gui/bui_chrome.c:280` | `static void paint_star(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_tabstrip` | function | `gui/bui_chrome.c:666` | `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_toolbar` | function | `gui/bui_chrome.c:581` | `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_url` | function | `gui/bui_chrome.c:408` | `static void paint_url(cairo_t *cr, const bui_chrome_view *v)` |
| `rcx` | function | `gui/bui_chrome.c:66` | `static double rcx(chl_rect r)` |
| `rcy` | function | `gui/bui_chrome.c:67` | `static double rcy(chl_rect r)` |
| `round_button` | function | `gui/bui_chrome.c:482` | `static void round_button(cairo_t *cr, const bui_chrome_view *v, chl_rect r, chl_part part,       ...` |
| `set_argb` | function | `gui/bui_chrome.c:498` | `static void set_argb(cairo_t *cr, unsigned c)` |
| `set_rgba` | function | `gui/bui_chrome.c:57` | `static void set_rgba(cairo_t *cr, ui_rgb c, double a)` |
| `show_n` | function | `gui/bui_chrome.c:349` | `static void show_n(cairo_t *cr, const char *s, size_t n)` |
| `spinner` | function | `gui/bui_chrome.c:123` | `static void spinner(cairo_t *cr, ui_rgb c, double cx, double cy, double phase)` |
| `star_path` | function | `gui/bui_chrome.c:269` | `static void star_path(cairo_t *cr, double cx, double cy, double ro)` |
| `tab_path` | function | `gui/bui_chrome.c:48` | `static void tab_path(cairo_t *cr, chl_rect t, double r)` |
| `tab_title` | function | `gui/bui_chrome.c:601` | `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,                       d...` |
| `text_in` | function | `gui/bui_chrome.c:918` | `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top, ...` |
| `text_w` | function | `gui/bui_chrome.c:339` | `static double text_w(cairo_t *cr, const char *s, size_t n)` |
| `tone_rgb` | function | `gui/bui_chrome.c:907` | `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)` |
| `url_text_end` | function | `gui/bui_chrome.c:323` | `static double url_text_end(const bui_chrome_view *v)` |
| `utf8_next` | function | `gui/bui_chrome.c:332` | `static size_t utf8_next(const char *s, size_t n, size_t i)` |
| `clamp_lines` | function | `gui/bui_clamp.c:55` | `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right)` |
| `drop_rows_past` | function | `gui/bui_clamp.c:80` | `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom)` |
| `stack` | function | `gui/bui_clamp.c:6` | `* box stack (close_top_box) and a flex/grid item (layout_container) -- come through here. */  #in...` |
| `TABLE` | function | `gui/bui_container.c:13` | `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...` |
| `_GNU_SOURCE` | macro | `gui/bui_container.c:6` | `#define _GNU_SOURCE` |
| `axis` | function | `gui/bui_container.c:696` | `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...` |
| `block_is_oof` | function | `gui/bui_container.c:25` | `static int block_is_oof(const rd_doc *doc, const rd_block *bk)` |
| `box` | function | `gui/bui_container.c:1366` | `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...` |
| `box_inner_h` | function | `gui/bui_container.c:167` | `static double box_inner_h(const pv_box_def *cbd, double content_w)` |
| `builds` | function | `gui/bui_container.c:1135` | `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);` |
| `cell_declared` | function | `gui/bui_container.c:231` | `static int cell_declared(const rd_doc *doc, const item_sides *sd, tl_cell *cell)` |
| `cont_next_item` | function | `gui/bui_container.c:200` | `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)` |
| `container_fixed_h` | function | `gui/bui_container.c:139` | `static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w, doub...` |
| `container_inner_h` | function | `gui/bui_container.c:132` | `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)` |
| `container_inner_h` | function | `gui/bui_container.c:1572` | `container_inner_h(doc, ncd, content_w) <= 0.0)` |
| `descriptor` | function | `gui/bui_container.c:918` | `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);` |
| `flow` | function | `gui/bui_container.c:1244` | `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...` |
| `grid_item_sizes` | function | `gui/bui_container.c:406` | `static void grid_item_sizes(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_do...` |
| `grow_item_sizes` | function | `gui/bui_container.c:152` | `static void grow_item_sizes(rc_grow_item *gi, const pv_box_def *d, double edge, double H, int basis)` |
| `grow_record` | function | `gui/bui_container.c:1683` | `grow_record(L, &(rc_grow_cont)` |
| `item_vmargins` | function | `gui/bui_container.c:109` | `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,           ...` |
| `items` | function | `gui/bui_container.c:1402` | `* items (Flexbox 4.2);` |
| `layout_container` | function | `gui/bui_container.c:540` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,                        ...` |
| `layout_table` | function | `gui/bui_container.c:420` | `static void layout_table(cairo_t *cr, const browser_window *w, rc_layout *L,                     ...` |
| `own` | function | `gui/bui_container.c:1287` | `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...` |
| `row` | function | `gui/bui_container.c:374` | `* the row (CSS 2.1 17.5.3), only the content moved by dy. boxes are the ones opened in the item. ...` |
| `struct` | function | `gui/bui_container.c:909` | `* struct (0 = auto);` |
| `table_item_slot` | function | `gui/bui_container.c:217` | `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` |
| `table_solve` | function | `gui/bui_container.c:278` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,                     ...` |
| `table_solve_fixed` | function | `gui/bui_container.c:247` | `static double table_solve_fixed(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `_GNU_SOURCE` | macro | `gui/bui_control.c:6` | `#define _GNU_SOURCE` |
| `button_box_width` | function | `gui/bui_control.c:102` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,                      ...` |
| `button_label` | function | `gui/bui_control.c:97` | `static const char *button_label(const rd_block *b)` |
| `control_atom_box` | function | `gui/bui_control.c:113` | `int control_atom_box(const rd_doc *doc, const rd_block *b)` |
| `control_atom_width` | function | `gui/bui_control.c:147` | `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,               ...` |
| `control_content_width` | function | `gui/bui_control.c:123` | `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avai...` |
| `control_font` | function | `gui/bui_control.c:86` | `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)` |
| `control_pad` | function | `gui/bui_control.c:62` | `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)` |
| `field_chars_width` | function | `gui/bui_control.c:41` | `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b)` |
| `field_paint` | function | `gui/bui_control.c:534` | `field_paint(cr, w, b, focused, author_face,                 (field_box)` |
| `field_text_height` | function | `gui/bui_control.c:56` | `double field_text_height(const rd_block *b, double line_h)` |
| `input_box_width` | function | `gui/bui_control.c:11` | `double input_box_width(double content_w)` |
| `input_field_width` | function | `gui/bui_control.c:32` | `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b,                ...` |
| `paint_button_face` | function | `gui/bui_control.c:198` | `static void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,          ...` |
| `paint_tick` | function | `gui/bui_control.c:159` | `static void paint_tick(cairo_t *cr, const ui_theme *th, int dark, int radio, int checked, int foc...` |
| `select_box_width` | function | `gui/bui_control.c:69` | `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)` |
| `set_rgb` | function | `gui/bui_control.c:243` | `else set_rgb(cr, (ui_rgb)` |
| `set_rgb` | function | `gui/bui_control.c:296` | `else set_rgb(cr, (ui_rgb)` |
| `_GNU_SOURCE` | macro | `gui/bui_defer.c:6` | `#define _GNU_SOURCE` |
| `beside` | function | `gui/bui_defer.c:172` | `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...` |
| `block_in_table_caption` | function | `gui/bui_defer.c:16` | `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` |
| `box_floats` | function | `gui/bui_defer.c:396` | `static int box_floats(const rd_doc *doc, int bid)` |
| `defer_append` | function | `gui/bui_defer.c:218` | `static int defer_append(rc_defer *d, int key, int side,                         int ml, int mlpct...` |
| `defer_col_shrink_w` | function | `gui/bui_defer.c:324` | `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `defer_flush` | function | `gui/bui_defer.c:436` | `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,                         rc_s...` |
| `defer_key_block` | function | `gui/bui_defer.c:31` | `int defer_key_block(const rd_block *bk)` |
| `defer_split` | function | `gui/bui_defer.c:63` | `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,                        ...` |
| `float_content_w` | function | `gui/bui_defer.c:303` | `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w)` |
| `float_founder_edges` | function | `gui/bui_defer.c:282` | `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` |
| `run_width_in_float` | function | `gui/bui_defer.c:371` | `int run_width_in_float(const rd_doc *doc, const rd_block *b)` |
| `runs_take_room` | function | `gui/bui_defer.c:310` | `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)` |
| `width` | function | `gui/bui_defer.c:466` | `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...` |
| `x` | function | `gui/bui_defer.c:518` | `* reported x is already the BORDER x (the §7c.2 rule);` |
| `_GNU_SOURCE` | macro | `gui/bui_docflow.c:6` | `#define _GNU_SOURCE` |
| `approximation` | function | `gui/bui_docflow.c:39` | `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */ static void oof_s...` |
| `blit_image_box` | function | `gui/bui_docflow.c:559` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,                         ...` |
| `count` | function | `gui/bui_docflow.c:17` | `* the box count (a hostile parent cycle terminates). */ static int oof_depth(const rd_doc *doc, s...` |
| `defer_root_of` | function | `gui/bui_docflow.c:542` | `int defer_root_of(const rc_layout *L, int bid)` |
| `defer_wants` | function | `gui/bui_docflow.c:550` | `int defer_wants(const rc_layout *L, int bid, int only_root)` |
| `it` | function | `gui/bui_docflow.c:210` | `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);` |
| `margin` | function | `gui/bui_docflow.c:258` | `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...` |
| `one` | function | `gui/bui_docflow.c:441` | `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...` |
| `page` | function | `gui/bui_docflow.c:312` | `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no  * in-flo...` |
| `paint_image_row` | function | `gui/bui_docflow.c:658` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,                        ...` |
| `position_boxes` | function | `gui/bui_docflow.c:346` | `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,               ...` |
| `position_doc` | function | `gui/bui_docflow.c:328` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w,                        ...` |
| `LOAD_BAR_H` | macro | `gui/bui_events.c:10` | `#define LOAD_BAR_H` |
| `LOAD_SHIMMER_MS` | macro | `gui/bui_events.c:12` | `#define LOAD_SHIMMER_MS` |
| `LOAD_SHIMMER_W` | macro | `gui/bui_events.c:11` | `#define LOAD_SHIMMER_W` |
| `LOAD_TEXT_AFTER_MS` | macro | `gui/bui_events.c:13` | `#define LOAD_TEXT_AFTER_MS` |
| `_GNU_SOURCE` | macro | `gui/bui_events.c:6` | `#define _GNU_SOURCE` |
| `adopt_document` | function | `gui/bui_events.c:110` | `static void adopt_document(browser_window *w, fetch_job *j)` |
| `chrome_view_fill` | function | `gui/bui_events.c:682` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,               ...` |
| `deco_configure` | function | `gui/bui_events.c:992` | `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)` |
| `deliver_fetch_result` | function | `gui/bui_events.c:222` | `void deliver_fetch_result(browser_window *w, fetch_job *j)` |
| `drain_fetch_results` | function | `gui/bui_events.c:337` | `void drain_fetch_results(browser_window *w)` |
| `draw_findbar` | function | `gui/bui_events.c:763` | `static void draw_findbar(cairo_t *cr, browser_window *w)` |
| `draw_hover_url` | function | `gui/bui_events.c:595` | `static double draw_hover_url(cairo_t *cr, browser_window *w)` |
| `draw_load_bar` | function | `gui/bui_events.c:568` | `static void draw_load_bar(cairo_t *cr, browser_window *w)` |
| `draw_menu` | function | `gui/bui_events.c:553` | `static void draw_menu(cairo_t *cr, browser_window *w)` |
| `draw_omnibox` | function | `gui/bui_events.c:728` | `static void draw_omnibox(cairo_t *cr, browser_window *w)` |
| `draw_site_panel` | function | `gui/bui_events.c:667` | `static void draw_site_panel(cairo_t *cr, browser_window *w)` |
| `draw_toast` | function | `gui/bui_events.c:615` | `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)` |
| `ensure_download_dir` | function | `gui/bui_events.c:24` | `static int ensure_download_dir(char *out, size_t outsz)` |
| `ext_navigation_stopped` | function | `gui/bui_events.c:193` | `static void ext_navigation_stopped(browser_window *w, fetch_job *j)` |
| `it` | function | `gui/bui_events.c:315` | `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);` |
| `menu_activate` | function | `gui/bui_events.c:523` | `void menu_activate(browser_window *w, int row, am_part part)` |
| `menu_checked_bits` | function | `gui/bui_events.c:511` | `static unsigned menu_checked_bits(const browser_window *w)` |
| `open_site_panel` | function | `gui/bui_events.c:503` | `void open_site_panel(browser_window *w)` |
| `over` | function | `gui/bui_events.c:211` | `* extension that took it over (a script manager opening its install page) shows what it did. */ if (j->ext_block !=...` |
| `page_identity` | function | `gui/bui_events.c:641` | `static chl_identity page_identity(const browser_window *w)` |
| `paint` | function | `gui/bui_events.c:778` | `static void paint(browser_window *w)` |
| `paint_chrome` | function | `gui/bui_events.c:716` | `static void paint_chrome(cairo_t *cr, browser_window *w)` |
| `preview_drop` | function | `gui/bui_events.c:145` | `void preview_drop(browser_window *w)` |
| `preview_step` | function | `gui/bui_events.c:151` | `int preview_step(browser_window *w, uint64_t now)` |
| `redraw` | function | `gui/bui_events.c:893` | `void redraw(browser_window *w)` |
| `reopen_closed_tab` | function | `gui/bui_events.c:496` | `void reopen_closed_tab(browser_window *w)` |
| `resizes` | function | `gui/bui_events.c:969` | `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);` |
| `save_current_page` | function | `gui/bui_events.c:94` | `void save_current_page(browser_window *w)` |
| `save_deliver` | function | `gui/bui_events.c:320` | `static int save_deliver(browser_window *w, const fetch_job *j)` |
| `save_download` | function | `gui/bui_events.c:61` | `static void save_download(browser_window *w, const char *url, const char *bytes,                 ...` |
| `show_preview` | function | `gui/bui_events.c:131` | `static void show_preview(browser_window *w, fetch_job *j)` |
| `site_panel_act` | function | `gui/bui_events.c:675` | `void site_panel_act(browser_window *w, sp_action a)` |
| `site_panel_now` | function | `gui/bui_events.c:647` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` |
| `submit_form_now` | function | `gui/bui_events.c:418` | `void submit_form_now(browser_window *w, const rd_block *rep)` |
| `toggle_choice` | function | `gui/bui_events.c:385` | `void toggle_choice(browser_window *w, const rd_block *ctl)` |
| `toggle_reader` | function | `gui/bui_events.c:485` | `void toggle_reader(browser_window *w)` |
| `toplevel_close` | function | `gui/bui_events.c:983` | `static void toplevel_close(void *data, struct xdg_toplevel *t)` |
| `toplevel_configure` | function | `gui/bui_events.c:961` | `static void toplevel_configure(void *data, struct xdg_toplevel *t,                               ...` |
| `wl_array_for_each` | function | `gui/bui_events.c:977` | `wl_array_for_each(st, states)` |
| `wm_base_ping` | function | `gui/bui_events.c:947` | `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)` |
| `write_file_atomic` | function | `gui/bui_events.c:39` | `static int write_file_atomic(const char *path, const void *bytes, size_t len)` |
| `xdg_surface_configure` | function | `gui/bui_events.c:953` | `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `_GNU_SOURCE` | macro | `gui/bui_export.c:6` | `#define _GNU_SOURCE` |
| `blit_frame_box` | function | `gui/bui_export.c:466` | `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh)` |
| `caller` | function | `gui/bui_export.c:719` | `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the  * out_path ve...` |
| `ensure_bg_slots` | function | `gui/bui_export.c:559` | `static void ensure_bg_slots(browser_window *w)` |
| `ensure_image_slots` | function | `gui/bui_export.c:529` | `static int ensure_image_slots(browser_window *w)` |
| `export_pdf` | function | `gui/bui_export.c:142` | `void export_pdf(browser_window *w)` |
| `export_png` | function | `gui/bui_export.c:685` | `void export_png(browser_window *w)` |
| `fill_frame_slot` | function | `gui/bui_export.c:483` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,                       ...` |
| `first` | function | `gui/bui_export.c:195` | `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);` |
| `frame_image_land` | function | `gui/bui_export.c:616` | `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)` |
| `frame_view_size` | function | `gui/bui_export.c:455` | `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)` |
| `image_fill` | function | `gui/bui_export.c:590` | `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,      ...` |
| `images_land` | function | `gui/bui_export.c:628` | `void images_land(browser_window *w)` |
| `in` | function | `gui/bui_export.c:868` | `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);` |
| `live_frame_view` | function | `gui/bui_export.c:439` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,              ...` |
| `origin` | function | `gui/bui_export.c:798` | `* top_url is the page origin (https or file://);` |
| `paint_doc_layout` | function | `gui/bui_export.c:283` | `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin,  ...` |
| `paint_doc_surface` | function | `gui/bui_export.c:316` | `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,   ...` |
| `paint_png_deferred` | function | `gui/bui_export.c:251` | `static void paint_png_deferred(void *ctx, int root)` |
| `paint_png_inflow` | function | `gui/bui_export.c:197` | `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` |
| `print_layout` | function | `gui/bui_export.c:863` | `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)` |
| `refresh_canvas_slots` | function | `gui/bui_export.c:511` | `void refresh_canvas_slots(browser_window *w)` |
| `refresh_frame_images` | function | `gui/bui_export.c:668` | `void refresh_frame_images(browser_window *w)` |
| `render_doc_images` | function | `gui/bui_export.c:802` | `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,               ...` |
| `render_frame_surface` | function | `gui/bui_export.c:384` | `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,      ...` |
| `repaint_frames_of` | function | `gui/bui_export.c:655` | `void repaint_frames_of(browser_window *w, const void *engine)` |
| `ui_dump_layout` | function | `gui/bui_export.c:908` | `ui_status ui_dump_layout(const rd_doc *doc)` |
| `ui_persisted_prefs` | function | `gui/bui_export.c:180` | `int ui_persisted_prefs(prefs_state *out)` |
| `ui_render_pdf_images` | function | `gui/bui_export.c:847` | `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png` | function | `gui/bui_export.c:742` | `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` |
| `ui_render_png_frames` | function | `gui/bui_export.c:841` | `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png_images` | function | `gui/bui_export.c:835` | `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_viewport_w` | function | `gui/bui_export.c:191` | `int ui_render_viewport_w(void)` |
| `write_doc_pdf` | function | `gui/bui_export.c:26` | `static long write_doc_pdf(browser_window *w, const char *path)` |
| `write_doc_png` | function | `gui/bui_export.c:372` | `static long write_doc_png(browser_window *w, const char *path)` |
| `deliver` | function | `gui/bui_ext.c:375` | `static void deliver(browser_window *w, xm_delivery *d)` |
| `ext_action_clicked` | function | `gui/bui_ext.c:234` | `void ext_action_clicked(browser_window *w, size_t ext)` |
| `ext_bg_start` | function | `gui/bui_ext.c:48` | `void ext_bg_start(browser_window *w)` |
| `ext_bg_stop` | function | `gui/bui_ext.c:84` | `void ext_bg_stop(browser_window *w)` |
| `ext_from_bg` | function | `gui/bui_ext.c:423` | `void ext_from_bg(browser_window *w)` |
| `ext_grant_active` | function | `gui/bui_ext.c:445` | `void ext_grant_active(browser_window *w, size_t ext)` |
| `ext_inject_drop` | function | `gui/bui_ext.c:162` | `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len)` |
| `ext_inject_lost` | function | `gui/bui_ext.c:171` | `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len)` |
| `ext_menu_clicked` | function | `gui/bui_ext.c:243` | `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c)` |
| `ext_route_page` | function | `gui/bui_ext.c:396` | `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,          ...` |
| `ext_storage_flush` | function | `gui/bui_ext.c:30` | `int ext_storage_flush(browser_window *w, uint64_t now, int force)` |
| `ext_tabs_sync` | function | `gui/bui_ext.c:200` | `void ext_tabs_sync(browser_window *w)` |
| `ext_window_gone` | function | `gui/bui_ext.c:452` | `void ext_window_gone(browser_window *w, uint32_t uid)` |
| `inject_answer` | function | `gui/bui_ext.c:101` | `static void inject_answer(browser_window *w, xj_done *d)` |
| `inject_gone` | function | `gui/bui_ext.c:111` | `static void inject_gone(browser_window *w, uint32_t uid, uint64_t id)` |
| `is_tabs_call` | function | `gui/bui_ext.c:256` | `static int is_tabs_call(const char *d, size_t len)` |
| `notices` | function | `gui/bui_ext.c:389` | `static void notices(browser_window *w, const xm_req *g, size_t n)` |
| `post_own_pages` | function | `gui/bui_ext.c:185` | `static void post_own_pages(browser_window *w, uint16_t ext, const char *m, size_t len)` |
| `storage_restore` | function | `gui/bui_ext.c:16` | `static void storage_restore(browser_window *w, size_t i)` |
| `tab_action` | function | `gui/bui_ext.c:281` | `static void tab_action(browser_window *w, uint16_t ext, const xa_result *f)` |
| `trace` | function | `gui/bui_ext.c:179` | `static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len)` |
| `box_alpha_now` | function | `gui/bui_fade.c:11` | `double box_alpha_now(const pv_box_def *def, uint64_t elapsed_ms)` |
| `box_filters` | function | `gui/bui_fade.c:68` | `static int box_filters(const pv_box_def *def)` |
| `bui_group_begin` | function | `gui/bui_fade.c:78` | `int bui_group_begin(cairo_t *cr, browser_window *w, int bid)` |
| `bui_group_end` | function | `gui/bui_fade.c:89` | `void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx,                   ...` |
| `doc_blends` | function | `gui/bui_fade.c:57` | `static int doc_blends(browser_window *w)` |
| `fade_chain` | function | `gui/bui_fade.c:100` | `static double fade_chain(browser_window *w, int box, int stop)` |
| `fade_open` | function | `gui/bui_fade.c:118` | `static int fade_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)` |
| `flow_group_close` | function | `gui/bui_fade.c:165` | `void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f)` |
| `flow_group_open` | function | `gui/bui_fade.c:127` | `int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)` |
| `flow_group_open_self` | function | `gui/bui_fade.c:133` | `int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f)` |
| `flow_root_open` | function | `gui/bui_fade.c:140` | `int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f)` |
| `flow_row_close` | function | `gui/bui_fade.c:172` | `void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f)` |
| `flow_row_open` | function | `gui/bui_fade.c:150` | `int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, ...` |
| `ALIVE` | function | `gui/bui_fetch.c:1053` | `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...` |
| `_GNU_SOURCE` | macro | `gui/bui_fetch.c:6` | `#define _GNU_SOURCE` |
| `addon_launch` | function | `gui/bui_fetch.c:284` | `nt_token *addon_launch(browser_window *w, const char *url)` |
| `close_page_worker` | function | `gui/bui_fetch.c:737` | `void close_page_worker(browser_window *w)` |
| `collect_local_storage` | function | `gui/bui_fetch.c:689` | `void collect_local_storage(browser_window *w, const tab_page *page)` |
| `compute_page_js` | function | `gui/bui_fetch.c:619` | `int compute_page_js(const browser_window *w)` |
| `drop_repl_worker` | function | `gui/bui_fetch.c:743` | `void drop_repl_worker(browser_window *w)` |
| `ext_page_index` | function | `gui/bui_fetch.c:646` | `size_t ext_page_index(const browser_window *w, const char *url)` |
| `fetch_decode_image` | function | `gui/bui_fetch.c:296` | `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,     ...` |
| `fetch_decode_image_now` | function | `gui/bui_fetch.c:333` | `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch, ...` |
| `fetch_job_cancelled` | function | `gui/bui_fetch.c:49` | `static int fetch_job_cancelled(void *ctx)` |
| `fetch_job_free` | function | `gui/bui_fetch.c:19` | `void fetch_job_free(fetch_job *j)` |
| `fetch_job_phase` | function | `gui/bui_fetch.c:55` | `static void fetch_job_phase(void *ctx, sf_xfer_phase phase, int64_t now, int64_t total)` |
| `fetch_launch` | function | `gui/bui_fetch.c:267` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,                       ...` |
| `fetch_thread` | function | `gui/bui_fetch.c:63` | `static void *fetch_thread(void *arg)` |
| `fill_canvas_slot` | function | `gui/bui_fetch.c:399` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` |
| `fonts_drop` | function | `gui/bui_fetch.c:897` | `void fonts_drop(pgl_fonts *f)` |
| `fonts_sync` | function | `gui/bui_fetch.c:906` | `void fonts_sync(browser_window *w)` |
| `frame_image_ask` | function | `gui/bui_fetch.c:424` | `static void frame_image_ask(browser_window *w, const char *href)` |
| `gui_load_free` | function | `gui/bui_fetch.c:780` | `void gui_load_free(gui_load *g)` |
| `gui_load_new` | function | `gui/bui_fetch.c:794` | `static gui_load *gui_load_new(browser_window *w, char *html, size_t len, const char *top)` |
| `gui_seed_extensions` | function | `gui/bui_fetch.c:652` | `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup)` |
| `gui_viewport_w` | function | `gui/bui_fetch.c:755` | `int gui_viewport_w(const browser_window *w)` |
| `identity_load` | function | `gui/bui_fetch.c:1256` | `void identity_load(browser_window *w)` |
| `image_ask` | function | `gui/bui_fetch.c:437` | `void image_ask(browser_window *w, const char *href, int *state)` |
| `is_canvas_href` | function | `gui/bui_fetch.c:395` | `int is_canvas_href(const char *href)` |
| `is_frame_href` | function | `gui/bui_fetch.c:392` | `int is_frame_href(const char *href)` |
| `launch` | function | `gui/bui_fetch.c:196` | `static int launch(browser_window *w, const char *url, const sf_config *cfg,                      ...` |
| `live_close` | function | `gui/bui_fetch.c:697` | `static void live_close(page_live *l)` |
| `live_release` | function | `gui/bui_fetch.c:730` | `void live_release(page_live *l)` |
| `load_images` | function | `gui/bui_fetch.c:451` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,             ...` |
| `memo_surface_free` | function | `gui/bui_fetch.c:295` | `void memo_surface_free(void *v)` |
| `nav_supersede` | function | `gui/bui_fetch.c:188` | `void nav_supersede(browser_window *w)` |
| `page_images` | function | `gui/bui_fetch.c:417` | `static il_loader *page_images(browser_window *w)` |
| `page_js_host_allowlisted` | function | `gui/bui_fetch.c:613` | `int page_js_host_allowlisted(const browser_window *w)` |
| `page_wc` | function | `gui/bui_fetch.c:633` | `wc_caps page_wc(const browser_window *w)` |
| `panel_launch` | function | `gui/bui_fetch.c:869` | `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int v...` |
| `post_preview` | function | `gui/bui_fetch.c:1096` | `static void post_preview(void *ctx, char *title, pv_view *view)` |
| `records` | function | `gui/bui_fetch.c:3` | `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...` |
| `render_current` | function | `gui/bui_fetch.c:1147` | `void render_current(browser_window *w)` |
| `render_current_ex` | function | `gui/bui_fetch.c:1083` | `void render_current_ex(browser_window *w, int allow_js_nav)` |
| `save_url_as` | function | `gui/bui_fetch.c:273` | `void save_url_as(browser_window *w, const char *url)` |
| `schedule_js_tick` | function | `gui/bui_fetch.c:769` | `void schedule_js_tick(browser_window *w, int next_ms)` |
| `seed_local_storage` | function | `gui/bui_fetch.c:674` | `void seed_local_storage(browser_window *w, tab *t, int trusted)` |
| `show_busy` | function | `gui/bui_fetch.c:1180` | `void show_busy(browser_window *w)` |
| `show_fetch_error` | function | `gui/bui_fetch.c:1189` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss,                          ...` |
| `show_images` | function | `gui/bui_fetch.c:951` | `void show_images(browser_window *w)` |
| `stage_launch` | function | `gui/bui_fetch.c:861` | `static int stage_launch(browser_window *w, fetch_job *j)` |
| `stage_thread` | function | `gui/bui_fetch.c:848` | `static void *stage_thread(void *arg)` |
| `string` | function | `gui/bui_fetch.c:539` | `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...` |
| `toggle` | function | `gui/bui_fetch.c:602` | `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...` |
| `wc_derive` | function | `gui/bui_fetch.c:634` | `return wc_derive((wc_input)` |
| `window` | function | `gui/bui_fetch.c:807` | `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...` |
| `FLD_CARET_W` | macro | `gui/bui_field.c:16` | `#define FLD_CARET_W` |
| `FLD_GUESS` | macro | `gui/bui_field.c:18` | `#define FLD_GUESS` |
| `FLD_MASK` | macro | `gui/bui_field.c:19` | `#define FLD_MASK` |
| `FLD_MASK_LEN` | macro | `gui/bui_field.c:20` | `#define FLD_MASK_LEN` |
| `FLD_SEL_ALPHA` | macro | `gui/bui_field.c:21` | `#define FLD_SEL_ALPHA` |
| `FLD_SLOP` | macro | `gui/bui_field.c:17` | `#define FLD_SLOP` |
| `_GNU_SOURCE` | macro | `gui/bui_field.c:6` | `#define _GNU_SOURCE` |
| `break_rows` | function | `gui/bui_field.c:79` | `static size_t *break_rows(cairo_t *cr, const char *t, size_t len, double maxw, size_t *n)` |
| `byte_at` | function | `gui/bui_field.c:135` | `static size_t byte_at(cairo_t *cr, const char *t, size_t n, double x)` |
| `drag_to` | function | `gui/bui_field.c:507` | `static void drag_to(browser_window *w, ui_input_state *st, size_t pos)` |
| `edited` | function | `gui/bui_field.c:367` | `static void edited(browser_window *w, ui_input_state *st, const char *what)` |
| `em_of` | function | `gui/bui_field.c:99` | `static double em_of(cairo_t *cr)` |
| `field_cut` | function | `gui/bui_field.c:389` | `void field_cut(browser_window *w)` |
| `field_focused` | function | `gui/bui_field.c:35` | `ui_input_state *field_focused(const browser_window *w)` |
| `field_key` | function | `gui/bui_field.c:439` | `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)` |
| `field_motion` | function | `gui/bui_field.c:546` | `int field_motion(browser_window *w, double x, double y)` |
| `field_paint` | function | `gui/bui_field.c:296` | `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face,...` |
| `field_paste` | function | `gui/bui_field.c:373` | `int field_paste(browser_window *w, const char *text, size_t len)` |
| `field_press` | function | `gui/bui_field.c:518` | `void field_press(browser_window *w, double x, double y, int shift)` |
| `field_release` | function | `gui/bui_field.c:556` | `void field_release(browser_window *w)` |
| `field_select_all` | function | `gui/bui_field.c:400` | `void field_select_all(browser_window *w)` |
| `field_selected` | function | `gui/bui_field.c:382` | `char *field_selected(const browser_window *w)` |
| `field_state_free` | function | `gui/bui_field.c:23` | `void field_state_free(ui_input_state *st)` |
| `field_states_free` | function | `gui/bui_field.c:30` | `void field_states_free(ui_input_state *st, size_t n)` |
| `field_wheel` | function | `gui/bui_field.c:562` | `int field_wheel(browser_window *w, double x, double y, double dy)` |
| `fit` | function | `gui/bui_field.c:42` | `static size_t fit(cairo_t *cr, const char *t, size_t n, double maxw)` |
| `in_view` | function | `gui/bui_field.c:203` | `static double in_view(double scroll, double at, double size, double view, double total)` |
| `mask_of` | function | `gui/bui_field.c:145` | `static char *mask_of(const char *t, size_t len)` |
| `mask_pos` | function | `gui/bui_field.c:155` | `static size_t mask_pos(const char *t, size_t len, size_t pos)` |
| `next_row` | function | `gui/bui_field.c:65` | `static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, double maxw)` |
| `paint_area` | function | `gui/bui_field.c:210` | `static void paint_area(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...` |
| `paint_caret` | function | `gui/bui_field.c:195` | `static void paint_caret(cairo_t *cr, const browser_window *w, const rd_block *b, double x, double...` |
| `paint_line` | function | `gui/bui_field.c:247` | `static void paint_line(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...` |
| `paint_placeholder` | function | `gui/bui_field.c:274` | `static void paint_placeholder(cairo_t *cr, const browser_window *w, const rd_block *b, int author...` |
| `paint_selection` | function | `gui/bui_field.c:188` | `static void paint_selection(cairo_t *cr, const browser_window *w, double x0, double x1, double y,...` |
| `pick` | function | `gui/bui_field.c:499` | `static void pick(tf_field *f, int unit, size_t pos)` |
| `pos_under` | function | `gui/bui_field.c:320` | `static size_t pos_under(browser_window *w, ui_input_state *st, double x, double y)` |
| `row_edge` | function | `gui/bui_field.c:430` | `static void row_edge(ui_input_state *st, int dir, int extend)` |
| `row_end` | function | `gui/bui_field.c:127` | `static size_t row_end(const ui_input_state *st, size_t i)` |
| `row_of` | function | `gui/bui_field.c:116` | `static size_t row_of(const ui_input_state *st, size_t pos)` |
| `rows_ready` | function | `gui/bui_field.c:105` | `static int rows_ready(cairo_t *cr, ui_input_state *st, double maxw)` |
| `set_placeholder_color` | function | `gui/bui_field.c:181` | `static void set_placeholder_color(cairo_t *cr, const browser_window *w, const rd_block *b, int au...` |
| `set_text_color` | function | `gui/bui_field.c:175` | `static void set_text_color(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face)` |
| `tell` | function | `gui/bui_field.c:356` | `static void tell(browser_window *w, const ui_input_state *st, const char *key, int code, int edited)` |
| `unmask_pos` | function | `gui/bui_field.c:161` | `static size_t unmask_pos(const char *t, size_t len, size_t shown)` |
| `utf16_units` | function | `gui/bui_field.c:345` | `static int utf16_units(const char *s, size_t n)` |
| `vertical` | function | `gui/bui_field.c:409` | `static void vertical(browser_window *w, ui_input_state *st, long lines, int extend)` |
| `FLOW_WHOLE_MAX` | macro | `gui/bui_flow.c:152` | `#define FLOW_WHOLE_MAX` |
| `_GNU_SOURCE` | macro | `gui/bui_flow.c:6` | `#define _GNU_SOURCE` |
| `atom_line_edge` | function | `gui/bui_flow.c:20` | `static double atom_line_edge(const rc_layout *L, const rc_state *s, double edge)` |
| `bare_tick` | function | `gui/bui_flow.c:618` | `static int bare_tick(const rd_block *b)` |
| `block_text_style` | function | `gui/bui_flow.c:1091` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,            ...` |
| `box` | function | `gui/bui_flow.c:995` | `* declared intrinsic size reserves that box (broken-image parity);` |
| `closing_side` | function | `gui/bui_flow.c:63` | `static double closing_side(const rc_state *s, int block_id)` |
| `control_height` | function | `gui/bui_flow.c:623` | `static double control_height(const rd_doc *doc, const rd_block *b, const cairo_font_extents_t *fe...` |
| `css_replaced_box` | function | `gui/bui_flow.c:896` | `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,                ...` |
| `emit_replaced_row` | function | `gui/bui_flow.c:1065` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,                       r...` |
| `emit_replaced_row_at` | function | `gui/bui_flow.c:941` | `static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,              ...` |
| `fit_piece` | function | `gui/bui_flow.c:92` | `static size_t fit_piece(cairo_t *cr, const rc_frag *w, double budget, int force, int keep_all, do...` |
| `flow_piece` | function | `gui/bui_flow.c:134` | `static void flow_piece(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, cairo_font_ext...` |
| `flow_text` | function | `gui/bui_flow.c:190` | `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,                ...` |
| `flow_text_block` | function | `gui/bui_flow.c:1137` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,                         ...` |
| `hang_marker` | function | `gui/bui_flow.c:1104` | `static size_t hang_marker(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const rd_bl...` |
| `ibx_advance` | function | `gui/bui_flow.c:53` | `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` |
| `inlines` | function | `gui/bui_flow.c:732` | `* next run may also be a replaced element without its own break: consecutive  * atomic inlines (`...` |
| `input_inline_eligible` | function | `gui/bui_flow.c:605` | `static int input_inline_eligible(const rd_block *b)` |
| `input_inline_size` | function | `gui/bui_flow.c:636` | `static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_b...` |
| `line` | function | `gui/bui_flow.c:258` | `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...` |
| `line_mate_box` | function | `gui/bui_flow.c:691` | `int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align)` |
| `line_mate_of` | function | `gui/bui_flow.c:751` | `static size_t line_mate_of(const rd_doc *doc, size_t i, size_t end)` |
| `lone_strut` | function | `gui/bui_flow.c:1047` | `static int lone_strut(cairo_t *cr, const ui_theme *th, const rd_block *b, double *above, double *...` |
| `map_tab_frags` | function | `gui/bui_flow.c:171` | `static void map_tab_frags(rc_layout *L, size_t first, size_t bufs, const char *text, int tab_n)` |
| `nothing` | function | `gui/bui_flow.c:509` | `* that emitted nothing (all whitespace) still passes its whitespace along, which * is what makes `<b>a</b> <i>b</i>`...` |
| `place_inline_replaced` | function | `gui/bui_flow.c:787` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,            ...` |
| `produced` | function | `gui/bui_flow.c:32` | `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...` |
| `replaced_inline_size` | function | `gui/bui_flow.c:651` | `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `replaced_is_inline_level` | function | `gui/bui_flow.c:682` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b)` |
| `run_in_atom` | function | `gui/bui_flow.c:704` | `static int run_in_atom(const rd_doc *doc, const rd_block *n, int outside)` |
| `run_inline_opacity` | function | `gui/bui_flow.c:1130` | `static int run_inline_opacity(const rd_doc *doc, const rd_block *b)` |
| `shown_bytes` | function | `gui/bui_flow.c:161` | `static size_t shown_bytes(char c, int tab_n, size_t *col)` |
| `split_tail` | function | `gui/bui_flow.c:116` | `static size_t split_tail(cairo_t *cr, rc_layout *L, size_t c, int keep_all)` |
| `svg_auto_height` | function | `gui/bui_flow.c:552` | `static int svg_auto_height(const rd_block *b)` |
| `svg_display_size` | function | `gui/bui_flow.c:587` | `static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h)` |
| `svg_pct_height` | function | `gui/bui_flow.c:565` | `int svg_pct_height(const rd_doc *doc, const rd_block *b)` |
| `tab_columns` | function | `gui/bui_flow.c:154` | `static int tab_columns(const rc_ext *x)` |
| `tail_word_start` | function | `gui/bui_flow.c:71` | `static size_t tail_word_start(const rc_layout *L, const rc_state *s)` |
| `time` | function | `gui/bui_flow.c:978` | `* paint time (an icon button that is a flex item). */ r->x_off = repl_row_shift(doc, b, avail - sw);` |
| `_GNU_SOURCE` | macro | `gui/bui_frame.c:6` | `#define _GNU_SOURCE` |
| `bui_group_end` | function | `gui/bui_frame.c:552` | `bui_group_end(cr, w, group, bx, left, origin,                                     &(bui_mask_ctx)` |
| `defer_root_z` | function | `gui/bui_frame.c:211` | `static int defer_root_z(const rd_doc *doc, size_t root)` |
| `flow_box_of` | function | `gui/bui_frame.c:392` | `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)` |
| `flow_index_build` | function | `gui/bui_frame.c:406` | `static void flow_index_build(screen_flow_ctx *c, void **blob)` |
| `flow_index_free` | function | `gui/bui_frame.c:470` | `static void flow_index_free(void **blob)` |
| `geom_add_layout` | function | `gui/bui_frame.c:95` | `static void geom_add_layout(const browser_window *w, const rc_layout *L, double left,            ...` |
| `geom_add_row` | function | `gui/bui_frame.c:53` | `static void geom_add_row(const browser_window *w, const rc_layout *L, const rc_row *r, double lef...` |
| `geom_flow_range` | function | `gui/bui_frame.c:45` | `static void geom_flow_range(const browser_window *w, const rc_layout *L, int id, int anchor, doub...` |
| `geom_from_layout` | function | `gui/bui_frame.c:122` | `void geom_from_layout(const browser_window *w, const rc_layout *L, double left,                  ...` |
| `geom_map_range` | function | `gui/bui_frame.c:23` | `static void geom_map_range(jg_table *g, size_t first, const cairo_matrix_t *m)` |
| `gui_prof_log` | function | `gui/bui_frame.c:703` | `void gui_prof_log(const char *what, double ms)` |
| `gui_prof_now_ms` | function | `gui/bui_frame.c:698` | `double gui_prof_now_ms(void)` |
| `layout_cache_free` | function | `gui/bui_frame.c:849` | `void layout_cache_free(browser_window *w)` |
| `layout_diff` | function | `gui/bui_frame.c:763` | `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` |
| `layout_for_frame` | function | `gui/bui_frame.c:803` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `layout_key_build` | function | `gui/bui_frame.c:714` | `static void layout_key_build(const browser_window *w, double content_w, double content_h,        ...` |
| `lazy_slot` | function | `gui/bui_frame.c:608` | `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)` |
| `load_lazy_bg_images` | function | `gui/bui_frame.c:661` | `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,            ...` |
| `once` | function | `gui/bui_frame.c:660` | `* box the layout never placed loads at once (fail open);` |
| `paint_positioned_layer` | function | `gui/bui_frame.c:343` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,                  ...` |
| `paint_screen_deferred` | function | `gui/bui_frame.c:693` | `static void paint_screen_deferred(void *ctx, int root)` |
| `paint_screen_inflow` | function | `gui/bui_frame.c:479` | `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` |
| `paint_structured` | function | `gui/bui_frame.c:859` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top,                        ...` |
| `pass_close_clips` | function | `gui/bui_frame.c:243` | `static void pass_close_clips(positioned_pass *p)` |
| `pass_next_root` | function | `gui/bui_frame.c:309` | `static size_t pass_next_root(const positioned_pass *p)` |
| `pass_paint_one` | function | `gui/bui_frame.c:296` | `static void pass_paint_one(positioned_pass *p, const bt_positioned *pb)` |
| `pass_paint_root` | function | `gui/bui_frame.c:331` | `static void pass_paint_root(positioned_pass *p, size_t root)` |
| `pass_sort_roots` | function | `gui/bui_frame.c:315` | `static void pass_sort_roots(positioned_pass *p)` |
| `positioned_pass` | struct | `gui/bui_frame.c:226` | `` |
| `publish_geometry` | function | `gui/bui_frame.c:153` | `static void publish_geometry(browser_window *w, const rc_layout *L, double left,                 ...` |
| `root_at` | struct | `gui/bui_frame.c:217` | `` |
| `root_at_cmp` | function | `gui/bui_frame.c:219` | `static int root_at_cmp(const void *pa, const void *pb)` |
| `same_y` | function | `gui/bui_frame.c:761` | `static int same_y(double a, double b)` |
| `z` | type_alias | `gui/bui_frame.c:217` | `typedef struct root_at { int z;` |
| `_GNU_SOURCE` | macro | `gui/bui_freebug.c:5` | `#define _GNU_SOURCE` |
| `con_at` | function | `gui/bui_freebug.c:63` | `const fb_entry *con_at(const browser_window *w, size_t i)` |
| `con_count` | function | `gui/bui_freebug.c:59` | `size_t con_count(const browser_window *w)` |
| `con_overflow` | function | `gui/bui_freebug.c:68` | `int con_overflow(const browser_window *w)` |
| `fbw_arg_hint` | function | `gui/bui_freebug.c:99` | `static const char *fbw_arg_hint(int which)` |
| `fbw_cell_w` | function | `gui/bui_freebug.c:86` | `static double fbw_cell_w(cairo_t *cr)` |
| `fbw_console_lines` | function | `gui/bui_freebug.c:74` | `static size_t fbw_console_lines(const browser_window *w, int filter)` |
| `fbw_level_rgb` | function | `gui/bui_freebug.c:47` | `static void fbw_level_rgb(int level, double *r, double *g, double *b)` |
| `fbw_paint_pane` | function | `gui/bui_freebug.c:143` | `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)` |
| `fbw_paint_tabs` | function | `gui/bui_freebug.c:110` | `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)` |
| `fbw_split_y` | function | `gui/bui_freebug.c:11` | `static double fbw_split_y(const freebug_window *fb)` |
| `fbw_text_lines` | function | `gui/bui_freebug.c:92` | `static size_t fbw_text_lines(const char *t)` |
| `fbw_toplevel_close` | function | `gui/bui_freebug.c:432` | `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)` |
| `fbw_toplevel_configure` | function | `gui/bui_freebug.c:423` | `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,                           ...` |
| `fbw_xdg_surface_configure` | function | `gui/bui_freebug.c:415` | `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `freebug_complete` | function | `gui/bui_freebug.c:649` | `static void freebug_complete(browser_window *w)` |
| `freebug_destroy` | function | `gui/bui_freebug.c:477` | `void freebug_destroy(browser_window *w)` |
| `freebug_ensure_buffer` | function | `gui/bui_freebug.c:20` | `static int freebug_ensure_buffer(freebug_window *fb)` |
| `freebug_eval` | function | `gui/bui_freebug.c:598` | `static void freebug_eval(browser_window *w)` |
| `freebug_handle_key` | function | `gui/bui_freebug.c:679` | `void freebug_handle_key(browser_window *w, xkb_keysym_t sym,                                const...` |
| `freebug_hide` | function | `gui/bui_freebug.c:399` | `static void freebug_hide(browser_window *w)` |
| `freebug_is_open` | function | `gui/bui_freebug.c:491` | `int freebug_is_open(const browser_window *w)` |
| `freebug_owns_surface` | function | `gui/bui_freebug.c:487` | `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)` |
| `freebug_paint` | function | `gui/bui_freebug.c:174` | `static void freebug_paint(freebug_window *fb)` |
| `freebug_pane_refresh` | function | `gui/bui_freebug.c:536` | `static void freebug_pane_refresh(browser_window *w)` |
| `freebug_panes_invalidate` | function | `gui/bui_freebug.c:591` | `void freebug_panes_invalidate(browser_window *w)` |
| `freebug_pointer_axis` | function | `gui/bui_freebug.c:783` | `void freebug_pointer_axis(browser_window *w, wl_fixed_t value)` |
| `freebug_pointer_button` | function | `gui/bui_freebug.c:732` | `void freebug_pointer_button(browser_window *w, uint32_t serial,                                  ...` |
| `freebug_pointer_motion` | function | `gui/bui_freebug.c:761` | `void freebug_pointer_motion(browser_window *w)` |
| `freebug_redraw` | function | `gui/bui_freebug.c:395` | `void freebug_redraw(browser_window *w)` |
| `freebug_redraw_fb` | function | `gui/bui_freebug.c:386` | `static void freebug_redraw_fb(freebug_window *fb)` |
| `freebug_repl_worker` | function | `gui/bui_freebug.c:498` | `static tab *freebug_repl_worker(browser_window *w)` |
| `freebug_set_editor` | function | `gui/bui_freebug.c:641` | `static void freebug_set_editor(freebug_window *fb, const char *s)` |
| `freebug_set_tab` | function | `gui/bui_freebug.c:573` | `static void freebug_set_tab(browser_window *w, int which)` |
| `freebug_show` | function | `gui/bui_freebug.c:442` | `void freebug_show(browser_window *w)` |
| `freebug_toggle` | function | `gui/bui_freebug.c:472` | `void freebug_toggle(browser_window *w)` |
| `sees` | function | `gui/bui_freebug.c:505` | `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);` |
| `fit_column` | function | `gui/bui_grow.c:104` | `static void fit_column(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)` |
| `fit_container` | function | `gui/bui_grow.c:152` | `double fit_container(rc_layout *L, int cont_id, double H, unsigned depth)` |
| `fit_row` | function | `gui/bui_grow.c:135` | `static void fit_row(rc_layout *L, rc_grow_cont *c, double H, unsigned depth)` |
| `grow_container` | function | `gui/bui_grow.c:51` | `int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth)` |
| `grow_record` | function | `gui/bui_grow.c:20` | `void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items)` |
| `grow_reserve` | function | `gui/bui_grow.c:8` | `static int grow_reserve(void **p, size_t *cap, size_t need, size_t size)` |
| `item_resize` | function | `gui/bui_grow.c:87` | `static void item_resize(rc_layout *L, size_t k, double h, unsigned depth)` |
| `least_h` | function | `gui/bui_grow.c:100` | `static double least_h(const rc_grow_item *it)` |
| `record_of` | function | `gui/bui_grow.c:45` | `static rc_grow_cont *record_of(rc_layout *L, int cont_id)` |
| `shift_content` | function | `gui/bui_grow.c:32` | `static void shift_content(rc_layout *L, const rc_grow_item *it, double dy)` |
| `shift_item` | function | `gui/bui_grow.c:39` | `static void shift_item(rc_layout *L, const rc_grow_item *it, double dy)` |
| `Firefox` | function | `gui/bui_hit.c:464` | `* on its face does in Firefox (spec/page_view.md, tanda 40). */ const rd_block *submit_proxy_for_...` |
| `SRQ_SMOOTH` | function | `gui/bui_hit.c:862` | `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when  * the...` |
| `_GNU_SOURCE` | macro | `gui/bui_hit.c:6` | `#define _GNU_SOURCE` |
| `box` | function | `gui/bui_hit.c:332` | `* frame box (an embedded player) whose frame -- else the top document -- carries a video. * *host_out is the frame...` |
| `box_at_point` | function | `gui/bui_hit.c:619` | `int box_at_point(browser_window *w, double px, double py)` |
| `box_node_at` | function | `gui/bui_hit.c:613` | `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py,...` |
| `box_paints_surface` | function | `gui/bui_hit.c:86` | `static int box_paints_surface(const pv_box_def *d)` |
| `box_pointer_events_none` | function | `gui/bui_hit.c:398` | `static int box_pointer_events_none(const rd_doc *doc, int block_id)` |
| `box_rect_at` | function | `gui/bui_hit.c:219` | `static bh_rect box_rect_at(const browser_window *w, const rc_layout *L, double px, double py, double origin, double...` |
| `box_rects` | function | `gui/bui_hit.c:542` | `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left, ...` |
| `cursor_at_point` | function | `gui/bui_hit.c:419` | `int cursor_at_point(browser_window *w, double px, double py)` |
| `doc_hit_at` | function | `gui/bui_hit.c:629` | `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y,    ...` |
| `frag_at_point` | function | `gui/bui_hit.c:492` | `dom_node_id frag_at_point(browser_window *w, double px, double py,                               ...` |
| `frag_hold_check` | function | `gui/bui_hit.c:1010` | `void frag_hold_check(browser_window *w)` |
| `fragment` | function | `gui/bui_hit.c:410` | `* fragment (not just linked ones): cursor:pointer commonly styles a non-link * clickable element (a JS-driven...` |
| `frame_box_above` | function | `gui/bui_hit.c:707` | `static int frame_box_above(const rd_doc *doc, int fbox, int occ)` |
| `frame_capture_move` | function | `gui/bui_hit.c:803` | `int frame_capture_move(browser_window *w, double px, double py)` |
| `frame_capture_release` | function | `gui/bui_hit.c:845` | `int frame_capture_release(browser_window *w, double px, double py)` |
| `frame_hover` | function | `gui/bui_hit.c:817` | `void frame_hover(browser_window *w, double px, double py)` |
| `frame_node_at` | function | `gui/bui_hit.c:648` | `dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,                  ...` |
| `frame_press` | function | `gui/bui_hit.c:776` | `int frame_press(browser_window *w, double px, double py)` |
| `frame_row_hit` | function | `gui/bui_hit.c:679` | `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,            ...` |
| `frame_target_at` | function | `gui/bui_hit.c:729` | `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)` |
| `frames_after_input` | function | `gui/bui_hit.c:769` | `void frames_after_input(browser_window *w)` |
| `hit_cursor` | function | `gui/bui_hit.c:414` | `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_href` | function | `gui/bui_hit.c:257` | `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_image` | function | `gui/bui_hit.c:292` | `static int hit_image(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_layout` | function | `gui/bui_hit.c:16` | `const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `hit_layout_content` | function | `gui/bui_hit.c:159` | `static int hit_layout_content(const browser_window *w, const rc_layout *L, double px, double py, ...` |
| `hit_layout_done` | function | `gui/bui_hit.c:26` | `void hit_layout_done(rc_layout *own, int owned)` |
| `hit_layout_pictures` | function | `gui/bui_hit.c:123` | `static int hit_layout_pictures(const browser_window *w, const rc_layout *L, double wx, double wy,...` |
| `hit_layout_rows` | function | `gui/bui_hit.c:41` | `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double wx, double wy,    ...` |
| `hit_node` | function | `gui/bui_hit.c:483` | `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_scroll` | function | `gui/bui_hit.c:32` | `double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` |
| `hit_text_frags` | function | `gui/bui_hit.c:250` | `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,     ...` |
| `image_at_point` | function | `gui/bui_hit.c:298` | `const rd_block *image_at_point(browser_window *w, double px, double py)` |
| `link_at_point` | function | `gui/bui_hit.c:264` | `const char *link_at_point(browser_window *w, double px, double py)` |
| `navigate_fragment` | function | `gui/bui_hit.c:1060` | `void navigate_fragment(browser_window *w, const char *fragment)` |
| `navigate_fragment_ex` | function | `gui/bui_hit.c:1034` | `void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` |
| `node_at_point` | function | `gui/bui_hit.c:456` | `dom_node_id node_at_point(browser_window *w, double px, double py)` |
| `paint_level` | function | `gui/bui_hit.c:106` | `static long paint_level(const rd_doc *doc, int id, int other)` |
| `pic_guard` | struct | `gui/bui_hit.c:222` | `` |
| `rect_through` | function | `gui/bui_hit.c:526` | `static bh_rect rect_through(bh_rect r, const cairo_matrix_t *m)` |
| `resolve_box_cursor` | function | `gui/bui_hit.c:384` | `static int resolve_box_cursor(const rd_doc *doc, int block_id)` |
| `row_picture_rect` | function | `gui/bui_hit.c:74` | `static int row_picture_rect(const browser_window *w, const rc_row *r, double left, double top,   ...` |
| `scroll_to_fragment` | function | `gui/bui_hit.c:947` | `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,    ...` |
| `scroll_to_url_fragment_inner` | function | `gui/bui_hit.c:972` | `static void scroll_to_url_fragment_inner(browser_window *w)` |
| `scrolling` | function | `gui/bui_hit.c:3` | `* plus pointer routing into frames and fragment scrolling (spec/anchor.md). */ #define _GNU_SOURCE #include...` |
| `started` | function | `gui/bui_hit.c:914` | `* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...` |
| `sublayout_occludes` | function | `gui/bui_hit.c:169` | `static int sublayout_occludes(const browser_window *w, const rc_layout *L, double wx, double wy, ...` |
| `surface_at` | function | `gui/bui_hit.c:91` | `static int surface_at(const browser_window *w, const rc_layout *L, size_t i, double wx, double wy...` |

Next: [SYMBOLS_p3.md](SYMBOLS_p3.md)
