# API (page 16 of 33)
Previous: [API_p15.md](API_p15.md)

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

## src/canvas_text.c
Depends on: `include/canvas_text.h`
- `add_families` (function) `src/canvas_text.c:52` `static void add_families(FcPattern *pat, const char *list)`
- `resolve` (function) `src/canvas_text.c:68` `static int resolve(query *q)`
- `ask` (function) `src/canvas_text.c:108` `static query *ask(const char *family, int bold, int italic, uint32_t cp)`
- `drop` (function) `src/canvas_text.c:124` `static void drop(face *f)`
- `set_weight` (function) `src/canvas_text.c:133` `static void set_weight(face *f, double w)` -- free(old->file); old = (query){ .family = strdup(family), .bold = bold, .italic = italic, .cp = cp, .used =...
- `open_face` (function) `src/canvas_text.c:152` `static face *open_face(const query *q)`
- `put` (function) `src/canvas_text.c:195` `static void put(pen *w, int code, const FT_Vector *const *pt, int npt)`
- `shut` (function) `src/canvas_text.c:212` `static void shut(pen *w)`
- `on_move` (function) `src/canvas_text.c:213` `static int on_move(const FT_Vector *a, void *v)`
- `on_line` (function) `src/canvas_text.c:214` `static int on_line(const FT_Vector *a, void *v)`
- `on_quad` (function) `src/canvas_text.c:215` `static int on_quad(const FT_Vector *a, const FT_Vector *b, void *v)`
- `on_cubic` (function) `src/canvas_text.c:220` `static int on_cubic(const FT_Vector *a, const FT_Vector *b, const FT_Vector *c, void *v)`
- `ink` (function) `src/canvas_text.c:226` `static void ink(cvt_metrics *m, int *has, double l, double t, double r, double b)`
- `glyph` (function) `src/canvas_text.c:235` `static void glyph(face *f, const query *q, unsigned gid, double px, pen *w, cvt_metrics *m, int *...` -- const FT_Vector *p[3] = { a, b, c }; put(v, CVT_CUBIC, p, 3); return ((pen *)v)->bad; } static void ink(cvt_metrics...
- `run` (function) `src/canvas_text.c:255` `static int run(const query *q, const cvt_req *rq, const char *text, size_t s, size_t n, hb_direct...` -- if (q->bold && !q->is_bold && !f->var_bold) FT_Outline_Embolden(o, (FT_Pos)(px * F26 / FAUX_BOLD_DIV)); if...
- `next_cp` (function) `src/canvas_text.c:289` `static uint32_t next_cp(const char *s, size_t n, size_t *len)` -- if (ng > MAX_GLYPHS) rc = -1; for (unsigned i = 0; rc == 0 && i < ng; ++i) { double x0 = w->x; w->x +=...
- `sticks` (function) `src/canvas_text.c:304` `static int sticks(uint32_t c)` -- const unsigned char *u = (const unsigned char *)s; int k = u[0] < 0x80 ?
- `dir_of` (function) `src/canvas_text.c:316` `static signed char dir_of(uint32_t c)`
- `neutral_script` (function) `src/canvas_text.c:328` `static int neutral_script(hb_script_t s)`
- `levels` (function) `src/canvas_text.c:334` `static void levels(item *v, size_t n, int rtl)` -- Levels of UAX #9 without explicit embeddings: a number after rtl text is ltr inside it, and what * has no direction...
- `flip` (function) `src/canvas_text.c:352` `static void flip(item *v, size_t a, size_t b)`
- `reorder` (function) `src/canvas_text.c:357` `static void reorder(item *v, size_t n)` -- while (e < n && v[e].dir < 0) ++e; int l = i > 0 ? v[i - 1].dir != 0 : rtl, r = e < n ? v[e].dir != 0 : rtl, d = l...
- `gather` (function) `src/canvas_text.c:367` `static size_t gather(item *v, size_t n, const char *family, int bold, int italic)` -- while (a + 1 < b) { item t = v[a]; v[a++] = v[--b]; v[b] = t; } } /* UAX #9 L2 over whole runs. static void...
- `cvt_layout` (function) `src/canvas_text.c:399` `int cvt_layout(const cvt_req *rq, const char *family, const char *text, cvt_metrics *m, float **p...`

## src/canvas_text_wire.c
Depends on: `include/canvas_text.h`
- `cvt_req_ok` (function) `src/canvas_text_wire.c:6` `int cvt_req_ok(const cvt_req *q)`
- `cvt_check` (function) `src/canvas_text_wire.c:11` `int cvt_check(const float *p, size_t n)`

## src/cert_log.c
Depends on: `include/cert_log.h`
- `log_of` (function) `src/cert_log.c:17` `static const clg_log *log_of(const clg_list *list, const unsigned char *id)`
- `key_hash` (function) `src/cert_log.c:24` `static int key_hash(const X509 *c, unsigned char out[SHA256_DIGEST_LENGTH])` -- #define CLG_SKEW_MS     300000       /* clocks disagree a little #define CLG_SHORT_S     (180 * 86400LL) #define...
- `is_public_root` (function) `src/cert_log.c:32` `static int is_public_root(const X509 *root, const clg_list *list)`
- `precert_tbs` (function) `src/cert_log.c:41` `static int precert_tbs(const X509 *leaf, unsigned char **der)` -- int ok = n > 0 && SHA256(der, (size_t)n, out) != NULL; OPENSSL_free(der); return ok; } static int...
- `feed` (function) `src/cert_log.c:55` `static int feed(EVP_MD_CTX *c, uint64_t v, unsigned bytes)`
- `signature_holds` (function) `src/cert_log.c:62` `static int signature_holds(const SCT *sct, const clg_log *log, const X509 *leaf, const X509 *issu...` -- n = i2d_re_X509_tbs(c, der); } } X509_free(c); return n; } static int feed(EVP_MD_CTX *c, uint64_t v, unsigned...
- `names_leaf` (function) `src/cert_log.c:84` `static int names_leaf(const SCT *sct)`
- `clg_check` (function) `src/cert_log.c:97` `int clg_check(const SCT *sct, X509 *leaf, X509 *issuer, const clg_list *list, time_t now,
       ...`
- `made_at` (function) `src/cert_log.c:115` `static int64_t made_at(const clg_receipt *r, size_t n)` -- unsigned char *id = NULL; if (SCT_get0_log_id(sct, &id) != CLG_ID_LEN) return 0; const clg_log *log = log_of(list...
- `counts` (function) `src/cert_log.c:122` `static int counts(const clg_receipt *r, int embedded, int64_t made)`
- `enough` (function) `src/cert_log.c:129` `static int enough(const clg_receipt *r, size_t n, int embedded, size_t want)` -- static int64_t made_at(const clg_receipt *r, size_t n) { int64_t t = INT64_MAX; for (size_t i = 0; i < n; ++i) if...
- `clg_policy` (function) `src/cert_log.c:146` `int clg_policy(const clg_receipt *r, size_t n, int64_t lifetime_s)`
- `lifetime` (function) `src/cert_log.c:152` `static int64_t lifetime(const X509 *c)` -- if (seen) continue; if (logs++ == 0) { first_op = r[i].log->op; ops = 1; } else if (r[i].log->op != first_op) ops =...
- `clg_judge` (function) `src/cert_log.c:159` `clg_verdict clg_judge(X509 *leaf, X509 *issuer, X509 *root, const STACK_OF(SCT) *scts,
          ...`
- `clg_days_left` (function) `src/cert_log.c:171` `int clg_days_left(const clg_list *list, time_t now)`

## src/cert_log_known.c
Depends on: `include/cert_log.h`
- `clg_known` (function) `src/cert_log_known.c:1122` `const clg_list *clg_known(void)`

## src/cert_status.c
Depends on: `include/cert_status.h`
- `about_leaf` (function) `src/cert_status.c:14` `static int about_leaf(OCSP_SINGLERESP *one, const X509 *leaf, const X509 *issuer)` -- /* cert_status -- see include/cert_status.h and spec/cert_status.md. #include "cert_status.h" #include <stdint.h>...
- `judge_one` (function) `src/cert_status.c:27` `static cst_verdict judge_one(OCSP_SINGLERESP *one, time_t now)` -- /* 1 when the answer is about leaf, whatever digest the responder chose for the identifier. static int...
- `judge_basic` (function) `src/cert_status.c:38` `static cst_verdict judge_basic(OCSP_BASICRESP *bs, const X509 *leaf, const X509 *issuer, time_t now)` -- } /* A revocation holds for ever once made; a clean bill only between its two dates. static cst_verdict...
- `cst_judge` (function) `src/cert_status.c:50` `cst_verdict cst_judge(const unsigned char *der, size_t n, X509 *leaf, STACK_OF(X509) *chain,
    ...`
- `cst_must_staple` (function) `src/cert_status.c:73` `int cst_must_staple(const X509 *leaf)`
- `cst_refuses` (function) `src/cert_status.c:83` `int cst_refuses(cst_verdict v, int must_staple)`
- `make_slot` (function) `src/cert_status.c:89` `static void make_slot(void)`
- `list_slot` (function) `src/cert_status.c:90` `static int list_slot(void)`
- `STACK_OF` (function) `src/cert_status.c:97` `static const STACK_OF(SCT) *receipts(SSL *ssl)` -- Every receipt the server gave: certificate, connection and staple.
- `hidden` (function) `src/cert_status.c:106` `static int hidden(SSL *ssl, X509 *leaf, STACK_OF(X509) *chain)` -- 1 when a public authority's certificate lacks its receipts.
- `on_status` (function) `src/cert_status.c:116` `static int on_status(SSL *ssl, void *arg)` -- 1 when a public authority's certificate lacks its receipts.
- `cst_install` (function) `src/cert_status.c:131` `void cst_install(SSL_CTX *ctx, const clg_list *logs, cst_refusal *refused)`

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
- `chl_hide` (function) `src/chrome_layout.c:165` `void chl_hide(chl_layout *l)`
- `chl_hit` (function) `src/chrome_layout.c:172` `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)`
- `chl_tab_drop_index` (function) `src/chrome_layout.c:212` `int chl_tab_drop_index(const chl_layout *l, double x)`
- `chl_move_index` (function) `src/chrome_layout.c:222` `int chl_move_index(int i, int from, int to)`
- `chl_tab_for_digit` (function) `src/chrome_layout.c:229` `int chl_tab_for_digit(int digit, int tab_count)`
- `lower` (function) `src/chrome_layout.c:237` `static int lower(int c)`
- `has_prefix_ci` (function) `src/chrome_layout.c:240` `static int has_prefix_ci(const char *s, const char *prefix)` -- return i; } int chl_tab_for_digit(int digit, int tab_count) { if (tab_count < 1 || digit < 1 || digit > 9) return...
- `host_ends_with` (function) `src/chrome_layout.c:247` `static int host_ends_with(const char *h, size_t n, const char *suffix)` -- } /* --- identity badge --- static int lower(int c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; } /* 1 if...
- `url_host` (function) `src/chrome_layout.c:257` `static size_t url_host(const char *rest, const char **out)` -- Host of an authority-bearing URL after "scheme://": userinfo, port and one trailing * dot removed.
- `chl_identity_of` (function) `src/chrome_layout.c:275` `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,
               ...`
- `chl_identity_label` (function) `src/chrome_layout.c:299` `const char *chl_identity_label(chl_identity id)`
- `chl_findbar_compute` (function) `src/chrome_layout.c:316` `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)` -- Find bar: the field at the left, prev/next right after it, the match count, and the * close button at the right edge.
- `chl_findbar_hit` (function) `src/chrome_layout.c:352` `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)`
- `chl_tab_fallback_title` (function) `src/chrome_layout.c:364` `void chl_tab_fallback_title(const char *url, char *out, size_t cap)`

## src/clip_shape.c
Depends on: `include/clip_shape.h`, `include/css_box.h`, `include/css_length.h`
- `blank` (function) `src/clip_shape.c:12` `static int blank(char c)`
- `token` (function) `src/clip_shape.c:16` `static int token(const char **p, const char *e, char *out, size_t cap)` -- The next token of [*p, e): up to a blank or comma outside parentheses, lowercased.
- `length` (function) `src/clip_shape.c:32` `static int length(const char *t, csh_len *out)`
- `radius` (function) `src/clip_shape.c:47` `static int radius(const char *t, csh_side *side, csh_len *r)`
- `place` (function) `src/clip_shape.c:55` `static int place(const char *t, csh_len *out)` -- if (cl_resolve_lp(t, &c, &v) != CL_OK || !isfinite(v.px) || !isfinite(v.pct)) return 0; out->px = fmax(-COORD_MAX...
- `position` (function) `src/clip_shape.c:65` `static int position(const char **p, const char *e, csh_shape *s)` -- return length(t, r) && r->px >= 0.0 && r->frac >= 0.0; } /* One word of a <position>. axis: 0 x, 1 y, 2 either; -1...
- `round_shape` (function) `src/clip_shape.c:97` `static int round_shape(const char *p, const char *e, csh_shape *s)`
- `polygon` (function) `src/clip_shape.c:112` `static int polygon(const char *p, const char *e, csh_shape *s)`
- `four` (function) `src/clip_shape.c:134` `static int four(const char *p, const char *e, int positive, csh_len out[4])` -- p = q + 1; } for (;;) { if (s->n == CSH_MAX_PTS) return 0; if (!token(&p, e, t, sizeof t) || !length(t...
- `from_far` (function) `src/clip_shape.c:149` `static csh_len from_far(csh_len v)`
- `four_exact` (function) `src/clip_shape.c:152` `static int four_exact(const char *p, const char *e, int edges, csh_len v[4])` -- int n = 0; while (token(&p, e, t, sizeof t)) { if (n == 4 || !length(t, &v[n]) || (positive && (v[n].px < 0.0 ||...
- `rectangle` (function) `src/clip_shape.c:164` `static int rectangle(const char *p, const char *e, char kind, csh_shape *s)` -- /* The four values of rect() (`auto` is the box's own edge) or xywh(). static int four_exact(const char *p, const...
- `csh_parse` (function) `src/clip_shape.c:201` `int csh_parse(const char *text, csh_shape *out)`
- `used` (function) `src/clip_shape.c:229` `static double used(csh_len v, double basis)`
- `side` (function) `src/clip_shape.c:231` `static double side(csh_side s, double at, double size)`
- `csh_resolve` (function) `src/clip_shape.c:236` `void csh_resolve(const csh_shape *s, double w, double h, csh_path *out)`
- `csh_holds` (function) `src/clip_shape.c:279` `int csh_holds(const csh_path *p, double x, double y)`
- `csh_text_holds` (function) `src/clip_shape.c:306` `int csh_text_holds(const char *text, double w, double h, double x, double y)`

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
- `lower` (function) `src/cookie.c:11` `static char lower(char c)`
- `ieq` (function) `src/cookie.c:13` `static int ieq(ck_str a, const char *b, size_t n)`
- `starts` (function) `src/cookie.c:20` `static int starts(ck_str a, const char *lit, size_t n)`
- `seq` (function) `src/cookie.c:22` `static int seq(ck_str a, ck_str b)`
- `trim` (function) `src/cookie.c:24` `static ck_str trim(ck_str s)`
- `clean` (function) `src/cookie.c:30` `static int clean(ck_str s)`
- `domain_match` (function) `src/cookie.c:39` `static int domain_match(const char *host, ck_str domain)` -- while (s.n > 0 && (s.p[0] == ' ' || s.p[0] == '\t')) { ++s.p; --s.n; } while (s.n > 0 && (s.p[s.n - 1] == ' ' ||...
- `is_ip` (function) `src/cookie.c:45` `static int is_ip(const char *host)`
- `public_suffix` (function) `src/cookie.c:51` `static int public_suffix(ck_str d)` -- /* host is domain, or below it on a label boundary. static int domain_match(const char *host, ck_str domain) {...
- `default_path` (function) `src/cookie.c:59` `static ck_str default_path(const char *path)`
- `ck_make` (function) `src/cookie.c:68` `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int htt...`
- `from_set` (function) `src/cookie.c:93` `static int from_set(const char *set, const char *host, const char *path, long long now, int respo...`
- `ck_from_script` (function) `src/cookie.c:145` `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie ...`
- `ck_from_response` (function) `src/cookie.c:149` `int ck_from_response(const char *set, const char *host, const char *path, long long now, ck_cooki...`
- `ck_parse_line` (function) `src/cookie.c:153` `int ck_parse_line(const char *line, ck_cookie *out)`
- `ck_line` (function) `src/cookie.c:184` `size_t ck_line(const ck_cookie *c, char *out, size_t cap)`
- `ck_applies` (function) `src/cookie.c:196` `int ck_applies(const ck_cookie *c, const char *host, const char *path)`
- `ck_expired` (function) `src/cookie.c:206` `int ck_expired(const ck_cookie *c, long long now)`
- `ck_same` (function) `src/cookie.c:208` `int ck_same(const ck_cookie *a, const ck_cookie *b)`
- `ck_shadowed` (function) `src/cookie.c:212` `int ck_shadowed(const ck_cookie *c, const ck_cookie *old)`
- `delimiter` (function) `src/cookie.c:216` `static int delimiter(char c)`
- `digits` (function) `src/cookie.c:222` `static int digits(ck_str t, size_t lo, size_t hi, size_t *used)` -- int ck_same(const ck_cookie *a, const ck_cookie *b) { return seq(a->name, b->name) && ieq(a->domain, b->domain.p...
- `hms` (function) `src/cookie.c:231` `static int hms(ck_str t, int *h, int *m, int *s)`
- `days_from_civil` (function) `src/cookie.c:248` `static long long days_from_civil(long long y, int m, int d)`
- `ck_date` (function) `src/cookie.c:255` `long long ck_date(const char *s, size_t n)`
- `ck_document` (function) `src/cookie.c:283` `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long lo...`
- `ck_clears` (function) `src/cookie.c:312` `unsigned ck_clears(const char *headers)`

## src/cookie_jar.c
Depends on: `include/cookie_jar.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`
- `cj_share_lock` (function) `src/cookie_jar.c:40` `static void cj_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
- `cj_share_unlock` (function) `src/cookie_jar.c:46` `static void cj_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
- `cj_url_parts` (function) `src/cookie_jar.c:53` `int cj_url_parts(const char *url, char *host, size_t hostsz,
                            char *pa...` -- Extracts host + path from a validated https url into caller buffers (path defaults * to "/").
- `cj_site` (function) `src/cookie_jar.c:69` `void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX])` -- url_parts p; if (url_split(url, &p) != URL_OK || p.hostname_len == 0 || p.hostname_len >= hostsz) return -1...
- `share_new` (function) `src/cookie_jar.c:78` `static CURLSH *share_new(void)`
- `marks_drop` (function) `src/cookie_jar.c:90` `static void marks_drop(cj_jar *j)`
- `jar_slot` (function) `src/cookie_jar.c:98` `static cj_jar *jar_slot(void)` -- curl_share_setopt(sh, CURLSHOPT_SHARE, CURL_LOCK_DATA_DNS); curl_share_setopt(sh, CURLSHOPT_LOCKFUNC...
- `jar_of` (function) `src/cookie_jar.c:113` `static cj_jar *jar_of(const char *site)` -- if (cj_jars_n < CJ_JARS_MAX) return &cj_jars[cj_jars_n]; cj_jar *old = NULL; for (size_t tries = 0; tries < 8...
- `jar_attach` (function) `src/cookie_jar.c:127` `static int jar_attach(CURL *h, const char *site)` -- static cj_jar *jar_of(const char *site) { for (size_t i = 0; i < cj_jars_n; ++i) if (strcmp(cj_jars[i].site, site)...
- `mark_key` (function) `src/cookie_jar.c:136` `static int mark_key(const ck_cookie *c, char *out, size_t cap)` -- memcpy(j->site, site, strlen(site) + 1); return j; } /* Attached under the lock: a jar in use is never dropped....
- `mark_find` (function) `src/cookie_jar.c:145` `static jar_mark *mark_find(cj_jar *j, const char *key)`
- `mark_of` (function) `src/cookie_jar.c:150` `static ck_samesite mark_of(const char *site, const ck_cookie *c)`
- `mark_set` (function) `src/cookie_jar.c:161` `static void mark_set(const char *site, const ck_cookie *c)`
- `jar_open` (function) `src/cookie_jar.c:180` `static CURL *jar_open(const char *site)`
- `jar_lines` (function) `src/cookie_jar.c:188` `static char **jar_lines(const char *site, size_t *n)`
- `lines_free` (function) `src/cookie_jar.c:204` `static void lines_free(char **v, size_t n)`
- `jar_put` (function) `src/cookie_jar.c:209` `static int jar_put(const char *site, const char *line)`
- `sf_cookie_store` (function) `src/cookie_jar.c:217` `int sf_cookie_store(const char *line)`
- `jar_lines_for` (function) `src/cookie_jar.c:227` `static char **jar_lines_for(const char *site, ck_samesite may, size_t *n, int *held)` -- curl_easy_cleanup(h); return rc == CURLE_OK ?
- `cj_may_send` (function) `src/cookie_jar.c:242` `ck_samesite cj_may_send(const char *url, const char *top, const char *asker, const char *nav_from...`
- `cj_foreign` (function) `src/cookie_jar.c:256` `int cj_foreign(const char *url, const char *top, const char *asker, int alone)`
- `cj_attach` (function) `src/cookie_jar.c:267` `int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may)`
- `cj_take` (function) `src/cookie_jar.c:280` `void cj_take(const char *jar, const char *url, const char *set_cookies, int how)`
- `cj_forget` (function) `src/cookie_jar.c:293` `void cj_forget(const char *jar, const char *url)` -- void cj_take(const char *jar, const char *url, const char *set_cookies, int how) { char host[256], path[2048]...
- `cj_cookies` (function) `src/cookie_jar.c:310` `char *cj_cookies(const char *site, const char *url, int http_only, ck_samesite may)`
- `sf_cookie_sent_for` (function) `src/cookie_jar.c:320` `size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz)`
- `sf_document_cookie` (function) `src/cookie_jar.c:334` `char *sf_document_cookie(const char *url, const char *top, const char *set)`

## src/csp.c
Depends on: `include/csp.h`, `src/csp_internal.h`
- `sources_ok` (function) `src/csp.c:8` `static int sources_ok(span list)`
- `policy_ok` (function) `src/csp.c:19` `static int policy_ok(span policy)`
- `csp_inline_attr_ok` (function) `src/csp.c:25` `int csp_inline_attr_ok(const char *list, size_t n)`
- `csp_headers_inline_attr_ok` (function) `src/csp.c:33` `int csp_headers_inline_attr_ok(const char *lines)`

## src/csp_internal.h
Imported by: `src/csp.c`, `src/csp_match.c`, `src/frame_policy.c`, `src/sri.c`
- `is_ws` (function) `src/csp_internal.h:10` `static inline int is_ws(char c)`
- `lower` (function) `src/csp_internal.h:12` `static inline char lower(char c)`
- `starts` (function) `src/csp_internal.h:14` `static inline int starts(span s, const char *lit)`
- `is` (function) `src/csp_internal.h:22` `static inline int is(span s, const char *lit)`
- `next_part` (function) `src/csp_internal.h:25` `static inline int next_part(span *rest, char sep, span *out)` -- static inline char lower(char c) { return (c >= 'A' && c <= 'Z') ?
- `next_token` (function) `src/csp_internal.h:35` `static inline int next_token(span *rest, span *out)`
- `find_directive` (function) `src/csp_internal.h:44` `static inline int find_directive(span policy, const char *const *names, span *out)` -- if (e == NULL) { rest->p = NULL; rest->n = 0; } else { rest->n -= out->n + 1; rest->p = e + 1; } return 1; } static...

## src/csp_match.c
Depends on: `include/csp_match.h`, `include/sri.h`, `src/csp_internal.h`
- `same_ci` (function) `src/csp_match.c:23` `static int same_ci(span a, span b)`
- `find_char` (function) `src/csp_match.c:30` `static size_t find_char(span s, char c)`
- `cut` (function) `src/csp_match.c:36` `static span cut(span s, size_t from, size_t to)`
- `split_host` (function) `src/csp_match.c:39` `static void split_host(span a, span *host, span *port)` -- for (size_t i = 0; i < a.n; ++i) if (lower(a.p[i]) != lower(b.p[i])) return 0; return 1; } static size_t...
- `split_url` (function) `src/csp_match.c:46` `static int split_url(const char *u, url_parts *o)`
- `scheme_ok` (function) `src/csp_match.c:69` `static int scheme_ok(span want, span have)` -- s = cut(s, 2, s.n); size_t end = 0; while (end < s.n && s.p[end] != '/' && s.p[end] != '?' && s.p[end] != '#')...
- `default_port` (function) `src/csp_match.c:76` `static const char *default_port(span scheme)`
- `port_ok` (function) `src/csp_match.c:80` `static int port_ok(span want, const url_parts *u)`
- `host_ok` (function) `src/csp_match.c:87` `static int host_ok(span want, span have)`
- `hex` (function) `src/csp_match.c:96` `static int hex(char c)`
- `path_byte` (function) `src/csp_match.c:99` `static int path_byte(span s, size_t *i)` -- } static int host_ok(span want, span have) { if (have.n == 0) return 0; if (want.n > 1 && want.p[0] == '*' &&...
- `path_ok` (function) `src/csp_match.c:108` `static int path_ok(span want, span have)`
- `self_ok` (function) `src/csp_match.c:116` `static int self_ok(const url_parts *self, const url_parts *u)`
- `source_ok` (function) `src/csp_match.c:123` `static int source_ok(span t, const url_parts *u, const url_parts *self, int redirected)`
- `nonce_ok` (function) `src/csp_match.c:139` `static int nonce_ok(span t, const cspm_asker *who)` -- if (is(t, "*")) return u->host.n > 0 ? is(u->scheme, "http") || is(u->scheme, "https") || is(u->scheme, "ws") ||...
- `is_hash` (function) `src/csp_match.c:145` `static int is_hash(span t)`
- `hash_ok` (function) `src/csp_match.c:147` `static int hash_ok(span t, const char *s, size_t n)`
- `every_policy` (function) `src/csp_match.c:154` `static int every_policy(const char *list, const char *const *chain, judge_fn judge, const void *ctx)` -- static const size_t H = sizeof "'nonce-" - 1; size_t n = who != NULL && who->nonce != NULL ? strlen(who->nonce) : 0...
- `has_token` (function) `src/csp_match.c:163` `static int has_token(span sources, const char *want)`
- `judge_url` (function) `src/csp_match.c:172` `static int judge_url(span sources, const void *vask)`
- `cspm_url_ok` (function) `src/csp_match.c:187` `int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_aske...`
- `judge_inline` (function) `src/csp_match.c:198` `static int judge_inline(span sources, const void *vask)`
- `cspm_inline_ok` (function) `src/csp_match.c:214` `int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who)`
- `judge_style_attr` (function) `src/csp_match.c:222` `static int judge_style_attr(span sources, const void *vask)`
- `cspm_style_attr_ok` (function) `src/csp_match.c:235` `int cspm_style_attr_ok(const char *list, const char *s, size_t n)`
- `judge_eval` (function) `src/csp_match.c:240` `static int judge_eval(span sources, const void *wasm)`
- `cspm_eval_ok` (function) `src/csp_match.c:244` `int cspm_eval_ok(const char *list)`
- `cspm_wasm_ok` (function) `src/csp_match.c:245` `int cspm_wasm_ok(const char *list)`
- `judge_never` (function) `src/csp_match.c:249` `static int judge_never(span sources, const void *ctx)`
- `cspm_has_ancestors` (function) `src/csp_match.c:251` `int cspm_has_ancestors(const char *list)`
- `cspm_ancestor_ok` (function) `src/csp_match.c:253` `int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self)`
- `cspm_directive` (function) `src/csp_match.c:260` `const char *cspm_directive(cspm_kind k)`
- `cspm_from_headers` (function) `src/csp_match.c:262` `char *cspm_from_headers(const char *lines, int *bad)`

## src/csp_request.c
Depends on: `include/csp_request.h`
- `cspr_kind` (function) `src/csp_request.c:4` `int cspr_kind(rqm_dest d)`
- `cspr_admits` (function) `src/csp_request.c:19` `int cspr_admits(const rqm_ask *a, const char *url, int redirected)`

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
- `interp_lineheight` (function) `src/css.c:119` `int interp_lineheight(const char *v)`
- `interp_weight` (function) `src/css.c:123` `int interp_weight(const char *v)`
- `interp_style` (function) `src/css.c:127` `int interp_style(const char *v)`
- `interp_textdeco` (function) `src/css.c:131` `int interp_textdeco(const char *v)`
- `interp_display` (function) `src/css.c:135` `int interp_display(const char *v)`
- `interp_gap` (function) `src/css.c:139` `int interp_gap(const char *v)`
- `interp_justify` (function) `src/css.c:143` `int interp_justify(const char *v)`
- `expand_grid_template_cols` (function) `src/css.c:147` `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
- `interp_fontfamily` (function) `src/css.c:153` `int interp_fontfamily(const char *v)` -- Text-presentation family lives in css_text.c (single owner).
- `interp_texttransform` (function) `src/css.c:154` `int interp_texttransform(const char *v)`
- `interp_opacity` (function) `src/css.c:155` `int interp_opacity(const char *v)`
- `expand_valign` (function) `src/css.c:156` `int expand_valign(const char *val, css_decl *dst, int cap)`
- `interp_whitespace` (function) `src/css.c:157` `int interp_whitespace(const char *v)`
- `interp_tabsize` (function) `src/css.c:158` `int interp_tabsize(const char *v)`
- `interp_textdeco_style` (function) `src/css.c:159` `int interp_textdeco_style(const char *v)`
- `interp_textdeco_thickness` (function) `src/css.c:160` `int interp_textdeco_thickness(const char *v)`
- `interp_aspect_ratio` (function) `src/css.c:161` `int interp_aspect_ratio(const char *v, int *num, int *den)`
- `interp_direction` (function) `src/css.c:162` `int interp_direction(const char *v)`
- `interp_liststyle` (function) `src/css.c:163` `int interp_liststyle(const char *v)`
- `emit_spacing` (function) `src/css.c:164` `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
- `expand_shadow` (function) `src/css.c:165` `int expand_shadow(const char *val, css_decl *dst, int cap)`
- `interp_position` (function) `src/css.c:169` `int interp_position(const char *v)`
- `interp_boxsizing` (function) `src/css.c:178` `int interp_boxsizing(const char *v)`
- `interp_float` (function) `src/css.c:184` `int interp_float(const char *v)`
- `interp_clear` (function) `src/css.c:191` `int interp_clear(const char *v)`
- `interp_visibility` (function) `src/css.c:201` `int interp_visibility(const char *v)`
- `interp_overflow` (function) `src/css.c:208` `int interp_overflow(const char *v)`
- `interp_cursor` (function) `src/css.c:240` `int interp_cursor(const char *v)`
- `interp_text_overflow` (function) `src/css.c:272` `int interp_text_overflow(const char *v)`
- `interp_word_break` (function) `src/css.c:278` `int interp_word_break(const char *v)`
- `interp_overflow_wrap` (function) `src/css.c:286` `int interp_overflow_wrap(const char *v)`
- `interp_border_collapse` (function) `src/css.c:294` `int interp_border_collapse(const char *v)` -- if (csel_ci_eq(v, "break-all"))  return CSS_WB_BREAK;       /* greedy mid-line break if (csel_ci_eq(v...
- `number` (function) `src/css.c:303` `* number (no unit) as px (common in shorthand context like "10 5"). */
int interp_border_spacing(...`
- `interp_empty_cells` (function) `src/css.c:328` `int interp_empty_cells(const char *v)` -- if (interp_len(tok, 0, &px) && px >= 0) { if (px > CSS_BORDER_SPACING_MAX) px = CSS_BORDER_SPACING_MAX; return px; }...
- `interp_caption_side` (function) `src/css.c:335` `int interp_caption_side(const char *v)` -- px = css_round_clamp(num, 0, CSS_BORDER_SPACING_MAX); return px; } return -1; } /* empty-cells: show/hide. -1...
- `interp_table_layout` (function) `src/css.c:342` `int interp_table_layout(const char *v)` -- int interp_empty_cells(const char *v) { if (csel_ci_eq(v, "show")) return CSS_EC_SHOW; if (csel_ci_eq(v, "hide"))...
- `interp_font_variant` (function) `src/css.c:351` `int interp_font_variant(const char *v)` -- font-variant / font-variant-caps: only the capitals are drawn.
- `interp_hyphens` (function) `src/css.c:379` `int interp_hyphens(const char *v)` -- if (csel_ci_eq(tok, "small-caps") || csel_ci_eq(tok, "petite-caps")) { out = CSS_FV_SMALL_CAPS; continue; } if...
- `interp_user_select` (function) `src/css.c:387` `int interp_user_select(const char *v)` -- if (out < 0) out = CSS_FV_NORMAL; } return out; } /* hyphens: none/manual/auto. -1 unknown. int interp_hyphens(const...
- `interp_caret_color` (function) `src/css.c:396` `int interp_caret_color(const char *v)` -- if (csel_ci_eq(v, "auto"))   return CSS_HY_AUTO; return -1; } /* user-select: none/text/all/auto. -1 unknown. int...
- `interp_appearance` (function) `src/css.c:408` `int interp_appearance(const char *v)` -- appearance (CSS Basic UI 4 section 6.1).
- `interp_pointer_events` (function) `src/css.c:426` `int interp_pointer_events(const char *v)` -- pointer-events.
- `interp_bg_repeat` (function) `src/css.c:438` `static int interp_bg_repeat(const char *v)` -- of them means "this element is a target" -- the same answer as `auto`.
- `interp_bg_repeat2` (function) `src/css.c:449` `int interp_bg_repeat2(const char *v)` -- Two-value background-repeat (CSS Backgrounds 3 3.4): `repeat no-repeat` is * repeat-x, `no-repeat repeat` is...
- `layer` (function) `src/css.c:470` `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling
 * and a later ...`
- `expand_background_layer` (function) `src/css.c:479` `int expand_background_layer(const char *val, css_decl *dst, int cap)`
- `expand_mask_geometry` (function) `src/css.c:549` `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)`
- `emit_mask_image` (function) `src/css.c:568` `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,
                  ...` -- mask / mask-image with a url(): the URL into the image pool (gated downstream like a background-image; a data: SVG...
- `interp_bg_size` (function) `src/css.c:587` `int interp_bg_size(const char *v)` -- dst[n].prop = P_MASK_URL; dst[n].ival = -1; if (has && urltab != NULL && *nurl < urlcap) { memcpy(urltab[*nurl], u...
- `interp_bg_clip` (function) `src/css.c:594` `int interp_bg_clip(const char *v)` -- +n; if (strcmp(prop, "mask") == 0 && !css_wide_keyword(val)) n += css_remap_layer(dst + n...
- `interp_bg_origin` (function) `src/css.c:602` `int interp_bg_origin(const char *v)` -- if (csel_ci_eq(v, "auto"))    return CSS_BGS_AUTO; if (csel_ci_eq(v, "cover"))   return CSS_BGS_COVER; if...
- `interp_bg_attachment` (function) `src/css.c:609` `int interp_bg_attachment(const char *v)` -- if (csel_ci_eq(v, "border-box"))   return CSS_BGC_BORDER_BOX; if (csel_ci_eq(v, "padding-box"))  return...
- `interp_isolation` (function) `src/css.c:616` `int interp_isolation(const char *v)` -- int interp_bg_origin(const char *v) { if (csel_ci_eq(v, "padding-box"))  return CSS_BGO_PADDING_BOX; if...
- `interp_contain` (function) `src/css.c:622` `int interp_contain(const char *v)` -- /* background-attachment: scroll/fixed/local. -1 unknown. int interp_bg_attachment(const char *v) { if...
- `interp_content_visibility` (function) `src/css.c:643` `int interp_content_visibility(const char *v)` -- while (*p == ' ' || *p == '\t') ++p; if (*p == '\0') break; char tok[CSS_VAL_TOK_MAX]; size_t k = 0; while (*p !=...
- `interp_image_rendering` (function) `src/css.c:650` `int interp_image_rendering(const char *v)` -- else if (csel_ci_eq(tok, "layout")) mask |= CSS_CONTAIN_LAYOUT; else if (csel_ci_eq(tok, "style"))  mask |=...
- `interp_color_scheme` (function) `src/css.c:658` `int interp_color_scheme(const char *v)` -- color-scheme: normal, or a list naming light, dark or both (Color Adjust 1 2.2); `only` and * unknown schemes add...
- `interp_accent_color` (function) `src/css.c:671` `int interp_accent_color(const char *v)` -- unknown schemes add nothing. -1 when the list names neither. int interp_color_scheme(const char *v) { if...
- `interp_print_color_adjust` (function) `src/css.c:676` `int interp_print_color_adjust(const char *v)` -- while (*p == ' ' || *p == '\t') ++p; size_t n = strcspn(p, " \t"); if (n == 5 && csel_span_eq(p, "light", 5, 1))...
- `interp_forced_color_adjust` (function) `src/css.c:682` `int interp_forced_color_adjust(const char *v)` -- return light && dark ?
- `interp_mix_blend_mode` (function) `src/css.c:689` `int interp_mix_blend_mode(const char *v)` -- /* print-color-adjust: economy/exact. -1 unknown. int interp_print_color_adjust(const char *v) { if (csel_ci_eq(v...
- `interp_object_pos` (function) `src/css.c:712` `int interp_object_pos(const char *v)` -- object-position: <position> restricted to keywords and percentages (a length would need the free space at paint...
- `interp_object_fit` (function) `src/css.c:754` `int interp_object_fit(const char *v)`
- `interp_list_style_pos` (function) `src/css.c:763` `int interp_list_style_pos(const char *v)` -- y = swap ? pm[0] : pm[1]; } return CSS_OBJPOS_PACK(x, y); } int interp_object_fit(const char *v) { if (csel_ci_eq(v...
- `interp_font_kerning` (function) `src/css.c:769` `int interp_font_kerning(const char *v)` -- if (csel_ci_eq(v, "fill"))        return CSS_OFI_FILL; if (csel_ci_eq(v, "contain"))     return CSS_OFI_CONTAIN; if...
- `interp_text_rendering` (function) `src/css.c:776` `int interp_text_rendering(const char *v)` -- /* list-style-position: inside/outside. -1 unknown. int interp_list_style_pos(const char *v) { if (csel_ci_eq(v...
- `interp_font_stretch` (function) `src/css.c:784` `int interp_font_stretch(const char *v)` -- if (csel_ci_eq(v, "auto"))   return CSS_FK_AUTO; if (csel_ci_eq(v, "normal")) return CSS_FK_NORMAL; if...
- `interp_resize` (function) `src/css.c:797` `int interp_resize(const char *v)` -- /* font-stretch: normal/condensed/expanded/etc. -1 unknown. int interp_font_stretch(const char *v) { if...
- `interp_scroll_behavior` (function) `src/css.c:805` `int interp_scroll_behavior(const char *v)` -- if (csel_ci_eq(v, "semi-expanded"))      return CSS_FS_SEMI_EXPANDED; if (csel_ci_eq(v, "extra-expanded"))...
- `interp_overscroll_behavior` (function) `src/css.c:827` `int interp_overscroll_behavior(const char *v)` -- all, so every one of them behaves exactly like the default -- the same answer as `auto`.
- `interp_backface_visibility` (function) `src/css.c:834` `int interp_backface_visibility(const char *v)` -- if (csel_ci_eq(v, "pan-x") || csel_ci_eq(v, "pan-y") || csel_ci_eq(v, "pan-left") || csel_ci_eq(v, "pan-right") ||...
- `interp_border_style` (function) `src/css.c:857` `int interp_border_style(const char *v)`
- `sheet_viewport` (function) `src/css.c:1006` `void sheet_viewport(const css_sheet *sheet, double *w, double *h)`
- `interpret_decls` (function) `src/css.c:1017` `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                      ...` -- Splits a ';'-separated declaration block into dst (up to cap).
- `sheet_pools_reserve` (function) `src/css.c:1075` `static void sheet_pools_reserve(css_sheet *sh)`
- `push_sel` (function) `src/css.c:1081` `static int push_sel(css_sheet *sh, css_sel *sel)` -- while (nc - n < CSS_POOL_HEADROOM && nc < hard_cap) nc *= 2; if (nc > hard_cap) nc = hard_cap; char...
- `push_selectors` (function) `src/css.c:1104` `static void push_selectors(css_sheet *sh, const char *s, size_t ss, size_t se)` -- Appends every supported selector of the list s[ss,se), however long: a reset names some seventy * types and the last...
- `add_rule` (function) `src/css.c:1127` `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     siz...` -- if (!csel_parse(alts[k].text, 0, strlen(alts[k].text), &sel)) continue; sel.spec = alts[k].spec; if (!push_sel(sh...
- `add_rule_block` (function) `src/css.c:1137` `static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log)` -- static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log); /* Adds a rule...
- `skip_at_rule` (function) `src/css.c:1223` `static size_t skip_at_rule(const char *s, size_t i, size_t n)` -- Skips an @-rule starting at s[i] ('@'): to the terminating ';' or past a * brace-balanced block.
- `block_end` (function) `src/css.c:1239` `static size_t block_end(const char *s, size_t open, size_t n)` -- Index just past the '}' that closes the block whose '{' is at s[open]. n if * unbalanced.
- `at_is_media` (function) `src/css.c:1261` `static int at_is_media(const char *s, size_t i, size_t n)` -- A media query list s[a,b), evaluated by the Media Queries 4 module against the render width (the only real datum...
- `at_keyword` (function) `src/css.c:1272` `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)` -- True when s[i] ('@') begins the at-keyword kw (lowercase, without '@') followed * by a delimiter.
- `supports_decl_ok` (function) `src/css.c:1302` `static int supports_decl_ok(void *ctx, const char *prop, const char *val)`
- `csel_substr` (function) `src/css.c:1312` `return known && csel_substr(val, "var(", 1);`
- `supports_selector_ok` (function) `src/css.c:1315` `static int supports_selector_ok(void *ctx, const char *sel)`
- `supports_matches` (function) `src/css.c:1324` `static int supports_matches(const char *s, size_t a, size_t b)`
- `cq_register` (function) `src/css.c:1377` `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)` -- Records an @container prelude under the condition the parser is inside and returns * its 1-based id, or 0 when it...
- `cq_holds` (function) `src/css.c:1399` `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)` -- Every @container condition from id outward holds for an element whose ancestor containers are `scope`.
- `layer_register` (function) `src/css.c:1413` `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,
                     ...` -- Registers the layer name s[a,b) (trimmed; empty = anonymous) nested under the sheet's current layer, and returns its...
- `collect_custom_props_scoped` (function) `src/css.c:1452` `void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                       ...` -- Structure-aware custom-property collection (see the block comment above cvr_collect_decls): walks s[start,end) with...
- `parse_block` (function) `src/css.c:1534` `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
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

## src/css_bg_layers.c
Depends on: `src/css_internal.h`
- `css_layer_slot` (function) `src/css_bg_layers.c:8` `int css_layer_slot(int prop, int base)`
- `css_remap_layer` (function) `src/css_bg_layers.c:24` `int css_remap_layer(css_decl *dst, int n, int base)`
- `one` (function) `src/css_bg_layers.c:33` `static int one(css_decl *dst, int cap, int prop, int ival)`
- `next_item` (function) `src/css_bg_layers.c:41` `static const char *next_item(const char *v)` -- if (m < 0) return 0;               /* an unexpected slot: drop rather than leak dst[k].prop = m; } return n; }...
- `cbl_geometry` (function) `src/css_bg_layers.c:46` `int cbl_geometry(const char *prop, const char *val, css_decl *dst, int cap)`
- `image_kind` (function) `src/css_bg_layers.c:70` `static int image_kind(const css_decl *d, int n)` -- } int size = strcmp(prop, "background-size") == 0; int (*expand)(const char *, css_decl *, int) = size ?...
- `add_second` (function) `src/css_bg_layers.c:81` `static int add_second(const char *rest, int kind, int shorthand, css_decl *dst, int n, int cap,
 ...` -- Adds to the n declarations of the first painted layer (`kind`) those of the first later one it can be * painted...
- `cbl_image` (function) `src/css_bg_layers.c:122` `int cbl_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl,...`
- `cbl_second_of_shorthand` (function) `src/css_bg_layers.c:152` `int cbl_second_of_shorthand(const char *val, css_decl *dst, int n, int cap,
                     ...`
- `cbl_resolve` (function) `src/css_bg_layers.c:157` `void cbl_resolve(const css_style *cs, int geo[CSS_MASK_GEO_N])`


Next: [API_p17.md](API_p17.md)
