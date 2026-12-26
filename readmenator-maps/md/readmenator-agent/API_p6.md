# API (page 6 of 32)
Previous: [API_p5.md](API_p5.md)

## gui/bui_settings.c
Depends on: `gui/bui_shared.h`, `include/freedom_build.h`
- `settings_page` (function) `gui/bui_settings.c:3` `* rectangle comes from settings_page (pure);`
- `list_set` (function) `gui/bui_settings.c:43` `static hb_set *list_set(const browser_window *w, stp_list l)`
- `list_side` (function) `gui/bui_settings.c:44` `static hb_list list_side(stp_list l)`
- `list_window_id` (function) `gui/bui_settings.c:45` `static int list_window_id(stp_list l)`
- `hosts_free` (function) `gui/bui_settings.c:49` `static void hosts_free(struct settings_panel *p)`
- `pick_host` (function) `gui/bui_settings.c:58` `static int pick_host(void *ctx, const char *domain)`
- `by_name` (function) `gui/bui_settings.c:65` `static int by_name(const void *a, const void *b)`
- `hosts_refresh` (function) `gui/bui_settings.c:68` `static void hosts_refresh(browser_window *w)` -- } typedef struct host_pick { const char *want; const char **v; size_t n, cap; } host_pick; static int pick_host(void...
- `exts_refresh` (function) `gui/bui_settings.c:90` `static void exts_refresh(browser_window *w)` -- if (k.v == NULL) return; hb_each(s, list_side(p->list), pick_host, &k); if (k.n > 1) qsort(k.v, k.n, sizeof *k.v...
- `settings_exts_changed` (function) `gui/bui_settings.c:105` `void settings_exts_changed(browser_window *w)`
- `identity_to_fields` (function) `gui/bui_settings.c:109` `static void identity_to_fields(browser_window *w)`
- `bit` (function) `gui/bui_settings.c:122` `static unsigned bit(stp_opt o, int on)`
- `panel_layout` (function) `gui/bui_settings.c:125` `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` -- const idn_config *id = &w->identity; char num[32]; (void)tf_set(&p->field[STP_F_UA], id->user_agent)...
- `panel_layout_now` (function) `gui/bui_settings.c:173` `static stp_layout *panel_layout_now(browser_window *w)` -- s.id_note = p->id_note[0] != '\0' ? p->id_note : NULL; s.list_note = p->list_note[0] != '\0' ? p->list_note : NULL...
- `forget_history` (function) `gui/bui_settings.c:184` `static void forget_history(browser_window *w)` -- } /* The layout for an input event: the state may have changed since the last paint. static stp_layout...
- `toggle_option` (function) `gui/bui_settings.c:191` `static void toggle_option(browser_window *w, stp_opt o)`
- `edit_host` (function) `gui/bui_settings.c:229` `static void edit_host(browser_window *w, const char *host, int add)`
- `choose_engine` (function) `gui/bui_settings.c:249` `static void choose_engine(browser_window *w, int e)` -- The engine the address bar searches.
- `add_typed_host` (function) `gui/bui_settings.c:269` `static void add_typed_host(browser_window *w)` -- snprintf(p->engine_note, sizeof p->engine_note, "Not changed: %s could not be added to the site lists (the...
- `field_number` (function) `gui/bui_settings.c:284` `static int field_number(const tf_field *f, double *v)` -- struct settings_panel *p = w->settings; const char *t = tf_text(&p->field[STP_F_HOST]); char host[HE_MAX_HOST + 1]...
- `save_identity` (function) `gui/bui_settings.c:293` `static void save_identity(browser_window *w)`
- `toggle_ext` (function) `gui/bui_settings.c:317` `static void toggle_ext(browser_window *w, size_t i)`
- `remove_ext` (function) `gui/bui_settings.c:325` `static void remove_ext(browser_window *w, size_t i)`
- `open_ext_options` (function) `gui/bui_settings.c:344` `static void open_ext_options(browser_window *w, size_t i)`
- `install_picked` (function) `gui/bui_settings.c:355` `static void install_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` -- exts_refresh(w); } static void open_ext_options(browser_window *w, size_t i) { struct settings_panel *p =...
- `activate` (function) `gui/bui_settings.c:367` `static void activate(browser_window *w, stp_act act, int arg)`
- `settings_free` (function) `gui/bui_settings.c:425` `void settings_free(browser_window *w)`
- `settings_open` (function) `gui/bui_settings.c:433` `int settings_open(browser_window *w, const char *query)`
- `settings_field` (function) `gui/bui_settings.c:451` `tf_field *settings_field(browser_window *w)`
- `settings_field_changed` (function) `gui/bui_settings.c:456` `void settings_field_changed(browser_window *w)`
- `settings_press` (function) `gui/bui_settings.c:463` `void settings_press(browser_window *w, double x, double y)`
- `settings_hover` (function) `gui/bui_settings.c:475` `int settings_hover(browser_window *w, double x, double y)`
- `settings_focus_search` (function) `gui/bui_settings.c:482` `void settings_focus_search(browser_window *w)`
- `settings_key` (function) `gui/bui_settings.c:489` `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
- `settings_paint` (function) `gui/bui_settings.c:520` `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)`


Next: [API_p7.md](API_p7.md)
