# Symbols (page 31 of 42)
Previous: [SYMBOLS_p30.md](SYMBOLS_p30.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `run_biquad` | function | `src/wa_nodes.c:185` | `static void run_biquad(wau_ctx *c, wa_node *nd, const float *pv)` |
| `run_compressor` | function | `src/wa_nodes.c:375` | `static void run_compressor(wau_ctx *c, wa_node *nd, const float *pv)` |
| `run_gain` | function | `src/wa_nodes.c:515` | `static void run_gain(wa_node *nd, const float *g)` |
| `run_iir` | function | `src/wa_nodes.c:224` | `static void run_iir(wa_node *nd)` |
| `run_pan` | function | `src/wa_nodes.c:288` | `static void run_pan(wa_node *nd, const float *pan)` |
| `run_panner` | function | `src/wa_nodes.c:339` | `static void run_panner(wau_ctx *c, wa_node *nd, const float *pv)` |
| `run_script` | function | `src/wa_nodes.c:482` | `static void run_script(wa_node *nd)` |
| `run_shaper` | function | `src/wa_nodes.c:467` | `static void run_shaper(wa_node *nd)` |
| `settle` | function | `src/wa_nodes.c:183` | `static double settle(double v)` |
| `unit` | function | `src/wa_nodes.c:297` | `static v3 unit(v3 a)` |
| `v3` | struct | `src/wa_nodes.c:294` | `` |
| `wa_analyser_size` | function | `src/wa_nodes.c:408` | `void wa_analyser_size(wa_node *nd)` |
| `wa_delay_read` | function | `src/wa_nodes.c:151` | `void wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle)` |
| `wa_delay_write` | function | `src/wa_nodes.c:138` | `void wa_delay_write(wau_ctx *c, wa_node *nd)` |
| `wa_nodes_init` | function | `src/wa_nodes.c:17` | `int wa_nodes_init(wau_ctx *c, wa_node *nd, double x)` |
| `wa_osc` | function | `src/wa_nodes.c:92` | `void wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b)` |
| `wa_transform` | function | `src/wa_nodes.c:521` | `void wa_transform(wau_ctx *c, wa_node *nd, const float *pv)` |
| `wa_wave_ready` | function | `src/wa_nodes.c:75` | `int wa_wave_ready(wau_ctx *c, wa_node *nd)` |
| `wau_analyse` | function | `src/wa_nodes.c:445` | `int wau_analyse(wau_ctx *c, int id, int what, float *out, size_t n)` |
| `wau_iir` | function | `src/wa_nodes.c:211` | `int wau_iir(wau_ctx *c, int id, const double *ff, int nff, const double *fb, int nfb)` |
| `wau_reduction` | function | `src/wa_nodes.c:401` | `double wau_reduction(const wau_ctx *c, int id)` |
| `wau_response` | function | `src/wa_nodes.c:244` | `int wau_response(const wau_ctx *c, int id, const float *hz, float *mag, float *phase, size_t n)` |
| `wau_script_due` | function | `src/wa_nodes.c:497` | `int wau_script_due(const wau_ctx *c, int id)` |
| `wau_script_swap` | function | `src/wa_nodes.c:502` | `int wau_script_swap(wau_ctx *c, int id, float *in, const float *out)` |
| `wave_of` | function | `src/wa_nodes.c:82` | `static const float *wave_of(wau_ctx *c, const wa_node *nd)` |
| `widen` | function | `src/wa_nodes.c:124` | `static int widen(wau_ctx *c, wa_node *nd, int ch)` |
| `z` | type_alias | `src/wa_nodes.c:293` | `typedef struct v3 { double x, y, z;` |
| `advance` | function | `src/wa_param.c:65` | `static long advance(wa_param *p, long i, double t)` |
| `at_event` | function | `src/wa_param.c:47` | `static double at_event(wa_param *p, long i, double t)` |
| `clamp` | function | `src/wa_param.c:25` | `static double clamp(double v, double lo, double hi)` |
| `end_time` | function | `src/wa_param.c:27` | `static double end_time(const wa_ev *e)` |
| `held` | function | `src/wa_param.c:30` | `static double held(const wa_ev *e, double t)` |
| `insert` | function | `src/wa_param.c:142` | `static int insert(wa_param *p, wa_ev e, int over)` |
| `insert` | function | `src/wa_param.c:234` | `return insert(p, (wa_ev)` |
| `param_of` | function | `src/wa_param.c:136` | `static wa_param *param_of(const wau_ctx *c, int id, int p)` |
| `prune` | function | `src/wa_param.c:75` | `static void prune(wa_param *p, long i)` |
| `wa_param_free` | function | `src/wa_param.c:19` | `void wa_param_free(wa_param *p)` |
| `wa_param_init` | function | `src/wa_param.c:11` | `void wa_param_init(wa_param *p, double v, double lo, double hi)` |
| `wa_param_run` | function | `src/wa_param.c:82` | `void wa_param_run(wau_ctx *c, wa_node *nd, int pi, float *out, int *flat)` |
| `wau_param_cancel` | function | `src/wa_param.c:213` | `int wau_param_cancel(wau_ctx *c, int id, int pi, double t, int hold)` |
| `wau_param_event` | function | `src/wa_param.c:170` | `int wau_param_event(wau_ctx *c, int id, int pi, wau_event ev, double v, double t, double x, const...` |
| `wau_param_get` | function | `src/wa_param.c:201` | `double wau_param_get(const wau_ctx *c, int id, int pi)` |
| `wau_param_krate` | function | `src/wa_param.c:206` | `int wau_param_krate(wau_ctx *c, int id, int pi, int on)` |
| `wau_param_set` | function | `src/wa_param.c:193` | `int wau_param_set(wau_ctx *c, int id, int pi, double v)` |
| `WG_HDR` | macro | `src/wamr_glue.c:65` | `#define WG_HDR` |
| `configuration` | function | `src/wamr_glue.c:3` | `* configuration (WAMR_CFLAGS);` |
| `memcpy` | function | `src/wamr_glue.c:71` | `memcpy(p, &(size_t)` |
| `memcpy` | function | `src/wamr_glue.c:94` | `memcpy(q, &(size_t)` |
| `rt_of` | function | `src/wamr_glue.c:16` | `static wasm_module_inst_t rt_of(struct wasm_instance_t *inst)` |
| `wg_engine_new` | function | `src/wamr_glue.c:99` | `struct wasm_engine_t *wg_engine_new(size_t budget)` |
| `wg_free` | function | `src/wamr_glue.c:76` | `static void wg_free(void *ptr)` |
| `wg_heap_used` | function | `src/wamr_glue.c:109` | `size_t wg_heap_used(void)` |
| `wg_malloc` | function | `src/wamr_glue.c:67` | `static void *wg_malloc(unsigned int size)` |
| `wg_memory` | function | `src/wamr_glue.c:29` | `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)` |
| `wg_memory_grow` | function | `src/wamr_glue.c:42` | `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)` |
| `wg_prime_stack` | function | `src/wamr_glue.c:57` | `void wg_prime_stack(void)` |
| `wg_quiet` | function | `src/wamr_glue.c:53` | `void wg_quiet(void)` |
| `wg_realloc` | function | `src/wamr_glue.c:85` | `static void *wg_realloc(void *ptr, unsigned int size)` |
| `wg_set_budget` | function | `src/wamr_glue.c:20` | `int wg_set_budget(struct wasm_instance_t *inst, int instructions)` |
| `WA_MAX_DEPTH` | macro | `src/web_audio.c:11` | `#define WA_MAX_DEPTH` |
| `add` | function | `src/web_audio.c:55` | `static void add(float *d, const float *s, float k)` |
| `brought` | function | `src/web_audio.c:446` | `static const float *brought(const wau_ctx *c, const wa_conn *k, int *ch)` |
| `inputs` | function | `src/web_audio.c:205` | `static int inputs(const wa_node *nd)` |
| `link_nodes` | function | `src/web_audio.c:210` | `static int link_nodes(wau_ctx *c, wa_conn k, int dst)` |
| `link_nodes` | function | `src/web_audio.c:232` | `return link_nodes(c, (wa_conn)` |
| `node_free` | function | `src/web_audio.c:90` | `static void node_free(wau_ctx *c, wa_node *nd)` |
| `node_params` | function | `src/web_audio.c:125` | `static void node_params(const wau_ctx *c, wa_node *nd, double x)` |
| `outputs` | function | `src/web_audio.c:204` | `static int outputs(const wa_node *nd)` |
| `pull` | function | `src/web_audio.c:437` | `static void pull(wau_ctx *c, wa_node *nd, int params)` |
| `render_buffer` | function | `src/web_audio.c:378` | `static void render_buffer(wau_ctx *c, wa_node *nd, const float *pv)` |
| `render_source` | function | `src/web_audio.c:418` | `static void render_source(wau_ctx *c, wa_node *nd, const float *pv)` |
| `run_merger` | function | `src/web_audio.c:472` | `static void run_merger(wau_ctx *c, wa_node *nd)` |
| `run_node` | function | `src/web_audio.c:481` | `static void run_node(wau_ctx *c, wa_node *nd)` |
| `sample_at` | function | `src/web_audio.c:367` | `static float sample_at(const float *d, size_t n, double pos, double lo, double hi, int loop)` |
| `sum_input` | function | `src/web_audio.c:457` | `static int sum_input(wau_ctx *c, wa_node *nd, int in, wa_bus *to)` |
| `sweep` | function | `src/web_audio.c:519` | `static void sweep(wau_ctx *c)` |
| `wa_buf_drop` | function | `src/web_audio.c:35` | `void wa_buf_drop(wau_ctx *c, wa_buf *b)` |
| `wa_buf_new` | function | `src/web_audio.c:21` | `wa_buf *wa_buf_new(wau_ctx *c, int ch, size_t n, double rate)` |
| `wa_bus_size` | function | `src/web_audio.c:42` | `int wa_bus_size(wa_bus *b, int ch)` |
| `wa_get` | function | `src/web_audio.c:13` | `wa_node *wa_get(const wau_ctx *c, int id)` |
| `wa_hold` | function | `src/web_audio.c:311` | `float *wa_hold(wau_ctx *c, wa_node *nd, size_t n)` |
| `wa_mix` | function | `src/web_audio.c:58` | `void wa_mix(wa_bus *dst, const float *src, int sch, int discrete)` |
| `wa_twiddle` | function | `src/web_audio.c:320` | `const float *wa_twiddle(wau_ctx *c, size_t n)` |
| `wau_connect` | function | `src/web_audio.c:231` | `int wau_connect(wau_ctx *c, int src, int out, int dst, int in)` |
| `wau_connect_param` | function | `src/web_audio.c:234` | `int wau_connect_param(wau_ctx *c, int src, int out, int dst, int param)` |
| `wau_data` | function | `src/web_audio.c:285` | `int wau_data(wau_ctx *c, int id, const float *const *plane, int ch, size_t n, double rate)` |
| `wau_disconnect` | function | `src/web_audio.c:238` | `int wau_disconnect(wau_ctx *c, int src, int out, int dst, int in, int param)` |
| `wau_ended` | function | `src/web_audio.c:361` | `int wau_ended(wau_ctx *c)` |
| `wau_free` | function | `src/web_audio.c:115` | `void wau_free(wau_ctx *c)` |
| `wau_new` | function | `src/web_audio.c:105` | `wau_ctx *wau_new(double rate, int ch)` |
| `wau_node` | function | `src/web_audio.c:159` | `int wau_node(wau_ctx *c, wau_kind k, int n, double x)` |
| `wau_render` | function | `src/web_audio.c:536` | `int wau_render(wau_ctx *c, float *const *out, size_t quanta)` |
| `wau_set` | function | `src/web_audio.c:260` | `int wau_set(wau_ctx *c, int id, wau_key k, double v)` |
| `wau_share` | function | `src/web_audio.c:331` | `int wau_share(wau_ctx *c, int dst, int src)` |
| `wau_start` | function | `src/web_audio.c:343` | `int wau_start(wau_ctx *c, int id, double when, double offset, double duration)` |
| `wau_stop` | function | `src/web_audio.c:354` | `int wau_stop(wau_ctx *c, int id, double when)` |
| `wau_time` | function | `src/web_audio.c:17` | `double wau_time(const wau_ctx *c)` |
| `FREEDOM_WEB_AUDIO_INTERNAL_H` | macro | `src/web_audio_internal.h:2` | `#define FREEDOM_WEB_AUDIO_INTERNAL_H` |
| `Q` | macro | `src/web_audio_internal.h:10` | `#define Q` |
| `WA_BANDS` | macro | `src/web_audio_internal.h:72` | `#define WA_BANDS` |
| `WA_FFT` | macro | `src/web_audio_internal.h:73` | `#define WA_FFT` |
| `WA_WAVE` | macro | `src/web_audio_internal.h:71` | `#define WA_WAVE` |
| `ch` | type_alias | `src/web_audio_internal.h:11` | `typedef struct wa_buf { int refs, ch;` |
| `looped` | type_alias | `src/web_audio_internal.h:26` | `typedef struct wa_node { int used, kind, orphan, busy, looped;` |
| `param` | type_alias | `src/web_audio_internal.h:24` | `typedef struct wa_conn { int src, out, in, param;` |
| `silent` | type_alias | `src/web_audio_internal.h:13` | `typedef struct wa_bus { int ch, cap, silent;` |
| `v0_ok` | type_alias | `src/web_audio_internal.h:14` | `typedef struct wa_ev { int type, v0_ok;` |
| `value` | type_alias | `src/web_audio_internal.h:16` | `typedef struct wa_param { double value;` |
| `wa_analyser_size` | function | `src/web_audio_internal.h:96` | `void wa_analyser_size(wa_node *nd);` |
| `wa_buf` | struct | `src/web_audio_internal.h:12` | `` |
| `wa_buf_drop` | function | `src/web_audio_internal.h:79` | `void wa_buf_drop(wau_ctx *c, wa_buf *b);` |
| `wa_buf_new` | function | `src/web_audio_internal.h:78` | `wa_buf *wa_buf_new(wau_ctx *c, int ch, size_t n, double rate);` |
| `wa_bus` | struct | `src/web_audio_internal.h:13` | `` |
| `wa_bus_size` | function | `src/web_audio_internal.h:76` | `int wa_bus_size(wa_bus *b, int ch);` |
| `wa_conn` | struct | `src/web_audio_internal.h:25` | `` |
| `wa_conv_free` | function | `src/web_audio_internal.h:99` | `void wa_conv_free(struct wa_conv *v);` |
| `wa_conv_run` | function | `src/web_audio_internal.h:100` | `void wa_conv_run(wau_ctx *c, wa_node *nd);` |
| `wa_delay_read` | function | `src/web_audio_internal.h:91` | `void wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle);` |
| `wa_delay_write` | function | `src/web_audio_internal.h:92` | `void wa_delay_write(wau_ctx *c, wa_node *nd);` |
| `wa_ev` | struct | `src/web_audio_internal.h:15` | `` |
| `wa_get` | function | `src/web_audio_internal.h:75` | `wa_node *wa_get(const wau_ctx *c, int id);` |
| `wa_hold` | function | `src/web_audio_internal.h:81` | `float *wa_hold(wau_ctx *c, wa_node *nd, size_t n);` |
| `wa_ir_ready` | function | `src/web_audio_internal.h:95` | `int wa_ir_ready(wau_ctx *c, wa_node *nd);` |
| `wa_mix` | function | `src/web_audio_internal.h:77` | `void wa_mix(wa_bus *dst, const float *src, int sch, int discrete);` |
| `wa_node` | struct | `src/web_audio_internal.h:27` | `` |
| `wa_nodes_init` | function | `src/web_audio_internal.h:89` | `int wa_nodes_init(wau_ctx *c, wa_node *nd, double x);` |
| `wa_osc` | function | `src/web_audio_internal.h:94` | `void wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b);` |
| `wa_param` | struct | `src/web_audio_internal.h:16` | `` |
| `wa_param_free` | function | `src/web_audio_internal.h:86` | `void wa_param_free(wa_param *p);` |
| `wa_param_init` | function | `src/web_audio_internal.h:85` | `void wa_param_init(wa_param *p, double v, double lo, double hi);` |
| `wa_param_run` | function | `src/web_audio_internal.h:84` | `void wa_param_run(wau_ctx *c, wa_node *nd, int p, float *out, int *flat);` |
| `wa_transform` | function | `src/web_audio_internal.h:90` | `void wa_transform(wau_ctx *c, wa_node *nd, const float *pv);` |
| `wa_twiddle` | function | `src/web_audio_internal.h:80` | `const float *wa_twiddle(wau_ctx *c, size_t n);` |
| `wa_wave_ready` | function | `src/web_audio_internal.h:93` | `int wa_wave_ready(wau_ctx *c, wa_node *nd);` |
| `wau_ctx` | struct | `src/web_audio_internal.h:60` | `` |
| `_GNU_SOURCE` | macro | `src/web_request.c:4` | `#define _GNU_SOURCE` |
| `add_op` | function | `src/web_request.c:473` | `static int add_op(char *block, size_t cap, ho_side side, char op, const hdr *h)` |
| `any_match` | function | `src/web_request.c:246` | `static int any_match(const wr_list *l, const char *url)` |
| `can_block` | function | `src/web_request.c:20` | `static int can_block(wr_event ev)` |
| `covered` | function | `src/web_request.c:257` | `static int covered(const wr_ext *x, const wr_request *r)` |
| `diff_name` | function | `src/web_request.c:480` | `static int diff_name(const jsl_doc *d, int list, ho_side side, const char *lines, const hdr *h, c...` |
| `ext_clear` | function | `src/web_request.c:113` | `static void ext_clear(wr_ext *x)` |
| `filter_add` | function | `src/web_request.c:218` | `static void filter_add(wr_state *s, uint16_t ext, uint64_t id)` |
| `filter_drop` | function | `src/web_request.c:208` | `static int filter_drop(wr_state *s, uint16_t ext, uint64_t id)` |
| `has` | function | `src/web_request.c:251` | `static int has(const wr_list *l, const char *s)` |
| `hdr` | struct | `src/web_request.c:453` | `` |
| `id` | type_alias | `src/web_request.c:23` | `typedef struct wr_listener { uint64_t id;` |
| `id` | type_alias | `src/web_request.c:39` | `typedef struct wr_filter { uint64_t id;` |
| `ieq` | function | `src/web_request.c:442` | `static int ieq(const char *a, size_t n, const char *b, size_t m)` |
| `list_add` | function | `src/web_request.c:71` | `static int list_add(wr_list *l, const char *s)` |
| `list_free` | function | `src/web_request.c:64` | `static void list_free(wr_list *l)` |
| `list_read` | function | `src/web_request.c:81` | `static int list_read(const jsl_doc *d, int node, wr_list *l, size_t cap)` |
| `listen_to` | function | `src/web_request.c:179` | `static void listen_to(wr_ext *x, uint64_t id, const char *json, size_t len)` |
| `listener_free` | function | `src/web_request.c:91` | `static void listener_free(wr_listener *l)` |
| `listeners_clear` | function | `src/web_request.c:96` | `static void listeners_clear(wr_ext *x)` |
| `matchable` | function | `src/web_request.c:238` | `static const char *matchable(const char *url, char buf[WX_URL_MAX + 1])` |
| `next_line` | function | `src/web_request.c:309` | `static int next_line(const char **p, const char **name, size_t *nl, const char **value, size_t *vl)` |
| `nth_answer` | function | `src/web_request.c:456` | `static int nth_answer(const jsl_doc *d, int list, const char *name, size_t nl, size_t k, hdr *h)` |
| `nth_line` | function | `src/web_request.c:466` | `static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h)` |
| `out` | struct | `src/web_request.c:277` | `` |
| `perm_block` | type_alias | `src/web_request.c:32` | `typedef struct wr_ext { int perm, perm_block;` |
| `put` | function | `src/web_request.c:279` | `static void put(out *o, const char *s, size_t l)` |
| `put_field` | function | `src/web_request.c:297` | `static void put_field(out *o, const char *key, const char *v, size_t max)` |
| `put_headers` | function | `src/web_request.c:326` | `static void put_headers(out *o, const char *key, const char *lines)` |
| `puts_` | function | `src/web_request.c:294` | `static void puts_(out *o, const char *s)` |
| `split` | function | `src/web_request.c:155` | `static int split(const char *d, size_t len, char k, uint64_t *id, size_t *rest)` |
| `unlisten` | function | `src/web_request.c:169` | `static void unlisten(wr_ext *x, uint64_t id)` |
| `wr_answer` | function | `src/web_request.c:423` | `wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap)` |
| `wr_answer_headers` | function | `src/web_request.c:501` | `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block,...` |
| `wr_answer_id` | function | `src/web_request.c:413` | `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen)` |
| `wr_ext` | struct | `src/web_request.c:33` | `` |
| `wr_ext_gone` | function | `src/web_request.c:105` | `void wr_ext_gone(wr_state *s, uint16_t ext)` |
| `wr_filter` | struct | `src/web_request.c:40` | `` |
| `wr_filter_piece` | function | `src/web_request.c:268` | `int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, siz...` |
| `wr_filter_take` | function | `src/web_request.c:263` | `int wr_filter_take(wr_state *s, uint16_t ext, const wr_request *r)` |
| `wr_free` | function | `src/web_request.c:119` | `void wr_free(wr_state *s)` |
| `wr_list` | struct | `src/web_request.c:22` | `` |
| `wr_listener` | struct | `src/web_request.c:24` | `` |
| `wr_may_block` | function | `src/web_request.c:150` | `int wr_may_block(const wr_state *s, uint16_t ext)` |
| `wr_message` | function | `src/web_request.c:225` | `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len)` |
| `wr_new` | function | `src/web_request.c:103` | `wr_state *wr_new(void)` |
| `wr_question` | function | `src/web_request.c:351` | `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask...` |
| `wr_set_ext` | function | `src/web_request.c:125` | `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len)` |
| `wr_state` | struct | `src/web_request.c:42` | `` |
| `wr_type_name` | function | `src/web_request.c:48` | `const char *wr_type_name(int dest)` |
| `check` | function | `src/web_storage.c:66` | `static int check(const char *blob, size_t len, size_t *bytes_out)` |
| `find` | function | `src/web_storage.c:119` | `static wst_origin *find(const wst_db *db, const char *origin)` |
| `get_u32` | function | `src/web_storage.c:26` | `static uint32_t get_u32(const unsigned char *p)` |
| `in_scope` | function | `src/web_storage.c:247` | `static const char *in_scope(const char *key, uint32_t scope)` |
| `key_cmp` | function | `src/web_storage.c:57` | `static int key_cmp(const void *a, const void *b)` |
| `key_ref` | struct | `src/web_storage.c:55` | `` |
| `put_u32` | function | `src/web_storage.c:202` | `static void put_u32(char *b, uint32_t v)` |
| `utf8_ok` | function | `src/web_storage.c:33` | `static int utf8_ok(const unsigned char *s, size_t n)` |
| `wst_copy_scope` | function | `src/web_storage.c:264` | `void wst_copy_scope(wst_db *db, uint32_t from, uint32_t to)` |
| `wst_db` | struct | `src/web_storage.c:21` | `` |
| `wst_decode_check` | function | `src/web_storage.c:102` | `int wst_decode_check(const char *blob, size_t len)` |
| `wst_drop_scope` | function | `src/web_storage.c:254` | `void wst_drop_scope(wst_db *db, uint32_t scope)` |
| `wst_encode` | function | `src/web_storage.c:126` | `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)` |
| `wst_foreach` | function | `src/web_storage.c:182` | `int wst_foreach(const char *blob, size_t len,                 void (*fn)(void *ctx, const char *k...` |
| `wst_free` | function | `src/web_storage.c:110` | `void wst_free(wst_db *db)` |
| `wst_new` | function | `src/web_storage.c:106` | `wst_db *wst_new(void)` |
| `wst_origin` | struct | `src/web_storage.c:13` | `` |
| `wst_origin_bytes` | function | `src/web_storage.c:176` | `size_t wst_origin_bytes(const wst_db *db, const char *origin)` |
| `wst_pack` | function | `src/web_storage.c:207` | `int wst_pack(const char *const *keys, const size_t *klens,              const char *const *vals, ...` |
| `wst_replace` | function | `src/web_storage.c:141` | `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)` |
| `wst_scoped` | function | `src/web_storage.c:240` | `int wst_scoped(uint32_t scope, const char *origin, char *out, size_t cap)` |
| `CRX_HEAD` | macro | `src/web_store.c:17` | `#define CRX_HEAD` |
| `CRX_ID_BYTES` | macro | `src/web_store.c:18` | `#define CRX_ID_BYTES` |
| `PB_ECDSA` | macro | `src/web_store.c:20` | `#define PB_ECDSA` |
| `PB_RSA` | macro | `src/web_store.c:19` | `#define PB_RSA` |
| `PB_SIGNED` | macro | `src/web_store.c:21` | `#define PB_SIGNED` |
| `crx3` | struct | `src/web_store.c:25` | `` |
| `cws_crx_id` | function | `src/web_store.c:146` | `int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])` |
| `cws_crx_url` | function | `src/web_store.c:63` | `int cws_crx_url(const char *id, char *out, size_t cap)` |
| `cws_crx_verify` | function | `src/web_store.c:179` | `cws_status cws_crx_verify(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])` |
| `cws_item_id` | function | `src/web_store.c:40` | `int cws_item_id(const char *url, char out[CWS_ID_LEN + 1])` |
| `field` | function | `src/web_store.c:86` | `static int field(span *s, uint64_t *no, span *body)` |
| `id_ok` | function | `src/web_store.c:33` | `static int id_ok(const char *s, size_t n)` |
| `id_text` | function | `src/web_store.c:138` | `static void id_text(const uint8_t *b, char out[CWS_ID_LEN + 1])` |
| `parse` | function | `src/web_store.c:110` | `static int parse(const uint8_t *d, size_t len, crx3 *c)` |
| `signed_data` | type_alias | `src/web_store.c:24` | `typedef struct crx3 { span signed_data;` |
| `signs` | function | `src/web_store.c:155` | `static int signs(const crx3 *c, size_t i)` |
| `span` | struct | `src/web_store.c:23` | `` |
| `varint` | function | `src/web_store.c:73` | `static int varint(span *s, uint64_t *v)` |
| `wc_derive` | function | `src/webcaps.c:17` | `wc_caps wc_derive(wc_input in)` |
| `wc_from_flags` | function | `src/webcaps.c:45` | `wc_caps wc_from_flags(bool js, bool css, bool images)` |
| `wc_render_caps` | function | `src/webcaps.c:56` | `rdp_caps wc_render_caps(wc_caps c)` |
| `wc_safe` | function | `src/webcaps.c:12` | `wc_caps wc_safe(void)` |
| `wc_tick_quota` | function | `src/webcaps.c:63` | `int wc_tick_quota(const wc_caps *c)` |
| `aes` | function | `src/webcrypto.c:210` | `static const EVP_CIPHER *aes(size_t klen, const char *mode)` |
| `curve_of` | function | `src/webcrypto.c:77` | `static wcr_curve curve_of(EVP_PKEY *pkey)` |
| `ec_key` | function | `src/webcrypto.c:32` | `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)` |
| `ec_parts` | function | `src/webcrypto.c:61` | `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)` |
| `p1363_from_der` | function | `src/webcrypto.c:143` | `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)` |
| `wcr_aes_cbc` | function | `src/webcrypto.c:260` | `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...` |
| `wcr_aes_ctr` | function | `src/webcrypto.c:278` | `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,      ...` |
| `wcr_aes_gcm` | function | `src/webcrypto.c:219` | `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,       ...` |
| `wcr_ec_check` | function | `src/webcrypto.c:97` | `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)` |
| `wcr_ec_generate` | function | `src/webcrypto.c:89` | `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)` |
| `wcr_ec_pair_check` | function | `src/webcrypto.c:104` | `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)` |
| `wcr_ecdh` | function | `src/webcrypto.c:111` | `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)` |
| `wcr_ecdsa_sign` | function | `src/webcrypto.c:154` | `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,                  ...` |
| `wcr_ecdsa_verify` | function | `src/webcrypto.c:171` | `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,    ...` |
| `wcr_hash_len` | function | `src/webcrypto.c:24` | `size_t wcr_hash_len(wcr_hash h)` |
| `wcr_hkdf` | function | `src/webcrypto.c:304` | `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,           ...` |
| `wcr_hmac` | function | `src/webcrypto.c:201` | `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...` |
| `wcr_pbkdf2` | function | `src/webcrypto.c:324` | `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,         ...` |
| `wcr_pkcs8_decode` | function | `src/webcrypto.c:378` | `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)` |
| `wcr_pkcs8_encode` | function | `src/webcrypto.c:364` | `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...` |
| `wcr_point_len` | function | `src/webcrypto.c:23` | `size_t wcr_point_len(wcr_curve c)` |
| `wcr_prime` | function | `src/webcrypto.c:396` | `void wcr_prime(void)` |
| `wcr_random` | function | `src/webcrypto.c:26` | `int wcr_random(uint8_t *out, size_t n)` |
| `wcr_scalar_len` | function | `src/webcrypto.c:22` | `size_t wcr_scalar_len(wcr_curve c)` |
| `wcr_spki_decode` | function | `src/webcrypto.c:349` | `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)` |
| `wcr_spki_encode` | function | `src/webcrypto.c:336` | `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)` |
| `decode` | function | `src/webcrypto_rsa.c:41` | `static EVP_PKEY *decode(const uint8_t *der, size_t n, int priv)` |
| `encode` | function | `src/webcrypto_rsa.c:20` | `static int encode(EVP_PKEY *k, int priv, wrs_key *out)` |
| `generate` | function | `src/webcrypto_rsa.c:81` | `static EVP_PKEY *generate(unsigned bits, unsigned e)` |
| `key_of` | function | `src/webcrypto_rsa.c:59` | `static EVP_PKEY *key_of(const wrs_key *k, int priv)` |
| `oaep` | function | `src/webcrypto_rsa.c:152` | `static int oaep(int enc, const wrs_key *key, wcr_hash h, const uint8_t *label, size_t ln, const u...` |
| `signature` | function | `src/webcrypto_rsa.c:187` | `static int signature(int make, const wrs_key *key, wrs_scheme s, wcr_hash h, int salt, const uint...` |
| `sound` | function | `src/webcrypto_rsa.c:64` | `static int sound(EVP_PKEY *k, int priv)` |
| `wrs_decrypt` | function | `src/webcrypto_rsa.c:181` | `int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *...` |
| `wrs_encrypt` | function | `src/webcrypto_rsa.c:176` | `int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *i...` |
| `wrs_from_parts` | function | `src/webcrypto_rsa.c:128` | `int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out)` |
| `wrs_generate` | function | `src/webcrypto_rsa.c:94` | `int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub)` |
| `wrs_import` | function | `src/webcrypto_rsa.c:103` | `int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out)` |
| `wrs_parts` | function | `src/webcrypto_rsa.c:112` | `int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count)` |
| `wrs_prime` | function | `src/webcrypto_rsa.c:229` | `void wrs_prime(void)` |
| `wrs_sign` | function | `src/webcrypto_rsa.c:215` | `int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t ...` |
| `wrs_verify` | function | `src/webcrypto_rsa.c:224` | `int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t...` |
| `SLIT` | macro | `src/webext.c:1027` | `#define SLIT(s, lit)` |
| `SLIT` | function | `src/webext.c:1084` | `SLIT(&s, "(function()` |
| `SLIT` | function | `src/webext.c:1108` | `SLIT(&s, "(function()` |
| `SLIT` | function | `src/webext.c:1120` | `SLIT(&s, "(function()` |
| `SLIT` | function | `src/webext.c:1136` | `SLIT(&s, "(function()` |
| `SLIT` | function | `src/webext.c:1163` | `SLIT(&s, "(function()` |
| `WX_HDR` | macro | `src/webext.c:12` | `#define WX_HDR` |
| `WX_ID_MAX` | macro | `src/webext.c:11` | `#define WX_ID_MAX` |
| `WX_ITEM_HDR` | macro | `src/webext.c:13` | `#define WX_ITEM_HDR` |
| `WX_MAX_PATH_LEN` | macro | `src/webext.c:10` | `#define WX_MAX_PATH_LEN` |
| `WX_MAX_PATTERN_LEN` | macro | `src/webext.c:9` | `#define WX_MAX_PATTERN_LEN` |
| `WX_RUN_INJECTION` | macro | `src/webext.c:701` | `#define WX_RUN_INJECTION` |
| `any_glob` | function | `src/webext.c:184` | `static int any_glob(const wx_list *l, const char *url)` |
| `any_pattern` | function | `src/webext.c:179` | `static int any_pattern(const wx_list *l, const char *url)` |
| `cscript_free` | function | `src/webext.c:240` | `static void cscript_free(wx_cscript *c)` |
| `dup_n` | function | `src/webext.c:17` | `static char *dup_n(const char *s, size_t n)` |
| `eq_ci` | function | `src/webext.c:28` | `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)` |
| `gecko_id` | function | `src/webext.c:321` | `static const char *gecko_id(const jsl_doc *d, int root)` |
| `has_permission` | function | `src/webext.c:348` | `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)` |
| `ident_ok` | function | `src/webext.c:1029` | `static int ident_ok(const char *c)` |
| `le32` | function | `src/webext.c:579` | `static void le32(uint8_t *p, uint32_t v)` |
| `leads` | function | `src/webext.c:1041` | `* page code leads (through .constructor) to the PAGE's Function, never to this global. */ static ...` |
| `list_free` | function | `src/webext.c:34` | `static void list_free(wx_list *l)` |
| `lower` | function | `src/webext.c:26` | `static char lower(char c)` |
| `message_of` | function | `src/webext.c:538` | `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)` |
| `name_char` | function | `src/webext.c:534` | `static int name_char(char c)` |
| `ok` | function | `src/webext.c:207` | `* 0 ok (absent key = empty list), -1 the entry must be dropped. */ _Static_assert(WX_MAX_FILES <= 32u, "one bit per...` |
| `rd32` | function | `src/webext.c:580` | `static uint32_t rd32(const uint8_t *p)` |
| `read_bg` | function | `src/webext.c:409` | `static int read_bg(const jsl_doc *d, int root, wx_manifest *m)` |
| `read_cscript` | function | `src/webext.c:248` | `static int read_cscript(const jsl_doc *d, int o, int registered, wx_cscript *c)` |
| `read_cscripts` | function | `src/webext.c:276` | `static int read_cscripts(const jsl_doc *d, int cs, size_t cap, int registered, wx_manifest *out)` |
| `read_dnr` | function | `src/webext.c:360` | `static int read_dnr(const jsl_doc *d, int root, wx_manifest *m)` |
| `read_list` | function | `src/webext.c:209` | `static int read_list(const jsl_doc *d, int obj, const char *key, int path_mode, wx_list *l, uint3...` |
| `read_pages` | function | `src/webext.c:439` | `static int read_pages(const jsl_doc *d, int root, wx_manifest *m)` |
| `sanitized_id` | function | `src/webext.c:300` | `static char *sanitized_id(const char *s, int braces)` |
| `sbuf` | struct | `src/webext.c:1009` | `` |
| `scheme_is` | function | `src/webext.c:119` | `static int scheme_is(const url_parts *u, const char *s)` |
| `split_url` | function | `src/webext.c:91` | `static int split_url(const char *url, url_parts *u)` |
| `sput` | function | `src/webext.c:1011` | `static void sput(sbuf *s, const char *t, size_t l)` |
| `star_match` | function | `src/webext.c:42` | `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)` |
| `text_field` | function | `src/webext.c:314` | `static char *text_field(const jsl_doc *d, int root, const char *key)` |
| `url_no_fragment` | function | `src/webext.c:177` | `static size_t url_no_fragment(const char *url)` |
| `url_parts` | struct | `src/webext.c:85` | `` |
| `web_scheme` | function | `src/webext.c:121` | `static int web_scheme(const url_parts *u)` |
| `wx_buf_add` | function | `src/webext.c:586` | `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...` |
| `wx_buf_free` | function | `src/webext.c:584` | `void wx_buf_free(wx_buf *b)` |
| `wx_buf_init` | function | `src/webext.c:582` | `void wx_buf_init(wx_buf *b)` |
| `wx_buf_mark` | function | `src/webext.c:614` | `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)` |
| `wx_buf_rollback` | function | `src/webext.c:619` | `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)` |
| `wx_buf_take` | function | `src/webext.c:625` | `uint8_t *wx_buf_take(wx_buf *b, size_t *len)` |
| `wx_bundle_decode` | function | `src/webext.c:662` | `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)` |
| `wx_bundle_ext_mask` | function | `src/webext.c:645` | `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)` |
| `wx_cscript_applies` | function | `src/webext.c:193` | `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)` |
| `wx_cscripts_parse` | function | `src/webext.c:287` | `wx_status wx_cscripts_parse(const char *arr, size_t len, wx_manifest *out)` |
| `wx_empty_bundle` | function | `src/webext.c:636` | `uint8_t *wx_empty_bundle(size_t *len)` |
| `wx_ext_canonical` | function | `src/webext.c:481` | `int wx_ext_canonical(const char *url, char *out, size_t cap)` |
| `wx_ext_url` | function | `src/webext.c:454` | `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)` |
| `wx_glob` | function | `src/webext.c:172` | `int wx_glob(const char *glob, const char *url)` |
| `wx_i18n_expand` | function | `src/webext.c:548` | `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)` |
| `wx_js_inject_main` | function | `src/webext.c:1129` | `char *wx_js_inject_main(const char *chan, uint64_t id, const char *json, size_t jlen, size_t *len)` |
| `wx_js_program_ch` | function | `src/webext.c:1149` | `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,           ...` |
| `wx_js_user_begin` | function | `src/webext.c:1116` | `char *wx_js_user_begin(const char *metadata, size_t mlen, size_t *len)` |
| `wx_js_user_world` | function | `src/webext.c:1105` | `char *wx_js_user_world(size_t *len)` |
| `wx_js_world` | function | `src/webext.c:1080` | `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len)` |
| `wx_locale_ok` | function | `src/webext.c:56` | `int wx_locale_ok(const char *s)` |
| `wx_manifest_free` | function | `src/webext.c:331` | `void wx_manifest_free(wx_manifest *m)` |
| `wx_manifest_parse` | function | `src/webext.c:495` | `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)` |
| `wx_match_pattern` | function | `src/webext.c:125` | `int wx_match_pattern(const char *pattern, const char *url)` |
| `wx_path_ok` | function | `src/webext.c:66` | `int wx_path_ok(const char *rel)` |
| `WXS_ID_CAP` | macro | `src/webext_store.c:58` | `#define WXS_ID_CAP` |
| `WXS_MAX_ASSET` | macro | `src/webext_store.c:57` | `#define WXS_MAX_ASSET` |
| `WXS_MAX_REDIRECTS` | macro | `src/webext_store.c:56` | `#define WXS_MAX_REDIRECTS` |
| `WXS_MAX_RULES_FILE` | macro | `src/webext_store.c:55` | `#define WXS_MAX_RULES_FILE` |
| `_GNU_SOURCE` | macro | `src/webext_store.c:1` | `#define _GNU_SOURCE` |
| `dfd` | type_alias | `src/webext_store.c:33` | `typedef struct wxs_src { int dfd;` |
| `dnr_type_of` | function | `src/webext_store.c:566` | `static dnr_type dnr_type_of(int dest)` |
| `dyn_free` | function | `src/webext_store.c:150` | `static void dyn_free(wxs_dyn *d)` |
| `entries_free` | function | `src/webext_store.c:142` | `static void entries_free(wxs_entry *en, const wx_manifest *m)` |
| `ext_free` | function | `src/webext_store.c:158` | `static void ext_free(wxs_ext *x)` |
| `ext_may` | function | `src/webext_store.c:585` | `static int ext_may(void *ctx, int ext)` |
| `ext_perm` | struct | `src/webext_store.c:582` | `` |
| `files_free` | function | `src/webext_store.c:134` | `static void files_free(wxs_file *f, size_t n)` |
| `header_block` | function | `src/webext_store.c:608` | `static size_t header_block(const wxs_hdr_ask *a, const char *url, const char *method, int respons...` |
| `load_into` | function | `src/webext_store.c:385` | `static void load_into(wxs_store *s, const char *root)` |
| `load_one` | function | `src/webext_store.c:304` | `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)` |
| `m` | type_alias | `src/webext_store.c:37` | `typedef struct wxs_ext { wx_manifest m;` |
| `m` | type_alias | `src/webext_store.c:62` | `typedef struct wxs_dyn { wx_manifest m;` |
| `messages_of` | function | `src/webext_store.c:188` | `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)` |
| `name_cmp` | function | `src/webext_store.c:383` | `static int name_cmp(const void *a, const void *b)` |
| `net_build` | function | `src/webext_store.c:250` | `static dnr_engine *net_build(const wxs_store *s, int verbose)` |
| `net_start` | function | `src/webext_store.c:299` | `static void net_start(wxs_store *s)` |
| `package_suffix` | function | `src/webext_store.c:205` | `static const char *package_suffix(const char *name)` |
| `read_beneath` | function | `src/webext_store.c:80` | `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)` |
| `read_list` | function | `src/webext_store.c:175` | `static wxs_file *read_list(const wxs_src *src, const wx_list *l, uint32_t code)` |
| `src_close` | function | `src/webext_store.c:242` | `static void src_close(wxs_src *src, char *pkg)` |
| `src_read` | function | `src/webext_store.c:125` | `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)` |
| `store_new` | function | `src/webext_store.c:412` | `static wxs_store *store_new(void)` |
| `war_extend` | function | `src/webext_store.c:274` | `static void war_extend(wxs_store *s, const dnr_engine *e)` |
| `wxs_apply_api` | function | `src/webext_store.c:852` | `int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)` |
| `wxs_bg_bundle` | function | `src/webext_store.c:741` | `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_bg_doc` | function | `src/webext_store.c:818` | `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_bg_path` | function | `src/webext_store.c:813` | `const char *wxs_bg_path(const wxs_store *s, size_t ext)` |
| `wxs_bundle_for` | function | `src/webext_store.c:478` | `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)` |
| `wxs_count` | function | `src/webext_store.c:447` | `size_t wxs_count(const wxs_store *s)` |
| `wxs_dyn` | struct | `src/webext_store.c:62` | `` |
| `wxs_entry` | struct | `src/webext_store.c:27` | `` |
| `wxs_ext` | struct | `src/webext_store.c:38` | `` |
| `wxs_ext_applies` | function | `src/webext_store.c:513` | `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)` |
| `wxs_ext_id` | function | `src/webext_store.c:728` | `const char *wxs_ext_id(const wxs_store *s, size_t ext)` |
| `wxs_ext_index` | function | `src/webext_store.c:758` | `size_t wxs_ext_index(const wxs_store *s, const char *id)` |
| `wxs_file` | struct | `src/webext_store.c:22` | `` |
| `wxs_free` | function | `src/webext_store.c:716` | `void wxs_free(wxs_store *s)` |
| `wxs_has_action` | function | `src/webext_store.c:765` | `int wxs_has_action(const wxs_store *s, size_t ext)` |
| `wxs_host_allowed` | function | `src/webext_store.c:872` | `int wxs_host_allowed(const wxs_store *s, size_t ext, const char *url)` |
| `wxs_id` | function | `src/webext_store.c:448` | `const char *wxs_id(const wxs_store *s, size_t i)` |
| `wxs_is_disabled` | function | `src/webext_store.c:407` | `int wxs_is_disabled(const char *name)` |
| `wxs_load_dirs` | function | `src/webext_store.c:434` | `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)` |
| `wxs_load_root` | function | `src/webext_store.c:426` | `wxs_store *wxs_load_root(const char *root)` |
| `wxs_manifest_json` | function | `src/webext_store.c:525` | `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_meta` | function | `src/webext_store.c:532` | `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_mime_of` | function | `src/webext_store.c:645` | `const char *wxs_mime_of(const char *path)` |
| `wxs_name` | function | `src/webext_store.c:449` | `const char *wxs_name(const wxs_store *s, size_t i)` |
| `wxs_net_decide` | function | `src/webext_store.c:604` | `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...` |
| `wxs_net_route` | function | `src/webext_store.c:591` | `dnr_result wxs_net_route(const wxs_store *s, const char *url, const char *initiator, int dest, co...` |
| `wxs_net_rule_count` | function | `src/webext_store.c:661` | `size_t wxs_net_rule_count(const wxs_store *s)` |
| `wxs_options` | function | `src/webext_store.c:773` | `const char *wxs_options(const wxs_store *s, size_t ext)` |
| `wxs_page_bundle` | function | `src/webext_store.c:777` | `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len)` |
| `wxs_page_read` | function | `src/webext_store.c:795` | `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const...` |
| `wxs_popup` | function | `src/webext_store.c:769` | `const char *wxs_popup(const wxs_store *s, size_t ext)` |
| `wxs_read` | function | `src/webext_store.c:732` | `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)` |
| `wxs_redirect_body` | function | `src/webext_store.c:632` | `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)` |
| `wxs_request_headers` | function | `src/webext_store.c:620` | `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...` |
| `wxs_response_headers` | function | `src/webext_store.c:625` | `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char ...` |
| `wxs_set_dynamic` | function | `src/webext_store.c:539` | `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)` |
| `wxs_set_net` | function | `src/webext_store.c:670` | `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,               ...` |
| `wxs_src` | struct | `src/webext_store.c:33` | `` |
| `wxs_store` | struct | `src/webext_store.c:69` | `` |
| `wxs_styles` | function | `src/webext_store.c:502` | `int wxs_styles(const wxs_store *s, const char *url, int is_frame)` |
| `block_hash` | function | `src/webfont.c:613` | `static unsigned long long block_hash(const char *s, size_t n)` |
| `candidates` | function | `src/webfont.c:7` | `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);` |
| `ci_eq_span` | function | `src/webfont.c:29` | `static int ci_eq_span(const char *s, size_t n, const char *kw)` |
| `emit` | function | `src/webfont.c:130` | `static void emit(wf_list *out, const char *family,                  const char *url, size_t ulen,...` |
| `emit_data` | function | `src/webfont.c:147` | `static void emit_data(wf_list *out, const char *family,                       const char *span, s...` |
| `emit_family_format` | function | `src/webfont.c:102` | `static void emit_family_format(wf_ref *r, const char *family, const char *format)` |
| `emit_slot` | function | `src/webfont.c:87` | `static wf_ref *emit_slot(wf_list *out)` |
| `has_face` | function | `src/webfont.c:220` | `static int has_face(const wf_list *l, const char *family, int bold, int italic)` |
| `is_ws` | function | `src/webfont.c:20` | `static int is_ws(char c)` |
| `lower_ch` | function | `src/webfont.c:24` | `static int lower_ch(char c)` |
| `lower_ch` | function | `src/webfont.c:370` | `&& lower_ch(s[k]) == 's' && k + 3 < bend                 && lower_ch(s[k + 1]) == 'r' && lower_ch...` |
| `next_face` | function | `src/webfont.c:500` | `static int next_face(const char *css, size_t len, size_t *i, size_t *at, size_t *open, size_t *end)` |
| `range_covers` | function | `src/webfont.c:200` | `static int range_covers(const char *s, size_t n, unsigned long cp)` |
| `range_hex` | function | `src/webfont.c:182` | `static size_t range_hex(const char *s, size_t n, unsigned long *lo, unsigned long *hi)` |
| `scan_face_block` | function | `src/webfont.c:231` | `static void scan_face_block(const char *s, size_t bstart, size_t bend,                           ...` |
| `span_is_data` | function | `src/webfont.c:118` | `static int span_is_data(const char *span, size_t slen)` |
| `wf_declares_face` | function | `src/webfont.c:486` | `int wf_declares_face(const char *css, size_t len)` |
| `wf_list_free` | function | `src/webfont.c:50` | `void wf_list_free(wf_list *l)` |
| `wf_new_faces` | function | `src/webfont.c:619` | `size_t wf_new_faces(const char *css, size_t len, wf_seen *seen, char **out)` |
| `wf_only_faces` | function | `src/webfont.c:596` | `char *wf_only_faces(const char *css, size_t len, size_t *out_len)` |
| `wf_ref_move` | function | `src/webfont.c:65` | `void wf_ref_move(wf_ref *dst, wf_ref *src)` |
| `wf_scan` | function | `src/webfont.c:544` | `int wf_scan(const char *css, size_t len, wf_list *out)` |
| `wf_supported_format` | function | `src/webfont.c:75` | `int wf_supported_format(const char *fmt)` |
| `wf_weights_used` | function | `src/webfont.c:562` | `unsigned wf_weights_used(const char *css, size_t len)` |
| `WF_DATA_URL_MAX` | macro | `src/webfont_load.c:81` | `#define WF_DATA_URL_MAX` |
| `WF_PASS_WEIGHT` | macro | `src/webfont_load.c:53` | `#define WF_PASS_WEIGHT` |
| `document_pass` | function | `src/webfont_load.c:236` | `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `fetch` | type_alias | `src/webfont_load.c:41` | `typedef struct wf_cursor { wf_fetch_fn fetch;` |
| `font_magic` | function | `src/webfont_load.c:22` | `static int font_magic(const char *b, size_t n)` |
| `hash` | type_alias | `src/webfont_load.c:31` | `typedef struct wf_key { unsigned hash;` |
| `key_find` | function | `src/webfont_load.c:55` | `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)` |
| `process_refs` | function | `src/webfont_load.c:171` | `static void process_refs(wf_cursor *cur, const wf_ref *refs, size_t nrefs, const char *base_url)` |
| `ref` | function | `src/webfont_load.c:163` | `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);` |
| `scan_inline` | function | `src/webfont_load.c:185` | `static void scan_inline(const char *html, size_t len, const char *page_url,                      ...` |
| `wf_cursor` | struct | `src/webfont_load.c:41` | `` |
| `wf_key` | struct | `src/webfont_load.c:31` | `` |
| `wf_load_document` | function | `src/webfont_load.c:274` | `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                      co...` |
| `wf_prefetch_document` | function | `src/webfont_load.c:280` | `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `WH2_EXPORT` | macro | `src/wire_h2.c:15` | `#define WH2_EXPORT` |
| `_GNU_SOURCE` | macro | `src/wire_h2.c:8` | `#define _GNU_SOURCE` |
| `nghttp2_session_set_local_window_size` | function | `src/wire_h2.c:42` | `WH2_EXPORT int nghttp2_session_set_local_window_size(nghttp2_session *session, uint8_t flags,    ...` |
| `nghttp2_submit_request` | function | `src/wire_h2.c:50` | `WH2_EXPORT int32_t nghttp2_submit_request(nghttp2_session *session,                              ...` |
| `nghttp2_submit_settings` | function | `src/wire_h2.c:32` | `WH2_EXPORT int nghttp2_submit_settings(nghttp2_session *session, uint8_t flags,                  ...` |
| `real_of` | function | `src/wire_h2.c:30` | `static void *real_of(const char *name)` |
| `wid_ech_grease` | function | `src/wire_identity.c:65` | `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap)` |
| `wid_h2_order` | function | `src/wire_identity.c:40` | `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap)` |
| `wid_h2_rank` | function | `src/wire_identity.c:20` | `int wid_h2_rank(const uint8_t *name, size_t len)` |
| `wid_h2_settings` | function | `src/wire_identity.c:8` | `size_t wid_h2_settings(wid_h2_setting *out, size_t cap)` |
| `wid_rsl_parse` | function | `src/wire_identity.c:57` | `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment)` |
| `add_ext` | function | `src/wire_tls.c:10` | `static int add_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char **out,   ...` |
| `free_ext` | function | `src/wire_tls.c:40` | `static void free_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *out,  ...` |
| `parse_ext` | function | `src/wire_tls.c:46` | `static int parse_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *in,   ...` |
| `wtl_apply` | function | `src/wire_tls.c:68` | `int wtl_apply(void *ssl_ctx, const wtl_opts *opts)` |
| `WD_MAX_NAMES` | macro | `src/wl_display.c:10` | `#define WD_MAX_NAMES` |
| `WD_NAME_MAX` | macro | `src/wl_display.c:11` | `#define WD_NAME_MAX` |
| `WD_PREFIX` | macro | `src/wl_display.c:8` | `#define WD_PREFIX` |
| `WD_PREFIX_LEN` | macro | `src/wl_display.c:9` | `#define WD_PREFIX_LEN` |
| `_POSIX_C_SOURCE` | macro | `src/wl_display.c:1` | `#define _POSIX_C_SOURCE` |
| `wd_index` | function | `src/wl_display.c:13` | `static int wd_index(const char *name, unsigned long *idx)` |
| `wd_pick` | function | `src/wl_display.c:27` | `int wd_pick(const char *const *names, size_t n, char *out, size_t cap)` |
| `wd_resolve_env` | function | `src/wl_display.c:42` | `int wd_resolve_env(void)` |
| `WLG_POLL_MS` | macro | `src/wl_guard.c:17` | `#define WLG_POLL_MS` |
| `_DEFAULT_SOURCE` | macro | `src/wl_guard.c:5` | `#define _DEFAULT_SOURCE` |
| `guard_main` | function | `src/wl_guard.c:26` | `static void *guard_main(void *arg)` |
| `wl_guard` | struct | `src/wl_guard.c:19` | `` |
| `wlg_start` | function | `src/wl_guard.c:45` | `wl_guard *wlg_start(struct wl_display *display)` |
| `wlg_stop` | function | `src/wl_guard.c:61` | `void wlg_stop(wl_guard *g)` |
| `WH_READS_PER_PUMP` | macro | `src/ws_hub.c:21` | `#define WH_READS_PER_PUMP` |
| `WH_RECV_CHUNK` | macro | `src/ws_hub.c:22` | `#define WH_RECV_CHUNK` |
| `_POSIX_C_SOURCE` | macro | `src/ws_hub.c:6` | `#define _POSIX_C_SOURCE` |
| `conn_clear` | function | `src/ws_hub.c:98` | `static void conn_clear(wh_conn *c)` |
| `dup_str` | function | `src/ws_hub.c:54` | `static char *dup_str(const char *s)` |
| `fail_conn` | function | `src/ws_hub.c:257` | `static void fail_conn(wh_conn *c, int id, wh_emit_fn emit, void *ctx)` |
| `find_id` | function | `src/ws_hub.c:104` | `static wh_conn *find_id(wh_hub *h, int id)` |
| `find_token` | function | `src/ws_hub.c:110` | `static wh_conn *find_token(wh_hub *h, uint64_t token)` |
| `job_free` | function | `src/ws_hub.c:63` | `static void job_free(wh_job *j)` |
| `job_str` | function | `src/ws_hub.c:71` | `static int job_str(wh_job *j, size_t slot, const char **field)` |
| `open_thread` | function | `src/ws_hub.c:79` | `static void *open_thread(void *arg)` |
| `used` | type_alias | `src/ws_hub.c:23` | `typedef struct wh_conn { int used;` |
| `wfd` | type_alias | `src/ws_hub.c:43` | `typedef struct wh_job { int wfd;` |
| `wh_close` | function | `src/ws_hub.c:227` | `void wh_close(wh_hub *h, int id)` |
| `wh_close_all` | function | `src/ws_hub.c:233` | `void wh_close_all(wh_hub *h)` |
| `wh_conn` | struct | `src/ws_hub.c:24` | `` |
| `wh_count` | function | `src/ws_hub.c:313` | `size_t wh_count(const wh_hub *h)` |

Next: [SYMBOLS_p32.md](SYMBOLS_p32.md)
