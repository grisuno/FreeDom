# Subsystem: gui (page 1 of 8)
Pages: [KB_gui.md](KB_gui.md), [KB_gui_p2.md](KB_gui_p2.md), [KB_gui_p3.md](KB_gui_p3.md), [KB_gui_p4.md](KB_gui_p4.md), [KB_gui_p5.md](KB_gui_p5.md), [KB_gui_p6.md](KB_gui_p6.md), [KB_gui_p7.md](KB_gui_p7.md), [KB_gui_p8.md](KB_gui_p8.md)

## gui/browser_ui.c
- Doc: now_ms: and the tab sandbox live in src/; layout, painting and input handling live in the...
- Layer: presentation
- Language: c
- Symbols:
  - `now_ms` (function, line 20) `uint64_t now_ms(void)`
  - `apply_theme` (function, line 26) `void apply_theme(browser_window *w)`
  - `apply_zoom` (function, line 40) `void apply_zoom(browser_window *w)`
  - `buffer_release` (function, line 51) `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `fb_buffer_release` (function, line 62) `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `destroy_buffer` (function, line 65) `static void destroy_buffer(browser_window *w)`
  - `make_slot` (function, line 75) `static int make_slot(browser_window *w, int i, size_t size, int stride)`
  - `ensure_buffer` (function, line 100) `int ensure_buffer(browser_window *w)`
  - `any_tab_loading` (function, line 122) `static int any_tab_loading(const browser_window *w)`
  - `set_cursor` (function, line 131) `void set_cursor(browser_window *w, int cur_kind)`
  - `element` (function, line 164) `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand
 * even without...`
  - `cursor_step` (function, line 178) `static int cursor_step(browser_window *w)`
  - `update_hover` (function, line 188) `void update_hover(browser_window *w)`
  - `update_hover_inner` (function, line 194) `static void update_hover_inner(browser_window *w)`
  - `ptr_enter` (function, line 253) `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
  - `ptr_leave` (function, line 273) `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
  - `ptr_motion` (function, line 291) `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
  - `stop_loading` (function, line 330) `int stop_loading(browser_window *w)`
  - `load_current` (function, line 342) `void load_current(browser_window *w)`
  - `go_omnibox` (function, line 355) `void go_omnibox(browser_window *w)`
  - `ptr_button` (function, line 407) `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...`
  - `scroll_line_px` (function, line 742) `double scroll_line_px(const browser_window *w)`
  - `scroll_max` (function, line 747) `double scroll_max(const browser_window *w)`
  - `smooth_scroll_step` (function, line 763) `static int smooth_scroll_step(browser_window *w)`
  - `scroll_goal` (function, line 775) `double scroll_goal(browser_window *w)`
  - `scroll_animate_to_ms` (function, line 782) `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)`
  - `scroll_animate_to` (function, line 801) `void scroll_animate_to(browser_window *w, double target)`
  - `ptr_axis` (function, line 805) `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
  - `ptr_frame` (function, line 848) `static void ptr_frame(void *d, struct wl_pointer *p)`
  - `ptr_axis_source` (function, line 854) `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)`
  - `ptr_axis_stop` (function, line 859) `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)`
  - `ptr_axis_discrete` (function, line 863) `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)`
  - `seat_caps` (function, line 881) `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
  - `seat_name` (function, line 892) `static void seat_name(void *d, struct wl_seat *s, const char *name)`
  - `registry_global` (function, line 899) `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
  - `registry_remove` (function, line 921) `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
  - `eval_dump_console` (function, line 931) `static void eval_dump_console(FILE *fp, const char *who, const fb_buffer *fc)`
  - `gui_is_idle` (function, line 942) `static int gui_is_idle(const browser_window *w)`
  - `gui_timing_step` (function, line 948) `static int gui_timing_step(browser_window *w, uint64_t now)`
  - `env_ms` (function, line 983) `static uint64_t env_ms(const char *name, uint64_t dflt)`
  - `gui_eval_step` (function, line 992) `static int gui_eval_step(browser_window *w, uint64_t now)`
  - `http_cache_enable` (function, line 1030) `void http_cache_enable(browser_window *w, int on)`
  - `startup_abort_release` (function, line 1050) `static void startup_abort_release(browser_window *w)`
  - `absolute_start` (function, line 1067) `static const char *absolute_start(const char *start, char *abs, size_t cap)`
  - `prefs_to_window` (function, line 1074) `static void prefs_to_window(browser_window *w)`
  - `profile_start` (function, line 1091) `static void profile_start(browser_window *w, int opened)`
  - `ui_run_browser` (function, line 1101) `ui_status ui_run_browser(const char *start_url_arg)`
  - `cost` (function, line 1633) `* measured cost (floor 33 ms = the existing ~30 fps ceiling):
             * cheap pages paint at...`
  - `saving` (function, line 1089) `* disables saving (never clobber);`
  - `redraws` (function, line 1201) `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...`
  - `moves` (function, line 1214) `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...`
  - `flow` (function, line 1611) `* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player...`
  - `_GNU_SOURCE` (macro, line 10) `#define _GNU_SOURCE`
  - `CURSOR_STEP_MS` (macro, line 119) `#define CURSOR_STEP_MS`
  - `LOAD_FADE_STEP_MS` (macro, line 120) `#define LOAD_FADE_STEP_MS`
- Depends on: `gui/bui_shared.h`, `include/cert_log.h`, `include/dom_debug.h`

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
  - `bui_paint_video_bar` (function, line 190) `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total, double volume, int full);`
  - `bui_paint_popup_box` (function, line 194) `void bui_paint_popup_box(cairo_t *cr, const ui_theme *th, chl_rect b);`
  - `bui_paint_site_panel` (function, line 196) `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);`
  - `bui_paint_link_status` (function, line 203) `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...`
  - `bui_link_status_flips` (function, line 208) `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);`
  - `bui_paint_menu` (function, line 223) `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);`
  - `bui_picture_ratio_only` (function, line 228) `int bui_picture_ratio_only(cairo_surface_t *s);`
  - `area` (function, line 230) `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...`
  - `FREEDOM_BROWSER_UI_INTERNAL_H` (macro, line 2) `#define FREEDOM_BROWSER_UI_INTERNAL_H`
  - `UI_FONT_SIZE` (macro, line 30) `#define UI_FONT_SIZE`
  - `UI_TEXT_MARGIN` (macro, line 31) `#define UI_TEXT_MARGIN`
  - `UI_HEADING_LEVELS` (macro, line 32) `#define UI_HEADING_LEVELS`
  - `BUI_CHROME_FONT` (macro, line 128) `#define BUI_CHROME_FONT`
  - `BUI_CHROME_FONT_SIZE` (macro, line 129) `#define BUI_CHROME_FONT_SIZE`
  - `BUI_URL_FONT_SIZE` (macro, line 130) `#define BUI_URL_FONT_SIZE`
- Depends on: `include/app_menu.h`, `include/chrome_layout.h`, `include/freedom_config.h`, `include/link_preview.h`, `include/video_controls.h`
- Imported by: `gui/bui_chrome.c`, `gui/bui_mask_img.c`, `gui/bui_measure.c`, `gui/bui_menu.c`, `gui/bui_theme.c`, `gui/bui_window.h`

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
- Doc: entry_stem: char      warn[XPN_SAY_MAX];         /* why it is not an ordinary update, or "" char...
- Layer: utility
- Language: c
- Symbols:
  - `addons_ui` (struct, line 26)
  - `ext_cmp` (function, line 48) `static int ext_cmp(const void *a, const void *b)`
  - `entry_stem` (function, line 53) `static void entry_stem(const ext_entry *e, char *out, size_t cap)`
  - `addons_list` (function, line 60) `size_t addons_list(browser_window *w, ext_entry *out, size_t cap)`
  - `entry_path` (function, line 91) `static int entry_path(const ext_entry *e, char *out, size_t cap)`
  - `package_refused` (function, line 98) `static const char *package_refused(const uint8_t *b, size_t n, const char *want, xi_info *in)`
  - `entry_info` (function, line 115) `static int entry_info(const ext_entry *e, xi_info *in)`
  - `find_id` (function, line 129) `static int find_id(browser_window *w, const char *id, ext_entry *out, xi_info *in)`
  - `hash_hex` (function, line 149) `static int hash_hex(const uint8_t *b, size_t n, char hex[AAP_HASH_HEX + 1])`
  - `pins` (function, line 158) `static xpn_list *pins(browser_window *w)`
  - `pins_save` (function, line 171) `static void pins_save(browser_window *w)`
  - `rec_of` (function, line 180) `static xpn_rec rec_of(const xi_info *in, const char *hash, const char *from)`
  - `installed_rec` (function, line 191) `static xpn_rec installed_rec(browser_window *w, const ext_entry *e, const xi_info *in)`
  - `tab_live` (function, line 203) `static const page_live *tab_live(const browser_window *w, int i, const char **top)`
  - `tell` (function, line 209) `static void tell(browser_window *w, uint32_t uid, int req, const char *msg)`
  - `tell_asker` (function, line 214) `static void tell_asker(browser_window *w, const char *msg)`
  - `tell_changed` (function, line 223) `static void tell_changed(browser_window *w, const char *what, const char *id)`
  - `addons_enable` (function, line 236) `int addons_enable(browser_window *w, const ext_entry *e, int on)`
  - `addons_remove` (function, line 249) `addons_removed addons_remove(browser_window *w, const ext_entry *e)`
  - `install_dir` (function, line 268) `static int install_dir(char *out, size_t cap)`
  - `write_package` (function, line 280) `static int write_package(const struct addons_ui *u)`
  - `ui` (function, line 304) `static struct addons_ui *ui(browser_window *w)`
  - `drop` (function, line 309) `static void drop(browser_window *w)`
  - `addons_free` (function, line 319) `void addons_free(browser_window *w)`
  - `show` (function, line 327) `static void show(browser_window *w, xpr_stage s)`
  - `fail` (function, line 334) `static void fail(browser_window *w, const char *code, const char *why)`
  - `host_of` (function, line 342) `static void host_of(const char *url, char *out, size_t cap)`
  - `ask` (function, line 347) `static void ask(browser_window *w, const char *url, const char *from, char *bytes, size_t len, co...`
  - `offer` (function, line 372) `static int offer(browser_window *w, const char *url, const char *from, char *bytes, size_t len, c...`
  - `addons_offer` (function, line 383) `int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why)`
  - `addons_offer_file` (function, line 387) `int addons_offer_file(browser_window *w, const char *path, const char **why)`
  - `install` (function, line 396) `static void install(browser_window *w)`
  - `panel_now` (function, line 417) `static int panel_now(browser_window *w, cairo_t *cr, xpr_panel *p)`
  - `panel_event` (function, line 428) `static int panel_event(browser_window *w, xpr_panel *p)`
  - `act` (function, line 436) `static void act(browser_window *w, xpr_act a)`
  - `addons_press` (function, line 446) `int addons_press(browser_window *w, double x, double y)`
  - `addons_hover` (function, line 458) `int addons_hover(browser_window *w, double x, double y)`
  - `addons_escape` (function, line 466) `int addons_escape(browser_window *w)`
  - `digest_is` (function, line 474) `static int digest_is(const uint8_t *b, size_t n, const char *want)`
  - `addons_deliver` (function, line 479) `int addons_deliver(browser_window *w, fetch_job *j)`
  - `answer_get` (function, line 503) `static void answer_get(browser_window *w, uint32_t uid, int req, const char *id)`
  - `start_install` (function, line 511) `static void start_install(browser_window *w, uint32_t uid, uint64_t doc, int req, const aap_req *q)`
  - `addons_store_state` (function, line 526) `int addons_store_state(const browser_window *w)`
  - `addons_store_click` (function, line 532) `void addons_store_click(browser_window *w)`
  - `addons_from_page` (function, line 553) `void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)`
  - `addons_step` (function, line 585) `int addons_step(browser_window *w, uint64_t now)`
  - `use_font` (function, line 603) `static void use_font(cairo_t *cr, xpr_font f)`
  - `measure` (function, line 608) `static double measure(void *ctx, const char *s, size_t n, xpr_font f)`
  - `paint_button` (function, line 619) `static void paint_button(cairo_t *cr, const ui_theme *th, const xpr_button *b, int hot, int armed)`
  - `addons_paint` (function, line 636) `void addons_paint(cairo_t *cr, browser_window *w)`
  - `addons_arm_wait` (function, line 676) `int addons_arm_wait(const browser_window *w, uint64_t now)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `PKG_MAX` (macro, line 22) `#define PKG_MAX`
  - `ADDON_STEP_MS` (macro, line 23) `#define ADDON_STEP_MS`
  - `ADDON_MSG_MAX` (macro, line 24) `#define ADDON_MSG_MAX`
  - `PINS_ID` (macro, line 147) `#define PINS_ID`
- Depends on: `gui/bui_shared.h`, `include/addon_api.h`, `include/ext_persist.h`, `include/ext_pin.h`, `include/ext_prompt.h`, `include/web_store.h`, `include/zip_read.h`

## gui/bui_bfc.c
- Doc: reroot_run: One run of the view: the founder's float is gone (it is the root), and a run whose...
- Layer: utility
- Language: c
- Symbols:
  - `reroot_run` (function, line 13) `static void reroot_run(rd_block *b, int key, int fbx)`
  - `name_outer_founders` (function, line 33) `static void name_outer_founders(const rd_doc *vd, rd_block *blk, size_t n, int *run_of_box)`
  - `drop_founder_clear` (function, line 59) `static void drop_founder_clear(rd_block *blk, size_t n)`
  - `settle_atom_runs` (function, line 73) `static void settle_atom_runs(const rd_doc *vd, rd_block *blk, size_t n, int atom, int valign)`
  - `original_run` (function, line 88) `static const rd_block *original_run(const rd_block *p, const rd_block *copy, size_t n,
          ...`
  - `absorb` (function, line 94) `static void absorb(rc_layout *L, rc_layout *Ls, double view_w, double dy, const rd_block *copy,
 ...`
  - `adopt_text_bufs` (function, line 130) `static int adopt_text_bufs(rc_layout *L, rc_layout *Ls)`
  - `blank_gap_run` (function, line 145) `int blank_gap_run(const rd_block *b)`
  - `float_gap_end` (function, line 154) `size_t float_gap_end(const rd_doc *doc, size_t k)`
  - `float_founder_box` (function, line 166) `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key)`
  - `window_view` (function, line 183) `browser_window *window_view(const browser_window *w)`
  - `window_view_free` (function, line 189) `void window_view_free(browser_window *v)`
  - `layout_bfc` (function, line 194) `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,
        ...`
  - `lift_line` (function, line 239) `static rc_frag *lift_line(rc_layout *L, const rc_state *s, size_t *held)`
  - `lower_line` (function, line 248) `static void lower_line(rc_layout *L, rc_state *s, rc_frag *line, size_t held)`
  - `float_beside_line` (function, line 262) `int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
  - `float_place_whole` (function, line 324) `size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
       ...`
  - `unopened_atom` (function, line 419) `static int unopened_atom(const rc_state *s, const rd_doc *doc, const rd_block *b)`
  - `last_baseline` (function, line 448) `static double last_baseline(const rc_layout *L, size_t r0, size_t r1)`
  - `flow_line_atom` (function, line 456) `size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
  - `place_line_atom` (function, line 559) `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row)`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_bookmarks.c
- Doc: save: char        *star_url;             /* the page it was opened on }; static struct...
- Layer: utility
- Language: c
- Symbols:
  - `marks_source` (struct, line 16)
  - `marks_panel` (struct, line 18)
  - `panel` (function, line 43) `static struct marks_panel *panel(browser_window *w)`
  - `save` (function, line 54) `static int save(browser_window *w)`
  - `bookmarks_load` (function, line 62) `void bookmarks_load(browser_window *w)`
  - `bookmarks_free` (function, line 80) `void bookmarks_free(browser_window *w)`
  - `say` (function, line 97) `static void say(struct marks_panel *p, const char *s)`
  - `remember` (function, line 100) `static void remember(browser_window *w)`
  - `commit` (function, line 106) `static void commit(browser_window *w, bm_status st, const char *note)`
  - `forget_edit` (function, line 121) `static void forget_edit(struct marks_panel *p)`
  - `bookmarks_forget` (function, line 128) `int bookmarks_forget(browser_window *w)`
  - `edit` (function, line 147) `static void edit(browser_window *w, bm_id id)`
  - `save_edit` (function, line 158) `static void save_edit(browser_window *w)`
  - `shift` (function, line 172) `static void shift(browser_window *w, int up)`
  - `erase` (function, line 182) `static void erase(browser_window *w, bm_id id)`
  - `undo` (function, line 193) `static void undo(browser_window *w)`
  - `import_path` (function, line 205) `static void import_path(browser_window *w, const char *path)`
  - `import_picked` (function, line 235) `static void import_picked(browser_window *w, const picker_for *who, char **paths, size_t n)`
  - `find_source` (function, line 242) `static void find_source(struct marks_panel *p, const char *home, const char *name, const char *pa...`
  - `find_sources` (function, line 267) `static void find_sources(struct marks_panel *p)`
  - `export_html` (function, line 287) `static void export_html(browser_window *w)`
  - `refresh` (function, line 307) `static void refresh(browser_window *w)`
  - `marks_refresh` (function, line 328) `void marks_refresh(browser_window *w)`
  - `lay` (function, line 330) `static stp_layout *lay(browser_window *w, cairo_t *cr)`
  - `lay_now` (function, line 347) `static stp_layout *lay_now(browser_window *w)`
  - `go` (function, line 356) `static void go(browser_window *w, const char *url)`
  - `forget_visit` (function, line 362) `static void forget_visit(browser_window *w, int i)`
  - `act` (function, line 370) `static void act(browser_window *w, bkp_act a, int arg)`
  - `bookmarks_open` (function, line 422) `int bookmarks_open(browser_window *w, int history)`
  - `bookmarks_paint` (function, line 436) `void bookmarks_paint(cairo_t *cr, browser_window *w, double top, double h)`
  - `bookmarks_press` (function, line 446) `void bookmarks_press(browser_window *w, double x, double y)`
  - `bookmarks_open_background` (function, line 458) `int bookmarks_open_background(browser_window *w, double x, double y)`
  - `bookmarks_hover` (function, line 474) `int bookmarks_hover(browser_window *w, double x, double y)`
  - `bookmarks_field` (function, line 480) `tf_field *bookmarks_field(browser_window *w)`
  - `bookmarks_field_changed` (function, line 485) `void bookmarks_field_changed(browser_window *w)`
  - `bookmarks_focus_search` (function, line 489) `void bookmarks_focus_search(browser_window *w)`
  - `walk_key` (function, line 497) `static int walk_key(panel_ui *ui, const stp_layout *l, xkb_keysym_t sym)`
  - `bookmarks_key` (function, line 504) `int bookmarks_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
  - `star_save` (function, line 534) `static int star_save(browser_window *w)`
  - `star_shown` (function, line 542) `int star_shown(const browser_window *w)`
  - `star_close` (function, line 549) `void star_close(browser_window *w)`
  - `star_open` (function, line 561) `void star_open(browser_window *w)`
  - `star_lay` (function, line 595) `static stp_layout *star_lay(browser_window *w, cairo_t *cr, stp_rect *box)`
  - `bkp_star_build` (function, line 602) `bkp_star_build(&s, (stp_rect)`
  - `star_lay_now` (function, line 606) `static stp_layout *star_lay_now(browser_window *w, stp_rect *box)`
  - `star_act` (function, line 613) `static void star_act(browser_window *w, bkp_act a, int arg)`
  - `star_press` (function, line 634) `int star_press(browser_window *w, double x, double y)`
  - `star_hover` (function, line 653) `int star_hover(browser_window *w, double x, double y)`
  - `star_field` (function, line 661) `tf_field *star_field(browser_window *w)`
  - `star_field_changed` (function, line 665) `void star_field_changed(browser_window *w)`
  - `star_key` (function, line 667) `int star_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
  - `star_paint` (function, line 683) `void star_paint(cairo_t *cr, browser_window *w)`
  - `bui_paint_popup_box` (function, line 688) `bui_paint_popup_box(cr, &w->theme, (chl_rect)`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
  - `MARKS_FILE` (macro, line 13) `#define MARKS_FILE`
  - `MARKS_SOURCES` (macro, line 14) `#define MARKS_SOURCES`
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
- Doc: spend_last_margin: The bottom margin of the last child, kept inside by a formatting context...
- Layer: utility
- Language: c
- Symbols:
  - `box_line_visible` (function, line 13) `int box_line_visible(int style)`
  - `col_spend_free_space` (function, line 16) `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)`
  - `spend_last_margin` (function, line 71) `void spend_last_margin(rc_state *s, double top)`
  - `close_top_box` (function, line 77) `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `wins` (function, line 125) `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
  - `rc_box_context` (function, line 261) `void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_l...`
  - `box_margin_top` (function, line 288) `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `box_margin_bottom` (function, line 295) `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
  - `open_box_definite_h` (function, line 305) `static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob)`
  - `collapse_into_parent` (function, line 319) `int collapse_into_parent(rc_layout *L, rc_state *s, double mt)`
  - `children` (function, line 341) `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
  - `column` (function, line 634) `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
  - `box_path_has` (function, line 728) `int box_path_has(const rd_doc *doc, int block_id, int want)`
  - `columns` (function, line 742) `* each card made 1080px columns (huggingface, github). */
int deepest_open_on_path(const rc_state...`
  - `float_item_stop` (function, line 767) `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)`
  - `nested_stop` (function, line 794) `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)`
  - `table_box_shrink_width` (function, line 805) `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...`
  - `run_out_of_flow_below` (function, line 856) `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)`
  - `outer_cont_below` (function, line 869) `static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id)`
  - `shrink_text_w` (function, line 887) `static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
           ...`
  - `box_shrink_width` (function, line 908) `double box_shrink_width(cairo_t *cr, const browser_window *w,
                               cons...`
  - `atom_edges` (function, line 973) `double atom_edges(const pv_box_def *d, double cb_w)`
  - `atom_outer_width` (function, line 978) `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
               ...`
  - `inside_atom` (function, line 994) `static int inside_atom(const rc_state *s)`
  - `reconcile_boxes_below` (function, line 1000) `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                                ...`
  - `reconcile_nested_run` (function, line 1200) `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
      ...`
  - `reconcile_boxes` (function, line 1221) `void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_layout ...`
  - `multicol_fragment` (function, line 10) `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);`
  - `two` (function, line 91) `* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content...`
  - `behind` (function, line 350) `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...`
  - `picture` (function, line 1006) `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...`
  - `treatment` (function, line 1070) `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...`
  - `it` (function, line 1164) `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...`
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
  - `paint_speaker` (function, line 1023) `static void paint_speaker(cairo_t *cr, const vcl_rect *r, double volume)`
  - `paint_corners` (function, line 1050) `static void paint_corners(cairo_t *cr, const vcl_rect *r, int inwards)`
  - `bui_paint_video_bar` (function, line 1063) `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total, do...`
  - `bui_link_status_flips` (function, line 1135) `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)`
  - `bui_paint_link_status` (function, line 1139) `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,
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
  - `BUI_LS_PAD_X` (macro, line 1129) `#define BUI_LS_PAD_X`
  - `BUI_LS_PAD_Y` (macro, line 1130) `#define BUI_LS_PAD_Y`
  - `BUI_LS_RADIUS` (macro, line 1131) `#define BUI_LS_RADIUS`
  - `BUI_LS_MAX_FRAC` (macro, line 1132) `#define BUI_LS_MAX_FRAC`
  - `BUI_LS_FONT` (macro, line 1133) `#define BUI_LS_FONT`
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


Next: [KB_gui_p2.md](KB_gui_p2.md)
