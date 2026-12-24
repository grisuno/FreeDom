# Symbols (page 14 of 36)
Previous: [SYMBOLS_p13.md](SYMBOLS_p13.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `AM_N` | macro | `src/app_menu.c:33` | `#define AM_N` |
| `am_compute` | function | `src/app_menu.c:56` | `void am_compute(double right, double top, double max_h, am_layout *out)` |
| `am_count` | function | `src/app_menu.c:36` | `int am_count(void)` |
| `am_hit` | function | `src/app_menu.c:111` | `int am_hit(const am_layout *l, double x, double y, am_part *part)` |
| `am_item_at` | function | `src/app_menu.c:38` | `const am_item *am_item_at(int row)` |
| `am_row_of` | function | `src/app_menu.c:42` | `int am_row_of(am_action a)` |
| `am_step` | function | `src/app_menu.c:132` | `int am_step(int row, int dir)` |
| `finite_or_zero` | function | `src/app_menu.c:48` | `static double finite_or_zero(double v)` |
| `inside` | function | `src/app_menu.c:107` | `static int inside(am_rect r, double x, double y)` |
| `natural_h` | function | `src/app_menu.c:50` | `static double natural_h(am_action a)` |
| `AUS_PLAYERS` | macro | `src/audio_sink.c:15` | `#define AUS_PLAYERS` |
| `AUS_RETRY_MS` | macro | `src/audio_sink.c:16` | `#define AUS_RETRY_MS` |
| `_GNU_SOURCE` | macro | `src/audio_sink.c:4` | `#define _GNU_SOURCE` |
| `aus_init` | function | `src/audio_sink.c:18` | `void aus_init(aus_sink *s, int pipe_bytes)` |
| `aus_play` | function | `src/audio_sink.c:82` | `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms)` |
| `aus_stop` | function | `src/audio_sink.c:25` | `void aus_stop(aus_sink *s)` |
| `exec_player` | function | `src/audio_sink.c:41` | `static void exec_player(int idx, int rate, int ch)` |
| `spawn` | function | `src/audio_sink.c:55` | `static void spawn(aus_sink *s, int rate, int ch, uint64_t now_ms)` |
| `bf_collapse` | function | `src/block_flow.c:30` | `double bf_collapse(double a, double b)` |
| `bf_collapse_n` | function | `src/block_flow.c:15` | `double bf_collapse_n(const double *m, size_t n)` |
| `bf_margins_adjoin` | function | `src/block_flow.c:35` | `int bf_margins_adjoin(double border_px, double padding_px)` |
| `finite_or_zero` | function | `src/block_flow.c:11` | `static double finite_or_zero(double v)` |
| `bbc_blur` | function | `src/blur_cache.c:96` | `int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma)` |
| `bbc_bytes` | function | `src/blur_cache.c:121` | `size_t bbc_bytes(const bbc_cache *c)` |
| `bbc_cache` | struct | `src/blur_cache.c:18` | `` |
| `bbc_entry` | struct | `src/blur_cache.c:10` | `` |
| `bbc_free` | function | `src/blur_cache.c:42` | `void bbc_free(bbc_cache *c)` |
| `bbc_hits` | function | `src/blur_cache.c:122` | `size_t bbc_hits(const bbc_cache *c)` |
| `bbc_new` | function | `src/blur_cache.c:24` | `bbc_cache *bbc_new(size_t byte_budget, size_t max_entries)` |
| `blur_argb` | function | `src/blur_cache.c:77` | `static int blur_argb(unsigned char *px, int w, int h, int stride, double sigma)` |
| `copy_rows` | function | `src/blur_cache.c:56` | `static void copy_rows(unsigned char *to, size_t to_stride, const unsigned char *from, size_t from...` |
| `drop` | function | `src/blur_cache.c:35` | `static void drop(bbc_cache *c, bbc_entry *e)` |
| `make_room` | function | `src/blur_cache.c:62` | `static bbc_entry *make_room(bbc_cache *c, size_t need)` |
| `same_pixels` | function | `src/blur_cache.c:49` | `static int same_pixels(const bbc_entry *e, const unsigned char *px, int stride)` |
| `bcl_resolve` | function | `src/border_collapse.c:36` | `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_...` |
| `bcl_winner` | function | `src/border_collapse.c:16` | `bcl_side bcl_winner(bcl_side a, bcl_side b)` |
| `share` | function | `src/border_collapse.c:25` | `static bcl_side share(bcl_side w, int first)` |
| `style_rank` | function | `src/border_collapse.c:8` | `static int style_rank(int style)` |
| `whole` | function | `src/border_collapse.c:32` | `static bcl_side whole(bcl_side w)` |
| `BB_BOX_MAX` | macro | `src/box_blur.c:31` | `#define BB_BOX_MAX` |
| `bb_blur_a8` | function | `src/box_blur.c:82` | `int bb_blur_a8(unsigned char *buf, int w, int h, int stride, double sigma)` |
| `bb_box_sizes` | function | `src/box_blur.c:8` | `int bb_box_sizes(double sigma, int sizes[3])` |
| `bb_ink_rect` | function | `src/box_blur.c:102` | `int bb_ink_rect(const unsigned char *argb, int w, int h, int stride, double sigma, int rect[4])` |
| `box_avg` | function | `src/box_blur.c:33` | `static unsigned char box_avg(long sum, int bw, uint64_t m)` |
| `box_cols` | function | `src/box_blur.c:56` | `static void box_cols(unsigned char *buf, int w, int h, int stride, int bw,                      u...` |
| `box_line` | function | `src/box_blur.c:39` | `static void box_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `box_recip` | function | `src/box_blur.c:32` | `static uint64_t box_recip(int bw)` |
| `variance` | function | `src/box_blur.c:11` | `* width w has variance (w^2 - 1) / 12): the ideal common width, rounded down * to an odd wl and up to wu = wl + 2...` |
| `bh_pick` | function | `src/box_hit.c:58` | `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)` |
| `bh_pick_rect` | function | `src/box_hit.c:40` | `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py,                    ...` |
| `bh_pick_tree` | function | `src/box_hit.c:52` | `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,                       ...` |
| `contains` | function | `src/box_hit.c:8` | `static int contains(const bh_rect *b, double px, double py)` |
| `inside` | function | `src/box_hit.c:16` | `static int inside(int box, int anc, const int *parent, size_t nparent)` |
| `smallest` | function | `src/box_hit.c:25` | `static const bh_rect *smallest(const bh_rect *r, size_t n, double px, double py,                 ...` |
| `BLOCK` | macro | `src/box_style.c:67` | `#define BLOCK` |
| `BX_DISPLAY_MAX` | macro | `src/box_style.c:25` | `#define BX_DISPLAY_MAX` |
| `BX_TAG_MAX` | macro | `src/box_style.c:24` | `#define BX_TAG_MAX` |
| `DISP_N` | macro | `src/box_style.c:262` | `#define DISP_N` |
| `EDG` | macro | `src/box_style.c:72` | `#define EDG(t, r, b, l)` |
| `IBLOCK` | macro | `src/box_style.c:69` | `#define IBLOCK` |
| `INLINE` | macro | `src/box_style.c:68` | `#define INLINE` |
| `LITEM` | macro | `src/box_style.c:70` | `#define LITEM` |
| `NONE` | macro | `src/box_style.c:71` | `#define NONE` |
| `TAG_N` | macro | `src/box_style.c:161` | `#define TAG_N` |
| `T_CAP` | macro | `src/box_style.c:80` | `#define T_CAP` |
| `T_CELL` | macro | `src/box_style.c:79` | `#define T_CELL` |
| `T_COL` | macro | `src/box_style.c:81` | `#define T_COL` |
| `T_GRP` | macro | `src/box_style.c:77` | `#define T_GRP` |
| `T_NO` | macro | `src/box_style.c:75` | `#define T_NO` |
| `T_ROW` | macro | `src/box_style.c:78` | `#define T_ROW` |
| `T_TBL` | macro | `src/box_style.c:76` | `#define T_TBL` |
| `ZERO` | macro | `src/box_style.c:73` | `#define ZERO` |
| `bg_size_component` | function | `src/box_style.c:428` | `static double bg_size_component(int px_val, int pct_pm, double area)` |
| `bx_background_layer` | function | `src/box_style.c:435` | `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h,                     ...` |
| `bx_block_ua_box` | function | `src/box_style.c:228` | `bx_box bx_block_ua_box(int heading_level, int in_list, bx_ua_tag ua)` |
| `bx_border_box_h` | function | `src/box_style.c:344` | `double bx_border_box_h(double declared_h, int border_box,                        double pad_t, do...` |
| `bx_border_span` | function | `src/box_style.c:416` | `double bx_border_span(double width_cap, int border_box,                       double pad_l, doubl...` |
| `bx_content_cap` | function | `src/box_style.c:398` | `double bx_content_cap(double width_cap, int border_box,                       double pad_l, doubl...` |
| `bx_content_clipped` | function | `src/box_style.c:370` | `int bx_content_clipped(int overflow_x, int overflow_y)` |
| `bx_default_for_tag` | function | `src/box_style.c:163` | `bx_box bx_default_for_tag(const char *tag)` |
| `bx_default_for_ua` | function | `src/box_style.c:222` | `bx_box bx_default_for_ua(bx_ua_tag id)` |
| `bx_definite_content_h` | function | `src/box_style.c:361` | `double bx_definite_content_h(double h, double min_h, double max_h,                              i...` |
| `bx_display_name` | function | `src/box_style.c:474` | `const char *bx_display_name(bx_display d)` |
| `bx_flex_max_clamp` | function | `src/box_style.c:487` | `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box,                      ...` |
| `bx_flex_min_clamp` | function | `src/box_style.c:409` | `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box,                       ...` |
| `bx_inset_used` | function | `src/box_style.c:276` | `static double bx_inset_used(double v)` |
| `bx_line_height_px` | function | `src/box_style.c:504` | `double bx_line_height_px(int line_scale, double font_px)` |
| `bx_lp_px` | function | `src/box_style.c:387` | `double bx_lp_px(int px_val, int pct_pm, double basis)` |
| `bx_parse_display` | function | `src/box_style.c:264` | `bx_status bx_parse_display(const char *token, bx_display *out)` |
| `bx_pct_block_size` | function | `src/box_style.c:355` | `double bx_pct_block_size(int px_val, int pct_pm, double cb_h)` |
| `bx_place` | function | `src/box_style.c:280` | `bx_hplace bx_place(double inset_l, double inset_r, double width_cap, int center,                 ...` |
| `bx_place_ex` | function | `src/box_style.c:494` | `bx_hplace bx_place_ex(double inset_l, double inset_r, double width_cap, int center,              ...` |
| `bx_rel_shift` | function | `src/box_style.c:381` | `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis)` |
| `bx_replaced_box` | function | `src/box_style.c:330` | `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den,                     doub...` |
| `bx_table_role_of` | function | `src/box_style.c:171` | `bx_table_role bx_table_role_of(const char *tag, css_display display)` |
| `bx_ua_of_tag` | function | `src/box_style.c:213` | `bx_ua_tag bx_ua_of_tag(const char *tag)` |
| `bx_width_cap` | function | `src/box_style.c:297` | `double bx_width_cap(int w_px, int w_pct, double avail_w)` |
| `bx_width_cap2` | function | `src/box_style.c:322` | `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w)` |
| `copy_lower_trim` | function | `src/box_style.c:37` | `static int copy_lower_trim(const char *in, char *out, size_t out_size)` |
| `disp_row` | struct | `src/box_style.c:244` | `` |
| `is_ws` | function | `src/box_style.c:31` | `static int is_ws(char c)` |
| `name_cmp` | function | `src/box_style.c:50` | `static int name_cmp(const void *key, const void *elem)` |
| `rel_auto` | function | `src/box_style.c:376` | `static int rel_auto(int px, int pct, double basis)` |
| `tag_row` | struct | `src/box_style.c:61` | `` |
| `take` | function | `src/box_style.c:304` | `* caller has to take (Sizing 3 section 5.1), so to a resolver that only sums a * px and a percentage half they read...` |
| `BT_LEN_AUTO` | macro | `src/box_tree.c:34` | `#define BT_LEN_AUTO` |
| `BT_SC_DEPTH` | macro | `src/box_tree.c:671` | `#define BT_SC_DEPTH` |
| `BT_WRAP_EPS` | macro | `src/box_tree.c:61` | `#define BT_WRAP_EPS` |
| `block` | function | `src/box_tree.c:626` | `* true block (same flow neighbourhood), strictly better than zeros. NULL      * placed keeps lega...` |
| `border_px` | function | `src/box_tree.c:613` | `static double border_px(int w)` |
| `box_captures_fixed` | function | `src/box_tree.c:959` | `static int box_captures_fixed(const pv_box_def *b)` |
| `box_has_transform` | function | `src/box_tree.c:679` | `static int box_has_transform(const pv_box_def *b)` |
| `bt_abs_auto_shift` | function | `src/box_tree.c:773` | `double bt_abs_auto_shift(double avail, double size, int horizontal)` |
| `bt_box_hidden` | function | `src/box_tree.c:984` | `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)` |
| `bt_containing_block` | function | `src/box_tree.c:615` | `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,                         ...` |
| `bt_defer_roots` | function | `src/box_tree.c:1057` | `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,                       const bt_positi...` |
| `bt_defer_z` | function | `src/box_tree.c:1026` | `int bt_defer_z(const pv_box_def *boxes, size_t nbox, const int *root_of, size_t root)` |
| `bt_fades` | function | `src/box_tree.c:1017` | `int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i)` |
| `bt_fixed_pinned` | function | `src/box_tree.c:967` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_in_subtree` | function | `src/box_tree.c:998` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)` |
| `bt_layout` | function | `src/box_tree.c:508` | `bt_status bt_layout(bt_node *root, double avail_w)` |
| `bt_oof_anchor` | function | `src/box_tree.c:949` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_oof_avail` | function | `src/box_tree.c:1009` | `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)` |
| `bt_oof_root` | function | `src/box_tree.c:953` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_position_of` | function | `src/box_tree.c:780` | `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,                    const doubl...` |
| `bt_resolve_positioning` | function | `src/box_tree.c:650` | `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,                           ...` |
| `bt_resolve_positioning_ex` | function | `src/box_tree.c:850` | `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,                        ...` |
| `find_positioned_ancestor` | function | `src/box_tree.c:580` | `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,                        ...` |
| `grid_item_shift` | function | `src/box_tree.c:303` | `static double grid_item_shift(const bt_node *k, double slack)` |
| `grid_item_width` | function | `src/box_tree.c:293` | `static double grid_item_width(const bt_node *k, double area)` |
| `grid_size_rows` | function | `src/box_tree.c:242` | `static void grid_size_rows(const bt_node *node, double *rowh, size_t nrows, double rgap)` |
| `height` | function | `src/box_tree.c:77` | `* exactly that height (Flexbox 9.4 step 15).  *  * wrap_reverse (node->wrap_reverse): when node->...` |
| `hypothetical_main` | function | `src/box_tree.c:98` | `static double hypothetical_main(const bt_node *n)` |
| `inset_unset` | function | `src/box_tree.c:609` | `static int inset_unset(int v, int pct_pm)` |
| `layout_block` | function | `src/box_tree.c:40` | `static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,                    ...` |
| `layout_flex` | function | `src/box_tree.c:207` | `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,                     ...` |
| `layout_flex_ltr` | function | `src/box_tree.c:118` | `static bt_status layout_flex_ltr(bt_node *node, bt_node *const *kids, size_t nk,                 ...` |
| `layout_grid` | function | `src/box_tree.c:309` | `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,                     ...` |
| `layout_node` | function | `src/box_tree.c:463` | `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)` |
| `len` | type_alias | `src/box_tree.c:672` | `typedef struct sc_chain { uint16_t len;` |
| `nest_in_contexts` | function | `src/box_tree.c:705` | `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,     ...` |
| `oof_walk` | function | `src/box_tree.c:932` | `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)` |
| `own_z` | function | `src/box_tree.c:1024` | `static int own_z(const pv_box_def *b)` |
| `pack_lines` | function | `src/box_tree.c:103` | `static void pack_lines(int align_content, double free_h, size_t n, double *line_h,               ...` |
| `resolve_inset` | function | `src/box_tree.c:600` | `static double resolve_inset(int v, int pct_pm, double basis)` |
| `rows_packed` | function | `src/box_tree.c:237` | `static int rows_packed(const bt_node *node)` |
| `sc_chain` | struct | `src/box_tree.c:673` | `` |
| `sc_chain_compare` | function | `src/box_tree.c:696` | `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)` |
| `sc_forms` | function | `src/box_tree.c:686` | `static int sc_forms(const pv_box_def *b)` |
| `size_px` | function | `src/box_tree.c:289` | `static double size_px(const bt_size *z, double area)` |
| `sized` | function | `src/box_tree.c:379` | `* the tracks are sized (CSS Grid 1 11.5, items spanning several tracks come * last);` |
| `swap_auto_margins` | function | `src/box_tree.c:199` | `static void swap_auto_margins(bt_node *const *kids, size_t nk)` |
| `tree_order` | function | `src/box_tree.c:550` | `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)` |
| `waits_inside` | function | `src/box_tree.c:1042` | `static int waits_inside(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t np...` |
| `_POSIX_C_SOURCE` | macro | `src/browser.c:7` | `#define _POSIX_C_SOURCE` |
| `begin_pending` | function | `src/browser.c:76` | `static void begin_pending(browser_state *bs, int kind)` |
| `browser_abort_pending` | function | `src/browser.c:631` | `int browser_abort_pending(browser_state *bs)` |
| `browser_add_exception` | function | `src/browser.c:581` | `browser_status browser_add_exception(browser_state *bs, const char *host)` |
| `browser_back` | function | `src/browser.c:375` | `browser_status browser_back(browser_state *bs)` |
| `browser_can_back` | function | `src/browser.c:401` | `int browser_can_back(const browser_state *bs)` |
| `browser_can_forward` | function | `src/browser.c:405` | `int browser_can_forward(const browser_state *bs)` |
| `browser_closed_pop` | function | `src/browser.c:614` | `int browser_closed_pop(browser_closed *c, char *out, size_t cap)` |
| `browser_closed_push` | function | `src/browser.c:599` | `browser_status browser_closed_push(browser_closed *c, const char *url)` |
| `browser_commit_pending` | function | `src/browser.c:626` | `void browser_commit_pending(browser_state *bs)` |
| `browser_commit_url_bar` | function | `src/browser.c:237` | `browser_status browser_commit_url_bar(browser_state *bs)` |
| `browser_current_url` | function | `src/browser.c:409` | `const char *browser_current_url(const browser_state *bs)` |
| `browser_doc_index` | function | `src/browser.c:367` | `int browser_doc_index(const browser_state *bs)` |
| `browser_entry_doc` | function | `src/browser.c:362` | `int browser_entry_doc(const browser_state *bs, size_t pos)` |
| `browser_entry_scroll` | function | `src/browser.c:357` | `double browser_entry_scroll(const browser_state *bs)` |
| `browser_forward` | function | `src/browser.c:388` | `browser_status browser_forward(browser_state *bs)` |
| `browser_free` | function | `src/browser.c:213` | `void browser_free(browser_state *bs)` |
| `browser_has_pending` | function | `src/browser.c:661` | `int browser_has_pending(const browser_state *bs)` |
| `browser_init` | function | `src/browser.c:202` | `browser_status browser_init(browser_state *bs)` |
| `browser_is_exception` | function | `src/browser.c:573` | `int browser_is_exception(const browser_state *bs, const char *host)` |
| `browser_navigate` | function | `src/browser.c:293` | `browser_status browser_navigate(browser_state *bs, const char *url)` |
| `browser_push_state` | function | `src/browser.c:325` | `browser_status browser_push_state(browser_state *bs, const char *url)` |
| `browser_redirect_entry` | function | `src/browser.c:340` | `browser_status browser_redirect_entry(browser_state *bs, const char *url)` |
| `browser_replace_state` | function | `src/browser.c:333` | `browser_status browser_replace_state(browser_state *bs, const char *url)` |
| `browser_set_entry_scroll` | function | `src/browser.c:352` | `void browser_set_entry_scroll(browser_state *bs, double scroll)` |
| `browser_set_page` | function | `src/browser.c:518` | `browser_status browser_set_page(browser_state *bs, const char *title,                            ...` |
| `browser_set_status` | function | `src/browser.c:540` | `browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)` |
| `browser_set_url_bar` | function | `src/browser.c:225` | `browser_status browser_set_url_bar(browser_state *bs, const char *url)` |
| `browser_status_text` | function | `src/browser.c:554` | `const char *browser_status_text(const browser_state *bs, uint64_t now_ms)` |
| `browser_url_bar_backspace` | function | `src/browser.c:450` | `browser_status browser_url_bar_backspace(browser_state *bs)` |
| `browser_url_bar_clear` | function | `src/browser.c:509` | `browser_status browser_url_bar_clear(browser_state *bs)` |
| `browser_url_bar_delete` | function | `src/browser.c:463` | `browser_status browser_url_bar_delete(browser_state *bs)` |
| `browser_url_bar_delete_selection` | function | `src/browser.c:425` | `int browser_url_bar_delete_selection(browser_state *bs)` |
| `browser_url_bar_extend_cursor` | function | `src/browser.c:488` | `browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)` |
| `browser_url_bar_insert` | function | `src/browser.c:435` | `browser_status browser_url_bar_insert(browser_state *bs, char c)` |
| `browser_url_bar_move_cursor` | function | `src/browser.c:481` | `browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)` |
| `browser_url_bar_select_all` | function | `src/browser.c:502` | `browser_status browser_url_bar_select_all(browser_state *bs)` |
| `browser_url_bar_selection` | function | `src/browser.c:414` | `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)` |
| `browser_url_bar_set_cursor` | function | `src/browser.c:494` | `browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)` |
| `clear_status` | function | `src/browser.c:30` | `static void clear_status(browser_state *bs)` |
| `cp1252_to_ucs` | function | `src/browser.c:134` | `static unsigned int cp1252_to_ucs(unsigned char c)` |
| `free_exceptions` | function | `src/browser.c:87` | `static void free_exceptions(browser_state *bs)` |
| `free_history` | function | `src/browser.c:35` | `static void free_history(browser_state *bs)` |
| `free_page` | function | `src/browser.c:20` | `static void free_page(browser_state *bs)` |
| `free_pending` | function | `src/browser.c:63` | `static void free_pending(browser_state *bs)` |
| `free_stash` | function | `src/browser.c:51` | `static void free_stash(browser_state *bs)` |
| `host_equal` | function | `src/browser.c:562` | `static int host_equal(const char *a, const char *b)` |
| `is_https_url` | function | `src/browser.c:96` | `static int is_https_url(const char *s)` |
| `is_local_path` | function | `src/browser.c:100` | `static int is_local_path(const char *s)` |
| `step_cursor` | function | `src/browser.c:474` | `static void step_cursor(browser_state *bs, long delta)` |
| `url_is_allowed` | function | `src/browser.c:105` | `static int url_is_allowed(const char *url)` |
| `utf8_encode` | function | `src/browser.c:148` | `static size_t utf8_encode(unsigned int cp, char *out)` |
| `xstrdup` | function | `src/browser.c:120` | `static char *xstrdup(const char *s)` |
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
| `F26` | macro | `src/canvas_text.c:20` | `#define F26` |
| `SKEW` | macro | `src/canvas_text.c:21` | `#define SKEW` |
| `_GNU_SOURCE` | macro | `src/canvas_text.c:2` | `#define _GNU_SOURCE` |
| `add_families` | function | `src/canvas_text.c:52` | `static void add_families(FcPattern *pat, const char *list)` |
| `ask` | function | `src/canvas_text.c:108` | `static query *ask(const char *family, int bold, int italic, uint32_t cp)` |
| `cvt_layout` | function | `src/canvas_text.c:399` | `int cvt_layout(const cvt_req *rq, const char *family, const char *text, cvt_metrics *m, float **p...` |
| `dir_of` | function | `src/canvas_text.c:316` | `static signed char dir_of(uint32_t c)` |
| `drop` | function | `src/canvas_text.c:124` | `static void drop(face *f)` |
| `face` | struct | `src/canvas_text.c:23` | `` |
| `fallback` | type_alias | `src/canvas_text.c:310` | `typedef struct item { uint32_t off, len, cp, fallback;` |
| `flip` | function | `src/canvas_text.c:352` | `static void flip(item *v, size_t a, size_t b)` |
| `gather` | function | `src/canvas_text.c:367` | `static size_t gather(item *v, size_t n, const char *family, int bold, int italic)` |
| `glyph` | function | `src/canvas_text.c:235` | `static void glyph(face *f, const query *q, unsigned gid, double px, pen *w, cvt_metrics *m, int *...` |
| `ink` | function | `src/canvas_text.c:226` | `static void ink(cvt_metrics *m, int *has, double l, double t, double r, double b)` |
| `item` | struct | `src/canvas_text.c:310` | `` |
| `levels` | function | `src/canvas_text.c:334` | `static void levels(item *v, size_t n, int rtl)` |
| `neutral_script` | function | `src/canvas_text.c:328` | `static int neutral_script(hb_script_t s)` |
| `next_cp` | function | `src/canvas_text.c:289` | `static uint32_t next_cp(const char *s, size_t n, size_t *len)` |
| `on_cubic` | function | `src/canvas_text.c:220` | `static int on_cubic(const FT_Vector *a, const FT_Vector *b, const FT_Vector *c, void *v)` |
| `on_line` | function | `src/canvas_text.c:214` | `static int on_line(const FT_Vector *a, void *v)` |
| `on_move` | function | `src/canvas_text.c:213` | `static int on_move(const FT_Vector *a, void *v)` |
| `on_quad` | function | `src/canvas_text.c:215` | `static int on_quad(const FT_Vector *a, const FT_Vector *b, void *v)` |
| `open_face` | function | `src/canvas_text.c:152` | `static face *open_face(const query *q)` |
| `pen` | struct | `src/canvas_text.c:188` | `` |
| `put` | function | `src/canvas_text.c:195` | `static void put(pen *w, int code, const FT_Vector *const *pt, int npt)` |
| `query` | struct | `src/canvas_text.c:33` | `` |
| `reorder` | function | `src/canvas_text.c:357` | `static void reorder(item *v, size_t n)` |
| `resolve` | function | `src/canvas_text.c:68` | `static int resolve(query *q)` |
| `run` | function | `src/canvas_text.c:255` | `static int run(const query *q, const cvt_req *rq, const char *text, size_t s, size_t n, hb_direct...` |
| `set_weight` | function | `src/canvas_text.c:133` | `static void set_weight(face *f, double w)` |
| `shut` | function | `src/canvas_text.c:212` | `static void shut(pen *w)` |
| `sticks` | function | `src/canvas_text.c:304` | `static int sticks(uint32_t c)` |
| `cvt_check` | function | `src/canvas_text_wire.c:11` | `int cvt_check(const float *p, size_t n)` |
| `cvt_req_ok` | function | `src/canvas_text_wire.c:6` | `int cvt_req_ok(const cvt_req *q)` |
| `CHL_ID_INSET` | macro | `src/chrome_layout.c:13` | `#define CHL_ID_INSET` |
| `CHL_TAB_CLOSE_INSET` | macro | `src/chrome_layout.c:9` | `#define CHL_TAB_CLOSE_INSET` |
| `CHL_URL_GAP` | macro | `src/chrome_layout.c:11` | `#define CHL_URL_GAP` |
| `CHL_WIDTH_MAX` | macro | `src/chrome_layout.c:15` | `#define CHL_WIDTH_MAX` |
| `chl_compute` | function | `src/chrome_layout.c:38` | `chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)` |
| `chl_findbar_compute` | function | `src/chrome_layout.c:309` | `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)` |
| `chl_findbar_hit` | function | `src/chrome_layout.c:345` | `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)` |
| `chl_hit` | function | `src/chrome_layout.c:165` | `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)` |
| `chl_identity_label` | function | `src/chrome_layout.c:292` | `const char *chl_identity_label(chl_identity id)` |
| `chl_identity_of` | function | `src/chrome_layout.c:268` | `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,                ...` |
| `chl_move_index` | function | `src/chrome_layout.c:215` | `int chl_move_index(int i, int from, int to)` |
| `chl_rect_has` | function | `src/chrome_layout.c:26` | `int chl_rect_has(chl_rect r, double x, double y)` |
| `chl_set_actions` | function | `src/chrome_layout.c:121` | `void chl_set_actions(chl_layout *l, int n)` |
| `chl_set_offer` | function | `src/chrome_layout.c:138` | `void chl_set_offer(chl_layout *l, int on)` |
| `chl_tab_close_rect` | function | `src/chrome_layout.c:155` | `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)` |
| `chl_tab_drop_index` | function | `src/chrome_layout.c:205` | `int chl_tab_drop_index(const chl_layout *l, double x)` |
| `chl_tab_fallback_title` | function | `src/chrome_layout.c:357` | `void chl_tab_fallback_title(const char *url, char *out, size_t cap)` |
| `chl_tab_for_digit` | function | `src/chrome_layout.c:222` | `int chl_tab_for_digit(int digit, int tab_count)` |
| `chl_tab_rect` | function | `src/chrome_layout.c:145` | `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)` |
| `has_prefix_ci` | function | `src/chrome_layout.c:233` | `static int has_prefix_ci(const char *s, const char *prefix)` |
| `host_ends_with` | function | `src/chrome_layout.c:240` | `static int host_ends_with(const char *h, size_t n, const char *suffix)` |
| `lower` | function | `src/chrome_layout.c:230` | `static int lower(int c)` |
| `place_star` | function | `src/chrome_layout.c:31` | `static void place_star(chl_layout *l)` |
| `rect` | function | `src/chrome_layout.c:17` | `static chl_rect rect(double x, double y, double w, double h)` |
| `url_host` | function | `src/chrome_layout.c:250` | `static size_t url_host(const char *rest, const char **out)` |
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
| `IS` | macro | `src/cookie.c:17` | `#define IS(a, lit)` |
| `ck_applies` | function | `src/cookie.c:183` | `int ck_applies(const ck_cookie *c, const char *host, const char *path)` |
| `ck_date` | function | `src/cookie.c:242` | `long long ck_date(const char *s, size_t n)` |
| `ck_document` | function | `src/cookie.c:270` | `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long lo...` |
| `ck_expired` | function | `src/cookie.c:193` | `int ck_expired(const ck_cookie *c, long long now)` |
| `ck_from_script` | function | `src/cookie.c:92` | `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie ...` |
| `ck_line` | function | `src/cookie.c:171` | `size_t ck_line(const ck_cookie *c, char *out, size_t cap)` |
| `ck_make` | function | `src/cookie.c:67` | `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int htt...` |
| `ck_parse_line` | function | `src/cookie.c:140` | `int ck_parse_line(const char *line, ck_cookie *out)` |
| `ck_same` | function | `src/cookie.c:195` | `int ck_same(const ck_cookie *a, const ck_cookie *b)` |
| `ck_shadowed` | function | `src/cookie.c:199` | `int ck_shadowed(const ck_cookie *c, const ck_cookie *old)` |
| `clean` | function | `src/cookie.c:29` | `static int clean(ck_str s)` |
| `days_from_civil` | function | `src/cookie.c:235` | `static long long days_from_civil(long long y, int m, int d)` |
| `default_path` | function | `src/cookie.c:58` | `static ck_str default_path(const char *path)` |
| `delimiter` | function | `src/cookie.c:203` | `static int delimiter(char c)` |
| `digits` | function | `src/cookie.c:209` | `static int digits(ck_str t, size_t lo, size_t hi, size_t *used)` |
| `domain_match` | function | `src/cookie.c:38` | `static int domain_match(const char *host, ck_str domain)` |
| `hms` | function | `src/cookie.c:218` | `static int hms(ck_str t, int *h, int *m, int *s)` |
| `ieq` | function | `src/cookie.c:12` | `static int ieq(ck_str a, const char *b, size_t n)` |
| `is_ip` | function | `src/cookie.c:44` | `static int is_ip(const char *host)` |
| `lower` | function | `src/cookie.c:10` | `static char lower(char c)` |
| `public_suffix` | function | `src/cookie.c:50` | `static int public_suffix(ck_str d)` |
| `seq` | function | `src/cookie.c:21` | `static int seq(ck_str a, ck_str b)` |
| `starts` | function | `src/cookie.c:19` | `static int starts(ck_str a, const char *lit, size_t n)` |
| `trim` | function | `src/cookie.c:23` | `static ck_str trim(ck_str s)` |
| `add_rule` | function | `src/css.c:1128` | `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,                      siz...` |
| `add_rule_block` | function | `src/css.c:1138` | `static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log)` |
| `at_is_media` | function | `src/css.c:1262` | `static int at_is_media(const char *s, size_t i, size_t n)` |
| `at_keyword` | function | `src/css.c:1273` | `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)` |
| `bg_alpha_of` | function | `src/css.c:58` | `int bg_alpha_of(const char *v)` |
| `bg_to_mask_slot` | function | `src/css.c:527` | `static int bg_to_mask_slot(int prop)` |
| `block_end` | function | `src/css.c:1240` | `static size_t block_end(const char *s, size_t open, size_t n)` |
| `collect_custom_props_scoped` | function | `src/css.c:1453` | `void collect_custom_props_scoped(const char *s, size_t start, size_t end,                        ...` |
| `cq_holds` | function | `src/css.c:1400` | `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)` |
| `cq_register` | function | `src/css.c:1378` | `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)` |
| `csel_substr` | function | `src/css.c:1313` | `return known && csel_substr(val, "var(", 1);` |
| `css_wide_keyword` | function | `src/css.c:46` | `int css_wide_keyword(const char *v)` |
| `emit_len` | function | `src/css.c:80` | `int emit_len(css_decl *dst, int cap, int slot, const char *val,                     int allow_aut...` |
| `emit_mask_image` | function | `src/css.c:569` | `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,                   ...` |
| `emit_spacing` | function | `src/css.c:164` | `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)` |
| `expand_background` | function | `src/css.c:75` | `int expand_background(const char *val, css_decl *dst, int cap,                              char ...` |
| `expand_background_layer` | function | `src/css.c:457` | `int expand_background_layer(const char *val, css_decl *dst, int cap)` |
| `expand_bg_image` | function | `src/css.c:70` | `int expand_bg_image(const char *val, css_decl *dst, int cap,                            char (*ur...` |
| `expand_box2` | function | `src/css.c:90` | `int expand_box2(const char *val, int slot_start, int slot_end,                        int allow_a...` |
| `expand_box4` | function | `src/css.c:85` | `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,                    ...` |
| `expand_grid_template_cols` | function | `src/css.c:147` | `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)` |
| `expand_mask_geometry` | function | `src/css.c:550` | `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)` |
| `expand_shadow` | function | `src/css.c:165` | `int expand_shadow(const char *val, css_decl *dst, int cap)` |
| `expand_valign` | function | `src/css.c:156` | `int expand_valign(const char *val, css_decl *dst, int cap)` |
| `interp_accent_color` | function | `src/css.c:672` | `int interp_accent_color(const char *v)` |
| `interp_align` | function | `src/css.c:112` | `int interp_align(const char *v)` |
| `interp_appearance` | function | `src/css.c:386` | `int interp_appearance(const char *v)` |
| `interp_aspect_ratio` | function | `src/css.c:161` | `int interp_aspect_ratio(const char *v, int *num, int *den)` |
| `interp_backface_visibility` | function | `src/css.c:835` | `int interp_backface_visibility(const char *v)` |
| `interp_bg` | function | `src/css.c:62` | `int interp_bg(const char *v)` |
| `interp_bg_attachment` | function | `src/css.c:610` | `int interp_bg_attachment(const char *v)` |
| `interp_bg_clip` | function | `src/css.c:595` | `int interp_bg_clip(const char *v)` |
| `interp_bg_origin` | function | `src/css.c:603` | `int interp_bg_origin(const char *v)` |
| `interp_bg_repeat` | function | `src/css.c:416` | `static int interp_bg_repeat(const char *v)` |
| `interp_bg_repeat2` | function | `src/css.c:427` | `int interp_bg_repeat2(const char *v)` |
| `interp_bg_size` | function | `src/css.c:588` | `int interp_bg_size(const char *v)` |
| `interp_border_collapse` | function | `src/css.c:294` | `int interp_border_collapse(const char *v)` |
| `interp_border_style` | function | `src/css.c:858` | `int interp_border_style(const char *v)` |
| `interp_boxsizing` | function | `src/css.c:178` | `int interp_boxsizing(const char *v)` |
| `interp_caption_side` | function | `src/css.c:335` | `int interp_caption_side(const char *v)` |
| `interp_caret_color` | function | `src/css.c:374` | `int interp_caret_color(const char *v)` |
| `interp_clear` | function | `src/css.c:191` | `int interp_clear(const char *v)` |
| `interp_color` | function | `src/css.c:33` | `int interp_color(const char *v)` |
| `interp_color_scheme` | function | `src/css.c:659` | `int interp_color_scheme(const char *v)` |
| `interp_contain` | function | `src/css.c:623` | `int interp_contain(const char *v)` |
| `interp_content_visibility` | function | `src/css.c:644` | `int interp_content_visibility(const char *v)` |
| `interp_cursor` | function | `src/css.c:240` | `int interp_cursor(const char *v)` |
| `interp_direction` | function | `src/css.c:162` | `int interp_direction(const char *v)` |
| `interp_display` | function | `src/css.c:135` | `int interp_display(const char *v)` |
| `interp_empty_cells` | function | `src/css.c:328` | `int interp_empty_cells(const char *v)` |
| `interp_float` | function | `src/css.c:184` | `int interp_float(const char *v)` |
| `interp_font_kerning` | function | `src/css.c:770` | `int interp_font_kerning(const char *v)` |
| `interp_font_stretch` | function | `src/css.c:785` | `int interp_font_stretch(const char *v)` |
| `interp_font_variant` | function | `src/css.c:349` | `int interp_font_variant(const char *v)` |
| `interp_fontfamily` | function | `src/css.c:153` | `int interp_fontfamily(const char *v)` |
| `interp_fontsize_ex` | function | `src/css.c:116` | `int interp_fontsize_ex(const char *v, int *abs_out)` |
| `interp_forced_color_adjust` | function | `src/css.c:683` | `int interp_forced_color_adjust(const char *v)` |
| `interp_gap` | function | `src/css.c:139` | `int interp_gap(const char *v)` |
| `interp_hyphens` | function | `src/css.c:357` | `int interp_hyphens(const char *v)` |
| `interp_image_rendering` | function | `src/css.c:651` | `int interp_image_rendering(const char *v)` |
| `interp_isolation` | function | `src/css.c:617` | `int interp_isolation(const char *v)` |
| `interp_justify` | function | `src/css.c:143` | `int interp_justify(const char *v)` |
| `interp_len` | function | `src/css.c:95` | `int interp_len(const char *v, int allow_auto, int *out)` |
| `interp_lineheight` | function | `src/css.c:119` | `int interp_lineheight(const char *v)` |
| `interp_list_style_pos` | function | `src/css.c:764` | `int interp_list_style_pos(const char *v)` |
| `interp_liststyle` | function | `src/css.c:163` | `int interp_liststyle(const char *v)` |
| `interp_lp` | function | `src/css.c:99` | `int interp_lp(const char *v, int allow_auto, int allow_pct,                      int *out_px, int...` |
| `interp_mix_blend_mode` | function | `src/css.c:690` | `int interp_mix_blend_mode(const char *v)` |
| `interp_object_fit` | function | `src/css.c:755` | `int interp_object_fit(const char *v)` |
| `interp_object_pos` | function | `src/css.c:713` | `int interp_object_pos(const char *v)` |
| `interp_opacity` | function | `src/css.c:155` | `int interp_opacity(const char *v)` |
| `interp_overflow` | function | `src/css.c:208` | `int interp_overflow(const char *v)` |
| `interp_overflow_wrap` | function | `src/css.c:286` | `int interp_overflow_wrap(const char *v)` |
| `interp_overscroll_behavior` | function | `src/css.c:828` | `int interp_overscroll_behavior(const char *v)` |
| `interp_pointer_events` | function | `src/css.c:404` | `int interp_pointer_events(const char *v)` |
| `interp_position` | function | `src/css.c:169` | `int interp_position(const char *v)` |
| `interp_print_color_adjust` | function | `src/css.c:677` | `int interp_print_color_adjust(const char *v)` |
| `interp_resize` | function | `src/css.c:798` | `int interp_resize(const char *v)` |
| `interp_scroll_behavior` | function | `src/css.c:806` | `int interp_scroll_behavior(const char *v)` |
| `interp_style` | function | `src/css.c:127` | `int interp_style(const char *v)` |
| `interp_table_layout` | function | `src/css.c:342` | `int interp_table_layout(const char *v)` |
| `interp_tabsize` | function | `src/css.c:158` | `int interp_tabsize(const char *v)` |
| `interp_text_overflow` | function | `src/css.c:272` | `int interp_text_overflow(const char *v)` |
| `interp_text_rendering` | function | `src/css.c:777` | `int interp_text_rendering(const char *v)` |
| `interp_textdeco` | function | `src/css.c:131` | `int interp_textdeco(const char *v)` |
| `interp_textdeco_style` | function | `src/css.c:159` | `int interp_textdeco_style(const char *v)` |
| `interp_textdeco_thickness` | function | `src/css.c:160` | `int interp_textdeco_thickness(const char *v)` |
| `interp_texttransform` | function | `src/css.c:154` | `int interp_texttransform(const char *v)` |
| `interp_user_select` | function | `src/css.c:365` | `int interp_user_select(const char *v)` |
| `interp_visibility` | function | `src/css.c:201` | `int interp_visibility(const char *v)` |
| `interp_weight` | function | `src/css.c:123` | `int interp_weight(const char *v)` |
| `interp_whitespace` | function | `src/css.c:157` | `int interp_whitespace(const char *v)` |
| `interp_word_break` | function | `src/css.c:278` | `int interp_word_break(const char *v)` |
| `interpret_decls` | function | `src/css.c:1018` | `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,                       ...` |
| `layer` | function | `src/css.c:448` | `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling  * and a later ...` |
| `layer_register` | function | `src/css.c:1414` | `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,                      ...` |
| `lp_can_be_nonneg` | function | `src/css.c:104` | `int lp_can_be_nonneg(int px_val, int pct_pm)` |
| `next_ws_token` | function | `src/css.c:108` | `int next_ws_token(const char **p, char *tok, size_t cap)` |

Next: [SYMBOLS_p15.md](SYMBOLS_p15.md)
