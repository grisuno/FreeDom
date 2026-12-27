# API (page 6 of 33)
Previous: [API_p5.md](API_p5.md)

## gui/bui_settings.c
Depends on: `gui/bui_shared.h`, `include/cert_log.h`, `include/freedom_build.h`
- `settings_page` (function) `gui/bui_settings.c:3` `* rectangle comes from settings_page (pure);`
- `list_set` (function) `gui/bui_settings.c:48` `static hb_set *list_set(const browser_window *w, stp_list l)`
- `list_side` (function) `gui/bui_settings.c:49` `static hb_list list_side(stp_list l)`
- `list_window_id` (function) `gui/bui_settings.c:50` `static int list_window_id(stp_list l)`
- `hosts_free` (function) `gui/bui_settings.c:54` `static void hosts_free(struct settings_panel *p)`
- `pick_host` (function) `gui/bui_settings.c:63` `static int pick_host(void *ctx, const char *domain)`
- `by_name` (function) `gui/bui_settings.c:70` `static int by_name(const void *a, const void *b)`
- `hosts_refresh` (function) `gui/bui_settings.c:73` `static void hosts_refresh(browser_window *w)` -- } typedef struct host_pick { const char *want; const char **v; size_t n, cap; } host_pick; static int pick_host(void...
- `exts_refresh` (function) `gui/bui_settings.c:95` `static void exts_refresh(browser_window *w)` -- if (k.v == NULL) return; hb_each(s, list_side(p->list), pick_host, &k); if (k.n > 1) qsort(k.v, k.n, sizeof *k.v...
- `settings_exts_changed` (function) `gui/bui_settings.c:110` `void settings_exts_changed(browser_window *w)`
- `identity_to_fields` (function) `gui/bui_settings.c:114` `static void identity_to_fields(browser_window *w)`
- `bit` (function) `gui/bui_settings.c:127` `static unsigned bit(stp_opt o, int on)`
- `logs_note` (function) `gui/bui_settings.c:129` `const char *logs_note(char *out, size_t cap)`
- `panel_layout` (function) `gui/bui_settings.c:139` `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` -- } static unsigned bit(stp_opt o, int on) { return on ?
- `panel_layout_now` (function) `gui/bui_settings.c:196` `static stp_layout *panel_layout_now(browser_window *w)` -- s.ext_note = p->ext_note[0] != '\0' ? p->ext_note : NULL; s.lock = p->lock; s.pw_note = p->pw_note[0] != '\0' ?...
- `forget_history` (function) `gui/bui_settings.c:207` `static void forget_history(browser_window *w)` -- } /* The layout for an input event: the state may have changed since the last paint. static stp_layout...
- `toggle_option` (function) `gui/bui_settings.c:214` `static void toggle_option(browser_window *w, stp_opt o)`
- `edit_host` (function) `gui/bui_settings.c:253` `static void edit_host(browser_window *w, const char *host, int add)`
- `choose_engine` (function) `gui/bui_settings.c:273` `static void choose_engine(browser_window *w, int e)` -- The engine the address bar searches.
- `add_typed_host` (function) `gui/bui_settings.c:293` `static void add_typed_host(browser_window *w)` -- snprintf(p->engine_note, sizeof p->engine_note, "Not changed: %s could not be added to the site lists (the...
- `field_number` (function) `gui/bui_settings.c:308` `static int field_number(const tf_field *f, double *v)` -- struct settings_panel *p = w->settings; const char *t = tf_text(&p->field[STP_F_HOST]); char host[HE_MAX_HOST + 1]...
- `save_identity` (function) `gui/bui_settings.c:317` `static void save_identity(browser_window *w)`
- `passwords_forget` (function) `gui/bui_settings.c:341` `static void passwords_forget(struct settings_panel *p)`
- `lock_refresh` (function) `gui/bui_settings.c:348` `static void lock_refresh(browser_window *w)`
- `save_password` (function) `gui/bui_settings.c:354` `static void save_password(browser_window *w, int take_away)` -- static void passwords_forget(struct settings_panel *p) { for (int f = STP_F_PW; f <= STP_F_PW_AGAIN; ++f) {...
- `move_lists` (function) `gui/bui_settings.c:378` `static void move_lists(browser_window *w, int seal)` -- case PROFILE_OK: say = take_away ? "The master password was removed: Freedom starts without asking." : "Saved.
- `toggle_ext` (function) `gui/bui_settings.c:394` `static void toggle_ext(browser_window *w, size_t i)`
- `remove_ext` (function) `gui/bui_settings.c:402` `static void remove_ext(browser_window *w, size_t i)`
- `open_ext_options` (function) `gui/bui_settings.c:421` `static void open_ext_options(browser_window *w, size_t i)`
- `install_picked` (function) `gui/bui_settings.c:432` `static void install_picked(browser_window *w, const picker_for *who, char **paths, size_t n)` -- exts_refresh(w); } static void open_ext_options(browser_window *w, size_t i) { struct settings_panel *p =...
- `activate` (function) `gui/bui_settings.c:444` `static void activate(browser_window *w, stp_act act, int arg)`
- `settings_free` (function) `gui/bui_settings.c:508` `void settings_free(browser_window *w)`
- `settings_open` (function) `gui/bui_settings.c:516` `int settings_open(browser_window *w, const char *query)`
- `settings_field` (function) `gui/bui_settings.c:536` `tf_field *settings_field(browser_window *w)`
- `settings_field_changed` (function) `gui/bui_settings.c:541` `void settings_field_changed(browser_window *w)`
- `settings_press` (function) `gui/bui_settings.c:548` `void settings_press(browser_window *w, double x, double y)`
- `settings_hover` (function) `gui/bui_settings.c:560` `int settings_hover(browser_window *w, double x, double y)`
- `settings_focus_search` (function) `gui/bui_settings.c:567` `void settings_focus_search(browser_window *w)`
- `settings_key` (function) `gui/bui_settings.c:574` `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
- `settings_paint` (function) `gui/bui_settings.c:606` `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)`


Next: [API_p7.md](API_p7.md)
