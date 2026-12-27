# Symbols (page 8 of 42)
Previous: [SYMBOLS_p7.md](SYMBOLS_p7.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `bm_info` | struct | `include/bookmarks.h:38` | `` |
| `bm_merged` | struct | `include/bookmarks.h:87` | `` |
| `bm_new` | function | `include/bookmarks.h:48` | `bm_tree *bm_new(void);` |
| `bm_parse` | function | `include/bookmarks.h:96` | `bm_tree *bm_parse(const char *text, size_t len, bm_status *st);` |
| `bm_search` | function | `include/bookmarks.h:85` | `size_t bm_search(const bm_tree *t, const char *query, bm_id *out, size_t cap);` |
| `bm_status` | enum | `include/bookmarks.h:27` | `` |
| `bm_tree` | type_alias | `include/bookmarks.h:45` | `typedef struct bm_tree bm_tree;` |
| `bm_url_ok` | function | `include/bookmarks.h:52` | `int bm_url_ok(const char *url);` |
| `dups` | type_alias | `include/bookmarks.h:86` | `typedef struct bm_merged { size_t links, folders, dups;` |
| `parent` | type_alias | `include/bookmarks.h:38` | `typedef struct bm_info { bm_id parent;` |
| `BCL_MAX_SLOTS` | macro | `include/border_collapse.h:19` | `#define BCL_MAX_SLOTS` |
| `BORDER_COLLAPSE_H` | macro | `include/border_collapse.h:7` | `#define BORDER_COLLAPSE_H` |
| `bcl_cell` | struct | `include/border_collapse.h:27` | `` |
| `bcl_resolve` | function | `include/border_collapse.h:38` | `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_side table[4]);` |
| `bcl_side` | struct | `include/border_collapse.h:21` | `` |
| `BB_MAX_PIXELS` | macro | `include/box_blur.h:12` | `#define BB_MAX_PIXELS` |
| `FREEDOM_BOX_BLUR_H` | macro | `include/box_blur.h:2` | `#define FREEDOM_BOX_BLUR_H` |
| `alpha` | function | `include/box_blur.h:27` | `* no pixel has alpha (nothing to blur), 1 otherwise. Everything outside rect stays 0 after the blur, * so blurring...` |
| `bb_box_sizes` | function | `include/box_blur.h:16` | `int bb_box_sizes(double sigma, int sizes[3]);` |
| `wider` | function | `include/box_blur.h:21` | `* BB_BOX_MAX px or wider (buffer untouched). One scratch copy of w x h bytes. */ int bb_blur_a8(unsigned char *buf...` |
| `FREEDOM_BOX_HIT_H` | macro | `include/box_hit.h:2` | `#define FREEDOM_BOX_HIT_H` |
| `bh_pick_rect` | function | `include/box_hit.h:38` | `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py, const int *parent, const int *level...` |
| `bh_rect` | struct | `include/box_hit.h:17` | `` |
| `h` | type_alias | `include/box_hit.h:16` | `typedef struct bh_rect { double x, y, w, h;` |
| `BX_TAG_NAME_MAX` | macro | `include/box_style.h:33` | `#define BX_TAG_NAME_MAX` |
| `BX_TROLE_NONE` | function | `include/box_style.h:144` | `* BX_TROLE_NONE (an unrecognised element joins no table -- fail closed). */ bx_table_role bx_table_role_of(const...` |
| `FREEDOM_BOX_STYLE_H` | macro | `include/box_style.h:2` | `#define FREEDOM_BOX_STYLE_H` |
| `block` | function | `include/box_style.h:227` | `* indefinite containing block (cb_h < 0) the value behaves as auto: -1. * Without a percentage it is px_val...` |
| `box` | function | `include/box_style.h:115` | `* in_list nonzero when the block sits inside a list item: it then takes * the <li> box (zero margin), keeping items...` |
| `bx_background_layer` | function | `include/box_style.h:339` | `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h, double *out_x, double *out_y);` |
| `bx_bg_layer` | struct | `include/box_style.h:328` | `` |
| `bx_border_box_h` | function | `include/box_style.h:221` | `double bx_border_box_h(double declared_h, int border_box, double pad_t, double pad_b, double bord_t, double bord_b);` |
| `bx_border_span` | function | `include/box_style.h:293` | `double bx_border_span(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` |
| `bx_box` | struct | `include/box_style.h:50` | `` |
| `bx_content_cap` | function | `include/box_style.h:282` | `double bx_content_cap(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` |
| `bx_definite_content_h` | function | `include/box_style.h:242` | `double bx_definite_content_h(double h, double min_h, double max_h, int border_box, double v_edges);` |
| `bx_display` | enum | `include/box_style.h:35` | `` |
| `bx_display_name` | function | `include/box_style.h:156` | `const char *bx_display_name(bx_display d);` |
| `bx_edges` | struct | `include/box_style.h:46` | `` |
| `bx_flex_max_clamp` | function | `include/box_style.h:299` | `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box, double pad_bord_h, double margin_h);` |
| `bx_flex_min_clamp` | function | `include/box_style.h:305` | `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box, double pad_bord_h, double margin_h);` |
| `bx_hplace` | struct | `include/box_style.h:63` | `` |
| `bx_line_height_px` | function | `include/box_style.h:240` | `double bx_line_height_px(int line_scale, double font_px);` |
| `bx_lp_px` | function | `include/box_style.h:268` | `double bx_lp_px(int px_val, int pct_pm, double basis);` |
| `bx_rel_shift` | function | `include/box_style.h:274` | `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis);` |
| `bx_replaced_box` | function | `include/box_style.h:207` | `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den, double avail_w, double *out_w, double *out_h);` |
| `bx_status` | enum | `include/box_style.h:56` | `` |
| `bx_table_role` | enum | `include/box_style.h:127` | `` |
| `bx_ua_tag` | enum | `include/box_style.h:84` | `` |
| `bx_width_cap` | function | `include/box_style.h:183` | `double bx_width_cap(int w_px, int w_pct, double avail_w);` |
| `bx_width_cap2` | function | `include/box_style.h:188` | `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w);` |
| `display` | type_alias | `include/box_style.h:49` | `typedef struct bx_box { bx_display display;` |
| `left` | type_alias | `include/box_style.h:46` | `typedef struct bx_edges { double top, right, bottom, left;` |
| `nat_h` | type_alias | `include/box_style.h:328` | `typedef struct bx_bg_layer { double nat_w, nat_h;` |
| `page` | function | `include/box_style.h:246` | `* instead of letting it extend the page (CSS 2.1 section 10.7 + 11.1.1). That * is the case unless BOTH overflow...` |
| `x_off` | type_alias | `include/box_style.h:63` | `typedef struct bx_hplace { double x_off;` |
| `BT_ALIGN_CENTER` | macro | `include/box_tree.h:59` | `#define BT_ALIGN_CENTER` |
| `BT_ALIGN_END` | macro | `include/box_tree.h:60` | `#define BT_ALIGN_END` |
| `BT_ALIGN_START` | macro | `include/box_tree.h:58` | `#define BT_ALIGN_START` |
| `BT_ALIGN_STRETCH` | macro | `include/box_tree.h:61` | `#define BT_ALIGN_STRETCH` |
| `BT_MAUTO_BOTTOM` | macro | `include/box_tree.h:67` | `#define BT_MAUTO_BOTTOM` |
| `BT_MAUTO_LEFT` | macro | `include/box_tree.h:64` | `#define BT_MAUTO_LEFT` |
| `BT_MAUTO_RIGHT` | macro | `include/box_tree.h:65` | `#define BT_MAUTO_RIGHT` |
| `BT_MAUTO_TOP` | macro | `include/box_tree.h:66` | `#define BT_MAUTO_TOP` |
| `BT_MAX_CHILDREN` | macro | `include/box_tree.h:36` | `#define BT_MAX_CHILDREN` |
| `BT_MAX_DEPTH` | macro | `include/box_tree.h:35` | `#define BT_MAX_DEPTH` |
| `BT_MAX_POSITIONED` | macro | `include/box_tree.h:42` | `#define BT_MAX_POSITIONED` |
| `BT_POS_ABSOLUTE` | macro | `include/box_tree.h:49` | `#define BT_POS_ABSOLUTE` |
| `BT_POS_FIXED` | macro | `include/box_tree.h:50` | `#define BT_POS_FIXED` |
| `BT_POS_RELATIVE` | macro | `include/box_tree.h:48` | `#define BT_POS_RELATIVE` |
| `BT_POS_STATIC` | macro | `include/box_tree.h:47` | `#define BT_POS_STATIC` |
| `BT_POS_STICKY` | macro | `include/box_tree.h:51` | `#define BT_POS_STICKY` |
| `FREEDOM_BOX_TREE_H` | macro | `include/box_tree.h:2` | `#define FREEDOM_BOX_TREE_H` |
| `bottom` | function | `include/box_tree.h:249` | `* bottom with auto top still anchors bottom (R8). * `placed` (may be NULL) marks which boxes have an in-flow rect in...` |
| `box_index` | type_alias | `include/box_tree.h:170` | `typedef struct bt_positioned { size_t box_index;` |
| `bt_abs_auto_offset` | function | `include/box_tree.h:229` | `double bt_abs_auto_offset(double room, int before, int after, int horizontal);` |
| `bt_abs_auto_shift` | function | `include/box_tree.h:226` | `double bt_abs_auto_shift(double avail, double size, int horizontal);` |
| `bt_behind_count` | function | `include/box_tree.h:360` | `size_t bt_behind_count(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos);` |
| `bt_behind_root` | function | `include/box_tree.h:356` | `int bt_behind_root(const pv_box_def *boxes, size_t nbox, size_t i);` |
| `bt_box_hidden` | function | `include/box_tree.h:273` | `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid);` |
| `bt_containing_block` | function | `include/box_tree.h:320` | `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y...` |
| `bt_defer_roots` | function | `include/box_tree.h:346` | `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos, const char...` |
| `bt_fades` | function | `include/box_tree.h:364` | `int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i);` |
| `bt_fixed_pinned` | function | `include/box_tree.h:306` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_in_subtree` | function | `include/box_tree.h:279` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid);` |
| `bt_node` | struct | `include/box_tree.h:76` | `` |
| `bt_oof_anchor` | function | `include/box_tree.h:293` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_oof_root` | function | `include/box_tree.h:294` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_position_of` | function | `include/box_tree.h:234` | `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y, const...` |
| `bt_positioned` | struct | `include/box_tree.h:170` | `` |
| `bt_size` | struct | `include/box_tree.h:70` | `` |
| `bt_status` | enum | `include/box_tree.h:177` | `` |
| `closed` | function | `include/box_tree.h:34` | `* fails closed (BT_ERR_RANGE) instead of overflowing the stack. */ #define BT_MAX_DEPTH 64u #define BT_MAX_CHILDREN...` |
| `display` | type_alias | `include/box_tree.h:75` | `typedef struct bt_node { bx_display display;` |
| `flow` | function | `include/box_tree.h:242` | `* position is where the box would have started in flow (CSS 2.2 §10.3.7/§10.6.4);` |
| `higher` | function | `include/box_tree.h:351` | `* nested in when higher (its own z is local to their context). root_of is bt_defer_roots' output. */ int...` |
| `insets` | function | `include/box_tree.h:310` | `* minus the two insets (px half + per-mille half of cb), an auto/unset inset * counting 0, never below 0. *both (may...` |
| `line` | function | `include/box_tree.h:136` | `* its line (already resolved from align-self / the * container's align-items by the caller). */ /* this node as a...` |
| `node` | function | `include/box_tree.h:186` | `* node (x/y parent-relative, w/h border-box). display:none nodes get a zero rect and * take no space. The caller...` |
| `one` | function | `include/box_tree.h:115` | `* of forcing them all onto one (flex-wrap);` |
| `placed` | function | `include/box_tree.h:256` | `* box counts as placed (legacy behaviour). * bt_resolve_positioning delegates with NULL arrays (legacy behaviour)....` |
| `set` | type_alias | `include/box_tree.h:70` | `typedef struct bt_size { int set;` |
| `BROWSER_CLOSED_MAX` | macro | `include/browser.h:189` | `#define BROWSER_CLOSED_MAX` |
| `BROWSER_STATUS_DURATION_MS` | macro | `include/browser.h:25` | `#define BROWSER_STATUS_DURATION_MS` |
| `BROWSER_STATUS_MAX` | macro | `include/browser.h:24` | `#define BROWSER_STATUS_MAX` |
| `BROWSER_URL_MAX` | macro | `include/browser.h:21` | `#define BROWSER_URL_MAX` |
| `FREEDOM_BROWSER_H` | macro | `include/browser.h:2` | `#define FREEDOM_BROWSER_H` |
| `browser_abort_pending` | function | `include/browser.h:112` | `int browser_abort_pending(browser_state *bs);` |
| `browser_can_back` | function | `include/browser.h:130` | `int browser_can_back(const browser_state *bs);` |
| `browser_can_forward` | function | `include/browser.h:131` | `int browser_can_forward(const browser_state *bs);` |
| `browser_closed` | struct | `include/browser.h:190` | `` |
| `browser_closed_pop` | function | `include/browser.h:201` | `int browser_closed_pop(browser_closed *c, char *out, size_t cap);` |
| `browser_closed_seal` | function | `include/browser.h:208` | `void browser_closed_seal(browser_closed *c, int seal, browser_recode recode, void *ctx);` |
| `browser_commit_pending` | function | `include/browser.h:111` | `void browser_commit_pending(browser_state *bs);` |
| `browser_current_url` | function | `include/browser.h:132` | `const char *browser_current_url(const browser_state *bs);` |
| `browser_doc_index` | function | `include/browser.h:120` | `int browser_doc_index(const browser_state *bs);` |
| `browser_entry_doc` | function | `include/browser.h:116` | `int browser_entry_doc(const browser_state *bs, size_t pos);` |
| `browser_entry_scroll` | function | `include/browser.h:127` | `double browser_entry_scroll(const browser_state *bs);` |
| `browser_free` | function | `include/browser.h:80` | `void browser_free(browser_state *bs);` |
| `browser_has_pending` | function | `include/browser.h:113` | `int browser_has_pending(const browser_state *bs);` |
| `browser_is_exception` | function | `include/browser.h:135` | `int browser_is_exception(const browser_state *bs, const char *host);` |
| `browser_seal` | function | `include/browser.h:207` | `void browser_seal(browser_state *bs, int seal, browser_recode recode, void *ctx);` |
| `browser_set_entry_scroll` | function | `include/browser.h:126` | `void browser_set_entry_scroll(browser_state *bs, double scroll);` |
| `browser_set_page` | function | `include/browser.h:85` | `* browser_set_page() with the result. */ browser_status browser_navigate(browser_state *bs, const char *url);` |
| `browser_state` | struct | `include/browser.h:27` | `` |
| `browser_status` | enum | `include/browser.h:65` | `` |
| `browser_status_text` | function | `include/browser.h:186` | `const char *browser_status_text(const browser_state *bs, uint64_t now_ms);` |
| `browser_url_bar_delete_selection` | function | `include/browser.h:171` | `int browser_url_bar_delete_selection(browser_state *bs);` |
| `browser_url_bar_selection` | function | `include/browser.h:167` | `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len);` |
| `copied` | function | `include/browser.h:179` | `* copied (truncated to fit) and shown until now_ms reaches the expiry * (now_ms + BROWSER_STATUS_DURATION_MS). A...` |
| `one` | function | `include/browser.h:108` | `* A navigate while pending first aborts the pending one (the new one replaces it);` |
| `state` | function | `include/browser.h:76` | `* state (frees old history and page buffers). */ browser_status browser_init(browser_state *bs);` |
| `FREEDOM_CACHED_FETCH_H` | macro | `include/cached_fetch.h:2` | `#define FREEDOM_CACHED_FETCH_H` |
| `cf_attach_redirect_memory` | function | `include/cached_fetch.h:38` | `void cf_attach_redirect_memory(hc_store *store);` |
| `cf_set_store` | function | `include/cached_fetch.h:30` | `void cf_set_store(hc_store *store);` |
| `cf_store` | function | `include/cached_fetch.h:31` | `hc_store *cf_store(void);` |
| `C2D_MAX_CLIPS` | macro | `include/canvas2d.h:33` | `#define C2D_MAX_CLIPS` |
| `C2D_MAX_CLIP_DATA` | macro | `include/canvas2d.h:34` | `#define C2D_MAX_CLIP_DATA` |
| `C2D_MAX_DASH` | macro | `include/canvas2d.h:25` | `#define C2D_MAX_DASH` |
| `C2D_MAX_DASH_SEGMENTS` | macro | `include/canvas2d.h:30` | `#define C2D_MAX_DASH_SEGMENTS` |
| `C2D_MAX_PIXELS` | macro | `include/canvas2d.h:22` | `#define C2D_MAX_PIXELS` |
| `C2D_MAX_SCALE` | macro | `include/canvas2d.h:28` | `#define C2D_MAX_SCALE` |
| `C2D_MAX_SIDE` | macro | `include/canvas2d.h:23` | `#define C2D_MAX_SIDE` |
| `C2D_MAX_STATE` | macro | `include/canvas2d.h:24` | `#define C2D_MAX_STATE` |
| `C2D_MAX_STOPS` | macro | `include/canvas2d.h:26` | `#define C2D_MAX_STOPS` |
| `FREEDOM_CANVAS2D_H` | macro | `include/canvas2d.h:2` | `#define FREEDOM_CANVAS2D_H` |
| `c2d_begin_path` | function | `include/canvas2d.h:88` | `void c2d_begin_path(c2d_canvas *c);` |
| `c2d_bezier_to` | function | `include/canvas2d.h:93` | `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, double y);` |
| `c2d_canvas` | type_alias | `include/canvas2d.h:35` | `typedef struct c2d_canvas c2d_canvas;` |
| `c2d_cap` | enum | `include/canvas2d.h:46` | `` |
| `c2d_clear_rect` | function | `include/canvas2d.h:113` | `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_clip` | function | `include/canvas2d.h:102` | `void c2d_clip(c2d_canvas *c, int evenodd);` |
| `c2d_close_path` | function | `include/canvas2d.h:91` | `void c2d_close_path(c2d_canvas *c);` |
| `c2d_composite` | function | `include/canvas2d.h:69` | `const char *c2d_composite(const c2d_canvas *c);` |
| `c2d_fill` | function | `include/canvas2d.h:100` | `void c2d_fill(c2d_canvas *c, int evenodd);` |
| `c2d_fill_rect` | function | `include/canvas2d.h:111` | `void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_free` | function | `include/canvas2d.h:51` | `void c2d_free(c2d_canvas *c);` |
| `c2d_get_transform` | function | `include/canvas2d.h:63` | `void c2d_get_transform(const c2d_canvas *c, double m[6]);` |
| `c2d_global_alpha` | function | `include/canvas2d.h:65` | `double c2d_global_alpha(const c2d_canvas *c);` |
| `c2d_height` | function | `include/canvas2d.h:56` | `uint32_t c2d_height(const c2d_canvas *c);` |
| `c2d_is_point_in_path` | function | `include/canvas2d.h:103` | `int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd);` |
| `c2d_join` | enum | `include/canvas2d.h:47` | `` |
| `c2d_line_to` | function | `include/canvas2d.h:90` | `void c2d_line_to(c2d_canvas *c, double x, double y);` |
| `c2d_move_to` | function | `include/canvas2d.h:89` | `void c2d_move_to(c2d_canvas *c, double x, double y);` |
| `c2d_parse_color` | function | `include/canvas2d.h:141` | `int c2d_parse_color(const char *s, double rgba[4]);` |
| `c2d_path_stash` | function | `include/canvas2d.h:107` | `void c2d_path_stash(c2d_canvas *c);` |
| `c2d_path_unstash` | function | `include/canvas2d.h:108` | `void c2d_path_unstash(c2d_canvas *c);` |
| `c2d_pixels` | function | `include/canvas2d.h:135` | `const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride);` |
| `c2d_quad_to` | function | `include/canvas2d.h:92` | `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y);` |
| `c2d_rect` | function | `include/canvas2d.h:99` | `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_restore` | function | `include/canvas2d.h:60` | `void c2d_restore(c2d_canvas *c);` |
| `c2d_save` | function | `include/canvas2d.h:59` | `void c2d_save(c2d_canvas *c);` |
| `c2d_set_color` | function | `include/canvas2d.h:79` | `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4]);` |
| `c2d_set_global_alpha` | function | `include/canvas2d.h:64` | `void c2d_set_global_alpha(c2d_canvas *c, double a);` |
| `c2d_set_line_cap` | function | `include/canvas2d.h:71` | `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap);` |
| `c2d_set_line_join` | function | `include/canvas2d.h:72` | `void c2d_set_line_join(c2d_canvas *c, c2d_join join);` |
| `c2d_set_line_width` | function | `include/canvas2d.h:70` | `void c2d_set_line_width(c2d_canvas *c, double w);` |
| `c2d_set_miter_limit` | function | `include/canvas2d.h:73` | `void c2d_set_miter_limit(c2d_canvas *c, double m);` |
| `c2d_set_none` | function | `include/canvas2d.h:85` | `void c2d_set_none(c2d_canvas *c, int which);` |
| `c2d_set_smoothing` | function | `include/canvas2d.h:76` | `void c2d_set_smoothing(c2d_canvas *c, int on);` |
| `c2d_set_transform` | function | `include/canvas2d.h:61` | `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);` |
| `c2d_status` | enum | `include/canvas2d.h:38` | `` |
| `c2d_stroke` | function | `include/canvas2d.h:101` | `void c2d_stroke(c2d_canvas *c);` |
| `c2d_stroke_rect` | function | `include/canvas2d.h:112` | `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_take_dirty` | function | `include/canvas2d.h:137` | `int c2d_take_dirty(c2d_canvas *c);` |
| `c2d_transform` | function | `include/canvas2d.h:62` | `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);` |
| `c2d_width` | function | `include/canvas2d.h:55` | `uint32_t c2d_width(const c2d_canvas *c);` |
| `written` | function | `include/canvas2d.h:143` | `* written (cap >= 32 always suffices) or 0 when it does not fit. */ size_t c2d_serialize_color(const double rgba[4]...` |
| `CVT_MAX_FAMILY` | macro | `include/canvas_text.h:19` | `#define CVT_MAX_FAMILY` |
| `CVT_MAX_PATH` | macro | `include/canvas_text.h:24` | `#define CVT_MAX_PATH` |
| `CVT_MAX_PX` | macro | `include/canvas_text.h:22` | `#define CVT_MAX_PX` |
| `CVT_MAX_TEXT` | macro | `include/canvas_text.h:20` | `#define CVT_MAX_TEXT` |
| `CVT_MIN_PX` | macro | `include/canvas_text.h:21` | `#define CVT_MIN_PX` |
| `FREEDOM_CANVAS_TEXT_H` | macro | `include/canvas_text.h:10` | `#define FREEDOM_CANVAS_TEXT_H` |
| `advance` | type_alias | `include/canvas_text.h:35` | `typedef struct cvt_metrics { double advance;` |
| `cvt_check` | function | `include/canvas_text.h:49` | `int cvt_check(const float *path, size_t n);` |
| `cvt_layout` | function | `include/canvas_text.h:47` | `int cvt_layout(const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);` |
| `cvt_metrics` | struct | `include/canvas_text.h:36` | `` |
| `cvt_req` | struct | `include/canvas_text.h:29` | `` |
| `cvt_req_ok` | function | `include/canvas_text.h:45` | `int cvt_req_ok(const cvt_req *q);` |
| `letter_spacing` | type_alias | `include/canvas_text.h:28` | `typedef struct cvt_req { double px, letter_spacing;` |
| `CLG_ID_LEN` | macro | `include/cert_log.h:16` | `#define CLG_ID_LEN` |
| `CLG_MAX_RECEIPTS` | macro | `include/cert_log.h:17` | `#define CLG_MAX_RECEIPTS` |
| `CLG_WARN_DAYS` | macro | `include/cert_log.h:44` | `#define CLG_WARN_DAYS` |
| `FREEDOM_CERT_LOG_H` | macro | `include/cert_log.h:2` | `#define FREEDOM_CERT_LOG_H` |
| `clg_check` | function | `include/cert_log.h:53` | `int clg_check(const SCT *sct, X509 *leaf, X509 *issuer, const clg_list *list, time_t now, clg_receipt *out);` |
| `clg_days_left` | function | `include/cert_log.h:47` | `int clg_days_left(const clg_list *list, time_t now);` |
| `clg_known` | function | `include/cert_log.h:50` | `const clg_list *clg_known(void);` |
| `clg_list` | struct | `include/cert_log.h:29` | `` |
| `clg_log` | struct | `include/cert_log.h:19` | `` |
| `clg_policy` | function | `include/cert_log.h:57` | `int clg_policy(const clg_receipt *r, size_t n, int64_t lifetime_s);` |
| `clg_receipt` | struct | `include/cert_log.h:36` | `` |
| `CST_MAX_BYTES` | macro | `include/cert_status.h:16` | `#define CST_MAX_BYTES` |
| `FREEDOM_CERT_STATUS_H` | macro | `include/cert_status.h:2` | `#define FREEDOM_CERT_STATUS_H` |
| `cst_install` | function | `include/cert_status.h:37` | `void cst_install(SSL_CTX *ctx, const clg_list *logs, cst_refusal *refused);` |
| `cst_must_staple` | function | `include/cert_status.h:26` | `int cst_must_staple(const X509 *leaf);` |
| `cst_refuses` | function | `include/cert_status.h:29` | `int cst_refuses(cst_verdict v, int must_staple);` |
| `CHL_ACTIONS_MIN_URL` | macro | `include/chrome_layout.h:40` | `#define CHL_ACTIONS_MIN_URL` |
| `CHL_BTN` | macro | `include/chrome_layout.h:29` | `#define CHL_BTN` |
| `CHL_BTN_GAP` | macro | `include/chrome_layout.h:30` | `#define CHL_BTN_GAP` |
| `CHL_DRAG_MIN` | macro | `include/chrome_layout.h:28` | `#define CHL_DRAG_MIN` |
| `CHL_DRAG_THRESHOLD` | macro | `include/chrome_layout.h:38` | `#define CHL_DRAG_THRESHOLD` |
| `CHL_FIND_BTN` | macro | `include/chrome_layout.h:138` | `#define CHL_FIND_BTN` |
| `CHL_FIND_COUNT_W` | macro | `include/chrome_layout.h:139` | `#define CHL_FIND_COUNT_W` |
| `CHL_FIND_FIELD_H` | macro | `include/chrome_layout.h:137` | `#define CHL_FIND_FIELD_H` |
| `CHL_FIND_FIELD_W` | macro | `include/chrome_layout.h:136` | `#define CHL_FIND_FIELD_W` |
| `CHL_FIND_H` | macro | `include/chrome_layout.h:135` | `#define CHL_FIND_H` |
| `CHL_ID_W` | macro | `include/chrome_layout.h:32` | `#define CHL_ID_W` |
| `CHL_MAX_ACTIONS` | macro | `include/chrome_layout.h:39` | `#define CHL_MAX_ACTIONS` |
| `CHL_MORE_W` | macro | `include/chrome_layout.h:37` | `#define CHL_MORE_W` |
| `CHL_NEWTAB_W` | macro | `include/chrome_layout.h:26` | `#define CHL_NEWTAB_W` |
| `CHL_OFFER_MIN_URL` | macro | `include/chrome_layout.h:35` | `#define CHL_OFFER_MIN_URL` |
| `CHL_OFFER_W` | macro | `include/chrome_layout.h:34` | `#define CHL_OFFER_W` |
| `CHL_PAD` | macro | `include/chrome_layout.h:19` | `#define CHL_PAD` |
| `CHL_STAR_MIN_URL` | macro | `include/chrome_layout.h:36` | `#define CHL_STAR_MIN_URL` |
| `CHL_STAR_W` | macro | `include/chrome_layout.h:33` | `#define CHL_STAR_W` |
| `CHL_TABBAR_H` | macro | `include/chrome_layout.h:17` | `#define CHL_TABBAR_H` |
| `CHL_TAB_CLOSE` | macro | `include/chrome_layout.h:24` | `#define CHL_TAB_CLOSE` |
| `CHL_TAB_CLOSE_MIN_W` | macro | `include/chrome_layout.h:25` | `#define CHL_TAB_CLOSE_MIN_W` |
| `CHL_TAB_GAP` | macro | `include/chrome_layout.h:23` | `#define CHL_TAB_GAP` |
| `CHL_TAB_MAX_W` | macro | `include/chrome_layout.h:22` | `#define CHL_TAB_MAX_W` |
| `CHL_TAB_MIN_W` | macro | `include/chrome_layout.h:21` | `#define CHL_TAB_MIN_W` |
| `CHL_TAB_TOP_GAP` | macro | `include/chrome_layout.h:20` | `#define CHL_TAB_TOP_GAP` |
| `CHL_TOOLBAR_H` | macro | `include/chrome_layout.h:18` | `#define CHL_TOOLBAR_H` |
| `CHL_URL_H` | macro | `include/chrome_layout.h:31` | `#define CHL_URL_H` |
| `CHL_WIN_BTN_W` | macro | `include/chrome_layout.h:27` | `#define CHL_WIN_BTN_W` |
| `FREEDOM_CHROME_LAYOUT_H` | macro | `include/chrome_layout.h:2` | `#define FREEDOM_CHROME_LAYOUT_H` |
| `chl_find_part` | enum | `include/chrome_layout.h:141` | `` |
| `chl_findbar` | struct | `include/chrome_layout.h:150` | `` |
| `chl_hide` | function | `include/chrome_layout.h:104` | `void chl_hide(chl_layout *l);` |
| `chl_identity` | enum | `include/chrome_layout.h:163` | `` |
| `chl_identity_label` | function | `include/chrome_layout.h:182` | `const char *chl_identity_label(chl_identity id);` |
| `chl_layout` | struct | `include/chrome_layout.h:69` | `` |
| `chl_move_index` | function | `include/chrome_layout.h:123` | `int chl_move_index(int i, int from, int to);` |
| `chl_part` | enum | `include/chrome_layout.h:46` | `` |
| `chl_rect` | struct | `include/chrome_layout.h:44` | `` |
| `chl_rect_has` | function | `include/chrome_layout.h:111` | `int chl_rect_has(chl_rect r, double x, double y);` |
| `chl_set_actions` | function | `include/chrome_layout.h:98` | `void chl_set_actions(chl_layout *l, int n);` |
| `chl_set_offer` | function | `include/chrome_layout.h:101` | `void chl_set_offer(chl_layout *l, int on);` |
| `chl_status` | enum | `include/chrome_layout.h:42` | `` |
| `chl_tab_close_rect` | function | `include/chrome_layout.h:108` | `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r);` |
| `chl_tab_drop_index` | function | `include/chrome_layout.h:119` | `int chl_tab_drop_index(const chl_layout *l, double x);` |
| `chl_tab_fallback_title` | function | `include/chrome_layout.h:131` | `void chl_tab_fallback_title(const char *url, char *out, size_t cap);` |
| `chl_tab_for_digit` | function | `include/chrome_layout.h:126` | `int chl_tab_for_digit(int digit, int tab_count);` |
| `chl_tab_rect` | function | `include/chrome_layout.h:107` | `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r);` |
| `close` | type_alias | `include/chrome_layout.h:149` | `typedef struct chl_findbar { chl_rect bar, field, prev, next, count, close;` |
| `h` | type_alias | `include/chrome_layout.h:43` | `typedef struct chl_rect { double x, y, w, h;` |
| `width` | type_alias | `include/chrome_layout.h:68` | `typedef struct chl_layout { double width;` |
| `CSH_MAX_PTS` | macro | `include/clip_shape.h:14` | `#define CSH_MAX_PTS` |
| `CSH_TEXT_MAX` | macro | `include/clip_shape.h:13` | `#define CSH_TEXT_MAX` |
| `FREEDOM_CLIP_SHAPE_H` | macro | `include/clip_shape.h:7` | `#define FREEDOM_CLIP_SHAPE_H` |
| `csh_holds` | function | `include/clip_shape.h:52` | `int csh_holds(const csh_path *p, double x, double y);` |
| `csh_len` | struct | `include/clip_shape.h:19` | `` |
| `csh_parse` | function | `include/clip_shape.h:46` | `int csh_parse(const char *text, csh_shape *out);` |
| `csh_path` | struct | `include/clip_shape.h:37` | `` |
| `csh_resolve` | function | `include/clip_shape.h:49` | `void csh_resolve(const csh_shape *s, double w, double h, csh_path *out);` |
| `csh_text_holds` | function | `include/clip_shape.h:55` | `int csh_text_holds(const char *text, double w, double h, double x, double y);` |
| `FREEDOM_COMPOSITOR_H` | macro | `include/compositor.h:2` | `#define FREEDOM_COMPOSITOR_H` |
| `cx_forms_stacking_context` | function | `include/compositor.h:60` | `int cx_forms_stacking_context(const cx_style *s);` |
| `cx_ink_reach` | function | `include/compositor.h:91` | `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset);` |
| `cx_item` | struct | `include/compositor.h:69` | `` |
| `cx_item_compare` | function | `include/compositor.h:80` | `int cx_item_compare(const cx_item *a, const cx_item *b);` |
| `cx_layer` | enum | `include/compositor.h:27` | `` |
| `cx_sort` | function | `include/compositor.h:84` | `void cx_sort(cx_item *items, size_t n);` |
| `cx_span_visible` | function | `include/compositor.h:95` | `int cx_span_visible(double top, double h, double reach, double view_top, double view_h);` |
| `cx_style` | struct | `include/compositor.h:46` | `` |
| `layer` | type_alias | `include/compositor.h:69` | `typedef struct cx_item { cx_layer layer;` |
| `position` | type_alias | `include/compositor.h:46` | `typedef struct cx_style { int position;` |
| `CK_EXPIRED` | macro | `include/cookie.h:18` | `#define CK_EXPIRED` |
| `CK_MAX_ATTR` | macro | `include/cookie.h:17` | `#define CK_MAX_ATTR` |
| `CK_MAX_LINE` | macro | `include/cookie.h:16` | `#define CK_MAX_LINE` |
| `CK_MAX_PAIR` | macro | `include/cookie.h:15` | `#define CK_MAX_PAIR` |
| `FREEDOM_COOKIE_H` | macro | `include/cookie.h:7` | `#define FREEDOM_COOKIE_H` |
| `ck_applies` | function | `include/cookie.h:55` | `int ck_applies(const ck_cookie *c, const char *host, const char *path);` |
| `ck_clears` | function | `include/cookie.h:64` | `unsigned ck_clears(const char *headers);` |
| `ck_cookie` | struct | `include/cookie.h:25` | `` |
| `ck_date` | function | `include/cookie.h:67` | `long long ck_date(const char *s, size_t n);` |
| `ck_document` | function | `include/cookie.h:71` | `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long long now, int http_only);` |
| `ck_expired` | function | `include/cookie.h:56` | `int ck_expired(const ck_cookie *c, long long now);` |
| `ck_from_response` | function | `include/cookie.h:41` | `int ck_from_response(const char *set, const char *host, const char *path, long long now, ck_cookie *out);` |
| `ck_from_script` | function | `include/cookie.h:38` | `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie *out);` |
| `ck_line` | function | `include/cookie.h:52` | `size_t ck_line(const ck_cookie *c, char *out, size_t cap);` |
| `ck_make` | function | `include/cookie.h:45` | `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only, long long...` |
| `ck_parse_line` | function | `include/cookie.h:49` | `int ck_parse_line(const char *line, ck_cookie *out);` |
| `ck_same` | function | `include/cookie.h:60` | `int ck_same(const ck_cookie *a, const ck_cookie *b);` |
| `ck_shadowed` | function | `include/cookie.h:59` | `int ck_shadowed(const ck_cookie *c, const ck_cookie *old);` |
| `ck_str` | struct | `include/cookie.h:20` | `` |
| `value` | type_alias | `include/cookie.h:24` | `typedef struct ck_cookie { ck_str name, value;` |
| `CJ_SITE_MAX` | macro | `include/cookie_jar.h:17` | `#define CJ_SITE_MAX` |
| `FREEDOM_COOKIE_JAR_H` | macro | `include/cookie_jar.h:6` | `#define FREEDOM_COOKIE_JAR_H` |
| `cj_attach` | function | `include/cookie_jar.h:36` | `int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may);` |
| `cj_cookies` | function | `include/cookie_jar.h:45` | `char *cj_cookies(const char *jar, const char *url, int http_only, ck_samesite may);` |
| `cj_foreign` | function | `include/cookie_jar.h:31` | `int cj_foreign(const char *url, const char *top, const char *asker, int alone);` |
| `cj_forget` | function | `include/cookie_jar.h:42` | `void cj_forget(const char *jar, const char *url);` |
| `cj_site` | function | `include/cookie_jar.h:20` | `void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX]);` |
| `cj_take` | function | `include/cookie_jar.h:39` | `void cj_take(const char *jar, const char *url, const char *set_cookies, int how);` |
| `cj_url_parts` | function | `include/cookie_jar.h:23` | `int cj_url_parts(const char *url, char *host, size_t hostsz, char *path, size_t pathsz);` |
| `subresource` | function | `include/cookie_jar.h:26` | `* subresource (NULL = a top-level navigation);` |
| `FREEDOM_CSP_H` | macro | `include/csp.h:2` | `#define FREEDOM_CSP_H` |
| `csp_headers_inline_attr_ok` | function | `include/csp.h:19` | `int csp_headers_inline_attr_ok(const char *lines);` |
| `csp_inline_attr_ok` | function | `include/csp.h:16` | `int csp_inline_attr_ok(const char *list, size_t n);` |
| `CSPM_LIST_MAX` | macro | `include/csp_match.h:21` | `#define CSPM_LIST_MAX` |
| `FREEDOM_CSP_MATCH_H` | macro | `include/csp_match.h:2` | `#define FREEDOM_CSP_MATCH_H` |
| `ancestor` | function | `include/csp_match.h:41` | `* origin is ancestor ("null" = opaque: only a list that declares none) above the document at self. */ int...` |
| `cspm_ancestor_ok` | function | `include/csp_match.h:43` | `int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self);` |
| `cspm_asker` | struct | `include/csp_match.h:25` | `` |
| `cspm_directive` | function | `include/csp_match.h:46` | `const char *cspm_directive(cspm_kind k);` |
| `cspm_eval_ok` | function | `include/csp_match.h:37` | `int cspm_eval_ok(const char *list);` |
| `cspm_inline_ok` | function | `include/csp_match.h:31` | `int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who);` |
| `cspm_kind` | enum | `include/csp_match.h:16` | `` |
| `cspm_style_attr_ok` | function | `include/csp_match.h:34` | `int cspm_style_attr_ok(const char *list, const char *s, size_t n);` |
| `cspm_url_ok` | function | `include/csp_match.h:28` | `int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_asker *who, int...` |
| `cspm_wasm_ok` | function | `include/csp_match.h:38` | `int cspm_wasm_ok(const char *list);` |
| `memory` | function | `include/csp_match.h:49` | `* memory (*bad = 1). A set longer than CSPM_LIST_MAX becomes one that shuts everything. */ char...` |
| `FREEDOM_CSP_REQUEST_H` | macro | `include/csp_request.h:2` | `#define FREEDOM_CSP_REQUEST_H` |
| `cspr_admits` | function | `include/csp_request.h:15` | `int cspr_admits(const rqm_ask *a, const char *url, int redirected);` |
| `cspr_kind` | function | `include/csp_request.h:12` | `int cspr_kind(rqm_dest d);` |
| `CSS_BORDER_SPACING_MAX` | macro | `include/css.h:498` | `#define CSS_BORDER_SPACING_MAX` |
| `CSS_BORDER_W_MAX` | macro | `include/css.h:497` | `#define CSS_BORDER_W_MAX` |
| `CSS_BSHADOW_LAYERS` | macro | `include/css.h:510` | `#define CSS_BSHADOW_LAYERS` |
| `CSS_COLUMN_COUNT_MAX` | macro | `include/css.h:590` | `#define CSS_COLUMN_COUNT_MAX` |
| `CSS_CONTAIN_LAYOUT` | macro | `include/css.h:397` | `#define CSS_CONTAIN_LAYOUT` |
| `CSS_CONTAIN_PAINT` | macro | `include/css.h:399` | `#define CSS_CONTAIN_PAINT` |
| `CSS_CONTAIN_SIZE` | macro | `include/css.h:396` | `#define CSS_CONTAIN_SIZE` |
| `CSS_CONTAIN_STYLE` | macro | `include/css.h:398` | `#define CSS_CONTAIN_STYLE` |
| `CSS_DECO_LINE_THROUGH` | macro | `include/css.h:148` | `#define CSS_DECO_LINE_THROUGH` |
| `CSS_DECO_OVERLINE` | macro | `include/css.h:149` | `#define CSS_DECO_OVERLINE` |
| `CSS_DECO_UNDERLINE` | macro | `include/css.h:147` | `#define CSS_DECO_UNDERLINE` |
| `CSS_DISP_INLINE_OUTER` | macro | `include/css.h:85` | `#define CSS_DISP_INLINE_OUTER` |
| `CSS_DISP_INNER_MASK` | macro | `include/css.h:86` | `#define CSS_DISP_INNER_MASK` |
| `CSS_DISP_LEGACY_BOX` | macro | `include/css.h:90` | `#define CSS_DISP_LEGACY_BOX` |
| `CSS_DROP_PROP_MAX` | macro | `include/css.h:1184` | `#define CSS_DROP_PROP_MAX` |
| `CSS_DROP_VAL_MAX` | macro | `include/css.h:1185` | `#define CSS_DROP_VAL_MAX` |
| `CSS_EM_MILLI_MAX` | macro | `include/css.h:573` | `#define CSS_EM_MILLI_MAX` |
| `CSS_FLEX_FACTOR_MAX` | macro | `include/css.h:499` | `#define CSS_FLEX_FACTOR_MAX` |
| `CSS_FONT_LIST_MAX` | macro | `include/css.h:134` | `#define CSS_FONT_LIST_MAX` |
| `CSS_FONT_ONE` | macro | `include/css.h:582` | `#define CSS_FONT_ONE` |
| `CSS_FONT_SCALE_MAX` | macro | `include/css.h:586` | `#define CSS_FONT_SCALE_MAX` |
| `CSS_FONT_SCALE_MIN` | macro | `include/css.h:585` | `#define CSS_FONT_SCALE_MIN` |
| `CSS_FONT_SIZE_MAX` | macro | `include/css.h:579` | `#define CSS_FONT_SIZE_MAX` |
| `CSS_GAP_MAX` | macro | `include/css.h:103` | `#define CSS_GAP_MAX` |
| `CSS_GRAD_STOPS_MAX` | macro | `include/css.h:112` | `#define CSS_GRAD_STOPS_MAX` |
| `CSS_GRID_AREAS_MAX` | macro | `include/css.h:111` | `#define CSS_GRID_AREAS_MAX` |
| `CSS_GRID_COLS_MAX` | macro | `include/css.h:104` | `#define CSS_GRID_COLS_MAX` |
| `CSS_GRID_SPAN_MAX` | macro | `include/css.h:500` | `#define CSS_GRID_SPAN_MAX` |
| `CSS_GRID_TRACKS_MAX` | macro | `include/css.h:105` | `#define CSS_GRID_TRACKS_MAX` |
| `CSS_LEN_AUTO` | macro | `include/css.h:531` | `#define CSS_LEN_AUTO` |
| `CSS_LEN_END` | macro | `include/css.h:532` | `#define CSS_LEN_END` |
| `CSS_LEN_FIT_CONTENT` | macro | `include/css.h:541` | `#define CSS_LEN_FIT_CONTENT` |
| `CSS_LEN_IS_INTRINSIC` | macro | `include/css.h:544` | `#define CSS_LEN_IS_INTRINSIC(v)` |
| `CSS_LEN_MAX` | macro | `include/css.h:515` | `#define CSS_LEN_MAX` |
| `CSS_LEN_MAX_CONTENT` | macro | `include/css.h:540` | `#define CSS_LEN_MAX_CONTENT` |
| `CSS_LEN_MIN_CONTENT` | macro | `include/css.h:539` | `#define CSS_LEN_MIN_CONTENT` |
| `CSS_LEN_UNSET` | macro | `include/css.h:530` | `#define CSS_LEN_UNSET` |
| `CSS_LINE_ABS_BASE` | macro | `include/css.h:120` | `#define CSS_LINE_ABS_BASE` |
| `CSS_LINE_ABS_MAX_PX` | macro | `include/css.h:121` | `#define CSS_LINE_ABS_MAX_PX` |
| `CSS_LINE_MAX` | macro | `include/css.h:115` | `#define CSS_LINE_MAX` |
| `CSS_LINE_MIN` | macro | `include/css.h:113` | `#define CSS_LINE_MIN` |
| `CSS_LINE_NORMAL` | macro | `include/css.h:114` | `#define CSS_LINE_NORMAL` |
| `CSS_MAX_ATTR_SEL` | macro | `include/css.h:649` | `#define CSS_MAX_ATTR_SEL` |
| `CSS_MAX_COMPOUNDS` | macro | `include/css.h:645` | `#define CSS_MAX_COMPOUNDS` |
| `CSS_MAX_PSEUDO_SEL` | macro | `include/css.h:653` | `#define CSS_MAX_PSEUDO_SEL` |
| `CSS_MEDIA_DEFAULT_HEIGHT` | macro | `include/css.h:1134` | `#define CSS_MEDIA_DEFAULT_HEIGHT` |
| `CSS_MEDIA_DEFAULT_WIDTH` | macro | `include/css.h:1129` | `#define CSS_MEDIA_DEFAULT_WIDTH` |
| `CSS_NTH_MAX` | macro | `include/css.h:657` | `#define CSS_NTH_MAX` |
| `CSS_OBJPOS_PACK` | macro | `include/css.h:441` | `#define CSS_OBJPOS_PACK(x_pm, y_pm)` |
| `CSS_OBJPOS_X` | macro | `include/css.h:442` | `#define CSS_OBJPOS_X(p)` |
| `CSS_OBJPOS_Y` | macro | `include/css.h:443` | `#define CSS_OBJPOS_Y(p)` |
| `CSS_PCT_MAX` | macro | `include/css.h:567` | `#define CSS_PCT_MAX` |
| `CSS_PSEUDO_AFTER` | macro | `include/css.h:1354` | `#define CSS_PSEUDO_AFTER` |
| `CSS_PSEUDO_BACKDROP` | macro | `include/css.h:1356` | `#define CSS_PSEUDO_BACKDROP` |
| `CSS_PSEUDO_BEFORE` | macro | `include/css.h:1353` | `#define CSS_PSEUDO_BEFORE` |
| `CSS_PSEUDO_PLACEHOLDER` | macro | `include/css.h:1355` | `#define CSS_PSEUDO_PLACEHOLDER` |
| `CSS_SHADOW_MAX` | macro | `include/css.h:509` | `#define CSS_SHADOW_MAX` |
| `CSS_SPACING_MAX` | macro | `include/css.h:504` | `#define CSS_SPACING_MAX` |
| `CSS_SPACING_ONE` | macro | `include/css.h:508` | `#define CSS_SPACING_ONE` |
| `CSS_SVG_PAINT_NONE` | macro | `include/css.h:133` | `#define CSS_SVG_PAINT_NONE` |
| `CSS_TMIN_AUTO` | macro | `include/css.h:525` | `#define CSS_TMIN_AUTO` |
| `CSS_TMIN_CALC` | macro | `include/css.h:528` | `#define CSS_TMIN_CALC` |
| `CSS_TMIN_MAX` | macro | `include/css.h:529` | `#define CSS_TMIN_MAX` |
| `CSS_TMIN_MAX_CONTENT` | macro | `include/css.h:524` | `#define CSS_TMIN_MAX_CONTENT` |
| `CSS_TMIN_MIN_CONTENT` | macro | `include/css.h:523` | `#define CSS_TMIN_MIN_CONTENT` |
| `CSS_TRACK_MAX_CONTENT` | macro | `include/css.h:519` | `#define CSS_TRACK_MAX_CONTENT` |
| `CSS_TRACK_MIN_CONTENT` | macro | `include/css.h:518` | `#define CSS_TRACK_MIN_CONTENT` |
| `CSS_TRACK_PCT` | macro | `include/css.h:521` | `#define CSS_TRACK_PCT` |
| `CSS_TRACK_PCT_MAX` | macro | `include/css.h:522` | `#define CSS_TRACK_PCT_MAX` |
| `CSS_TRACK_ZERO` | macro | `include/css.h:520` | `#define CSS_TRACK_ZERO` |
| `CSS_UA_LAYER` | macro | `include/css.h:1219` | `#define CSS_UA_LAYER` |
| `CSS_URL_MAX` | macro | `include/css.h:135` | `#define CSS_URL_MAX` |
| `CSS_USER_ORIGIN_AT` | macro | `include/css.h:1225` | `#define CSS_USER_ORIGIN_AT` |
| `CSS_WEIGHT_BOLD` | macro | `include/css.h:506` | `#define CSS_WEIGHT_BOLD` |
| `CSS_WEIGHT_BOLD_MIN` | macro | `include/css.h:507` | `#define CSS_WEIGHT_BOLD_MIN` |
| `CSS_WEIGHT_NORMAL` | macro | `include/css.h:505` | `#define CSS_WEIGHT_NORMAL` |
| `FREEDOM_CSS_H` | macro | `include/css.h:2` | `#define FREEDOM_CSS_H` |
| `POINTER` | function | `include/css.h:262` | `* POINTER (shows the hand cursor already used for links) from every other value * (shows the default arrow);` |
| `color` | type_alias | `include/css.h:678` | `typedef struct css_style { int color;` |
| `container` | function | `include/css.h:752` | `* container (Display 3 section 2);` |
| `css_align` | enum | `include/css.h:39` | `` |
| `css_align_kw` | enum | `include/css.h:221` | `` |
| `css_appearance` | enum | `include/css.h:359` | `` |
| `css_attr` | struct | `include/css.h:1246` | `` |
| `css_backface` | enum | `include/css.h:490` | `` |
| `css_bg_attachment` | enum | `include/css.h:388` | `` |
| `css_bg_clip` | enum | `include/css.h:379` | `` |
| `css_bg_origin` | enum | `include/css.h:384` | `` |
| `css_bg_repeat` | enum | `include/css.h:370` | `` |
| `css_bg_size` | enum | `include/css.h:375` | `` |
| `css_border_collapse` | enum | `include/css.h:317` | `` |
| `css_border_style` | enum | `include/css.h:202` | `` |
| `css_box_sizing` | enum | `include/css.h:195` | `` |
| `css_caption_side` | enum | `include/css.h:329` | `` |
| `css_clear` | enum | `include/css.h:240` | `` |
| `css_color_scheme` | enum | `include/css.h:409` | `` |
| `css_column_fill` | enum | `include/css.h:481` | `` |
| `css_column_span` | enum | `include/css.h:486` | `` |
| `css_content_visibility` | enum | `include/css.h:401` | `` |
| `css_cursor` | enum | `include/css.h:267` | `` |
| `css_custom_value` | function | `include/css.h:1341` | `int css_custom_value(const css_sheet *sheet, const struct cvr_chain *vars, const char *name, char *out, size_t cap);` |
| `css_direction` | enum | `include/css.h:311` | `` |
| `css_display` | enum | `include/css.h:47` | `` |
| `css_drop` | struct | `include/css.h:1192` | `` |
| `css_drop_cause` | enum | `include/css.h:1179` | `` |
| `css_drop_log` | struct | `include/css.h:1204` | `` |
| `css_element` | struct | `include/css.h:1256` | `` |
| `css_empty_cells` | enum | `include/css.h:323` | `` |
| `css_flex_direction` | enum | `include/css.h:209` | `` |
| `css_flex_wrap` | enum | `include/css.h:215` | `` |
| `css_float` | enum | `include/css.h:234` | `` |
| `css_font_face_at` | function | `include/css.h:1396` | `int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap);` |
| `css_font_face_count` | function | `include/css.h:1395` | `size_t css_font_face_count(const css_sheet *sheet);` |
| `css_font_family` | enum | `include/css.h:153` | `` |
| `css_font_kerning` | enum | `include/css.h:449` | `` |
| `css_font_stretch` | enum | `include/css.h:458` | `` |
| `css_font_variant` | enum | `include/css.h:341` | `` |
| `css_forced_color_adjust` | enum | `include/css.h:420` | `` |
| `css_free` | function | `include/css.h:1232` | `void css_free(css_sheet *s);` |
| `css_grid_flow` | enum | `include/css.h:228` | `` |
| `css_hyphens` | enum | `include/css.h:347` | `` |
| `css_image_rendering` | enum | `include/css.h:405` | `` |
| `css_isolation` | enum | `include/css.h:392` | `` |
| `css_justify` | enum | `include/css.h:92` | `` |
| `css_keyframes` | function | `include/css.h:1401` | `const cmo_kf *css_keyframes(const css_sheet *sheet, size_t *n);` |
| `css_line_height_px` | function | `include/css.h:123` | `static inline double css_line_height_px(int line_scale, double font_px)` |
| `css_list_pos` | enum | `include/css.h:445` | `` |
| `css_list_style` | enum | `include/css.h:176` | `` |
| `css_media` | struct | `include/css.h:1110` | `` |
| `css_mix_blend` | enum | `include/css.h:425` | `` |
| `css_motion_vals` | function | `include/css.h:1403` | `void css_motion_vals(const css_style *s, cmo_vals *out);` |
| `css_motion_x` | function | `include/css.h:1405` | `void css_motion_x(const css_style *s, int32_t out[CMO_NX]);` |
| `css_object_fit` | enum | `include/css.h:433` | `` |
| `css_overflow` | enum | `include/css.h:257` | `` |
| `css_overscroll` | enum | `include/css.h:476` | `` |
| `css_pct_slot` | enum | `include/css.h:592` | `` |
| `css_pointer_events` | enum | `include/css.h:365` | `` |
| `css_position` | enum | `include/css.h:188` | `` |
| `css_prev_element` | function | `include/css.h:1330` | `static inline const css_element *css_prev_element(const css_element *e)` |
| `css_print_color_adjust` | enum | `include/css.h:416` | `` |
| `css_resize` | enum | `include/css.h:464` | `` |
| `css_scroll_behavior` | enum | `include/css.h:468` | `` |
| `css_sel` | struct | `include/css.h:1108` | `` |
| `css_sheet` | type_alias | `include/css.h:1102` | `typedef struct css_sheet css_sheet;` |
| `css_sheet_state_hit` | function | `include/css.h:1410` | `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const struct css_element *el);` |
| `css_sheet_uses_containers` | function | `include/css.h:1152` | `int css_sheet_uses_containers(const css_sheet *sheet);` |
| `css_sheet_uses_counters` | function | `include/css.h:1145` | `int css_sheet_uses_counters(const css_sheet *sheet);` |
| `css_sheet_viewport_h` | function | `include/css.h:1148` | `double css_sheet_viewport_h(const css_sheet *sheet);` |
| `css_status` | enum | `include/css.h:33` | `` |
| `css_style` | struct | `include/css.h:678` | `` |
| `css_table_layout` | enum | `include/css.h:335` | `` |
| `css_text_decoration_style` | enum | `include/css.h:304` | `` |
| `css_text_overflow` | enum | `include/css.h:280` | `` |
| `css_text_rendering` | enum | `include/css.h:453` | `` |
| `css_text_transform` | enum | `include/css.h:159` | `` |
| `css_touch_action` | enum | `include/css.h:472` | `` |

Next: [SYMBOLS_p9.md](SYMBOLS_p9.md)
