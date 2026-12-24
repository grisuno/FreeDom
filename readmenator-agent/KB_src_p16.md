# Subsystem: src (page 16 of 19)
Previous: [KB_src_p15.md](KB_src_p15.md)

## src/settings_page.c
- Doc: flow: match(b, text); b->y += h; } static void shortcut(builder *b, const char *keys, const char...
- Layer: presentation
- Language: c
- Symbols:
  - `cat_info` (struct, line 31)
  - `builder` (struct, line 98)
  - `flow` (struct, line 228)
  - `x` (type_alias, line 228) `typedef struct flow { double x;`
  - `stp_cat_name` (function, line 45) `const char *stp_cat_name(stp_cat c)`
  - `stp_cat_title` (function, line 49) `const char *stp_cat_title(stp_cat c)`
  - `stp_list_file` (function, line 53) `const char *stp_list_file(stp_list l)`
  - `stp_cat_from_query` (function, line 57) `stp_cat stp_cat_from_query(const char *query)`
  - `stp_line_h` (function, line 69) `double stp_line_h(stp_font f)`
  - `stp_wrap` (function, line 78) `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len)`
  - `add` (function, line 114) `static stp_item *add(builder *b, stp_kind k, stp_act act, int arg, stp_rect r)`
  - `fold` (function, line 128) `static char fold(char c)`
  - `match` (function, line 130) `static void match(builder *b, const char *text)`
  - `height_of` (function, line 139) `static double height_of(const builder *b, const char *s, double w, stp_font f)`
  - `text_row` (function, line 149) `static void text_row(builder *b, stp_kind k, stp_font f, const char *text)`
  - `open_group` (function, line 159) `static void open_group(builder *b, const char *title, const char *hint)`
  - `close_group` (function, line 178) `static void close_group(builder *b)`
  - `choice` (function, line 194) `static void choice(builder *b, stp_kind k, stp_act act, int arg, int on, const char *label, const...`
  - `opt` (function, line 205) `static void opt(builder *b, stp_opt o, const char *label, const char *sub)`
  - `fact` (function, line 209) `static void fact(builder *b, const char *text)`
  - `shortcut` (function, line 218) `static void shortcut(builder *b, const char *keys, const char *what)`
  - `flow_open` (function, line 230) `static flow flow_open(builder *b)`
  - `flow_put` (function, line 235) `static stp_item *flow_put(builder *b, flow *f, stp_kind k, stp_act act, int arg, double w, const ...`
  - `flow_close` (function, line 246) `static void flow_close(builder *b)`
  - `button` (function, line 248) `static stp_item *button(builder *b, flow *f, stp_act act, int arg, const char *label)`
  - `field` (function, line 253) `static void field(builder *b, stp_field id, const char *label, const char *placeholder)`
  - `cat_general` (function, line 264) `static void cat_general(builder *b)`
  - `cat_sites` (function, line 299) `static void cat_sites(builder *b)`
  - `cat_privacy` (function, line 349) `static void cat_privacy(builder *b)`
  - `cat_network` (function, line 378) `static void cat_network(builder *b)`
  - `cat_identity` (function, line 392) `static void cat_identity(builder *b)`
  - `stp_store_url` (function, line 415) `const char *stp_store_url(int store)`
  - `cat_extensions` (function, line 423) `static void cat_extensions(builder *b)`
  - `cat_about` (function, line 461) `static void cat_about(builder *b)`
  - `build_cat` (function, line 486) `static void build_cat(builder *b, stp_cat c)`
  - `sane` (function, line 500) `static double sane(double v)`
  - `stp_build` (function, line 502) `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout ...`
  - `stp_hit` (function, line 549) `const stp_item *stp_hit(const stp_layout *l, double x, double y)`
  - `stp_step` (function, line 560) `int stp_step(const stp_layout *l, int from, int dir)`
  - `stp_find` (function, line 571) `int stp_find(const stp_layout *l, stp_act act, int arg)`
  - `PAD_PAGE` (macro, line 15) `#define PAD_PAGE`
  - `PAD_CARD` (macro, line 16) `#define PAD_CARD`
  - `PAD_CARD_Y` (macro, line 17) `#define PAD_CARD_Y`
  - `GAP_CARD` (macro, line 18) `#define GAP_CARD`
  - `ROW_PAD` (macro, line 19) `#define ROW_PAD`
  - `SWITCH_W` (macro, line 20) `#define SWITCH_W`
  - `RADIO_IND` (macro, line 21) `#define RADIO_IND`
  - `CTL_H` (macro, line 22) `#define CTL_H`
  - `CTL_GAP` (macro, line 23) `#define CTL_GAP`
  - `CTL_PAD` (macro, line 24) `#define CTL_PAD`
  - `HOST_H` (macro, line 25) `#define HOST_H`
  - `NAV_H` (macro, line 26) `#define NAV_H`
  - `NAV_PAD` (macro, line 27) `#define NAV_PAD`
  - `SEARCH_TOP` (macro, line 28) `#define SEARCH_TOP`
  - `MAX_SIZE` (macro, line 29) `#define MAX_SIZE`
- Depends on: `include/settings_page.h`, `include/utf8_step.h`

## src/sha2.c
- Doc: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a...
- Layer: utility
- Language: c
- Symbols:
  - `sha_digest_len` (function, line 12) `size_t sha_digest_len(sha_alg alg)`
  - `ieq` (function, line 22) `static int ieq(const char *a, const char *b)`
  - `sha_alg_from_name` (function, line 31) `int sha_alg_from_name(const char *name, sha_alg *out)`
  - `be32` (function, line 40) `static uint32_t be32(const uint8_t *p)`
  - `be64` (function, line 43) `static uint64_t be64(const uint8_t *p)`
  - `put32` (function, line 44) `static void put32(uint8_t *p, uint32_t v)`
  - `put64` (function, line 45) `static void put64(uint8_t *p, uint64_t v)`
  - `pad_tail` (function, line 49) `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl,
...`
  - `sha1_block` (function, line 61) `static void sha1_block(uint32_t h[5], const uint8_t *p)`
  - `sha256_block` (function, line 88) `static void sha256_block(uint32_t h[8], const uint8_t *p)`
  - `sha512_block` (function, line 131) `static void sha512_block(uint64_t h[8], const uint8_t *p)`
  - `sha_digest` (function, line 152) `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)`
  - `ROR32` (macro, line 8) `#define ROR32(x, n)`
  - `ROL32` (macro, line 9) `#define ROL32(x, n)`
  - `ROR64` (macro, line 10) `#define ROR64(x, n)`
- Depends on: `include/sha2.h`

## src/sheet_cache.c
- Doc: sheet_cache -- see include/sheet_cache.h and spec/sheet_cache.md.
- Layer: infrastructure
- Language: c
- Symbols:
  - `shc_query` (struct, line 12)
  - `shc_sheet` (struct, line 17)
  - `shc_cache` (struct, line 31)
  - `shc_probe` (struct, line 40)
  - `shc_probe_match` (function, line 48) `static int shc_probe_match(void *ctx, const struct css_sel *sel)`
  - `shc_queries_free` (function, line 68) `static void shc_queries_free(shc_query *q, size_t n)`
  - `shc_dup` (function, line 73) `static char *shc_dup(const char *src, size_t len)`
  - `shc_sheet_destroy` (function, line 82) `static void shc_sheet_destroy(shc_sheet *s)`
  - `shc_new` (function, line 91) `shc_cache *shc_new(size_t max_text_bytes)`
  - `shc_release` (function, line 98) `void shc_release(shc_sheet *s)`
  - `shc_free` (function, line 103) `void shc_free(shc_cache *c)`
  - `shc_css` (function, line 109) `const css_sheet *shc_css(const shc_sheet *s)`
  - `shc_current` (function, line 113) `const css_sheet *shc_current(const shc_cache *c)`
  - `shc_stats_get` (function, line 117) `void shc_stats_get(const shc_cache *c, shc_stats *out)`
  - `shc_key_matches` (function, line 123) `static int shc_key_matches(const shc_sheet *s, const shc_key *k)`
  - `shc_key_store` (function, line 145) `static int shc_key_store(shc_sheet *s, const shc_key *k)`
  - `shc_acquire` (function, line 169) `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)`
- Depends on: `include/css_select.h`, `include/freedom_config.h`, `include/sheet_cache.h`

## src/smooth_scroll.c
- Doc: smooth_scroll (sms_) -- spec/smooth_scroll.md.
- Layer: utility
- Language: c
- Symbols:
  - `sms_init` (function, line 7) `void sms_init(sms_state *s, double pos)`
  - `sms_jump` (function, line 15) `void sms_jump(sms_state *s, double pos)`
  - `sms_retarget` (function, line 21) `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms)`
  - `sms_sample` (function, line 35) `double sms_sample(sms_state *s, double now_ms)`
  - `sms_goal` (function, line 59) `double sms_goal(const sms_state *s)`
  - `sms_active` (function, line 64) `int sms_active(const sms_state *s)`
- Depends on: `include/smooth_scroll.h`

## src/style_set.c
- Doc: has_layer: #include <stdlib.h> #include <string.h> static uint64_t fnv1a(const char *s, size_t...
- Layer: utility
- Language: c
- Symbols:
  - `fnv1a` (function, line 7) `static uint64_t fnv1a(const char *s, size_t n)`
  - `lower_ascii` (function, line 13) `static int lower_ascii(int c)`
  - `has_layer` (function, line 18) `static int has_layer(const char *s, size_t n)`
  - `sts_keep_mask` (function, line 30) `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)`
- Depends on: `include/style_set.h`

## src/subreq_batch.c
- Doc: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- Layer: utility
- Language: c
- Symbols:
  - `sqb_job` (struct, line 11)
  - `sqb` (struct, line 24)
  - `dup_n` (function, line 38) `static char *dup_n(const char *s, size_t n)`
  - `res_clear` (function, line 47) `static void res_clear(sqb_res *r)`
  - `job_free` (function, line 52) `static void job_free(sqb_job *j)`
  - `batch_destroy` (function, line 59) `static void batch_destroy(sqb *b)`
  - `job_main` (function, line 66) `static void *job_main(void *arg)`
  - `sqb_new` (function, line 99) `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)`
  - `sqb_new_owned` (function, line 103) `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))`
  - `sqb_submit` (function, line 129) `int sqb_submit(sqb *b, int refused, const sqb_req *req)`
  - `sqb_count` (function, line 160) `size_t sqb_count(const sqb *b)`
  - `sqb_wait_all` (function, line 162) `void sqb_wait_all(sqb *b)`
  - `all_done_locked` (function, line 170) `static int all_done_locked(const sqb *b)`
  - `sqb_wait_ready` (function, line 175) `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)`
  - `sqb_remove` (function, line 197) `void sqb_remove(sqb *b, const size_t *idx, size_t k)`
  - `sqb_result` (function, line 219) `const sqb_res *sqb_result(const sqb *b, size_t i)`
  - `sqb_reset` (function, line 223) `void sqb_reset(sqb *b)`
  - `sqb_abandon` (function, line 230) `void sqb_abandon(sqb *b)`
  - `sqb_free` (function, line 253) `void sqb_free(sqb *b)`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
- Depends on: `include/subreq_batch.h`

## src/svg_paint.c
- Doc: svg_paint — Cairo back end for the shapes svg_render extracted.
- Layer: utility
- Language: c
- Symbols:
  - `svp_alpha` (function, line 31) `static double svp_alpha(int opacity, int paint_opacity)`
  - `svp_rect_path` (function, line 38) `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)`
  - `svp_shape_path` (function, line 73) `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)`
  - `svp_draw_text` (function, line 126) `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)`
  - `svp_draw` (function, line 139) `void svp_draw(cairo_t *cr, const sv_image *img,
              double x, double y, double w, doubl...`
  - `svp_draw_ex` (function, line 144) `void svp_draw_ex(cairo_t *cr, const sv_image *img,
                 double x, double y, double w,...`
  - `svp_clip` (function, line 151) `static void svp_clip(cairo_t *cr, const sv_image *img, int k)`
  - `svp_set_gradient` (function, line 174) `static int svp_set_gradient(cairo_t *cr, const sv_grad *g, int current_rgb, double alpha)`
  - `svp_set_paint` (function, line 203) `static int svp_set_paint(cairo_t *cr, const sv_image *img, int grad, int packed, int current_rgb,...`
  - `svp_draw_image` (function, line 214) `static void svp_draw_image(cairo_t *cr, const sv_shape *sh, svp_image_fn image, void *ctx)`
  - `svp_draw_images` (function, line 229) `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h,
  ...`
- Depends on: `include/css_color.h`, `include/freedom_config.h`, `include/svg_paint.h`

## src/svg_raster.c
- Doc: svg_raster -- SVG served as an image, rasterized inside the confined worker. spec/svg_raster.md.
- Layer: utility
- Language: c
- Symbols:
  - `sr_images` (struct, line 53)
  - `sr_ws` (function, line 15) `static int sr_ws(uint8_t c)`
  - `sr_skip_past` (function, line 19) `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)`
  - `sr_sniff` (function, line 26) `int sr_sniff(const uint8_t *bytes, size_t len)`
  - `sr_image_drop` (function, line 61) `static void sr_image_drop(sr_images *c)`
  - `sr_image` (function, line 67) `static cairo_surface_t *sr_image(void *vctx, const sv_shape *sh)`
  - `sr_rasterize` (function, line 93) `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)`
- Depends on: `include/data_url.h`, `include/svg_paint.h`, `include/svg_raster.h`, `include/svg_render.h`

## src/svg_render.c
- Doc: svg_render — inline <svg> markup -> a bounded list of geometric shapes.
- Layer: presentation
- Language: c
- Symbols:
  - `sv_attr` (struct, line 96)
  - `sv_span` (struct, line 176)
  - `sv_ctx` (struct, line 202)
  - `sv_rule` (struct, line 376)
  - `sv_sheet` (struct, line 384)
  - `sv_id` (struct, line 565)
  - `sv_parser` (struct, line 569)
  - `sv_tag` (struct, line 1117)
  - `stroke` (type_alias, line 202) `typedef struct sv_ctx { int fill, stroke;`
  - `r` (type_alias, line 383) `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];`
  - `sv_is_space` (function, line 26) `static int sv_is_space(char c)`
  - `sv_is_digit` (function, line 30) `static int sv_is_digit(char c)`
  - `sv_lower` (function, line 32) `static char sv_lower(char c)`
  - `sv_span_eq` (function, line 37) `static int sv_span_eq(const char *s, size_t n, const char *lit)`
  - `sv_sep` (function, line 87) `static void sv_sep(const char *s, size_t n, size_t *i)`
  - `sv_attr_get` (function, line 104) `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)`
  - `sv_attr_num` (function, line 113) `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)`
  - `sv_root_len` (function, line 136) `static double sv_root_len(const sv_attr *at, size_t nat, const char *name)`
  - `sv_paint` (function, line 155) `static int sv_paint(const char *v, size_t vlen, int dflt)`
  - `sv_url_ref` (function, line 179) `static sv_span sv_url_ref(const char *v, size_t n)`
  - `sv_mat_identity` (function, line 215) `static void sv_mat_identity(double *m)`
  - `sv_mat_mul` (function, line 220) `static void sv_mat_mul(const double *a, const double *b, double *out)`
  - `sv_parse_transform` (function, line 233) `static void sv_parse_transform(const char *s, size_t n, double *m)`
  - `sv_style_next` (function, line 292) `static int sv_style_next(const char *s, size_t n, size_t *i,
                         const char ...`
  - `sv_apply_prop` (function, line 318) `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,
                          const...`
  - `sv_ident_ch` (function, line 389) `static int sv_ident_ch(char c)`
  - `sv_rule_selector` (function, line 395) `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)`
  - `sv_sheet_parse` (function, line 419) `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)`
  - `sv_sheet_collect` (function, line 462) `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)`
  - `sv_has_token` (function, line 479) `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)`
  - `sv_rule_matches` (function, line 490) `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,
                       ...`
  - `sv_apply_decls` (function, line 510) `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)`
  - `sv_ctx_from_attrs` (function, line 522) `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,
                       ...`
  - `sv_ctx_from_inline_root` (function, line 551) `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)`
  - `sv_new_shape` (function, line 584) `static sv_shape *sv_new_shape(sv_parser *P, int kind, const sv_ctx *ctx)`
  - `sv_parse_points` (function, line 610) `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_new_seg` (function, line 630) `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)`
  - `sv_seg_move` (function, line 638) `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_line` (function, line 645) `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_cubic` (function, line 652) `static int sv_seg_cubic(sv_image *im, sv_shape *sh,
                        double x1, double y1,...`
  - `sv_arc_to_cubics` (function, line 666) `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,
                            double x0, do...`
  - `sv_flag` (function, line 744) `static int sv_flag(const char *s, size_t n, size_t *i, double *out)`
  - `sv_parse_path` (function, line 755) `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_scan_attrs` (function, line 923) `static void sv_scan_attrs(const char *s, size_t n, size_t *i,
                          sv_attr *...`
  - `sv_skip_subtree` (function, line 969) `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)`
  - `sv_collect_text` (function, line 1001) `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)`
  - `sv_fit` (function, line 1019) `void sv_fit(const sv_image *img, double dw, double dh,
            double *scale_x, double *scale...`
  - `sv_aspect` (function, line 1044) `static void sv_aspect(const sv_attr *at, size_t nat, sv_image *out)`
  - `sv_parse` (function, line 1073) `sv_status sv_parse(const char *markup, size_t len, sv_image *out)`
  - `sv_parse_ex` (function, line 1077) `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)`
  - `sv_parse_box` (function, line 1081) `sv_status sv_parse_box(const char *markup, size_t len, sv_image *out, int root_fill,
            ...`
  - `sv_viewbox` (function, line 1086) `static int sv_viewbox(const sv_attr *at, size_t nat, double v[4])`
  - `sv_index_ids` (function, line 1099) `static void sv_index_ids(sv_parser *P)`
  - `sv_read_tag` (function, line 1124) `static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t)`
  - `sv_find` (function, line 1135) `static int sv_find(sv_parser *P, sv_span ref, size_t *at, sv_tag *t)`
  - `sv_href` (function, line 1147) `static sv_span sv_href(const sv_tag *t)`
  - `sv_attr_len` (function, line 1155) `static double sv_attr_len(const sv_attr *at, size_t nat, const char *name, double dflt, double ref)`
  - `sv_vw` (function, line 1163) `static double sv_vw(const sv_image *im)`
  - `sv_vh` (function, line 1164) `static double sv_vh(const sv_image *im)`
  - `sv_stop_prop` (function, line 1166) `static void sv_stop_prop(sv_stop *st, const char *n, size_t nl, const char *v, size_t vl)`
  - `sv_stop_decls` (function, line 1179) `static void sv_stop_decls(sv_stop *st, const char *d, size_t dl)`
  - `sv_grad_stops` (function, line 1186) `static void sv_grad_stops(const sv_parser *P, const sv_tag *t, sv_grad *g)`
  - `sv_grad_read` (function, line 1215) `static void sv_grad_read(sv_parser *P, const sv_tag *t, sv_grad *g, int depth)`
  - `sv_grad_of` (function, line 1240) `static int sv_grad_of(sv_parser *P, sv_span ref)`
  - `sv_take_clip` (function, line 1273) `static void sv_take_clip(sv_parser *P, sv_ctx *ctx, int use_depth)`
  - `sv_use` (function, line 1304) `static void sv_use(sv_parser *P, const sv_tag *u, const sv_ctx *ctx, int use_depth)`
  - `sv_walk` (function, line 1316) `sv_walk(P, at, SV_WALK_ONE, (sv_span)`
  - `sv_walk` (function, line 1332) `static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,
         ...`
  - `sv_parse_root` (function, line 1535) `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,
    ...`
  - `sv_walk` (function, line 1575) `sv_walk(&P, 0, SV_WALK_ALL, (sv_span)`
  - `id` (function, line 370) `* one optional class and one optional id (comma lists split);`
  - `point` (function, line 834) `* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');`
  - `stack` (function, line 1339) `* be able to drive the C stack (spec 2, SV_MAX_DEPTH);`
  - `SV_MAX_ATTRS` (macro, line 101) `#define SV_MAX_ATTRS`
  - `SV_MAX_RULES` (macro, line 374) `#define SV_MAX_RULES`
- Depends on: `include/css_color.h`, `include/css_length.h`, `include/svg_render.h`

## src/tab.c
- Doc: tab_write_full: The buffered pipe I/O of the tab protocol.
- Layer: utility
- Language: c
- Symbols:
  - `tab_wflush` (function, line 19) `int tab_wflush(void)`
  - `tab_write_full` (function, line 30) `int tab_write_full(int fd, const void *buf, size_t n)`
  - `tab_read_full` (function, line 42) `int tab_read_full(int fd, void *buf, size_t n)`
  - `clip_pm_ok` (function, line 70) `static int clip_pm_ok(int32_t v)`
  - `rad_len_ok` (function, line 76) `static int rad_len_ok(int32_t v, int dflt)`
  - `parse_worker_fd` (function, line 87) `static int parse_worker_fd(const char *s, int *out)`
  - `tab_parse_worker_args` (function, line 99) `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
  - `tab_worker_dispatch` (function, line 109) `void tab_worker_dispatch(int argc, char **argv)`
  - `ignore_sigpipe` (function, line 119) `void ignore_sigpipe(void)`
  - `tab_refresh_alive` (function, line 126) `void tab_refresh_alive(tab *t)`
  - `read_motion` (function, line 145) `static int read_motion(int fd, cmo_table *t)`
  - `read_links` (function, line 162) `static int read_links(int fd, pv_links *l)`
  - `read_field` (function, line 189) `int read_field(int fd, char **out, size_t *out_len)`
  - `read_field_max` (function, line 191) `static int read_field_max(int fd, char **out, size_t *out_len, size_t max)`
  - `read_view` (function, line 204) `int read_view(int fd, pv_view **out)`
  - `read_view_raw` (function, line 212) `static int read_view_raw(int fd, pv_view **out)`
  - `read_console` (function, line 819) `int read_console(int fd, fb_buffer *out)`
  - `write_op` (function, line 857) `int write_op(tab *t, uint8_t op)`
  - `send_request` (function, line 864) `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)`
  - `io_failure` (function, line 874) `tab_status io_failure(tab *t)`
  - `lifeline_forked` (function, line 884) `static void lifeline_forked(void)`
  - `lifeline_open` (function, line 888) `static void lifeline_open(void)`
  - `lifeline_hold` (function, line 902) `static void lifeline_hold(void)`
  - `exec_worker_child` (function, line 917) `static void exec_worker_child(int rfd, int wfd)`
  - `spawn_worker` (function, line 944) `static tab_status spawn_worker(tab_spawned *sp)`
  - `reap_spawned` (function, line 975) `static void reap_spawned(const tab_spawned *sp, int kill_it)`
  - `adopt_worker` (function, line 984) `static tab_status adopt_worker(const tab_spawned *sp, tab **out)`
  - `tab_prewarm` (function, line 1006) `void tab_prewarm(void)`
  - `tab_prewarmed` (function, line 1012) `int tab_prewarmed(void)`
  - `tab_prewarmed_pid` (function, line 1019) `int tab_prewarmed_pid(void)`
  - `tab_shutdown_spare` (function, line 1026) `void tab_shutdown_spare(void)`
  - `tab_open` (function, line 1035) `tab_status tab_open(tab **out)`
  - `tab_set_live_frames` (function, line 1058) `void tab_set_live_frames(tab *t, int on)`
  - `tab_set_webgl` (function, line 1060) `int tab_set_webgl(tab *t, int on, const char *exe)`
  - `tab_set_text` (function, line 1079) `void tab_set_text(tab *t, tab_text_fn fn)`
  - `tab_set_media_decoder` (function, line 1083) `void tab_set_media_decoder(tab *t, tab_media_fn fn)`
  - `tab_set_mse` (function, line 1087) `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_fetcher` (function, line 1095) `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
  - `tab_retire_batch` (function, line 1101) `void tab_retire_batch(tab *t)`
  - `tab_set_async_fetcher` (function, line 1112) `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_css_sink` (function, line 1120) `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
  - `tab_set_op_net_budget_ms` (function, line 1126) `void tab_set_op_net_budget_ms(tab *t, int ms)`
  - `tab_set_net_allowed` (function, line 1130) `void tab_set_net_allowed(tab *t, int allowed)`
  - `tab_set_lazy_ticks` (function, line 1135) `void tab_set_lazy_ticks(tab *t, int on)`
  - `tab_page_keep_view` (function, line 1140) `void tab_page_keep_view(tab_page *prev, tab_page *next)`
  - `tab_set_css_allowed` (function, line 1151) `void tab_set_css_allowed(tab *t, int allowed)`
  - `tab_last_subreq_stats` (function, line 1156) `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
  - `tab_set_identity` (function, line 1161) `void tab_set_identity(tab *t, const char *serialized)`
  - `tab_set_has_opener` (function, line 1169) `void tab_set_has_opener(tab *t, int on)`
  - `tab_set_frame_id` (function, line 1173) `void tab_set_frame_id(tab *t, int id)`
  - `tab_set_frame_names` (function, line 1178) `void tab_set_frame_names(tab *t, const char *names)`
  - `tab_set_viewport_w` (function, line 1184) `void tab_set_viewport_w(tab *t, int px)`
  - `tab_set_viewport` (function, line 1189) `void tab_set_viewport(tab *t, int w, int h)`
  - `tab_set_extensions` (function, line 1193) `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)`
  - `tab_set_cookie_jar` (function, line 1204) `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn)`
  - `tab_subreq_permitted` (function, line 1206) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
  - `tab_report_response_headers` (function, line 1220) `void tab_report_response_headers(const char *lines)`
  - `tab_report_final_url` (function, line 1234) `void tab_report_final_url(const char *url)`
  - `tab_take_final_url` (function, line 1239) `char *tab_take_final_url(void)`
  - `tab_inflight_request_headers` (function, line 1245) `const char *tab_inflight_request_headers(void)`
  - `tab_write_reply` (function, line 1251) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...`
  - `tab_fetch_one` (function, line 1297) `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...`
  - `tab_read_subreq_fields` (function, line 1305) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...`
  - `tab_op_budget_us` (function, line 1316) `int64_t tab_op_budget_us(const tab *t)`
  - `tab_note_css_served` (function, line 1320) `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
  - `tab_serve_subreq` (function, line 1336) `int tab_serve_subreq(tab *t, int net_granted, int css_granted)`
  - `tab_net_fn_free` (function, line 1367) `void tab_net_fn_free(void *p)`
  - `tab_batch_fill` (function, line 1374) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`
  - `tests` (function, line 287) `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
  - `layout` (function, line 422) `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
  - `column` (function, line 433) `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
  - `fn` (function, line 1288) `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
- Depends on: `include/file_grant.h`, `include/gpu_proc.h`, `src/tab_internal.h`

## src/tab_child.c
- Doc: child_cq_width: pv_cq_src.width: the element's laid-out border-box width from the last geometry...
- Layer: utility
- Language: c
- Symbols:
  - `child_cq_width` (function, line 17) `static int child_cq_width(void *ctx, dom_node_id node)`
  - `child_cq` (function, line 31) `pv_cq_src *child_cq(child_state *cs)`
  - `child_sheets` (function, line 57) `shc_cache *child_sheets(child_state *cs)`
  - `child_state_now` (function, line 63) `static cch_state *child_state_now(child_state *cs)`
  - `child_state_serial` (function, line 67) `static unsigned child_state_serial(child_state *cs)`
  - `child_state_drawn` (function, line 72) `void child_state_drawn(child_state *cs, double ms)`
  - `child_state_stale` (function, line 78) `int child_state_stale(child_state *cs)`
  - `child_pointer_state` (function, line 86) `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)`
  - `child_reset_page` (function, line 103) `void child_reset_page(child_state *cs)`
  - `sig_mix` (function, line 142) `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
  - `computed_signature` (function, line 150) `static uint64_t computed_signature(dom_index *idx)`
  - `child_computed_style` (function, line 193) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...`
  - `net_reply_free` (function, line 297) `static void net_reply_free(net_reply *r)`
  - `child_write_subreq` (function, line 300) `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...`
  - `child_cookie_forget` (function, line 324) `void child_cookie_forget(child_state *cs)`
  - `child_cookie` (function, line 328) `const char *child_cookie(void *vctx, const char *set)`
  - `child_read_reply` (function, line 346) `static int child_read_reply(child_state *cs, net_reply *out)`
  - `child_fetch` (function, line 375) `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
  - `fd_read_io` (function, line 390) `static int fd_read_io(void *c, void *buf, size_t n)`
  - `fd_write_io` (function, line 391) `int fd_write_io(void *c, void *buf, size_t n)`
  - `child_text` (function, line 394) `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m...`
  - `child_media_frames` (function, line 415) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)`
  - `child_mse` (function, line 429) `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)`
  - `child_fetch_async` (function, line 463) `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...`
  - `child_net_drain` (function, line 479) `void child_net_drain(child_state *cs, int settle_ms)`
  - `child_start_parser_async` (function, line 525) `int child_start_parser_async(child_state *cs, const char *src)`
  - `prof_now_ms` (function, line 560) `double prof_now_ms(void)`
  - `prof_on` (function, line 565) `int prof_on(void)`
  - `prof_lap` (function, line 570) `void prof_lap(const char *what, double *t0)`
  - `run_js` (function, line 581) `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
  - `child_load` (function, line 608) `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
  - `write_field` (function, line 718) `static int write_field(int fd, const char *s)`
  - `write_links` (function, line 725) `static int write_links(int wfd, const pv_links *l)`
  - `write_motion` (function, line 739) `static int write_motion(int wfd, const cmo_table *t)`
  - `write_view` (function, line 748) `int write_view(int wfd, const pv_view *v)`
  - `write_view_raw` (function, line 760) `static int write_view_raw(int wfd, const pv_view *v)`
  - `FB_MAX_FILE_BYTES` (function, line 1190) `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
  - `budget_remaining_ms` (function, line 1220) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)`
  - `ctype_is_javascript` (function, line 1234) `int ctype_is_javascript(const char *ctype)`
  - `ctype_is_css` (function, line 1243) `int ctype_is_css(const char *ctype)`
  - `log_external_skip` (function, line 1251) `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...`
  - `run` (function, line 1264) `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`
  - `buffer` (function, line 679) `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `include/js_webauthn.h`, `src/tab_internal.h`

## src/tab_child_box.c
- Doc: edges_of: static int px_of(int v, int pm, int base) { if (v == CSS_LEN_UNSET || v ==...
- Layer: utility
- Language: c
- Symbols:
  - `cb_edges` (struct, line 16)
  - `bt` (type_alias, line 15) `typedef struct cb_edges { int ml, mr, pl, pr, pt, bl, br, bt;`
  - `px_of` (function, line 18) `static int px_of(int v, int pm, int base)`
  - `tag_is` (function, line 23) `static int tag_is(child_state *cs, dom_node_id h, const char *const *names, size_t n)`
  - `edges_of` (function, line 32) `static cb_edges edges_of(child_state *cs, dom_node_id h, const css_style *st, int base)`
  - `style_of` (function, line 53) `static int style_of(child_state *cs, dom_node_id h, css_style *st, char disp[32])`
  - `block_level` (function, line 60) `static int block_level(const char *d)`
  - `content_of` (function, line 65) `static void content_of(child_state *cs, dom_node_id h, const css_style *st, const jg_rect *r, int...`
  - `below_siblings` (function, line 74) `static int below_siblings(child_state *cs, dom_node_id parent, dom_node_id h, int top)`
  - `resolve` (function, line 84) `static int resolve(child_state *cs, dom_node_id h, jg_rect *out, int depth)`
  - `child_rect` (function, line 137) `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2])`
  - `_GNU_SOURCE` (macro, line 9) `#define _GNU_SOURCE`
  - `CB_DEPTH` (macro, line 13) `#define CB_DEPTH`
  - `CB_SIBLINGS` (macro, line 14) `#define CB_SIBLINGS`
- Depends on: `src/tab_internal.h`

## src/tab_child_css.c
- Doc: css_text_wrap: Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper.
- Layer: utility
- Language: c
- Symbols:
  - `css_text_put` (function, line 16) `static int css_text_put(css_text *t, const char *s, size_t n)`
  - `css_text_emit` (function, line 33) `static int css_text_emit(void *ctx, const char *s, size_t n)`
  - `css_text_wrap` (function, line 79) `static int css_text_wrap(css_text *t, const ci_import *cond)`
  - `sheet_expand` (function, line 108) `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...`
  - `extern_append` (function, line 158) `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)`
  - `extern_css_append` (function, line 174) `static void extern_css_append(child_state *cs, const css_text *t, const char *src)`
  - `sheet_text` (function, line 179) `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...`
  - `ext_css_first` (function, line 191) `static void ext_css_first(child_state *cs)`
  - `adopted_last` (function, line 201) `static void adopted_last(child_state *cs)`
  - `child_ext_css_compose` (function, line 223) `void child_ext_css_compose(child_state *cs)`
  - `links_compose` (function, line 231) `static void links_compose(child_state *cs)`
  - `links_scan` (function, line 262) `static int links_scan(child_state *cs)`
  - `inline_imports_fetch` (function, line 295) `static void inline_imports_fetch(child_state *cs)`
  - `sheet_keep_source` (function, line 321) `static void sheet_keep_source(child_state *cs, uint32_t id, const char *url, const char *body, si...`
  - `link_sheet` (function, line 334) `static int link_sheet(void *vctx, dom_node_id h, const char *set, size_t set_len, const char **te...`
  - `window` (function, line 357) `* the net window (cs->net_active). */
void child_fetch_stylesheets(child_state *cs)`
  - `child_links_free` (function, line 379) `void child_links_free(child_state *cs)`
  - `link_accept` (function, line 387) `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)`
  - `link_reply` (function, line 403) `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,
                   ...`
  - `child_links_install` (function, line 415) `int child_links_install(child_state *cs)`
  - `child_links_sync` (function, line 421) `void child_links_sync(child_state *cs)`
  - `child_user_css` (function, line 443) `void child_user_css(child_state *cs, const char *code, size_t n, int remove)`
  - `child_js_flush` (function, line 475) `void child_js_flush(child_state *cs)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `TAB_EXT_PATH_CAP` (macro, line 320) `#define TAB_EXT_PATH_CAP`
- Depends on: `include/data_url.h`, `include/js_adopt.h`, `include/js_link.h`, `include/json_lite.h`, `include/link_sheets.h`, `include/req_meta.h`, `src/tab_internal.h`


Next: [KB_src_p17.md](KB_src_p17.md)
