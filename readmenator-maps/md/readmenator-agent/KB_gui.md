# Subsystem: gui (page 1 of 8)
Pages: [KB_gui.md](KB_gui.md), [KB_gui_p2.md](KB_gui_p2.md), [KB_gui_p3.md](KB_gui_p3.md), [KB_gui_p4.md](KB_gui_p4.md), [KB_gui_p5.md](KB_gui_p5.md), [KB_gui_p6.md](KB_gui_p6.md), [KB_gui_p7.md](KB_gui_p7.md), [KB_gui_p8.md](KB_gui_p8.md)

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
  - `any_tab_loading` (function, line 121) `static int any_tab_loading(const browser_window *w)`
  - `set_cursor` (function, line 130) `static void set_cursor(browser_window *w, int cur_kind)`
  - `element` (function, line 163) `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand
 * even without...`
  - `cursor_step` (function, line 177) `static int cursor_step(browser_window *w)`
  - `update_hover` (function, line 187) `void update_hover(browser_window *w)`
  - `update_hover_inner` (function, line 193) `static void update_hover_inner(browser_window *w)`
  - `ptr_enter` (function, line 242) `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
  - `ptr_leave` (function, line 261) `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
  - `ptr_motion` (function, line 279) `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
  - `stop_loading` (function, line 314) `int stop_loading(browser_window *w)`
  - `load_current` (function, line 326) `void load_current(browser_window *w)`
  - `go_omnibox` (function, line 339) `void go_omnibox(browser_window *w)`
  - `ptr_button` (function, line 391) `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...`
  - `scroll_line_px` (function, line 708) `double scroll_line_px(const browser_window *w)`
  - `scroll_max` (function, line 713) `double scroll_max(const browser_window *w)`
  - `smooth_scroll_step` (function, line 729) `static int smooth_scroll_step(browser_window *w)`
  - `scroll_goal` (function, line 740) `double scroll_goal(browser_window *w)`
  - `scroll_animate_to_ms` (function, line 747) `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)`
  - `scroll_animate_to` (function, line 765) `void scroll_animate_to(browser_window *w, double target)`
  - `ptr_axis` (function, line 769) `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
  - `ptr_frame` (function, line 809) `static void ptr_frame(void *d, struct wl_pointer *p)`
  - `ptr_axis_source` (function, line 815) `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)`
  - `ptr_axis_stop` (function, line 820) `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)`
  - `ptr_axis_discrete` (function, line 824) `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)`
  - `seat_caps` (function, line 842) `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
  - `seat_name` (function, line 853) `static void seat_name(void *d, struct wl_seat *s, const char *name)`
  - `registry_global` (function, line 860) `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
  - `registry_remove` (function, line 882) `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
  - `eval_dump_console` (function, line 892) `static void eval_dump_console(FILE *fp, const char *who, const fb_buffer *fc)`
  - `gui_is_idle` (function, line 903) `static int gui_is_idle(const browser_window *w)`
  - `gui_timing_step` (function, line 909) `static int gui_timing_step(browser_window *w, uint64_t now)`
  - `gui_eval_step` (function, line 944) `static int gui_eval_step(browser_window *w, uint64_t now)`
  - `http_cache_enable` (function, line 983) `void http_cache_enable(browser_window *w, int on)`
  - `startup_abort_release` (function, line 1003) `static void startup_abort_release(browser_window *w)`
  - `absolute_start` (function, line 1020) `static const char *absolute_start(const char *start, char *abs, size_t cap)`
  - `ui_run_browser` (function, line 1026) `ui_status ui_run_browser(const char *start_url_arg)`
  - `cost` (function, line 1559) `* measured cost (floor 33 ms = the existing ~30 fps ceiling):
             * cheap pages paint at...`
  - `saving` (function, line 1052) `* disables saving (never clobber);`
  - `redraws` (function, line 1147) `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...`
  - `moves` (function, line 1160) `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...`
  - `flow` (function, line 1537) `* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player...`
  - `_GNU_SOURCE` (macro, line 10) `#define _GNU_SOURCE`
  - `CURSOR_STEP_MS` (macro, line 118) `#define CURSOR_STEP_MS`
  - `LOAD_FADE_STEP_MS` (macro, line 119) `#define LOAD_FADE_STEP_MS`
- Depends on: `gui/bui_shared.h`, `include/dom_debug.h`

## gui/browser_ui_internal.h
- Doc: bui_chrome_view: ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to a palette...
- Layer: presentation
- Language: h
- Symbols:
  - `ui_rgb` (struct, line 41)
  - `ui_theme` (struct, line 43)
  - `bui_chrome_view` (struct, line 133)
  - `bui_find_view` (struct, line 161)
  - `bui_menu_view` (struct, line 214)
  - `ui_theme_mode` (enum, line 108)
  - `b` (type_alias, line 40) `typedef struct ui_rgb { double r, g, b;`
  - `body_font` (type_alias, line 42) `typedef struct ui_theme { double body_font;`
  - `set_rgb` (function, line 121) `void set_rgb(cairo_t *cr, ui_rgb c);`
  - `bui_paint_findbar` (function, line 174) `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);`
  - `bui_chrome_font` (function, line 176) `void bui_chrome_font(cairo_t *cr, double size);`
  - `bui_paint_chrome` (function, line 178) `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);`
  - `bui_url_text_x` (function, line 181) `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);`
  - `bui_url_index_at` (function, line 183) `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);`
  - `bui_round_rect` (function, line 185) `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);`
  - `bui_paint_video_bar` (function, line 190) `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total);`
  - `bui_paint_popup_box` (function, line 194) `void bui_paint_popup_box(cairo_t *cr, const ui_theme *th, chl_rect b);`
  - `bui_paint_site_panel` (function, line 196) `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);`
  - `bui_paint_link_status` (function, line 203) `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...`
  - `bui_link_status_flips` (function, line 208) `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);`
  - `bui_paint_menu` (function, line 223) `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);`
  - `area` (function, line 228) `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...`
  - `FREEDOM_BROWSER_UI_INTERNAL_H` (macro, line 2) `#define FREEDOM_BROWSER_UI_INTERNAL_H`
  - `UI_FONT_SIZE` (macro, line 30) `#define UI_FONT_SIZE`
  - `UI_TEXT_MARGIN` (macro, line 31) `#define UI_TEXT_MARGIN`
  - `UI_HEADING_LEVELS` (macro, line 32) `#define UI_HEADING_LEVELS`
  - `BUI_CHROME_FONT` (macro, line 128) `#define BUI_CHROME_FONT`
  - `BUI_CHROME_FONT_SIZE` (macro, line 129) `#define BUI_CHROME_FONT_SIZE`
  - `BUI_URL_FONT_SIZE` (macro, line 130) `#define BUI_URL_FONT_SIZE`
- Depends on: `include/app_menu.h`, `include/chrome_layout.h`, `include/freedom_config.h`, `include/link_preview.h`, `include/video_controls.h`
- Imported by: `gui/bui_chrome.c`, `gui/bui_mask_img.c`, `gui/bui_menu.c`, `gui/bui_theme.c`, `gui/bui_window.h`

## gui/bui_action.c
- Doc: icon: #define _GNU_SOURCE #include "bui_shared.h" #include <stdio.h> #include <stdlib.h>...
- Layer: presentation
- Language: c
- Symbols:
  - `icon` (struct, line 18)
  - `icon_free` (function, line 20) `static void icon_free(void *p)`
  - `keep` (function, line 27) `static void keep(browser_window *w, const char *key, cairo_surface_t *s)`
  - `from_rgba` (function, line 36) `static cairo_surface_t *from_rgba(const uint8_t *px, int iw, int ih)`
  - `no_fetch` (function, line 53) `static int no_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body...`
  - `no_ctx` (function, line 59) `static void no_ctx(void *ctx)`
  - `data_url_of` (function, line 61) `static char *data_url_of(const uint8_t *b, size_t n)`
  - `icon_of` (function, line 82) `static cairo_surface_t *icon_of(browser_window *w, size_t ext, const xc_view *v)`
  - `ext_icon_land` (function, line 109) `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf)`
  - `ext_icons_free` (function, line 115) `void ext_icons_free(browser_window *w)`
  - `ext_action_fill` (function, line 122) `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v)`
  - `ext_action_tip` (function, line 135) `int ext_action_tip(browser_window *w, lp_preview *p)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
  - `ICON_ENTRIES` (macro, line 12) `#define ICON_ENTRIES`
  - `ICON_BYTES` (macro, line 13) `#define ICON_BYTES`
  - `ICON_FILE_MAX` (macro, line 14) `#define ICON_FILE_MAX`
  - `ICON_KEY_MAX` (macro, line 15) `#define ICON_KEY_MAX`
- Depends on: `gui/bui_shared.h`

## gui/bui_addons.c
- Doc: entry_stem: char      sha256[AAP_HASH_HEX + 1]; char      store[CWS_ID_LEN + 1]; /* the...
- Layer: utility
- Language: c
- Symbols:
  - `addons_ui` (struct, line 24)
  - `ext_cmp` (function, line 44) `static int ext_cmp(const void *a, const void *b)`
  - `entry_stem` (function, line 49) `static void entry_stem(const ext_entry *e, char *out, size_t cap)`
  - `addons_list` (function, line 56) `size_t addons_list(browser_window *w, ext_entry *out, size_t cap)`
  - `entry_path` (function, line 87) `static int entry_path(const ext_entry *e, char *out, size_t cap)`
  - `package_refused` (function, line 94) `static const char *package_refused(const uint8_t *b, size_t n, const char *want, xi_info *in)`
  - `entry_info` (function, line 111) `static int entry_info(const ext_entry *e, xi_info *in)`
  - `find_id` (function, line 125) `static int find_id(browser_window *w, const char *id, ext_entry *out, xi_info *in)`
  - `tab_live` (function, line 143) `static const page_live *tab_live(const browser_window *w, int i, const char **top)`
  - `tell` (function, line 149) `static void tell(browser_window *w, uint32_t uid, int req, const char *msg)`
  - `tell_asker` (function, line 154) `static void tell_asker(browser_window *w, const char *msg)`
  - `tell_changed` (function, line 163) `static void tell_changed(browser_window *w, const char *what, const char *id)`
  - `addons_enable` (function, line 176) `int addons_enable(browser_window *w, const ext_entry *e, int on)`
  - `addons_remove` (function, line 189) `addons_removed addons_remove(browser_window *w, const ext_entry *e)`
  - `install_dir` (function, line 204) `static int install_dir(char *out, size_t cap)`
  - `write_package` (function, line 216) `static int write_package(const struct addons_ui *u)`
  - `ui` (function, line 240) `static struct addons_ui *ui(browser_window *w)`
  - `drop` (function, line 245) `static void drop(browser_window *w)`
  - `addons_free` (function, line 255) `void addons_free(browser_window *w)`
  - `show` (function, line 261) `static void show(browser_window *w, xpr_stage s)`
  - `fail` (function, line 268) `static void fail(browser_window *w, const char *code, const char *why)`
  - `host_of` (function, line 276) `static void host_of(const char *url, char *out, size_t cap)`
  - `ask` (function, line 281) `static void ask(browser_window *w, const char *url, char *bytes, size_t len, const xi_info *in)`
  - `addons_offer` (function, line 294) `int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why)`
  - `install` (function, line 305) `static void install(browser_window *w)`
  - `panel_now` (function, line 324) `static int panel_now(browser_window *w, cairo_t *cr, xpr_panel *p)`
  - `panel_event` (function, line 334) `static int panel_event(browser_window *w, xpr_panel *p)`
  - `act` (function, line 342) `static void act(browser_window *w, xpr_act a)`
  - `addons_press` (function, line 352) `int addons_press(browser_window *w, double x, double y)`
  - `addons_hover` (function, line 364) `int addons_hover(browser_window *w, double x, double y)`
  - `addons_escape` (function, line 372) `int addons_escape(browser_window *w)`
  - `digest_is` (function, line 380) `static int digest_is(const uint8_t *b, size_t n, const char *want)`
  - `addons_deliver` (function, line 390) `int addons_deliver(browser_window *w, fetch_job *j)`
  - `answer_get` (function, line 414) `static void answer_get(browser_window *w, uint32_t uid, int req, const char *id)`
  - `start_install` (function, line 422) `static void start_install(browser_window *w, uint32_t uid, uint64_t doc, int req, const aap_req *q)`
  - `addons_store_state` (function, line 437) `int addons_store_state(const browser_window *w)`
  - `addons_store_click` (function, line 443) `void addons_store_click(browser_window *w)`
  - `addons_from_page` (function, line 464) `void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)`
  - `addons_step` (function, line 496) `int addons_step(browser_window *w, uint64_t now)`
  - `use_font` (function, line 514) `static void use_font(cairo_t *cr, xpr_font f)`
  - `measure` (function, line 519) `static double measure(void *ctx, const char *s, size_t n, xpr_font f)`
  - `paint_button` (function, line 530) `static void paint_button(cairo_t *cr, const ui_theme *th, const xpr_button *b, int hot, int armed)`
  - `addons_paint` (function, line 547) `void addons_paint(cairo_t *cr, browser_window *w)`
  - `addons_arm_wait` (function, line 583) `int addons_arm_wait(const browser_window *w, uint64_t now)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `PKG_MAX` (macro, line 20) `#define PKG_MAX`
  - `ADDON_STEP_MS` (macro, line 21) `#define ADDON_STEP_MS`
  - `ADDON_MSG_MAX` (macro, line 22) `#define ADDON_MSG_MAX`
- Depends on: `gui/bui_shared.h`, `include/addon_api.h`, `include/ext_prompt.h`, `include/web_store.h`, `include/zip_read.h`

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
  - `adopt_text_bufs` (function, line 128) `static int adopt_text_bufs(rc_layout *L, rc_layout *Ls)`
  - `blank_gap_run` (function, line 143) `int blank_gap_run(const rd_block *b)`
  - `float_gap_end` (function, line 152) `size_t float_gap_end(const rd_doc *doc, size_t k)`
  - `float_founder_box` (function, line 164) `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key)`
  - `layout_bfc` (function, line 181) `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,
        ...`
  - `lift_line` (function, line 227) `static rc_frag *lift_line(rc_layout *L, const rc_state *s, size_t *held)`
  - `lower_line` (function, line 236) `static void lower_line(rc_layout *L, rc_state *s, rc_frag *line, size_t held)`
  - `float_beside_line` (function, line 250) `int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
  - `unopened_atom` (function, line 307) `static int unopened_atom(const rc_state *s, const rd_doc *doc, const rd_block *b)`
  - `last_baseline` (function, line 336) `static double last_baseline(const rc_layout *L, size_t r0, size_t r1)`
  - `flow_line_atom` (function, line 344) `size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
  - `place_line_atom` (function, line 447) `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row)`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_border.c
- Doc: bui_border -- the four borders of a box (CSS Backgrounds 3 section 5).
- Layer: utility
- Language: c
- Symbols:
  - `border_default_color` (function, line 9) `int border_default_color(const ui_theme *th)`
  - `bevel_shade` (function, line 20) `static int bevel_shade(int col, int dark)`
  - `set_bevel` (function, line 28) `static void set_bevel(cairo_t *cr, int col, int dark)`
  - `side_color` (function, line 31) `static int side_color(int style, int col, int k, const ui_theme *th)`
  - `paint_box_borders` (function, line 107) `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h,
   ...`
  - `cairo_set_dash` (function, line 139) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 142) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 188) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 191) `cairo_set_dash(cr, (double[])`
  - `BEVEL_BLACK` (macro, line 16) `#define BEVEL_BLACK`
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
  - `rc_box_context` (function, line 250) `void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_l...`
  - `box_margin_top` (function, line 277) `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `box_margin_bottom` (function, line 284) `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `open_box_definite_h` (function, line 294) `static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob)`
  - `collapse_into_parent` (function, line 308) `int collapse_into_parent(rc_layout *L, rc_state *s, double mt)`
  - `children` (function, line 330) `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
  - `column` (function, line 620) `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
  - `box_path_has` (function, line 714) `int box_path_has(const rd_doc *doc, int block_id, int want)`
  - `columns` (function, line 728) `* each card made 1080px columns (huggingface, github). */
int deepest_open_on_path(const rc_state...`
  - `float_item_stop` (function, line 753) `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)`
  - `nested_stop` (function, line 780) `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)`
  - `table_box_shrink_width` (function, line 791) `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...`
  - `run_out_of_flow_below` (function, line 842) `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)`
  - `outer_cont_below` (function, line 855) `static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id)`
  - `shrink_text_w` (function, line 873) `static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
           ...`
  - `box_shrink_width` (function, line 894) `double box_shrink_width(cairo_t *cr, const browser_window *w,
                               cons...`
  - `atom_edges` (function, line 959) `double atom_edges(const pv_box_def *d, double cb_w)`
  - `atom_outer_width` (function, line 964) `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
               ...`
  - `inside_atom` (function, line 980) `static int inside_atom(const rc_state *s)`
  - `reconcile_boxes_below` (function, line 986) `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                                ...`
  - `reconcile_nested_run` (function, line 1186) `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
      ...`
  - `reconcile_boxes` (function, line 1207) `void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_layout ...`
  - `multicol_fragment` (function, line 10) `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);`
  - `two` (function, line 83) `* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content...`
  - `behind` (function, line 339) `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...`
  - `picture` (function, line 992) `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...`
  - `treatment` (function, line 1056) `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...`
  - `it` (function, line 1150) `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_caption.c
- Doc: bui_caption -- a <caption> is outside its table's borders and background (CSS 2.1 17.4).
- Layer: utility
- Language: c
- Symbols:
  - `caption_note` (function, line 9) `void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom)`
  - `caption_place` (function, line 20) `void caption_place(rc_layout *L, const rc_open_box *tbl)`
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
  - `paint_offer` (function, line 302) `static void paint_offer(cairo_t *cr, const bui_chrome_view *v)`
  - `url_text_end` (function, line 323) `static double url_text_end(const bui_chrome_view *v)`
  - `utf8_next` (function, line 332) `static size_t utf8_next(const char *s, size_t n, size_t i)`
  - `text_w` (function, line 339) `static double text_w(cairo_t *cr, const char *s, size_t n)`
  - `show_n` (function, line 349) `static void show_n(cairo_t *cr, const char *s, size_t n)`
  - `bui_url_text_x` (function, line 357) `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift)`
  - `bui_url_index_at` (function, line 371) `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x)`
  - `paint_url` (function, line 408) `static void paint_url(cairo_t *cr, const bui_chrome_view *v)`
  - `round_button` (function, line 482) `static void round_button(cairo_t *cr, const bui_chrome_view *v, chl_rect r, chl_part part,
      ...`
  - `set_argb` (function, line 498) `static void set_argb(cairo_t *cr, unsigned c)`
  - `paint_badge` (function, line 503) `static void paint_badge(cairo_t *cr, chl_rect r, const char *text, unsigned bg, unsigned fg)`
  - `paint_icon` (function, line 534) `static void paint_icon(cairo_t *cr, chl_rect r, cairo_surface_t *s, double alpha)`
  - `paint_letter` (function, line 548) `static void paint_letter(cairo_t *cr, const bui_chrome_view *v, chl_rect r, const char *nm, doubl...`
  - `paint_action` (function, line 565) `static void paint_action(cairo_t *cr, const bui_chrome_view *v, int i)`
  - `paint_toolbar` (function, line 581) `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)`
  - `tab_title` (function, line 601) `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,
                      d...`
  - `icon_side_chevron` (function, line 633) `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)`
  - `paint_tabstrip` (function, line 666) `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)`
  - `bui_paint_chrome` (function, line 760) `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)`
  - `paint_find_field` (function, line 777) `static void paint_find_field(cairo_t *cr, const bui_find_view *v)`
  - `find_button` (function, line 826) `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,
    ...`
  - `icon_chevron` (function, line 838) `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)`
  - `bui_paint_findbar` (function, line 846) `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)`
  - `mix_rgb` (function, line 899) `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)`
  - `tone_rgb` (function, line 907) `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)`
  - `text_in` (function, line 918) `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top,
...`
  - `bui_paint_popup_box` (function, line 930) `void bui_paint_popup_box(cairo_t *cr, const ui_theme *th, chl_rect b)`
  - `bui_paint_site_panel` (function, line 948) `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,
 ...`
  - `bui_paint_video_bar` (function, line 1022) `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)`
  - `bui_link_status_flips` (function, line 1081) `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)`
  - `bui_paint_link_status` (function, line 1085) `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,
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
  - `BUI_ACT_ICON` (macro, line 493) `#define BUI_ACT_ICON`
  - `BUI_ACT_BADGE` (macro, line 494) `#define BUI_ACT_BADGE`
  - `BUI_ACT_BFONT` (macro, line 495) `#define BUI_ACT_BFONT`
  - `BUI_ACT_BCHARS` (macro, line 496) `#define BUI_ACT_BCHARS`
  - `BUI_SP_RADIUS` (macro, line 895) `#define BUI_SP_RADIUS`
  - `BUI_SP_LABEL_W` (macro, line 896) `#define BUI_SP_LABEL_W`
  - `BUI_VBAR_ALPHA` (macro, line 1017) `#define BUI_VBAR_ALPHA`
  - `BUI_VTRACK_ALPHA` (macro, line 1018) `#define BUI_VTRACK_ALPHA`
  - `BUI_VKNOB_R` (macro, line 1019) `#define BUI_VKNOB_R`
  - `BUI_VTEXT_SIZE` (macro, line 1020) `#define BUI_VTEXT_SIZE`
  - `BUI_LS_PAD_X` (macro, line 1075) `#define BUI_LS_PAD_X`
  - `BUI_LS_PAD_Y` (macro, line 1076) `#define BUI_LS_PAD_Y`
  - `BUI_LS_RADIUS` (macro, line 1077) `#define BUI_LS_RADIUS`
  - `BUI_LS_MAX_FRAC` (macro, line 1078) `#define BUI_LS_MAX_FRAC`
  - `BUI_LS_FONT` (macro, line 1079) `#define BUI_LS_FONT`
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
  - `block_is_oof` (function, line 25) `static int block_is_oof(const rd_doc *doc, const rd_block *bk)`
  - `item_vmargins` (function, line 109) `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
          ...`
  - `container_inner_h` (function, line 132) `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)`
  - `container_fixed_h` (function, line 139) `static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w, doub...`
  - `grow_item_sizes` (function, line 152) `static void grow_item_sizes(rc_grow_item *gi, const pv_box_def *d, double edge, double H, int basis)`
  - `box_inner_h` (function, line 167) `static double box_inner_h(const pv_box_def *cbd, double content_w)`
  - `cont_next_item` (function, line 200) `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)`
  - `table_item_slot` (function, line 217) `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)`
  - `cell_declared` (function, line 231) `static int cell_declared(const rd_doc *doc, const item_sides *sd, tl_cell *cell)`
  - `table_solve_fixed` (function, line 247) `static double table_solve_fixed(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...`
  - `table_solve` (function, line 278) `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...`
  - `row` (function, line 374) `* the row (CSS 2.1 17.5.3), only the content moved by dy. boxes are the ones opened in the item. ...`
  - `grid_item_sizes` (function, line 406) `static void grid_item_sizes(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_do...`
  - `layout_table` (function, line 420) `static void layout_table(cairo_t *cr, const browser_window *w, rc_layout *L,
                    ...`
  - `layout_container` (function, line 540) `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                       ...`
  - `container_inner_h` (function, line 1572) `container_inner_h(doc, ncd, content_w) <= 0.0)`
  - `grow_record` (function, line 1683) `grow_record(L, &(rc_grow_cont)`
  - `TABLE` (function, line 13) `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...`
  - `axis` (function, line 696) `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...`
  - `struct` (function, line 909) `* struct (0 = auto);`
  - `descriptor` (function, line 918) `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);`
  - `builds` (function, line 1135) `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);`
  - `flow` (function, line 1244) `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...`
  - `own` (function, line 1287) `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...`
  - `box` (function, line 1366) `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...`
  - `items` (function, line 1402) `* items (Flexbox 4.2);`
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
  - `field_chars_width` (function, line 41) `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b)`
  - `field_text_height` (function, line 56) `double field_text_height(const rd_block *b, double line_h)`
  - `control_pad` (function, line 62) `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)`
  - `select_box_width` (function, line 69) `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)`
  - `control_font` (function, line 86) `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)`
  - `button_label` (function, line 97) `static const char *button_label(const rd_block *b)`
  - `button_box_width` (function, line 102) `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                     ...`
  - `control_atom_box` (function, line 113) `int control_atom_box(const rd_doc *doc, const rd_block *b)`
  - `control_content_width` (function, line 123) `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avai...`
  - `control_atom_width` (function, line 147) `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,
              ...`
  - `paint_tick` (function, line 159) `static void paint_tick(cairo_t *cr, const ui_theme *th, int dark, int radio, int checked, int foc...`
  - `paint_button_face` (function, line 198) `static void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,
         ...`
  - `set_rgb` (function, line 243) `else set_rgb(cr, (ui_rgb)`
  - `set_rgb` (function, line 296) `else set_rgb(cr, (ui_rgb)`
  - `field_paint` (function, line 534) `field_paint(cr, w, b, focused, author_face,
                (field_box)`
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
  - `float_founder_edges` (function, line 282) `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)`
  - `float_content_w` (function, line 303) `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w)`
  - `runs_take_room` (function, line 310) `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)`
  - `defer_col_shrink_w` (function, line 324) `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...`
  - `run_width_in_float` (function, line 371) `int run_width_in_float(const rd_doc *doc, const rd_block *b)`
  - `box_floats` (function, line 396) `static int box_floats(const rd_doc *doc, int bid)`
  - `defer_flush` (function, line 436) `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                        rc_s...`
  - `beside` (function, line 172) `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
  - `width` (function, line 466) `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...`
  - `x` (function, line 518) `* reported x is already the BORDER x (the §7c.2 rule);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p2.md](KB_gui_p2.md)
