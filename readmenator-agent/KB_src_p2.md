# Subsystem: src (page 2 of 19)
Previous: [KB_src.md](KB_src.md)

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
  - `chl_hit` (function, line 165) `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)`
  - `chl_tab_drop_index` (function, line 205) `int chl_tab_drop_index(const chl_layout *l, double x)`
  - `chl_move_index` (function, line 215) `int chl_move_index(int i, int from, int to)`
  - `chl_tab_for_digit` (function, line 222) `int chl_tab_for_digit(int digit, int tab_count)`
  - `lower` (function, line 230) `static int lower(int c)`
  - `has_prefix_ci` (function, line 233) `static int has_prefix_ci(const char *s, const char *prefix)`
  - `host_ends_with` (function, line 240) `static int host_ends_with(const char *h, size_t n, const char *suffix)`
  - `url_host` (function, line 250) `static size_t url_host(const char *rest, const char **out)`
  - `chl_identity_of` (function, line 268) `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,
               ...`
  - `chl_identity_label` (function, line 292) `const char *chl_identity_label(chl_identity id)`
  - `chl_findbar_compute` (function, line 309) `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)`
  - `chl_findbar_hit` (function, line 345) `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)`
  - `chl_tab_fallback_title` (function, line 357) `void chl_tab_fallback_title(const char *url, char *out, size_t cap)`
  - `CHL_TAB_CLOSE_INSET` (macro, line 9) `#define CHL_TAB_CLOSE_INSET`
  - `CHL_URL_GAP` (macro, line 11) `#define CHL_URL_GAP`
  - `CHL_ID_INSET` (macro, line 13) `#define CHL_ID_INSET`
  - `CHL_WIDTH_MAX` (macro, line 15) `#define CHL_WIDTH_MAX`
- Depends on: `include/chrome_layout.h`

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
  - `lower` (function, line 10) `static char lower(char c)`
  - `ieq` (function, line 12) `static int ieq(ck_str a, const char *b, size_t n)`
  - `starts` (function, line 19) `static int starts(ck_str a, const char *lit, size_t n)`
  - `seq` (function, line 21) `static int seq(ck_str a, ck_str b)`
  - `trim` (function, line 23) `static ck_str trim(ck_str s)`
  - `clean` (function, line 29) `static int clean(ck_str s)`
  - `domain_match` (function, line 38) `static int domain_match(const char *host, ck_str domain)`
  - `is_ip` (function, line 44) `static int is_ip(const char *host)`
  - `public_suffix` (function, line 50) `static int public_suffix(ck_str d)`
  - `default_path` (function, line 58) `static ck_str default_path(const char *path)`
  - `ck_make` (function, line 67) `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int htt...`
  - `ck_from_script` (function, line 92) `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie ...`
  - `ck_parse_line` (function, line 140) `int ck_parse_line(const char *line, ck_cookie *out)`
  - `ck_line` (function, line 171) `size_t ck_line(const ck_cookie *c, char *out, size_t cap)`
  - `ck_applies` (function, line 183) `int ck_applies(const ck_cookie *c, const char *host, const char *path)`
  - `ck_expired` (function, line 193) `int ck_expired(const ck_cookie *c, long long now)`
  - `ck_same` (function, line 195) `int ck_same(const ck_cookie *a, const ck_cookie *b)`
  - `ck_shadowed` (function, line 199) `int ck_shadowed(const ck_cookie *c, const ck_cookie *old)`
  - `delimiter` (function, line 203) `static int delimiter(char c)`
  - `digits` (function, line 209) `static int digits(ck_str t, size_t lo, size_t hi, size_t *used)`
  - `hms` (function, line 218) `static int hms(ck_str t, int *h, int *m, int *s)`
  - `days_from_civil` (function, line 235) `static long long days_from_civil(long long y, int m, int d)`
  - `ck_date` (function, line 242) `long long ck_date(const char *s, size_t n)`
  - `ck_document` (function, line 270) `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long lo...`
  - `IS` (macro, line 17) `#define IS(a, lit)`
- Depends on: `include/cookie.h`, `include/request_policy.h`

## src/css.c
- Doc: parse_num: Parses a leading non-negative number (digits + optional fraction).
- Layer: utility
- Language: c
- Symbols:
  - `parse_num` (function, line 18) `int parse_num(const char *s, double *out, const char **endp)`
  - `parse_color` (function, line 29) `static int parse_color(const char *v)`
  - `interp_color` (function, line 33) `int interp_color(const char *v)`
  - `css_wide_keyword` (function, line 46) `int css_wide_keyword(const char *v)`
  - `bg_alpha_of` (function, line 58) `int bg_alpha_of(const char *v)`
  - `interp_bg` (function, line 62) `int interp_bg(const char *v)`
  - `expand_bg_image` (function, line 70) `int expand_bg_image(const char *val, css_decl *dst, int cap,
                           char (*ur...`
  - `expand_background` (function, line 75) `int expand_background(const char *val, css_decl *dst, int cap,
                             char ...`
  - `emit_len` (function, line 80) `int emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_aut...`
  - `expand_box4` (function, line 85) `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,
                   ...`
  - `expand_box2` (function, line 90) `int expand_box2(const char *val, int slot_start, int slot_end,
                       int allow_a...`
  - `interp_len` (function, line 95) `int interp_len(const char *v, int allow_auto, int *out)`
  - `interp_lp` (function, line 99) `int interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, int...`
  - `lp_can_be_nonneg` (function, line 104) `int lp_can_be_nonneg(int px_val, int pct_pm)`
  - `next_ws_token` (function, line 108) `int next_ws_token(const char **p, char *tok, size_t cap)`
  - `interp_align` (function, line 112) `int interp_align(const char *v)`
  - `interp_fontsize_ex` (function, line 116) `int interp_fontsize_ex(const char *v, int *abs_out)`
  - `interp_lineheight` (function, line 119) `int interp_lineheight(const char *v)`
  - `interp_weight` (function, line 123) `int interp_weight(const char *v)`
  - `interp_style` (function, line 127) `int interp_style(const char *v)`
  - `interp_textdeco` (function, line 131) `int interp_textdeco(const char *v)`
  - `interp_display` (function, line 135) `int interp_display(const char *v)`
  - `interp_gap` (function, line 139) `int interp_gap(const char *v)`
  - `interp_justify` (function, line 143) `int interp_justify(const char *v)`
  - `expand_grid_template_cols` (function, line 147) `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
  - `interp_fontfamily` (function, line 153) `int interp_fontfamily(const char *v)`
  - `interp_texttransform` (function, line 154) `int interp_texttransform(const char *v)`
  - `interp_opacity` (function, line 155) `int interp_opacity(const char *v)`
  - `expand_valign` (function, line 156) `int expand_valign(const char *val, css_decl *dst, int cap)`
  - `interp_whitespace` (function, line 157) `int interp_whitespace(const char *v)`
  - `interp_tabsize` (function, line 158) `int interp_tabsize(const char *v)`
  - `interp_textdeco_style` (function, line 159) `int interp_textdeco_style(const char *v)`
  - `interp_textdeco_thickness` (function, line 160) `int interp_textdeco_thickness(const char *v)`
  - `interp_aspect_ratio` (function, line 161) `int interp_aspect_ratio(const char *v, int *num, int *den)`
  - `interp_direction` (function, line 162) `int interp_direction(const char *v)`
  - `interp_liststyle` (function, line 163) `int interp_liststyle(const char *v)`
  - `emit_spacing` (function, line 164) `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
  - `expand_shadow` (function, line 165) `int expand_shadow(const char *val, css_decl *dst, int cap)`
  - `interp_position` (function, line 169) `int interp_position(const char *v)`
  - `interp_boxsizing` (function, line 178) `int interp_boxsizing(const char *v)`
  - `interp_float` (function, line 184) `int interp_float(const char *v)`
  - `interp_clear` (function, line 191) `int interp_clear(const char *v)`
  - `interp_visibility` (function, line 201) `int interp_visibility(const char *v)`
  - `interp_overflow` (function, line 208) `int interp_overflow(const char *v)`
  - `interp_cursor` (function, line 240) `int interp_cursor(const char *v)`
  - `interp_text_overflow` (function, line 272) `int interp_text_overflow(const char *v)`
  - `interp_word_break` (function, line 278) `int interp_word_break(const char *v)`
  - `interp_overflow_wrap` (function, line 286) `int interp_overflow_wrap(const char *v)`
  - `interp_border_collapse` (function, line 294) `int interp_border_collapse(const char *v)`
  - `number` (function, line 303) `* number (no unit) as px (common in shorthand context like "10 5"). */
int interp_border_spacing(...`
  - `interp_empty_cells` (function, line 328) `int interp_empty_cells(const char *v)`
  - `interp_caption_side` (function, line 335) `int interp_caption_side(const char *v)`
  - `interp_table_layout` (function, line 342) `int interp_table_layout(const char *v)`
  - `interp_font_variant` (function, line 349) `int interp_font_variant(const char *v)`
  - `interp_hyphens` (function, line 357) `int interp_hyphens(const char *v)`
  - `interp_user_select` (function, line 365) `int interp_user_select(const char *v)`
  - `interp_caret_color` (function, line 374) `int interp_caret_color(const char *v)`
  - `interp_appearance` (function, line 386) `int interp_appearance(const char *v)`
  - `interp_pointer_events` (function, line 404) `int interp_pointer_events(const char *v)`
  - `interp_bg_repeat` (function, line 416) `static int interp_bg_repeat(const char *v)`
  - `interp_bg_repeat2` (function, line 427) `int interp_bg_repeat2(const char *v)`
  - `layer` (function, line 448) `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling
 * and a later ...`
  - `expand_background_layer` (function, line 457) `int expand_background_layer(const char *val, css_decl *dst, int cap)`
  - `bg_to_mask_slot` (function, line 527) `static int bg_to_mask_slot(int prop)`
  - `remap_to_mask` (function, line 541) `static int remap_to_mask(css_decl *dst, int n)`
  - `expand_mask_geometry` (function, line 550) `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)`
  - `emit_mask_image` (function, line 569) `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,
                  ...`
  - `interp_bg_size` (function, line 588) `int interp_bg_size(const char *v)`
  - `interp_bg_clip` (function, line 595) `int interp_bg_clip(const char *v)`
  - `interp_bg_origin` (function, line 603) `int interp_bg_origin(const char *v)`
  - `interp_bg_attachment` (function, line 610) `int interp_bg_attachment(const char *v)`
  - `interp_isolation` (function, line 617) `int interp_isolation(const char *v)`
  - `interp_contain` (function, line 623) `int interp_contain(const char *v)`
  - `interp_content_visibility` (function, line 644) `int interp_content_visibility(const char *v)`
  - `interp_image_rendering` (function, line 651) `int interp_image_rendering(const char *v)`
  - `interp_color_scheme` (function, line 659) `int interp_color_scheme(const char *v)`
  - `interp_accent_color` (function, line 672) `int interp_accent_color(const char *v)`
  - `interp_print_color_adjust` (function, line 677) `int interp_print_color_adjust(const char *v)`
  - `interp_forced_color_adjust` (function, line 683) `int interp_forced_color_adjust(const char *v)`
  - `interp_mix_blend_mode` (function, line 690) `int interp_mix_blend_mode(const char *v)`
  - `interp_object_pos` (function, line 713) `int interp_object_pos(const char *v)`
  - `interp_object_fit` (function, line 755) `int interp_object_fit(const char *v)`
  - `interp_list_style_pos` (function, line 764) `int interp_list_style_pos(const char *v)`
  - `interp_font_kerning` (function, line 770) `int interp_font_kerning(const char *v)`
  - `interp_text_rendering` (function, line 777) `int interp_text_rendering(const char *v)`
  - `interp_font_stretch` (function, line 785) `int interp_font_stretch(const char *v)`
  - `interp_resize` (function, line 798) `int interp_resize(const char *v)`
  - `interp_scroll_behavior` (function, line 806) `int interp_scroll_behavior(const char *v)`
  - `interp_overscroll_behavior` (function, line 828) `int interp_overscroll_behavior(const char *v)`
  - `interp_backface_visibility` (function, line 835) `int interp_backface_visibility(const char *v)`
  - `interp_border_style` (function, line 858) `int interp_border_style(const char *v)`
  - `sheet_viewport` (function, line 1007) `void sheet_viewport(const css_sheet *sheet, double *w, double *h)`
  - `interpret_decls` (function, line 1018) `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                      ...`
  - `sheet_pools_reserve` (function, line 1076) `static void sheet_pools_reserve(css_sheet *sh)`
  - `push_sel` (function, line 1082) `static int push_sel(css_sheet *sh, css_sel *sel)`
  - `push_selectors` (function, line 1105) `static void push_selectors(css_sheet *sh, const char *s, size_t ss, size_t se)`
  - `add_rule` (function, line 1128) `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     siz...`
  - `add_rule_block` (function, line 1138) `static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log)`
  - `skip_at_rule` (function, line 1224) `static size_t skip_at_rule(const char *s, size_t i, size_t n)`
  - `block_end` (function, line 1240) `static size_t block_end(const char *s, size_t open, size_t n)`
  - `at_is_media` (function, line 1262) `static int at_is_media(const char *s, size_t i, size_t n)`
  - `at_keyword` (function, line 1273) `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)`
  - `supports_decl_ok` (function, line 1303) `static int supports_decl_ok(void *ctx, const char *prop, const char *val)`
  - `supports_selector_ok` (function, line 1316) `static int supports_selector_ok(void *ctx, const char *sel)`
  - `supports_matches` (function, line 1325) `static int supports_matches(const char *s, size_t a, size_t b)`
  - `cq_register` (function, line 1378) `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)`
  - `cq_holds` (function, line 1400) `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)`
  - `layer_register` (function, line 1414) `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,
                     ...`
  - `collect_custom_props_scoped` (function, line 1453) `void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                       ...`
  - `parse_block` (function, line 1535) `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        ...`
  - `csel_substr` (function, line 1313) `return known && csel_substr(val, "var(", 1);`
- Depends on: `src/css_internal.h`

## src/css_atrule.c
- Doc: keyword_at: Scratch size for one declaration or selector handed to the caller.
- Layer: utility
- Language: c
- Symbols:
  - `skip_ws` (function, line 18) `static size_t skip_ws(const char *s, size_t i, size_t b)`
  - `keyword_at` (function, line 24) `static int keyword_at(const char *s, size_t i, size_t b, const char *kw)`
  - `close_paren` (function, line 34) `static size_t close_paren(const char *s, size_t open, size_t b)`
  - `copy_trimmed` (function, line 55) `static int copy_trimmed(const char *s, size_t a, size_t b, char *dst, size_t cap, int lower)`
  - `eval_declaration` (function, line 69) `static int eval_declaration(const char *s, size_t a, size_t b, const car_ops *ops, int *ok)`
  - `eval_in_parens` (function, line 86) `static int eval_in_parens(const char *s, size_t *i, size_t b, const car_ops *ops,
               ...`
  - `eval_condition` (function, line 115) `static int eval_condition(const char *s, size_t a, size_t b, const car_ops *ops,
                ...`
  - `car_supports` (function, line 142) `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)`
  - `car_layer_rank` (function, line 149) `int car_layer_rank(car_layers *L, const char *name, size_t len)`
  - `css_defang_origin` (function, line 172) `size_t css_defang_origin(char *s, size_t n)`
  - `car_effective_spec` (function, line 183) `int car_effective_spec(int spec, int layer, int important)`
  - `CAR_TEXT_MAX` (macro, line 14) `#define CAR_TEXT_MAX`
- Depends on: `include/css.h`, `include/css_atrule.h`, `include/css_select.h`

## src/css_box.c
- Doc: calc_val: bare0: the token was a unitless 0.
- Layer: utility
- Language: c
- Symbols:
  - `calc_val` (struct, line 839)
  - `calc_parser` (struct, line 842)
  - `px` (type_alias, line 839) `typedef struct calc_val { double px;`
  - `cb_parse_num` (function, line 14) `static int cb_parse_num(const char *s, double *out, const char **endp)`
  - `cb_wide_keyword` (function, line 19) `static int cb_wide_keyword(const char *v)`
  - `cb_copy_trim` (function, line 26) `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
  - `cb_length_px` (function, line 50) `int cb_length_px(const char *v, double *px)`
  - `cb_interp_align` (function, line 55) `int cb_interp_align(const char *v)`
  - `font_units` (function, line 73) `static int font_units(double ratio)`
  - `cb_interp_fontsize_ex` (function, line 77) `int cb_interp_fontsize_ex(const char *v, int *abs_out)`
  - `cb_interp_lineheight` (function, line 150) `int cb_interp_lineheight(const char *v)`
  - `cb_lineheight_is_length` (function, line 199) `int cb_lineheight_is_length(const char *v, int line)`
  - `cb_interp_weight` (function, line 208) `int cb_interp_weight(const char *v)`
  - `cb_interp_style` (function, line 218) `int cb_interp_style(const char *v)`
  - `cb_interp_textdeco` (function, line 228) `int cb_interp_textdeco(const char *v)`
  - `cb_interp_display` (function, line 248) `int cb_interp_display(const char *v)`
  - `cb_interp_gap` (function, line 332) `int cb_interp_gap(const char *v)`
  - `cb_interp_justify` (function, line 339) `int cb_interp_justify(const char *v)`
  - `cb_starts_with_ci` (function, line 371) `static int cb_starts_with_ci(const char *s, const char *pre)`
  - `count_tracks` (function, line 377) `static int count_tracks(const char *s, size_t n)`
  - `track_minmax_min` (function, line 385) `static int track_minmax_min(const char *tok)`
  - `col_size_of` (function, line 418) `static int col_size_of(const char *tok)`
  - `track_size_of` (function, line 448) `static int track_size_of(const char *tok)`
  - `count_one_repeat` (function, line 478) `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,
                      ...`
  - `walk_tracks` (function, line 525) `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)`
  - `cb_expand_grid_auto_cols` (function, line 580) `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap)`
  - `track_min_of` (function, line 607) `static int track_min_of(const char *tok)`
  - `expand_auto_fill` (function, line 645) `static int expand_auto_fill(const char *val, css_decl *dst, int cap)`
  - `cb_expand_grid_template_cols` (function, line 723) `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
  - `cb_expand_grid_template_rows` (function, line 749) `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)`
  - `calc_skip_ws` (function, line 844) `static void calc_skip_ws(calc_parser *p)`
  - `calc_match_fn` (function, line 851) `static int calc_match_fn(calc_parser *p, const char *name)`
  - `calc_piecewise` (function, line 878) `static double calc_piecewise(const calc_val *args, int nargs, int want_pct)`
  - `calc_winner` (function, line 889) `static int calc_winner(const calc_val *args, int nargs, int kind, double basis)`
  - `calc_mathfn` (function, line 907) `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)`
  - `calc_term` (function, line 1031) `static int calc_term(calc_parser *p, calc_val *out, int depth)`
  - `calc_expr` (function, line 1058) `static int calc_expr(calc_parser *p, calc_val *out, int depth)`
  - `calc_eval_full` (function, line 1080) `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,
           ...`
  - `calc_eval_em` (function, line 1094) `static int calc_eval_em(const char *v, size_t vlen, double *out_em)`
  - `calc_unwrap` (function, line 1102) `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)`
  - `calc_fn_kind` (function, line 1154) `static int calc_fn_kind(calc_parser *p)`
  - `lp3_of` (function, line 1161) `static cb_lp3 lp3_of(const calc_val *c)`
  - `cb_math_bounds` (function, line 1169) `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi)`
  - `pick_basis` (function, line 1207) `static double pick_basis(const char *prop, double vw, double vh)`
  - `cb_math_pick` (function, line 1223) `int cb_math_pick(const char *prop, const char *v, double vw, double vh, char *out, size_t cap)`
  - `cb_math_length_px` (function, line 1262) `int cb_math_length_px(const char *v, double *px)`
  - `cb_interp_len_px` (function, line 1271) `int cb_interp_len_px(const char *v, double *px)`
  - `cb_interp_len` (function, line 1278) `int cb_interp_len(const char *v, int allow_auto, int *out)`
  - `pct_slot_of` (function, line 1307) `static int pct_slot_of(int slot)`
  - `cb_value_em_milli` (function, line 1357) `int cb_value_em_milli(const char *v)`
  - `cb_clip_inset` (function, line 1392) `int cb_clip_inset(const char *val, int px[4], int pm[4])`
  - `cb_interp_lp` (function, line 1426) `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, ...`
  - `cb_emit_len` (function, line 1530) `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_...`
  - `interp_len` (function, line 1631) `* this file that might hand a token to interp_len (transitively: margin/padding/
 * inset, flex-b...`
  - `cb_expand_box2` (function, line 1704) `int cb_expand_box2(const char *val, int slot_start, int slot_end,
                       int allo...`
  - `RELATIVE` (function, line 64) `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...`
  - `repeat` (function, line 360) `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill|...) /...`
  - `resolve` (function, line 416) `* only columns resolve (spec/grid_tracks.md). */ static int track_size_of(const char *tok);`
  - `accepts` (function, line 809) `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...`
  - `term` (function, line 1433) `* the same expression and failed closed on the percentage term (its property * may not accept one);`
  - `CSS_CALC_MAX_DEPTH` (macro, line 817) `#define CSS_CALC_MAX_DEPTH`
  - `CSS_MATHFN_MAX_ARGS` (macro, line 821) `#define CSS_MATHFN_MAX_ARGS`
  - `AUTO_REJECT` (macro, line 1499) `#define AUTO_REJECT`
  - `AUTO_VALUE` (macro, line 1500) `#define AUTO_VALUE`
  - `AUTO_RESET` (macro, line 1501) `#define AUTO_RESET`
  - `AUTO_RESET_NONE` (macro, line 1505) `#define AUTO_RESET_NONE`
- Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`


Next: [KB_src_p3.md](KB_src_p3.md)
