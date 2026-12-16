# API (page 9 of 19)
Previous: [API_p8.md](API_p8.md)

## src/box_hit.c
Depends on: `include/box_hit.h`
- `contains` (function) `src/box_hit.c:8` `static int contains(const bh_rect *b, double px, double py)`
- `inside` (function) `src/box_hit.c:16` `static int inside(int box, int anc, const int *parent, size_t nparent)` -- box_hit -- the element under the pointer when no text is (spec/box_hit.md).
- `smallest` (function) `src/box_hit.c:25` `static const bh_rect *smallest(const bh_rect *r, size_t n, double px, double py,
                ...` -- return 0; return px >= b->x && py >= b->y && px < b->x + b->w && py < b->y + b->h; } /* 1 when `box` is strictly...
- `bh_pick_tree` (function) `src/box_hit.c:40` `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,
                      ...`
- `bh_pick` (function) `src/box_hit.c:52` `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)`

## src/box_style.c
Depends on: `include/box_style.h`
- `is_ws` (function) `src/box_style.c:31` `static int is_ws(char c)`
- `copy_lower_trim` (function) `src/box_style.c:37` `static int copy_lower_trim(const char *in, char *out, size_t out_size)` -- Copies in into out, trimming ASCII whitespace and lowercasing.
- `name_cmp` (function) `src/box_style.c:50` `static int name_cmp(const void *key, const void *elem)` -- Both row structs start with `const char *name`, so a pointer to a row is also a * pointer to its name field: one...
- `bx_default_for_tag` (function) `src/box_style.c:163` `bx_box bx_default_for_tag(const char *tag)`
- `bx_table_role_of` (function) `src/box_style.c:171` `bx_table_role bx_table_role_of(const char *tag, css_display display)`
- `bx_ua_of_tag` (function) `src/box_style.c:210` `bx_ua_tag bx_ua_of_tag(const char *tag)`
- `bx_default_for_ua` (function) `src/box_style.c:219` `bx_box bx_default_for_ua(bx_ua_tag id)`
- `bx_block_ua_box` (function) `src/box_style.c:225` `bx_box bx_block_ua_box(int heading_level, int in_list, bx_ua_tag ua)`
- `bx_parse_display` (function) `src/box_style.c:261` `bx_status bx_parse_display(const char *token, bx_display *out)`
- `bx_inset_used` (function) `src/box_style.c:273` `static double bx_inset_used(double v)` -- A negative inset is a negative margin and real (CSS 2.1 10.3.3: the gutters of every grid row); * only what is not a...
- `bx_place` (function) `src/box_style.c:277` `bx_hplace bx_place(double inset_l, double inset_r, double width_cap, int center,
                ...`
- `bx_width_cap` (function) `src/box_style.c:294` `double bx_width_cap(int w_px, int w_pct, double avail_w)`
- `take` (function) `src/box_style.c:301` `* caller has to take (Sizing 3 section 5.1), so to a resolver that only sums a * px and a percentage half they read...`
- `bx_width_cap2` (function) `src/box_style.c:319` `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w)`
- `bx_replaced_box` (function) `src/box_style.c:327` `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den,
                    doub...`
- `bx_border_box_h` (function) `src/box_style.c:341` `double bx_border_box_h(double declared_h, int border_box,
                       double pad_t, do...`
- `bx_pct_block_size` (function) `src/box_style.c:352` `double bx_pct_block_size(int px_val, int pct_pm, double cb_h)`
- `bx_definite_content_h` (function) `src/box_style.c:358` `double bx_definite_content_h(double h, double min_h, double max_h,
                             i...`
- `bx_content_clipped` (function) `src/box_style.c:367` `int bx_content_clipped(int overflow_x, int overflow_y)`
- `rel_auto` (function) `src/box_style.c:373` `static int rel_auto(int px, int pct, double basis)`
- `bx_rel_shift` (function) `src/box_style.c:378` `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis)`
- `bx_lp_px` (function) `src/box_style.c:384` `double bx_lp_px(int px_val, int pct_pm, double basis)`
- `bx_content_cap` (function) `src/box_style.c:395` `double bx_content_cap(double width_cap, int border_box,
                      double pad_l, doubl...`
- `bx_flex_min_clamp` (function) `src/box_style.c:406` `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box,
                      ...`
- `bx_border_span` (function) `src/box_style.c:413` `double bx_border_span(double width_cap, int border_box,
                      double pad_l, doubl...`
- `bg_size_component` (function) `src/box_style.c:425` `static double bg_size_component(int px_val, int pct_pm, double area)` -- One background-size component in px, or -1 when it is `auto` (Backgrounds 3 section 3.9).
- `bx_background_layer` (function) `src/box_style.c:432` `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h,
                    ...`
- `bx_display_name` (function) `src/box_style.c:471` `const char *bx_display_name(bx_display d)`
- `bx_flex_max_clamp` (function) `src/box_style.c:484` `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box,
                     ...`
- `bx_place_ex` (function) `src/box_style.c:491` `bx_hplace bx_place_ex(double inset_l, double inset_r, double width_cap, int center,
             ...`
- `bx_line_height_px` (function) `src/box_style.c:501` `double bx_line_height_px(int line_scale, double font_px)`

## src/box_tree.c
Depends on: `include/box_style.h`, `include/box_tree.h`, `include/compositor.h`, `include/css.h`
- `layout_block` (function) `src/box_tree.c:40` `static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,
                   ...` -- Block container: stack non-none children vertically, collapsing each child's top * margin with the previous child's...
- `height` (function) `src/box_tree.c:77` `* exactly that height (Flexbox 9.4 step 15).
 *
 * wrap_reverse (node->wrap_reverse): when node->...`
- `hypothetical_main` (function) `src/box_tree.c:98` `static double hypothetical_main(const bt_node *n)` -- static fx_status apply_auto_margins(bt_node *const *kids, size_t ln, double cw, double gap, fx_result *res) {...
- `layout_flex` (function) `src/box_tree.c:102` `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,
                    ...`
- `layout_grid` (function) `src/box_tree.c:286` `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,
                    ...`
- `sized` (function) `src/box_tree.c:356` `* the tracks are sized (CSS Grid 1 11.5, items spanning several tracks come * last);`
- `layout_node` (function) `src/box_tree.c:426` `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)`
- `bt_layout` (function) `src/box_tree.c:471` `bt_status bt_layout(bt_node *root, double avail_w)`
- `tree_order` (function) `src/box_tree.c:513` `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)` -- The box tree's depth-first order: order[i] is the rank of box i, children in index order, roots (parent_id == -1)...
- `find_positioned_ancestor` (function) `src/box_tree.c:543` `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,
                       ...` -- Walk the parent_id chain from `start` to find the nearest ancestor with position != STATIC.
- `resolve_inset` (function) `src/box_tree.c:563` `static double resolve_inset(int v, int pct_pm, double basis)` -- Resolves an inset <length-percentage>: PV_LEN_UNSET or BT_LEN_AUTO with no percentage half → 0 (anchor at the...
- `inset_unset` (function) `src/box_tree.c:572` `static int inset_unset(int v, int pct_pm)` -- Stage 2b: an inset axis the author left undeclared (UNSET) or `auto`.
- `bt_containing_block` (function) `src/box_tree.c:576` `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,
                        ...`
- `block` (function) `src/box_tree.c:587` `* true block (same flow neighbourhood), strictly better than zeros. NULL
     * placed keeps lega...`
- `bt_resolve_positioning` (function) `src/box_tree.c:606` `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,
                          ...`
- `box_has_transform` (function) `src/box_tree.c:635` `static int box_has_transform(const pv_box_def *b)` -- their own (layer, z, tree order) inside it.
- `sc_forms` (function) `src/box_tree.c:642` `static int sc_forms(const pv_box_def *b)`
- `sc_chain_compare` (function) `src/box_tree.c:652` `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)`
- `nest_in_contexts` (function) `src/box_tree.c:661` `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,
    ...`
- `bt_position_of` (function) `src/box_tree.c:731` `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,
                   const doubl...` -- Where box i goes once it is out of (or offset in) the flow: its border-box origin.
- `bt_resolve_positioning_ex` (function) `src/box_tree.c:798` `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,
                       ...`
- `oof_walk` (function) `src/box_tree.c:880` `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)` -- Shared walk for the Stage 2d classifiers: nearest==1 stops at the first * ABSOLUTE/FIXED box, nearest==0 remembers...
- `bt_oof_anchor` (function) `src/box_tree.c:897` `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)`
- `bt_oof_root` (function) `src/box_tree.c:901` `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)`
- `box_captures_fixed` (function) `src/box_tree.c:907` `static int box_captures_fixed(const pv_box_def *b)` -- A transform, a translate percentage or any filter makes a box the containing block of * its fixed descendants.
- `bt_fixed_pinned` (function) `src/box_tree.c:915` `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)`
- `bt_box_hidden` (function) `src/box_tree.c:932` `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)`
- `bt_in_subtree` (function) `src/box_tree.c:945` `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)`
- `bt_oof_avail` (function) `src/box_tree.c:956` `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)`
- `bt_defer_roots` (function) `src/box_tree.c:964` `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,
                      const bt_positi...`

## src/browser.c
Depends on: `include/about_page.h`, `include/browser.h`, `include/util.h`
- `free_page` (function) `src/browser.c:17` `static void free_page(browser_state *bs)`
- `clear_status` (function) `src/browser.c:27` `static void clear_status(browser_state *bs)` -- #include <stdlib.h> #include <math.h> #include <string.h> static void free_page(browser_state *bs) { if (bs == NULL)...
- `free_history` (function) `src/browser.c:32` `static void free_history(browser_state *bs)`
- `free_stash` (function) `src/browser.c:48` `static void free_stash(browser_state *bs)`
- `free_pending` (function) `src/browser.c:60` `static void free_pending(browser_state *bs)` -- enum { PENDING_NONE = 0, PENDING_NEW = 1, PENDING_MOVE = 2 }; static void free_stash(browser_state *bs) { for...
- `begin_pending` (function) `src/browser.c:73` `static void begin_pending(browser_state *bs, int kind)` -- Opens a pending navigation of kind: the committed position and page are saved * (the page moves, it is not copied)...
- `free_exceptions` (function) `src/browser.c:84` `static void free_exceptions(browser_state *bs)`
- `is_https_url` (function) `src/browser.c:93` `static int is_https_url(const char *s)`
- `is_local_path` (function) `src/browser.c:97` `static int is_local_path(const char *s)`
- `url_is_allowed` (function) `src/browser.c:102` `static int url_is_allowed(const char *url)`
- `xstrdup` (function) `src/browser.c:116` `static char *xstrdup(const char *s)`
- `cp1252_to_ucs` (function) `src/browser.c:130` `static unsigned int cp1252_to_ucs(unsigned char c)` -- Unicode scalar for a Windows-1252 byte (only meaningful for c >= 0x80).
- `utf8_encode` (function) `src/browser.c:144` `static size_t utf8_encode(unsigned int cp, char *out)` -- Encodes a BMP scalar (<= 0xFFFF) as UTF-8 into out (up to 3 bytes); returns the * byte count written.
- `browser_init` (function) `src/browser.c:198` `browser_status browser_init(browser_state *bs)`
- `browser_free` (function) `src/browser.c:209` `void browser_free(browser_state *bs)`
- `browser_set_url_bar` (function) `src/browser.c:221` `browser_status browser_set_url_bar(browser_state *bs, const char *url)`
- `browser_commit_url_bar` (function) `src/browser.c:233` `browser_status browser_commit_url_bar(browser_state *bs)`
- `browser_navigate` (function) `src/browser.c:289` `browser_status browser_navigate(browser_state *bs, const char *url)`
- `browser_push_state` (function) `src/browser.c:321` `browser_status browser_push_state(browser_state *bs, const char *url)`
- `browser_replace_state` (function) `src/browser.c:329` `browser_status browser_replace_state(browser_state *bs, const char *url)`
- `browser_set_entry_scroll` (function) `src/browser.c:342` `void browser_set_entry_scroll(browser_state *bs, double scroll)`
- `browser_entry_scroll` (function) `src/browser.c:347` `double browser_entry_scroll(const browser_state *bs)`
- `browser_entry_doc` (function) `src/browser.c:352` `int browser_entry_doc(const browser_state *bs, size_t pos)`
- `browser_doc_index` (function) `src/browser.c:357` `int browser_doc_index(const browser_state *bs)`
- `browser_back` (function) `src/browser.c:365` `browser_status browser_back(browser_state *bs)`
- `browser_forward` (function) `src/browser.c:378` `browser_status browser_forward(browser_state *bs)`
- `browser_can_back` (function) `src/browser.c:391` `int browser_can_back(const browser_state *bs)`
- `browser_can_forward` (function) `src/browser.c:395` `int browser_can_forward(const browser_state *bs)`
- `browser_current_url` (function) `src/browser.c:399` `const char *browser_current_url(const browser_state *bs)`
- `browser_url_bar_selection` (function) `src/browser.c:404` `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)`
- `browser_url_bar_delete_selection` (function) `src/browser.c:415` `int browser_url_bar_delete_selection(browser_state *bs)`
- `browser_url_bar_insert` (function) `src/browser.c:425` `browser_status browser_url_bar_insert(browser_state *bs, char c)`
- `browser_url_bar_backspace` (function) `src/browser.c:440` `browser_status browser_url_bar_backspace(browser_state *bs)`
- `browser_url_bar_delete` (function) `src/browser.c:454` `browser_status browser_url_bar_delete(browser_state *bs)`
- `browser_url_bar_move_cursor` (function) `src/browser.c:465` `browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)`
- `browser_url_bar_extend_cursor` (function) `src/browser.c:475` `browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)`
- `browser_url_bar_set_cursor` (function) `src/browser.c:484` `browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)`
- `browser_url_bar_select_all` (function) `src/browser.c:492` `browser_status browser_url_bar_select_all(browser_state *bs)`
- `browser_url_bar_clear` (function) `src/browser.c:499` `browser_status browser_url_bar_clear(browser_state *bs)`
- `browser_set_page` (function) `src/browser.c:508` `browser_status browser_set_page(browser_state *bs, const char *title,
                           ...`
- `browser_set_status` (function) `src/browser.c:530` `browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)`
- `browser_status_text` (function) `src/browser.c:544` `const char *browser_status_text(const browser_state *bs, uint64_t now_ms)`
- `host_equal` (function) `src/browser.c:552` `static int host_equal(const char *a, const char *b)`
- `browser_is_exception` (function) `src/browser.c:563` `int browser_is_exception(const browser_state *bs, const char *host)`
- `browser_add_exception` (function) `src/browser.c:571` `browser_status browser_add_exception(browser_state *bs, const char *host)`
- `browser_closed_push` (function) `src/browser.c:589` `browser_status browser_closed_push(browser_closed *c, const char *url)`
- `browser_closed_pop` (function) `src/browser.c:604` `int browser_closed_pop(browser_closed *c, char *out, size_t cap)`
- `browser_commit_pending` (function) `src/browser.c:616` `void browser_commit_pending(browser_state *bs)`
- `browser_abort_pending` (function) `src/browser.c:621` `int browser_abort_pending(browser_state *bs)`
- `browser_has_pending` (function) `src/browser.c:651` `int browser_has_pending(const browser_state *bs)`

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
- `chl_compute` (function) `src/chrome_layout.c:30` `chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)`
- `chl_tab_rect` (function) `src/chrome_layout.c:115` `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)`
- `chl_tab_close_rect` (function) `src/chrome_layout.c:125` `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)`
- `chl_hit` (function) `src/chrome_layout.c:135` `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)`
- `chl_tab_drop_index` (function) `src/chrome_layout.c:169` `int chl_tab_drop_index(const chl_layout *l, double x)`
- `chl_move_index` (function) `src/chrome_layout.c:179` `int chl_move_index(int i, int from, int to)`
- `chl_tab_for_digit` (function) `src/chrome_layout.c:186` `int chl_tab_for_digit(int digit, int tab_count)`
- `lower` (function) `src/chrome_layout.c:194` `static int lower(int c)`
- `has_prefix_ci` (function) `src/chrome_layout.c:197` `static int has_prefix_ci(const char *s, const char *prefix)` -- return i; } int chl_tab_for_digit(int digit, int tab_count) { if (tab_count < 1 || digit < 1 || digit > 9) return...
- `host_ends_with` (function) `src/chrome_layout.c:204` `static int host_ends_with(const char *h, size_t n, const char *suffix)` -- } /* --- identity badge --- static int lower(int c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; } /* 1 if...
- `url_host` (function) `src/chrome_layout.c:214` `static size_t url_host(const char *rest, const char **out)` -- Host of an authority-bearing URL after "scheme://": userinfo, port and one trailing * dot removed.
- `chl_identity_of` (function) `src/chrome_layout.c:232` `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,
               ...`
- `chl_identity_label` (function) `src/chrome_layout.c:256` `const char *chl_identity_label(chl_identity id)`
- `chl_findbar_compute` (function) `src/chrome_layout.c:273` `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)` -- Find bar: the field at the left, prev/next right after it, the match count, and the * close button at the right edge.
- `chl_findbar_hit` (function) `src/chrome_layout.c:309` `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)`
- `chl_tab_fallback_title` (function) `src/chrome_layout.c:321` `void chl_tab_fallback_title(const char *url, char *out, size_t cap)`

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
- `interp_content_visibility` (function) `src/css.c:651` `int interp_content_visibility(const char *v)` -- while (*p == ' ' || *p == '\t') ++p; if (*p == '\0') break; char tok[CSS_TOK_MAX]; size_t k = 0; while (*p != '\0'...
- `interp_image_rendering` (function) `src/css.c:658` `int interp_image_rendering(const char *v)` -- else if (csel_ci_eq(tok, "layout")) mask |= CSS_CONTAIN_LAYOUT; else if (csel_ci_eq(tok, "style"))  mask |=...
- `interp_color_scheme` (function) `src/css.c:665` `int interp_color_scheme(const char *v)` -- int interp_content_visibility(const char *v) { if (csel_ci_eq(v, "visible")) return CSS_CV_VISIBLE; if...
- `interp_accent_color` (function) `src/css.c:683` `int interp_accent_color(const char *v)` -- const char *p = v; while (*p != '\0') { while (*p == ' ' || *p == '\t') ++p; if (*p == '\0') break; char...
- `interp_print_color_adjust` (function) `src/css.c:688` `int interp_print_color_adjust(const char *v)` -- size_t k = 0; while (*p != '\0' && *p != ' ' && *p != '\t' && k + 1 < sizeof tok) tok[k++] = *p++; tok[k] = '\0'; if...
- `interp_forced_color_adjust` (function) `src/css.c:694` `int interp_forced_color_adjust(const char *v)` -- return -1; } /* accent-color: auto -> CSS_LEN_AUTO; color -> 0xRRGGBB; -1 unknown. int interp_accent_color(const...
- `interp_mix_blend_mode` (function) `src/css.c:701` `int interp_mix_blend_mode(const char *v)` -- /* print-color-adjust: economy/exact. -1 unknown. int interp_print_color_adjust(const char *v) { if (csel_ci_eq(v...
- `interp_object_pos` (function) `src/css.c:724` `int interp_object_pos(const char *v)` -- object-position: <position> restricted to keywords and percentages (a length would need the free space at paint...
- `interp_object_fit` (function) `src/css.c:766` `int interp_object_fit(const char *v)`
- `interp_list_style_pos` (function) `src/css.c:775` `int interp_list_style_pos(const char *v)` -- y = swap ? pm[0] : pm[1]; } return CSS_OBJPOS_PACK(x, y); } int interp_object_fit(const char *v) { if (csel_ci_eq(v...
- `interp_font_kerning` (function) `src/css.c:781` `int interp_font_kerning(const char *v)` -- if (csel_ci_eq(v, "fill"))        return CSS_OFI_FILL; if (csel_ci_eq(v, "contain"))     return CSS_OFI_CONTAIN; if...
- `interp_text_rendering` (function) `src/css.c:788` `int interp_text_rendering(const char *v)` -- /* list-style-position: inside/outside. -1 unknown. int interp_list_style_pos(const char *v) { if (csel_ci_eq(v...
- `interp_font_stretch` (function) `src/css.c:796` `int interp_font_stretch(const char *v)` -- if (csel_ci_eq(v, "auto"))   return CSS_FK_AUTO; if (csel_ci_eq(v, "normal")) return CSS_FK_NORMAL; if...
- `interp_resize` (function) `src/css.c:809` `int interp_resize(const char *v)` -- /* font-stretch: normal/condensed/expanded/etc. -1 unknown. int interp_font_stretch(const char *v) { if...
- `interp_scroll_behavior` (function) `src/css.c:817` `int interp_scroll_behavior(const char *v)` -- if (csel_ci_eq(v, "semi-expanded"))      return CSS_FS_SEMI_EXPANDED; if (csel_ci_eq(v, "extra-expanded"))...
- `interp_overscroll_behavior` (function) `src/css.c:839` `int interp_overscroll_behavior(const char *v)` -- all, so every one of them behaves exactly like the default -- the same answer as `auto`.
- `interp_backface_visibility` (function) `src/css.c:846` `int interp_backface_visibility(const char *v)` -- if (csel_ci_eq(v, "pan-x") || csel_ci_eq(v, "pan-y") || csel_ci_eq(v, "pan-left") || csel_ci_eq(v, "pan-right") ||...
- `interp_border_style` (function) `src/css.c:869` `int interp_border_style(const char *v)`
- `interpret_decls` (function) `src/css.c:1010` `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                      ...` -- Splits a ';'-separated declaration block into dst (up to cap).
- `sheet_pools_reserve` (function) `src/css.c:1068` `static void sheet_pools_reserve(css_sheet *sh)`
- `add_rule` (function) `src/css.c:1074` `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     siz...` -- while (nc - n < CSS_POOL_HEADROOM && nc < hard_cap) nc *= 2; if (nc > hard_cap) nc = hard_cap; char...
- `skip_at_rule` (function) `src/css.c:1200` `static size_t skip_at_rule(const char *s, size_t i, size_t n)` -- Skips an @-rule starting at s[i] ('@'): to the terminating ';' or past a * brace-balanced block.
- `block_end` (function) `src/css.c:1216` `static size_t block_end(const char *s, size_t open, size_t n)` -- Index just past the '}' that closes the block whose '{' is at s[open]. n if * unbalanced.
- `at_is_media` (function) `src/css.c:1238` `static int at_is_media(const char *s, size_t i, size_t n)` -- A media query list s[a,b), evaluated by the Media Queries 4 module against the render width (the only real datum...
- `at_keyword` (function) `src/css.c:1249` `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)` -- True when s[i] ('@') begins the at-keyword kw (lowercase, without '@') followed * by a delimiter.
- `csel_substr` (function) `src/css.c:1271` `return known && csel_substr(val, "var(", 1);`
- `supports_selector_ok` (function) `src/css.c:1274` `static int supports_selector_ok(void *ctx, const char *sel)`
- `supports_matches` (function) `src/css.c:1283` `static int supports_matches(const char *s, size_t a, size_t b)`
- `cq_register` (function) `src/css.c:1336` `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)` -- Records an @container prelude under the condition the parser is inside and returns * its 1-based id, or 0 when it...
- `cq_holds` (function) `src/css.c:1358` `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)` -- Every @container condition from id outward holds for an element whose ancestor containers are `scope`.
- `layer_register` (function) `src/css.c:1372` `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,
                     ...` -- Registers the layer name s[a,b) (trimmed; empty = anonymous) nested under the sheet's current layer, and returns its...
- `collect_custom_props_scoped` (function) `src/css.c:1411` `void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                       ...` -- Structure-aware custom-property collection (see the block comment above cvr_collect_decls): walks s[start,end) with...
- `parse_block` (function) `src/css.c:1493` `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        ...` -- Parses rules in s[start,end).
- `download` (function) `src/css.c:1670` `* the download (spec/webfont.md b3b). An empty src_url
                     * simply never resolv...`

## src/css_atrule.c
Depends on: `include/css_atrule.h`, `include/css_select.h`
- `skip_ws` (function) `src/css_atrule.c:17` `static size_t skip_ws(const char *s, size_t i, size_t b)`
- `keyword_at` (function) `src/css_atrule.c:23` `static int keyword_at(const char *s, size_t i, size_t b, const char *kw)` -- Scratch size for one declaration or selector handed to the caller.
- `close_paren` (function) `src/css_atrule.c:33` `static size_t close_paren(const char *s, size_t open, size_t b)` -- Index of the ')' matching the '(' at s[open], or b when unbalanced.
- `copy_trimmed` (function) `src/css_atrule.c:54` `static int copy_trimmed(const char *s, size_t a, size_t b, char *dst, size_t cap, int lower)` -- Copies s[a,b) trimmed into dst (cap bytes, NUL-terminated); 0 if it does not fit * or is empty. lower != 0...
- `eval_declaration` (function) `src/css_atrule.c:68` `static int eval_declaration(const char *s, size_t a, size_t b, const car_ops *ops, int *ok)` -- True when s[a,b) (inside a pair of parens) is a declaration `prop: value` * rather than a nested condition.
- `eval_in_parens` (function) `src/css_atrule.c:85` `static int eval_in_parens(const char *s, size_t *i, size_t b, const car_ops *ops,
               ...` -- while (i < b && (csel_ident_ch(s[i]) || s[i] == '-')) ++i; if (i == n0) { *ok = 0; return 0; } size_t n1 = i; i =...
- `eval_condition` (function) `src/css_atrule.c:114` `static int eval_condition(const char *s, size_t a, size_t b, const car_ops *ops,
                ...`
- `car_supports` (function) `src/css_atrule.c:141` `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)`
- `car_layer_rank` (function) `src/css_atrule.c:148` `int car_layer_rank(car_layers *L, const char *name, size_t len)`
- `car_effective_spec` (function) `src/css_atrule.c:171` `int car_effective_spec(int spec, int layer, int important)`

## src/css_box.c
Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`
- `cb_parse_num` (function) `src/css_box.c:13` `static int cb_parse_num(const char *s, double *out, const char **endp)`
- `cb_wide_keyword` (function) `src/css_box.c:18` `static int cb_wide_keyword(const char *v)`
- `cb_copy_trim` (function) `src/css_box.c:25` `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
- `cb_length_px` (function) `src/css_box.c:49` `int cb_length_px(const char *v, double *px)` -- Resolves a NUL-terminated <length> token to px through the canonical resolver.
- `cb_interp_align` (function) `src/css_box.c:54` `int cb_interp_align(const char *v)`
- `RELATIVE` (function) `src/css_box.c:63` `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...`
- `cb_interp_fontsize_ex` (function) `src/css_box.c:72` `int cb_interp_fontsize_ex(const char *v, int *abs_out)`
- `cb_interp_lineheight` (function) `src/css_box.c:145` `int cb_interp_lineheight(const char *v)` -- line-height as a percent of the natural line box.
- `cb_interp_weight` (function) `src/css_box.c:194` `int cb_interp_weight(const char *v)`
- `cb_interp_style` (function) `src/css_box.c:203` `int cb_interp_style(const char *v)`
- `cb_interp_textdeco` (function) `src/css_box.c:213` `int cb_interp_textdeco(const char *v)` -- text-decoration / text-decoration-line: OR of the line keywords underline / overline / line-through found in the...
- `cb_interp_display` (function) `src/css_box.c:233` `int cb_interp_display(const char *v)`
- `cb_interp_gap` (function) `src/css_box.c:315` `int cb_interp_gap(const char *v)` -- One gap length.
- `cb_interp_justify` (function) `src/css_box.c:322` `int cb_interp_justify(const char *v)`
- `repeat` (function) `src/css_box.c:343` `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill|...) /...`
- `cb_starts_with_ci` (function) `src/css_box.c:354` `static int cb_starts_with_ci(const char *s, const char *pre)`
- `count_tracks` (function) `src/css_box.c:360` `static int count_tracks(const char *s, size_t n)`
- `track_size_of` (function) `src/css_box.c:394` `static int track_size_of(const char *tok)` -- Size of ONE track token: `<N>fr` -> -(N*100); a px/em/rem length -> px (> 0); minmax(a,b) -> the size of its max...
- `count_one_repeat` (function) `src/css_box.c:424` `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,
                      ...`
- `walk_tracks` (function) `src/css_box.c:471` `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)`
- `track_min_of` (function) `src/css_box.c:541` `static int track_min_of(const char *tok)` -- Minimum width of ONE track token for repeat(auto-fill): minmax(a,b) takes a's length; a plain track takes itself....
- `expand_auto_fill` (function) `src/css_box.c:579` `static int expand_auto_fill(const char *val, css_decl *dst, int cap)` -- repeat(auto-fill|auto-fit, <single-track pattern>) tried as a whole value: returns 1 and emits grid_cols = -min_px...
- `cb_expand_grid_template_cols` (function) `src/css_box.c:657` `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)` -- grid-template-columns: track count PLUS the first CSS_GRID_TRACKS_MAX track sizes, emitted in lock-step (P_GRIDCOLS...
- `cb_expand_grid_template_rows` (function) `src/css_box.c:683` `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)`
- `accepts` (function) `src/css_box.c:743` `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...`
- `calc_skip_ws` (function) `src/css_box.c:776` `static void calc_skip_ws(calc_parser *p)`
- `calc_match_fn` (function) `src/css_box.c:783` `static int calc_match_fn(calc_parser *p, const char *name)` -- bare0: the token was a unitless 0.
- `calc_piecewise` (function) `src/css_box.c:810` `static double calc_piecewise(const calc_val *args, int nargs, int want_pct)` -- Shared by BOTH symbolic components: the percentage is piecewise for exactly the same reason the em derivative is...
- `calc_mathfn` (function) `src/css_box.c:825` `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)` -- min()/max()/clamp() (2026-07-10): comma-separated full expressions, every argument the same shape (all lengths or...
- `min` (function) `src/css_box.c:844` `* without the basis: min(50%, 600px) would compare a px half of 0 against 600 * and pick 0, i.e. collapse the...`
- `calc_term` (function) `src/css_box.c:948` `static int calc_term(calc_parser *p, calc_val *out, int depth)` -- out->pct = num; out->is_length = 1;   /* a <percentage> is dimensional, like a length ++p->i; return 1; } out->px =...
- `calc_expr` (function) `src/css_box.c:975` `static int calc_expr(calc_parser *p, calc_val *out, int depth)`
- `calc_eval_full` (function) `src/css_box.c:997` `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,
           ...` -- Evaluates the inside of a calc(...) (v[0,vlen), the "calc(" prefix and matching ")" already stripped by the caller).
- `calc_eval_em` (function) `src/css_box.c:1011` `static int calc_eval_em(const char *v, size_t vlen, double *out_em)` -- static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em, double *out_pct) { calc_parser...
- `calc_unwrap` (function) `src/css_box.c:1019` `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)` -- True if s (already trimmed) is a "calc(...)" call spanning the whole string (case-insensitive keyword, balanced...
- `cb_math_length_px` (function) `src/css_box.c:1070` `int cb_math_length_px(const char *v, double *px)`
- `cb_interp_len` (function) `src/css_box.c:1079` `int cb_interp_len(const char *v, int allow_auto, int *out)`
- `pct_slot_of` (function) `src/css_box.c:1108` `static int pct_slot_of(int slot)` -- The css_pct_slot mirroring a px length slot, or -1 when the property does not accept the <length-percentage> type.
- `cb_value_em_milli` (function) `src/css_box.c:1158` `int cb_value_em_milli(const char *v)` -- The font-relative derivative of `v`, in thousandths of an em, saturating at CSS_EM_MILLI_MAX.
- `cb_clip_inset` (function) `src/css_box.c:1178` `int cb_clip_inset(const char *val, int px[4], int pm[4])`
- `cb_interp_lp` (function) `src/css_box.c:1212` `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, ...`
- `term` (function) `src/css_box.c:1219` `* the same expression and failed closed on the percentage term (its property * may not accept one);`
- `interp_len` (function) `src/css_box.c:1388` `* this file that might hand a token to interp_len (transitively: margin/padding/
 * inset, flex-b...`
- `cb_expand_box2` (function) `src/css_box.c:1459` `int cb_expand_box2(const char *val, int slot_start, int slot_end,
                       int allo...` -- Expands a two-slot logical shorthand (margin-inline / padding-block / inset-inline: one value sets both sides, two...


Next: [API_p10.md](API_p10.md)
