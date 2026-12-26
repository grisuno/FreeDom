# API (page 29 of 32)
Previous: [API_p28.md](API_p28.md)

## src/shims/worker.js
Depends on: `src/shims/clone.js`
- `IFACES` (function) `src/shims/worker.js:11`
- `def` (function) `src/shims/worker.js:20`
- `mk` (function) `src/shims/worker.js:24`
- `text` (function) `src/shims/worker.js:28`
- `data` (function) `src/shims/worker.js:29`
- `load` (function) `src/shims/worker.js:35`
- `workerOf` (function) `src/shims/worker.js:48` -- } function load(url, base, dest) { if (g.__cspWorker && /^(?:data|blob):/i.test(url) && !g.__cspWorker(url)) throw...
- `Worker.constructor` (method) `src/shims/worker.js:50`
- `Worker.postMessage` (method) `src/shims/worker.js:54`
- `Worker.terminate` (method) `src/shims/worker.js:55`
- `start` (function) `src/shims/worker.js:59`
- `alive` (function) `src/shims/worker.js:64`
- `toOwner` (function) `src/shims/worker.js:66`
- `def` (function) `src/shims/worker.js:75` -- priv.set(w, s); const type = o.type === undefined ? 'classic' : String(o.type); if (type !== 'classic' && type !==...
- `Worker.get` (method) `src/shims/worker.js:80`
- `emit` (function) `src/shims/worker.js:84`
- `failed` (function) `src/shims/worker.js:92`
- `Worker.def` (method) `src/shims/worker.js:99`
- `Worker.def` (method) `src/shims/worker.js:100`
- `Worker.def` (method) `src/shims/worker.js:101`
- `timed` (function) `src/shims/worker.js:102`
- `Worker.def` (method) `src/shims/worker.js:103`
- `Worker.def` (method) `src/shims/worker.js:105`
- `open` (function) `src/shims/worker.js:116`

## src/shims/xpath.js
- `lex` (function) `src/shims/xpath.js:8`
- `compile` (function) `src/shims/xpath.js:15`
- `is` (function) `src/shims/xpath.js:17`
- `bin` (function) `src/shims/xpath.js:18`
- `primary` (function) `src/shims/xpath.js:19`
- `preds` (function) `src/shims/xpath.js:26`
- `step` (function) `src/shims/xpath.js:27`
- `starts` (function) `src/shims/xpath.js:34`
- `path` (function) `src/shims/xpath.js:36`
- `expr` (function) `src/shims/xpath.js:46`
- `attributes` (function) `src/shims/xpath.js:51`
- `order` (function) `src/shims/xpath.js:69`
- `run` (function) `src/shims/xpath.js:70`
- `spend` (function) `src/shims/xpath.js:71`
- `test` (function) `src/shims/xpath.js:84`
- `filter` (function) `src/shims/xpath.js:89`
- `cmp` (function) `src/shims/xpath.js:90`
- `ev` (function) `src/shims/xpath.js:96`
- `XPathResult.constructor` (method) `src/shims/xpath.js:109`
- `XPathResult.#want` (method) `src/shims/xpath.js:114`
- `XPathResult.resultType` (method) `src/shims/xpath.js:115` -- want(ok) { if (!ok) throw new TypeError('Result type mismatch'); }
- `XPathResult.singleNodeValue` (method) `src/shims/xpath.js:116`
- `XPathResult.iterateNext` (method) `src/shims/xpath.js:117`

## src/smooth_scroll.c
Depends on: `include/smooth_scroll.h`
- `sms_init` (function) `src/smooth_scroll.c:7` `void sms_init(sms_state *s, double pos)`
- `sms_jump` (function) `src/smooth_scroll.c:15` `void sms_jump(sms_state *s, double pos)`
- `sms_retarget` (function) `src/smooth_scroll.c:21` `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms)`
- `sms_sample` (function) `src/smooth_scroll.c:35` `double sms_sample(sms_state *s, double now_ms)`
- `sms_goal` (function) `src/smooth_scroll.c:59` `double sms_goal(const sms_state *s)`
- `sms_active` (function) `src/smooth_scroll.c:64` `int sms_active(const sms_state *s)`

## src/sri.c
Depends on: `include/sha2.h`, `include/sri.h`, `src/csp_internal.h`
- `alg_of` (function) `src/sri.c:15` `static sha_alg alg_of(span t)` -- sri -- see include/sri.h and spec/sri.md.  #include "sri.h" #include <stdint.h> #include <string.h> #include...
- `b64` (function) `src/sri.c:20` `static int b64(char c)` -- #include <stdint.h> #include <string.h> #include "csp_internal.h" #include "sha2.h" #define PREFIX (sizeof "sha256-"...
- `sri_hash_ok` (function) `src/sri.c:27` `int sri_hash_ok(const char *tok, size_t n, const void *data, size_t len)`
- `sri_ok` (function) `src/sri.c:50` `int sri_ok(const char *integrity, const void *data, size_t len)`

## src/style_set.c
Depends on: `include/style_set.h`
- `fnv1a` (function) `src/style_set.c:7` `static uint64_t fnv1a(const char *s, size_t n)`
- `lower_ascii` (function) `src/style_set.c:13` `static int lower_ascii(int c)`
- `has_layer` (function) `src/style_set.c:18` `static int has_layer(const char *s, size_t n)` -- #include <stdlib.h> #include <string.h> static uint64_t fnv1a(const char *s, size_t n) { uint64_t h =...
- `sts_keep_mask` (function) `src/style_set.c:30` `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)`

## src/subreq_batch.c
Depends on: `include/subreq_batch.h`
- `dup_n` (function) `src/subreq_batch.c:38` `static char *dup_n(const char *s, size_t n)`
- `res_clear` (function) `src/subreq_batch.c:47` `static void res_clear(sqb_res *r)`
- `job_free` (function) `src/subreq_batch.c:52` `static void job_free(sqb_job *j)`
- `batch_destroy` (function) `src/subreq_batch.c:59` `static void batch_destroy(sqb *b)`
- `job_main` (function) `src/subreq_batch.c:66` `static void *job_main(void *arg)`
- `sqb_new` (function) `src/subreq_batch.c:99` `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)`
- `sqb_new_owned` (function) `src/subreq_batch.c:103` `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))`
- `sqb_submit` (function) `src/subreq_batch.c:129` `int sqb_submit(sqb *b, int refused, const sqb_req *req)`
- `sqb_count` (function) `src/subreq_batch.c:160` `size_t sqb_count(const sqb *b)`
- `sqb_wait_all` (function) `src/subreq_batch.c:162` `void sqb_wait_all(sqb *b)`
- `all_done_locked` (function) `src/subreq_batch.c:170` `static int all_done_locked(const sqb *b)`
- `sqb_wait_ready` (function) `src/subreq_batch.c:175` `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)`
- `sqb_remove` (function) `src/subreq_batch.c:197` `void sqb_remove(sqb *b, const size_t *idx, size_t k)`
- `sqb_result` (function) `src/subreq_batch.c:219` `const sqb_res *sqb_result(const sqb *b, size_t i)`
- `sqb_reset` (function) `src/subreq_batch.c:223` `void sqb_reset(sqb *b)`
- `sqb_abandon` (function) `src/subreq_batch.c:230` `void sqb_abandon(sqb *b)`
- `sqb_free` (function) `src/subreq_batch.c:253` `void sqb_free(sqb *b)`

## src/svg_paint.c
Depends on: `include/css_color.h`, `include/freedom_config.h`, `include/svg_paint.h`
- `svp_alpha` (function) `src/svg_paint.c:31` `static double svp_alpha(int opacity, int paint_opacity)` -- Resolves a shape's packed paint into an RGB triple.
- `svp_rect_path` (function) `src/svg_paint.c:38` `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)` -- r = (double)((c >> 16) & 0xFF) / 255.0; g = (double)((c >> 8) & 0xFF) / 255.0; b = (double)(c & 0xFF) / 255.0...
- `svp_shape_path` (function) `src/svg_paint.c:73` `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)`
- `svp_draw_text` (function) `src/svg_paint.c:126` `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)`
- `svp_draw` (function) `src/svg_paint.c:139` `void svp_draw(cairo_t *cr, const sv_image *img,
              double x, double y, double w, doubl...`
- `svp_draw_ex` (function) `src/svg_paint.c:144` `void svp_draw_ex(cairo_t *cr, const sv_image *img,
                 double x, double y, double w,...`
- `svp_set_dash` (function) `src/svg_paint.c:152` `static void svp_set_dash(cairo_t *cr, const sv_shape *sh)` -- The dashes of the current path, unless there would be more of them than anyone can see: a hostile * pattern of tiny...
- `svp_clip` (function) `src/svg_paint.c:164` `static void svp_clip(cairo_t *cr, const sv_image *img, int k)` -- Intersects the clip with clip k and its parents.
- `svp_set_gradient` (function) `src/svg_paint.c:187` `static int svp_set_gradient(cairo_t *cr, const sv_grad *g, int current_rgb, double alpha)` -- Sets gradient g as the source for the current path.
- `svp_set_paint` (function) `src/svg_paint.c:216` `static int svp_set_paint(cairo_t *cr, const sv_image *img, int grad, int packed, int current_rgb,...` -- double r = 0.0, gr = 0.0, b = 0.0; (void)svp_color(g->stop[i].color, current_rgb, &r, &gr, &b)...
- `svp_draw_image` (function) `src/svg_paint.c:227` `static void svp_draw_image(cairo_t *cr, const sv_shape *sh, svp_image_fn image, void *ctx)` -- } /* The paint of a fill or a stroke as the source: its gradient when it has one, else its colour. static int...
- `svp_draw_images` (function) `src/svg_paint.c:242` `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h,
  ...`

## src/svg_raster.c
Depends on: `include/data_url.h`, `include/svg_paint.h`, `include/svg_raster.h`, `include/svg_render.h`
- `sr_ws` (function) `src/svg_raster.c:15` `static int sr_ws(uint8_t c)`
- `sr_skip_past` (function) `src/svg_raster.c:19` `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)` -- Skips past the first occurrence of the NUL-terminated `end` in b[i, n); returns * the index just after it, or n when...
- `sr_sniff` (function) `src/svg_raster.c:26` `int sr_sniff(const uint8_t *bytes, size_t len)`
- `sr_image_drop` (function) `src/svg_raster.c:61` `static void sr_image_drop(sr_images *c)`
- `sr_image` (function) `src/svg_raster.c:67` `static cairo_surface_t *sr_image(void *vctx, const sv_shape *sh)`
- `sr_rasterize` (function) `src/svg_raster.c:93` `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)`

## src/svg_render.c
Depends on: `include/css_color.h`, `include/css_length.h`, `include/svg_render.h`
- `sv_is_space` (function) `src/svg_render.c:26` `static int sv_is_space(char c)`
- `sv_is_digit` (function) `src/svg_render.c:30` `static int sv_is_digit(char c)`
- `sv_lower` (function) `src/svg_render.c:32` `static char sv_lower(char c)`
- `sv_span_eq` (function) `src/svg_render.c:37` `static int sv_span_eq(const char *s, size_t n, const char *lit)` -- /* --- small scanning helpers (no locale, no allocation) --- static int sv_is_space(char c) { return c == ' ' || c...
- `sv_sep` (function) `src/svg_render.c:87` `static void sv_sep(const char *s, size_t n, size_t *i)` -- if (ev > 300) ev = 300; double m = pow(10.0, eneg ? -(double)ev : (double)ev); v *= m; p = q; } } if (neg) v = -v...
- `sv_attr_get` (function) `src/svg_render.c:104` `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)` -- while (*i < n && sv_is_space(s[*i])) ++*i; } /* --- attribute lookup
- `sv_attr_num` (function) `src/svg_render.c:113` `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)` -- Numeric attribute, or `dflt` when absent/malformed.
- `sv_root_len` (function) `src/svg_render.c:136` `static double sv_root_len(const sv_attr *at, size_t nat, const char *name)` -- The root's `width`/`height` in px: a bare number or any <length> (SVG 2 8.1), the last one written. * 0 when there...
- `sv_paint` (function) `src/svg_render.c:155` `static int sv_paint(const char *v, size_t vlen, int dflt)` -- Parses a paint value ("none" | "currentColor" | any CSS colour) into the packed form the shapes carry: >= 0 RGB, -1...
- `sv_url_ref` (function) `src/svg_render.c:179` `static sv_span sv_url_ref(const char *v, size_t n)` -- if (!sv_span_copy(v, vlen, buf, sizeof buf)) return dflt; if (buf[0] == '\0') return dflt; if (sv_span_eq(buf...
- `sv_mat_identity` (function) `src/svg_render.c:220` `static void sv_mat_identity(double *m)`
- `sv_mat_mul` (function) `src/svg_render.c:225` `static void sv_mat_mul(const double *a, const double *b, double *out)` -- double m[6]; sv_span fill_ref, stroke_ref;    /* the `#id` of a url() paint server sv_span clip_path...
- `sv_parse_transform` (function) `src/svg_render.c:238` `static void sv_parse_transform(const char *s, size_t n, double *m)` -- Parses a `transform` list and composes it onto ctx->m.
- `sv_style_next` (function) `src/svg_render.c:297` `static int sv_style_next(const char *s, size_t n, size_t *i,
                         const char ...` -- Reads one `name:value` declaration out of a style="" attribute.
- `sv_parse_dashes` (function) `src/svg_render.c:324` `static void sv_parse_dashes(const char *v, size_t vl, sv_ctx *ctx)` -- stroke-dasharray (SVG 2 13.5.6): none, or lengths in user units; a negative one, a percentage or * more than...
- `sv_path_fn` (function) `src/svg_render.c:342` `static sv_span sv_path_fn(const char *v, size_t n, int *even_odd)` -- for (size_t i = 0;;) { while (i < vl && (v[i] == ' ' || v[i] == ',' || v[i] == '\t' || v[i] == '\n' || v[i] ==...
- `sv_apply_prop` (function) `src/svg_render.c:360` `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,
                          const...` -- size_t i = 5; while (i < n && sv_is_space(v[i])) ++i; if (i + 7 < n && (sv_span_eq(v + i, 7, "evenodd") ||...
- `id` (function) `src/svg_render.c:420` `* one optional class and one optional id (comma lists split);`
- `sv_ident_ch` (function) `src/svg_render.c:439` `static int sv_ident_ch(char c)`
- `sv_rule_selector` (function) `src/svg_render.c:445` `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)` -- int         spec;               /* id 100, class 10, type 1 } sv_rule; typedef struct sv_sheet { sv_rule...
- `sv_sheet_parse` (function) `src/svg_render.c:469` `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)` -- } while (i < n) { char k = s[i++]; size_t st = i; while (i < n && sv_ident_ch(s[i])) ++i; if (i == st) return 0; if...
- `sv_sheet_collect` (function) `src/svg_render.c:512` `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)` -- for (size_t k = ps; k <= pe && sh->n < SV_MAX_RULES; ++k) { if (k == pe || s[k] == ',') { sv_rule r; if...
- `sv_has_token` (function) `src/svg_render.c:529` `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)` -- if (m[i] != '<' || !sv_span_eq(m + i + 1, 5, "style")) continue; if (sv_ident_ch(m[i + 6])) continue;           /*...
- `sv_rule_matches` (function) `src/svg_render.c:540` `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,
                       ...`
- `sv_apply_decls` (function) `src/svg_render.c:560` `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)`
- `sv_ctx_from_attrs` (function) `src/svg_render.c:572` `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,
                       ...` -- Folds every presentation attribute of the current tag, then the matching rules of the SVG's own <style> (ascending...
- `sv_ctx_from_inline_root` (function) `src/svg_render.c:601` `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)` -- The outer <svg> of inline markup: opacity and transform declared in its `style` belong to its CSS * box, which the...
- `sv_new_shape` (function) `src/svg_render.c:634` `static sv_shape *sv_new_shape(sv_parser *P, int kind, const sv_ctx *ctx)`
- `sv_parse_points` (function) `src/svg_render.c:668` `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)` -- sh->clip = ctx->clip; sh->clip_geometry = P->in_clip != 0; sh->fill_grad = sh->stroke_grad = -1; if (!P->in_clip &&...
- `sv_new_seg` (function) `src/svg_render.c:688` `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)`
- `sv_seg_move` (function) `src/svg_render.c:696` `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)`
- `sv_seg_line` (function) `src/svg_render.c:703` `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)`
- `sv_seg_cubic` (function) `src/svg_render.c:710` `static int sv_seg_cubic(sv_image *im, sv_shape *sh,
                        double x1, double y1,...`
- `sv_arc_to_cubics` (function) `src/svg_render.c:724` `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,
                            double x0, do...` -- Endpoint-parameterised elliptical arc -> up to 4 cubic segments (F.6.5 of the SVG spec).
- `sv_flag` (function) `src/svg_render.c:802` `static int sv_flag(const char *s, size_t n, size_t *i, double *out)` -- An arc flag (SVG 1.1 path grammar): exactly one '0' or '1' character, with no separator required after it -- `a5 5 0...
- `sv_parse_path` (function) `src/svg_render.c:813` `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)` -- Parses path data.
- `point` (function) `src/svg_render.c:892` `* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');`
- `sv_scan_attrs` (function) `src/svg_render.c:981` `static void sv_scan_attrs(const char *s, size_t n, size_t *i,
                          sv_attr *...` -- Scans the attributes of a tag whose body starts at s[*i] (just past the name). * Stops at '>' and reports whether...
- `sv_skip_subtree` (function) `src/svg_render.c:1027` `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)` -- Skips to just past the matching close tag of `name`, honouring nesting.
- `sv_collect_text` (function) `src/svg_render.c:1059` `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)` -- Collects the literal text of the element that just opened, up to its close tag, * into a bounded buffer.
- `sv_fit` (function) `src/svg_render.c:1077` `void sv_fit(const sv_image *img, double dw, double dh,
            double *scale_x, double *scale...`
- `sv_aspect` (function) `src/svg_render.c:1102` `static void sv_aspect(const sv_attr *at, size_t nat, sv_image *out)` -- int by_x = (img->fit == SV_FIT_SLICE) ? sx > sy : sx < sy; sx = sy = by_x ? sx : sy; ox = (dw - uw * sx) *...
- `sv_parse` (function) `src/svg_render.c:1131` `sv_status sv_parse(const char *markup, size_t len, sv_image *out)`
- `sv_parse_ex` (function) `src/svg_render.c:1135` `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)`
- `sv_parse_box` (function) `src/svg_render.c:1139` `sv_status sv_parse_box(const char *markup, size_t len, sv_image *out, int root_fill,
            ...`
- `sv_viewbox` (function) `src/svg_render.c:1144` `static int sv_viewbox(const sv_attr *at, size_t nat, double v[4])`
- `sv_index_ids` (function) `src/svg_render.c:1157` `static void sv_index_ids(sv_parser *P)`
- `sv_read_tag` (function) `src/svg_render.c:1182` `static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t)`
- `sv_find` (function) `src/svg_render.c:1193` `static int sv_find(sv_parser *P, sv_span ref, size_t *at, sv_tag *t)` -- sv_attr     at[SV_MAX_ATTRS]; } sv_tag; static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t) { size_t p...
- `sv_href` (function) `src/svg_render.c:1205` `static sv_span sv_href(const sv_tag *t)`
- `sv_attr_len` (function) `src/svg_render.c:1213` `static double sv_attr_len(const sv_attr *at, size_t nat, const char *name, double dflt, double ref)` -- sv_read_tag(P, *at, t); return 1; } return 0; } static sv_span sv_href(const sv_tag *t) { size_t n = 0; const char...
- `sv_vw` (function) `src/svg_render.c:1221` `static double sv_vw(const sv_image *im)`
- `sv_vh` (function) `src/svg_render.c:1222` `static double sv_vh(const sv_image *im)`
- `sv_stop_prop` (function) `src/svg_render.c:1224` `static void sv_stop_prop(sv_stop *st, const char *n, size_t nl, const char *v, size_t vl)`
- `sv_stop_decls` (function) `src/svg_render.c:1237` `static void sv_stop_decls(sv_stop *st, const char *d, size_t dl)`
- `sv_grad_stops` (function) `src/svg_render.c:1244` `static void sv_grad_stops(const sv_parser *P, const sv_tag *t, sv_grad *g)` -- if (sv_span_eq(v, vl, "transparent")) st->opacity = 0.0; } else if (sv_span_eq(n, nl, "stop-opacity") &&...
- `sv_grad_read` (function) `src/svg_render.c:1273` `static void sv_grad_read(sv_parser *P, const sv_tag *t, sv_grad *g, int depth)` -- for (size_t k = 0; k < c.nat; ++k) sv_stop_prop(&st, c.at[k].name, c.at[k].nlen, c.at[k].val, c.at[k].vlen); for...
- `sv_grad_of` (function) `src/svg_render.c:1298` `static int sv_grad_of(sv_parser *P, sv_span ref)`
- `sv_overlay_of` (function) `src/svg_render.c:1331` `static int sv_overlay_of(sv_parser *P, sv_span ref)` -- The one filter drawn (spec/svg_render.md 4e): the colour overlay drawing programs export -- a flood, * kept `in` the...
- `sv_take_clip` (function) `src/svg_render.c:1367` `static void sv_take_clip(sv_parser *P, sv_ctx *ctx, int use_depth)` -- The clip of ctx's own clip-path and mask, on top of the inherited one.
- `sv_use` (function) `src/svg_render.c:1412` `static void sv_use(sv_parser *P, const sv_tag *u, const sv_ctx *ctx, int use_depth)` -- sv_walk(P, t.body, SV_WALK_CONTENT, (sv_span){ t.name, t.nlen }, &c, 0, use_depth + 1, &seen); P->in_clip = 0; if...
- `sv_walk` (function) `src/svg_render.c:1424` `sv_walk(P, at, SV_WALK_ONE, (sv_span)`
- `sv_walk` (function) `src/svg_render.c:1440` `static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,
         ...`
- `stack` (function) `src/svg_render.c:1447` `* be able to drive the C stack (spec 2, SV_MAX_DEPTH);`
- `sv_parse_root` (function) `src/svg_render.c:1643` `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,
    ...`
- `sv_walk` (function) `src/svg_render.c:1683` `sv_walk(&P, 0, SV_WALK_ALL, (sv_span)`

## src/tab.c
Depends on: `include/file_grant.h`, `include/gpu_proc.h`, `src/tab_internal.h`
- `parse_worker_fd` (function) `src/tab.c:17` `static int parse_worker_fd(const char *s, int *out)` -- (include/tab.h, spec/tab.md).
- `tab_parse_worker_args` (function) `src/tab.c:29` `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
- `tab_worker_dispatch` (function) `src/tab.c:39` `void tab_worker_dispatch(int argc, char **argv)`
- `ignore_sigpipe` (function) `src/tab.c:49` `void ignore_sigpipe(void)` -- A write to a dead child must not kill the parent with SIGPIPE.
- `tab_refresh_alive` (function) `src/tab.c:56` `void tab_refresh_alive(tab *t)`
- `read_console` (function) `src/tab.c:76` `int read_console(int fd, fb_buffer *out)` -- Reads the console section written by write_console into out (a zero-initialised fb_buffer).
- `write_op` (function) `src/tab.c:114` `int write_op(tab *t, uint8_t op)` -- Writes the opcode of an operation answered with a view, after OP_LAZY while the last * view-carrying reply reached...
- `send_request` (function) `src/tab.c:121` `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` -- Writes the opcode of an operation answered with a view, after OP_LAZY while the last * view-carrying reply reached...
- `io_failure` (function) `src/tab.c:131` `tab_status io_failure(tab *t)`
- `lifeline_forked` (function) `src/tab.c:141` `static void lifeline_forked(void)` -- The lifeline (spec/tab.md, tanda 117): a pipe whose only write end is this process's, so the * kernel closes it when...
- `lifeline_open` (function) `src/tab.c:145` `static void lifeline_open(void)`
- `lifeline_hold` (function) `src/tab.c:159` `static void lifeline_hold(void)` -- Child, before exec: SIGKILL me when the lifeline's writer is gone.
- `exec_worker_child` (function) `src/tab.c:174` `static void exec_worker_child(int rfd, int wfd)` -- Child half of the fork: re-exec a fresh worker image so it inherits NONE of the parent's address space (no other...
- `spawn_worker` (function) `src/tab.c:201` `static tab_status spawn_worker(tab_spawned *sp)` -- Forks and execs one confined worker WITHOUT waiting for its handshake.
- `reap_spawned` (function) `src/tab.c:233` `static void reap_spawned(const tab_spawned *sp, int kill_it)`
- `adopt_worker` (function) `src/tab.c:242` `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` -- sp->resp_r = resp[0]; sp->pid = pid; return TAB_OK; } static void reap_spawned(const tab_spawned *sp, int kill_it) {...
- `tab_prewarm` (function) `src/tab.c:264` `void tab_prewarm(void)`
- `tab_prewarmed` (function) `src/tab.c:270` `int tab_prewarmed(void)`
- `tab_prewarmed_pid` (function) `src/tab.c:277` `int tab_prewarmed_pid(void)`
- `tab_shutdown_spare` (function) `src/tab.c:284` `void tab_shutdown_spare(void)`
- `tab_open` (function) `src/tab.c:293` `tab_status tab_open(tab **out)`
- `tab_set_live_frames` (function) `src/tab.c:316` `void tab_set_live_frames(tab *t, int on)`
- `tab_set_webgl` (function) `src/tab.c:318` `int tab_set_webgl(tab *t, int on, const char *exe)`
- `tab_set_text` (function) `src/tab.c:337` `void tab_set_text(tab *t, tab_text_fn fn)`
- `tab_set_layout` (function) `src/tab.c:341` `void tab_set_layout(tab *t, tab_layout_fn fn, void *ctx)`
- `tab_set_media_decoder` (function) `src/tab.c:347` `void tab_set_media_decoder(tab *t, tab_media_fn fn, tab_pcm_fn pcm)`
- `tab_set_mse` (function) `src/tab.c:353` `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))`
- `tab_set_fetcher` (function) `src/tab.c:361` `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
- `tab_retire_batch` (function) `src/tab.c:367` `void tab_retire_batch(tab *t)`
- `tab_set_async_fetcher` (function) `src/tab.c:378` `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
- `tab_set_css_sink` (function) `src/tab.c:386` `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
- `tab_set_op_net_budget_ms` (function) `src/tab.c:392` `void tab_set_op_net_budget_ms(tab *t, int ms)`
- `tab_set_net_allowed` (function) `src/tab.c:396` `void tab_set_net_allowed(tab *t, int allowed)`
- `tab_set_inline_handlers` (function) `src/tab.c:401` `void tab_set_inline_handlers(tab *t, int on)`
- `tab_set_csp` (function) `src/tab.c:405` `int tab_set_csp(tab *t, const char *list)`
- `tab_set_lazy_ticks` (function) `src/tab.c:414` `void tab_set_lazy_ticks(tab *t, int on)`
- `tab_page_keep_view` (function) `src/tab.c:419` `void tab_page_keep_view(tab_page *prev, tab_page *next)`
- `tab_set_css_allowed` (function) `src/tab.c:430` `void tab_set_css_allowed(tab *t, int allowed)`
- `tab_last_subreq_stats` (function) `src/tab.c:435` `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
- `tab_last_phases` (function) `src/tab.c:440` `void tab_last_phases(const tab *t, uint64_t us[TAB_PH_N])`
- `tab_set_identity` (function) `src/tab.c:444` `void tab_set_identity(tab *t, const char *serialized)`
- `tab_set_has_opener` (function) `src/tab.c:452` `void tab_set_has_opener(tab *t, int on)`
- `tab_set_frame_id` (function) `src/tab.c:456` `void tab_set_frame_id(tab *t, int id)`
- `tab_set_frame_names` (function) `src/tab.c:461` `void tab_set_frame_names(tab *t, const char *names)`
- `tab_set_viewport_w` (function) `src/tab.c:467` `void tab_set_viewport_w(tab *t, int px)`
- `tab_set_viewport` (function) `src/tab.c:472` `void tab_set_viewport(tab *t, int w, int h)`
- `tab_set_extensions` (function) `src/tab.c:476` `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)`
- `tab_set_cookie_jar` (function) `src/tab.c:487` `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn, const char *top)`
- `tab_subreq_permitted` (function) `src/tab.c:494` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
- `tab_report_response_headers` (function) `src/tab.c:508` `void tab_report_response_headers(const char *lines)`
- `tab_watch_response_headers` (function) `src/tab.c:520` `void tab_watch_response_headers(void)`
- `tab_take_response_headers` (function) `src/tab.c:526` `char *tab_take_response_headers(void)`
- `tab_report_final_url` (function) `src/tab.c:535` `void tab_report_final_url(const char *url)`
- `tab_take_final_url` (function) `src/tab.c:540` `char *tab_take_final_url(void)`
- `tab_inflight_request_headers` (function) `src/tab.c:546` `const char *tab_inflight_request_headers(void)`
- `tab_write_reply` (function) `src/tab.c:552` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...` -- Writes one reply [status:int32][body_len][body][ctype_len][ctype][hdr_len][hdrs][ms:int32] on req_fd * (the worker...
- `tab_write_full` (function) `src/tab.c:560` `&& tab_write_full(t->req_fd, &rlen, sizeof rlen) == 0 && (rlen == 0 || tab_write_full(t->req_fd, rbody, rlen) == 0)...`
- `fn` (function) `src/tab.c:589` `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
- `tab_fetch_one` (function) `src/tab.c:598` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...`
- `tab_read_subreq_fields` (function) `src/tab.c:606` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...` -- g_inflight_active = 0; *out_hdrs = g_inflight_resp;      /* ownership moves to the caller g_inflight_resp = NULL...
- `tab_op_budget_us` (function) `src/tab.c:617` `int64_t tab_op_budget_us(const tab *t)`
- `tab_note_css_served` (function) `src/tab.c:621` `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
- `tab_serve_subreq` (function) `src/tab.c:637` `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` -- Handles one TAG_SUBREQ frame on the response pipe: reads the worker's subresource request, gates it on the grants...
- `tab_net_fn_free` (function) `src/tab.c:668` `void tab_net_fn_free(void *p)`
- `tab_batch_fill` (function) `src/tab.c:675` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`

## src/tab_child.c
Depends on: `include/gl_wire.h`, `include/js_webauthn.h`, `include/sri.h`, `src/tab_internal.h`
- `child_cq_width` (function) `src/tab_child.c:17` `static int child_cq_width(void *ctx, dom_node_id node)` -- pv_cq_src.width: the element's laid-out border-box width from the last geometry * table the parent sent, or -1 (no...
- `child_cq` (function) `src/tab_child.c:31` `pv_cq_src *child_cq(child_state *cs)`
- `child_now_us` (function) `src/tab_child.c:57` `uint64_t child_now_us(void)`
- `child_sheets` (function) `src/tab_child.c:61` `shc_cache *child_sheets(child_state *cs)`
- `child_state_now` (function) `src/tab_child.c:70` `static cch_state *child_state_now(child_state *cs)` -- uint64_t child_now_us(void) { return (uint64_t)(prof_now_ms() * 1000.0); } shc_cache *child_sheets(child_state *cs)...
- `child_state_serial` (function) `src/tab_child.c:74` `static unsigned child_state_serial(child_state *cs)`
- `child_state_drawn` (function) `src/tab_child.c:79` `void child_state_drawn(child_state *cs, double ms)`
- `child_state_stale` (function) `src/tab_child.c:85` `int child_state_stale(child_state *cs)`
- `child_pointer_state` (function) `src/tab_child.c:93` `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)`
- `child_reset_page` (function) `src/tab_child.c:110` `void child_reset_page(child_state *cs)`
- `sig_mix` (function) `src/tab_child.c:157` `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
- `computed_signature` (function) `src/tab_child.c:165` `static uint64_t computed_signature(dom_index *idx)` -- What the retained cascade depends on: every <style> text plus the attributes of <html>/<body> (class/data-* theme...
- `child_computed_style` (function) `src/tab_child.c:208` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...` -- Element h's style from the page's CURRENT cascade (spec/js_computed_style.md).
- `net_reply_free` (function) `src/tab_child.c:312` `static void net_reply_free(net_reply *r)`
- `child_write_subreq` (function) `src/tab_child.c:315` `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...` -- for (char *c = tagbuf; *c != '\0'; ++c) if (*c >= 'A' && *c <= 'Z') *c = (char)(*c + 32); ccm_input in = { &st...
- `child_cookie_forget` (function) `src/tab_child.c:342` `void child_cookie_forget(child_state *cs)`
- `child_cookie` (function) `src/tab_child.c:346` `const char *child_cookie(void *vctx, const char *set)` -- jck_fn: one answer serves until something may change the jar (a write, a response, the next * operation); outside...
- `child_read_reply` (function) `src/tab_child.c:364` `static int child_read_reply(child_state *cs, net_reply *out)` -- size_t n = set != NULL ? strlen(set) : 0, rl = 0; if (n > CK_MAX_LINE) return cs->cookie; child_cookie_forget(cs)...
- `child_fetch` (function) `src/tab_child.c:393` `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
- `fd_read_io` (function) `src/tab_child.c:408` `static int fd_read_io(void *c, void *buf, size_t n)`
- `fd_write_io` (function) `src/tab_child.c:409` `int fd_write_io(void *c, void *buf, size_t n)`
- `child_text` (function) `src/tab_child.c:412` `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m...` -- out_status = 0; *out_body = NULL; *out_body_len = 0; *out_ctype = NULL; if (out_headers != NULL) *out_headers =...
- `send_media` (function) `src/tab_child.c:433` `static int send_media(child_state *cs, uint8_t tag, const uint8_t *bytes, size_t len)` -- jm_frames_fn: the media bytes go to the trusted parent, which decodes them in the isolated decoder process; the...
- `child_media_frames` (function) `src/tab_child.c:441` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)`
- `child_media_pcm` (function) `src/tab_child.c:448` `int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out)` -- if (cs == NULL || !cs->net_active || cs->subreq_used >= TAB_MAX_SUBREQ || bytes == NULL || len == 0 || len >...
- `child_mse` (function) `src/tab_child.c:455` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)` -- int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out) { child_state *cs = (child_state...
- `child_fetch_async` (function) `src/tab_child.c:489` `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...` -- uint32_t st = 0; size_t rl = 0; if (tab_read_full(cs->rfd, &st, sizeof st) != 0 || tab_read_full(cs->rfd, &rl...
- `child_net_drain` (function) `src/tab_child.c:505` `void child_net_drain(child_state *cs, int settle_ms)` -- Delivers the deferred replies that arrive within settle_ms (all rounds share it; 0 = only * what is already finished).
- `put_literal` (function) `src/tab_child.c:549` `static char *put_literal(char *w, const char *s)` -- Writes s at w as the inside of a JS string literal: every byte outside [A-Za-z0-9] is escaped (\xHH below * 0x80...
- `child_start_parser_async` (function) `src/tab_child.c:564` `int child_start_parser_async(child_state *cs, const char *src, const char *integrity)` -- Hands a parser-inserted <script async src> to the page's dynamic-script loader (js_dynscript __startParserAsync)...
- `child_sri_ok` (function) `src/tab_child.c:588` `int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char...`
- `prof_now_ms` (function) `src/tab_child.c:597` `double prof_now_ms(void)` -- free(code); if (ok) (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS); return ok ?
- `prof_on` (function) `src/tab_child.c:602` `int prof_on(void)`
- `prof_lap` (function) `src/tab_child.c:607` `void prof_lap(const char *what, double *t0)`
- `run_js` (function) `src/tab_child.c:618` `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
- `child_load` (function) `src/tab_child.c:645` `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
- `buffer` (function) `src/tab_child.c:719` `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
- `FB_MAX_FILE_BYTES` (function) `src/tab_child.c:760` `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
- `budget_remaining_ms` (function) `src/tab_child.c:790` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` -- Milliseconds of `budget_ms` still left since `start` (CLOCK_MONOTONIC), 0 if spent. * Used to share one page-wide JS...
- `ctype_is_javascript` (function) `src/tab_child.c:804` `int ctype_is_javascript(const char *ctype)` -- Content-Type gate for an external script's response (anti type-confusion, fail closed for real content types)...
- `ctype_is_css` (function) `src/tab_child.c:813` `int ctype_is_css(const char *ctype)` -- Content-Type gate for an external stylesheet (Hito 27), same shape as the script gate: a missing/empty type is...
- `log_external_skip` (function) `src/tab_child.c:821` `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...` -- Freebug note about an external subresource (script/stylesheet) that was not used (skipped or refused).
- `run` (function) `src/tab_child.c:834` `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`

## src/tab_child_base.c
Depends on: `src/tab_internal.h`
- `child_base` (function) `src/tab_child_base.c:13` `const char *child_base(child_state *cs)`
- `child_base_forget` (function) `src/tab_child_base.c:33` `void child_base_forget(child_state *cs)`
- `child_abs` (function) `src/tab_child_base.c:39` `const char *child_abs(child_state *cs, const char *url, char *out, size_t cap)`
- `child_write_view` (function) `src/tab_child_base.c:44` `int child_write_view(int wfd, child_state *cs, pv_view *v)`

## src/tab_child_box.c
Depends on: `src/tab_internal.h`
- `px_of` (function) `src/tab_child_box.c:18` `static int px_of(int v, int pm, int base)`
- `tag_is` (function) `src/tab_child_box.c:23` `static int tag_is(child_state *cs, dom_node_id h, const char *const *names, size_t n)`
- `edges_of` (function) `src/tab_child_box.c:32` `static cb_edges edges_of(child_state *cs, dom_node_id h, const css_style *st, int base)` -- static int px_of(int v, int pm, int base) { if (v == CSS_LEN_UNSET || v == CSS_LEN_AUTO) v = 0; return v +...
- `style_of` (function) `src/tab_child_box.c:53` `static int style_of(child_state *cs, dom_node_id h, css_style *st, char disp[32])`
- `block_level` (function) `src/tab_child_box.c:60` `static int block_level(const char *d)`
- `content_of` (function) `src/tab_child_box.c:65` `static void content_of(child_state *cs, dom_node_id h, const css_style *st, const jg_rect *r, int...` -- } static int style_of(child_state *cs, dom_node_id h, css_style *st, char disp[32]) { double fp; int inh, item; if...
- `below_siblings` (function) `src/tab_child_box.c:74` `static int below_siblings(child_state *cs, dom_node_id parent, dom_node_id h, int top)` -- static int block_level(const char *d) { return strcmp(d, "block") == 0 || strcmp(d, "list-item") == 0 || strcmp(d...
- `hold_item_margins` (function) `src/tab_child_box.c:86` `static void hold_item_margins(child_state *cs, dom_node_id h, css_style *st, jg_rect *out)` -- The margins of flex and grid items are inside their container (Flexbox 1 4.2): they never collapse * through it. st...
- `resolve` (function) `src/tab_child_box.c:102` `static int resolve(child_state *cs, dom_node_id h, jg_rect *out, int depth)`
- `child_rect` (function) `src/tab_child_box.c:156` `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2])` -- out->node = h; out->y = below_siblings(cs, p, h, y); } /* text that overflows its block stays its extent, never its...

## src/tab_child_csp.c
Depends on: `include/js_csp.h`, `src/tab_internal.h`
- `refused` (function) `src/tab_child_csp.c:14` `static void refused(child_state *cs, const char *what, cspm_kind k, const char *url)` -- tab_child_csp -- the page's Content-Security-Policy in the worker (spec/csp.md): the scripts of its source, what its...
- `child_csp_metas` (function) `src/tab_child_csp.c:21` `int child_csp_metas(child_state *cs)`
- `child_csp_install` (function) `src/tab_child_csp.c:38` `int child_csp_install(child_state *cs)`
- `child_csp_script_ok` (function) `src/tab_child_csp.c:40` `int child_csp_script_ok(child_state *cs, const hp_script *s)`
- `child_csp_request_ok` (function) `src/tab_child_csp.c:55` `int child_csp_request_ok(child_state *cs, const char *url, const char *req_headers)`

## src/tab_child_css.c
Depends on: `include/data_url.h`, `include/js_adopt.h`, `include/js_link.h`, `include/json_lite.h`, `include/link_sheets.h`, `include/req_meta.h`, `src/tab_internal.h`
- `css_text_put` (function) `src/tab_child_css.c:16` `static int css_text_put(css_text *t, const char *s, size_t n)`
- `css_text_emit` (function) `src/tab_child_css.c:33` `static int css_text_emit(void *ctx, const char *s, size_t n)`
- `child_get_sheet` (function) `src/tab_child_css.c:40` `static char *child_get_sheet(child_state *cs, const char *kind, const char *url, const char *inte...` -- GETs one stylesheet through the trusted parent (TAG_SUBREQ: the full network policy applies) and accepts it only as...
- `css_text_wrap` (function) `src/tab_child_css.c:83` `static int css_text_wrap(css_text *t, const ci_import *cond)` -- Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper.
- `sheet_expand` (function) `src/tab_child_css.c:112` `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...` -- Writes into out the sheet's @import tree (spec/css_import.md) -- each imported sheet fetched like a <link>, expanded...
- `extern_append` (function) `src/tab_child_css.c:162` `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)` -- Appends t to the external CSS.
- `extern_css_append` (function) `src/tab_child_css.c:178` `static void extern_css_append(child_state *cs, const css_text *t, const char *src)`
- `sheet_text` (function) `src/tab_child_css.c:183` `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...` -- if (grown == NULL) return; cs->extern_css = grown; memcpy(cs->extern_css + cs->extern_css_len, t->p, t->n); if...
- `ext_css_first` (function) `src/tab_child_css.c:195` `static void ext_css_first(child_state *cs)` -- cs->extern_css = the applied <link> sheets in tree order, each under its media condition, then * the @import trees...
- `adopted_last` (function) `src/tab_child_css.c:205` `static void adopted_last(child_state *cs)` -- cs->extern_css = the applied <link> sheets in tree order, each under its media condition, then * the @import trees...
- `child_ext_css_compose` (function) `src/tab_child_css.c:227` `void child_ext_css_compose(child_state *cs)`
- `links_compose` (function) `src/tab_child_css.c:235` `static void links_compose(child_state *cs)`
- `links_scan` (function) `src/tab_child_css.c:266` `static int links_scan(child_state *cs)` -- extern_css_append(cs, &t, e->url); else log_external_skip(&cs->log, "stylesheet", "dropped (over budget or...
- `inline_imports_fetch` (function) `src/tab_child_css.c:299` `static void inline_imports_fetch(child_state *cs)` -- The @import trees of the document's inline <style> sheets (their own text is read from the DOM * by page_view).
- `sheet_keep_source` (function) `src/tab_child_css.c:325` `static void sheet_keep_source(child_state *cs, uint32_t id, const char *url, const char *body, si...` -- const char *media = dom_get_attribute(cs->idx, st[i], "media", NULL); int lm = ci_link_media(media, media != NULL ?...
- `link_sheet` (function) `src/tab_child_css.c:338` `static int link_sheet(void *vctx, dom_node_id h, int who, const char *set, size_t set_len, const ...` -- #define TAB_EXT_PATH_CAP 1024   /* over any package path static void sheet_keep_source(child_state *cs, uint32_t id...
- `window` (function) `src/tab_child_css.c:372` `* the net window (cs->net_active). */
void child_fetch_stylesheets(child_state *cs)`
- `child_links_free` (function) `src/tab_child_css.c:397` `void child_links_free(child_state *cs)`
- `link_accept` (function) `src/tab_child_css.c:405` `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)` -- inline_imports_fetch(cs); links_compose(cs); cs->links_gen = dom_mutation_count(cs->idx); if (cs->js != NULL)...
- `link_reply` (function) `src/tab_child_css.c:421` `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,
                   ...` -- for (size_t i = 0; i < lks_count(cs->links) && e == NULL; ++i) if (lks_at(cs->links, i)->id == id) e =...
- `child_links_install` (function) `src/tab_child_css.c:440` `int child_links_install(child_state *cs)`
- `child_links_sync` (function) `src/tab_child_css.c:446` `void child_links_sync(child_state *cs)` -- Follows what scripts did to the page's <link> elements: new sheets are requested, removed, * disabled or re-targeted...
- `child_user_css` (function) `src/tab_child_css.c:469` `void child_user_css(child_state *cs, const char *code, size_t n, int remove)`
- `child_js_flush` (function) `src/tab_child_css.c:501` `void child_js_flush(child_state *cs)`

## src/tab_child_ev.c
Depends on: `include/webcrypto.h`, `src/tab_internal.h`
- `child_new_faces` (function) `src/tab_child_ev.c:18` `static char *child_new_faces(child_state *cs, size_t *len)` -- The @font-face blocks the page's sheets gained since the last response, whatever brought them in: a * <style> a...
- `write_page_op` (function) `src/tab_child_ev.c:34` `static int write_page_op(int wfd, int32_t kind, int32_t id, const char *data, size_t len)`
- `write_ws` (function) `src/tab_child_ev.c:42` `int write_ws(int wfd, child_state *cs)` -- Writes the WebSocket block of a response: [n:int32] then per op * [kind:int32][id:int32][len][bytes] (spec/js_dom.md...
- `write_storage` (function) `src/tab_child_ev.c:63` `int write_storage(int wfd, child_state *cs)` -- int32_t cnt = (int32_t)(n + nx + (faces_len > 0 ?
- `stored_free` (function) `src/tab_child_ev.c:79` `static void stored_free(tab_stored *s)`
- `read_seeds` (function) `src/tab_child_ev.c:84` `static int read_seeds(int rfd, tab_stored *s)` -- if (!dirty) len = 0; rc = (tab_write_full(wfd, &dirty, sizeof dirty) == 0 && tab_write_full(wfd, &len, sizeof len)...
- `write_opens` (function) `src/tab_child_ev.c:96` `int write_opens(int wfd, child_state *cs)` -- /* The storage seeds of OP_LOAD, one per area: [len][snapshot]. -1: *s may hold what was read. static int...
- `child_next_timer_ms` (function) `src/tab_child_ev.c:108` `int32_t child_next_timer_ms(child_state *cs)` -- Smallest pending JS timer delay (__nextTimerMs), or -1 when JS is absent, the * eval fails, or nothing is pending.
- `child_handle_mutation` (function) `src/tab_child_ev.c:119` `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                        ...`
- `child_reply_after_event` (function) `src/tab_child_ev.c:129` `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` -- default_action: 0 cancelled, nonzero proceeds; 2 (a host key) = taken by a focused text control, * reported as...
- `child_handle_mutation_ex` (function) `src/tab_child_ev.c:136` `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                     ...` -- cs->op_lazy (the parent said OP_LAZY): when the tree still has the mutation count the last derived * view was built...
- `here` (function) `src/tab_child_ev.c:177` `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
- `tab_write_full` (function) `src/tab_child_ev.c:241` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) &&...`
- `child_handle_click` (function) `src/tab_child_ev.c:261` `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
- `navigation` (function) `src/tab_child_ev.c:267` `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
- `child_handle_event` (function) `src/tab_child_ev.c:309` `static void child_handle_event(int wfd, child_state *cs)`
- `pointer_target` (function) `src/tab_child_ev.c:355` `static dom_node_id pointer_target(child_state *cs, dom_node_id named, double x, double y)` -- The element a pointer event is about.
- `child_handle_mouse` (function) `src/tab_child_ev.c:371` `static void child_handle_mouse(int wfd, child_state *cs)` -- Handles a mouse DOM event (OP_MOUSE).
- `viewport_h_of` (function) `src/tab_child_ev.c:405` `static int viewport_h_of(int vp)`
- `child_set_viewport` (function) `src/tab_child_ev.c:412` `static void child_set_viewport(child_state *cs, int vp)` -- The page is shown at another size -- the window's, or the box a frame's page gives it, known only once laid * out...
- `child_handle_geom` (function) `src/tab_child_ev.c:426` `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` -- OP_GEOM (spec/js_geom.md): installs the parent's laid-out geometry into the page's JS, aggregated into ancestors...
- `child_handle_submit` (function) `src/tab_child_ev.c:443` `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` -- Fires a submit event on the form enclosing node_id.
- `child_pause` (function) `src/tab_child_ev.c:474` `static char *child_pause(void *vcs, const char *state, size_t n)` -- prevented = jd_fire_submit_from(cs->js, form_id, node_id); ok = 1; } } uint8_t rtag = TAG_RESULT; int32_t k = ok ?
- `child_debug_attach` (function) `src/tab_child_ev.c:488` `void child_debug_attach(child_state *cs)`
- `child_debug_op` (function) `src/tab_child_ev.c:495` `static int child_debug_op(child_state *cs, int rfd)` -- char *cmd = len != 0 ?
- `child_handle_eval` (function) `src/tab_child_ev.c:512` `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` -- Response: [ok:int32][is_exception:int32][value_len][value]. ok==0 means a worker-level failure (no page loaded); a...
- `child_handle_decode_image` (function) `src/tab_child_ev.c:572` `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
- `child_handle_decode_image_data` (function) `src/tab_child_ev.c:601` `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` -- data: URI images: the parent only checked the URI's shape (du_shape_ok, no interpretation); decoding the hostile...
- `gen_session_key` (function) `src/tab_child_ev.c:621` `static uint64_t gen_session_key(void)`
- `tab_worker_run` (function) `src/tab_child_ev.c:641` `void tab_worker_run(int rfd, int wfd)` -- The confined request loop.
- `EPIPE` (function) `src/tab_child_ev.c:643` `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
- `tzset` (function) `src/tab_child_ev.c:659` `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
- `depth` (function) `src/tab_child_ev.c:675` `* defense in depth (seccomp already excludes open/socket/exec);`
- `jx_port_deliver` (function) `src/tab_child_ev.c:755` `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0
                    && wlen > 2 && ...`

## src/tab_child_js.c
Depends on: `include/data_url.h`, `include/js_webgl.h`, `include/json_lite.h`, `src/tab_internal.h`
- `tab_url_resolve` (function) `src/tab_child_js.c:16` `int tab_url_resolve(void *ctx, const char *base, const char *ref,
                    char *out, ...`
- `tab_mod_resolve` (function) `src/tab_child_js.c:30` `static int tab_mod_resolve(void *host, const char *base, const char *spec,
                      ...` -- Resolves a module specifier against the importing module's URL.
- `URL` (function) `src/tab_child_js.c:36` `* base that IS a URL (a module, a data: URL) is left alone. */ if (!url_has_scheme(base) && cs != NULL &&...`
- `tab_mod_fetch` (function) `src/tab_child_js.c:60` `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` -- Loads a module's source through the trusted parent (TAG_SUBREQ: the full network policy applies), only inside a...
- `write_history` (function) `src/tab_child_js.c:82` `int write_history(int wfd, child_state *cs)` -- Writes the history block of a response: [len][ops "K url\n"...][go:int32] * (spec/js_dom.md 7e).
- `autofocus_node` (function) `src/tab_child_js.c:111` `static dom_node_id autofocus_node(const dom_index *idx)` -- void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom) { top = 0.0; bottom = 0.0...
- `write_scroll` (function) `src/tab_child_js.c:129` `int write_scroll(int wfd, child_state *cs)` -- The page's pending scroll request (spec/scroll_req.md): [SRQ_WIRE_N x int32] then, for SRQ_ELEMENT, the target's...
- `child_prescript_view` (function) `src/tab_child_js.c:187` `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
             ...` -- The pre-script view, rebuilt on demand.
- `child_send_preview` (function) `src/tab_child_js.c:219` `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` -- } free(texts); free(lens); } hp_free_scripts(scripts, nscripts); pv_view *view = NULL; if (pv_build_cq(doc, run_js...
- `child_ext_decode` (function) `src/tab_child_js.c:241` `wx_item *child_ext_decode(child_state *cs, size_t *n)`
- `ext_eval` (function) `src/tab_child_js.c:279` `static void ext_eval(child_state *cs, uint16_t ext, int world, const char *what, const char *src,...` -- One program of extension ext: in its isolated world, or (background, own page) in the page's * own global.
- `ext_eval_in` (function) `src/tab_child_js.c:283` `static void ext_eval_in(child_state *cs, uint16_t ext, int world, uint32_t key, const char *what,...`
- `ext_settle` (function) `src/tab_child_js.c:297` `static void ext_settle(child_state *cs)`
- `ext_offer` (function) `src/tab_child_js.c:304` `static int ext_offer(child_state *cs, uint16_t ext, char *chan)` -- js_status st = world ? js_world_eval(cs->js, key, src, len, name, &r) : js_eval_named(cs->js, src, len, name, &r)...
- `ext_boot` (function) `src/tab_child_js.c:310` `static void ext_boot(child_state *cs, uint16_t ext, int world, const char *what, char *src, size_...` -- static void ext_settle(child_state *cs) { (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS); child_js_flush(cs)...
- `ext_user_open` (function) `src/tab_child_js.c:335` `static int ext_user_open(child_state *cs, uint16_t ext, uint32_t ord, const wx_item *it)` -- Observers hear what the parser inserted up to the script about to run, or up to the end of the * document (all != 0).
- `ext_scripts` (function) `src/tab_child_js.c:349` `static void ext_scripts(child_state *cs, const wx_item *it, size_t n, uint16_t ext, wx_run_at at,...` -- static int ext_user_open(child_state *cs, uint16_t ext, uint32_t ord, const wx_item *it) { uint32_t key =...
- `child_ext_run` (function) `src/tab_child_js.c:373` `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)`
- `inject_head` (function) `src/tab_child_js.c:407` `static int inject_head(const char *d, size_t len, inject_msg *o)` -- if (fresh) { char chan[JX_NAME_LEN + 1]; const char *ch = ext_offer(cs, ext, chan) ? chan : NULL; char *src =...
- `inject_failed` (function) `src/tab_child_js.c:418` `static void inject_failed(child_state *cs, uint16_t ext, uint64_t id)`
- `child_ext_inject` (function) `src/tab_child_js.c:424` `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len)`
- `child_handle_load` (function) `src/tab_child_js.c:458` `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                  ...`
- `does` (function) `src/tab_child_js.c:574` `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js...`
- `libraries` (function) `src/tab_child_js.c:612` `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
- `buffer` (function) `src/tab_child_js.c:690` `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...`
- `WHERE` (function) `src/tab_child_js.c:830` `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
- `content` (function) `src/tab_child_js.c:911` `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
- `page` (function) `src/tab_child_js.c:919` `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
- `once` (function) `src/tab_child_js.c:985` `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
- `swap` (function) `src/tab_child_js.c:1001` `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
- `tab_write_full` (function) `src/tab_child_js.c:1017` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) &&...`

## src/tab_child_layout.c
Depends on: `src/tab_internal.h`
- `child_install_geometry` (function) `src/tab_child_layout.c:15` `int child_install_geometry(child_state *cs, const int32_t *words, size_t n)`
- `ask_parent` (function) `src/tab_child_layout.c:29` `static int32_t *ask_parent(child_state *cs, pv_view *v, size_t *n)` -- int child_install_geometry(child_state *cs, const int32_t *words, size_t n) { if (!cs->last_net || cs->js == NULL ||...
- `child_layout` (function) `src/tab_child_layout.c:39` `void child_layout(void *ctx)`

## src/tab_child_motion.c
Depends on: `src/tab_internal.h`
- `motion_event` (function) `src/tab_child_motion.c:10` `static void motion_event(void *user, int32_t node, int ev, int anim, uint32_t what, double after_...`
- `child_motion` (function) `src/tab_child_motion.c:17` `void child_motion(child_state *cs, const pv_view *v)`
- `child_motion_free` (function) `src/tab_child_motion.c:25` `void child_motion_free(child_state *cs)`

## src/tab_child_point.c
Depends on: `include/hit_stack.h`, `include/js_geom.h`, `src/tab_internal.h`
- `by_handle` (function) `src/tab_child_point.c:14` `static int by_handle(const void *a, const void *b)`
- `has` (function) `src/tab_child_point.c:19` `static int has(const dom_node_id *set, size_t n, dom_node_id h)`
- `step` (function) `src/tab_child_point.c:25` `static dom_node_id step(const dom_index *ix, dom_node_id p, dom_node_id c)` -- The sibling after c (first child of p when c is none) as the flat tree paints them: what a shadow root * brings...
- `next_in` (function) `src/tab_child_point.c:35` `static dom_node_id next_in(const dom_index *ix, const dom_node_id *set, size_t n, dom_node_id cur...` -- The sibling after c (first child of p when c is none) as the flat tree paints them: what a shadow root * brings...
- `stack_inputs` (function) `src/tab_child_point.c:50` `static void stack_inputs(child_state *cs, hs_elem *e)`
- `settle_blocks` (function) `src/tab_child_point.c:77` `static void settle_blocks(child_state *cs, double py)` -- The geometry of an element that has no box of its own is worked out once per layout: a plain block is as * wide as...
- `child_elements_at` (function) `src/tab_child_point.c:88` `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap)`


Next: [API_p30.md](API_p30.md)
