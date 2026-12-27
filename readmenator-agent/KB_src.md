# Subsystem: src (page 1 of 22)
Pages: [KB_src.md](KB_src.md), [KB_src_p2.md](KB_src_p2.md), [KB_src_p3.md](KB_src_p3.md), [KB_src_p4.md](KB_src_p4.md), [KB_src_p5.md](KB_src_p5.md), [KB_src_p6.md](KB_src_p6.md), [KB_src_p7.md](KB_src_p7.md), [KB_src_p8.md](KB_src_p8.md), [KB_src_p9.md](KB_src_p9.md), [KB_src_p10.md](KB_src_p10.md), [KB_src_p11.md](KB_src_p11.md), [KB_src_p12.md](KB_src_p12.md), [KB_src_p13.md](KB_src_p13.md), [KB_src_p14.md](KB_src_p14.md), [KB_src_p15.md](KB_src_p15.md), [KB_src_p16.md](KB_src_p16.md), [KB_src_p17.md](KB_src_p17.md), [KB_src_p18.md](KB_src_p18.md), [KB_src_p19.md](KB_src_p19.md), [KB_src_p20.md](KB_src_p20.md), [KB_src_p21.md](KB_src_p21.md), [KB_src_p22.md](KB_src_p22.md)

## src/about_page.c
- Doc: match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s does not *...
- Layer: presentation
- Language: c
- Symbols:
  - `ab_name` (struct, line 10)
  - `lower` (function, line 27) `static char lower(char c)`
  - `match_ci` (function, line 31) `static size_t match_ci(const char *s, const char *lit)`
  - `ab_classify` (function, line 38) `ab_page ab_classify(const char *url, const char **query)`
  - `ab_query_len` (function, line 55) `unsigned long ab_query_len(const char *query)`
  - `ab_canonical` (function, line 62) `const char *ab_canonical(ab_page p)`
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
  - `am_count` (function, line 38) `int am_count(void)`
  - `am_item_at` (function, line 40) `const am_item *am_item_at(int row)`
  - `am_row_of` (function, line 44) `int am_row_of(am_action a)`
  - `finite_or_zero` (function, line 50) `static double finite_or_zero(double v)`
  - `natural_h` (function, line 52) `static double natural_h(am_action a)`
  - `am_compute` (function, line 58) `void am_compute(double right, double top, double max_h, am_layout *out)`
  - `inside` (function, line 109) `static int inside(am_rect r, double x, double y)`
  - `am_hit` (function, line 113) `int am_hit(const am_layout *l, double x, double y, am_part *part)`
  - `am_step` (function, line 134) `int am_step(int row, int dir)`
  - `AM_N` (macro, line 35) `#define AM_N`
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

## src/bookmark_io.c
- Doc: entry: } if (is_name(k.p, k.n, "href") && g->href.p == NULL) g->href = v; else if (is_name(k.p...
- Layer: utility
- Language: c
- Symbols:
  - `reader` (struct, line 17)
  - `slice` (struct, line 111)
  - `tag` (struct, line 112)
  - `entry` (struct, line 156)
  - `sink` (struct, line 388)
  - `date` (type_alias, line 112) `typedef struct tag { slice name, href, date;`
  - `kind` (type_alias, line 156) `typedef struct entry { int kind;`
  - `bio_format_name` (function, line 23) `const char *bio_format_name(bio_format f)`
  - `seconds` (function, line 33) `static int64_t seconds(double v)`
  - `put_in` (function, line 41) `static bm_id put_in(reader *r, bm_id folder, const char *title, const char *url, int64_t added)`
  - `low` (function, line 52) `static char low(char c)`
  - `is_name` (function, line 54) `static int is_name(const char *s, size_t n, const char *want)`
  - `put_utf8` (function, line 59) `static size_t put_utf8(char *d, uint32_t cp)`
  - `entity` (function, line 73) `static size_t entity(const char *s, size_t n, uint32_t *cp)`
  - `decode` (function, line 97) `static int decode(const char *s, size_t n, char *out, size_t cap)`
  - `read_tag` (function, line 115) `static const char *read_tag(const char *p, const char *end, tag *g)`
  - `date_of` (function, line 149) `static int64_t date_of(slice s)`
  - `take_text` (function, line 158) `static void take_text(entry *e, const char *p, size_t n)`
  - `flush` (function, line 167) `static bm_id flush(reader *r, bm_id in, entry *e, char *url)`
  - `read_html` (function, line 179) `static void read_html(reader *r, const char *p, const char *end)`
  - `text_is` (function, line 231) `static int text_is(const jsl_doc *d, int node, const char *key, const char *want)`
  - `read_firefox` (function, line 238) `static void read_firefox(reader *r, const jsl_doc *d, int node, bm_id in)`
  - `chromium_date` (function, line 259) `static int64_t chromium_date(const jsl_doc *d, int node)`
  - `read_chromium` (function, line 265) `static void read_chromium(reader *r, const jsl_doc *d, int node, bm_id in)`
  - `read_roots` (function, line 278) `static void read_roots(reader *r, const jsl_doc *d, int node, int level)`
  - `lz_len` (function, line 294) `static int lz_len(const uint8_t **p, const uint8_t *end, size_t cap, size_t *n)`
  - `unlz4` (function, line 307) `static char *unlz4(const uint8_t *s, size_t len, size_t *out_len)`
  - `read_json` (function, line 340) `static bio_format read_json(reader *r, const char *text, size_t len)`
  - `bio_import` (function, line 355) `bio_status bio_import(const void *data, size_t len, bm_tree **out, bio_stats *st)`
  - `put` (function, line 390) `static void put(sink *s, const char *p)`
  - `put_escaped` (function, line 396) `static void put_escaped(sink *s, const char *p)`
  - `put_list` (function, line 403) `static void put_list(sink *s, const bm_tree *t, bm_id folder, int depth)`
  - `put_file` (function, line 425) `static void put_file(sink *s, const bm_tree *t)`
  - `bio_export_html` (function, line 436) `char *bio_export_html(const bm_tree *t, size_t *len)`
  - `RAW_TITLE` (macro, line 14) `#define RAW_TITLE`
  - `EPOCH_1601` (macro, line 15) `#define EPOCH_1601`
- Depends on: `include/bookmark_io.h`, `include/json_lite.h`

## src/bookmark_page.c
- Doc: line_open: } static void icon(stp_item *it, stp_icon i, int on) { if (it != NULL) { it->icon =...
- Layer: presentation
- Language: c
- Symbols:
  - `builder` (struct, line 25)
  - `m` (type_alias, line 24) `typedef struct builder { stp_measure m;`
  - `sane` (function, line 33) `static double sane(double v)`
  - `add` (function, line 35) `static stp_item *add(builder *b, stp_kind k, bkp_act act, bm_id arg, double x, double w, double h...`
  - `icon` (function, line 48) `static void icon(stp_item *it, stp_icon i, int on)`
  - `text` (function, line 50) `static void text(builder *b, stp_kind k, stp_font f, const char *s)`
  - `line_open` (function, line 60) `static void line_open(builder *b)`
  - `put` (function, line 62) `static stp_item *put(builder *b, stp_kind k, bkp_act act, bm_id arg, double w, const char *label)`
  - `button` (function, line 70) `static stp_item *button(builder *b, bkp_act act, bm_id arg, const char *label)`
  - `line_close` (function, line 74) `static void line_close(builder *b)`
  - `primary` (function, line 76) `static void primary(stp_item *it)`
  - `name_of` (function, line 78) `static const char *name_of(const bm_tree *t, bm_id id)`
  - `is_folder` (function, line 84) `static int is_folder(const bm_tree *t, bm_id id)`
  - `field` (function, line 91) `static void field(builder *b, bkp_field f, const char *label)`
  - `edit_card` (function, line 98) `static void edit_card(builder *b, const bkp_state *s, const bm_info *x)`
  - `on_screen` (function, line 121) `static int on_screen(const builder *b, double h)`
  - `mark_row` (function, line 125) `static void mark_row(builder *b, const bkp_state *s, bm_id id, double h)`
  - `crumbs` (function, line 142) `static void crumbs(builder *b, const bkp_state *s, bm_id folder)`
  - `marks` (function, line 156) `static void marks(builder *b, const bkp_state *s, bm_id folder, int searching, double h)`
  - `history` (function, line 200) `static void history(builder *b, const bkp_state *s, int searching, double h)`
  - `nav` (function, line 218) `static void nav(builder *b, stp_layout *out, bkp_act act, bm_id arg, stp_icon i, int on, const ch...`
  - `bkp_build` (function, line 225) `void bkp_build(const bkp_state *s, double w, double h, double scroll, stp_measure m, void *ctx, s...`
  - `star_folders` (function, line 269) `static void star_folders(builder *b, const bkp_star *s, bm_id in)`
  - `bkp_star_build` (function, line 286) `void bkp_star_build(const bkp_star *s, stp_rect anchor, double win_w, double win_h,
             ...`
  - `PAD_PAGE` (macro, line 11) `#define PAD_PAGE`
  - `CTL_H` (macro, line 12) `#define CTL_H`
  - `CTL_GAP` (macro, line 13) `#define CTL_GAP`
  - `CTL_PAD` (macro, line 14) `#define CTL_PAD`
  - `ICON_W` (macro, line 15) `#define ICON_W`
  - `SIDE_PAD` (macro, line 16) `#define SIDE_PAD`
  - `SEARCH_Y` (macro, line 17) `#define SEARCH_Y`
  - `COLUMN_W` (macro, line 18) `#define COLUMN_W`
  - `CARD_PAD` (macro, line 19) `#define CARD_PAD`
  - `STAR_PAD` (macro, line 20) `#define STAR_PAD`
  - `STAR_GAP` (macro, line 21) `#define STAR_GAP`
  - `MARGIN` (macro, line 22) `#define MARGIN`
  - `MAX_SIZE` (macro, line 23) `#define MAX_SIZE`
- Depends on: `include/bookmark_page.h`

## src/bookmarks.c
- Doc: sink: +m.dups; } to[i] = have; } if (st != BM_OK) while (n_made > 0) (void)bm_remove(dst...
- Layer: utility
- Language: c
- Symbols:
  - `node` (struct, line 23)
  - `bm_tree` (struct, line 31)
  - `sort_key` (struct, line 322)
  - `sink` (struct, line 421)
  - `bm_url_ok` (function, line 41) `int bm_url_ok(const char *url)`
  - `clean_title` (function, line 56) `static char *clean_title(const char *src)`
  - `low` (function, line 78) `static char low(char c)`
  - `hash` (function, line 82) `static uint32_t hash(const char *s, bm_id seed)`
  - `key_of` (function, line 88) `static const char *key_of(const node *x)`
  - `index_add` (function, line 90) `static void index_add(bm_tree *t, bm_id id)`
  - `index_drop` (function, line 101) `static void index_drop(bm_tree *t, bm_id id)`
  - `child_with` (function, line 111) `static bm_id child_with(const bm_tree *t, bm_id folder, const char *key, int is_folder)`
  - `at` (function, line 121) `static node *at(const bm_tree *t, bm_id id)`
  - `folder_at` (function, line 125) `static node *folder_at(const bm_tree *t, bm_id id)`
  - `bm_new` (function, line 130) `bm_tree *bm_new(void)`
  - `wiped` (function, line 143) `static void wiped(char *s)`
  - `bm_free` (function, line 148) `void bm_free(bm_tree *t)`
  - `bm_clone` (function, line 159) `bm_tree *bm_clone(const bm_tree *t)`
  - `bm_count` (function, line 179) `void bm_count(const bm_tree *t, size_t *links, size_t *folders)`
  - `bm_get` (function, line 184) `int bm_get(const bm_tree *t, bm_id id, bm_info *out)`
  - `bm_first` (function, line 191) `bm_id bm_first(const bm_tree *t, bm_id folder)`
  - `bm_next` (function, line 192) `bm_id bm_next(const bm_tree *t, bm_id id)`
  - `bm_prev` (function, line 193) `bm_id bm_prev(const bm_tree *t, bm_id id)`
  - `link_in` (function, line 195) `static void link_in(bm_tree *t, bm_id id, bm_id folder, bm_id before)`
  - `link_out` (function, line 204) `static void link_out(bm_tree *t, bm_id id)`
  - `depth_of` (function, line 211) `static int depth_of(const bm_tree *t, bm_id id)`
  - `walk` (function, line 219) `static bm_id walk(const bm_tree *t, bm_id top, bm_id id, int *d)`
  - `take_slot` (function, line 229) `static bm_id take_slot(bm_tree *t)`
  - `bm_add` (function, line 246) `bm_status bm_add(bm_tree *t, bm_id folder, const char *title, const char *url, int64_t added, bm_...`
  - `bm_set` (function, line 268) `bm_status bm_set(bm_tree *t, bm_id id, const char *title, const char *url)`
  - `drop_one` (function, line 281) `static void drop_one(bm_tree *t, bm_id id)`
  - `bm_remove` (function, line 292) `bm_status bm_remove(bm_tree *t, bm_id id)`
  - `bm_move` (function, line 303) `bm_status bm_move(bm_tree *t, bm_id id, bm_id folder, bm_id before)`
  - `by_title` (function, line 324) `static int by_title(const void *pa, const void *pb)`
  - `bm_sort` (function, line 333) `bm_status bm_sort(bm_tree *t, bm_id folder)`
  - `bm_find_url` (function, line 352) `bm_id bm_find_url(const bm_tree *t, const char *url)`
  - `holds` (function, line 359) `static int holds(const char *s, const char *word, size_t n)`
  - `bm_search` (function, line 368) `size_t bm_search(const bm_tree *t, const char *query, bm_id *out, size_t cap)`
  - `bm_merge` (function, line 387) `bm_status bm_merge(bm_tree *dst, bm_id folder, const bm_tree *src, bm_merged *what)`
  - `put` (function, line 423) `static void put(sink *s, const char *p, size_t n)`
  - `put_node` (function, line 428) `static void put_node(sink *s, const node *x)`
  - `put_tree` (function, line 438) `static void put_tree(sink *s, const bm_tree *t)`
  - `bm_format` (function, line 451) `char *bm_format(const bm_tree *t, size_t *len)`
  - `stamp` (function, line 467) `static int64_t stamp(char *s, char **rest)`
  - `bm_parse` (function, line 475) `bm_tree *bm_parse(const char *text, size_t len, bm_status *st)`
  - `_DEFAULT_SOURCE` (macro, line 7) `#define _DEFAULT_SOURCE`
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
  - `BM_MAGIC` (macro, line 19) `#define BM_MAGIC`
  - `BM_VERSION` (macro, line 20) `#define BM_VERSION`
  - `BUCKETS` (macro, line 21) `#define BUCKETS`
- Depends on: `include/bookmarks.h`, `include/utf8_step.h`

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
  - `branch_level` (function, line 41) `static int branch_level(int id, int other, const int *parent, const int *level, size_t n)`
  - `painted_over` (function, line 50) `static int painted_over(int a, int b, const int *parent, const int *level, size_t n)`
  - `bh_pick_rect` (function, line 57) `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py,
                   ...`
  - `bh_pick_tree` (function, line 76) `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,
                      ...`
  - `bh_pick` (function, line 82) `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)`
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
  - `bx_display_name` (function, line 478) `const char *bx_display_name(bx_display d)`
  - `bx_flex_max_clamp` (function, line 491) `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box,
                     ...`
  - `bx_place_ex` (function, line 498) `bx_hplace bx_place_ex(double inset_l, double inset_r, double width_cap, int center,
             ...`
  - `bx_line_height_px` (function, line 508) `double bx_line_height_px(int line_scale, double font_px)`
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
  - `sc_chain` (struct, line 731)
  - `len` (type_alias, line 730) `typedef struct sc_chain { uint16_t len;`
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
  - `swap_auto_margins` (function, line 204) `static void swap_auto_margins(bt_node *const *kids, size_t nk)`
  - `layout_flex` (function, line 212) `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,
                    ...`
  - `row_flex` (function, line 242) `static double row_flex(const bt_node *node, size_t r)`
  - `rows_packed` (function, line 248) `static int rows_packed(const bt_node *node)`
  - `grid_size_rows` (function, line 253) `static void grid_size_rows(const bt_node *node, double *rowh, size_t nrows, double rgap)`
  - `grid_span_rows` (function, line 304) `static void grid_span_rows(const bt_node *node, bt_node *const *kids, size_t nk, const size_t *pr...`
  - `grid_fr_rows` (function, line 340) `static void grid_fr_rows(const bt_node *node, bt_node *const *kids, size_t nk, const size_t *prow...`
  - `rows_are_px` (function, line 368) `static int rows_are_px(const bt_node *node, size_t r0, size_t r1)`
  - `size_px` (function, line 373) `static double size_px(const bt_size *z, double area)`
  - `grid_item_width` (function, line 377) `static double grid_item_width(const bt_node *k, double area)`
  - `grid_item_shift` (function, line 387) `static double grid_item_shift(const bt_node *k, double slack)`
  - `layout_grid` (function, line 393) `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,
                    ...`
  - `layout_node` (function, line 521) `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)`
  - `bt_layout` (function, line 566) `bt_status bt_layout(bt_node *root, double avail_w)`
  - `tree_order` (function, line 608) `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)`
  - `find_positioned_ancestor` (function, line 638) `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,
                       ...`
  - `resolve_inset` (function, line 658) `static double resolve_inset(int v, int pct_pm, double basis)`
  - `inset_unset` (function, line 667) `static int inset_unset(int v, int pct_pm)`
  - `border_px` (function, line 671) `static double border_px(int w)`
  - `bt_containing_block` (function, line 673) `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,
                        ...`
  - `block` (function, line 684) `* true block (same flow neighbourhood), strictly better than zeros. NULL
     * placed keeps lega...`
  - `bt_resolve_positioning` (function, line 708) `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,
                          ...`
  - `box_has_transform` (function, line 737) `static int box_has_transform(const pv_box_def *b)`
  - `sc_forms` (function, line 744) `static int sc_forms(const pv_box_def *b)`
  - `sc_chain_compare` (function, line 754) `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)`
  - `nest_in_contexts` (function, line 763) `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,
    ...`
  - `bt_abs_auto_shift` (function, line 831) `double bt_abs_auto_shift(double avail, double size, int horizontal)`
  - `bt_abs_auto_offset` (function, line 836) `double bt_abs_auto_offset(double room, int before, int after, int horizontal)`
  - `bt_position_of` (function, line 843) `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,
                   const doubl...`
  - `bt_resolve_positioning_ex` (function, line 913) `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,
                       ...`
  - `oof_walk` (function, line 995) `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)`
  - `bt_oof_anchor` (function, line 1012) `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)`
  - `bt_oof_root` (function, line 1016) `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)`
  - `box_captures_fixed` (function, line 1022) `static int box_captures_fixed(const pv_box_def *b)`
  - `bt_fixed_pinned` (function, line 1030) `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)`
  - `bt_box_hidden` (function, line 1047) `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)`
  - `bt_in_subtree` (function, line 1061) `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)`
  - `bt_oof_avail` (function, line 1072) `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)`
  - `bt_fades` (function, line 1080) `int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i)`
  - `own_z` (function, line 1087) `static int own_z(const pv_box_def *b)`
  - `bt_behind_root` (function, line 1089) `int bt_behind_root(const pv_box_def *boxes, size_t nbox, size_t i)`
  - `bt_behind_count` (function, line 1102) `size_t bt_behind_count(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos)`
  - `bt_defer_z` (function, line 1108) `int bt_defer_z(const pv_box_def *boxes, size_t nbox, const int *root_of, size_t root)`
  - `waits_inside` (function, line 1124) `static int waits_inside(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t np...`
  - `bt_defer_roots` (function, line 1139) `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,
                      const bt_positi...`
  - `BT_LEN_AUTO` (macro, line 34) `#define BT_LEN_AUTO`
  - `BT_WRAP_EPS` (macro, line 61) `#define BT_WRAP_EPS`
  - `BT_SC_DEPTH` (macro, line 729) `#define BT_SC_DEPTH`
- Depends on: `include/box_style.h`, `include/box_tree.h`, `include/compositor.h`, `include/css.h`


Next: [KB_src_p2.md](KB_src_p2.md)
