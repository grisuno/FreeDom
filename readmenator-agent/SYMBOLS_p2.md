# Symbols (page 2 of 21)
Previous: [SYMBOLS.md](SYMBOLS.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `freebug_is_open` | function | `gui/browser_ui.c:20932` | `static int freebug_is_open(const browser_window *w)` |
| `freebug_owns_surface` | function | `gui/browser_ui.c:20928` | `static int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)` |
| `freebug_paint` | function | `gui/browser_ui.c:20616` | `static void freebug_paint(freebug_window *fb)` |
| `freebug_pane_refresh` | function | `gui/browser_ui.c:20975` | `static void freebug_pane_refresh(browser_window *w)` |
| `freebug_panes_invalidate` | function | `gui/browser_ui.c:21030` | `static void freebug_panes_invalidate(browser_window *w)` |
| `freebug_pointer_axis` | function | `gui/browser_ui.c:21222` | `static void freebug_pointer_axis(browser_window *w, wl_fixed_t value)` |
| `freebug_pointer_button` | function | `gui/browser_ui.c:21171` | `static void freebug_pointer_button(browser_window *w, uint32_t serial,                           ...` |
| `freebug_pointer_motion` | function | `gui/browser_ui.c:21200` | `static void freebug_pointer_motion(browser_window *w)` |
| `freebug_redraw` | function | `gui/browser_ui.c:20837` | `static void freebug_redraw(browser_window *w)` |
| `freebug_redraw_fb` | function | `gui/browser_ui.c:20828` | `static void freebug_redraw_fb(freebug_window *fb)` |
| `freebug_repl_worker` | function | `gui/browser_ui.c:20939` | `static tab *freebug_repl_worker(browser_window *w)` |
| `freebug_set_editor` | function | `gui/browser_ui.c:21080` | `static void freebug_set_editor(freebug_window *fb, const char *s)` |
| `freebug_set_tab` | function | `gui/browser_ui.c:21012` | `static void freebug_set_tab(browser_window *w, int which)` |
| `freebug_show` | function | `gui/browser_ui.c:20884` | `static void freebug_show(browser_window *w)` |
| `freebug_toggle` | function | `gui/browser_ui.c:20914` | `static void freebug_toggle(browser_window *w)` |
| `freebug_window` | type_alias | `gui/browser_ui.c:738` | `typedef struct freebug_window freebug_window;` |
| `freebug_window` | struct | `gui/browser_ui.c:20421` | `` |
| `freedom_write_dir` | function | `gui/browser_ui.c:951` | `static int freedom_write_dir(char *out, size_t cap)` |
| `geom_from_layout` | function | `gui/browser_ui.c:16152` | `static void geom_from_layout(const rd_doc *doc, const rc_layout *L, double left,                 ...` |
| `go_omnibox` | function | `gui/browser_ui.c:21332` | `static void go_omnibox(browser_window *w)` |
| `grad_stop` | function | `gui/browser_ui.c:13656` | `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` |
| `gui_async_fetch` | function | `gui/browser_ui.c:1946` | `static int gui_async_fetch(void *vctx, const char *method, const char *url,                      ...` |
| `gui_css_sink` | function | `gui/browser_ui.c:1993` | `static void gui_css_sink(void *vctx, const char *url,                          const char *body, ...` |
| `gui_frame_top_msg` | function | `gui/browser_ui.c:18760` | `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` |
| `gui_frame_uid` | function | `gui/browser_ui.c:19013` | `static uint32_t gui_frame_uid(void *ctx)` |
| `gui_frame_win` | function | `gui/browser_ui.c:19021` | `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` |
| `gui_is_idle` | function | `gui/browser_ui.c:22981` | `static int gui_is_idle(const browser_window *w)` |
| `gui_navigate` | function | `gui/browser_ui.c:18921` | `static browser_status gui_navigate(browser_window *w, const char *url)` |
| `gui_net_ctx` | struct | `gui/browser_ui.c:1906` | `` |
| `gui_net_ctx_free` | function | `gui/browser_ui.c:1914` | `static void gui_net_ctx_free(void *p)` |
| `gui_net_ctx_new` | function | `gui/browser_ui.c:1922` | `static gui_net_ctx *gui_net_ctx_new(browser_window *w)` |
| `gui_net_ctx_retire` | function | `gui/browser_ui.c:1939` | `static void gui_net_ctx_retire(gui_net_ctx *c)` |
| `gui_port_hook` | function | `gui/browser_ui.c:19042` | `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` |
| `gui_prof_log` | function | `gui/browser_ui.c:16700` | `static void gui_prof_log(const char *what, double ms)` |
| `gui_prof_now_ms` | function | `gui/browser_ui.c:16695` | `static double gui_prof_now_ms(void)` |
| `gui_quiesce` | function | `gui/browser_ui.c:19364` | `static void gui_quiesce(browser_window *w)` |
| `gui_sub_perform` | function | `gui/browser_ui.c:1860` | `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` |
| `gui_sub_prep` | struct | `gui/browser_ui.c:1812` | `` |
| `gui_sub_prepare` | function | `gui/browser_ui.c:1819` | `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,     ...` |
| `gui_subresource_fetch` | function | `gui/browser_ui.c:1889` | `static int gui_subresource_fetch(void *vctx, const char *method, const char *url,                ...` |
| `gui_timing_step` | function | `gui/browser_ui.c:22992` | `static int gui_timing_step(browser_window *w, uint64_t now)` |
| `gui_viewport_w` | function | `gui/browser_ui.c:2936` | `static int gui_viewport_w(const browser_window *w)` |
| `gutter` | function | `gui/browser_ui.c:771` | `* gutter (content_margin) is intentionally left unzoomed, like a browser's text  * zoom. The PDF ...` |
| `h` | type_alias | `gui/browser_ui.c:4110` | `typedef struct rc_box { double x, top, w, h;` |
| `handle_key_press` | function | `gui/browser_ui.c:22366` | `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,              ...` |
| `has_live_popup` | function | `gui/browser_ui.c:19204` | `static int has_live_popup(const browser_window *w, uint32_t uid)` |
| `have` | function | `gui/browser_ui.c:11225` | `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...` |
| `hb_is_allowlisted` | function | `gui/browser_ui.c:2125` | `&& hb_is_allowlisted(w->hosts, ihost);` |
| `history_step` | function | `gui/browser_ui.c:18864` | `static void history_step(browser_window *w, int steps)` |
| `hit_cursor` | function | `gui/browser_ui.c:18036` | `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_href` | function | `gui/browser_ui.c:17905` | `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_layout` | function | `gui/browser_ui.c:17818` | `static const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,             ...` |
| `hit_layout_done` | function | `gui/browser_ui.c:17828` | `static void hit_layout_done(rc_layout *own, int owned)` |
| `hit_layout_rows` | function | `gui/browser_ui.c:17845` | `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double px, double py,    ...` |
| `hit_node` | function | `gui/browser_ui.c:18118` | `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_scroll` | function | `gui/browser_ui.c:17834` | `static double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` |
| `hit_text_frags` | function | `gui/browser_ui.c:17884` | `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,     ...` |
| `host_from_url` | function | `gui/browser_ui.c:1263` | `static int host_from_url(const char *url, char *out, size_t outsz)` |
| `hot_actionable` | function | `gui/browser_ui.c:3989` | `static int hot_actionable(const browser_window *w, ui_hot hot)` |
| `html_center_offset` | function | `gui/browser_ui.c:3879` | `static double html_center_offset(const browser_window *w)` |
| `ibx_advance` | function | `gui/browser_ui.c:5221` | `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` |
| `identically` | function | `gui/browser_ui.c:14229` | `* and the PDF exporter so both render identically (same fonts, colours, emphasis, * links and backgrounds). band_w...` |
| `identity_load` | function | `gui/browser_ui.c:3235` | `static void identity_load(browser_window *w)` |
| `image_display_size` | function | `gui/browser_ui.c:1471` | `static int image_display_size(const browser_window *w, const rd_block *blk,                      ...` |
| `img_css_h` | function | `gui/browser_ui.c:1647` | `static uint32_t img_css_h(const tab_image *img)` |
| `img_css_w` | function | `gui/browser_ui.c:1646` | `static uint32_t img_css_w(const tab_image *img)` |
| `in` | function | `gui/browser_ui.c:17760` | `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);` |
| `init_net_config` | function | `gui/browser_ui.c:1238` | `static void init_net_config(browser_window *w)` |
| `inline` | function | `gui/browser_ui.c:11190` | `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...` |
| `inlines` | function | `gui/browser_ui.c:5595` | `* next run may also be a replaced element without its own break: consecutive  * atomic inlines (`...` |
| `input_at_point` | function | `gui/browser_ui.c:19469` | `static const rd_block *input_at_point(browser_window *w, double px, double py)` |
| `input_box_width` | function | `gui/browser_ui.c:11967` | `static double input_box_width(double content_w)` |
| `input_inline_eligible` | function | `gui/browser_ui.c:5514` | `static int input_inline_eligible(const rd_block *b)` |
| `input_inline_size` | function | `gui/browser_ui.c:5528` | `static int input_inline_size(cairo_t *cr, const ui_theme *th, const rd_block *b,                 ...` |
| `input_is_editable` | function | `gui/browser_ui.c:1322` | `static int input_is_editable(int input_type)` |
| `input_is_interactive` | function | `gui/browser_ui.c:1316` | `static int input_is_interactive(int input_type)` |
| `insert_pasted_text` | function | `gui/browser_ui.c:21976` | `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` |
| `inside` | function | `gui/browser_ui.c:6549` | `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per  * entry, mea...` |
| `is_canvas_href` | function | `gui/browser_ui.c:2581` | `static int is_canvas_href(const char *href)` |
| `is_frame_href` | function | `gui/browser_ui.c:2578` | `static int is_frame_href(const char *href)` |
| `is_http_url` | function | `gui/browser_ui.c:1252` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `gui/browser_ui.c:1248` | `static int is_https_url(const char *s)` |
| `it` | function | `gui/browser_ui.c:6985` | `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);` |
| `item_at_level` | function | `gui/browser_ui.c:7024` | `static int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `item_declared_basis` | function | `gui/browser_ui.c:6783` | `static double item_declared_basis(const rd_doc *doc, const item_sides *sd,                       ...` |
| `item_inner_inset` | function | `gui/browser_ui.c:6697` | `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)` |
| `item_root_box` | function | `gui/browser_ui.c:6091` | `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` |
| `item_root_box_pass` | function | `gui/browser_ui.c:6017` | `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,                 ...` |
| `item_sides` | struct | `gui/browser_ui.c:6190` | `` |
| `item_sides_at_level` | function | `gui/browser_ui.c:6287` | `static item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,  ...` |
| `item_sides_at_level_raw` | function | `gui/browser_ui.c:6306` | `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,               ...` |
| `item_vmargins` | function | `gui/browser_ui.c:7189` | `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,           ...` |
| `items` | function | `gui/browser_ui.c:8349` | `* items (Flexbox 4.2);` |
| `itself` | function | `gui/browser_ui.c:6099` | `* STRETCH itself (box_tree fills the line with it). */ static int css_align_to_bt(int align_kw)` |
| `js_same_doc_fragment` | function | `gui/browser_ui.c:2753` | `static const char *js_same_doc_fragment(browser_window *w, const tab_page *p);` |
| `key` | type_alias | `gui/browser_ui.c:9779` | `typedef struct rc_defer_col { int key;` |
| `key` | function | `gui/browser_ui.c:11188` | `* founders splits by key (stories, rail, footer nav each take * their column);` |
| `key_is_repeatable` | function | `gui/browser_ui.c:22806` | `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` |
| `key_repeat_arm` | function | `gui/browser_ui.c:22822` | `static void key_repeat_arm(browser_window *w, uint32_t key)` |
| `key_repeat_fire` | function | `gui/browser_ui.c:22846` | `static void key_repeat_fire(browser_window *w)` |
| `key_repeat_stop` | function | `gui/browser_ui.c:22835` | `static void key_repeat_stop(browser_window *w)` |
| `key_sym_to_js_key` | function | `gui/browser_ui.c:22124` | `static const char *key_sym_to_js_key(xkb_keysym_t sym)` |
| `key_sym_to_keycode` | function | `gui/browser_ui.c:22150` | `static int key_sym_to_keycode(xkb_keysym_t sym)` |
| `keyboard_enter` | function | `gui/browser_ui.c:22109` | `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,                         ...` |
| `keyboard_key` | function | `gui/browser_ui.c:22860` | `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,                   ...` |
| `keyboard_keymap` | function | `gui/browser_ui.c:22088` | `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,                             uint...` |
| `keyboard_leave` | function | `gui/browser_ui.c:22116` | `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)` |
| `keyboard_modifiers` | function | `gui/browser_ui.c:22900` | `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,                  ...` |
| `keyboard_repeat_info` | function | `gui/browser_ui.c:22909` | `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)` |
| `kind` | type_alias | `gui/browser_ui.c:4086` | `typedef struct rc_row { rc_rowkind kind;` |
| `landed` | function | `gui/browser_ui.c:434` | `* yet when the document landed (spec/anchor.md);` |
| `layer` | function | `gui/browser_ui.c:13927` | `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...` |
| `layout` | function | `gui/browser_ui.c:6870` | `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...` |
| `layout_cache_free` | function | `gui/browser_ui.c:16836` | `static void layout_cache_free(browser_window *w)` |
| `layout_container` | function | `gui/browser_ui.c:7517` | `static void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,                 ...` |
| `layout_diff` | function | `gui/browser_ui.c:16755` | `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` |
| `layout_doc` | function | `gui/browser_ui.c:10944` | `static void layout_doc(cairo_t *cr, const browser_window *w, double content_w,                   ...` |
| `layout_float_band` | function | `gui/browser_ui.c:10443` | `static void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,                ...` |
| `layout_for_frame` | function | `gui/browser_ui.c:16795` | `static rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,             ...` |
| `layout_key_build` | function | `gui/browser_ui.c:16711` | `static void layout_key_build(const browser_window *w, double content_w, double content_h,        ...` |
| `lazy_load_one` | function | `gui/browser_ui.c:16599` | `static void lazy_load_one(browser_window *w, ui_image *slot, const rd_block *b)` |
| `lazy_slot` | function | `gui/browser_ui.c:16588` | `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)` |
| `leave_inline_box` | function | `gui/browser_ui.c:4895` | `static void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)` |
| `limits` | function | `gui/browser_ui.c:15499` | `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box  * grouped this w...` |
| `line` | function | `gui/browser_ui.c:5300` | `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...` |
| `line_limit` | function | `gui/browser_ui.c:4539` | `static double line_limit(const rc_state *s, double content_w)` |
| `lines_at` | function | `gui/browser_ui.c:6658` | `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,                 ...` |
| `link_at_point` | function | `gui/browser_ui.c:17912` | `static const char *link_at_point(browser_window *w, double px, double py)` |
| `list_append_host` | function | `gui/browser_ui.c:980` | `static int list_append_host(const char *filename, const char *host)` |
| `live_frame_view` | function | `gui/browser_ui.c:17446` | `static const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,       ...` |
| `live_release` | function | `gui/browser_ui.c:2912` | `static void live_release(page_live *l)` |
| `ln` | type_alias | `gui/browser_ui.c:1812` | `typedef struct gui_sub_prep { ln_result ln;` |
| `load` | function | `gui/browser_ui.c:18685` | `* without a load (spec/anchor.md);` |
| `load_current` | function | `gui/browser_ui.c:21319` | `static void load_current(browser_window *w)` |
| `load_favorites` | function | `gui/browser_ui.c:1099` | `static void load_favorites(browser_window *w)` |
| `load_images` | function | `gui/browser_ui.c:2605` | `static void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,      ...` |
| `load_lazy_bg_images` | function | `gui/browser_ui.c:16655` | `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,            ...` |
| `load_requests_reset` | function | `gui/browser_ui.c:1621` | `static void load_requests_reset(browser_window *w)` |
| `load_settings_page` | function | `gui/browser_ui.c:3302` | `static void load_settings_page(browser_window *w, const char *query, double keep_scroll)` |
| `loader` | function | `gui/browser_ui.c:2474` | `* <img> loader (load_images) and the CSS background-image loader (load_bg_images, * 2026-07-16): from a trust...` |
| `loop` | function | `gui/browser_ui.c:21967` | `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...` |
| `made` | function | `gui/browser_ui.c:15309` | `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...` |
| `main` | function | `gui/browser_ui.c:639` | `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...` |
| `make_slot` | function | `gui/browser_ui.c:826` | `static int make_slot(browser_window *w, int i, size_t size, int stride)` |
| `margin` | function | `gui/browser_ui.c:11688` | `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...` |
| `measure_item_content_w` | function | `gui/browser_ui.c:6724` | `static double measure_item_content_w(cairo_t *cr, const browser_window *w,                       ...` |
| `measure_item_w_at` | function | `gui/browser_ui.c:6565` | `static double measure_item_w_at(cairo_t *cr, const browser_window *w,                            ...` |
| `memo_surface_free` | function | `gui/browser_ui.c:2489` | `static void memo_surface_free(void *v)` |
| `memory` | function | `gui/browser_ui.c:19372` | `* memory (the href pointer, not its contents, was all the old code preserved). */ static void dis...` |
| `menu_activate` | function | `gui/browser_ui.c:19871` | `static void menu_activate(browser_window *w, int row, am_part part)` |
| `menu_checked_bits` | function | `gui/browser_ui.c:19857` | `static unsigned menu_checked_bits(const browser_window *w)` |
| `menu_layout_of` | function | `gui/browser_ui.c:4001` | `static am_layout menu_layout_of(const browser_window *w)` |
| `mime_is_text` | function | `gui/browser_ui.c:21794` | `static int mime_is_text(const char *mime)` |
| `more` | function | `gui/browser_ui.c:19231` | `* more (a reply, a close);` |
| `moves` | function | `gui/browser_ui.c:23227` | `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...` |
| `mr` | type_alias | `gui/browser_ui.c:6190` | `typedef struct item_sides { double ml, mr;` |
| `multicol_fragment` | function | `gui/browser_ui.c:8532` | `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);` |
| `nav_supersede` | function | `gui/browser_ui.c:2403` | `static void nav_supersede(browser_window *w)` |
| `navigate_fragment` | function | `gui/browser_ui.c:18636` | `static void navigate_fragment(browser_window *w, const char *fragment)` |
| `navigate_fragment_ex` | function | `gui/browser_ui.c:18610` | `static void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` |
| `nested_cont_basis` | function | `gui/browser_ui.c:6802` | `static double nested_cont_basis(cairo_t *cr, const browser_window *w,                            ...` |
| `nested_stop` | function | `gui/browser_ui.c:9209` | `static int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` |
| `nested_wrap_inset` | function | `gui/browser_ui.c:6247` | `static double nested_wrap_inset(const rd_doc *doc, int child_cid, int item_box)` |
| `net_ctx_lock` | function | `gui/browser_ui.c:1935` | `static void net_ctx_lock(browser_window *w)` |
| `net_ctx_unlock` | function | `gui/browser_ui.c:1936` | `static void net_ctx_unlock(browser_window *w)` |
| `node` | type_alias | `gui/browser_ui.c:18112` | `typedef struct frag_hit { dom_node_id node;` |
| `node_at_point` | function | `gui/browser_ui.c:18086` | `static dom_node_id node_at_point(browser_window *w, double px, double py)` |
| `now_ms` | function | `gui/browser_ui.c:175` | `static uint64_t now_ms(void)` |
| `omni_refresh` | function | `gui/browser_ui.c:1136` | `static void omni_refresh(browser_window *w)` |
| `on_tab_async` | function | `gui/browser_ui.c:19344` | `static void on_tab_async(browser_window *w)` |
| `once` | function | `gui/browser_ui.c:16654` | `* box the layout never placed loads at once (fail open);` |
| `one` | function | `gui/browser_ui.c:11863` | `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...` |
| `only` | function | `gui/browser_ui.c:1988` | `* Trusted pages only (untrusted CSS is still applied by the worker, but its * fonts never reach the parent...` |
| `oof_static_xy` | function | `gui/browser_ui.c:9601` | `static void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,               ...` |
| `open_line` | function | `gui/browser_ui.c:5047` | `static void open_line(rc_layout *L, rc_state *s)` |
| `open_line_height` | function | `gui/browser_ui.c:5032` | `static double open_line_height(const rc_state *s, const ui_theme *th)` |
| `open_link_background` | function | `gui/browser_ui.c:18709` | `static void open_link_background(browser_window *w, const char *href)` |
| `open_site_panel` | function | `gui/browser_ui.c:19849` | `static void open_site_panel(browser_window *w)` |
| `origin` | function | `gui/browser_ui.c:17674` | `* top_url is the page origin (https or file://);` |
| `ov_box_bounds` | function | `gui/browser_ui.c:14697` | `static int ov_box_bounds(const rc_layout *L, int bid, rc_box *out)` |
| `ov_box_clips` | function | `gui/browser_ui.c:14664` | `static int ov_box_clips(const pv_box_def *d)` |
| `ov_collect_chain` | function | `gui/browser_ui.c:14671` | `static int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap)` |
| `ov_content_rect` | function | `gui/browser_ui.c:14723` | `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,                             do...` |
| `overflow` | function | `gui/browser_ui.c:15658` | `* adding two of them in int was signed overflow (UB, found by UBSan). */ double ox = left + bx->x +...` |
| `own` | function | `gui/browser_ui.c:8267` | `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...` |
| `page` | function | `gui/browser_ui.c:11746` | `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no  * in-flo...` |
| `page_gutter` | function | `gui/browser_ui.c:3817` | `static double page_gutter(const browser_window *w);` |
| `page_host_allowlisted` | function | `gui/browser_ui.c:1753` | `static int page_host_allowlisted(const browser_window *w)` |
| `page_identity` | function | `gui/browser_ui.c:19961` | `static chl_identity page_identity(const browser_window *w)` |
| `page_js_host_allowlisted` | function | `gui/browser_ui.c:2788` | `static int page_js_host_allowlisted(const browser_window *w)` |
| `page_live` | struct | `gui/browser_ui.c:259` | `` |
| `page_render_caps` | function | `gui/browser_ui.c:18929` | `static rdp_caps page_render_caps(const browser_window *w)` |
| `page_side` | function | `gui/browser_ui.c:3849` | `static double page_side(const browser_window *w, int side)` |
| `page_trusted` | function | `gui/browser_ui.c:1807` | `static int page_trusted(const browser_window *w);` |
| `page_wc` | function | `gui/browser_ui.c:2809` | `static wc_caps page_wc(const browser_window *w)` |
| `paint` | function | `gui/browser_ui.c:20095` | `static void paint(browser_window *w)` |
| `paint_bg_layer` | function | `gui/browser_ui.c:13737` | `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,                ...` |
| `paint_box_and_direct_rows` | function | `gui/browser_ui.c:15609` | `static void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,        ...` |
| `paint_box_decoration` | function | `gui/browser_ui.c:13857` | `static void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,            ...` |
| `paint_box_decoration_grouped` | function | `gui/browser_ui.c:15568` | `static void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,                         ...` |
| `paint_box_shadow_layer` | function | `gui/browser_ui.c:13552` | `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,          ...` |
| `paint_chrome` | function | `gui/browser_ui.c:20033` | `static void paint_chrome(cairo_t *cr, browser_window *w)` |
| `paint_content_row` | function | `gui/browser_ui.c:14444` | `static void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,                ...` |
| `paint_content_row_ex` | function | `gui/browser_ui.c:14450` | `static void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,             ...` |
| `paint_deco_line` | function | `gui/browser_ui.c:14182` | `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,                        ...` |
| `paint_doc_surface` | function | `gui/browser_ui.c:17295` | `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,   ...` |
| `paint_gradient_fill` | function | `gui/browser_ui.c:13783` | `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,               ...` |
| `paint_gradient_tiled` | function | `gui/browser_ui.c:13830` | `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,              ...` |
| `paint_inline_replaced` | function | `gui/browser_ui.c:14266` | `static void paint_inline_replaced(cairo_t *cr, browser_window *w,                                ...` |
| `paint_nested_children` | function | `gui/browser_ui.c:16107` | `static void paint_nested_children(cairo_t *cr, browser_window *w,                                ...` |
| `paint_oof_sub` | function | `gui/browser_ui.c:15777` | `static void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,                 ...` |
| `paint_owned_negz` | function | `gui/browser_ui.c:16091` | `static void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,          ...` |
| `paint_png_deferred` | function | `gui/browser_ui.c:17264` | `static void paint_png_deferred(void *ctx, int root)` |
| `paint_png_inflow` | function | `gui/browser_ui.c:17227` | `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` |
| `paint_positioned_layer` | function | `gui/browser_ui.c:16287` | `static void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,           ...` |
| `paint_positioned_one` | function | `gui/browser_ui.c:15844` | `static void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,             ...` |
| `paint_screen_deferred` | function | `gui/browser_ui.c:16690` | `static void paint_screen_deferred(void *ctx, int root)` |
| `paint_screen_inflow` | function | `gui/browser_ui.c:16454` | `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` |
| `paint_structured` | function | `gui/browser_ui.c:16866` | `static void paint_structured(cairo_t *cr, browser_window *w, double content_top,                 ...` |
| `paint_svg_at` | function | `gui/browser_ui.c:14237` | `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,                          doub...` |
| `paint_video_row` | function | `gui/browser_ui.c:13277` | `static void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,                 ...` |
| `path` | function | `gui/browser_ui.c:9764` | `* overflow degrades to the old inline path (fail-open: content overlaps or * stacks instead of vanishing). With no...` |
| `picture` | function | `gui/browser_ui.c:9397` | `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...` |
| `pinned_dy` | function | `gui/browser_ui.c:15747` | `static double pinned_dy(const browser_window *w, int box_index)` |
| `pinned_dy_at` | function | `gui/browser_ui.c:15742` | `static double pinned_dy_at(const browser_window *w, int box_index, double pin)` |
| `pl` | type_alias | `gui/browser_ui.c:1394` | `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;` |
| `place_inline_replaced` | function | `gui/browser_ui.c:5632` | `static int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,     ...` |
| `placeholder_display_size` | function | `gui/browser_ui.c:1547` | `static int placeholder_display_size(const rd_block *blk, double box_w,                           ...` |
| `png_flow_ctx` | struct | `gui/browser_ui.c:17214` | `` |
| `popup_open` | function | `gui/browser_ui.c:18968` | `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)` |
| `position_boxes` | function | `gui/browser_ui.c:11771` | `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,               ...` |
| `position_doc` | function | `gui/browser_ui.c:11765` | `static void position_doc(cairo_t *cr, const browser_window *w, double content_w,                 ...` |
| `prepare_fetch` | function | `gui/browser_ui.c:2175` | `static int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,                     ...` |
| `proceed` | function | `gui/browser_ui.c:2172` | `* may proceed (cfg and pr->allowlisted are then set);` |
| `produced` | function | `gui/browser_ui.c:5200` | `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...` |
| `profile_sync` | function | `gui/browser_ui.c:1167` | `static void profile_sync(browser_window *w)` |
| `proxy` | function | `gui/browser_ui.c:1235` | `* and enable each proxy ("1" => the default port);` |
| `proxy_addr_from_env` | function | `gui/browser_ui.c:1224` | `static int proxy_addr_from_env(const char *envname, const char *deflt,                           ...` |
| `ptr_axis` | function | `gui/browser_ui.c:21727` | `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,                      uint32...` |
| `ptr_axis_discrete` | function | `gui/browser_ui.c:21775` | `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)` |
| `ptr_axis_source` | function | `gui/browser_ui.c:21766` | `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` |
| `ptr_axis_stop` | function | `gui/browser_ui.c:21771` | `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)` |
| `ptr_button` | function | `gui/browser_ui.c:21379` | `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,               ...` |
| `ptr_enter` | function | `gui/browser_ui.c:21240` | `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,                       struct wl_...` |
| `ptr_frame` | function | `gui/browser_ui.c:21760` | `static void ptr_frame(void *d, struct wl_pointer *p)` |
| `ptr_leave` | function | `gui/browser_ui.c:21258` | `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)` |
| `ptr_motion` | function | `gui/browser_ui.c:21275` | `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)` |
| `publish_geometry` | function | `gui/browser_ui.c:16186` | `static void publish_geometry(browser_window *w, const rc_layout *L, double left,                 ...` |
| `rc_add_box` | function | `gui/browser_ui.c:4567` | `static rc_box *rc_add_box(rc_layout *L)` |
| `rc_add_frag` | function | `gui/browser_ui.c:4579` | `static rc_frag *rc_add_frag(rc_layout *L)` |
| `rc_add_row` | function | `gui/browser_ui.c:4594` | `static rc_row *rc_add_row(rc_layout *L)` |
| `rc_box` | struct | `gui/browser_ui.c:4110` | `` |
| `rc_box_context` | function | `gui/browser_ui.c:8769` | `static void rc_box_context(const rc_state *s, double content_w,                            double...` |
| `rc_box_copy_decoration` | function | `gui/browser_ui.c:6130` | `static void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` |
| `rc_box_is_open` | function | `gui/browser_ui.c:9628` | `static int rc_box_is_open(const rc_state *s, int bid)` |
| `rc_defer` | struct | `gui/browser_ui.c:9786` | `` |
| `rc_defer_col` | struct | `gui/browser_ui.c:9779` | `` |
| `rc_ext` | struct | `gui/browser_ui.c:5068` | `` |
| `rc_float_bottom` | function | `gui/browser_ui.c:4452` | `static double rc_float_bottom(const rc_state *s)` |
| `rc_float_clear` | function | `gui/browser_ui.c:4461` | `static void rc_float_clear(rc_state *s)` |
| `rc_float_fit_line` | function | `gui/browser_ui.c:4520` | `static void rc_float_fit_line(rc_state *s, double line_h)` |
| `rc_float_refresh` | function | `gui/browser_ui.c:4474` | `static void rc_float_refresh(rc_state *s, double line_h)` |
| `rc_frag` | struct | `gui/browser_ui.c:4020` | `` |
| `rc_free` | function | `gui/browser_ui.c:4547` | `static void rc_free(rc_layout *L)` |
| `rc_ibox` | struct | `gui/browser_ui.c:4308` | `` |
| `rc_layout` | struct | `gui/browser_ui.c:4187` | `` |
| `rc_oof_sub` | struct | `gui/browser_ui.c:4174` | `` |
| `rc_oof_sub` | struct | `gui/browser_ui.c:4245` | `` |
| `rc_open_box` | struct | `gui/browser_ui.c:4255` | `` |
| `rc_row` | struct | `gui/browser_ui.c:4087` | `` |
| `rc_rowkind` | enum | `gui/browser_ui.c:4085` | `` |
| `rc_state` | struct | `gui/browser_ui.c:4353` | `` |
| `rc_table_ctx` | struct | `gui/browser_ui.c:4178` | `` |
| `rd_build` | function | `gui/browser_ui.c:12410` | `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...` |
| `read_file` | function | `gui/browser_ui.c:870` | `static char *read_file(const char *path, size_t *out_len)` |
| `rebuild_inputs` | function | `gui/browser_ui.c:1570` | `static void rebuild_inputs(browser_window *w)` |
| `reconcile_boxes` | function | `gui/browser_ui.c:9553` | `static void reconcile_boxes(cairo_t *cr, const browser_window *w,                             rc_...` |
| `reconcile_boxes_below` | function | `gui/browser_ui.c:9390` | `static void reconcile_boxes_below(cairo_t *cr, const browser_window *w,                          ...` |
| `rect` | function | `gui/browser_ui.c:13625` | `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...` |
| `redraw` | function | `gui/browser_ui.c:20200` | `static void redraw(browser_window *w)` |
| `redraws` | function | `gui/browser_ui.c:23214` | `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...` |
| `reference` | function | `gui/browser_ui.c:18663` | `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:  * hostile content...` |
| `refresh_canvas_slots` | function | `gui/browser_ui.c:17492` | `static void refresh_canvas_slots(browser_window *w)` |
| `refresh_fragment_target` | function | `gui/browser_ui.c:18905` | `static void refresh_fragment_target(browser_window *w)` |
| `refresh_frame_images` | function | `gui/browser_ui.c:17537` | `static void refresh_frame_images(browser_window *w)` |
| `registry_global` | function | `gui/browser_ui.c:22946` | `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,                  ...` |
| `registry_remove` | function | `gui/browser_ui.c:22968` | `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)` |
| `reload_host_list` | function | `gui/browser_ui.c:1014` | `static void reload_host_list(browser_window *w, int sel)` |
| `remember_visit` | function | `gui/browser_ui.c:1184` | `static void remember_visit(browser_window *w, const char *url)` |
| `render_current` | function | `gui/browser_ui.c:3152` | `static void render_current(browser_window *w)` |
| `render_current_ex` | function | `gui/browser_ui.c:2953` | `static void render_current_ex(browser_window *w, int allow_js_nav)` |
| `render_doc_images` | function | `gui/browser_ui.c:17678` | `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,               ...` |
| `render_frame_surface` | function | `gui/browser_ui.c:17396` | `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,      ...` |
| `reopen_closed_tab` | function | `gui/browser_ui.c:19842` | `static void reopen_closed_tab(browser_window *w)` |
| `repl_edges` | struct | `gui/browser_ui.c:1394` | `` |
| `repl_edges_x` | function | `gui/browser_ui.c:1425` | `static double repl_edges_x(const repl_edges *e)` |
| `repl_edges_y` | function | `gui/browser_ui.c:1429` | `static double repl_edges_y(const repl_edges *e)` |
| `replaced_current_color` | function | `gui/browser_ui.c:14257` | `static int replaced_current_color(const browser_window *w, const rd_block *blk)` |
| `replaced_edges` | function | `gui/browser_ui.c:1401` | `static repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)` |
| `replaced_inline_size` | function | `gui/browser_ui.c:5550` | `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `replaced_is_inline_level` | function | `gui/browser_ui.c:5582` | `static int replaced_is_inline_level(const rc_state *s, const rd_block *b)` |
| `resizes` | function | `gui/browser_ui.c:20271` | `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);` |
| `resolve` | function | `gui/browser_ui.c:3474` | `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...` |
| `resolve_box_cursor` | function | `gui/browser_ui.c:18006` | `static int resolve_box_cursor(const rd_doc *doc, int block_id)` |
| `root_cont_in` | function | `gui/browser_ui.c:7100` | `static int root_cont_in(const rd_doc *doc, int cid, int float_box)` |
| `root_cont_of` | function | `gui/browser_ui.c:7072` | `static int root_cont_of(const rd_doc *doc, int cid)` |
| `row` | function | `gui/browser_ui.c:6460` | `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...` |
| `row_align_offset` | function | `gui/browser_ui.c:13360` | `static double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` |
| `row_line_slack` | function | `gui/browser_ui.c:13348` | `static double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` |
| `rows` | function | `gui/browser_ui.c:14738` | `* RC_IMAGE rows (see its declaration);` |
| `run` | function | `gui/browser_ui.c:4889` | `* continuation run (block_id < 0 with no block break) deliberately skips reconcile * to stay on the line, and that...` |
| `run_is_content` | function | `gui/browser_ui.c:6007` | `static int run_is_content(const rd_block *bk)` |
| `run_out_of_flow_below` | function | `gui/browser_ui.c:9271` | `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` |
| `run_width_cap` | function | `gui/browser_ui.c:6757` | `static double run_width_cap(const rd_block *b, double avail_w)` |
| `save_current_page` | function | `gui/browser_ui.c:19598` | `static void save_current_page(browser_window *w)` |
| `save_download` | function | `gui/browser_ui.c:19565` | `static void save_download(browser_window *w, const char *url, const char *bytes,                 ...` |
| `saving` | function | `gui/browser_ui.c:23104` | `* disables saving (never clobber);` |
| `schedule_js_tick` | function | `gui/browser_ui.c:2943` | `static void schedule_js_tick(browser_window *w, int next_ms)` |
| `screen_flow_ctx` | struct | `gui/browser_ui.c:16352` | `` |
| `scroll_animate_to` | function | `gui/browser_ui.c:21723` | `static void scroll_animate_to(browser_window *w, double target)` |
| `scroll_animate_to_ms` | function | `gui/browser_ui.c:21705` | `static void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` |
| `scroll_apply_request` | function | `gui/browser_ui.c:18432` | `static int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);` |
| `scroll_goal` | function | `gui/browser_ui.c:21698` | `static double scroll_goal(browser_window *w)` |
| `scroll_line_px` | function | `gui/browser_ui.c:21666` | `static double scroll_line_px(const browser_window *w)` |
| `scroll_max` | function | `gui/browser_ui.c:21671` | `static double scroll_max(const browser_window *w)` |
| `scroll_to_fragment` | function | `gui/browser_ui.c:18521` | `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,    ...` |
| `scroll_to_url_fragment` | function | `gui/browser_ui.c:2752` | `static void scroll_to_url_fragment(browser_window *w);` |
| `scroll_to_url_fragment_inner` | function | `gui/browser_ui.c:18548` | `static void scroll_to_url_fragment_inner(browser_window *w)` |
| `scrollbar_drag_to` | function | `gui/browser_ui.c:3921` | `static void scrollbar_drag_to(browser_window *w)` |
| `scrollbar_metrics` | function | `gui/browser_ui.c:3893` | `static int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,          ...` |
| `seat_caps` | function | `gui/browser_ui.c:22928` | `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)` |
| `seat_name` | function | `gui/browser_ui.c:22939` | `static void seat_name(void *d, struct wl_seat *s, const char *name)` |
| `secure_fetch` | function | `gui/browser_ui.c:2467` | `* through secure_fetch (Zero Trust);` |
| `seed_local_storage` | function | `gui/browser_ui.c:2847` | `static void seed_local_storage(browser_window *w, tab *t, int trusted)` |
| `seed_session_cookies` | function | `gui/browser_ui.c:2823` | `static void seed_session_cookies(tab *t, int trusted, const char *url)` |
| `sees` | function | `gui/browser_ui.c:20946` | `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);` |
| `select_box_width` | function | `gui/browser_ui.c:11971` | `static double select_box_width(double content_w)` |
| `set_cache` | function | `gui/browser_ui.c:1629` | `static void set_cache(browser_window *w, char *html, size_t len, const char *top)` |
| `set_cursor` | function | `gui/browser_ui.c:20306` | `static void set_cursor(browser_window *w, int cur_kind)` |
| `set_doc` | function | `gui/browser_ui.c:1604` | `static void set_doc(browser_window *w, rd_doc *d)` |
| `set_packed_rgba` | function | `gui/browser_ui.c:1435` | `static void set_packed_rgba(cairo_t *cr, int col)` |
| `set_page_url` | function | `gui/browser_ui.c:18732` | `static void set_page_url(browser_window *w, const char *url)` |
| `set_rgb` | function | `gui/browser_ui.c:14097` | `set_rgb(cr, (ui_rgb)` |
| `set_rgb_alpha` | function | `gui/browser_ui.c:4657` | `static void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` |
| `settings_state_of` | function | `gui/browser_ui.c:3278` | `static void settings_state_of(const browser_window *w, stp_state *st)` |
| `sf_ws_url_check` | function | `gui/browser_ui.c:18825` | `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...` |
| `shadow_mask_surface` | function | `gui/browser_ui.c:13512` | `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` |
| `show_busy` | function | `gui/browser_ui.c:3159` | `static void show_busy(browser_window *w)` |
| `show_fetch_error` | function | `gui/browser_ui.c:3168` | `static void show_fetch_error(browser_window *w, const char *url, sf_status ss,                   ...` |
| `site_panel_act` | function | `gui/browser_ui.c:19995` | `static void site_panel_act(browser_window *w, sp_action a)` |
| `site_panel_now` | function | `gui/browser_ui.c:19967` | `static int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` |
| `sites` | function | `gui/browser_ui.c:4641` | `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */     if (wfh != 0u ...` |
| `sized_block_content_w` | function | `gui/browser_ui.c:6532` | `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` |
| `slot` | function | `gui/browser_ui.c:7714` | `* layout slot (item 0 → rightmost, last item → leftmost). */     if (use_flex && cdv.direction ==...` |
| `smaller` | function | `gui/browser_ui.c:4139` | `* size when the content is smaller (height) or wider (min-width);` |
| `smooth_scroll_step` | function | `gui/browser_ui.c:21687` | `static int smooth_scroll_step(browser_window *w)` |
| `spaced` | function | `gui/browser_ui.c:13704` | `* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...` |
| `split3` | function | `gui/browser_ui.c:19061` | `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,              ...` |
| `standalone` | function | `gui/browser_ui.c:11246` | `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...` |
| `started` | function | `gui/browser_ui.c:18489` | `* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...` |
| `startup_abort_release` | function | `gui/browser_ui.c:23058` | `static void startup_abort_release(browser_window *w)` |
| `stop_loading` | function | `gui/browser_ui.c:21306` | `static int stop_loading(browser_window *w)` |
| `strcmp` | function | `gui/browser_ui.c:3437` | `&& strcmp(auth_host_buf, w->auth_host) != 0)` |
| `stream_discard` | function | `gui/browser_ui.c:2392` | `static void stream_discard(browser_window *w)` |
| `stream_progress_cb` | function | `gui/browser_ui.c:2304` | `static void stream_progress_cb(const uint8_t *body, size_t body_len, void *userdata)` |
| `string` | function | `gui/browser_ui.c:2690` | `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...` |
| `struct` | function | `gui/browser_ui.c:7867` | `* struct (0 = auto);` |
| `styled_advance` | function | `gui/browser_ui.c:4719` | `static double styled_advance(cairo_t *cr, const rc_frag *f)` |
| `styled_draw` | function | `gui/browser_ui.c:4741` | `static void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` |
| `stylesheets` | function | `gui/browser_ui.c:2982` | `* External stylesheets (Hito 27) follow the author-styles opt-in -- or the * trusted-host doctrine (Hito 28)...` |
| `sub_defer_item` | struct | `gui/browser_ui.c:473` | `` |
| `sub_defer_root` | function | `gui/browser_ui.c:15754` | `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` |
| `surface_from_pixels` | function | `gui/browser_ui.c:1649` | `static cairo_surface_t *surface_from_pixels(const tab_image *img)` |
| `tab_ctx` | struct | `gui/browser_ui.c:295` | `` |
| `tab_ctx_release` | function | `gui/browser_ui.c:3578` | `static void tab_ctx_release(tab_ctx *c)` |
| `tab_index_of_uid` | function | `gui/browser_ui.c:18935` | `static int tab_index_of_uid(const browser_window *w, uint32_t uid)` |
| `tab_move` | function | `gui/browser_ui.c:3756` | `static void tab_move(browser_window *w, int from, int to)` |
| `tab_new` | function | `gui/browser_ui.c:2763` | `static void tab_new(browser_window *w, const char *url);` |
| `tab_page` | struct | `gui/browser_ui.c:762` | `` |
| `tab_restore` | function | `gui/browser_ui.c:3539` | `static void tab_restore(browser_window *w)` |
| `tab_save` | function | `gui/browser_ui.c:3511` | `static void tab_save(browser_window *w)` |
| `tab_show_ready` | function | `gui/browser_ui.c:3609` | `static void tab_show_ready(browser_window *w)` |
| `tab_switch` | function | `gui/browser_ui.c:3618` | `static void tab_switch(browser_window *w, int idx)` |
| `tab_title` | function | `gui/browser_ui.c:3783` | `static const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` |
| `tab_top_url` | function | `gui/browser_ui.c:18945` | `static const char *tab_top_url(const browser_window *w, int idx)` |
| `tabbar_top` | function | `gui/browser_ui.c:3803` | `static double tabbar_top(const browser_window *w)` |
| `table` | function | `gui/browser_ui.c:6395` | `* synthesised table (no descriptors to disagree) keeps the stamp. */         if (cd != NULL && !c...` |
| `table_box_shrink_width` | function | `gui/browser_ui.c:9220` | `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,   ...` |
| `table_item_slot` | function | `gui/browser_ui.c:7270` | `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` |
| `table_solve` | function | `gui/browser_ui.c:7292` | `static double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,              ...` |
| `text` | function | `gui/browser_ui.c:13629` | `* fill and gradient text (2026-07-19). */ static cairo_pattern_t *bui_linear_grad(double x, doubl...` |
| `text_atom_continues_line` | function | `gui/browser_ui.c:6990` | `static int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)` |
| `the` | function | `gui/browser_ui.c:15413` | `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...` |
| `them` | function | `gui/browser_ui.c:6070` | `* to them (jkanime's badge-only tiles keep their box). */ static int item_root_box_in(const rd_do...` |
| `there` | function | `gui/browser_ui.c:18346` | `* pointer there (the "Sign in with Google" button and the hCaptcha challenge are iframes). * Returns 1 when the...` |
| `toggle` | function | `gui/browser_ui.c:2777` | `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...` |
| `toggle_fullscreen` | function | `gui/browser_ui.c:1301` | `static void toggle_fullscreen(browser_window *w)` |
| `toggle_reader` | function | `gui/browser_ui.c:19831` | `static void toggle_reader(browser_window *w)` |
| `toolbar_top` | function | `gui/browser_ui.c:3810` | `static double toolbar_top(const browser_window *w)` |
| `toplevel_close` | function | `gui/browser_ui.c:20285` | `static void toplevel_close(void *data, struct xdg_toplevel *t)` |
| `toplevel_configure` | function | `gui/browser_ui.c:20263` | `static void toplevel_configure(void *data, struct xdg_toplevel *t,                               ...` |
| `treatment` | function | `gui/browser_ui.c:9461` | `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...` |
| `ui_bg_image` | struct | `gui/browser_ui.c:236` | `` |
| `ui_dump_layout` | function | `gui/browser_ui.c:17738` | `ui_status ui_dump_layout(const rd_doc *doc)` |
| `ui_hot` | type_alias | `gui/browser_ui.c:189` | `typedef int ui_hot;` |
| `ui_image` | struct | `gui/browser_ui.c:222` | `` |
| `ui_input_state` | struct | `gui/browser_ui.c:197` | `` |
| `ui_render_pdf_images` | function | `gui/browser_ui.c:17723` | `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png` | function | `gui/browser_ui.c:17618` | `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` |
| `ui_render_png_frames` | function | `gui/browser_ui.c:17717` | `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png_images` | function | `gui/browser_ui.c:17711` | `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_viewport_w` | function | `gui/browser_ui.c:17198` | `int ui_render_viewport_w(void)` |
| `ui_run_browser` | function | `gui/browser_ui.c:23079` | `ui_status ui_run_browser(const char *start_url_arg)` |
| `ui_set_operator_insecure` | function | `gui/browser_ui.c:1762` | `void ui_set_operator_insecure(int on)` |
| `uid` | type_alias | `gui/browser_ui.c:18241` | `typedef struct frame_tgt { uint32_t uid;` |
| `uitab_close` | function | `gui/browser_ui.c:3688` | `static void uitab_close(browser_window *w, int idx)` |
| `update_hover` | function | `gui/browser_ui.c:20350` | `static void update_hover(browser_window *w)` |
| `update_hover_inner` | function | `gui/browser_ui.c:20356` | `static void update_hover_inner(browser_window *w)` |
| `upstream` | function | `gui/browser_ui.c:13409` | `* upstream (see spec/css.md). */ static void box_path4(cairo_t *cr, double x, double y, double w,...` |
| `url_fragment` | function | `gui/browser_ui.c:18527` | `static const char *url_fragment(const char *url)` |
| `utf8_clen` | function | `gui/browser_ui.c:4666` | `static size_t utf8_clen(const char *s, size_t n)` |
| `v_read` | function | `gui/browser_ui.c:12626` | `static int v_read(int fd, void *buf, size_t n)` |
| `vcl_layout` | function | `gui/browser_ui.c:19385` | `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);` |
| `video_at_point` | function | `gui/browser_ui.c:17958` | `static const char *video_at_point(browser_window *w, double px, double py,                       ...` |
| `video_draw_rect` | function | `gui/browser_ui.c:13210` | `static void video_draw_rect(const browser_window *w, double *x, double *y,                       ...` |
| `video_feed_cancelled` | function | `gui/browser_ui.c:12959` | `static int video_feed_cancelled(void *ctx)` |
| `video_feeder_thread` | function | `gui/browser_ui.c:1294` | `static void *video_feeder_thread(void *arg);` |
| `video_fetch` | function | `gui/browser_ui.c:12980` | `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)` |
| `video_fetch_ex` | function | `gui/browser_ui.c:12965` | `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,           ...` |
| `video_pipeline_down` | function | `gui/browser_ui.c:1296` | `static void video_pipeline_down(browser_window *w);` |
| `video_pipeline_up` | function | `gui/browser_ui.c:13064` | `static int video_pipeline_up(browser_window *w, size_t start_seg)` |
| `video_play` | function | `gui/browser_ui.c:12990` | `static int video_play(browser_window *w, const char *m3u8_url)` |
| `video_position_s` | function | `gui/browser_ui.c:13111` | `static double video_position_s(const browser_window *w)` |
| `video_seek_to` | function | `gui/browser_ui.c:13103` | `static void video_seek_to(browser_window *w, double t)` |
| `video_stop` | function | `gui/browser_ui.c:12805` | `static void video_stop(browser_window *w)` |
| `video_stop` | function | `gui/browser_ui.c:13133` | `* each segment loop so a video_stop() in the main thread (which sets it to 0  * then calls pthrea...` |
| `video_toggle_pause` | function | `gui/browser_ui.c:13118` | `static void video_toggle_pause(browser_window *w)` |
| `way` | function | `gui/browser_ui.c:6505` | `* intrinsic box either way (it does not wrap below its own size). */ static int block_leaves_flow(const rd_doc *doc...` |
| `wc_derive` | function | `gui/browser_ui.c:2810` | `return wc_derive((wc_input)` |
| `width` | function | `gui/browser_ui.c:6615` | `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...` |
| `widths` | function | `gui/browser_ui.c:13975` | `* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight      * per-sid...` |
| `win_act` | struct | `gui/browser_ui.c:611` | `` |
| `win_apply_ops` | function | `gui/browser_ui.c:19007` | `static void win_apply_ops(browser_window *w, const tab_page *page)` |
| `win_apply_ops_as` | function | `gui/browser_ui.c:19092` | `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...` |
| `win_background_ticks` | function | `gui/browser_ui.c:19213` | `static int win_background_ticks(browser_window *w, uint64_t now)` |
| `win_drain` | function | `gui/browser_ui.c:19232` | `static void win_drain(browser_window *w)` |
| `win_enqueue` | function | `gui/browser_ui.c:18951` | `static void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,             ...` |
| `win_enqueue_msg` | function | `gui/browser_ui.c:19076` | `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` |
| `window` | function | `gui/browser_ui.c:2971` | `* first paint and a hung one never holds the window (spec/subreq_async.md). */ gui_net_ctx *nctx = gui_net_ctx_new(w);` |
| `window_url` | function | `gui/browser_ui.c:18984` | `static const char *window_url(const browser_window *w, uint32_t uid)` |
| `wins` | function | `gui/browser_ui.c:8662` | `* content taller than the ratio still wins (min-height:auto). */         if (bx->aspect_num > 0 &...` |
| `wl_array_for_each` | function | `gui/browser_ui.c:20279` | `wl_array_for_each(st, states)` |
| `wm_base_ping` | function | `gui/browser_ui.c:20249` | `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)` |
| `write_doc_pdf` | function | `gui/browser_ui.c:17033` | `static long write_doc_pdf(browser_window *w, const char *path)` |
| `write_doc_png` | function | `gui/browser_ui.c:17384` | `static long write_doc_png(browser_window *w, const char *path)` |
| `write_file_atomic` | function | `gui/browser_ui.c:19543` | `static int write_file_atomic(const char *path, const void *bytes, size_t len)` |
| `ws_apply_ops` | function | `gui/browser_ui.c:18814` | `static void ws_apply_ops(browser_window *w, const tab_page *page)` |
| `x` | function | `gui/browser_ui.c:10226` | `* reported x is already the BORDER x (the §7c.2 rule);` |
| `xdg_surface_configure` | function | `gui/browser_ui.c:20255` | `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `yet` | function | `gui/browser_ui.c:10929` | `* does not carry yet (WPT flex-abspos-staticpos-*). */ static int runs_share_float(const rd_doc *...` |
| `BUI_CHROME_FONT` | macro | `gui/browser_ui_internal.h:127` | `#define BUI_CHROME_FONT` |
| `BUI_CHROME_FONT_SIZE` | macro | `gui/browser_ui_internal.h:128` | `#define BUI_CHROME_FONT_SIZE` |
| `BUI_URL_FONT_SIZE` | macro | `gui/browser_ui_internal.h:129` | `#define BUI_URL_FONT_SIZE` |
| `FREEDOM_BROWSER_UI_INTERNAL_H` | macro | `gui/browser_ui_internal.h:2` | `#define FREEDOM_BROWSER_UI_INTERNAL_H` |
| `UI_FONT_SIZE` | macro | `gui/browser_ui_internal.h:30` | `#define UI_FONT_SIZE` |
| `UI_HEADING_LEVELS` | macro | `gui/browser_ui_internal.h:32` | `#define UI_HEADING_LEVELS` |
| `UI_TEXT_MARGIN` | macro | `gui/browser_ui_internal.h:31` | `#define UI_TEXT_MARGIN` |
| `area` | function | `gui/browser_ui_internal.h:216` | `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...` |
| `b` | type_alias | `gui/browser_ui_internal.h:40` | `typedef struct ui_rgb { double r, g, b;` |
| `body_font` | type_alias | `gui/browser_ui_internal.h:42` | `typedef struct ui_theme { double body_font;` |
| `bui_chrome_font` | function | `gui/browser_ui_internal.h:166` | `void bui_chrome_font(cairo_t *cr, double size);` |
| `bui_chrome_view` | struct | `gui/browser_ui_internal.h:132` | `` |
| `bui_find_view` | struct | `gui/browser_ui_internal.h:151` | `` |
| `bui_link_status_flips` | function | `gui/browser_ui_internal.h:196` | `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);` |
| `bui_menu_view` | struct | `gui/browser_ui_internal.h:202` | `` |
| `bui_paint_chrome` | function | `gui/browser_ui_internal.h:168` | `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);` |
| `bui_paint_findbar` | function | `gui/browser_ui_internal.h:164` | `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);` |
| `bui_paint_link_status` | function | `gui/browser_ui_internal.h:191` | `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...` |
| `bui_paint_menu` | function | `gui/browser_ui_internal.h:211` | `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);` |
| `bui_paint_site_panel` | function | `gui/browser_ui_internal.h:184` | `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);` |
| `bui_paint_video_bar` | function | `gui/browser_ui_internal.h:180` | `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total);` |
| `bui_round_rect` | function | `gui/browser_ui_internal.h:175` | `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `bui_url_index_at` | function | `gui/browser_ui_internal.h:173` | `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);` |
| `bui_url_text_x` | function | `gui/browser_ui_internal.h:171` | `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);` |
| `set_rgb` | function | `gui/browser_ui_internal.h:120` | `void set_rgb(cairo_t *cr, ui_rgb c);` |
| `ui_rgb` | struct | `gui/browser_ui_internal.h:41` | `` |
| `ui_theme` | struct | `gui/browser_ui_internal.h:43` | `` |
| `ui_theme_mode` | enum | `gui/browser_ui_internal.h:107` | `` |
| `BUI_DISABLED` | macro | `gui/bui_chrome.c:30` | `#define BUI_DISABLED` |
| `BUI_FOCUS_RING` | macro | `gui/bui_chrome.c:28` | `#define BUI_FOCUS_RING` |
| `BUI_ICON_LINE` | macro | `gui/bui_chrome.c:19` | `#define BUI_ICON_LINE` |
| `BUI_INACTIVE_TEXT` | macro | `gui/bui_chrome.c:29` | `#define BUI_INACTIVE_TEXT` |
| `BUI_LS_FONT` | macro | `gui/bui_chrome.c:962` | `#define BUI_LS_FONT` |

Next: [SYMBOLS_p3.md](SYMBOLS_p3.md)
