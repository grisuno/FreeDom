# Symbols (page 23 of 34)
Previous: [SYMBOLS_p22.md](SYMBOLS_p22.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `RADIO_IND` | macro | `src/settings_page.c:21` | `#define RADIO_IND` |
| `ROW_PAD` | macro | `src/settings_page.c:19` | `#define ROW_PAD` |
| `SEARCH_TOP` | macro | `src/settings_page.c:28` | `#define SEARCH_TOP` |
| `SWITCH_W` | macro | `src/settings_page.c:20` | `#define SWITCH_W` |
| `add` | function | `src/settings_page.c:114` | `static stp_item *add(builder *b, stp_kind k, stp_act act, int arg, stp_rect r)` |
| `build_cat` | function | `src/settings_page.c:470` | `static void build_cat(builder *b, stp_cat c)` |
| `builder` | struct | `src/settings_page.c:98` | `` |
| `button` | function | `src/settings_page.c:248` | `static stp_item *button(builder *b, flow *f, stp_act act, int arg, const char *label)` |
| `cat_about` | function | `src/settings_page.c:445` | `static void cat_about(builder *b)` |
| `cat_extensions` | function | `src/settings_page.c:415` | `static void cat_extensions(builder *b)` |
| `cat_general` | function | `src/settings_page.c:264` | `static void cat_general(builder *b)` |
| `cat_identity` | function | `src/settings_page.c:392` | `static void cat_identity(builder *b)` |
| `cat_info` | struct | `src/settings_page.c:31` | `` |
| `cat_network` | function | `src/settings_page.c:378` | `static void cat_network(builder *b)` |
| `cat_privacy` | function | `src/settings_page.c:349` | `static void cat_privacy(builder *b)` |
| `cat_sites` | function | `src/settings_page.c:299` | `static void cat_sites(builder *b)` |
| `choice` | function | `src/settings_page.c:194` | `static void choice(builder *b, stp_kind k, stp_act act, int arg, int on, const char *label, const...` |
| `close_group` | function | `src/settings_page.c:178` | `static void close_group(builder *b)` |
| `fact` | function | `src/settings_page.c:209` | `static void fact(builder *b, const char *text)` |
| `field` | function | `src/settings_page.c:253` | `static void field(builder *b, stp_field id, const char *label, const char *placeholder)` |
| `flow` | struct | `src/settings_page.c:228` | `` |
| `flow_close` | function | `src/settings_page.c:246` | `static void flow_close(builder *b)` |
| `flow_open` | function | `src/settings_page.c:230` | `static flow flow_open(builder *b)` |
| `flow_put` | function | `src/settings_page.c:235` | `static stp_item *flow_put(builder *b, flow *f, stp_kind k, stp_act act, int arg, double w, const ...` |
| `fold` | function | `src/settings_page.c:128` | `static char fold(char c)` |
| `height_of` | function | `src/settings_page.c:139` | `static double height_of(const builder *b, const char *s, double w, stp_font f)` |
| `match` | function | `src/settings_page.c:130` | `static void match(builder *b, const char *text)` |
| `open_group` | function | `src/settings_page.c:159` | `static void open_group(builder *b, const char *title, const char *hint)` |
| `opt` | function | `src/settings_page.c:205` | `static void opt(builder *b, stp_opt o, const char *label, const char *sub)` |
| `sane` | function | `src/settings_page.c:484` | `static double sane(double v)` |
| `shortcut` | function | `src/settings_page.c:218` | `static void shortcut(builder *b, const char *keys, const char *what)` |
| `stp_build` | function | `src/settings_page.c:486` | `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout ...` |
| `stp_cat_from_query` | function | `src/settings_page.c:57` | `stp_cat stp_cat_from_query(const char *query)` |
| `stp_cat_name` | function | `src/settings_page.c:45` | `const char *stp_cat_name(stp_cat c)` |
| `stp_cat_title` | function | `src/settings_page.c:49` | `const char *stp_cat_title(stp_cat c)` |
| `stp_find` | function | `src/settings_page.c:555` | `int stp_find(const stp_layout *l, stp_act act, int arg)` |
| `stp_hit` | function | `src/settings_page.c:533` | `const stp_item *stp_hit(const stp_layout *l, double x, double y)` |
| `stp_line_h` | function | `src/settings_page.c:69` | `double stp_line_h(stp_font f)` |
| `stp_list_file` | function | `src/settings_page.c:53` | `const char *stp_list_file(stp_list l)` |
| `stp_step` | function | `src/settings_page.c:544` | `int stp_step(const stp_layout *l, int from, int dir)` |
| `stp_wrap` | function | `src/settings_page.c:78` | `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len)` |
| `text_row` | function | `src/settings_page.c:149` | `static void text_row(builder *b, stp_kind k, stp_font f, const char *text)` |
| `x` | type_alias | `src/settings_page.c:228` | `typedef struct flow { double x;` |
| `ROL32` | macro | `src/sha2.c:9` | `#define ROL32(x, n)` |
| `ROR32` | macro | `src/sha2.c:8` | `#define ROR32(x, n)` |
| `ROR64` | macro | `src/sha2.c:10` | `#define ROR64(x, n)` |
| `be32` | function | `src/sha2.c:40` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/sha2.c:43` | `static uint64_t be64(const uint8_t *p)` |
| `ieq` | function | `src/sha2.c:22` | `static int ieq(const char *a, const char *b)` |
| `pad_tail` | function | `src/sha2.c:49` | `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl, ...` |
| `put32` | function | `src/sha2.c:44` | `static void put32(uint8_t *p, uint32_t v)` |
| `put64` | function | `src/sha2.c:45` | `static void put64(uint8_t *p, uint64_t v)` |
| `sha1_block` | function | `src/sha2.c:61` | `static void sha1_block(uint32_t h[5], const uint8_t *p)` |
| `sha256_block` | function | `src/sha2.c:88` | `static void sha256_block(uint32_t h[8], const uint8_t *p)` |
| `sha512_block` | function | `src/sha2.c:131` | `static void sha512_block(uint64_t h[8], const uint8_t *p)` |
| `sha_alg_from_name` | function | `src/sha2.c:31` | `int sha_alg_from_name(const char *name, sha_alg *out)` |
| `sha_digest` | function | `src/sha2.c:152` | `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)` |
| `sha_digest_len` | function | `src/sha2.c:12` | `size_t sha_digest_len(sha_alg alg)` |
| `shc_acquire` | function | `src/sheet_cache.c:169` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)` |
| `shc_cache` | struct | `src/sheet_cache.c:31` | `` |
| `shc_css` | function | `src/sheet_cache.c:109` | `const css_sheet *shc_css(const shc_sheet *s)` |
| `shc_current` | function | `src/sheet_cache.c:113` | `const css_sheet *shc_current(const shc_cache *c)` |
| `shc_dup` | function | `src/sheet_cache.c:73` | `static char *shc_dup(const char *src, size_t len)` |
| `shc_free` | function | `src/sheet_cache.c:103` | `void shc_free(shc_cache *c)` |
| `shc_key_matches` | function | `src/sheet_cache.c:123` | `static int shc_key_matches(const shc_sheet *s, const shc_key *k)` |
| `shc_key_store` | function | `src/sheet_cache.c:145` | `static int shc_key_store(shc_sheet *s, const shc_key *k)` |
| `shc_new` | function | `src/sheet_cache.c:91` | `shc_cache *shc_new(size_t max_text_bytes)` |
| `shc_probe` | struct | `src/sheet_cache.c:40` | `` |
| `shc_probe_match` | function | `src/sheet_cache.c:48` | `static int shc_probe_match(void *ctx, const struct css_sel *sel)` |
| `shc_queries_free` | function | `src/sheet_cache.c:68` | `static void shc_queries_free(shc_query *q, size_t n)` |
| `shc_query` | struct | `src/sheet_cache.c:12` | `` |
| `shc_release` | function | `src/sheet_cache.c:98` | `void shc_release(shc_sheet *s)` |
| `shc_sheet` | struct | `src/sheet_cache.c:17` | `` |
| `shc_sheet_destroy` | function | `src/sheet_cache.c:82` | `static void shc_sheet_destroy(shc_sheet *s)` |
| `shc_stats_get` | function | `src/sheet_cache.c:117` | `void shc_stats_get(const shc_cache *c, shc_stats *out)` |
| `sms_active` | function | `src/smooth_scroll.c:64` | `int sms_active(const sms_state *s)` |
| `sms_goal` | function | `src/smooth_scroll.c:59` | `double sms_goal(const sms_state *s)` |
| `sms_init` | function | `src/smooth_scroll.c:7` | `void sms_init(sms_state *s, double pos)` |
| `sms_jump` | function | `src/smooth_scroll.c:15` | `void sms_jump(sms_state *s, double pos)` |
| `sms_retarget` | function | `src/smooth_scroll.c:21` | `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms)` |
| `sms_sample` | function | `src/smooth_scroll.c:35` | `double sms_sample(sms_state *s, double now_ms)` |
| `fnv1a` | function | `src/style_set.c:7` | `static uint64_t fnv1a(const char *s, size_t n)` |
| `has_layer` | function | `src/style_set.c:18` | `static int has_layer(const char *s, size_t n)` |
| `lower_ascii` | function | `src/style_set.c:13` | `static int lower_ascii(int c)` |
| `sts_keep_mask` | function | `src/style_set.c:30` | `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)` |
| `_GNU_SOURCE` | macro | `src/subreq_batch.c:2` | `#define _GNU_SOURCE` |
| `all_done_locked` | function | `src/subreq_batch.c:170` | `static int all_done_locked(const sqb *b)` |
| `batch_destroy` | function | `src/subreq_batch.c:59` | `static void batch_destroy(sqb *b)` |
| `dup_n` | function | `src/subreq_batch.c:38` | `static char *dup_n(const char *s, size_t n)` |
| `job_free` | function | `src/subreq_batch.c:52` | `static void job_free(sqb_job *j)` |
| `job_main` | function | `src/subreq_batch.c:66` | `static void *job_main(void *arg)` |
| `res_clear` | function | `src/subreq_batch.c:47` | `static void res_clear(sqb_res *r)` |
| `sqb` | struct | `src/subreq_batch.c:24` | `` |
| `sqb_abandon` | function | `src/subreq_batch.c:230` | `void sqb_abandon(sqb *b)` |
| `sqb_count` | function | `src/subreq_batch.c:160` | `size_t sqb_count(const sqb *b)` |
| `sqb_free` | function | `src/subreq_batch.c:253` | `void sqb_free(sqb *b)` |
| `sqb_job` | struct | `src/subreq_batch.c:11` | `` |
| `sqb_new` | function | `src/subreq_batch.c:99` | `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)` |
| `sqb_new_owned` | function | `src/subreq_batch.c:103` | `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))` |
| `sqb_remove` | function | `src/subreq_batch.c:197` | `void sqb_remove(sqb *b, const size_t *idx, size_t k)` |
| `sqb_reset` | function | `src/subreq_batch.c:223` | `void sqb_reset(sqb *b)` |
| `sqb_result` | function | `src/subreq_batch.c:219` | `const sqb_res *sqb_result(const sqb *b, size_t i)` |
| `sqb_submit` | function | `src/subreq_batch.c:129` | `int sqb_submit(sqb *b, int refused, const sqb_req *req)` |
| `sqb_wait_all` | function | `src/subreq_batch.c:162` | `void sqb_wait_all(sqb *b)` |
| `sqb_wait_ready` | function | `src/subreq_batch.c:175` | `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)` |
| `svp_alpha` | function | `src/svg_paint.c:31` | `static double svp_alpha(int opacity, int paint_opacity)` |
| `svp_clip` | function | `src/svg_paint.c:151` | `static void svp_clip(cairo_t *cr, const sv_image *img, int k)` |
| `svp_draw` | function | `src/svg_paint.c:139` | `void svp_draw(cairo_t *cr, const sv_image *img,               double x, double y, double w, doubl...` |
| `svp_draw_ex` | function | `src/svg_paint.c:144` | `void svp_draw_ex(cairo_t *cr, const sv_image *img,                  double x, double y, double w,...` |
| `svp_draw_image` | function | `src/svg_paint.c:214` | `static void svp_draw_image(cairo_t *cr, const sv_shape *sh, svp_image_fn image, void *ctx)` |
| `svp_draw_images` | function | `src/svg_paint.c:229` | `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h,   ...` |
| `svp_draw_text` | function | `src/svg_paint.c:126` | `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)` |
| `svp_rect_path` | function | `src/svg_paint.c:38` | `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)` |
| `svp_set_gradient` | function | `src/svg_paint.c:174` | `static int svp_set_gradient(cairo_t *cr, const sv_grad *g, int current_rgb, double alpha)` |
| `svp_set_paint` | function | `src/svg_paint.c:203` | `static int svp_set_paint(cairo_t *cr, const sv_image *img, int grad, int packed, int current_rgb,...` |
| `svp_shape_path` | function | `src/svg_paint.c:73` | `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)` |
| `sr_image` | function | `src/svg_raster.c:67` | `static cairo_surface_t *sr_image(void *vctx, const sv_shape *sh)` |
| `sr_image_drop` | function | `src/svg_raster.c:61` | `static void sr_image_drop(sr_images *c)` |
| `sr_images` | struct | `src/svg_raster.c:53` | `` |
| `sr_rasterize` | function | `src/svg_raster.c:93` | `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `sr_skip_past` | function | `src/svg_raster.c:19` | `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)` |
| `sr_sniff` | function | `src/svg_raster.c:26` | `int sr_sniff(const uint8_t *bytes, size_t len)` |
| `sr_ws` | function | `src/svg_raster.c:15` | `static int sr_ws(uint8_t c)` |
| `SV_MAX_ATTRS` | macro | `src/svg_render.c:101` | `#define SV_MAX_ATTRS` |
| `SV_MAX_RULES` | macro | `src/svg_render.c:374` | `#define SV_MAX_RULES` |
| `id` | function | `src/svg_render.c:370` | `* one optional class and one optional id (comma lists split);` |
| `point` | function | `src/svg_render.c:834` | `* current point (SVG 8.3.6). */ int had = (prev == 'C' \|\| prev == 'c' \|\| prev == 'S' \|\| prev == 's');` |
| `r` | type_alias | `src/svg_render.c:383` | `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];` |
| `stack` | function | `src/svg_render.c:1339` | `* be able to drive the C stack (spec 2, SV_MAX_DEPTH);` |
| `stroke` | type_alias | `src/svg_render.c:202` | `typedef struct sv_ctx { int fill, stroke;` |
| `sv_apply_decls` | function | `src/svg_render.c:510` | `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)` |
| `sv_apply_prop` | function | `src/svg_render.c:318` | `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,                           const...` |
| `sv_arc_to_cubics` | function | `src/svg_render.c:666` | `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,                             double x0, do...` |
| `sv_aspect` | function | `src/svg_render.c:1044` | `static void sv_aspect(const sv_attr *at, size_t nat, sv_image *out)` |
| `sv_attr` | struct | `src/svg_render.c:96` | `` |
| `sv_attr_get` | function | `src/svg_render.c:104` | `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)` |
| `sv_attr_len` | function | `src/svg_render.c:1155` | `static double sv_attr_len(const sv_attr *at, size_t nat, const char *name, double dflt, double ref)` |
| `sv_attr_num` | function | `src/svg_render.c:113` | `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)` |
| `sv_collect_text` | function | `src/svg_render.c:1001` | `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)` |
| `sv_ctx` | struct | `src/svg_render.c:202` | `` |
| `sv_ctx_from_attrs` | function | `src/svg_render.c:522` | `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,                        ...` |
| `sv_ctx_from_inline_root` | function | `src/svg_render.c:551` | `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)` |
| `sv_find` | function | `src/svg_render.c:1135` | `static int sv_find(sv_parser *P, sv_span ref, size_t *at, sv_tag *t)` |
| `sv_fit` | function | `src/svg_render.c:1019` | `void sv_fit(const sv_image *img, double dw, double dh,             double *scale_x, double *scale...` |
| `sv_flag` | function | `src/svg_render.c:744` | `static int sv_flag(const char *s, size_t n, size_t *i, double *out)` |
| `sv_grad_of` | function | `src/svg_render.c:1240` | `static int sv_grad_of(sv_parser *P, sv_span ref)` |
| `sv_grad_read` | function | `src/svg_render.c:1215` | `static void sv_grad_read(sv_parser *P, const sv_tag *t, sv_grad *g, int depth)` |
| `sv_grad_stops` | function | `src/svg_render.c:1186` | `static void sv_grad_stops(const sv_parser *P, const sv_tag *t, sv_grad *g)` |
| `sv_has_token` | function | `src/svg_render.c:479` | `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)` |
| `sv_href` | function | `src/svg_render.c:1147` | `static sv_span sv_href(const sv_tag *t)` |
| `sv_id` | struct | `src/svg_render.c:565` | `` |
| `sv_ident_ch` | function | `src/svg_render.c:389` | `static int sv_ident_ch(char c)` |
| `sv_index_ids` | function | `src/svg_render.c:1099` | `static void sv_index_ids(sv_parser *P)` |
| `sv_is_digit` | function | `src/svg_render.c:30` | `static int sv_is_digit(char c)` |
| `sv_is_space` | function | `src/svg_render.c:26` | `static int sv_is_space(char c)` |
| `sv_lower` | function | `src/svg_render.c:32` | `static char sv_lower(char c)` |
| `sv_mat_identity` | function | `src/svg_render.c:215` | `static void sv_mat_identity(double *m)` |
| `sv_mat_mul` | function | `src/svg_render.c:220` | `static void sv_mat_mul(const double *a, const double *b, double *out)` |
| `sv_new_seg` | function | `src/svg_render.c:630` | `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)` |
| `sv_new_shape` | function | `src/svg_render.c:584` | `static sv_shape *sv_new_shape(sv_parser *P, int kind, const sv_ctx *ctx)` |
| `sv_paint` | function | `src/svg_render.c:155` | `static int sv_paint(const char *v, size_t vlen, int dflt)` |
| `sv_parse` | function | `src/svg_render.c:1073` | `sv_status sv_parse(const char *markup, size_t len, sv_image *out)` |
| `sv_parse_box` | function | `src/svg_render.c:1081` | `sv_status sv_parse_box(const char *markup, size_t len, sv_image *out, int root_fill,             ...` |
| `sv_parse_ex` | function | `src/svg_render.c:1077` | `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)` |
| `sv_parse_path` | function | `src/svg_render.c:755` | `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_points` | function | `src/svg_render.c:610` | `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_root` | function | `src/svg_render.c:1535` | `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,     ...` |
| `sv_parse_transform` | function | `src/svg_render.c:233` | `static void sv_parse_transform(const char *s, size_t n, double *m)` |
| `sv_parser` | struct | `src/svg_render.c:569` | `` |
| `sv_read_tag` | function | `src/svg_render.c:1124` | `static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t)` |
| `sv_root_len` | function | `src/svg_render.c:136` | `static double sv_root_len(const sv_attr *at, size_t nat, const char *name)` |
| `sv_rule` | struct | `src/svg_render.c:376` | `` |
| `sv_rule_matches` | function | `src/svg_render.c:490` | `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,                        ...` |
| `sv_rule_selector` | function | `src/svg_render.c:395` | `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)` |
| `sv_scan_attrs` | function | `src/svg_render.c:923` | `static void sv_scan_attrs(const char *s, size_t n, size_t *i,                           sv_attr *...` |
| `sv_seg_cubic` | function | `src/svg_render.c:652` | `static int sv_seg_cubic(sv_image *im, sv_shape *sh,                         double x1, double y1,...` |
| `sv_seg_line` | function | `src/svg_render.c:645` | `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_seg_move` | function | `src/svg_render.c:638` | `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_sep` | function | `src/svg_render.c:87` | `static void sv_sep(const char *s, size_t n, size_t *i)` |
| `sv_sheet` | struct | `src/svg_render.c:384` | `` |
| `sv_sheet_collect` | function | `src/svg_render.c:462` | `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)` |
| `sv_sheet_parse` | function | `src/svg_render.c:419` | `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)` |
| `sv_skip_subtree` | function | `src/svg_render.c:969` | `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)` |
| `sv_span` | struct | `src/svg_render.c:176` | `` |
| `sv_span_eq` | function | `src/svg_render.c:37` | `static int sv_span_eq(const char *s, size_t n, const char *lit)` |
| `sv_stop_decls` | function | `src/svg_render.c:1179` | `static void sv_stop_decls(sv_stop *st, const char *d, size_t dl)` |
| `sv_stop_prop` | function | `src/svg_render.c:1166` | `static void sv_stop_prop(sv_stop *st, const char *n, size_t nl, const char *v, size_t vl)` |
| `sv_style_next` | function | `src/svg_render.c:292` | `static int sv_style_next(const char *s, size_t n, size_t *i,                          const char ...` |
| `sv_tag` | struct | `src/svg_render.c:1117` | `` |
| `sv_take_clip` | function | `src/svg_render.c:1273` | `static void sv_take_clip(sv_parser *P, sv_ctx *ctx, int use_depth)` |
| `sv_url_ref` | function | `src/svg_render.c:179` | `static sv_span sv_url_ref(const char *v, size_t n)` |
| `sv_use` | function | `src/svg_render.c:1304` | `static void sv_use(sv_parser *P, const sv_tag *u, const sv_ctx *ctx, int use_depth)` |
| `sv_vh` | function | `src/svg_render.c:1164` | `static double sv_vh(const sv_image *im)` |
| `sv_viewbox` | function | `src/svg_render.c:1086` | `static int sv_viewbox(const sv_attr *at, size_t nat, double v[4])` |
| `sv_vw` | function | `src/svg_render.c:1163` | `static double sv_vw(const sv_image *im)` |
| `sv_walk` | function | `src/svg_render.c:1316` | `sv_walk(P, at, SV_WALK_ONE, (sv_span)` |
| `sv_walk` | function | `src/svg_render.c:1332` | `static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,          ...` |
| `sv_walk` | function | `src/svg_render.c:1575` | `sv_walk(&P, 0, SV_WALK_ALL, (sv_span)` |
| `_GNU_SOURCE` | macro | `src/tab.c:8` | `#define _GNU_SOURCE` |
| `adopt_worker` | function | `src/tab.c:984` | `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` |
| `clip_pm_ok` | function | `src/tab.c:69` | `static int clip_pm_ok(int32_t v)` |
| `column` | function | `src/tab.c:410` | `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...` |
| `exec_worker_child` | function | `src/tab.c:917` | `static void exec_worker_child(int rfd, int wfd)` |
| `fn` | function | `src/tab.c:1284` | `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);` |
| `ignore_sigpipe` | function | `src/tab.c:118` | `void ignore_sigpipe(void)` |
| `io_failure` | function | `src/tab.c:874` | `tab_status io_failure(tab *t)` |
| `layout` | function | `src/tab.c:399` | `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....` |
| `lifeline_forked` | function | `src/tab.c:884` | `static void lifeline_forked(void)` |
| `lifeline_hold` | function | `src/tab.c:902` | `static void lifeline_hold(void)` |
| `lifeline_open` | function | `src/tab.c:888` | `static void lifeline_open(void)` |
| `parse_worker_fd` | function | `src/tab.c:86` | `static int parse_worker_fd(const char *s, int *out)` |
| `rad_len_ok` | function | `src/tab.c:75` | `static int rad_len_ok(int32_t v, int dflt)` |
| `read_console` | function | `src/tab.c:819` | `int read_console(int fd, fb_buffer *out)` |
| `read_field` | function | `src/tab.c:168` | `int read_field(int fd, char **out, size_t *out_len)` |
| `read_links` | function | `src/tab.c:143` | `static int read_links(int fd, pv_links *l)` |
| `read_view` | function | `src/tab.c:181` | `int read_view(int fd, pv_view **out)` |
| `read_view_raw` | function | `src/tab.c:189` | `static int read_view_raw(int fd, pv_view **out)` |
| `reap_spawned` | function | `src/tab.c:975` | `static void reap_spawned(const tab_spawned *sp, int kill_it)` |
| `send_request` | function | `src/tab.c:864` | `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` |
| `spawn_worker` | function | `src/tab.c:944` | `static tab_status spawn_worker(tab_spawned *sp)` |
| `tab_batch_fill` | function | `src/tab.c:1368` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,      ...` |
| `tab_fetch_one` | function | `src/tab.c:1293` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...` |
| `tab_inflight_request_headers` | function | `src/tab.c:1241` | `const char *tab_inflight_request_headers(void)` |
| `tab_last_subreq_stats` | function | `src/tab.c:1152` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)` |
| `tab_net_fn_free` | function | `src/tab.c:1361` | `void tab_net_fn_free(void *p)` |
| `tab_note_css_served` | function | `src/tab.c:1316` | `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,  ...` |
| `tab_op_budget_us` | function | `src/tab.c:1312` | `int64_t tab_op_budget_us(const tab *t)` |
| `tab_open` | function | `src/tab.c:1035` | `tab_status tab_open(tab **out)` |
| `tab_page_keep_view` | function | `src/tab.c:1136` | `void tab_page_keep_view(tab_page *prev, tab_page *next)` |
| `tab_parse_worker_args` | function | `src/tab.c:98` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)` |
| `tab_prewarm` | function | `src/tab.c:1006` | `void tab_prewarm(void)` |
| `tab_prewarmed` | function | `src/tab.c:1012` | `int tab_prewarmed(void)` |
| `tab_prewarmed_pid` | function | `src/tab.c:1019` | `int tab_prewarmed_pid(void)` |
| `tab_read_full` | function | `src/tab.c:41` | `int tab_read_full(int fd, void *buf, size_t n)` |
| `tab_read_subreq_fields` | function | `src/tab.c:1301` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,         ...` |
| `tab_refresh_alive` | function | `src/tab.c:125` | `void tab_refresh_alive(tab *t)` |
| `tab_report_final_url` | function | `src/tab.c:1230` | `void tab_report_final_url(const char *url)` |
| `tab_report_response_headers` | function | `src/tab.c:1216` | `void tab_report_response_headers(const char *lines)` |
| `tab_retire_batch` | function | `src/tab.c:1097` | `void tab_retire_batch(tab *t)` |
| `tab_serve_subreq` | function | `src/tab.c:1332` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` |
| `tab_set_async_fetcher` | function | `src/tab.c:1108` | `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_cookie_jar` | function | `src/tab.c:1200` | `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn)` |
| `tab_set_css_allowed` | function | `src/tab.c:1147` | `void tab_set_css_allowed(tab *t, int allowed)` |
| `tab_set_css_sink` | function | `src/tab.c:1116` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)` |
| `tab_set_extensions` | function | `src/tab.c:1189` | `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)` |
| `tab_set_fetcher` | function | `src/tab.c:1091` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)` |
| `tab_set_frame_id` | function | `src/tab.c:1169` | `void tab_set_frame_id(tab *t, int id)` |
| `tab_set_frame_names` | function | `src/tab.c:1174` | `void tab_set_frame_names(tab *t, const char *names)` |
| `tab_set_has_opener` | function | `src/tab.c:1165` | `void tab_set_has_opener(tab *t, int on)` |
| `tab_set_identity` | function | `src/tab.c:1157` | `void tab_set_identity(tab *t, const char *serialized)` |
| `tab_set_lazy_ticks` | function | `src/tab.c:1131` | `void tab_set_lazy_ticks(tab *t, int on)` |
| `tab_set_live_frames` | function | `src/tab.c:1058` | `void tab_set_live_frames(tab *t, int on)` |
| `tab_set_media_decoder` | function | `src/tab.c:1079` | `void tab_set_media_decoder(tab *t, tab_media_fn fn)` |
| `tab_set_mse` | function | `src/tab.c:1083` | `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_net_allowed` | function | `src/tab.c:1126` | `void tab_set_net_allowed(tab *t, int allowed)` |
| `tab_set_op_net_budget_ms` | function | `src/tab.c:1122` | `void tab_set_op_net_budget_ms(tab *t, int ms)` |
| `tab_set_viewport` | function | `src/tab.c:1185` | `void tab_set_viewport(tab *t, int w, int h)` |
| `tab_set_viewport_w` | function | `src/tab.c:1180` | `void tab_set_viewport_w(tab *t, int px)` |
| `tab_set_webgl` | function | `src/tab.c:1060` | `int tab_set_webgl(tab *t, int on, const char *exe)` |
| `tab_shutdown_spare` | function | `src/tab.c:1026` | `void tab_shutdown_spare(void)` |
| `tab_subreq_permitted` | function | `src/tab.c:1202` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)` |
| `tab_take_final_url` | function | `src/tab.c:1235` | `char *tab_take_final_url(void)` |
| `tab_wflush` | function | `src/tab.c:18` | `int tab_wflush(void)` |
| `tab_worker_dispatch` | function | `src/tab.c:108` | `void tab_worker_dispatch(int argc, char **argv)` |
| `tab_write_full` | function | `src/tab.c:29` | `int tab_write_full(int fd, const void *buf, size_t n)` |
| `tab_write_reply` | function | `src/tab.c:1247` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,                  ...` |
| `tests` | function | `src/tab.c:264` | `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...` |
| `write_op` | function | `src/tab.c:857` | `int write_op(tab *t, uint8_t op)` |
| `FB_MAX_FILE_BYTES` | function | `src/tab_child.c:1183` | `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify  * the stream. ...` |
| `_GNU_SOURCE` | macro | `src/tab_child.c:6` | `#define _GNU_SOURCE` |
| `budget_remaining_ms` | function | `src/tab_child.c:1213` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` |
| `buffer` | function | `src/tab_child.c:635` | `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...` |
| `child_computed_style` | function | `src/tab_child.c:192` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,                          ...` |
| `child_cookie` | function | `src/tab_child.c:305` | `const char *child_cookie(void *vctx, const char *set)` |
| `child_cookie_forget` | function | `src/tab_child.c:301` | `void child_cookie_forget(child_state *cs)` |
| `child_cq` | function | `src/tab_child.c:31` | `pv_cq_src *child_cq(child_state *cs)` |
| `child_cq_width` | function | `src/tab_child.c:17` | `static int child_cq_width(void *ctx, dom_node_id node)` |
| `child_fetch` | function | `src/tab_child.c:352` | `int child_fetch(void *vctx, const char *method, const char *url,                        const cha...` |
| `child_fetch_async` | function | `src/tab_child.c:421` | `static int child_fetch_async(void *vctx, const char *method, const char *url,                    ...` |
| `child_load` | function | `src/tab_child.c:566` | `int child_load(child_state *cs, const char *html, size_t len, int run_js,                       i...` |
| `child_media_frames` | function | `src/tab_child.c:373` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` |
| `child_mse` | function | `src/tab_child.c:387` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)` |
| `child_net_drain` | function | `src/tab_child.c:437` | `void child_net_drain(child_state *cs, int settle_ms)` |
| `child_pointer_state` | function | `src/tab_child.c:86` | `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)` |
| `child_read_reply` | function | `src/tab_child.c:323` | `static int child_read_reply(child_state *cs, net_reply *out)` |
| `child_reset_page` | function | `src/tab_child.c:103` | `void child_reset_page(child_state *cs)` |
| `child_sheets` | function | `src/tab_child.c:57` | `shc_cache *child_sheets(child_state *cs)` |
| `child_start_parser_async` | function | `src/tab_child.c:483` | `int child_start_parser_async(child_state *cs, const char *src)` |
| `child_state_drawn` | function | `src/tab_child.c:72` | `void child_state_drawn(child_state *cs, double ms)` |
| `child_state_now` | function | `src/tab_child.c:63` | `static cch_state *child_state_now(child_state *cs)` |
| `child_state_serial` | function | `src/tab_child.c:67` | `static unsigned child_state_serial(child_state *cs)` |
| `child_state_stale` | function | `src/tab_child.c:78` | `int child_state_stale(child_state *cs)` |
| `child_write_subreq` | function | `src/tab_child.c:277` | `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url, ...` |
| `computed_signature` | function | `src/tab_child.c:149` | `static uint64_t computed_signature(dom_index *idx)` |
| `ctype_is_css` | function | `src/tab_child.c:1236` | `int ctype_is_css(const char *ctype)` |
| `ctype_is_javascript` | function | `src/tab_child.c:1227` | `int ctype_is_javascript(const char *ctype)` |
| `fd_read_io` | function | `src/tab_child.c:367` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `fd_write_io` | function | `src/tab_child.c:368` | `int fd_write_io(void *c, void *buf, size_t n)` |
| `log_external_skip` | function | `src/tab_child.c:1244` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why,                        ...` |
| `net_reply_free` | function | `src/tab_child.c:274` | `static void net_reply_free(net_reply *r)` |
| `prof_lap` | function | `src/tab_child.c:528` | `void prof_lap(const char *what, double *t0)` |
| `prof_now_ms` | function | `src/tab_child.c:518` | `double prof_now_ms(void)` |
| `prof_on` | function | `src/tab_child.c:523` | `int prof_on(void)` |
| `run` | function | `src/tab_child.c:1257` | `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).  * Call after every ...` |
| `run_js` | function | `src/tab_child.c:539` | `* regardless of run_js (a no-JS load simply never records a request). */ /* Installs the page-ind...` |
| `sig_mix` | function | `src/tab_child.c:141` | `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)` |
| `write_field` | function | `src/tab_child.c:674` | `static int write_field(int fd, const char *s)` |
| `write_links` | function | `src/tab_child.c:681` | `static int write_links(int wfd, const pv_links *l)` |
| `write_view` | function | `src/tab_child.c:695` | `int write_view(int wfd, const pv_view *v)` |
| `write_view_raw` | function | `src/tab_child.c:707` | `static int write_view_raw(int wfd, const pv_view *v)` |
| `TAB_EXT_PATH_CAP` | macro | `src/tab_child_css.c:320` | `#define TAB_EXT_PATH_CAP` |
| `_GNU_SOURCE` | macro | `src/tab_child_css.c:6` | `#define _GNU_SOURCE` |
| `adopted_last` | function | `src/tab_child_css.c:201` | `static void adopted_last(child_state *cs)` |
| `child_ext_css_compose` | function | `src/tab_child_css.c:223` | `void child_ext_css_compose(child_state *cs)` |
| `child_js_flush` | function | `src/tab_child_css.c:475` | `void child_js_flush(child_state *cs)` |
| `child_links_free` | function | `src/tab_child_css.c:379` | `void child_links_free(child_state *cs)` |
| `child_links_install` | function | `src/tab_child_css.c:415` | `int child_links_install(child_state *cs)` |
| `child_links_sync` | function | `src/tab_child_css.c:421` | `void child_links_sync(child_state *cs)` |
| `child_user_css` | function | `src/tab_child_css.c:443` | `void child_user_css(child_state *cs, const char *code, size_t n, int remove)` |
| `css_text_emit` | function | `src/tab_child_css.c:33` | `static int css_text_emit(void *ctx, const char *s, size_t n)` |
| `css_text_put` | function | `src/tab_child_css.c:16` | `static int css_text_put(css_text *t, const char *s, size_t n)` |
| `css_text_wrap` | function | `src/tab_child_css.c:79` | `static int css_text_wrap(css_text *t, const ci_import *cond)` |
| `ext_css_first` | function | `src/tab_child_css.c:191` | `static void ext_css_first(child_state *cs)` |
| `extern_append` | function | `src/tab_child_css.c:158` | `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)` |
| `extern_css_append` | function | `src/tab_child_css.c:174` | `static void extern_css_append(child_state *cs, const css_text *t, const char *src)` |
| `inline_imports_fetch` | function | `src/tab_child_css.c:295` | `static void inline_imports_fetch(child_state *cs)` |
| `link_accept` | function | `src/tab_child_css.c:387` | `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)` |
| `link_reply` | function | `src/tab_child_css.c:403` | `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,                    ...` |
| `link_sheet` | function | `src/tab_child_css.c:334` | `static int link_sheet(void *vctx, dom_node_id h, const char *set, size_t set_len, const char **te...` |
| `links_compose` | function | `src/tab_child_css.c:231` | `static void links_compose(child_state *cs)` |
| `links_scan` | function | `src/tab_child_css.c:262` | `static int links_scan(child_state *cs)` |
| `sheet_expand` | function | `src/tab_child_css.c:108` | `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,        ...` |
| `sheet_keep_source` | function | `src/tab_child_css.c:321` | `static void sheet_keep_source(child_state *cs, uint32_t id, const char *url, const char *body, si...` |
| `sheet_text` | function | `src/tab_child_css.c:179` | `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...` |
| `window` | function | `src/tab_child_css.c:357` | `* the net window (cs->net_active). */ void child_fetch_stylesheets(child_state *cs)` |
| `EPIPE` | function | `src/tab_child_ev.c:553` | `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();` |
| `_GNU_SOURCE` | macro | `src/tab_child_ev.c:6` | `#define _GNU_SOURCE` |
| `child_attach_canvases` | function | `src/tab_child_ev.c:471` | `void child_attach_canvases(js_context *js, pv_view *v)` |
| `child_frame_viewport` | function | `src/tab_child_ev.c:355` | `static void child_frame_viewport(child_state *cs)` |
| `child_handle_click` | function | `src/tab_child_ev.c:222` | `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_handle_decode_image` | function | `src/tab_child_ev.c:484` | `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)` |
| `child_handle_decode_image_data` | function | `src/tab_child_ev.c:511` | `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` |
| `child_handle_eval` | function | `src/tab_child_ev.c:429` | `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` |
| `child_handle_event` | function | `src/tab_child_ev.c:270` | `static void child_handle_event(int wfd, child_state *cs)` |
| `child_handle_geom` | function | `src/tab_child_ev.c:368` | `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` |
| `child_handle_mouse` | function | `src/tab_child_ev.c:316` | `static void child_handle_mouse(int wfd, child_state *cs)` |
| `child_handle_mutation` | function | `src/tab_child_ev.c:82` | `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,                         ...` |
| `child_handle_mutation_ex` | function | `src/tab_child_ev.c:99` | `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,                      ...` |
| `child_handle_submit` | function | `src/tab_child_ev.c:396` | `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_next_timer_ms` | function | `src/tab_child_ev.c:71` | `int32_t child_next_timer_ms(child_state *cs)` |
| `child_reply_after_event` | function | `src/tab_child_ev.c:92` | `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` |
| `depth` | function | `src/tab_child_ev.c:585` | `* defense in depth (seccomp already excludes open/socket/exec);` |
| `gen_session_key` | function | `src/tab_child_ev.c:531` | `static uint64_t gen_session_key(void)` |
| `geom_parent` | function | `src/tab_child_ev.c:349` | `static dom_node_id geom_parent(void *ctx, dom_node_id n)` |
| `here` | function | `src/tab_child_ev.c:140` | `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...` |
| `jx_port_deliver` | function | `src/tab_child_ev.c:654` | `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0                     && wlen > 2 && ...` |
| `navigation` | function | `src/tab_child_ev.c:228` | `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written  * befo...` |
| `tab_worker_run` | function | `src/tab_child_ev.c:551` | `void tab_worker_run(int rfd, int wfd)` |
| `tab_write_full` | function | `src/tab_child_ev.c:202` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `tzset` | function | `src/tab_child_ev.c:569` | `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);` |
| `write_opens` | function | `src/tab_child_ev.c:59` | `int write_opens(int wfd, child_state *cs)` |
| `write_storage` | function | `src/tab_child_ev.c:45` | `int write_storage(int wfd, child_state *cs)` |
| `write_ws` | function | `src/tab_child_ev.c:18` | `int write_ws(int wfd, child_state *cs)` |
| `EXT_USER_KEY` | macro | `src/tab_child_js.c:272` | `#define EXT_USER_KEY(ext, ord)` |
| `WHERE` | function | `src/tab_child_js.c:789` | `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...` |
| `_GNU_SOURCE` | macro | `src/tab_child_js.c:6` | `#define _GNU_SOURCE` |
| `autofocus_node` | function | `src/tab_child_js.c:111` | `static dom_node_id autofocus_node(const dom_index *idx)` |
| `buffer` | function | `src/tab_child_js.c:666` | `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...` |
| `child_ext_decode` | function | `src/tab_child_js.c:241` | `wx_item *child_ext_decode(child_state *cs, size_t *n)` |
| `child_ext_inject` | function | `src/tab_child_js.c:424` | `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len)` |
| `child_ext_run` | function | `src/tab_child_js.c:373` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)` |
| `child_handle_load` | function | `src/tab_child_js.c:458` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,                   ...` |
| `child_prescript_view` | function | `src/tab_child_js.c:187` | `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,              ...` |
| `child_send_preview` | function | `src/tab_child_js.c:219` | `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` |
| `content` | function | `src/tab_child_js.c:869` | `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...` |
| `does` | function | `src/tab_child_js.c:562` | `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);` |
| `ext_boot` | function | `src/tab_child_js.c:310` | `static void ext_boot(child_state *cs, uint16_t ext, int world, const char *what, char *src, size_...` |
| `ext_eval` | function | `src/tab_child_js.c:279` | `static void ext_eval(child_state *cs, uint16_t ext, int world, const char *what, const char *src,...` |
| `ext_eval_in` | function | `src/tab_child_js.c:283` | `static void ext_eval_in(child_state *cs, uint16_t ext, int world, uint32_t key, const char *what,...` |
| `ext_offer` | function | `src/tab_child_js.c:304` | `static int ext_offer(child_state *cs, uint16_t ext, char *chan)` |
| `ext_scripts` | function | `src/tab_child_js.c:349` | `static void ext_scripts(child_state *cs, const wx_item *it, size_t n, uint16_t ext, wx_run_at at,...` |
| `ext_settle` | function | `src/tab_child_js.c:297` | `static void ext_settle(child_state *cs)` |
| `ext_user_open` | function | `src/tab_child_js.c:335` | `static int ext_user_open(child_state *cs, uint16_t ext, uint32_t ord, const wx_item *it)` |
| `id` | type_alias | `src/tab_child_js.c:403` | `typedef struct inject_msg { uint64_t id;` |
| `inject_failed` | function | `src/tab_child_js.c:418` | `static void inject_failed(child_state *cs, uint16_t ext, uint64_t id)` |
| `inject_head` | function | `src/tab_child_js.c:407` | `static int inject_head(const char *d, size_t len, inject_msg *o)` |
| `inject_msg` | struct | `src/tab_child_js.c:404` | `` |
| `libraries` | function | `src/tab_child_js.c:593` | `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...` |
| `once` | function | `src/tab_child_js.c:937` | `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);` |
| `page` | function | `src/tab_child_js.c:877` | `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...` |
| `swap` | function | `src/tab_child_js.c:946` | `* display:none hiding an element via class swap (CSS, not      * DOM removal). */     if (ok && v...` |
| `tab_mod_fetch` | function | `src/tab_child_js.c:60` | `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` |
| `tab_mod_resolve` | function | `src/tab_child_js.c:30` | `static int tab_mod_resolve(void *host, const char *base, const char *spec,                       ...` |
| `tab_url_resolve` | function | `src/tab_child_js.c:16` | `int tab_url_resolve(void *ctx, const char *base, const char *ref,                     char *out, ...` |
| `tab_write_full` | function | `src/tab_child_js.c:962` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `write_history` | function | `src/tab_child_js.c:82` | `int write_history(int wfd, child_state *cs)` |
| `write_scroll` | function | `src/tab_child_js.c:129` | `int write_scroll(int wfd, child_state *cs)` |
| `by_handle` | function | `src/tab_child_point.c:13` | `static int by_handle(const void *a, const void *b)` |
| `child_elements_at` | function | `src/tab_child_point.c:55` | `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap)` |
| `has` | function | `src/tab_child_point.c:18` | `static int has(const dom_node_id *set, size_t n, dom_node_id h)` |
| `next_in` | function | `src/tab_child_point.c:23` | `static dom_node_id next_in(const dom_index *ix, const dom_node_id *set, size_t n, dom_node_id cur...` |
| `stack_inputs` | function | `src/tab_child_point.c:37` | `static void stack_inputs(child_state *cs, hs_elem *e)` |
| `FREEDOM_TAB_INTERNAL_H` | macro | `src/tab_internal.h:7` | `#define FREEDOM_TAB_INTERNAL_H` |
| `PV_MAX_CONTAINERS_WIRE` | macro | `src/tab_internal.h:115` | `#define PV_MAX_CONTAINERS_WIRE` |
| `TAB_ASYNC_THREADS` | macro | `src/tab_internal.h:167` | `#define TAB_ASYNC_THREADS` |
| `TAB_CANCEL_POLL_MS` | macro | `src/tab_internal.h:401` | `#define TAB_CANCEL_POLL_MS` |
| `TAB_CQ_REDERIVE_MAX` | macro | `src/tab_internal.h:293` | `#define TAB_CQ_REDERIVE_MAX` |
| `TAB_FRAME_OPENER_BIT` | macro | `src/tab_internal.h:143` | `#define TAB_FRAME_OPENER_BIT` |
| `TAB_IOBUF_BYTES` | macro | `src/tab_internal.h:72` | `#define TAB_IOBUF_BYTES` |
| `TAB_MAX_ASYNC_PENDING` | macro | `src/tab_internal.h:165` | `#define TAB_MAX_ASYNC_PENDING` |
| `TAB_MAX_BATCH_BYTES` | macro | `src/tab_internal.h:168` | `#define TAB_MAX_BATCH_BYTES` |
| `TAB_MAX_EXTERN_CSS` | macro | `src/tab_internal.h:188` | `#define TAB_MAX_EXTERN_CSS` |
| `TAB_MAX_GEOM_WORDS` | macro | `src/tab_internal.h:149` | `#define TAB_MAX_GEOM_WORDS` |
| `TAB_MAX_HIST_BYTES` | macro | `src/tab_internal.h:141` | `#define TAB_MAX_HIST_BYTES` |
| `TAB_MAX_HIST_OPS` | macro | `src/tab_internal.h:140` | `#define TAB_MAX_HIST_OPS` |
| `TAB_MAX_JS_JOBS` | macro | `src/tab_internal.h:174` | `#define TAB_MAX_JS_JOBS` |
| `TAB_MAX_NET_ROUNDS` | macro | `src/tab_internal.h:166` | `#define TAB_MAX_NET_ROUNDS` |
| `TAB_MAX_OPEN_BYTES` | macro | `src/tab_internal.h:146` | `#define TAB_MAX_OPEN_BYTES` |
| `TAB_MAX_RUNS` | macro | `src/tab_internal.h:111` | `#define TAB_MAX_RUNS` |
| `TAB_MAX_STORAGE` | macro | `src/tab_internal.h:136` | `#define TAB_MAX_STORAGE` |
| `TAB_MAX_SUBREQ` | macro | `src/tab_internal.h:172` | `#define TAB_MAX_SUBREQ` |
| `TAB_MAX_SUBRESOURCE` | macro | `src/tab_internal.h:173` | `#define TAB_MAX_SUBRESOURCE` |
| `TAB_MAX_URL` | macro | `src/tab_internal.h:118` | `#define TAB_MAX_URL` |
| `TAB_MAX_USER_CSS` | macro | `src/tab_internal.h:189` | `#define TAB_MAX_USER_CSS` |
| `TAB_MAX_WS_MSG` | macro | `src/tab_internal.h:132` | `#define TAB_MAX_WS_MSG` |
| `TAB_NET_FRAMES_BIT` | macro | `src/tab_internal.h:144` | `#define TAB_NET_FRAMES_BIT` |
| `TAB_NET_WEBGL_BIT` | macro | `src/tab_internal.h:145` | `#define TAB_NET_WEBGL_BIT` |
| `TAB_SCREEN_H` | macro | `src/tab_internal.h:99` | `#define TAB_SCREEN_H` |
| `TAB_SCREEN_W` | macro | `src/tab_internal.h:98` | `#define TAB_SCREEN_W` |
| `TAB_WIRE_A_N` | macro | `src/tab_internal.h:104` | `#define TAB_WIRE_A_N` |
| `TAB_WIRE_BOX_F_N` | macro | `src/tab_internal.h:106` | `#define TAB_WIRE_BOX_F_N` |
| `TAB_WIRE_B_N` | macro | `src/tab_internal.h:105` | `#define TAB_WIRE_B_N` |
| `TAB_WIRE_GRID_N` | macro | `src/tab_internal.h:107` | `#define TAB_WIRE_GRID_N` |
| `TAB_WIRE_HEAD_N` | macro | `src/tab_internal.h:103` | `#define TAB_WIRE_HEAD_N` |
| `budget_remaining_ms` | function | `src/tab_internal.h:445` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);` |
| `child_attach_canvases` | function | `src/tab_internal.h:489` | `void child_attach_canvases(js_context *js, pv_view *v);` |
| `child_computed` | function | `src/tab_internal.h:424` | `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` |
| `child_computed_style` | function | `src/tab_internal.h:421` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);` |
| `child_cookie` | function | `src/tab_internal.h:429` | `const char *child_cookie(void *vctx, const char *set);` |
| `child_cookie_forget` | function | `src/tab_internal.h:430` | `void child_cookie_forget(child_state *cs);` |
| `child_cq` | function | `src/tab_internal.h:411` | `pv_cq_src *child_cq(child_state *cs);` |
| `child_cq_geometry_changed` | function | `src/tab_internal.h:412` | `void child_cq_geometry_changed(child_state *cs);` |
| `child_elements_at` | function | `src/tab_internal.h:423` | `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);` |
| `child_ext_decode` | function | `src/tab_internal.h:468` | `wx_item *child_ext_decode(child_state *cs, size_t *n);` |
| `child_ext_inject` | function | `src/tab_internal.h:473` | `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);` |
| `child_ext_run` | function | `src/tab_internal.h:471` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` |
| `child_fetch` | function | `src/tab_internal.h:425` | `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...` |
| `child_fetch_stylesheets` | function | `src/tab_internal.h:451` | `void child_fetch_stylesheets(child_state *cs);` |
| `child_gl_exec` | function | `src/tab_internal.h:434` | `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);` |
| `child_handle_load` | function | `src/tab_internal.h:481` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...` |
| `child_js_flush` | function | `src/tab_internal.h:461` | `void child_js_flush(child_state *cs);` |
| `child_links_free` | function | `src/tab_internal.h:454` | `void child_links_free(child_state *cs);` |
| `child_links_install` | function | `src/tab_internal.h:452` | `int child_links_install(child_state *cs);` |
| `child_links_sync` | function | `src/tab_internal.h:453` | `void child_links_sync(child_state *cs);` |
| `child_load` | function | `src/tab_internal.h:441` | `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);` |
| `child_media_frames` | function | `src/tab_internal.h:432` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);` |
| `child_mse` | function | `src/tab_internal.h:433` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);` |
| `child_net_drain` | function | `src/tab_internal.h:435` | `void child_net_drain(child_state *cs, int settle_ms);` |
| `child_next_timer_ms` | function | `src/tab_internal.h:488` | `int32_t child_next_timer_ms(child_state *cs);` |
| `child_pointer_state` | function | `src/tab_internal.h:419` | `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);` |
| `child_prepare_js` | function | `src/tab_internal.h:440` | `void child_prepare_js(child_state *cs);` |
| `child_reset_page` | function | `src/tab_internal.h:420` | `void child_reset_page(child_state *cs);` |
| `child_scroll_margins` | function | `src/tab_internal.h:479` | `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);` |
| `child_sheets` | function | `src/tab_internal.h:413` | `shc_cache *child_sheets(child_state *cs);` |
| `child_start_parser_async` | function | `src/tab_internal.h:436` | `int child_start_parser_async(child_state *cs, const char *src);` |
| `child_state` | struct | `src/tab_internal.h:199` | `` |
| `child_state_drawn` | function | `src/tab_internal.h:415` | `void child_state_drawn(child_state *cs, double ms);` |
| `child_state_stale` | function | `src/tab_internal.h:417` | `int child_state_stale(child_state *cs);` |
| `child_user_css` | function | `src/tab_internal.h:464` | `void child_user_css(child_state *cs, const char *code, size_t n, int remove);` |
| `css_text` | struct | `src/tab_internal.h:193` | `` |
| `ctype_is_css` | function | `src/tab_internal.h:447` | `int ctype_is_css(const char *ctype);` |
| `ctype_is_javascript` | function | `src/tab_internal.h:446` | `int ctype_is_javascript(const char *ctype);` |
| `data_script` | function | `src/tab_internal.h:477` | `char *data_script(const char *url, size_t *len);` |
| `fd` | type_alias | `src/tab_internal.h:73` | `typedef struct tab_iobuf { int fd;` |
| `fd_write_io` | function | `src/tab_internal.h:431` | `int fd_write_io(void *c, void *buf, size_t n);` |
| `fetched` | function | `src/tab_internal.h:457` | `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...` |
| `fn` | type_alias | `src/tab_internal.h:398` | `typedef struct tab_net_fn { tab_fetch_fn fn;` |
| `ignore_sigpipe` | function | `src/tab_internal.h:491` | `void ignore_sigpipe(void);` |
| `inject_video_into_view` | function | `src/tab_internal.h:476` | `void inject_video_into_view(child_state *cs, pv_view **vp);` |
| `load` | function | `src/tab_internal.h:321` | `* subresource requests this load (set per page: host in allow.conf AND js.conf);` |
| `log_external_skip` | function | `src/tab_internal.h:474` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);` |
| `net_reply` | struct | `src/tab_internal.h:302` | `` |
| `prof_lap` | function | `src/tab_internal.h:439` | `void prof_lap(const char *what, double *t0);` |
| `prof_now_ms` | function | `src/tab_internal.h:437` | `double prof_now_ms(void);` |
| `prof_on` | function | `src/tab_internal.h:438` | `int prof_on(void);` |
| `read_console` | function | `src/tab_internal.h:495` | `int read_console(int fd, fb_buffer *out);` |
| `read_field` | function | `src/tab_internal.h:493` | `int read_field(int fd, char **out, size_t *out_len);` |
| `read_view` | function | `src/tab_internal.h:494` | `int read_view(int fd, pv_view **out);` |
| `status` | type_alias | `src/tab_internal.h:302` | `typedef struct net_reply { int32_t status;` |
| `tab` | struct | `src/tab_internal.h:314` | `` |
| `tab_batch_fill` | function | `src/tab_internal.h:514` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);` |
| `tab_fetch_one` | function | `src/tab_internal.h:506` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...` |
| `tab_fetch_with` | function | `src/tab_internal.h:503` | `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...` |

Next: [SYMBOLS_p24.md](SYMBOLS_p24.md)
