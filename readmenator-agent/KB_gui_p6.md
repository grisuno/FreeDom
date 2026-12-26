# Subsystem: gui (page 6 of 9)
Previous: [KB_gui_p5.md](KB_gui_p5.md)

## gui/bui_settings.c
- Doc: hosts_refresh: } typedef struct host_pick { const char *want; const char **v; size_t n, cap; }...
- Layer: infrastructure
- Language: c
- Symbols:
  - `settings_panel` (struct, line 15)
  - `host_pick` (struct, line 56)
  - `list_set` (function, line 43) `static hb_set *list_set(const browser_window *w, stp_list l)`
  - `list_side` (function, line 44) `static hb_list list_side(stp_list l)`
  - `list_window_id` (function, line 45) `static int list_window_id(stp_list l)`
  - `hosts_free` (function, line 49) `static void hosts_free(struct settings_panel *p)`
  - `pick_host` (function, line 58) `static int pick_host(void *ctx, const char *domain)`
  - `by_name` (function, line 65) `static int by_name(const void *a, const void *b)`
  - `hosts_refresh` (function, line 68) `static void hosts_refresh(browser_window *w)`
  - `exts_refresh` (function, line 90) `static void exts_refresh(browser_window *w)`
  - `settings_exts_changed` (function, line 105) `void settings_exts_changed(browser_window *w)`
  - `identity_to_fields` (function, line 109) `static void identity_to_fields(browser_window *w)`
  - `bit` (function, line 122) `static unsigned bit(stp_opt o, int on)`
  - `panel_layout` (function, line 125) `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)`
  - `panel_layout_now` (function, line 173) `static stp_layout *panel_layout_now(browser_window *w)`
  - `forget_history` (function, line 184) `static void forget_history(browser_window *w)`
  - `toggle_option` (function, line 191) `static void toggle_option(browser_window *w, stp_opt o)`
  - `edit_host` (function, line 229) `static void edit_host(browser_window *w, const char *host, int add)`
  - `choose_engine` (function, line 249) `static void choose_engine(browser_window *w, int e)`
  - `add_typed_host` (function, line 269) `static void add_typed_host(browser_window *w)`
  - `field_number` (function, line 284) `static int field_number(const tf_field *f, double *v)`
  - `save_identity` (function, line 293) `static void save_identity(browser_window *w)`
  - `toggle_ext` (function, line 317) `static void toggle_ext(browser_window *w, size_t i)`
  - `remove_ext` (function, line 325) `static void remove_ext(browser_window *w, size_t i)`
  - `open_ext_options` (function, line 344) `static void open_ext_options(browser_window *w, size_t i)`
  - `install_picked` (function, line 355) `static void install_picked(browser_window *w, const picker_for *who, char **paths, size_t n)`
  - `activate` (function, line 367) `static void activate(browser_window *w, stp_act act, int arg)`
  - `settings_free` (function, line 425) `void settings_free(browser_window *w)`
  - `settings_open` (function, line 433) `int settings_open(browser_window *w, const char *query)`
  - `settings_field` (function, line 451) `tf_field *settings_field(browser_window *w)`
  - `settings_field_changed` (function, line 456) `void settings_field_changed(browser_window *w)`
  - `settings_press` (function, line 463) `void settings_press(browser_window *w, double x, double y)`
  - `settings_hover` (function, line 475) `int settings_hover(browser_window *w, double x, double y)`
  - `settings_focus_search` (function, line 482) `void settings_focus_search(browser_window *w)`
  - `settings_key` (function, line 489) `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
  - `settings_paint` (function, line 520) `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)`
  - `settings_page` (function, line 3) `* rectangle comes from settings_page (pure);`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
  - `SET_NOTE_MAX` (macro, line 13) `#define SET_NOTE_MAX`
- Depends on: `gui/bui_shared.h`, `include/freedom_build.h`


Next: [KB_gui_p7.md](KB_gui_p7.md)
