# API (page 2 of 32)
Previous: [API.md](API.md)

## fuzz/fuzz_view_wire.c
Depends on: `include/box_tree.h`, `include/render_doc.h`, `include/view_check.h`, `src/tab_internal.h`
- `file_of` (function) `fuzz/fuzz_view_wire.c:18` `static int file_of(void)`
- `bytes_of` (function) `fuzz/fuzz_view_wire.c:24` `static uint8_t *bytes_of(int fd, size_t *n)`
- `links_end` (function) `fuzz/fuzz_view_wire.c:33` `static void links_end(const pv_view *v)`
- `LLVMFuzzerTestOneInput` (function) `fuzz/fuzz_view_wire.c:48` `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## fuzz/fuzz_wasm.c
Depends on: `include/freedom_config.h`, `include/wamr_glue.h`
- `LLVMFuzzerTestOneInput` (function) `fuzz/fuzz_wasm.c:14` `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`

## fuzz/fuzz_web_audio.c
Depends on: `src/web_audio_internal.h`
- `u8` (function) `fuzz/fuzz_web_audio.c:17` `static unsigned u8(in *s)`
- `number` (function) `fuzz/fuzz_web_audio.c:18` `static double number(in *s)`
- `at` (function) `fuzz/fuzz_web_audio.c:24` `static double at(in *s)`
- `run` (function) `fuzz/fuzz_web_audio.c:26` `static uint64_t run(const uint8_t *d, size_t n)`
- `LLVMFuzzerTestOneInput` (function) `fuzz/fuzz_web_audio.c:81` `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## fuzz/fuzz_web_request.c
Depends on: `include/json_lite.h`, `include/web_request.h`
- `cut` (function) `fuzz/fuzz_web_request.c:17` `static char *cut(const uint8_t **p, size_t *n, uint8_t sep)`
- `LLVMFuzzerTestOneInput` (function) `fuzz/fuzz_web_request.c:30` `int LLVMFuzzerTestOneInput(const uint8_t *p, size_t n)`

## fuzz/fuzz_web_store.c
Depends on: `include/web_store.h`
- `check` (function) `fuzz/fuzz_web_store.c:12` `static void check(const char *id, int ok)`
- `LLVMFuzzerTestOneInput` (function) `fuzz/fuzz_web_store.c:18` `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## fuzz/fuzz_webcrypto.c
Depends on: `include/webcrypto.h`, `include/webcrypto_rsa.h`
- `check_keys` (function) `fuzz/fuzz_webcrypto.c:15` `static void check_keys(const uint8_t *data, size_t size)`
- `check_rsa` (function) `fuzz/fuzz_webcrypto.c:43` `static void check_rsa(const uint8_t *data, size_t size)` -- if (wcr_pkcs8_encode(c, d, q, der, sizeof der, &len) != 0) abort(); if (wcr_pkcs8_decode(der, len, &c2, d2, q2) != 0...
- `check_ciphers` (function) `fuzz/fuzz_webcrypto.c:55` `static void check_ciphers(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function) `fuzz/fuzz_webcrypto.c:88` `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## fuzz/fuzz_webext.c
Depends on: `include/webext.h`
- `ref_glob` (function) `fuzz/fuzz_webext.c:18` `static int ref_glob(const char *p, const char *s)` -- 1 match pattern + URL (the fragment never changes the verdict), 2 glob vs a recursive reference matcher...
- `cstr` (function) `fuzz/fuzz_webext.c:32` `static char *cstr(const uint8_t *d, size_t n)`
- `LLVMFuzzerTestOneInput` (function) `fuzz/fuzz_webext.c:41` `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## fuzz/fuzz_webfont.c
Depends on: `include/webfont.h`
- `LLVMFuzzerTestOneInput` (function) `fuzz/fuzz_webfont.c:13` `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## fuzz/fuzz_webfont_register.c
Depends on: `include/text_shape.h`, `include/webfont.h`
- `LLVMFuzzerTestOneInput` (function) `fuzz/fuzz_webfont_register.c:26` `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## fuzz/fuzz_wire_identity.c
Depends on: `include/wire_identity.h`
- `LLVMFuzzerTestOneInput` (function) `fuzz/fuzz_wire_identity.c:12` `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## gui/browser_ui.c
Depends on: `gui/bui_shared.h`, `include/dom_debug.h`
- `now_ms` (function) `gui/browser_ui.c:19` `uint64_t now_ms(void)` -- seat/registry wiring and the public API (include/ui.h).
- `apply_theme` (function) `gui/browser_ui.c:25` `void apply_theme(browser_window *w)`
- `apply_zoom` (function) `gui/browser_ui.c:39` `void apply_zoom(browser_window *w)` -- Applies a new zoom level: rebuild the theme and repaint.
- `buffer_release` (function) `gui/browser_ui.c:50` `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
- `fb_buffer_release` (function) `gui/browser_ui.c:61` `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)` -- Freebug's window keeps its single buffer: its user data is the freebug window, not a * browser_window, so it must...
- `destroy_buffer` (function) `gui/browser_ui.c:64` `static void destroy_buffer(browser_window *w)`
- `make_slot` (function) `gui/browser_ui.c:74` `static int make_slot(browser_window *w, int i, size_t size, int stride)`
- `ensure_buffer` (function) `gui/browser_ui.c:99` `int ensure_buffer(browser_window *w)` -- Selects the slot to paint into and points the legacy aliases (buffer/shm_data/cairo_surface) * at it.
- `any_tab_loading` (function) `gui/browser_ui.c:121` `static int any_tab_loading(const browser_window *w)`
- `set_cursor` (function) `gui/browser_ui.c:130` `void set_cursor(browser_window *w, int cur_kind)` -- Applies the appropriate Wayland cursor for the given CSS cursor value. * A no-op when no themed cursor is available...
- `element` (function) `gui/browser_ui.c:163` `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand
 * even without...`
- `cursor_step` (function) `gui/browser_ui.c:177` `static int cursor_step(browser_window *w)` -- The arrow carries a clock while the page loads and drops it when it is done; a cursor of several * frames turns.
- `update_hover` (function) `gui/browser_ui.c:187` `void update_hover(browser_window *w)` -- The arrow carries a clock while the page loads and drops it when it is done; a cursor of several * frames turns.
- `update_hover_inner` (function) `gui/browser_ui.c:193` `static void update_hover_inner(browser_window *w)`
- `ptr_enter` (function) `gui/browser_ui.c:252` `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
- `ptr_leave` (function) `gui/browser_ui.c:271` `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
- `ptr_motion` (function) `gui/browser_ui.c:289` `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
- `stop_loading` (function) `gui/browser_ui.c:326` `int stop_loading(browser_window *w)` -- Stop (spec/browser.md 3c): the in-flight navigation is superseded -- its transfer aborts at the next libcurl poll...
- `load_current` (function) `gui/browser_ui.c:338` `void load_current(browser_window *w)`
- `go_omnibox` (function) `gui/browser_ui.c:351` `void go_omnibox(browser_window *w)` -- Commits the URL bar like a real omnibox: an existing local file is opened as before; otherwise url_omnibox_engine...
- `ptr_button` (function) `gui/browser_ui.c:403` `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...`
- `scroll_line_px` (function) `gui/browser_ui.c:733` `double scroll_line_px(const browser_window *w)` -- /* A link or a button is pressed, not selected. if (proxy == NULL && link_at_point(w, w->ptr_x, w->ptr_y) == NULL)...
- `scroll_max` (function) `gui/browser_ui.c:738` `double scroll_max(const browser_window *w)` -- else textsel_clear(w); dispatch_click(w, w->ptr_x, w->ptr_y, (proxy != NULL) ?
- `smooth_scroll_step` (function) `gui/browser_ui.c:754` `static int smooth_scroll_step(browser_window *w)` -- Cancel by observation (spec/smooth_scroll.md): a scroll offset the animation did not write means another path moved...
- `scroll_goal` (function) `gui/browser_ui.c:766` `double scroll_goal(browser_window *w)` -- Where the page is heading: a running animation's target, else where it is.
- `scroll_animate_to_ms` (function) `gui/browser_ui.c:773` `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` -- Scrolls the page to target (clamped to the document) over dur_ms, animated unless * disabled.
- `scroll_animate_to` (function) `gui/browser_ui.c:792` `void scroll_animate_to(browser_window *w, double target)`
- `ptr_axis` (function) `gui/browser_ui.c:796` `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
- `ptr_frame` (function) `gui/browser_ui.c:837` `static void ptr_frame(void *d, struct wl_pointer *p)`
- `ptr_axis_source` (function) `gui/browser_ui.c:843` `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` -- dom_node_id nid = event_node_at(w, w->ptr_x, w->ptr_y); if (nid != DOM_NODE_NONE) { dispatch_mouse_event(w, nid...
- `ptr_axis_stop` (function) `gui/browser_ui.c:848` `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)`
- `ptr_axis_discrete` (function) `gui/browser_ui.c:852` `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)`
- `seat_caps` (function) `gui/browser_ui.c:870` `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
- `seat_name` (function) `gui/browser_ui.c:881` `static void seat_name(void *d, struct wl_seat *s, const char *name)`
- `registry_global` (function) `gui/browser_ui.c:888` `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
- `registry_remove` (function) `gui/browser_ui.c:910` `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
- `eval_dump_console` (function) `gui/browser_ui.c:920` `static void eval_dump_console(FILE *fp, const char *who, const fb_buffer *fc)`
- `gui_is_idle` (function) `gui/browser_ui.c:931` `static int gui_is_idle(const browser_window *w)` -- The page has nothing left to do: loaded, no background job, no JS tick due, no deferred repaint.
- `gui_timing_step` (function) `gui/browser_ui.c:937` `static int gui_timing_step(browser_window *w, uint64_t now)`
- `env_ms` (function) `gui/browser_ui.c:972` `static uint64_t env_ms(const char *name, uint64_t dflt)`
- `gui_eval_step` (function) `gui/browser_ui.c:981` `static int gui_eval_step(browser_window *w, uint64_t now)` -- FREEDOM_GUI_EVAL runs once after the load; FREEDOM_GUI_EVAL2, when set, once more later, to read what the first one...
- `http_cache_enable` (function) `gui/browser_ui.c:1019` `void http_cache_enable(browser_window *w, int on)` -- The sealed HTTP cache on or off (the setting, and the start).
- `startup_abort_release` (function) `gui/browser_ui.c:1039` `static void startup_abort_release(browser_window *w)` -- Release what ui_run_browser opened before the window exists (profile, sealed cache, prefs) so a * failed start -- no...
- `absolute_start` (function) `gui/browser_ui.c:1056` `static const char *absolute_start(const char *start, char *abs, size_t cap)` -- A relative local path on the command line becomes its canonical absolute path, as in Firefox: the URL bar, the link...
- `ui_run_browser` (function) `gui/browser_ui.c:1062` `ui_status ui_run_browser(const char *start_url_arg)`
- `saving` (function) `gui/browser_ui.c:1088` `* disables saving (never clobber);`
- `redraws` (function) `gui/browser_ui.c:1185` `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...`
- `moves` (function) `gui/browser_ui.c:1198` `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...`
- `flow` (function) `gui/browser_ui.c:1589` `* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player...`
- `cost` (function) `gui/browser_ui.c:1611` `* measured cost (floor 33 ms = the existing ~30 fps ceiling):
             * cheap pages paint at...`

## gui/browser_ui_internal.h
Depends on: `include/app_menu.h`, `include/chrome_layout.h`, `include/freedom_config.h`, `include/link_preview.h`, `include/video_controls.h`
Imported by: `gui/bui_chrome.c`, `gui/bui_mask_img.c`, `gui/bui_measure.c`, `gui/bui_menu.c`, `gui/bui_theme.c`, `gui/bui_window.h`
- `set_rgb` (function) `gui/browser_ui_internal.h:121` `void set_rgb(cairo_t *cr, ui_rgb c);` -- /* Selectable palettes for the options menu. typedef enum ui_theme_mode { UI_THEME_LIGHT = 0, UI_THEME_DARK...
- `bui_paint_findbar` (function) `gui/browser_ui_internal.h:174` `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);`
- `bui_chrome_font` (function) `gui/browser_ui_internal.h:176` `void bui_chrome_font(cairo_t *cr, double size);`
- `bui_paint_chrome` (function) `gui/browser_ui_internal.h:178` `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);` -- const char        *text;        /* query size_t             len, cursor; int                focused; int...
- `bui_url_text_x` (function) `gui/browser_ui_internal.h:181` `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_url_index_at` (function) `gui/browser_ui_internal.h:183` `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_round_rect` (function) `gui/browser_ui_internal.h:185` `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_paint_video_bar` (function) `gui/browser_ui_internal.h:190` `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total, double volume, int full);` -- The browser's player bar over a playing video (spec/video_controls.md), drawn in the * geometry g the pointer...
- `bui_paint_popup_box` (function) `gui/browser_ui_internal.h:194` `void bui_paint_popup_box(cairo_t *cr, const ui_theme *th, chl_rect b);` -- The browser's player bar over a playing video (spec/video_controls.md), drawn in the * geometry g the pointer...
- `bui_paint_site_panel` (function) `gui/browser_ui_internal.h:196` `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);` -- The browser's player bar over a playing video (spec/video_controls.md), drawn in the * geometry g the pointer...
- `bui_paint_link_status` (function) `gui/browser_ui_internal.h:203` `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...` -- The status strip for the link under the pointer (spec/link_preview.md): bottom-left of the content area [left...
- `bui_link_status_flips` (function) `gui/browser_ui_internal.h:208` `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);` -- Whether the pointer sits over the strip's left placement `zone` (left, top, right) that the * last paint reported...
- `bui_paint_menu` (function) `gui/browser_ui_internal.h:223` `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);`
- `bui_picture_ratio_only` (function) `gui/browser_ui_internal.h:228` `int bui_picture_ratio_only(cairo_surface_t *s);` -- typedef struct bui_menu_view { const am_layout *layout; int      hot_row;        /* row under the pointer or the...
- `area` (function) `gui/browser_ui_internal.h:230` `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...`

## gui/bui_action.c
Depends on: `gui/bui_shared.h`
- `icon_free` (function) `gui/bui_action.c:20` `static void icon_free(void *p)`
- `keep` (function) `gui/bui_action.c:27` `static void keep(browser_window *w, const char *key, cairo_surface_t *s)` -- #define ICON_BYTES     ((size_t)8u << 20) #define ICON_FILE_MAX  ((size_t)1u << 20) #define ICON_KEY_MAX   2048u /*...
- `from_rgba` (function) `gui/bui_action.c:36` `static cairo_surface_t *from_rgba(const uint8_t *px, int iw, int ih)` -- if (ic->s != NULL) cairo_surface_destroy(ic->s); free(ic); } /* Takes s. static void keep(browser_window *w, const...
- `no_fetch` (function) `gui/bui_action.c:53` `static int no_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body...` -- unsigned char *d = cairo_image_surface_get_data(s); int st = cairo_image_surface_get_stride(s); for (int y = 0; y <...
- `no_ctx` (function) `gui/bui_action.c:59` `static void no_ctx(void *ctx)`
- `data_url_of` (function) `gui/bui_action.c:61` `static char *data_url_of(const uint8_t *b, size_t n)`
- `icon_of` (function) `gui/bui_action.c:82` `static cairo_surface_t *icon_of(browser_window *w, size_t ext, const xc_view *v)` -- memcpy(p, head, h); p += h; for (size_t i = 0; i < n; i += 3) { uint32_t v = (uint32_t)b[i] << 16 | (i + 1 < n ?
- `ext_icon_land` (function) `gui/bui_action.c:109` `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf)`
- `ext_icons_free` (function) `gui/bui_action.c:115` `void ext_icons_free(browser_window *w)`
- `ext_action_fill` (function) `gui/bui_action.c:122` `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v)`
- `ext_action_tip` (function) `gui/bui_action.c:135` `int ext_action_tip(browser_window *w, lp_preview *p)`

## gui/bui_addons.c
Depends on: `gui/bui_shared.h`, `include/addon_api.h`, `include/ext_persist.h`, `include/ext_pin.h`, `include/ext_prompt.h`, `include/web_store.h`, `include/zip_read.h`
- `ext_cmp` (function) `gui/bui_addons.c:48` `static int ext_cmp(const void *a, const void *b)`
- `entry_stem` (function) `gui/bui_addons.c:53` `static void entry_stem(const ext_entry *e, char *out, size_t cap)` -- char      warn[XPN_SAY_MAX];         /* why it is not an ordinary update, or "" char      store[CWS_ID_LEN + 1]; /*...
- `addons_list` (function) `gui/bui_addons.c:60` `size_t addons_list(browser_window *w, ext_entry *out, size_t cap)`
- `entry_path` (function) `gui/bui_addons.c:91` `static int entry_path(const ext_entry *e, char *out, size_t cap)`
- `package_refused` (function) `gui/bui_addons.c:98` `static const char *package_refused(const uint8_t *b, size_t n, const char *want, xi_info *in)` -- The one check every package passes: readable, and a CRX3 signed by the key its id names -- its id is * then that...
- `entry_info` (function) `gui/bui_addons.c:115` `static int entry_info(const ext_entry *e, xi_info *in)` -- if (st != XI_OK) return xi_status_text(st); switch (cws_crx_verify(b, n, id)) { case CWS_ERR_SIGNATURE: return "The...
- `find_id` (function) `gui/bui_addons.c:129` `static int find_id(browser_window *w, const char *id, ext_entry *out, xi_info *in)` -- static int entry_info(const ext_entry *e, xi_info *in) { char path[PATH_MAX + 300]; size_t n = 0; struct stat st; if...
- `hash_hex` (function) `gui/bui_addons.c:149` `static int hash_hex(const uint8_t *b, size_t n, char hex[AAP_HASH_HEX + 1])`
- `pins` (function) `gui/bui_addons.c:158` `static xpn_list *pins(browser_window *w)`
- `pins_save` (function) `gui/bui_addons.c:170` `static void pins_save(browser_window *w)`
- `rec_of` (function) `gui/bui_addons.c:179` `static xpn_rec rec_of(const xi_info *in, const char *hash, const char *from)`
- `installed_rec` (function) `gui/bui_addons.c:190` `static xpn_rec installed_rec(browser_window *w, const ext_entry *e, const xi_info *in)` -- free(t); } static xpn_rec rec_of(const xi_info *in, const char *hash, const char *from) { xpn_rec r; memset(&r, 0...
- `tab_live` (function) `gui/bui_addons.c:202` `static const page_live *tab_live(const browser_window *w, int i, const char **top)`
- `tell` (function) `gui/bui_addons.c:208` `static void tell(browser_window *w, uint32_t uid, int req, const char *msg)`
- `tell_asker` (function) `gui/bui_addons.c:213` `static void tell_asker(browser_window *w, const char *msg)` -- /* --- telling addons.mozilla.org --- static const page_live *tab_live(const browser_window *w, int i, const char...
- `tell_changed` (function) `gui/bui_addons.c:222` `static void tell_changed(browser_window *w, const char *what, const char *id)`
- `addons_enable` (function) `gui/bui_addons.c:235` `int addons_enable(browser_window *w, const ext_entry *e, int on)`
- `addons_remove` (function) `gui/bui_addons.c:248` `addons_removed addons_remove(browser_window *w, const ext_entry *e)`
- `install_dir` (function) `gui/bui_addons.c:267` `static int install_dir(char *out, size_t cap)` -- The directory installs go to: the first configuration directory (FREEDOM_HOSTS_DIR, else * ~/.config/freedom) +...
- `write_package` (function) `gui/bui_addons.c:279` `static int write_package(const struct addons_ui *u)` -- Writes the package beside its final name (0600, exclusive) and renames it in; one of the same file * name is the...
- `ui` (function) `gui/bui_addons.c:303` `static struct addons_ui *ui(browser_window *w)`
- `drop` (function) `gui/bui_addons.c:308` `static void drop(browser_window *w)`
- `addons_free` (function) `gui/bui_addons.c:318` `void addons_free(browser_window *w)`
- `show` (function) `gui/bui_addons.c:326` `static void show(browser_window *w, xpr_stage s)`
- `fail` (function) `gui/bui_addons.c:333` `static void fail(browser_window *w, const char *code, const char *why)`
- `host_of` (function) `gui/bui_addons.c:341` `static void host_of(const char *url, char *out, size_t cap)`
- `ask` (function) `gui/bui_addons.c:346` `static void ask(browser_window *w, const char *url, const char *from, char *bytes, size_t len, co...` -- static void fail(browser_window *w, const char *code, const char *why) { char m[64]; snprintf(m, sizeof m...
- `offer` (function) `gui/bui_addons.c:371` `static int offer(browser_window *w, const char *url, const char *from, char *bytes, size_t len, c...`
- `addons_offer` (function) `gui/bui_addons.c:382` `int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why)`
- `addons_offer_file` (function) `gui/bui_addons.c:386` `int addons_offer_file(browser_window *w, const char *path, const char **why)`
- `install` (function) `gui/bui_addons.c:395` `static void install(browser_window *w)`
- `panel_now` (function) `gui/bui_addons.c:416` `static int panel_now(browser_window *w, cairo_t *cr, xpr_panel *p)`
- `panel_event` (function) `gui/bui_addons.c:427` `static int panel_event(browser_window *w, xpr_panel *p)`
- `act` (function) `gui/bui_addons.c:435` `static void act(browser_window *w, xpr_act a)`
- `addons_press` (function) `gui/bui_addons.c:445` `int addons_press(browser_window *w, double x, double y)`
- `addons_hover` (function) `gui/bui_addons.c:457` `int addons_hover(browser_window *w, double x, double y)`
- `addons_escape` (function) `gui/bui_addons.c:465` `int addons_escape(browser_window *w)`
- `digest_is` (function) `gui/bui_addons.c:473` `static int digest_is(const uint8_t *b, size_t n, const char *want)`
- `addons_deliver` (function) `gui/bui_addons.c:478` `int addons_deliver(browser_window *w, fetch_job *j)`
- `answer_get` (function) `gui/bui_addons.c:502` `static void answer_get(browser_window *w, uint32_t uid, int req, const char *id)`
- `start_install` (function) `gui/bui_addons.c:510` `static void start_install(browser_window *w, uint32_t uid, uint64_t doc, int req, const aap_req *q)`
- `addons_store_state` (function) `gui/bui_addons.c:525` `int addons_store_state(const browser_window *w)`
- `addons_store_click` (function) `gui/bui_addons.c:531` `void addons_store_click(browser_window *w)`
- `addons_from_page` (function) `gui/bui_addons.c:552` `void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)`
- `addons_step` (function) `gui/bui_addons.c:584` `int addons_step(browser_window *w, uint64_t now)`
- `use_font` (function) `gui/bui_addons.c:602` `static void use_font(cairo_t *cr, xpr_font f)`
- `measure` (function) `gui/bui_addons.c:607` `static double measure(void *ctx, const char *s, size_t n, xpr_font f)`
- `paint_button` (function) `gui/bui_addons.c:618` `static void paint_button(cairo_t *cr, const ui_theme *th, const xpr_button *b, int hot, int armed)`
- `addons_paint` (function) `gui/bui_addons.c:635` `void addons_paint(cairo_t *cr, browser_window *w)`
- `addons_arm_wait` (function) `gui/bui_addons.c:675` `int addons_arm_wait(const browser_window *w, uint64_t now)` -- double at = p.frac >= 0.0 ?

## gui/bui_bfc.c
Depends on: `gui/bui_shared.h`
- `reroot_run` (function) `gui/bui_bfc.c:13` `static void reroot_run(rd_block *b, int key, int fbx)` -- One run of the view: the founder's float is gone (it is the root), and a run whose founder sits * inside another...
- `name_outer_founders` (function) `gui/bui_bfc.c:33` `static void name_outer_founders(const rd_doc *vd, rd_block *blk, size_t n, int *run_of_box)` -- Names every nested run's outermost founder inside the view, from the box tree: the wire carries * only the innermost...
- `drop_founder_clear` (function) `gui/bui_bfc.c:59` `static void drop_founder_clear(rd_block *blk, size_t n)` -- page_view stamps an element's `clear` on every run below it: one that all the founder's own runs * share is the...
- `settle_atom_runs` (function) `gui/bui_bfc.c:73` `static void settle_atom_runs(const rd_doc *vd, rd_block *blk, size_t n, int atom, int valign)` -- vertical-align places the atom on ITS line, not its text inside it: page_view stamps it on the atom's own runs...
- `original_run` (function) `gui/bui_bfc.c:88` `static const rd_block *original_run(const rd_block *p, const rd_block *copy, size_t n,
          ...`
- `absorb` (function) `gui/bui_bfc.c:94` `static void absorb(rc_layout *L, rc_layout *Ls, double view_w, double dy, const rd_block *copy,
 ...` -- id = d->parent_id; } if (id != atom) continue; blk[k].box_mt = blk[k].box_mb = 0; blk[k].box_mt_pct =...
- `adopt_text_bufs` (function) `gui/bui_bfc.c:130` `static int adopt_text_bufs(rc_layout *L, rc_layout *Ls)` -- Takes over the text buffers the fragments of Ls point into.
- `blank_gap_run` (function) `gui/bui_bfc.c:145` `int blank_gap_run(const rd_block *b)`
- `float_gap_end` (function) `gui/bui_bfc.c:154` `size_t float_gap_end(const rd_doc *doc, size_t k)`
- `float_founder_box` (function) `gui/bui_bfc.c:166` `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key)`
- `layout_bfc` (function) `gui/bui_bfc.c:183` `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,
        ...`
- `lift_line` (function) `gui/bui_bfc.c:229` `static rc_frag *lift_line(rc_layout *L, const rc_state *s, size_t *held)` -- The fragments of a line are contiguous: what is laid out while one is open goes before them. * Takes the open line's...
- `lower_line` (function) `gui/bui_bfc.c:238` `static void lower_line(rc_layout *L, rc_state *s, rc_frag *line, size_t held)`
- `float_beside_line` (function) `gui/bui_bfc.c:252` `int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
- `float_place_whole` (function) `gui/bui_bfc.c:314` `size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
       ...`
- `unopened_atom` (function) `gui/bui_bfc.c:409` `static int unopened_atom(const rc_state *s, const rd_doc *doc, const rd_block *b)` -- for (size_t r = row0; r < L->nrow; ++r) L->rows[r].x_off += x; for (size_t r = box0; r < L->nbox; ++r) L->boxes[r].x...
- `last_baseline` (function) `gui/bui_bfc.c:438` `static double last_baseline(const rc_layout *L, size_t r0, size_t r1)` -- static size_t atom_runs_end(const rd_doc *doc, size_t i, int atom, int *breaks) { const rd_block *b = rd_at(doc, i)...
- `flow_line_atom` (function) `gui/bui_bfc.c:446` `size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
- `place_line_atom` (function) `gui/bui_bfc.c:549` `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row)`

## gui/bui_bookmarks.c
Depends on: `gui/bui_shared.h`
- `panel` (function) `gui/bui_bookmarks.c:43` `static struct marks_panel *panel(browser_window *w)`
- `save` (function) `gui/bui_bookmarks.c:54` `static int save(browser_window *w)` -- char        *star_url;             /* the page it was opened on }; static struct marks_panel *panel(browser_window...
- `bookmarks_load` (function) `gui/bui_bookmarks.c:62` `void bookmarks_load(browser_window *w)`
- `bookmarks_free` (function) `gui/bui_bookmarks.c:80` `void bookmarks_free(browser_window *w)`
- `say` (function) `gui/bui_bookmarks.c:97` `static void say(struct marks_panel *p, const char *s)`
- `remember` (function) `gui/bui_bookmarks.c:100` `static void remember(browser_window *w)` -- free(p->hits); free(p->hist); free(p); } w->marks = NULL; bm_free(w->bookmarks); w->bookmarks = NULL; } /*...
- `commit` (function) `gui/bui_bookmarks.c:106` `static void commit(browser_window *w, bm_status st, const char *note)` -- w->bookmarks = NULL; } /* --- changing --- static void say(struct marks_panel *p, const char *s) { snprintf(p->note...
- `forget_edit` (function) `gui/bui_bookmarks.c:121` `static void forget_edit(struct marks_panel *p)`
- `edit` (function) `gui/bui_bookmarks.c:127` `static void edit(browser_window *w, bm_id id)`
- `save_edit` (function) `gui/bui_bookmarks.c:138` `static void save_edit(browser_window *w)`
- `shift` (function) `gui/bui_bookmarks.c:152` `static void shift(browser_window *w, int up)` -- static void save_edit(browser_window *w) { struct marks_panel *p = w->marks; bm_info x; if (bm_get(w->bookmarks...
- `erase` (function) `gui/bui_bookmarks.c:162` `static void erase(browser_window *w, bm_id id)`
- `undo` (function) `gui/bui_bookmarks.c:173` `static void undo(browser_window *w)`
- `import_path` (function) `gui/bui_bookmarks.c:185` `static void import_path(browser_window *w, const char *path)`
- `import_picked` (function) `gui/bui_bookmarks.c:215` `static void import_picked(browser_window *w, const picker_for *who, char **paths, size_t n)`
- `find_source` (function) `gui/bui_bookmarks.c:222` `static void find_source(struct marks_panel *p, const char *home, const char *name, const char *pa...` -- if (m.dups > 0 && k > 0 && (size_t)k < sizeof note) k += snprintf(note + k, sizeof note - (size_t)k, " %zu %s...
- `find_sources` (function) `gui/bui_bookmarks.c:247` `static void find_sources(struct marks_panel *p)` -- The browsers of this computer that keep bookmarks where Freedom can read them.
- `export_html` (function) `gui/bui_bookmarks.c:267` `static void export_html(browser_window *w)`
- `refresh` (function) `gui/bui_bookmarks.c:287` `static void refresh(browser_window *w)`
- `lay` (function) `gui/bui_bookmarks.c:307` `static stp_layout *lay(browser_window *w, cairo_t *cr)`
- `lay_now` (function) `gui/bui_bookmarks.c:324` `static stp_layout *lay_now(browser_window *w)` -- content_geometry(w, &top, &h); refresh(w); bkp_state s = { .t = w->bookmarks, .view = p->view, .folder = p->folder...
- `go` (function) `gui/bui_bookmarks.c:333` `static void go(browser_window *w, const char *url)` -- w->content_total_h = p->layout.total_h; return &p->layout; } /* The layout for an input event: the state may have...
- `forget_visit` (function) `gui/bui_bookmarks.c:339` `static void forget_visit(browser_window *w, int i)`
- `act` (function) `gui/bui_bookmarks.c:347` `static void act(browser_window *w, bkp_act a, int arg)`
- `bookmarks_open` (function) `gui/bui_bookmarks.c:399` `int bookmarks_open(browser_window *w, int history)`
- `bookmarks_paint` (function) `gui/bui_bookmarks.c:413` `void bookmarks_paint(cairo_t *cr, browser_window *w, double top, double h)`
- `bookmarks_press` (function) `gui/bui_bookmarks.c:423` `void bookmarks_press(browser_window *w, double x, double y)`
- `bookmarks_open_background` (function) `gui/bui_bookmarks.c:435` `int bookmarks_open_background(browser_window *w, double x, double y)`
- `bookmarks_hover` (function) `gui/bui_bookmarks.c:451` `int bookmarks_hover(browser_window *w, double x, double y)`
- `bookmarks_field` (function) `gui/bui_bookmarks.c:457` `tf_field *bookmarks_field(browser_window *w)`
- `bookmarks_field_changed` (function) `gui/bui_bookmarks.c:462` `void bookmarks_field_changed(browser_window *w)`
- `bookmarks_focus_search` (function) `gui/bui_bookmarks.c:466` `void bookmarks_focus_search(browser_window *w)`
- `walk_key` (function) `gui/bui_bookmarks.c:474` `static int walk_key(panel_ui *ui, const stp_layout *l, xkb_keysym_t sym)` -- } void bookmarks_field_changed(browser_window *w) { if (w->marks->ui.focus_arg == BKP_F_SEARCH) { w->scroll = 0.0...
- `bookmarks_key` (function) `gui/bui_bookmarks.c:481` `int bookmarks_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
- `star_save` (function) `gui/bui_bookmarks.c:511` `static int star_save(browser_window *w)` -- return 1; } if (enter) { if (p->ui.focus_arg != BKP_F_SEARCH) save_edit(w); return 1; } int did = panel_edit(f, sym...
- `star_shown` (function) `gui/bui_bookmarks.c:519` `int star_shown(const browser_window *w)` -- Open, and still over the page it was opened on: a page that navigated is not the one the user * is looking at the...
- `star_close` (function) `gui/bui_bookmarks.c:526` `void star_close(browser_window *w)`
- `star_open` (function) `gui/bui_bookmarks.c:538` `void star_open(browser_window *w)`
- `star_lay` (function) `gui/bui_bookmarks.c:572` `static stp_layout *star_lay(browser_window *w, cairo_t *cr, stp_rect *box)`
- `bkp_star_build` (function) `gui/bui_bookmarks.c:579` `bkp_star_build(&s, (stp_rect)`
- `star_lay_now` (function) `gui/bui_bookmarks.c:583` `static stp_layout *star_lay_now(browser_window *w, stp_rect *box)`
- `star_act` (function) `gui/bui_bookmarks.c:590` `static void star_act(browser_window *w, bkp_act a, int arg)`
- `star_press` (function) `gui/bui_bookmarks.c:611` `int star_press(browser_window *w, double x, double y)`
- `star_hover` (function) `gui/bui_bookmarks.c:630` `int star_hover(browser_window *w, double x, double y)`
- `star_field` (function) `gui/bui_bookmarks.c:638` `tf_field *star_field(browser_window *w)`
- `star_field_changed` (function) `gui/bui_bookmarks.c:642` `void star_field_changed(browser_window *w)`
- `star_key` (function) `gui/bui_bookmarks.c:644` `int star_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
- `star_paint` (function) `gui/bui_bookmarks.c:660` `void star_paint(cairo_t *cr, browser_window *w)`
- `bui_paint_popup_box` (function) `gui/bui_bookmarks.c:665` `bui_paint_popup_box(cr, &w->theme, (chl_rect)`

## gui/bui_border.c
Depends on: `gui/bui_shared.h`
- `border_default_color` (function) `gui/bui_border.c:9` `int border_default_color(const ui_theme *th)`
- `bevel_shade` (function) `gui/bui_border.c:20` `static int bevel_shade(int col, int dark)` -- The shade of one side of a 3D border, as Gecko paints it: the author's colour and two thirds of it on * the shadowed...
- `set_bevel` (function) `gui/bui_border.c:28` `static void set_bevel(cairo_t *cr, int col, int dark)`
- `side_color` (function) `gui/bui_border.c:31` `static int side_color(int style, int col, int k, const ui_theme *th)` -- The shade of one side of a 3D border, as Gecko paints it: the author's colour and two thirds of it on * the shadowed...
- `paint_box_borders` (function) `gui/bui_border.c:107` `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h,
   ...`
- `cairo_set_dash` (function) `gui/bui_border.c:139` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_border.c:142` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_border.c:188` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_border.c:191` `cairo_set_dash(cr, (double[])`

## gui/bui_boxes.c
Depends on: `gui/bui_shared.h`
- `multicol_fragment` (function) `gui/bui_boxes.c:10` `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);`
- `box_line_visible` (function) `gui/bui_boxes.c:13` `int box_line_visible(int style)`
- `col_spend_free_space` (function) `gui/bui_boxes.c:16` `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)`
- `spend_last_margin` (function) `gui/bui_boxes.c:71` `void spend_last_margin(rc_state *s, double top)` -- The bottom margin of the last child, kept inside by a formatting context, border or padding: room * under it, or...
- `close_top_box` (function) `gui/bui_boxes.c:77` `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
- `two` (function) `gui/bui_boxes.c:91` `* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content...`
- `wins` (function) `gui/bui_boxes.c:125` `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
- `rc_box_context` (function) `gui/bui_boxes.c:261` `void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_l...` -- Content rect (left, width) the current run/box is laid out in: the innermost open * box's, or the page content box...
- `box_margin_top` (function) `gui/bui_boxes.c:288` `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
- `box_margin_bottom` (function) `gui/bui_boxes.c:295` `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
- `open_box_definite_h` (function) `gui/bui_boxes.c:305` `static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob)` -- The content height of an open box when it does not depend on its content (CSS 2.1 10.5): a fixed one -- declared, or...
- `collapse_into_parent` (function) `gui/bui_boxes.c:319` `int collapse_into_parent(rc_layout *L, rc_state *s, double mt)` -- The top margin `mt` of a block meets the box it is the first thing in (CSS 2.1 8.3.1): with no border or padding...
- `children` (function) `gui/bui_boxes.c:341` `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
- `behind` (function) `gui/bui_boxes.c:350` `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...`
- `column` (function) `gui/bui_boxes.c:634` `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
- `box_path_has` (function) `gui/bui_boxes.c:728` `int box_path_has(const rd_doc *doc, int block_id, int want)` -- Reconciles the open-box stack so it equals block b's box path (root..b->block_id), derived from the box-def...
- `columns` (function) `gui/bui_boxes.c:742` `* each card made 1080px columns (huggingface, github). */
int deepest_open_on_path(const rc_state...`
- `float_item_stop` (function) `gui/bui_boxes.c:767` `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)` -- The cut for a NESTED float's column inside a multi-float band: the outermost founder's box (and everything above it)...
- `nested_stop` (function) `gui/bui_boxes.c:794` `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` -- The cut for a nested flow's reconcile: the caller's stop box, or -- when the * enclosing state already holds a...
- `table_box_shrink_width` (function) `gui/bui_boxes.c:805` `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...` -- The used width of an auto-width table whose own box is `box`: its solved columns, the spacing between them and the...
- `run_out_of_flow_below` (function) `gui/bui_boxes.c:856` `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` -- Whether run box `id` sits inside an out-of-flow (absolute/fixed) box below `box_id`: such * content sizes its own...
- `outer_cont_below` (function) `gui/bui_boxes.c:869` `static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id)` -- The outermost block-level flex/grid container run bk belongs to whose box lies strictly inside box_id, or -1: such a...
- `shrink_text_w` (function) `gui/bui_boxes.c:887` `static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
           ...` -- for (int c = bk->cont_id, n = 0; c >= 0 && (size_t)c < nc && n <= PV_CONT_DEPTH; ++n) { const pv_cont_def *cd =...
- `box_shrink_width` (function) `gui/bui_boxes.c:908` `double box_shrink_width(cairo_t *cr, const browser_window *w,
                               cons...`
- `atom_edges` (function) `gui/bui_boxes.c:973` `double atom_edges(const pv_box_def *d, double cb_w)`
- `atom_outer_width` (function) `gui/bui_boxes.c:978` `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
               ...`
- `inside_atom` (function) `gui/bui_boxes.c:994` `static int inside_atom(const rc_state *s)` -- const pv_box_def *d = rd_box_at(doc, (size_t)box_id); double edge = atom_edges(d, cb_w); int border_box =...
- `reconcile_boxes_below` (function) `gui/bui_boxes.c:1000` `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                                ...`
- `picture` (function) `gui/bui_boxes.c:1006` `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...`
- `treatment` (function) `gui/bui_boxes.c:1070` `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...`
- `it` (function) `gui/bui_boxes.c:1164` `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...`
- `reconcile_nested_run` (function) `gui/bui_boxes.c:1200` `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
      ...` -- reconcile_boxes_below for run k of a nested flow ending at `end`: an icon that opens the line * inside an...
- `reconcile_boxes` (function) `gui/bui_boxes.c:1221` `void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_layout ...`

## gui/bui_caption.c
Depends on: `gui/bui_shared.h`
- `caption_note` (function) `gui/bui_caption.c:9` `void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom)`
- `caption_place` (function) `gui/bui_caption.c:20` `void caption_place(rc_layout *L, const rc_open_box *tbl)`

## gui/bui_chrome.c
Depends on: `gui/browser_ui_internal.h`
- `bui_round_rect` (function) `gui/bui_chrome.c:35` `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r)`
- `tab_path` (function) `gui/bui_chrome.c:48` `static void tab_path(cairo_t *cr, chl_rect t, double r)` -- void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r) { if (r > w / 2.0) r = w / 2.0...
- `set_rgba` (function) `gui/bui_chrome.c:57` `static void set_rgba(cairo_t *cr, ui_rgb c, double a)`
- `bui_chrome_font` (function) `gui/bui_chrome.c:61` `void bui_chrome_font(cairo_t *cr, double size)`
- `rcx` (function) `gui/bui_chrome.c:66` `static double rcx(chl_rect r)`
- `rcy` (function) `gui/bui_chrome.c:67` `static double rcy(chl_rect r)`
- `icon_stroke` (function) `gui/bui_chrome.c:69` `static void icon_stroke(cairo_t *cr)`
- `icon_arrow` (function) `gui/bui_chrome.c:76` `static void icon_arrow(cairo_t *cr, double cx, double cy, int dir)`
- `icon_reload` (function) `gui/bui_chrome.c:87` `static void icon_reload(cairo_t *cr, double cx, double cy)` -- cairo_stroke(cr); } static void icon_arrow(cairo_t *cr, double cx, double cy, int dir) { double s = 6.0 *...
- `icon_menu` (function) `gui/bui_chrome.c:99` `static void icon_menu(cairo_t *cr, double cx, double cy)`
- `icon_cross` (function) `gui/bui_chrome.c:107` `static void icon_cross(cairo_t *cr, double cx, double cy, double h)`
- `icon_plus` (function) `gui/bui_chrome.c:115` `static void icon_plus(cairo_t *cr, double cx, double cy, double h)`
- `spinner` (function) `gui/bui_chrome.c:123` `static void spinner(cairo_t *cr, ui_rgb c, double cx, double cy, double phase)`
- `glyph_shield` (function) `gui/bui_chrome.c:137` `static void glyph_shield(cairo_t *cr, double cx, double cy, int check, int fill)`
- `glyph_lock` (function) `gui/bui_chrome.c:161` `static void glyph_lock(cairo_t *cr, double cx, double cy)`
- `glyph_warning` (function) `gui/bui_chrome.c:173` `static void glyph_warning(cairo_t *cr, double cx, double cy)`
- `glyph_overlay` (function) `gui/bui_chrome.c:192` `static void glyph_overlay(cairo_t *cr, double cx, double cy)`
- `glyph_page` (function) `gui/bui_chrome.c:200` `static void glyph_page(cairo_t *cr, double cx, double cy)`
- `glyph_info` (function) `gui/bui_chrome.c:210` `static void glyph_info(cairo_t *cr, double cx, double cy)`
- `paint_identity` (function) `gui/bui_chrome.c:220` `static void paint_identity(cairo_t *cr, const bui_chrome_view *v)`
- `star_path` (function) `gui/bui_chrome.c:269` `static void star_path(cairo_t *cr, double cx, double cy, double ro)` -- break; case CHL_ID_INTERNAL: set_rgb(cr, th->url_text_dim); glyph_shield(cr, cx, cy, 0, 0); break; case...
- `paint_star` (function) `gui/bui_chrome.c:280` `static void paint_star(cairo_t *cr, const bui_chrome_view *v)`
- `paint_offer` (function) `gui/bui_chrome.c:302` `static void paint_offer(cairo_t *cr, const bui_chrome_view *v)` -- } star_path(cr, rcx(r), rcy(r), 7.5); if (v->star == 2) { set_rgb(cr, th->accent); cairo_fill_preserve(cr); } else {...
- `url_text_end` (function) `gui/bui_chrome.c:323` `static double url_text_end(const bui_chrome_view *v)` -- if (v->offer == 1) cairo_set_source_rgba(cr, 0.0, 0.38, 0.88, hot ?
- `utf8_next` (function) `gui/bui_chrome.c:332` `static size_t utf8_next(const char *s, size_t n, size_t i)`
- `text_w` (function) `gui/bui_chrome.c:339` `static double text_w(cairo_t *cr, const char *s, size_t n)`
- `show_n` (function) `gui/bui_chrome.c:349` `static void show_n(cairo_t *cr, const char *s, size_t n)`
- `bui_url_text_x` (function) `gui/bui_chrome.c:357` `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift)`
- `bui_url_index_at` (function) `gui/bui_chrome.c:371` `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x)`
- `paint_url` (function) `gui/bui_chrome.c:408` `static void paint_url(cairo_t *cr, const bui_chrome_view *v)`
- `round_button` (function) `gui/bui_chrome.c:482` `static void round_button(cairo_t *cr, const bui_chrome_view *v, chl_rect r, chl_part part,
      ...`
- `set_argb` (function) `gui/bui_chrome.c:498` `static void set_argb(cairo_t *cr, unsigned c)`
- `paint_badge` (function) `gui/bui_chrome.c:503` `static void paint_badge(cairo_t *cr, chl_rect r, const char *text, unsigned bg, unsigned fg)` -- } set_rgba(cr, v->th->chrome_text, enabled ?
- `paint_icon` (function) `gui/bui_chrome.c:534` `static void paint_icon(cairo_t *cr, chl_rect r, cairo_surface_t *s, double alpha)` -- if (bw > r.w) bw = r.w; double x = r.x + r.w - bw, y = r.y + r.h - BUI_ACT_BADGE; set_argb(cr, bg)...
- `paint_letter` (function) `gui/bui_chrome.c:548` `static void paint_letter(cairo_t *cr, const bui_chrome_view *v, chl_rect r, const char *nm, doubl...` -- static void paint_icon(cairo_t *cr, chl_rect r, cairo_surface_t *s, double alpha) { double w =...
- `paint_action` (function) `gui/bui_chrome.c:565` `static void paint_action(cairo_t *cr, const bui_chrome_view *v, int i)` -- set_rgba(cr, v->th->chrome_text, alpha); cairo_set_line_width(cr, 1.5); cairo_new_sub_path(cr); cairo_arc(cr...
- `paint_toolbar` (function) `gui/bui_chrome.c:581` `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)`
- `tab_title` (function) `gui/bui_chrome.c:601` `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,
                      d...` -- round_button(cr, v, l->back, CHL_PART_BACK, v->can_back); icon_arrow(cr, rcx(l->back), rcy(l->back), 1)...
- `icon_side_chevron` (function) `gui/bui_chrome.c:633` `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)` -- double f0 = x1 - BUI_TAB_FADE; if (f0 < x0) f0 = x0; cairo_pattern_t *fade = cairo_pattern_create_linear(f0, 0.0...
- `paint_tabstrip` (function) `gui/bui_chrome.c:666` `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)`
- `bui_paint_chrome` (function) `gui/bui_chrome.c:760` `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)`
- `paint_find_field` (function) `gui/bui_chrome.c:777` `static void paint_find_field(cairo_t *cr, const bui_find_view *v)`
- `find_button` (function) `gui/bui_chrome.c:826` `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,
    ...`
- `icon_chevron` (function) `gui/bui_chrome.c:838` `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)` -- } static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part, int enabled) { if...
- `bui_paint_findbar` (function) `gui/bui_chrome.c:846` `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)`
- `mix_rgb` (function) `gui/bui_chrome.c:899` `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)` -- set_rgb(cr, v->total == 0 ? v->th->id_bad : v->th->chrome_text); cairo_move_to(cr, f->count.x, rcy(f->count) +...
- `tone_rgb` (function) `gui/bui_chrome.c:907` `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)`
- `text_in` (function) `gui/bui_chrome.c:918` `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top,
...` -- return c; } static ui_rgb tone_rgb(const ui_theme *th, sp_tone t) { switch (t) { case SP_TONE_GOOD: return...
- `bui_paint_popup_box` (function) `gui/bui_chrome.c:930` `void bui_paint_popup_box(cairo_t *cr, const ui_theme *th, chl_rect b)` -- /* Shows s clipped to [x, x + w). static void text_in(cairo_t *cr, const char *s, double x, double baseline, double...
- `bui_paint_site_panel` (function) `gui/bui_chrome.c:948` `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,
 ...`
- `paint_speaker` (function) `gui/bui_chrome.c:1023` `static void paint_speaker(cairo_t *cr, const vcl_rect *r, double volume)` -- if (hot) cairo_set_source_rgb(cr, 1.0, 1.0, 1.0); else     set_rgb(cr, th->menu_text); text_in(cr, lab, a.x + (a.w...
- `paint_corners` (function) `gui/bui_chrome.c:1050` `static void paint_corners(cairo_t *cr, const vcl_rect *r, int inwards)` -- cairo_line_to(cr, cx + s * 1.3, cy + s * 0.45); cairo_move_to(cr, cx + s * 1.3, cy - s * 0.45); cairo_line_to(cr, cx...
- `bui_paint_video_bar` (function) `gui/bui_chrome.c:1063` `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total, do...`
- `bui_link_status_flips` (function) `gui/bui_chrome.c:1135` `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)`
- `bui_paint_link_status` (function) `gui/bui_chrome.c:1139` `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,
 ...`

## gui/bui_clamp.c
Depends on: `gui/bui_shared.h`
- `stack` (function) `gui/bui_clamp.c:6` `* box stack (close_top_box) and a flex/grid item (layout_container) -- come through here. */

#in...`
- `clamp_lines` (function) `gui/bui_clamp.c:55` `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right)`
- `drop_rows_past` (function) `gui/bui_clamp.c:80` `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom)` -- Drops the rows from row0 and the boxes from box0 that start at or past `bottom`: the scrolled-out part of a...

## gui/bui_container.c
Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`
- `TABLE` (function) `gui/bui_container.c:13` `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...`
- `block_is_oof` (function) `gui/bui_container.c:25` `static int block_is_oof(const rd_doc *doc, const rd_block *bk)` -- True iff the block lives inside an out-of-flow (absolute/fixed) subtree: Stage 2 positions it separately, so the...
- `item_vmargins` (function) `gui/bui_container.c:109` `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,
          ...` -- A flex/grid item's vertical margins: its root box's own (author, else the UA sheet's for its element).
- `container_inner_h` (function) `gui/bui_container.c:132` `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)` -- A flex/grid container's definite inner (content-box) height: a declared height, or a min-height floor, of its OWN box.
- `container_fixed_h` (function) `gui/bui_container.c:155` `static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w, doub...` -- The content height the container's own box holds its content to: the declared one, or the * max-height that content...
- `grow_item_sizes` (function) `gui/bui_container.c:168` `static void grow_item_sizes(rc_grow_item *gi, const pv_box_def *d, double edge, double H, int basis)` -- max-height that content passes; 0 = none. static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv...
- `box_inner_h` (function) `gui/bui_container.c:183` `static double box_inner_h(const pv_box_def *cbd, double content_w)` -- int bb = d != NULL && d->box_sizing == CSS_BOXS_BORDER; gi->edge = edge; gi->basis = gi->min = -1.0; if (basis >= 0)...
- `cont_next_item` (function) `gui/bui_container.c:216` `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)` -- The next item of container cid at or after *k in [*k, end): returns 1 with [*k, *e) its runs, 0 when none is left.
- `table_item_slot` (function) `gui/bui_container.c:233` `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` -- The row/column/colspan page_view stamped on the cell that starts at run k (-1 = not * stamped).
- `cell_declared` (function) `gui/bui_container.c:247` `static int cell_declared(const rd_doc *doc, const item_sides *sd, tl_cell *cell)` -- The declared width of a cell's box in solver terms: px of its margin box, or per-mille of the * table.
- `table_solve_fixed` (function) `gui/bui_container.c:263` `static double table_solve_fixed(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...` -- cell->decl_w = -1.0; if (bd == NULL) return 0; /* A px width only: a percentage of a width still being solved is...
- `table_solve` (function) `gui/bui_container.c:294` `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...` -- Measures every cell of table cid (runs [b0, b1)) and solves its columns (spec/ table_layout.md).
- `row` (function) `gui/bui_container.c:392` `* the row (CSS 2.1 17.5.3), only the content moved by dy. boxes are the ones opened in the item. ...`
- `grid_item_sizes` (function) `gui/bui_container.c:424` `static void grid_item_sizes(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_do...` -- Lays out a table: solves its columns ONCE over every cell, then hands its rows to the grid engine in chunks that fit...
- `table_tracks` (function) `gui/bui_container.c:441` `static double table_tracks(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L...` -- The integer tracks of table ctx->cid laid out in content_w px (table_w >= 0: the author sized it), into ctx->track...
- `table_grown_w` (function) `gui/bui_container.c:489` `double table_grown_w(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, cons...`
- `layout_table` (function) `gui/bui_container.c:517` `static void layout_table(cairo_t *cr, const browser_window *w, rc_layout *L,
                    ...`
- `layout_container` (function) `gui/bui_container.c:599` `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                       ...`
- `axis` (function) `gui/bui_container.c:755` `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...`
- `struct` (function) `gui/bui_container.c:975` `* struct (0 = auto);`
- `descriptor` (function) `gui/bui_container.c:984` `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);`
- `builds` (function) `gui/bui_container.c:1201` `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);`
- `flow` (function) `gui/bui_container.c:1318` `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...`
- `own` (function) `gui/bui_container.c:1361` `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...`
- `box` (function) `gui/bui_container.c:1440` `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...`
- `items` (function) `gui/bui_container.c:1484` `* items (Flexbox 4.2);`
- `container_inner_h` (function) `gui/bui_container.c:1664` `container_inner_h(doc, ncd, content_w) <= 0.0)`
- `grow_record` (function) `gui/bui_container.c:1775` `grow_record(L, &(rc_grow_cont)`

## gui/bui_control.c
Depends on: `gui/bui_shared.h`
- `input_box_width` (function) `gui/bui_control.c:11` `double input_box_width(double content_w)` -- bui_control -- native form controls: their font, sizes and painting.
- `input_field_width` (function) `gui/bui_control.c:32` `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b,
               ...` -- The painted width of a text-like control row (draw_input_row): the hit-test reads * the same number, or a styled...
- `field_chars_width` (function) `gui/bui_control.c:42` `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b)` -- The content width of a text field: its characters (20 unless size/cols says otherwise) at the * font's average...
- `field_text_height` (function) `gui/bui_control.c:57` `double field_text_height(const rd_block *b, double line_h)` -- double cols = (b->ctl_cols > 0) ?
- `control_pad` (function) `gui/bui_control.c:63` `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)` -- double avg = (b->font_family == CSS_FF_SERIF) ?
- `select_box_width` (function) `gui/bui_control.c:70` `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)` -- /* The height of a field's text: one line, or the rows of a textarea. line_h is its font's. double...
- `control_font` (function) `gui/bui_control.c:87` `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)` -- Selects the font a native control's text is drawn in: the UA control font unless the author's cascade reached the...
- `button_label` (function) `gui/bui_control.c:98` `static const char *button_label(const rd_block *b)` -- A button's label is what page_view resolved from the markup (HTML 4.10.5.1.18-21), never * an engine string: an...
- `button_box_width` (function) `gui/bui_control.c:103` `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                     ...` -- A button's label is what page_view resolved from the markup (HTML 4.10.5.1.18-21), never * an engine string: an...
- `control_atom_box` (function) `gui/bui_control.c:114` `int control_atom_box(const rd_doc *doc, const rd_block *b)` -- The box of an author-styled control: an inline-block atom of its line, like the native one * (HTML Rendering 15.5)...
- `control_content_width` (function) `gui/bui_control.c:124` `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avai...` -- The max-content width of a control's content: what a line, a shrink-to-fit box and a flex * item reserve for it.
- `control_atom_width` (function) `gui/bui_control.c:150` `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,
              ...` -- return UI_COLOR_H; case PV_IN_FILE: return files_width(cr, th, b, avail_w); case PV_IN_TEXT: case PV_IN_PASSWORD...
- `paint_tick` (function) `gui/bui_control.c:162` `static void paint_tick(cairo_t *cr, const ui_theme *th, int dark, int radio, int checked, int foc...` -- A checkbox or radio of UI_TICK_SIZE at (x, y), the native theme of Firefox: a white face with a * one-pixel border...
- `paint_button_face` (function) `gui/bui_control.c:201` `void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,
                ...` -- Firefox's UA face for a non-native button -- the same values PV_UA_CSS gives <button> -- * unless the user forced...
- `set_rgb` (function) `gui/bui_control.c:246` `else set_rgb(cr, (ui_rgb)`
- `set_rgb` (function) `gui/bui_control.c:306` `else set_rgb(cr, (ui_rgb)`
- `field_paint` (function) `gui/bui_control.c:544` `field_paint(cr, w, b, focused, author_face,
                (field_box)`


Next: [API_p3.md](API_p3.md)
