# Subsystem: src (page 2 of 22)
Previous: [KB_src.md](KB_src.md)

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
  - `browser_navigate` (function, line 295) `browser_status browser_navigate(browser_state *bs, const char *url)`
  - `browser_push_state` (function, line 327) `browser_status browser_push_state(browser_state *bs, const char *url)`
  - `browser_replace_state` (function, line 335) `browser_status browser_replace_state(browser_state *bs, const char *url)`
  - `browser_redirect_entry` (function, line 342) `browser_status browser_redirect_entry(browser_state *bs, const char *url)`
  - `browser_set_entry_scroll` (function, line 356) `void browser_set_entry_scroll(browser_state *bs, double scroll)`
  - `browser_entry_scroll` (function, line 361) `double browser_entry_scroll(const browser_state *bs)`
  - `browser_entry_doc` (function, line 366) `int browser_entry_doc(const browser_state *bs, size_t pos)`
  - `browser_doc_index` (function, line 371) `int browser_doc_index(const browser_state *bs)`
  - `browser_back` (function, line 381) `browser_status browser_back(browser_state *bs)`
  - `browser_forward` (function, line 395) `browser_status browser_forward(browser_state *bs)`
  - `browser_can_back` (function, line 409) `int browser_can_back(const browser_state *bs)`
  - `browser_can_forward` (function, line 413) `int browser_can_forward(const browser_state *bs)`
  - `browser_current_url` (function, line 417) `const char *browser_current_url(const browser_state *bs)`
  - `browser_url_bar_selection` (function, line 422) `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)`
  - `browser_url_bar_delete_selection` (function, line 433) `int browser_url_bar_delete_selection(browser_state *bs)`
  - `browser_url_bar_insert` (function, line 443) `browser_status browser_url_bar_insert(browser_state *bs, char c)`
  - `browser_url_bar_backspace` (function, line 458) `browser_status browser_url_bar_backspace(browser_state *bs)`
  - `browser_url_bar_delete` (function, line 471) `browser_status browser_url_bar_delete(browser_state *bs)`
  - `step_cursor` (function, line 482) `static void step_cursor(browser_state *bs, long delta)`
  - `browser_url_bar_move_cursor` (function, line 489) `browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)`
  - `browser_url_bar_extend_cursor` (function, line 496) `browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)`
  - `browser_url_bar_set_cursor` (function, line 502) `browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)`
  - `browser_url_bar_select_all` (function, line 510) `browser_status browser_url_bar_select_all(browser_state *bs)`
  - `browser_url_bar_clear` (function, line 517) `browser_status browser_url_bar_clear(browser_state *bs)`
  - `browser_set_page` (function, line 526) `browser_status browser_set_page(browser_state *bs, const char *title,
                           ...`
  - `browser_set_status` (function, line 548) `browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)`
  - `browser_status_text` (function, line 562) `const char *browser_status_text(const browser_state *bs, uint64_t now_ms)`
  - `host_equal` (function, line 570) `static int host_equal(const char *a, const char *b)`
  - `browser_is_exception` (function, line 581) `int browser_is_exception(const browser_state *bs, const char *host)`
  - `browser_add_exception` (function, line 589) `browser_status browser_add_exception(browser_state *bs, const char *host)`
  - `browser_closed_push` (function, line 607) `browser_status browser_closed_push(browser_closed *c, const char *url)`
  - `browser_closed_pop` (function, line 622) `int browser_closed_pop(browser_closed *c, char *out, size_t cap)`
  - `browser_commit_pending` (function, line 634) `void browser_commit_pending(browser_state *bs)`
  - `browser_abort_pending` (function, line 639) `int browser_abort_pending(browser_state *bs)`
  - `browser_has_pending` (function, line 669) `int browser_has_pending(const browser_state *bs)`
  - `recoded` (function, line 674) `static char *recoded(const char *s, int seal, browser_recode recode, void *ctx)`
  - `swap_entry` (function, line 688) `static void swap_entry(char **e, int seal, browser_recode recode, void *ctx)`
  - `browser_seal` (function, line 696) `void browser_seal(browser_state *bs, int seal, browser_recode recode, void *ctx)`
  - `browser_closed_seal` (function, line 710) `void browser_closed_seal(browser_closed *c, int seal, browser_recode recode, void *ctx)`
  - `_DEFAULT_SOURCE` (macro, line 7) `#define _DEFAULT_SOURCE`
  - `SEALED` (macro, line 379) `#define SEALED`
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

## src/canvas2d.c
- Doc: singular: Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE, where one...
- Layer: utility
- Language: c
- Symbols:
  - `c2d_style` (struct, line 21)
  - `c2d_state` (struct, line 27)
  - `c2d_canvas` (struct, line 44)
  - `kind` (type_alias, line 20) `typedef struct c2d_style { int kind;`
  - `m` (type_alias, line 26) `typedef struct c2d_state { cairo_matrix_t m;`
  - `fin` (function, line 72) `static int fin(double v)`
  - `clampc` (function, line 73) `static double clampc(double v)`
  - `cur` (function, line 76) `static c2d_state *cur(c2d_canvas *c)`
  - `ccur` (function, line 77) `static const c2d_state *ccur(const c2d_canvas *c)`
  - `style_drop` (function, line 79) `static void style_drop(c2d_style *s)`
  - `style_ref` (function, line 84) `static void style_ref(c2d_style *s)`
  - `state_init` (function, line 88) `static void state_init(c2d_state *s)`
  - `singular` (function, line 100) `static int singular(const cairo_matrix_t *m)`
  - `sync_matrix` (function, line 108) `static void sync_matrix(c2d_canvas *c)`
  - `destroy_cr` (function, line 114) `static void destroy_cr(c2d_canvas *c)`
  - `heal` (function, line 123) `static void heal(c2d_canvas *c)`
  - `reset_state` (function, line 131) `static void reset_state(c2d_canvas *c)`
  - `alloc_surface` (function, line 138) `static c2d_status alloc_surface(c2d_canvas *c, uint32_t w, uint32_t h)`
  - `c2d_new` (function, line 155) `c2d_status c2d_new(uint32_t w, uint32_t h, c2d_canvas **out)`
  - `c2d_free` (function, line 169) `void c2d_free(c2d_canvas *c)`
  - `c2d_resize` (function, line 177) `c2d_status c2d_resize(c2d_canvas *c, uint32_t w, uint32_t h)`
  - `c2d_width` (function, line 187) `uint32_t c2d_width(const c2d_canvas *c)`
  - `c2d_height` (function, line 188) `uint32_t c2d_height(const c2d_canvas *c)`
  - `c2d_save` (function, line 192) `void c2d_save(c2d_canvas *c)`
  - `c2d_restore` (function, line 202) `void c2d_restore(c2d_canvas *c)`
  - `c2d_set_transform` (function, line 212) `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)`
  - `c2d_transform` (function, line 218) `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)`
  - `c2d_get_transform` (function, line 229) `void c2d_get_transform(const c2d_canvas *c, double m[6])`
  - `c2d_set_global_alpha` (function, line 236) `void c2d_set_global_alpha(c2d_canvas *c, double a)`
  - `c2d_global_alpha` (function, line 240) `double c2d_global_alpha(const c2d_canvas *c)`
  - `c2d_set_composite` (function, line 242) `c2d_status c2d_set_composite(c2d_canvas *c, const char *op)`
  - `c2d_composite` (function, line 248) `const char *c2d_composite(const c2d_canvas *c)`
  - `c2d_set_line_width` (function, line 250) `void c2d_set_line_width(c2d_canvas *c, double w)`
  - `c2d_set_line_cap` (function, line 254) `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap)`
  - `c2d_set_line_join` (function, line 257) `void c2d_set_line_join(c2d_canvas *c, c2d_join join)`
  - `c2d_set_miter_limit` (function, line 260) `void c2d_set_miter_limit(c2d_canvas *c, double m)`
  - `c2d_set_dash` (function, line 265) `c2d_status c2d_set_dash(c2d_canvas *c, const double *seg, size_t n, double offset)`
  - `c2d_set_smoothing` (function, line 278) `void c2d_set_smoothing(c2d_canvas *c, int on)`
  - `c2d_set_color` (function, line 280) `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4])`
  - `c2d_set_gradient` (function, line 289) `c2d_status c2d_set_gradient(c2d_canvas *c, int which, int kind, const double geo[6],
            ...`
  - `c2d_set_none` (function, line 314) `void c2d_set_none(c2d_canvas *c, int which)`
  - `path_ok` (function, line 322) `static int path_ok(c2d_canvas *c)`
  - `c2d_begin_path` (function, line 324) `void c2d_begin_path(c2d_canvas *c)`
  - `c2d_move_to` (function, line 326) `void c2d_move_to(c2d_canvas *c, double x, double y)`
  - `ensure_sub` (function, line 333) `static void ensure_sub(c2d_canvas *c, double x, double y)`
  - `c2d_line_to` (function, line 337) `void c2d_line_to(c2d_canvas *c, double x, double y)`
  - `c2d_close_path` (function, line 345) `void c2d_close_path(c2d_canvas *c)`
  - `c2d_quad_to` (function, line 350) `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y)`
  - `c2d_bezier_to` (function, line 361) `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, doubl...`
  - `norm_sweep` (function, line 370) `static void norm_sweep(double *a0, double *a1, int ccw)`
  - `c2d_arc` (function, line 381) `c2d_status c2d_arc(c2d_canvas *c, double x, double y, double r, double a0, double a1, int ccw)`
  - `c2d_arc_to` (function, line 393) `c2d_status c2d_arc_to(c2d_canvas *c, double x1, double y1, double x2, double y2, double r)`
  - `c2d_ellipse` (function, line 426) `c2d_status c2d_ellipse(c2d_canvas *c, double x, double y, double rx, double ry, double rot,
     ...`
  - `c2d_rect` (function, line 445) `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h)`
  - `path_length` (function, line 454) `static double path_length(cairo_t *cr, double cap)`
  - `apply_line` (function, line 475) `static void apply_line(c2d_canvas *c)`
  - `set_source` (function, line 498) `static double set_source(c2d_canvas *c, int which)`
  - `paint_path` (function, line 511) `static void paint_path(c2d_canvas *c, int which, int evenodd)`
  - `c2d_fill` (function, line 540) `void c2d_fill(c2d_canvas *c, int evenodd)`
  - `c2d_stroke` (function, line 545) `void c2d_stroke(c2d_canvas *c)`
  - `c2d_clip` (function, line 550) `void c2d_clip(c2d_canvas *c, int evenodd)`
  - `c2d_is_point_in_path` (function, line 583) `int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd)`
  - `c2d_path_stash` (function, line 594) `void c2d_path_stash(c2d_canvas *c)`
  - `c2d_path_unstash` (function, line 601) `void c2d_path_unstash(c2d_canvas *c)`
  - `rect_op` (function, line 613) `static void rect_op(c2d_canvas *c, double x, double y, double w, double h, int mode)`
  - `c2d_fill_rect` (function, line 636) `void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h)`
  - `c2d_stroke_rect` (function, line 637) `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h)`
  - `c2d_clear_rect` (function, line 638) `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h)`
  - `c2d_draw_image` (function, line 642) `c2d_status c2d_draw_image(c2d_canvas *c, const uint8_t *argb, uint32_t w, uint32_t h,
           ...`
  - `c2d_get_image_data` (function, line 735) `c2d_status c2d_get_image_data(const c2d_canvas *c, int32_t x, int32_t y, uint32_t w, uint32_t h,
...`
  - `c2d_put_image_data` (function, line 765) `c2d_status c2d_put_image_data(c2d_canvas *c, const uint8_t *rgba, uint32_t w, uint32_t h,
       ...`
  - `c2d_pixels` (function, line 802) `const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride)`
  - `c2d_take_dirty` (function, line 814) `int c2d_take_dirty(c2d_canvas *c)`
  - `token_alpha` (function, line 825) `static double token_alpha(const char *s)`
  - `c2d_parse_color` (function, line 863) `int c2d_parse_color(const char *s, double rgba[4])`
  - `c2d_serialize_color` (function, line 885) `size_t c2d_serialize_color(const double rgba[4], char *out, size_t cap)`
  - `minutes` (function, line 559) `* of clips of huge curves ran the tessellator for minutes (fuzz-c2d). Past the bound the clip * becomes empty (fail...`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
  - `C2D_COORD_LIMIT` (macro, line 19) `#define C2D_COORD_LIMIT`
  - `NOPS` (macro, line 70) `#define NOPS`
- Depends on: `include/canvas2d.h`, `include/css_color.h`, `include/css_values.h`

## src/canvas_text.c
- Doc: canvas_text (cvt_) -- implementation.
- Layer: utility
- Language: c
- Symbols:
  - `face` (struct, line 23)
  - `query` (struct, line 33)
  - `pen` (struct, line 188)
  - `item` (struct, line 310)
  - `fallback` (type_alias, line 310) `typedef struct item { uint32_t off, len, cp, fallback;`
  - `add_families` (function, line 52) `static void add_families(FcPattern *pat, const char *list)`
  - `resolve` (function, line 68) `static int resolve(query *q)`
  - `ask` (function, line 108) `static query *ask(const char *family, int bold, int italic, uint32_t cp)`
  - `drop` (function, line 124) `static void drop(face *f)`
  - `set_weight` (function, line 133) `static void set_weight(face *f, double w)`
  - `open_face` (function, line 152) `static face *open_face(const query *q)`
  - `put` (function, line 195) `static void put(pen *w, int code, const FT_Vector *const *pt, int npt)`
  - `shut` (function, line 212) `static void shut(pen *w)`
  - `on_move` (function, line 213) `static int on_move(const FT_Vector *a, void *v)`
  - `on_line` (function, line 214) `static int on_line(const FT_Vector *a, void *v)`
  - `on_quad` (function, line 215) `static int on_quad(const FT_Vector *a, const FT_Vector *b, void *v)`
  - `on_cubic` (function, line 220) `static int on_cubic(const FT_Vector *a, const FT_Vector *b, const FT_Vector *c, void *v)`
  - `ink` (function, line 226) `static void ink(cvt_metrics *m, int *has, double l, double t, double r, double b)`
  - `glyph` (function, line 235) `static void glyph(face *f, const query *q, unsigned gid, double px, pen *w, cvt_metrics *m, int *...`
  - `run` (function, line 255) `static int run(const query *q, const cvt_req *rq, const char *text, size_t s, size_t n, hb_direct...`
  - `next_cp` (function, line 289) `static uint32_t next_cp(const char *s, size_t n, size_t *len)`
  - `sticks` (function, line 304) `static int sticks(uint32_t c)`
  - `dir_of` (function, line 316) `static signed char dir_of(uint32_t c)`
  - `neutral_script` (function, line 328) `static int neutral_script(hb_script_t s)`
  - `levels` (function, line 334) `static void levels(item *v, size_t n, int rtl)`
  - `flip` (function, line 352) `static void flip(item *v, size_t a, size_t b)`
  - `reorder` (function, line 357) `static void reorder(item *v, size_t n)`
  - `gather` (function, line 367) `static size_t gather(item *v, size_t n, const char *family, int bold, int italic)`
  - `cvt_layout` (function, line 399) `int cvt_layout(const cvt_req *rq, const char *family, const char *text, cvt_metrics *m, float **p...`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
  - `F26` (macro, line 20) `#define F26`
  - `SKEW` (macro, line 21) `#define SKEW`
- Depends on: `include/canvas_text.h`

## src/canvas_text_wire.c
- Doc: The bounds of canvas_text's wire, checked on both sides: no font library here.
- Layer: utility
- Language: c
- Symbols:
  - `cvt_req_ok` (function, line 6) `int cvt_req_ok(const cvt_req *q)`
  - `cvt_check` (function, line 11) `int cvt_check(const float *p, size_t n)`
- Depends on: `include/canvas_text.h`

## src/cert_log.c
- Doc: cert_log -- see include/cert_log.h and spec/cert_log.md.
- Layer: utility
- Language: c
- Symbols:
  - `log_of` (function, line 17) `static const clg_log *log_of(const clg_list *list, const unsigned char *id)`
  - `key_hash` (function, line 24) `static int key_hash(const X509 *c, unsigned char out[SHA256_DIGEST_LENGTH])`
  - `is_public_root` (function, line 32) `static int is_public_root(const X509 *root, const clg_list *list)`
  - `precert_tbs` (function, line 41) `static int precert_tbs(const X509 *leaf, unsigned char **der)`
  - `feed` (function, line 55) `static int feed(EVP_MD_CTX *c, uint64_t v, unsigned bytes)`
  - `signature_holds` (function, line 62) `static int signature_holds(const SCT *sct, const clg_log *log, const X509 *leaf, const X509 *issu...`
  - `names_leaf` (function, line 84) `static int names_leaf(const SCT *sct)`
  - `clg_check` (function, line 97) `int clg_check(const SCT *sct, X509 *leaf, X509 *issuer, const clg_list *list, time_t now,
       ...`
  - `made_at` (function, line 115) `static int64_t made_at(const clg_receipt *r, size_t n)`
  - `counts` (function, line 122) `static int counts(const clg_receipt *r, int embedded, int64_t made)`
  - `enough` (function, line 129) `static int enough(const clg_receipt *r, size_t n, int embedded, size_t want)`
  - `clg_policy` (function, line 146) `int clg_policy(const clg_receipt *r, size_t n, int64_t lifetime_s)`
  - `lifetime` (function, line 152) `static int64_t lifetime(const X509 *c)`
  - `clg_judge` (function, line 159) `clg_verdict clg_judge(X509 *leaf, X509 *issuer, X509 *root, const STACK_OF(SCT) *scts,
          ...`
  - `clg_days_left` (function, line 171) `int clg_days_left(const clg_list *list, time_t now)`
  - `CLG_SKEW_MS` (macro, line 10) `#define CLG_SKEW_MS`
  - `CLG_SHORT_S` (macro, line 11) `#define CLG_SHORT_S`
  - `CLG_ENTRY_X509` (macro, line 12) `#define CLG_ENTRY_X509`
  - `CLG_ENTRY_PRE` (macro, line 13) `#define CLG_ENTRY_PRE`
  - `CLG_EXT_LEAF` (macro, line 14) `#define CLG_EXT_LEAF`
  - `CLG_EXT_LEAF_LEN` (macro, line 15) `#define CLG_EXT_LEAF_LEN`
- Depends on: `include/cert_log.h`

## src/cert_log_known.c
- Doc: Generated by `make cert-logs` from Firefox's CTKnownLogs.h (MPL 2.0) and the public roots.
- Layer: utility
- Language: c
- Symbols:
  - `clg_known` (function, line 1122) `const clg_list *clg_known(void)`
- Depends on: `include/cert_log.h`

## src/cert_status.c
- Doc: cert_status -- see include/cert_status.h and spec/cert_status.md.
- Layer: utility
- Language: c
- Symbols:
  - `about_leaf` (function, line 14) `static int about_leaf(OCSP_SINGLERESP *one, const X509 *leaf, const X509 *issuer)`
  - `judge_one` (function, line 27) `static cst_verdict judge_one(OCSP_SINGLERESP *one, time_t now)`
  - `judge_basic` (function, line 38) `static cst_verdict judge_basic(OCSP_BASICRESP *bs, const X509 *leaf, const X509 *issuer, time_t now)`
  - `cst_judge` (function, line 50) `cst_verdict cst_judge(const unsigned char *der, size_t n, X509 *leaf, STACK_OF(X509) *chain,
    ...`
  - `cst_must_staple` (function, line 73) `int cst_must_staple(const X509 *leaf)`
  - `cst_refuses` (function, line 83) `int cst_refuses(cst_verdict v, int must_staple)`
  - `make_slot` (function, line 89) `static void make_slot(void)`
  - `list_slot` (function, line 90) `static int list_slot(void)`
  - `STACK_OF` (function, line 97) `static const STACK_OF(SCT) *receipts(SSL *ssl)`
  - `hidden` (function, line 106) `static int hidden(SSL *ssl, X509 *leaf, STACK_OF(X509) *chain)`
  - `on_status` (function, line 116) `static int on_status(SSL *ssl, void *arg)`
  - `cst_install` (function, line 131) `void cst_install(SSL_CTX *ctx, const clg_list *logs, cst_refusal *refused)`
  - `CST_SKEW_S` (macro, line 10) `#define CST_SKEW_S`
  - `CST_FEATURE_STATUS` (macro, line 11) `#define CST_FEATURE_STATUS`
- Depends on: `include/cert_status.h`

## src/chrome_layout.c
- Doc: chrome_layout -- browser chrome geometry + identity badge. spec/chrome_layout.md
- Layer: presentation
- Language: c
- Symbols:
  - `rect` (function, line 17) `static chl_rect rect(double x, double y, double w, double h)`
  - `chl_rect_has` (function, line 26) `int chl_rect_has(chl_rect r, double x, double y)`
  - `place_star` (function, line 31) `static void place_star(chl_layout *l)`
  - `chl_compute` (function, line 38) `chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)`
  - `chl_set_actions` (function, line 121) `void chl_set_actions(chl_layout *l, int n)`
  - `chl_set_offer` (function, line 138) `void chl_set_offer(chl_layout *l, int on)`
  - `chl_tab_rect` (function, line 145) `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)`
  - `chl_tab_close_rect` (function, line 155) `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)`
  - `chl_hide` (function, line 165) `void chl_hide(chl_layout *l)`
  - `chl_hit` (function, line 172) `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)`
  - `chl_tab_drop_index` (function, line 212) `int chl_tab_drop_index(const chl_layout *l, double x)`
  - `chl_move_index` (function, line 222) `int chl_move_index(int i, int from, int to)`
  - `chl_tab_for_digit` (function, line 229) `int chl_tab_for_digit(int digit, int tab_count)`
  - `lower` (function, line 237) `static int lower(int c)`
  - `has_prefix_ci` (function, line 240) `static int has_prefix_ci(const char *s, const char *prefix)`
  - `host_ends_with` (function, line 247) `static int host_ends_with(const char *h, size_t n, const char *suffix)`
  - `url_host` (function, line 257) `static size_t url_host(const char *rest, const char **out)`
  - `chl_identity_of` (function, line 275) `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,
               ...`
  - `chl_identity_label` (function, line 299) `const char *chl_identity_label(chl_identity id)`
  - `chl_findbar_compute` (function, line 316) `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)`
  - `chl_findbar_hit` (function, line 352) `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)`
  - `chl_tab_fallback_title` (function, line 364) `void chl_tab_fallback_title(const char *url, char *out, size_t cap)`
  - `CHL_TAB_CLOSE_INSET` (macro, line 9) `#define CHL_TAB_CLOSE_INSET`
  - `CHL_URL_GAP` (macro, line 11) `#define CHL_URL_GAP`
  - `CHL_ID_INSET` (macro, line 13) `#define CHL_ID_INSET`
  - `CHL_WIDTH_MAX` (macro, line 15) `#define CHL_WIDTH_MAX`
- Depends on: `include/chrome_layout.h`

## src/clip_shape.c
- Doc: clip_shape -- see include/clip_shape.h and spec/clip_shape.md.
- Layer: utility
- Language: c
- Symbols:
  - `blank` (function, line 12) `static int blank(char c)`
  - `token` (function, line 16) `static int token(const char **p, const char *e, char *out, size_t cap)`
  - `length` (function, line 32) `static int length(const char *t, csh_len *out)`
  - `radius` (function, line 47) `static int radius(const char *t, csh_side *side, csh_len *r)`
  - `place` (function, line 55) `static int place(const char *t, csh_len *out)`
  - `position` (function, line 65) `static int position(const char **p, const char *e, csh_shape *s)`
  - `round_shape` (function, line 97) `static int round_shape(const char *p, const char *e, csh_shape *s)`
  - `polygon` (function, line 112) `static int polygon(const char *p, const char *e, csh_shape *s)`
  - `four` (function, line 134) `static int four(const char *p, const char *e, int positive, csh_len out[4])`
  - `from_far` (function, line 149) `static csh_len from_far(csh_len v)`
  - `four_exact` (function, line 152) `static int four_exact(const char *p, const char *e, int edges, csh_len v[4])`
  - `rectangle` (function, line 164) `static int rectangle(const char *p, const char *e, char kind, csh_shape *s)`
  - `csh_parse` (function, line 201) `int csh_parse(const char *text, csh_shape *out)`
  - `used` (function, line 229) `static double used(csh_len v, double basis)`
  - `side` (function, line 231) `static double side(csh_side s, double at, double size)`
  - `csh_resolve` (function, line 236) `void csh_resolve(const csh_shape *s, double w, double h, csh_path *out)`
  - `csh_holds` (function, line 279) `int csh_holds(const csh_path *p, double x, double y)`
  - `csh_text_holds` (function, line 306) `int csh_text_holds(const char *text, double w, double h, double x, double y)`
  - `COORD_MAX` (macro, line 10) `#define COORD_MAX`
- Depends on: `include/clip_shape.h`, `include/css_box.h`, `include/css_length.h`

## src/compositor.c
- Doc: eff_z: Not a stacking context: a positioned box with z:auto still paints in the *...
- Layer: utility
- Language: c
- Symbols:
  - `cx_forms_stacking_context` (function, line 19) `int cx_forms_stacking_context(const cx_style *s)`
  - `cx_box_layer` (function, line 37) `cx_layer cx_box_layer(const cx_style *s)`
  - `eff_z` (function, line 53) `static int eff_z(const cx_item *it)`
  - `cx_item_compare` (function, line 57) `int cx_item_compare(const cx_item *a, const cx_item *b)`
  - `insertion` (function, line 72) `* falls back to insertion (correct, only slower). */
#define CX_RUN 16u
#define CX_BUF 1024u

sta...`
  - `cx_sort` (function, line 88) `void cx_sort(cx_item *items, size_t n)`
  - `cx_ink_reach` (function, line 106) `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset)`
  - `cx_span_visible` (function, line 123) `int cx_span_visible(double top, double h, double reach, double view_top, double view_h)`
  - `CX_RUN` (macro, line 73) `#define CX_RUN`
  - `CX_BUF` (macro, line 74) `#define CX_BUF`
- Depends on: `include/compositor.h`, `include/css.h`

## src/cookie.c
- Doc: domain_match: while (s.n > 0 && (s.p[0] == ' ' || s.p[0] == '\t')) { ++s.p; --s.n; } while (s.n...
- Layer: utility
- Language: c
- Symbols:
  - `lower` (function, line 11) `static char lower(char c)`
  - `ieq` (function, line 13) `static int ieq(ck_str a, const char *b, size_t n)`
  - `starts` (function, line 20) `static int starts(ck_str a, const char *lit, size_t n)`
  - `seq` (function, line 22) `static int seq(ck_str a, ck_str b)`
  - `trim` (function, line 24) `static ck_str trim(ck_str s)`
  - `clean` (function, line 30) `static int clean(ck_str s)`
  - `domain_match` (function, line 39) `static int domain_match(const char *host, ck_str domain)`
  - `is_ip` (function, line 45) `static int is_ip(const char *host)`
  - `public_suffix` (function, line 51) `static int public_suffix(ck_str d)`
  - `default_path` (function, line 59) `static ck_str default_path(const char *path)`
  - `ck_make` (function, line 68) `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int htt...`
  - `from_set` (function, line 93) `static int from_set(const char *set, const char *host, const char *path, long long now, int respo...`
  - `ck_from_script` (function, line 145) `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie ...`
  - `ck_from_response` (function, line 149) `int ck_from_response(const char *set, const char *host, const char *path, long long now, ck_cooki...`
  - `ck_parse_line` (function, line 153) `int ck_parse_line(const char *line, ck_cookie *out)`
  - `ck_line` (function, line 184) `size_t ck_line(const ck_cookie *c, char *out, size_t cap)`
  - `ck_applies` (function, line 196) `int ck_applies(const ck_cookie *c, const char *host, const char *path)`
  - `ck_expired` (function, line 206) `int ck_expired(const ck_cookie *c, long long now)`
  - `ck_same` (function, line 208) `int ck_same(const ck_cookie *a, const ck_cookie *b)`
  - `ck_shadowed` (function, line 212) `int ck_shadowed(const ck_cookie *c, const ck_cookie *old)`
  - `delimiter` (function, line 216) `static int delimiter(char c)`
  - `digits` (function, line 222) `static int digits(ck_str t, size_t lo, size_t hi, size_t *used)`
  - `hms` (function, line 231) `static int hms(ck_str t, int *h, int *m, int *s)`
  - `days_from_civil` (function, line 248) `static long long days_from_civil(long long y, int m, int d)`
  - `ck_date` (function, line 255) `long long ck_date(const char *s, size_t n)`
  - `ck_document` (function, line 283) `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long lo...`
  - `ck_clears` (function, line 312) `unsigned ck_clears(const char *headers)`
  - `IS` (macro, line 18) `#define IS(a, lit)`
- Depends on: `include/cookie.h`, `include/request_policy.h`

## src/cookie_jar.c
- Doc: --- ephemeral cookie jars (in-memory, zero persistence, Zero Knowledge) ---
- Layer: utility
- Language: c
- Symbols:
  - `jar_mark` (struct, line 22)
  - `cj_jar` (struct, line 23)
  - `site` (type_alias, line 23) `typedef struct cj_jar { char site[CJ_SITE_MAX];`
  - `cj_share_lock` (function, line 40) `static void cj_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
  - `cj_share_unlock` (function, line 46) `static void cj_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
  - `cj_url_parts` (function, line 53) `int cj_url_parts(const char *url, char *host, size_t hostsz,
                            char *pa...`
  - `cj_site` (function, line 69) `void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX])`
  - `share_new` (function, line 78) `static CURLSH *share_new(void)`
  - `marks_drop` (function, line 90) `static void marks_drop(cj_jar *j)`
  - `jar_slot` (function, line 98) `static cj_jar *jar_slot(void)`
  - `jar_of` (function, line 113) `static cj_jar *jar_of(const char *site)`
  - `jar_attach` (function, line 127) `static int jar_attach(CURL *h, const char *site)`
  - `mark_key` (function, line 136) `static int mark_key(const ck_cookie *c, char *out, size_t cap)`
  - `mark_find` (function, line 145) `static jar_mark *mark_find(cj_jar *j, const char *key)`
  - `mark_of` (function, line 150) `static ck_samesite mark_of(const char *site, const ck_cookie *c)`
  - `mark_set` (function, line 161) `static void mark_set(const char *site, const ck_cookie *c)`
  - `jar_open` (function, line 180) `static CURL *jar_open(const char *site)`
  - `jar_lines` (function, line 188) `static char **jar_lines(const char *site, size_t *n)`
  - `lines_free` (function, line 204) `static void lines_free(char **v, size_t n)`
  - `jar_put` (function, line 209) `static int jar_put(const char *site, const char *line)`
  - `sf_cookie_store` (function, line 217) `int sf_cookie_store(const char *line)`
  - `jar_lines_for` (function, line 227) `static char **jar_lines_for(const char *site, ck_samesite may, size_t *n, int *held)`
  - `cj_may_send` (function, line 242) `ck_samesite cj_may_send(const char *url, const char *top, const char *asker, const char *nav_from...`
  - `cj_foreign` (function, line 256) `int cj_foreign(const char *url, const char *top, const char *asker, int alone)`
  - `cj_attach` (function, line 267) `int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may)`
  - `cj_take` (function, line 280) `void cj_take(const char *jar, const char *url, const char *set_cookies, int how)`
  - `cj_forget` (function, line 293) `void cj_forget(const char *jar, const char *url)`
  - `cj_cookies` (function, line 310) `char *cj_cookies(const char *site, const char *url, int http_only, ck_samesite may)`
  - `sf_cookie_sent_for` (function, line 320) `size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz)`
  - `sf_document_cookie` (function, line 334) `char *sf_document_cookie(const char *url, const char *top, const char *set)`
  - `_POSIX_C_SOURCE` (macro, line 1) `#define _POSIX_C_SOURCE`
  - `CJ_JARS_MAX` (macro, line 20) `#define CJ_JARS_MAX`
  - `CJ_MARKS_MAX` (macro, line 21) `#define CJ_MARKS_MAX`
- Depends on: `include/cookie_jar.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`

## src/csp.c
- Layer: utility
- Language: c
- Symbols:
  - `sources_ok` (function, line 8) `static int sources_ok(span list)`
  - `policy_ok` (function, line 19) `static int policy_ok(span policy)`
  - `csp_inline_attr_ok` (function, line 25) `int csp_inline_attr_ok(const char *list, size_t n)`
  - `csp_headers_inline_attr_ok` (function, line 33) `int csp_headers_inline_attr_ok(const char *lines)`
- Depends on: `include/csp.h`, `src/csp_internal.h`

## src/csp_internal.h
- Doc: The tokens of a serialized policy, shared by csp.c and csp_match.c.
- Layer: utility
- Language: h
- Symbols:
  - `span` (struct, line 8)
  - `is_ws` (function, line 10) `static inline int is_ws(char c)`
  - `lower` (function, line 12) `static inline char lower(char c)`
  - `starts` (function, line 14) `static inline int starts(span s, const char *lit)`
  - `is` (function, line 22) `static inline int is(span s, const char *lit)`
  - `next_part` (function, line 25) `static inline int next_part(span *rest, char sep, span *out)`
  - `next_token` (function, line 35) `static inline int next_token(span *rest, span *out)`
  - `find_directive` (function, line 44) `static inline int find_directive(span policy, const char *const *names, span *out)`
  - `FREEDOM_CSP_INTERNAL_H` (macro, line 2) `#define FREEDOM_CSP_INTERNAL_H`
- Imported by: `src/csp.c`, `src/csp_match.c`, `src/frame_policy.c`, `src/sri.c`


Next: [KB_src_p3.md](KB_src_p3.md)
