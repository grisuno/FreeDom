# Symbols (page 9 of 23)
Previous: [SYMBOLS_p8.md](SYMBOLS_p8.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `bt_fixed_pinned` | function | `src/box_tree.c:912` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_in_subtree` | function | `src/box_tree.c:942` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)` |
| `bt_layout` | function | `src/box_tree.c:468` | `bt_status bt_layout(bt_node *root, double avail_w)` |
| `bt_nn` | function | `src/box_tree.c:61` | `static double bt_nn(double v)` |
| `bt_oof_anchor` | function | `src/box_tree.c:894` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_oof_avail` | function | `src/box_tree.c:953` | `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)` |
| `bt_oof_root` | function | `src/box_tree.c:898` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_position_of` | function | `src/box_tree.c:728` | `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,                    const doubl...` |
| `bt_resolve_positioning` | function | `src/box_tree.c:603` | `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,                           ...` |
| `bt_resolve_positioning_ex` | function | `src/box_tree.c:795` | `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,                        ...` |
| `find_positioned_ancestor` | function | `src/box_tree.c:540` | `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,                        ...` |
| `height` | function | `src/box_tree.c:81` | `* exactly that height (Flexbox 9.4 step 15).  *  * wrap_reverse (node->wrap_reverse): when node->...` |
| `inset_unset` | function | `src/box_tree.c:569` | `static int inset_unset(int v, int pct_pm)` |
| `layout_block` | function | `src/box_tree.c:40` | `static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,                    ...` |
| `layout_flex` | function | `src/box_tree.c:101` | `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,                     ...` |
| `layout_grid` | function | `src/box_tree.c:283` | `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,                     ...` |
| `layout_node` | function | `src/box_tree.c:423` | `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)` |
| `len` | type_alias | `src/box_tree.c:625` | `typedef struct sc_chain { uint16_t len;` |
| `nest_in_contexts` | function | `src/box_tree.c:658` | `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,     ...` |
| `oof_walk` | function | `src/box_tree.c:877` | `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)` |
| `resolve_inset` | function | `src/box_tree.c:560` | `static double resolve_inset(int v, int pct_pm, double basis)` |
| `sc_chain` | struct | `src/box_tree.c:626` | `` |
| `sc_chain_compare` | function | `src/box_tree.c:649` | `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)` |
| `sc_forms` | function | `src/box_tree.c:639` | `static int sc_forms(const pv_box_def *b)` |
| `sized` | function | `src/box_tree.c:353` | `* the tracks are sized (CSS Grid 1 11.5, items spanning several tracks come * last);` |
| `tree_order` | function | `src/box_tree.c:510` | `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)` |
| `_POSIX_C_SOURCE` | macro | `src/browser.c:7` | `#define _POSIX_C_SOURCE` |
| `begin_pending` | function | `src/browser.c:73` | `static void begin_pending(browser_state *bs, int kind)` |
| `browser_abort_pending` | function | `src/browser.c:621` | `int browser_abort_pending(browser_state *bs)` |
| `browser_add_exception` | function | `src/browser.c:571` | `browser_status browser_add_exception(browser_state *bs, const char *host)` |
| `browser_back` | function | `src/browser.c:365` | `browser_status browser_back(browser_state *bs)` |
| `browser_can_back` | function | `src/browser.c:391` | `int browser_can_back(const browser_state *bs)` |
| `browser_can_forward` | function | `src/browser.c:395` | `int browser_can_forward(const browser_state *bs)` |
| `browser_closed_pop` | function | `src/browser.c:604` | `int browser_closed_pop(browser_closed *c, char *out, size_t cap)` |
| `browser_closed_push` | function | `src/browser.c:589` | `browser_status browser_closed_push(browser_closed *c, const char *url)` |
| `browser_commit_pending` | function | `src/browser.c:616` | `void browser_commit_pending(browser_state *bs)` |
| `browser_commit_url_bar` | function | `src/browser.c:233` | `browser_status browser_commit_url_bar(browser_state *bs)` |
| `browser_current_url` | function | `src/browser.c:399` | `const char *browser_current_url(const browser_state *bs)` |
| `browser_doc_index` | function | `src/browser.c:357` | `int browser_doc_index(const browser_state *bs)` |
| `browser_entry_doc` | function | `src/browser.c:352` | `int browser_entry_doc(const browser_state *bs, size_t pos)` |
| `browser_entry_scroll` | function | `src/browser.c:347` | `double browser_entry_scroll(const browser_state *bs)` |
| `browser_forward` | function | `src/browser.c:378` | `browser_status browser_forward(browser_state *bs)` |
| `browser_free` | function | `src/browser.c:209` | `void browser_free(browser_state *bs)` |
| `browser_has_pending` | function | `src/browser.c:651` | `int browser_has_pending(const browser_state *bs)` |
| `browser_init` | function | `src/browser.c:198` | `browser_status browser_init(browser_state *bs)` |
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
| `CX_BUF` | macro | `src/compositor.c:74` | `#define CX_BUF` |
| `CX_RUN` | macro | `src/compositor.c:73` | `#define CX_RUN` |
| `cx_box_layer` | function | `src/compositor.c:37` | `cx_layer cx_box_layer(const cx_style *s)` |
| `cx_forms_stacking_context` | function | `src/compositor.c:19` | `int cx_forms_stacking_context(const cx_style *s)` |
| `cx_ink_reach` | function | `src/compositor.c:106` | `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset)` |
| `cx_item_compare` | function | `src/compositor.c:57` | `int cx_item_compare(const cx_item *a, const cx_item *b)` |
| `cx_sort` | function | `src/compositor.c:88` | `void cx_sort(cx_item *items, size_t n)` |
| `cx_span_visible` | function | `src/compositor.c:123` | `int cx_span_visible(double top, double h, double reach, double view_top, double view_h)` |
| `eff_z` | function | `src/compositor.c:53` | `static int eff_z(const cx_item *it)` |
| `insertion` | function | `src/compositor.c:72` | `* falls back to insertion (correct, only slower). */ #define CX_RUN 16u #define CX_BUF 1024u  sta...` |
| `add_rule` | function | `src/css.c:1074` | `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,                      siz...` |
| `anim_iters` | function | `src/css.c:119` | `int anim_iters(double d)` |
| `at_is_media` | function | `src/css.c:1238` | `static int at_is_media(const char *s, size_t i, size_t n)` |
| `at_keyword` | function | `src/css.c:1249` | `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)` |
| `bg_alpha_of` | function | `src/css.c:58` | `int bg_alpha_of(const char *v)` |
| `bg_to_mask_slot` | function | `src/css.c:534` | `static int bg_to_mask_slot(int prop)` |
| `block_end` | function | `src/css.c:1216` | `static size_t block_end(const char *s, size_t open, size_t n)` |
| `collect_custom_props_scoped` | function | `src/css.c:1411` | `void collect_custom_props_scoped(const char *s, size_t start, size_t end,                        ...` |
| `cq_holds` | function | `src/css.c:1358` | `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)` |
| `cq_register` | function | `src/css.c:1336` | `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)` |
| `csel_substr` | function | `src/css.c:1271` | `return known && csel_substr(val, "var(", 1);` |
| `css_wide_keyword` | function | `src/css.c:46` | `int css_wide_keyword(const char *v)` |
| `download` | function | `src/css.c:1670` | `* the download (spec/webfont.md b3b). An empty src_url                      * simply never resolv...` |
| `emit_len` | function | `src/css.c:80` | `int emit_len(css_decl *dst, int cap, int slot, const char *val,                     int allow_aut...` |
| `emit_mask_image` | function | `src/css.c:576` | `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,                   ...` |
| `emit_spacing` | function | `src/css.c:171` | `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)` |
| `expand_background` | function | `src/css.c:75` | `int expand_background(const char *val, css_decl *dst, int cap,                              char ...` |
| `expand_background_layer` | function | `src/css.c:464` | `int expand_background_layer(const char *val, css_decl *dst, int cap)` |
| `expand_bg_image` | function | `src/css.c:70` | `int expand_bg_image(const char *val, css_decl *dst, int cap,                            char (*ur...` |
| `expand_box2` | function | `src/css.c:90` | `int expand_box2(const char *val, int slot_start, int slot_end,                        int allow_a...` |
| `expand_box4` | function | `src/css.c:85` | `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,                    ...` |
| `expand_grid_template_cols` | function | `src/css.c:153` | `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)` |
| `expand_mask_geometry` | function | `src/css.c:557` | `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)` |
| `expand_shadow` | function | `src/css.c:172` | `int expand_shadow(const char *val, css_decl *dst, int cap)` |
| `expand_valign` | function | `src/css.c:162` | `int expand_valign(const char *val, css_decl *dst, int cap)` |
| `interp_accent_color` | function | `src/css.c:683` | `int interp_accent_color(const char *v)` |
| `interp_align` | function | `src/css.c:112` | `int interp_align(const char *v)` |
| `interp_appearance` | function | `src/css.c:393` | `int interp_appearance(const char *v)` |
| `interp_aspect_ratio` | function | `src/css.c:168` | `int interp_aspect_ratio(const char *v, int *num, int *den)` |
| `interp_backface_visibility` | function | `src/css.c:846` | `int interp_backface_visibility(const char *v)` |
| `interp_bg` | function | `src/css.c:62` | `int interp_bg(const char *v)` |
| `interp_bg_attachment` | function | `src/css.c:617` | `int interp_bg_attachment(const char *v)` |
| `interp_bg_clip` | function | `src/css.c:602` | `int interp_bg_clip(const char *v)` |
| `interp_bg_origin` | function | `src/css.c:610` | `int interp_bg_origin(const char *v)` |
| `interp_bg_repeat` | function | `src/css.c:423` | `static int interp_bg_repeat(const char *v)` |
| `interp_bg_repeat2` | function | `src/css.c:434` | `int interp_bg_repeat2(const char *v)` |
| `interp_bg_size` | function | `src/css.c:595` | `int interp_bg_size(const char *v)` |
| `interp_border_collapse` | function | `src/css.c:301` | `int interp_border_collapse(const char *v)` |
| `interp_border_style` | function | `src/css.c:869` | `int interp_border_style(const char *v)` |
| `interp_boxsizing` | function | `src/css.c:185` | `int interp_boxsizing(const char *v)` |
| `interp_caption_side` | function | `src/css.c:342` | `int interp_caption_side(const char *v)` |
| `interp_caret_color` | function | `src/css.c:381` | `int interp_caret_color(const char *v)` |
| `interp_clear` | function | `src/css.c:198` | `int interp_clear(const char *v)` |
| `interp_color` | function | `src/css.c:33` | `int interp_color(const char *v)` |
| `interp_color_scheme` | function | `src/css.c:665` | `int interp_color_scheme(const char *v)` |
| `interp_contain` | function | `src/css.c:630` | `int interp_contain(const char *v)` |
| `interp_content_visibility` | function | `src/css.c:651` | `int interp_content_visibility(const char *v)` |
| `interp_cursor` | function | `src/css.c:247` | `int interp_cursor(const char *v)` |
| `interp_direction` | function | `src/css.c:169` | `int interp_direction(const char *v)` |
| `interp_display` | function | `src/css.c:141` | `int interp_display(const char *v)` |
| `interp_empty_cells` | function | `src/css.c:335` | `int interp_empty_cells(const char *v)` |
| `interp_float` | function | `src/css.c:191` | `int interp_float(const char *v)` |
| `interp_font_kerning` | function | `src/css.c:781` | `int interp_font_kerning(const char *v)` |
| `interp_font_stretch` | function | `src/css.c:796` | `int interp_font_stretch(const char *v)` |
| `interp_font_variant` | function | `src/css.c:356` | `int interp_font_variant(const char *v)` |
| `interp_fontfamily` | function | `src/css.c:159` | `int interp_fontfamily(const char *v)` |
| `interp_fontsize_ex` | function | `src/css.c:116` | `int interp_fontsize_ex(const char *v, int *abs_out)` |
| `interp_forced_color_adjust` | function | `src/css.c:694` | `int interp_forced_color_adjust(const char *v)` |
| `interp_gap` | function | `src/css.c:145` | `int interp_gap(const char *v)` |
| `interp_hyphens` | function | `src/css.c:364` | `int interp_hyphens(const char *v)` |
| `interp_image_rendering` | function | `src/css.c:658` | `int interp_image_rendering(const char *v)` |
| `interp_isolation` | function | `src/css.c:624` | `int interp_isolation(const char *v)` |
| `interp_justify` | function | `src/css.c:149` | `int interp_justify(const char *v)` |
| `interp_len` | function | `src/css.c:95` | `int interp_len(const char *v, int allow_auto, int *out)` |
| `interp_lineheight` | function | `src/css.c:125` | `int interp_lineheight(const char *v)` |
| `interp_list_style_pos` | function | `src/css.c:775` | `int interp_list_style_pos(const char *v)` |
| `interp_liststyle` | function | `src/css.c:170` | `int interp_liststyle(const char *v)` |
| `interp_lp` | function | `src/css.c:99` | `int interp_lp(const char *v, int allow_auto, int allow_pct,                      int *out_px, int...` |
| `interp_mix_blend_mode` | function | `src/css.c:701` | `int interp_mix_blend_mode(const char *v)` |
| `interp_object_fit` | function | `src/css.c:766` | `int interp_object_fit(const char *v)` |
| `interp_object_pos` | function | `src/css.c:724` | `int interp_object_pos(const char *v)` |
| `interp_opacity` | function | `src/css.c:161` | `int interp_opacity(const char *v)` |
| `interp_overflow` | function | `src/css.c:215` | `int interp_overflow(const char *v)` |
| `interp_overflow_wrap` | function | `src/css.c:293` | `int interp_overflow_wrap(const char *v)` |
| `interp_overscroll_behavior` | function | `src/css.c:839` | `int interp_overscroll_behavior(const char *v)` |
| `interp_pointer_events` | function | `src/css.c:411` | `int interp_pointer_events(const char *v)` |
| `interp_position` | function | `src/css.c:176` | `int interp_position(const char *v)` |
| `interp_print_color_adjust` | function | `src/css.c:688` | `int interp_print_color_adjust(const char *v)` |
| `interp_resize` | function | `src/css.c:809` | `int interp_resize(const char *v)` |
| `interp_scroll_behavior` | function | `src/css.c:817` | `int interp_scroll_behavior(const char *v)` |
| `interp_style` | function | `src/css.c:133` | `int interp_style(const char *v)` |
| `interp_table_layout` | function | `src/css.c:349` | `int interp_table_layout(const char *v)` |
| `interp_tabsize` | function | `src/css.c:165` | `int interp_tabsize(const char *v)` |
| `interp_text_overflow` | function | `src/css.c:279` | `int interp_text_overflow(const char *v)` |
| `interp_text_rendering` | function | `src/css.c:788` | `int interp_text_rendering(const char *v)` |
| `interp_textdeco` | function | `src/css.c:137` | `int interp_textdeco(const char *v)` |
| `interp_textdeco_style` | function | `src/css.c:166` | `int interp_textdeco_style(const char *v)` |
| `interp_textdeco_thickness` | function | `src/css.c:167` | `int interp_textdeco_thickness(const char *v)` |
| `interp_texttransform` | function | `src/css.c:160` | `int interp_texttransform(const char *v)` |
| `interp_transition_property` | function | `src/css.c:163` | `int interp_transition_property(const char *v)` |
| `interp_user_select` | function | `src/css.c:372` | `int interp_user_select(const char *v)` |
| `interp_visibility` | function | `src/css.c:208` | `int interp_visibility(const char *v)` |
| `interp_weight` | function | `src/css.c:129` | `int interp_weight(const char *v)` |
| `interp_whitespace` | function | `src/css.c:164` | `int interp_whitespace(const char *v)` |
| `interp_word_break` | function | `src/css.c:285` | `int interp_word_break(const char *v)` |
| `interpret_decls` | function | `src/css.c:1010` | `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,                       ...` |
| `layer` | function | `src/css.c:455` | `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling  * and a later ...` |
| `layer_register` | function | `src/css.c:1372` | `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,                      ...` |
| `lp_can_be_nonneg` | function | `src/css.c:104` | `int lp_can_be_nonneg(int px_val, int pct_pm)` |
| `next_ws_token` | function | `src/css.c:108` | `int next_ws_token(const char **p, char *tok, size_t cap)` |
| `number` | function | `src/css.c:310` | `* number (no unit) as px (common in shorthand context like "10 5"). */ int interp_border_spacing(...` |
| `parse_block` | function | `src/css.c:1493` | `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,                         ...` |
| `parse_color` | function | `src/css.c:29` | `static int parse_color(const char *v)` |
| `parse_num` | function | `src/css.c:18` | `int parse_num(const char *s, double *out, const char **endp)` |
| `remap_to_mask` | function | `src/css.c:548` | `static int remap_to_mask(css_decl *dst, int n)` |
| `sheet_pools_reserve` | function | `src/css.c:1068` | `static void sheet_pools_reserve(css_sheet *sh)` |
| `skip_at_rule` | function | `src/css.c:1200` | `static size_t skip_at_rule(const char *s, size_t i, size_t n)` |
| `supports_matches` | function | `src/css.c:1283` | `static int supports_matches(const char *s, size_t a, size_t b)` |
| `supports_selector_ok` | function | `src/css.c:1274` | `static int supports_selector_ok(void *ctx, const char *sel)` |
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
| `track_size_of` | function | `src/css_box.c:394` | `static int track_size_of(const char *tok)` |
| `walk_tracks` | function | `src/css_box.c:471` | `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)` |
| `NULL` | function | `src/css_cascade.c:561` | `* Sheet can be NULL (inline style, no @keyframes). */ void css_resolve_anim_keyframes(css_style *...` |
| `apply_rule` | function | `src/css_cascade.c:137` | `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,               ...` |
| `apply_var_source` | function | `src/css_cascade.c:109` | `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,         ...` |
| `cand_cmp` | function | `src/css_cascade.c:17` | `static int cand_cmp(const void *pa, const void *pb)` |
| `cq_container_box` | function | `src/css_cascade.c:81` | `static void cq_container_box(const css_element *el, double *w, double *h)` |
| `cq_resolve_text` | function | `src/css_cascade.c:94` | `static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet)` |
| `css_font_face_at` | function | `src/css_cascade.c:597` | `int css_font_face_at(const css_sheet *sheet, size_t i,                      char *family, size_t ...` |
| `css_font_face_count` | function | `src/css_cascade.c:593` | `size_t css_font_face_count(const css_sheet *sheet)` |
| `css_parse_inline` | function | `src/css_cascade.c:607` | `css_style css_parse_inline(const char *style, size_t len)` |
| `css_resolve` | function | `src/css_cascade.c:537` | `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,                   ...` |
| `css_resolve_anim_keyframes` | function | `src/css_cascade.c:14` | `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);` |
| `css_resolve_el` | function | `src/css_cascade.c:216` | `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,                          ...` |
| `css_resolve_el_ex` | function | `src/css_cascade.c:221` | `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,                       ...` |
| `css_resolve_pseudo` | function | `src/css_cascade.c:237` | `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)` |
| `css_sheet_uses_containers` | function | `src/css_cascade.c:611` | `int css_sheet_uses_containers(const css_sheet *sheet)` |
| `css_sheet_uses_counters` | function | `src/css_cascade.c:619` | `int css_sheet_uses_counters(const css_sheet *sheet)` |
| `fold_font_relative` | function | `src/css_cascade.c:185` | `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,                          ...` |
| `pseudo_of` | function | `src/css_cascade.c:228` | `static int pseudo_of(int which)` |
| `resolve_core` | function | `src/css_cascade.c:248` | `static css_style resolve_core(const css_sheet *sheet, const css_element *el,                     ...` |
| `CCH_ATTR_BUF` | macro | `src/css_chain.c:23` | `#define CCH_ATTR_BUF` |
| `CCH_ATTR_SPILL_MAX` | macro | `src/css_chain.c:24` | `#define CCH_ATTR_SPILL_MAX` |
| `CCH_CLASS_BUF` | macro | `src/css_chain.c:17` | `#define CCH_CLASS_BUF` |
| `CCH_CLASS_SPILL_MAX` | macro | `src/css_chain.c:21` | `#define CCH_CLASS_SPILL_MAX` |
| `CCH_ID_MAX` | macro | `src/css_chain.c:16` | `#define CCH_ID_MAX` |
| `CCH_MAX_ATTRS` | macro | `src/css_chain.c:22` | `#define CCH_MAX_ATTRS` |
| `CCH_MAX_CLASSES` | macro | `src/css_chain.c:18` | `#define CCH_MAX_CLASSES` |
| `CCH_TAG_MAX` | macro | `src/css_chain.c:15` | `#define CCH_TAG_MAX` |
| `capture_attrs` | function | `src/css_chain.c:106` | `static void capture_attrs(cch_node *node, lxb_dom_element_t *e)` |
| `cch_element_matches` | function | `src/css_chain.c:524` | `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)` |
| `cch_element_matches_any` | function | `src/css_chain.c:528` | `int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)` |
| `cch_element_matches_any_in` | function | `src/css_chain.c:532` | `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,             ...` |
| `cch_element_style` | function | `src/css_chain.c:500` | `css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)` |
| `cch_element_style_path` | function | `src/css_chain.c:411` | `css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,    ...` |
| `cch_element_style_vars` | function | `src/css_chain.c:350` | `css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,                  ...` |
| `cch_node` | struct | `src/css_chain.c:28` | `` |
| `cch_path` | struct | `src/css_chain.c:387` | `` |
| `cch_path_free` | function | `src/css_chain.c:404` | `void cch_path_free(cch_path *pa)` |
| `cch_path_new` | function | `src/css_chain.c:393` | `cch_path *cch_path_new(void)` |
| `cch_pseudo_style` | function | `src/css_chain.c:481` | `css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,             ...` |
| `cch_set_target` | function | `src/css_chain.c:546` | `int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)` |
| `cls_space` | function | `src/css_chain.c:44` | `static int cls_space(char c)` |
| `count_children` | function | `src/css_chain.c:267` | `static int count_children(lxb_dom_node_t *n)` |
| `fill_css_node` | function | `src/css_chain.c:161` | `static void fill_css_node(lxb_dom_element_t *e, cch_node *node)` |
| `inputs` | function | `src/css_chain.c:281` | `* identical inputs (single source of truth). */ static const css_element *build_chain(lxb_dom_ele...` |
| `matches_in` | function | `src/css_chain.c:505` | `static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope)` |
| `path_truncate` | function | `src/css_chain.c:397` | `static void path_truncate(cch_path *pa, int keep)` |
| `release_node` | function | `src/css_chain.c:91` | `static void release_node(cch_node *node)` |
| `release_nodes` | function | `src/css_chain.c:99` | `static void release_nodes(cch_node *nodes, int n)` |
| `sibling_position` | function | `src/css_chain.c:221` | `static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib)` |
| `sibling_type_position` | function | `src/css_chain.c:239` | `static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib)` |
| `tag` | type_alias | `src/css_chain.c:28` | `typedef struct cch_node { char tag[CCH_TAG_MAX];` |
| `CC_CALC_DEPTH` | macro | `src/css_color.c:221` | `#define CC_CALC_DEPTH` |
| `CC_CHANNEL_MAX` | macro | `src/css_color.c:23` | `#define CC_CHANNEL_MAX` |
| `CC_HSL_SCALE` | macro | `src/css_color.c:32` | `#define CC_HSL_SCALE` |
| `CC_NUMBER_MAX_DIGITS` | macro | `src/css_color.c:29` | `#define CC_NUMBER_MAX_DIGITS` |
| `CC_PERCENT_MAX` | macro | `src/css_color.c:24` | `#define CC_PERCENT_MAX` |
| `CC_PI` | macro | `src/css_color.c:577` | `#define CC_PI` |
| `CC_TOKEN_MAX` | macro | `src/css_color.c:20` | `#define CC_TOKEN_MAX` |
| `ascii_lower` | function | `src/css_color.c:119` | `static int ascii_lower(int c)` |
| `cc_cexpr` | function | `src/css_color.c:269` | `static int cc_cexpr(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cfactor` | function | `src/css_color.c:229` | `static int cc_cfactor(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cp` | struct | `src/css_color.c:224` | `` |
| `cc_cterm` | function | `src/css_color.c:250` | `static int cc_cterm(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cv` | struct | `src/css_color.c:223` | `` |
| `cc_cws` | function | `src/css_color.c:226` | `static void cc_cws(cc_cp *c)` |
| `cc_fold_calc` | function | `src/css_color.c:285` | `static int cc_fold_calc(const char **b, const char **e, char *buf, size_t cap)` |
| `cc_named` | struct | `src/css_color.c:34` | `` |
| `cc_pack` | function | `src/css_color.c:768` | `int cc_pack(cc_rgb c)` |
| `cc_parse` | function | `src/css_color.c:728` | `cc_status cc_parse(const char *token, cc_rgb *out)` |
| `cc_round` | function | `src/css_color.c:305` | `static long cc_round(double v)` |
| `cc_unpack` | function | `src/css_color.c:772` | `cc_rgb cc_unpack(int packed)` |
| `hex_val` | function | `src/css_color.c:123` | `static int hex_val(int c)` |
| `lab_comp` | function | `src/css_color.c:581` | `static int lab_comp(const char *b, const char *e, double pct_ref, int is_hue, double *out)` |
| `lab_to_rgb` | function | `src/css_color.c:627` | `static void lab_to_rgb(double L, double a, double b, cc_rgb *out)` |
| `named_cmp` | function | `src/css_color.c:681` | `static int named_cmp(const void *key, const void *element)` |
| `normalize` | function | `src/css_color.c:132` | `static int normalize(const char *token, char *out)` |
| `oklab_to_rgb` | function | `src/css_color.c:616` | `static void oklab_to_rgb(double L, double a, double b, cc_rgb *out)` |
| `parse_component` | function | `src/css_color.c:310` | `static int parse_component(const char *b, const char *e, int is_alpha, int *out)` |
| `parse_func` | function | `src/css_color.c:508` | `static int parse_func(const char *s, cc_rgb *out)` |
| `parse_hex` | function | `src/css_color.c:146` | `static int parse_hex(const char *s, cc_rgb *out)` |
| `parse_hsl_comp` | function | `src/css_color.c:343` | `static int parse_hsl_comp(const char *b, const char *e, int is_hue, int *out)` |
| `parse_lab_family` | function | `src/css_color.c:643` | `static int parse_lab_family(const char *s, cc_rgb *out)` |
| `parse_named` | function | `src/css_color.c:715` | `static int parse_named(const char *s, cc_rgb *out)` |
| `span` | function | `src/css_color.c:431` | `* span (when a slash is present) into ab/ae, and returns the component count,  * or -1. Bounded: ...` |
| `srgb_encode` | function | `src/css_color.c:609` | `static unsigned char srgb_encode(double lin)` |
| `strncmp` | function | `src/css_color.c:743` | `strncmp(buf, "oklab(", 6) == 0 \|\| strncmp(buf, "oklch(", 6) == 0)` |
| `v` | type_alias | `src/css_color.c:222` | `typedef struct cc_cv { double v;` |
| `CCM_NPROPS` | macro | `src/css_computed.c:311` | `#define CCM_NPROPS` |
| `LEN_FIELD` | macro | `src/css_computed.c:226` | `#define LEN_FIELD(NAME, FIELD, UNSET)` |
| `NAME` | function | `src/css_computed.c:227` | `static size_t NAME(const ccm_input *in, char *out, size_t cap)` |
| `ccm_get` | function | `src/css_computed.c:313` | `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)` |
| `ccm_prop` | struct | `src/css_computed.c:279` | `` |
| `ccm_property_count` | function | `src/css_computed.c:326` | `size_t ccm_property_count(void)` |
| `ccm_property_name` | function | `src/css_computed.c:328` | `const char *ccm_property_name(size_t i)` |
| `f_align_items` | function | `src/css_computed.c:154` | `static size_t f_align_items(const ccm_input *in, char *out, size_t cap)` |
| `f_background_color` | function | `src/css_computed.c:201` | `static size_t f_background_color(const ccm_input *in, char *out, size_t cap)` |
| `f_border_bottom_style` | function | `src/css_computed.c:265` | `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_left_style` | function | `src/css_computed.c:268` | `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_right_style` | function | `src/css_computed.c:262` | `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_style` | function | `src/css_computed.c:220` | `static size_t f_border_style(int v, char *out, size_t cap)` |
| `f_border_top_style` | function | `src/css_computed.c:259` | `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)` |
| `f_box_sizing` | function | `src/css_computed.c:133` | `static size_t f_box_sizing(const ccm_input *in, char *out, size_t cap)` |
| `f_clear` | function | `src/css_computed.c:113` | `static size_t f_clear(const ccm_input *in, char *out, size_t cap)` |
| `f_color` | function | `src/css_computed.c:196` | `static size_t f_color(const ccm_input *in, char *out, size_t cap)` |
| `f_cursor` | function | `src/css_computed.c:160` | `static size_t f_cursor(const ccm_input *in, char *out, size_t cap)` |
| `f_display` | function | `src/css_computed.c:77` | `static size_t f_display(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_direction` | function | `src/css_computed.c:138` | `static size_t f_flex_direction(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_grow` | function | `src/css_computed.c:272` | `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_shrink` | function | `src/css_computed.c:275` | `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_wrap` | function | `src/css_computed.c:143` | `static size_t f_flex_wrap(const ccm_input *in, char *out, size_t cap)` |
| `f_float` | function | `src/css_computed.c:108` | `static size_t f_float(const ccm_input *in, char *out, size_t cap)` |
| `f_font_size` | function | `src/css_computed.c:184` | `static size_t f_font_size(const ccm_input *in, char *out, size_t cap)` |
| `f_font_style` | function | `src/css_computed.c:176` | `static size_t f_font_style(const ccm_input *in, char *out, size_t cap)` |
| `f_font_weight` | function | `src/css_computed.c:180` | `static size_t f_font_weight(const ccm_input *in, char *out, size_t cap)` |
| `f_gap` | function | `src/css_computed.c:247` | `static size_t f_gap(const ccm_input *in, char *out, size_t cap)` |
| `f_justify` | function | `src/css_computed.c:148` | `static size_t f_justify(const ccm_input *in, char *out, size_t cap)` |
| `f_line_height` | function | `src/css_computed.c:190` | `static size_t f_line_height(const ccm_input *in, char *out, size_t cap)` |

Next: [SYMBOLS_p10.md](SYMBOLS_p10.md)
