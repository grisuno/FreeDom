# Symbols (page 8 of 21)
Previous: [SYMBOLS_p7.md](SYMBOLS_p7.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `browser_is_exception` | function | `src/browser.c:563` | `int browser_is_exception(const browser_state *bs, const char *host)` |
| `browser_navigate` | function | `src/browser.c:289` | `browser_status browser_navigate(browser_state *bs, const char *url)` |
| `browser_push_state` | function | `src/browser.c:321` | `browser_status browser_push_state(browser_state *bs, const char *url)` |
| `browser_replace_state` | function | `src/browser.c:329` | `browser_status browser_replace_state(browser_state *bs, const char *url)` |
| `browser_set_entry_scroll` | function | `src/browser.c:342` | `void browser_set_entry_scroll(browser_state *bs, double scroll)` |
| `browser_set_page` | function | `src/browser.c:508` | `browser_status browser_set_page(browser_state *bs, const char *title,                            ...` |
| `browser_set_status` | function | `src/browser.c:530` | `browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)` |
| `browser_set_url_bar` | function | `src/browser.c:221` | `browser_status browser_set_url_bar(browser_state *bs, const char *url)` |
| `browser_status_text` | function | `src/browser.c:544` | `const char *browser_status_text(const browser_state *bs, uint64_t now_ms)` |
| `browser_url_bar_backspace` | function | `src/browser.c:440` | `browser_status browser_url_bar_backspace(browser_state *bs)` |
| `browser_url_bar_clear` | function | `src/browser.c:499` | `browser_status browser_url_bar_clear(browser_state *bs)` |
| `browser_url_bar_delete` | function | `src/browser.c:454` | `browser_status browser_url_bar_delete(browser_state *bs)` |
| `browser_url_bar_delete_selection` | function | `src/browser.c:415` | `int browser_url_bar_delete_selection(browser_state *bs)` |
| `browser_url_bar_extend_cursor` | function | `src/browser.c:475` | `browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)` |
| `browser_url_bar_insert` | function | `src/browser.c:425` | `browser_status browser_url_bar_insert(browser_state *bs, char c)` |
| `browser_url_bar_move_cursor` | function | `src/browser.c:465` | `browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)` |
| `browser_url_bar_select_all` | function | `src/browser.c:492` | `browser_status browser_url_bar_select_all(browser_state *bs)` |
| `browser_url_bar_selection` | function | `src/browser.c:404` | `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)` |
| `browser_url_bar_set_cursor` | function | `src/browser.c:484` | `browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)` |
| `clear_status` | function | `src/browser.c:27` | `static void clear_status(browser_state *bs)` |
| `cp1252_to_ucs` | function | `src/browser.c:130` | `static unsigned int cp1252_to_ucs(unsigned char c)` |
| `free_exceptions` | function | `src/browser.c:84` | `static void free_exceptions(browser_state *bs)` |
| `free_history` | function | `src/browser.c:32` | `static void free_history(browser_state *bs)` |
| `free_page` | function | `src/browser.c:17` | `static void free_page(browser_state *bs)` |
| `free_pending` | function | `src/browser.c:60` | `static void free_pending(browser_state *bs)` |
| `free_stash` | function | `src/browser.c:48` | `static void free_stash(browser_state *bs)` |
| `host_equal` | function | `src/browser.c:552` | `static int host_equal(const char *a, const char *b)` |
| `is_https_url` | function | `src/browser.c:93` | `static int is_https_url(const char *s)` |
| `is_local_path` | function | `src/browser.c:97` | `static int is_local_path(const char *s)` |
| `url_is_allowed` | function | `src/browser.c:102` | `static int url_is_allowed(const char *url)` |
| `utf8_encode` | function | `src/browser.c:144` | `static size_t utf8_encode(unsigned int cp, char *out)` |
| `xstrdup` | function | `src/browser.c:116` | `static char *xstrdup(const char *s)` |
| `_POSIX_C_SOURCE` | macro | `src/cached_fetch.c:7` | `#define _POSIX_C_SOURCE` |
| `cacheable_request` | function | `src/cached_fetch.c:26` | `static int cacheable_request(const sf_config *cfg, const char *url)` |
| `cf_attach_redirect_memory` | function | `src/cached_fetch.c:148` | `void cf_attach_redirect_memory(hc_store *store)` |
| `cf_get` | function | `src/cached_fetch.c:133` | `sf_status cf_get(const char *partition, const char *url, sf_config *cfg, sf_response *out,       ...` |
| `cf_get_with` | function | `src/cached_fetch.c:85` | `sf_status cf_get_with(hc_store *store, cf_fetch_fn fetch, const char *partition, const char *url,...` |
| `cf_set_store` | function | `src/cached_fetch.c:22` | `void cf_set_store(hc_store *store)` |
| `cf_store` | function | `src/cached_fetch.c:23` | `hc_store *cf_store(void)` |
| `copy_val` | function | `src/cached_fetch.c:33` | `static void copy_val(char *dst, size_t cap, const char *src)` |
| `meta_from_response` | function | `src/cached_fetch.c:40` | `static void meta_from_response(hc_meta *m, const sf_response *r, const char *url, time_t now)` |
| `redirect_load` | function | `src/cached_fetch.c:140` | `static int redirect_load(void *ctx, const char *from, time_t now, char *out, size_t cap)` |
| `redirect_save` | function | `src/cached_fetch.c:144` | `static void redirect_save(void *ctx, const char *from, const char *to, time_t now)` |
| `remember` | function | `src/cached_fetch.c:77` | `static void remember(hc_store *store, const char *partition, const char *url,                    ...` |
| `response_from_cache` | function | `src/cached_fetch.c:53` | `static int response_from_cache(sf_response *out, const hc_meta *m, uint8_t *body, size_t len)` |
| `trace` | function | `src/cached_fetch.c:18` | `static void trace(const char *what, const char *url)` |
| `C2D_COORD_LIMIT` | macro | `src/canvas2d.c:19` | `#define C2D_COORD_LIMIT` |
| `NOPS` | macro | `src/canvas2d.c:70` | `#define NOPS` |
| `_GNU_SOURCE` | macro | `src/canvas2d.c:4` | `#define _GNU_SOURCE` |
| `alloc_surface` | function | `src/canvas2d.c:138` | `static c2d_status alloc_surface(c2d_canvas *c, uint32_t w, uint32_t h)` |
| `apply_line` | function | `src/canvas2d.c:475` | `static void apply_line(c2d_canvas *c)` |
| `c2d_arc` | function | `src/canvas2d.c:381` | `c2d_status c2d_arc(c2d_canvas *c, double x, double y, double r, double a0, double a1, int ccw)` |
| `c2d_arc_to` | function | `src/canvas2d.c:393` | `c2d_status c2d_arc_to(c2d_canvas *c, double x1, double y1, double x2, double y2, double r)` |
| `c2d_begin_path` | function | `src/canvas2d.c:324` | `void c2d_begin_path(c2d_canvas *c)` |
| `c2d_bezier_to` | function | `src/canvas2d.c:361` | `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, doubl...` |
| `c2d_canvas` | struct | `src/canvas2d.c:44` | `` |
| `c2d_clear_rect` | function | `src/canvas2d.c:638` | `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h)` |
| `c2d_clip` | function | `src/canvas2d.c:550` | `void c2d_clip(c2d_canvas *c, int evenodd)` |
| `c2d_close_path` | function | `src/canvas2d.c:345` | `void c2d_close_path(c2d_canvas *c)` |
| `c2d_composite` | function | `src/canvas2d.c:248` | `const char *c2d_composite(const c2d_canvas *c)` |
| `c2d_draw_image` | function | `src/canvas2d.c:642` | `c2d_status c2d_draw_image(c2d_canvas *c, const uint8_t *argb, uint32_t w, uint32_t h,            ...` |
| `c2d_ellipse` | function | `src/canvas2d.c:426` | `c2d_status c2d_ellipse(c2d_canvas *c, double x, double y, double rx, double ry, double rot,      ...` |
| `c2d_fill` | function | `src/canvas2d.c:540` | `void c2d_fill(c2d_canvas *c, int evenodd)` |
| `c2d_fill_rect` | function | `src/canvas2d.c:636` | `void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h)` |
| `c2d_free` | function | `src/canvas2d.c:169` | `void c2d_free(c2d_canvas *c)` |
| `c2d_get_image_data` | function | `src/canvas2d.c:735` | `c2d_status c2d_get_image_data(const c2d_canvas *c, int32_t x, int32_t y, uint32_t w, uint32_t h, ...` |
| `c2d_get_transform` | function | `src/canvas2d.c:229` | `void c2d_get_transform(const c2d_canvas *c, double m[6])` |
| `c2d_global_alpha` | function | `src/canvas2d.c:240` | `double c2d_global_alpha(const c2d_canvas *c)` |
| `c2d_height` | function | `src/canvas2d.c:188` | `uint32_t c2d_height(const c2d_canvas *c)` |
| `c2d_is_point_in_path` | function | `src/canvas2d.c:583` | `int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd)` |
| `c2d_line_to` | function | `src/canvas2d.c:337` | `void c2d_line_to(c2d_canvas *c, double x, double y)` |
| `c2d_move_to` | function | `src/canvas2d.c:326` | `void c2d_move_to(c2d_canvas *c, double x, double y)` |
| `c2d_new` | function | `src/canvas2d.c:155` | `c2d_status c2d_new(uint32_t w, uint32_t h, c2d_canvas **out)` |
| `c2d_parse_color` | function | `src/canvas2d.c:863` | `int c2d_parse_color(const char *s, double rgba[4])` |
| `c2d_path_stash` | function | `src/canvas2d.c:594` | `void c2d_path_stash(c2d_canvas *c)` |
| `c2d_path_unstash` | function | `src/canvas2d.c:601` | `void c2d_path_unstash(c2d_canvas *c)` |
| `c2d_pixels` | function | `src/canvas2d.c:802` | `const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride)` |
| `c2d_put_image_data` | function | `src/canvas2d.c:765` | `c2d_status c2d_put_image_data(c2d_canvas *c, const uint8_t *rgba, uint32_t w, uint32_t h,        ...` |
| `c2d_quad_to` | function | `src/canvas2d.c:350` | `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y)` |
| `c2d_rect` | function | `src/canvas2d.c:445` | `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h)` |
| `c2d_resize` | function | `src/canvas2d.c:177` | `c2d_status c2d_resize(c2d_canvas *c, uint32_t w, uint32_t h)` |
| `c2d_restore` | function | `src/canvas2d.c:202` | `void c2d_restore(c2d_canvas *c)` |
| `c2d_save` | function | `src/canvas2d.c:192` | `void c2d_save(c2d_canvas *c)` |
| `c2d_serialize_color` | function | `src/canvas2d.c:885` | `size_t c2d_serialize_color(const double rgba[4], char *out, size_t cap)` |
| `c2d_set_color` | function | `src/canvas2d.c:280` | `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4])` |
| `c2d_set_composite` | function | `src/canvas2d.c:242` | `c2d_status c2d_set_composite(c2d_canvas *c, const char *op)` |
| `c2d_set_dash` | function | `src/canvas2d.c:265` | `c2d_status c2d_set_dash(c2d_canvas *c, const double *seg, size_t n, double offset)` |
| `c2d_set_global_alpha` | function | `src/canvas2d.c:236` | `void c2d_set_global_alpha(c2d_canvas *c, double a)` |
| `c2d_set_gradient` | function | `src/canvas2d.c:289` | `c2d_status c2d_set_gradient(c2d_canvas *c, int which, int kind, const double geo[6],             ...` |
| `c2d_set_line_cap` | function | `src/canvas2d.c:254` | `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap)` |
| `c2d_set_line_join` | function | `src/canvas2d.c:257` | `void c2d_set_line_join(c2d_canvas *c, c2d_join join)` |
| `c2d_set_line_width` | function | `src/canvas2d.c:250` | `void c2d_set_line_width(c2d_canvas *c, double w)` |
| `c2d_set_miter_limit` | function | `src/canvas2d.c:260` | `void c2d_set_miter_limit(c2d_canvas *c, double m)` |
| `c2d_set_none` | function | `src/canvas2d.c:314` | `void c2d_set_none(c2d_canvas *c, int which)` |
| `c2d_set_smoothing` | function | `src/canvas2d.c:278` | `void c2d_set_smoothing(c2d_canvas *c, int on)` |
| `c2d_set_transform` | function | `src/canvas2d.c:212` | `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)` |
| `c2d_state` | struct | `src/canvas2d.c:27` | `` |
| `c2d_stroke` | function | `src/canvas2d.c:545` | `void c2d_stroke(c2d_canvas *c)` |
| `c2d_stroke_rect` | function | `src/canvas2d.c:637` | `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h)` |
| `c2d_style` | struct | `src/canvas2d.c:21` | `` |
| `c2d_take_dirty` | function | `src/canvas2d.c:814` | `int c2d_take_dirty(c2d_canvas *c)` |
| `c2d_transform` | function | `src/canvas2d.c:218` | `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)` |
| `c2d_width` | function | `src/canvas2d.c:187` | `uint32_t c2d_width(const c2d_canvas *c)` |
| `ccur` | function | `src/canvas2d.c:77` | `static const c2d_state *ccur(const c2d_canvas *c)` |
| `clampc` | function | `src/canvas2d.c:73` | `static double clampc(double v)` |
| `cur` | function | `src/canvas2d.c:76` | `static c2d_state *cur(c2d_canvas *c)` |
| `destroy_cr` | function | `src/canvas2d.c:114` | `static void destroy_cr(c2d_canvas *c)` |
| `ensure_sub` | function | `src/canvas2d.c:333` | `static void ensure_sub(c2d_canvas *c, double x, double y)` |
| `fin` | function | `src/canvas2d.c:72` | `static int fin(double v)` |
| `heal` | function | `src/canvas2d.c:123` | `static void heal(c2d_canvas *c)` |
| `kind` | type_alias | `src/canvas2d.c:20` | `typedef struct c2d_style { int kind;` |
| `m` | type_alias | `src/canvas2d.c:26` | `typedef struct c2d_state { cairo_matrix_t m;` |
| `minutes` | function | `src/canvas2d.c:559` | `* of clips of huge curves ran the tessellator for minutes (fuzz-c2d). Past the bound the clip * becomes empty (fail...` |
| `norm_sweep` | function | `src/canvas2d.c:370` | `static void norm_sweep(double *a0, double *a1, int ccw)` |
| `paint_path` | function | `src/canvas2d.c:511` | `static void paint_path(c2d_canvas *c, int which, int evenodd)` |
| `path_length` | function | `src/canvas2d.c:454` | `static double path_length(cairo_t *cr, double cap)` |
| `path_ok` | function | `src/canvas2d.c:322` | `static int path_ok(c2d_canvas *c)` |
| `rect_op` | function | `src/canvas2d.c:613` | `static void rect_op(c2d_canvas *c, double x, double y, double w, double h, int mode)` |
| `reset_state` | function | `src/canvas2d.c:131` | `static void reset_state(c2d_canvas *c)` |
| `set_source` | function | `src/canvas2d.c:498` | `static double set_source(c2d_canvas *c, int which)` |
| `singular` | function | `src/canvas2d.c:100` | `static int singular(const cairo_matrix_t *m)` |
| `state_init` | function | `src/canvas2d.c:88` | `static void state_init(c2d_state *s)` |
| `style_drop` | function | `src/canvas2d.c:79` | `static void style_drop(c2d_style *s)` |
| `style_ref` | function | `src/canvas2d.c:84` | `static void style_ref(c2d_style *s)` |
| `sync_matrix` | function | `src/canvas2d.c:108` | `static void sync_matrix(c2d_canvas *c)` |
| `token_alpha` | function | `src/canvas2d.c:825` | `static double token_alpha(const char *s)` |
| `CHL_ID_INSET` | macro | `src/chrome_layout.c:13` | `#define CHL_ID_INSET` |
| `CHL_TAB_CLOSE_INSET` | macro | `src/chrome_layout.c:9` | `#define CHL_TAB_CLOSE_INSET` |
| `CHL_URL_GAP` | macro | `src/chrome_layout.c:11` | `#define CHL_URL_GAP` |
| `CHL_WIDTH_MAX` | macro | `src/chrome_layout.c:15` | `#define CHL_WIDTH_MAX` |
| `chl_compute` | function | `src/chrome_layout.c:30` | `chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)` |
| `chl_findbar_compute` | function | `src/chrome_layout.c:273` | `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)` |
| `chl_findbar_hit` | function | `src/chrome_layout.c:309` | `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)` |
| `chl_hit` | function | `src/chrome_layout.c:135` | `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)` |
| `chl_identity_label` | function | `src/chrome_layout.c:256` | `const char *chl_identity_label(chl_identity id)` |
| `chl_identity_of` | function | `src/chrome_layout.c:232` | `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,                ...` |
| `chl_move_index` | function | `src/chrome_layout.c:179` | `int chl_move_index(int i, int from, int to)` |
| `chl_rect_has` | function | `src/chrome_layout.c:26` | `int chl_rect_has(chl_rect r, double x, double y)` |
| `chl_tab_close_rect` | function | `src/chrome_layout.c:125` | `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)` |
| `chl_tab_drop_index` | function | `src/chrome_layout.c:169` | `int chl_tab_drop_index(const chl_layout *l, double x)` |
| `chl_tab_fallback_title` | function | `src/chrome_layout.c:321` | `void chl_tab_fallback_title(const char *url, char *out, size_t cap)` |
| `chl_tab_for_digit` | function | `src/chrome_layout.c:186` | `int chl_tab_for_digit(int digit, int tab_count)` |
| `chl_tab_rect` | function | `src/chrome_layout.c:115` | `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)` |
| `has_prefix_ci` | function | `src/chrome_layout.c:197` | `static int has_prefix_ci(const char *s, const char *prefix)` |
| `host_ends_with` | function | `src/chrome_layout.c:204` | `static int host_ends_with(const char *h, size_t n, const char *suffix)` |
| `lower` | function | `src/chrome_layout.c:194` | `static int lower(int c)` |
| `rect` | function | `src/chrome_layout.c:17` | `static chl_rect rect(double x, double y, double w, double h)` |
| `url_host` | function | `src/chrome_layout.c:214` | `static size_t url_host(const char *rest, const char **out)` |
| `cx_box_layer` | function | `src/compositor.c:36` | `cx_layer cx_box_layer(const cx_style *s)` |
| `cx_forms_stacking_context` | function | `src/compositor.c:18` | `int cx_forms_stacking_context(const cx_style *s)` |
| `cx_ink_reach` | function | `src/compositor.c:87` | `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset)` |
| `cx_item_compare` | function | `src/compositor.c:56` | `int cx_item_compare(const cx_item *a, const cx_item *b)` |
| `cx_sort` | function | `src/compositor.c:72` | `void cx_sort(cx_item *items, size_t n)` |
| `cx_span_visible` | function | `src/compositor.c:104` | `int cx_span_visible(double top, double h, double reach, double view_top, double view_h)` |
| `eff_z` | function | `src/compositor.c:52` | `static int eff_z(const cx_item *it)` |
| `AUTO_REJECT` | macro | `src/css.c:286` | `#define AUTO_REJECT` |
| `AUTO_RESET` | macro | `src/css.c:288` | `#define AUTO_RESET` |
| `AUTO_RESET_NONE` | macro | `src/css.c:289` | `#define AUTO_RESET_NONE` |
| `AUTO_VALUE` | macro | `src/css.c:287` | `#define AUTO_VALUE` |
| `CSS_ANIM_ITERS_FINITE_MAX` | macro | `src/css.c:334` | `#define CSS_ANIM_ITERS_FINITE_MAX` |
| `CSS_ATTR_MARK` | macro | `src/css.c:2002` | `#define CSS_ATTR_MARK` |
| `CSS_ATTR_SEP` | macro | `src/css.c:2003` | `#define CSS_ATTR_SEP` |
| `CSS_CQ_TEXT_MAX` | macro | `src/css.c:5381` | `#define CSS_CQ_TEXT_MAX` |
| `CSS_DECL_SLOTS_MIN` | macro | `src/css.c:68` | `#define CSS_DECL_SLOTS_MIN` |
| `CSS_INIT_DECLS` | macro | `src/css.c:53` | `#define CSS_INIT_DECLS` |
| `CSS_INIT_RULES` | macro | `src/css.c:69` | `#define CSS_INIT_RULES` |
| `CSS_INIT_SELS` | macro | `src/css.c:52` | `#define CSS_INIT_SELS` |
| `CSS_INLINE_DECLS` | macro | `src/css.c:71` | `#define CSS_INLINE_DECLS` |
| `CSS_MAX_CQ` | macro | `src/css.c:5380` | `#define CSS_MAX_CQ` |
| `CSS_MAX_FONT_FACES` | macro | `src/css.c:173` | `#define CSS_MAX_FONT_FACES` |
| `CSS_MAX_RAW` | macro | `src/css.c:88` | `#define CSS_MAX_RAW` |
| `CSS_MEDIA_MAX_DEPTH` | macro | `src/css.c:5455` | `#define CSS_MEDIA_MAX_DEPTH` |
| `CSS_SELS_PER_GROUP` | macro | `src/css.c:70` | `#define CSS_SELS_PER_GROUP` |
| `CSS_VAR_POOL` | macro | `src/css.c:6850` | `#define CSS_VAR_POOL` |
| `CSS_WIDE_RESET` | macro | `src/css.c:230` | `#define CSS_WIDE_RESET` |
| `LIST` | function | `src/css.c:2935` | `* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose...` |
| `NULL` | function | `src/css.c:7275` | `* Sheet can be NULL (inline style, no @keyframes). */ void css_resolve_anim_keyframes(css_style *...` |
| `P_META_CUSTOM` | macro | `src/css.c:84` | `#define P_META_CUSTOM` |
| `P_META_VARSRC` | macro | `src/css.c:85` | `#define P_META_VARSRC` |
| `add_rule` | function | `src/css.c:5118` | `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,                      siz...` |
| `anim_easing_iv` | function | `src/css.c:1497` | `static int anim_easing_iv(const char *tok)` |
| `apply_decl` | function | `src/css.c:6255` | `static void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,               ...` |
| `apply_rule` | function | `src/css.c:6881` | `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,               ...` |
| `apply_var_source` | function | `src/css.c:6854` | `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,         ...` |
| `at_is_media` | function | `src/css.c:5282` | `static int at_is_media(const char *s, size_t i, size_t n)` |
| `at_keyword` | function | `src/css.c:5293` | `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)` |
| `axis` | function | `src/css.c:1829` | `* bare center displaces it to the free axis (`center right` = x:right, y:center).  * Any other co...` |
| `bg_alpha_of` | function | `src/css.c:244` | `static int bg_alpha_of(const char *v)` |
| `bg_to_mask_slot` | function | `src/css.c:756` | `static int bg_to_mask_slot(int prop)` |
| `block_end` | function | `src/css.c:5260` | `static size_t block_end(const char *s, size_t open, size_t n)` |
| `blur` | function | `src/css.c:1792` | `* consumes ONLY blur(Npx);` |
| `box_shadow_layer` | function | `src/css.c:2315` | `static int box_shadow_layer(const char *val, size_t len, int out[6])` |
| `caller` | function | `src/css.c:3873` | `* left to the caller (parse_one_decl stamps it). */ /* `known` (optional) reports whether the property NAME reached...` |
| `cand_cmp` | function | `src/css.c:6789` | `static int cand_cmp(const void *pa, const void *pb)` |
| `cap` | function | `src/css.c:2061` | `* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon...` |
| `collect_custom_props_scoped` | function | `src/css.c:5464` | `static void collect_custom_props_scoped(const char *s, size_t start, size_t end,                 ...` |
| `column` | function | `src/css.c:2416` | `* column (`flex: 1 1 0%`);` |
| `computed_font_size` | function | `src/css.c:6772` | `static double computed_font_size(const css_style *o, const css_element *el)` |
| `consumer` | function | `src/css.c:6163` | `* consumer (shorthands, calc(), var() values) gets it with no context          * threaded through...` |
| `content_attr_of` | function | `src/css.c:6246` | `static const char *content_attr_of(const css_element *el, const char *name)` |
| `copy_trim` | function | `src/css.c:2587` | `static size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `cq_holds` | function | `src/css.c:5407` | `static int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)` |
| `cq_register` | function | `src/css.c:5385` | `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)` |
| `csel_substr` | function | `src/css.c:5315` | `return known && csel_substr(val, "var(", 1);` |
| `css_cand` | struct | `src/css.c:6784` | `` |
| `css_computed_font_size_for_tag` | function | `src/css.c:6764` | `double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)` |
| `css_cq` | struct | `src/css.c:142` | `` |
| `css_decl` | function | `src/css.c:92` | `* text and stores the INDEX in the css_decl (int-only, see P_BG_IMAGE_URL);` |
| `css_font_face_at` | function | `src/css.c:7311` | `int css_font_face_at(const css_sheet *sheet, size_t i,                      char *family, size_t ...` |
| `css_font_face_count` | function | `src/css.c:7307` | `size_t css_font_face_count(const css_sheet *sheet)` |
| `css_free` | function | `src/css.c:6221` | `void css_free(css_sheet *s)` |
| `css_keyframe_stop` | struct | `src/css.c:152` | `` |
| `css_match` | struct | `src/css.c:6778` | `` |
| `css_parse` | function | `src/css.c:6102` | `css_status css_parse(const char *text, size_t len, css_sheet **out)` |
| `css_parse_inline` | function | `src/css.c:7321` | `css_style css_parse_inline(const char *style, size_t len)` |
| `css_parse_logged` | function | `src/css.c:6116` | `css_status css_parse_logged(const char *text, size_t len, const css_media *media,                ...` |
| `css_parse_media` | function | `src/css.c:6106` | `css_status css_parse_media(const char *text, size_t len, const css_media *media,                 ...` |
| `css_parse_scoped` | function | `src/css.c:6111` | `css_status css_parse_scoped(const char *text, size_t len, const css_media *media,                ...` |
| `css_resolve` | function | `src/css.c:7251` | `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,                   ...` |
| `css_resolve_el` | function | `src/css.c:6950` | `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,                          ...` |
| `css_resolve_el_ex` | function | `src/css.c:6959` | `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,                       ...` |
| `css_resolve_pseudo` | function | `src/css.c:6975` | `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)` |
| `css_rule` | struct | `src/css.c:103` | `` |
| `css_sheet` | struct | `src/css.c:105` | `` |
| `css_sheet_uses_containers` | function | `src/css.c:7325` | `int css_sheet_uses_containers(const css_sheet *sheet)` |
| `css_sheet_uses_counters` | function | `src/css.c:7329` | `int css_sheet_uses_counters(const css_sheet *sheet)` |
| `css_ua_heading_em` | function | `src/css.c:6759` | `double css_ua_heading_em(int level)` |
| `declaration` | function | `src/css.c:2351` | `* invalid layer drops the whole declaration (fail closed). `none` is an explicit  * no-shadow. ur...` |
| `download` | function | `src/css.c:5723` | `* the download (spec/webfont.md b3b). An empty src_url                      * simply never resolv...` |
| `drop_copy_text` | function | `src/css.c:4890` | `static void drop_copy_text(char *dst, size_t cap, const char *src)` |
| `drop_record` | function | `src/css.c:4909` | `static void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)` |
| `easing_steps` | function | `src/css.c:1475` | `static int easing_steps(const char *tok)` |
| `emit` | function | `src/css.c:65` | `* * It must exceed the most slots ANY single declaration can emit (the widest today * is the `background` shorthand...` |
| `emit_content` | function | `src/css.c:1985` | `static int emit_content(css_decl *dst, int cap, const char *str,                         char (*c...` |
| `emit_mask_image` | function | `src/css.c:798` | `static int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,            ...` |
| `emit_radius_corner` | function | `src/css.c:1159` | `static int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val)` |
| `emit_scroll_side` | function | `src/css.c:3968` | `static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding)` |
| `emit_spacing` | function | `src/css.c:387` | `static int emit_spacing(css_decl *dst, int cap, int slot, const char *val)` |
| `empty` | function | `src/css.c:2115` | `* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and...` |
| `expand_animation` | function | `src/css.c:1530` | `static int expand_animation(const char *val, css_decl *dst, int cap)` |
| `expand_backdrop_filter` | function | `src/css.c:1795` | `static int expand_backdrop_filter(const char *val, css_decl *dst, int cap)` |
| `expand_background` | function | `src/css.c:264` | `static int expand_background(const char *val, css_decl *dst, int cap,                            ...` |
| `expand_background_layer` | function | `src/css.c:680` | `static int expand_background_layer(const char *val, css_decl *dst, int cap)` |
| `expand_bg_image` | function | `src/css.c:256` | `static int expand_bg_image(const char *val, css_decl *dst, int cap,                            ch...` |
| `expand_bg_position` | function | `src/css.c:261` | `static int expand_bg_position(const char *val, css_decl *dst, int cap);` |
| `expand_bg_size` | function | `src/css.c:1945` | `static int expand_bg_size(const char *val, css_decl *dst, int cap)` |
| `expand_box2` | function | `src/css.c:301` | `static int expand_box2(const char *val, int slot_start, int slot_end,                        int ...` |
| `expand_box4` | function | `src/css.c:296` | `static int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,             ...` |
| `expand_clip_path` | function | `src/css.c:3626` | `static int expand_clip_path(const char *val, css_decl *dst, int cap)` |
| `expand_column_rule` | function | `src/css.c:1350` | `static int expand_column_rule(const char *val, css_decl *dst, int cap)` |
| `expand_columns` | function | `src/css.c:1294` | `static int expand_columns(const char *val, css_decl *dst, int cap)` |
| `expand_content` | function | `src/css.c:2111` | `static int expand_content(const char *val, css_decl *dst, int cap,                           char...` |
| `expand_counter_decls` | function | `src/css.c:2092` | `static int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,       ...` |
| `expand_flex` | function | `src/css.c:2437` | `static int expand_flex(const char *val, css_decl *dst, int cap)` |
| `expand_flex_flow` | function | `src/css.c:1328` | `static int expand_flex_flow(const char *val, css_decl *dst, int cap)` |
| `expand_gap` | function | `src/css.c:3523` | `static int expand_gap(const char *val, css_decl *dst, int cap)` |
| `expand_grid_area` | function | `src/css.c:2224` | `static int expand_grid_area(const char *val, css_decl *dst, int cap)` |
| `expand_grid_area_lines` | function | `src/css.c:2190` | `static int expand_grid_area_lines(const char *val, css_decl *dst, int cap)` |
| `expand_grid_areas` | function | `src/css.c:2162` | `static int expand_grid_areas(const char *val, css_decl *dst, int cap,                            ...` |
| `expand_grid_line` | function | `src/css.c:2215` | `static int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)` |
| `expand_grid_template` | function | `src/css.c:2263` | `static int expand_grid_template(const char *val, css_decl *dst, int cap,                         ...` |
| `expand_grid_template_cols` | function | `src/css.c:369` | `static int expand_grid_template_cols(const char *val, css_decl *dst, int cap)` |
| `expand_mask_geometry` | function | `src/css.c:779` | `static int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)` |
| `expand_outline` | function | `src/css.c:1245` | `static int expand_outline(const char *val, css_decl *dst, int cap)` |
| `expand_shadow` | function | `src/css.c:388` | `static int expand_shadow(const char *val, css_decl *dst, int cap)` |
| `expand_transform_list` | function | `src/css.c:3260` | `* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);` |
| `expand_transform_origin` | function | `src/css.c:3491` | `static int expand_transform_origin(const char *val, css_decl *dst, int cap)` |
| `expand_valign` | function | `src/css.c:378` | `static int expand_valign(const char *val, css_decl *dst, int cap)` |
| `filter_paren_body` | function | `src/css.c:1391` | `static const char *filter_paren_body(char *tok, const char *fn, size_t fnlen)` |
| `first_comma_item` | function | `src/css.c:754` | `static void first_comma_item(const char *val, char *buf, size_t cap);` |
| `fold_font_relative` | function | `src/css.c:6919` | `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,                          ...` |
| `font_list_alias` | function | `src/css.c:3673` | `static void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)` |
| `font_list_norm` | function | `src/css.c:3707` | `static int font_list_norm(const char *val, char *out, size_t cap)` |
| `function` | function | `src/css.c:3264` | `* transform function (perspective/rotate3d/...), or unparseable syntax,  * rejects the WHOLE decl...` |
| `has_double_dash` | function | `src/css.c:2647` | `static int has_double_dash(const char *p, size_t n)` |
| `here` | function | `src/css.c:4553` | `* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);` |
| `idx` | type_alias | `src/css.c:6784` | `typedef struct css_cand { int imp, espec, ord, idx;` |
| `interp_accent_color` | function | `src/css.c:905` | `static int interp_accent_color(const char *v)` |
| `interp_align` | function | `src/css.c:323` | `static int interp_align(const char *v)` |
| `interp_align_kw` | function | `src/css.c:2482` | `static int interp_align_kw(const char *v, int allow_auto, int allow_dist)` |
| `interp_appearance` | function | `src/css.c:609` | `static int interp_appearance(const char *v)` |
| `interp_aspect_ratio` | function | `src/css.c:384` | `static int interp_aspect_ratio(const char *v, int *num, int *den)` |
| `interp_backface_visibility` | function | `src/css.c:1068` | `static int interp_backface_visibility(const char *v)` |
| `interp_bc_tok` | function | `src/css.c:1172` | `static int interp_bc_tok(const char *t, int *o)` |
| `interp_bg` | function | `src/css.c:248` | `static int interp_bg(const char *v)` |
| `interp_bg_attachment` | function | `src/css.c:839` | `static int interp_bg_attachment(const char *v)` |
| `interp_bg_clip` | function | `src/css.c:824` | `static int interp_bg_clip(const char *v)` |
| `interp_bg_origin` | function | `src/css.c:832` | `static int interp_bg_origin(const char *v)` |
| `interp_bg_repeat` | function | `src/css.c:639` | `static int interp_bg_repeat(const char *v)` |
| `interp_bg_repeat2` | function | `src/css.c:650` | `static int interp_bg_repeat2(const char *v)` |
| `interp_bg_size` | function | `src/css.c:817` | `static int interp_bg_size(const char *v)` |
| `interp_border_collapse` | function | `src/css.c:517` | `static int interp_border_collapse(const char *v)` |
| `interp_border_color` | function | `src/css.c:1171` | `static int interp_border_color(const char *v)` |
| `interp_border_style` | function | `src/css.c:1091` | `static int interp_border_style(const char *v)` |
| `interp_box_orient` | function | `src/css.c:2524` | `static int interp_box_orient(const char *v)` |
| `interp_boxsizing` | function | `src/css.c:401` | `static int interp_boxsizing(const char *v)` |
| `interp_bs_tok` | function | `src/css.c:1168` | `static int interp_bs_tok(const char *t, int *o)` |
| `interp_bw_tok` | function | `src/css.c:1167` | `static int interp_bw_tok(const char *t, int *o)` |
| `interp_bwidth1` | function | `src/css.c:1117` | `static int interp_bwidth1(const char *v)` |
| `interp_caption_side` | function | `src/css.c:558` | `static int interp_caption_side(const char *v)` |
| `interp_caret_color` | function | `src/css.c:597` | `static int interp_caret_color(const char *v)` |
| `interp_clear` | function | `src/css.c:414` | `static int interp_clear(const char *v)` |
| `interp_color` | function | `src/css.c:204` | `static int interp_color(const char *v)` |
| `interp_color_scheme` | function | `src/css.c:887` | `static int interp_color_scheme(const char *v)` |
| `interp_column_count` | function | `src/css.c:1271` | `static int interp_column_count(const char *v)` |
| `interp_column_width` | function | `src/css.c:1283` | `static int interp_column_width(const char *v)` |
| `interp_contain` | function | `src/css.c:852` | `static int interp_contain(const char *v)` |
| `interp_content_visibility` | function | `src/css.c:873` | `static int interp_content_visibility(const char *v)` |
| `interp_cursor` | function | `src/css.c:463` | `static int interp_cursor(const char *v)` |
| `interp_direction` | function | `src/css.c:385` | `static int interp_direction(const char *v)` |
| `interp_display` | function | `src/css.c:357` | `static int interp_display(const char *v)` |
| `interp_empty_cells` | function | `src/css.c:551` | `static int interp_empty_cells(const char *v)` |
| `interp_filter_deg` | function | `src/css.c:1376` | `static int interp_filter_deg(const char *s)` |
| `interp_filter_pct` | function | `src/css.c:1362` | `static int interp_filter_pct(const char *s)` |
| `interp_flex_basis` | function | `src/css.c:2403` | `static int interp_flex_basis(const char *v, int *out)` |
| `interp_flex_direction` | function | `src/css.c:2506` | `static int interp_flex_direction(const char *v)` |
| `interp_flex_factor` | function | `src/css.c:2393` | `static int interp_flex_factor(const char *v)` |
| `interp_flex_line_pack` | function | `src/css.c:2551` | `static int interp_flex_line_pack(const char *v)` |
| `interp_flex_wrap` | function | `src/css.c:2561` | `static int interp_flex_wrap(const char *v)` |
| `interp_float` | function | `src/css.c:407` | `static int interp_float(const char *v)` |
| `interp_font_kerning` | function | `src/css.c:1003` | `static int interp_font_kerning(const char *v)` |
| `interp_font_stretch` | function | `src/css.c:1018` | `static int interp_font_stretch(const char *v)` |
| `interp_font_variant` | function | `src/css.c:572` | `static int interp_font_variant(const char *v)` |
| `interp_fontfamily` | function | `src/css.c:375` | `static int interp_fontfamily(const char *v)` |
| `interp_fontsize_ex` | function | `src/css.c:327` | `static int interp_fontsize_ex(const char *v, int *abs_out)` |
| `interp_forced_color_adjust` | function | `src/css.c:916` | `static int interp_forced_color_adjust(const char *v)` |
| `interp_gap` | function | `src/css.c:361` | `static int interp_gap(const char *v)` |
| `interp_grid_flow` | function | `src/css.c:2569` | `static int interp_grid_flow(const char *v)` |
| `interp_hyphens` | function | `src/css.c:580` | `static int interp_hyphens(const char *v)` |
| `interp_image_rendering` | function | `src/css.c:880` | `static int interp_image_rendering(const char *v)` |
| `interp_isolation` | function | `src/css.c:846` | `static int interp_isolation(const char *v)` |
| `interp_justify` | function | `src/css.c:365` | `static int interp_justify(const char *v)` |
| `interp_len` | function | `src/css.c:306` | `static int interp_len(const char *v, int allow_auto, int *out)` |
| `interp_lineheight` | function | `src/css.c:341` | `static int interp_lineheight(const char *v)` |
| `interp_list_style_pos` | function | `src/css.c:997` | `static int interp_list_style_pos(const char *v)` |
| `interp_liststyle` | function | `src/css.c:386` | `static int interp_liststyle(const char *v)` |
| `interp_lp` | function | `src/css.c:310` | `static int interp_lp(const char *v, int allow_auto, int allow_pct,                      int *out_...` |
| `interp_mix_blend_mode` | function | `src/css.c:923` | `static int interp_mix_blend_mode(const char *v)` |
| `interp_object_fit` | function | `src/css.c:988` | `static int interp_object_fit(const char *v)` |
| `interp_object_pos` | function | `src/css.c:946` | `static int interp_object_pos(const char *v)` |
| `interp_opacity` | function | `src/css.c:377` | `static int interp_opacity(const char *v)` |
| `interp_outline_style` | function | `src/css.c:1240` | `static int interp_outline_style(const char *v)` |
| `interp_overflow` | function | `src/css.c:431` | `static int interp_overflow(const char *v)` |
| `interp_overflow_wrap` | function | `src/css.c:509` | `static int interp_overflow_wrap(const char *v)` |
| `interp_overscroll_behavior` | function | `src/css.c:1061` | `static int interp_overscroll_behavior(const char *v)` |
| `interp_pointer_events` | function | `src/css.c:627` | `static int interp_pointer_events(const char *v)` |
| `interp_position` | function | `src/css.c:392` | `static int interp_position(const char *v)` |
| `interp_print_color_adjust` | function | `src/css.c:910` | `static int interp_print_color_adjust(const char *v)` |
| `interp_resize` | function | `src/css.c:1031` | `static int interp_resize(const char *v)` |
| `interp_scroll_behavior` | function | `src/css.c:1039` | `static int interp_scroll_behavior(const char *v)` |
| `interp_style` | function | `src/css.c:349` | `static int interp_style(const char *v)` |
| `interp_table_layout` | function | `src/css.c:565` | `static int interp_table_layout(const char *v)` |
| `interp_tabsize` | function | `src/css.c:381` | `static int interp_tabsize(const char *v)` |
| `interp_text_overflow` | function | `src/css.c:495` | `static int interp_text_overflow(const char *v)` |
| `interp_text_rendering` | function | `src/css.c:1010` | `static int interp_text_rendering(const char *v)` |
| `interp_textdeco` | function | `src/css.c:353` | `static int interp_textdeco(const char *v)` |
| `interp_textdeco_style` | function | `src/css.c:382` | `static int interp_textdeco_style(const char *v)` |
| `interp_textdeco_thickness` | function | `src/css.c:383` | `static int interp_textdeco_thickness(const char *v)` |
| `interp_texttransform` | function | `src/css.c:376` | `static int interp_texttransform(const char *v)` |
| `interp_time_ms` | function | `src/css.c:1126` | `static int interp_time_ms(const char *v)` |
| `interp_transition_property` | function | `src/css.c:379` | `static int interp_transition_property(const char *v)` |
| `interp_user_select` | function | `src/css.c:588` | `static int interp_user_select(const char *v)` |
| `interp_visibility` | function | `src/css.c:424` | `static int interp_visibility(const char *v)` |
| `interp_weight` | function | `src/css.c:345` | `static int interp_weight(const char *v)` |
| `interp_whitespace` | function | `src/css.c:380` | `static int interp_whitespace(const char *v)` |
| `interp_word_break` | function | `src/css.c:501` | `static int interp_word_break(const char *v)` |
| `interpret_decls` | function | `src/css.c:5054` | `static size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,                ...` |
| `interpret_prop` | function | `src/css.c:4861` | `static int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,             ...` |
| `interpret_prop_dispatch` | function | `src/css.c:4010` | `static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,    ...` |
| `is_anim_ident` | function | `src/css.c:1514` | `static int is_anim_ident(const char *tok)` |
| `is_inert_prop` | function | `src/css.c:3943` | `static int is_inert_prop(const char *prop)` |
| `item` | function | `src/css.c:1404` | `* timing list takes its first item (CSS Animations/Transitions 1: with one  * transition/animatio...` |
| `layer` | function | `src/css.c:671` | `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling  * and a later ...` |
| `layer_register` | function | `src/css.c:5421` | `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,                      ...` |
| `len_rebase` | function | `src/css.c:5933` | `static char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen)` |
| `len_rebase_ctx` | struct | `src/css.c:5891` | `` |
| `len_unit_px` | function | `src/css.c:5903` | `static double len_unit_px(const char *u, size_t len, const len_rebase_ctx *c)` |
| `lp_can_be_nonneg` | function | `src/css.c:315` | `static int lp_can_be_nonneg(int px_val, int pct_pm)` |
| `matrix` | function | `src/css.c:2846` | `* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands...` |
| `multiplying` | function | `src/css.c:3890` | `* instead of the two multiplying (no page measured needs both on one element).  * A third (z) com...` |
| `next_ws_token` | function | `src/css.c:319` | `static int next_ws_token(const char **p, char *tok, size_t cap)` |
| `number` | function | `src/css.c:526` | `* number (no unit) as px (common in shorthand context like "10 5"). */ static int interp_border_s...` |
| `order` | function | `src/css.c:1756` | `* declaration order (dx, dy, optional blur >= 0);` |
| `origin_component` | function | `src/css.c:3465` | `static int origin_component(const char *tok, int axis, int *out)` |
| `page_view` | function | `src/css.c:6262` | `* the generated text reaches page_view (which materialises it as a synthetic * run);` |
| `parent` | function | `src/css.c:6295` | `* property from the parent (`inherit`), and an unset non-inherited one          * stands at its i...` |
| `parse_angle_deg` | function | `src/css.c:3257` | `* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);` |
| `parse_block` | function | `src/css.c:5546` | `static void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,                  ...` |
| `parse_color` | function | `src/css.c:200` | `static int parse_color(const char *v)` |
| `parse_matrix6` | function | `src/css.c:2899` | `static int parse_matrix6(const char *p, size_t argn, double m6[6])` |
| `parse_num` | function | `src/css.c:189` | `static int parse_num(const char *s, double *out, const char **endp)` |
| `parse_numlist` | function | `src/css.c:2876` | `static int parse_numlist(const char *p, size_t argn, double *m6, int count)` |
| `property` | function | `src/css.c:3582` | `* error drops the whole property (fail closed). */ static int expand_clip(const char *val, css_de...` |
| `pseudo_of` | function | `src/css.c:6966` | `static int pseudo_of(int which)` |
| `raw_add` | function | `src/css.c:4935` | `static int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)` |
| `rem_emit_px` | function | `src/css.c:5873` | `static int rem_emit_px(char *out, size_t cap, size_t *o, double px)` |
| `rem_ident_ch` | function | `src/css.c:5855` | `static int rem_ident_ch(char c)` |
| `rem_num_starts_after` | function | `src/css.c:5863` | `static int rem_num_starts_after(char prev)` |
| `rem_px` | type_alias | `src/css.c:5891` | `typedef struct len_rebase_ctx { double rem_px;` |
| `rem_rebase` | function | `src/css.c:5999` | `static char *rem_rebase(const char *s, size_t n, double rem_px, size_t *outlen)` |
| `remap_to_mask` | function | `src/css.c:770` | `static int remap_to_mask(css_decl *dst, int n)` |
| `resolve_core` | function | `src/css.c:6986` | `static css_style resolve_core(const css_sheet *sheet, const css_element *el,                     ...` |
| `sel_list_comma` | function | `src/css.c:2308` | `static size_t sel_list_comma(const char *s, size_t i, size_t end);` |
| `selector_matches_root` | function | `src/css.c:2704` | `static int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,          ...` |
| `sentinel` | function | `src/css.c:4340` | `* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);` |
| `sheet_index` | function | `src/css.c:6007` | `static void sheet_index(css_sheet *sh)` |
| `sheet_pools_reserve` | function | `src/css.c:5112` | `static void sheet_pools_reserve(css_sheet *sh)` |
| `sheet_rewind` | function | `src/css.c:6012` | `static void sheet_rewind(css_sheet *sh)` |
| `sheet_root_font_px` | function | `src/css.c:6059` | `static double sheet_root_font_px(const css_sheet *sh)` |
| `shorthand` | function | `src/css.c:3547` | `* An uninterpretable token drops the whole shorthand (fail closed). */ static int expand_place(co...` |
| `shorthand` | function | `src/css.c:3793` | `* generic bucket keeps the rest of the shorthand (same net effect as the  * font-family longhand ...` |
| `skip_at_rule` | function | `src/css.c:5244` | `static size_t skip_at_rule(const char *s, size_t i, size_t n)` |
| `slots` | function | `src/css.c:4200` | `* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return...` |
| `split_top_args` | function | `src/css.c:2912` | `static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,                ...` |
| `strip_comments` | function | `src/css.c:6067` | `static char *strip_comments(const char *text, size_t len, size_t *outlen)` |
| `strip_important` | function | `src/css.c:2600` | `static int strip_important(char *val)` |
| `subject_may_be_root` | function | `src/css.c:2656` | `static int subject_may_be_root(const char *s, size_t a, size_t b, const char *root_scope)` |
| `supports_matches` | function | `src/css.c:5327` | `static int supports_matches(const char *s, size_t a, size_t b)` |
| `supports_selector_ok` | function | `src/css.c:5318` | `static int supports_selector_ok(void *ctx, const char *sel)` |
| `text` | function | `src/css.c:276` | `* source text (rem_rebase, see below) rather than by threading a context here.  *  * Viewport uni...` |
| `through` | function | `src/css.c:220` | `* at the two SHARED chokepoints every property funnels through (the generic  * dispatch tail, and...` |
| `tr_decompose` | function | `src/css.c:2853` | `static int tr_decompose(const double m[6], int *tx, int *ty, int *rot,                         in...` |
| `tr_mul` | function | `src/css.c:2833` | `static void tr_mul(double out[6], const double l[6], const double r[6])` |
| `translate3d` | function | `src/css.c:2942` | `* translate3d()/translateZ() flatten to their 2D projection (a 2D engine  * renders z as nothing,...` |
| `translateX` | function | `src/css.c:3253` | `* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc...` |
| `translateZ` | function | `src/css.c:3262` | `* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);` |
| `var` | function | `src/css.c:2625` | `* cvr_resolve then substitutes var() references when a declaration's value is  * interpreted (par...` |
| `var` | function | `src/css.c:6077` | `* collected and forty var() declarations -- font sizes, widths, radii, the      * whole theme -- ...` |
| `wide_claim` | function | `src/css.c:4821` | `static int wide_claim(const char *prop, css_decl *dst, int cap,                       char (*urlt...` |
| `writing` | function | `src/css.c:3751` | `* Wide keywords claim BOTH slots without writing (inheritance then flows, as  * the tail does for...` |
| `written` | function | `src/css.c:3976` | `* sides must parse or nothing is written (a shorthand is atomic). */ static int expand_scroll_box...` |
| `CAR_TEXT_MAX` | macro | `src/css_atrule.c:13` | `#define CAR_TEXT_MAX` |
| `car_effective_spec` | function | `src/css_atrule.c:171` | `int car_effective_spec(int spec, int layer, int important)` |
| `car_layer_rank` | function | `src/css_atrule.c:148` | `int car_layer_rank(car_layers *L, const char *name, size_t len)` |
| `car_supports` | function | `src/css_atrule.c:141` | `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)` |
| `close_paren` | function | `src/css_atrule.c:33` | `static size_t close_paren(const char *s, size_t open, size_t b)` |
| `copy_trimmed` | function | `src/css_atrule.c:54` | `static int copy_trimmed(const char *s, size_t a, size_t b, char *dst, size_t cap, int lower)` |
| `eval_condition` | function | `src/css_atrule.c:114` | `static int eval_condition(const char *s, size_t a, size_t b, const car_ops *ops,                 ...` |
| `eval_declaration` | function | `src/css_atrule.c:68` | `static int eval_declaration(const char *s, size_t a, size_t b, const car_ops *ops, int *ok)` |
| `eval_in_parens` | function | `src/css_atrule.c:85` | `static int eval_in_parens(const char *s, size_t *i, size_t b, const car_ops *ops,                ...` |
| `keyword_at` | function | `src/css_atrule.c:23` | `static int keyword_at(const char *s, size_t i, size_t b, const char *kw)` |
| `skip_ws` | function | `src/css_atrule.c:17` | `static size_t skip_ws(const char *s, size_t i, size_t b)` |
| `AUTO_REJECT` | macro | `src/css_box.c:1285` | `#define AUTO_REJECT` |
| `AUTO_RESET` | macro | `src/css_box.c:1287` | `#define AUTO_RESET` |
| `AUTO_RESET_NONE` | macro | `src/css_box.c:1291` | `#define AUTO_RESET_NONE` |
| `AUTO_VALUE` | macro | `src/css_box.c:1286` | `#define AUTO_VALUE` |
| `CSS_CALC_MAX_DEPTH` | macro | `src/css_box.c:751` | `#define CSS_CALC_MAX_DEPTH` |
| `CSS_MATHFN_MAX_ARGS` | macro | `src/css_box.c:755` | `#define CSS_MATHFN_MAX_ARGS` |
| `RELATIVE` | function | `src/css_box.c:63` | `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...` |
| `accepts` | function | `src/css_box.c:743` | `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...` |
| `calc_eval_em` | function | `src/css_box.c:1011` | `static int calc_eval_em(const char *v, size_t vlen, double *out_em)` |
| `calc_eval_full` | function | `src/css_box.c:997` | `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,            ...` |
| `calc_expr` | function | `src/css_box.c:975` | `static int calc_expr(calc_parser *p, calc_val *out, int depth)` |
| `calc_match_fn` | function | `src/css_box.c:783` | `static int calc_match_fn(calc_parser *p, const char *name)` |
| `calc_mathfn` | function | `src/css_box.c:825` | `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)` |
| `calc_parser` | struct | `src/css_box.c:774` | `` |
| `calc_piecewise` | function | `src/css_box.c:810` | `static double calc_piecewise(const calc_val *args, int nargs, int want_pct)` |
| `calc_skip_ws` | function | `src/css_box.c:776` | `static void calc_skip_ws(calc_parser *p)` |
| `calc_term` | function | `src/css_box.c:948` | `static int calc_term(calc_parser *p, calc_val *out, int depth)` |
| `calc_unwrap` | function | `src/css_box.c:1019` | `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)` |
| `calc_val` | struct | `src/css_box.c:773` | `` |
| `cb_clip_inset` | function | `src/css_box.c:1178` | `int cb_clip_inset(const char *val, int px[4], int pm[4])` |
| `cb_copy_trim` | function | `src/css_box.c:25` | `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `cb_expand_box2` | function | `src/css_box.c:1459` | `int cb_expand_box2(const char *val, int slot_start, int slot_end,                        int allo...` |
| `cb_expand_grid_template_cols` | function | `src/css_box.c:657` | `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)` |
| `cb_expand_grid_template_rows` | function | `src/css_box.c:683` | `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)` |
| `cb_interp_align` | function | `src/css_box.c:54` | `int cb_interp_align(const char *v)` |
| `cb_interp_display` | function | `src/css_box.c:233` | `int cb_interp_display(const char *v)` |
| `cb_interp_fontsize_ex` | function | `src/css_box.c:72` | `int cb_interp_fontsize_ex(const char *v, int *abs_out)` |
| `cb_interp_gap` | function | `src/css_box.c:315` | `int cb_interp_gap(const char *v)` |
| `cb_interp_justify` | function | `src/css_box.c:322` | `int cb_interp_justify(const char *v)` |
| `cb_interp_len` | function | `src/css_box.c:1079` | `int cb_interp_len(const char *v, int allow_auto, int *out)` |
| `cb_interp_lineheight` | function | `src/css_box.c:145` | `int cb_interp_lineheight(const char *v)` |
| `cb_interp_lp` | function | `src/css_box.c:1212` | `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,                      int *out_px, ...` |
| `cb_interp_style` | function | `src/css_box.c:203` | `int cb_interp_style(const char *v)` |
| `cb_interp_textdeco` | function | `src/css_box.c:213` | `int cb_interp_textdeco(const char *v)` |
| `cb_interp_weight` | function | `src/css_box.c:194` | `int cb_interp_weight(const char *v)` |
| `cb_length_px` | function | `src/css_box.c:49` | `int cb_length_px(const char *v, double *px)` |
| `cb_math_length_px` | function | `src/css_box.c:1070` | `int cb_math_length_px(const char *v, double *px)` |
| `cb_parse_num` | function | `src/css_box.c:13` | `static int cb_parse_num(const char *s, double *out, const char **endp)` |
| `cb_starts_with_ci` | function | `src/css_box.c:354` | `static int cb_starts_with_ci(const char *s, const char *pre)` |
| `cb_value_em_milli` | function | `src/css_box.c:1158` | `int cb_value_em_milli(const char *v)` |
| `cb_wide_keyword` | function | `src/css_box.c:18` | `static int cb_wide_keyword(const char *v)` |
| `count_one_repeat` | function | `src/css_box.c:424` | `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,                       ...` |
| `count_tracks` | function | `src/css_box.c:360` | `static int count_tracks(const char *s, size_t n)` |
| `expand_auto_fill` | function | `src/css_box.c:579` | `static int expand_auto_fill(const char *val, css_decl *dst, int cap)` |
| `interp_len` | function | `src/css_box.c:1388` | `* this file that might hand a token to interp_len (transitively: margin/padding/  * inset, flex-b...` |
| `min` | function | `src/css_box.c:844` | `* without the basis: min(50%, 600px) would compare a px half of 0 against 600 * and pick 0, i.e. collapse the...` |
| `pct_slot_of` | function | `src/css_box.c:1108` | `static int pct_slot_of(int slot)` |
| `px` | type_alias | `src/css_box.c:773` | `typedef struct calc_val { double px;` |
| `repeat` | function | `src/css_box.c:343` | `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill\|...) /...` |
| `term` | function | `src/css_box.c:1219` | `* the same expression and failed closed on the percentage term (its property * may not accept one);` |
| `track_min_of` | function | `src/css_box.c:541` | `static int track_min_of(const char *tok)` |

Next: [SYMBOLS_p9.md](SYMBOLS_p9.md)
