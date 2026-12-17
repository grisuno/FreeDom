# API (page 15 of 20)
Previous: [API_p14.md](API_p14.md)

## src/js_webgl.c
Depends on: `include/gl_wire.h`, `include/js_webgl.h`, `src/js_native_internal.h`, `src/js_webgl_consts.h`
- `jgl_finalizer` (function) `src/js_webgl.c:26` `static void jgl_finalizer(JSRuntime *rt, JSValue val)`
- `st_of` (function) `src/js_webgl.c:35` `static jgl_state *st_of(JSValueConst v)`
- `stream_of` (function) `src/js_webgl.c:37` `static jgl_stream *stream_of(JSContext *ctx, jgl_state *st, JSValueConst id)`
- `n_create` (function) `src/js_webgl.c:44` `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- for (uint32_t i = 0; i < GLW_MAX_CONTEXTS; ++i) free(st->s[i].b); free(st); } static JSClassDef JGL_CLASS = {...
- `blob_of` (function) `src/js_webgl.c:61` `static int blob_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n, const char **tmp)` -- The bytes of a blob argument: undefined/null = none, a string = its UTF-8, an ArrayBuffer or a typed array view =...
- `n_op` (function) `src/js_webgl.c:88` `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- N.op(id, op, [args], blob) -> 0, or the glw_status that refused the record (nothing kept).
- `n_size` (function) `src/js_webgl.c:130` `static JSValue n_size(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `jgl_install` (function) `src/js_webgl.c:479` `jd_status jgl_install(js_context *ctx, jgl_exec_fn exec, void *user)`

## src/json_lite.c
Depends on: `include/json_lite.h`
- `grow` (function) `src/json_lite.c:35` `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)`
- `arena_put` (function) `src/json_lite.c:48` `static int arena_put(jsl_doc *d, const char *b, size_t len)`
- `new_node` (function) `src/json_lite.c:56` `static int new_node(jsl_doc *d, jsl_type t, int parent)`
- `skip_ws` (function) `src/json_lite.c:73` `static void skip_ws(parser *p)`
- `put_utf8` (function) `src/json_lite.c:91` `static int put_utf8(jsl_doc *d, uint32_t cp)`
- `hex4` (function) `src/json_lite.c:106` `static int hex4(parser *p, uint32_t *out)`
- `parse_string` (function) `src/json_lite.c:123` `static int parse_string(parser *p, size_t *off, size_t *len)` -- for (int k = 0; k < 4; ++k) { char c = p->s[p->i + (size_t)k]; v <<= 4; if (c >= '0' && c <= '9') v |= (uint32_t)(c...
- `parse_number` (function) `src/json_lite.c:179` `static int parse_number(parser *p, double *out)`
- `lit` (function) `src/json_lite.c:211` `static int lit(parser *p, const char *w)`
- `parse_value` (function) `src/json_lite.c:219` `static int parse_value(parser *p)` -- memcpy(buf, p->s + st, len); buf[len] = '\0'; out = strtod(buf, NULL); return 0; } static int lit(parser *p, const...
- `jsl_parse` (function) `src/json_lite.c:302` `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags)`
- `at` (function) `src/json_lite.c:314` `static const jsl_node *at(const jsl_doc *d, int node)`
- `jsl_root` (function) `src/json_lite.c:319` `int jsl_root(const jsl_doc *d)`
- `jsl_type_of` (function) `src/json_lite.c:321` `jsl_type jsl_type_of(const jsl_doc *d, int node)`
- `jsl_str` (function) `src/json_lite.c:326` `const char *jsl_str(const jsl_doc *d, int node, size_t *len)`
- `jsl_num` (function) `src/json_lite.c:333` `double jsl_num(const jsl_doc *d, int node)`
- `jsl_len` (function) `src/json_lite.c:338` `size_t jsl_len(const jsl_doc *d, int node)`
- `jsl_at` (function) `src/json_lite.c:343` `int jsl_at(const jsl_doc *d, int node, size_t i)`
- `jsl_first` (function) `src/json_lite.c:351` `int jsl_first(const jsl_doc *d, int node)`
- `jsl_next` (function) `src/json_lite.c:357` `int jsl_next(const jsl_doc *d, int child)`
- `jsl_key_at` (function) `src/json_lite.c:362` `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len)`
- `jsl_get` (function) `src/json_lite.c:370` `int jsl_get(const jsl_doc *d, int node, const char *key)`
- `jsl_get_str` (function) `src/json_lite.c:382` `const char *jsl_get_str(const jsl_doc *d, int node, const char *key)`
- `wput` (function) `src/json_lite.c:392` `static void wput(wbuf *w, const char *s, size_t len)`
- `wstr` (function) `src/json_lite.c:401` `static void wstr(wbuf *w, const char *s, size_t len)`
- `wnum` (function) `src/json_lite.c:423` `static void wnum(wbuf *w, double v)`
- `jsl_write` (function) `src/json_lite.c:431` `char *jsl_write(const jsl_doc *d, int node, size_t *len)`
- `jsl_free` (function) `src/json_lite.c:472` `void jsl_free(jsl_doc *d)`

## src/link_nav.c
Depends on: `include/link_nav.h`, `include/url.h`
- `clean_href` (function) `src/link_nav.c:19` `static int clean_href(const char *href, char *out, size_t outsz)` -- Removes tab/newline/CR anywhere and trims leading/trailing spaces, in place * into out.
- `ci_prefix` (function) `src/link_nav.c:38` `static int ci_prefix(const char *s, const char *prefix)` -- if (o + 1 >= outsz) return -1; out[o++] = (char)c; } out[o] = '\0'; size_t start = 0; while (out[start] == ' ')...
- `classify_block` (function) `src/link_nav.c:62` `static ln_block_reason classify_block(const char *ref)` -- Splits the fragment (everything after the first '#') out of ref: copies the fragment id (without '#') into frag...
- `file_dir_len` (function) `src/link_nav.c:69` `static size_t file_dir_len(const char *base)` -- const char *f = hash + 1; size_t fl = strlen(f); if (fl + 1 <= fragsz) memcpy(frag, f, fl + 1); hash = '\0'; } /*...
- `last_seg_is_dotdot` (function) `src/link_nav.c:79` `static int last_seg_is_dotdot(const char *body, size_t blen)` -- return LN_BLOCK_UNSUPPORTED; } /* Length of base up to and including the last '/'; 0 when base has no '/'. static...
- `append_seg` (function) `src/link_nav.c:86` `static int append_seg(char *body, size_t bodysz, size_t *blen,
                      const char *...` -- for (size_t i = 0; base[i] != '\0'; ++i) { if (base[i] == '/') { last = i; found = 1; } } return found ? last + 1...
- `pop_seg` (function) `src/link_nav.c:98` `static void pop_seg(char *body, size_t *blen)` -- /* Appends seg to body (with a '/' separator when non-empty).
- `resolve_file` (function) `src/link_nav.c:149` `static int resolve_file(const char *base, const char *ref, char *out, size_t outsz)` -- Resolves a local file reference (relative or absolute path) against base into * out.
- `ln_resolve` (function) `src/link_nav.c:172` `ln_status ln_resolve(const char *base, const char *href, ln_result *out)`
- `ln_block_reason_text` (function) `src/link_nav.c:241` `const char *ln_block_reason_text(ln_block_reason reason)`

## src/link_preview.c
Depends on: `include/link_nav.h`, `include/link_preview.h`
- `put_raw` (function) `src/link_preview.c:17` `static void put_raw(lp_sink *s, const char *src, size_t n)`
- `put_escaped` (function) `src/link_preview.c:22` `static void put_escaped(lp_sink *s, const char *src, size_t n)`
- `host_span` (function) `src/link_preview.c:37` `static void host_span(const char *s, size_t n, size_t *off, size_t *len)` -- static const char hex[] = "0123456789ABCDEF"; for (size_t i = 0; i < n; ++i) { unsigned char c = (unsigned...
- `fit` (function) `src/link_preview.c:64` `static void fit(const char *s, size_t n, size_t hoff, size_t hlen, lp_preview *out)` -- Copies s[0..n) into out->text, eliding the middle of the path when it does not fit * and keeping scheme + host (+...
- `frag_free_len` (function) `src/link_preview.c:100` `static size_t frag_free_len(const char *base)`
- `lp_describe` (function) `src/link_preview.c:105` `lp_status lp_describe(const char *base, const char *href, lp_preview *out)`

## src/link_sheets.c
Depends on: `include/link_sheets.h`
- `lower` (function) `src/link_sheets.c:17` `static char lower(char c)`
- `is_space` (function) `src/link_sheets.c:19` `static int is_space(char c)`
- `has_token` (function) `src/link_sheets.c:24` `static int has_token(const char *list, const char *want)` -- struct lks_set { lks_entry e[LKS_MAX]; size_t    n; uint32_t  next_id; }; static char lower(char c) { return (c >=...
- `lks_classify` (function) `src/link_sheets.c:36` `lks_kind lks_classify(const char *rel, const char *href, const char *as)`
- `entry_clear` (function) `src/link_sheets.c:46` `static void entry_clear(lks_entry *e)`
- `lks_new` (function) `src/link_sheets.c:53` `lks_set *lks_new(void)`
- `lks_free` (function) `src/link_sheets.c:59` `void lks_free(lks_set *s)`
- `same_text` (function) `src/link_sheets.c:65` `static int same_text(const char *a, const char *b)`
- `lks_applies` (function) `src/link_sheets.c:69` `int lks_applies(const lks_entry *e)`
- `find_entry` (function) `src/link_sheets.c:73` `static size_t find_entry(const lks_set *s, const lks_item *it, const unsigned char *used, size_t ...`
- `composition_differs` (function) `src/link_sheets.c:83` `static int composition_differs(const lks_entry *a, size_t na, const lks_entry *b, size_t nb)` -- int lks_applies(const lks_entry *e) { return e != NULL && e->kind == LKS_SHEET && e->state == LKS_READY &&...
- `lks_sync` (function) `src/link_sheets.c:95` `int lks_sync(lks_set *s, const lks_item *items, size_t n)`
- `lks_count` (function) `src/link_sheets.c:143` `size_t lks_count(const lks_set *s)`
- `lks_at` (function) `src/link_sheets.c:145` `const lks_entry *lks_at(const lks_set *s, size_t i)`
- `lks_take_new` (function) `src/link_sheets.c:149` `const lks_entry *lks_take_new(lks_set *s)`
- `lks_deliver` (function) `src/link_sheets.c:158` `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len)`

## src/local_store.c
Depends on: `include/local_store.h`
- `cipher_for` (function) `src/local_store.c:69` `static const EVP_CIPHER *cipher_for(ls_aead aead)`
- `argon2id_derive` (function) `src/local_store.c:79` `static ls_status argon2id_derive(const uint8_t *pass, size_t pass_len,
                          ...`
- `ls_derive_key` (function) `src/local_store.c:108` `ls_status ls_derive_key(const uint8_t *passphrase, size_t pass_len,
                        const...`
- `aead_encrypt` (function) `src/local_store.c:117` `static ls_status aead_encrypt(const EVP_CIPHER *cipher, const uint8_t *key,
                     ...`
- `aead_decrypt` (function) `src/local_store.c:143` `static ls_status aead_decrypt(const EVP_CIPHER *cipher, const uint8_t *key,
                     ...`
- `seal_core` (function) `src/local_store.c:171` `static ls_status seal_core(const uint8_t *key, ls_aead aead, uint8_t kdf_id,
                    ...`
- `decrypt_blob` (function) `src/local_store.c:208` `static ls_status decrypt_blob(const uint8_t *key, const uint8_t *blob, size_t blob_len,
         ...`
- `ls_seal` (function) `src/local_store.c:239` `ls_status ls_seal(const uint8_t key[LS_KEY_LEN], ls_aead aead,
                  const uint8_t *p...`
- `ls_open` (function) `src/local_store.c:252` `ls_status ls_open(const uint8_t key[LS_KEY_LEN],
                  const uint8_t *blob, size_t bl...`
- `ls_seal_passphrase` (function) `src/local_store.c:263` `ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len, ls_aead aead,
          ...`
- `ls_open_passphrase` (function) `src/local_store.c:284` `ls_status ls_open_passphrase(const uint8_t *passphrase, size_t pass_len,
                        ...`
- `ls_free` (function) `src/local_store.c:304` `void ls_free(uint8_t *buf, size_t len)`

## src/mask_cache.c
Depends on: `include/mask_cache.h`
- `key_eq` (function) `src/mask_cache.c:22` `static int key_eq(const mkc_key *a, const mkc_key *b)` -- mkc_key        key; unsigned char *buf; size_t         bytes; int            stride; uint64_t       tick; }...
- `drop` (function) `src/mask_cache.c:28` `static void drop(mkc_cache *c, mkc_entry *e)`
- `find` (function) `src/mask_cache.c:36` `static mkc_entry *find(mkc_cache *c, const mkc_key *k)`
- `oldest` (function) `src/mask_cache.c:42` `static mkc_entry *oldest(mkc_cache *c)`
- `mkc_new` (function) `src/mask_cache.c:49` `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries)`
- `mkc_clear` (function) `src/mask_cache.c:60` `void mkc_clear(mkc_cache *c)`
- `mkc_free` (function) `src/mask_cache.c:65` `void mkc_free(mkc_cache *c)`
- `mkc_get` (function) `src/mask_cache.c:72` `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride)`
- `mkc_put` (function) `src/mask_cache.c:81` `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride)`
- `mkc_bytes` (function) `src/mask_cache.c:111` `size_t mkc_bytes(const mkc_cache *c)`
- `mkc_count` (function) `src/mask_cache.c:113` `size_t mkc_count(const mkc_cache *c)`

## src/media_convert.c
Depends on: `include/media_convert.h`
- `dim_ok` (function) `src/media_convert.c:15` `static int dim_ok(int v)`
- `row_stride` (function) `src/media_convert.c:17` `static size_t row_stride(int w)`
- `mcv_video_bytes` (function) `src/media_convert.c:21` `size_t mcv_video_bytes(int w, int h)`
- `mcv_video` (function) `src/media_convert.c:26` `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h)`
- `mcv_pcm_bytes` (function) `src/media_convert.c:43` `size_t mcv_pcm_bytes(int samples, int channels)`
- `to_s16` (function) `src/media_convert.c:48` `static int16_t to_s16(float v)`
- `mcv_audio` (function) `src/media_convert.c:55` `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels)`

## src/media_decoder.c
Depends on: `include/media_convert.h`, `include/media_decoder.h`, `include/os_sandbox.h`, `include/util.h`
- `send_error` (function) `src/media_decoder.c:46` `static void send_error(int fd, const char *msg)` -- #include <signal.h> #include <stdint.h> #include <stdio.h> #include <stdlib.h> #include <string.h> #include...
- `mem_read` (function) `src/media_decoder.c:58` `static int mem_read(void *o, uint8_t *buf, int n)`
- `mem_seek` (function) `src/media_decoder.c:68` `static int64_t mem_seek(void *o, int64_t off, int whence)`
- `mem_pb_free` (function) `src/media_decoder.c:81` `static void mem_pb_free(AVIOContext *pb)` -- Frees what mem_open attached to a context (the copy and the AVIO); the context itself is the * caller's (avformat...
- `mem_close` (function) `src/media_decoder.c:89` `static void mem_close(AVFormatContext **f)`
- `mem_open` (function) `src/media_decoder.c:97` `static AVFormatContext *mem_open(const uint8_t *data, size_t len)` -- mem_src *m = (mem_src *)pb->opaque; if (m != NULL) { free(m->d); free(m); } av_freep(&pb->buffer)...
- `decoder_close` (function) `src/media_decoder.c:150` `static void decoder_close(decoder_ctx *dc)` -- AVFrame         *audio_frame; /* decoded audio frame struct SwsContext *sws;  /* colour converter AVPacket...
- `video_init` (function) `src/media_decoder.c:166` `static int video_init(decoder_ctx *dc)` -- free(dc->rgb); av_frame_free(&dc->frame); av_frame_free(&dc->audio_frame)...
- `decoder_init` (function) `src/media_decoder.c:189` `static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len)` -- Initialises the decoder from the first TS segment bytes.
- `frame_pts_us` (function) `src/media_decoder.c:250` `static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback)` -- Rescales a decoded frame's PTS to microseconds using the time base of the * stream it came from; frames without a...
- `av_rescale_q` (function) `src/media_decoder.c:252` `return av_rescale_q(f->pts, tb, (AVRational)`
- `shifted` (function) `src/media_decoder.c:256` `static int64_t shifted(int64_t pts_us, int64_t by_us)` -- Rescales a decoded frame's PTS to microseconds using the time base of the * stream it came from; frames without a...
- `send_video_frame` (function) `src/media_decoder.c:262` `static void send_video_frame(decoder_ctx *dc, int64_t pts_us)` -- Converts the current dc->frame (YUV) to BGRA and sends it as MD_FRAME with * the given PTS in microseconds.
- `send_audio_frame` (function) `src/media_decoder.c:280` `static void send_audio_frame(decoder_ctx *dc, int64_t pts_us)` -- Converts the current dc->audio_frame to interleaved S16LE PCM and sends it as MD_AUDIO_FRAME with the given PTS in...
- `decode_segment` (function) `src/media_decoder.c:303` `static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len)` -- Decodes one segment of TS data and sends frames.
- `dropped` (function) `src/media_decoder.c:388` `* the codec in permanent EOF state: every segment after the first decoded * one was silently dropped ("plays a...`
- `drain` (function) `src/media_decoder.c:397` `static void drain(decoder_ctx *dc)` -- v2: NO per-segment codec drain. v1 sent a NULL packet here, which put the codec in permanent EOF state: every...
- `restart` (function) `src/media_decoder.c:417` `static void restart(decoder_ctx *dc)` -- dc->pts_offset_us = pts + 40000; av_frame_unref(dc->frame); } } if (dc->audio_codec_ctx != NULL) {...
- `decoder_confine` (function) `src/media_decoder.c:434` `static int decoder_confine(void)`
- `media_decoder_run` (function) `src/media_decoder.c:446` `void media_decoder_run(int out_fd, int cmd_fd)`
- `media_decoder_spawn` (function) `src/media_decoder.c:511` `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd)`
- `fd` (function) `src/media_decoder.c:531` `* prevent the Wayland display fd (inherited from the parent) from * surviving the exec. An inherited Wayland fd...`

## src/media_frames.c
Depends on: `include/media_frames.h`
- `mf_init` (function) `src/media_frames.c:10` `void mf_init(mf_set *s)`
- `mf_free` (function) `src/media_frames.c:14` `void mf_free(mf_set *s)`
- `frame_bytes` (function) `src/media_frames.c:20` `static size_t frame_bytes(uint32_t w, uint32_t h)`
- `mf_admit` (function) `src/media_frames.c:22` `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h)`
- `mf_push` (function) `src/media_frames.c:32` `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb)`
- `mf_at` (function) `src/media_frames.c:40` `int mf_at(const mf_set *s, int64_t t_us)`
- `mf_write` (function) `src/media_frames.c:48` `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s)`
- `mf_read` (function) `src/media_frames.c:63` `int mf_read(mf_io_fn rd, void *ctx, mf_set *out)`

## src/media_frames_run.c
Depends on: `include/media_decoder.h`, `include/media_frames.h`
- `now_ms` (function) `src/media_frames_run.c:20` `static int64_t now_ms(void)`
- `rd_until` (function) `src/media_frames_run.c:27` `static int rd_until(int fd, void *dst, size_t n, int64_t deadline)` -- #include <string.h> #include <sys/wait.h> #include <time.h> #include <unistd.h> #include "media_decoder.h" static...
- `wr_all` (function) `src/media_frames_run.c:48` `static int wr_all(int fd, const void *src, size_t n)`
- `collect` (function) `src/media_frames_run.c:60` `static void collect(int fd, mf_set *out, int64_t deadline)` -- } static int wr_all(int fd, const void *src, size_t n) { const uint8_t *p = (const uint8_t *)src; while (n > 0) {...
- `mf_decode_media` (function) `src/media_frames_run.c:93` `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out)`

## src/media_probe.c
Depends on: `include/media_probe.h`
- `be32` (function) `src/media_probe.c:9` `static uint32_t be32(const uint8_t *p)`
- `be64` (function) `src/media_probe.c:12` `static uint64_t be64(const uint8_t *p)`
- `set_duration` (function) `src/media_probe.c:16` `static void set_duration(mpr_info *o, double d)`
- `set_dims` (function) `src/media_probe.c:19` `static void set_dims(mpr_info *o, uint32_t w, uint32_t h)`
- `mp4_walk` (function) `src/media_probe.c:28` `static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *tw, uint32_t *th,...` -- typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double...
- `is_mp4` (function) `src/media_probe.c:77` `static int is_mp4(const uint8_t *d, size_t n)`
- `vint` (function) `src/media_probe.c:87` `static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int *unknown)` -- off += (size_t)size; } } static int is_mp4(const uint8_t *d, size_t n) { if (n < 8) return 0; const uint8_t *t = d +...
- `ebml_uint` (function) `src/media_probe.c:101` `static uint64_t ebml_uint(const uint8_t *p, size_t n)`
- `ebml_float` (function) `src/media_probe.c:107` `static double ebml_float(const uint8_t *p, size_t n)`
- `mkv_walk` (function) `src/media_probe.c:115` `static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,
                   ...`
- `mpr_probe` (function) `src/media_probe.c:161` `mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)`

## src/mse_player.c
Depends on: `include/audio_sink.h`, `include/media_decoder.h`, `include/mse_player.h`, `include/util.h`
- `now_ns` (function) `src/mse_player.c:75` `static uint64_t now_ns(void)`
- `raw_pos` (function) `src/mse_player.c:83` `static int64_t raw_pos(const player *p, uint64_t t)`
- `set_pos` (function) `src/mse_player.c:90` `static void set_pos(player *p, int64_t us, uint64_t t)`
- `run` (function) `src/mse_player.c:92` `static void run(player *p, int on, uint64_t t)`
- `data_end` (function) `src/mse_player.c:101` `static int64_t data_end(const player *p, int64_t pos)` -- Where playback from pos must stop for lack of data: the nearest end of a buffered range.
- `tracks_ready` (function) `src/mse_player.c:122` `static int tracks_ready(const player *p)`
- `pic_free` (function) `src/mse_player.c:128` `static void pic_free(pic *c)`
- `show` (function) `src/mse_player.c:130` `static void show(player *p, track *k)`
- `step` (function) `src/mse_player.c:140` `static void step(player *p, uint64_t t)` -- } static void pic_free(pic *c) { free(c->argb); memset(c, 0, sizeof *c); } static void show(player *p, track *k) {...
- `wait_ms` (function) `src/mse_player.c:171` `static void wait_ms(msp_hub *h, int ms)`
- `put` (function) `src/mse_player.c:179` `static int put(int fd, uint8_t cmd, const void *p, size_t n)`
- `feeder_main` (function) `src/mse_player.c:183` `static void *feeder_main(void *arg)`
- `scale_pcm` (function) `src/mse_player.c:237` `static void scale_pcm(uint8_t *b, size_t len, int volume)`
- `play_pcm` (function) `src/mse_player.c:248` `static void play_pcm(track *k, int64_t pts, uint8_t *b, size_t len, int rate, int ch)` -- return NULL; } static void scale_pcm(uint8_t *b, size_t len, int volume) { if (volume == MW_RATE_ONE) return; for...
- `queue_pic` (function) `src/mse_player.c:280` `static void queue_pic(track *k, pic c)` -- continue; } if (p->running) wait_ms(h, (int)((ahead - AUDIO_LEAD_US) / 1000) + 1); else pthread_cond_wait(&h->cv...
- `read_msg` (function) `src/mse_player.c:299` `static int read_msg(track *k)` -- pthread_mutex_unlock(&h->mu); free(c.argb); return; } k->q[k->nq++] = c; k->last_us = c.pts; k->ready = 1...
- `queue_pic` (function) `src/mse_player.c:312` `queue_pic(k, (pic)`
- `reader_main` (function) `src/mse_player.c:338` `static void *reader_main(void *arg)`
- `track_down` (function) `src/mse_player.c:350` `static void track_down(track *k)`
- `track_up` (function) `src/mse_player.c:372` `static void track_up(track *k, int64_t from_us)`
- `seek` (function) `src/mse_player.c:396` `static void seek(player *p, int64_t us)`
- `player_close` (function) `src/mse_player.c:406` `static void player_close(player *p)`
- `player_open` (function) `src/mse_player.c:421` `static void player_open(player *p, int node)`
- `store` (function) `src/mse_player.c:428` `static int store(player *p, track *k, const mw_req *q)`
- `serve` (function) `src/mse_player.c:436` `static void serve(msp_hub *h, const mw_req *q, mw_rep *rep)` -- player_close(p); p->used = 1; p->node = node; p->rate = p->volume = MW_RATE_ONE; } static int store(player *p, track...
- `msp_request` (function) `src/mse_player.c:487` `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep)`
- `msp_advance` (function) `src/mse_player.c:499` `int msp_advance(msp_hub *h)`
- `msp_next_ms` (function) `src/mse_player.c:515` `int msp_next_ms(msp_hub *h)`
- `msp_lock_frame` (function) `src/mse_player.c:539` `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px)`
- `msp_video_size` (function) `src/mse_player.c:553` `int msp_video_size(msp_hub *h, int node, int *w, int *h_px)`
- `msp_size_serial` (function) `src/mse_player.c:559` `unsigned msp_size_serial(msp_hub *h)`
- `msp_unlock_frame` (function) `src/mse_player.c:567` `void msp_unlock_frame(msp_hub *h)`
- `msp_new` (function) `src/mse_player.c:569` `msp_hub *msp_new(int audio)`
- `msp_ref` (function) `src/mse_player.c:584` `msp_hub *msp_ref(msp_hub *h)`
- `stop_locked` (function) `src/mse_player.c:593` `static void stop_locked(msp_hub *h)` -- h->refs = 1; for (int i = 0; i < MW_MAX_PLAYERS; ++i) h->p[i].hub = h; return h; } msp_hub *msp_ref(msp_hub *h) { if...
- `msp_stop` (function) `src/mse_player.c:599` `void msp_stop(msp_hub *h)`
- `msp_unref` (function) `src/mse_player.c:606` `void msp_unref(msp_hub *h)`

## src/mse_store.c
Depends on: `include/mse_store.h`
- `mst_open` (function) `src/mse_store.c:9` `void mst_open(mst_store *s, size_t max_bytes)`
- `mst_close` (function) `src/mse_store.c:15` `void mst_close(mst_store *s)`
- `copy` (function) `src/mse_store.c:23` `static uint8_t *copy(const uint8_t *d, size_t len)`
- `free_init_slot` (function) `src/mse_store.c:30` `static long free_init_slot(const mst_store *s)` -- if (s == NULL) return; for (uint32_t i = 0; i < s->ninit; ++i) free(s->init[i].d); for (size_t i = 0; i < s->n; ++i)...
- `mst_set_init` (function) `src/mse_store.c:40` `mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len)`
- `drop` (function) `src/mse_store.c:55` `static void drop(mst_store *s, size_t from, size_t to)`
- `lower` (function) `src/mse_store.c:63` `static size_t lower(const mst_store *s, int64_t t)` -- else s->ninit++; s->init[at] = (mst_init){ c, len }; s->cur_init = (uint32_t)at; return MST_OK; } static void...
- `mst_add` (function) `src/mse_store.c:72` `mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,
           ...`
- `mst_remove` (function) `src/mse_store.c:98` `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us)`
- `mst_find` (function) `src/mse_store.c:105` `long mst_find(const mst_store *s, int64_t t_us)`
- `mst_ranges` (function) `src/mse_store.c:114` `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max)`

## src/mse_wire.c
Depends on: `include/mse_wire.h`
- `time_ok` (function) `src/mse_wire.c:9` `static int time_ok(int64_t t)`
- `mw_req_ok` (function) `src/mse_wire.c:11` `int mw_req_ok(const mw_req *q)`
- `head` (function) `src/mse_wire.c:31` `static int head(mw_io io, void *ctx, mw_req *q)`
- `mw_write_req` (function) `src/mse_wire.c:36` `int mw_write_req(mw_io w, void *ctx, const mw_req *q)`
- `mw_read_req` (function) `src/mse_wire.c:43` `int mw_read_req(mw_io r, void *ctx, mw_req *q)`
- `rep_ok` (function) `src/mse_wire.c:55` `static int rep_ok(const mw_rep *p)`
- `rep_head` (function) `src/mse_wire.c:61` `static int rep_head(mw_io io, void *ctx, mw_rep *p)`
- `mw_write_rep` (function) `src/mse_wire.c:66` `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p)`
- `mw_read_rep` (function) `src/mse_wire.c:73` `int mw_read_rep(mw_io r, void *ctx, mw_rep *p)`

## src/msg_port.c
Depends on: `include/msg_port.h`
- `mp_init` (function) `src/msg_port.c:9` `void mp_init(mp_table *t)`
- `find` (function) `src/msg_port.c:13` `static mp_chan *find(mp_table *t, uint64_t gid)`
- `ok_ref` (function) `src/msg_port.c:19` `static int ok_ref(uint64_t gid, int side)`
- `mp_transfer` (function) `src/msg_port.c:23` `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side)`
- `mp_route` (function) `src/msg_port.c:39` `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest)`
- `mp_close` (function) `src/msg_port.c:47` `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side)`
- `mp_gone` (function) `src/msg_port.c:53` `void mp_gone(mp_table *t, uint32_t uid)`
- `mp_parse` (function) `src/msg_port.c:60` `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap)`

## src/nav_token.c
Depends on: `include/nav_token.h`
- `nt_new` (function) `src/nav_token.c:16` `nt_token *nt_new(void)`
- `nt_ref` (function) `src/nav_token.c:26` `nt_token *nt_ref(nt_token *t)`
- `nt_unref` (function) `src/nav_token.c:31` `void nt_unref(nt_token **tp)`
- `nt_cancel` (function) `src/nav_token.c:38` `void nt_cancel(nt_token *t)`
- `nt_cancelled` (function) `src/nav_token.c:42` `int nt_cancelled(const nt_token *t)`
- `nt_set_foreground` (function) `src/nav_token.c:47` `void nt_set_foreground(nt_token *t, int on)`
- `nt_foreground` (function) `src/nav_token.c:51` `int nt_foreground(const nt_token *t)`
- `nt_id` (function) `src/nav_token.c:56` `uint64_t nt_id(const nt_token *t)`
- `nt_route` (function) `src/nav_token.c:58` `nt_route_kind nt_route(const nt_token *job, const nt_token *active, nt_token *const *parked,
    ...`

## src/net_guard.c
Depends on: `include/net_guard.h`
- `ng_v4_is_private` (function) `src/net_guard.c:12` `static int ng_v4_is_private(const unsigned char o[NG_V4_LEN])`
- `ng_seg` (function) `src/net_guard.c:29` `static unsigned ng_seg(const unsigned char a[NG_V6_LEN], int i)`
- `ng_v6_is_private` (function) `src/net_guard.c:33` `static int ng_v6_is_private(const unsigned char a[NG_V6_LEN])`
- `decides` (function) `src/net_guard.c:40` `* IPv4 decides (:: and ::1 embed 0.0.0.0 and 0.0.0.1, both in 0/8). */ if (head_zero && (s[5] == 0 || s[5] ==...`
- `ng_addr_is_private` (function) `src/net_guard.c:63` `int ng_addr_is_private(int family, const unsigned char *addr, size_t len)`
- `ng_parse` (function) `src/net_guard.c:71` `static int ng_parse(const char *text, int *family, unsigned char out[NG_V6_LEN])` -- if (s[0] == 0x2001 && s[1] == 0x0db8) return 1;              /* documentation if (s[0] == 0x3fff && (s[1] & 0xf000)...
- `ng_text_is_private` (function) `src/net_guard.c:84` `int ng_text_is_private(const char *ip_text)`
- `ng_host_is_ip` (function) `src/net_guard.c:91` `int ng_host_is_ip(const char *host)`
- `ng_ci_eq` (function) `src/net_guard.c:97` `static int ng_ci_eq(const char *a, const char *b, size_t n)`
- `ng_host_is_local` (function) `src/net_guard.c:107` `int ng_host_is_local(const char *host)`
- `ng_decide` (function) `src/net_guard.c:121` `ng_verdict ng_decide(const ng_request *r, int peer_private)`

## src/net_realm.c
Depends on: `include/net_realm.h`
- `lower` (function) `src/net_realm.c:17` `static char lower(char c)`
- `ends_with_realm` (function) `src/net_realm.c:23` `static int ends_with_realm(const char *host, size_t n, const char *suffix)` -- True if the lowercased host (length n) ends with ".suffix" AND has at least one * non-empty label before the dot....
- `nr_classify_host` (function) `src/net_realm.c:34` `nr_realm nr_classify_host(const char *host)`
- `host_of` (function) `src/net_realm.c:52` `static int host_of(const char *url, char *out, size_t out_size)` -- Extracts the host of scheme://host[:port][/...] into out (lowercased not required * here; nr_classify_host lowercases).
- `nr_classify_url` (function) `src/net_realm.c:68` `nr_realm nr_classify_url(const char *url)`
- `nr_route_for` (function) `src/net_realm.c:74` `nr_route nr_route_for(const char *url, nr_config cfg)`
- `nr_realm_allows_http` (function) `src/net_realm.c:88` `int nr_realm_allows_http(nr_realm r)`
- `nr_realm_name` (function) `src/net_realm.c:94` `const char *nr_realm_name(nr_realm r)`
- `nr_route_name` (function) `src/net_realm.c:103` `const char *nr_route_name(nr_route r)`

## src/os_sandbox.c
Depends on: `include/os_sandbox.h`
- `os_decoder_soft_denies` (function) `src/os_sandbox.c:63` `int os_decoder_soft_denies(long syscall_nr)`
- `os_policy_allows` (function) `src/os_sandbox.c:69` `int os_policy_allows(long syscall_nr)`
- `os_policy_size` (function) `src/os_sandbox.c:76` `size_t os_policy_size(void)`
- `os_prot_allowed` (function) `src/os_sandbox.c:82` `int os_prot_allowed(long syscall_nr, unsigned long prot)` -- W^X mirror: mmap/mprotect keep their membership but lose any request that asks * for executable memory.
- `os_no_dump` (function) `src/os_sandbox.c:92` `os_status os_no_dump(void)` -- Anti-dump defense in depth: undumpable + no core file, so neither a crash nor a foreign ptrace can exfiltrate worker...
- `os_cap_memory` (function) `src/os_sandbox.c:110` `os_status os_cap_memory(size_t bytes)` -- under a pre-existing lower hard cap, so its failure is non-fatal. struct rlimit rl = { .rlim_cur = 0, .rlim_max = 0...
- `excluded` (function) `src/os_sandbox.c:129` `* intentionally excluded (they need /proc remounting and a post-unshare fork). */
int os_namespac...`
- `os_isolate_namespaces` (function) `src/os_sandbox.c:134` `os_status os_isolate_namespaces(void)`
- `os_policy_allows` (function) `src/os_sandbox.c:146` `int os_policy_allows(long syscall_nr)`
- `os_policy_size` (function) `src/os_sandbox.c:147` `size_t os_policy_size(void)`
- `os_prot_allowed` (function) `src/os_sandbox.c:148` `int os_prot_allowed(long syscall_nr, unsigned long prot)`
- `os_no_dump` (function) `src/os_sandbox.c:151` `os_status os_no_dump(void)`
- `os_cap_memory` (function) `src/os_sandbox.c:152` `os_status os_cap_memory(size_t bytes)`
- `os_harden` (function) `src/os_sandbox.c:154` `os_status os_harden(os_violation action)`
- `os_harden_decoder` (function) `src/os_sandbox.c:155` `os_status os_harden_decoder(void)`
- `os_namespace_flags` (function) `src/os_sandbox.c:157` `int os_namespace_flags(void)`
- `os_isolate_namespaces` (function) `src/os_sandbox.c:158` `os_status os_isolate_namespaces(void)`
- `os_helper_denies` (function) `src/os_sandbox.c:159` `int os_helper_denies(long syscall_nr)`
- `os_helper_harden` (function) `src/os_sandbox.c:160` `os_status os_helper_harden(void)`
- `harden_filter` (function) `src/os_sandbox.c:189` `static os_status harden_filter(os_violation action, int soft_open)`
- `number` (function) `src/os_sandbox.c:201` `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD | BPF_W |...`
- `headroom` (function) `src/os_sandbox.c:256` `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));`
- `os_harden` (function) `src/os_sandbox.c:269` `os_status os_harden(os_violation action)`
- `os_harden_decoder` (function) `src/os_sandbox.c:271` `os_status os_harden_decoder(void)`
- `os_helper_denies` (function) `src/os_sandbox.c:291` `int os_helper_denies(long syscall_nr)`
- `os_helper_harden` (function) `src/os_sandbox.c:297` `os_status os_helper_harden(void)`
- `os_helper_denies` (function) `src/os_sandbox.c:329` `int os_helper_denies(long syscall_nr)`
- `os_helper_harden` (function) `src/os_sandbox.c:330` `os_status os_helper_harden(void)`
- `os_harden_decoder` (function) `src/os_sandbox.c:336` `os_status os_harden_decoder(void)`
- `ll_create_ruleset` (function) `src/os_sandbox.c:354` `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,
                         ...`
- `ll_add_rule` (function) `src/os_sandbox.c:359` `static long ll_add_rule(int fd, enum landlock_rule_type type,
                        const void ...`
- `ll_restrict_self` (function) `src/os_sandbox.c:364` `static long ll_restrict_self(int fd, uint32_t flags)`
- `ll_handled` (function) `src/os_sandbox.c:380` `static uint64_t ll_handled(int abi)` -- The set of FS rights the ruleset handles, masked to what this ABI supports so * landlock_create_ruleset does not...
- `ll_read_access` (function) `src/os_sandbox.c:394` `static uint64_t ll_read_access(uint64_t handled)`
- `ll_file_access` (function) `src/os_sandbox.c:400` `static uint64_t ll_file_access(uint64_t handled)`
- `os_landlock_abi` (function) `src/os_sandbox.c:411` `int os_landlock_abi(void)`
- `os_landlock_restrict` (function) `src/os_sandbox.c:417` `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
- `fields` (function) `src/os_sandbox.c:429` `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...`
- `os_landlock_abi` (function) `src/os_sandbox.c:460` `int os_landlock_abi(void)`
- `os_landlock_restrict` (function) `src/os_sandbox.c:461` `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`

## src/page_load.c
Depends on: `include/link_nav.h`, `include/page_load.h`, `include/prefetch.h`, `include/url.h`, `include/webfont_load.h`
- `dup_n` (function) `src/page_load.c:21` `static char *dup_n(const char *s, size_t n)`
- `pgl_css_free` (function) `src/page_load.c:30` `void pgl_css_free(pgl_css *c)`
- `css_sink` (function) `src/page_load.c:40` `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)` -- c[n] = '\0'; return c; } void pgl_css_free(pgl_css *c) { if (c == NULL) return; for (size_t i = 0; i < c->n; ++i) {...
- `pgl_run` (function) `src/page_load.c:70` `void pgl_run(pgl_load *l)`
- `pgl_fonts_new` (function) `src/page_load.c:108` `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
      ...`
- `fetch_keep` (function) `src/page_load.c:130` `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` -- if (css != NULL) { f->css = *css; memset(css, 0, sizeof *css); } f->fetch = fetch; f->fetch_ctx = fetch_ctx...
- `fetch_kept` (function) `src/page_load.c:144` `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` -- static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype) { pgl_fonts *f =...
- `pgl_fonts_run` (function) `src/page_load.c:157` `void pgl_fonts_run(pgl_fonts *f)`
- `pgl_fonts_apply` (function) `src/page_load.c:162` `int pgl_fonts_apply(pgl_fonts *f)`
- `pgl_fonts_url` (function) `src/page_load.c:167` `const char *pgl_fonts_url(const pgl_fonts *f)`
- `pgl_fonts_free` (function) `src/page_load.c:169` `void pgl_fonts_free(pgl_fonts *f)`


Next: [API_p16.md](API_p16.md)
