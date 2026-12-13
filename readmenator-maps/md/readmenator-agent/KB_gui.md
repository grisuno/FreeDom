# Subsystem: gui (page 1 of 5)
Pages: [KB_gui.md](KB_gui.md), [KB_gui_p2.md](KB_gui_p2.md), [KB_gui_p3.md](KB_gui_p3.md), [KB_gui_p4.md](KB_gui_p4.md), [KB_gui_p5.md](KB_gui_p5.md)

## gui/browser_ui.c
- Doc: now_ms: Owns the window lifecycle: shm buffers, the redraw entry point, the pointer, the...
- Layer: presentation
- Language: c
- Symbols:
  - `now_ms` (function, line 18) `uint64_t now_ms(void)`
  - `apply_theme` (function, line 24) `void apply_theme(browser_window *w)`
  - `apply_zoom` (function, line 38) `void apply_zoom(browser_window *w)`
  - `buffer_release` (function, line 49) `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `fb_buffer_release` (function, line 60) `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `destroy_buffer` (function, line 63) `static void destroy_buffer(browser_window *w)`
  - `make_slot` (function, line 73) `static int make_slot(browser_window *w, int i, size_t size, int stride)`
  - `ensure_buffer` (function, line 98) `int ensure_buffer(browser_window *w)`
  - `set_cursor` (function, line 119) `static void set_cursor(browser_window *w, int cur_kind)`
  - `element` (function, line 149) `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand
 * even without...`
  - `update_hover` (function, line 161) `void update_hover(browser_window *w)`
  - `update_hover_inner` (function, line 167) `static void update_hover_inner(browser_window *w)`
  - `ptr_enter` (function, line 210) `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
  - `ptr_leave` (function, line 228) `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
  - `ptr_motion` (function, line 245) `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
  - `stop_loading` (function, line 276) `int stop_loading(browser_window *w)`
  - `load_current` (function, line 288) `void load_current(browser_window *w)`
  - `go_omnibox` (function, line 301) `void go_omnibox(browser_window *w)`
  - `ptr_button` (function, line 344) `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...`
  - `scroll_line_px` (function, line 619) `double scroll_line_px(const browser_window *w)`
  - `scroll_max` (function, line 624) `double scroll_max(const browser_window *w)`
  - `smooth_scroll_step` (function, line 640) `static int smooth_scroll_step(browser_window *w)`
  - `scroll_goal` (function, line 651) `double scroll_goal(browser_window *w)`
  - `scroll_animate_to_ms` (function, line 658) `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)`
  - `scroll_animate_to` (function, line 676) `void scroll_animate_to(browser_window *w, double target)`
  - `ptr_axis` (function, line 680) `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
  - `ptr_frame` (function, line 713) `static void ptr_frame(void *d, struct wl_pointer *p)`
  - `ptr_axis_source` (function, line 719) `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)`
  - `ptr_axis_stop` (function, line 724) `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)`
  - `ptr_axis_discrete` (function, line 728) `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)`
  - `seat_caps` (function, line 746) `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
  - `seat_name` (function, line 757) `static void seat_name(void *d, struct wl_seat *s, const char *name)`
  - `registry_global` (function, line 764) `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
  - `registry_remove` (function, line 786) `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
  - `eval_dump_console` (function, line 796) `static void eval_dump_console(FILE *fp, const char *who, const fb_buffer *fc)`
  - `gui_is_idle` (function, line 807) `static int gui_is_idle(const browser_window *w)`
  - `gui_timing_step` (function, line 813) `static int gui_timing_step(browser_window *w, uint64_t now)`
  - `gui_eval_step` (function, line 830) `static int gui_eval_step(browser_window *w, uint64_t now)`
  - `startup_abort_release` (function, line 868) `static void startup_abort_release(browser_window *w)`
  - `absolute_start` (function, line 883) `static const char *absolute_start(const char *start, char *abs, size_t cap)`
  - `ui_run_browser` (function, line 889) `ui_status ui_run_browser(const char *start_url_arg)`
  - `cost` (function, line 1383) `* measured cost (floor 33 ms = the existing ~30 fps ceiling):
             * cheap pages paint at...`
  - `saving` (function, line 914) `* disables saving (never clobber);`
  - `redraws` (function, line 1020) `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...`
  - `moves` (function, line 1033) `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...`
  - `flow` (function, line 1361) `* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player...`
  - `_GNU_SOURCE` (macro, line 10) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/browser_ui_internal.h
- Doc: bui_chrome_view: ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to a palette...
- Layer: presentation
- Language: h
- Symbols:
  - `ui_rgb` (struct, line 41)
  - `ui_theme` (struct, line 43)
  - `bui_chrome_view` (struct, line 132)
  - `bui_find_view` (struct, line 151)
  - `bui_menu_view` (struct, line 202)
  - `ui_theme_mode` (enum, line 107)
  - `b` (type_alias, line 40) `typedef struct ui_rgb { double r, g, b;`
  - `body_font` (type_alias, line 42) `typedef struct ui_theme { double body_font;`
  - `set_rgb` (function, line 120) `void set_rgb(cairo_t *cr, ui_rgb c);`
  - `bui_paint_findbar` (function, line 164) `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);`
  - `bui_chrome_font` (function, line 166) `void bui_chrome_font(cairo_t *cr, double size);`
  - `bui_paint_chrome` (function, line 168) `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);`
  - `bui_url_text_x` (function, line 171) `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);`
  - `bui_url_index_at` (function, line 173) `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);`
  - `bui_round_rect` (function, line 175) `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);`
  - `bui_paint_video_bar` (function, line 180) `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total);`
  - `bui_paint_site_panel` (function, line 184) `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);`
  - `bui_paint_link_status` (function, line 191) `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...`
  - `bui_link_status_flips` (function, line 196) `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);`
  - `bui_paint_menu` (function, line 211) `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);`
  - `area` (function, line 216) `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...`
  - `FREEDOM_BROWSER_UI_INTERNAL_H` (macro, line 2) `#define FREEDOM_BROWSER_UI_INTERNAL_H`
  - `UI_FONT_SIZE` (macro, line 30) `#define UI_FONT_SIZE`
  - `UI_TEXT_MARGIN` (macro, line 31) `#define UI_TEXT_MARGIN`
  - `UI_HEADING_LEVELS` (macro, line 32) `#define UI_HEADING_LEVELS`
  - `BUI_CHROME_FONT` (macro, line 127) `#define BUI_CHROME_FONT`
  - `BUI_CHROME_FONT_SIZE` (macro, line 128) `#define BUI_CHROME_FONT_SIZE`
  - `BUI_URL_FONT_SIZE` (macro, line 129) `#define BUI_URL_FONT_SIZE`
- Depends on: `include/app_menu.h`, `include/chrome_layout.h`, `include/freedom_config.h`, `include/link_preview.h`, `include/video_controls.h`
- Imported by: `gui/bui_chrome.c`, `gui/bui_mask_img.c`, `gui/bui_menu.c`, `gui/bui_theme.c`, `gui/bui_window.h`

## gui/bui_border.c
- Doc: bui_border -- the four borders of a box (CSS Backgrounds 3 section 5).
- Layer: utility
- Language: c
- Symbols:
  - `border_default_color` (function, line 9) `int border_default_color(const ui_theme *th)`
  - `paint_box_borders` (function, line 82) `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h,
   ...`
  - `cairo_set_dash` (function, line 116) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 119) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 165) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 168) `cairo_set_dash(cr, (double[])`
  - `set_rgb` (function, line 202) `set_rgb(cr, (ui_rgb)`
  - `convention` (function, line 188) `* on the 3D bevel convention (light top/left, dark right/bottom). */ int is_3d = (style == CSS_BST_GROOVE || style...`
- Depends on: `gui/bui_shared.h`

## gui/bui_boxes.c
- Doc: rc_box_context: Content rect (left, width) the current run/box is laid out in: the innermost...
- Layer: utility
- Language: c
- Symbols:
  - `box_line_visible` (function, line 13) `int box_line_visible(int style)`
  - `col_spend_free_space` (function, line 16) `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)`
  - `close_top_box` (function, line 69) `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `wins` (function, line 115) `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
  - `rc_box_context` (function, line 227) `void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_l...`
  - `box_margin_top` (function, line 254) `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `box_margin_bottom` (function, line 261) `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `children` (function, line 271) `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
  - `column` (function, line 522) `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
  - `box_path_has` (function, line 616) `int box_path_has(const rd_doc *doc, int block_id, int want)`
  - `columns` (function, line 630) `* each card made 1080px columns (huggingface, github). */
int deepest_open_on_path(const rc_state...`
  - `float_item_stop` (function, line 647) `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)`
  - `nested_stop` (function, line 666) `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)`
  - `table_box_shrink_width` (function, line 677) `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...`
  - `run_out_of_flow_below` (function, line 728) `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)`
  - `box_shrink_width` (function, line 738) `double box_shrink_width(cairo_t *cr, const browser_window *w,
                               cons...`
  - `reconcile_boxes_below` (function, line 847) `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                                ...`
  - `reconcile_boxes` (function, line 1017) `void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_layout ...`
  - `multicol_fragment` (function, line 10) `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);`
  - `behind` (function, line 280) `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...`
  - `picture` (function, line 854) `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...`
  - `treatment` (function, line 918) `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...`
  - `it` (function, line 993) `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_chrome.c
- Doc: tab_path: void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r) {...
- Layer: utility
- Language: c
- Symbols:
  - `bui_round_rect` (function, line 35) `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r)`
  - `tab_path` (function, line 48) `static void tab_path(cairo_t *cr, chl_rect t, double r)`
  - `set_rgba` (function, line 57) `static void set_rgba(cairo_t *cr, ui_rgb c, double a)`
  - `bui_chrome_font` (function, line 61) `void bui_chrome_font(cairo_t *cr, double size)`
  - `rcx` (function, line 66) `static double rcx(chl_rect r)`
  - `rcy` (function, line 67) `static double rcy(chl_rect r)`
  - `icon_stroke` (function, line 69) `static void icon_stroke(cairo_t *cr)`
  - `icon_arrow` (function, line 76) `static void icon_arrow(cairo_t *cr, double cx, double cy, int dir)`
  - `icon_reload` (function, line 87) `static void icon_reload(cairo_t *cr, double cx, double cy)`
  - `icon_menu` (function, line 99) `static void icon_menu(cairo_t *cr, double cx, double cy)`
  - `icon_cross` (function, line 107) `static void icon_cross(cairo_t *cr, double cx, double cy, double h)`
  - `icon_plus` (function, line 115) `static void icon_plus(cairo_t *cr, double cx, double cy, double h)`
  - `spinner` (function, line 123) `static void spinner(cairo_t *cr, ui_rgb c, double cx, double cy, double phase)`
  - `glyph_shield` (function, line 137) `static void glyph_shield(cairo_t *cr, double cx, double cy, int check, int fill)`
  - `glyph_lock` (function, line 161) `static void glyph_lock(cairo_t *cr, double cx, double cy)`
  - `glyph_warning` (function, line 173) `static void glyph_warning(cairo_t *cr, double cx, double cy)`
  - `glyph_overlay` (function, line 192) `static void glyph_overlay(cairo_t *cr, double cx, double cy)`
  - `glyph_page` (function, line 200) `static void glyph_page(cairo_t *cr, double cx, double cy)`
  - `glyph_info` (function, line 210) `static void glyph_info(cairo_t *cr, double cx, double cy)`
  - `paint_identity` (function, line 220) `static void paint_identity(cairo_t *cr, const bui_chrome_view *v)`
  - `star_path` (function, line 269) `static void star_path(cairo_t *cr, double cx, double cy, double ro)`
  - `paint_star` (function, line 280) `static void paint_star(cairo_t *cr, const bui_chrome_view *v)`
  - `url_text_end` (function, line 302) `static double url_text_end(const bui_chrome_view *v)`
  - `utf8_next` (function, line 310) `static size_t utf8_next(const char *s, size_t n, size_t i)`
  - `text_w` (function, line 317) `static double text_w(cairo_t *cr, const char *s, size_t n)`
  - `show_n` (function, line 327) `static void show_n(cairo_t *cr, const char *s, size_t n)`
  - `bui_url_text_x` (function, line 335) `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift)`
  - `bui_url_index_at` (function, line 349) `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x)`
  - `paint_url` (function, line 386) `static void paint_url(cairo_t *cr, const bui_chrome_view *v)`
  - `round_button` (function, line 459) `static void round_button(cairo_t *cr, const bui_chrome_view *v, chl_rect r, chl_part part,
      ...`
  - `paint_toolbar` (function, line 470) `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)`
  - `tab_title` (function, line 489) `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,
                      d...`
  - `icon_side_chevron` (function, line 521) `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)`
  - `paint_tabstrip` (function, line 554) `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)`
  - `bui_paint_chrome` (function, line 648) `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)`
  - `paint_find_field` (function, line 665) `static void paint_find_field(cairo_t *cr, const bui_find_view *v)`
  - `find_button` (function, line 714) `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,
    ...`
  - `icon_chevron` (function, line 726) `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)`
  - `bui_paint_findbar` (function, line 734) `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)`
  - `mix_rgb` (function, line 787) `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)`
  - `tone_rgb` (function, line 795) `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)`
  - `text_in` (function, line 806) `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top,
...`
  - `bui_paint_site_panel` (function, line 817) `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,
 ...`
  - `bui_paint_video_bar` (function, line 905) `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)`
  - `bui_link_status_flips` (function, line 964) `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)`
  - `bui_paint_link_status` (function, line 968) `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,
 ...`
  - `BUI_TWO_PI` (macro, line 18) `#define BUI_TWO_PI`
  - `BUI_ICON_LINE` (macro, line 19) `#define BUI_ICON_LINE`
  - `BUI_TAB_RADIUS` (macro, line 20) `#define BUI_TAB_RADIUS`
  - `BUI_PILL_RADIUS` (macro, line 21) `#define BUI_PILL_RADIUS`
  - `BUI_TAB_PAD` (macro, line 22) `#define BUI_TAB_PAD`
  - `BUI_TAB_FADE` (macro, line 23) `#define BUI_TAB_FADE`
  - `BUI_SPINNER_R` (macro, line 24) `#define BUI_SPINNER_R`
  - `BUI_STOP_HALF` (macro, line 25) `#define BUI_STOP_HALF`
  - `BUI_URL_TEXT_PAD` (macro, line 26) `#define BUI_URL_TEXT_PAD`
  - `BUI_URL_END_PAD` (macro, line 27) `#define BUI_URL_END_PAD`
  - `BUI_FOCUS_RING` (macro, line 28) `#define BUI_FOCUS_RING`
  - `BUI_INACTIVE_TEXT` (macro, line 29) `#define BUI_INACTIVE_TEXT`
  - `BUI_DISABLED` (macro, line 30) `#define BUI_DISABLED`
  - `BUI_URL_MEASURE` (macro, line 31) `#define BUI_URL_MEASURE`
  - `BUI_SP_RADIUS` (macro, line 783) `#define BUI_SP_RADIUS`
  - `BUI_SP_LABEL_W` (macro, line 784) `#define BUI_SP_LABEL_W`
  - `BUI_VBAR_ALPHA` (macro, line 900) `#define BUI_VBAR_ALPHA`
  - `BUI_VTRACK_ALPHA` (macro, line 901) `#define BUI_VTRACK_ALPHA`
  - `BUI_VKNOB_R` (macro, line 902) `#define BUI_VKNOB_R`
  - `BUI_VTEXT_SIZE` (macro, line 903) `#define BUI_VTEXT_SIZE`
  - `BUI_LS_PAD_X` (macro, line 958) `#define BUI_LS_PAD_X`
  - `BUI_LS_PAD_Y` (macro, line 959) `#define BUI_LS_PAD_Y`
  - `BUI_LS_RADIUS` (macro, line 960) `#define BUI_LS_RADIUS`
  - `BUI_LS_MAX_FRAC` (macro, line 961) `#define BUI_LS_MAX_FRAC`
  - `BUI_LS_FONT` (macro, line 962) `#define BUI_LS_FONT`
- Depends on: `gui/browser_ui_internal.h`

## gui/bui_clamp.c
- Doc: bui_clamp -- line-clamp (CSS Overflow 4 "line-clamp"): a block keeps its first N line boxes
- Layer: utility
- Language: c
- Symbols:
  - `stack` (function, line 6) `* box stack (close_top_box) and a flex/grid item (layout_container) -- come through here. */

#in...`
  - `clamp_lines` (function, line 52) `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right)`
- Depends on: `gui/bui_shared.h`

## gui/bui_container.c
- Doc: block_is_oof: True iff the block lives inside an out-of-flow (absolute/fixed) subtree: Stage 2...
- Layer: infrastructure
- Language: c
- Symbols:
  - `block_is_oof` (function, line 24) `static int block_is_oof(const rd_doc *doc, const rd_block *bk)`
  - `item_vmargins` (function, line 103) `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
          ...`
  - `container_inner_h` (function, line 124) `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)`
  - `cont_next_item` (function, line 159) `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)`
  - `table_item_slot` (function, line 176) `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)`
  - `table_solve` (function, line 193) `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...`
  - `layout_container` (function, line 413) `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                       ...`
  - `slot` (function, line 630) `* layout slot (item 0 → rightmost, last item → leftmost). */
    if (use_flex && cdv.direction ==...`
  - `container_inner_h` (function, line 1438) `container_inner_h(doc, ncd, content_w) <= 0.0)`
  - `TABLE` (function, line 12) `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...`
  - `axis` (function, line 562) `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...`
  - `struct` (function, line 778) `* struct (0 = auto);`
  - `descriptor` (function, line 787) `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);`
  - `builds` (function, line 1042) `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);`
  - `flow` (function, line 1147) `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...`
  - `own` (function, line 1195) `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...`
  - `box` (function, line 1251) `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...`
  - `items` (function, line 1282) `* items (Flexbox 4.2);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_control.c
- Doc: bui_control -- native form controls: their font, sizes and painting.
- Layer: utility
- Language: c
- Symbols:
  - `input_box_width` (function, line 11) `double input_box_width(double content_w)`
  - `input_field_width` (function, line 32) `double input_field_width(const browser_window *w, const rd_block *b, double content_w)`
  - `control_pad` (function, line 38) `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)`
  - `next_option` (function, line 51) `static const char *next_option(const char **cursor, const char **value, size_t *vlen,
           ...`
  - `select_box_width` (function, line 67) `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)`
  - `control_font` (function, line 83) `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)`
  - `button_box_width` (function, line 93) `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                     ...`
  - `control_atom_box` (function, line 105) `int control_atom_box(const rd_doc *doc, const rd_block *b)`
  - `control_content_width` (function, line 115) `double control_content_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail_w)`
  - `control_atom_width` (function, line 131) `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,
              ...`
  - `paint_button_face` (function, line 143) `static void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,
         ...`
  - `set_rgb` (function, line 188) `else set_rgb(cr, (b->fg_rgb >= 0) ? rgb_from_packed(b->fg_rgb) : (ui_rgb)`
  - `set_rgb` (function, line 258) `else set_rgb(cr, (b->fg_rgb >= 0) ? rgb_from_packed(b->fg_rgb) : (ui_rgb)`
  - `rd_build` (function, line 563) `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_docflow.c
- Doc: defer_root_of: An in-flow positioned subtree that follows an out-of-flow box in the tree paints...
- Layer: utility
- Language: c
- Symbols:
  - `count` (function, line 17) `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
  - `approximation` (function, line 36) `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
  - `page` (function, line 269) `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
  - `position_doc` (function, line 285) `void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                       ...`
  - `position_boxes` (function, line 291) `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
  - `defer_root_of` (function, line 473) `int defer_root_of(const rc_layout *L, int bid)`
  - `defer_wants` (function, line 481) `int defer_wants(const rc_layout *L, int bid, int only_root)`
  - `blit_image_box` (function, line 490) `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                        ...`
  - `paint_image_row` (function, line 584) `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
  - `it` (function, line 180) `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);`
  - `margin` (function, line 219) `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...`
  - `one` (function, line 383) `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_events.c
- Doc: ensure_download_dir: Builds ~/Downloads/freedom into out and creates both levels (best effort...
- Layer: infrastructure
- Language: c
- Symbols:
  - `ensure_download_dir` (function, line 19) `static int ensure_download_dir(char *out, size_t outsz)`
  - `write_file_atomic` (function, line 34) `static int write_file_atomic(const char *path, const void *bytes, size_t len)`
  - `save_download` (function, line 56) `static void save_download(browser_window *w, const char *url, const char *bytes,
                ...`
  - `save_current_page` (function, line 89) `void save_current_page(browser_window *w)`
  - `adopt_document` (function, line 100) `static void adopt_document(browser_window *w, fetch_job *j)`
  - `show_preview` (function, line 121) `static void show_preview(browser_window *w, fetch_job *j)`
  - `preview_drop` (function, line 135) `void preview_drop(browser_window *w)`
  - `preview_step` (function, line 141) `int preview_step(browser_window *w, uint64_t now)`
  - `deliver_fetch_result` (function, line 174) `void deliver_fetch_result(browser_window *w, fetch_job *j)`
  - `drain_fetch_results` (function, line 248) `void drain_fetch_results(browser_window *w)`
  - `toggle_choice` (function, line 295) `void toggle_choice(browser_window *w, const rd_block *ctl)`
  - `submit_form_now` (function, line 329) `void submit_form_now(browser_window *w, const rd_block *rep)`
  - `toggle_reader` (function, line 416) `void toggle_reader(browser_window *w)`
  - `reopen_closed_tab` (function, line 427) `void reopen_closed_tab(browser_window *w)`
  - `open_site_panel` (function, line 434) `void open_site_panel(browser_window *w)`
  - `menu_checked_bits` (function, line 442) `static unsigned menu_checked_bits(const browser_window *w)`
  - `menu_activate` (function, line 454) `void menu_activate(browser_window *w, int row, am_part part)`
  - `draw_menu` (function, line 484) `static void draw_menu(cairo_t *cr, browser_window *w)`
  - `draw_toast` (function, line 518) `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)`
  - `page_identity` (function, line 544) `static chl_identity page_identity(const browser_window *w)`
  - `site_panel_now` (function, line 550) `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)`
  - `draw_site_panel` (function, line 570) `static void draw_site_panel(cairo_t *cr, browser_window *w)`
  - `site_panel_act` (function, line 578) `void site_panel_act(browser_window *w, sp_action a)`
  - `chrome_view_fill` (function, line 585) `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
              ...`
  - `paint_chrome` (function, line 616) `static void paint_chrome(cairo_t *cr, browser_window *w)`
  - `draw_omnibox` (function, line 628) `static void draw_omnibox(cairo_t *cr, browser_window *w)`
  - `draw_findbar` (function, line 663) `static void draw_findbar(cairo_t *cr, browser_window *w)`
  - `paint` (function, line 678) `static void paint(browser_window *w)`
  - `redraw` (function, line 783) `void redraw(browser_window *w)`
  - `wm_base_ping` (function, line 833) `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
  - `xdg_surface_configure` (function, line 839) `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `toplevel_configure` (function, line 847) `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
  - `wl_array_for_each` (function, line 863) `wl_array_for_each(st, states)`
  - `toplevel_close` (function, line 869) `static void toplevel_close(void *data, struct xdg_toplevel *t)`
  - `deco_configure` (function, line 878) `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`
  - `it` (function, line 241) `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);`
  - `resizes` (function, line 855) `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_export.c
- Doc: write_doc_pdf: Writes the window's current laid-out document to a vector PDF at `path`...
- Layer: utility
- Language: c
- Symbols:
  - `write_doc_pdf` (function, line 26) `static long write_doc_pdf(browser_window *w, const char *path)`
  - `export_pdf` (function, line 136) `void export_pdf(browser_window *w)`
  - `ui_persisted_prefs` (function, line 174) `int ui_persisted_prefs(prefs_state *out)`
  - `ui_render_viewport_w` (function, line 185) `int ui_render_viewport_w(void)`
  - `paint_png_inflow` (function, line 191) `static void paint_png_inflow(const png_flow_ctx *c, int only_root)`
  - `paint_png_deferred` (function, line 228) `static void paint_png_deferred(void *ctx, int root)`
  - `paint_doc_surface` (function, line 259) `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
  ...`
  - `write_doc_png` (function, line 348) `static long write_doc_png(browser_window *w, const char *path)`
  - `render_frame_surface` (function, line 360) `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,
     ...`
  - `live_frame_view` (function, line 409) `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
             ...`
  - `fill_frame_slot` (function, line 423) `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
                      ...`
  - `refresh_canvas_slots` (function, line 452) `void refresh_canvas_slots(browser_window *w)`
  - `ensure_image_slots` (function, line 470) `static int ensure_image_slots(browser_window *w)`
  - `ensure_bg_slots` (function, line 500) `static void ensure_bg_slots(browser_window *w)`
  - `image_fill` (function, line 531) `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
     ...`
  - `frame_image_land` (function, line 557) `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)`
  - `images_land` (function, line 569) `void images_land(browser_window *w)`
  - `refresh_frame_images` (function, line 594) `void refresh_frame_images(browser_window *w)`
  - `export_png` (function, line 618) `void export_png(browser_window *w)`
  - `caller` (function, line 652) `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path ve...`
  - `ui_render_png` (function, line 675) `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)`
  - `render_doc_images` (function, line 735) `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
              ...`
  - `ui_render_png_images` (function, line 768) `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_render_png_frames` (function, line 774) `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_render_pdf_images` (function, line 780) `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
  - `ui_dump_layout` (function, line 795) `ui_status ui_dump_layout(const rd_doc *doc)`
  - `first` (function, line 189) `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);`
  - `origin` (function, line 731) `* top_url is the page origin (https or file://);`
  - `in` (function, line 817) `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_fetch.c
- Doc: fetch_job_cancelled: Polled by libcurl on the fetch thread: a job whose navigation was...
- Layer: utility
- Language: c
- Symbols:
  - `fetch_job_free` (function, line 19) `void fetch_job_free(fetch_job *j)`
  - `fetch_job_cancelled` (function, line 46) `static int fetch_job_cancelled(void *ctx)`
  - `fetch_thread` (function, line 54) `static void *fetch_thread(void *arg)`
  - `nav_supersede` (function, line 115) `void nav_supersede(browser_window *w)`
  - `fetch_launch` (function, line 123) `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
                      ...`
  - `memo_surface_free` (function, line 182) `void memo_surface_free(void *v)`
  - `fetch_decode_image` (function, line 183) `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
    ...`
  - `fetch_decode_image_now` (function, line 220) `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
...`
  - `is_frame_href` (function, line 279) `int is_frame_href(const char *href)`
  - `is_canvas_href` (function, line 282) `int is_canvas_href(const char *href)`
  - `fill_canvas_slot` (function, line 286) `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)`
  - `page_images` (function, line 304) `static il_loader *page_images(browser_window *w)`
  - `frame_image_ask` (function, line 311) `static void frame_image_ask(browser_window *w, const char *href)`
  - `image_ask` (function, line 324) `void image_ask(browser_window *w, const char *href, int *state)`
  - `load_images` (function, line 337) `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
            ...`
  - `page_js_host_allowlisted` (function, line 498) `int page_js_host_allowlisted(const browser_window *w)`
  - `compute_page_js` (function, line 504) `int compute_page_js(const browser_window *w)`
  - `page_wc` (function, line 519) `wc_caps page_wc(const browser_window *w)`
  - `wc_derive` (function, line 520) `return wc_derive((wc_input)`
  - `seed_session_cookies` (function, line 533) `void seed_session_cookies(tab *t, int trusted, const char *url)`
  - `seed_local_storage` (function, line 557) `void seed_local_storage(browser_window *w, tab *t, int trusted)`
  - `collect_local_storage` (function, line 572) `void collect_local_storage(browser_window *w, const tab_page *page)`
  - `foldback_session_cookies` (function, line 582) `static void foldback_session_cookies(const char *url, const char *jar)`
  - `live_close` (function, line 597) `static void live_close(page_live *l)`
  - `live_release` (function, line 626) `void live_release(page_live *l)`
  - `close_page_worker` (function, line 633) `void close_page_worker(browser_window *w)`
  - `drop_repl_worker` (function, line 638) `void drop_repl_worker(browser_window *w)`
  - `gui_viewport_w` (function, line 650) `int gui_viewport_w(const browser_window *w)`
  - `schedule_js_tick` (function, line 664) `void schedule_js_tick(browser_window *w, int next_ms)`
  - `gui_load_free` (function, line 675) `static void gui_load_free(gui_load *g)`
  - `gui_load_new` (function, line 687) `static gui_load *gui_load_new(browser_window *w, const char *html, size_t len, const char *top)`
  - `stage_thread` (function, line 734) `static void *stage_thread(void *arg)`
  - `stage_launch` (function, line 742) `static int stage_launch(browser_window *w, fetch_job *j)`
  - `fonts_drop` (function, line 753) `void fonts_drop(pgl_fonts *f)`
  - `fonts_sync` (function, line 762) `void fonts_sync(browser_window *w)`
  - `show_images` (function, line 806) `void show_images(browser_window *w)`
  - `render_current_ex` (function, line 940) `void render_current_ex(browser_window *w, int allow_js_nav)`
  - `post_preview` (function, line 953) `static void post_preview(void *ctx, char *title, pv_view *view)`
  - `render_current` (function, line 1003) `void render_current(browser_window *w)`
  - `show_busy` (function, line 1036) `void show_busy(browser_window *w)`
  - `show_fetch_error` (function, line 1045) `void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                         ...`
  - `identity_load` (function, line 1112) `void identity_load(browser_window *w)`
  - `records` (function, line 3) `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...`
  - `string` (function, line 425) `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...`
  - `toggle` (function, line 487) `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...`
  - `window` (function, line 697) `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...`
  - `ALIVE` (function, line 912) `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p2.md](KB_gui_p2.md)
