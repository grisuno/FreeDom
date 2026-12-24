# API (page 2 of 28)
Previous: [API.md](API.md)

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
- `set_cursor` (function) `gui/browser_ui.c:130` `static void set_cursor(browser_window *w, int cur_kind)` -- Applies the appropriate Wayland cursor for the given CSS cursor value. * A no-op when no themed cursor is available...
- `element` (function) `gui/browser_ui.c:163` `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand
 * even without...`
- `cursor_step` (function) `gui/browser_ui.c:177` `static int cursor_step(browser_window *w)` -- The arrow carries a clock while the page loads and drops it when it is done; a cursor of several * frames turns.
- `update_hover` (function) `gui/browser_ui.c:187` `void update_hover(browser_window *w)` -- The arrow carries a clock while the page loads and drops it when it is done; a cursor of several * frames turns.
- `update_hover_inner` (function) `gui/browser_ui.c:193` `static void update_hover_inner(browser_window *w)`
- `ptr_enter` (function) `gui/browser_ui.c:250` `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
- `ptr_leave` (function) `gui/browser_ui.c:269` `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
- `ptr_motion` (function) `gui/browser_ui.c:287` `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
- `stop_loading` (function) `gui/browser_ui.c:323` `int stop_loading(browser_window *w)` -- Stop (spec/browser.md 3c): the in-flight navigation is superseded -- its transfer aborts at the next libcurl poll...
- `load_current` (function) `gui/browser_ui.c:335` `void load_current(browser_window *w)`
- `go_omnibox` (function) `gui/browser_ui.c:348` `void go_omnibox(browser_window *w)` -- Commits the URL bar like a real omnibox: an existing local file is opened as before; otherwise url_omnibox_engine...
- `ptr_button` (function) `gui/browser_ui.c:400` `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...`
- `scroll_line_px` (function) `gui/browser_ui.c:726` `double scroll_line_px(const browser_window *w)` -- /* A link or a button is pressed, not selected. if (proxy == NULL && link_at_point(w, w->ptr_x, w->ptr_y) == NULL)...
- `scroll_max` (function) `gui/browser_ui.c:731` `double scroll_max(const browser_window *w)` -- else textsel_clear(w); dispatch_click(w, w->ptr_x, w->ptr_y, (proxy != NULL) ?
- `smooth_scroll_step` (function) `gui/browser_ui.c:747` `static int smooth_scroll_step(browser_window *w)` -- Cancel by observation (spec/smooth_scroll.md): a scroll offset the animation did not write means another path moved...
- `scroll_goal` (function) `gui/browser_ui.c:758` `double scroll_goal(browser_window *w)` -- Where the page is heading: a running animation's target, else where it is.
- `scroll_animate_to_ms` (function) `gui/browser_ui.c:765` `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` -- Scrolls the page to target (clamped to the document) over dur_ms, animated unless * disabled.
- `scroll_animate_to` (function) `gui/browser_ui.c:783` `void scroll_animate_to(browser_window *w, double target)`
- `ptr_axis` (function) `gui/browser_ui.c:787` `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
- `ptr_frame` (function) `gui/browser_ui.c:828` `static void ptr_frame(void *d, struct wl_pointer *p)`
- `ptr_axis_source` (function) `gui/browser_ui.c:834` `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` -- dom_node_id nid = node_at_point(w, w->ptr_x, w->ptr_y); if (nid != DOM_NODE_NONE) { dispatch_mouse_event(w, nid...
- `ptr_axis_stop` (function) `gui/browser_ui.c:839` `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)`
- `ptr_axis_discrete` (function) `gui/browser_ui.c:843` `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)`
- `seat_caps` (function) `gui/browser_ui.c:861` `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
- `seat_name` (function) `gui/browser_ui.c:872` `static void seat_name(void *d, struct wl_seat *s, const char *name)`
- `registry_global` (function) `gui/browser_ui.c:879` `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
- `registry_remove` (function) `gui/browser_ui.c:901` `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
- `eval_dump_console` (function) `gui/browser_ui.c:911` `static void eval_dump_console(FILE *fp, const char *who, const fb_buffer *fc)`
- `gui_is_idle` (function) `gui/browser_ui.c:922` `static int gui_is_idle(const browser_window *w)` -- The page has nothing left to do: loaded, no background job, no JS tick due, no deferred repaint.
- `gui_timing_step` (function) `gui/browser_ui.c:928` `static int gui_timing_step(browser_window *w, uint64_t now)`
- `gui_eval_step` (function) `gui/browser_ui.c:963` `static int gui_eval_step(browser_window *w, uint64_t now)`
- `http_cache_enable` (function) `gui/browser_ui.c:1002` `void http_cache_enable(browser_window *w, int on)` -- The sealed HTTP cache on or off (the setting, and the start).
- `startup_abort_release` (function) `gui/browser_ui.c:1022` `static void startup_abort_release(browser_window *w)` -- Release what ui_run_browser opened before the window exists (profile, sealed cache, prefs) so a * failed start -- no...
- `absolute_start` (function) `gui/browser_ui.c:1039` `static const char *absolute_start(const char *start, char *abs, size_t cap)` -- A relative local path on the command line becomes its canonical absolute path, as in Firefox: the URL bar, the link...
- `ui_run_browser` (function) `gui/browser_ui.c:1045` `ui_status ui_run_browser(const char *start_url_arg)`
- `saving` (function) `gui/browser_ui.c:1071` `* disables saving (never clobber);`
- `redraws` (function) `gui/browser_ui.c:1166` `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...`
- `moves` (function) `gui/browser_ui.c:1179` `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...`
- `flow` (function) `gui/browser_ui.c:1557` `* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player...`
- `cost` (function) `gui/browser_ui.c:1579` `* measured cost (floor 33 ms = the existing ~30 fps ceiling):
             * cheap pages paint at...`

## gui/browser_ui_internal.h
Depends on: `include/app_menu.h`, `include/chrome_layout.h`, `include/freedom_config.h`, `include/link_preview.h`, `include/video_controls.h`
Imported by: `gui/bui_chrome.c`, `gui/bui_mask_img.c`, `gui/bui_menu.c`, `gui/bui_theme.c`, `gui/bui_window.h`
- `set_rgb` (function) `gui/browser_ui_internal.h:121` `void set_rgb(cairo_t *cr, ui_rgb c);` -- /* Selectable palettes for the options menu. typedef enum ui_theme_mode { UI_THEME_LIGHT = 0, UI_THEME_DARK...
- `bui_paint_findbar` (function) `gui/browser_ui_internal.h:174` `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);`
- `bui_chrome_font` (function) `gui/browser_ui_internal.h:176` `void bui_chrome_font(cairo_t *cr, double size);`
- `bui_paint_chrome` (function) `gui/browser_ui_internal.h:178` `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);` -- const char        *text;        /* query size_t             len, cursor; int                focused; int...
- `bui_url_text_x` (function) `gui/browser_ui_internal.h:181` `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_url_index_at` (function) `gui/browser_ui_internal.h:183` `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_round_rect` (function) `gui/browser_ui_internal.h:185` `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_paint_video_bar` (function) `gui/browser_ui_internal.h:190` `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total);` -- The browser's player bar over a playing video (spec/video_controls.md), drawn in the * geometry g the pointer...
- `bui_paint_popup_box` (function) `gui/browser_ui_internal.h:194` `void bui_paint_popup_box(cairo_t *cr, const ui_theme *th, chl_rect b);` -- The browser's player bar over a playing video (spec/video_controls.md), drawn in the * geometry g the pointer...
- `bui_paint_site_panel` (function) `gui/browser_ui_internal.h:196` `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);` -- The browser's player bar over a playing video (spec/video_controls.md), drawn in the * geometry g the pointer...
- `bui_paint_link_status` (function) `gui/browser_ui_internal.h:203` `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...` -- The status strip for the link under the pointer (spec/link_preview.md): bottom-left of the content area [left...
- `bui_link_status_flips` (function) `gui/browser_ui_internal.h:208` `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);` -- Whether the pointer sits over the strip's left placement `zone` (left, top, right) that the * last paint reported...
- `bui_paint_menu` (function) `gui/browser_ui_internal.h:223` `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);`
- `area` (function) `gui/browser_ui_internal.h:228` `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...`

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
Depends on: `gui/bui_shared.h`, `include/addon_api.h`, `include/ext_prompt.h`, `include/web_store.h`, `include/zip_read.h`
- `ext_cmp` (function) `gui/bui_addons.c:44` `static int ext_cmp(const void *a, const void *b)`
- `entry_stem` (function) `gui/bui_addons.c:49` `static void entry_stem(const ext_entry *e, char *out, size_t cap)` -- char      sha256[AAP_HASH_HEX + 1]; char      store[CWS_ID_LEN + 1]; /* the extension of the store page it was asked...
- `addons_list` (function) `gui/bui_addons.c:56` `size_t addons_list(browser_window *w, ext_entry *out, size_t cap)`
- `entry_path` (function) `gui/bui_addons.c:87` `static int entry_path(const ext_entry *e, char *out, size_t cap)`
- `package_refused` (function) `gui/bui_addons.c:94` `static const char *package_refused(const uint8_t *b, size_t n, const char *want, xi_info *in)` -- The one check every package passes: readable, and a CRX3 signed by the key its id names -- its id is * then that...
- `entry_info` (function) `gui/bui_addons.c:111` `static int entry_info(const ext_entry *e, xi_info *in)` -- if (st != XI_OK) return xi_status_text(st); switch (cws_crx_verify(b, n, id)) { case CWS_ERR_SIGNATURE: return "The...
- `find_id` (function) `gui/bui_addons.c:125` `static int find_id(browser_window *w, const char *id, ext_entry *out, xi_info *in)` -- static int entry_info(const ext_entry *e, xi_info *in) { char path[PATH_MAX + 300]; size_t n = 0; struct stat st; if...
- `tab_live` (function) `gui/bui_addons.c:143` `static const page_live *tab_live(const browser_window *w, int i, const char **top)`
- `tell` (function) `gui/bui_addons.c:149` `static void tell(browser_window *w, uint32_t uid, int req, const char *msg)`
- `tell_asker` (function) `gui/bui_addons.c:154` `static void tell_asker(browser_window *w, const char *msg)` -- /* --- telling addons.mozilla.org --- static const page_live *tab_live(const browser_window *w, int i, const char...
- `tell_changed` (function) `gui/bui_addons.c:163` `static void tell_changed(browser_window *w, const char *what, const char *id)`
- `addons_enable` (function) `gui/bui_addons.c:176` `int addons_enable(browser_window *w, const ext_entry *e, int on)`
- `addons_remove` (function) `gui/bui_addons.c:189` `addons_removed addons_remove(browser_window *w, const ext_entry *e)`
- `install_dir` (function) `gui/bui_addons.c:204` `static int install_dir(char *out, size_t cap)` -- The directory installs go to: the first configuration directory (FREEDOM_HOSTS_DIR, else * ~/.config/freedom) +...
- `write_package` (function) `gui/bui_addons.c:216` `static int write_package(const struct addons_ui *u)` -- Writes the package beside its final name (0600, exclusive) and renames it in; one of the same file * name is the...
- `ui` (function) `gui/bui_addons.c:240` `static struct addons_ui *ui(browser_window *w)`
- `drop` (function) `gui/bui_addons.c:245` `static void drop(browser_window *w)`
- `addons_free` (function) `gui/bui_addons.c:255` `void addons_free(browser_window *w)`
- `show` (function) `gui/bui_addons.c:261` `static void show(browser_window *w, xpr_stage s)`
- `fail` (function) `gui/bui_addons.c:268` `static void fail(browser_window *w, const char *code, const char *why)`
- `host_of` (function) `gui/bui_addons.c:276` `static void host_of(const char *url, char *out, size_t cap)`
- `ask` (function) `gui/bui_addons.c:281` `static void ask(browser_window *w, const char *url, char *bytes, size_t len, const xi_info *in)` -- static void fail(browser_window *w, const char *code, const char *why) { char m[64]; snprintf(m, sizeof m...
- `addons_offer` (function) `gui/bui_addons.c:294` `int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why)`
- `addons_offer_file` (function) `gui/bui_addons.c:305` `int addons_offer_file(browser_window *w, const char *path, const char **why)`
- `install` (function) `gui/bui_addons.c:317` `static void install(browser_window *w)`
- `panel_now` (function) `gui/bui_addons.c:336` `static int panel_now(browser_window *w, cairo_t *cr, xpr_panel *p)`
- `panel_event` (function) `gui/bui_addons.c:346` `static int panel_event(browser_window *w, xpr_panel *p)`
- `act` (function) `gui/bui_addons.c:354` `static void act(browser_window *w, xpr_act a)`
- `addons_press` (function) `gui/bui_addons.c:364` `int addons_press(browser_window *w, double x, double y)`
- `addons_hover` (function) `gui/bui_addons.c:376` `int addons_hover(browser_window *w, double x, double y)`
- `addons_escape` (function) `gui/bui_addons.c:384` `int addons_escape(browser_window *w)`
- `digest_is` (function) `gui/bui_addons.c:392` `static int digest_is(const uint8_t *b, size_t n, const char *want)`
- `addons_deliver` (function) `gui/bui_addons.c:402` `int addons_deliver(browser_window *w, fetch_job *j)`
- `answer_get` (function) `gui/bui_addons.c:426` `static void answer_get(browser_window *w, uint32_t uid, int req, const char *id)`
- `start_install` (function) `gui/bui_addons.c:434` `static void start_install(browser_window *w, uint32_t uid, uint64_t doc, int req, const aap_req *q)`
- `addons_store_state` (function) `gui/bui_addons.c:449` `int addons_store_state(const browser_window *w)`
- `addons_store_click` (function) `gui/bui_addons.c:455` `void addons_store_click(browser_window *w)`
- `addons_from_page` (function) `gui/bui_addons.c:476` `void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)`
- `addons_step` (function) `gui/bui_addons.c:508` `int addons_step(browser_window *w, uint64_t now)`
- `use_font` (function) `gui/bui_addons.c:526` `static void use_font(cairo_t *cr, xpr_font f)`
- `measure` (function) `gui/bui_addons.c:531` `static double measure(void *ctx, const char *s, size_t n, xpr_font f)`
- `paint_button` (function) `gui/bui_addons.c:542` `static void paint_button(cairo_t *cr, const ui_theme *th, const xpr_button *b, int hot, int armed)`
- `addons_paint` (function) `gui/bui_addons.c:559` `void addons_paint(cairo_t *cr, browser_window *w)`
- `addons_arm_wait` (function) `gui/bui_addons.c:595` `int addons_arm_wait(const browser_window *w, uint64_t now)` -- double at = p.frac >= 0.0 ?

## gui/bui_bfc.c
Depends on: `gui/bui_shared.h`
- `reroot_run` (function) `gui/bui_bfc.c:13` `static void reroot_run(rd_block *b, int key, int fbx)` -- One run of the view: the founder's float is gone (it is the root), and a run whose founder sits * inside another...
- `name_outer_founders` (function) `gui/bui_bfc.c:31` `static void name_outer_founders(const rd_doc *vd, rd_block *blk, size_t n, int *run_of_box)` -- Names every nested run's outermost founder inside the view, from the box tree: the wire carries * only the innermost...
- `drop_founder_clear` (function) `gui/bui_bfc.c:57` `static void drop_founder_clear(rd_block *blk, size_t n)` -- page_view stamps an element's `clear` on every run below it: one that all the founder's own runs * share is the...
- `settle_atom_runs` (function) `gui/bui_bfc.c:71` `static void settle_atom_runs(const rd_doc *vd, rd_block *blk, size_t n, int atom, int valign)` -- vertical-align places the atom on ITS line, not its text inside it: page_view stamps it on the atom's own runs...
- `original_run` (function) `gui/bui_bfc.c:86` `static const rd_block *original_run(const rd_block *p, const rd_block *copy, size_t n,
          ...`
- `absorb` (function) `gui/bui_bfc.c:92` `static void absorb(rc_layout *L, rc_layout *Ls, double view_w, double dy, const rd_block *copy,
 ...` -- id = d->parent_id; } if (id != atom) continue; blk[k].box_mt = blk[k].box_mb = 0; blk[k].box_mt_pct =...
- `adopt_text_bufs` (function) `gui/bui_bfc.c:128` `static int adopt_text_bufs(rc_layout *L, rc_layout *Ls)` -- Takes over the text buffers the fragments of Ls point into.
- `blank_gap_run` (function) `gui/bui_bfc.c:143` `int blank_gap_run(const rd_block *b)`
- `float_gap_end` (function) `gui/bui_bfc.c:152` `size_t float_gap_end(const rd_doc *doc, size_t k)`
- `float_founder_box` (function) `gui/bui_bfc.c:164` `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key)`
- `layout_bfc` (function) `gui/bui_bfc.c:181` `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,
        ...`
- `lift_line` (function) `gui/bui_bfc.c:227` `static rc_frag *lift_line(rc_layout *L, const rc_state *s, size_t *held)` -- The fragments of a line are contiguous: what is laid out while one is open goes before them. * Takes the open line's...
- `lower_line` (function) `gui/bui_bfc.c:236` `static void lower_line(rc_layout *L, rc_state *s, rc_frag *line, size_t held)`
- `float_beside_line` (function) `gui/bui_bfc.c:250` `int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
- `float_place_whole` (function) `gui/bui_bfc.c:306` `size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
       ...`
- `unopened_atom` (function) `gui/bui_bfc.c:397` `static int unopened_atom(const rc_state *s, const rd_doc *doc, const rd_block *b)` -- for (size_t r = row0; r < L->nrow; ++r) L->rows[r].x_off += x; for (size_t r = box0; r < L->nbox; ++r) L->boxes[r].x...
- `last_baseline` (function) `gui/bui_bfc.c:426` `static double last_baseline(const rc_layout *L, size_t r0, size_t r1)` -- static size_t atom_runs_end(const rd_doc *doc, size_t i, int atom, int *breaks) { const rd_block *b = rd_at(doc, i)...
- `flow_line_atom` (function) `gui/bui_bfc.c:434` `size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
          ...`
- `place_line_atom` (function) `gui/bui_bfc.c:537` `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row)`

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
- `close_top_box` (function) `gui/bui_boxes.c:69` `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)`
- `two` (function) `gui/bui_boxes.c:83` `* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content...`
- `wins` (function) `gui/bui_boxes.c:118` `* content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 &...`
- `rc_box_context` (function) `gui/bui_boxes.c:250` `void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_l...` -- Content rect (left, width) the current run/box is laid out in: the innermost open * box's, or the page content box...
- `box_margin_top` (function) `gui/bui_boxes.c:277` `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)`
- `box_margin_bottom` (function) `gui/bui_boxes.c:284` `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)`
- `open_box_definite_h` (function) `gui/bui_boxes.c:294` `static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob)` -- The content height of an open box when it does not depend on its content (CSS 2.1 10.5): a fixed one -- declared, or...
- `collapse_into_parent` (function) `gui/bui_boxes.c:308` `int collapse_into_parent(rc_layout *L, rc_state *s, double mt)` -- The top margin `mt` of a block meets the box it is the first thing in (CSS 2.1 8.3.1): with no border or padding...
- `children` (function) `gui/bui_boxes.c:330` `* own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At t...`
- `behind` (function) `gui/bui_boxes.c:339` `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...`
- `column` (function) `gui/bui_boxes.c:621` `*
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static do...`
- `box_path_has` (function) `gui/bui_boxes.c:715` `int box_path_has(const rd_doc *doc, int block_id, int want)` -- Reconciles the open-box stack so it equals block b's box path (root..b->block_id), derived from the box-def...
- `columns` (function) `gui/bui_boxes.c:729` `* each card made 1080px columns (huggingface, github). */
int deepest_open_on_path(const rc_state...`
- `float_item_stop` (function) `gui/bui_boxes.c:754` `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)` -- The cut for a NESTED float's column inside a multi-float band: the outermost founder's box (and everything above it)...
- `nested_stop` (function) `gui/bui_boxes.c:781` `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` -- The cut for a nested flow's reconcile: the caller's stop box, or -- when the * enclosing state already holds a...
- `table_box_shrink_width` (function) `gui/bui_boxes.c:792` `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
  ...` -- The used width of an auto-width table whose own box is `box`: its solved columns, the spacing between them and the...
- `run_out_of_flow_below` (function) `gui/bui_boxes.c:843` `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` -- Whether run box `id` sits inside an out-of-flow (absolute/fixed) box below `box_id`: such * content sizes its own...
- `outer_cont_below` (function) `gui/bui_boxes.c:856` `static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id)` -- The outermost block-level flex/grid container run bk belongs to whose box lies strictly inside box_id, or -1: such a...
- `shrink_text_w` (function) `gui/bui_boxes.c:874` `static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
           ...` -- for (int c = bk->cont_id, n = 0; c >= 0 && (size_t)c < nc && n <= PV_CONT_DEPTH; ++n) { const pv_cont_def *cd =...
- `box_shrink_width` (function) `gui/bui_boxes.c:895` `double box_shrink_width(cairo_t *cr, const browser_window *w,
                               cons...`
- `atom_edges` (function) `gui/bui_boxes.c:960` `double atom_edges(const pv_box_def *d, double cb_w)`
- `atom_outer_width` (function) `gui/bui_boxes.c:965` `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
               ...`
- `inside_atom` (function) `gui/bui_boxes.c:981` `static int inside_atom(const rc_state *s)` -- const pv_box_def *d = rd_box_at(doc, (size_t)box_id); double edge = atom_edges(d, cb_w); int border_box =...
- `reconcile_boxes_below` (function) `gui/bui_boxes.c:987` `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                                ...`
- `picture` (function) `gui/bui_boxes.c:993` `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...`
- `treatment` (function) `gui/bui_boxes.c:1057` `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...`
- `it` (function) `gui/bui_boxes.c:1151` `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...`
- `reconcile_nested_run` (function) `gui/bui_boxes.c:1187` `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
      ...` -- reconcile_boxes_below for run k of a nested flow ending at `end`: an icon that opens the line * inside an...
- `reconcile_boxes` (function) `gui/bui_boxes.c:1208` `void reconcile_boxes(cairo_t *cr, const browser_window *w,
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
- `bui_paint_video_bar` (function) `gui/bui_chrome.c:1022` `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)`
- `bui_link_status_flips` (function) `gui/bui_chrome.c:1081` `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)`
- `bui_paint_link_status` (function) `gui/bui_chrome.c:1085` `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,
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
- `container_fixed_h` (function) `gui/bui_container.c:139` `static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w, doub...` -- The content height the container's own box holds its content to: the declared one, or the * max-height that content...
- `grow_item_sizes` (function) `gui/bui_container.c:152` `static void grow_item_sizes(rc_grow_item *gi, const pv_box_def *d, double edge, double H, int basis)` -- max-height that content passes; 0 = none. static double container_fixed_h(const rd_doc *doc, const pv_cont_def *cdv...
- `box_inner_h` (function) `gui/bui_container.c:167` `static double box_inner_h(const pv_box_def *cbd, double content_w)` -- int bb = d != NULL && d->box_sizing == CSS_BOXS_BORDER; gi->edge = edge; gi->basis = gi->min = -1.0; if (basis >= 0)...
- `cont_next_item` (function) `gui/bui_container.c:200` `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)` -- The next item of container cid at or after *k in [*k, end): returns 1 with [*k, *e) its runs, 0 when none is left.
- `table_item_slot` (function) `gui/bui_container.c:217` `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` -- The row/column/colspan page_view stamped on the cell that starts at run k (-1 = not * stamped).
- `cell_declared` (function) `gui/bui_container.c:231` `static int cell_declared(const rd_doc *doc, const item_sides *sd, tl_cell *cell)` -- The declared width of a cell's box in solver terms: px of its margin box, or per-mille of the * table.
- `table_solve_fixed` (function) `gui/bui_container.c:247` `static double table_solve_fixed(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...` -- cell->decl_w = -1.0; if (bd == NULL) return 0; /* A px width only: a percentage of a width still being solved is...
- `table_solve` (function) `gui/bui_container.c:278` `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...` -- Measures every cell of table cid (runs [b0, b1)) and solves its columns (spec/ table_layout.md).
- `row` (function) `gui/bui_container.c:376` `* the row (CSS 2.1 17.5.3), only the content moved by dy. boxes are the ones opened in the item. ...`
- `grid_item_sizes` (function) `gui/bui_container.c:408` `static void grid_item_sizes(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_do...` -- Lays out a table: solves its columns ONCE over every cell, then hands its rows to the grid engine in chunks that fit...
- `table_tracks` (function) `gui/bui_container.c:425` `static double table_tracks(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L...` -- The integer tracks of table ctx->cid laid out in content_w px (table_w >= 0: the author sized it), into ctx->track...
- `table_grown_w` (function) `gui/bui_container.c:473` `double table_grown_w(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, cons...`
- `layout_table` (function) `gui/bui_container.c:501` `static void layout_table(cairo_t *cr, const browser_window *w, rc_layout *L,
                    ...`
- `layout_container` (function) `gui/bui_container.c:583` `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                       ...`
- `axis` (function) `gui/bui_container.c:739` `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...`
- `struct` (function) `gui/bui_container.c:952` `* struct (0 = auto);`
- `descriptor` (function) `gui/bui_container.c:961` `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);`
- `builds` (function) `gui/bui_container.c:1178` `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);`
- `flow` (function) `gui/bui_container.c:1287` `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...`
- `own` (function) `gui/bui_container.c:1330` `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...`
- `box` (function) `gui/bui_container.c:1409` `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...`
- `items` (function) `gui/bui_container.c:1445` `* items (Flexbox 4.2);`
- `container_inner_h` (function) `gui/bui_container.c:1618` `container_inner_h(doc, ncd, content_w) <= 0.0)`
- `grow_record` (function) `gui/bui_container.c:1729` `grow_record(L, &(rc_grow_cont)`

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

## gui/bui_defer.c
Depends on: `gui/bui_shared.h`
- `block_in_table_caption` (function) `gui/bui_defer.c:16` `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` -- True when a block sits inside a `display: table-caption` box.
- `defer_key_block` (function) `gui/bui_defer.c:31` `int defer_key_block(const rd_block *bk)` -- The defer key of one block: its outermost founder id, else its own id (a single-level float is its own column).
- `defer_split` (function) `gui/bui_defer.c:63` `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,
                       ...`
- `beside` (function) `gui/bui_defer.c:172` `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
- `defer_append` (function) `gui/bui_defer.c:218` `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
- `float_founder_edges` (function) `gui/bui_defer.c:282` `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` -- The border+padding a floated founder's box adds around its content: the shrink-to-fit width is the founder's BORDER...
- `float_content_w` (function) `gui/bui_defer.c:303` `double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w)` -- The border-box width a floated element declares, 0 when it declares none: a content-box width leaves * its own...
- `runs_take_room` (function) `gui/bui_defer.c:310` `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)` -- Whether runs [k, e) hold anything that takes room on a line (a clearfix `::before` of * `content:" "` does not).
- `defer_col_shrink_w` (function) `gui/bui_defer.c:324` `double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
             ...` -- Shrink-to-fit width of an outer float that holds floats (a `ul{float:right}` of `li{float:left}` items, `Login <ul...
- `run_width_in_float` (function) `gui/bui_defer.c:371` `int run_width_in_float(const rd_doc *doc, const rd_block *b)` -- Whether the declared width a float's run carries was declared inside the float: the run inherits the nearest one...
- `box_floats` (function) `gui/bui_defer.c:396` `static int box_floats(const rd_doc *doc, int bid)`
- `defer_flush` (function) `gui/bui_defer.c:436` `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                        rc_s...` -- Places every deferred column: each lays its inner bands (reused, not forked) at the column's border width, stacked...
- `width` (function) `gui/bui_defer.c:466` `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...`
- `x` (function) `gui/bui_defer.c:521` `* reported x is already the BORDER x (the §7c.2 rule);`

## gui/bui_docflow.c
Depends on: `gui/bui_shared.h`
- `count` (function) `gui/bui_docflow.c:17` `* the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, s...`
- `approximation` (function) `gui/bui_docflow.c:39` `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_s...`
- `it` (function) `gui/bui_docflow.c:210` `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);`
- `margin` (function) `gui/bui_docflow.c:258` `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...`
- `page` (function) `gui/bui_docflow.c:312` `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flo...`
- `position_doc` (function) `gui/bui_docflow.c:328` `void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                       ...`
- `position_boxes` (function) `gui/bui_docflow.c:346` `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
              ...`
- `one` (function) `gui/bui_docflow.c:441` `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...`
- `defer_root_of` (function) `gui/bui_docflow.c:542` `int defer_root_of(const rc_layout *L, int bid)` -- An in-flow positioned subtree that follows an out-of-flow box in the tree paints * above it (CSS 2.1 App E step 8)...
- `defer_wants` (function) `gui/bui_docflow.c:550` `int defer_wants(const rc_layout *L, int bid, int only_root)` -- Whether an in-flow item owned by box `bid` is painted in the pass that serves `only_root`: -1 is the normal in-flow...
- `blit_image_box` (function) `gui/bui_docflow.c:559` `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                        ...` -- Blits a decoded image into the (x, y, dw, dh) rect with the block's object-fit, scaling filter and clipping.
- `paint_image_row` (function) `gui/bui_docflow.c:658` `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`

## gui/bui_events.c
Depends on: `gui/bui_shared.h`
- `ensure_download_dir` (function) `gui/bui_events.c:24` `static int ensure_download_dir(char *out, size_t outsz)` -- Builds ~/Downloads/freedom into out and creates both levels (best effort; an existing directory is fine).
- `write_file_atomic` (function) `gui/bui_events.c:39` `static int write_file_atomic(const char *path, const void *bytes, size_t len)` -- Writes len bytes to path with 0600 perms via a temp file + atomic rename (the disk_store convention): a crash...
- `save_download` (function) `gui/bui_events.c:61` `static void save_download(browser_window *w, const char *url, const char *bytes,
                ...` -- Saves a fetched resource to ~/Downloads/freedom instead of rendering it.
- `save_current_page` (function) `gui/bui_events.c:94` `void save_current_page(browser_window *w)` -- Ctrl+S: save the current page's cached source to ~/Downloads/freedom.
- `adopt_document` (function) `gui/bui_events.c:110` `static void adopt_document(browser_window *w, fetch_job *j)` -- browser_set_status(&w->bs, "Nothing to save.", now_ms()); redraw(w); return; } const char *url = (w->cur_top !=...
- `show_preview` (function) `gui/bui_events.c:131` `static void show_preview(browser_window *w, fetch_job *j)` -- j->html = NULL; /* ownership moves into the page cache if (html == NULL) { html = strdup(""); len = 0; } /* Image...
- `preview_drop` (function) `gui/bui_events.c:145` `void preview_drop(browser_window *w)`
- `preview_step` (function) `gui/bui_events.c:151` `int preview_step(browser_window *w, uint64_t now)` -- rd_doc *doc = NULL; if (rd_build(j->preview, wc_render_caps(page_wc(w)), w->cur_top, &doc) == RD_OK) set_doc(w...
- `ext_navigation_stopped` (function) `gui/bui_events.c:193` `static void ext_navigation_stopped(browser_window *w, fetch_job *j)` -- An extension's webRequest cancelled the document or sends the tab elsewhere: to an https address, * judged as any...
- `over` (function) `gui/bui_events.c:211` `* extension that took it over (a script manager opening its install page) shows what it did. */ if (j->ext_block !=...`
- `deliver_fetch_result` (function) `gui/bui_events.c:222` `void deliver_fetch_result(browser_window *w, fetch_job *j)`
- `it` (function) `gui/bui_events.c:315` `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);`
- `save_deliver` (function) `gui/bui_events.c:320` `static int save_deliver(browser_window *w, const fetch_job *j)` -- The document is in; its scripts run on another thread and the page on screen stays alive until * the new one can...
- `drain_fetch_results` (function) `gui/bui_events.c:337` `void drain_fetch_results(browser_window *w)` -- Drains every completed fetch the worker threads have posted (the read end is non-blocking; pointer-sized writes are...
- `toggle_choice` (function) `gui/bui_events.c:385` `void toggle_choice(browser_window *w, const rd_block *ctl)`
- `form_fields` (function) `gui/bui_events.c:419` `size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const...` -- pure form module (fail closed to https), and dispatches GET (navigate) or POST. * The caller is responsible for the...
- `submit_form_now` (function) `gui/bui_events.c:456` `void submit_form_now(browser_window *w, const rd_block *rep)`
- `toggle_reader` (function) `gui/bui_events.c:506` `void toggle_reader(browser_window *w)` -- Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author...
- `reopen_closed_tab` (function) `gui/bui_events.c:517` `void reopen_closed_tab(browser_window *w)` -- Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author...
- `open_site_panel` (function) `gui/bui_events.c:524` `void open_site_panel(browser_window *w)` -- ? "Distraction-free mode ON (boilerplate and author styles hidden)." : "Distraction-free mode OFF.", now_ms())...
- `menu_checked_bits` (function) `gui/bui_events.c:532` `static unsigned menu_checked_bits(const browser_window *w)` -- char u[BROWSER_URL_MAX]; if (browser_closed_pop(&w->closed_tabs, u, sizeof u)) tab_new(w, u); else...
- `menu_activate` (function) `gui/bui_events.c:544` `void menu_activate(browser_window *w, int row, am_part part)` -- Runs a row of the application menu (spec/app_menu.md).
- `draw_menu` (function) `gui/bui_events.c:575` `static void draw_menu(cairo_t *cr, browser_window *w)` -- case AM_BOOKMARKS:     open_internal(w, "about:bookmarks"); break; case AM_FIND:          fip_open_bar(w); break...
- `draw_load_bar` (function) `gui/bui_events.c:590` `static void draw_load_bar(cairo_t *cr, browser_window *w)` -- if (!w->menu_open) return; am_layout ml = menu_layout_of(w); bui_menu_view v = { .layout = &ml, .hot_row =...
- `draw_hover_url` (function) `gui/bui_events.c:617` `static double draw_hover_url(cairo_t *cr, browser_window *w)` -- Persistent bottom strip showing where a click on the link under the pointer goes: the destination ln_resolve decides...
- `draw_toast` (function) `gui/bui_events.c:637` `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)` -- Draws the transient status toast (a banner near the bottom of the window), * raised by bottom_offset so it stacks...
- `page_identity` (function) `gui/bui_events.c:663` `static chl_identity page_identity(const browser_window *w)` -- double bh = fe.height + 2.0 * UI_TOAST_PAD; double bw = te.width + 2.0 * UI_TOAST_PAD; double bx = 2.0 * UI_MARGIN...
- `site_panel_now` (function) `gui/bui_events.c:669` `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` -- The site identity panel for the page on screen and where it sits (spec/site_panel.md). * Built from live state every...
- `draw_site_panel` (function) `gui/bui_events.c:689` `static void draw_site_panel(cairo_t *cr, browser_window *w)`
- `site_panel_act` (function) `gui/bui_events.c:697` `void site_panel_act(browser_window *w, sp_action a)` -- && he_make_line(host, line, sizeof line) == HE_OK; if (sp_build(&f, p) != SP_OK) return 0; chl_layout l =...
- `chrome_view_fill` (function) `gui/bui_events.c:704` `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
              ...` -- if (!w->site_panel_open) return; sp_panel p; sp_geom g; if (site_panel_now(w, &p, &g)) bui_paint_site_panel(cr...
- `paint_chrome` (function) `gui/bui_events.c:738` `static void paint_chrome(cairo_t *cr, browser_window *w)`
- `draw_omnibox` (function) `gui/bui_events.c:750` `static void draw_omnibox(cairo_t *cr, browser_window *w)` -- Omnibox autocomplete dropdown: a panel of favorite-host suggestions below the URL bar, drawn as an overlay (on top...
- `draw_findbar` (function) `gui/bui_events.c:785` `static void draw_findbar(cairo_t *cr, browser_window *w)` -- double ry = top + UI_OMNI_ROW_H * (double)i; if (i == w->omni_sel) { set_rgb(cr, th->btn_hover_bg)...
- `paint` (function) `gui/bui_events.c:800` `static void paint(browser_window *w)`
- `redraw` (function) `gui/bui_events.c:916` `void redraw(browser_window *w)`
- `wm_base_ping` (function) `gui/bui_events.c:971` `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
- `xdg_surface_configure` (function) `gui/bui_events.c:977` `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
- `toplevel_configure` (function) `gui/bui_events.c:985` `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
- `resizes` (function) `gui/bui_events.c:993` `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
- `wl_array_for_each` (function) `gui/bui_events.c:1001` `wl_array_for_each(st, states)`
- `toplevel_close` (function) `gui/bui_events.c:1007` `static void toplevel_close(void *data, struct xdg_toplevel *t)`
- `deco_configure` (function) `gui/bui_events.c:1016` `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`


Next: [API_p3.md](API_p3.md)
