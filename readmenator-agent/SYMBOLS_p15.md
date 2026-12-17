# Symbols (page 15 of 26)
Previous: [SYMBOLS_p14.md](SYMBOLS_p14.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `st_of` | function | `src/js_webgl.c:35` | `static jgl_state *st_of(JSValueConst v)` |
| `stream_of` | function | `src/js_webgl.c:37` | `static jgl_stream *stream_of(JSContext *ctx, jgl_state *st, JSValueConst id)` |
| `FREEDOM_JS_WEBGL_CONSTS_H` | macro | `src/js_webgl_consts.h:3` | `#define FREEDOM_JS_WEBGL_CONSTS_H` |
| `arena_put` | function | `src/json_lite.c:48` | `static int arena_put(jsl_doc *d, const char *b, size_t len)` |
| `at` | function | `src/json_lite.c:314` | `static const jsl_node *at(const jsl_doc *d, int node)` |
| `grow` | function | `src/json_lite.c:35` | `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)` |
| `hex4` | function | `src/json_lite.c:106` | `static int hex4(parser *p, uint32_t *out)` |
| `jsl_at` | function | `src/json_lite.c:343` | `int jsl_at(const jsl_doc *d, int node, size_t i)` |
| `jsl_doc` | struct | `src/json_lite.c:20` | `` |
| `jsl_first` | function | `src/json_lite.c:351` | `int jsl_first(const jsl_doc *d, int node)` |
| `jsl_free` | function | `src/json_lite.c:472` | `void jsl_free(jsl_doc *d)` |
| `jsl_get` | function | `src/json_lite.c:370` | `int jsl_get(const jsl_doc *d, int node, const char *key)` |
| `jsl_get_str` | function | `src/json_lite.c:382` | `const char *jsl_get_str(const jsl_doc *d, int node, const char *key)` |
| `jsl_key_at` | function | `src/json_lite.c:362` | `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len)` |
| `jsl_len` | function | `src/json_lite.c:338` | `size_t jsl_len(const jsl_doc *d, int node)` |
| `jsl_next` | function | `src/json_lite.c:357` | `int jsl_next(const jsl_doc *d, int child)` |
| `jsl_node` | struct | `src/json_lite.c:9` | `` |
| `jsl_num` | function | `src/json_lite.c:333` | `double jsl_num(const jsl_doc *d, int node)` |
| `jsl_parse` | function | `src/json_lite.c:302` | `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags)` |
| `jsl_root` | function | `src/json_lite.c:319` | `int jsl_root(const jsl_doc *d)` |
| `jsl_str` | function | `src/json_lite.c:326` | `const char *jsl_str(const jsl_doc *d, int node, size_t *len)` |
| `jsl_type_of` | function | `src/json_lite.c:321` | `jsl_type jsl_type_of(const jsl_doc *d, int node)` |
| `jsl_write` | function | `src/json_lite.c:431` | `char *jsl_write(const jsl_doc *d, int node, size_t *len)` |
| `lit` | function | `src/json_lite.c:211` | `static int lit(parser *p, const char *w)` |
| `new_node` | function | `src/json_lite.c:56` | `static int new_node(jsl_doc *d, jsl_type t, int parent)` |
| `parse_number` | function | `src/json_lite.c:179` | `static int parse_number(parser *p, double *out)` |
| `parse_string` | function | `src/json_lite.c:123` | `static int parse_string(parser *p, size_t *off, size_t *len)` |
| `parse_value` | function | `src/json_lite.c:219` | `static int parse_value(parser *p)` |
| `parser` | struct | `src/json_lite.c:28` | `` |
| `put_utf8` | function | `src/json_lite.c:91` | `static int put_utf8(jsl_doc *d, uint32_t cp)` |
| `skip_ws` | function | `src/json_lite.c:73` | `static void skip_ws(parser *p)` |
| `type` | type_alias | `src/json_lite.c:8` | `typedef struct jsl_node { jsl_type type;` |
| `wbuf` | struct | `src/json_lite.c:390` | `` |
| `wnum` | function | `src/json_lite.c:423` | `static void wnum(wbuf *w, double v)` |
| `wput` | function | `src/json_lite.c:392` | `static void wput(wbuf *w, const char *s, size_t len)` |
| `wstr` | function | `src/json_lite.c:401` | `static void wstr(wbuf *w, const char *s, size_t len)` |
| `append_seg` | function | `src/link_nav.c:86` | `static int append_seg(char *body, size_t bodysz, size_t *blen,                       const char *...` |
| `ci_prefix` | function | `src/link_nav.c:38` | `static int ci_prefix(const char *s, const char *prefix)` |
| `classify_block` | function | `src/link_nav.c:62` | `static ln_block_reason classify_block(const char *ref)` |
| `clean_href` | function | `src/link_nav.c:19` | `static int clean_href(const char *href, char *out, size_t outsz)` |
| `file_dir_len` | function | `src/link_nav.c:69` | `static size_t file_dir_len(const char *base)` |
| `last_seg_is_dotdot` | function | `src/link_nav.c:79` | `static int last_seg_is_dotdot(const char *body, size_t blen)` |
| `ln_block_reason_text` | function | `src/link_nav.c:241` | `const char *ln_block_reason_text(ln_block_reason reason)` |
| `ln_resolve` | function | `src/link_nav.c:172` | `ln_status ln_resolve(const char *base, const char *href, ln_result *out)` |
| `pop_seg` | function | `src/link_nav.c:98` | `static void pop_seg(char *body, size_t *blen)` |
| `resolve_file` | function | `src/link_nav.c:149` | `static int resolve_file(const char *base, const char *ref, char *out, size_t outsz)` |
| `fit` | function | `src/link_preview.c:64` | `static void fit(const char *s, size_t n, size_t hoff, size_t hlen, lp_preview *out)` |
| `frag_free_len` | function | `src/link_preview.c:100` | `static size_t frag_free_len(const char *base)` |
| `host_span` | function | `src/link_preview.c:37` | `static void host_span(const char *s, size_t n, size_t *off, size_t *len)` |
| `lp_describe` | function | `src/link_preview.c:105` | `lp_status lp_describe(const char *base, const char *href, lp_preview *out)` |
| `lp_sink` | struct | `src/link_preview.c:12` | `` |
| `put_escaped` | function | `src/link_preview.c:22` | `static void put_escaped(lp_sink *s, const char *src, size_t n)` |
| `put_raw` | function | `src/link_preview.c:17` | `static void put_raw(lp_sink *s, const char *src, size_t n)` |
| `_GNU_SOURCE` | macro | `src/link_sheets.c:4` | `#define _GNU_SOURCE` |
| `composition_differs` | function | `src/link_sheets.c:83` | `static int composition_differs(const lks_entry *a, size_t na, const lks_entry *b, size_t nb)` |
| `entry_clear` | function | `src/link_sheets.c:46` | `static void entry_clear(lks_entry *e)` |
| `find_entry` | function | `src/link_sheets.c:73` | `static size_t find_entry(const lks_set *s, const lks_item *it, const unsigned char *used, size_t ...` |
| `has_token` | function | `src/link_sheets.c:24` | `static int has_token(const char *list, const char *want)` |
| `is_space` | function | `src/link_sheets.c:19` | `static int is_space(char c)` |
| `lks_applies` | function | `src/link_sheets.c:69` | `int lks_applies(const lks_entry *e)` |
| `lks_at` | function | `src/link_sheets.c:145` | `const lks_entry *lks_at(const lks_set *s, size_t i)` |
| `lks_classify` | function | `src/link_sheets.c:36` | `lks_kind lks_classify(const char *rel, const char *href, const char *as)` |
| `lks_count` | function | `src/link_sheets.c:143` | `size_t lks_count(const lks_set *s)` |
| `lks_deliver` | function | `src/link_sheets.c:158` | `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len)` |
| `lks_free` | function | `src/link_sheets.c:59` | `void lks_free(lks_set *s)` |
| `lks_new` | function | `src/link_sheets.c:53` | `lks_set *lks_new(void)` |
| `lks_set` | struct | `src/link_sheets.c:11` | `` |
| `lks_sync` | function | `src/link_sheets.c:95` | `int lks_sync(lks_set *s, const lks_item *items, size_t n)` |
| `lks_take_new` | function | `src/link_sheets.c:149` | `const lks_entry *lks_take_new(lks_set *s)` |
| `lower` | function | `src/link_sheets.c:17` | `static char lower(char c)` |
| `same_text` | function | `src/link_sheets.c:65` | `static int same_text(const char *a, const char *b)` |
| `LS_ARGON2_M_KIB` | macro | `src/local_store.c:54` | `#define LS_ARGON2_M_KIB` |
| `LS_ARGON2_P` | macro | `src/local_store.c:55` | `#define LS_ARGON2_P` |
| `LS_ARGON2_T` | macro | `src/local_store.c:53` | `#define LS_ARGON2_T` |
| `LS_KDF_ARGON2ID` | macro | `src/local_store.c:50` | `#define LS_KDF_ARGON2ID` |
| `LS_KDF_NONE` | macro | `src/local_store.c:49` | `#define LS_KDF_NONE` |
| `LS_VERSION` | macro | `src/local_store.c:48` | `#define LS_VERSION` |
| `OFF_AEAD` | macro | `src/local_store.c:60` | `#define OFF_AEAD` |
| `OFF_KDF` | macro | `src/local_store.c:61` | `#define OFF_KDF` |
| `OFF_MAGIC` | macro | `src/local_store.c:58` | `#define OFF_MAGIC` |
| `OFF_NONCE` | macro | `src/local_store.c:63` | `#define OFF_NONCE` |
| `OFF_SALT` | macro | `src/local_store.c:62` | `#define OFF_SALT` |
| `OFF_VERSION` | macro | `src/local_store.c:59` | `#define OFF_VERSION` |
| `OSSL_KDF_PARAM_ARGON2_LANES` | macro | `src/local_store.c:25` | `#define OSSL_KDF_PARAM_ARGON2_LANES` |
| `OSSL_KDF_PARAM_ARGON2_LANES` | macro | `src/local_store.c:39` | `#define OSSL_KDF_PARAM_ARGON2_LANES` |
| `OSSL_KDF_PARAM_ARGON2_MEMCOST` | macro | `src/local_store.c:28` | `#define OSSL_KDF_PARAM_ARGON2_MEMCOST` |
| `OSSL_KDF_PARAM_ARGON2_MEMCOST` | macro | `src/local_store.c:42` | `#define OSSL_KDF_PARAM_ARGON2_MEMCOST` |
| `OSSL_KDF_PARAM_THREADS` | macro | `src/local_store.c:31` | `#define OSSL_KDF_PARAM_THREADS` |
| `OSSL_KDF_PARAM_THREADS` | macro | `src/local_store.c:45` | `#define OSSL_KDF_PARAM_THREADS` |
| `_GNU_SOURCE` | macro | `src/local_store.c:13` | `#define _GNU_SOURCE` |
| `aead_decrypt` | function | `src/local_store.c:143` | `static ls_status aead_decrypt(const EVP_CIPHER *cipher, const uint8_t *key,                      ...` |
| `aead_encrypt` | function | `src/local_store.c:117` | `static ls_status aead_encrypt(const EVP_CIPHER *cipher, const uint8_t *key,                      ...` |
| `argon2id_derive` | function | `src/local_store.c:79` | `static ls_status argon2id_derive(const uint8_t *pass, size_t pass_len,                           ...` |
| `cipher_for` | function | `src/local_store.c:69` | `static const EVP_CIPHER *cipher_for(ls_aead aead)` |
| `decrypt_blob` | function | `src/local_store.c:208` | `static ls_status decrypt_blob(const uint8_t *key, const uint8_t *blob, size_t blob_len,          ...` |
| `ls_derive_key` | function | `src/local_store.c:108` | `ls_status ls_derive_key(const uint8_t *passphrase, size_t pass_len,                         const...` |
| `ls_free` | function | `src/local_store.c:304` | `void ls_free(uint8_t *buf, size_t len)` |
| `ls_open` | function | `src/local_store.c:252` | `ls_status ls_open(const uint8_t key[LS_KEY_LEN],                   const uint8_t *blob, size_t bl...` |
| `ls_open_passphrase` | function | `src/local_store.c:284` | `ls_status ls_open_passphrase(const uint8_t *passphrase, size_t pass_len,                         ...` |
| `ls_seal` | function | `src/local_store.c:239` | `ls_status ls_seal(const uint8_t key[LS_KEY_LEN], ls_aead aead,                   const uint8_t *p...` |
| `ls_seal_passphrase` | function | `src/local_store.c:263` | `ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len, ls_aead aead,           ...` |
| `seal_core` | function | `src/local_store.c:171` | `static ls_status seal_core(const uint8_t *key, ls_aead aead, uint8_t kdf_id,                     ...` |
| `drop` | function | `src/mask_cache.c:28` | `static void drop(mkc_cache *c, mkc_entry *e)` |
| `find` | function | `src/mask_cache.c:36` | `static mkc_entry *find(mkc_cache *c, const mkc_key *k)` |
| `key` | type_alias | `src/mask_cache.c:7` | `typedef struct mkc_entry { mkc_key key;` |
| `key_eq` | function | `src/mask_cache.c:22` | `static int key_eq(const mkc_key *a, const mkc_key *b)` |
| `mkc_bytes` | function | `src/mask_cache.c:111` | `size_t mkc_bytes(const mkc_cache *c)` |
| `mkc_cache` | struct | `src/mask_cache.c:15` | `` |
| `mkc_clear` | function | `src/mask_cache.c:60` | `void mkc_clear(mkc_cache *c)` |
| `mkc_count` | function | `src/mask_cache.c:113` | `size_t mkc_count(const mkc_cache *c)` |
| `mkc_entry` | struct | `src/mask_cache.c:7` | `` |
| `mkc_free` | function | `src/mask_cache.c:65` | `void mkc_free(mkc_cache *c)` |
| `mkc_get` | function | `src/mask_cache.c:72` | `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride)` |
| `mkc_new` | function | `src/mask_cache.c:49` | `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries)` |
| `mkc_put` | function | `src/mask_cache.c:81` | `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride)` |
| `oldest` | function | `src/mask_cache.c:42` | `static mkc_entry *oldest(mkc_cache *c)` |
| `MCV_ALIGN` | macro | `src/media_convert.c:11` | `#define MCV_ALIGN` |
| `MCV_BGRA_BYTES` | macro | `src/media_convert.c:12` | `#define MCV_BGRA_BYTES` |
| `MCV_S16_MAX` | macro | `src/media_convert.c:13` | `#define MCV_S16_MAX` |
| `dim_ok` | function | `src/media_convert.c:15` | `static int dim_ok(int v)` |
| `mcv_audio` | function | `src/media_convert.c:55` | `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels)` |
| `mcv_pcm_bytes` | function | `src/media_convert.c:43` | `size_t mcv_pcm_bytes(int samples, int channels)` |
| `mcv_video` | function | `src/media_convert.c:26` | `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h)` |
| `mcv_video_bytes` | function | `src/media_convert.c:21` | `size_t mcv_video_bytes(int w, int h)` |
| `row_stride` | function | `src/media_convert.c:17` | `static size_t row_stride(int w)` |
| `to_s16` | function | `src/media_convert.c:48` | `static int16_t to_s16(float v)` |
| `_POSIX_C_SOURCE` | macro | `src/media_decoder.c:23` | `#define _POSIX_C_SOURCE` |
| `av_rescale_q` | function | `src/media_decoder.c:252` | `return av_rescale_q(f->pts, tb, (AVRational)` |
| `decode_segment` | function | `src/media_decoder.c:303` | `static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len)` |
| `decoder_close` | function | `src/media_decoder.c:150` | `static void decoder_close(decoder_ctx *dc)` |
| `decoder_confine` | function | `src/media_decoder.c:434` | `static int decoder_confine(void)` |
| `decoder_ctx` | struct | `src/media_decoder.c:124` | `` |
| `decoder_init` | function | `src/media_decoder.c:189` | `static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len)` |
| `drain` | function | `src/media_decoder.c:397` | `static void drain(decoder_ctx *dc)` |
| `dropped` | function | `src/media_decoder.c:388` | `* the codec in permanent EOF state: every segment after the first decoded * one was silently dropped ("plays a...` |
| `fd` | function | `src/media_decoder.c:531` | `* prevent the Wayland display fd (inherited from the parent) from * surviving the exec. An inherited Wayland fd...` |
| `frame_pts_us` | function | `src/media_decoder.c:250` | `static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback)` |
| `media_decoder_run` | function | `src/media_decoder.c:446` | `void media_decoder_run(int out_fd, int cmd_fd)` |
| `media_decoder_spawn` | function | `src/media_decoder.c:511` | `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd)` |
| `mem_close` | function | `src/media_decoder.c:89` | `static void mem_close(AVFormatContext **f)` |
| `mem_open` | function | `src/media_decoder.c:97` | `static AVFormatContext *mem_open(const uint8_t *data, size_t len)` |
| `mem_pb_free` | function | `src/media_decoder.c:81` | `static void mem_pb_free(AVIOContext *pb)` |
| `mem_read` | function | `src/media_decoder.c:58` | `static int mem_read(void *o, uint8_t *buf, int n)` |
| `mem_seek` | function | `src/media_decoder.c:68` | `static int64_t mem_seek(void *o, int64_t off, int whence)` |
| `mem_src` | struct | `src/media_decoder.c:56` | `` |
| `out_fd` | type_alias | `src/media_decoder.c:123` | `typedef struct decoder_ctx { int out_fd;` |
| `restart` | function | `src/media_decoder.c:417` | `static void restart(decoder_ctx *dc)` |
| `send_audio_frame` | function | `src/media_decoder.c:280` | `static void send_audio_frame(decoder_ctx *dc, int64_t pts_us)` |
| `send_error` | function | `src/media_decoder.c:46` | `static void send_error(int fd, const char *msg)` |
| `send_video_frame` | function | `src/media_decoder.c:262` | `static void send_video_frame(decoder_ctx *dc, int64_t pts_us)` |
| `shifted` | function | `src/media_decoder.c:256` | `static int64_t shifted(int64_t pts_us, int64_t by_us)` |
| `video_init` | function | `src/media_decoder.c:166` | `static int video_init(decoder_ctx *dc)` |
| `frame_bytes` | function | `src/media_frames.c:20` | `static size_t frame_bytes(uint32_t w, uint32_t h)` |
| `mf_admit` | function | `src/media_frames.c:22` | `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h)` |
| `mf_at` | function | `src/media_frames.c:40` | `int mf_at(const mf_set *s, int64_t t_us)` |
| `mf_free` | function | `src/media_frames.c:14` | `void mf_free(mf_set *s)` |
| `mf_init` | function | `src/media_frames.c:10` | `void mf_init(mf_set *s)` |
| `mf_push` | function | `src/media_frames.c:32` | `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb)` |
| `mf_read` | function | `src/media_frames.c:63` | `int mf_read(mf_io_fn rd, void *ctx, mf_set *out)` |
| `mf_write` | function | `src/media_frames.c:48` | `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s)` |
| `_GNU_SOURCE` | macro | `src/media_frames_run.c:6` | `#define _GNU_SOURCE` |
| `collect` | function | `src/media_frames_run.c:60` | `static void collect(int fd, mf_set *out, int64_t deadline)` |
| `mf_decode_media` | function | `src/media_frames_run.c:93` | `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out)` |
| `now_ms` | function | `src/media_frames_run.c:20` | `static int64_t now_ms(void)` |
| `rd_until` | function | `src/media_frames_run.c:27` | `static int rd_until(int fd, void *dst, size_t n, int64_t deadline)` |
| `wr_all` | function | `src/media_frames_run.c:48` | `static int wr_all(int fd, const void *src, size_t n)` |
| `be32` | function | `src/media_probe.c:9` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/media_probe.c:12` | `static uint64_t be64(const uint8_t *p)` |
| `boxes` | type_alias | `src/media_probe.c:13` | `typedef struct walk { int boxes;` |
| `ebml_float` | function | `src/media_probe.c:107` | `static double ebml_float(const uint8_t *p, size_t n)` |
| `ebml_uint` | function | `src/media_probe.c:101` | `static uint64_t ebml_uint(const uint8_t *p, size_t n)` |
| `is_mp4` | function | `src/media_probe.c:77` | `static int is_mp4(const uint8_t *d, size_t n)` |
| `mkv` | struct | `src/media_probe.c:113` | `` |
| `mkv_walk` | function | `src/media_probe.c:115` | `static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,                    ...` |
| `mp4_walk` | function | `src/media_probe.c:28` | `static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *tw, uint32_t *th,...` |
| `mpr_probe` | function | `src/media_probe.c:161` | `mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)` |
| `scale` | type_alias | `src/media_probe.c:112` | `typedef struct mkv { uint64_t scale;` |
| `set_dims` | function | `src/media_probe.c:19` | `static void set_dims(mpr_info *o, uint32_t w, uint32_t h)` |
| `set_duration` | function | `src/media_probe.c:16` | `static void set_duration(mpr_info *o, double d)` |
| `vint` | function | `src/media_probe.c:87` | `static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int *unknown)` |
| `walk` | struct | `src/media_probe.c:14` | `` |
| `AUDIO_LEAD_US` | macro | `src/mse_player.c:25` | `#define AUDIO_LEAD_US` |
| `GET` | macro | `src/mse_player.c:296` | `#define GET(v)` |
| `MAX_PCM` | macro | `src/mse_player.c:28` | `#define MAX_PCM` |
| `MAX_PIC_BYTES` | macro | `src/mse_player.c:29` | `#define MAX_PIC_BYTES` |
| `PICS` | macro | `src/mse_player.c:24` | `#define PICS` |
| `POLL_MS` | macro | `src/mse_player.c:27` | `#define POLL_MS` |
| `RESUME_US` | macro | `src/mse_player.c:26` | `#define RESUME_US` |
| `_GNU_SOURCE` | macro | `src/mse_player.c:9` | `#define _GNU_SOURCE` |
| `data_end` | function | `src/mse_player.c:101` | `static int64_t data_end(const player *p, int64_t pos)` |
| `feeder_main` | function | `src/mse_player.c:183` | `static void *feeder_main(void *arg)` |
| `msp_advance` | function | `src/mse_player.c:499` | `int msp_advance(msp_hub *h)` |
| `msp_hub` | struct | `src/mse_player.c:65` | `` |
| `msp_lock_frame` | function | `src/mse_player.c:539` | `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px)` |
| `msp_new` | function | `src/mse_player.c:569` | `msp_hub *msp_new(int audio)` |
| `msp_next_ms` | function | `src/mse_player.c:515` | `int msp_next_ms(msp_hub *h)` |
| `msp_ref` | function | `src/mse_player.c:584` | `msp_hub *msp_ref(msp_hub *h)` |
| `msp_request` | function | `src/mse_player.c:487` | `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep)` |
| `msp_size_serial` | function | `src/mse_player.c:559` | `unsigned msp_size_serial(msp_hub *h)` |
| `msp_stop` | function | `src/mse_player.c:599` | `void msp_stop(msp_hub *h)` |
| `msp_unlock_frame` | function | `src/mse_player.c:567` | `void msp_unlock_frame(msp_hub *h)` |
| `msp_unref` | function | `src/mse_player.c:606` | `void msp_unref(msp_hub *h)` |
| `msp_video_size` | function | `src/mse_player.c:553` | `int msp_video_size(msp_hub *h, int node, int *w, int *h_px)` |
| `now_ns` | function | `src/mse_player.c:75` | `static uint64_t now_ns(void)` |
| `pic` | struct | `src/mse_player.c:31` | `` |
| `pic_free` | function | `src/mse_player.c:128` | `static void pic_free(pic *c)` |
| `play_pcm` | function | `src/mse_player.c:248` | `static void play_pcm(track *k, int64_t pts, uint8_t *b, size_t len, int rate, int ch)` |
| `player` | type_alias | `src/mse_player.c:32` | `typedef struct player player;` |
| `player` | struct | `src/mse_player.c:53` | `` |
| `player_close` | function | `src/mse_player.c:406` | `static void player_close(player *p)` |
| `player_open` | function | `src/mse_player.c:421` | `static void player_open(player *p, int node)` |
| `pts` | type_alias | `src/mse_player.c:30` | `typedef struct pic { int64_t pts;` |
| `put` | function | `src/mse_player.c:179` | `static int put(int fd, uint8_t cmd, const void *p, size_t n)` |
| `queue_pic` | function | `src/mse_player.c:280` | `static void queue_pic(track *k, pic c)` |
| `queue_pic` | function | `src/mse_player.c:312` | `queue_pic(k, (pic)` |
| `raw_pos` | function | `src/mse_player.c:83` | `static int64_t raw_pos(const player *p, uint64_t t)` |
| `read_msg` | function | `src/mse_player.c:299` | `static int read_msg(track *k)` |
| `reader_main` | function | `src/mse_player.c:338` | `static void *reader_main(void *arg)` |
| `run` | function | `src/mse_player.c:92` | `static void run(player *p, int on, uint64_t t)` |
| `scale_pcm` | function | `src/mse_player.c:237` | `static void scale_pcm(uint8_t *b, size_t len, int volume)` |
| `seek` | function | `src/mse_player.c:396` | `static void seek(player *p, int64_t us)` |
| `serve` | function | `src/mse_player.c:436` | `static void serve(msp_hub *h, const mw_req *q, mw_rep *rep)` |
| `set_pos` | function | `src/mse_player.c:90` | `static void set_pos(player *p, int64_t us, uint64_t t)` |
| `show` | function | `src/mse_player.c:130` | `static void show(player *p, track *k)` |
| `step` | function | `src/mse_player.c:140` | `static void step(player *p, uint64_t t)` |
| `stop_locked` | function | `src/mse_player.c:593` | `static void stop_locked(msp_hub *h)` |
| `store` | function | `src/mse_player.c:428` | `static int store(player *p, track *k, const mw_req *q)` |
| `track` | struct | `src/mse_player.c:34` | `` |
| `track_down` | function | `src/mse_player.c:350` | `static void track_down(track *k)` |
| `track_up` | function | `src/mse_player.c:372` | `static void track_up(track *k, int64_t from_us)` |
| `tracks_ready` | function | `src/mse_player.c:122` | `static int tracks_ready(const player *p)` |
| `wait_ms` | function | `src/mse_player.c:171` | `static void wait_ms(msp_hub *h, int ms)` |
| `copy` | function | `src/mse_store.c:23` | `static uint8_t *copy(const uint8_t *d, size_t len)` |
| `drop` | function | `src/mse_store.c:55` | `static void drop(mst_store *s, size_t from, size_t to)` |
| `free_init_slot` | function | `src/mse_store.c:30` | `static long free_init_slot(const mst_store *s)` |
| `lower` | function | `src/mse_store.c:63` | `static size_t lower(const mst_store *s, int64_t t)` |
| `mst_add` | function | `src/mse_store.c:72` | `mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,            ...` |
| `mst_close` | function | `src/mse_store.c:15` | `void mst_close(mst_store *s)` |
| `mst_find` | function | `src/mse_store.c:105` | `long mst_find(const mst_store *s, int64_t t_us)` |
| `mst_open` | function | `src/mse_store.c:9` | `void mst_open(mst_store *s, size_t max_bytes)` |
| `mst_ranges` | function | `src/mse_store.c:114` | `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max)` |
| `mst_remove` | function | `src/mse_store.c:98` | `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us)` |
| `mst_set_init` | function | `src/mse_store.c:40` | `mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len)` |
| `MOVE` | macro | `src/mse_wire.c:29` | `#define MOVE(io, ctx, f)` |
| `head` | function | `src/mse_wire.c:31` | `static int head(mw_io io, void *ctx, mw_req *q)` |
| `mw_read_rep` | function | `src/mse_wire.c:73` | `int mw_read_rep(mw_io r, void *ctx, mw_rep *p)` |
| `mw_read_req` | function | `src/mse_wire.c:43` | `int mw_read_req(mw_io r, void *ctx, mw_req *q)` |
| `mw_req_ok` | function | `src/mse_wire.c:11` | `int mw_req_ok(const mw_req *q)` |
| `mw_write_rep` | function | `src/mse_wire.c:66` | `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p)` |
| `mw_write_req` | function | `src/mse_wire.c:36` | `int mw_write_req(mw_io w, void *ctx, const mw_req *q)` |
| `rep_head` | function | `src/mse_wire.c:61` | `static int rep_head(mw_io io, void *ctx, mw_rep *p)` |
| `rep_ok` | function | `src/mse_wire.c:55` | `static int rep_ok(const mw_rep *p)` |
| `time_ok` | function | `src/mse_wire.c:9` | `static int time_ok(int64_t t)` |
| `find` | function | `src/msg_port.c:13` | `static mp_chan *find(mp_table *t, uint64_t gid)` |
| `mp_close` | function | `src/msg_port.c:47` | `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side)` |
| `mp_gone` | function | `src/msg_port.c:53` | `void mp_gone(mp_table *t, uint32_t uid)` |
| `mp_init` | function | `src/msg_port.c:9` | `void mp_init(mp_table *t)` |
| `mp_parse` | function | `src/msg_port.c:60` | `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap)` |
| `mp_route` | function | `src/msg_port.c:39` | `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest)` |
| `mp_transfer` | function | `src/msg_port.c:23` | `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side)` |
| `ok_ref` | function | `src/msg_port.c:19` | `static int ok_ref(uint64_t gid, int side)` |
| `nt_cancel` | function | `src/nav_token.c:38` | `void nt_cancel(nt_token *t)` |
| `nt_cancelled` | function | `src/nav_token.c:42` | `int nt_cancelled(const nt_token *t)` |
| `nt_foreground` | function | `src/nav_token.c:51` | `int nt_foreground(const nt_token *t)` |
| `nt_id` | function | `src/nav_token.c:56` | `uint64_t nt_id(const nt_token *t)` |
| `nt_new` | function | `src/nav_token.c:16` | `nt_token *nt_new(void)` |
| `nt_ref` | function | `src/nav_token.c:26` | `nt_token *nt_ref(nt_token *t)` |
| `nt_route` | function | `src/nav_token.c:58` | `nt_route_kind nt_route(const nt_token *job, const nt_token *active, nt_token *const *parked,     ...` |
| `nt_set_foreground` | function | `src/nav_token.c:47` | `void nt_set_foreground(nt_token *t, int on)` |
| `nt_token` | struct | `src/nav_token.c:7` | `` |
| `nt_unref` | function | `src/nav_token.c:31` | `void nt_unref(nt_token **tp)` |
| `NG_TEXT_MAX` | macro | `src/net_guard.c:10` | `#define NG_TEXT_MAX` |
| `NG_V4_LEN` | macro | `src/net_guard.c:8` | `#define NG_V4_LEN` |
| `NG_V6_LEN` | macro | `src/net_guard.c:9` | `#define NG_V6_LEN` |
| `decides` | function | `src/net_guard.c:40` | `* IPv4 decides (:: and ::1 embed 0.0.0.0 and 0.0.0.1, both in 0/8). */ if (head_zero && (s[5] == 0 \|\| s[5] ==...` |
| `ng_addr_is_private` | function | `src/net_guard.c:63` | `int ng_addr_is_private(int family, const unsigned char *addr, size_t len)` |
| `ng_ci_eq` | function | `src/net_guard.c:97` | `static int ng_ci_eq(const char *a, const char *b, size_t n)` |
| `ng_decide` | function | `src/net_guard.c:121` | `ng_verdict ng_decide(const ng_request *r, int peer_private)` |
| `ng_host_is_ip` | function | `src/net_guard.c:91` | `int ng_host_is_ip(const char *host)` |
| `ng_host_is_local` | function | `src/net_guard.c:107` | `int ng_host_is_local(const char *host)` |
| `ng_parse` | function | `src/net_guard.c:71` | `static int ng_parse(const char *text, int *family, unsigned char out[NG_V6_LEN])` |
| `ng_seg` | function | `src/net_guard.c:29` | `static unsigned ng_seg(const unsigned char a[NG_V6_LEN], int i)` |
| `ng_text_is_private` | function | `src/net_guard.c:84` | `int ng_text_is_private(const char *ip_text)` |
| `ng_v4_is_private` | function | `src/net_guard.c:12` | `static int ng_v4_is_private(const unsigned char o[NG_V4_LEN])` |
| `ng_v6_is_private` | function | `src/net_guard.c:33` | `static int ng_v6_is_private(const unsigned char a[NG_V6_LEN])` |
| `NR_MAX_HOST` | macro | `src/net_realm.c:15` | `#define NR_MAX_HOST` |
| `ends_with_realm` | function | `src/net_realm.c:23` | `static int ends_with_realm(const char *host, size_t n, const char *suffix)` |
| `host_of` | function | `src/net_realm.c:52` | `static int host_of(const char *url, char *out, size_t out_size)` |
| `lower` | function | `src/net_realm.c:17` | `static char lower(char c)` |
| `nr_classify_host` | function | `src/net_realm.c:34` | `nr_realm nr_classify_host(const char *host)` |
| `nr_classify_url` | function | `src/net_realm.c:68` | `nr_realm nr_classify_url(const char *url)` |
| `nr_realm_allows_http` | function | `src/net_realm.c:88` | `int nr_realm_allows_http(nr_realm r)` |
| `nr_realm_name` | function | `src/net_realm.c:94` | `const char *nr_realm_name(nr_realm r)` |
| `nr_route_for` | function | `src/net_realm.c:74` | `nr_route nr_route_for(const char *url, nr_config cfg)` |
| `nr_route_name` | function | `src/net_realm.c:103` | `const char *nr_route_name(nr_route r)` |
| `LL_FS_BASE` | macro | `src/os_sandbox.c:369` | `#define LL_FS_BASE` |
| `OS_ALLOWED_N` | macro | `src/os_sandbox.c:51` | `#define OS_ALLOWED_N` |
| `OS_HELPER_DENIED_N` | macro | `src/os_sandbox.c:289` | `#define OS_HELPER_DENIED_N` |
| `OS_SECCOMP_ARCH` | macro | `src/os_sandbox.c:184` | `#  define OS_SECCOMP_ARCH` |
| `OS_SECCOMP_ARCH` | macro | `src/os_sandbox.c:186` | `#  define OS_SECCOMP_ARCH` |
| `OS_SOFT_OPEN_N` | macro | `src/os_sandbox.c:61` | `#define OS_SOFT_OPEN_N` |
| `OS_UNDER_ASAN` | macro | `src/os_sandbox.c:106` | `#define OS_UNDER_ASAN` |
| `_GNU_SOURCE` | macro | `src/os_sandbox.c:13` | `#define _GNU_SOURCE` |
| `__has_feature` | macro | `src/os_sandbox.c:103` | `#define __has_feature(x)` |
| `excluded` | function | `src/os_sandbox.c:129` | `* intentionally excluded (they need /proc remounting and a post-unshare fork). */ int os_namespac...` |
| `fields` | function | `src/os_sandbox.c:429` | `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...` |
| `harden_filter` | function | `src/os_sandbox.c:189` | `static os_status harden_filter(os_violation action, int soft_open)` |
| `headroom` | function | `src/os_sandbox.c:256` | `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));` |
| `ll_add_rule` | function | `src/os_sandbox.c:359` | `static long ll_add_rule(int fd, enum landlock_rule_type type,                         const void ...` |
| `ll_create_ruleset` | function | `src/os_sandbox.c:354` | `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,                          ...` |
| `ll_file_access` | function | `src/os_sandbox.c:400` | `static uint64_t ll_file_access(uint64_t handled)` |
| `ll_handled` | function | `src/os_sandbox.c:380` | `static uint64_t ll_handled(int abi)` |
| `ll_read_access` | function | `src/os_sandbox.c:394` | `static uint64_t ll_read_access(uint64_t handled)` |
| `ll_restrict_self` | function | `src/os_sandbox.c:364` | `static long ll_restrict_self(int fd, uint32_t flags)` |
| `number` | function | `src/os_sandbox.c:201` | `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD \| BPF_W \|...` |
| `os_cap_memory` | function | `src/os_sandbox.c:110` | `os_status os_cap_memory(size_t bytes)` |
| `os_cap_memory` | function | `src/os_sandbox.c:152` | `os_status os_cap_memory(size_t bytes)` |
| `os_decoder_soft_denies` | function | `src/os_sandbox.c:63` | `int os_decoder_soft_denies(long syscall_nr)` |
| `os_harden` | function | `src/os_sandbox.c:154` | `os_status os_harden(os_violation action)` |
| `os_harden` | function | `src/os_sandbox.c:269` | `os_status os_harden(os_violation action)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:155` | `os_status os_harden_decoder(void)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:271` | `os_status os_harden_decoder(void)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:336` | `os_status os_harden_decoder(void)` |
| `os_helper_denies` | function | `src/os_sandbox.c:159` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_denies` | function | `src/os_sandbox.c:291` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_denies` | function | `src/os_sandbox.c:329` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_harden` | function | `src/os_sandbox.c:160` | `os_status os_helper_harden(void)` |
| `os_helper_harden` | function | `src/os_sandbox.c:297` | `os_status os_helper_harden(void)` |
| `os_helper_harden` | function | `src/os_sandbox.c:330` | `os_status os_helper_harden(void)` |
| `os_isolate_namespaces` | function | `src/os_sandbox.c:134` | `os_status os_isolate_namespaces(void)` |
| `os_isolate_namespaces` | function | `src/os_sandbox.c:158` | `os_status os_isolate_namespaces(void)` |
| `os_landlock_abi` | function | `src/os_sandbox.c:411` | `int os_landlock_abi(void)` |
| `os_landlock_abi` | function | `src/os_sandbox.c:460` | `int os_landlock_abi(void)` |
| `os_landlock_restrict` | function | `src/os_sandbox.c:417` | `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)` |
| `os_landlock_restrict` | function | `src/os_sandbox.c:461` | `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)` |
| `os_namespace_flags` | function | `src/os_sandbox.c:157` | `int os_namespace_flags(void)` |
| `os_no_dump` | function | `src/os_sandbox.c:92` | `os_status os_no_dump(void)` |
| `os_no_dump` | function | `src/os_sandbox.c:151` | `os_status os_no_dump(void)` |
| `os_policy_allows` | function | `src/os_sandbox.c:69` | `int os_policy_allows(long syscall_nr)` |
| `os_policy_allows` | function | `src/os_sandbox.c:146` | `int os_policy_allows(long syscall_nr)` |
| `os_policy_size` | function | `src/os_sandbox.c:76` | `size_t os_policy_size(void)` |
| `os_policy_size` | function | `src/os_sandbox.c:147` | `size_t os_policy_size(void)` |
| `os_prot_allowed` | function | `src/os_sandbox.c:82` | `int os_prot_allowed(long syscall_nr, unsigned long prot)` |
| `os_prot_allowed` | function | `src/os_sandbox.c:148` | `int os_prot_allowed(long syscall_nr, unsigned long prot)` |
| `PGL_CSS_MAX_BYTES` | macro | `src/page_load.c:18` | `#define PGL_CSS_MAX_BYTES` |
| `PGL_CSS_MAX_SHEETS` | macro | `src/page_load.c:17` | `#define PGL_CSS_MAX_SHEETS` |
| `PGL_FONTS_MAX` | macro | `src/page_load.c:19` | `#define PGL_FONTS_MAX` |
| `_GNU_SOURCE` | macro | `src/page_load.c:4` | `#define _GNU_SOURCE` |
| `css_sink` | function | `src/page_load.c:40` | `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)` |
| `dup_n` | function | `src/page_load.c:21` | `static char *dup_n(const char *s, size_t n)` |
| `fetch_keep` | function | `src/page_load.c:130` | `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` |
| `fetch_kept` | function | `src/page_load.c:144` | `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` |
| `pgl_css_free` | function | `src/page_load.c:30` | `void pgl_css_free(pgl_css *c)` |
| `pgl_fonts` | struct | `src/page_load.c:96` | `` |
| `pgl_fonts_apply` | function | `src/page_load.c:162` | `int pgl_fonts_apply(pgl_fonts *f)` |
| `pgl_fonts_free` | function | `src/page_load.c:169` | `void pgl_fonts_free(pgl_fonts *f)` |
| `pgl_fonts_new` | function | `src/page_load.c:108` | `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,       ...` |
| `pgl_fonts_run` | function | `src/page_load.c:157` | `void pgl_fonts_run(pgl_fonts *f)` |
| `pgl_fonts_url` | function | `src/page_load.c:167` | `const char *pgl_fonts_url(const pgl_fonts *f)` |
| `pgl_run` | function | `src/page_load.c:70` | `void pgl_run(pgl_load *l)` |
| `_POSIX_C_SOURCE` | macro | `src/page_view.c:7` | `#define _POSIX_C_SOURCE` |
| `annotate_replaced_run` | function | `src/page_view.c:1507` | `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,                                   p...` |
| `append_hidden_controls` | function | `src/page_view.c:1755` | `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,       ...` |
| `append_style_text` | function | `src/page_view.c:1333` | `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` |
| `bg_from_inline` | function | `src/page_view.c:1727` | `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,                         ...` |
| `cell_has_nested_table` | function | `src/page_view.c:1127` | `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)` |
| `cell_is_grid_item` | function | `src/page_view.c:1258` | `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,                    ...` |
| `cell_is_rich` | function | `src/page_view.c:1225` | `static int cell_is_rich(const lxb_dom_node_t *cell)` |
| `cell_kind` | function | `src/page_view.c:1249` | `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)` |
| `cell_span_attr` | function | `src/page_view.c:1151` | `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len,                ...` |
| `collect_page_css` | function | `src/page_view.c:1601` | `char *collect_page_css(lxb_dom_node_t *root, const char *extern_css,                             ...` |
| `collect_style_text` | function | `src/page_view.c:1361` | `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)` |
| `cp1252_to_ucs` | function | `src/page_view.c:51` | `static unsigned int cp1252_to_ucs(unsigned char c)` |
| `dup_n` | function | `src/page_view.c:112` | `char *dup_n(const char *s, size_t n)` |
| `ignored` | function | `src/page_view.c:628` | `* source is ignored (fail-visible: never invisible text from half a      * pattern). A real text-...` |
| `in_boilerplate_subtree` | function | `src/page_view.c:1442` | `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` |
| `in_closed_details_subtree` | function | `src/page_view.c:1457` | `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` |
| `in_collected_cell` | function | `src/page_view.c:1268` | `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                       ...` |
| `in_hidden_subtree` | function | `src/page_view.c:1411` | `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                       ...` |
| `li_ordinal` | function | `src/page_view.c:962` | `static int li_ordinal(const lxb_dom_node_t *li)` |
| `list_marker` | function | `src/page_view.c:1013` | `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,                         c...` |
| `nearest_table` | function | `src/page_view.c:1056` | `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base,         ...` |
| `next_skip` | function | `src/page_view.c:1141` | `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)` |
| `node_table_role` | function | `src/page_view.c:1038` | `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)` |
| `parent_is_table_internal` | function | `src/page_view.c:1095` | `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)` |
| `positions` | function | `src/page_view.c:101` | `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);` |
| `pv_add_box_def` | function | `src/page_view.c:907` | `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)` |
| `pv_add_cont_def` | function | `src/page_view.c:885` | `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)` |
| `pv_append` | function | `src/page_view.c:373` | `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,                     c...` |
| `pv_append_image` | function | `src/page_view.c:408` | `pv_status pv_append_image(pv_view *v, int heading, int block_break,                           con...` |
| `pv_append_input` | function | `src/page_view.c:438` | `pv_status pv_append_input(pv_view *v, int heading, int block_break,                           pv_...` |
| `pv_append_svg` | function | `src/page_view.c:514` | `pv_status pv_append_svg(pv_view *v, int heading, int block_break,                         const c...` |
| `pv_append_video` | function | `src/page_view.c:478` | `pv_status pv_append_video(pv_view *v, int heading, int block_break,                           con...` |
| `pv_at` | function | `src/page_view.c:943` | `const pv_run *pv_at(const pv_view *v, size_t i)` |
| `pv_box_at` | function | `src/page_view.c:952` | `const pv_box_def *pv_box_at(const pv_view *v, size_t i)` |
| `pv_box_count` | function | `src/page_view.c:948` | `size_t pv_box_count(const pv_view *v)` |
| `pv_build` | function | `src/page_view.c:1477` | `pv_status pv_build(const hp_document *doc, pv_view **out)` |
| `pv_build_cached` | function | `src/page_view.c:1738` | `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,                    ...` |
| `pv_build_cq` | function | `src/page_view.c:1745` | `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,                       i...` |
| `pv_build_ex` | function | `src/page_view.c:1481` | `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)` |
| `pv_build_full` | function | `src/page_view.c:1485` | `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `pv_build_styled` | function | `src/page_view.c:1717` | `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,                    ...` |
| `pv_cnt_attr` | function | `src/page_view.c:1630` | `static const char *pv_cnt_attr(void *ctx, const char *name)` |
| `pv_cnt_enter` | function | `src/page_view.c:1654` | `static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,     ...` |
| `pv_cnt_exit` | function | `src/page_view.c:1680` | `static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,     ...` |
| `pv_cnt_resolve_field` | function | `src/page_view.c:1643` | `static void pv_cnt_resolve_field(const cnt_state *st, lxb_dom_element_t *el, char *field)` |
| `pv_computed_free` | function | `src/page_view.c:1856` | `void pv_computed_free(pv_computed *pc)` |
| `pv_computed_get` | function | `src/page_view.c:1834` | `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,                     do...` |
| `pv_computed_new` | function | `src/page_view.c:1815` | `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,   ...` |
| `pv_computed_new_cached` | function | `src/page_view.c:1820` | `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,                    ...` |
| `pv_cont_at` | function | `src/page_view.c:902` | `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)` |
| `pv_cont_count` | function | `src/page_view.c:898` | `size_t pv_cont_count(const pv_view *v)` |
| `pv_count` | function | `src/page_view.c:939` | `size_t pv_count(const pv_view *v)` |
| `pv_counters_pass` | function | `src/page_view.c:1693` | `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)` |
| `pv_css_drops` | function | `src/page_view.c:1785` | `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,                        const cha...` |
| `pv_free` | function | `src/page_view.c:920` | `void pv_free(pv_view *v)` |
| `pv_new` | function | `src/page_view.c:369` | `pv_view *pv_new(void)` |
| `pv_node_map_build` | function | `src/page_view.c:358` | `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,                              co...` |
| `pv_node_map_free` | function | `src/page_view.c:306` | `void pv_node_map_free(pv_node_map *m)` |
| `pv_node_map_init` | function | `src/page_view.c:296` | `static int pv_node_map_init(pv_node_map *m)` |
| `pv_placeholder_color` | function | `src/page_view.c:869` | `int pv_placeholder_color(const css_style *ph)` |
| `pv_ptrmap_free` | function | `src/page_view.c:290` | `void pv_ptrmap_free(pv_ptrmap *m)` |
| `pv_ptrmap_get` | function | `src/page_view.c:260` | `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)` |
| `pv_ptrmap_put` | function | `src/page_view.c:268` | `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)` |
| `pv_ptrmap_slot` | function | `src/page_view.c:250` | `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)` |
| `pv_root_insets` | function | `src/page_view.c:1591` | `void pv_root_insets(const css_style *body, int out[4])` |
| `pv_set_bgcolor` | function | `src/page_view.c:560` | `void pv_set_bgcolor(pv_view *v, int bg_rgb)` |
| `pv_set_block_id` | function | `src/page_view.c:784` | `void pv_set_block_id(pv_view *v, int block_id)` |
| `pv_set_block_node` | function | `src/page_view.c:813` | `void pv_set_block_node(pv_view *v, dom_node_id id)` |
| `pv_set_box` | function | `src/page_view.c:743` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,                 int box_center, int ...` |
| `pv_set_box_maxw` | function | `src/page_view.c:766` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)` |
| `pv_set_box_pct` | function | `src/page_view.c:755` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,                     ...` |
| `pv_set_br_line` | function | `src/page_view.c:818` | `void pv_set_br_line(pv_view *v, int br_line)` |
| `pv_set_color` | function | `src/page_view.c:555` | `void pv_set_color(pv_view *v, int fg_rgb)` |
| `pv_set_cont_box` | function | `src/page_view.c:683` | `void pv_set_cont_box(pv_view *v, int cont_box_id)` |
| `pv_set_cont_item` | function | `src/page_view.c:705` | `void pv_set_cont_item(pv_view *v, int cont_item)` |
| `pv_set_container` | function | `src/page_view.c:643` | `void pv_set_container(pv_view *v, int cont_id, int cont_display,                       int cont_g...` |
| `pv_set_emphasis` | function | `src/page_view.c:543` | `void pv_set_emphasis(pv_view *v, int bold, int italic)` |
| `pv_set_flex` | function | `src/page_view.c:687` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,                  int...` |
| `pv_set_flex_mauto` | function | `src/page_view.c:699` | `void pv_set_flex_mauto(pv_view *v, int mauto)` |
| `pv_set_float` | function | `src/page_view.c:721` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,                 int ...` |
| `pv_set_float_w` | function | `src/page_view.c:710` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,                     ...` |
| `pv_set_grad_text` | function | `src/page_view.c:576` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)` |
| `pv_set_grid` | function | `src/page_view.c:669` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)` |
| `pv_set_grid_area` | function | `src/page_view.c:662` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start)` |
| `pv_set_grid_rows` | function | `src/page_view.c:679` | `void pv_set_grid_rows(pv_view *v, int grid_rows)` |
| `pv_set_indent` | function | `src/page_view.c:550` | `void pv_set_indent(pv_view *v, int indent)` |
| `pv_set_input_checked` | function | `src/page_view.c:823` | `void pv_set_input_checked(pv_view *v, int checked)` |
| `pv_set_input_extent` | function | `src/page_view.c:828` | `void pv_set_input_extent(pv_view *v, int cols, int rows)` |
| `pv_set_input_placeholder` | function | `src/page_view.c:835` | `void pv_set_input_placeholder(pv_view *v, int ph_color)` |
| `pv_set_input_select_opts` | function | `src/page_view.c:877` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts)` |
| `pv_set_justify_self` | function | `src/page_view.c:808` | `void pv_set_justify_self(pv_view *v, int justify_self)` |
| `pv_set_node_id` | function | `src/page_view.c:779` | `void pv_set_node_id(pv_view *v, dom_node_id node_id)` |
| `pv_set_oof` | function | `src/page_view.c:803` | `void pv_set_oof(pv_view *v, int oof)` |
| `pv_set_own_box` | function | `src/page_view.c:789` | `void pv_set_own_box(pv_view *v, int box_id)` |
| `pv_set_replaced_valign` | function | `src/page_view.c:794` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs)` |
| `pv_set_row_span` | function | `src/page_view.c:658` | `void pv_set_row_span(pv_view *v, int row_span)` |
| `pv_set_text_ext` | function | `src/page_view.c:584` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)` |
| `pv_set_text_style` | function | `src/page_view.c:565` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,                 ...` |
| `pv_set_ua_tag` | function | `src/page_view.c:773` | `void pv_set_ua_tag(pv_view *v, int ua_tag)` |
| `pv_svg_append_root_attrs` | function | `src/page_view.c:840` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,                ...` |
| `roman_marker` | function | `src/page_view.c:988` | `static void roman_marker(int n, int upper, char *out, size_t cap)` |
| `round_pct` | function | `src/page_view.c:32` | `int round_pct(double pct)` |
| `run_init_common` | function | `src/page_view.c:126` | `static void run_init_common(pv_run *r)` |
| `style_single_text` | function | `src/page_view.c:1319` | `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)` |
| `table_columns` | function | `src/page_view.c:1284` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_columns_scan` | function | `src/page_view.c:1293` | `static int table_columns_scan(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_next_row` | function | `src/page_view.c:1164` | `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,                         ...` |
| `utf8_encode` | function | `src/page_view.c:65` | `static size_t utf8_encode(unsigned int cp, char *out)` |
| `utf8_sanitized_dup` | function | `src/page_view.c:78` | `static char *utf8_sanitized_dup(const char *s)` |
| `FREEDOM_PAGE_VIEW_INTERNAL_H` | macro | `src/page_view_internal.h:7` | `#define FREEDOM_PAGE_VIEW_INTERNAL_H` |
| `PV_ATOM_SPACE_MAX` | macro | `src/page_view_internal.h:218` | `#define PV_ATOM_SPACE_MAX` |
| `PV_CELL_NESTED` | macro | `src/page_view_internal.h:463` | `#define PV_CELL_NESTED` |
| `PV_CELL_RICH` | macro | `src/page_view_internal.h:464` | `#define PV_CELL_RICH` |
| `PV_COLOR_TOKEN_MAX` | macro | `src/page_view_internal.h:97` | `#define PV_COLOR_TOKEN_MAX` |
| `PV_CQ_NODES_MAX` | macro | `src/page_view_internal.h:370` | `#define PV_CQ_NODES_MAX` |
| `PV_FONT_CHAIN_MAX` | macro | `src/page_view_internal.h:67` | `#define PV_FONT_CHAIN_MAX` |
| `PV_FONT_PCT_MAX` | macro | `src/page_view_internal.h:69` | `#define PV_FONT_PCT_MAX` |
| `PV_FONT_PCT_MIN` | macro | `src/page_view_internal.h:68` | `#define PV_FONT_PCT_MIN` |
| `PV_FONT_REL_MAX` | macro | `src/page_view_internal.h:61` | `#define PV_FONT_REL_MAX` |
| `PV_FONT_REL_MIN` | macro | `src/page_view_internal.h:60` | `#define PV_FONT_REL_MIN` |
| `PV_FRAME_URL_MAX` | macro | `src/page_view_internal.h:419` | `#define PV_FRAME_URL_MAX` |
| `PV_MAX_BOXES` | macro | `src/page_view_internal.h:113` | `#define PV_MAX_BOXES` |
| `PV_MAX_DIM` | macro | `src/page_view_internal.h:55` | `#define PV_MAX_DIM` |
| `PV_MAX_GRID_COLS` | macro | `src/page_view_internal.h:105` | `#define PV_MAX_GRID_COLS` |
| `PV_MAX_INLINE_ROW_ITEMS` | macro | `src/page_view_internal.h:405` | `#define PV_MAX_INLINE_ROW_ITEMS` |
| `PV_MAX_STYLE_BYTES` | macro | `src/page_view_internal.h:469` | `#define PV_MAX_STYLE_BYTES` |
| `PV_NODE_MAP_INIT_CAP` | macro | `src/page_view_internal.h:85` | `#define PV_NODE_MAP_INIT_CAP` |
| `PV_STYLE_RESERVE_MAX` | macro | `src/page_view_internal.h:374` | `#define PV_STYLE_RESERVE_MAX` |
| `PV_STYLE_RETIRE_MAX` | macro | `src/page_view_internal.h:326` | `#define PV_STYLE_RETIRE_MAX` |
| `PV_SVG_MARKUP_DEPTH` | macro | `src/page_view_internal.h:690` | `#define PV_SVG_MARKUP_DEPTH` |
| `PV_TEXTLESS_DEPTH_MAX` | macro | `src/page_view_internal.h:409` | `#define PV_TEXTLESS_DEPTH_MAX` |
| `PV_UA_BUTTON_EDGE` | macro | `src/page_view_internal.h:624` | `#define PV_UA_BUTTON_EDGE` |

Next: [SYMBOLS_p16.md](SYMBOLS_p16.md)
