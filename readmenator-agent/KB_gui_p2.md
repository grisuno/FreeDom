# Subsystem: gui (page 2 of 8)
Previous: [KB_gui.md](KB_gui.md)

## gui/bui_container.c
- Doc: block_is_oof: True iff the block lives inside an out-of-flow (absolute/fixed) subtree: Stage 2...
- Layer: infrastructure
- Language: c
- Symbols:
  - `block_is_oof` (function, line 25) `static int block_is_oof(const rd_doc *doc, const rd_block *bk)`
  - `item_vmargins` (function, line 109) `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
          ...`
  - `container_inner_h` (function, line 132) `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)`
  - `container_fixed_h` (function, line 155) `static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w, doub...`
  - `grow_item_sizes` (function, line 168) `static void grow_item_sizes(rc_grow_item *gi, const pv_box_def *d, double edge, double H, int basis)`
  - `box_inner_h` (function, line 183) `static double box_inner_h(const pv_box_def *cbd, double content_w)`
  - `cont_next_item` (function, line 216) `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)`
  - `table_item_slot` (function, line 233) `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)`
  - `cell_declared` (function, line 247) `static int cell_declared(const rd_doc *doc, const item_sides *sd, tl_cell *cell)`
  - `table_solve_fixed` (function, line 263) `static double table_solve_fixed(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `table_solve` (function, line 294) `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...`
  - `row` (function, line 392) `* the row (CSS 2.1 17.5.3), only the content moved by dy. boxes are the ones opened in the item. ...`
  - `grid_item_sizes` (function, line 424) `static void grid_item_sizes(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_do...`
  - `table_tracks` (function, line 441) `static double table_tracks(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L...`
  - `table_grown_w` (function, line 489) `double table_grown_w(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, cons...`
  - `layout_table` (function, line 517) `static void layout_table(cairo_t *cr, const browser_window *w, rc_layout *L,
                    ...`
  - `layout_container` (function, line 599) `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                       ...`
  - `container_inner_h` (function, line 1664) `container_inner_h(doc, ncd, content_w) <= 0.0)`
  - `grow_record` (function, line 1775) `grow_record(L, &(rc_grow_cont)`
  - `TABLE` (function, line 13) `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...`
  - `axis` (function, line 755) `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...`
  - `struct` (function, line 975) `* struct (0 = auto);`
  - `descriptor` (function, line 984) `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);`
  - `builds` (function, line 1201) `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);`
  - `flow` (function, line 1318) `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...`
  - `own` (function, line 1361) `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...`
  - `box` (function, line 1440) `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...`
  - `items` (function, line 1484) `* items (Flexbox 4.2);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`

## gui/bui_control.c
- Doc: bui_control -- native form controls: their font, sizes and painting.
- Layer: utility
- Language: c
- Symbols:
  - `input_box_width` (function, line 11) `double input_box_width(double content_w)`
  - `input_field_width` (function, line 32) `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b,
               ...`
  - `field_chars_width` (function, line 42) `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b)`
  - `field_text_height` (function, line 57) `double field_text_height(const rd_block *b, double line_h)`
  - `control_pad` (function, line 63) `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)`
  - `select_box_width` (function, line 70) `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)`
  - `control_font` (function, line 87) `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)`
  - `button_label` (function, line 98) `static const char *button_label(const rd_block *b)`
  - `button_box_width` (function, line 103) `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                     ...`
  - `control_atom_box` (function, line 114) `int control_atom_box(const rd_doc *doc, const rd_block *b)`
  - `control_content_width` (function, line 124) `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avai...`
  - `control_atom_width` (function, line 150) `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,
              ...`
  - `paint_tick` (function, line 162) `static void paint_tick(cairo_t *cr, const ui_theme *th, int dark, int radio, int checked, int foc...`
  - `paint_button_face` (function, line 201) `void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,
                ...`
  - `set_rgb` (function, line 246) `else set_rgb(cr, (ui_rgb)`
  - `set_rgb` (function, line 306) `else set_rgb(cr, (ui_rgb)`
  - `field_paint` (function, line 544) `field_paint(cr, w, b, focused, author_face,
                (field_box)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_debug.c
- Doc: debug_hub: bui_debug — the debugger's window side (spec/debugger.md): the breakpoints, and the...
- Layer: utility
- Language: c
- Symbols:
  - `debug_hub` (struct, line 14)
  - `hub_signal` (function, line 33) `static void hub_signal(debug_hub *h)`
  - `on_stop` (function, line 39) `static char *on_stop(void *ctx, tab *t, const char *state, size_t n)`
  - `on_poke` (function, line 76) `static void on_poke(void *ctx)`
  - `hub_recheck` (function, line 84) `static void hub_recheck(debug_hub *h)`
  - `hub_get` (function, line 89) `static debug_hub *hub_get(browser_window *w)`
  - `answer` (function, line 101) `static void answer(debug_hub *h, char *cmd)`
  - `debug_fd` (function, line 109) `int debug_fd(const browser_window *w)`
  - `debug_is_on` (function, line 110) `int debug_is_on(const browser_window *w)`
  - `debug_stopped` (function, line 112) `const char *debug_stopped(const browser_window *w)`
  - `debug_wake` (function, line 116) `void debug_wake(browser_window *w)`
  - `debug_reload` (function, line 135) `void debug_reload(browser_window *w)`
  - `debug_watch` (function, line 143) `void debug_watch(browser_window *w, int open)`
  - `breaks_text` (function, line 153) `static char *breaks_text(const debug_hub *h, size_t *n)`
  - `debug_on_screen` (function, line 161) `void debug_on_screen(browser_window *w, const tab *t)`
  - `debug_arm` (function, line 171) `void debug_arm(browser_window *w, tab *t)`
  - `debug_answer` (function, line 181) `void debug_answer(browser_window *w, int cmd, const char *text, size_t n)`
  - `debug_has_break` (function, line 191) `int debug_has_break(const browser_window *w, const char *file, size_t flen, int line)`
  - `debug_toggle_break` (function, line 195) `int debug_toggle_break(browser_window *w, const char *file, size_t flen, int line)`
  - `debug_idle` (function, line 203) `void debug_idle(browser_window *w)`
  - `debug_key` (function, line 218) `int debug_key(browser_window *w, xkb_keysym_t sym, int shift)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `DEBUG_LOOK_MS` (macro, line 11) `#define DEBUG_LOOK_MS`
- Depends on: `gui/bui_shared.h`, `include/dbg_core.h`

## gui/bui_defer.c
- Doc: block_in_table_caption: True when a block sits inside a `display: table-caption` box.
- Layer: utility
- Language: c
- Symbols:
  - `block_in_table_caption` (function, line 16) `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)`
  - `defer_key_block` (function, line 31) `int defer_key_block(const rd_block *bk)`
  - `defer_split` (function, line 63) `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,
                       ...`
  - `defer_append` (function, line 218) `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
  - `float_founder_edges` (function, line 282) `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)`
  - `float_content_w` (function, line 303) `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w)`
  - `runs_take_room` (function, line 310) `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)`
  - `defer_col_shrink_w` (function, line 324) `double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...`
  - `run_width_in_float` (function, line 371) `int run_width_in_float(const rd_doc *doc, const rd_block *b)`
  - `box_floats` (function, line 396) `static int box_floats(const rd_doc *doc, int bid)`
  - `defer_flush` (function, line 436) `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                        rc_s...`
  - `beside` (function, line 172) `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
  - `width` (function, line 466) `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...`
  - `x` (function, line 521) `* reported x is already the BORDER x (the §7c.2 rule);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_docflow.c
- Doc: abs_is_replaced: the box count (a hostile parent cycle terminates). static int oof_depth(const...
- Layer: utility
- Language: c
- Symbols:
  - `count` (function, line 17) `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
  - `abs_is_replaced` (function, line 31) `static int abs_is_replaced(const rd_doc *doc, size_t run, int a)`
  - `approximation` (function, line 45) `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
  - `moved_bottom` (function, line 344) `static double moved_bottom(const cairo_matrix_t *m, double x, double y, double bw, double bh)`
  - `cut_or_moving` (function, line 356) `static int cut_or_moving(const rd_doc *doc, int id)`
  - `page` (function, line 372) `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
  - `collect_mixed_rows` (function, line 399) `static void collect_mixed_rows(rc_layout *L)`
  - `position_doc` (function, line 422) `void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                       ...`
  - `position_boxes` (function, line 440) `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
  - `defer_root_of` (function, line 637) `int defer_root_of(const rc_layout *L, int bid)`
  - `defer_wants` (function, line 645) `int defer_wants(const rc_layout *L, int bid, int only_root)`
  - `place_object` (function, line 653) `void place_object(cairo_t *cr, const rd_block *blk, int unset, double nw, double nh, double dw, d...`
  - `blit_image_box` (function, line 707) `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                        ...`
  - `paint_image_row` (function, line 754) `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
  - `it` (function, line 242) `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);`
  - `margin` (function, line 290) `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...`
  - `one` (function, line 535) `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_events.c
- Doc: ensure_download_dir: Builds ~/Downloads/freedom into out and creates both levels (best effort...
- Layer: infrastructure
- Language: c
- Symbols:
  - `png_buf` (struct, line 92)
  - `ensure_download_dir` (function, line 24) `static int ensure_download_dir(char *out, size_t outsz)`
  - `write_file_atomic` (function, line 39) `static int write_file_atomic(const char *path, const void *bytes, size_t len)`
  - `save_download` (function, line 61) `void save_download(browser_window *w, const char *url, const char *bytes,
                       ...`
  - `png_grow` (function, line 94) `static cairo_status_t png_grow(void *closure, const unsigned char *data, unsigned len)`
  - `image_save_png` (function, line 124) `void image_save_png(browser_window *w, cairo_surface_t *s)`
  - `save_current_page` (function, line 134) `void save_current_page(browser_window *w)`
  - `adopt_document` (function, line 150) `static void adopt_document(browser_window *w, fetch_job *j)`
  - `show_preview` (function, line 176) `static void show_preview(browser_window *w, fetch_job *j)`
  - `preview_drop` (function, line 190) `void preview_drop(browser_window *w)`
  - `preview_step` (function, line 196) `int preview_step(browser_window *w, uint64_t now)`
  - `nav_again` (function, line 237) `static void nav_again(browser_window *w, const fetch_job *j, const char *url)`
  - `ext_navigation_stopped` (function, line 247) `static void ext_navigation_stopped(browser_window *w, fetch_job *j)`
  - `deliver_fetch_result` (function, line 276) `void deliver_fetch_result(browser_window *w, fetch_job *j)`
  - `save_deliver` (function, line 375) `static int save_deliver(browser_window *w, const fetch_job *j)`
  - `drain_fetch_results` (function, line 392) `void drain_fetch_results(browser_window *w)`
  - `toggle_choice` (function, line 445) `void toggle_choice(browser_window *w, const rd_block *ctl)`
  - `form_fields` (function, line 479) `size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const...`
  - `form_told` (function, line 516) `static void form_told(browser_window *w, const char *msg)`
  - `submit_form_now` (function, line 521) `void submit_form_now(browser_window *w, const rd_block *rep)`
  - `toggle_reader` (function, line 575) `void toggle_reader(browser_window *w)`
  - `reopen_closed_tab` (function, line 586) `void reopen_closed_tab(browser_window *w)`
  - `open_site_panel` (function, line 593) `void open_site_panel(browser_window *w)`
  - `menu_checked_bits` (function, line 601) `static unsigned menu_checked_bits(const browser_window *w)`
  - `menu_activate` (function, line 613) `void menu_activate(browser_window *w, int row, am_part part)`
  - `draw_menu` (function, line 646) `static void draw_menu(cairo_t *cr, browser_window *w)`
  - `draw_load_bar` (function, line 661) `static void draw_load_bar(cairo_t *cr, browser_window *w)`
  - `draw_hover_url` (function, line 688) `static double draw_hover_url(cairo_t *cr, browser_window *w)`
  - `draw_toast` (function, line 708) `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)`
  - `page_identity` (function, line 734) `static chl_identity page_identity(const browser_window *w)`
  - `site_panel_now` (function, line 740) `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)`
  - `draw_site_panel` (function, line 759) `static void draw_site_panel(cairo_t *cr, browser_window *w)`
  - `site_panel_act` (function, line 767) `void site_panel_act(browser_window *w, sp_action a)`
  - `chrome_view_fill` (function, line 774) `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
              ...`
  - `paint_chrome` (function, line 808) `static void paint_chrome(cairo_t *cr, browser_window *w)`
  - `draw_omnibox` (function, line 820) `static void draw_omnibox(cairo_t *cr, browser_window *w)`
  - `draw_findbar` (function, line 855) `static void draw_findbar(cairo_t *cr, browser_window *w)`
  - `paint` (function, line 870) `static void paint(browser_window *w)`
  - `redraw` (function, line 996) `void redraw(browser_window *w)`
  - `wm_base_ping` (function, line 1051) `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
  - `xdg_surface_configure` (function, line 1057) `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `toplevel_configure` (function, line 1065) `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
  - `wl_array_for_each` (function, line 1081) `wl_array_for_each(st, states)`
  - `toplevel_close` (function, line 1088) `static void toplevel_close(void *data, struct xdg_toplevel *t)`
  - `deco_configure` (function, line 1097) `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`
  - `over` (function, line 265) `* extension that took it over (a script manager opening its install page) shows what it did. */ if (j->ext_block !=...`
  - `it` (function, line 370) `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);`
  - `resizes` (function, line 1073) `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `LOAD_BAR_H` (macro, line 10) `#define LOAD_BAR_H`
  - `LOAD_SHIMMER_W` (macro, line 11) `#define LOAD_SHIMMER_W`
  - `LOAD_SHIMMER_MS` (macro, line 12) `#define LOAD_SHIMMER_MS`
  - `LOAD_TEXT_AFTER_MS` (macro, line 13) `#define LOAD_TEXT_AFTER_MS`
- Depends on: `gui/bui_shared.h`

## gui/bui_export.c
- Doc: write_doc_pdf: Writes the window's current laid-out document to a vector PDF at `path`...
- Layer: utility
- Language: c
- Symbols:
  - `write_doc_pdf` (function, line 26) `static long write_doc_pdf(browser_window *w, const char *path)`
  - `export_pdf` (function, line 142) `void export_pdf(browser_window *w)`
  - `ui_persisted_prefs` (function, line 180) `int ui_persisted_prefs(prefs_state *out)`
  - `ui_persisted_sites` (function, line 194) `void ui_persisted_sites(struct hb_set *hosts, struct hb_set *js_hosts)`
  - `ui_render_viewport_w` (function, line 209) `int ui_render_viewport_w(void)`
  - `paint_png_inflow` (function, line 215) `static void paint_png_inflow(const png_flow_ctx *c, int only_root)`
  - `paint_png_deferred` (function, line 267) `static void paint_png_deferred(void *ctx, int root)`
  - `paint_doc_layout` (function, line 299) `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin,
 ...`
  - `paint_doc_surface` (function, line 333) `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
  ...`
  - `write_doc_png` (function, line 391) `static long write_doc_png(browser_window *w, const char *path)`
  - `frame_window` (function, line 402) `static void frame_window(browser_window *fw, rd_doc *doc, jg_table *geom)`
  - `frame_window_in` (function, line 410) `void frame_window_in(browser_window *fw, const browser_window *outer, rd_doc *doc, const char *name)`
  - `frame_doc_geometry` (function, line 419) `int frame_doc_geometry(rd_doc *doc, int bw, int bh, jg_table *out)`
  - `frames_soon` (function, line 428) `static void frames_soon(browser_window *w, uint64_t due)`
  - `render_frame_surface` (function, line 434) `static cairo_surface_t *render_frame_surface(browser_window *w, const pv_view *view, tab *ft, con...`
  - `live_frame_view` (function, line 490) `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
             ...`
  - `frame_href_token` (function, line 495) `int frame_href_token(const char *href)`
  - `frame_href_abs` (function, line 502) `int frame_href_abs(const browser_window *w, const char *href, char abs[URL_MAX_LEN + 1])`
  - `frame_view_size` (function, line 525) `void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh)`
  - `blit_frame_box` (function, line 536) `void blit_frame_box(cairo_t *cr, browser_window *w, const rd_block *b, const ui_image *im, double...`
  - `fill_frame_slot` (function, line 557) `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
                      ...`
  - `refresh_canvas_slots` (function, line 585) `void refresh_canvas_slots(browser_window *w)`
  - `ensure_image_slots` (function, line 603) `static int ensure_image_slots(browser_window *w)`
  - `bg_slot_add` (function, line 632) `static void bg_slot_add(browser_window *w, char *url)`
  - `svg_picture_slots` (function, line 646) `void svg_picture_slots(browser_window *w)`
  - `ensure_bg_slots` (function, line 655) `static void ensure_bg_slots(browser_window *w)`
  - `image_fill` (function, line 679) `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
     ...`
  - `frame_image_land` (function, line 705) `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)`
  - `images_land` (function, line 717) `void images_land(browser_window *w)`
  - `repaint_frames_of` (function, line 744) `void repaint_frames_of(browser_window *w, const void *engine)`
  - `refresh_frame_images` (function, line 757) `void refresh_frame_images(browser_window *w)`
  - `export_png` (function, line 774) `void export_png(browser_window *w)`
  - `caller` (function, line 808) `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path ve...`
  - `ui_render_png` (function, line 831) `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)`
  - `render_doc_images` (function, line 891) `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
              ...`
  - `ui_render_png_images` (function, line 925) `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_render_png_frames` (function, line 931) `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_render_pdf_images` (function, line 937) `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `print_layout` (function, line 953) `void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w)`
  - `ui_dump_layout` (function, line 998) `ui_status ui_dump_layout(const rd_doc *doc)`
  - `first` (function, line 213) `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);`
  - `origin` (function, line 887) `* top_url is the page origin (https or file://);`
  - `in` (function, line 958) `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_ext.c
- Doc: storage_restore: storage.local/sync of ext i from its sealed file (spec/ext_background.md 4b).
- Layer: utility
- Language: c
- Symbols:
  - `storage_restore` (function, line 16) `static void storage_restore(browser_window *w, size_t i)`
  - `ext_storage_flush` (function, line 30) `int ext_storage_flush(browser_window *w, uint64_t now, int force)`
  - `ext_bg_start` (function, line 48) `void ext_bg_start(browser_window *w)`
  - `ext_bg_stop` (function, line 84) `void ext_bg_stop(browser_window *w)`
  - `inject_answer` (function, line 101) `static void inject_answer(browser_window *w, xj_done *d)`
  - `inject_gone` (function, line 111) `static void inject_gone(browser_window *w, uint32_t uid, uint64_t id)`
  - `ext_inject_drop` (function, line 162) `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len)`
  - `ext_inject_lost` (function, line 171) `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len)`
  - `trace` (function, line 179) `static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len)`
  - `post_own_pages` (function, line 185) `static void post_own_pages(browser_window *w, uint16_t ext, const char *m, size_t len)`
  - `ext_tabs_sync` (function, line 200) `void ext_tabs_sync(browser_window *w)`
  - `ext_action_clicked` (function, line 234) `void ext_action_clicked(browser_window *w, size_t ext)`
  - `ext_menu_clicked` (function, line 243) `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c)`
  - `is_tabs_call` (function, line 256) `static int is_tabs_call(const char *d, size_t len)`
  - `tab_action` (function, line 281) `static void tab_action(browser_window *w, uint16_t ext, const xa_result *f)`
  - `deliver` (function, line 375) `static void deliver(browser_window *w, xm_delivery *d)`
  - `notices` (function, line 389) `static void notices(browser_window *w, const xm_req *g, size_t n)`
  - `ext_route_page` (function, line 396) `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,
         ...`
  - `ext_from_bg` (function, line 423) `void ext_from_bg(browser_window *w)`
  - `ext_grant_active` (function, line 445) `void ext_grant_active(browser_window *w, size_t ext)`
  - `ext_window_gone` (function, line 452) `void ext_window_gone(browser_window *w, uint32_t uid)`
- Depends on: `gui/bui_shared.h`, `include/ext_persist.h`

## gui/bui_fade.c
- Doc: box_alpha_now: bui_fade -- the compositing groups the window's painter opens (spec/compositor.md...
- Layer: utility
- Language: c
- Symbols:
  - `box_alpha_now` (function, line 11) `double box_alpha_now(const pv_box_def *def)`
  - `doc_blends` (function, line 22) `static int doc_blends(browser_window *w)`
  - `box_filters` (function, line 33) `static int box_filters(const pv_box_def *def)`
  - `bui_group_begin` (function, line 43) `int bui_group_begin(cairo_t *cr, browser_window *w, int bid)`
  - `bui_group_end` (function, line 54) `void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx,
                  ...`
  - `fade_chain` (function, line 65) `static double fade_chain(browser_window *w, int box, int stop)`
  - `fade_open` (function, line 82) `static int fade_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)`
  - `flow_group_open` (function, line 91) `int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f)`
  - `flow_group_open_self` (function, line 97) `int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f)`
  - `flow_root_open` (function, line 104) `int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f)`
  - `flow_row_open` (function, line 114) `int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, ...`
  - `flow_group_close` (function, line 129) `void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f)`
  - `flow_row_close` (function, line 136) `void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f)`
- Depends on: `gui/bui_shared.h`

## gui/bui_fetch.c
- Doc: fetch_job_cancelled: Polled by libcurl on the fetch thread: a job whose navigation was...
- Layer: utility
- Language: c
- Symbols:
  - `fetch_job_free` (function, line 21) `void fetch_job_free(fetch_job *j)`
  - `fetch_job_cancelled` (function, line 54) `static int fetch_job_cancelled(void *ctx)`
  - `fetch_job_phase` (function, line 60) `static void fetch_job_phase(void *ctx, sf_xfer_phase phase, int64_t now, int64_t total)`
  - `fetch_thread` (function, line 68) `static void *fetch_thread(void *arg)`
  - `nav_supersede` (function, line 202) `void nav_supersede(browser_window *w)`
  - `doc_rpolicy` (function, line 208) `static int doc_rpolicy(const browser_window *w, const char *url)`
  - `launch` (function, line 222) `static int launch(browser_window *w, const char *url, const sf_config *cfg,
                     ...`
  - `fetch_launch` (function, line 295) `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
                      ...`
  - `save_url_as` (function, line 301) `void save_url_as(browser_window *w, const char *url)`
  - `addon_launch` (function, line 312) `nt_token *addon_launch(browser_window *w, const char *url)`
  - `memo_surface_free` (function, line 323) `void memo_surface_free(void *v)`
  - `fetch_decode_image` (function, line 324) `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
  - `fetch_decode_image_now` (function, line 361) `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
  - `is_frame_href` (function, line 426) `int is_frame_href(const char *href)`
  - `is_canvas_href` (function, line 429) `int is_canvas_href(const char *href)`
  - `fill_canvas_slot` (function, line 433) `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)`
  - `page_images` (function, line 451) `static il_loader *page_images(browser_window *w)`
  - `loader_ask` (function, line 458) `static int loader_ask(browser_window *w, const rd_doc *doc, const char *href, const char *data)`
  - `frame_image_ask` (function, line 468) `static void frame_image_ask(browser_window *w, const rd_doc *doc, const char *href)`
  - `image_ask` (function, line 481) `void image_ask(browser_window *w, const char *href, int *state)`
  - `load_images` (function, line 495) `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
            ...`
  - `load_bg_images` (function, line 645) `void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy)`
  - `page_js_host_allowlisted` (function, line 669) `int page_js_host_allowlisted(const browser_window *w)`
  - `compute_page_js` (function, line 675) `int compute_page_js(const browser_window *w)`
  - `page_wc` (function, line 689) `wc_caps page_wc(const browser_window *w)`
  - `wc_derive` (function, line 690) `return wc_derive((wc_input)`
  - `ext_page_index` (function, line 702) `size_t ext_page_index(const browser_window *w, const char *url)`
  - `gui_seed_extensions` (function, line 708) `void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup)`
  - `page_store` (function, line 729) `static wst_db **page_store(browser_window *w, wst_area a, char *key, size_t cap)`
  - `seed_page_storage` (function, line 739) `void seed_page_storage(browser_window *w, tab *t, int trusted)`
  - `collect_page_storage` (function, line 751) `void collect_page_storage(browser_window *w, const tab_page *page)`
  - `live_close` (function, line 762) `static void live_close(page_live *l)`
  - `live_release` (function, line 798) `void live_release(page_live *l)`
  - `close_page_worker` (function, line 805) `void close_page_worker(browser_window *w)`
  - `drop_repl_worker` (function, line 811) `void drop_repl_worker(browser_window *w)`
  - `gui_viewport_w` (function, line 823) `int gui_viewport_w(const browser_window *w)`
  - `schedule_js_tick` (function, line 837) `void schedule_js_tick(browser_window *w, int next_ms)`
  - `gui_load_free` (function, line 848) `void gui_load_free(gui_load *g)`
  - `gui_load_new` (function, line 862) `static gui_load *gui_load_new(browser_window *w, char *html, size_t len, const char *top, int inl...`
  - `stage_thread` (function, line 925) `static void *stage_thread(void *arg)`
  - `stage_launch` (function, line 938) `static int stage_launch(browser_window *w, fetch_job *j)`
  - `panel_launch` (function, line 946) `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int v...`
  - `fonts_drop` (function, line 974) `void fonts_drop(pgl_fonts *f)`
  - `fonts_sync` (function, line 983) `void fonts_sync(browser_window *w)`
  - `fonts_launch` (function, line 991) `static int fonts_launch(browser_window *w, pgl_fonts *f)`
  - `fonts_grow` (function, line 1006) `void fonts_grow(browser_window *w)`
  - `fonts_from_page` (function, line 1016) `void fonts_from_page(browser_window *w, const tab_page *page)`
  - `show_images` (function, line 1059) `void show_images(browser_window *w)`
  - `render_current_ex` (function, line 1193) `void render_current_ex(browser_window *w, int allow_js_nav)`
  - `post_preview` (function, line 1209) `static void post_preview(void *ctx, char *title, pv_view *view)`
  - `storage_forget` (function, line 1240) `static void storage_forget(browser_window *w, fetch_job *j)`
  - `render_current` (function, line 1288) `void render_current(browser_window *w)`
  - `show_busy` (function, line 1325) `void show_busy(browser_window *w)`
  - `show_fetch_error` (function, line 1334) `void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                         ...`
  - `identity_load` (function, line 1425) `void identity_load(browser_window *w)`
  - `records` (function, line 3) `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "csp.h" #include...`
  - `string` (function, line 583) `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...`
  - `toggle` (function, line 658) `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...`
  - `window` (function, line 879) `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...`
  - `ALIVE` (function, line 1163) `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`, `include/csp.h`, `include/csp_match.h`

## gui/bui_field.c
- Doc: fit: } void field_states_free(ui_input_state *st, size_t n) { for (size_t i = 0; st != NULL && i...
- Layer: utility
- Language: c
- Symbols:
  - `field_state_free` (function, line 23) `void field_state_free(ui_input_state *st)`
  - `field_states_free` (function, line 31) `void field_states_free(ui_input_state *st, size_t n)`
  - `field_focused` (function, line 36) `ui_input_state *field_focused(const browser_window *w)`
  - `fit` (function, line 43) `static size_t fit(cairo_t *cr, const char *t, size_t n, double maxw)`
  - `next_row` (function, line 66) `static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, double maxw)`
  - `break_rows` (function, line 80) `static size_t *break_rows(cairo_t *cr, const char *t, size_t len, double maxw, size_t *n)`
  - `em_of` (function, line 100) `static double em_of(cairo_t *cr)`
  - `rows_ready` (function, line 106) `static int rows_ready(cairo_t *cr, ui_input_state *st, double maxw)`
  - `row_of` (function, line 117) `static size_t row_of(const ui_input_state *st, size_t pos)`
  - `row_end` (function, line 128) `static size_t row_end(const ui_input_state *st, size_t i)`
  - `byte_at` (function, line 136) `static size_t byte_at(cairo_t *cr, const char *t, size_t n, double x)`
  - `mask_of` (function, line 146) `static char *mask_of(const char *t, size_t len)`
  - `mask_pos` (function, line 156) `static size_t mask_pos(const char *t, size_t len, size_t pos)`
  - `unmask_pos` (function, line 162) `static size_t unmask_pos(const char *t, size_t len, size_t shown)`
  - `set_text_color` (function, line 176) `static void set_text_color(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face)`
  - `set_placeholder_color` (function, line 182) `static void set_placeholder_color(cairo_t *cr, const browser_window *w, const rd_block *b, int au...`
  - `paint_selection` (function, line 189) `static void paint_selection(cairo_t *cr, const browser_window *w, double x0, double x1, double y,...`
  - `paint_caret` (function, line 196) `static void paint_caret(cairo_t *cr, const browser_window *w, const rd_block *b, double x, double...`
  - `in_view` (function, line 204) `static double in_view(double scroll, double at, double size, double view, double total)`
  - `paint_area` (function, line 211) `static void paint_area(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...`
  - `paint_line` (function, line 248) `static void paint_line(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int...`
  - `paint_placeholder` (function, line 275) `static void paint_placeholder(cairo_t *cr, const browser_window *w, const rd_block *b, int author...`
  - `field_paint` (function, line 297) `void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face,...`
  - `pos_under` (function, line 321) `static size_t pos_under(browser_window *w, ui_input_state *st, double x, double y)`
  - `utf16_units` (function, line 346) `static int utf16_units(const char *s, size_t n)`
  - `tell` (function, line 357) `static void tell(browser_window *w, const ui_input_state *st, const char *key, int code, int edited)`
  - `edited` (function, line 368) `static void edited(browser_window *w, ui_input_state *st, const char *what)`
  - `field_paste` (function, line 374) `int field_paste(browser_window *w, const char *text, size_t len)`
  - `field_selected` (function, line 383) `char *field_selected(const browser_window *w)`
  - `field_cut` (function, line 390) `void field_cut(browser_window *w)`
  - `field_select_all` (function, line 401) `void field_select_all(browser_window *w)`
  - `vertical` (function, line 410) `static void vertical(browser_window *w, ui_input_state *st, long lines, int extend)`
  - `row_edge` (function, line 431) `static void row_edge(ui_input_state *st, int dir, int extend)`
  - `field_key` (function, line 440) `int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)`
  - `pick` (function, line 500) `static void pick(tf_field *f, int unit, size_t pos)`
  - `drag_to` (function, line 508) `static void drag_to(browser_window *w, ui_input_state *st, size_t pos)`
  - `field_press` (function, line 519) `void field_press(browser_window *w, double x, double y, int shift)`
  - `field_motion` (function, line 547) `int field_motion(browser_window *w, double x, double y)`
  - `field_release` (function, line 557) `void field_release(browser_window *w)`
  - `field_wheel` (function, line 563) `int field_wheel(browser_window *w, double x, double y, double dy)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `FLD_CARET_W` (macro, line 16) `#define FLD_CARET_W`
  - `FLD_SLOP` (macro, line 17) `#define FLD_SLOP`
  - `FLD_GUESS` (macro, line 18) `#define FLD_GUESS`
  - `FLD_MASK` (macro, line 19) `#define FLD_MASK`
  - `FLD_MASK_LEN` (macro, line 20) `#define FLD_MASK_LEN`
  - `FLD_SEL_ALPHA` (macro, line 21) `#define FLD_SEL_ALPHA`
- Depends on: `gui/bui_shared.h`, `include/inner_scroll.h`, `include/utf8_step.h`

## gui/bui_files.c
- Doc: page_picked: } static void keep(ui_input_state *st, char **paths, size_t n) { char...
- Layer: utility
- Language: c
- Symbols:
  - `files_forget` (function, line 21) `void files_forget(ui_input_state *st)`
  - `files_move` (function, line 30) `void files_move(ui_input_state *to, ui_input_state *from)`
  - `state_of` (function, line 40) `static ui_input_state *state_of(browser_window *w, dom_node_id node, const rd_block *b)`
  - `keep` (function, line 49) `static void keep(ui_input_state *st, char **paths, size_t n)`
  - `page_picked` (function, line 61) `static void page_picked(browser_window *w, const picker_for *who, char **paths, size_t n)`
  - `window_picked` (function, line 78) `static void window_picked(browser_window *w, const picker_for *who, char **paths, size_t n)`
  - `open_panel` (function, line 84) `static void open_panel(browser_window *w, int many, const char *accept, picker_done done, uint32_...`
  - `files_press` (function, line 89) `void files_press(browser_window *w, const rd_block *b)`
  - `files_from_page` (function, line 96) `void files_from_page(browser_window *w, uint32_t uid, const tab_page *page)`
  - `files_form_multipart` (function, line 118) `int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len)`
  - `button_w` (function, line 160) `static double button_w(cairo_t *cr)`
  - `files_width` (function, line 162) `double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail)`
  - `files_paint` (function, line 170) `void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double wi...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `FILES_EMPTY` (macro, line 14) `#define FILES_EMPTY`
  - `FILES_EMPTYS` (macro, line 15) `#define FILES_EMPTYS`
  - `FILES_BROWSE` (macro, line 16) `#define FILES_BROWSE`
  - `FILES_GAP` (macro, line 17) `#define FILES_GAP`
  - `FILES_LABEL_EM` (macro, line 18) `#define FILES_LABEL_EM`
  - `FILES_BTN_PX` (macro, line 19) `#define FILES_BTN_PX`
- Depends on: `gui/bui_shared.h`, `include/form.h`, `include/page_view.h`


Next: [KB_gui_p3.md](KB_gui_p3.md)
