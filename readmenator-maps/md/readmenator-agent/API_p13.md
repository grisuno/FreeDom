# API (page 13 of 26)
Previous: [API_p12.md](API_p12.md)

## src/box_style.c
Depends on: `include/box_style.h`
- `is_ws` (function) `src/box_style.c:31` `static int is_ws(char c)`
- `copy_lower_trim` (function) `src/box_style.c:37` `static int copy_lower_trim(const char *in, char *out, size_t out_size)` -- Copies in into out, trimming ASCII whitespace and lowercasing.
- `name_cmp` (function) `src/box_style.c:50` `static int name_cmp(const void *key, const void *elem)` -- Both row structs start with `const char *name`, so a pointer to a row is also a * pointer to its name field: one...
- `bx_default_for_tag` (function) `src/box_style.c:163` `bx_box bx_default_for_tag(const char *tag)`
- `bx_table_role_of` (function) `src/box_style.c:171` `bx_table_role bx_table_role_of(const char *tag, css_display display)`
- `bx_ua_of_tag` (function) `src/box_style.c:213` `bx_ua_tag bx_ua_of_tag(const char *tag)`
- `bx_default_for_ua` (function) `src/box_style.c:222` `bx_box bx_default_for_ua(bx_ua_tag id)`
- `bx_block_ua_box` (function) `src/box_style.c:228` `bx_box bx_block_ua_box(int heading_level, int in_list, bx_ua_tag ua)`
- `bx_parse_display` (function) `src/box_style.c:264` `bx_status bx_parse_display(const char *token, bx_display *out)`
- `bx_inset_used` (function) `src/box_style.c:276` `static double bx_inset_used(double v)` -- A negative inset is a negative margin and real (CSS 2.1 10.3.3: the gutters of every grid row); * only what is not a...
- `bx_place` (function) `src/box_style.c:280` `bx_hplace bx_place(double inset_l, double inset_r, double width_cap, int center,
                ...`
- `bx_width_cap` (function) `src/box_style.c:297` `double bx_width_cap(int w_px, int w_pct, double avail_w)`
- `take` (function) `src/box_style.c:304` `* caller has to take (Sizing 3 section 5.1), so to a resolver that only sums a * px and a percentage half they read...`
- `bx_width_cap2` (function) `src/box_style.c:322` `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w)`
- `bx_replaced_box` (function) `src/box_style.c:330` `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den,
                    doub...`
- `bx_border_box_h` (function) `src/box_style.c:344` `double bx_border_box_h(double declared_h, int border_box,
                       double pad_t, do...`
- `bx_pct_block_size` (function) `src/box_style.c:355` `double bx_pct_block_size(int px_val, int pct_pm, double cb_h)`
- `bx_definite_content_h` (function) `src/box_style.c:361` `double bx_definite_content_h(double h, double min_h, double max_h,
                             i...`
- `bx_content_clipped` (function) `src/box_style.c:370` `int bx_content_clipped(int overflow_x, int overflow_y)`
- `rel_auto` (function) `src/box_style.c:376` `static int rel_auto(int px, int pct, double basis)`
- `bx_rel_shift` (function) `src/box_style.c:381` `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis)`
- `bx_lp_px` (function) `src/box_style.c:387` `double bx_lp_px(int px_val, int pct_pm, double basis)`
- `bx_content_cap` (function) `src/box_style.c:398` `double bx_content_cap(double width_cap, int border_box,
                      double pad_l, doubl...`
- `bx_flex_min_clamp` (function) `src/box_style.c:409` `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box,
                      ...`
- `bx_border_span` (function) `src/box_style.c:416` `double bx_border_span(double width_cap, int border_box,
                      double pad_l, doubl...`
- `bg_size_component` (function) `src/box_style.c:428` `static double bg_size_component(int px_val, int pct_pm, double area)` -- One background-size component in px, or -1 when it is `auto` (Backgrounds 3 section 3.9).
- `bx_background_layer` (function) `src/box_style.c:435` `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h,
                    ...`
- `bx_display_name` (function) `src/box_style.c:474` `const char *bx_display_name(bx_display d)`
- `bx_flex_max_clamp` (function) `src/box_style.c:487` `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box,
                     ...`
- `bx_place_ex` (function) `src/box_style.c:494` `bx_hplace bx_place_ex(double inset_l, double inset_r, double width_cap, int center,
             ...`
- `bx_line_height_px` (function) `src/box_style.c:504` `double bx_line_height_px(int line_scale, double font_px)`

## src/box_tree.c
Depends on: `include/box_style.h`, `include/box_tree.h`, `include/compositor.h`, `include/css.h`
- `layout_block` (function) `src/box_tree.c:40` `static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,
                   ...` -- Block container: stack non-none children vertically, collapsing each child's top * margin with the previous child's...
- `height` (function) `src/box_tree.c:77` `* exactly that height (Flexbox 9.4 step 15).
 *
 * wrap_reverse (node->wrap_reverse): when node->...`
- `hypothetical_main` (function) `src/box_tree.c:98` `static double hypothetical_main(const bt_node *n)` -- static fx_status apply_auto_margins(bt_node *const *kids, size_t ln, double cw, double gap, fx_result *res) {...
- `pack_lines` (function) `src/box_tree.c:103` `static void pack_lines(int align_content, double free_h, size_t n, double *line_h,
              ...` -- al[k] = (kids[k]->mauto & BT_MAUTO_LEFT) != 0; ar[k] = (kids[k]->mauto & BT_MAUTO_RIGHT) != 0; any |= al[k] | ar[k]...
- `layout_flex_ltr` (function) `src/box_tree.c:118` `static bt_status layout_flex_ltr(bt_node *node, bt_node *const *kids, size_t nk,
                ...`
- `swap_auto_margins` (function) `src/box_tree.c:199` `static void swap_auto_margins(bt_node *const *kids, size_t nk)`
- `layout_flex` (function) `src/box_tree.c:207` `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,
                    ...` -- at += line_h[L] + rgap + between; } node->h = pt + total + pb; return BT_OK; } static void swap_auto_margins(bt_node...
- `rows_packed` (function) `src/box_tree.c:237` `static int rows_packed(const bt_node *node)` -- Row track sizing (CSS Grid 1 11.4-11.8, the parts this engine models): a px row is that size; with a definite inner...
- `grid_size_rows` (function) `src/box_tree.c:242` `static void grid_size_rows(const bt_node *node, double *rowh, size_t nrows, double rgap)`
- `size_px` (function) `src/box_tree.c:289` `static double size_px(const bt_size *z, double area)`
- `grid_item_width` (function) `src/box_tree.c:293` `static double grid_item_width(const bt_node *k, double area)` -- The width of a grid item in its area (CSS Grid 1 6.2): the declared one, else its fit width if it does * not...
- `grid_item_shift` (function) `src/box_tree.c:303` `static double grid_item_shift(const bt_node *k, double slack)` -- The width of a grid item in its area (CSS Grid 1 6.2): the declared one, else its fit width if it does * not...
- `layout_grid` (function) `src/box_tree.c:309` `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,
                    ...`
- `sized` (function) `src/box_tree.c:379` `* the tracks are sized (CSS Grid 1 11.5, items spanning several tracks come * last);`
- `layout_node` (function) `src/box_tree.c:463` `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)`
- `bt_layout` (function) `src/box_tree.c:508` `bt_status bt_layout(bt_node *root, double avail_w)`
- `tree_order` (function) `src/box_tree.c:550` `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)` -- The box tree's depth-first order: order[i] is the rank of box i, children in index order, roots (parent_id == -1)...
- `find_positioned_ancestor` (function) `src/box_tree.c:580` `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,
                       ...` -- Walk the parent_id chain from `start` to find the nearest ancestor with position != STATIC.
- `resolve_inset` (function) `src/box_tree.c:600` `static double resolve_inset(int v, int pct_pm, double basis)` -- Resolves an inset <length-percentage>: PV_LEN_UNSET or BT_LEN_AUTO with no percentage half → 0 (anchor at the...
- `inset_unset` (function) `src/box_tree.c:609` `static int inset_unset(int v, int pct_pm)` -- Stage 2b: an inset axis the author left undeclared (UNSET) or `auto`.
- `border_px` (function) `src/box_tree.c:613` `static double border_px(int w)`
- `bt_containing_block` (function) `src/box_tree.c:615` `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,
                        ...`
- `block` (function) `src/box_tree.c:626` `* true block (same flow neighbourhood), strictly better than zeros. NULL
     * placed keeps lega...`
- `bt_resolve_positioning` (function) `src/box_tree.c:650` `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,
                          ...`
- `box_has_transform` (function) `src/box_tree.c:679` `static int box_has_transform(const pv_box_def *b)` -- their own (layer, z, tree order) inside it.
- `sc_forms` (function) `src/box_tree.c:686` `static int sc_forms(const pv_box_def *b)`
- `sc_chain_compare` (function) `src/box_tree.c:696` `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)`
- `nest_in_contexts` (function) `src/box_tree.c:705` `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,
    ...`
- `bt_abs_auto_shift` (function) `src/box_tree.c:773` `double bt_abs_auto_shift(double avail, double size, int horizontal)`
- `bt_position_of` (function) `src/box_tree.c:780` `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,
                   const doubl...` -- Where box i goes once it is out of (or offset in) the flow: its border-box origin.
- `bt_resolve_positioning_ex` (function) `src/box_tree.c:850` `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,
                       ...`
- `oof_walk` (function) `src/box_tree.c:932` `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)` -- Shared walk for the Stage 2d classifiers: nearest==1 stops at the first * ABSOLUTE/FIXED box, nearest==0 remembers...
- `bt_oof_anchor` (function) `src/box_tree.c:949` `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)`
- `bt_oof_root` (function) `src/box_tree.c:953` `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)`
- `box_captures_fixed` (function) `src/box_tree.c:959` `static int box_captures_fixed(const pv_box_def *b)` -- A transform, a translate percentage or any filter makes a box the containing block of * its fixed descendants.
- `bt_fixed_pinned` (function) `src/box_tree.c:967` `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)`
- `bt_box_hidden` (function) `src/box_tree.c:984` `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)`
- `bt_in_subtree` (function) `src/box_tree.c:998` `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)`
- `bt_oof_avail` (function) `src/box_tree.c:1009` `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)`
- `bt_fades` (function) `src/box_tree.c:1017` `int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i)`
- `bt_defer_roots` (function) `src/box_tree.c:1024` `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,
                      const bt_positi...`

## src/browser.c
Depends on: `include/about_page.h`, `include/browser.h`, `include/url.h`, `include/utf8_step.h`, `include/util.h`
- `free_page` (function) `src/browser.c:20` `static void free_page(browser_state *bs)`
- `clear_status` (function) `src/browser.c:30` `static void clear_status(browser_state *bs)` -- #include <stdlib.h> #include <math.h> #include <string.h> static void free_page(browser_state *bs) { if (bs == NULL)...
- `free_history` (function) `src/browser.c:35` `static void free_history(browser_state *bs)`
- `free_stash` (function) `src/browser.c:51` `static void free_stash(browser_state *bs)`
- `free_pending` (function) `src/browser.c:63` `static void free_pending(browser_state *bs)` -- enum { PENDING_NONE = 0, PENDING_NEW = 1, PENDING_MOVE = 2 }; static void free_stash(browser_state *bs) { for...
- `begin_pending` (function) `src/browser.c:76` `static void begin_pending(browser_state *bs, int kind)` -- Opens a pending navigation of kind: the committed position and page are saved * (the page moves, it is not copied)...
- `free_exceptions` (function) `src/browser.c:87` `static void free_exceptions(browser_state *bs)`
- `is_https_url` (function) `src/browser.c:96` `static int is_https_url(const char *s)`
- `is_local_path` (function) `src/browser.c:100` `static int is_local_path(const char *s)`
- `url_is_allowed` (function) `src/browser.c:105` `static int url_is_allowed(const char *url)`
- `xstrdup` (function) `src/browser.c:120` `static char *xstrdup(const char *s)`
- `cp1252_to_ucs` (function) `src/browser.c:134` `static unsigned int cp1252_to_ucs(unsigned char c)` -- Unicode scalar for a Windows-1252 byte (only meaningful for c >= 0x80).
- `utf8_encode` (function) `src/browser.c:148` `static size_t utf8_encode(unsigned int cp, char *out)` -- Encodes a BMP scalar (<= 0xFFFF) as UTF-8 into out (up to 3 bytes); returns the * byte count written.
- `browser_init` (function) `src/browser.c:202` `browser_status browser_init(browser_state *bs)`
- `browser_free` (function) `src/browser.c:213` `void browser_free(browser_state *bs)`
- `browser_set_url_bar` (function) `src/browser.c:225` `browser_status browser_set_url_bar(browser_state *bs, const char *url)`
- `browser_commit_url_bar` (function) `src/browser.c:237` `browser_status browser_commit_url_bar(browser_state *bs)`
- `browser_navigate` (function) `src/browser.c:293` `browser_status browser_navigate(browser_state *bs, const char *url)`
- `browser_push_state` (function) `src/browser.c:325` `browser_status browser_push_state(browser_state *bs, const char *url)`
- `browser_replace_state` (function) `src/browser.c:333` `browser_status browser_replace_state(browser_state *bs, const char *url)`
- `browser_redirect_entry` (function) `src/browser.c:340` `browser_status browser_redirect_entry(browser_state *bs, const char *url)`
- `browser_set_entry_scroll` (function) `src/browser.c:352` `void browser_set_entry_scroll(browser_state *bs, double scroll)`
- `browser_entry_scroll` (function) `src/browser.c:357` `double browser_entry_scroll(const browser_state *bs)`
- `browser_entry_doc` (function) `src/browser.c:362` `int browser_entry_doc(const browser_state *bs, size_t pos)`
- `browser_doc_index` (function) `src/browser.c:367` `int browser_doc_index(const browser_state *bs)`
- `browser_back` (function) `src/browser.c:375` `browser_status browser_back(browser_state *bs)`
- `browser_forward` (function) `src/browser.c:388` `browser_status browser_forward(browser_state *bs)`
- `browser_can_back` (function) `src/browser.c:401` `int browser_can_back(const browser_state *bs)`
- `browser_can_forward` (function) `src/browser.c:405` `int browser_can_forward(const browser_state *bs)`
- `browser_current_url` (function) `src/browser.c:409` `const char *browser_current_url(const browser_state *bs)`
- `browser_url_bar_selection` (function) `src/browser.c:414` `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)`
- `browser_url_bar_delete_selection` (function) `src/browser.c:425` `int browser_url_bar_delete_selection(browser_state *bs)`
- `browser_url_bar_insert` (function) `src/browser.c:435` `browser_status browser_url_bar_insert(browser_state *bs, char c)`
- `browser_url_bar_backspace` (function) `src/browser.c:450` `browser_status browser_url_bar_backspace(browser_state *bs)`
- `browser_url_bar_delete` (function) `src/browser.c:463` `browser_status browser_url_bar_delete(browser_state *bs)`
- `step_cursor` (function) `src/browser.c:474` `static void step_cursor(browser_state *bs, long delta)` -- return BROWSER_OK; } browser_status browser_url_bar_delete(browser_state *bs) { if (bs == NULL) return...
- `browser_url_bar_move_cursor` (function) `src/browser.c:481` `browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)`
- `browser_url_bar_extend_cursor` (function) `src/browser.c:488` `browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)`
- `browser_url_bar_set_cursor` (function) `src/browser.c:494` `browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)`
- `browser_url_bar_select_all` (function) `src/browser.c:502` `browser_status browser_url_bar_select_all(browser_state *bs)`
- `browser_url_bar_clear` (function) `src/browser.c:509` `browser_status browser_url_bar_clear(browser_state *bs)`
- `browser_set_page` (function) `src/browser.c:518` `browser_status browser_set_page(browser_state *bs, const char *title,
                           ...`
- `browser_set_status` (function) `src/browser.c:540` `browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)`
- `browser_status_text` (function) `src/browser.c:554` `const char *browser_status_text(const browser_state *bs, uint64_t now_ms)`
- `host_equal` (function) `src/browser.c:562` `static int host_equal(const char *a, const char *b)`
- `browser_is_exception` (function) `src/browser.c:573` `int browser_is_exception(const browser_state *bs, const char *host)`
- `browser_add_exception` (function) `src/browser.c:581` `browser_status browser_add_exception(browser_state *bs, const char *host)`
- `browser_closed_push` (function) `src/browser.c:599` `browser_status browser_closed_push(browser_closed *c, const char *url)`
- `browser_closed_pop` (function) `src/browser.c:614` `int browser_closed_pop(browser_closed *c, char *out, size_t cap)`
- `browser_commit_pending` (function) `src/browser.c:626` `void browser_commit_pending(browser_state *bs)`
- `browser_abort_pending` (function) `src/browser.c:631` `int browser_abort_pending(browser_state *bs)`
- `browser_has_pending` (function) `src/browser.c:661` `int browser_has_pending(const browser_state *bs)`

## src/cached_fetch.c
Depends on: `include/cached_fetch.h`
- `trace` (function) `src/cached_fetch.c:18` `static void trace(const char *what, const char *url)` -- fetcher, and so the same policy, as an uncached request.  #define _POSIX_C_SOURCE 200809L #include "cached_fetch.h"...
- `cf_set_store` (function) `src/cached_fetch.c:22` `void cf_set_store(hc_store *store)`
- `cf_store` (function) `src/cached_fetch.c:23` `hc_store *cf_store(void)`
- `cacheable_request` (function) `src/cached_fetch.c:26` `static int cacheable_request(const sf_config *cfg, const char *url)` -- #include <stdlib.h> #include <string.h> static hc_store *g_store; /* FREEDOM_TRACE_FETCH=1: one line per cache...
- `copy_val` (function) `src/cached_fetch.c:33` `static void copy_val(char *dst, size_t cap, const char *src)`
- `meta_from_response` (function) `src/cached_fetch.c:40` `static void meta_from_response(hc_meta *m, const sf_response *r, const char *url, time_t now)`
- `response_from_cache` (function) `src/cached_fetch.c:53` `static int response_from_cache(sf_response *out, const hc_meta *m, uint8_t *body, size_t len)` -- static void meta_from_response(hc_meta *m, const sf_response *r, const char *url, time_t now) { memset(m, 0, sizeof...
- `remember` (function) `src/cached_fetch.c:77` `static void remember(hc_store *store, const char *partition, const char *url,
                   ...`
- `cf_get_with` (function) `src/cached_fetch.c:85` `sf_status cf_get_with(hc_store *store, cf_fetch_fn fetch, const char *partition, const char *url,...`
- `cf_get` (function) `src/cached_fetch.c:133` `sf_status cf_get(const char *partition, const char *url, sf_config *cfg, sf_response *out,
      ...`
- `redirect_load` (function) `src/cached_fetch.c:140` `static int redirect_load(void *ctx, const char *from, time_t now, char *out, size_t cap)` -- } trace("miss", url); sf_status st = fetch(url, cfg, out, downgraded, allowlisted); if (st == SF_OK) remember(store...
- `redirect_save` (function) `src/cached_fetch.c:144` `static void redirect_save(void *ctx, const char *from, const char *to, time_t now)`
- `cf_attach_redirect_memory` (function) `src/cached_fetch.c:148` `void cf_attach_redirect_memory(hc_store *store)`

## src/canvas2d.c
Depends on: `include/canvas2d.h`, `include/css_color.h`, `include/css_values.h`
- `fin` (function) `src/canvas2d.c:72` `static int fin(double v)`
- `clampc` (function) `src/canvas2d.c:73` `static double clampc(double v)`
- `cur` (function) `src/canvas2d.c:76` `static c2d_state *cur(c2d_canvas *c)`
- `ccur` (function) `src/canvas2d.c:77` `static const c2d_state *ccur(const c2d_canvas *c)`
- `style_drop` (function) `src/canvas2d.c:79` `static void style_drop(c2d_style *s)`
- `style_ref` (function) `src/canvas2d.c:84` `static void style_ref(c2d_style *s)`
- `state_init` (function) `src/canvas2d.c:88` `static void state_init(c2d_state *s)`
- `singular` (function) `src/canvas2d.c:100` `static int singular(const cairo_matrix_t *m)` -- Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE, where one CSS * pixel becomes geometry no...
- `sync_matrix` (function) `src/canvas2d.c:108` `static void sync_matrix(c2d_canvas *c)` -- Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE, where one CSS * pixel becomes geometry no...
- `destroy_cr` (function) `src/canvas2d.c:114` `static void destroy_cr(c2d_canvas *c)`
- `heal` (function) `src/canvas2d.c:123` `static void heal(c2d_canvas *c)` -- A Cairo error (overflowing coordinates) is permanent for a cairo_t: start a new one on the * same pixels with the...
- `reset_state` (function) `src/canvas2d.c:131` `static void reset_state(c2d_canvas *c)`
- `alloc_surface` (function) `src/canvas2d.c:138` `static c2d_status alloc_surface(c2d_canvas *c, uint32_t w, uint32_t h)`
- `c2d_new` (function) `src/canvas2d.c:155` `c2d_status c2d_new(uint32_t w, uint32_t h, c2d_canvas **out)`
- `c2d_free` (function) `src/canvas2d.c:169` `void c2d_free(c2d_canvas *c)`
- `c2d_resize` (function) `src/canvas2d.c:177` `c2d_status c2d_resize(c2d_canvas *c, uint32_t w, uint32_t h)`
- `c2d_width` (function) `src/canvas2d.c:187` `uint32_t c2d_width(const c2d_canvas *c)`
- `c2d_height` (function) `src/canvas2d.c:188` `uint32_t c2d_height(const c2d_canvas *c)`
- `c2d_save` (function) `src/canvas2d.c:192` `void c2d_save(c2d_canvas *c)`
- `c2d_restore` (function) `src/canvas2d.c:202` `void c2d_restore(c2d_canvas *c)`
- `c2d_set_transform` (function) `src/canvas2d.c:212` `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)`
- `c2d_transform` (function) `src/canvas2d.c:218` `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)`
- `c2d_get_transform` (function) `src/canvas2d.c:229` `void c2d_get_transform(const c2d_canvas *c, double m[6])`
- `c2d_set_global_alpha` (function) `src/canvas2d.c:236` `void c2d_set_global_alpha(c2d_canvas *c, double a)`
- `c2d_global_alpha` (function) `src/canvas2d.c:240` `double c2d_global_alpha(const c2d_canvas *c)`
- `c2d_set_composite` (function) `src/canvas2d.c:242` `c2d_status c2d_set_composite(c2d_canvas *c, const char *op)`
- `c2d_composite` (function) `src/canvas2d.c:248` `const char *c2d_composite(const c2d_canvas *c)`
- `c2d_set_line_width` (function) `src/canvas2d.c:250` `void c2d_set_line_width(c2d_canvas *c, double w)`
- `c2d_set_line_cap` (function) `src/canvas2d.c:254` `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap)`
- `c2d_set_line_join` (function) `src/canvas2d.c:257` `void c2d_set_line_join(c2d_canvas *c, c2d_join join)`
- `c2d_set_miter_limit` (function) `src/canvas2d.c:260` `void c2d_set_miter_limit(c2d_canvas *c, double m)`
- `c2d_set_dash` (function) `src/canvas2d.c:265` `c2d_status c2d_set_dash(c2d_canvas *c, const double *seg, size_t n, double offset)`
- `c2d_set_smoothing` (function) `src/canvas2d.c:278` `void c2d_set_smoothing(c2d_canvas *c, int on)`
- `c2d_set_color` (function) `src/canvas2d.c:280` `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4])`
- `c2d_set_gradient` (function) `src/canvas2d.c:289` `c2d_status c2d_set_gradient(c2d_canvas *c, int which, int kind, const double geo[6],
            ...`
- `c2d_set_none` (function) `src/canvas2d.c:314` `void c2d_set_none(c2d_canvas *c, int which)`
- `path_ok` (function) `src/canvas2d.c:322` `static int path_ok(c2d_canvas *c)`
- `c2d_begin_path` (function) `src/canvas2d.c:324` `void c2d_begin_path(c2d_canvas *c)`
- `c2d_move_to` (function) `src/canvas2d.c:326` `void c2d_move_to(c2d_canvas *c, double x, double y)`
- `ensure_sub` (function) `src/canvas2d.c:333` `static void ensure_sub(c2d_canvas *c, double x, double y)` -- /* --- path --- static int path_ok(c2d_canvas *c) { return c != NULL && c->cr != NULL && !singular(&cur(c)->m); }...
- `c2d_line_to` (function) `src/canvas2d.c:337` `void c2d_line_to(c2d_canvas *c, double x, double y)`
- `c2d_close_path` (function) `src/canvas2d.c:345` `void c2d_close_path(c2d_canvas *c)`
- `c2d_quad_to` (function) `src/canvas2d.c:350` `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y)`
- `c2d_bezier_to` (function) `src/canvas2d.c:361` `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, doubl...`
- `norm_sweep` (function) `src/canvas2d.c:370` `static void norm_sweep(double *a0, double *a1, int ccw)` -- Sweep normalisation of HTML 4.12.5.1.10: a sweep of at least a full turn is exactly one turn * (and bounds Cairo's...
- `c2d_arc` (function) `src/canvas2d.c:381` `c2d_status c2d_arc(c2d_canvas *c, double x, double y, double r, double a0, double a1, int ccw)`
- `c2d_arc_to` (function) `src/canvas2d.c:393` `c2d_status c2d_arc_to(c2d_canvas *c, double x1, double y1, double x2, double y2, double r)`
- `c2d_ellipse` (function) `src/canvas2d.c:426` `c2d_status c2d_ellipse(c2d_canvas *c, double x, double y, double rx, double ry, double rot,
     ...`
- `c2d_rect` (function) `src/canvas2d.c:445` `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h)`
- `path_length` (function) `src/canvas2d.c:454` `static double path_length(cairo_t *cr, double cap)` -- cairo_set_matrix(c->cr, &saved); heal(c); return C2D_OK; } void c2d_rect(c2d_canvas *c, double x, double y, double...
- `apply_line` (function) `src/canvas2d.c:475` `static void apply_line(c2d_canvas *c)`
- `set_source` (function) `src/canvas2d.c:498` `static double set_source(c2d_canvas *c, int which)` -- Sets the source for style `which`; returns the extra alpha the caller must still apply * (1 when folded into a solid...
- `paint_path` (function) `src/canvas2d.c:511` `static void paint_path(c2d_canvas *c, int which, int evenodd)` -- (1 when folded into a solid color), or a negative value when nothing would paint. static double...
- `c2d_fill` (function) `src/canvas2d.c:540` `void c2d_fill(c2d_canvas *c, int evenodd)`
- `c2d_stroke` (function) `src/canvas2d.c:545` `void c2d_stroke(c2d_canvas *c)`
- `c2d_clip` (function) `src/canvas2d.c:550` `void c2d_clip(c2d_canvas *c, int evenodd)`
- `minutes` (function) `src/canvas2d.c:559` `* of clips of huge curves ran the tessellator for minutes (fuzz-c2d). Past the bound the clip * becomes empty (fail...`
- `c2d_is_point_in_path` (function) `src/canvas2d.c:583` `int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd)`
- `c2d_path_stash` (function) `src/canvas2d.c:594` `void c2d_path_stash(c2d_canvas *c)`
- `c2d_path_unstash` (function) `src/canvas2d.c:601` `void c2d_path_unstash(c2d_canvas *c)`
- `rect_op` (function) `src/canvas2d.c:613` `static void rect_op(c2d_canvas *c, double x, double y, double w, double h, int mode)` -- } void c2d_path_unstash(c2d_canvas *c) { if (c == NULL || c->cr == NULL) return; cairo_new_path(c->cr); if (c->stash...
- `c2d_fill_rect` (function) `src/canvas2d.c:636` `void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h)`
- `c2d_stroke_rect` (function) `src/canvas2d.c:637` `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h)`
- `c2d_clear_rect` (function) `src/canvas2d.c:638` `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h)`
- `c2d_draw_image` (function) `src/canvas2d.c:642` `c2d_status c2d_draw_image(c2d_canvas *c, const uint8_t *argb, uint32_t w, uint32_t h,
           ...`
- `c2d_get_image_data` (function) `src/canvas2d.c:735` `c2d_status c2d_get_image_data(const c2d_canvas *c, int32_t x, int32_t y, uint32_t w, uint32_t h,
...`
- `c2d_put_image_data` (function) `src/canvas2d.c:765` `c2d_status c2d_put_image_data(c2d_canvas *c, const uint8_t *rgba, uint32_t w, uint32_t h,
       ...`
- `c2d_pixels` (function) `src/canvas2d.c:802` `const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride)`
- `c2d_take_dirty` (function) `src/canvas2d.c:814` `int c2d_take_dirty(c2d_canvas *c)`
- `token_alpha` (function) `src/canvas2d.c:825` `static double token_alpha(const char *s)` -- Alpha of a color token, exactly: the 4th component of a function (comma or slash form) or * the hex digits; 1 when...
- `c2d_parse_color` (function) `src/canvas2d.c:863` `int c2d_parse_color(const char *s, double rgba[4])`
- `c2d_serialize_color` (function) `src/canvas2d.c:885` `size_t c2d_serialize_color(const double rgba[4], char *out, size_t cap)`

## src/chrome_layout.c
Depends on: `include/chrome_layout.h`
- `rect` (function) `src/chrome_layout.c:17` `static chl_rect rect(double x, double y, double w, double h)`
- `chl_rect_has` (function) `src/chrome_layout.c:26` `int chl_rect_has(chl_rect r, double x, double y)`
- `place_star` (function) `src/chrome_layout.c:31` `static void place_star(chl_layout *l)` -- static chl_rect rect(double x, double y, double w, double h) { chl_rect r; r.x = x; r.y = y; r.w = (w > 0.0) ? w...
- `chl_compute` (function) `src/chrome_layout.c:38` `chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)`
- `chl_set_actions` (function) `src/chrome_layout.c:121` `void chl_set_actions(chl_layout *l, int n)`
- `chl_set_offer` (function) `src/chrome_layout.c:138` `void chl_set_offer(chl_layout *l, int on)`
- `chl_tab_rect` (function) `src/chrome_layout.c:145` `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)`
- `chl_tab_close_rect` (function) `src/chrome_layout.c:155` `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)`
- `chl_hit` (function) `src/chrome_layout.c:165` `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)`
- `chl_tab_drop_index` (function) `src/chrome_layout.c:205` `int chl_tab_drop_index(const chl_layout *l, double x)`
- `chl_move_index` (function) `src/chrome_layout.c:215` `int chl_move_index(int i, int from, int to)`
- `chl_tab_for_digit` (function) `src/chrome_layout.c:222` `int chl_tab_for_digit(int digit, int tab_count)`
- `lower` (function) `src/chrome_layout.c:230` `static int lower(int c)`
- `has_prefix_ci` (function) `src/chrome_layout.c:233` `static int has_prefix_ci(const char *s, const char *prefix)` -- return i; } int chl_tab_for_digit(int digit, int tab_count) { if (tab_count < 1 || digit < 1 || digit > 9) return...
- `host_ends_with` (function) `src/chrome_layout.c:240` `static int host_ends_with(const char *h, size_t n, const char *suffix)` -- } /* --- identity badge --- static int lower(int c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; } /* 1 if...
- `url_host` (function) `src/chrome_layout.c:250` `static size_t url_host(const char *rest, const char **out)` -- Host of an authority-bearing URL after "scheme://": userinfo, port and one trailing * dot removed.
- `chl_identity_of` (function) `src/chrome_layout.c:268` `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,
               ...`
- `chl_identity_label` (function) `src/chrome_layout.c:292` `const char *chl_identity_label(chl_identity id)`
- `chl_findbar_compute` (function) `src/chrome_layout.c:309` `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)` -- Find bar: the field at the left, prev/next right after it, the match count, and the * close button at the right edge.
- `chl_findbar_hit` (function) `src/chrome_layout.c:345` `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)`
- `chl_tab_fallback_title` (function) `src/chrome_layout.c:357` `void chl_tab_fallback_title(const char *url, char *out, size_t cap)`

## src/compositor.c
Depends on: `include/compositor.h`, `include/css.h`
- `cx_forms_stacking_context` (function) `src/compositor.c:19` `int cx_forms_stacking_context(const cx_style *s)`
- `cx_box_layer` (function) `src/compositor.c:37` `cx_layer cx_box_layer(const cx_style *s)`
- `eff_z` (function) `src/compositor.c:53` `static int eff_z(const cx_item *it)` -- Not a stacking context: a positioned box with z:auto still paints in the * positioned/zero layer (CSS 2.1 App E...
- `cx_item_compare` (function) `src/compositor.c:57` `int cx_item_compare(const cx_item *a, const cx_item *b)`
- `insertion` (function) `src/compositor.c:72` `* falls back to insertion (correct, only slower). */
#define CX_RUN 16u
#define CX_BUF 1024u

sta...`
- `cx_sort` (function) `src/compositor.c:88` `void cx_sort(cx_item *items, size_t n)`
- `cx_ink_reach` (function) `src/compositor.c:106` `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset)`
- `cx_span_visible` (function) `src/compositor.c:123` `int cx_span_visible(double top, double h, double reach, double view_top, double view_h)`

## src/cookie.c
Depends on: `include/cookie.h`, `include/request_policy.h`
- `lower` (function) `src/cookie.c:10` `static char lower(char c)`
- `ieq` (function) `src/cookie.c:12` `static int ieq(ck_str a, const char *b, size_t n)`
- `starts` (function) `src/cookie.c:19` `static int starts(ck_str a, const char *lit, size_t n)`
- `seq` (function) `src/cookie.c:21` `static int seq(ck_str a, ck_str b)`
- `trim` (function) `src/cookie.c:23` `static ck_str trim(ck_str s)`
- `clean` (function) `src/cookie.c:29` `static int clean(ck_str s)`
- `domain_match` (function) `src/cookie.c:38` `static int domain_match(const char *host, ck_str domain)` -- while (s.n > 0 && (s.p[0] == ' ' || s.p[0] == '\t')) { ++s.p; --s.n; } while (s.n > 0 && (s.p[s.n - 1] == ' ' ||...
- `is_ip` (function) `src/cookie.c:44` `static int is_ip(const char *host)`
- `public_suffix` (function) `src/cookie.c:50` `static int public_suffix(ck_str d)` -- /* host is domain, or below it on a label boundary. static int domain_match(const char *host, ck_str domain) {...
- `default_path` (function) `src/cookie.c:58` `static ck_str default_path(const char *path)`
- `ck_make` (function) `src/cookie.c:67` `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int htt...`
- `ck_from_script` (function) `src/cookie.c:92` `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie ...`
- `ck_parse_line` (function) `src/cookie.c:140` `int ck_parse_line(const char *line, ck_cookie *out)`
- `ck_line` (function) `src/cookie.c:171` `size_t ck_line(const ck_cookie *c, char *out, size_t cap)`
- `ck_applies` (function) `src/cookie.c:183` `int ck_applies(const ck_cookie *c, const char *host, const char *path)`
- `ck_expired` (function) `src/cookie.c:193` `int ck_expired(const ck_cookie *c, long long now)`
- `ck_same` (function) `src/cookie.c:195` `int ck_same(const ck_cookie *a, const ck_cookie *b)`
- `ck_shadowed` (function) `src/cookie.c:199` `int ck_shadowed(const ck_cookie *c, const ck_cookie *old)`
- `delimiter` (function) `src/cookie.c:203` `static int delimiter(char c)`
- `digits` (function) `src/cookie.c:209` `static int digits(ck_str t, size_t lo, size_t hi, size_t *used)` -- int ck_same(const ck_cookie *a, const ck_cookie *b) { return seq(a->name, b->name) && ieq(a->domain, b->domain.p...
- `hms` (function) `src/cookie.c:218` `static int hms(ck_str t, int *h, int *m, int *s)`
- `days_from_civil` (function) `src/cookie.c:235` `static long long days_from_civil(long long y, int m, int d)`
- `ck_date` (function) `src/cookie.c:242` `long long ck_date(const char *s, size_t n)`
- `ck_document` (function) `src/cookie.c:270` `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long lo...`

## src/css.c
Depends on: `src/css_internal.h`
- `parse_num` (function) `src/css.c:18` `int parse_num(const char *s, double *out, const char **endp)` -- Parses a leading non-negative number (digits + optional fraction).
- `parse_color` (function) `src/css.c:29` `static int parse_color(const char *v)` -- Delegates to the canonical CSS <number> grammar so a number means the same thing here as in a length, a colour...
- `interp_color` (function) `src/css.c:33` `int interp_color(const char *v)`
- `css_wide_keyword` (function) `src/css.c:46` `int css_wide_keyword(const char *v)`
- `bg_alpha_of` (function) `src/css.c:58` `int bg_alpha_of(const char *v)` -- Alpha (4th) component of the first rgba()/hsla() call inside v, as a percent 0..100; CSS_LEN_UNSET when there is none.
- `interp_bg` (function) `src/css.c:62` `int interp_bg(const char *v)`
- `expand_bg_image` (function) `src/css.c:70` `int expand_bg_image(const char *val, css_decl *dst, int cap,
                           char (*ur...`
- `expand_background` (function) `src/css.c:75` `int expand_background(const char *val, css_decl *dst, int cap,
                             char ...`
- `emit_len` (function) `src/css.c:80` `int emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_aut...`
- `expand_box4` (function) `src/css.c:85` `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,
                   ...`
- `expand_box2` (function) `src/css.c:90` `int expand_box2(const char *val, int slot_start, int slot_end,
                       int allow_a...`
- `interp_len` (function) `src/css.c:95` `int interp_len(const char *v, int allow_auto, int *out)`
- `interp_lp` (function) `src/css.c:99` `int interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, int...`
- `lp_can_be_nonneg` (function) `src/css.c:104` `int lp_can_be_nonneg(int px_val, int pct_pm)`
- `next_ws_token` (function) `src/css.c:108` `int next_ws_token(const char **p, char *tok, size_t cap)`
- `interp_align` (function) `src/css.c:112` `int interp_align(const char *v)`
- `interp_fontsize_ex` (function) `src/css.c:116` `int interp_fontsize_ex(const char *v, int *abs_out)`
- `anim_iters` (function) `src/css.c:119` `int anim_iters(double d)`
- `interp_lineheight` (function) `src/css.c:125` `int interp_lineheight(const char *v)`
- `interp_weight` (function) `src/css.c:129` `int interp_weight(const char *v)`
- `interp_style` (function) `src/css.c:133` `int interp_style(const char *v)`
- `interp_textdeco` (function) `src/css.c:137` `int interp_textdeco(const char *v)`
- `interp_display` (function) `src/css.c:141` `int interp_display(const char *v)`
- `interp_gap` (function) `src/css.c:145` `int interp_gap(const char *v)`
- `interp_justify` (function) `src/css.c:149` `int interp_justify(const char *v)`
- `expand_grid_template_cols` (function) `src/css.c:153` `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
- `interp_fontfamily` (function) `src/css.c:159` `int interp_fontfamily(const char *v)` -- Text-presentation family lives in css_text.c (single owner).
- `interp_texttransform` (function) `src/css.c:160` `int interp_texttransform(const char *v)`
- `interp_opacity` (function) `src/css.c:161` `int interp_opacity(const char *v)`
- `expand_valign` (function) `src/css.c:162` `int expand_valign(const char *val, css_decl *dst, int cap)`
- `interp_transition_property` (function) `src/css.c:163` `int interp_transition_property(const char *v)`
- `interp_whitespace` (function) `src/css.c:164` `int interp_whitespace(const char *v)`
- `interp_tabsize` (function) `src/css.c:165` `int interp_tabsize(const char *v)`
- `interp_textdeco_style` (function) `src/css.c:166` `int interp_textdeco_style(const char *v)`
- `interp_textdeco_thickness` (function) `src/css.c:167` `int interp_textdeco_thickness(const char *v)`
- `interp_aspect_ratio` (function) `src/css.c:168` `int interp_aspect_ratio(const char *v, int *num, int *den)`
- `interp_direction` (function) `src/css.c:169` `int interp_direction(const char *v)`
- `interp_liststyle` (function) `src/css.c:170` `int interp_liststyle(const char *v)`
- `emit_spacing` (function) `src/css.c:171` `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
- `expand_shadow` (function) `src/css.c:172` `int expand_shadow(const char *val, css_decl *dst, int cap)`
- `interp_position` (function) `src/css.c:176` `int interp_position(const char *v)`
- `interp_boxsizing` (function) `src/css.c:185` `int interp_boxsizing(const char *v)`
- `interp_float` (function) `src/css.c:191` `int interp_float(const char *v)`
- `interp_clear` (function) `src/css.c:198` `int interp_clear(const char *v)`
- `interp_visibility` (function) `src/css.c:208` `int interp_visibility(const char *v)`
- `interp_overflow` (function) `src/css.c:215` `int interp_overflow(const char *v)`
- `interp_cursor` (function) `src/css.c:247` `int interp_cursor(const char *v)`
- `interp_text_overflow` (function) `src/css.c:279` `int interp_text_overflow(const char *v)`
- `interp_word_break` (function) `src/css.c:285` `int interp_word_break(const char *v)`
- `interp_overflow_wrap` (function) `src/css.c:293` `int interp_overflow_wrap(const char *v)`
- `interp_border_collapse` (function) `src/css.c:301` `int interp_border_collapse(const char *v)` -- if (csel_ci_eq(v, "break-all"))  return CSS_WB_BREAK;       /* greedy mid-line break if (csel_ci_eq(v...
- `number` (function) `src/css.c:310` `* number (no unit) as px (common in shorthand context like "10 5"). */
int interp_border_spacing(...`
- `interp_empty_cells` (function) `src/css.c:335` `int interp_empty_cells(const char *v)` -- if (interp_len(tok, 0, &px) && px >= 0) { if (px > CSS_BORDER_SPACING_MAX) px = CSS_BORDER_SPACING_MAX; return px; }...
- `interp_caption_side` (function) `src/css.c:342` `int interp_caption_side(const char *v)` -- px = css_round_clamp(num, 0, CSS_BORDER_SPACING_MAX); return px; } return -1; } /* empty-cells: show/hide. -1...
- `interp_table_layout` (function) `src/css.c:349` `int interp_table_layout(const char *v)` -- int interp_empty_cells(const char *v) { if (csel_ci_eq(v, "show")) return CSS_EC_SHOW; if (csel_ci_eq(v, "hide"))...
- `interp_font_variant` (function) `src/css.c:356` `int interp_font_variant(const char *v)` -- int interp_caption_side(const char *v) { if (csel_ci_eq(v, "top"))    return CSS_CS_TOP; if (csel_ci_eq(v...
- `interp_hyphens` (function) `src/css.c:364` `int interp_hyphens(const char *v)` -- if (csel_ci_eq(v, "auto"))  return CSS_TL_AUTO; if (csel_ci_eq(v, "fixed")) return CSS_TL_FIXED; return -1; } /*...
- `interp_user_select` (function) `src/css.c:372` `int interp_user_select(const char *v)` -- if (csel_ci_eq(v, "small-caps")) return CSS_FV_SMALL_CAPS; /* all-small-caps, petite-caps, etc: out of scope, fail...
- `interp_caret_color` (function) `src/css.c:381` `int interp_caret_color(const char *v)` -- if (csel_ci_eq(v, "auto"))   return CSS_HY_AUTO; return -1; } /* user-select: none/text/all/auto. -1 unknown. int...
- `interp_appearance` (function) `src/css.c:393` `int interp_appearance(const char *v)` -- appearance (CSS Basic UI 4 section 6.1).
- `interp_pointer_events` (function) `src/css.c:411` `int interp_pointer_events(const char *v)` -- pointer-events.
- `interp_bg_repeat` (function) `src/css.c:423` `static int interp_bg_repeat(const char *v)` -- of them means "this element is a target" -- the same answer as `auto`.
- `interp_bg_repeat2` (function) `src/css.c:434` `int interp_bg_repeat2(const char *v)` -- Two-value background-repeat (CSS Backgrounds 3 3.4): `repeat no-repeat` is * repeat-x, `no-repeat repeat` is...
- `layer` (function) `src/css.c:455` `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling
 * and a later ...`
- `expand_background_layer` (function) `src/css.c:464` `int expand_background_layer(const char *val, css_decl *dst, int cap)`
- `bg_to_mask_slot` (function) `src/css.c:534` `static int bg_to_mask_slot(int prop)`
- `remap_to_mask` (function) `src/css.c:548` `static int remap_to_mask(css_decl *dst, int n)`
- `expand_mask_geometry` (function) `src/css.c:557` `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)`
- `emit_mask_image` (function) `src/css.c:576` `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,
                  ...` -- mask / mask-image with a url(): the URL into the image pool (gated downstream like a background-image; a data: SVG...
- `interp_bg_size` (function) `src/css.c:595` `int interp_bg_size(const char *v)` -- dst[n].prop = P_MASK_URL; dst[n].ival = -1; if (has && urltab != NULL && *nurl < urlcap) { memcpy(urltab[*nurl], u...
- `interp_bg_clip` (function) `src/css.c:602` `int interp_bg_clip(const char *v)` -- +n; if (strcmp(prop, "mask") == 0 && !css_wide_keyword(val)) n += remap_to_mask(dst + n...
- `interp_bg_origin` (function) `src/css.c:610` `int interp_bg_origin(const char *v)` -- if (csel_ci_eq(v, "auto"))    return CSS_BGS_AUTO; if (csel_ci_eq(v, "cover"))   return CSS_BGS_COVER; if...
- `interp_bg_attachment` (function) `src/css.c:617` `int interp_bg_attachment(const char *v)` -- if (csel_ci_eq(v, "border-box"))   return CSS_BGC_BORDER_BOX; if (csel_ci_eq(v, "padding-box"))  return...
- `interp_isolation` (function) `src/css.c:624` `int interp_isolation(const char *v)` -- int interp_bg_origin(const char *v) { if (csel_ci_eq(v, "padding-box"))  return CSS_BGO_PADDING_BOX; if...
- `interp_contain` (function) `src/css.c:630` `int interp_contain(const char *v)` -- /* background-attachment: scroll/fixed/local. -1 unknown. int interp_bg_attachment(const char *v) { if...
- `interp_content_visibility` (function) `src/css.c:651` `int interp_content_visibility(const char *v)` -- while (*p == ' ' || *p == '\t') ++p; if (*p == '\0') break; char tok[CSS_VAL_TOK_MAX]; size_t k = 0; while (*p !=...
- `interp_image_rendering` (function) `src/css.c:658` `int interp_image_rendering(const char *v)` -- else if (csel_ci_eq(tok, "layout")) mask |= CSS_CONTAIN_LAYOUT; else if (csel_ci_eq(tok, "style"))  mask |=...
- `interp_color_scheme` (function) `src/css.c:666` `int interp_color_scheme(const char *v)` -- color-scheme: normal, or a list naming light, dark or both (Color Adjust 1 2.2); `only` and * unknown schemes add...
- `interp_accent_color` (function) `src/css.c:679` `int interp_accent_color(const char *v)` -- unknown schemes add nothing. -1 when the list names neither. int interp_color_scheme(const char *v) { if...
- `interp_print_color_adjust` (function) `src/css.c:684` `int interp_print_color_adjust(const char *v)` -- while (*p == ' ' || *p == '\t') ++p; size_t n = strcspn(p, " \t"); if (n == 5 && csel_span_eq(p, "light", 5, 1))...
- `interp_forced_color_adjust` (function) `src/css.c:690` `int interp_forced_color_adjust(const char *v)` -- return light && dark ?
- `interp_mix_blend_mode` (function) `src/css.c:697` `int interp_mix_blend_mode(const char *v)` -- /* print-color-adjust: economy/exact. -1 unknown. int interp_print_color_adjust(const char *v) { if (csel_ci_eq(v...
- `interp_object_pos` (function) `src/css.c:720` `int interp_object_pos(const char *v)` -- object-position: <position> restricted to keywords and percentages (a length would need the free space at paint...
- `interp_object_fit` (function) `src/css.c:762` `int interp_object_fit(const char *v)`
- `interp_list_style_pos` (function) `src/css.c:771` `int interp_list_style_pos(const char *v)` -- y = swap ? pm[0] : pm[1]; } return CSS_OBJPOS_PACK(x, y); } int interp_object_fit(const char *v) { if (csel_ci_eq(v...
- `interp_font_kerning` (function) `src/css.c:777` `int interp_font_kerning(const char *v)` -- if (csel_ci_eq(v, "fill"))        return CSS_OFI_FILL; if (csel_ci_eq(v, "contain"))     return CSS_OFI_CONTAIN; if...
- `interp_text_rendering` (function) `src/css.c:784` `int interp_text_rendering(const char *v)` -- /* list-style-position: inside/outside. -1 unknown. int interp_list_style_pos(const char *v) { if (csel_ci_eq(v...
- `interp_font_stretch` (function) `src/css.c:792` `int interp_font_stretch(const char *v)` -- if (csel_ci_eq(v, "auto"))   return CSS_FK_AUTO; if (csel_ci_eq(v, "normal")) return CSS_FK_NORMAL; if...
- `interp_resize` (function) `src/css.c:805` `int interp_resize(const char *v)` -- /* font-stretch: normal/condensed/expanded/etc. -1 unknown. int interp_font_stretch(const char *v) { if...
- `interp_scroll_behavior` (function) `src/css.c:813` `int interp_scroll_behavior(const char *v)` -- if (csel_ci_eq(v, "semi-expanded"))      return CSS_FS_SEMI_EXPANDED; if (csel_ci_eq(v, "extra-expanded"))...
- `interp_overscroll_behavior` (function) `src/css.c:835` `int interp_overscroll_behavior(const char *v)` -- all, so every one of them behaves exactly like the default -- the same answer as `auto`.
- `interp_backface_visibility` (function) `src/css.c:842` `int interp_backface_visibility(const char *v)` -- if (csel_ci_eq(v, "pan-x") || csel_ci_eq(v, "pan-y") || csel_ci_eq(v, "pan-left") || csel_ci_eq(v, "pan-right") ||...
- `interp_border_style` (function) `src/css.c:865` `int interp_border_style(const char *v)`
- `sheet_viewport` (function) `src/css.c:1014` `void sheet_viewport(const css_sheet *sheet, double *w, double *h)`
- `interpret_decls` (function) `src/css.c:1025` `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                      ...` -- Splits a ';'-separated declaration block into dst (up to cap).
- `sheet_pools_reserve` (function) `src/css.c:1083` `static void sheet_pools_reserve(css_sheet *sh)`
- `push_sel` (function) `src/css.c:1089` `static int push_sel(css_sheet *sh, css_sel *sel)` -- while (nc - n < CSS_POOL_HEADROOM && nc < hard_cap) nc *= 2; if (nc > hard_cap) nc = hard_cap; char...
- `push_selectors` (function) `src/css.c:1112` `static void push_selectors(css_sheet *sh, const char *s, size_t ss, size_t se)` -- Appends every supported selector of the list s[ss,se), however long: a reset names some seventy * types and the last...
- `add_rule` (function) `src/css.c:1135` `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     siz...` -- if (!csel_parse(alts[k].text, 0, strlen(alts[k].text), &sel)) continue; sel.spec = alts[k].spec; if (!push_sel(sh...
- `add_rule_block` (function) `src/css.c:1145` `static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log)` -- static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log); /* Adds a rule...
- `skip_at_rule` (function) `src/css.c:1231` `static size_t skip_at_rule(const char *s, size_t i, size_t n)` -- Skips an @-rule starting at s[i] ('@'): to the terminating ';' or past a * brace-balanced block.
- `block_end` (function) `src/css.c:1247` `static size_t block_end(const char *s, size_t open, size_t n)` -- Index just past the '}' that closes the block whose '{' is at s[open]. n if * unbalanced.
- `at_is_media` (function) `src/css.c:1269` `static int at_is_media(const char *s, size_t i, size_t n)` -- A media query list s[a,b), evaluated by the Media Queries 4 module against the render width (the only real datum...
- `at_keyword` (function) `src/css.c:1280` `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)` -- True when s[i] ('@') begins the at-keyword kw (lowercase, without '@') followed * by a delimiter.
- `supports_decl_ok` (function) `src/css.c:1310` `static int supports_decl_ok(void *ctx, const char *prop, const char *val)`
- `csel_substr` (function) `src/css.c:1320` `return known && csel_substr(val, "var(", 1);`
- `supports_selector_ok` (function) `src/css.c:1323` `static int supports_selector_ok(void *ctx, const char *sel)`
- `supports_matches` (function) `src/css.c:1332` `static int supports_matches(const char *s, size_t a, size_t b)`
- `cq_register` (function) `src/css.c:1385` `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)` -- Records an @container prelude under the condition the parser is inside and returns * its 1-based id, or 0 when it...
- `cq_holds` (function) `src/css.c:1407` `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)` -- Every @container condition from id outward holds for an element whose ancestor containers are `scope`.
- `layer_register` (function) `src/css.c:1421` `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,
                     ...` -- Registers the layer name s[a,b) (trimmed; empty = anonymous) nested under the sheet's current layer, and returns its...
- `collect_custom_props_scoped` (function) `src/css.c:1460` `void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                       ...` -- Structure-aware custom-property collection (see the block comment above cvr_collect_decls): walks s[start,end) with...
- `parse_block` (function) `src/css.c:1542` `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        ...` -- Parses rules in s[start,end).

## src/css_atrule.c
Depends on: `include/css.h`, `include/css_atrule.h`, `include/css_select.h`
- `skip_ws` (function) `src/css_atrule.c:18` `static size_t skip_ws(const char *s, size_t i, size_t b)`
- `keyword_at` (function) `src/css_atrule.c:24` `static int keyword_at(const char *s, size_t i, size_t b, const char *kw)` -- Scratch size for one declaration or selector handed to the caller.
- `close_paren` (function) `src/css_atrule.c:34` `static size_t close_paren(const char *s, size_t open, size_t b)` -- Index of the ')' matching the '(' at s[open], or b when unbalanced.
- `copy_trimmed` (function) `src/css_atrule.c:55` `static int copy_trimmed(const char *s, size_t a, size_t b, char *dst, size_t cap, int lower)` -- Copies s[a,b) trimmed into dst (cap bytes, NUL-terminated); 0 if it does not fit * or is empty. lower != 0...
- `eval_declaration` (function) `src/css_atrule.c:69` `static int eval_declaration(const char *s, size_t a, size_t b, const car_ops *ops, int *ok)` -- True when s[a,b) (inside a pair of parens) is a declaration `prop: value` * rather than a nested condition.
- `eval_in_parens` (function) `src/css_atrule.c:86` `static int eval_in_parens(const char *s, size_t *i, size_t b, const car_ops *ops,
               ...` -- while (i < b && (csel_ident_ch(s[i]) || s[i] == '-')) ++i; if (i == n0) { *ok = 0; return 0; } size_t n1 = i; i =...
- `eval_condition` (function) `src/css_atrule.c:115` `static int eval_condition(const char *s, size_t a, size_t b, const car_ops *ops,
                ...`
- `car_supports` (function) `src/css_atrule.c:142` `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)`
- `car_layer_rank` (function) `src/css_atrule.c:149` `int car_layer_rank(car_layers *L, const char *name, size_t len)`
- `css_defang_origin` (function) `src/css_atrule.c:172` `size_t css_defang_origin(char *s, size_t n)`
- `car_effective_spec` (function) `src/css_atrule.c:183` `int car_effective_spec(int spec, int layer, int important)`


Next: [API_p14.md](API_p14.md)
