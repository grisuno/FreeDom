# Subsystem: gui (page 1 of 6)
Pages: [KB_gui.md](KB_gui.md), [KB_gui_p2.md](KB_gui_p2.md), [KB_gui_p3.md](KB_gui_p3.md), [KB_gui_p4.md](KB_gui_p4.md), [KB_gui_p5.md](KB_gui_p5.md), [KB_gui_p6.md](KB_gui_p6.md)

## gui/browser_ui.c
- Doc: now_ms: seat/registry wiring and the public API (include/ui.h).
- Layer: presentation
- Language: c
- Symbols:
  - `now_ms` (function, line 19) `uint64_t now_ms(void)`
  - `apply_theme` (function, line 25) `void apply_theme(browser_window *w)`
  - `apply_zoom` (function, line 39) `void apply_zoom(browser_window *w)`
  - `buffer_release` (function, line 50) `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `fb_buffer_release` (function, line 61) `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `destroy_buffer` (function, line 64) `static void destroy_buffer(browser_window *w)`
  - `make_slot` (function, line 74) `static int make_slot(browser_window *w, int i, size_t size, int stride)`
  - `ensure_buffer` (function, line 99) `int ensure_buffer(browser_window *w)`
  - `set_cursor` (function, line 120) `static void set_cursor(browser_window *w, int cur_kind)`
  - `element` (function, line 150) `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand
 * even without...`
  - `update_hover` (function, line 162) `void update_hover(browser_window *w)`
  - `update_hover_inner` (function, line 168) `static void update_hover_inner(browser_window *w)`
  - `ptr_enter` (function, line 213) `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
  - `ptr_leave` (function, line 231) `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
  - `ptr_motion` (function, line 249) `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
  - `stop_loading` (function, line 281) `int stop_loading(browser_window *w)`
  - `load_current` (function, line 293) `void load_current(browser_window *w)`
  - `go_omnibox` (function, line 306) `void go_omnibox(browser_window *w)`
  - `ptr_button` (function, line 360) `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...`
  - `scroll_line_px` (function, line 645) `double scroll_line_px(const browser_window *w)`
  - `scroll_max` (function, line 650) `double scroll_max(const browser_window *w)`
  - `smooth_scroll_step` (function, line 666) `static int smooth_scroll_step(browser_window *w)`
  - `scroll_goal` (function, line 677) `double scroll_goal(browser_window *w)`
  - `scroll_animate_to_ms` (function, line 684) `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)`
  - `scroll_animate_to` (function, line 702) `void scroll_animate_to(browser_window *w, double target)`
  - `ptr_axis` (function, line 706) `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
  - `ptr_frame` (function, line 739) `static void ptr_frame(void *d, struct wl_pointer *p)`
  - `ptr_axis_source` (function, line 745) `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)`
  - `ptr_axis_stop` (function, line 750) `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)`
  - `ptr_axis_discrete` (function, line 754) `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)`
  - `seat_caps` (function, line 772) `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
  - `seat_name` (function, line 783) `static void seat_name(void *d, struct wl_seat *s, const char *name)`
  - `registry_global` (function, line 790) `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
  - `registry_remove` (function, line 812) `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
  - `eval_dump_console` (function, line 822) `static void eval_dump_console(FILE *fp, const char *who, const fb_buffer *fc)`
  - `gui_is_idle` (function, line 833) `static int gui_is_idle(const browser_window *w)`
  - `gui_timing_step` (function, line 839) `static int gui_timing_step(browser_window *w, uint64_t now)`
  - `gui_eval_step` (function, line 874) `static int gui_eval_step(browser_window *w, uint64_t now)`
  - `http_cache_enable` (function, line 913) `void http_cache_enable(browser_window *w, int on)`
  - `startup_abort_release` (function, line 933) `static void startup_abort_release(browser_window *w)`
  - `absolute_start` (function, line 948) `static const char *absolute_start(const char *start, char *abs, size_t cap)`
  - `ui_run_browser` (function, line 954) `ui_status ui_run_browser(const char *start_url_arg)`
  - `cost` (function, line 1461) `* measured cost (floor 33 ms = the existing ~30 fps ceiling):
             * cheap pages paint at...`
  - `saving` (function, line 979) `* disables saving (never clobber);`
  - `redraws` (function, line 1073) `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...`
  - `moves` (function, line 1086) `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...`
  - `flow` (function, line 1439) `* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player...`
  - `_GNU_SOURCE` (macro, line 10) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`, `include/dom_debug.h`

## gui/browser_ui_internal.h
- Doc: bui_chrome_view: ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to a palette...
- Layer: presentation
- Language: h
- Symbols:
  - `ui_rgb` (struct, line 41)
  - `ui_theme` (struct, line 43)
  - `bui_chrome_view` (struct, line 132)
  - `bui_find_view` (struct, line 153)
  - `bui_menu_view` (struct, line 204)
  - `ui_theme_mode` (enum, line 107)
  - `b` (type_alias, line 40) `typedef struct ui_rgb { double r, g, b;`
  - `body_font` (type_alias, line 42) `typedef struct ui_theme { double body_font;`
  - `set_rgb` (function, line 120) `void set_rgb(cairo_t *cr, ui_rgb c);`
  - `bui_paint_findbar` (function, line 166) `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);`
  - `bui_chrome_font` (function, line 168) `void bui_chrome_font(cairo_t *cr, double size);`
  - `bui_paint_chrome` (function, line 170) `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);`
  - `bui_url_text_x` (function, line 173) `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);`
  - `bui_url_index_at` (function, line 175) `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);`
  - `bui_round_rect` (function, line 177) `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);`
  - `bui_paint_video_bar` (function, line 182) `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total);`
  - `bui_paint_site_panel` (function, line 186) `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);`
  - `bui_paint_link_status` (function, line 193) `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...`
  - `bui_link_status_flips` (function, line 198) `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);`
  - `bui_paint_menu` (function, line 213) `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);`
  - `area` (function, line 218) `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...`
  - `FREEDOM_BROWSER_UI_INTERNAL_H` (macro, line 2) `#define FREEDOM_BROWSER_UI_INTERNAL_H`
  - `UI_FONT_SIZE` (macro, line 30) `#define UI_FONT_SIZE`
  - `UI_TEXT_MARGIN` (macro, line 31) `#define UI_TEXT_MARGIN`
  - `UI_HEADING_LEVELS` (macro, line 32) `#define UI_HEADING_LEVELS`
  - `BUI_CHROME_FONT` (macro, line 127) `#define BUI_CHROME_FONT`
  - `BUI_CHROME_FONT_SIZE` (macro, line 128) `#define BUI_CHROME_FONT_SIZE`
  - `BUI_URL_FONT_SIZE` (macro, line 129) `#define BUI_URL_FONT_SIZE`
- Depends on: `include/app_menu.h`, `include/chrome_layout.h`, `include/freedom_config.h`, `include/link_preview.h`, `include/video_controls.h`
- Imported by: `gui/bui_chrome.c`, `gui/bui_mask_img.c`, `gui/bui_menu.c`, `gui/bui_theme.c`, `gui/bui_window.h`

## gui/bui_bfc.c
- Doc: reroot_run: One run of the view: the founder's float is gone (it is the root), and a run whose...
- Layer: utility
- Language: c
- Symbols:
  - `reroot_run` (function, line 13) `static void reroot_run(rd_block *b, int key, int fbx)`
  - `name_outer_founders` (function, line 31) `static void name_outer_founders(const rd_doc *vd, rd_block *blk, size_t n, int *run_of_box)`
  - `drop_founder_clear` (function, line 57) `static void drop_founder_clear(rd_block *blk, size_t n)`
  - `settle_atom_runs` (function, line 71) `static void settle_atom_runs(const rd_doc *vd, rd_block *blk, size_t n, int atom, int valign)`
  - `original_run` (function, line 86) `static const rd_block *original_run(const rd_block *p, const rd_block *copy, size_t n,
          ...`
  - `absorb` (function, line 92) `static void absorb(rc_layout *L, rc_layout *Ls, double view_w, double dy, const rd_block *copy,
 ...`
  - `adopt_text_bufs` (function, line 127) `static int adopt_text_bufs(rc_layout *L, rc_layout *Ls)`
  - `blank_gap_run` (function, line 142) `int blank_gap_run(const rd_block *b)`
  - `float_gap_end` (function, line 151) `size_t float_gap_end(const rd_doc *doc, size_t k)`
  - `float_founder_box` (function, line 163) `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key)`
  - `layout_bfc` (function, line 180) `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,
        ...`
  - `lift_line` (function, line 226) `static rc_frag *lift_line(rc_layout *L, const rc_state *s, size_t *held)`
  - `lower_line` (function, line 235) `static void lower_line(rc_layout *L, rc_state *s, rc_frag *line, size_t held)`
  - `float_beside_line` (function, line 249) `int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
  - `unopened_atom` (function, line 305) `static int unopened_atom(const rc_state *s, const rd_doc *doc, const rd_block *b)`
  - `last_baseline` (function, line 334) `static double last_baseline(const rc_layout *L, size_t r0, size_t r1)`
  - `flow_line_atom` (function, line 342) `size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
  - `place_line_atom` (function, line 444) `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row)`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_border.c
- Doc: bui_border -- the four borders of a box (CSS Backgrounds 3 section 5).
- Layer: utility
- Language: c
- Symbols:
  - `border_default_color` (function, line 9) `int border_default_color(const ui_theme *th)`
  - `set_bevel` (function, line 16) `static void set_bevel(cairo_t *cr, int col, int dark)`
  - `set_rgb` (function, line 19) `set_rgb(cr, (ui_rgb)`
  - `side_color` (function, line 23) `static int side_color(int style, int col, int k, const ui_theme *th)`
  - `paint_box_borders` (function, line 100) `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h,
   ...`
  - `cairo_set_dash` (function, line 132) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 135) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 181) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 184) `cairo_set_dash(cr, (double[])`
- Depends on: `gui/bui_shared.h`

## gui/bui_boxes.c
- Doc: rc_box_context: Content rect (left, width) the current run/box is laid out in: the innermost...
- Layer: utility
- Language: c
- Symbols:
  - `box_line_visible` (function, line 13) `int box_line_visible(int style)`
  - `col_spend_free_space` (function, line 16) `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)`
  - `close_top_box` (function, line 69) `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `wins` (function, line 118) `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
  - `rc_box_context` (function, line 228) `void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_l...`
  - `box_margin_top` (function, line 255) `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `box_margin_bottom` (function, line 262) `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `open_box_definite_h` (function, line 272) `static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob)`
  - `collapse_into_parent` (function, line 286) `int collapse_into_parent(rc_layout *L, rc_state *s, double mt)`
  - `children` (function, line 308) `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
  - `column` (function, line 570) `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
  - `box_path_has` (function, line 664) `int box_path_has(const rd_doc *doc, int block_id, int want)`
  - `columns` (function, line 678) `* each card made 1080px columns (huggingface, github). */
int deepest_open_on_path(const rc_state...`
  - `float_item_stop` (function, line 703) `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)`
  - `nested_stop` (function, line 730) `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)`
  - `table_box_shrink_width` (function, line 741) `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...`
  - `run_out_of_flow_below` (function, line 792) `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)`
  - `outer_cont_below` (function, line 805) `static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id)`
  - `shrink_text_w` (function, line 824) `static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
           ...`
  - `box_shrink_width` (function, line 855) `double box_shrink_width(cairo_t *cr, const browser_window *w,
                               cons...`
  - `atom_edges` (function, line 937) `double atom_edges(const pv_box_def *d, double cb_w)`
  - `atom_outer_width` (function, line 942) `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
               ...`
  - `reconcile_boxes_below` (function, line 955) `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                                ...`
  - `reconcile_nested_run` (function, line 1151) `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
      ...`
  - `reconcile_boxes` (function, line 1162) `void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_layout ...`
  - `multicol_fragment` (function, line 10) `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);`
  - `two` (function, line 83) `* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content...`
  - `behind` (function, line 317) `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...`
  - `picture` (function, line 962) `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...`
  - `treatment` (function, line 1032) `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...`
  - `it` (function, line 1125) `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...`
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
  - `paint_toolbar` (function, line 497) `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)`
  - `tab_title` (function, line 517) `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,
                      d...`
  - `icon_side_chevron` (function, line 549) `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)`
  - `paint_tabstrip` (function, line 582) `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)`
  - `bui_paint_chrome` (function, line 676) `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)`
  - `paint_find_field` (function, line 693) `static void paint_find_field(cairo_t *cr, const bui_find_view *v)`
  - `find_button` (function, line 742) `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,
    ...`
  - `icon_chevron` (function, line 754) `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)`
  - `bui_paint_findbar` (function, line 762) `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)`
  - `mix_rgb` (function, line 815) `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)`
  - `tone_rgb` (function, line 823) `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)`
  - `text_in` (function, line 834) `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top,
...`
  - `bui_paint_site_panel` (function, line 845) `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,
 ...`
  - `bui_paint_video_bar` (function, line 933) `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)`
  - `bui_link_status_flips` (function, line 992) `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)`
  - `bui_paint_link_status` (function, line 996) `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,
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
  - `BUI_SP_RADIUS` (macro, line 811) `#define BUI_SP_RADIUS`
  - `BUI_SP_LABEL_W` (macro, line 812) `#define BUI_SP_LABEL_W`
  - `BUI_VBAR_ALPHA` (macro, line 928) `#define BUI_VBAR_ALPHA`
  - `BUI_VTRACK_ALPHA` (macro, line 929) `#define BUI_VTRACK_ALPHA`
  - `BUI_VKNOB_R` (macro, line 930) `#define BUI_VKNOB_R`
  - `BUI_VTEXT_SIZE` (macro, line 931) `#define BUI_VTEXT_SIZE`
  - `BUI_LS_PAD_X` (macro, line 986) `#define BUI_LS_PAD_X`
  - `BUI_LS_PAD_Y` (macro, line 987) `#define BUI_LS_PAD_Y`
  - `BUI_LS_RADIUS` (macro, line 988) `#define BUI_LS_RADIUS`
  - `BUI_LS_MAX_FRAC` (macro, line 989) `#define BUI_LS_MAX_FRAC`
  - `BUI_LS_FONT` (macro, line 990) `#define BUI_LS_FONT`
- Depends on: `gui/browser_ui_internal.h`

## gui/bui_clamp.c
- Doc: bui_clamp -- line-clamp (CSS Overflow 4 "line-clamp"): a block keeps its first N line boxes
- Layer: utility
- Language: c
- Symbols:
  - `stack` (function, line 6) `* box stack (close_top_box) and a flex/grid item (layout_container) -- come through here. */

#in...`
  - `clamp_lines` (function, line 55) `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right)`
  - `drop_rows_past` (function, line 80) `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom)`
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
  - `container_inner_h` (function, line 1447) `container_inner_h(doc, ncd, content_w) <= 0.0)`
  - `grow_record` (function, line 1534) `grow_record(L, &(rc_grow_cont)`
  - `TABLE` (function, line 12) `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...`
  - `axis` (function, line 565) `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...`
  - `struct` (function, line 776) `* struct (0 = auto);`
  - `descriptor` (function, line 785) `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);`
  - `builds` (function, line 1044) `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);`
  - `flow` (function, line 1152) `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...`
  - `own` (function, line 1195) `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...`
  - `box` (function, line 1260) `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...`
  - `items` (function, line 1291) `* items (Flexbox 4.2);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_control.c
- Doc: bui_control -- native form controls: their font, sizes and painting.
- Layer: utility
- Language: c
- Symbols:
  - `input_box_width` (function, line 11) `double input_box_width(double content_w)`
  - `input_field_width` (function, line 32) `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b,
               ...`
  - `field_chars_width` (function, line 41) `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b)`
  - `field_text_height` (function, line 56) `double field_text_height(const rd_block *b, double line_h)`
  - `control_pad` (function, line 62) `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)`
  - `next_option` (function, line 70) `static const char *next_option(const char **cursor, const char **value, size_t *vlen,
           ...`
  - `select_box_width` (function, line 86) `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)`
  - `control_font` (function, line 102) `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)`
  - `button_box_width` (function, line 112) `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                     ...`
  - `control_atom_box` (function, line 124) `int control_atom_box(const rd_doc *doc, const rd_block *b)`
  - `control_content_width` (function, line 134) `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avai...`
  - `control_atom_width` (function, line 156) `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,
              ...`
  - `paint_tick` (function, line 168) `static void paint_tick(cairo_t *cr, const ui_theme *th, int radio, int checked, int focused,
    ...`
  - `paint_button_face` (function, line 206) `static void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,
         ...`
  - `area_line_len` (function, line 227) `static size_t area_line_len(cairo_t *cr, const char *t, double maxw)`
  - `draw_area_text` (function, line 241) `static void draw_area_text(cairo_t *cr, const browser_window *w, const rd_block *b, int author_fa...`
  - `set_rgb` (function, line 300) `else set_rgb(cr, (b->fg_rgb >= 0) ? rgb_from_packed(b->fg_rgb) : (ui_rgb)`
  - `set_rgb` (function, line 347) `else set_rgb(cr, (b->fg_rgb >= 0) ? rgb_from_packed(b->fg_rgb) : (ui_rgb)`
  - `rd_build` (function, line 661) `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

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
  - `float_founder_edges` (function, line 283) `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)`
  - `runs_take_room` (function, line 294) `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)`
  - `defer_col_shrink_w` (function, line 308) `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `run_width_in_float` (function, line 355) `int run_width_in_float(const rd_doc *doc, const rd_block *b)`
  - `defer_flush` (function, line 392) `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                        rc_s...`
  - `beside` (function, line 172) `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
  - `width` (function, line 422) `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...`
  - `x` (function, line 474) `* reported x is already the BORDER x (the §7c.2 rule);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_docflow.c
- Doc: defer_root_of: An in-flow positioned subtree that follows an out-of-flow box in the tree paints...
- Layer: utility
- Language: c
- Symbols:
  - `count` (function, line 17) `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
  - `approximation` (function, line 39) `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
  - `page` (function, line 298) `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
  - `position_doc` (function, line 314) `void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                       ...`
  - `position_boxes` (function, line 320) `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
  - `defer_root_of` (function, line 515) `int defer_root_of(const rc_layout *L, int bid)`
  - `defer_wants` (function, line 523) `int defer_wants(const rc_layout *L, int bid, int only_root)`
  - `blit_image_box` (function, line 532) `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                        ...`
  - `paint_image_row` (function, line 627) `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
  - `it` (function, line 197) `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);`
  - `margin` (function, line 245) `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...`
  - `one` (function, line 415) `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...`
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
  - `submit_form_now` (function, line 328) `void submit_form_now(browser_window *w, const rd_block *rep)`
  - `toggle_reader` (function, line 386) `void toggle_reader(browser_window *w)`
  - `reopen_closed_tab` (function, line 397) `void reopen_closed_tab(browser_window *w)`
  - `open_site_panel` (function, line 404) `void open_site_panel(browser_window *w)`
  - `menu_checked_bits` (function, line 412) `static unsigned menu_checked_bits(const browser_window *w)`
  - `menu_activate` (function, line 424) `void menu_activate(browser_window *w, int row, am_part part)`
  - `draw_menu` (function, line 454) `static void draw_menu(cairo_t *cr, browser_window *w)`
  - `draw_toast` (function, line 485) `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)`
  - `page_identity` (function, line 511) `static chl_identity page_identity(const browser_window *w)`
  - `site_panel_now` (function, line 517) `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)`
  - `draw_site_panel` (function, line 537) `static void draw_site_panel(cairo_t *cr, browser_window *w)`
  - `site_panel_act` (function, line 545) `void site_panel_act(browser_window *w, sp_action a)`
  - `chrome_view_fill` (function, line 552) `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
              ...`
  - `paint_chrome` (function, line 585) `static void paint_chrome(cairo_t *cr, browser_window *w)`
  - `draw_omnibox` (function, line 597) `static void draw_omnibox(cairo_t *cr, browser_window *w)`
  - `draw_findbar` (function, line 632) `static void draw_findbar(cairo_t *cr, browser_window *w)`
  - `paint` (function, line 647) `static void paint(browser_window *w)`
  - `redraw` (function, line 755) `void redraw(browser_window *w)`
  - `wm_base_ping` (function, line 809) `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
  - `xdg_surface_configure` (function, line 815) `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `toplevel_configure` (function, line 823) `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
  - `wl_array_for_each` (function, line 839) `wl_array_for_each(st, states)`
  - `toplevel_close` (function, line 845) `static void toplevel_close(void *data, struct xdg_toplevel *t)`
  - `deco_configure` (function, line 854) `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`
  - `it` (function, line 241) `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);`
  - `resizes` (function, line 831) `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p2.md](KB_gui_p2.md)
