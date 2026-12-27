# Symbols (page 24 of 42)
Previous: [SYMBOLS_p23.md](SYMBOLS_p23.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `jsl_first` | function | `src/json_lite.c:351` | `int jsl_first(const jsl_doc *d, int node)` |
| `jsl_free` | function | `src/json_lite.c:489` | `void jsl_free(jsl_doc *d)` |
| `jsl_get` | function | `src/json_lite.c:377` | `int jsl_get(const jsl_doc *d, int node, const char *key)` |
| `jsl_get_str` | function | `src/json_lite.c:389` | `const char *jsl_get_str(const jsl_doc *d, int node, const char *key)` |
| `jsl_key_at` | function | `src/json_lite.c:369` | `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len)` |
| `jsl_key_of` | function | `src/json_lite.c:362` | `const char *jsl_key_of(const jsl_doc *d, int child, size_t *len)` |
| `jsl_len` | function | `src/json_lite.c:338` | `size_t jsl_len(const jsl_doc *d, int node)` |
| `jsl_next` | function | `src/json_lite.c:357` | `int jsl_next(const jsl_doc *d, int child)` |
| `jsl_node` | struct | `src/json_lite.c:9` | `` |
| `jsl_num` | function | `src/json_lite.c:333` | `double jsl_num(const jsl_doc *d, int node)` |
| `jsl_parse` | function | `src/json_lite.c:302` | `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags)` |
| `jsl_quote` | function | `src/json_lite.c:479` | `char *jsl_quote(const char *s, size_t n, size_t *len)` |
| `jsl_root` | function | `src/json_lite.c:319` | `int jsl_root(const jsl_doc *d)` |
| `jsl_str` | function | `src/json_lite.c:326` | `const char *jsl_str(const jsl_doc *d, int node, size_t *len)` |
| `jsl_type_of` | function | `src/json_lite.c:321` | `jsl_type jsl_type_of(const jsl_doc *d, int node)` |
| `jsl_write` | function | `src/json_lite.c:438` | `char *jsl_write(const jsl_doc *d, int node, size_t *len)` |
| `lit` | function | `src/json_lite.c:211` | `static int lit(parser *p, const char *w)` |
| `new_node` | function | `src/json_lite.c:56` | `static int new_node(jsl_doc *d, jsl_type t, int parent)` |
| `parse_number` | function | `src/json_lite.c:179` | `static int parse_number(parser *p, double *out)` |
| `parse_string` | function | `src/json_lite.c:123` | `static int parse_string(parser *p, size_t *off, size_t *len)` |
| `parse_value` | function | `src/json_lite.c:219` | `static int parse_value(parser *p)` |
| `parser` | struct | `src/json_lite.c:28` | `` |
| `put_utf8` | function | `src/json_lite.c:91` | `static int put_utf8(jsl_doc *d, uint32_t cp)` |
| `skip_ws` | function | `src/json_lite.c:73` | `static void skip_ws(parser *p)` |
| `type` | type_alias | `src/json_lite.c:8` | `typedef struct jsl_node { jsl_type type;` |
| `wbuf` | struct | `src/json_lite.c:397` | `` |
| `wnum` | function | `src/json_lite.c:430` | `static void wnum(wbuf *w, double v)` |
| `wput` | function | `src/json_lite.c:399` | `static void wput(wbuf *w, const char *s, size_t len)` |
| `wstr` | function | `src/json_lite.c:408` | `static void wstr(wbuf *w, const char *s, size_t len)` |
| `F_LEAD` | macro | `src/line_break.c:169` | `#define F_LEAD` |
| `F_NUM` | macro | `src/line_break.c:168` | `#define F_NUM` |
| `F_RI_ODD` | macro | `src/line_break.c:166` | `#define F_RI_ODD` |
| `F_WIDE` | macro | `src/line_break.c:167` | `#define F_WIDE` |
| `F_ZWJ` | macro | `src/line_break.c:165` | `#define F_ZWJ` |
| `ascii_class` | function | `src/line_break.c:117` | `static int ascii_class(uint32_t c)` |
| `breaks` | function | `src/line_break.c:176` | `static int breaks(int before, int a, int b, int flags, uint32_t cp)` |
| `class_of` | function | `src/line_break.c:135` | `static int class_of(uint32_t c)` |
| `decode` | function | `src/line_break.c:148` | `static uint32_t decode(const char *s, size_t n, size_t i, size_t *len)` |
| `is_lead_vowel` | function | `src/line_break.c:172` | `static int is_lead_vowel(uint32_t c)` |
| `is_letter` | function | `src/line_break.c:173` | `static int is_letter(int c)` |
| `is_wide` | function | `src/line_break.c:171` | `static int is_wide(uint32_t c)` |
| `lbk_between` | function | `src/line_break.c:250` | `int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all)` |
| `lbk_init` | function | `src/line_break.c:211` | `void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all)` |
| `lbk_last` | function | `src/line_break.c:263` | `size_t lbk_last(const char *s, size_t n, int keep_all)` |
| `lbk_next` | function | `src/line_break.c:215` | `size_t lbk_next(lbk_iter *it)` |
| `lbk_range` | struct | `src/line_break.c:12` | `` |
| `lbk_soft_hyphen` | function | `src/line_break.c:271` | `int lbk_soft_hyphen(const char *s, size_t cut)` |
| `tail_from` | function | `src/line_break.c:242` | `static size_t tail_from(const char *s, size_t n, unsigned k)` |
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
| `composition_differs` | function | `src/link_sheets.c:84` | `static int composition_differs(const lks_entry *a, size_t na, const lks_entry *b, size_t nb)` |
| `dup_text` | function | `src/link_sheets.c:159` | `static char *dup_text(const char *text, size_t len)` |
| `entry_clear` | function | `src/link_sheets.c:46` | `static void entry_clear(lks_entry *e)` |
| `find_entry` | function | `src/link_sheets.c:74` | `static size_t find_entry(const lks_set *s, const lks_item *it, const unsigned char *used, size_t ...` |
| `has_token` | function | `src/link_sheets.c:24` | `static int has_token(const char *list, const char *want)` |
| `is_space` | function | `src/link_sheets.c:19` | `static int is_space(char c)` |
| `lks_applies` | function | `src/link_sheets.c:70` | `int lks_applies(const lks_entry *e)` |
| `lks_at` | function | `src/link_sheets.c:146` | `const lks_entry *lks_at(const lks_set *s, size_t i)` |
| `lks_classify` | function | `src/link_sheets.c:36` | `lks_kind lks_classify(const char *rel, const char *href, const char *as)` |
| `lks_count` | function | `src/link_sheets.c:144` | `size_t lks_count(const lks_set *s)` |
| `lks_deliver` | function | `src/link_sheets.c:168` | `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len)` |
| `lks_free` | function | `src/link_sheets.c:60` | `void lks_free(lks_set *s)` |
| `lks_keep_source` | function | `src/link_sheets.c:188` | `int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len)` |
| `lks_new` | function | `src/link_sheets.c:54` | `lks_set *lks_new(void)` |
| `lks_replace` | function | `src/link_sheets.c:199` | `int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len)` |
| `lks_set` | struct | `src/link_sheets.c:11` | `` |
| `lks_sync` | function | `src/link_sheets.c:96` | `int lks_sync(lks_set *s, const lks_item *items, size_t n)` |
| `lks_take_new` | function | `src/link_sheets.c:150` | `const lks_entry *lks_take_new(lks_set *s)` |
| `lower` | function | `src/link_sheets.c:17` | `static char lower(char c)` |
| `ready_sheet` | function | `src/link_sheets.c:182` | `static lks_entry *ready_sheet(lks_set *s, uint32_t id)` |
| `same_text` | function | `src/link_sheets.c:66` | `static int same_text(const char *a, const char *b)` |
| `LDS_HOST_MAX` | macro | `src/load_status.c:8` | `#define LDS_HOST_MAX` |
| `host_text` | function | `src/load_status.c:55` | `static size_t host_text(const char *url, char *out, size_t cap)` |
| `lds_alpha` | function | `src/load_status.c:47` | `double lds_alpha(const lds_state *st, uint64_t t_ms)` |
| `lds_step` | function | `src/load_status.c:18` | `double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_...` |
| `lds_text` | function | `src/load_status.c:81` | `size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap)` |
| `LS_ARGON2_M_KIB` | macro | `src/local_store.c:55` | `#define LS_ARGON2_M_KIB` |
| `LS_ARGON2_P` | macro | `src/local_store.c:58` | `#define LS_ARGON2_P` |
| `LS_ARGON2_PW_M_KIB` | macro | `src/local_store.c:57` | `#define LS_ARGON2_PW_M_KIB` |
| `LS_ARGON2_PW_T` | macro | `src/local_store.c:56` | `#define LS_ARGON2_PW_T` |
| `LS_ARGON2_T` | macro | `src/local_store.c:54` | `#define LS_ARGON2_T` |
| `LS_KDF_ARGON2ID` | macro | `src/local_store.c:50` | `#define LS_KDF_ARGON2ID` |
| `LS_KDF_ARGON2ID_PW` | macro | `src/local_store.c:51` | `#define LS_KDF_ARGON2ID_PW` |
| `LS_KDF_NONE` | macro | `src/local_store.c:49` | `#define LS_KDF_NONE` |
| `LS_VERSION` | macro | `src/local_store.c:48` | `#define LS_VERSION` |
| `OFF_AEAD` | macro | `src/local_store.c:63` | `#define OFF_AEAD` |
| `OFF_KDF` | macro | `src/local_store.c:64` | `#define OFF_KDF` |
| `OFF_MAGIC` | macro | `src/local_store.c:61` | `#define OFF_MAGIC` |
| `OFF_NONCE` | macro | `src/local_store.c:66` | `#define OFF_NONCE` |
| `OFF_SALT` | macro | `src/local_store.c:65` | `#define OFF_SALT` |
| `OFF_VERSION` | macro | `src/local_store.c:62` | `#define OFF_VERSION` |
| `OSSL_KDF_PARAM_ARGON2_LANES` | macro | `src/local_store.c:25` | `#define OSSL_KDF_PARAM_ARGON2_LANES` |
| `OSSL_KDF_PARAM_ARGON2_LANES` | macro | `src/local_store.c:39` | `#define OSSL_KDF_PARAM_ARGON2_LANES` |
| `OSSL_KDF_PARAM_ARGON2_MEMCOST` | macro | `src/local_store.c:28` | `#define OSSL_KDF_PARAM_ARGON2_MEMCOST` |
| `OSSL_KDF_PARAM_ARGON2_MEMCOST` | macro | `src/local_store.c:42` | `#define OSSL_KDF_PARAM_ARGON2_MEMCOST` |
| `OSSL_KDF_PARAM_THREADS` | macro | `src/local_store.c:31` | `#define OSSL_KDF_PARAM_THREADS` |
| `OSSL_KDF_PARAM_THREADS` | macro | `src/local_store.c:45` | `#define OSSL_KDF_PARAM_THREADS` |
| `_GNU_SOURCE` | macro | `src/local_store.c:13` | `#define _GNU_SOURCE` |
| `aead_decrypt` | function | `src/local_store.c:147` | `static ls_status aead_decrypt(const EVP_CIPHER *cipher, const uint8_t *key,                      ...` |
| `aead_encrypt` | function | `src/local_store.c:121` | `static ls_status aead_encrypt(const EVP_CIPHER *cipher, const uint8_t *key,                      ...` |
| `argon2id_derive` | function | `src/local_store.c:82` | `static ls_status argon2id_derive(uint8_t kdf_id, const uint8_t *pass, size_t pass_len,           ...` |
| `cipher_for` | function | `src/local_store.c:72` | `static const EVP_CIPHER *cipher_for(ls_aead aead)` |
| `decrypt_blob` | function | `src/local_store.c:212` | `static ls_status decrypt_blob(const uint8_t *key, const uint8_t *blob, size_t blob_len,          ...` |
| `ls_derive_key` | function | `src/local_store.c:112` | `ls_status ls_derive_key(const uint8_t *passphrase, size_t pass_len,                         const...` |
| `ls_free` | function | `src/local_store.c:308` | `void ls_free(uint8_t *buf, size_t len)` |
| `ls_open` | function | `src/local_store.c:256` | `ls_status ls_open(const uint8_t key[LS_KEY_LEN],                   const uint8_t *blob, size_t bl...` |
| `ls_open_passphrase` | function | `src/local_store.c:288` | `ls_status ls_open_passphrase(const uint8_t *passphrase, size_t pass_len,                         ...` |
| `ls_seal` | function | `src/local_store.c:243` | `ls_status ls_seal(const uint8_t key[LS_KEY_LEN], ls_aead aead,                   const uint8_t *p...` |
| `ls_seal_passphrase` | function | `src/local_store.c:267` | `ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len, ls_aead aead,           ...` |
| `seal_core` | function | `src/local_store.c:175` | `static ls_status seal_core(const uint8_t *key, ls_aead aead, uint8_t kdf_id,                     ...` |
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
| `mcv_audio` | function | `src/media_convert.c:71` | `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels)` |
| `mcv_pcm_bytes` | function | `src/media_convert.c:43` | `size_t mcv_pcm_bytes(int samples, int channels)` |
| `mcv_video` | function | `src/media_convert.c:26` | `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h)` |
| `mcv_video_bytes` | function | `src/media_convert.c:21` | `size_t mcv_video_bytes(int w, int h)` |
| `row_stride` | function | `src/media_convert.c:17` | `static size_t row_stride(int w)` |
| `sample` | function | `src/media_convert.c:56` | `static int16_t sample(const uint8_t *in, int fmt, size_t i)` |
| `to_s16` | function | `src/media_convert.c:48` | `static int16_t to_s16(float v)` |
| `_POSIX_C_SOURCE` | macro | `src/media_decoder.c:23` | `#define _POSIX_C_SOURCE` |
| `av_rescale_q` | function | `src/media_decoder.c:253` | `return av_rescale_q(f->pts, tb, (AVRational)` |
| `decode_segment` | function | `src/media_decoder.c:304` | `static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len)` |
| `decoder_close` | function | `src/media_decoder.c:151` | `static void decoder_close(decoder_ctx *dc)` |
| `decoder_confine` | function | `src/media_decoder.c:437` | `static int decoder_confine(void)` |
| `decoder_ctx` | struct | `src/media_decoder.c:124` | `` |
| `decoder_init` | function | `src/media_decoder.c:190` | `static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len)` |
| `drain` | function | `src/media_decoder.c:398` | `static void drain(decoder_ctx *dc)` |
| `dropped` | function | `src/media_decoder.c:389` | `* the codec in permanent EOF state: every segment after the first decoded * one was silently dropped ("plays a...` |
| `fd` | function | `src/media_decoder.c:540` | `* prevent the Wayland display fd (inherited from the parent) from * surviving the exec. An inherited Wayland fd...` |
| `frame_pts_us` | function | `src/media_decoder.c:251` | `static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback)` |
| `media_decoder_run` | function | `src/media_decoder.c:449` | `void media_decoder_run(int out_fd, int cmd_fd)` |
| `media_decoder_spawn` | function | `src/media_decoder.c:519` | `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd)` |
| `mem_close` | function | `src/media_decoder.c:89` | `static void mem_close(AVFormatContext **f)` |
| `mem_open` | function | `src/media_decoder.c:97` | `static AVFormatContext *mem_open(const uint8_t *data, size_t len)` |
| `mem_pb_free` | function | `src/media_decoder.c:81` | `static void mem_pb_free(AVIOContext *pb)` |
| `mem_read` | function | `src/media_decoder.c:58` | `static int mem_read(void *o, uint8_t *buf, int n)` |
| `mem_seek` | function | `src/media_decoder.c:68` | `static int64_t mem_seek(void *o, int64_t off, int whence)` |
| `mem_src` | struct | `src/media_decoder.c:56` | `` |
| `out_fd` | type_alias | `src/media_decoder.c:123` | `typedef struct decoder_ctx { int out_fd;` |
| `restart` | function | `src/media_decoder.c:418` | `static void restart(decoder_ctx *dc)` |
| `send_audio_frame` | function | `src/media_decoder.c:281` | `static void send_audio_frame(decoder_ctx *dc, int64_t pts_us)` |
| `send_error` | function | `src/media_decoder.c:46` | `static void send_error(int fd, const char *msg)` |
| `send_video_frame` | function | `src/media_decoder.c:263` | `static void send_video_frame(decoder_ctx *dc, int64_t pts_us)` |
| `shifted` | function | `src/media_decoder.c:257` | `static int64_t shifted(int64_t pts_us, int64_t by_us)` |
| `video_init` | function | `src/media_decoder.c:167` | `static int video_init(decoder_ctx *dc)` |
| `frame_bytes` | function | `src/media_frames.c:20` | `static size_t frame_bytes(uint32_t w, uint32_t h)` |
| `mf_admit` | function | `src/media_frames.c:22` | `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h)` |
| `mf_at` | function | `src/media_frames.c:40` | `int mf_at(const mf_set *s, int64_t t_us)` |
| `mf_free` | function | `src/media_frames.c:14` | `void mf_free(mf_set *s)` |
| `mf_init` | function | `src/media_frames.c:10` | `void mf_init(mf_set *s)` |
| `mf_push` | function | `src/media_frames.c:32` | `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb)` |
| `mf_read` | function | `src/media_frames.c:63` | `int mf_read(mf_io_fn rd, void *ctx, mf_set *out)` |
| `mf_write` | function | `src/media_frames.c:48` | `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s)` |
| `_GNU_SOURCE` | macro | `src/media_frames_run.c:6` | `#define _GNU_SOURCE` |
| `collect` | function | `src/media_frames_run.c:61` | `static void collect(int fd, mf_set *out, mpc_set *pcm, int64_t deadline)` |
| `mf_decode_media` | function | `src/media_frames_run.c:118` | `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out)` |
| `mpc_decode_media` | function | `src/media_frames_run.c:124` | `int mpc_decode_media(const uint8_t *bytes, size_t len, mpc_set *out)` |
| `now_ms` | function | `src/media_frames_run.c:21` | `static int64_t now_ms(void)` |
| `rd_until` | function | `src/media_frames_run.c:28` | `static int rd_until(int fd, void *dst, size_t n, int64_t deadline)` |
| `run_decoder` | function | `src/media_frames_run.c:99` | `static int run_decoder(const uint8_t *bytes, size_t len, mf_set *out, mpc_set *pcm, int64_t ms)` |
| `wr_all` | function | `src/media_frames_run.c:49` | `static int wr_all(int fd, const void *src, size_t n)` |
| `format_ok` | function | `src/media_pcm.c:17` | `static int format_ok(uint32_t rate, uint32_t ch, uint64_t bytes)` |
| `mpc_free` | function | `src/media_pcm.c:11` | `void mpc_free(mpc_set *s)` |
| `mpc_init` | function | `src/media_pcm.c:9` | `void mpc_init(mpc_set *s)` |
| `mpc_push` | function | `src/media_pcm.c:22` | `int mpc_push(mpc_set *s, uint32_t rate, uint32_t ch, const uint8_t *b, size_t n)` |
| `mpc_read` | function | `src/media_pcm.c:49` | `int mpc_read(mf_io_fn rd, void *ctx, mpc_set *out)` |
| `mpc_write` | function | `src/media_pcm.c:40` | `int mpc_write(mf_io_fn wr, void *ctx, const mpc_set *s)` |
| `be32` | function | `src/media_probe.c:10` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/media_probe.c:13` | `static uint64_t be64(const uint8_t *p)` |
| `boxes` | type_alias | `src/media_probe.c:14` | `typedef struct walk { int boxes;` |
| `ebml_float` | function | `src/media_probe.c:108` | `static double ebml_float(const uint8_t *p, size_t n)` |
| `ebml_uint` | function | `src/media_probe.c:102` | `static uint64_t ebml_uint(const uint8_t *p, size_t n)` |
| `is_mp4` | function | `src/media_probe.c:78` | `static int is_mp4(const uint8_t *d, size_t n)` |
| `mkv` | struct | `src/media_probe.c:114` | `` |
| `mkv_walk` | function | `src/media_probe.c:116` | `static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,                    ...` |
| `mp4_walk` | function | `src/media_probe.c:29` | `static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *tw, uint32_t *th,...` |
| `mpr_probe` | function | `src/media_probe.c:162` | `mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)` |
| `scale` | type_alias | `src/media_probe.c:113` | `typedef struct mkv { uint64_t scale;` |
| `set_dims` | function | `src/media_probe.c:20` | `static void set_dims(mpr_info *o, uint32_t w, uint32_t h)` |
| `set_duration` | function | `src/media_probe.c:17` | `static void set_duration(mpr_info *o, double d)` |
| `vint` | function | `src/media_probe.c:88` | `static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int *unknown)` |
| `walk` | struct | `src/media_probe.c:15` | `` |
| `OGG_PAGE` | macro | `src/media_probe_audio.c:40` | `#define OGG_PAGE` |
| `OGG_TAIL` | macro | `src/media_probe_audio.c:41` | `#define OGG_TAIL` |
| `adts` | function | `src/media_probe_audio.c:113` | `static double adts(const uint8_t *d, size_t n)` |
| `be32` | function | `src/media_probe_audio.c:9` | `static uint32_t be32(const uint8_t *p)` |
| `flac_info` | function | `src/media_probe_audio.c:32` | `static double flac_info(const uint8_t *p)` |
| `frame` | struct | `src/media_probe_audio.c:68` | `` |
| `le32` | function | `src/media_probe_audio.c:8` | `static uint32_t le32(const uint8_t *p)` |
| `le64` | function | `src/media_probe_audio.c:10` | `static uint64_t le64(const uint8_t *p)` |
| `mpeg` | function | `src/media_probe_audio.c:95` | `static double mpeg(const uint8_t *d, size_t n)` |
| `mpeg_frame` | function | `src/media_probe_audio.c:71` | `static int mpeg_frame(const uint8_t *p, frame *f)` |
| `mpra_probe` | function | `src/media_probe_audio.c:130` | `int mpra_probe(const uint8_t *d, size_t n, double *seconds)` |
| `ogg` | function | `src/media_probe_audio.c:43` | `static double ogg(const uint8_t *d, size_t n)` |
| `samples` | type_alias | `src/media_probe_audio.c:67` | `typedef struct frame { uint32_t rate, kbps, samples;` |
| `wav` | function | `src/media_probe_audio.c:14` | `static double wav(const uint8_t *d, size_t n)` |
| `anim_events` | function | `src/motion.c:177` | `static void anim_events(const cmo_css *c, int i, const mo_el *e, double now, mo_event_fn fn, void...` |
| `animations` | function | `src/motion.c:188` | `static void animations(const mo_state *s, const mo_state *old, const mo_el *o, mo_el *e, double n...` |
| `by_node` | function | `src/motion.c:44` | `static int by_node(const void *a, const void *b)` |
| `find` | function | `src/motion.c:49` | `static mo_el *find(const mo_state *s, int32_t node)` |
| `mo_el` | struct | `src/motion.c:16` | `` |
| `mo_frame` | function | `src/motion.c:252` | `int mo_frame(mo_state *s, double now)` |
| `mo_free` | function | `src/motion.c:42` | `void mo_free(mo_state *s)` |
| `mo_get` | function | `src/motion.c:258` | `const cmo_vals *mo_get(const mo_state *s, int32_t node)` |
| `mo_new` | function | `src/motion.c:33` | `mo_state *mo_new(void)` |
| `mo_reset` | function | `src/motion.c:35` | `void mo_reset(mo_state *s)` |
| `mo_run` | struct | `src/motion.c:10` | `` |
| `mo_state` | struct | `src/motion.c:27` | `` |
| `mo_update` | function | `src/motion.c:217` | `int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user)` |
| `progress` | function | `src/motion.c:58` | `static double progress(const mo_run *r, double now)` |
| `sample` | function | `src/motion.c:64` | `static uint32_t sample(const mo_state *s, const mo_el *e, double now, cmo_vals *out, int *moving)` |
| `spec` | type_alias | `src/motion.c:15` | `typedef struct mo_el { int32_t node, spec;` |
| `to` | type_alias | `src/motion.c:9` | `typedef struct mo_run { /* one group on its way */ cmo_vals from, to;` |
| `trans_events` | function | `src/motion.c:124` | `static void trans_events(int32_t node, uint32_t bit, double dur, double delay, mo_event_fn fn, vo...` |
| `trans_of` | function | `src/motion.c:111` | `static int trans_of(const cmo_css *c, uint32_t bit, double *dur, double *delay, cmo_ease *ease)` |
| `transitions` | function | `src/motion.c:131` | `static void transitions(const mo_state *s, const mo_el *o, mo_el *e, double now, mo_event_fn fn, ...` |
| `DELTA_FLAGS` | macro | `src/mp4_remux.c:10` | `#define DELTA_FLAGS` |
| `KEY_FLAGS` | macro | `src/mp4_remux.c:9` | `#define KEY_FLAGS` |
| `TFHD_BASE_IS_MOOF` | macro | `src/mp4_remux.c:13` | `#define TFHD_BASE_IS_MOOF` |
| `TRUN_FLAGS` | macro | `src/mp4_remux.c:11` | `#define TRUN_FLAGS` |
| `TRUN_REC` | macro | `src/mp4_remux.c:12` | `#define TRUN_REC` |
| `be32` | function | `src/mp4_remux.c:15` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/mp4_remux.c:18` | `static uint64_t be64(const uint8_t *p)` |
| `box` | struct | `src/mp4_remux.c:21` | `` |
| `box_at` | function | `src/mp4_remux.c:26` | `static int box_at(span s, box *b)` |
| `close_box` | function | `src/mp4_remux.c:206` | `static void close_box(sink *o, size_t at)` |
| `copy_trak` | function | `src/mp4_remux.c:220` | `static void copy_trak(sink *o, span s, int depth)` |
| `edit_shift` | function | `src/mp4_remux.c:75` | `static int64_t edit_shift(span trak)` |
| `find` | function | `src/mp4_remux.c:44` | `static int find(span s, const char *t, box *b)` |
| `fragment` | function | `src/mp4_remux.c:263` | `static void fragment(sink *o, const uint8_t *d, const track *t, uint32_t from, uint32_t to, uint3...` |
| `header` | function | `src/mp4_remux.c:245` | `static void header(sink *o, span moov, const track *t)` |
| `is` | function | `src/mp4_remux.c:23` | `static int is(const box *b, const char *t)` |
| `keys` | function | `src/mp4_remux.c:130` | `static int keys(track *t)` |
| `mrx_track` | function | `src/mp4_remux.c:305` | `mrx_status mrx_track(const uint8_t *d, size_t n, mrx_kind kind, uint8_t **out, size_t *out_len)` |
| `off` | type_alias | `src/mp4_remux.c:63` | `typedef struct sample { size_t off;` |
| `open_box` | function | `src/mp4_remux.c:200` | `static size_t open_box(sink *o, const char *t)` |
| `places` | function | `src/mp4_remux.c:148` | `static int places(track *t, size_t file)` |
| `put` | function | `src/mp4_remux.c:191` | `static void put(sink *o, const void *src, size_t n)` |
| `put32` | function | `src/mp4_remux.c:198` | `static void put32(sink *o, uint32_t v)` |
| `room` | function | `src/mp4_remux.c:177` | `static uint8_t *room(sink *o, size_t n)` |
| `sample` | struct | `src/mp4_remux.c:64` | `` |
| `sample_table` | function | `src/mp4_remux.c:294` | `static mrx_status sample_table(track *t, size_t file)` |
| `set32` | function | `src/mp4_remux.c:195` | `static void set32(uint8_t *p, uint32_t v)` |
| `sink` | struct | `src/mp4_remux.c:175` | `` |
| `span` | struct | `src/mp4_remux.c:20` | `` |
| `table` | function | `src/mp4_remux.c:54` | `static int table(span stbl, const char *t, size_t head, size_t rec, const uint8_t **at, uint32_t ...` |
| `times` | function | `src/mp4_remux.c:108` | `static int times(track *t)` |
| `track` | struct | `src/mp4_remux.c:66` | `` |
| `track_open` | function | `src/mp4_remux.c:87` | `static int track_open(const box *trak, mrx_kind kind, track *t)` |
| `trak` | type_alias | `src/mp4_remux.c:65` | `typedef struct track { box trak;` |
| `words` | function | `src/mp4_remux.c:212` | `static void words(sink *o, const char *t, const uint32_t *w, size_t n)` |
| `AUDIO_LEAD_US` | macro | `src/mse_player.c:25` | `#define AUDIO_LEAD_US` |
| `GET` | macro | `src/mse_player.c:300` | `#define GET(v)` |
| `MAX_PCM` | macro | `src/mse_player.c:28` | `#define MAX_PCM` |
| `MAX_PIC_BYTES` | macro | `src/mse_player.c:29` | `#define MAX_PIC_BYTES` |
| `PICS` | macro | `src/mse_player.c:24` | `#define PICS` |
| `POLL_MS` | macro | `src/mse_player.c:27` | `#define POLL_MS` |
| `RESUME_US` | macro | `src/mse_player.c:26` | `#define RESUME_US` |
| `_GNU_SOURCE` | macro | `src/mse_player.c:9` | `#define _GNU_SOURCE` |
| `data_end` | function | `src/mse_player.c:102` | `static int64_t data_end(const player *p, int64_t pos)` |
| `feeder_main` | function | `src/mse_player.c:184` | `static void *feeder_main(void *arg)` |
| `msp_advance` | function | `src/mse_player.c:516` | `int msp_advance(msp_hub *h)` |
| `msp_get_state` | function | `src/mse_player.c:576` | `msp_state msp_get_state(msp_hub *h, int node)` |
| `msp_hub` | struct | `src/mse_player.c:65` | `` |
| `msp_lock_frame` | function | `src/mse_player.c:556` | `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px)` |
| `msp_new` | function | `src/mse_player.c:607` | `msp_hub *msp_new(int audio)` |
| `msp_next_ms` | function | `src/mse_player.c:532` | `int msp_next_ms(msp_hub *h)` |
| `msp_ref` | function | `src/mse_player.c:622` | `msp_hub *msp_ref(msp_hub *h)` |
| `msp_request` | function | `src/mse_player.c:504` | `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep)` |
| `msp_size_serial` | function | `src/mse_player.c:597` | `unsigned msp_size_serial(msp_hub *h)` |
| `msp_stop` | function | `src/mse_player.c:640` | `void msp_stop(msp_hub *h)` |
| `msp_unlock_frame` | function | `src/mse_player.c:605` | `void msp_unlock_frame(msp_hub *h)` |
| `msp_unref` | function | `src/mse_player.c:647` | `void msp_unref(msp_hub *h)` |
| `msp_video_size` | function | `src/mse_player.c:570` | `int msp_video_size(msp_hub *h, int node, int *w, int *h_px)` |
| `now_ns` | function | `src/mse_player.c:76` | `static uint64_t now_ns(void)` |
| `pic` | struct | `src/mse_player.c:31` | `` |
| `pic_free` | function | `src/mse_player.c:129` | `static void pic_free(pic *c)` |
| `play_pcm` | function | `src/mse_player.c:252` | `static void play_pcm(track *k, int64_t pts, uint8_t *b, size_t len, int rate, int ch)` |
| `player` | type_alias | `src/mse_player.c:32` | `typedef struct player player;` |
| `player` | struct | `src/mse_player.c:53` | `` |
| `player_close` | function | `src/mse_player.c:410` | `static void player_close(player *p)` |
| `player_open` | function | `src/mse_player.c:425` | `static void player_open(player *p, int node)` |
| `pts` | type_alias | `src/mse_player.c:30` | `typedef struct pic { int64_t pts;` |
| `put` | function | `src/mse_player.c:180` | `static int put(int fd, uint8_t cmd, const void *p, size_t n)` |
| `queue_pic` | function | `src/mse_player.c:284` | `static void queue_pic(track *k, pic c)` |
| `queue_pic` | function | `src/mse_player.c:316` | `queue_pic(k, (pic)` |
| `raw_pos` | function | `src/mse_player.c:84` | `static int64_t raw_pos(const player *p, uint64_t t)` |
| `read_msg` | function | `src/mse_player.c:303` | `static int read_msg(track *k)` |
| `reader_main` | function | `src/mse_player.c:342` | `static void *reader_main(void *arg)` |
| `run` | function | `src/mse_player.c:93` | `static void run(player *p, int on, uint64_t t)` |
| `scale_pcm` | function | `src/mse_player.c:241` | `static void scale_pcm(uint8_t *b, size_t len, int volume)` |
| `seek` | function | `src/mse_player.c:400` | `static void seek(player *p, int64_t us)` |
| `serve` | function | `src/mse_player.c:445` | `static void serve(msp_hub *h, const mw_req *q, mw_rep *rep)` |
| `set_pos` | function | `src/mse_player.c:91` | `static void set_pos(player *p, int64_t us, uint64_t t)` |
| `show` | function | `src/mse_player.c:131` | `static void show(player *p, track *k)` |
| `step` | function | `src/mse_player.c:141` | `static void step(player *p, uint64_t t)` |
| `stop_locked` | function | `src/mse_player.c:631` | `static void stop_locked(msp_hub *h)` |
| `store` | function | `src/mse_player.c:432` | `static int store(player *p, track *k, const mw_req *q)` |
| `track` | struct | `src/mse_player.c:34` | `` |
| `track_down` | function | `src/mse_player.c:354` | `static void track_down(track *k)` |
| `track_up` | function | `src/mse_player.c:376` | `static void track_up(track *k, int64_t from_us)` |
| `tracks_ready` | function | `src/mse_player.c:123` | `static int tracks_ready(const player *p)` |
| `wait_ms` | function | `src/mse_player.c:172` | `static void wait_ms(msp_hub *h, int ms)` |
| `copy` | function | `src/mse_store.c:23` | `static uint8_t *copy(const uint8_t *d, size_t len)` |
| `drop` | function | `src/mse_store.c:55` | `static void drop(mst_store *s, size_t from, size_t to)` |
| `free_init_slot` | function | `src/mse_store.c:30` | `static long free_init_slot(const mst_store *s)` |
| `lower` | function | `src/mse_store.c:63` | `static size_t lower(const mst_store *s, int64_t t)` |
| `mst_add` | function | `src/mse_store.c:72` | `mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,            ...` |
| `mst_close` | function | `src/mse_store.c:15` | `void mst_close(mst_store *s)` |
| `mst_find` | function | `src/mse_store.c:121` | `long mst_find(const mst_store *s, int64_t t_us)` |
| `mst_open` | function | `src/mse_store.c:9` | `void mst_open(mst_store *s, size_t max_bytes)` |
| `mst_ranges` | function | `src/mse_store.c:130` | `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max)` |
| `mst_remove` | function | `src/mse_store.c:114` | `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us)` |
| `mst_set_file` | function | `src/mse_store.c:98` | `mst_status mst_set_file(mst_store *s, int64_t end_us, const uint8_t *d, size_t len)` |
| `mst_set_init` | function | `src/mse_store.c:40` | `mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len)` |
| `MOVE` | macro | `src/mse_wire.c:32` | `#define MOVE(io, ctx, f)` |
| `head` | function | `src/mse_wire.c:34` | `static int head(mw_io io, void *ctx, mw_req *q)` |
| `mw_read_rep` | function | `src/mse_wire.c:76` | `int mw_read_rep(mw_io r, void *ctx, mw_rep *p)` |
| `mw_read_req` | function | `src/mse_wire.c:46` | `int mw_read_req(mw_io r, void *ctx, mw_req *q)` |
| `mw_req_ok` | function | `src/mse_wire.c:11` | `int mw_req_ok(const mw_req *q)` |
| `mw_write_rep` | function | `src/mse_wire.c:69` | `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p)` |
| `mw_write_req` | function | `src/mse_wire.c:39` | `int mw_write_req(mw_io w, void *ctx, const mw_req *q)` |
| `rep_head` | function | `src/mse_wire.c:64` | `static int rep_head(mw_io io, void *ctx, mw_rep *p)` |
| `rep_ok` | function | `src/mse_wire.c:58` | `static int rep_ok(const mw_rep *p)` |
| `time_ok` | function | `src/mse_wire.c:9` | `static int time_ok(int64_t t)` |
| `find` | function | `src/msg_port.c:13` | `static mp_chan *find(mp_table *t, uint64_t gid)` |
| `mp_close` | function | `src/msg_port.c:47` | `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side)` |
| `mp_gone` | function | `src/msg_port.c:53` | `void mp_gone(mp_table *t, uint32_t uid)` |
| `mp_init` | function | `src/msg_port.c:9` | `void mp_init(mp_table *t)` |
| `mp_parse` | function | `src/msg_port.c:60` | `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap)` |
| `mp_route` | function | `src/msg_port.c:39` | `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest)` |
| `mp_transfer` | function | `src/msg_port.c:23` | `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side)` |
| `ok_ref` | function | `src/msg_port.c:19` | `static int ok_ref(uint64_t gid, int side)` |
| `nt_cancel` | function | `src/nav_token.c:43` | `void nt_cancel(nt_token *t)` |
| `nt_cancelled` | function | `src/nav_token.c:47` | `int nt_cancelled(const nt_token *t)` |
| `nt_foreground` | function | `src/nav_token.c:56` | `int nt_foreground(const nt_token *t)` |
| `nt_id` | function | `src/nav_token.c:76` | `uint64_t nt_id(const nt_token *t)` |
| `nt_new` | function | `src/nav_token.c:18` | `nt_token *nt_new(void)` |
| `nt_progress` | function | `src/nav_token.c:68` | `int nt_progress(const nt_token *ct, int64_t *now, int64_t *total)` |
| `nt_ref` | function | `src/nav_token.c:31` | `nt_token *nt_ref(nt_token *t)` |
| `nt_route` | function | `src/nav_token.c:78` | `nt_route_kind nt_route(const nt_token *job, const nt_token *active, nt_token *const *parked,     ...` |
| `nt_set_foreground` | function | `src/nav_token.c:52` | `void nt_set_foreground(nt_token *t, int on)` |
| `nt_set_progress` | function | `src/nav_token.c:61` | `void nt_set_progress(nt_token *t, int phase, int64_t now, int64_t total)` |
| `nt_token` | struct | `src/nav_token.c:7` | `` |
| `nt_unref` | function | `src/nav_token.c:36` | `void nt_unref(nt_token **tp)` |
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
| `LL_FS_BASE` | macro | `src/os_sandbox.c:384` | `#define LL_FS_BASE` |
| `OS_ALLOWED_N` | macro | `src/os_sandbox.c:66` | `#define OS_ALLOWED_N` |
| `OS_HELPER_DENIED_N` | macro | `src/os_sandbox.c:304` | `#define OS_HELPER_DENIED_N` |
| `OS_SECCOMP_ARCH` | macro | `src/os_sandbox.c:199` | `#  define OS_SECCOMP_ARCH` |
| `OS_SECCOMP_ARCH` | macro | `src/os_sandbox.c:201` | `#  define OS_SECCOMP_ARCH` |
| `OS_SOFT_OPEN_N` | macro | `src/os_sandbox.c:76` | `#define OS_SOFT_OPEN_N` |
| `OS_UNDER_ASAN` | macro | `src/os_sandbox.c:121` | `#define OS_UNDER_ASAN` |
| `_GNU_SOURCE` | macro | `src/os_sandbox.c:13` | `#define _GNU_SOURCE` |
| `__has_feature` | macro | `src/os_sandbox.c:118` | `#define __has_feature(x)` |
| `excluded` | function | `src/os_sandbox.c:144` | `* intentionally excluded (they need /proc remounting and a post-unshare fork). */ int os_namespac...` |
| `fields` | function | `src/os_sandbox.c:444` | `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...` |
| `harden_filter` | function | `src/os_sandbox.c:204` | `static os_status harden_filter(os_violation action, int soft_open)` |
| `headroom` | function | `src/os_sandbox.c:271` | `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));` |
| `ll_add_rule` | function | `src/os_sandbox.c:374` | `static long ll_add_rule(int fd, enum landlock_rule_type type,                         const void ...` |
| `ll_create_ruleset` | function | `src/os_sandbox.c:369` | `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,                          ...` |
| `ll_file_access` | function | `src/os_sandbox.c:415` | `static uint64_t ll_file_access(uint64_t handled)` |
| `ll_handled` | function | `src/os_sandbox.c:395` | `static uint64_t ll_handled(int abi)` |
| `ll_read_access` | function | `src/os_sandbox.c:409` | `static uint64_t ll_read_access(uint64_t handled)` |
| `ll_restrict_self` | function | `src/os_sandbox.c:379` | `static long ll_restrict_self(int fd, uint32_t flags)` |
| `number` | function | `src/os_sandbox.c:216` | `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD \| BPF_W \|...` |
| `os_cap_memory` | function | `src/os_sandbox.c:125` | `os_status os_cap_memory(size_t bytes)` |
| `os_cap_memory` | function | `src/os_sandbox.c:167` | `os_status os_cap_memory(size_t bytes)` |
| `os_decoder_soft_denies` | function | `src/os_sandbox.c:78` | `int os_decoder_soft_denies(long syscall_nr)` |
| `os_harden` | function | `src/os_sandbox.c:169` | `os_status os_harden(os_violation action)` |
| `os_harden` | function | `src/os_sandbox.c:284` | `os_status os_harden(os_violation action)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:170` | `os_status os_harden_decoder(void)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:286` | `os_status os_harden_decoder(void)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:351` | `os_status os_harden_decoder(void)` |
| `os_helper_denies` | function | `src/os_sandbox.c:174` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_denies` | function | `src/os_sandbox.c:306` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_denies` | function | `src/os_sandbox.c:344` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_harden` | function | `src/os_sandbox.c:175` | `os_status os_helper_harden(void)` |
| `os_helper_harden` | function | `src/os_sandbox.c:312` | `os_status os_helper_harden(void)` |
| `os_helper_harden` | function | `src/os_sandbox.c:345` | `os_status os_helper_harden(void)` |
| `os_is_helper_image` | function | `src/os_sandbox.c:486` | `int os_is_helper_image(void)` |
| `os_is_helper_image` | function | `src/os_sandbox.c:495` | `int os_is_helper_image(void)` |
| `os_isolate_namespaces` | function | `src/os_sandbox.c:149` | `os_status os_isolate_namespaces(void)` |
| `os_isolate_namespaces` | function | `src/os_sandbox.c:173` | `os_status os_isolate_namespaces(void)` |
| `os_landlock_abi` | function | `src/os_sandbox.c:426` | `int os_landlock_abi(void)` |
| `os_landlock_abi` | function | `src/os_sandbox.c:475` | `int os_landlock_abi(void)` |
| `os_landlock_restrict` | function | `src/os_sandbox.c:432` | `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)` |
| `os_landlock_restrict` | function | `src/os_sandbox.c:476` | `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)` |
| `os_namespace_flags` | function | `src/os_sandbox.c:172` | `int os_namespace_flags(void)` |
| `os_no_dump` | function | `src/os_sandbox.c:107` | `os_status os_no_dump(void)` |
| `os_no_dump` | function | `src/os_sandbox.c:166` | `os_status os_no_dump(void)` |
| `os_policy_allows` | function | `src/os_sandbox.c:84` | `int os_policy_allows(long syscall_nr)` |
| `os_policy_allows` | function | `src/os_sandbox.c:161` | `int os_policy_allows(long syscall_nr)` |
| `os_policy_size` | function | `src/os_sandbox.c:91` | `size_t os_policy_size(void)` |
| `os_policy_size` | function | `src/os_sandbox.c:162` | `size_t os_policy_size(void)` |
| `os_prot_allowed` | function | `src/os_sandbox.c:97` | `int os_prot_allowed(long syscall_nr, unsigned long prot)` |
| `os_prot_allowed` | function | `src/os_sandbox.c:163` | `int os_prot_allowed(long syscall_nr, unsigned long prot)` |
| `x86_64` | function | `src/os_sandbox.c:8` | `*  * The filter rejects any architecture other than x86_64 (ABI-confusion  * defence), allows the...` |
| `PGL_CSS_MAX_BYTES` | macro | `src/page_load.c:20` | `#define PGL_CSS_MAX_BYTES` |
| `PGL_CSS_MAX_SHEETS` | macro | `src/page_load.c:19` | `#define PGL_CSS_MAX_SHEETS` |
| `PGL_FONTS_MAX` | macro | `src/page_load.c:21` | `#define PGL_FONTS_MAX` |
| `_GNU_SOURCE` | macro | `src/page_load.c:4` | `#define _GNU_SOURCE` |
| `css_keep` | function | `src/page_load.c:42` | `static int css_keep(pgl_css *c, const char *abs, const char *body, size_t len)` |
| `css_sink` | function | `src/page_load.c:68` | `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)` |
| `dup_n` | function | `src/page_load.c:23` | `static char *dup_n(const char *s, size_t n)` |
| `fetch_keep` | function | `src/page_load.c:150` | `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` |
| `fetch_kept` | function | `src/page_load.c:165` | `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` |
| `fetch_probe` | function | `src/page_load.c:180` | `static int fetch_probe(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` |
| `font_probe` | struct | `src/page_load.c:179` | `` |
| `pgl_css_free` | function | `src/page_load.c:32` | `void pgl_css_free(pgl_css *c)` |
| `pgl_fonts` | struct | `src/page_load.c:114` | `` |
| `pgl_fonts_apply` | function | `src/page_load.c:219` | `int pgl_fonts_apply(pgl_fonts *f)` |
| `pgl_fonts_free` | function | `src/page_load.c:226` | `void pgl_fonts_free(pgl_fonts *f)` |
| `pgl_fonts_more` | function | `src/page_load.c:187` | `pgl_fonts *pgl_fonts_more(const pgl_fonts *prev, const char *css, size_t len, const char *url,   ...` |
| `pgl_fonts_new` | function | `src/page_load.c:126` | `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,       ...` |
| `pgl_fonts_run` | function | `src/page_load.c:214` | `void pgl_fonts_run(pgl_fonts *f)` |
| `pgl_fonts_url` | function | `src/page_load.c:224` | `const char *pgl_fonts_url(const pgl_fonts *f)` |
| `pgl_run` | function | `src/page_load.c:88` | `void pgl_run(pgl_load *l)` |
| `PM_QUOTE` | macro | `src/page_menu.c:8` | `#define PM_QUOTE` |
| `add` | function | `src/page_menu.c:15` | `static pm_row *add(build *b, pm_action a, const char *label, const char *keys, int enabled)` |
| `add_extension` | function | `src/page_menu.c:38` | `static void add_extension(build *b, const pm_ext *x)` |
| `build` | struct | `src/page_menu.c:10` | `` |
| `height_of` | function | `src/page_menu.c:12` | `static double height_of(pm_action a, double row_h)` |
| `pm_build` | function | `src/page_menu.c:57` | `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap)` |
| `pm_place` | function | `src/page_menu.c:112` | `void pm_place(double px, double py, double w, const pm_row *rows, size_t n,               double ...` |
| `pm_row_at` | function | `src/page_menu.c:138` | `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y)` |
| `pm_row_y` | function | `src/page_menu.c:130` | `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i)` |
| `pm_step` | function | `src/page_menu.c:149` | `int pm_step(const pm_row *rows, size_t n, int from, int dir)` |
| `pm_takes` | function | `src/page_menu.c:136` | `int pm_takes(const pm_row *r)` |
| `quote` | function | `src/page_menu.c:29` | `static void quote(const char *s, char *out, size_t cap)` |
| `_POSIX_C_SOURCE` | macro | `src/page_view.c:7` | `#define _POSIX_C_SOURCE` |
| `adopted_tail` | function | `src/page_view.c:1645` | `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)` |
| `annotate_replaced_run` | function | `src/page_view.c:1530` | `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,                                   p...` |
| `append_after` | function | `src/page_view.c:1660` | `static void append_after(char **text, size_t *len, const char *tail, size_t tl)` |
| `append_hidden_controls` | function | `src/page_view.c:1756` | `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,       ...` |
| `append_style_sheet` | function | `src/page_view.c:1320` | `static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` |
| `append_style_text` | function | `src/page_view.c:1289` | `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` |
| `bg_from_inline` | function | `src/page_view.c:1728` | `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,                         ...` |

Next: [SYMBOLS_p25.md](SYMBOLS_p25.md)
