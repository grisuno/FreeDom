# API (page 5 of 25)
Previous: [API_p4.md](API_p4.md)

## gui/bui_settings.c
Depends on: `gui/bui_shared.h`, `include/utf8_step.h`
- `settings_page` (function) `gui/bui_settings.c:3` `* rectangle comes from settings_page (pure);`
- `use_font` (function) `gui/bui_settings.c:59` `static void use_font(cairo_t *cr, stp_font f)`
- `advance` (function) `gui/bui_settings.c:65` `static double advance(cairo_t *cr, const char *s, size_t n)`
- `measure` (function) `gui/bui_settings.c:76` `static double measure(void *ctx, const char *s, size_t n, stp_font f)`
- `list_set` (function) `gui/bui_settings.c:84` `static hb_set *list_set(const browser_window *w, stp_list l)`
- `list_side` (function) `gui/bui_settings.c:85` `static hb_list list_side(stp_list l)`
- `list_window_id` (function) `gui/bui_settings.c:86` `static int list_window_id(stp_list l)`
- `hosts_free` (function) `gui/bui_settings.c:90` `static void hosts_free(struct settings_panel *p)`
- `pick_host` (function) `gui/bui_settings.c:99` `static int pick_host(void *ctx, const char *domain)`
- `by_name` (function) `gui/bui_settings.c:106` `static int by_name(const void *a, const void *b)`
- `hosts_refresh` (function) `gui/bui_settings.c:109` `static void hosts_refresh(browser_window *w)` -- } typedef struct host_pick { const char *want; const char **v; size_t n, cap; } host_pick; static int pick_host(void...
- `ext_cmp` (function) `gui/bui_settings.c:130` `static int ext_cmp(const void *a, const void *b)`
- `exts_refresh` (function) `gui/bui_settings.c:135` `static void exts_refresh(browser_window *w)` -- p->hosts = (char **)calloc(show ? show : 1, sizeof *p->hosts); for (size_t i = 0; p->hosts != NULL && i < show; ++i)...
- `identity_to_fields` (function) `gui/bui_settings.c:177` `static void identity_to_fields(browser_window *w)`
- `bit` (function) `gui/bui_settings.c:190` `static unsigned bit(stp_opt o, int on)`
- `panel_layout` (function) `gui/bui_settings.c:193` `static stp_layout *panel_layout(browser_window *w, cairo_t *cr)` -- const idn_config *id = &w->identity; char num[32]; (void)tf_set(&p->field[STP_F_UA], id->user_agent)...
- `panel_layout_now` (function) `gui/bui_settings.c:242` `static stp_layout *panel_layout_now(browser_window *w)` -- s.engine = w->prefs.search_engine; s.engine_note = p->engine_note[0] != '\0' ? p->engine_note : NULL; if (w->xi_pkg...
- `forget_history` (function) `gui/bui_settings.c:253` `static void forget_history(browser_window *w)` -- } /* The layout for an input event: the state may have changed since the last paint. static stp_layout...
- `toggle_option` (function) `gui/bui_settings.c:260` `static void toggle_option(browser_window *w, stp_opt o)`
- `edit_host` (function) `gui/bui_settings.c:291` `static void edit_host(browser_window *w, const char *host, int add)`
- `ensure_listed` (function) `gui/bui_settings.c:309` `static int ensure_listed(browser_window *w, int sel, const char *host, int *added)` -- if (r == LIST_APPENDED) snprintf(p->list_note, sizeof p->list_note, "%s %s.
- `choose_engine` (function) `gui/bui_settings.c:320` `static void choose_engine(browser_window *w, int e)` -- The engine the address bar searches.
- `add_typed_host` (function) `gui/bui_settings.c:340` `static void add_typed_host(browser_window *w)` -- snprintf(p->engine_note, sizeof p->engine_note, "Not changed: %s could not be added to the site lists (the...
- `field_number` (function) `gui/bui_settings.c:355` `static int field_number(const tf_field *f, double *v)` -- struct settings_panel *p = w->settings; const char *t = tf_text(&p->field[STP_F_HOST]); char host[HE_MAX_HOST + 1]...
- `save_identity` (function) `gui/bui_settings.c:364` `static void save_identity(browser_window *w)`
- `toggle_ext` (function) `gui/bui_settings.c:388` `static void toggle_ext(browser_window *w, size_t i)`
- `install_dir` (function) `gui/bui_settings.c:405` `static int install_dir(char *out, size_t cap)` -- The directory installs go to: the first configuration directory (FREEDOM_HOSTS_DIR, else * ~/.config/freedom) +...
- `offer_drop` (function) `gui/bui_settings.c:416` `static void offer_drop(browser_window *w)`
- `offer_install` (function) `gui/bui_settings.c:425` `static void offer_install(browser_window *w)` -- Writes the offered package beside its final name (0600, exclusive) and renames it in; a * package of the same file...
- `remove_ext` (function) `gui/bui_settings.c:463` `static void remove_ext(browser_window *w, size_t i)` -- Removes an installed package file.
- `settings_offer_extension` (function) `gui/bui_settings.c:481` `int settings_offer_extension(browser_window *w, const char *url, char *bytes, size_t len, char *w...`
- `open_ext_options` (function) `gui/bui_settings.c:496` `static void open_ext_options(browser_window *w, size_t i)`
- `set_focus` (function) `gui/bui_settings.c:507` `static void set_focus(struct settings_panel *p, stp_act act, int arg, int ring)` -- return 1; } static void open_ext_options(browser_window *w, size_t i) { struct settings_panel *p = w->settings; if...
- `activate` (function) `gui/bui_settings.c:513` `static void activate(browser_window *w, stp_act act, int arg)`
- `settings_shown` (function) `gui/bui_settings.c:572` `int settings_shown(const browser_window *w)`
- `settings_free` (function) `gui/bui_settings.c:574` `void settings_free(browser_window *w)`
- `settings_open` (function) `gui/bui_settings.c:583` `int settings_open(browser_window *w, const char *query)`
- `settings_field` (function) `gui/bui_settings.c:600` `tf_field *settings_field(browser_window *w)`
- `settings_field_changed` (function) `gui/bui_settings.c:605` `void settings_field_changed(browser_window *w)`
- `field_shift` (function) `gui/bui_settings.c:613` `static double field_shift(cairo_t *cr, const tf_field *f, double room)` -- tf_field *settings_field(browser_window *w) { if (!settings_shown(w) || w->url_bar_focused || w->settings->focus !=...
- `settings_press` (function) `gui/bui_settings.c:618` `void settings_press(browser_window *w, double x, double y)`
- `settings_hover` (function) `gui/bui_settings.c:647` `int settings_hover(browser_window *w, double x, double y)`
- `reveal_focus` (function) `gui/bui_settings.c:659` `static void reveal_focus(browser_window *w)` -- } int settings_hover(browser_window *w, double x, double y) { struct settings_panel *p = w->settings; double top, h...
- `settings_focus_search` (function) `gui/bui_settings.c:672` `void settings_focus_search(browser_window *w)`
- `settings_key` (function) `gui/bui_settings.c:679` `int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
- `ink` (function) `gui/bui_settings.c:717` `static void ink(cairo_t *cr, ui_rgb c, double a)`
- `draw_text` (function) `gui/bui_settings.c:720` `static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f)` -- else if (sym == XKB_KEY_Home)  tf_home(f); else if (sym == XKB_KEY_End)   tf_end(f); else if (n > 0 && (unsigned...
- `draw_label` (function) `gui/bui_settings.c:740` `static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align)` -- memcpy(line, s, len); line[len] = '\0'; use_font(cr, f); cairo_font_extents_t fe; cairo_font_extents(cr, &fe)...
- `check_mark` (function) `gui/bui_settings.c:755` `static void check_mark(cairo_t *cr, double x, double cy)`
- `cat_icon` (function) `gui/bui_settings.c:767` `static void cat_icon(cairo_t *cr, stp_cat c, double x, double y)` -- } static void check_mark(cairo_t *cr, double x, double cy) { cairo_new_path(cr); cairo_set_line_width(cr, 2.0)...
- `paint_field` (function) `gui/bui_settings.c:820` `static void paint_field(cairo_t *cr, browser_window *w, const stp_item *it)`
- `paint_item` (function) `gui/bui_settings.c:856` `static void paint_item(cairo_t *cr, browser_window *w, const stp_item *it)`
- `draw_label` (function) `gui/bui_settings.c:882` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_settings.c:933` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_settings.c:959` `draw_label(cr, it->label, (stp_rect)`
- `draw_label` (function) `gui/bui_settings.c:961` `draw_label(cr, it->sub, (stp_rect)`
- `settings_paint` (function) `gui/bui_settings.c:973` `void settings_paint(cairo_t *cr, browser_window *w, double top, double h)`


Next: [API_p6.md](API_p6.md)
