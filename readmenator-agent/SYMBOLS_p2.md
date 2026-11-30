# Symbols (page 2 of 19)
Previous: [SYMBOLS.md](SYMBOLS.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `h` | type_alias | `gui/browser_ui.c:3941` | `typedef struct rc_box { double x, top, w, h;` |
| `handle_key_press` | function | `gui/browser_ui.c:21348` | `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,              ...` |
| `have` | function | `gui/browser_ui.c:11011` | `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...` |
| `hb_is_allowlisted` | function | `gui/browser_ui.c:2060` | `&& hb_is_allowlisted(w->hosts, ihost);` |
| `history_step` | function | `gui/browser_ui.c:18205` | `static void history_step(browser_window *w, int steps)` |
| `hit_cursor` | function | `gui/browser_ui.c:17661` | `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_href` | function | `gui/browser_ui.c:17530` | `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_layout` | function | `gui/browser_ui.c:17443` | `static const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,             ...` |
| `hit_layout_done` | function | `gui/browser_ui.c:17453` | `static void hit_layout_done(rc_layout *own, int owned)` |
| `hit_layout_rows` | function | `gui/browser_ui.c:17470` | `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double px, double py,    ...` |
| `hit_node` | function | `gui/browser_ui.c:17741` | `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)` |
| `hit_scroll` | function | `gui/browser_ui.c:17459` | `static double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` |
| `hit_text_frags` | function | `gui/browser_ui.c:17509` | `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,     ...` |
| `host_from_url` | function | `gui/browser_ui.c:1198` | `static int host_from_url(const char *url, char *out, size_t outsz)` |
| `hot_actionable` | function | `gui/browser_ui.c:3820` | `static int hot_actionable(const browser_window *w, ui_hot hot)` |
| `html_center_offset` | function | `gui/browser_ui.c:3710` | `static double html_center_offset(const browser_window *w)` |
| `ibx_advance` | function | `gui/browser_ui.c:5052` | `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` |
| `identically` | function | `gui/browser_ui.c:14022` | `* and the PDF exporter so both render identically (same fonts, colours, emphasis, * links and backgrounds). band_w...` |
| `identity_load` | function | `gui/browser_ui.c:3096` | `static void identity_load(browser_window *w)` |
| `image_display_size` | function | `gui/browser_ui.c:1406` | `static int image_display_size(const browser_window *w, const rd_block *blk,                      ...` |
| `img_css_h` | function | `gui/browser_ui.c:1582` | `static uint32_t img_css_h(const tab_image *img)` |
| `img_css_w` | function | `gui/browser_ui.c:1581` | `static uint32_t img_css_w(const tab_image *img)` |
| `in` | function | `gui/browser_ui.c:17385` | `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);` |
| `init_net_config` | function | `gui/browser_ui.c:1173` | `static void init_net_config(browser_window *w)` |
| `inline` | function | `gui/browser_ui.c:10976` | `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...` |
| `inlines` | function | `gui/browser_ui.c:5426` | `* next run may also be a replaced element without its own break: consecutive  * atomic inlines (`...` |
| `input_box_width` | function | `gui/browser_ui.c:11753` | `static double input_box_width(double content_w)` |
| `input_inline_eligible` | function | `gui/browser_ui.c:5345` | `static int input_inline_eligible(const rd_block *b)` |
| `input_inline_size` | function | `gui/browser_ui.c:5359` | `static int input_inline_size(cairo_t *cr, const ui_theme *th, const rd_block *b,                 ...` |
| `input_is_editable` | function | `gui/browser_ui.c:1257` | `static int input_is_editable(int input_type)` |
| `input_is_interactive` | function | `gui/browser_ui.c:1251` | `static int input_is_interactive(int input_type)` |
| `insert_pasted_text` | function | `gui/browser_ui.c:20961` | `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` |
| `inside` | function | `gui/browser_ui.c:6380` | `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per  * entry, mea...` |
| `is_frame_href` | function | `gui/browser_ui.c:2481` | `static int is_frame_href(const char *href)` |
| `is_http_url` | function | `gui/browser_ui.c:1187` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `gui/browser_ui.c:1183` | `static int is_https_url(const char *s)` |
| `it` | function | `gui/browser_ui.c:6816` | `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);` |
| `item_at_level` | function | `gui/browser_ui.c:6855` | `static int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` |
| `item_declared_basis` | function | `gui/browser_ui.c:6614` | `static double item_declared_basis(const rd_doc *doc, const item_sides *sd,                       ...` |
| `item_inner_inset` | function | `gui/browser_ui.c:6528` | `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)` |
| `item_root_box` | function | `gui/browser_ui.c:5922` | `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` |
| `item_root_box_pass` | function | `gui/browser_ui.c:5848` | `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,                 ...` |
| `item_sides` | struct | `gui/browser_ui.c:6021` | `` |
| `item_sides_at_level` | function | `gui/browser_ui.c:6118` | `static item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,  ...` |
| `item_sides_at_level_raw` | function | `gui/browser_ui.c:6137` | `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,               ...` |
| `item_vmargins` | function | `gui/browser_ui.c:7020` | `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,           ...` |
| `items` | function | `gui/browser_ui.c:8180` | `* items (Flexbox 4.2);` |
| `itself` | function | `gui/browser_ui.c:5930` | `* STRETCH itself (box_tree fills the line with it). */ static int css_align_to_bt(int align_kw)` |
| `js_same_doc_fragment` | function | `gui/browser_ui.c:2633` | `static const char *js_same_doc_fragment(browser_window *w, const tab_page *p);` |
| `key` | type_alias | `gui/browser_ui.c:9565` | `typedef struct rc_defer_col { int key;` |
| `key` | function | `gui/browser_ui.c:10974` | `* founders splits by key (stories, rail, footer nav each take * their column);` |
| `key_is_repeatable` | function | `gui/browser_ui.c:21737` | `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` |
| `key_repeat_arm` | function | `gui/browser_ui.c:21753` | `static void key_repeat_arm(browser_window *w, uint32_t key)` |
| `key_repeat_fire` | function | `gui/browser_ui.c:21777` | `static void key_repeat_fire(browser_window *w)` |
| `key_repeat_stop` | function | `gui/browser_ui.c:21766` | `static void key_repeat_stop(browser_window *w)` |
| `key_sym_to_js_key` | function | `gui/browser_ui.c:21109` | `static const char *key_sym_to_js_key(xkb_keysym_t sym)` |
| `key_sym_to_keycode` | function | `gui/browser_ui.c:21135` | `static int key_sym_to_keycode(xkb_keysym_t sym)` |
| `keyboard_enter` | function | `gui/browser_ui.c:21094` | `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,                         ...` |
| `keyboard_key` | function | `gui/browser_ui.c:21791` | `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,                   ...` |
| `keyboard_keymap` | function | `gui/browser_ui.c:21073` | `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,                             uint...` |
| `keyboard_leave` | function | `gui/browser_ui.c:21101` | `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)` |
| `keyboard_modifiers` | function | `gui/browser_ui.c:21831` | `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,                  ...` |
| `keyboard_repeat_info` | function | `gui/browser_ui.c:21840` | `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)` |
| `kind` | type_alias | `gui/browser_ui.c:3917` | `typedef struct rc_row { rc_rowkind kind;` |
| `landed` | function | `gui/browser_ui.c:387` | `* yet when the document landed (spec/anchor.md);` |
| `layer` | function | `gui/browser_ui.c:13720` | `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...` |
| `layout` | function | `gui/browser_ui.c:6701` | `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...` |
| `layout_cache_free` | function | `gui/browser_ui.c:16522` | `static void layout_cache_free(browser_window *w)` |
| `layout_container` | function | `gui/browser_ui.c:7348` | `static void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,                 ...` |
| `layout_diff` | function | `gui/browser_ui.c:16441` | `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` |
| `layout_doc` | function | `gui/browser_ui.c:10730` | `static void layout_doc(cairo_t *cr, const browser_window *w, double content_w,                   ...` |
| `layout_float_band` | function | `gui/browser_ui.c:10229` | `static void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,                ...` |
| `layout_for_frame` | function | `gui/browser_ui.c:16481` | `static rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,             ...` |
| `layout_key_build` | function | `gui/browser_ui.c:16397` | `static void layout_key_build(const browser_window *w, double content_w, double content_h,        ...` |
| `lazy_load_one` | function | `gui/browser_ui.c:16285` | `static void lazy_load_one(browser_window *w, ui_image *slot, const rd_block *b)` |
| `lazy_slot` | function | `gui/browser_ui.c:16274` | `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)` |
| `leave_inline_box` | function | `gui/browser_ui.c:4726` | `static void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)` |
| `limits` | function | `gui/browser_ui.c:15292` | `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box  * grouped this w...` |
| `line` | function | `gui/browser_ui.c:5131` | `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...` |
| `line_limit` | function | `gui/browser_ui.c:4370` | `static double line_limit(const rc_state *s, double content_w)` |
| `lines_at` | function | `gui/browser_ui.c:6489` | `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,                 ...` |
| `link_at_point` | function | `gui/browser_ui.c:17537` | `static const char *link_at_point(browser_window *w, double px, double py)` |
| `list_append_host` | function | `gui/browser_ui.c:915` | `static int list_append_host(const char *filename, const char *host)` |
| `live_frame_view` | function | `gui/browser_ui.c:17105` | `static const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,       ...` |
| `ln` | type_alias | `gui/browser_ui.c:1747` | `typedef struct gui_sub_prep { ln_result ln;` |
| `load` | function | `gui/browser_ui.c:18035` | `* without a load (spec/anchor.md);` |
| `load_current` | function | `gui/browser_ui.c:20311` | `static void load_current(browser_window *w)` |
| `load_favorites` | function | `gui/browser_ui.c:1034` | `static void load_favorites(browser_window *w)` |
| `load_images` | function | `gui/browser_ui.c:2487` | `static void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,      ...` |
| `load_lazy_bg_images` | function | `gui/browser_ui.c:16341` | `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,            ...` |
| `load_requests_reset` | function | `gui/browser_ui.c:1556` | `static void load_requests_reset(browser_window *w)` |
| `load_settings_page` | function | `gui/browser_ui.c:3163` | `static void load_settings_page(browser_window *w, const char *query, double keep_scroll)` |
| `loop` | function | `gui/browser_ui.c:20952` | `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...` |
| `made` | function | `gui/browser_ui.c:15102` | `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...` |
| `main` | function | `gui/browser_ui.c:576` | `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...` |
| `make_slot` | function | `gui/browser_ui.c:761` | `static int make_slot(browser_window *w, int i, size_t size, int stride)` |
| `margin` | function | `gui/browser_ui.c:11474` | `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...` |
| `measure_item_content_w` | function | `gui/browser_ui.c:6555` | `static double measure_item_content_w(cairo_t *cr, const browser_window *w,                       ...` |
| `measure_item_w_at` | function | `gui/browser_ui.c:6396` | `static double measure_item_w_at(cairo_t *cr, const browser_window *w,                            ...` |
| `memory` | function | `gui/browser_ui.c:18386` | `* memory (the href pointer, not its contents, was all the old code preserved). */ static void dis...` |
| `menu_activate` | function | `gui/browser_ui.c:18882` | `static void menu_activate(browser_window *w, int row, am_part part)` |
| `menu_checked_bits` | function | `gui/browser_ui.c:18868` | `static unsigned menu_checked_bits(const browser_window *w)` |
| `menu_layout_of` | function | `gui/browser_ui.c:3832` | `static am_layout menu_layout_of(const browser_window *w)` |
| `mime_is_text` | function | `gui/browser_ui.c:20779` | `static int mime_is_text(const char *mime)` |
| `moves` | function | `gui/browser_ui.c:22146` | `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...` |
| `mr` | type_alias | `gui/browser_ui.c:6021` | `typedef struct item_sides { double ml, mr;` |
| `multicol_fragment` | function | `gui/browser_ui.c:8363` | `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);` |
| `nav_supersede` | function | `gui/browser_ui.c:2338` | `static void nav_supersede(browser_window *w)` |
| `navigate_fragment` | function | `gui/browser_ui.c:17986` | `static void navigate_fragment(browser_window *w, const char *fragment)` |
| `navigate_fragment_ex` | function | `gui/browser_ui.c:17960` | `static void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` |
| `nested_cont_basis` | function | `gui/browser_ui.c:6633` | `static double nested_cont_basis(cairo_t *cr, const browser_window *w,                            ...` |
| `nested_stop` | function | `gui/browser_ui.c:9040` | `static int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` |
| `nested_wrap_inset` | function | `gui/browser_ui.c:6078` | `static double nested_wrap_inset(const rd_doc *doc, int child_cid, int item_box)` |
| `net_ctx_lock` | function | `gui/browser_ui.c:1870` | `static void net_ctx_lock(browser_window *w)` |
| `net_ctx_unlock` | function | `gui/browser_ui.c:1871` | `static void net_ctx_unlock(browser_window *w)` |
| `node` | type_alias | `gui/browser_ui.c:17735` | `typedef struct frag_hit { dom_node_id node;` |
| `node_at_point` | function | `gui/browser_ui.c:17709` | `static dom_node_id node_at_point(browser_window *w, double px, double py)` |
| `now_ms` | function | `gui/browser_ui.c:169` | `static uint64_t now_ms(void)` |
| `omni_refresh` | function | `gui/browser_ui.c:1071` | `static void omni_refresh(browser_window *w)` |
| `on_tab_async` | function | `gui/browser_ui.c:18358` | `static void on_tab_async(browser_window *w)` |
| `once` | function | `gui/browser_ui.c:16340` | `* box the layout never placed loads at once (fail open);` |
| `one` | function | `gui/browser_ui.c:11649` | `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...` |
| `only` | function | `gui/browser_ui.c:1923` | `* Trusted pages only (untrusted CSS is still applied by the worker, but its * fonts never reach the parent...` |
| `oof_static_xy` | function | `gui/browser_ui.c:9387` | `static void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,               ...` |
| `open_line` | function | `gui/browser_ui.c:4878` | `static void open_line(rc_layout *L, rc_state *s)` |
| `open_line_height` | function | `gui/browser_ui.c:4863` | `static double open_line_height(const rc_state *s, const ui_theme *th)` |
| `open_link_background` | function | `gui/browser_ui.c:18059` | `static void open_link_background(browser_window *w, const char *href)` |
| `open_site_panel` | function | `gui/browser_ui.c:18860` | `static void open_site_panel(browser_window *w)` |
| `origin` | function | `gui/browser_ui.c:17299` | `* top_url is the page origin (https or file://);` |
| `ov_box_bounds` | function | `gui/browser_ui.c:14490` | `static int ov_box_bounds(const rc_layout *L, int bid, rc_box *out)` |
| `ov_box_clips` | function | `gui/browser_ui.c:14457` | `static int ov_box_clips(const pv_box_def *d)` |
| `ov_collect_chain` | function | `gui/browser_ui.c:14464` | `static int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap)` |
| `ov_content_rect` | function | `gui/browser_ui.c:14516` | `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,                             do...` |
| `overflow` | function | `gui/browser_ui.c:15451` | `* adding two of them in int was signed overflow (UB, found by UBSan). */ double ox = left + bx->x +...` |
| `own` | function | `gui/browser_ui.c:8098` | `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...` |
| `page` | function | `gui/browser_ui.c:11532` | `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no  * in-flo...` |
| `page_gutter` | function | `gui/browser_ui.c:3648` | `static double page_gutter(const browser_window *w);` |
| `page_host_allowlisted` | function | `gui/browser_ui.c:1688` | `static int page_host_allowlisted(const browser_window *w)` |
| `page_identity` | function | `gui/browser_ui.c:18972` | `static chl_identity page_identity(const browser_window *w)` |
| `page_js_host_allowlisted` | function | `gui/browser_ui.c:2668` | `static int page_js_host_allowlisted(const browser_window *w)` |
| `page_render_caps` | function | `gui/browser_ui.c:18270` | `static rdp_caps page_render_caps(const browser_window *w)` |
| `page_side` | function | `gui/browser_ui.c:3680` | `static double page_side(const browser_window *w, int side)` |
| `page_trusted` | function | `gui/browser_ui.c:1742` | `static int page_trusted(const browser_window *w);` |
| `page_wc` | function | `gui/browser_ui.c:2689` | `static wc_caps page_wc(const browser_window *w)` |
| `paint` | function | `gui/browser_ui.c:19106` | `static void paint(browser_window *w)` |
| `paint_bg_layer` | function | `gui/browser_ui.c:13530` | `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,                ...` |
| `paint_box_and_direct_rows` | function | `gui/browser_ui.c:15402` | `static void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,        ...` |
| `paint_box_decoration` | function | `gui/browser_ui.c:13650` | `static void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,            ...` |
| `paint_box_decoration_grouped` | function | `gui/browser_ui.c:15361` | `static void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,                         ...` |
| `paint_box_shadow_layer` | function | `gui/browser_ui.c:13345` | `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,          ...` |
| `paint_chrome` | function | `gui/browser_ui.c:19044` | `static void paint_chrome(cairo_t *cr, browser_window *w)` |
| `paint_content_row` | function | `gui/browser_ui.c:14237` | `static void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,                ...` |
| `paint_content_row_ex` | function | `gui/browser_ui.c:14243` | `static void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,             ...` |
| `paint_deco_line` | function | `gui/browser_ui.c:13975` | `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,                        ...` |
| `paint_gradient_fill` | function | `gui/browser_ui.c:13576` | `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,               ...` |
| `paint_gradient_tiled` | function | `gui/browser_ui.c:13623` | `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,              ...` |
| `paint_inline_replaced` | function | `gui/browser_ui.c:14059` | `static void paint_inline_replaced(cairo_t *cr, browser_window *w,                                ...` |
| `paint_nested_children` | function | `gui/browser_ui.c:15827` | `static void paint_nested_children(cairo_t *cr, browser_window *w,                                ...` |
| `paint_oof_sub` | function | `gui/browser_ui.c:15544` | `static void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,                 ...` |
| `paint_owned_negz` | function | `gui/browser_ui.c:15811` | `static void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,          ...` |
| `paint_png_deferred` | function | `gui/browser_ui.c:16950` | `static void paint_png_deferred(void *ctx, int root)` |
| `paint_png_inflow` | function | `gui/browser_ui.c:16913` | `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` |
| `paint_positioned_layer` | function | `gui/browser_ui.c:15980` | `static void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,           ...` |
| `paint_positioned_one` | function | `gui/browser_ui.c:15582` | `static void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,             ...` |
| `paint_screen_deferred` | function | `gui/browser_ui.c:16376` | `static void paint_screen_deferred(void *ctx, int root)` |
| `paint_screen_inflow` | function | `gui/browser_ui.c:16140` | `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` |
| `paint_structured` | function | `gui/browser_ui.c:16552` | `static void paint_structured(cairo_t *cr, browser_window *w, double content_top,                 ...` |
| `paint_svg_at` | function | `gui/browser_ui.c:14030` | `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,                          doub...` |
| `paint_video_row` | function | `gui/browser_ui.c:13063` | `static void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,                 ...` |
| `path` | function | `gui/browser_ui.c:9550` | `* overflow degrades to the old inline path (fail-open: content overlaps or * stacks instead of vanishing). With no...` |
| `pinned_dy` | function | `gui/browser_ui.c:15540` | `static double pinned_dy(const browser_window *w, int box_index)` |
| `pinned_dy_at` | function | `gui/browser_ui.c:15535` | `static double pinned_dy_at(const browser_window *w, int box_index, double pin)` |
| `pl` | type_alias | `gui/browser_ui.c:1329` | `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;` |
| `place_inline_replaced` | function | `gui/browser_ui.c:5463` | `static int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,     ...` |
| `placeholder_display_size` | function | `gui/browser_ui.c:1482` | `static int placeholder_display_size(const rd_block *blk, double box_w,                           ...` |
| `png_flow_ctx` | struct | `gui/browser_ui.c:16900` | `` |
| `position_boxes` | function | `gui/browser_ui.c:11557` | `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,               ...` |
| `position_doc` | function | `gui/browser_ui.c:11551` | `static void position_doc(cairo_t *cr, const browser_window *w, double content_w,                 ...` |
| `prepare_fetch` | function | `gui/browser_ui.c:2110` | `static int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,                     ...` |
| `proceed` | function | `gui/browser_ui.c:2107` | `* may proceed (cfg and pr->allowlisted are then set);` |
| `produced` | function | `gui/browser_ui.c:5031` | `* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target...` |
| `profile_sync` | function | `gui/browser_ui.c:1102` | `static void profile_sync(browser_window *w)` |
| `proxy` | function | `gui/browser_ui.c:1170` | `* and enable each proxy ("1" => the default port);` |
| `proxy_addr_from_env` | function | `gui/browser_ui.c:1159` | `static int proxy_addr_from_env(const char *envname, const char *deflt,                           ...` |
| `ptr_axis` | function | `gui/browser_ui.c:20712` | `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,                      uint32...` |
| `ptr_axis_discrete` | function | `gui/browser_ui.c:20760` | `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)` |
| `ptr_axis_source` | function | `gui/browser_ui.c:20751` | `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` |
| `ptr_axis_stop` | function | `gui/browser_ui.c:20756` | `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)` |
| `ptr_button` | function | `gui/browser_ui.c:20371` | `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,               ...` |
| `ptr_enter` | function | `gui/browser_ui.c:20234` | `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,                       struct wl_...` |
| `ptr_frame` | function | `gui/browser_ui.c:20745` | `static void ptr_frame(void *d, struct wl_pointer *p)` |
| `ptr_leave` | function | `gui/browser_ui.c:20252` | `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)` |
| `ptr_motion` | function | `gui/browser_ui.c:20269` | `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)` |
| `publish_geometry` | function | `gui/browser_ui.c:15906` | `static void publish_geometry(browser_window *w, const rc_layout *L, double left,                 ...` |
| `rc_add_box` | function | `gui/browser_ui.c:4398` | `static rc_box *rc_add_box(rc_layout *L)` |
| `rc_add_frag` | function | `gui/browser_ui.c:4410` | `static rc_frag *rc_add_frag(rc_layout *L)` |
| `rc_add_row` | function | `gui/browser_ui.c:4425` | `static rc_row *rc_add_row(rc_layout *L)` |
| `rc_box` | struct | `gui/browser_ui.c:3941` | `` |
| `rc_box_context` | function | `gui/browser_ui.c:8600` | `static void rc_box_context(const rc_state *s, double content_w,                            double...` |
| `rc_box_copy_decoration` | function | `gui/browser_ui.c:5961` | `static void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` |
| `rc_box_is_open` | function | `gui/browser_ui.c:9414` | `static int rc_box_is_open(const rc_state *s, int bid)` |
| `rc_defer` | struct | `gui/browser_ui.c:9572` | `` |
| `rc_defer_col` | struct | `gui/browser_ui.c:9565` | `` |
| `rc_ext` | struct | `gui/browser_ui.c:4899` | `` |
| `rc_float_bottom` | function | `gui/browser_ui.c:4283` | `static double rc_float_bottom(const rc_state *s)` |
| `rc_float_clear` | function | `gui/browser_ui.c:4292` | `static void rc_float_clear(rc_state *s)` |
| `rc_float_fit_line` | function | `gui/browser_ui.c:4351` | `static void rc_float_fit_line(rc_state *s, double line_h)` |
| `rc_float_refresh` | function | `gui/browser_ui.c:4305` | `static void rc_float_refresh(rc_state *s, double line_h)` |
| `rc_frag` | struct | `gui/browser_ui.c:3851` | `` |
| `rc_free` | function | `gui/browser_ui.c:4378` | `static void rc_free(rc_layout *L)` |
| `rc_ibox` | struct | `gui/browser_ui.c:4139` | `` |
| `rc_layout` | struct | `gui/browser_ui.c:4018` | `` |
| `rc_oof_sub` | struct | `gui/browser_ui.c:4005` | `` |
| `rc_oof_sub` | struct | `gui/browser_ui.c:4076` | `` |
| `rc_open_box` | struct | `gui/browser_ui.c:4086` | `` |
| `rc_row` | struct | `gui/browser_ui.c:3918` | `` |
| `rc_rowkind` | enum | `gui/browser_ui.c:3916` | `` |
| `rc_state` | struct | `gui/browser_ui.c:4184` | `` |
| `rc_table_ctx` | struct | `gui/browser_ui.c:4009` | `` |
| `rd_build` | function | `gui/browser_ui.c:12196` | `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...` |
| `read_file` | function | `gui/browser_ui.c:805` | `static char *read_file(const char *path, size_t *out_len)` |
| `rebuild_inputs` | function | `gui/browser_ui.c:1505` | `static void rebuild_inputs(browser_window *w)` |
| `reconcile_boxes` | function | `gui/browser_ui.c:9339` | `static void reconcile_boxes(cairo_t *cr, const browser_window *w,                             rc_...` |
| `reconcile_boxes_below` | function | `gui/browser_ui.c:9189` | `static void reconcile_boxes_below(cairo_t *cr, const browser_window *w,                          ...` |
| `rect` | function | `gui/browser_ui.c:13418` | `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...` |
| `redraw` | function | `gui/browser_ui.c:19211` | `static void redraw(browser_window *w)` |
| `redraws` | function | `gui/browser_ui.c:22133` | `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...` |
| `reference` | function | `gui/browser_ui.c:18013` | `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:  * hostile content...` |
| `refresh_fragment_target` | function | `gui/browser_ui.c:18246` | `static void refresh_fragment_target(browser_window *w)` |
| `refresh_frame_images` | function | `gui/browser_ui.c:17168` | `static void refresh_frame_images(browser_window *w)` |
| `registry_global` | function | `gui/browser_ui.c:21877` | `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,                  ...` |
| `registry_remove` | function | `gui/browser_ui.c:21899` | `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)` |
| `reload_host_list` | function | `gui/browser_ui.c:949` | `static void reload_host_list(browser_window *w, int sel)` |
| `remember_visit` | function | `gui/browser_ui.c:1119` | `static void remember_visit(browser_window *w, const char *url)` |
| `render_current` | function | `gui/browser_ui.c:3013` | `static void render_current(browser_window *w)` |
| `render_current_ex` | function | `gui/browser_ui.c:2819` | `static void render_current_ex(browser_window *w, int allow_js_nav)` |
| `render_doc_images` | function | `gui/browser_ui.c:17303` | `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,               ...` |
| `render_frame_surface` | function | `gui/browser_ui.c:17062` | `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,      ...` |
| `reopen_closed_tab` | function | `gui/browser_ui.c:18853` | `static void reopen_closed_tab(browser_window *w)` |
| `repl_edges` | struct | `gui/browser_ui.c:1329` | `` |
| `repl_edges_x` | function | `gui/browser_ui.c:1360` | `static double repl_edges_x(const repl_edges *e)` |
| `repl_edges_y` | function | `gui/browser_ui.c:1364` | `static double repl_edges_y(const repl_edges *e)` |
| `replaced_current_color` | function | `gui/browser_ui.c:14050` | `static int replaced_current_color(const browser_window *w, const rd_block *blk)` |
| `replaced_edges` | function | `gui/browser_ui.c:1336` | `static repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)` |
| `replaced_inline_size` | function | `gui/browser_ui.c:5381` | `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `replaced_is_inline_level` | function | `gui/browser_ui.c:5413` | `static int replaced_is_inline_level(const rc_state *s, const rd_block *b)` |
| `resizes` | function | `gui/browser_ui.c:19282` | `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);` |
| `resolve` | function | `gui/browser_ui.c:3335` | `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...` |
| `resolve_box_cursor` | function | `gui/browser_ui.c:17631` | `static int resolve_box_cursor(const rd_doc *doc, int block_id)` |
| `root_cont_in` | function | `gui/browser_ui.c:6931` | `static int root_cont_in(const rd_doc *doc, int cid, int float_box)` |
| `root_cont_of` | function | `gui/browser_ui.c:6903` | `static int root_cont_of(const rd_doc *doc, int cid)` |
| `row` | function | `gui/browser_ui.c:6291` | `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...` |
| `row_align_offset` | function | `gui/browser_ui.c:13153` | `static double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` |
| `row_line_slack` | function | `gui/browser_ui.c:13141` | `static double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` |
| `rows` | function | `gui/browser_ui.c:14531` | `* RC_IMAGE rows (see its declaration);` |
| `run` | function | `gui/browser_ui.c:4720` | `* continuation run (block_id < 0 with no block break) deliberately skips reconcile * to stay on the line, and that...` |
| `run_is_content` | function | `gui/browser_ui.c:5838` | `static int run_is_content(const rd_block *bk)` |
| `run_width_cap` | function | `gui/browser_ui.c:6588` | `static double run_width_cap(const rd_block *b, double avail_w)` |
| `save_current_page` | function | `gui/browser_ui.c:18609` | `static void save_current_page(browser_window *w)` |
| `save_download` | function | `gui/browser_ui.c:18576` | `static void save_download(browser_window *w, const char *url, const char *bytes,                 ...` |
| `saving` | function | `gui/browser_ui.c:22027` | `* disables saving (never clobber);` |
| `schedule_js_tick` | function | `gui/browser_ui.c:2809` | `static void schedule_js_tick(browser_window *w, int next_ms)` |
| `screen_flow_ctx` | struct | `gui/browser_ui.c:16038` | `` |
| `scroll_animate_to` | function | `gui/browser_ui.c:20708` | `static void scroll_animate_to(browser_window *w, double target)` |
| `scroll_animate_to_ms` | function | `gui/browser_ui.c:20690` | `static void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` |
| `scroll_apply_request` | function | `gui/browser_ui.c:17782` | `static int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);` |
| `scroll_goal` | function | `gui/browser_ui.c:20683` | `static double scroll_goal(browser_window *w)` |
| `scroll_line_px` | function | `gui/browser_ui.c:20651` | `static double scroll_line_px(const browser_window *w)` |
| `scroll_max` | function | `gui/browser_ui.c:20656` | `static double scroll_max(const browser_window *w)` |
| `scroll_to_fragment` | function | `gui/browser_ui.c:17871` | `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,    ...` |
| `scroll_to_url_fragment` | function | `gui/browser_ui.c:2632` | `static void scroll_to_url_fragment(browser_window *w);` |
| `scroll_to_url_fragment_inner` | function | `gui/browser_ui.c:17898` | `static void scroll_to_url_fragment_inner(browser_window *w)` |
| `scrollbar_drag_to` | function | `gui/browser_ui.c:3752` | `static void scrollbar_drag_to(browser_window *w)` |
| `scrollbar_metrics` | function | `gui/browser_ui.c:3724` | `static int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,          ...` |
| `seat_caps` | function | `gui/browser_ui.c:21859` | `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)` |
| `seat_name` | function | `gui/browser_ui.c:21870` | `static void seat_name(void *d, struct wl_seat *s, const char *name)` |
| `secure_fetch` | function | `gui/browser_ui.c:2402` | `* through secure_fetch (Zero Trust);` |
| `seed_local_storage` | function | `gui/browser_ui.c:2727` | `static void seed_local_storage(browser_window *w, tab *t, int trusted)` |
| `seed_session_cookies` | function | `gui/browser_ui.c:2703` | `static void seed_session_cookies(tab *t, int trusted, const char *url)` |
| `sees` | function | `gui/browser_ui.c:19941` | `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);` |
| `select_box_width` | function | `gui/browser_ui.c:11757` | `static double select_box_width(double content_w)` |
| `set_cache` | function | `gui/browser_ui.c:1564` | `static void set_cache(browser_window *w, char *html, size_t len, const char *top)` |
| `set_cursor` | function | `gui/browser_ui.c:19317` | `static void set_cursor(browser_window *w, int cur_kind)` |
| `set_doc` | function | `gui/browser_ui.c:1539` | `static void set_doc(browser_window *w, rd_doc *d)` |
| `set_packed_rgba` | function | `gui/browser_ui.c:1370` | `static void set_packed_rgba(cairo_t *cr, int col)` |
| `set_page_url` | function | `gui/browser_ui.c:18082` | `static void set_page_url(browser_window *w, const char *url)` |
| `set_rgb` | function | `gui/browser_ui.c:13890` | `set_rgb(cr, (ui_rgb)` |
| `set_rgb_alpha` | function | `gui/browser_ui.c:4488` | `static void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` |
| `settings_state_of` | function | `gui/browser_ui.c:3139` | `static void settings_state_of(const browser_window *w, stp_state *st)` |
| `sf_ws_url_check` | function | `gui/browser_ui.c:18166` | `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...` |
| `shadow_mask_surface` | function | `gui/browser_ui.c:13305` | `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` |
| `show_busy` | function | `gui/browser_ui.c:3020` | `static void show_busy(browser_window *w)` |
| `show_fetch_error` | function | `gui/browser_ui.c:3029` | `static void show_fetch_error(browser_window *w, const char *url, sf_status ss,                   ...` |
| `site_panel_act` | function | `gui/browser_ui.c:19006` | `static void site_panel_act(browser_window *w, sp_action a)` |
| `site_panel_now` | function | `gui/browser_ui.c:18978` | `static int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` |
| `sites` | function | `gui/browser_ui.c:4472` | `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */     if (wfh != 0u ...` |
| `sized_block_content_w` | function | `gui/browser_ui.c:6363` | `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` |
| `slot` | function | `gui/browser_ui.c:7545` | `* layout slot (item 0 → rightmost, last item → leftmost). */     if (use_flex && cdv.direction ==...` |
| `smaller` | function | `gui/browser_ui.c:3970` | `* size when the content is smaller (height) or wider (min-width);` |
| `smooth_scroll_step` | function | `gui/browser_ui.c:20672` | `static int smooth_scroll_step(browser_window *w)` |
| `spaced` | function | `gui/browser_ui.c:13497` | `* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...` |
| `standalone` | function | `gui/browser_ui.c:11032` | `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...` |
| `started` | function | `gui/browser_ui.c:17839` | `* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...` |
| `startup_abort_release` | function | `gui/browser_ui.c:21981` | `static void startup_abort_release(browser_window *w)` |
| `stop_loading` | function | `gui/browser_ui.c:20298` | `static int stop_loading(browser_window *w)` |
| `strcmp` | function | `gui/browser_ui.c:3298` | `&& strcmp(auth_host_buf, w->auth_host) != 0)` |
| `stream_discard` | function | `gui/browser_ui.c:2327` | `static void stream_discard(browser_window *w)` |
| `stream_progress_cb` | function | `gui/browser_ui.c:2239` | `static void stream_progress_cb(const uint8_t *body, size_t body_len, void *userdata)` |
| `string` | function | `gui/browser_ui.c:2570` | `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...` |
| `struct` | function | `gui/browser_ui.c:7698` | `* struct (0 = auto);` |
| `styled_advance` | function | `gui/browser_ui.c:4550` | `static double styled_advance(cairo_t *cr, const rc_frag *f)` |
| `styled_draw` | function | `gui/browser_ui.c:4572` | `static void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` |
| `stylesheets` | function | `gui/browser_ui.c:2846` | `* External stylesheets (Hito 27) follow the author-styles opt-in -- or the * trusted-host doctrine (Hito 28)...` |
| `surface_from_pixels` | function | `gui/browser_ui.c:1584` | `static cairo_surface_t *surface_from_pixels(const tab_image *img)` |
| `tab_ctx` | struct | `gui/browser_ui.c:249` | `` |
| `tab_ctx_release` | function | `gui/browser_ui.c:3432` | `static void tab_ctx_release(tab_ctx *c)` |
| `tab_move` | function | `gui/browser_ui.c:3587` | `static void tab_move(browser_window *w, int from, int to)` |
| `tab_new` | function | `gui/browser_ui.c:2643` | `static void tab_new(browser_window *w, const char *url);` |
| `tab_restore` | function | `gui/browser_ui.c:3395` | `static void tab_restore(browser_window *w)` |
| `tab_save` | function | `gui/browser_ui.c:3372` | `static void tab_save(browser_window *w)` |
| `tab_show_ready` | function | `gui/browser_ui.c:3462` | `static void tab_show_ready(browser_window *w)` |
| `tab_switch` | function | `gui/browser_ui.c:3471` | `static void tab_switch(browser_window *w, int idx)` |
| `tab_title` | function | `gui/browser_ui.c:3614` | `static const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` |
| `tabbar_top` | function | `gui/browser_ui.c:3634` | `static double tabbar_top(const browser_window *w)` |
| `table` | function | `gui/browser_ui.c:6226` | `* synthesised table (no descriptors to disagree) keeps the stamp. */         if (cd != NULL && !c...` |
| `table_box_shrink_width` | function | `gui/browser_ui.c:9051` | `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,   ...` |
| `table_item_slot` | function | `gui/browser_ui.c:7101` | `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` |
| `table_solve` | function | `gui/browser_ui.c:7123` | `static double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,              ...` |
| `text` | function | `gui/browser_ui.c:13422` | `* fill and gradient text (2026-07-19). */ static cairo_pattern_t *bui_linear_grad(double x, doubl...` |
| `text_atom_continues_line` | function | `gui/browser_ui.c:6821` | `static int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)` |
| `the` | function | `gui/browser_ui.c:15206` | `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...` |
| `them` | function | `gui/browser_ui.c:5901` | `* to them (jkanime's badge-only tiles keep their box). */ static int item_root_box_in(const rd_do...` |
| `toggle` | function | `gui/browser_ui.c:2657` | `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...` |
| `toggle_fullscreen` | function | `gui/browser_ui.c:1236` | `static void toggle_fullscreen(browser_window *w)` |
| `toggle_reader` | function | `gui/browser_ui.c:18842` | `static void toggle_reader(browser_window *w)` |
| `toolbar_top` | function | `gui/browser_ui.c:3641` | `static double toolbar_top(const browser_window *w)` |
| `toplevel_close` | function | `gui/browser_ui.c:19296` | `static void toplevel_close(void *data, struct xdg_toplevel *t)` |
| `toplevel_configure` | function | `gui/browser_ui.c:19274` | `static void toplevel_configure(void *data, struct xdg_toplevel *t,                               ...` |
| `treatment` | function | `gui/browser_ui.c:9247` | `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...` |
| `ui_bg_image` | struct | `gui/browser_ui.c:230` | `` |
| `ui_dump_layout` | function | `gui/browser_ui.c:17363` | `ui_status ui_dump_layout(const rd_doc *doc)` |
| `ui_hot` | type_alias | `gui/browser_ui.c:183` | `typedef int ui_hot;` |
| `ui_image` | struct | `gui/browser_ui.c:216` | `` |
| `ui_input_state` | struct | `gui/browser_ui.c:191` | `` |
| `ui_render_pdf_images` | function | `gui/browser_ui.c:17348` | `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png` | function | `gui/browser_ui.c:17243` | `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` |
| `ui_render_png_frames` | function | `gui/browser_ui.c:17342` | `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png_images` | function | `gui/browser_ui.c:17336` | `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_viewport_w` | function | `gui/browser_ui.c:16884` | `int ui_render_viewport_w(void)` |
| `ui_run_browser` | function | `gui/browser_ui.c:22002` | `ui_status ui_run_browser(const char *start_url_arg)` |
| `ui_set_operator_insecure` | function | `gui/browser_ui.c:1697` | `void ui_set_operator_insecure(int on)` |
| `uitab_close` | function | `gui/browser_ui.c:3537` | `static void uitab_close(browser_window *w, int idx)` |
| `update_hover` | function | `gui/browser_ui.c:19361` | `static void update_hover(browser_window *w)` |
| `update_hover_inner` | function | `gui/browser_ui.c:19367` | `static void update_hover_inner(browser_window *w)` |
| `upstream` | function | `gui/browser_ui.c:13202` | `* upstream (see spec/css.md). */ static void box_path4(cairo_t *cr, double x, double y, double w,...` |
| `url_fragment` | function | `gui/browser_ui.c:17877` | `static const char *url_fragment(const char *url)` |
| `utf8_clen` | function | `gui/browser_ui.c:4497` | `static size_t utf8_clen(const char *s, size_t n)` |
| `v_read` | function | `gui/browser_ui.c:12412` | `static int v_read(int fd, void *buf, size_t n)` |
| `vcl_layout` | function | `gui/browser_ui.c:18399` | `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);` |
| `video_at_point` | function | `gui/browser_ui.c:17583` | `static const char *video_at_point(browser_window *w, double px, double py,                       ...` |
| `video_draw_rect` | function | `gui/browser_ui.c:12996` | `static void video_draw_rect(const browser_window *w, double *x, double *y,                       ...` |
| `video_feed_cancelled` | function | `gui/browser_ui.c:12745` | `static int video_feed_cancelled(void *ctx)` |
| `video_feeder_thread` | function | `gui/browser_ui.c:1229` | `static void *video_feeder_thread(void *arg);` |
| `video_fetch` | function | `gui/browser_ui.c:12766` | `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)` |
| `video_fetch_ex` | function | `gui/browser_ui.c:12751` | `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,           ...` |
| `video_pipeline_down` | function | `gui/browser_ui.c:1231` | `static void video_pipeline_down(browser_window *w);` |
| `video_pipeline_up` | function | `gui/browser_ui.c:12850` | `static int video_pipeline_up(browser_window *w, size_t start_seg)` |
| `video_play` | function | `gui/browser_ui.c:12776` | `static int video_play(browser_window *w, const char *m3u8_url)` |
| `video_position_s` | function | `gui/browser_ui.c:12897` | `static double video_position_s(const browser_window *w)` |
| `video_seek_to` | function | `gui/browser_ui.c:12889` | `static void video_seek_to(browser_window *w, double t)` |
| `video_stop` | function | `gui/browser_ui.c:12591` | `static void video_stop(browser_window *w)` |
| `video_stop` | function | `gui/browser_ui.c:12919` | `* each segment loop so a video_stop() in the main thread (which sets it to 0  * then calls pthrea...` |
| `video_toggle_pause` | function | `gui/browser_ui.c:12904` | `static void video_toggle_pause(browser_window *w)` |
| `way` | function | `gui/browser_ui.c:6336` | `* intrinsic box either way (it does not wrap below its own size). */ static int block_leaves_flow(const rd_doc *doc...` |
| `wc_derive` | function | `gui/browser_ui.c:2690` | `return wc_derive((wc_input)` |
| `width` | function | `gui/browser_ui.c:6446` | `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...` |
| `widths` | function | `gui/browser_ui.c:13768` | `* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight      * per-sid...` |
| `window` | function | `gui/browser_ui.c:2837` | `* first paint and a hung one never holds the window (spec/subreq_async.md). */ gui_net_ctx *nctx = gui_net_ctx_new(w);` |
| `wins` | function | `gui/browser_ui.c:8493` | `* content taller than the ratio still wins (min-height:auto). */         if (bx->aspect_num > 0 &...` |
| `wl_array_for_each` | function | `gui/browser_ui.c:19290` | `wl_array_for_each(st, states)` |
| `wm_base_ping` | function | `gui/browser_ui.c:19260` | `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)` |
| `write_doc_pdf` | function | `gui/browser_ui.c:16719` | `static long write_doc_pdf(browser_window *w, const char *path)` |
| `write_doc_png` | function | `gui/browser_ui.c:17050` | `static long write_doc_png(browser_window *w, const char *path)` |
| `write_file_atomic` | function | `gui/browser_ui.c:18554` | `static int write_file_atomic(const char *path, const void *bytes, size_t len)` |
| `ws_apply_ops` | function | `gui/browser_ui.c:18156` | `static void ws_apply_ops(browser_window *w, const tab_page *page)` |
| `x` | function | `gui/browser_ui.c:10012` | `* reported x is already the BORDER x (the §7c.2 rule);` |
| `xdg_surface_configure` | function | `gui/browser_ui.c:19266` | `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `yet` | function | `gui/browser_ui.c:10715` | `* does not carry yet (WPT flex-abspos-staticpos-*). */ static int runs_share_float(const rd_doc *...` |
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
| `BUI_LS_MAX_FRAC` | macro | `gui/bui_chrome.c:961` | `#define BUI_LS_MAX_FRAC` |
| `BUI_LS_PAD_X` | macro | `gui/bui_chrome.c:958` | `#define BUI_LS_PAD_X` |
| `BUI_LS_PAD_Y` | macro | `gui/bui_chrome.c:959` | `#define BUI_LS_PAD_Y` |
| `BUI_LS_RADIUS` | macro | `gui/bui_chrome.c:960` | `#define BUI_LS_RADIUS` |
| `BUI_PILL_RADIUS` | macro | `gui/bui_chrome.c:21` | `#define BUI_PILL_RADIUS` |
| `BUI_SPINNER_R` | macro | `gui/bui_chrome.c:24` | `#define BUI_SPINNER_R` |
| `BUI_SP_LABEL_W` | macro | `gui/bui_chrome.c:784` | `#define BUI_SP_LABEL_W` |
| `BUI_SP_RADIUS` | macro | `gui/bui_chrome.c:783` | `#define BUI_SP_RADIUS` |
| `BUI_STOP_HALF` | macro | `gui/bui_chrome.c:25` | `#define BUI_STOP_HALF` |
| `BUI_TAB_FADE` | macro | `gui/bui_chrome.c:23` | `#define BUI_TAB_FADE` |
| `BUI_TAB_PAD` | macro | `gui/bui_chrome.c:22` | `#define BUI_TAB_PAD` |
| `BUI_TAB_RADIUS` | macro | `gui/bui_chrome.c:20` | `#define BUI_TAB_RADIUS` |
| `BUI_TWO_PI` | macro | `gui/bui_chrome.c:18` | `#define BUI_TWO_PI` |
| `BUI_URL_END_PAD` | macro | `gui/bui_chrome.c:27` | `#define BUI_URL_END_PAD` |
| `BUI_URL_MEASURE` | macro | `gui/bui_chrome.c:31` | `#define BUI_URL_MEASURE` |
| `BUI_URL_TEXT_PAD` | macro | `gui/bui_chrome.c:26` | `#define BUI_URL_TEXT_PAD` |
| `BUI_VBAR_ALPHA` | macro | `gui/bui_chrome.c:900` | `#define BUI_VBAR_ALPHA` |
| `BUI_VKNOB_R` | macro | `gui/bui_chrome.c:902` | `#define BUI_VKNOB_R` |
| `BUI_VTEXT_SIZE` | macro | `gui/bui_chrome.c:903` | `#define BUI_VTEXT_SIZE` |
| `BUI_VTRACK_ALPHA` | macro | `gui/bui_chrome.c:901` | `#define BUI_VTRACK_ALPHA` |
| `bui_chrome_font` | function | `gui/bui_chrome.c:61` | `void bui_chrome_font(cairo_t *cr, double size)` |
| `bui_link_status_flips` | function | `gui/bui_chrome.c:964` | `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)` |
| `bui_paint_chrome` | function | `gui/bui_chrome.c:648` | `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)` |
| `bui_paint_findbar` | function | `gui/bui_chrome.c:734` | `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)` |
| `bui_paint_link_status` | function | `gui/bui_chrome.c:968` | `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,  ...` |
| `bui_paint_site_panel` | function | `gui/bui_chrome.c:817` | `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,  ...` |
| `bui_paint_video_bar` | function | `gui/bui_chrome.c:905` | `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)` |
| `bui_round_rect` | function | `gui/bui_chrome.c:35` | `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `bui_url_index_at` | function | `gui/bui_chrome.c:349` | `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x)` |
| `bui_url_text_x` | function | `gui/bui_chrome.c:335` | `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift)` |
| `find_button` | function | `gui/bui_chrome.c:714` | `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,     ...` |
| `glyph_info` | function | `gui/bui_chrome.c:210` | `static void glyph_info(cairo_t *cr, double cx, double cy)` |
| `glyph_lock` | function | `gui/bui_chrome.c:161` | `static void glyph_lock(cairo_t *cr, double cx, double cy)` |
| `glyph_overlay` | function | `gui/bui_chrome.c:192` | `static void glyph_overlay(cairo_t *cr, double cx, double cy)` |
| `glyph_page` | function | `gui/bui_chrome.c:200` | `static void glyph_page(cairo_t *cr, double cx, double cy)` |
| `glyph_shield` | function | `gui/bui_chrome.c:137` | `static void glyph_shield(cairo_t *cr, double cx, double cy, int check, int fill)` |
| `glyph_warning` | function | `gui/bui_chrome.c:173` | `static void glyph_warning(cairo_t *cr, double cx, double cy)` |
| `icon_arrow` | function | `gui/bui_chrome.c:76` | `static void icon_arrow(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_chevron` | function | `gui/bui_chrome.c:726` | `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_cross` | function | `gui/bui_chrome.c:107` | `static void icon_cross(cairo_t *cr, double cx, double cy, double h)` |
| `icon_menu` | function | `gui/bui_chrome.c:99` | `static void icon_menu(cairo_t *cr, double cx, double cy)` |
| `icon_plus` | function | `gui/bui_chrome.c:115` | `static void icon_plus(cairo_t *cr, double cx, double cy, double h)` |
| `icon_reload` | function | `gui/bui_chrome.c:87` | `static void icon_reload(cairo_t *cr, double cx, double cy)` |
| `icon_side_chevron` | function | `gui/bui_chrome.c:521` | `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_stroke` | function | `gui/bui_chrome.c:69` | `static void icon_stroke(cairo_t *cr)` |
| `mix_rgb` | function | `gui/bui_chrome.c:787` | `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)` |
| `paint_find_field` | function | `gui/bui_chrome.c:665` | `static void paint_find_field(cairo_t *cr, const bui_find_view *v)` |
| `paint_identity` | function | `gui/bui_chrome.c:220` | `static void paint_identity(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_star` | function | `gui/bui_chrome.c:280` | `static void paint_star(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_tabstrip` | function | `gui/bui_chrome.c:554` | `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_toolbar` | function | `gui/bui_chrome.c:470` | `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_url` | function | `gui/bui_chrome.c:386` | `static void paint_url(cairo_t *cr, const bui_chrome_view *v)` |
| `rcx` | function | `gui/bui_chrome.c:66` | `static double rcx(chl_rect r)` |
| `rcy` | function | `gui/bui_chrome.c:67` | `static double rcy(chl_rect r)` |
| `round_button` | function | `gui/bui_chrome.c:459` | `static void round_button(cairo_t *cr, const bui_chrome_view *v, chl_rect r, chl_part part,       ...` |
| `set_rgba` | function | `gui/bui_chrome.c:57` | `static void set_rgba(cairo_t *cr, ui_rgb c, double a)` |
| `show_n` | function | `gui/bui_chrome.c:327` | `static void show_n(cairo_t *cr, const char *s, size_t n)` |
| `spinner` | function | `gui/bui_chrome.c:123` | `static void spinner(cairo_t *cr, ui_rgb c, double cx, double cy, double phase)` |
| `star_path` | function | `gui/bui_chrome.c:269` | `static void star_path(cairo_t *cr, double cx, double cy, double ro)` |
| `tab_path` | function | `gui/bui_chrome.c:48` | `static void tab_path(cairo_t *cr, chl_rect t, double r)` |
| `tab_title` | function | `gui/bui_chrome.c:489` | `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,                       d...` |
| `text_in` | function | `gui/bui_chrome.c:806` | `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top, ...` |
| `text_w` | function | `gui/bui_chrome.c:317` | `static double text_w(cairo_t *cr, const char *s, size_t n)` |
| `tone_rgb` | function | `gui/bui_chrome.c:795` | `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)` |
| `url_text_end` | function | `gui/bui_chrome.c:302` | `static double url_text_end(const bui_chrome_view *v)` |
| `utf8_next` | function | `gui/bui_chrome.c:310` | `static size_t utf8_next(const char *s, size_t n, size_t i)` |
| `bui_paint_mask_image` | function | `gui/bui_mask_img.c:17` | `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,                 ...` |
| `BUI_MENU_CHECK_W` | macro | `gui/bui_menu.c:14` | `#define BUI_MENU_CHECK_W` |
| `BUI_MENU_DIM` | macro | `gui/bui_menu.c:18` | `#define BUI_MENU_DIM` |
| `BUI_MENU_GLYPH` | macro | `gui/bui_menu.c:19` | `#define BUI_MENU_GLYPH` |
| `BUI_MENU_RADIUS` | macro | `gui/bui_menu.c:12` | `#define BUI_MENU_RADIUS` |
| `BUI_MENU_ROW_RADIUS` | macro | `gui/bui_menu.c:13` | `#define BUI_MENU_ROW_RADIUS` |

Next: [SYMBOLS_p3.md](SYMBOLS_p3.md)
