# Symbols (page 2 of 21)
Previous: [SYMBOLS.md](SYMBOLS.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `free_live_page` | function | `gui/browser_ui.c:3661` | `static void free_live_page(browser_window *w)` |
| `freebug_complete` | function | `gui/browser_ui.c:21730` | `static void freebug_complete(browser_window *w)` |
| `freebug_copy_console` | function | `gui/browser_ui.c:22536` | `static void freebug_copy_console(browser_window *w)` |
| `freebug_destroy` | function | `gui/browser_ui.c:21561` | `static void freebug_destroy(browser_window *w)` |
| `freebug_ensure_buffer` | function | `gui/browser_ui.c:21101` | `static int freebug_ensure_buffer(freebug_window *fb)` |
| `freebug_eval` | function | `gui/browser_ui.c:21679` | `static void freebug_eval(browser_window *w)` |
| `freebug_handle_key` | function | `gui/browser_ui.c:21760` | `static void freebug_handle_key(browser_window *w, xkb_keysym_t sym,                              ...` |
| `freebug_hide` | function | `gui/browser_ui.c:21483` | `static void freebug_hide(browser_window *w)` |
| `freebug_is_open` | function | `gui/browser_ui.c:21574` | `static int freebug_is_open(const browser_window *w)` |
| `freebug_owns_surface` | function | `gui/browser_ui.c:21570` | `static int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)` |
| `freebug_paint` | function | `gui/browser_ui.c:21258` | `static void freebug_paint(freebug_window *fb)` |
| `freebug_pane_refresh` | function | `gui/browser_ui.c:21617` | `static void freebug_pane_refresh(browser_window *w)` |
| `freebug_panes_invalidate` | function | `gui/browser_ui.c:21672` | `static void freebug_panes_invalidate(browser_window *w)` |
| `freebug_pointer_axis` | function | `gui/browser_ui.c:21864` | `static void freebug_pointer_axis(browser_window *w, wl_fixed_t value)` |
| `freebug_pointer_button` | function | `gui/browser_ui.c:21813` | `static void freebug_pointer_button(browser_window *w, uint32_t serial,                           ...` |
| `freebug_pointer_motion` | function | `gui/browser_ui.c:21842` | `static void freebug_pointer_motion(browser_window *w)` |
| `freebug_redraw` | function | `gui/browser_ui.c:21479` | `static void freebug_redraw(browser_window *w)` |
| `freebug_redraw_fb` | function | `gui/browser_ui.c:21470` | `static void freebug_redraw_fb(freebug_window *fb)` |
| `freebug_repl_worker` | function | `gui/browser_ui.c:21581` | `static tab *freebug_repl_worker(browser_window *w)` |
| `freebug_set_editor` | function | `gui/browser_ui.c:21722` | `static void freebug_set_editor(freebug_window *fb, const char *s)` |
| `freebug_set_tab` | function | `gui/browser_ui.c:21654` | `static void freebug_set_tab(browser_window *w, int which)` |
| `freebug_show` | function | `gui/browser_ui.c:21526` | `static void freebug_show(browser_window *w)` |
| `freebug_toggle` | function | `gui/browser_ui.c:21556` | `static void freebug_toggle(browser_window *w)` |
| `freebug_window` | type_alias | `gui/browser_ui.c:736` | `typedef struct freebug_window freebug_window;` |
| `freebug_window` | struct | `gui/browser_ui.c:21063` | `` |
| `freedom_write_dir` | function | `gui/browser_ui.c:951` | `static int freedom_write_dir(char *out, size_t cap)` |
| `geom_from_layout` | function | `gui/browser_ui.c:16488` | `static void geom_from_layout(const rd_doc *doc, const rc_layout *L, double left,                 ...` |
| `go_omnibox` | function | `gui/browser_ui.c:21973` | `static void go_omnibox(browser_window *w)` |
| `grad_stop` | function | `gui/browser_ui.c:13984` | `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` |
| `gui_async_fetch` | function | `gui/browser_ui.c:1981` | `static int gui_async_fetch(void *vctx, const char *method, const char *url,                      ...` |
| `gui_frame_top_msg` | function | `gui/browser_ui.c:19188` | `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` |
| `gui_frame_uid` | function | `gui/browser_ui.c:19461` | `static uint32_t gui_frame_uid(void *ctx)` |
| `gui_frame_win` | function | `gui/browser_ui.c:19469` | `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` |
| `gui_image_fetch` | function | `gui/browser_ui.c:2029` | `static int gui_image_fetch(void *vctx, const char *method, const char *url,                      ...` |
| `gui_image_fetch_bg` | function | `gui/browser_ui.c:2044` | `static int gui_image_fetch_bg(void *vctx, const char *method, const char *url,                   ...` |
| `gui_is_idle` | function | `gui/browser_ui.c:23583` | `static int gui_is_idle(const browser_window *w)` |
| `gui_load` | struct | `gui/browser_ui.c:2150` | `` |
| `gui_load` | struct | `gui/browser_ui.c:2893` | `` |
| `gui_load_free` | function | `gui/browser_ui.c:2901` | `static void gui_load_free(gui_load *g)` |
| `gui_load_new` | function | `gui/browser_ui.c:2913` | `static gui_load *gui_load_new(browser_window *w, const char *html, size_t len, const char *top)` |
| `gui_navigate` | function | `gui/browser_ui.c:19347` | `static browser_status gui_navigate(browser_window *w, const char *url)` |
| `gui_net_ctx` | struct | `gui/browser_ui.c:1946` | `` |
| `gui_net_ctx_free` | function | `gui/browser_ui.c:1953` | `static void gui_net_ctx_free(void *p)` |
| `gui_net_ctx_new` | function | `gui/browser_ui.c:1960` | `static gui_net_ctx *gui_net_ctx_new(browser_window *w)` |
| `gui_net_ctx_retire` | function | `gui/browser_ui.c:1974` | `static void gui_net_ctx_retire(gui_net_ctx *c)` |
| `gui_port_hook` | function | `gui/browser_ui.c:19490` | `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` |
| `gui_prof_log` | function | `gui/browser_ui.c:17015` | `static void gui_prof_log(const char *what, double ms)` |
| `gui_prof_now_ms` | function | `gui/browser_ui.c:17010` | `static double gui_prof_now_ms(void)` |
| `gui_sub_own` | function | `gui/browser_ui.c:1845` | `static int gui_sub_own(gui_sub_prep *p)` |
| `gui_sub_perform` | function | `gui/browser_ui.c:1899` | `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` |
| `gui_sub_prep` | struct | `gui/browser_ui.c:1836` | `` |
| `gui_sub_prepare` | function | `gui/browser_ui.c:1858` | `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,     ...` |
| `gui_subresource_fetch` | function | `gui/browser_ui.c:1929` | `static int gui_subresource_fetch(void *vctx, const char *method, const char *url,                ...` |
| `gui_timing_step` | function | `gui/browser_ui.c:23594` | `static int gui_timing_step(browser_window *w, uint64_t now)` |
| `gui_viewport_w` | function | `gui/browser_ui.c:2875` | `static int gui_viewport_w(const browser_window *w)` |
| `gui_ws_emit` | function | `gui/browser_ui.c:19157` | `static void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)` |
| `gutter` | function | `gui/browser_ui.c:771` | `* gutter (content_margin) is intentionally left unzoomed, like a browser's text  * zoom. The PDF ...` |
| `h` | type_alias | `gui/browser_ui.c:4200` | `typedef struct rc_box { double x, top, w, h;` |
| `handle_key_press` | function | `gui/browser_ui.c:22992` | `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,              ...` |
| `has_live_popup` | function | `gui/browser_ui.c:19656` | `static int has_live_popup(const browser_window *w, uint32_t uid)` |
| `have` | function | `gui/browser_ui.c:11545` | `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...` |
| `hb_is_allowlisted` | function | `gui/browser_ui.c:2119` | `have_host && hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);` |
| `history_step` | function | `gui/browser_ui.c:19288` | `static void history_step(browser_window *w, int steps)` |
| `hit_cursor` | function | `gui/browser_ui.c:18447` | `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_href` | function | `gui/browser_ui.c:18316` | `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_layout` | function | `gui/browser_ui.c:18229` | `static const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,             ...` |
| `hit_layout_done` | function | `gui/browser_ui.c:18239` | `static void hit_layout_done(rc_layout *own, int owned)` |
| `hit_layout_rows` | function | `gui/browser_ui.c:18256` | `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double px, double py,    ...` |
| `hit_node` | function | `gui/browser_ui.c:18529` | `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_scroll` | function | `gui/browser_ui.c:18245` | `static double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` |
| `hit_text_frags` | function | `gui/browser_ui.c:18295` | `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,     ...` |
| `host_from_url` | function | `gui/browser_ui.c:1261` | `static int host_from_url(const char *url, char *out, size_t outsz)` |
| `hot_actionable` | function | `gui/browser_ui.c:4078` | `static int hot_actionable(const browser_window *w, ui_hot hot)` |
| `html_center_offset` | function | `gui/browser_ui.c:3968` | `static double html_center_offset(const browser_window *w)` |
| `ibx_advance` | function | `gui/browser_ui.c:5319` | `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` |
| `identically` | function | `gui/browser_ui.c:14557` | `* and the PDF exporter so both render identically (same fonts, colours, emphasis, * links and backgrounds). band_w...` |
| `identity_load` | function | `gui/browser_ui.c:3335` | `static void identity_load(browser_window *w)` |
| `image_ask` | function | `gui/browser_ui.c:2516` | `static void image_ask(browser_window *w, const char *href, int *state)` |
| `image_display_size` | function | `gui/browser_ui.c:1469` | `static int image_display_size(const browser_window *w, const rd_block *blk,                      ...` |
| `image_fill` | function | `gui/browser_ui.c:17883` | `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,      ...` |
| `images_land` | function | `gui/browser_ui.c:17923` | `static void images_land(browser_window *w)` |
| `img_css_h` | function | `gui/browser_ui.c:1676` | `static uint32_t img_css_h(const tab_image *img)` |
| `img_css_w` | function | `gui/browser_ui.c:1675` | `static uint32_t img_css_w(const tab_image *img)` |
| `in` | function | `gui/browser_ui.c:18171` | `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);` |
| `init_net_config` | function | `gui/browser_ui.c:1236` | `static void init_net_config(browser_window *w)` |
| `inline` | function | `gui/browser_ui.c:11510` | `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...` |
| `inlines` | function | `gui/browser_ui.c:5724` | `* next run may also be a replaced element without its own break: consecutive  * atomic inlines (`...` |
| `input_at_point` | function | `gui/browser_ui.c:20016` | `static const rd_block *input_at_point(browser_window *w, double px, double py)` |
| `input_box_width` | function | `gui/browser_ui.c:12282` | `static double input_box_width(double content_w)` |
| `input_default` | function | `gui/browser_ui.c:19837` | `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` |
| `input_field_width` | function | `gui/browser_ui.c:12303` | `static double input_field_width(const browser_window *w, const rd_block *b, double content_w)` |
| `input_inline_eligible` | function | `gui/browser_ui.c:5643` | `static int input_inline_eligible(const rd_block *b)` |
| `input_inline_size` | function | `gui/browser_ui.c:5657` | `static int input_inline_size(cairo_t *cr, const ui_theme *th, const rd_block *b,                 ...` |
| `input_is_editable` | function | `gui/browser_ui.c:1320` | `static int input_is_editable(int input_type)` |
| `input_is_interactive` | function | `gui/browser_ui.c:1314` | `static int input_is_interactive(int input_type)` |
| `input_post` | function | `gui/browser_ui.c:19829` | `static void input_post(browser_window *w, iq_item *it)` |
| `input_pump` | function | `gui/browser_ui.c:19819` | `static void input_pump(browser_window *w)` |
| `insert_pasted_text` | function | `gui/browser_ui.c:22604` | `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` |
| `inside` | function | `gui/browser_ui.c:6734` | `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per  * entry, mea...` |
| `is_canvas_href` | function | `gui/browser_ui.c:2472` | `static int is_canvas_href(const char *href)` |
| `is_frame_href` | function | `gui/browser_ui.c:2469` | `static int is_frame_href(const char *href)` |
| `is_http_url` | function | `gui/browser_ui.c:1250` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `gui/browser_ui.c:1246` | `static int is_https_url(const char *s)` |
| `it` | function | `gui/browser_ui.c:2820` | `* never outlive the document that opened it (spec/js_dom.md 7f). */ static void fonts_drop(pgl_fonts *f);` |
| `item_at_level` | function | `gui/browser_ui.c:7257` | `static int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `item_declared_basis` | function | `gui/browser_ui.c:7002` | `static double item_declared_basis(const rd_doc *doc, const item_sides *sd,                       ...` |
| `item_inner_inset` | function | `gui/browser_ui.c:6933` | `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)` |
| `item_inner_inset_ex` | function | `gui/browser_ui.c:6902` | `static double item_inner_inset_ex(const rd_doc *doc, size_t b0, size_t b1, int root,             ...` |
| `item_root_box` | function | `gui/browser_ui.c:6256` | `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` |
| `item_root_box_pass` | function | `gui/browser_ui.c:6182` | `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,                 ...` |
| `item_segments_basis` | function | `gui/browser_ui.c:7027` | `static double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...` |
| `item_sides` | struct | `gui/browser_ui.c:6355` | `` |
| `item_sides_at_level` | function | `gui/browser_ui.c:6468` | `static item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,  ...` |
| `item_sides_at_level_raw` | function | `gui/browser_ui.c:6487` | `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,               ...` |
| `item_vmargins` | function | `gui/browser_ui.c:7456` | `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,           ...` |
| `items` | function | `gui/browser_ui.c:8640` | `* items (Flexbox 4.2);` |
| `itself` | function | `gui/browser_ui.c:6264` | `* STRETCH itself (box_tree fills the line with it). */ static int css_align_to_bt(int align_kw)` |
| `js_same_doc_fragment` | function | `gui/browser_ui.c:2681` | `static const char *js_same_doc_fragment(browser_window *w, const tab_page *p);` |
| `key` | type_alias | `gui/browser_ui.c:10095` | `typedef struct rc_defer_col { int key;` |
| `key` | function | `gui/browser_ui.c:11508` | `* founders splits by key (stories, rail, footer nav each take * their column);` |
| `key_is_repeatable` | function | `gui/browser_ui.c:23408` | `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` |
| `key_repeat_arm` | function | `gui/browser_ui.c:23424` | `static void key_repeat_arm(browser_window *w, uint32_t key)` |
| `key_repeat_fire` | function | `gui/browser_ui.c:23448` | `static void key_repeat_fire(browser_window *w)` |
| `key_repeat_stop` | function | `gui/browser_ui.c:23437` | `static void key_repeat_stop(browser_window *w)` |
| `key_sym_to_js_key` | function | `gui/browser_ui.c:22752` | `static const char *key_sym_to_js_key(xkb_keysym_t sym)` |
| `key_sym_to_keycode` | function | `gui/browser_ui.c:22778` | `static int key_sym_to_keycode(xkb_keysym_t sym)` |
| `key_wait_step` | function | `gui/browser_ui.c:19864` | `static int key_wait_step(browser_window *w, uint64_t now)` |
| `keyboard_enter` | function | `gui/browser_ui.c:22737` | `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,                         ...` |
| `keyboard_key` | function | `gui/browser_ui.c:23462` | `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,                   ...` |
| `keyboard_keymap` | function | `gui/browser_ui.c:22716` | `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,                             uint...` |
| `keyboard_leave` | function | `gui/browser_ui.c:22744` | `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)` |
| `keyboard_modifiers` | function | `gui/browser_ui.c:23502` | `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,                  ...` |
| `keyboard_repeat_info` | function | `gui/browser_ui.c:23511` | `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)` |
| `kind` | type_alias | `gui/browser_ui.c:4176` | `typedef struct rc_row { rc_rowkind kind;` |
| `l` | type_alias | `gui/browser_ui.c:2893` | `typedef struct gui_load { pgl_load l;` |
| `landed` | function | `gui/browser_ui.c:447` | `* yet when the document landed (spec/anchor.md);` |
| `layer` | function | `gui/browser_ui.c:14255` | `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...` |
| `layout` | function | `gui/browser_ui.c:7100` | `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...` |
| `layout_cache_free` | function | `gui/browser_ui.c:17151` | `static void layout_cache_free(browser_window *w)` |
| `layout_container` | function | `gui/browser_ui.c:7784` | `static void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,                 ...` |
| `layout_diff` | function | `gui/browser_ui.c:17070` | `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` |
| `layout_doc` | function | `gui/browser_ui.c:11264` | `static void layout_doc(cairo_t *cr, const browser_window *w, double content_w,                   ...` |
| `layout_float_band` | function | `gui/browser_ui.c:10763` | `static void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,                ...` |
| `layout_for_frame` | function | `gui/browser_ui.c:17110` | `static rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,             ...` |
| `layout_key_build` | function | `gui/browser_ui.c:17026` | `static void layout_key_build(const browser_window *w, double content_w, double content_h,        ...` |
| `lazy_slot` | function | `gui/browser_ui.c:16920` | `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)` |
| `leave_inline_box` | function | `gui/browser_ui.c:4990` | `static void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)` |
| `limits` | function | `gui/browser_ui.c:15827` | `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box  * grouped this w...` |
| `line` | function | `gui/browser_ui.c:5398` | `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...` |
| `line_limit` | function | `gui/browser_ui.c:4633` | `static double line_limit(const rc_state *s, double content_w)` |
| `lines_at` | function | `gui/browser_ui.c:6863` | `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,                 ...` |
| `link_at_point` | function | `gui/browser_ui.c:18323` | `static const char *link_at_point(browser_window *w, double px, double py)` |
| `list_append_host` | function | `gui/browser_ui.c:980` | `static int list_append_host(const char *filename, const char *host)` |
| `live_close` | function | `gui/browser_ui.c:2822` | `static void live_close(page_live *l)` |
| `live_frame_view` | function | `gui/browser_ui.c:17757` | `static const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,       ...` |
| `live_release` | function | `gui/browser_ui.c:2851` | `static void live_release(page_live *l)` |
| `ln` | type_alias | `gui/browser_ui.c:1835` | `typedef struct gui_sub_prep { ln_result ln;` |
| `load` | function | `gui/browser_ui.c:19099` | `* without a load (spec/anchor.md);` |
| `load_current` | function | `gui/browser_ui.c:21960` | `static void load_current(browser_window *w)` |
| `load_favorites` | function | `gui/browser_ui.c:1097` | `static void load_favorites(browser_window *w)` |
| `load_images` | function | `gui/browser_ui.c:2529` | `static void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,      ...` |
| `load_lazy_bg_images` | function | `gui/browser_ui.c:16973` | `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,            ...` |
| `load_requests_reset` | function | `gui/browser_ui.c:1651` | `static void load_requests_reset(browser_window *w)` |
| `load_settings_page` | function | `gui/browser_ui.c:3402` | `static void load_settings_page(browser_window *w, const char *query, double keep_scroll)` |
| `loader` | function | `gui/browser_ui.c:2355` | `* <img> loader (load_images) and the CSS background-image loader (load_bg_images, * 2026-07-16): from a trust...` |
| `loop` | function | `gui/browser_ui.c:22595` | `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...` |
| `made` | function | `gui/browser_ui.c:15637` | `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...` |
| `main` | function | `gui/browser_ui.c:637` | `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...` |
| `make_slot` | function | `gui/browser_ui.c:826` | `static int make_slot(browser_window *w, int i, size_t size, int stride)` |
| `margin` | function | `gui/browser_ui.c:12003` | `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...` |
| `measure_item_content_w` | function | `gui/browser_ui.c:6943` | `static double measure_item_content_w(cairo_t *cr, const browser_window *w,                       ...` |
| `measure_item_w_at` | function | `gui/browser_ui.c:6855` | `static double measure_item_w_at(cairo_t *cr, const browser_window *w,                            ...` |
| `measure_item_w_ex` | function | `gui/browser_ui.c:6753` | `static double measure_item_w_ex(cairo_t *cr, const browser_window *w,                            ...` |
| `memo_surface_free` | function | `gui/browser_ui.c:2370` | `static void memo_surface_free(void *v)` |
| `menu_activate` | function | `gui/browser_ui.c:20512` | `static void menu_activate(browser_window *w, int row, am_part part)` |
| `menu_checked_bits` | function | `gui/browser_ui.c:20498` | `static unsigned menu_checked_bits(const browser_window *w)` |
| `menu_layout_of` | function | `gui/browser_ui.c:4090` | `static am_layout menu_layout_of(const browser_window *w)` |
| `mime_is_text` | function | `gui/browser_ui.c:22422` | `static int mime_is_text(const char *mime)` |
| `more` | function | `gui/browser_ui.c:19683` | `* more (a reply, a close);` |
| `moves` | function | `gui/browser_ui.c:23825` | `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...` |
| `mr` | type_alias | `gui/browser_ui.c:6355` | `typedef struct item_sides { double ml, mr;` |
| `multicol_fragment` | function | `gui/browser_ui.c:8841` | `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);` |
| `nav_supersede` | function | `gui/browser_ui.c:2285` | `static void nav_supersede(browser_window *w)` |
| `navigate_fragment` | function | `gui/browser_ui.c:19050` | `static void navigate_fragment(browser_window *w, const char *fragment)` |
| `navigate_fragment_ex` | function | `gui/browser_ui.c:19024` | `static void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` |
| `nested_cont_basis` | function | `gui/browser_ui.c:7032` | `static double nested_cont_basis(cairo_t *cr, const browser_window *w,                            ...` |
| `nested_stop` | function | `gui/browser_ui.c:9525` | `static int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` |
| `nested_wrap_outer` | function | `gui/browser_ui.c:6413` | `static double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,                  ...` |
| `net_ctx_lock` | function | `gui/browser_ui.c:1833` | `static void net_ctx_lock(browser_window *w)` |
| `net_ctx_unlock` | function | `gui/browser_ui.c:1834` | `static void net_ctx_unlock(browser_window *w)` |
| `node` | type_alias | `gui/browser_ui.c:18523` | `typedef struct frag_hit { dom_node_id node;` |
| `node_at_point` | function | `gui/browser_ui.c:18497` | `static dom_node_id node_at_point(browser_window *w, double px, double py)` |
| `now_ms` | function | `gui/browser_ui.c:178` | `static uint64_t now_ms(void)` |
| `omni_refresh` | function | `gui/browser_ui.c:1134` | `static void omni_refresh(browser_window *w)` |
| `on_tab_async` | function | `gui/browser_ui.c:19880` | `static void on_tab_async(browser_window *w)` |
| `once` | function | `gui/browser_ui.c:16972` | `* box the layout never placed loads at once (fail open);` |
| `one` | function | `gui/browser_ui.c:12178` | `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...` |
| `oof_static_xy` | function | `gui/browser_ui.c:9917` | `static void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,               ...` |
| `open_line` | function | `gui/browser_ui.c:5142` | `static void open_line(rc_layout *L, rc_state *s)` |
| `open_line_height` | function | `gui/browser_ui.c:5127` | `static double open_line_height(const rc_state *s, const ui_theme *th)` |
| `open_link_background` | function | `gui/browser_ui.c:19123` | `static void open_link_background(browser_window *w, const char *href)` |
| `open_site_panel` | function | `gui/browser_ui.c:20490` | `static void open_site_panel(browser_window *w)` |
| `origin` | function | `gui/browser_ui.c:18085` | `* top_url is the page origin (https or file://);` |
| `ov_box_bounds` | function | `gui/browser_ui.c:15025` | `static int ov_box_bounds(const rc_layout *L, int bid, rc_box *out)` |
| `ov_box_clips` | function | `gui/browser_ui.c:14992` | `static int ov_box_clips(const pv_box_def *d)` |
| `ov_collect_chain` | function | `gui/browser_ui.c:14999` | `static int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap)` |
| `ov_content_rect` | function | `gui/browser_ui.c:15051` | `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,                             do...` |
| `own` | function | `gui/browser_ui.c:8556` | `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...` |
| `page` | function | `gui/browser_ui.c:12061` | `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no  * in-flo...` |
| `page_gutter` | function | `gui/browser_ui.c:3906` | `static double page_gutter(const browser_window *w);` |
| `page_host_allowlisted` | function | `gui/browser_ui.c:1772` | `static int page_host_allowlisted(const browser_window *w)` |
| `page_identity` | function | `gui/browser_ui.c:20602` | `static chl_identity page_identity(const browser_window *w)` |
| `page_images` | function | `gui/browser_ui.c:2496` | `static il_loader *page_images(browser_window *w)` |
| `page_js_host_allowlisted` | function | `gui/browser_ui.c:2716` | `static int page_js_host_allowlisted(const browser_window *w)` |
| `page_key_default` | function | `gui/browser_ui.c:22947` | `static void page_key_default(browser_window *w, xkb_keysym_t sym)` |
| `page_live` | struct | `gui/browser_ui.c:264` | `` |
| `page_render_caps` | function | `gui/browser_ui.c:19355` | `static rdp_caps page_render_caps(const browser_window *w)` |
| `page_side` | function | `gui/browser_ui.c:3938` | `static double page_side(const browser_window *w, int side)` |
| `page_trusted` | function | `gui/browser_ui.c:1826` | `static int page_trusted(const browser_window *w);` |
| `page_wc` | function | `gui/browser_ui.c:2737` | `static wc_caps page_wc(const browser_window *w)` |
| `paint` | function | `gui/browser_ui.c:20736` | `static void paint(browser_window *w)` |
| `paint_bg_layer` | function | `gui/browser_ui.c:14065` | `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,                ...` |
| `paint_box_and_direct_rows` | function | `gui/browser_ui.c:15937` | `static void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,        ...` |
| `paint_box_decoration` | function | `gui/browser_ui.c:14185` | `static void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,            ...` |
| `paint_box_decoration_grouped` | function | `gui/browser_ui.c:15896` | `static void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,                         ...` |
| `paint_box_shadow_layer` | function | `gui/browser_ui.c:13880` | `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,          ...` |
| `paint_chrome` | function | `gui/browser_ui.c:20674` | `static void paint_chrome(cairo_t *cr, browser_window *w)` |
| `paint_content_row` | function | `gui/browser_ui.c:14772` | `static void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,                ...` |
| `paint_content_row_ex` | function | `gui/browser_ui.c:14778` | `static void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,             ...` |
| `paint_deco_line` | function | `gui/browser_ui.c:14510` | `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,                        ...` |
| `paint_doc_surface` | function | `gui/browser_ui.c:17605` | `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,   ...` |
| `paint_gradient_fill` | function | `gui/browser_ui.c:14111` | `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,               ...` |
| `paint_gradient_tiled` | function | `gui/browser_ui.c:14158` | `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,              ...` |
| `paint_inline_replaced` | function | `gui/browser_ui.c:14594` | `static void paint_inline_replaced(cairo_t *cr, browser_window *w,                                ...` |
| `paint_nested_children` | function | `gui/browser_ui.c:16443` | `static void paint_nested_children(cairo_t *cr, browser_window *w,                                ...` |
| `paint_oof_sub` | function | `gui/browser_ui.c:16106` | `static void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,                 ...` |
| `paint_owned_negz` | function | `gui/browser_ui.c:16427` | `static void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,          ...` |
| `paint_png_deferred` | function | `gui/browser_ui.c:17574` | `static void paint_png_deferred(void *ctx, int root)` |
| `paint_png_inflow` | function | `gui/browser_ui.c:17537` | `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` |
| `paint_positioned_layer` | function | `gui/browser_ui.c:16623` | `static void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,           ...` |
| `paint_positioned_one` | function | `gui/browser_ui.c:16173` | `static void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,             ...` |
| `paint_screen_deferred` | function | `gui/browser_ui.c:17005` | `static void paint_screen_deferred(void *ctx, int root)` |
| `paint_screen_inflow` | function | `gui/browser_ui.c:16790` | `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` |
| `paint_structured` | function | `gui/browser_ui.c:17181` | `static void paint_structured(cairo_t *cr, browser_window *w, double content_top,                 ...` |
| `paint_svg_at` | function | `gui/browser_ui.c:14565` | `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,                          doub...` |
| `paint_video_row` | function | `gui/browser_ui.c:13605` | `static void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,                 ...` |
| `path` | function | `gui/browser_ui.c:10080` | `* overflow degrades to the old inline path (fail-open: content overlaps or * stacks instead of vanishing). With no...` |
| `picture` | function | `gui/browser_ui.c:9713` | `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...` |
| `pinned_dy` | function | `gui/browser_ui.c:16076` | `static double pinned_dy(const browser_window *w, int box_index)` |
| `pinned_dy_at` | function | `gui/browser_ui.c:16071` | `static double pinned_dy_at(const browser_window *w, int box_index, double pin)` |
| `pl` | type_alias | `gui/browser_ui.c:1392` | `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;` |
| `place_inline_replaced` | function | `gui/browser_ui.c:5761` | `static int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,     ...` |
| `placeholder_display_size` | function | `gui/browser_ui.c:1545` | `static int placeholder_display_size(const rd_block *blk, double box_w,                           ...` |
| `png_flow_ctx` | struct | `gui/browser_ui.c:17524` | `` |
| `popup_open` | function | `gui/browser_ui.c:19394` | `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)` |
| `position_boxes` | function | `gui/browser_ui.c:12086` | `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,               ...` |
| `position_doc` | function | `gui/browser_ui.c:12080` | `static void position_doc(cairo_t *cr, const browser_window *w, double content_w,                 ...` |
| `post_preview` | function | `gui/browser_ui.c:3176` | `static void post_preview(void *ctx, char *title, pv_view *view)` |
| `prepare_fetch` | function | `gui/browser_ui.c:2079` | `static int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,                     ...` |
| `preview_drop` | function | `gui/browser_ui.c:20191` | `static void preview_drop(browser_window *w)` |
| `preview_step` | function | `gui/browser_ui.c:20197` | `static int preview_step(browser_window *w, uint64_t now)` |
| `proceed` | function | `gui/browser_ui.c:2076` | `* may proceed (cfg and pr->allowlisted are then set);` |
| `produced` | function | `gui/browser_ui.c:5298` | `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...` |
| `profile_sync` | function | `gui/browser_ui.c:1165` | `static void profile_sync(browser_window *w)` |
| `proxy` | function | `gui/browser_ui.c:1233` | `* and enable each proxy ("1" => the default port);` |
| `proxy_addr_from_env` | function | `gui/browser_ui.c:1222` | `static int proxy_addr_from_env(const char *envname, const char *deflt,                           ...` |
| `ptr_axis` | function | `gui/browser_ui.c:22355` | `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,                      uint32...` |
| `ptr_axis_discrete` | function | `gui/browser_ui.c:22403` | `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)` |
| `ptr_axis_source` | function | `gui/browser_ui.c:22394` | `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` |
| `ptr_axis_stop` | function | `gui/browser_ui.c:22399` | `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)` |
| `ptr_button` | function | `gui/browser_ui.c:22020` | `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,               ...` |
| `ptr_enter` | function | `gui/browser_ui.c:21882` | `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,                       struct wl_...` |
| `ptr_frame` | function | `gui/browser_ui.c:22388` | `static void ptr_frame(void *d, struct wl_pointer *p)` |
| `ptr_leave` | function | `gui/browser_ui.c:21900` | `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)` |
| `ptr_motion` | function | `gui/browser_ui.c:21917` | `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)` |
| `publish_geometry` | function | `gui/browser_ui.c:16522` | `static void publish_geometry(browser_window *w, const rc_layout *L, double left,                 ...` |
| `rc_add_box` | function | `gui/browser_ui.c:4661` | `static rc_box *rc_add_box(rc_layout *L)` |
| `rc_add_frag` | function | `gui/browser_ui.c:4674` | `static rc_frag *rc_add_frag(rc_layout *L)` |
| `rc_add_row` | function | `gui/browser_ui.c:4689` | `static rc_row *rc_add_row(rc_layout *L)` |
| `rc_box` | struct | `gui/browser_ui.c:4200` | `` |
| `rc_box_context` | function | `gui/browser_ui.c:9086` | `static void rc_box_context(const rc_state *s, double content_w,                            double...` |
| `rc_box_copy_decoration` | function | `gui/browser_ui.c:6295` | `static void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` |
| `rc_box_is_open` | function | `gui/browser_ui.c:9944` | `static int rc_box_is_open(const rc_state *s, int bid)` |
| `rc_defer` | struct | `gui/browser_ui.c:10102` | `` |
| `rc_defer_col` | struct | `gui/browser_ui.c:10095` | `` |
| `rc_ext` | struct | `gui/browser_ui.c:5163` | `` |
| `rc_float_bottom` | function | `gui/browser_ui.c:4546` | `static double rc_float_bottom(const rc_state *s)` |
| `rc_float_clear` | function | `gui/browser_ui.c:4555` | `static void rc_float_clear(rc_state *s)` |
| `rc_float_fit_line` | function | `gui/browser_ui.c:4614` | `static void rc_float_fit_line(rc_state *s, double line_h)` |
| `rc_float_refresh` | function | `gui/browser_ui.c:4568` | `static void rc_float_refresh(rc_state *s, double line_h)` |
| `rc_frag` | struct | `gui/browser_ui.c:4109` | `` |
| `rc_free` | function | `gui/browser_ui.c:4641` | `static void rc_free(rc_layout *L)` |
| `rc_ibox` | struct | `gui/browser_ui.c:4402` | `` |
| `rc_layout` | struct | `gui/browser_ui.c:4281` | `` |
| `rc_oof_sub` | struct | `gui/browser_ui.c:4268` | `` |
| `rc_oof_sub` | struct | `gui/browser_ui.c:4339` | `` |
| `rc_open_box` | struct | `gui/browser_ui.c:4349` | `` |
| `rc_row` | struct | `gui/browser_ui.c:4177` | `` |
| `rc_rowkind` | enum | `gui/browser_ui.c:4175` | `` |
| `rc_state` | struct | `gui/browser_ui.c:4447` | `` |
| `rc_table_ctx` | struct | `gui/browser_ui.c:4272` | `` |
| `rd_build` | function | `gui/browser_ui.c:12738` | `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...` |
| `read_file` | function | `gui/browser_ui.c:870` | `static char *read_file(const char *path, size_t *out_len)` |
| `rebuild_inputs` | function | `gui/browser_ui.c:1568` | `static void rebuild_inputs(browser_window *w)` |
| `reconcile_boxes` | function | `gui/browser_ui.c:9869` | `static void reconcile_boxes(cairo_t *cr, const browser_window *w,                             rc_...` |
| `reconcile_boxes_below` | function | `gui/browser_ui.c:9706` | `static void reconcile_boxes_below(cairo_t *cr, const browser_window *w,                          ...` |
| `rect` | function | `gui/browser_ui.c:13953` | `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...` |
| `redraw` | function | `gui/browser_ui.c:20841` | `static void redraw(browser_window *w)` |
| `redraws` | function | `gui/browser_ui.c:23812` | `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...` |
| `reference` | function | `gui/browser_ui.c:19077` | `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:  * hostile content...` |
| `refresh_canvas_slots` | function | `gui/browser_ui.c:17804` | `static void refresh_canvas_slots(browser_window *w)` |
| `refresh_fragment_target` | function | `gui/browser_ui.c:19330` | `static void refresh_fragment_target(browser_window *w)` |
| `refresh_frame_images` | function | `gui/browser_ui.c:17948` | `static void refresh_frame_images(browser_window *w)` |
| `refresh_inputs` | function | `gui/browser_ui.c:1596` | `static void refresh_inputs(browser_window *w, const rd_doc *old_doc)` |
| `registry_global` | function | `gui/browser_ui.c:23548` | `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,                  ...` |
| `registry_remove` | function | `gui/browser_ui.c:23570` | `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)` |
| `reload_host_list` | function | `gui/browser_ui.c:1014` | `static void reload_host_list(browser_window *w, int sel)` |
| `remember_visit` | function | `gui/browser_ui.c:1182` | `static void remember_visit(browser_window *w, const char *url)` |
| `render_current` | function | `gui/browser_ui.c:3226` | `static void render_current(browser_window *w)` |
| `render_current_ex` | function | `gui/browser_ui.c:3163` | `static void render_current_ex(browser_window *w, int allow_js_nav)` |
| `render_doc_images` | function | `gui/browser_ui.c:18089` | `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,               ...` |
| `render_frame_surface` | function | `gui/browser_ui.c:17706` | `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,      ...` |
| `reopen_closed_tab` | function | `gui/browser_ui.c:20483` | `static void reopen_closed_tab(browser_window *w)` |
| `repl_edges` | struct | `gui/browser_ui.c:1392` | `` |
| `repl_edges_x` | function | `gui/browser_ui.c:1423` | `static double repl_edges_x(const repl_edges *e)` |
| `repl_edges_y` | function | `gui/browser_ui.c:1427` | `static double repl_edges_y(const repl_edges *e)` |
| `replaced_current_color` | function | `gui/browser_ui.c:14585` | `static int replaced_current_color(const browser_window *w, const rd_block *blk)` |
| `replaced_edges` | function | `gui/browser_ui.c:1399` | `static repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)` |
| `replaced_inline_size` | function | `gui/browser_ui.c:5679` | `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `replaced_is_inline_level` | function | `gui/browser_ui.c:5711` | `static int replaced_is_inline_level(const rc_state *s, const rd_block *b)` |
| `resizes` | function | `gui/browser_ui.c:20913` | `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);` |
| `resolve` | function | `gui/browser_ui.c:3573` | `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...` |
| `resolve_box_cursor` | function | `gui/browser_ui.c:18417` | `static int resolve_box_cursor(const rd_doc *doc, int block_id)` |
| `root_cont_in` | function | `gui/browser_ui.c:7333` | `static int root_cont_in(const rd_doc *doc, int cid, int float_box)` |
| `root_cont_of` | function | `gui/browser_ui.c:7305` | `static int root_cont_of(const rd_doc *doc, int cid)` |
| `row` | function | `gui/browser_ui.c:6641` | `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...` |
| `row_align_offset` | function | `gui/browser_ui.c:13688` | `static double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` |
| `row_line_slack` | function | `gui/browser_ui.c:13676` | `static double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` |
| `rows` | function | `gui/browser_ui.c:15066` | `* RC_IMAGE rows (see its declaration);` |
| `run` | function | `gui/browser_ui.c:4984` | `* continuation run (block_id < 0 with no block break) deliberately skips reconcile * to stay on the line, and that...` |
| `run_is_content` | function | `gui/browser_ui.c:6172` | `static int run_is_content(const rd_block *bk)` |
| `run_out_of_flow_below` | function | `gui/browser_ui.c:9587` | `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` |
| `run_width_cap` | function | `gui/browser_ui.c:6976` | `static double run_width_cap(const rd_block *b, double avail_w)` |
| `save_current_page` | function | `gui/browser_ui.c:20145` | `static void save_current_page(browser_window *w)` |
| `save_download` | function | `gui/browser_ui.c:20112` | `static void save_download(browser_window *w, const char *url, const char *bytes,                 ...` |
| `saving` | function | `gui/browser_ui.c:23706` | `* disables saving (never clobber);` |
| `schedule_js_tick` | function | `gui/browser_ui.c:2882` | `static void schedule_js_tick(browser_window *w, int next_ms)` |
| `screen_flow_ctx` | struct | `gui/browser_ui.c:16688` | `` |
| `scroll_animate_to` | function | `gui/browser_ui.c:22351` | `static void scroll_animate_to(browser_window *w, double target)` |
| `scroll_animate_to_ms` | function | `gui/browser_ui.c:22333` | `static void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` |
| `scroll_apply_request` | function | `gui/browser_ui.c:18845` | `static int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);` |
| `scroll_goal` | function | `gui/browser_ui.c:22326` | `static double scroll_goal(browser_window *w)` |
| `scroll_line_px` | function | `gui/browser_ui.c:22294` | `static double scroll_line_px(const browser_window *w)` |
| `scroll_max` | function | `gui/browser_ui.c:22299` | `static double scroll_max(const browser_window *w)` |
| `scroll_to_fragment` | function | `gui/browser_ui.c:18935` | `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,    ...` |
| `scroll_to_url_fragment` | function | `gui/browser_ui.c:2680` | `static void scroll_to_url_fragment(browser_window *w);` |
| `scroll_to_url_fragment_inner` | function | `gui/browser_ui.c:18962` | `static void scroll_to_url_fragment_inner(browser_window *w)` |
| `scrollbar_drag_to` | function | `gui/browser_ui.c:4010` | `static void scrollbar_drag_to(browser_window *w)` |
| `scrollbar_metrics` | function | `gui/browser_ui.c:3982` | `static int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,          ...` |
| `seat_caps` | function | `gui/browser_ui.c:23530` | `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)` |
| `seat_name` | function | `gui/browser_ui.c:23541` | `static void seat_name(void *d, struct wl_seat *s, const char *name)` |
| `secure_fetch` | function | `gui/browser_ui.c:2348` | `* through secure_fetch (Zero Trust);` |
| `seed_local_storage` | function | `gui/browser_ui.c:2775` | `static void seed_local_storage(browser_window *w, tab *t, int trusted)` |
| `seed_session_cookies` | function | `gui/browser_ui.c:2751` | `static void seed_session_cookies(tab *t, int trusted, const char *url)` |
| `sees` | function | `gui/browser_ui.c:21588` | `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);` |
| `select_box_width` | function | `gui/browser_ui.c:12307` | `static double select_box_width(double content_w)` |
| `set_cache` | function | `gui/browser_ui.c:1659` | `static void set_cache(browser_window *w, char *html, size_t len, const char *top)` |
| `set_cursor` | function | `gui/browser_ui.c:20948` | `static void set_cursor(browser_window *w, int cur_kind)` |
| `set_doc` | function | `gui/browser_ui.c:1634` | `static void set_doc(browser_window *w, rd_doc *d)` |
| `set_packed_rgba` | function | `gui/browser_ui.c:1433` | `static void set_packed_rgba(cairo_t *cr, int col)` |
| `set_page_url` | function | `gui/browser_ui.c:19146` | `static void set_page_url(browser_window *w, const char *url)` |
| `set_rgb` | function | `gui/browser_ui.c:14425` | `set_rgb(cr, (ui_rgb)` |
| `set_rgb_alpha` | function | `gui/browser_ui.c:4752` | `static void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` |
| `settings_state_of` | function | `gui/browser_ui.c:3378` | `static void settings_state_of(const browser_window *w, stp_state *st)` |
| `settle_page` | function | `gui/browser_ui.c:19920` | `static void settle_page(browser_window *w)` |
| `sf_ws_url_check` | function | `gui/browser_ui.c:19249` | `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...` |
| `shadow_mask_surface` | function | `gui/browser_ui.c:13840` | `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` |
| `show_busy` | function | `gui/browser_ui.c:3259` | `static void show_busy(browser_window *w)` |
| `show_fetch_error` | function | `gui/browser_ui.c:3268` | `static void show_fetch_error(browser_window *w, const char *url, sf_status ss,                   ...` |
| `show_images` | function | `gui/browser_ui.c:3032` | `static void show_images(browser_window *w)` |
| `show_preview` | function | `gui/browser_ui.c:20177` | `static void show_preview(browser_window *w, fetch_job *j)` |
| `site_panel_act` | function | `gui/browser_ui.c:20636` | `static void site_panel_act(browser_window *w, sp_action a)` |
| `site_panel_now` | function | `gui/browser_ui.c:20608` | `static int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` |
| `sites` | function | `gui/browser_ui.c:4736` | `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */     if (wfh != 0u ...` |
| `sized_block_content_w` | function | `gui/browser_ui.c:6712` | `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` |
| `slot` | function | `gui/browser_ui.c:7996` | `* layout slot (item 0 → rightmost, last item → leftmost). */     if (use_flex && cdv.direction ==...` |
| `smaller` | function | `gui/browser_ui.c:4229` | `* size when the content is smaller (height) or wider (min-width);` |
| `smooth_scroll_step` | function | `gui/browser_ui.c:22315` | `static int smooth_scroll_step(browser_window *w)` |
| `spaced` | function | `gui/browser_ui.c:14032` | `* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...` |
| `split3` | function | `gui/browser_ui.c:19509` | `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,              ...` |
| `stage_launch` | function | `gui/browser_ui.c:2966` | `static int stage_launch(browser_window *w, fetch_job *j)` |
| `stage_thread` | function | `gui/browser_ui.c:2958` | `static void *stage_thread(void *arg)` |
| `standalone` | function | `gui/browser_ui.c:11566` | `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...` |
| `started` | function | `gui/browser_ui.c:18902` | `* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...` |
| `startup_abort_release` | function | `gui/browser_ui.c:23660` | `static void startup_abort_release(browser_window *w)` |
| `stop_loading` | function | `gui/browser_ui.c:21948` | `static int stop_loading(browser_window *w)` |
| `strcmp` | function | `gui/browser_ui.c:3536` | `&& strcmp(auth_host_buf, w->auth_host) != 0)` |
| `string` | function | `gui/browser_ui.c:2617` | `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...` |
| `struct` | function | `gui/browser_ui.c:8150` | `* struct (0 = auto);` |
| `styled_advance` | function | `gui/browser_ui.c:4814` | `static double styled_advance(cairo_t *cr, const rc_frag *f)` |
| `styled_draw` | function | `gui/browser_ui.c:4836` | `static void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` |
| `sub_defer_item` | struct | `gui/browser_ui.c:487` | `` |
| `sub_defer_root` | function | `gui/browser_ui.c:16083` | `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` |
| `submit_form` | function | `gui/browser_ui.c:19796` | `static void submit_form(browser_window *w, const rd_block *rep);` |
| `submit_form_now` | function | `gui/browser_ui.c:20385` | `static void submit_form_now(browser_window *w, const rd_block *rep)` |
| `surface_from_pixels` | function | `gui/browser_ui.c:1678` | `static cairo_surface_t *surface_from_pixels(const tab_image *img)` |
| `tab_ctx` | struct | `gui/browser_ui.c:308` | `` |
| `tab_ctx_release` | function | `gui/browser_ui.c:3672` | `static void tab_ctx_release(tab_ctx *c)` |
| `tab_index_of_uid` | function | `gui/browser_ui.c:19361` | `static int tab_index_of_uid(const browser_window *w, uint32_t uid)` |
| `tab_move` | function | `gui/browser_ui.c:3845` | `static void tab_move(browser_window *w, int from, int to)` |
| `tab_new` | function | `gui/browser_ui.c:2691` | `static void tab_new(browser_window *w, const char *url);` |
| `tab_page` | struct | `gui/browser_ui.c:762` | `` |
| `tab_restore` | function | `gui/browser_ui.c:3637` | `static void tab_restore(browser_window *w)` |
| `tab_save` | function | `gui/browser_ui.c:3610` | `static void tab_save(browser_window *w)` |
| `tab_show_ready` | function | `gui/browser_ui.c:3703` | `static void tab_show_ready(browser_window *w)` |
| `tab_switch` | function | `gui/browser_ui.c:3712` | `static void tab_switch(browser_window *w, int idx)` |
| `tab_title` | function | `gui/browser_ui.c:3872` | `static const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` |
| `tab_top_url` | function | `gui/browser_ui.c:19371` | `static const char *tab_top_url(const browser_window *w, int idx)` |
| `tabbar_top` | function | `gui/browser_ui.c:3892` | `static double tabbar_top(const browser_window *w)` |
| `table` | function | `gui/browser_ui.c:6576` | `* synthesised table (no descriptors to disagree) keeps the stamp. */         if (cd != NULL && !c...` |
| `table_box_shrink_width` | function | `gui/browser_ui.c:9536` | `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,   ...` |
| `table_item_slot` | function | `gui/browser_ui.c:7537` | `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` |
| `table_solve` | function | `gui/browser_ui.c:7559` | `static double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,              ...` |
| `text` | function | `gui/browser_ui.c:13957` | `* fill and gradient text (2026-07-19). */ static cairo_pattern_t *bui_linear_grad(double x, doubl...` |
| `text_atom_continues_line` | function | `gui/browser_ui.c:7223` | `static int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)` |
| `the` | function | `gui/browser_ui.c:15741` | `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...` |
| `them` | function | `gui/browser_ui.c:6235` | `* to them (jkanime's badge-only tiles keep their box). */ static int item_root_box_in(const rd_do...` |
| `there` | function | `gui/browser_ui.c:18759` | `* pointer there (the "Sign in with Google" button and the hCaptcha challenge are iframes). * Returns 1 when the...` |
| `toggle` | function | `gui/browser_ui.c:2705` | `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...` |
| `toggle_choice` | function | `gui/browser_ui.c:20351` | `static void toggle_choice(browser_window *w, const rd_block *ctl)` |
| `toggle_fullscreen` | function | `gui/browser_ui.c:1299` | `static void toggle_fullscreen(browser_window *w)` |
| `toggle_reader` | function | `gui/browser_ui.c:20472` | `static void toggle_reader(browser_window *w)` |
| `toolbar_top` | function | `gui/browser_ui.c:3899` | `static double toolbar_top(const browser_window *w)` |
| `toplevel_close` | function | `gui/browser_ui.c:20927` | `static void toplevel_close(void *data, struct xdg_toplevel *t)` |
| `toplevel_configure` | function | `gui/browser_ui.c:20905` | `static void toplevel_configure(void *data, struct xdg_toplevel *t,                               ...` |
| `treatment` | function | `gui/browser_ui.c:9777` | `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...` |
| `ui_bg_image` | struct | `gui/browser_ui.c:241` | `` |
| `ui_dump_layout` | function | `gui/browser_ui.c:18149` | `ui_status ui_dump_layout(const rd_doc *doc)` |
| `ui_hot` | type_alias | `gui/browser_ui.c:192` | `typedef int ui_hot;` |
| `ui_image` | struct | `gui/browser_ui.c:227` | `` |
| `ui_input_state` | struct | `gui/browser_ui.c:200` | `` |
| `ui_render_pdf_images` | function | `gui/browser_ui.c:18134` | `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png` | function | `gui/browser_ui.c:18029` | `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` |
| `ui_render_png_frames` | function | `gui/browser_ui.c:18128` | `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png_images` | function | `gui/browser_ui.c:18122` | `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_viewport_w` | function | `gui/browser_ui.c:17508` | `int ui_render_viewport_w(void)` |
| `ui_run_browser` | function | `gui/browser_ui.c:23681` | `ui_status ui_run_browser(const char *start_url_arg)` |
| `ui_set_operator_insecure` | function | `gui/browser_ui.c:1781` | `void ui_set_operator_insecure(int on)` |
| `uid` | type_alias | `gui/browser_ui.c:18652` | `typedef struct frame_tgt { uint32_t uid;` |
| `uitab_close` | function | `gui/browser_ui.c:3778` | `static void uitab_close(browser_window *w, int idx)` |
| `update_hover` | function | `gui/browser_ui.c:20992` | `static void update_hover(browser_window *w)` |
| `update_hover_inner` | function | `gui/browser_ui.c:20998` | `static void update_hover_inner(browser_window *w)` |
| `upstream` | function | `gui/browser_ui.c:13737` | `* upstream (see spec/css.md). */ static void box_path4(cairo_t *cr, double x, double y, double w,...` |
| `url_fragment` | function | `gui/browser_ui.c:18941` | `static const char *url_fragment(const char *url)` |
| `utf8_clen` | function | `gui/browser_ui.c:4761` | `static size_t utf8_clen(const char *s, size_t n)` |
| `v_read` | function | `gui/browser_ui.c:12954` | `static int v_read(int fd, void *buf, size_t n)` |
| `vcl_layout` | function | `gui/browser_ui.c:19938` | `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);` |
| `video_at_point` | function | `gui/browser_ui.c:18369` | `static const char *video_at_point(browser_window *w, double px, double py,                       ...` |
| `video_draw_rect` | function | `gui/browser_ui.c:13538` | `static void video_draw_rect(const browser_window *w, double *x, double *y,                       ...` |
| `video_feed_cancelled` | function | `gui/browser_ui.c:13287` | `static int video_feed_cancelled(void *ctx)` |
| `video_feeder_thread` | function | `gui/browser_ui.c:1292` | `static void *video_feeder_thread(void *arg);` |
| `video_fetch` | function | `gui/browser_ui.c:13308` | `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)` |
| `video_fetch_ex` | function | `gui/browser_ui.c:13293` | `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,           ...` |
| `video_pipeline_down` | function | `gui/browser_ui.c:1294` | `static void video_pipeline_down(browser_window *w);` |
| `video_pipeline_up` | function | `gui/browser_ui.c:13392` | `static int video_pipeline_up(browser_window *w, size_t start_seg)` |
| `video_play` | function | `gui/browser_ui.c:13318` | `static int video_play(browser_window *w, const char *m3u8_url)` |
| `video_position_s` | function | `gui/browser_ui.c:13439` | `static double video_position_s(const browser_window *w)` |
| `video_seek_to` | function | `gui/browser_ui.c:13431` | `static void video_seek_to(browser_window *w, double t)` |
| `video_stop` | function | `gui/browser_ui.c:13133` | `static void video_stop(browser_window *w)` |
| `video_stop` | function | `gui/browser_ui.c:13461` | `* each segment loop so a video_stop() in the main thread (which sets it to 0  * then calls pthrea...` |
| `video_toggle_pause` | function | `gui/browser_ui.c:13446` | `static void video_toggle_pause(browser_window *w)` |
| `way` | function | `gui/browser_ui.c:6686` | `* intrinsic box either way (it does not wrap below its own size). */ static int block_leaves_flow(const rd_doc *doc...` |
| `wc_derive` | function | `gui/browser_ui.c:2738` | `return wc_derive((wc_input)` |
| `width` | function | `gui/browser_ui.c:6811` | `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...` |
| `widths` | function | `gui/browser_ui.c:14303` | `* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight      * per-sid...` |
| `win_act` | struct | `gui/browser_ui.c:609` | `` |
| `win_apply_ops` | function | `gui/browser_ui.c:19433` | `static void win_apply_ops(browser_window *w, const tab_page *page)` |
| `win_apply_ops_as` | function | `gui/browser_ui.c:19540` | `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...` |
| `win_background_ticks` | function | `gui/browser_ui.c:19665` | `static int win_background_ticks(browser_window *w, uint64_t now)` |
| `win_drain` | function | `gui/browser_ui.c:19684` | `static void win_drain(browser_window *w)` |
| `win_enqueue` | function | `gui/browser_ui.c:19377` | `static void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,             ...` |
| `win_enqueue_msg` | function | `gui/browser_ui.c:19524` | `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` |
| `window` | function | `gui/browser_ui.c:2923` | `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...` |
| `window_url` | function | `gui/browser_ui.c:19410` | `static const char *window_url(const browser_window *w, uint32_t uid)` |
| `wins` | function | `gui/browser_ui.c:8979` | `* content taller than the ratio still wins (min-height:auto). */         if (bx->aspect_num > 0 &...` |
| `wl_array_for_each` | function | `gui/browser_ui.c:20921` | `wl_array_for_each(st, states)` |
| `wm_base_ping` | function | `gui/browser_ui.c:20891` | `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)` |
| `write_doc_pdf` | function | `gui/browser_ui.c:17343` | `static long write_doc_pdf(browser_window *w, const char *path)` |
| `write_doc_png` | function | `gui/browser_ui.c:17694` | `static long write_doc_png(browser_window *w, const char *path)` |
| `write_fd` | type_alias | `gui/browser_ui.c:2152` | `typedef struct fetch_job { int write_fd;` |
| `write_file_atomic` | function | `gui/browser_ui.c:20090` | `static int write_file_atomic(const char *path, const void *bytes, size_t len)` |
| `ws_apply_ops` | function | `gui/browser_ui.c:19238` | `static void ws_apply_ops(browser_window *w, const tab_page *page)` |
| `x` | function | `gui/browser_ui.c:10542` | `* reported x is already the BORDER x (the §7c.2 rule);` |

Next: [SYMBOLS_p3.md](SYMBOLS_p3.md)
