# Subsystem: src (page 1 of 19)
Pages: [KB_src.md](KB_src.md), [KB_src_p2.md](KB_src_p2.md), [KB_src_p3.md](KB_src_p3.md), [KB_src_p4.md](KB_src_p4.md), [KB_src_p5.md](KB_src_p5.md), [KB_src_p6.md](KB_src_p6.md), [KB_src_p7.md](KB_src_p7.md), [KB_src_p8.md](KB_src_p8.md), [KB_src_p9.md](KB_src_p9.md), [KB_src_p10.md](KB_src_p10.md), [KB_src_p11.md](KB_src_p11.md), [KB_src_p12.md](KB_src_p12.md), [KB_src_p13.md](KB_src_p13.md), [KB_src_p14.md](KB_src_p14.md), [KB_src_p15.md](KB_src_p15.md), [KB_src_p16.md](KB_src_p16.md), [KB_src_p17.md](KB_src_p17.md), [KB_src_p18.md](KB_src_p18.md), [KB_src_p19.md](KB_src_p19.md)

## src/about_page.c
- Doc: match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s does not *...
- Layer: presentation
- Language: c
- Symbols:
  - `ab_name` (struct, line 10)
  - `lower` (function, line 26) `static char lower(char c)`
  - `match_ci` (function, line 30) `static size_t match_ci(const char *s, const char *lit)`
  - `ab_classify` (function, line 37) `ab_page ab_classify(const char *url, const char **query)`
  - `ab_query_len` (function, line 54) `unsigned long ab_query_len(const char *query)`
  - `ab_canonical` (function, line 61) `const char *ab_canonical(ab_page p)`
- Depends on: `include/about_page.h`

## src/addon_api.c
- Doc: addon_api -- see include/addon_api.h and spec/ext_prompt.md.
- Layer: presentation
- Language: c
- Symbols:
  - `aap_origin_ok` (function, line 8) `int aap_origin_ok(const char *url)`
  - `copy_field` (function, line 14) `static int copy_field(char *out, size_t cap, const char *s, size_t n)`
  - `hash_field` (function, line 21) `static int hash_field(char out[AAP_HASH_HEX + 1], const char *s, size_t n)`
  - `aap_parse` (function, line 34) `int aap_parse(const char *data, size_t len, aap_req *out)`
  - `MAX_FIELDS` (macro, line 6) `#define MAX_FIELDS`
- Depends on: `include/addon_api.h`

## src/anchor.c
- Doc: — the indicated part of a document and where it sits (spec/anchor.md).
- Layer: utility
- Language: c
- Symbols:
  - `hex_val` (function, line 8) `static int hex_val(int c)`
  - `anc_percent_decode` (function, line 15) `size_t anc_percent_decode(const char *in, char *out, size_t cap)`
  - `first_named_a` (function, line 35) `static dom_node_id first_named_a(const dom_index *idx, const char *name)`
  - `potential_indicated` (function, line 54) `static dom_node_id potential_indicated(const dom_index *idx, const char *s)`
  - `is_top` (function, line 59) `static int is_top(const char *s)`
  - `anc_resolve` (function, line 63) `anc_kind anc_resolve(const dom_index *idx, const char *fragment, dom_node_id *out)`
  - `next_preorder` (function, line 81) `static dom_node_id next_preorder(const dom_index *idx, dom_node_id cur, dom_node_id root,
       ...`
  - `anc_collect` (function, line 93) `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, size_t cap,
      ...`
  - `anc_target_box` (function, line 110) `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub,
              ...`
  - `anc_target_top` (function, line 134) `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub,
              ...`
  - `anc_scroll_for` (function, line 142) `double anc_scroll_for(double top, double max_scroll)`
- Depends on: `include/anchor.h`

## src/anti_fp.c
- Layer: utility
- Language: c
- Symbols:
  - `fp_coarsen_time_ms` (function, line 17) `uint64_t fp_coarsen_time_ms(uint64_t raw_ms)`
  - `fp_user_agent` (function, line 23) `const char *fp_user_agent(void)`
  - `fp_accept_language` (function, line 27) `const char *fp_accept_language(void)`
  - `fp_accept_language_header` (function, line 31) `const char *fp_accept_language_header(void)`
  - `fp_timezone` (function, line 35) `const char *fp_timezone(void)`
  - `fp_platform` (function, line 39) `const char *fp_platform(void)`
  - `fp_vendor` (function, line 43) `const char *fp_vendor(void)`
  - `fp_hardware_concurrency` (function, line 47) `int fp_hardware_concurrency(void)`
  - `fp_device_memory_gb` (function, line 51) `int fp_device_memory_gb(void)`
  - `fp_app_version` (function, line 57) `const char *fp_app_version(void)`
  - `fp_app_code_name` (function, line 61) `const char *fp_app_code_name(void)`
  - `fp_product` (function, line 65) `const char *fp_product(void)`
  - `fp_app_name` (function, line 69) `const char *fp_app_name(void)`
  - `fp_product_sub` (function, line 73) `const char *fp_product_sub(void)`
  - `fp_oscpu` (function, line 77) `const char *fp_oscpu(void)`
  - `fp_build_id` (function, line 81) `const char *fp_build_id(void)`
  - `fp_max_touch_points` (function, line 85) `int fp_max_touch_points(void)`
  - `fp_on_line` (function, line 89) `int fp_on_line(void)`
  - `fp_cookie_enabled` (function, line 93) `int fp_cookie_enabled(void)`
  - `fp_bucket_screen` (function, line 99) `void fp_bucket_screen(int w, int h, int *out_w, int *out_h)`
  - `splitmix64` (function, line 121) `static uint64_t splitmix64(uint64_t *state)`
  - `fp_perturb` (function, line 128) `void fp_perturb(uint8_t *buf, size_t len, uint64_t session_key)`
  - `fp_origin_key` (function, line 139) `uint64_t fp_origin_key(uint64_t session_key, const char *registrable_domain)`
- Depends on: `include/anti_fp.h`

## src/app_menu.c
- Layer: utility
- Language: c
- Symbols:
  - `am_count` (function, line 36) `int am_count(void)`
  - `am_item_at` (function, line 38) `const am_item *am_item_at(int row)`
  - `am_row_of` (function, line 42) `int am_row_of(am_action a)`
  - `finite_or_zero` (function, line 48) `static double finite_or_zero(double v)`
  - `natural_h` (function, line 50) `static double natural_h(am_action a)`
  - `am_compute` (function, line 56) `void am_compute(double right, double top, double max_h, am_layout *out)`
  - `inside` (function, line 107) `static int inside(am_rect r, double x, double y)`
  - `am_hit` (function, line 111) `int am_hit(const am_layout *l, double x, double y, am_part *part)`
  - `am_step` (function, line 132) `int am_step(int row, int dir)`
  - `AM_N` (macro, line 33) `#define AM_N`
- Depends on: `include/app_menu.h`

## src/audio_sink.c
- Doc: exec_player: SIGKILL + blocking reap: a raw PCM player holds no state, and it MUST have released...
- Layer: utility
- Language: c
- Symbols:
  - `aus_init` (function, line 18) `void aus_init(aus_sink *s, int pipe_bytes)`
  - `aus_stop` (function, line 25) `void aus_stop(aus_sink *s)`
  - `exec_player` (function, line 41) `static void exec_player(int idx, int rate, int ch)`
  - `spawn` (function, line 55) `static void spawn(aus_sink *s, int rate, int ch, uint64_t now_ms)`
  - `aus_play` (function, line 82) `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
  - `AUS_PLAYERS` (macro, line 15) `#define AUS_PLAYERS`
  - `AUS_RETRY_MS` (macro, line 16) `#define AUS_RETRY_MS`
- Depends on: `include/audio_sink.h`

## src/block_flow.c
- Doc: block_flow (bf_) -- vertical margin collapsing.
- Layer: utility
- Language: c
- Symbols:
  - `finite_or_zero` (function, line 11) `static double finite_or_zero(double v)`
  - `bf_collapse_n` (function, line 15) `double bf_collapse_n(const double *m, size_t n)`
  - `bf_collapse` (function, line 30) `double bf_collapse(double a, double b)`
  - `bf_margins_adjoin` (function, line 35) `int bf_margins_adjoin(double border_px, double padding_px)`
- Depends on: `include/block_flow.h`

## src/blur_cache.c
- Doc: One retained blur: buf holds the input pixels, then the output, both without padding.
- Layer: infrastructure
- Language: c
- Symbols:
  - `bbc_entry` (struct, line 10)
  - `bbc_cache` (struct, line 18)
  - `bbc_new` (function, line 24) `bbc_cache *bbc_new(size_t byte_budget, size_t max_entries)`
  - `drop` (function, line 35) `static void drop(bbc_cache *c, bbc_entry *e)`
  - `bbc_free` (function, line 42) `void bbc_free(bbc_cache *c)`
  - `same_pixels` (function, line 49) `static int same_pixels(const bbc_entry *e, const unsigned char *px, int stride)`
  - `copy_rows` (function, line 56) `static void copy_rows(unsigned char *to, size_t to_stride, const unsigned char *from, size_t from...`
  - `make_room` (function, line 62) `static bbc_entry *make_room(bbc_cache *c, size_t need)`
  - `blur_argb` (function, line 77) `static int blur_argb(unsigned char *px, int w, int h, int stride, double sigma)`
  - `bbc_blur` (function, line 96) `int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma)`
  - `bbc_bytes` (function, line 121) `size_t bbc_bytes(const bbc_cache *c)`
  - `bbc_hits` (function, line 122) `size_t bbc_hits(const bbc_cache *c)`
- Depends on: `include/blur_cache.h`, `include/box_blur.h`

## src/border_collapse.c
- Doc: see border_collapse.h and spec/border_collapse.md.
- Layer: utility
- Language: c
- Symbols:
  - `style_rank` (function, line 8) `static int style_rank(int style)`
  - `bcl_winner` (function, line 16) `bcl_side bcl_winner(bcl_side a, bcl_side b)`
  - `share` (function, line 25) `static bcl_side share(bcl_side w, int first)`
  - `whole` (function, line 32) `static bcl_side whole(bcl_side w)`
  - `bcl_resolve` (function, line 36) `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_...`
- Depends on: `include/border_collapse.h`, `include/css.h`

## src/box_blur.c
- Doc: box_recip: floor((sum + bw/2) / bw) without a division: m = floor(2^32 / bw) + 1 makes (n * m)...
- Layer: utility
- Language: c
- Symbols:
  - `bb_box_sizes` (function, line 8) `int bb_box_sizes(double sigma, int sizes[3])`
  - `box_recip` (function, line 32) `static uint64_t box_recip(int bw)`
  - `box_avg` (function, line 33) `static unsigned char box_avg(long sum, int bw, uint64_t m)`
  - `box_line` (function, line 39) `static void box_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)`
  - `box_cols` (function, line 56) `static void box_cols(unsigned char *buf, int w, int h, int stride, int bw,
                     u...`
  - `bb_blur_a8` (function, line 82) `int bb_blur_a8(unsigned char *buf, int w, int h, int stride, double sigma)`
  - `bb_ink_rect` (function, line 102) `int bb_ink_rect(const unsigned char *argb, int w, int h, int stride, double sigma, int rect[4])`
  - `variance` (function, line 11) `* width w has variance (w^2 - 1) / 12): the ideal common width, rounded down * to an odd wl and up to wu = wl + 2...`
  - `BB_BOX_MAX` (macro, line 31) `#define BB_BOX_MAX`
- Depends on: `include/box_blur.h`

## src/box_hit.c
- Doc: inside: box_hit -- the element under the pointer when no text is (spec/box_hit.md).
- Layer: utility
- Language: c
- Symbols:
  - `contains` (function, line 8) `static int contains(const bh_rect *b, double px, double py)`
  - `inside` (function, line 16) `static int inside(int box, int anc, const int *parent, size_t nparent)`
  - `smallest` (function, line 25) `static const bh_rect *smallest(const bh_rect *r, size_t n, double px, double py,
                ...`
  - `bh_pick_rect` (function, line 40) `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py,
                   ...`
  - `bh_pick_tree` (function, line 52) `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,
                      ...`
  - `bh_pick` (function, line 58) `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)`
- Depends on: `include/box_hit.h`

## src/box_style.c
- Doc: tag_row: One row of the user-agent sheet.
- Layer: utility
- Language: c
- Symbols:
  - `tag_row` (struct, line 61)
  - `disp_row` (struct, line 244)
  - `is_ws` (function, line 31) `static int is_ws(char c)`
  - `copy_lower_trim` (function, line 37) `static int copy_lower_trim(const char *in, char *out, size_t out_size)`
  - `name_cmp` (function, line 50) `static int name_cmp(const void *key, const void *elem)`
  - `bx_default_for_tag` (function, line 163) `bx_box bx_default_for_tag(const char *tag)`
  - `bx_table_role_of` (function, line 171) `bx_table_role bx_table_role_of(const char *tag, css_display display)`
  - `bx_ua_of_tag` (function, line 213) `bx_ua_tag bx_ua_of_tag(const char *tag)`
  - `bx_default_for_ua` (function, line 222) `bx_box bx_default_for_ua(bx_ua_tag id)`
  - `bx_block_ua_box` (function, line 228) `bx_box bx_block_ua_box(int heading_level, int in_list, bx_ua_tag ua)`
  - `bx_parse_display` (function, line 264) `bx_status bx_parse_display(const char *token, bx_display *out)`
  - `bx_inset_used` (function, line 276) `static double bx_inset_used(double v)`
  - `bx_place` (function, line 280) `bx_hplace bx_place(double inset_l, double inset_r, double width_cap, int center,
                ...`
  - `bx_width_cap` (function, line 297) `double bx_width_cap(int w_px, int w_pct, double avail_w)`
  - `bx_width_cap2` (function, line 322) `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w)`
  - `bx_replaced_box` (function, line 330) `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den,
                    doub...`
  - `bx_border_box_h` (function, line 344) `double bx_border_box_h(double declared_h, int border_box,
                       double pad_t, do...`
  - `bx_pct_block_size` (function, line 355) `double bx_pct_block_size(int px_val, int pct_pm, double cb_h)`
  - `bx_definite_content_h` (function, line 361) `double bx_definite_content_h(double h, double min_h, double max_h,
                             i...`
  - `bx_content_clipped` (function, line 370) `int bx_content_clipped(int overflow_x, int overflow_y)`
  - `rel_auto` (function, line 376) `static int rel_auto(int px, int pct, double basis)`
  - `bx_rel_shift` (function, line 381) `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis)`
  - `bx_lp_px` (function, line 387) `double bx_lp_px(int px_val, int pct_pm, double basis)`
  - `bx_content_cap` (function, line 398) `double bx_content_cap(double width_cap, int border_box,
                      double pad_l, doubl...`
  - `bx_flex_min_clamp` (function, line 409) `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box,
                      ...`
  - `bx_border_span` (function, line 416) `double bx_border_span(double width_cap, int border_box,
                      double pad_l, doubl...`
  - `bg_size_component` (function, line 428) `static double bg_size_component(int px_val, int pct_pm, double area)`
  - `bx_background_layer` (function, line 435) `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h,
                    ...`
  - `bx_display_name` (function, line 474) `const char *bx_display_name(bx_display d)`
  - `bx_flex_max_clamp` (function, line 487) `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box,
                     ...`
  - `bx_place_ex` (function, line 494) `bx_hplace bx_place_ex(double inset_l, double inset_r, double width_cap, int center,
             ...`
  - `bx_line_height_px` (function, line 504) `double bx_line_height_px(int line_scale, double font_px)`
  - `take` (function, line 304) `* caller has to take (Sizing 3 section 5.1), so to a resolver that only sums a * px and a percentage half they read...`
  - `BX_TAG_MAX` (macro, line 24) `#define BX_TAG_MAX`
  - `BX_DISPLAY_MAX` (macro, line 25) `#define BX_DISPLAY_MAX`
  - `BLOCK` (macro, line 67) `#define BLOCK`
  - `INLINE` (macro, line 68) `#define INLINE`
  - `IBLOCK` (macro, line 69) `#define IBLOCK`
  - `LITEM` (macro, line 70) `#define LITEM`
  - `NONE` (macro, line 71) `#define NONE`
  - `EDG` (macro, line 72) `#define EDG(t, r, b, l)`
  - `ZERO` (macro, line 73) `#define ZERO`
  - `T_NO` (macro, line 75) `#define T_NO`
  - `T_TBL` (macro, line 76) `#define T_TBL`
  - `T_GRP` (macro, line 77) `#define T_GRP`
  - `T_ROW` (macro, line 78) `#define T_ROW`
  - `T_CELL` (macro, line 79) `#define T_CELL`
  - `T_CAP` (macro, line 80) `#define T_CAP`
  - `T_COL` (macro, line 81) `#define T_COL`
  - `TAG_N` (macro, line 161) `#define TAG_N`
  - `DISP_N` (macro, line 262) `#define DISP_N`
- Depends on: `include/box_style.h`

## src/box_tree.c
- Doc: layout_block: Block container: stack non-none children vertically, collapsing each child's top *...
- Layer: utility
- Language: c
- Symbols:
  - `sc_chain` (struct, line 673)
  - `len` (type_alias, line 672) `typedef struct sc_chain { uint16_t len;`
  - `layout_block` (function, line 40) `static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,
                   ...`
  - `height` (function, line 77) `* exactly that height (Flexbox 9.4 step 15).
 *
 * wrap_reverse (node->wrap_reverse): when node->...`
  - `hypothetical_main` (function, line 98) `static double hypothetical_main(const bt_node *n)`
  - `pack_lines` (function, line 103) `static void pack_lines(int align_content, double free_h, size_t n, double *line_h,
              ...`
  - `layout_flex_ltr` (function, line 118) `static bt_status layout_flex_ltr(bt_node *node, bt_node *const *kids, size_t nk,
                ...`
  - `swap_auto_margins` (function, line 199) `static void swap_auto_margins(bt_node *const *kids, size_t nk)`
  - `layout_flex` (function, line 207) `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,
                    ...`
  - `rows_packed` (function, line 237) `static int rows_packed(const bt_node *node)`
  - `grid_size_rows` (function, line 242) `static void grid_size_rows(const bt_node *node, double *rowh, size_t nrows, double rgap)`
  - `size_px` (function, line 289) `static double size_px(const bt_size *z, double area)`
  - `grid_item_width` (function, line 293) `static double grid_item_width(const bt_node *k, double area)`
  - `grid_item_shift` (function, line 303) `static double grid_item_shift(const bt_node *k, double slack)`
  - `layout_grid` (function, line 309) `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,
                    ...`
  - `layout_node` (function, line 463) `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)`
  - `bt_layout` (function, line 508) `bt_status bt_layout(bt_node *root, double avail_w)`
  - `tree_order` (function, line 550) `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)`
  - `find_positioned_ancestor` (function, line 580) `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,
                       ...`
  - `resolve_inset` (function, line 600) `static double resolve_inset(int v, int pct_pm, double basis)`
  - `inset_unset` (function, line 609) `static int inset_unset(int v, int pct_pm)`
  - `border_px` (function, line 613) `static double border_px(int w)`
  - `bt_containing_block` (function, line 615) `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,
                        ...`
  - `block` (function, line 626) `* true block (same flow neighbourhood), strictly better than zeros. NULL
     * placed keeps lega...`
  - `bt_resolve_positioning` (function, line 650) `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,
                          ...`
  - `box_has_transform` (function, line 679) `static int box_has_transform(const pv_box_def *b)`
  - `sc_forms` (function, line 686) `static int sc_forms(const pv_box_def *b)`
  - `sc_chain_compare` (function, line 696) `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)`
  - `nest_in_contexts` (function, line 705) `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,
    ...`
  - `bt_abs_auto_shift` (function, line 773) `double bt_abs_auto_shift(double avail, double size, int horizontal)`
  - `bt_position_of` (function, line 780) `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,
                   const doubl...`
  - `bt_resolve_positioning_ex` (function, line 850) `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,
                       ...`
  - `oof_walk` (function, line 932) `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)`
  - `bt_oof_anchor` (function, line 949) `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)`
  - `bt_oof_root` (function, line 953) `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)`
  - `box_captures_fixed` (function, line 959) `static int box_captures_fixed(const pv_box_def *b)`
  - `bt_fixed_pinned` (function, line 967) `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)`
  - `bt_box_hidden` (function, line 984) `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)`
  - `bt_in_subtree` (function, line 998) `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)`
  - `bt_oof_avail` (function, line 1009) `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)`
  - `bt_fades` (function, line 1017) `int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i)`
  - `own_z` (function, line 1024) `static int own_z(const pv_box_def *b)`
  - `bt_defer_z` (function, line 1026) `int bt_defer_z(const pv_box_def *boxes, size_t nbox, const int *root_of, size_t root)`
  - `waits_inside` (function, line 1042) `static int waits_inside(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t np...`
  - `bt_defer_roots` (function, line 1057) `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,
                      const bt_positi...`
  - `sized` (function, line 379) `* the tracks are sized (CSS Grid 1 11.5, items spanning several tracks come * last);`
  - `BT_LEN_AUTO` (macro, line 34) `#define BT_LEN_AUTO`
  - `BT_WRAP_EPS` (macro, line 61) `#define BT_WRAP_EPS`
  - `BT_SC_DEPTH` (macro, line 671) `#define BT_SC_DEPTH`
- Depends on: `include/box_style.h`, `include/box_tree.h`, `include/compositor.h`, `include/css.h`

## src/browser.c
- Doc: clear_status: #include <stdlib.h> #include <math.h> #include <string.h> static void...
- Layer: utility
- Language: c
- Symbols:
  - `free_page` (function, line 20) `static void free_page(browser_state *bs)`
  - `clear_status` (function, line 30) `static void clear_status(browser_state *bs)`
  - `free_history` (function, line 35) `static void free_history(browser_state *bs)`
  - `free_stash` (function, line 51) `static void free_stash(browser_state *bs)`
  - `free_pending` (function, line 63) `static void free_pending(browser_state *bs)`
  - `begin_pending` (function, line 76) `static void begin_pending(browser_state *bs, int kind)`
  - `free_exceptions` (function, line 87) `static void free_exceptions(browser_state *bs)`
  - `is_https_url` (function, line 96) `static int is_https_url(const char *s)`
  - `is_local_path` (function, line 100) `static int is_local_path(const char *s)`
  - `url_is_allowed` (function, line 105) `static int url_is_allowed(const char *url)`
  - `xstrdup` (function, line 120) `static char *xstrdup(const char *s)`
  - `cp1252_to_ucs` (function, line 134) `static unsigned int cp1252_to_ucs(unsigned char c)`
  - `utf8_encode` (function, line 148) `static size_t utf8_encode(unsigned int cp, char *out)`
  - `browser_init` (function, line 202) `browser_status browser_init(browser_state *bs)`
  - `browser_free` (function, line 213) `void browser_free(browser_state *bs)`
  - `browser_set_url_bar` (function, line 225) `browser_status browser_set_url_bar(browser_state *bs, const char *url)`
  - `browser_commit_url_bar` (function, line 237) `browser_status browser_commit_url_bar(browser_state *bs)`
  - `browser_navigate` (function, line 293) `browser_status browser_navigate(browser_state *bs, const char *url)`
  - `browser_push_state` (function, line 325) `browser_status browser_push_state(browser_state *bs, const char *url)`
  - `browser_replace_state` (function, line 333) `browser_status browser_replace_state(browser_state *bs, const char *url)`
  - `browser_redirect_entry` (function, line 340) `browser_status browser_redirect_entry(browser_state *bs, const char *url)`
  - `browser_set_entry_scroll` (function, line 352) `void browser_set_entry_scroll(browser_state *bs, double scroll)`
  - `browser_entry_scroll` (function, line 357) `double browser_entry_scroll(const browser_state *bs)`
  - `browser_entry_doc` (function, line 362) `int browser_entry_doc(const browser_state *bs, size_t pos)`
  - `browser_doc_index` (function, line 367) `int browser_doc_index(const browser_state *bs)`
  - `browser_back` (function, line 375) `browser_status browser_back(browser_state *bs)`
  - `browser_forward` (function, line 388) `browser_status browser_forward(browser_state *bs)`
  - `browser_can_back` (function, line 401) `int browser_can_back(const browser_state *bs)`
  - `browser_can_forward` (function, line 405) `int browser_can_forward(const browser_state *bs)`
  - `browser_current_url` (function, line 409) `const char *browser_current_url(const browser_state *bs)`
  - `browser_url_bar_selection` (function, line 414) `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)`
  - `browser_url_bar_delete_selection` (function, line 425) `int browser_url_bar_delete_selection(browser_state *bs)`
  - `browser_url_bar_insert` (function, line 435) `browser_status browser_url_bar_insert(browser_state *bs, char c)`
  - `browser_url_bar_backspace` (function, line 450) `browser_status browser_url_bar_backspace(browser_state *bs)`
  - `browser_url_bar_delete` (function, line 463) `browser_status browser_url_bar_delete(browser_state *bs)`
  - `step_cursor` (function, line 474) `static void step_cursor(browser_state *bs, long delta)`
  - `browser_url_bar_move_cursor` (function, line 481) `browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)`
  - `browser_url_bar_extend_cursor` (function, line 488) `browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)`
  - `browser_url_bar_set_cursor` (function, line 494) `browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)`
  - `browser_url_bar_select_all` (function, line 502) `browser_status browser_url_bar_select_all(browser_state *bs)`
  - `browser_url_bar_clear` (function, line 509) `browser_status browser_url_bar_clear(browser_state *bs)`
  - `browser_set_page` (function, line 518) `browser_status browser_set_page(browser_state *bs, const char *title,
                           ...`
  - `browser_set_status` (function, line 540) `browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)`
  - `browser_status_text` (function, line 554) `const char *browser_status_text(const browser_state *bs, uint64_t now_ms)`
  - `host_equal` (function, line 562) `static int host_equal(const char *a, const char *b)`
  - `browser_is_exception` (function, line 573) `int browser_is_exception(const browser_state *bs, const char *host)`
  - `browser_add_exception` (function, line 581) `browser_status browser_add_exception(browser_state *bs, const char *host)`
  - `browser_closed_push` (function, line 599) `browser_status browser_closed_push(browser_closed *c, const char *url)`
  - `browser_closed_pop` (function, line 614) `int browser_closed_pop(browser_closed *c, char *out, size_t cap)`
  - `browser_commit_pending` (function, line 626) `void browser_commit_pending(browser_state *bs)`
  - `browser_abort_pending` (function, line 631) `int browser_abort_pending(browser_state *bs)`
  - `browser_has_pending` (function, line 661) `int browser_has_pending(const browser_state *bs)`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
- Depends on: `include/about_page.h`, `include/browser.h`, `include/url.h`, `include/utf8_step.h`, `include/util.h`

## src/cached_fetch.c
- Doc: trace: fetcher, and so the same policy, as an uncached request.  #define _POSIX_C_SOURCE 200809L...
- Layer: infrastructure
- Language: c
- Symbols:
  - `trace` (function, line 18) `static void trace(const char *what, const char *url)`
  - `cf_set_store` (function, line 22) `void cf_set_store(hc_store *store)`
  - `cf_store` (function, line 23) `hc_store *cf_store(void)`
  - `cacheable_request` (function, line 26) `static int cacheable_request(const sf_config *cfg, const char *url)`
  - `copy_val` (function, line 33) `static void copy_val(char *dst, size_t cap, const char *src)`
  - `meta_from_response` (function, line 40) `static void meta_from_response(hc_meta *m, const sf_response *r, const char *url, time_t now)`
  - `response_from_cache` (function, line 53) `static int response_from_cache(sf_response *out, const hc_meta *m, uint8_t *body, size_t len)`
  - `remember` (function, line 77) `static void remember(hc_store *store, const char *partition, const char *url,
                   ...`
  - `cf_get_with` (function, line 85) `sf_status cf_get_with(hc_store *store, cf_fetch_fn fetch, const char *partition, const char *url,...`
  - `cf_get` (function, line 133) `sf_status cf_get(const char *partition, const char *url, sf_config *cfg, sf_response *out,
      ...`
  - `redirect_load` (function, line 140) `static int redirect_load(void *ctx, const char *from, time_t now, char *out, size_t cap)`
  - `redirect_save` (function, line 144) `static void redirect_save(void *ctx, const char *from, const char *to, time_t now)`
  - `cf_attach_redirect_memory` (function, line 148) `void cf_attach_redirect_memory(hc_store *store)`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
- Depends on: `include/cached_fetch.h`


Next: [KB_src_p2.md](KB_src_p2.md)
