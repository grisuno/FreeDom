# Symbols (page 15 of 42)
Previous: [SYMBOLS_p14.md](SYMBOLS_p14.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `utf8_seq_len` | function | `include/util.h:57` | `static inline size_t utf8_seq_len(unsigned char c)` |
| `write_full` | function | `include/util.h:15` | `static inline int write_full(int fd, const void *buf, size_t n)` |
| `FREEDOM_VIDEO_CONTROLS_H` | macro | `include/video_controls.h:2` | `#define FREEDOM_VIDEO_CONTROLS_H` |
| `VCL_AUDIO_H` | macro | `include/video_controls.h:22` | `#define VCL_AUDIO_H` |
| `VCL_AUDIO_MIN_H` | macro | `include/video_controls.h:23` | `#define VCL_AUDIO_MIN_H` |
| `VCL_AUDIO_W` | macro | `include/video_controls.h:21` | `#define VCL_AUDIO_W` |
| `VCL_BAR_H` | macro | `include/video_controls.h:18` | `#define VCL_BAR_H` |
| `VCL_MAX_SEGMENT_S` | macro | `include/video_controls.h:29` | `#define VCL_MAX_SEGMENT_S` |
| `VCL_MIN_H` | macro | `include/video_controls.h:20` | `#define VCL_MIN_H` |
| `VCL_MIN_W` | macro | `include/video_controls.h:19` | `#define VCL_MIN_W` |
| `VCL_PAD` | macro | `include/video_controls.h:24` | `#define VCL_PAD` |
| `VCL_SEEK_STEP_S` | macro | `include/video_controls.h:30` | `#define VCL_SEEK_STEP_S` |
| `VCL_TEXT_W` | macro | `include/video_controls.h:25` | `#define VCL_TEXT_W` |
| `VCL_TRACK_H` | macro | `include/video_controls.h:26` | `#define VCL_TRACK_H` |
| `VCL_TRACK_MIN` | macro | `include/video_controls.h:27` | `#define VCL_TRACK_MIN` |
| `VCL_VOLUME_W` | macro | `include/video_controls.h:28` | `#define VCL_VOLUME_W` |
| `bar` | type_alias | `include/video_controls.h:33` | `typedef struct vcl_geom { vcl_rect bar;` |
| `frac` | function | `include/video_controls.h:69` | `* *frac (may be NULL) receives the place for VCL_HIT_SEEK and VCL_HIT_VOLUME, else 0. */ vcl_hit_kind vcl_hit(const...` |
| `h` | type_alias | `include/video_controls.h:31` | `typedef struct vcl_rect { double x, y, w, h;` |
| `start` | function | `include/video_controls.h:80` | `* in *start (may be NULL). NULL/empty playlist => 0 and *start = 0. */ size_t vcl_segment_at(const hls_playlist *pl...` |
| `vcl_add_buttons` | function | `include/video_controls.h:66` | `void vcl_add_buttons(vcl_geom *g, int sound, int full);` |
| `vcl_clamp_frac` | function | `include/video_controls.h:90` | `double vcl_clamp_frac(double f);` |
| `vcl_format_time` | function | `include/video_controls.h:94` | `size_t vcl_format_time(double seconds, char *buf, size_t cap);` |
| `vcl_geom` | struct | `include/video_controls.h:34` | `` |
| `vcl_hit_kind` | enum | `include/video_controls.h:46` | `` |
| `vcl_layout` | function | `include/video_controls.h:58` | `int vcl_layout(double x, double y, double w, double h, vcl_geom *g);` |
| `vcl_layout_audio` | function | `include/video_controls.h:62` | `int vcl_layout_audio(double x, double y, double w, double h, vcl_geom *g);` |
| `vcl_position` | function | `include/video_controls.h:87` | `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total);` |
| `vcl_rect` | struct | `include/video_controls.h:32` | `` |
| `vcl_seg_duration` | function | `include/video_controls.h:74` | `double vcl_seg_duration(double d);` |
| `vcl_segment_start` | function | `include/video_controls.h:84` | `double vcl_segment_start(const hls_playlist *pl, size_t idx);` |
| `vcl_total` | function | `include/video_controls.h:77` | `double vcl_total(const hls_playlist *pl);` |
| `FREEDOM_VIDEO_PICK_H` | macro | `include/video_pick.h:2` | `#define FREEDOM_VIDEO_PICK_H` |
| `page` | function | `include/video_pick.h:21` | `* click belongs to the page (spec/mse.md). */ int vpk_own_player(const pv_view *v);` |
| `vpk_first_video` | function | `include/video_pick.h:18` | `const char *vpk_first_video(const pv_view *v);` |
| `vpk_for_frame` | function | `include/video_pick.h:27` | `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video);` |
| `vpk_playable` | function | `include/video_pick.h:15` | `int vpk_playable(const char *src);` |
| `FREEDOM_VIDEO_SCAN_H` | macro | `include/video_scan.h:2` | `#define FREEDOM_VIDEO_SCAN_H` |
| `VSC_URL_MAX` | macro | `include/video_scan.h:10` | `#define VSC_URL_MAX` |
| `vsc_document` | function | `include/video_scan.h:15` | `int vsc_document(const char *body, size_t blen, char *out, size_t outsz);` |
| `FREEDOM_VIEW_CHECK_H` | macro | `include/view_check.h:2` | `#define FREEDOM_VIEW_CHECK_H` |
| `vck_links` | function | `include/view_check.h:18` | `int vck_links(pv_view *v);` |
| `FREEDOM_WA_DSP_H` | macro | `include/wa_dsp.h:2` | `#define FREEDOM_WA_DSP_H` |
| `WAD_PI` | macro | `include/wa_dsp.h:15` | `#define WAD_PI` |
| `wad_atan2` | function | `include/wa_dsp.h:19` | `double wad_atan2(double y, double x);` |
| `wad_biquad` | function | `include/wa_dsp.h:30` | `void wad_biquad(int type, double f, double q, double gain_db, double c[5]);` |
| `wad_cos` | function | `include/wa_dsp.h:18` | `double wad_cos(double x);` |
| `wad_exp` | function | `include/wa_dsp.h:23` | `double wad_exp(double x);` |
| `wad_exp2` | function | `include/wa_dsp.h:20` | `double wad_exp2(double x);` |
| `wad_fft` | function | `include/wa_dsp.h:27` | `void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse);` |
| `wad_log2` | function | `include/wa_dsp.h:21` | `double wad_log2(double x);` |
| `wad_pow` | function | `include/wa_dsp.h:22` | `double wad_pow(double a, double b);` |
| `wad_resample` | function | `include/wa_dsp.h:34` | `int wad_resample(const float *in, size_t n, double from, float *out, size_t m, double to);` |
| `wad_resampled` | function | `include/wa_dsp.h:33` | `size_t wad_resampled(size_t n, double from, double to);` |
| `wad_sin` | function | `include/wa_dsp.h:17` | `double wad_sin(double x);` |
| `wad_twiddle` | function | `include/wa_dsp.h:26` | `void wad_twiddle(float *tw, size_t n);` |
| `FREEDOM_WAMR_GLUE_H` | macro | `include/wamr_glue.h:2` | `#define FREEDOM_WAMR_GLUE_H` |
| `wasm_engine_t` | struct | `include/wamr_glue.h:18` | `` |
| `wasm_instance_t` | struct | `include/wamr_glue.h:17` | `` |
| `wg_engine_new` | function | `include/wamr_glue.h:24` | `struct wasm_engine_t *wg_engine_new(size_t budget);` |
| `wg_heap_used` | function | `include/wamr_glue.h:27` | `size_t wg_heap_used(void);` |
| `wg_memory` | function | `include/wamr_glue.h:34` | `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size);` |
| `wg_memory_grow` | function | `include/wamr_glue.h:38` | `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta);` |
| `wg_prime_stack` | function | `include/wamr_glue.h:42` | `void wg_prime_stack(void);` |
| `wg_quiet` | function | `include/wamr_glue.h:45` | `void wg_quiet(void);` |
| `wg_set_budget` | function | `include/wamr_glue.h:30` | `int wg_set_budget(struct wasm_instance_t *inst, int instructions);` |
| `FREEDOM_WEB_AUDIO_H` | macro | `include/web_audio.h:2` | `#define FREEDOM_WEB_AUDIO_H` |
| `WAU_MAX_CH` | macro | `include/web_audio.h:19` | `#define WAU_MAX_CH` |
| `WAU_MAX_CONNS` | macro | `include/web_audio.h:21` | `#define WAU_MAX_CONNS` |
| `WAU_MAX_DELAY_S` | macro | `include/web_audio.h:23` | `#define WAU_MAX_DELAY_S` |
| `WAU_MAX_EVENTS` | macro | `include/web_audio.h:20` | `#define WAU_MAX_EVENTS` |
| `WAU_MAX_NODES` | macro | `include/web_audio.h:18` | `#define WAU_MAX_NODES` |
| `WAU_MAX_PARAMS` | macro | `include/web_audio.h:37` | `#define WAU_MAX_PARAMS` |
| `WAU_MAX_RATE` | macro | `include/web_audio.h:25` | `#define WAU_MAX_RATE` |
| `WAU_MAX_SAMPLES` | macro | `include/web_audio.h:22` | `#define WAU_MAX_SAMPLES` |
| `WAU_MIN_RATE` | macro | `include/web_audio.h:24` | `#define WAU_MIN_RATE` |
| `WAU_QUANTUM` | macro | `include/web_audio.h:17` | `#define WAU_QUANTUM` |
| `wau_analyse` | function | `include/web_audio.h:96` | `int wau_analyse(wau_ctx *c, int id, int what, float *out, size_t n);` |
| `wau_connect` | function | `include/web_audio.h:65` | `int wau_connect(wau_ctx *c, int src, int out, int dst, int in);` |
| `wau_connect_param` | function | `include/web_audio.h:66` | `int wau_connect_param(wau_ctx *c, int src, int out, int dst, int param);` |
| `wau_ctx` | type_alias | `include/web_audio.h:54` | `typedef struct wau_ctx wau_ctx;` |
| `wau_data` | function | `include/web_audio.h:82` | `int wau_data(wau_ctx *c, int id, const float *const *plane, int ch, size_t n, double rate);` |
| `wau_disconnect` | function | `include/web_audio.h:69` | `int wau_disconnect(wau_ctx *c, int src, int out, int dst, int in, int param);` |
| `wau_ended` | function | `include/web_audio.h:93` | `int wau_ended(wau_ctx *c);` |
| `wau_event` | enum | `include/web_audio.h:53` | `` |
| `wau_free` | function | `include/web_audio.h:59` | `void wau_free(wau_ctx *c);` |
| `wau_iir` | function | `include/web_audio.h:85` | `int wau_iir(wau_ctx *c, int id, const double *ff, int nff, const double *fb, int nfb);` |
| `wau_key` | enum | `include/web_audio.h:39` | `` |
| `wau_kind` | enum | `include/web_audio.h:27` | `` |
| `wau_new` | function | `include/web_audio.h:58` | `wau_ctx *wau_new(double rate, int ch);` |
| `wau_node` | function | `include/web_audio.h:64` | `int wau_node(wau_ctx *c, wau_kind k, int n, double x);` |
| `wau_param_cancel` | function | `include/web_audio.h:77` | `int wau_param_cancel(wau_ctx *c, int id, int p, double t, int hold);` |
| `wau_param_event` | function | `include/web_audio.h:76` | `int wau_param_event(wau_ctx *c, int id, int p, wau_event e, double v, double t, double x, const float *curve, size_t n);` |
| `wau_param_get` | function | `include/web_audio.h:74` | `double wau_param_get(const wau_ctx *c, int id, int p);` |
| `wau_param_krate` | function | `include/web_audio.h:75` | `int wau_param_krate(wau_ctx *c, int id, int p, int on);` |
| `wau_param_set` | function | `include/web_audio.h:73` | `int wau_param_set(wau_ctx *c, int id, int p, double v);` |
| `wau_reduction` | function | `include/web_audio.h:97` | `double wau_reduction(const wau_ctx *c, int id);` |
| `wau_render` | function | `include/web_audio.h:91` | `int wau_render(wau_ctx *c, float *const *out, size_t quanta);` |
| `wau_response` | function | `include/web_audio.h:98` | `int wau_response(const wau_ctx *c, int id, const float *hz, float *mag, float *phase, size_t n);` |
| `wau_script_due` | function | `include/web_audio.h:100` | `int wau_script_due(const wau_ctx *c, int id);` |
| `wau_script_swap` | function | `include/web_audio.h:101` | `int wau_script_swap(wau_ctx *c, int id, float *in, const float *out);` |
| `wau_set` | function | `include/web_audio.h:70` | `int wau_set(wau_ctx *c, int id, wau_key k, double v);` |
| `wau_share` | function | `include/web_audio.h:83` | `int wau_share(wau_ctx *c, int dst, int src);` |
| `wau_start` | function | `include/web_audio.h:87` | `int wau_start(wau_ctx *c, int id, double when, double offset, double duration);` |
| `wau_stop` | function | `include/web_audio.h:88` | `int wau_stop(wau_ctx *c, int id, double when);` |
| `wau_time` | function | `include/web_audio.h:60` | `double wau_time(const wau_ctx *c);` |
| `FREEDOM_WEB_REQUEST_H` | macro | `include/web_request.h:2` | `#define FREEDOM_WEB_REQUEST_H` |
| `WR_MAX_EXTS` | macro | `include/web_request.h:17` | `#define WR_MAX_EXTS` |
| `WR_MAX_FILTERS` | macro | `include/web_request.h:22` | `#define WR_MAX_FILTERS` |
| `WR_MAX_HEADERS` | macro | `include/web_request.h:20` | `#define WR_MAX_HEADERS` |
| `WR_MAX_LISTENERS` | macro | `include/web_request.h:18` | `#define WR_MAX_LISTENERS` |
| `WR_MAX_REDIRECTS` | macro | `include/web_request.h:23` | `#define WR_MAX_REDIRECTS` |
| `WR_MAX_URL` | macro | `include/web_request.h:21` | `#define WR_MAX_URL` |
| `WR_MAX_URLS` | macro | `include/web_request.h:19` | `#define WR_MAX_URLS` |
| `from` | function | `include/web_request.h:84` | `* permissions cover where it came from (r->url) and who asked. Forgets the request either way. */ int...` |
| `url` | function | `include/web_request.h:74` | `* goes to url (cap bytes);` |
| `wr_answer_headers` | function | `include/web_request.h:81` | `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block, size_t cap);` |
| `wr_answer_id` | function | `include/web_request.h:71` | `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen);` |
| `wr_ext_gone` | function | `include/web_request.h:63` | `void wr_ext_gone(wr_state *s, uint16_t ext);` |
| `wr_filter_piece` | function | `include/web_request.h:88` | `int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, size_t *blen);` |
| `wr_free` | function | `include/web_request.h:49` | `void wr_free(wr_state *s);` |
| `wr_may_block` | function | `include/web_request.h:56` | `int wr_may_block(const wr_state *s, uint16_t ext);` |
| `wr_message` | function | `include/web_request.h:60` | `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len);` |
| `wr_new` | function | `include/web_request.h:48` | `wr_state *wr_new(void);` |
| `wr_question` | function | `include/web_request.h:67` | `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask, int *blocking...` |
| `wr_request` | struct | `include/web_request.h:32` | `` |
| `wr_set_ext` | function | `include/web_request.h:53` | `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len);` |
| `wr_state` | type_alias | `include/web_request.h:29` | `typedef struct wr_state wr_state;` |
| `wr_type_name` | function | `include/web_request.h:91` | `const char *wr_type_name(int dest);` |
| `FREEDOM_WEB_STORAGE_H` | macro | `include/web_storage.h:2` | `#define FREEDOM_WEB_STORAGE_H` |
| `WST_MAX_KEYS` | macro | `include/web_storage.h:19` | `#define WST_MAX_KEYS` |
| `WST_MAX_ORIGINS` | macro | `include/web_storage.h:18` | `#define WST_MAX_ORIGINS` |
| `WST_ORIGIN_MAX` | macro | `include/web_storage.h:21` | `#define WST_ORIGIN_MAX` |
| `WST_QUOTA` | macro | `include/web_storage.h:20` | `#define WST_QUOTA` |
| `full` | function | `include/web_storage.h:49` | `* validating it in full (wst_decode_check). Returns 0, or -1 when invalid (fn is then * never called). The one...` |
| `wst_area` | enum | `include/web_storage.h:24` | `` |
| `wst_copy_scope` | function | `include/web_storage.h:71` | `void wst_copy_scope(wst_db *db, uint32_t from, uint32_t to);` |
| `wst_db` | type_alias | `include/web_storage.h:25` | `typedef struct wst_db wst_db;` |
| `wst_decode_check` | function | `include/web_storage.h:41` | `int wst_decode_check(const char *blob, size_t len);` |
| `wst_drop_scope` | function | `include/web_storage.h:67` | `void wst_drop_scope(wst_db *db, uint32_t scope);` |
| `wst_encode` | function | `include/web_storage.h:37` | `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);` |
| `wst_free` | function | `include/web_storage.h:32` | `void wst_free(wst_db *db);` |
| `wst_new` | function | `include/web_storage.h:29` | `wst_db *wst_new(void);` |
| `wst_origin_bytes` | function | `include/web_storage.h:74` | `size_t wst_origin_bytes(const wst_db *db, const char *origin);` |
| `wst_replace` | function | `include/web_storage.h:46` | `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);` |
| `wst_scoped` | function | `include/web_storage.h:64` | `int wst_scoped(uint32_t scope, const char *origin, char *out, size_t cap);` |
| `CWS_ID_LEN` | macro | `include/web_store.h:17` | `#define CWS_ID_LEN` |
| `CWS_MAX_PROOFS` | macro | `include/web_store.h:19` | `#define CWS_MAX_PROOFS` |
| `CWS_URL_MAX` | macro | `include/web_store.h:18` | `#define CWS_URL_MAX` |
| `FREEDOM_WEB_STORE_H` | macro | `include/web_store.h:2` | `#define FREEDOM_WEB_STORE_H` |
| `cws_crx_id` | function | `include/web_store.h:34` | `int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1]);` |
| `cws_crx_url` | function | `include/web_store.h:31` | `int cws_crx_url(const char *id, char *out, size_t cap);` |
| `cws_item_id` | function | `include/web_store.h:28` | `int cws_item_id(const char *url, char out[CWS_ID_LEN + 1]);` |
| `cws_status` | enum | `include/web_store.h:21` | `` |
| `FREEDOM_WEBCAPS_H` | macro | `include/webcaps.h:2` | `#define FREEDOM_WEBCAPS_H` |
| `WC_TICKS_UNLIMITED` | macro | `include/webcaps.h:92` | `#define WC_TICKS_UNLIMITED` |
| `WC_TICKS_UNTRUSTED` | macro | `include/webcaps.h:91` | `#define WC_TICKS_UNTRUSTED` |
| `js` | type_alias | `include/webcaps.h:38` | `typedef struct wc_caps { /* leak-free (global): granted by user toggle or allow.conf presentation-trust. */ bool js;` |
| `js_mode` | type_alias | `include/webcaps.h:58` | `typedef struct wc_input { jsp_mode js_mode;` |
| `wc_caps` | struct | `include/webcaps.h:38` | `` |
| `wc_input` | struct | `include/webcaps.h:58` | `` |
| `wc_tick_quota` | function | `include/webcaps.h:93` | `int wc_tick_quota(const wc_caps *c);` |
| `FREEDOM_WEBCRYPTO_H` | macro | `include/webcrypto.h:4` | `#define FREEDOM_WEBCRYPTO_H` |
| `WCR_MAX_DER` | macro | `include/webcrypto.h:16` | `#define WCR_MAX_DER` |
| `WCR_MAX_DIGEST` | macro | `include/webcrypto.h:17` | `#define WCR_MAX_DIGEST` |
| `WCR_MAX_POINT` | macro | `include/webcrypto.h:15` | `#define WCR_MAX_POINT` |
| `WCR_MAX_SCALAR` | macro | `include/webcrypto.h:14` | `#define WCR_MAX_SCALAR` |
| `wcr_aes_cbc` | function | `include/webcrypto.h:46` | `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, size_t n, uint8_t...` |
| `wcr_aes_ctr` | function | `include/webcrypto.h:49` | `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits, const uint8_t *in...` |
| `wcr_aes_gcm` | function | `include/webcrypto.h:42` | `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen, const uint8_t *aad...` |
| `wcr_ec_check` | function | `include/webcrypto.h:27` | `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen);` |
| `wcr_ec_generate` | function | `include/webcrypto.h:25` | `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q);` |
| `wcr_ec_pair_check` | function | `include/webcrypto.h:29` | `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q);` |
| `wcr_ecdh` | function | `include/webcrypto.h:31` | `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z);` |
| `wcr_ecdsa_sign` | function | `include/webcrypto.h:33` | `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q, const uint8_t *msg, size_t n...` |
| `wcr_ecdsa_verify` | function | `include/webcrypto.h:36` | `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n, const uint8_t *sig...` |
| `wcr_hash_len` | function | `include/webcrypto.h:21` | `size_t wcr_hash_len(wcr_hash h);` |
| `wcr_hkdf` | function | `include/webcrypto.h:51` | `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn, const uint8_t *info, size_t...` |
| `wcr_hmac` | function | `include/webcrypto.h:39` | `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *out);` |
| `wcr_pbkdf2` | function | `include/webcrypto.h:53` | `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn, unsigned iterations...` |
| `wcr_pkcs8_decode` | function | `include/webcrypto.h:59` | `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q);` |
| `wcr_pkcs8_encode` | function | `include/webcrypto.h:58` | `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);` |
| `wcr_point_len` | function | `include/webcrypto.h:20` | `size_t wcr_point_len(wcr_curve c);` |
| `wcr_prime` | function | `include/webcrypto.h:61` | `void wcr_prime(void);` |
| `wcr_random` | function | `include/webcrypto.h:23` | `int wcr_random(uint8_t *out, size_t n);` |
| `wcr_scalar_len` | function | `include/webcrypto.h:19` | `size_t wcr_scalar_len(wcr_curve c);` |
| `wcr_spki_decode` | function | `include/webcrypto.h:57` | `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q);` |
| `wcr_spki_encode` | function | `include/webcrypto.h:56` | `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);` |
| `FREEDOM_WEBCRYPTO_RSA_H` | macro | `include/webcrypto_rsa.h:5` | `#define FREEDOM_WEBCRYPTO_RSA_H` |
| `WRS_MAX_BITS` | macro | `include/webcrypto_rsa.h:15` | `#define WRS_MAX_BITS` |
| `WRS_MAX_DER` | macro | `include/webcrypto_rsa.h:17` | `#define WRS_MAX_DER` |
| `WRS_MAX_MOD` | macro | `include/webcrypto_rsa.h:16` | `#define WRS_MAX_MOD` |
| `WRS_MIN_BITS` | macro | `include/webcrypto_rsa.h:14` | `#define WRS_MIN_BITS` |
| `WRS_PARTS` | macro | `include/webcrypto_rsa.h:18` | `#define WRS_PARTS` |
| `n` | type_alias | `include/webcrypto_rsa.h:27` | `typedef struct wrs_part { size_t n;` |
| `priv` | type_alias | `include/webcrypto_rsa.h:21` | `typedef struct wrs_key { int priv;` |
| `wrs_decrypt` | function | `include/webcrypto_rsa.h:40` | `int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n...` |
| `wrs_encrypt` | function | `include/webcrypto_rsa.h:38` | `int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n...` |
| `wrs_from_parts` | function | `include/webcrypto_rsa.h:36` | `int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out);` |
| `wrs_generate` | function | `include/webcrypto_rsa.h:31` | `int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub);` |
| `wrs_import` | function | `include/webcrypto_rsa.h:33` | `int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out);` |
| `wrs_key` | struct | `include/webcrypto_rsa.h:22` | `` |
| `wrs_part` | struct | `include/webcrypto_rsa.h:28` | `` |
| `wrs_parts` | function | `include/webcrypto_rsa.h:35` | `int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count);` |
| `wrs_prime` | function | `include/webcrypto_rsa.h:49` | `void wrs_prime(void);` |
| `wrs_sign` | function | `include/webcrypto_rsa.h:43` | `int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n, uint8_t *sig...` |
| `wrs_verify` | function | `include/webcrypto_rsa.h:46` | `int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n, const uint8_t...` |
| `FREEDOM_WEBEXT_H` | macro | `include/webext.h:2` | `#define FREEDOM_WEBEXT_H` |
| `WX_LOCALE_MAX` | macro | `include/webext.h:31` | `#define WX_LOCALE_MAX` |
| `WX_MAX_BUNDLE` | macro | `include/webext.h:26` | `#define WX_MAX_BUNDLE` |
| `WX_MAX_DECLARED_RULESETS` | macro | `include/webext.h:24` | `#define WX_MAX_DECLARED_RULESETS` |
| `WX_MAX_EXTS` | macro | `include/webext.h:28` | `#define WX_MAX_EXTS` |
| `WX_MAX_FILES` | macro | `include/webext.h:21` | `#define WX_MAX_FILES` |
| `WX_MAX_FILE_BYTES` | macro | `include/webext.h:25` | `#define WX_MAX_FILE_BYTES` |
| `WX_MAX_ITEMS` | macro | `include/webext.h:27` | `#define WX_MAX_ITEMS` |
| `WX_MAX_MANIFEST` | macro | `include/webext.h:18` | `#define WX_MAX_MANIFEST` |
| `WX_MAX_PATTERNS` | macro | `include/webext.h:20` | `#define WX_MAX_PATTERNS` |
| `WX_MAX_REGISTERED` | macro | `include/webext.h:22` | `#define WX_MAX_REGISTERED` |
| `WX_MAX_RULESETS` | macro | `include/webext.h:23` | `#define WX_MAX_RULESETS` |
| `WX_MAX_SCRIPTS` | macro | `include/webext.h:19` | `#define WX_MAX_SCRIPTS` |
| `WX_MAX_TEXT_FIELD` | macro | `include/webext.h:29` | `#define WX_MAX_TEXT_FIELD` |
| `WX_URL_MAX` | macro | `include/webext.h:30` | `#define WX_URL_MAX` |
| `WX_USER_GLOBAL` | function | `include/webext.h:192` | `* the user world whose global is offered there as WX_USER_GLOBAL (taken and deleted). metadata: * JSON. NULL on OOM....` |
| `WX_USER_GLOBAL` | macro | `include/webext.h:194` | `#define WX_USER_GLOBAL` |
| `chan` | function | `include/webext.h:198` | `* channel offered as chan (taken and deleted first). json: the object of the wire message "i" *...` |
| `exclude_globs` | type_alias | `include/webext.h:55` | `typedef struct wx_cscript { wx_list matches, exclude_matches, include_globs, exclude_globs;` |
| `inconsistency` | function | `include/webext.h:176` | `* inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a * META item with the same...` |
| `kind` | type_alias | `include/webext.h:159` | `typedef struct wx_item { wx_item_kind kind;` |
| `manifest_version` | type_alias | `include/webext.h:64` | `typedef struct wx_manifest { int manifest_version;` |
| `page` | function | `include/webext.h:183` | `* under that global of the page (js_ext.h: an identifier, taken and deleted);` |
| `wx_buf` | struct | `include/webext.h:136` | `` |
| `wx_buf_add` | function | `include/webext.h:147` | `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len);` |
| `wx_buf_free` | function | `include/webext.h:158` | `void wx_buf_free(wx_buf *b);` |
| `wx_buf_init` | function | `include/webext.h:143` | `void wx_buf_init(wx_buf *b);` |
| `wx_buf_mark` | function | `include/webext.h:151` | `size_t wx_buf_mark(const wx_buf *b, uint32_t *count);` |
| `wx_buf_rollback` | function | `include/webext.h:152` | `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);` |
| `wx_buf_take` | function | `include/webext.h:156` | `uint8_t *wx_buf_take(wx_buf *b, size_t *len);` |
| `wx_bundle_ext_mask` | function | `include/webext.h:173` | `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);` |
| `wx_cscript` | struct | `include/webext.h:55` | `` |
| `wx_cscript_applies` | function | `include/webext.h:127` | `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);` |
| `wx_empty_bundle` | function | `include/webext.h:170` | `uint8_t *wx_empty_bundle(size_t *len);` |
| `wx_ext_canonical` | function | `include/webext.h:109` | `int wx_ext_canonical(const char *url, char *out, size_t cap);` |
| `wx_ext_url` | function | `include/webext.h:104` | `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);` |
| `wx_glob` | function | `include/webext.h:123` | `int wx_glob(const char *glob, const char *url);` |
| `wx_i18n_expand` | function | `include/webext.h:132` | `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);` |
| `wx_item` | struct | `include/webext.h:160` | `` |
| `wx_js_program_ch` | function | `include/webext.h:206` | `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);` |
| `wx_js_user_world` | function | `include/webext.h:189` | `char *wx_js_user_world(size_t *len);` |
| `wx_js_world` | function | `include/webext.h:185` | `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len);` |
| `wx_list` | struct | `include/webext.h:49` | `` |
| `wx_locale_ok` | function | `include/webext.h:112` | `int wx_locale_ok(const char *s);` |
| `wx_manifest` | struct | `include/webext.h:65` | `` |
| `wx_manifest_free` | function | `include/webext.h:99` | `void wx_manifest_free(wx_manifest *m);` |
| `wx_match_pattern` | function | `include/webext.h:120` | `int wx_match_pattern(const char *pattern, const char *url);` |
| `wx_path_ok` | function | `include/webext.h:116` | `int wx_path_ok(const char *rel);` |
| `FREEDOM_WEBEXT_STORE_H` | macro | `include/webext_store.h:2` | `#define FREEDOM_WEBEXT_STORE_H` |
| `WXS_DISABLED_EXT` | macro | `include/webext_store.h:30` | `#define WXS_DISABLED_EXT` |
| `make` | function | `include/webext_store.h:49` | `* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user)...` |
| `none` | function | `include/webext_store.h:135` | `* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t...` |
| `reach` | function | `include/webext_store.h:128` | `* its own pages reach (spec/ext_background.md "Red"). */ int wxs_host_allowed(const wxs_store *s, size_t ext, const...` |
| `wxs_apply_api` | function | `include/webext_store.h:86` | `int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);` |
| `wxs_bg_doc` | function | `include/webext_store.h:124` | `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_bg_path` | function | `include/webext_store.h:118` | `const char *wxs_bg_path(const wxs_store *s, size_t ext);` |
| `wxs_bundle_for` | function | `include/webext_store.h:42` | `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);` |
| `wxs_count` | function | `include/webext_store.h:36` | `size_t wxs_count(const wxs_store *s);` |
| `wxs_ext_applies` | function | `include/webext_store.h:106` | `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);` |
| `wxs_ext_id` | function | `include/webext_store.h:132` | `const char *wxs_ext_id(const wxs_store *s, size_t ext);` |
| `wxs_ext_index` | function | `include/webext_store.h:139` | `size_t wxs_ext_index(const wxs_store *s, const char *id);` |
| `wxs_free` | function | `include/webext_store.h:92` | `void wxs_free(wxs_store *s);` |
| `wxs_has_action` | function | `include/webext_store.h:142` | `int wxs_has_action(const wxs_store *s, size_t ext);` |
| `wxs_hdr_ask` | struct | `include/webext_store.h:59` | `` |
| `wxs_id` | function | `include/webext_store.h:37` | `const char *wxs_id(const wxs_store *s, size_t i);` |
| `wxs_is_disabled` | function | `include/webext_store.h:31` | `int wxs_is_disabled(const char *name);` |
| `wxs_load_dirs` | function | `include/webext_store.h:34` | `wxs_store *wxs_load_dirs(const hcf_dirs *dirs);` |
| `wxs_load_root` | function | `include/webext_store.h:26` | `wxs_store *wxs_load_root(const char *root);` |
| `wxs_manifest_json` | function | `include/webext_store.h:109` | `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_meta` | function | `include/webext_store.h:112` | `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_mime_of` | function | `include/webext_store.h:72` | `const char *wxs_mime_of(const char *path);` |
| `wxs_name` | function | `include/webext_store.h:38` | `const char *wxs_name(const wxs_store *s, size_t i);` |
| `wxs_net_rule_count` | function | `include/webext_store.h:89` | `size_t wxs_net_rule_count(const wxs_store *s);` |
| `wxs_options` | function | `include/webext_store.h:144` | `const char *wxs_options(const wxs_store *s, size_t ext);` |
| `wxs_page_bundle` | function | `include/webext_store.h:148` | `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len);` |
| `wxs_page_read` | function | `include/webext_store.h:153` | `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);` |
| `wxs_popup` | function | `include/webext_store.h:143` | `const char *wxs_popup(const wxs_store *s, size_t ext);` |
| `wxs_read` | function | `include/webext_store.h:114` | `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);` |
| `wxs_redirect_body` | function | `include/webext_store.h:69` | `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);` |
| `wxs_request_headers` | function | `include/webext_store.h:62` | `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);` |
| `wxs_response_headers` | function | `include/webext_store.h:65` | `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char *lines);` |
| `wxs_set_dynamic` | function | `include/webext_store.h:102` | `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);` |
| `wxs_set_net` | function | `include/webext_store.h:79` | `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len);` |
| `wxs_store` | type_alias | `include/webext_store.h:20` | `typedef struct wxs_store wxs_store;` |
| `wxs_styles` | function | `include/webext_store.h:46` | `int wxs_styles(const wxs_store *s, const char *url, int is_frame);` |
| `xa_result` | struct | `include/webext_store.h:83` | `` |
| `xa_state` | struct | `include/webext_store.h:82` | `` |
| `FREEDOM_WEBFONT_H` | macro | `include/webfont.h:2` | `#define FREEDOM_WEBFONT_H` |
| `WF_DATA_URL_MAX` | macro | `include/webfont.h:29` | `#define WF_DATA_URL_MAX` |
| `WF_FAMILY_MAX` | macro | `include/webfont.h:20` | `#define WF_FAMILY_MAX` |
| `WF_FORMAT_MAX` | macro | `include/webfont.h:22` | `#define WF_FORMAT_MAX` |
| `WF_MAX_FACE_BYTES` | macro | `include/webfont.h:24` | `#define WF_MAX_FACE_BYTES` |
| `WF_MAX_REFS` | macro | `include/webfont.h:23` | `#define WF_MAX_REFS` |
| `WF_MAX_TOTAL_BYTES` | macro | `include/webfont.h:25` | `#define WF_MAX_TOTAL_BYTES` |
| `WF_NEW_MAX_BYTES` | macro | `include/webfont.h:76` | `#define WF_NEW_MAX_BYTES` |
| `WF_SEEN_MAX` | macro | `include/webfont.h:75` | `#define WF_SEEN_MAX` |
| `WF_URL_MAX` | macro | `include/webfont.h:21` | `#define WF_URL_MAX` |
| `boundaries` | function | `include/webfont.h:85` | `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);` |
| `family` | type_alias | `include/webfont.h:30` | `typedef struct wf_ref { char family[WF_FAMILY_MAX];` |
| `hash` | type_alias | `include/webfont.h:77` | `typedef struct wf_seen { unsigned long long hash[WF_SEEN_MAX];` |
| `here` | function | `include/webfont.h:41` | `* set with the decoded bytes owned here (freed by wf_list_free);` |
| `out` | function | `include/webfont.h:72` | `* owned by the caller in *out (NULL for none);` |
| `wf_declares_face` | function | `include/webfont.h:59` | `int wf_declares_face(const char *css, size_t len);` |
| `wf_list` | struct | `include/webfont.h:49` | `` |
| `wf_list_free` | function | `include/webfont.h:60` | `void wf_list_free(wf_list *l);` |
| `wf_name_hash` | function | `include/webfont.h:97` | `static inline unsigned wf_name_hash(const char *s, size_t n)` |
| `wf_new_faces` | function | `include/webfont.h:81` | `size_t wf_new_faces(const char *css, size_t len, wf_seen *seen, char **out);` |
| `wf_only_faces` | function | `include/webfont.h:69` | `char *wf_only_faces(const char *css, size_t len, size_t *out_len);` |
| `wf_ref` | struct | `include/webfont.h:31` | `` |
| `wf_scan` | function | `include/webfont.h:55` | `int wf_scan(const char *css, size_t len, wf_list *out);` |
| `wf_seen` | struct | `include/webfont.h:77` | `` |
| `wf_supported_format` | function | `include/webfont.h:88` | `int wf_supported_format(const char *fmt);` |
| `wf_weight_face` | function | `include/webfont.h:111` | `static inline unsigned wf_weight_face(unsigned h, int weight)` |
| `wf_weights_used` | function | `include/webfont.h:64` | `unsigned wf_weights_used(const char *css, size_t len);` |
| `FREEDOM_WEBFONT_LOAD_H` | macro | `include/webfont_load.h:2` | `#define FREEDOM_WEBFONT_LOAD_H` |
| `WF_LOAD_MAX_FETCHES` | macro | `include/webfont_load.h:55` | `#define WF_LOAD_MAX_FETCHES` |
| `WF_LOAD_MAX_KEYS` | macro | `include/webfont_load.h:54` | `#define WF_LOAD_MAX_KEYS` |
| `WF_LOAD_TRIES_PER_KEY` | macro | `include/webfont_load.h:53` | `#define WF_LOAD_TRIES_PER_KEY` |
| `free` | function | `include/webfont_load.h:31` | `* free()), *out_status the HTTP status. Nonzero on refusal/error (fail-closed: * the face is skipped, never the...` |
| `wf_load_document` | function | `include/webfont_load.h:49` | `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t...` |
| `wf_prefetch_document` | function | `include/webfont_load.h:59` | `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t...` |
| `wf_sheet` | struct | `include/webfont_load.h:24` | `` |
| `FREEDOM_WIRE_IDENTITY_H` | macro | `include/wire_identity.h:2` | `#define FREEDOM_WIRE_IDENTITY_H` |
| `WID_DC_LEN` | macro | `include/wire_identity.h:42` | `#define WID_DC_LEN` |
| `WID_ECH_ENC` | macro | `include/wire_identity.h:36` | `#define WID_ECH_ENC` |
| `WID_ECH_LEN` | macro | `include/wire_identity.h:39` | `#define WID_ECH_LEN` |
| `WID_ECH_PAYLOAD` | macro | `include/wire_identity.h:37` | `#define WID_ECH_PAYLOAD` |
| `WID_ECH_RANDOM` | macro | `include/wire_identity.h:38` | `#define WID_ECH_RANDOM` |
| `WID_EXT_DELEGATED_CRED` | macro | `include/wire_identity.h:30` | `#define WID_EXT_DELEGATED_CRED` |
| `WID_EXT_ECH` | macro | `include/wire_identity.h:31` | `#define WID_EXT_ECH` |
| `WID_EXT_RECORD_SIZE_LIMIT` | macro | `include/wire_identity.h:29` | `#define WID_EXT_RECORD_SIZE_LIMIT` |
| `WID_GROUPS` | macro | `include/wire_identity.h:22` | `#define WID_GROUPS` |
| `WID_H2_CONN_WINDOW` | macro | `include/wire_identity.h:48` | `#define WID_H2_CONN_WINDOW` |
| `WID_H2_MAX_HDRS` | macro | `include/wire_identity.h:49` | `#define WID_H2_MAX_HDRS` |
| `WID_H2_SETTINGS` | macro | `include/wire_identity.h:47` | `#define WID_H2_SETTINGS` |
| `WID_RSL_MIN` | macro | `include/wire_identity.h:33` | `#define WID_RSL_MIN` |
| `WID_RSL_VALUE` | macro | `include/wire_identity.h:32` | `#define WID_RSL_VALUE` |
| `WID_SIGALGS` | macro | `include/wire_identity.h:23` | `#define WID_SIGALGS` |
| `WID_SIGALGS_PQ` | macro | `include/wire_identity.h:27` | `#define WID_SIGALGS_PQ` |
| `WID_TLS12_CIPHERS` | macro | `include/wire_identity.h:16` | `#define WID_TLS12_CIPHERS` |
| `WID_TLS13_CIPHERS` | macro | `include/wire_identity.h:15` | `#define WID_TLS13_CIPHERS` |
| `wid_dc_body` | variable | `include/wire_identity.h:43` | `extern const uint8_t wid_dc_body[WID_DC_LEN];` |
| `wid_ech_grease` | function | `include/wire_identity.h:85` | `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap);` |
| `wid_h2_hdr` | struct | `include/wire_identity.h:51` | `` |
| `wid_h2_order` | function | `include/wire_identity.h:77` | `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap);` |
| `wid_h2_rank` | function | `include/wire_identity.h:72` | `int wid_h2_rank(const uint8_t *name, size_t len);` |
| `wid_h2_setting` | struct | `include/wire_identity.h:46` | `` |
| `wid_h2_settings` | function | `include/wire_identity.h:69` | `size_t wid_h2_settings(wid_h2_setting *out, size_t cap);` |
| `wid_rsl_parse` | function | `include/wire_identity.h:81` | `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment);` |
| `FREEDOM_WIRE_TLS_H` | macro | `include/wire_tls.h:2` | `#define FREEDOM_WIRE_TLS_H` |
| `closed` | function | `include/wire_tls.h:19` | `* 0 when OpenSSL refused a part: the caller fails closed (no connection with a half profile). */ int wtl_apply(void...` |
| `wtl_opts` | struct | `include/wire_tls.h:10` | `` |
| `FREEDOM_WL_DISPLAY_H` | macro | `include/wl_display.h:6` | `#define FREEDOM_WL_DISPLAY_H` |
| `WD_NONE` | macro | `include/wl_display.h:11` | `#define WD_NONE` |
| `WD_OK` | macro | `include/wl_display.h:10` | `#define WD_OK` |
| `pure` | function | `include/wl_display.h:3` | `* wd_pick is pure (no I/O);` |
| `wd_pick` | function | `include/wl_display.h:16` | `int wd_pick(const char *const *names, size_t n, char *out, size_t cap);` |
| `wd_resolve_env` | function | `include/wl_display.h:20` | `int wd_resolve_env(void);` |
| `FREEDOM_WL_GUARD_H` | macro | `include/wl_guard.h:2` | `#define FREEDOM_WL_GUARD_H` |
| `wl_display` | struct | `include/wl_guard.h:8` | `` |
| `wl_guard` | type_alias | `include/wl_guard.h:21` | `typedef struct wl_guard wl_guard;` |
| `wlg_start` | function | `include/wl_guard.h:25` | `wl_guard *wlg_start(struct wl_display *display);` |
| `wlg_stop` | function | `include/wl_guard.h:28` | `void wlg_stop(wl_guard *g);` |
| `FREEDOM_WS_HUB_H` | macro | `include/ws_hub.h:2` | `#define FREEDOM_WS_HUB_H` |
| `WH_CLOSE_ABNORMAL` | macro | `include/ws_hub.h:27` | `#define WH_CLOSE_ABNORMAL` |
| `WH_MAX` | macro | `include/ws_hub.h:21` | `#define WH_MAX` |
| `generation` | function | `include/ws_hub.h:50` | `* previous generation (before wh_close_all) are closed and dropped silently. */ void wh_on_notify(wh_hub *h...` |
| `wh_close` | function | `include/ws_hub.h:58` | `void wh_close(wh_hub *h, int id);` |
| `wh_close_all` | function | `include/ws_hub.h:61` | `void wh_close_all(wh_hub *h);` |
| `wh_count` | function | `include/ws_hub.h:73` | `size_t wh_count(const wh_hub *h);` |
| `wh_free` | function | `include/ws_hub.h:38` | `void wh_free(wh_hub *h);` |
| `wh_hub` | type_alias | `include/ws_hub.h:30` | `typedef struct wh_hub wh_hub;` |
| `wh_new` | function | `include/ws_hub.h:34` | `wh_hub *wh_new(void);` |
| `wh_notify_fd` | function | `include/ws_hub.h:41` | `int wh_notify_fd(const wh_hub *h);` |
| `wh_on_readable` | function | `include/ws_hub.h:70` | `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx);` |
| `wh_open_async` | function | `include/ws_hub.h:46` | `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg);` |
| `wh_poll_fds` | function | `include/ws_hub.h:65` | `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap);` |
| `wh_send` | function | `include/ws_hub.h:54` | `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary);` |
| `FREEDOM_XFER_LOOP_H` | macro | `include/xfer_loop.h:2` | `#define FREEDOM_XFER_LOOP_H` |
| `xl_forget` | function | `include/xfer_loop.h:22` | `void xl_forget(void);` |
| `FREEDOM_ZIP_READ_H` | macro | `include/zip_read.h:2` | `#define FREEDOM_ZIP_READ_H` |
| `ZR_MAX_ARCHIVE` | macro | `include/zip_read.h:19` | `#define ZR_MAX_ARCHIVE` |
| `ZR_MAX_ENTRIES` | macro | `include/zip_read.h:20` | `#define ZR_MAX_ENTRIES` |
| `ZR_MAX_NAME` | macro | `include/zip_read.h:21` | `#define ZR_MAX_NAME` |
| `out` | function | `include/zip_read.h:43` | `* most cap and everything checks out (method, sizes, CRC-32, local header). NULL otherwise. */ uint8_t...` |
| `zr_archive` | type_alias | `include/zip_read.h:22` | `typedef struct zr_archive zr_archive;` |
| `zr_count` | function | `include/zip_read.h:34` | `size_t zr_count(const zr_archive *a);` |
| `zr_crx_payload` | function | `include/zip_read.h:32` | `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len);` |
| `zr_find` | function | `include/zip_read.h:40` | `long zr_find(const zr_archive *a, const char *name);` |
| `zr_free` | function | `include/zip_read.h:47` | `void zr_free(zr_archive *a);` |
| `zr_name` | function | `include/zip_read.h:37` | `const char *zr_name(const zr_archive *a, size_t i);` |
| `zr_open` | function | `include/zip_read.h:27` | `zr_archive *zr_open(const uint8_t *data, size_t len);` |
| `FREEDOM_ZOOM_H` | macro | `include/zoom.h:2` | `#define FREEDOM_ZOOM_H` |
| `ZM_DEFAULT_PCT` | macro | `include/zoom.h:23` | `#define ZM_DEFAULT_PCT` |
| `ZM_MAX_PCT` | macro | `include/zoom.h:22` | `#define ZM_MAX_PCT` |
| `ZM_MIN_PCT` | macro | `include/zoom.h:21` | `#define ZM_MIN_PCT` |
| `zm_apply` | function | `include/zoom.h:42` | `double zm_apply(double base_px, int pct);` |
| `zm_clamp` | function | `include/zoom.h:26` | `int zm_clamp(int pct);` |
| `zm_reset` | function | `include/zoom.h:35` | `int zm_reset(void);` |
| `zm_scale` | function | `include/zoom.h:38` | `double zm_scale(int pct);` |
| `zm_zoom_in` | function | `include/zoom.h:29` | `int zm_zoom_in(int pct);` |
| `zm_zoom_out` | function | `include/zoom.h:32` | `int zm_zoom_out(int pct);` |
| `ab_canonical` | function | `src/about_page.c:62` | `const char *ab_canonical(ab_page p)` |
| `ab_classify` | function | `src/about_page.c:38` | `ab_page ab_classify(const char *url, const char **query)` |
| `ab_name` | struct | `src/about_page.c:10` | `` |
| `ab_query_len` | function | `src/about_page.c:55` | `unsigned long ab_query_len(const char *query)` |
| `lower` | function | `src/about_page.c:27` | `static char lower(char c)` |
| `match_ci` | function | `src/about_page.c:31` | `static size_t match_ci(const char *s, const char *lit)` |
| `MAX_FIELDS` | macro | `src/addon_api.c:6` | `#define MAX_FIELDS` |
| `aap_origin_ok` | function | `src/addon_api.c:8` | `int aap_origin_ok(const char *url)` |
| `aap_parse` | function | `src/addon_api.c:34` | `int aap_parse(const char *data, size_t len, aap_req *out)` |
| `copy_field` | function | `src/addon_api.c:14` | `static int copy_field(char *out, size_t cap, const char *s, size_t n)` |
| `hash_field` | function | `src/addon_api.c:21` | `static int hash_field(char out[AAP_HASH_HEX + 1], const char *s, size_t n)` |
| `anc_collect` | function | `src/anchor.c:93` | `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, size_t cap,       ...` |
| `anc_percent_decode` | function | `src/anchor.c:15` | `size_t anc_percent_decode(const char *in, char *out, size_t cap)` |
| `anc_resolve` | function | `src/anchor.c:63` | `anc_kind anc_resolve(const dom_index *idx, const char *fragment, dom_node_id *out)` |
| `anc_scroll_for` | function | `src/anchor.c:142` | `double anc_scroll_for(double top, double max_scroll)` |
| `anc_target_box` | function | `src/anchor.c:110` | `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub,               ...` |
| `anc_target_top` | function | `src/anchor.c:134` | `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub,               ...` |
| `first_named_a` | function | `src/anchor.c:35` | `static dom_node_id first_named_a(const dom_index *idx, const char *name)` |
| `hex_val` | function | `src/anchor.c:8` | `static int hex_val(int c)` |
| `is_top` | function | `src/anchor.c:59` | `static int is_top(const char *s)` |
| `next_preorder` | function | `src/anchor.c:81` | `static dom_node_id next_preorder(const dom_index *idx, dom_node_id cur, dom_node_id root,        ...` |
| `potential_indicated` | function | `src/anchor.c:54` | `static dom_node_id potential_indicated(const dom_index *idx, const char *s)` |
| `fp_accept_language` | function | `src/anti_fp.c:27` | `const char *fp_accept_language(void)` |
| `fp_accept_language_header` | function | `src/anti_fp.c:31` | `const char *fp_accept_language_header(void)` |
| `fp_app_code_name` | function | `src/anti_fp.c:61` | `const char *fp_app_code_name(void)` |
| `fp_app_name` | function | `src/anti_fp.c:69` | `const char *fp_app_name(void)` |
| `fp_app_version` | function | `src/anti_fp.c:57` | `const char *fp_app_version(void)` |
| `fp_bucket_screen` | function | `src/anti_fp.c:99` | `void fp_bucket_screen(int w, int h, int *out_w, int *out_h)` |
| `fp_build_id` | function | `src/anti_fp.c:81` | `const char *fp_build_id(void)` |
| `fp_coarsen_time_ms` | function | `src/anti_fp.c:17` | `uint64_t fp_coarsen_time_ms(uint64_t raw_ms)` |
| `fp_cookie_enabled` | function | `src/anti_fp.c:93` | `int fp_cookie_enabled(void)` |
| `fp_device_memory_gb` | function | `src/anti_fp.c:51` | `int fp_device_memory_gb(void)` |
| `fp_hardware_concurrency` | function | `src/anti_fp.c:47` | `int fp_hardware_concurrency(void)` |
| `fp_max_touch_points` | function | `src/anti_fp.c:85` | `int fp_max_touch_points(void)` |
| `fp_on_line` | function | `src/anti_fp.c:89` | `int fp_on_line(void)` |
| `fp_origin_key` | function | `src/anti_fp.c:139` | `uint64_t fp_origin_key(uint64_t session_key, const char *registrable_domain)` |
| `fp_oscpu` | function | `src/anti_fp.c:77` | `const char *fp_oscpu(void)` |
| `fp_perturb` | function | `src/anti_fp.c:128` | `void fp_perturb(uint8_t *buf, size_t len, uint64_t session_key)` |
| `fp_platform` | function | `src/anti_fp.c:39` | `const char *fp_platform(void)` |
| `fp_product` | function | `src/anti_fp.c:65` | `const char *fp_product(void)` |
| `fp_product_sub` | function | `src/anti_fp.c:73` | `const char *fp_product_sub(void)` |
| `fp_timezone` | function | `src/anti_fp.c:35` | `const char *fp_timezone(void)` |
| `fp_user_agent` | function | `src/anti_fp.c:23` | `const char *fp_user_agent(void)` |
| `fp_vendor` | function | `src/anti_fp.c:43` | `const char *fp_vendor(void)` |
| `splitmix64` | function | `src/anti_fp.c:121` | `static uint64_t splitmix64(uint64_t *state)` |
| `AM_N` | macro | `src/app_menu.c:35` | `#define AM_N` |
| `am_compute` | function | `src/app_menu.c:58` | `void am_compute(double right, double top, double max_h, am_layout *out)` |
| `am_count` | function | `src/app_menu.c:38` | `int am_count(void)` |
| `am_hit` | function | `src/app_menu.c:113` | `int am_hit(const am_layout *l, double x, double y, am_part *part)` |
| `am_item_at` | function | `src/app_menu.c:40` | `const am_item *am_item_at(int row)` |
| `am_row_of` | function | `src/app_menu.c:44` | `int am_row_of(am_action a)` |
| `am_step` | function | `src/app_menu.c:134` | `int am_step(int row, int dir)` |
| `finite_or_zero` | function | `src/app_menu.c:50` | `static double finite_or_zero(double v)` |
| `inside` | function | `src/app_menu.c:109` | `static int inside(am_rect r, double x, double y)` |
| `natural_h` | function | `src/app_menu.c:52` | `static double natural_h(am_action a)` |
| `AUS_PLAYERS` | macro | `src/audio_sink.c:15` | `#define AUS_PLAYERS` |
| `AUS_RETRY_MS` | macro | `src/audio_sink.c:16` | `#define AUS_RETRY_MS` |
| `_GNU_SOURCE` | macro | `src/audio_sink.c:4` | `#define _GNU_SOURCE` |
| `aus_init` | function | `src/audio_sink.c:18` | `void aus_init(aus_sink *s, int pipe_bytes)` |
| `aus_play` | function | `src/audio_sink.c:82` | `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms)` |
| `aus_stop` | function | `src/audio_sink.c:25` | `void aus_stop(aus_sink *s)` |
| `exec_player` | function | `src/audio_sink.c:41` | `static void exec_player(int idx, int rate, int ch)` |
| `spawn` | function | `src/audio_sink.c:55` | `static void spawn(aus_sink *s, int rate, int ch, uint64_t now_ms)` |
| `bf_collapse` | function | `src/block_flow.c:30` | `double bf_collapse(double a, double b)` |
| `bf_collapse_n` | function | `src/block_flow.c:15` | `double bf_collapse_n(const double *m, size_t n)` |
| `bf_margins_adjoin` | function | `src/block_flow.c:35` | `int bf_margins_adjoin(double border_px, double padding_px)` |
| `finite_or_zero` | function | `src/block_flow.c:11` | `static double finite_or_zero(double v)` |
| `bbc_blur` | function | `src/blur_cache.c:96` | `int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma)` |
| `bbc_bytes` | function | `src/blur_cache.c:121` | `size_t bbc_bytes(const bbc_cache *c)` |
| `bbc_cache` | struct | `src/blur_cache.c:18` | `` |
| `bbc_entry` | struct | `src/blur_cache.c:10` | `` |
| `bbc_free` | function | `src/blur_cache.c:42` | `void bbc_free(bbc_cache *c)` |
| `bbc_hits` | function | `src/blur_cache.c:122` | `size_t bbc_hits(const bbc_cache *c)` |
| `bbc_new` | function | `src/blur_cache.c:24` | `bbc_cache *bbc_new(size_t byte_budget, size_t max_entries)` |
| `blur_argb` | function | `src/blur_cache.c:77` | `static int blur_argb(unsigned char *px, int w, int h, int stride, double sigma)` |
| `copy_rows` | function | `src/blur_cache.c:56` | `static void copy_rows(unsigned char *to, size_t to_stride, const unsigned char *from, size_t from...` |
| `drop` | function | `src/blur_cache.c:35` | `static void drop(bbc_cache *c, bbc_entry *e)` |
| `make_room` | function | `src/blur_cache.c:62` | `static bbc_entry *make_room(bbc_cache *c, size_t need)` |
| `same_pixels` | function | `src/blur_cache.c:49` | `static int same_pixels(const bbc_entry *e, const unsigned char *px, int stride)` |
| `EPOCH_1601` | macro | `src/bookmark_io.c:15` | `#define EPOCH_1601` |
| `RAW_TITLE` | macro | `src/bookmark_io.c:14` | `#define RAW_TITLE` |
| `bio_export_html` | function | `src/bookmark_io.c:436` | `char *bio_export_html(const bm_tree *t, size_t *len)` |
| `bio_format_name` | function | `src/bookmark_io.c:23` | `const char *bio_format_name(bio_format f)` |
| `bio_import` | function | `src/bookmark_io.c:355` | `bio_status bio_import(const void *data, size_t len, bm_tree **out, bio_stats *st)` |

Next: [SYMBOLS_p16.md](SYMBOLS_p16.md)
