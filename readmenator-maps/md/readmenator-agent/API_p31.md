# API (page 31 of 32)
Previous: [API_p30.md](API_p30.md)

## src/url_clean.c
Depends on: `include/url_clean.h`
- `is_click_id` (function) `src/url_clean.c:8` `static int is_click_id(const char *name, size_t n)`
- `rewrite` (function) `src/url_clean.c:20` `static size_t rewrite(const char *url, char *out)` -- #include <string.h> static int is_click_id(const char *name, size_t n) { static const char *const ID[] = { "fbclid"...
- `ucl_strip` (function) `src/url_clean.c:46` `int ucl_strip(const char *url, char *out, size_t cap)`

## src/url_whatwg.c
Depends on: `include/url.h`, `include/url_whatwg.h`
- `put` (function) `src/url_whatwg.c:16` `static void put(sink *k, const char *d, size_t n)`
- `sink_cb` (function) `src/url_whatwg.c:31` `static lxb_status_t sink_cb(const lxb_char_t *data, size_t len, void *ctx)`
- `is_hex` (function) `src/url_whatwg.c:46` `static int is_hex(char c)`
- `lone_percent` (function) `src/url_whatwg.c:50` `static int lone_percent(const char *s, size_t n, size_t i)`
- `has_lone` (function) `src/url_whatwg.c:54` `static int has_lone(const char *s, size_t n)`
- `contains` (function) `src/url_whatwg.c:60` `static int contains(const char *s, size_t n, const char *pat, size_t pn)`
- `mark_pick` (function) `src/url_whatwg.c:67` `static int mark_pick(mark *m, const char *a, size_t an, const char *b, size_t bn)` -- static int has_lone(const char *s, size_t n) { for (size_t i = 0; i < n; ++i) if (lone_percent(s, n, i)) return 1...
- `marked` (function) `src/url_whatwg.c:86` `static char *marked(const mark *m, const char *s, size_t n, size_t *out_n)` -- const unsigned char u[3] = { 0xEE, 0x80, (unsigned char)(0x80u + k) }; for (int i = 0; i < 3; ++i) { m->raw[i] =...
- `unmark` (function) `src/url_whatwg.c:100` `static void unmark(const mark *m, sink *k)`
- `valid_utf8` (function) `src/url_whatwg.c:113` `static int valid_utf8(const char *s, size_t n)` -- static void unmark(const mark *m, sink *k) { if (m == NULL || m->raw[0] == 0 || k->s == NULL) return; size_t w = 0...
- `emit` (function) `src/url_whatwg.c:128` `static int emit(sink *k, const mark *m, uw_span *out)`
- `has_tuple_origin` (function) `src/url_whatwg.c:136` `static int has_tuple_origin(const uw_span *proto)`
- `origin_of` (function) `src/url_whatwg.c:143` `static int origin_of(uw_url *u, int nested)`
- `fill` (function) `src/url_whatwg.c:164` `static uw_status fill(const lxb_url_t *url, const mark *m, uw_url *out)` -- } else { uw_url in; const uw_span *path = &u->part[UW_PATHNAME]; if (!nested && strcmp(p->s, "blob:") == 0 &&...
- `parser_open` (function) `src/url_whatwg.c:200` `static lxb_url_parser_t *parser_open(void)`
- `parser_close` (function) `src/url_whatwg.c:206` `static void parser_close(lxb_url_parser_t *p)`
- `uw_parse` (function) `src/url_whatwg.c:212` `uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out)`
- `uw_set` (function) `src/url_whatwg.c:241` `uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n)`
- `uw_free` (function) `src/url_whatwg.c:292` `void uw_free(uw_url *u)`

## src/video_controls.c
Depends on: `include/video_controls.h`
- `finite4` (function) `src/video_controls.c:9` `static int finite4(double a, double b, double c, double d)`
- `in_rect` (function) `src/video_controls.c:13` `static int in_rect(const vcl_rect *r, double px, double py)`
- `fill_bar` (function) `src/video_controls.c:18` `static void fill_bar(double x, double y, double w, double bh, vcl_geom *g)` -- #include <stdio.h> #include <string.h> static double place_on(const vcl_rect *line, double px); static int...
- `vcl_layout` (function) `src/video_controls.c:33` `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)`
- `vcl_layout_audio` (function) `src/video_controls.c:41` `int vcl_layout_audio(double x, double y, double w, double h, vcl_geom *g)`
- `take_room` (function) `src/video_controls.c:53` `static int take_room(vcl_geom *g, double w)` -- } int vcl_layout_audio(double x, double y, double w, double h, vcl_geom *g) { if (g == NULL) return 0; memset(g, 0...
- `vcl_add_buttons` (function) `src/video_controls.c:61` `void vcl_add_buttons(vcl_geom *g, int sound, int full)`
- `place_on` (function) `src/video_controls.c:78` `static double place_on(const vcl_rect *line, double px)`
- `vcl_clamp_frac` (function) `src/video_controls.c:82` `double vcl_clamp_frac(double f)`
- `vcl_hit` (function) `src/video_controls.c:87` `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,
            ...`
- `vcl_seg_duration` (function) `src/video_controls.c:107` `double vcl_seg_duration(double d)`
- `vcl_total` (function) `src/video_controls.c:112` `double vcl_total(const hls_playlist *pl)`
- `vcl_segment_at` (function) `src/video_controls.c:119` `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)`
- `vcl_segment_start` (function) `src/video_controls.c:135` `double vcl_segment_start(const hls_playlist *pl, size_t idx)`
- `vcl_position` (function) `src/video_controls.c:143` `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)`
- `vcl_format_time` (function) `src/video_controls.c:152` `size_t vcl_format_time(double seconds, char *buf, size_t cap)`

## src/video_pick.c
Depends on: `include/video_pick.h`
- `vpk_first_video` (function) `src/video_pick.c:15` `const char *vpk_first_video(const pv_view *v)`
- `vpk_own_player` (function) `src/video_pick.c:26` `int vpk_own_player(const pv_view *v)`
- `vpk_for_frame` (function) `src/video_pick.c:35` `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)`

## src/video_scan.c
Depends on: `include/video_scan.h`
- `vsc_document` (function) `src/video_scan.c:11` `int vsc_document(const char *body, size_t blen, char *out, size_t outsz)` -- Scans a body buffer for `.m3u8` (HLS) or `.mp4` (progressive) video URLs.

## src/view_check.c
Depends on: `include/view_check.h`
- `bound` (function) `src/view_check.c:6` `static int bound(int id, size_t n)`
- `forest` (function) `src/view_check.c:9` `static int forest(const pv_view *v, size_t n, int (*up)(const pv_view *, size_t))` -- /* view_check -- see include/view_check.h and spec/ipc_codec.md. #include "view_check.h" #include <stdlib.h> static...
- `box_up` (function) `src/view_check.c:27` `static int box_up(const pv_view *v, size_t i)`
- `cont_up` (function) `src/view_check.c:28` `static int cont_up(const pv_view *v, size_t i)`
- `vck_links` (function) `src/view_check.c:30` `int vck_links(pv_view *v)`

## src/wa_conv.c
Depends on: `src/web_audio_internal.h`
- `wa_conv_free` (function) `src/wa_conv.c:23` `void wa_conv_free(wa_conv *v)`
- `spectrum` (function) `src/wa_conv.c:29` `static void spectrum(wa_conv *v, const float *src, size_t n, size_t b, const float *tw, float *dst)`
- `cost` (function) `src/wa_conv.c:39` `static size_t cost(int ch, size_t head, size_t tail)` -- for (int i = 0; i < 2; ++i) { free(v->s[i].h); free(v->s[i].x); free(v->s[i].in); free(v->s[i].out); } free(v); }...
- `wa_ir_ready` (function) `src/wa_conv.c:44` `int wa_ir_ready(wau_ctx *c, wa_node *nd)`
- `gather` (function) `src/wa_conv.c:93` `static void gather(const stage *g, const float *h, const float *x, float *yr, float *yi)` -- for (size_t i = 0; i < bins; ++i) h[i] = (float)(h[i] * k / (2.0 * (double)g->b)); } } } } wa_conv_free(nd->cv)...
- `turn` (function) `src/wa_conv.c:105` `static void turn(wau_ctx *c, wa_conv *v, stage *g)` -- /* y += x * h over the partitions, newest input against the first. static void gather(const stage *g, const float...
- `wa_conv_run` (function) `src/wa_conv.c:134` `void wa_conv_run(wau_ctx *c, wa_node *nd)`

## src/wa_dsp.c
Depends on: `include/wa_dsp.h`
- `sin_q` (function) `src/wa_dsp.c:12` `static double sin_q(double r)` -- wa_dsp -- see include/wa_dsp.h.  #include "wa_dsp.h" #include <math.h> #include <stdint.h> #include <stdlib.h>...
- `cos_q` (function) `src/wa_dsp.c:17` `static double cos_q(double r)`
- `quarter` (function) `src/wa_dsp.c:23` `static double quarter(double q)`
- `wad_sin` (function) `src/wa_dsp.c:34` `double wad_sin(double x)`
- `wad_cos` (function) `src/wa_dsp.c:35` `double wad_cos(double x)`
- `atan_unit` (function) `src/wa_dsp.c:37` `static double atan_unit(double t)`
- `wad_atan2` (function) `src/wa_dsp.c:48` `double wad_atan2(double y, double x)`
- `scale2` (function) `src/wa_dsp.c:58` `static double scale2(double m, int e)`
- `wad_exp2` (function) `src/wa_dsp.c:67` `double wad_exp2(double x)`
- `wad_log2` (function) `src/wa_dsp.c:76` `double wad_log2(double x)`
- `wad_pow` (function) `src/wa_dsp.c:93` `double wad_pow(double a, double b)`
- `wad_exp` (function) `src/wa_dsp.c:94` `double wad_exp(double x)`
- `wad_twiddle` (function) `src/wa_dsp.c:96` `void wad_twiddle(float *tw, size_t n)`
- `wad_fft` (function) `src/wa_dsp.c:103` `void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse)`
- `wad_biquad` (function) `src/wa_dsp.c:128` `void wad_biquad(int type, double f, double q, double g, double c[5])`
- `wad_resampled` (function) `src/wa_dsp.c:179` `size_t wad_resampled(size_t n, double from, double to)`
- `wad_resample` (function) `src/wa_dsp.c:181` `int wad_resample(const float *in, size_t n, double from, float *out, size_t m, double to)`

## src/wa_nodes.c
Depends on: `src/web_audio_internal.h`
- `db_to_gain` (function) `src/wa_nodes.c:14` `static double db_to_gain(double db)`
- `gain_to_db` (function) `src/wa_nodes.c:15` `static double gain_to_db(double g)`
- `wa_nodes_init` (function) `src/wa_nodes.c:17` `int wa_nodes_init(wau_ctx *c, wa_node *nd, double x)`
- `build_wave` (function) `src/wa_nodes.c:43` `static int build_wave(wau_ctx *c, float *t, const float *cosine, const float *sine, size_t n, int...` -- nd->ring_n = (size_t)(0.006 * c->rate) + 1; nd->env = 1.0; nd->ring = wa_hold(c, nd, 2 * nd->ring_n); return...
- `wa_wave_ready` (function) `src/wa_nodes.c:75` `int wa_wave_ready(wau_ctx *c, wa_node *nd)`
- `wave_of` (function) `src/wa_nodes.c:82` `static const float *wave_of(wau_ctx *c, const wa_node *nd)`
- `wa_osc` (function) `src/wa_nodes.c:92` `void wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b)`
- `widen` (function) `src/wa_nodes.c:124` `static int widen(wau_ctx *c, wa_node *nd, int ch)`
- `wa_delay_write` (function) `src/wa_nodes.c:138` `void wa_delay_write(wau_ctx *c, wa_node *nd)`
- `wa_delay_read` (function) `src/wa_nodes.c:151` `void wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle)` -- void wa_delay_write(wau_ctx *c, wa_node *nd) { if (nd->mix.ch > nd->ring_ch) (void)widen(c, nd, nd->mix.ch); wa_bus...
- `is_flat` (function) `src/wa_nodes.c:175` `static int is_flat(const wa_node *nd, unsigned mask)`
- `coeffs` (function) `src/wa_nodes.c:177` `static void coeffs(const wau_ctx *c, const wa_node *nd, const float *pv, int i, double k[5])`
- `settle` (function) `src/wa_nodes.c:183` `static double settle(double v)`
- `run_biquad` (function) `src/wa_nodes.c:185` `static void run_biquad(wau_ctx *c, wa_node *nd, const float *pv)`
- `wau_iir` (function) `src/wa_nodes.c:211` `int wau_iir(wau_ctx *c, int id, const double *ff, int nff, const double *fb, int nfb)`
- `run_iir` (function) `src/wa_nodes.c:224` `static void run_iir(wa_node *nd)`
- `wau_response` (function) `src/wa_nodes.c:244` `int wau_response(const wau_ctx *c, int id, const float *hz, float *mag, float *phase, size_t n)`
- `pan_sample` (function) `src/wa_nodes.c:279` `static void pan_sample(const wa_bus *in, float *l, float *r, int i, double pan, int stereo)` -- nr += b[k] * cs; ni += b[k] * sn; dr += a[k] * cs; di += a[k] * sn; } double d = dr * dr + di * di; if (!(d > 0.0))...
- `run_pan` (function) `src/wa_nodes.c:288` `static void run_pan(wa_node *nd, const float *pan)`
- `cross` (function) `src/wa_nodes.c:295` `static v3 cross(v3 a, v3 b)`
- `dot` (function) `src/wa_nodes.c:296` `static double dot(v3 a, v3 b)`
- `unit` (function) `src/wa_nodes.c:297` `static v3 unit(v3 a)`
- `azimuth` (function) `src/wa_nodes.c:302` `static double azimuth(v3 rel, v3 fwd, v3 up)`
- `distance_gain` (function) `src/wa_nodes.c:316` `static double distance_gain(const wa_node *nd, double d)`
- `cone_gain` (function) `src/wa_nodes.c:328` `static double cone_gain(const wa_node *nd, v3 orient, v3 to)`
- `run_panner` (function) `src/wa_nodes.c:339` `static void run_panner(wau_ctx *c, wa_node *nd, const float *pv)`
- `curve_db` (function) `src/wa_nodes.c:368` `static double curve_db(double x, double thr, double knee, double ratio)` -- if (nd->mix.silent) return; nd->out.silent = 0; for (int i = 0; i < Q; ++i) { double k = (double)(i + 1) / Q; float...
- `run_compressor` (function) `src/wa_nodes.c:375` `static void run_compressor(wau_ctx *c, wa_node *nd, const float *pv)`
- `wau_reduction` (function) `src/wa_nodes.c:401` `double wau_reduction(const wau_ctx *c, int id)`
- `wa_analyser_size` (function) `src/wa_nodes.c:408` `void wa_analyser_size(wa_node *nd)`
- `run_analyser` (function) `src/wa_nodes.c:413` `static void run_analyser(wa_node *nd)`
- `refresh_spectrum` (function) `src/wa_nodes.c:423` `static int refresh_spectrum(wau_ctx *c, wa_node *nd)`
- `wau_analyse` (function) `src/wa_nodes.c:445` `int wau_analyse(wau_ctx *c, int id, int what, float *out, size_t n)`
- `run_shaper` (function) `src/wa_nodes.c:467` `static void run_shaper(wa_node *nd)`
- `run_script` (function) `src/wa_nodes.c:482` `static void run_script(wa_node *nd)`
- `wau_script_due` (function) `src/wa_nodes.c:497` `int wau_script_due(const wau_ctx *c, int id)`
- `wau_script_swap` (function) `src/wa_nodes.c:502` `int wau_script_swap(wau_ctx *c, int id, float *in, const float *out)`
- `run_gain` (function) `src/wa_nodes.c:515` `static void run_gain(wa_node *nd, const float *g)`
- `wa_transform` (function) `src/wa_nodes.c:521` `void wa_transform(wau_ctx *c, wa_node *nd, const float *pv)`

## src/wa_param.c
Depends on: `src/web_audio_internal.h`
- `wa_param_init` (function) `src/wa_param.c:11` `void wa_param_init(wa_param *p, double v, double lo, double hi)`
- `wa_param_free` (function) `src/wa_param.c:19` `void wa_param_free(wa_param *p)`
- `clamp` (function) `src/wa_param.c:25` `static double clamp(double v, double lo, double hi)`
- `end_time` (function) `src/wa_param.c:27` `static double end_time(const wa_ev *e)`
- `held` (function) `src/wa_param.c:30` `static double held(const wa_ev *e, double t)` -- p->hi = hi; } void wa_param_free(wa_param *p) { for (size_t i = 0; i < p->n; ++i) free(p->ev[i].curve); free(p->ev)...
- `at_event` (function) `src/wa_param.c:47` `static double at_event(wa_param *p, long i, double t)` -- return e->v + (e->v0 - e->v) * wad_exp(-(t - e->t) / e->x); } if (e->type == WAU_EV_CURVE) { if (t >= e->t + e->x ||...
- `advance` (function) `src/wa_param.c:65` `static long advance(wa_param *p, long i, double t)` -- if (nx->type != WAU_EV_LINEAR && nx->type != WAU_EV_EXP) return base; if (i < 0) return base; double t0 =...
- `prune` (function) `src/wa_param.c:75` `static void prune(wa_param *p, long i)` -- return v0 * r; } /* Moves to the last event at or before t, fixing the start value of each target on the way. static...
- `wa_param_run` (function) `src/wa_param.c:82` `void wa_param_run(wau_ctx *c, wa_node *nd, int pi, float *out, int *flat)`
- `param_of` (function) `src/wa_param.c:136` `static wa_param *param_of(const wau_ctx *c, int id, int p)`
- `insert` (function) `src/wa_param.c:142` `static int insert(wa_param *p, wa_ev e, int over)` -- } float lo = (float)p->lo, hi = (float)p->hi; for (int i = 0; i < Q; ++i) { if (!(out[i] >= lo)) out[i] =...
- `wau_param_event` (function) `src/wa_param.c:170` `int wau_param_event(wau_ctx *c, int id, int pi, wau_event ev, double v, double t, double x, const...`
- `wau_param_set` (function) `src/wa_param.c:193` `int wau_param_set(wau_ctx *c, int id, int pi, double v)`
- `wau_param_get` (function) `src/wa_param.c:201` `double wau_param_get(const wau_ctx *c, int id, int pi)`
- `wau_param_krate` (function) `src/wa_param.c:206` `int wau_param_krate(wau_ctx *c, int id, int pi, int on)`
- `wau_param_cancel` (function) `src/wa_param.c:213` `int wau_param_cancel(wau_ctx *c, int id, int pi, double t, int hold)`
- `insert` (function) `src/wa_param.c:234` `return insert(p, (wa_ev)`

## src/wamr_glue.c
Depends on: `include/wamr_glue.h`
- `configuration` (function) `src/wamr_glue.c:3` `* configuration (WAMR_CFLAGS);`
- `rt_of` (function) `src/wamr_glue.c:16` `static wasm_module_inst_t rt_of(struct wasm_instance_t *inst)`
- `wg_set_budget` (function) `src/wamr_glue.c:20` `int wg_set_budget(struct wasm_instance_t *inst, int instructions)`
- `wg_memory` (function) `src/wamr_glue.c:29` `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)`
- `wg_memory_grow` (function) `src/wamr_glue.c:42` `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)`
- `wg_quiet` (function) `src/wamr_glue.c:53` `void wg_quiet(void)`
- `wg_prime_stack` (function) `src/wamr_glue.c:57` `void wg_prime_stack(void)`
- `wg_malloc` (function) `src/wamr_glue.c:67` `static void *wg_malloc(unsigned int size)`
- `memcpy` (function) `src/wamr_glue.c:71` `memcpy(p, &(size_t)`
- `wg_free` (function) `src/wamr_glue.c:76` `static void wg_free(void *ptr)`
- `wg_realloc` (function) `src/wamr_glue.c:85` `static void *wg_realloc(void *ptr, unsigned int size)`
- `memcpy` (function) `src/wamr_glue.c:94` `memcpy(q, &(size_t)`
- `wg_engine_new` (function) `src/wamr_glue.c:99` `struct wasm_engine_t *wg_engine_new(size_t budget)`
- `wg_heap_used` (function) `src/wamr_glue.c:109` `size_t wg_heap_used(void)`

## src/web_audio.c
Depends on: `src/web_audio_internal.h`
- `wa_get` (function) `src/web_audio.c:13` `wa_node *wa_get(const wau_ctx *c, int id)`
- `wau_time` (function) `src/web_audio.c:17` `double wau_time(const wau_ctx *c)`
- `wa_buf_new` (function) `src/web_audio.c:21` `wa_buf *wa_buf_new(wau_ctx *c, int ch, size_t n, double rate)`
- `wa_buf_drop` (function) `src/web_audio.c:35` `void wa_buf_drop(wau_ctx *c, wa_buf *b)`
- `wa_bus_size` (function) `src/web_audio.c:42` `int wa_bus_size(wa_bus *b, int ch)`
- `add` (function) `src/web_audio.c:55` `static void add(float *d, const float *s, float k)`
- `wa_mix` (function) `src/web_audio.c:58` `void wa_mix(wa_bus *dst, const float *src, int sch, int discrete)` -- float *d = (float *)realloc(b->d, (size_t)ch * Q * sizeof *d); if (d == NULL) return -1; b->d = d; b->cap = ch; }...
- `node_free` (function) `src/web_audio.c:90` `static void node_free(wau_ctx *c, wa_node *nd)`
- `wau_new` (function) `src/web_audio.c:105` `wau_ctx *wau_new(double rate, int ch)`
- `wau_free` (function) `src/web_audio.c:115` `void wau_free(wau_ctx *c)`
- `node_params` (function) `src/web_audio.c:125` `static void node_params(const wau_ctx *c, wa_node *nd, double x)`
- `wau_node` (function) `src/web_audio.c:159` `int wau_node(wau_ctx *c, wau_kind k, int n, double x)`
- `outputs` (function) `src/web_audio.c:204` `static int outputs(const wa_node *nd)`
- `inputs` (function) `src/web_audio.c:205` `static int inputs(const wa_node *nd)`
- `link_nodes` (function) `src/web_audio.c:210` `static int link_nodes(wau_ctx *c, wa_conn k, int dst)`
- `wau_connect` (function) `src/web_audio.c:231` `int wau_connect(wau_ctx *c, int src, int out, int dst, int in)`
- `link_nodes` (function) `src/web_audio.c:232` `return link_nodes(c, (wa_conn)`
- `wau_connect_param` (function) `src/web_audio.c:234` `int wau_connect_param(wau_ctx *c, int src, int out, int dst, int param)`
- `wau_disconnect` (function) `src/web_audio.c:238` `int wau_disconnect(wau_ctx *c, int src, int out, int dst, int in, int param)`
- `wau_set` (function) `src/web_audio.c:260` `int wau_set(wau_ctx *c, int id, wau_key k, double v)`
- `wau_data` (function) `src/web_audio.c:285` `int wau_data(wau_ctx *c, int id, const float *const *plane, int ch, size_t n, double rate)`
- `wa_hold` (function) `src/web_audio.c:311` `float *wa_hold(wau_ctx *c, wa_node *nd, size_t n)`
- `wa_twiddle` (function) `src/web_audio.c:320` `const float *wa_twiddle(wau_ctx *c, size_t n)`
- `wau_share` (function) `src/web_audio.c:331` `int wau_share(wau_ctx *c, int dst, int src)`
- `wau_start` (function) `src/web_audio.c:343` `int wau_start(wau_ctx *c, int id, double when, double offset, double duration)`
- `wau_stop` (function) `src/web_audio.c:354` `int wau_stop(wau_ctx *c, int id, double when)`
- `wau_ended` (function) `src/web_audio.c:361` `int wau_ended(wau_ctx *c)`
- `sample_at` (function) `src/web_audio.c:367` `static float sample_at(const float *d, size_t n, double pos, double lo, double hi, int loop)`
- `render_buffer` (function) `src/web_audio.c:378` `static void render_buffer(wau_ctx *c, wa_node *nd, const float *pv)`
- `render_source` (function) `src/web_audio.c:418` `static void render_source(wau_ctx *c, wa_node *nd, const float *pv)`
- `pull` (function) `src/web_audio.c:437` `static void pull(wau_ctx *c, wa_node *nd, int params)`
- `brought` (function) `src/web_audio.c:446` `static const float *brought(const wau_ctx *c, const wa_conn *k, int *ch)` -- /* ---- render ---- static void run_node(wau_ctx *c, wa_node *nd); static void pull(wau_ctx *c, wa_node *nd, int...
- `sum_input` (function) `src/web_audio.c:457` `static int sum_input(wau_ctx *c, wa_node *nd, int in, wa_bus *to)`
- `run_merger` (function) `src/web_audio.c:472` `static void run_merger(wau_ctx *c, wa_node *nd)`
- `run_node` (function) `src/web_audio.c:481` `static void run_node(wau_ctx *c, wa_node *nd)`
- `sweep` (function) `src/web_audio.c:519` `static void sweep(wau_ctx *c)` -- if (inputs(nd) == 0) render_source(c, nd, pv); else if (nd->kind == WAU_MERGER) run_merger(c, nd); else if...
- `wau_render` (function) `src/web_audio.c:536` `int wau_render(wau_ctx *c, float *const *out, size_t quanta)`

## src/web_audio_internal.h
Depends on: `include/wa_dsp.h`, `include/web_audio.h`
Imported by: `fuzz/fuzz_web_audio.c`, `src/wa_conv.c`, `src/wa_nodes.c`, `src/wa_param.c`, `src/web_audio.c`
- `wa_get` (function) `src/web_audio_internal.h:75` `wa_node *wa_get(const wau_ctx *c, int id);`
- `wa_bus_size` (function) `src/web_audio_internal.h:76` `int wa_bus_size(wa_bus *b, int ch);`
- `wa_mix` (function) `src/web_audio_internal.h:77` `void wa_mix(wa_bus *dst, const float *src, int sch, int discrete);` -- wa_node *v;                 /* 1-based size_t   nv, cap, nconn, samples; int      depth; float   *wave[3]...
- `wa_buf_new` (function) `src/web_audio_internal.h:78` `wa_buf *wa_buf_new(wau_ctx *c, int ch, size_t n, double rate);`
- `wa_buf_drop` (function) `src/web_audio_internal.h:79` `void wa_buf_drop(wau_ctx *c, wa_buf *b);`
- `wa_twiddle` (function) `src/web_audio_internal.h:80` `const float *wa_twiddle(wau_ctx *c, size_t n);`
- `wa_hold` (function) `src/web_audio_internal.h:81` `float *wa_hold(wau_ctx *c, wa_node *nd, size_t n);` -- float   *tw[16];            /* twiddles of 2^i points float   *pv;                /* scratch: parameter values...
- `wa_param_run` (function) `src/web_audio_internal.h:84` `void wa_param_run(wau_ctx *c, wa_node *nd, int p, float *out, int *flat);` -- #define WA_WAVE   4096          /* samples of one table #define WA_BANDS  12            /* tables per waveform, each...
- `wa_param_init` (function) `src/web_audio_internal.h:85` `void wa_param_init(wa_param *p, double v, double lo, double hi);`
- `wa_param_free` (function) `src/web_audio_internal.h:86` `void wa_param_free(wa_param *p);`
- `wa_nodes_init` (function) `src/web_audio_internal.h:89` `int wa_nodes_init(wau_ctx *c, wa_node *nd, double x);` -- wa_node *wa_get(const wau_ctx *c, int id); int      wa_bus_size(wa_bus *b, int ch);             /* 0 or -1; planes...
- `wa_transform` (function) `src/web_audio_internal.h:90` `void wa_transform(wau_ctx *c, wa_node *nd, const float *pv);`
- `wa_delay_read` (function) `src/web_audio_internal.h:91` `void wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle);`
- `wa_delay_write` (function) `src/web_audio_internal.h:92` `void wa_delay_write(wau_ctx *c, wa_node *nd);`
- `wa_wave_ready` (function) `src/web_audio_internal.h:93` `int wa_wave_ready(wau_ctx *c, wa_node *nd);`
- `wa_osc` (function) `src/web_audio_internal.h:94` `void wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b);`
- `wa_ir_ready` (function) `src/web_audio_internal.h:95` `int wa_ir_ready(wau_ctx *c, wa_node *nd);`
- `wa_analyser_size` (function) `src/web_audio_internal.h:96` `void wa_analyser_size(wa_node *nd);`
- `wa_conv_free` (function) `src/web_audio_internal.h:99` `void wa_conv_free(struct wa_conv *v);` -- void     wa_param_init(wa_param *p, double v, double lo, double hi); void     wa_param_free(wa_param *p); /*...
- `wa_conv_run` (function) `src/web_audio_internal.h:100` `void wa_conv_run(wau_ctx *c, wa_node *nd);`

## src/web_request.c
Depends on: `include/json_lite.h`, `include/req_meta.h`, `include/request_policy.h`, `include/web_request.h`, `include/webext.h`
- `can_block` (function) `src/web_request.c:20` `static int can_block(wr_event ev)` -- #include <stdio.h> #include <stdlib.h> #include <string.h> #include "json_lite.h" #include "req_meta.h" #include...
- `wr_type_name` (function) `src/web_request.c:48` `const char *wr_type_name(int dest)`
- `list_free` (function) `src/web_request.c:64` `static void list_free(wr_list *l)`
- `list_add` (function) `src/web_request.c:71` `static int list_add(wr_list *l, const char *s)`
- `list_read` (function) `src/web_request.c:81` `static int list_read(const jsl_doc *d, int node, wr_list *l, size_t cap)` -- l->v = NULL; l->n = 0; } static int list_add(wr_list *l, const char *s) { char **g = (char **)realloc(l->v, (l->n +...
- `listener_free` (function) `src/web_request.c:91` `static void listener_free(wr_listener *l)`
- `listeners_clear` (function) `src/web_request.c:96` `static void listeners_clear(wr_ext *x)`
- `wr_new` (function) `src/web_request.c:103` `wr_state *wr_new(void)`
- `wr_ext_gone` (function) `src/web_request.c:105` `void wr_ext_gone(wr_state *s, uint16_t ext)`
- `ext_clear` (function) `src/web_request.c:113` `static void ext_clear(wr_ext *x)`
- `wr_free` (function) `src/web_request.c:119` `void wr_free(wr_state *s)`
- `wr_set_ext` (function) `src/web_request.c:125` `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len)`
- `wr_may_block` (function) `src/web_request.c:150` `int wr_may_block(const wr_state *s, uint16_t ext)`
- `split` (function) `src/web_request.c:155` `static int split(const char *d, size_t len, char k, uint64_t *id, size_t *rest)` -- else if (k == 0 && strcmp(v, "webRequest") == 0) x->perm = 1; else if (k == 0 && strcmp(v, "webRequestBlocking") ==...
- `unlisten` (function) `src/web_request.c:169` `static void unlisten(wr_ext *x, uint64_t id)`
- `listen_to` (function) `src/web_request.c:179` `static void listen_to(wr_ext *x, uint64_t id, const char *json, size_t len)`
- `filter_drop` (function) `src/web_request.c:208` `static int filter_drop(wr_state *s, uint16_t ext, uint64_t id)`
- `filter_add` (function) `src/web_request.c:218` `static void filter_add(wr_state *s, uint16_t ext, uint64_t id)`
- `wr_message` (function) `src/web_request.c:225` `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len)`
- `matchable` (function) `src/web_request.c:238` `static const char *matchable(const char *url, char buf[WX_URL_MAX + 1])` -- The part of url the patterns are held against: they match its start, so the tail of an * over-long one (a tracker's...
- `any_match` (function) `src/web_request.c:246` `static int any_match(const wr_list *l, const char *url)`
- `has` (function) `src/web_request.c:251` `static int has(const wr_list *l, const char *s)`
- `covered` (function) `src/web_request.c:257` `static int covered(const wr_ext *x, const wr_request *r)` -- return buf; } static int any_match(const wr_list *l, const char *url) { for (size_t i = 0; i < l->n; ++i) if...
- `wr_filter_take` (function) `src/web_request.c:263` `int wr_filter_take(wr_state *s, uint16_t ext, const wr_request *r)`
- `wr_filter_piece` (function) `src/web_request.c:268` `int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, siz...`
- `put` (function) `src/web_request.c:279` `static void put(out *o, const char *s, size_t l)`
- `puts_` (function) `src/web_request.c:294` `static void puts_(out *o, const char *s)`
- `put_field` (function) `src/web_request.c:297` `static void put_field(out *o, const char *key, const char *v, size_t max)` -- size_t nc = (o->n + l + 1) * 2; char *g = (char *)realloc(o->p, nc); if (g == NULL) { o->bad = 1; return; } o->p =...
- `next_line` (function) `src/web_request.c:309` `static int next_line(const char **p, const char **name, size_t *nl, const char **value, size_t *vl)` -- /* ,"key":"value" static void put_field(out *o, const char *key, const char *v, size_t max) { size_t n = strlen(v)...
- `put_headers` (function) `src/web_request.c:326` `static void put_headers(out *o, const char *key, const char *lines)` -- const char *c = (const char *)memchr(s, ':', (size_t)(e - s)); p = *e == '\n' ? e + 1 : e; if (c == NULL || c == s)...
- `wr_question` (function) `src/web_request.c:351` `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask...`
- `wr_answer_id` (function) `src/web_request.c:413` `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen)`
- `wr_answer` (function) `src/web_request.c:423` `wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap)`
- `ieq` (function) `src/web_request.c:442` `static int ieq(const char *a, size_t n, const char *b, size_t m)`
- `nth_answer` (function) `src/web_request.c:456` `static int nth_answer(const jsl_doc *d, int list, const char *name, size_t nl, size_t k, hdr *h)` -- static int ieq(const char *a, size_t n, const char *b, size_t m) { if (n != m) return 0; for (size_t i = 0; i < n...
- `nth_line` (function) `src/web_request.c:466` `static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h)`
- `add_op` (function) `src/web_request.c:473` `static int add_op(char *block, size_t cap, ho_side side, char op, const hdr *h)` -- if (h->n == NULL || !ieq(h->n, h->nl, name, nl) || k-- > 0) continue; h->v = jsl_str(d, jsl_get(d, c, "value")...
- `diff_name` (function) `src/web_request.c:480` `static int diff_name(const jsl_doc *d, int list, ho_side side, const char *lines, const hdr *h, c...` -- static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h) { while (next_line(&lines...
- `wr_answer_headers` (function) `src/web_request.c:501` `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block,...`

## src/web_storage.c
Depends on: `include/web_storage.h`
- `get_u32` (function) `src/web_storage.c:26` `static uint32_t get_u32(const unsigned char *p)`
- `utf8_ok` (function) `src/web_storage.c:33` `static int utf8_ok(const unsigned char *s, size_t n)` -- Well-formed UTF-8, allowing encoded surrogates (WTF-8): a JS string may hold a lone surrogate and rejecting it would...
- `key_cmp` (function) `src/web_storage.c:57` `static int key_cmp(const void *a, const void *b)`
- `check` (function) `src/web_storage.c:66` `static int check(const char *blob, size_t len, size_t *bytes_out)` -- return 1; } typedef struct key_ref { const unsigned char *p; uint32_t n; } key_ref; static int key_cmp(const void...
- `wst_decode_check` (function) `src/web_storage.c:102` `int wst_decode_check(const char *blob, size_t len)`
- `wst_new` (function) `src/web_storage.c:106` `wst_db *wst_new(void)`
- `wst_free` (function) `src/web_storage.c:110` `void wst_free(wst_db *db)`
- `find` (function) `src/web_storage.c:119` `static wst_origin *find(const wst_db *db, const char *origin)`
- `wst_encode` (function) `src/web_storage.c:126` `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)`
- `wst_replace` (function) `src/web_storage.c:141` `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)`
- `wst_origin_bytes` (function) `src/web_storage.c:176` `size_t wst_origin_bytes(const wst_db *db, const char *origin)`
- `wst_foreach` (function) `src/web_storage.c:182` `int wst_foreach(const char *blob, size_t len,
                void (*fn)(void *ctx, const char *k...`
- `put_u32` (function) `src/web_storage.c:202` `static void put_u32(char *b, uint32_t v)`
- `wst_pack` (function) `src/web_storage.c:207` `int wst_pack(const char *const *keys, const size_t *klens,
             const char *const *vals, ...`
- `wst_scoped` (function) `src/web_storage.c:240` `int wst_scoped(uint32_t scope, const char *origin, char *out, size_t cap)`
- `in_scope` (function) `src/web_storage.c:247` `static const char *in_scope(const char *key, uint32_t scope)` -- /* The builder produces only what the parser accepts. if (check(b, total, NULL) != 0) { free(b); return -1; } out =...
- `wst_drop_scope` (function) `src/web_storage.c:254` `void wst_drop_scope(wst_db *db, uint32_t scope)`
- `wst_copy_scope` (function) `src/web_storage.c:264` `void wst_copy_scope(wst_db *db, uint32_t from, uint32_t to)`

## src/web_store.c
Depends on: `include/web_store.h`
- `id_ok` (function) `src/web_store.c:33` `static int id_ok(const char *s, size_t n)`
- `cws_item_id` (function) `src/web_store.c:40` `int cws_item_id(const char *url, char out[CWS_ID_LEN + 1])`
- `cws_crx_url` (function) `src/web_store.c:63` `int cws_crx_url(const char *id, char *out, size_t cap)`
- `varint` (function) `src/web_store.c:73` `static int varint(span *s, uint64_t *v)`
- `field` (function) `src/web_store.c:86` `static int field(span *s, uint64_t *no, span *body)` -- The next field of a protobuf message.
- `parse` (function) `src/web_store.c:110` `static int parse(const uint8_t *d, size_t len, crx3 *c)`
- `id_text` (function) `src/web_store.c:138` `static void id_text(const uint8_t *b, char out[CWS_ID_LEN + 1])`
- `cws_crx_id` (function) `src/web_store.c:146` `int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])`
- `signs` (function) `src/web_store.c:155` `static int signs(const crx3 *c, size_t i)`
- `cws_crx_verify` (function) `src/web_store.c:179` `cws_status cws_crx_verify(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])`

## src/webcaps.c
Depends on: `include/webcaps.h`
- `wc_safe` (function) `src/webcaps.c:12` `wc_caps wc_safe(void)`
- `wc_derive` (function) `src/webcaps.c:17` `wc_caps wc_derive(wc_input in)`
- `wc_from_flags` (function) `src/webcaps.c:45` `wc_caps wc_from_flags(bool js, bool css, bool images)`
- `wc_render_caps` (function) `src/webcaps.c:56` `rdp_caps wc_render_caps(wc_caps c)`
- `wc_tick_quota` (function) `src/webcaps.c:63` `int wc_tick_quota(const wc_caps *c)`

## src/webcrypto.c
Depends on: `include/webcrypto.h`, `include/webcrypto_rsa.h`
- `wcr_scalar_len` (function) `src/webcrypto.c:22` `size_t wcr_scalar_len(wcr_curve c)`
- `wcr_point_len` (function) `src/webcrypto.c:23` `size_t wcr_point_len(wcr_curve c)`
- `wcr_hash_len` (function) `src/webcrypto.c:24` `size_t wcr_hash_len(wcr_hash h)`
- `wcr_random` (function) `src/webcrypto.c:26` `int wcr_random(uint8_t *out, size_t n)`
- `ec_key` (function) `src/webcrypto.c:32` `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)` -- static const size_t SCALAR[WCR_CURVE_COUNT] = { 32, 48, 66 }; static const char *const HASH_NAME[WCR_HASH_COUNT] = {...
- `ec_parts` (function) `src/webcrypto.c:61` `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)` -- OSSL_PARAM_free(params); OSSL_PARAM_BLD_free(b); BN_clear_free(bn); EVP_PKEY_CTX_free(ctx); if (pkey == NULL) return...
- `curve_of` (function) `src/webcrypto.c:77` `static wcr_curve curve_of(EVP_PKEY *pkey)` -- if (q != NULL && (EVP_PKEY_get_octet_string_param(pkey, OSSL_PKEY_PARAM_PUB_KEY, q, 1 + 2 * SCALAR[c], &ql) != 1 ||...
- `wcr_ec_generate` (function) `src/webcrypto.c:89` `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)`
- `wcr_ec_check` (function) `src/webcrypto.c:97` `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)`
- `wcr_ec_pair_check` (function) `src/webcrypto.c:104` `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)`
- `wcr_ecdh` (function) `src/webcrypto.c:111` `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)`
- `p1363_from_der` (function) `src/webcrypto.c:143` `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)` -- EVP_PKEY_CTX_free(fc); int rc = -1; EVP_PKEY_CTX *ctx = (own != NULL) ?
- `wcr_ecdsa_sign` (function) `src/webcrypto.c:154` `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,
                 ...`
- `wcr_ecdsa_verify` (function) `src/webcrypto.c:171` `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,
   ...`
- `wcr_hmac` (function) `src/webcrypto.c:201` `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...`
- `aes` (function) `src/webcrypto.c:210` `static const EVP_CIPHER *aes(size_t klen, const char *mode)`
- `wcr_aes_gcm` (function) `src/webcrypto.c:219` `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
      ...`
- `wcr_aes_cbc` (function) `src/webcrypto.c:260` `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...`
- `wcr_aes_ctr` (function) `src/webcrypto.c:278` `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,
     ...`
- `wcr_hkdf` (function) `src/webcrypto.c:304` `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,
          ...`
- `wcr_pbkdf2` (function) `src/webcrypto.c:324` `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,
        ...`
- `wcr_spki_encode` (function) `src/webcrypto.c:336` `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)`
- `wcr_spki_decode` (function) `src/webcrypto.c:349` `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)`
- `wcr_pkcs8_encode` (function) `src/webcrypto.c:364` `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...`
- `wcr_pkcs8_decode` (function) `src/webcrypto.c:378` `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)`
- `wcr_prime` (function) `src/webcrypto.c:396` `void wcr_prime(void)`

## src/webcrypto_rsa.c
Depends on: `include/webcrypto_rsa.h`
- `encode` (function) `src/webcrypto_rsa.c:20` `static int encode(EVP_PKEY *k, int priv, wrs_key *out)`
- `decode` (function) `src/webcrypto_rsa.c:41` `static EVP_PKEY *decode(const uint8_t *der, size_t n, int priv)`
- `key_of` (function) `src/webcrypto_rsa.c:59` `static EVP_PKEY *key_of(const wrs_key *k, int priv)`
- `sound` (function) `src/webcrypto_rsa.c:64` `static int sound(EVP_PKEY *k, int priv)` -- k = d2i_PUBKEY(NULL, &p, (long)n); } if (k != NULL && (p != der + n || !EVP_PKEY_is_a(k, "RSA"))) {...
- `generate` (function) `src/webcrypto_rsa.c:81` `static EVP_PKEY *generate(unsigned bits, unsigned e)`
- `wrs_generate` (function) `src/webcrypto_rsa.c:94` `int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub)`
- `wrs_import` (function) `src/webcrypto_rsa.c:103` `int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out)`
- `wrs_parts` (function) `src/webcrypto_rsa.c:112` `int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count)`
- `wrs_from_parts` (function) `src/webcrypto_rsa.c:128` `int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out)`
- `oaep` (function) `src/webcrypto_rsa.c:152` `static int oaep(int enc, const wrs_key *key, wcr_hash h, const uint8_t *label, size_t ln, const u...`
- `wrs_encrypt` (function) `src/webcrypto_rsa.c:176` `int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *i...`
- `wrs_decrypt` (function) `src/webcrypto_rsa.c:181` `int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *...`
- `signature` (function) `src/webcrypto_rsa.c:187` `static int signature(int make, const wrs_key *key, wrs_scheme s, wcr_hash h, int salt, const uint...` -- return ok ?
- `wrs_sign` (function) `src/webcrypto_rsa.c:215` `int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t ...`
- `wrs_verify` (function) `src/webcrypto_rsa.c:224` `int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t...`
- `wrs_prime` (function) `src/webcrypto_rsa.c:229` `void wrs_prime(void)`

## src/webext.c
Depends on: `include/json_lite.h`, `include/webext.h`
- `dup_n` (function) `src/webext.c:17` `static char *dup_n(const char *s, size_t n)`
- `lower` (function) `src/webext.c:26` `static char lower(char c)`
- `eq_ci` (function) `src/webext.c:28` `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)`
- `list_free` (function) `src/webext.c:34` `static void list_free(wx_list *l)`
- `star_match` (function) `src/webext.c:42` `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)` -- static int eq_ci(const char *a, size_t al, const char *b, size_t bl) { if (al != bl) return 0; for (size_t i = 0; i...
- `wx_locale_ok` (function) `src/webext.c:56` `int wx_locale_ok(const char *s)`
- `wx_path_ok` (function) `src/webext.c:66` `int wx_path_ok(const char *rel)`
- `split_url` (function) `src/webext.c:91` `static int split_url(const char *url, url_parts *u)`
- `scheme_is` (function) `src/webext.c:119` `static int scheme_is(const url_parts *u, const char *s)`
- `web_scheme` (function) `src/webext.c:121` `static int web_scheme(const url_parts *u)`
- `wx_match_pattern` (function) `src/webext.c:125` `int wx_match_pattern(const char *pattern, const char *url)`
- `wx_glob` (function) `src/webext.c:172` `int wx_glob(const char *glob, const char *url)`
- `url_no_fragment` (function) `src/webext.c:177` `static size_t url_no_fragment(const char *url)`
- `any_pattern` (function) `src/webext.c:179` `static int any_pattern(const wx_list *l, const char *url)`
- `any_glob` (function) `src/webext.c:184` `static int any_glob(const wx_list *l, const char *url)`
- `wx_cscript_applies` (function) `src/webext.c:193` `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)`
- `ok` (function) `src/webext.c:207` `* 0 ok (absent key = empty list), -1 the entry must be dropped. */ _Static_assert(WX_MAX_FILES <= 32u, "one bit per...`
- `read_list` (function) `src/webext.c:209` `static int read_list(const jsl_doc *d, int obj, const char *key, int path_mode, wx_list *l, uint3...`
- `cscript_free` (function) `src/webext.c:240` `static void cscript_free(wx_cscript *c)`
- `read_cscript` (function) `src/webext.c:248` `static int read_cscript(const jsl_doc *d, int o, int registered, wx_cscript *c)`
- `read_cscripts` (function) `src/webext.c:276` `static int read_cscripts(const jsl_doc *d, int cs, size_t cap, int registered, wx_manifest *out)` -- else if (strcmp(ra, "document_end") == 0) c->run_at = WX_RUN_END; else if (strcmp(ra, "document_idle") == 0)...
- `wx_cscripts_parse` (function) `src/webext.c:287` `wx_status wx_cscripts_parse(const char *arr, size_t len, wx_manifest *out)`
- `sanitized_id` (function) `src/webext.c:300` `static char *sanitized_id(const char *s, int braces)`
- `text_field` (function) `src/webext.c:314` `static char *text_field(const jsl_doc *d, int root, const char *key)`
- `gecko_id` (function) `src/webext.c:321` `static const char *gecko_id(const jsl_doc *d, int root)`
- `wx_manifest_free` (function) `src/webext.c:331` `void wx_manifest_free(wx_manifest *m)`
- `has_permission` (function) `src/webext.c:348` `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)`
- `read_dnr` (function) `src/webext.c:360` `static int read_dnr(const jsl_doc *d, int root, wx_manifest *m)` -- The declared static rulesets of declarative_net_request, with their ids and which are enabled * (the first...
- `read_bg` (function) `src/webext.c:409` `static int read_bg(const jsl_doc *d, int root, wx_manifest *m)`
- `read_pages` (function) `src/webext.c:439` `static int read_pages(const jsl_doc *d, int root, wx_manifest *m)`
- `wx_ext_url` (function) `src/webext.c:454` `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)`
- `wx_ext_canonical` (function) `src/webext.c:481` `int wx_ext_canonical(const char *url, char *out, size_t cap)`
- `wx_manifest_parse` (function) `src/webext.c:495` `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)`
- `name_char` (function) `src/webext.c:534` `static int name_char(char c)`
- `message_of` (function) `src/webext.c:538` `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)`
- `wx_i18n_expand` (function) `src/webext.c:548` `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)`
- `le32` (function) `src/webext.c:579` `static void le32(uint8_t *p, uint32_t v)`
- `rd32` (function) `src/webext.c:580` `static uint32_t rd32(const uint8_t *p)`
- `wx_buf_init` (function) `src/webext.c:582` `void wx_buf_init(wx_buf *b)`
- `wx_buf_free` (function) `src/webext.c:584` `void wx_buf_free(wx_buf *b)`
- `wx_buf_add` (function) `src/webext.c:586` `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...`
- `wx_buf_mark` (function) `src/webext.c:614` `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)`
- `wx_buf_rollback` (function) `src/webext.c:619` `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)`
- `wx_buf_take` (function) `src/webext.c:625` `uint8_t *wx_buf_take(wx_buf *b, size_t *len)`
- `wx_empty_bundle` (function) `src/webext.c:636` `uint8_t *wx_empty_bundle(size_t *len)`
- `wx_bundle_ext_mask` (function) `src/webext.c:645` `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)`
- `wx_bundle_decode` (function) `src/webext.c:662` `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)`
- `sput` (function) `src/webext.c:1011` `static void sput(sbuf *s, const char *t, size_t l)`
- `ident_ok` (function) `src/webext.c:1029` `static int ident_ok(const char *c)`
- `leads` (function) `src/webext.c:1041` `* page code leads (through .constructor) to the PAGE's Function, never to this global. */
static ...`
- `wx_js_world` (function) `src/webext.c:1080` `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len)`
- `SLIT` (function) `src/webext.c:1084` `SLIT(&s, "(function()`
- `wx_js_user_world` (function) `src/webext.c:1105` `char *wx_js_user_world(size_t *len)`
- `SLIT` (function) `src/webext.c:1108` `SLIT(&s, "(function()`
- `wx_js_user_begin` (function) `src/webext.c:1116` `char *wx_js_user_begin(const char *metadata, size_t mlen, size_t *len)`
- `SLIT` (function) `src/webext.c:1120` `SLIT(&s, "(function()`
- `wx_js_inject_main` (function) `src/webext.c:1129` `char *wx_js_inject_main(const char *chan, uint64_t id, const char *json, size_t jlen, size_t *len)`
- `SLIT` (function) `src/webext.c:1136` `SLIT(&s, "(function()`
- `wx_js_program_ch` (function) `src/webext.c:1149` `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,
          ...`
- `SLIT` (function) `src/webext.c:1163` `SLIT(&s, "(function()`


Next: [API_p32.md](API_p32.md)
