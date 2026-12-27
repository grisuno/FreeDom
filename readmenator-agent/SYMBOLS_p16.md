# Symbols (page 16 of 42)
Previous: [SYMBOLS_p15.md](SYMBOLS_p15.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `chromium_date` | function | `src/bookmark_io.c:259` | `static int64_t chromium_date(const jsl_doc *d, int node)` |
| `date` | type_alias | `src/bookmark_io.c:112` | `typedef struct tag { slice name, href, date;` |
| `date_of` | function | `src/bookmark_io.c:149` | `static int64_t date_of(slice s)` |
| `decode` | function | `src/bookmark_io.c:97` | `static int decode(const char *s, size_t n, char *out, size_t cap)` |
| `entity` | function | `src/bookmark_io.c:73` | `static size_t entity(const char *s, size_t n, uint32_t *cp)` |
| `entry` | struct | `src/bookmark_io.c:156` | `` |
| `flush` | function | `src/bookmark_io.c:167` | `static bm_id flush(reader *r, bm_id in, entry *e, char *url)` |
| `is_name` | function | `src/bookmark_io.c:54` | `static int is_name(const char *s, size_t n, const char *want)` |
| `kind` | type_alias | `src/bookmark_io.c:156` | `typedef struct entry { int kind;` |
| `low` | function | `src/bookmark_io.c:52` | `static char low(char c)` |
| `lz_len` | function | `src/bookmark_io.c:294` | `static int lz_len(const uint8_t **p, const uint8_t *end, size_t cap, size_t *n)` |
| `put` | function | `src/bookmark_io.c:390` | `static void put(sink *s, const char *p)` |
| `put_escaped` | function | `src/bookmark_io.c:396` | `static void put_escaped(sink *s, const char *p)` |
| `put_file` | function | `src/bookmark_io.c:425` | `static void put_file(sink *s, const bm_tree *t)` |
| `put_in` | function | `src/bookmark_io.c:41` | `static bm_id put_in(reader *r, bm_id folder, const char *title, const char *url, int64_t added)` |
| `put_list` | function | `src/bookmark_io.c:403` | `static void put_list(sink *s, const bm_tree *t, bm_id folder, int depth)` |
| `put_utf8` | function | `src/bookmark_io.c:59` | `static size_t put_utf8(char *d, uint32_t cp)` |
| `read_chromium` | function | `src/bookmark_io.c:265` | `static void read_chromium(reader *r, const jsl_doc *d, int node, bm_id in)` |
| `read_firefox` | function | `src/bookmark_io.c:238` | `static void read_firefox(reader *r, const jsl_doc *d, int node, bm_id in)` |
| `read_html` | function | `src/bookmark_io.c:179` | `static void read_html(reader *r, const char *p, const char *end)` |
| `read_json` | function | `src/bookmark_io.c:340` | `static bio_format read_json(reader *r, const char *text, size_t len)` |
| `read_roots` | function | `src/bookmark_io.c:278` | `static void read_roots(reader *r, const jsl_doc *d, int node, int level)` |
| `read_tag` | function | `src/bookmark_io.c:115` | `static const char *read_tag(const char *p, const char *end, tag *g)` |
| `reader` | struct | `src/bookmark_io.c:17` | `` |
| `seconds` | function | `src/bookmark_io.c:33` | `static int64_t seconds(double v)` |
| `sink` | struct | `src/bookmark_io.c:388` | `` |
| `slice` | struct | `src/bookmark_io.c:111` | `` |
| `tag` | struct | `src/bookmark_io.c:112` | `` |
| `take_text` | function | `src/bookmark_io.c:158` | `static void take_text(entry *e, const char *p, size_t n)` |
| `text_is` | function | `src/bookmark_io.c:231` | `static int text_is(const jsl_doc *d, int node, const char *key, const char *want)` |
| `unlz4` | function | `src/bookmark_io.c:307` | `static char *unlz4(const uint8_t *s, size_t len, size_t *out_len)` |
| `CARD_PAD` | macro | `src/bookmark_page.c:19` | `#define CARD_PAD` |
| `COLUMN_W` | macro | `src/bookmark_page.c:18` | `#define COLUMN_W` |
| `CTL_GAP` | macro | `src/bookmark_page.c:13` | `#define CTL_GAP` |
| `CTL_H` | macro | `src/bookmark_page.c:12` | `#define CTL_H` |
| `CTL_PAD` | macro | `src/bookmark_page.c:14` | `#define CTL_PAD` |
| `ICON_W` | macro | `src/bookmark_page.c:15` | `#define ICON_W` |
| `MARGIN` | macro | `src/bookmark_page.c:22` | `#define MARGIN` |
| `MAX_SIZE` | macro | `src/bookmark_page.c:23` | `#define MAX_SIZE` |
| `PAD_PAGE` | macro | `src/bookmark_page.c:11` | `#define PAD_PAGE` |
| `SEARCH_Y` | macro | `src/bookmark_page.c:17` | `#define SEARCH_Y` |
| `SIDE_PAD` | macro | `src/bookmark_page.c:16` | `#define SIDE_PAD` |
| `STAR_GAP` | macro | `src/bookmark_page.c:21` | `#define STAR_GAP` |
| `STAR_PAD` | macro | `src/bookmark_page.c:20` | `#define STAR_PAD` |
| `add` | function | `src/bookmark_page.c:35` | `static stp_item *add(builder *b, stp_kind k, bkp_act act, bm_id arg, double x, double w, double h...` |
| `bkp_build` | function | `src/bookmark_page.c:225` | `void bkp_build(const bkp_state *s, double w, double h, double scroll, stp_measure m, void *ctx, s...` |
| `bkp_star_build` | function | `src/bookmark_page.c:286` | `void bkp_star_build(const bkp_star *s, stp_rect anchor, double win_w, double win_h,              ...` |
| `builder` | struct | `src/bookmark_page.c:25` | `` |
| `button` | function | `src/bookmark_page.c:70` | `static stp_item *button(builder *b, bkp_act act, bm_id arg, const char *label)` |
| `crumbs` | function | `src/bookmark_page.c:142` | `static void crumbs(builder *b, const bkp_state *s, bm_id folder)` |
| `edit_card` | function | `src/bookmark_page.c:98` | `static void edit_card(builder *b, const bkp_state *s, const bm_info *x)` |
| `field` | function | `src/bookmark_page.c:91` | `static void field(builder *b, bkp_field f, const char *label)` |
| `history` | function | `src/bookmark_page.c:200` | `static void history(builder *b, const bkp_state *s, int searching, double h)` |
| `icon` | function | `src/bookmark_page.c:48` | `static void icon(stp_item *it, stp_icon i, int on)` |
| `is_folder` | function | `src/bookmark_page.c:84` | `static int is_folder(const bm_tree *t, bm_id id)` |
| `line_close` | function | `src/bookmark_page.c:74` | `static void line_close(builder *b)` |
| `line_open` | function | `src/bookmark_page.c:60` | `static void line_open(builder *b)` |
| `m` | type_alias | `src/bookmark_page.c:24` | `typedef struct builder { stp_measure m;` |
| `mark_row` | function | `src/bookmark_page.c:125` | `static void mark_row(builder *b, const bkp_state *s, bm_id id, double h)` |
| `marks` | function | `src/bookmark_page.c:156` | `static void marks(builder *b, const bkp_state *s, bm_id folder, int searching, double h)` |
| `name_of` | function | `src/bookmark_page.c:78` | `static const char *name_of(const bm_tree *t, bm_id id)` |
| `nav` | function | `src/bookmark_page.c:218` | `static void nav(builder *b, stp_layout *out, bkp_act act, bm_id arg, stp_icon i, int on, const ch...` |
| `on_screen` | function | `src/bookmark_page.c:121` | `static int on_screen(const builder *b, double h)` |
| `primary` | function | `src/bookmark_page.c:76` | `static void primary(stp_item *it)` |
| `put` | function | `src/bookmark_page.c:62` | `static stp_item *put(builder *b, stp_kind k, bkp_act act, bm_id arg, double w, const char *label)` |
| `sane` | function | `src/bookmark_page.c:33` | `static double sane(double v)` |
| `star_folders` | function | `src/bookmark_page.c:269` | `static void star_folders(builder *b, const bkp_star *s, bm_id in)` |
| `text` | function | `src/bookmark_page.c:50` | `static void text(builder *b, stp_kind k, stp_font f, const char *s)` |
| `BM_MAGIC` | macro | `src/bookmarks.c:19` | `#define BM_MAGIC` |
| `BM_VERSION` | macro | `src/bookmarks.c:20` | `#define BM_VERSION` |
| `BUCKETS` | macro | `src/bookmarks.c:21` | `#define BUCKETS` |
| `_DEFAULT_SOURCE` | macro | `src/bookmarks.c:7` | `#define _DEFAULT_SOURCE` |
| `_POSIX_C_SOURCE` | macro | `src/bookmarks.c:9` | `#define _POSIX_C_SOURCE` |
| `at` | function | `src/bookmarks.c:121` | `static node *at(const bm_tree *t, bm_id id)` |
| `bm_add` | function | `src/bookmarks.c:246` | `bm_status bm_add(bm_tree *t, bm_id folder, const char *title, const char *url, int64_t added, bm_...` |
| `bm_clone` | function | `src/bookmarks.c:159` | `bm_tree *bm_clone(const bm_tree *t)` |
| `bm_count` | function | `src/bookmarks.c:179` | `void bm_count(const bm_tree *t, size_t *links, size_t *folders)` |
| `bm_find_url` | function | `src/bookmarks.c:352` | `bm_id bm_find_url(const bm_tree *t, const char *url)` |
| `bm_first` | function | `src/bookmarks.c:191` | `bm_id bm_first(const bm_tree *t, bm_id folder)` |
| `bm_format` | function | `src/bookmarks.c:451` | `char *bm_format(const bm_tree *t, size_t *len)` |
| `bm_free` | function | `src/bookmarks.c:148` | `void bm_free(bm_tree *t)` |
| `bm_get` | function | `src/bookmarks.c:184` | `int bm_get(const bm_tree *t, bm_id id, bm_info *out)` |
| `bm_merge` | function | `src/bookmarks.c:387` | `bm_status bm_merge(bm_tree *dst, bm_id folder, const bm_tree *src, bm_merged *what)` |
| `bm_move` | function | `src/bookmarks.c:303` | `bm_status bm_move(bm_tree *t, bm_id id, bm_id folder, bm_id before)` |
| `bm_new` | function | `src/bookmarks.c:130` | `bm_tree *bm_new(void)` |
| `bm_next` | function | `src/bookmarks.c:192` | `bm_id bm_next(const bm_tree *t, bm_id id)` |
| `bm_parse` | function | `src/bookmarks.c:475` | `bm_tree *bm_parse(const char *text, size_t len, bm_status *st)` |
| `bm_prev` | function | `src/bookmarks.c:193` | `bm_id bm_prev(const bm_tree *t, bm_id id)` |
| `bm_remove` | function | `src/bookmarks.c:292` | `bm_status bm_remove(bm_tree *t, bm_id id)` |
| `bm_search` | function | `src/bookmarks.c:368` | `size_t bm_search(const bm_tree *t, const char *query, bm_id *out, size_t cap)` |
| `bm_set` | function | `src/bookmarks.c:268` | `bm_status bm_set(bm_tree *t, bm_id id, const char *title, const char *url)` |
| `bm_sort` | function | `src/bookmarks.c:333` | `bm_status bm_sort(bm_tree *t, bm_id folder)` |
| `bm_tree` | struct | `src/bookmarks.c:31` | `` |
| `bm_url_ok` | function | `src/bookmarks.c:41` | `int bm_url_ok(const char *url)` |
| `by_title` | function | `src/bookmarks.c:324` | `static int by_title(const void *pa, const void *pb)` |
| `child_with` | function | `src/bookmarks.c:111` | `static bm_id child_with(const bm_tree *t, bm_id folder, const char *key, int is_folder)` |
| `clean_title` | function | `src/bookmarks.c:56` | `static char *clean_title(const char *src)` |
| `depth_of` | function | `src/bookmarks.c:211` | `static int depth_of(const bm_tree *t, bm_id id)` |
| `drop_one` | function | `src/bookmarks.c:281` | `static void drop_one(bm_tree *t, bm_id id)` |
| `folder_at` | function | `src/bookmarks.c:125` | `static node *folder_at(const bm_tree *t, bm_id id)` |
| `hash` | function | `src/bookmarks.c:82` | `static uint32_t hash(const char *s, bm_id seed)` |
| `holds` | function | `src/bookmarks.c:359` | `static int holds(const char *s, const char *word, size_t n)` |
| `index_add` | function | `src/bookmarks.c:90` | `static void index_add(bm_tree *t, bm_id id)` |
| `index_drop` | function | `src/bookmarks.c:101` | `static void index_drop(bm_tree *t, bm_id id)` |
| `key_of` | function | `src/bookmarks.c:88` | `static const char *key_of(const node *x)` |
| `link_in` | function | `src/bookmarks.c:195` | `static void link_in(bm_tree *t, bm_id id, bm_id folder, bm_id before)` |
| `link_out` | function | `src/bookmarks.c:204` | `static void link_out(bm_tree *t, bm_id id)` |
| `low` | function | `src/bookmarks.c:78` | `static char low(char c)` |
| `node` | struct | `src/bookmarks.c:23` | `` |
| `put` | function | `src/bookmarks.c:423` | `static void put(sink *s, const char *p, size_t n)` |
| `put_node` | function | `src/bookmarks.c:428` | `static void put_node(sink *s, const node *x)` |
| `put_tree` | function | `src/bookmarks.c:438` | `static void put_tree(sink *s, const bm_tree *t)` |
| `sink` | struct | `src/bookmarks.c:421` | `` |
| `sort_key` | struct | `src/bookmarks.c:322` | `` |
| `stamp` | function | `src/bookmarks.c:467` | `static int64_t stamp(char *s, char **rest)` |
| `take_slot` | function | `src/bookmarks.c:229` | `static bm_id take_slot(bm_tree *t)` |
| `walk` | function | `src/bookmarks.c:219` | `static bm_id walk(const bm_tree *t, bm_id top, bm_id id, int *d)` |
| `wiped` | function | `src/bookmarks.c:143` | `static void wiped(char *s)` |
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
| `bh_pick` | function | `src/box_hit.c:82` | `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)` |
| `bh_pick_rect` | function | `src/box_hit.c:57` | `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py,                    ...` |
| `bh_pick_tree` | function | `src/box_hit.c:76` | `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,                       ...` |
| `branch_level` | function | `src/box_hit.c:41` | `static int branch_level(int id, int other, const int *parent, const int *level, size_t n)` |
| `contains` | function | `src/box_hit.c:8` | `static int contains(const bh_rect *b, double px, double py)` |
| `inside` | function | `src/box_hit.c:16` | `static int inside(int box, int anc, const int *parent, size_t nparent)` |
| `painted_over` | function | `src/box_hit.c:50` | `static int painted_over(int a, int b, const int *parent, const int *level, size_t n)` |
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
| `bx_display_name` | function | `src/box_style.c:478` | `const char *bx_display_name(bx_display d)` |
| `bx_flex_max_clamp` | function | `src/box_style.c:491` | `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box,                      ...` |
| `bx_flex_min_clamp` | function | `src/box_style.c:409` | `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box,                       ...` |
| `bx_inset_used` | function | `src/box_style.c:276` | `static double bx_inset_used(double v)` |
| `bx_line_height_px` | function | `src/box_style.c:508` | `double bx_line_height_px(int line_scale, double font_px)` |
| `bx_lp_px` | function | `src/box_style.c:387` | `double bx_lp_px(int px_val, int pct_pm, double basis)` |
| `bx_parse_display` | function | `src/box_style.c:264` | `bx_status bx_parse_display(const char *token, bx_display *out)` |
| `bx_pct_block_size` | function | `src/box_style.c:355` | `double bx_pct_block_size(int px_val, int pct_pm, double cb_h)` |
| `bx_place` | function | `src/box_style.c:280` | `bx_hplace bx_place(double inset_l, double inset_r, double width_cap, int center,                 ...` |
| `bx_place_ex` | function | `src/box_style.c:498` | `bx_hplace bx_place_ex(double inset_l, double inset_r, double width_cap, int center,              ...` |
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
| `BT_SC_DEPTH` | macro | `src/box_tree.c:729` | `#define BT_SC_DEPTH` |
| `BT_WRAP_EPS` | macro | `src/box_tree.c:61` | `#define BT_WRAP_EPS` |
| `block` | function | `src/box_tree.c:684` | `* true block (same flow neighbourhood), strictly better than zeros. NULL      * placed keeps lega...` |
| `border_px` | function | `src/box_tree.c:671` | `static double border_px(int w)` |
| `box_captures_fixed` | function | `src/box_tree.c:1022` | `static int box_captures_fixed(const pv_box_def *b)` |
| `box_has_transform` | function | `src/box_tree.c:737` | `static int box_has_transform(const pv_box_def *b)` |
| `bt_abs_auto_offset` | function | `src/box_tree.c:836` | `double bt_abs_auto_offset(double room, int before, int after, int horizontal)` |
| `bt_abs_auto_shift` | function | `src/box_tree.c:831` | `double bt_abs_auto_shift(double avail, double size, int horizontal)` |
| `bt_behind_count` | function | `src/box_tree.c:1102` | `size_t bt_behind_count(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos)` |
| `bt_behind_root` | function | `src/box_tree.c:1089` | `int bt_behind_root(const pv_box_def *boxes, size_t nbox, size_t i)` |
| `bt_box_hidden` | function | `src/box_tree.c:1047` | `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)` |
| `bt_containing_block` | function | `src/box_tree.c:673` | `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,                         ...` |
| `bt_defer_roots` | function | `src/box_tree.c:1139` | `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,                       const bt_positi...` |
| `bt_defer_z` | function | `src/box_tree.c:1108` | `int bt_defer_z(const pv_box_def *boxes, size_t nbox, const int *root_of, size_t root)` |
| `bt_fades` | function | `src/box_tree.c:1080` | `int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i)` |
| `bt_fixed_pinned` | function | `src/box_tree.c:1030` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_in_subtree` | function | `src/box_tree.c:1061` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)` |
| `bt_layout` | function | `src/box_tree.c:566` | `bt_status bt_layout(bt_node *root, double avail_w)` |
| `bt_oof_anchor` | function | `src/box_tree.c:1012` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_oof_avail` | function | `src/box_tree.c:1072` | `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)` |
| `bt_oof_root` | function | `src/box_tree.c:1016` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_position_of` | function | `src/box_tree.c:843` | `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,                    const doubl...` |
| `bt_resolve_positioning` | function | `src/box_tree.c:708` | `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,                           ...` |
| `bt_resolve_positioning_ex` | function | `src/box_tree.c:913` | `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,                        ...` |
| `find_positioned_ancestor` | function | `src/box_tree.c:638` | `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,                        ...` |
| `grid_fr_rows` | function | `src/box_tree.c:340` | `static void grid_fr_rows(const bt_node *node, bt_node *const *kids, size_t nk, const size_t *prow...` |
| `grid_item_shift` | function | `src/box_tree.c:387` | `static double grid_item_shift(const bt_node *k, double slack)` |
| `grid_item_width` | function | `src/box_tree.c:377` | `static double grid_item_width(const bt_node *k, double area)` |
| `grid_size_rows` | function | `src/box_tree.c:253` | `static void grid_size_rows(const bt_node *node, double *rowh, size_t nrows, double rgap)` |
| `grid_span_rows` | function | `src/box_tree.c:304` | `static void grid_span_rows(const bt_node *node, bt_node *const *kids, size_t nk, const size_t *pr...` |
| `height` | function | `src/box_tree.c:77` | `* exactly that height (Flexbox 9.4 step 15).  *  * wrap_reverse (node->wrap_reverse): when node->...` |
| `hypothetical_main` | function | `src/box_tree.c:98` | `static double hypothetical_main(const bt_node *n)` |
| `inset_unset` | function | `src/box_tree.c:667` | `static int inset_unset(int v, int pct_pm)` |
| `layout_block` | function | `src/box_tree.c:40` | `static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,                    ...` |
| `layout_flex` | function | `src/box_tree.c:212` | `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,                     ...` |
| `layout_flex_ltr` | function | `src/box_tree.c:118` | `static bt_status layout_flex_ltr(bt_node *node, bt_node *const *kids, size_t nk,                 ...` |
| `layout_grid` | function | `src/box_tree.c:393` | `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,                     ...` |
| `layout_node` | function | `src/box_tree.c:521` | `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)` |
| `len` | type_alias | `src/box_tree.c:730` | `typedef struct sc_chain { uint16_t len;` |
| `nest_in_contexts` | function | `src/box_tree.c:763` | `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,     ...` |
| `oof_walk` | function | `src/box_tree.c:995` | `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)` |
| `own_z` | function | `src/box_tree.c:1087` | `static int own_z(const pv_box_def *b)` |
| `pack_lines` | function | `src/box_tree.c:103` | `static void pack_lines(int align_content, double free_h, size_t n, double *line_h,               ...` |
| `resolve_inset` | function | `src/box_tree.c:658` | `static double resolve_inset(int v, int pct_pm, double basis)` |
| `row_flex` | function | `src/box_tree.c:242` | `static double row_flex(const bt_node *node, size_t r)` |
| `rows_are_px` | function | `src/box_tree.c:368` | `static int rows_are_px(const bt_node *node, size_t r0, size_t r1)` |
| `rows_packed` | function | `src/box_tree.c:248` | `static int rows_packed(const bt_node *node)` |
| `sc_chain` | struct | `src/box_tree.c:731` | `` |
| `sc_chain_compare` | function | `src/box_tree.c:754` | `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)` |
| `sc_forms` | function | `src/box_tree.c:744` | `static int sc_forms(const pv_box_def *b)` |
| `size_px` | function | `src/box_tree.c:373` | `static double size_px(const bt_size *z, double area)` |
| `swap_auto_margins` | function | `src/box_tree.c:204` | `static void swap_auto_margins(bt_node *const *kids, size_t nk)` |
| `tree_order` | function | `src/box_tree.c:608` | `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)` |
| `waits_inside` | function | `src/box_tree.c:1124` | `static int waits_inside(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t np...` |
| `SEALED` | macro | `src/browser.c:379` | `#define SEALED` |
| `_DEFAULT_SOURCE` | macro | `src/browser.c:7` | `#define _DEFAULT_SOURCE` |
| `begin_pending` | function | `src/browser.c:76` | `static void begin_pending(browser_state *bs, int kind)` |
| `browser_abort_pending` | function | `src/browser.c:639` | `int browser_abort_pending(browser_state *bs)` |
| `browser_add_exception` | function | `src/browser.c:589` | `browser_status browser_add_exception(browser_state *bs, const char *host)` |
| `browser_back` | function | `src/browser.c:381` | `browser_status browser_back(browser_state *bs)` |
| `browser_can_back` | function | `src/browser.c:409` | `int browser_can_back(const browser_state *bs)` |
| `browser_can_forward` | function | `src/browser.c:413` | `int browser_can_forward(const browser_state *bs)` |
| `browser_closed_pop` | function | `src/browser.c:622` | `int browser_closed_pop(browser_closed *c, char *out, size_t cap)` |
| `browser_closed_push` | function | `src/browser.c:607` | `browser_status browser_closed_push(browser_closed *c, const char *url)` |
| `browser_closed_seal` | function | `src/browser.c:710` | `void browser_closed_seal(browser_closed *c, int seal, browser_recode recode, void *ctx)` |
| `browser_commit_pending` | function | `src/browser.c:634` | `void browser_commit_pending(browser_state *bs)` |
| `browser_commit_url_bar` | function | `src/browser.c:237` | `browser_status browser_commit_url_bar(browser_state *bs)` |
| `browser_current_url` | function | `src/browser.c:417` | `const char *browser_current_url(const browser_state *bs)` |
| `browser_doc_index` | function | `src/browser.c:371` | `int browser_doc_index(const browser_state *bs)` |
| `browser_entry_doc` | function | `src/browser.c:366` | `int browser_entry_doc(const browser_state *bs, size_t pos)` |
| `browser_entry_scroll` | function | `src/browser.c:361` | `double browser_entry_scroll(const browser_state *bs)` |
| `browser_forward` | function | `src/browser.c:395` | `browser_status browser_forward(browser_state *bs)` |
| `browser_free` | function | `src/browser.c:213` | `void browser_free(browser_state *bs)` |
| `browser_has_pending` | function | `src/browser.c:669` | `int browser_has_pending(const browser_state *bs)` |
| `browser_init` | function | `src/browser.c:202` | `browser_status browser_init(browser_state *bs)` |
| `browser_is_exception` | function | `src/browser.c:581` | `int browser_is_exception(const browser_state *bs, const char *host)` |
| `browser_navigate` | function | `src/browser.c:295` | `browser_status browser_navigate(browser_state *bs, const char *url)` |
| `browser_push_state` | function | `src/browser.c:327` | `browser_status browser_push_state(browser_state *bs, const char *url)` |
| `browser_redirect_entry` | function | `src/browser.c:342` | `browser_status browser_redirect_entry(browser_state *bs, const char *url)` |
| `browser_replace_state` | function | `src/browser.c:335` | `browser_status browser_replace_state(browser_state *bs, const char *url)` |
| `browser_seal` | function | `src/browser.c:696` | `void browser_seal(browser_state *bs, int seal, browser_recode recode, void *ctx)` |
| `browser_set_entry_scroll` | function | `src/browser.c:356` | `void browser_set_entry_scroll(browser_state *bs, double scroll)` |
| `browser_set_page` | function | `src/browser.c:526` | `browser_status browser_set_page(browser_state *bs, const char *title,                            ...` |
| `browser_set_status` | function | `src/browser.c:548` | `browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)` |
| `browser_set_url_bar` | function | `src/browser.c:225` | `browser_status browser_set_url_bar(browser_state *bs, const char *url)` |
| `browser_status_text` | function | `src/browser.c:562` | `const char *browser_status_text(const browser_state *bs, uint64_t now_ms)` |
| `browser_url_bar_backspace` | function | `src/browser.c:458` | `browser_status browser_url_bar_backspace(browser_state *bs)` |
| `browser_url_bar_clear` | function | `src/browser.c:517` | `browser_status browser_url_bar_clear(browser_state *bs)` |
| `browser_url_bar_delete` | function | `src/browser.c:471` | `browser_status browser_url_bar_delete(browser_state *bs)` |
| `browser_url_bar_delete_selection` | function | `src/browser.c:433` | `int browser_url_bar_delete_selection(browser_state *bs)` |
| `browser_url_bar_extend_cursor` | function | `src/browser.c:496` | `browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)` |
| `browser_url_bar_insert` | function | `src/browser.c:443` | `browser_status browser_url_bar_insert(browser_state *bs, char c)` |
| `browser_url_bar_move_cursor` | function | `src/browser.c:489` | `browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)` |
| `browser_url_bar_select_all` | function | `src/browser.c:510` | `browser_status browser_url_bar_select_all(browser_state *bs)` |
| `browser_url_bar_selection` | function | `src/browser.c:422` | `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)` |
| `browser_url_bar_set_cursor` | function | `src/browser.c:502` | `browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)` |
| `clear_status` | function | `src/browser.c:30` | `static void clear_status(browser_state *bs)` |
| `cp1252_to_ucs` | function | `src/browser.c:134` | `static unsigned int cp1252_to_ucs(unsigned char c)` |
| `free_exceptions` | function | `src/browser.c:87` | `static void free_exceptions(browser_state *bs)` |
| `free_history` | function | `src/browser.c:35` | `static void free_history(browser_state *bs)` |
| `free_page` | function | `src/browser.c:20` | `static void free_page(browser_state *bs)` |
| `free_pending` | function | `src/browser.c:63` | `static void free_pending(browser_state *bs)` |
| `free_stash` | function | `src/browser.c:51` | `static void free_stash(browser_state *bs)` |
| `host_equal` | function | `src/browser.c:570` | `static int host_equal(const char *a, const char *b)` |
| `is_https_url` | function | `src/browser.c:96` | `static int is_https_url(const char *s)` |
| `is_local_path` | function | `src/browser.c:100` | `static int is_local_path(const char *s)` |
| `recoded` | function | `src/browser.c:674` | `static char *recoded(const char *s, int seal, browser_recode recode, void *ctx)` |
| `step_cursor` | function | `src/browser.c:482` | `static void step_cursor(browser_state *bs, long delta)` |
| `swap_entry` | function | `src/browser.c:688` | `static void swap_entry(char **e, int seal, browser_recode recode, void *ctx)` |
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
| `CLG_ENTRY_PRE` | macro | `src/cert_log.c:13` | `#define CLG_ENTRY_PRE` |
| `CLG_ENTRY_X509` | macro | `src/cert_log.c:12` | `#define CLG_ENTRY_X509` |
| `CLG_EXT_LEAF` | macro | `src/cert_log.c:14` | `#define CLG_EXT_LEAF` |
| `CLG_EXT_LEAF_LEN` | macro | `src/cert_log.c:15` | `#define CLG_EXT_LEAF_LEN` |
| `CLG_SHORT_S` | macro | `src/cert_log.c:11` | `#define CLG_SHORT_S` |
| `CLG_SKEW_MS` | macro | `src/cert_log.c:10` | `#define CLG_SKEW_MS` |
| `clg_check` | function | `src/cert_log.c:97` | `int clg_check(const SCT *sct, X509 *leaf, X509 *issuer, const clg_list *list, time_t now,        ...` |
| `clg_days_left` | function | `src/cert_log.c:171` | `int clg_days_left(const clg_list *list, time_t now)` |
| `clg_judge` | function | `src/cert_log.c:159` | `clg_verdict clg_judge(X509 *leaf, X509 *issuer, X509 *root, const STACK_OF(SCT) *scts,           ...` |
| `clg_policy` | function | `src/cert_log.c:146` | `int clg_policy(const clg_receipt *r, size_t n, int64_t lifetime_s)` |
| `counts` | function | `src/cert_log.c:122` | `static int counts(const clg_receipt *r, int embedded, int64_t made)` |
| `enough` | function | `src/cert_log.c:129` | `static int enough(const clg_receipt *r, size_t n, int embedded, size_t want)` |
| `feed` | function | `src/cert_log.c:55` | `static int feed(EVP_MD_CTX *c, uint64_t v, unsigned bytes)` |
| `is_public_root` | function | `src/cert_log.c:32` | `static int is_public_root(const X509 *root, const clg_list *list)` |
| `key_hash` | function | `src/cert_log.c:24` | `static int key_hash(const X509 *c, unsigned char out[SHA256_DIGEST_LENGTH])` |
| `lifetime` | function | `src/cert_log.c:152` | `static int64_t lifetime(const X509 *c)` |
| `log_of` | function | `src/cert_log.c:17` | `static const clg_log *log_of(const clg_list *list, const unsigned char *id)` |
| `made_at` | function | `src/cert_log.c:115` | `static int64_t made_at(const clg_receipt *r, size_t n)` |
| `names_leaf` | function | `src/cert_log.c:84` | `static int names_leaf(const SCT *sct)` |
| `precert_tbs` | function | `src/cert_log.c:41` | `static int precert_tbs(const X509 *leaf, unsigned char **der)` |
| `signature_holds` | function | `src/cert_log.c:62` | `static int signature_holds(const SCT *sct, const clg_log *log, const X509 *leaf, const X509 *issu...` |
| `clg_known` | function | `src/cert_log_known.c:1122` | `const clg_list *clg_known(void)` |
| `CST_FEATURE_STATUS` | macro | `src/cert_status.c:11` | `#define CST_FEATURE_STATUS` |
| `CST_SKEW_S` | macro | `src/cert_status.c:10` | `#define CST_SKEW_S` |
| `STACK_OF` | function | `src/cert_status.c:97` | `static const STACK_OF(SCT) *receipts(SSL *ssl)` |
| `about_leaf` | function | `src/cert_status.c:14` | `static int about_leaf(OCSP_SINGLERESP *one, const X509 *leaf, const X509 *issuer)` |
| `cst_install` | function | `src/cert_status.c:131` | `void cst_install(SSL_CTX *ctx, const clg_list *logs, cst_refusal *refused)` |
| `cst_judge` | function | `src/cert_status.c:50` | `cst_verdict cst_judge(const unsigned char *der, size_t n, X509 *leaf, STACK_OF(X509) *chain,     ...` |
| `cst_must_staple` | function | `src/cert_status.c:73` | `int cst_must_staple(const X509 *leaf)` |
| `cst_refuses` | function | `src/cert_status.c:83` | `int cst_refuses(cst_verdict v, int must_staple)` |
| `hidden` | function | `src/cert_status.c:106` | `static int hidden(SSL *ssl, X509 *leaf, STACK_OF(X509) *chain)` |
| `judge_basic` | function | `src/cert_status.c:38` | `static cst_verdict judge_basic(OCSP_BASICRESP *bs, const X509 *leaf, const X509 *issuer, time_t now)` |
| `judge_one` | function | `src/cert_status.c:27` | `static cst_verdict judge_one(OCSP_SINGLERESP *one, time_t now)` |
| `list_slot` | function | `src/cert_status.c:90` | `static int list_slot(void)` |
| `make_slot` | function | `src/cert_status.c:89` | `static void make_slot(void)` |
| `on_status` | function | `src/cert_status.c:116` | `static int on_status(SSL *ssl, void *arg)` |
| `CHL_ID_INSET` | macro | `src/chrome_layout.c:13` | `#define CHL_ID_INSET` |
| `CHL_TAB_CLOSE_INSET` | macro | `src/chrome_layout.c:9` | `#define CHL_TAB_CLOSE_INSET` |
| `CHL_URL_GAP` | macro | `src/chrome_layout.c:11` | `#define CHL_URL_GAP` |
| `CHL_WIDTH_MAX` | macro | `src/chrome_layout.c:15` | `#define CHL_WIDTH_MAX` |
| `chl_compute` | function | `src/chrome_layout.c:38` | `chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)` |
| `chl_findbar_compute` | function | `src/chrome_layout.c:316` | `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)` |
| `chl_findbar_hit` | function | `src/chrome_layout.c:352` | `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)` |
| `chl_hide` | function | `src/chrome_layout.c:165` | `void chl_hide(chl_layout *l)` |
| `chl_hit` | function | `src/chrome_layout.c:172` | `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)` |
| `chl_identity_label` | function | `src/chrome_layout.c:299` | `const char *chl_identity_label(chl_identity id)` |
| `chl_identity_of` | function | `src/chrome_layout.c:275` | `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,                ...` |
| `chl_move_index` | function | `src/chrome_layout.c:222` | `int chl_move_index(int i, int from, int to)` |
| `chl_rect_has` | function | `src/chrome_layout.c:26` | `int chl_rect_has(chl_rect r, double x, double y)` |
| `chl_set_actions` | function | `src/chrome_layout.c:121` | `void chl_set_actions(chl_layout *l, int n)` |
| `chl_set_offer` | function | `src/chrome_layout.c:138` | `void chl_set_offer(chl_layout *l, int on)` |
| `chl_tab_close_rect` | function | `src/chrome_layout.c:155` | `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)` |
| `chl_tab_drop_index` | function | `src/chrome_layout.c:212` | `int chl_tab_drop_index(const chl_layout *l, double x)` |
| `chl_tab_fallback_title` | function | `src/chrome_layout.c:364` | `void chl_tab_fallback_title(const char *url, char *out, size_t cap)` |
| `chl_tab_for_digit` | function | `src/chrome_layout.c:229` | `int chl_tab_for_digit(int digit, int tab_count)` |
| `chl_tab_rect` | function | `src/chrome_layout.c:145` | `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)` |
| `has_prefix_ci` | function | `src/chrome_layout.c:240` | `static int has_prefix_ci(const char *s, const char *prefix)` |
| `host_ends_with` | function | `src/chrome_layout.c:247` | `static int host_ends_with(const char *h, size_t n, const char *suffix)` |
| `lower` | function | `src/chrome_layout.c:237` | `static int lower(int c)` |
| `place_star` | function | `src/chrome_layout.c:31` | `static void place_star(chl_layout *l)` |
| `rect` | function | `src/chrome_layout.c:17` | `static chl_rect rect(double x, double y, double w, double h)` |

Next: [SYMBOLS_p17.md](SYMBOLS_p17.md)
