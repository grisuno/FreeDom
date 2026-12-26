# Subsystem: src (page 13 of 22)
Previous: [KB_src_p12.md](KB_src_p12.md)

## src/json_lite.c
- Doc: parse_string: for (int k = 0; k < 4; ++k) { char c = p->s[p->i + (size_t)k]; v <<= 4; if (c >=...
- Layer: utility
- Language: c
- Symbols:
  - `jsl_node` (struct, line 9)
  - `jsl_doc` (struct, line 20)
  - `parser` (struct, line 28)
  - `wbuf` (struct, line 397)
  - `type` (type_alias, line 8) `typedef struct jsl_node { jsl_type type;`
  - `grow` (function, line 35) `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)`
  - `arena_put` (function, line 48) `static int arena_put(jsl_doc *d, const char *b, size_t len)`
  - `new_node` (function, line 56) `static int new_node(jsl_doc *d, jsl_type t, int parent)`
  - `skip_ws` (function, line 73) `static void skip_ws(parser *p)`
  - `put_utf8` (function, line 91) `static int put_utf8(jsl_doc *d, uint32_t cp)`
  - `hex4` (function, line 106) `static int hex4(parser *p, uint32_t *out)`
  - `parse_string` (function, line 123) `static int parse_string(parser *p, size_t *off, size_t *len)`
  - `parse_number` (function, line 179) `static int parse_number(parser *p, double *out)`
  - `lit` (function, line 211) `static int lit(parser *p, const char *w)`
  - `parse_value` (function, line 219) `static int parse_value(parser *p)`
  - `jsl_parse` (function, line 302) `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags)`
  - `at` (function, line 314) `static const jsl_node *at(const jsl_doc *d, int node)`
  - `jsl_root` (function, line 319) `int jsl_root(const jsl_doc *d)`
  - `jsl_type_of` (function, line 321) `jsl_type jsl_type_of(const jsl_doc *d, int node)`
  - `jsl_str` (function, line 326) `const char *jsl_str(const jsl_doc *d, int node, size_t *len)`
  - `jsl_num` (function, line 333) `double jsl_num(const jsl_doc *d, int node)`
  - `jsl_len` (function, line 338) `size_t jsl_len(const jsl_doc *d, int node)`
  - `jsl_at` (function, line 343) `int jsl_at(const jsl_doc *d, int node, size_t i)`
  - `jsl_first` (function, line 351) `int jsl_first(const jsl_doc *d, int node)`
  - `jsl_next` (function, line 357) `int jsl_next(const jsl_doc *d, int child)`
  - `jsl_key_of` (function, line 362) `const char *jsl_key_of(const jsl_doc *d, int child, size_t *len)`
  - `jsl_key_at` (function, line 369) `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len)`
  - `jsl_get` (function, line 377) `int jsl_get(const jsl_doc *d, int node, const char *key)`
  - `jsl_get_str` (function, line 389) `const char *jsl_get_str(const jsl_doc *d, int node, const char *key)`
  - `wput` (function, line 399) `static void wput(wbuf *w, const char *s, size_t len)`
  - `wstr` (function, line 408) `static void wstr(wbuf *w, const char *s, size_t len)`
  - `wnum` (function, line 430) `static void wnum(wbuf *w, double v)`
  - `jsl_write` (function, line 438) `char *jsl_write(const jsl_doc *d, int node, size_t *len)`
  - `jsl_quote` (function, line 479) `char *jsl_quote(const char *s, size_t n, size_t *len)`
  - `jsl_free` (function, line 489) `void jsl_free(jsl_doc *d)`
- Depends on: `include/json_lite.h`

## src/line_break.c
- Doc: see line_break.h and spec/line_break.md.
- Layer: utility
- Language: c
- Symbols:
  - `lbk_range` (struct, line 12)
  - `ascii_class` (function, line 117) `static int ascii_class(uint32_t c)`
  - `class_of` (function, line 135) `static int class_of(uint32_t c)`
  - `decode` (function, line 148) `static uint32_t decode(const char *s, size_t n, size_t i, size_t *len)`
  - `is_wide` (function, line 171) `static int is_wide(uint32_t c)`
  - `is_lead_vowel` (function, line 172) `static int is_lead_vowel(uint32_t c)`
  - `is_letter` (function, line 173) `static int is_letter(int c)`
  - `breaks` (function, line 176) `static int breaks(int before, int a, int b, int flags, uint32_t cp)`
  - `lbk_init` (function, line 211) `void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all)`
  - `lbk_next` (function, line 215) `size_t lbk_next(lbk_iter *it)`
  - `tail_from` (function, line 242) `static size_t tail_from(const char *s, size_t n, unsigned k)`
  - `lbk_between` (function, line 250) `int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all)`
  - `lbk_last` (function, line 263) `size_t lbk_last(const char *s, size_t n, int keep_all)`
  - `lbk_soft_hyphen` (function, line 271) `int lbk_soft_hyphen(const char *s, size_t cut)`
  - `F_ZWJ` (macro, line 165) `#define F_ZWJ`
  - `F_RI_ODD` (macro, line 166) `#define F_RI_ODD`
  - `F_WIDE` (macro, line 167) `#define F_WIDE`
  - `F_NUM` (macro, line 168) `#define F_NUM`
  - `F_LEAD` (macro, line 169) `#define F_LEAD`
- Depends on: `include/line_break.h`

## src/link_nav.c
- Doc: clean_href: Removes tab/newline/CR anywhere and trims leading/trailing spaces, in place * into out.
- Layer: utility
- Language: c
- Symbols:
  - `clean_href` (function, line 19) `static int clean_href(const char *href, char *out, size_t outsz)`
  - `ci_prefix` (function, line 38) `static int ci_prefix(const char *s, const char *prefix)`
  - `classify_block` (function, line 62) `static ln_block_reason classify_block(const char *ref)`
  - `file_dir_len` (function, line 69) `static size_t file_dir_len(const char *base)`
  - `last_seg_is_dotdot` (function, line 79) `static int last_seg_is_dotdot(const char *body, size_t blen)`
  - `append_seg` (function, line 86) `static int append_seg(char *body, size_t bodysz, size_t *blen,
                      const char *...`
  - `pop_seg` (function, line 98) `static void pop_seg(char *body, size_t *blen)`
  - `resolve_file` (function, line 149) `static int resolve_file(const char *base, const char *ref, char *out, size_t outsz)`
  - `ln_resolve` (function, line 172) `ln_status ln_resolve(const char *base, const char *href, ln_result *out)`
  - `ln_block_reason_text` (function, line 241) `const char *ln_block_reason_text(ln_block_reason reason)`
- Depends on: `include/link_nav.h`, `include/url.h`

## src/link_preview.c
- Doc: link_preview -- the status-strip description of a hovered link (spec/link_preview.md).
- Layer: utility
- Language: c
- Symbols:
  - `lp_sink` (struct, line 12)
  - `put_raw` (function, line 17) `static void put_raw(lp_sink *s, const char *src, size_t n)`
  - `put_escaped` (function, line 22) `static void put_escaped(lp_sink *s, const char *src, size_t n)`
  - `host_span` (function, line 37) `static void host_span(const char *s, size_t n, size_t *off, size_t *len)`
  - `fit` (function, line 64) `static void fit(const char *s, size_t n, size_t hoff, size_t hlen, lp_preview *out)`
  - `frag_free_len` (function, line 100) `static size_t frag_free_len(const char *base)`
  - `lp_describe` (function, line 105) `lp_status lp_describe(const char *base, const char *href, lp_preview *out)`
- Depends on: `include/link_nav.h`, `include/link_preview.h`

## src/link_sheets.c
- Doc: has_token: struct lks_set { lks_entry e[LKS_MAX]; size_t    n; uint32_t  next_id; }; static char...
- Layer: utility
- Language: c
- Symbols:
  - `lks_set` (struct, line 11)
  - `lower` (function, line 17) `static char lower(char c)`
  - `is_space` (function, line 19) `static int is_space(char c)`
  - `has_token` (function, line 24) `static int has_token(const char *list, const char *want)`
  - `lks_classify` (function, line 36) `lks_kind lks_classify(const char *rel, const char *href, const char *as)`
  - `entry_clear` (function, line 46) `static void entry_clear(lks_entry *e)`
  - `lks_new` (function, line 54) `lks_set *lks_new(void)`
  - `lks_free` (function, line 60) `void lks_free(lks_set *s)`
  - `same_text` (function, line 66) `static int same_text(const char *a, const char *b)`
  - `lks_applies` (function, line 70) `int lks_applies(const lks_entry *e)`
  - `find_entry` (function, line 74) `static size_t find_entry(const lks_set *s, const lks_item *it, const unsigned char *used, size_t ...`
  - `composition_differs` (function, line 84) `static int composition_differs(const lks_entry *a, size_t na, const lks_entry *b, size_t nb)`
  - `lks_sync` (function, line 96) `int lks_sync(lks_set *s, const lks_item *items, size_t n)`
  - `lks_count` (function, line 144) `size_t lks_count(const lks_set *s)`
  - `lks_at` (function, line 146) `const lks_entry *lks_at(const lks_set *s, size_t i)`
  - `lks_take_new` (function, line 150) `const lks_entry *lks_take_new(lks_set *s)`
  - `dup_text` (function, line 159) `static char *dup_text(const char *text, size_t len)`
  - `lks_deliver` (function, line 168) `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len)`
  - `ready_sheet` (function, line 182) `static lks_entry *ready_sheet(lks_set *s, uint32_t id)`
  - `lks_keep_source` (function, line 188) `int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len)`
  - `lks_replace` (function, line 199) `int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
- Depends on: `include/link_sheets.h`

## src/load_status.c
- Doc: load_status -- see include/load_status.h and spec/load_status.md.
- Layer: utility
- Language: c
- Symbols:
  - `lds_step` (function, line 18) `double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_...`
  - `lds_alpha` (function, line 47) `double lds_alpha(const lds_state *st, uint64_t t_ms)`
  - `host_text` (function, line 55) `static size_t host_text(const char *url, char *out, size_t cap)`
  - `lds_text` (function, line 81) `size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap)`
  - `LDS_HOST_MAX` (macro, line 8) `#define LDS_HOST_MAX`
- Depends on: `include/load_status.h`

## src/local_store.c
- Layer: data_access
- Language: c
- Symbols:
  - `cipher_for` (function, line 69) `static const EVP_CIPHER *cipher_for(ls_aead aead)`
  - `argon2id_derive` (function, line 79) `static ls_status argon2id_derive(const uint8_t *pass, size_t pass_len,
                          ...`
  - `ls_derive_key` (function, line 108) `ls_status ls_derive_key(const uint8_t *passphrase, size_t pass_len,
                        const...`
  - `aead_encrypt` (function, line 117) `static ls_status aead_encrypt(const EVP_CIPHER *cipher, const uint8_t *key,
                     ...`
  - `aead_decrypt` (function, line 143) `static ls_status aead_decrypt(const EVP_CIPHER *cipher, const uint8_t *key,
                     ...`
  - `seal_core` (function, line 171) `static ls_status seal_core(const uint8_t *key, ls_aead aead, uint8_t kdf_id,
                    ...`
  - `decrypt_blob` (function, line 208) `static ls_status decrypt_blob(const uint8_t *key, const uint8_t *blob, size_t blob_len,
         ...`
  - `ls_seal` (function, line 239) `ls_status ls_seal(const uint8_t key[LS_KEY_LEN], ls_aead aead,
                  const uint8_t *p...`
  - `ls_open` (function, line 252) `ls_status ls_open(const uint8_t key[LS_KEY_LEN],
                  const uint8_t *blob, size_t bl...`
  - `ls_seal_passphrase` (function, line 263) `ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len, ls_aead aead,
          ...`
  - `ls_open_passphrase` (function, line 284) `ls_status ls_open_passphrase(const uint8_t *passphrase, size_t pass_len,
                        ...`
  - `ls_free` (function, line 304) `void ls_free(uint8_t *buf, size_t len)`
  - `_GNU_SOURCE` (macro, line 13) `#define _GNU_SOURCE`
  - `OSSL_KDF_PARAM_ARGON2_LANES` (macro, line 25) `#define OSSL_KDF_PARAM_ARGON2_LANES`
  - `OSSL_KDF_PARAM_ARGON2_MEMCOST` (macro, line 28) `#define OSSL_KDF_PARAM_ARGON2_MEMCOST`
  - `OSSL_KDF_PARAM_THREADS` (macro, line 31) `#define OSSL_KDF_PARAM_THREADS`
  - `OSSL_KDF_PARAM_ARGON2_LANES` (macro, line 39) `#define OSSL_KDF_PARAM_ARGON2_LANES`
  - `OSSL_KDF_PARAM_ARGON2_MEMCOST` (macro, line 42) `#define OSSL_KDF_PARAM_ARGON2_MEMCOST`
  - `OSSL_KDF_PARAM_THREADS` (macro, line 45) `#define OSSL_KDF_PARAM_THREADS`
  - `LS_VERSION` (macro, line 48) `#define LS_VERSION`
  - `LS_KDF_NONE` (macro, line 49) `#define LS_KDF_NONE`
  - `LS_KDF_ARGON2ID` (macro, line 50) `#define LS_KDF_ARGON2ID`
  - `LS_ARGON2_T` (macro, line 53) `#define LS_ARGON2_T`
  - `LS_ARGON2_M_KIB` (macro, line 54) `#define LS_ARGON2_M_KIB`
  - `LS_ARGON2_P` (macro, line 55) `#define LS_ARGON2_P`
  - `OFF_MAGIC` (macro, line 58) `#define OFF_MAGIC`
  - `OFF_VERSION` (macro, line 59) `#define OFF_VERSION`
  - `OFF_AEAD` (macro, line 60) `#define OFF_AEAD`
  - `OFF_KDF` (macro, line 61) `#define OFF_KDF`
  - `OFF_SALT` (macro, line 62) `#define OFF_SALT`
  - `OFF_NONCE` (macro, line 63) `#define OFF_NONCE`
- Depends on: `include/local_store.h`

## src/mask_cache.c
- Doc: One retained mask. tick orders recency (larger = more recent); buf NULL = free slot.
- Layer: infrastructure
- Language: c
- Symbols:
  - `mkc_entry` (struct, line 7)
  - `mkc_cache` (struct, line 15)
  - `key` (type_alias, line 7) `typedef struct mkc_entry { mkc_key key;`
  - `key_eq` (function, line 22) `static int key_eq(const mkc_key *a, const mkc_key *b)`
  - `drop` (function, line 28) `static void drop(mkc_cache *c, mkc_entry *e)`
  - `find` (function, line 36) `static mkc_entry *find(mkc_cache *c, const mkc_key *k)`
  - `oldest` (function, line 42) `static mkc_entry *oldest(mkc_cache *c)`
  - `mkc_new` (function, line 49) `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries)`
  - `mkc_clear` (function, line 60) `void mkc_clear(mkc_cache *c)`
  - `mkc_free` (function, line 65) `void mkc_free(mkc_cache *c)`
  - `mkc_get` (function, line 72) `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride)`
  - `mkc_put` (function, line 81) `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride)`
  - `mkc_bytes` (function, line 111) `size_t mkc_bytes(const mkc_cache *c)`
  - `mkc_count` (function, line 113) `size_t mkc_count(const mkc_cache *c)`
- Depends on: `include/mask_cache.h`

## src/media_convert.c
- Doc: media_convert -- decoded AVFrame to wire bytes.
- Layer: utility
- Language: c
- Symbols:
  - `dim_ok` (function, line 15) `static int dim_ok(int v)`
  - `row_stride` (function, line 17) `static size_t row_stride(int w)`
  - `mcv_video_bytes` (function, line 21) `size_t mcv_video_bytes(int w, int h)`
  - `mcv_video` (function, line 26) `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h)`
  - `mcv_pcm_bytes` (function, line 43) `size_t mcv_pcm_bytes(int samples, int channels)`
  - `to_s16` (function, line 48) `static int16_t to_s16(float v)`
  - `sample` (function, line 56) `static int16_t sample(const uint8_t *in, int fmt, size_t i)`
  - `mcv_audio` (function, line 71) `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels)`
  - `MCV_ALIGN` (macro, line 11) `#define MCV_ALIGN`
  - `MCV_BGRA_BYTES` (macro, line 12) `#define MCV_BGRA_BYTES`
  - `MCV_S16_MAX` (macro, line 13) `#define MCV_S16_MAX`
- Depends on: `include/media_convert.h`

## src/media_decoder.c
- Doc: send_error: #include <signal.h> #include <stdint.h> #include <stdio.h> #include <stdlib.h>...
- Layer: utility
- Language: c
- Symbols:
  - `mem_src` (struct, line 56)
  - `decoder_ctx` (struct, line 124)
  - `out_fd` (type_alias, line 123) `typedef struct decoder_ctx { int out_fd;`
  - `send_error` (function, line 46) `static void send_error(int fd, const char *msg)`
  - `mem_read` (function, line 58) `static int mem_read(void *o, uint8_t *buf, int n)`
  - `mem_seek` (function, line 68) `static int64_t mem_seek(void *o, int64_t off, int whence)`
  - `mem_pb_free` (function, line 81) `static void mem_pb_free(AVIOContext *pb)`
  - `mem_close` (function, line 89) `static void mem_close(AVFormatContext **f)`
  - `mem_open` (function, line 97) `static AVFormatContext *mem_open(const uint8_t *data, size_t len)`
  - `decoder_close` (function, line 151) `static void decoder_close(decoder_ctx *dc)`
  - `video_init` (function, line 167) `static int video_init(decoder_ctx *dc)`
  - `decoder_init` (function, line 190) `static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len)`
  - `frame_pts_us` (function, line 251) `static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback)`
  - `av_rescale_q` (function, line 253) `return av_rescale_q(f->pts, tb, (AVRational)`
  - `shifted` (function, line 257) `static int64_t shifted(int64_t pts_us, int64_t by_us)`
  - `send_video_frame` (function, line 263) `static void send_video_frame(decoder_ctx *dc, int64_t pts_us)`
  - `send_audio_frame` (function, line 281) `static void send_audio_frame(decoder_ctx *dc, int64_t pts_us)`
  - `decode_segment` (function, line 304) `static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len)`
  - `drain` (function, line 398) `static void drain(decoder_ctx *dc)`
  - `restart` (function, line 418) `static void restart(decoder_ctx *dc)`
  - `decoder_confine` (function, line 437) `static int decoder_confine(void)`
  - `media_decoder_run` (function, line 449) `void media_decoder_run(int out_fd, int cmd_fd)`
  - `media_decoder_spawn` (function, line 519) `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd)`
  - `dropped` (function, line 389) `* the codec in permanent EOF state: every segment after the first decoded * one was silently dropped ("plays a...`
  - `fd` (function, line 540) `* prevent the Wayland display fd (inherited from the parent) from * surviving the exec. An inherited Wayland fd...`
  - `_POSIX_C_SOURCE` (macro, line 23) `#define _POSIX_C_SOURCE`
- Depends on: `include/media_convert.h`, `include/media_decoder.h`, `include/os_sandbox.h`, `include/util.h`

## src/media_frames.c
- Layer: utility
- Language: c
- Symbols:
  - `mf_init` (function, line 10) `void mf_init(mf_set *s)`
  - `mf_free` (function, line 14) `void mf_free(mf_set *s)`
  - `frame_bytes` (function, line 20) `static size_t frame_bytes(uint32_t w, uint32_t h)`
  - `mf_admit` (function, line 22) `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h)`
  - `mf_push` (function, line 32) `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb)`
  - `mf_at` (function, line 40) `int mf_at(const mf_set *s, int64_t t_us)`
  - `mf_write` (function, line 48) `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s)`
  - `mf_read` (function, line 63) `int mf_read(mf_io_fn rd, void *ctx, mf_set *out)`
- Depends on: `include/media_frames.h`

## src/media_frames_run.c
- Doc: rd_until: #include <sys/wait.h> #include <time.h> #include <unistd.h> #include "media_decoder.h"...
- Layer: utility
- Language: c
- Symbols:
  - `now_ms` (function, line 21) `static int64_t now_ms(void)`
  - `rd_until` (function, line 28) `static int rd_until(int fd, void *dst, size_t n, int64_t deadline)`
  - `wr_all` (function, line 49) `static int wr_all(int fd, const void *src, size_t n)`
  - `collect` (function, line 61) `static void collect(int fd, mf_set *out, mpc_set *pcm, int64_t deadline)`
  - `run_decoder` (function, line 99) `static int run_decoder(const uint8_t *bytes, size_t len, mf_set *out, mpc_set *pcm, int64_t ms)`
  - `mf_decode_media` (function, line 118) `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out)`
  - `mpc_decode_media` (function, line 124) `int mpc_decode_media(const uint8_t *bytes, size_t len, mpc_set *out)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/media_decoder.h`, `include/media_frames.h`, `include/media_pcm.h`

## src/media_pcm.c
- Layer: utility
- Language: c
- Symbols:
  - `mpc_init` (function, line 9) `void mpc_init(mpc_set *s)`
  - `mpc_free` (function, line 11) `void mpc_free(mpc_set *s)`
  - `format_ok` (function, line 17) `static int format_ok(uint32_t rate, uint32_t ch, uint64_t bytes)`
  - `mpc_push` (function, line 22) `int mpc_push(mpc_set *s, uint32_t rate, uint32_t ch, const uint8_t *b, size_t n)`
  - `mpc_write` (function, line 40) `int mpc_write(mf_io_fn wr, void *ctx, const mpc_set *s)`
  - `mpc_read` (function, line 49) `int mpc_read(mf_io_fn rd, void *ctx, mpc_set *out)`
- Depends on: `include/media_pcm.h`

## src/media_probe.c
- Doc: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void...
- Layer: utility
- Language: c
- Symbols:
  - `walk` (struct, line 15)
  - `mkv` (struct, line 114)
  - `boxes` (type_alias, line 14) `typedef struct walk { int boxes;`
  - `scale` (type_alias, line 113) `typedef struct mkv { uint64_t scale;`
  - `be32` (function, line 10) `static uint32_t be32(const uint8_t *p)`
  - `be64` (function, line 13) `static uint64_t be64(const uint8_t *p)`
  - `set_duration` (function, line 17) `static void set_duration(mpr_info *o, double d)`
  - `set_dims` (function, line 20) `static void set_dims(mpr_info *o, uint32_t w, uint32_t h)`
  - `mp4_walk` (function, line 29) `static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *tw, uint32_t *th,...`
  - `is_mp4` (function, line 78) `static int is_mp4(const uint8_t *d, size_t n)`
  - `vint` (function, line 88) `static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int *unknown)`
  - `ebml_uint` (function, line 102) `static uint64_t ebml_uint(const uint8_t *p, size_t n)`
  - `ebml_float` (function, line 108) `static double ebml_float(const uint8_t *p, size_t n)`
  - `mkv_walk` (function, line 116) `static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,
                   ...`
  - `mpr_probe` (function, line 162) `mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)`
- Depends on: `include/media_probe.h`, `include/media_probe_audio.h`

## src/media_probe_audio.c
- Doc: flac_info: const uint8_t *b = d + at + 8; size_t left = n - at - 8; if (memcmp(d + at, "fmt "...
- Layer: utility
- Language: c
- Symbols:
  - `frame` (struct, line 68)
  - `samples` (type_alias, line 67) `typedef struct frame { uint32_t rate, kbps, samples;`
  - `le32` (function, line 8) `static uint32_t le32(const uint8_t *p)`
  - `be32` (function, line 9) `static uint32_t be32(const uint8_t *p)`
  - `le64` (function, line 10) `static uint64_t le64(const uint8_t *p)`
  - `wav` (function, line 14) `static double wav(const uint8_t *d, size_t n)`
  - `flac_info` (function, line 32) `static double flac_info(const uint8_t *p)`
  - `ogg` (function, line 43) `static double ogg(const uint8_t *d, size_t n)`
  - `mpeg_frame` (function, line 71) `static int mpeg_frame(const uint8_t *p, frame *f)`
  - `mpeg` (function, line 95) `static double mpeg(const uint8_t *d, size_t n)`
  - `adts` (function, line 113) `static double adts(const uint8_t *d, size_t n)`
  - `mpra_probe` (function, line 130) `int mpra_probe(const uint8_t *d, size_t n, double *seconds)`
  - `OGG_PAGE` (macro, line 40) `#define OGG_PAGE`
  - `OGG_TAIL` (macro, line 41) `#define OGG_TAIL`
- Depends on: `include/media_probe_audio.h`

## src/motion.c
- Doc: motion (mo_) -- implementation.
- Layer: utility
- Language: c
- Symbols:
  - `mo_run` (struct, line 10)
  - `mo_el` (struct, line 16)
  - `mo_state` (struct, line 27)
  - `to` (type_alias, line 9) `typedef struct mo_run { /* one group on its way */ cmo_vals from, to;`
  - `spec` (type_alias, line 15) `typedef struct mo_el { int32_t node, spec;`
  - `mo_new` (function, line 33) `mo_state *mo_new(void)`
  - `mo_reset` (function, line 35) `void mo_reset(mo_state *s)`
  - `mo_free` (function, line 42) `void mo_free(mo_state *s)`
  - `by_node` (function, line 44) `static int by_node(const void *a, const void *b)`
  - `find` (function, line 49) `static mo_el *find(const mo_state *s, int32_t node)`
  - `progress` (function, line 58) `static double progress(const mo_run *r, double now)`
  - `sample` (function, line 64) `static uint32_t sample(const mo_state *s, const mo_el *e, double now, cmo_vals *out, int *moving)`
  - `trans_of` (function, line 111) `static int trans_of(const cmo_css *c, uint32_t bit, double *dur, double *delay, cmo_ease *ease)`
  - `trans_events` (function, line 124) `static void trans_events(int32_t node, uint32_t bit, double dur, double delay, mo_event_fn fn, vo...`
  - `transitions` (function, line 131) `static void transitions(const mo_state *s, const mo_el *o, mo_el *e, double now, mo_event_fn fn, ...`
  - `anim_events` (function, line 177) `static void anim_events(const cmo_css *c, int i, const mo_el *e, double now, mo_event_fn fn, void...`
  - `animations` (function, line 188) `static void animations(const mo_state *s, const mo_state *old, const mo_el *o, mo_el *e, double n...`
  - `mo_update` (function, line 217) `int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user)`
  - `mo_frame` (function, line 252) `int mo_frame(mo_state *s, double now)`
  - `mo_get` (function, line 258) `const cmo_vals *mo_get(const mo_state *s, int32_t node)`
- Depends on: `include/motion.h`

## src/mp4_remux.c
- Doc: box_at: #define TRUN_REC    16u #define TFHD_BASE_IS_MOOF 0x020000u static uint32_t be32(const...
- Layer: utility
- Language: c
- Symbols:
  - `span` (struct, line 20)
  - `box` (struct, line 21)
  - `sample` (struct, line 64)
  - `track` (struct, line 66)
  - `sink` (struct, line 175)
  - `off` (type_alias, line 63) `typedef struct sample { size_t off;`
  - `trak` (type_alias, line 65) `typedef struct track { box trak;`
  - `be32` (function, line 15) `static uint32_t be32(const uint8_t *p)`
  - `be64` (function, line 18) `static uint64_t be64(const uint8_t *p)`
  - `is` (function, line 23) `static int is(const box *b, const char *t)`
  - `box_at` (function, line 26) `static int box_at(span s, box *b)`
  - `find` (function, line 44) `static int find(span s, const char *t, box *b)`
  - `table` (function, line 54) `static int table(span stbl, const char *t, size_t head, size_t rec, const uint8_t **at, uint32_t ...`
  - `edit_shift` (function, line 75) `static int64_t edit_shift(span trak)`
  - `track_open` (function, line 87) `static int track_open(const box *trak, mrx_kind kind, track *t)`
  - `times` (function, line 108) `static int times(track *t)`
  - `keys` (function, line 130) `static int keys(track *t)`
  - `places` (function, line 148) `static int places(track *t, size_t file)`
  - `room` (function, line 177) `static uint8_t *room(sink *o, size_t n)`
  - `put` (function, line 191) `static void put(sink *o, const void *src, size_t n)`
  - `set32` (function, line 195) `static void set32(uint8_t *p, uint32_t v)`
  - `put32` (function, line 198) `static void put32(sink *o, uint32_t v)`
  - `open_box` (function, line 200) `static size_t open_box(sink *o, const char *t)`
  - `close_box` (function, line 206) `static void close_box(sink *o, size_t at)`
  - `words` (function, line 212) `static void words(sink *o, const char *t, const uint32_t *w, size_t n)`
  - `copy_trak` (function, line 220) `static void copy_trak(sink *o, span s, int depth)`
  - `header` (function, line 245) `static void header(sink *o, span moov, const track *t)`
  - `fragment` (function, line 263) `static void fragment(sink *o, const uint8_t *d, const track *t, uint32_t from, uint32_t to, uint3...`
  - `sample_table` (function, line 294) `static mrx_status sample_table(track *t, size_t file)`
  - `mrx_track` (function, line 305) `mrx_status mrx_track(const uint8_t *d, size_t n, mrx_kind kind, uint8_t **out, size_t *out_len)`
  - `KEY_FLAGS` (macro, line 9) `#define KEY_FLAGS`
  - `DELTA_FLAGS` (macro, line 10) `#define DELTA_FLAGS`
  - `TRUN_FLAGS` (macro, line 11) `#define TRUN_FLAGS`
  - `TRUN_REC` (macro, line 12) `#define TRUN_REC`
  - `TFHD_BASE_IS_MOOF` (macro, line 13) `#define TFHD_BASE_IS_MOOF`
- Depends on: `include/mp4_remux.h`

## src/mse_player.c
- Doc: data_end: Where playback from pos must stop for lack of data: the nearest end of a buffered range.
- Layer: utility
- Language: c
- Symbols:
  - `pic` (struct, line 31)
  - `track` (struct, line 34)
  - `player` (struct, line 53)
  - `msp_hub` (struct, line 65)
  - `pts` (type_alias, line 30) `typedef struct pic { int64_t pts;`
  - `player` (type_alias, line 32) `typedef struct player player;`
  - `now_ns` (function, line 76) `static uint64_t now_ns(void)`
  - `raw_pos` (function, line 84) `static int64_t raw_pos(const player *p, uint64_t t)`
  - `set_pos` (function, line 91) `static void set_pos(player *p, int64_t us, uint64_t t)`
  - `run` (function, line 93) `static void run(player *p, int on, uint64_t t)`
  - `data_end` (function, line 102) `static int64_t data_end(const player *p, int64_t pos)`
  - `tracks_ready` (function, line 123) `static int tracks_ready(const player *p)`
  - `pic_free` (function, line 129) `static void pic_free(pic *c)`
  - `show` (function, line 131) `static void show(player *p, track *k)`
  - `step` (function, line 141) `static void step(player *p, uint64_t t)`
  - `wait_ms` (function, line 172) `static void wait_ms(msp_hub *h, int ms)`
  - `put` (function, line 180) `static int put(int fd, uint8_t cmd, const void *p, size_t n)`
  - `feeder_main` (function, line 184) `static void *feeder_main(void *arg)`
  - `scale_pcm` (function, line 241) `static void scale_pcm(uint8_t *b, size_t len, int volume)`
  - `play_pcm` (function, line 252) `static void play_pcm(track *k, int64_t pts, uint8_t *b, size_t len, int rate, int ch)`
  - `queue_pic` (function, line 284) `static void queue_pic(track *k, pic c)`
  - `read_msg` (function, line 303) `static int read_msg(track *k)`
  - `queue_pic` (function, line 316) `queue_pic(k, (pic)`
  - `reader_main` (function, line 342) `static void *reader_main(void *arg)`
  - `track_down` (function, line 354) `static void track_down(track *k)`
  - `track_up` (function, line 376) `static void track_up(track *k, int64_t from_us)`
  - `seek` (function, line 400) `static void seek(player *p, int64_t us)`
  - `player_close` (function, line 410) `static void player_close(player *p)`
  - `player_open` (function, line 425) `static void player_open(player *p, int node)`
  - `store` (function, line 432) `static int store(player *p, track *k, const mw_req *q)`
  - `serve` (function, line 445) `static void serve(msp_hub *h, const mw_req *q, mw_rep *rep)`
  - `msp_request` (function, line 504) `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep)`
  - `msp_advance` (function, line 516) `int msp_advance(msp_hub *h)`
  - `msp_next_ms` (function, line 532) `int msp_next_ms(msp_hub *h)`
  - `msp_lock_frame` (function, line 556) `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px)`
  - `msp_video_size` (function, line 570) `int msp_video_size(msp_hub *h, int node, int *w, int *h_px)`
  - `msp_get_state` (function, line 576) `msp_state msp_get_state(msp_hub *h, int node)`
  - `msp_size_serial` (function, line 597) `unsigned msp_size_serial(msp_hub *h)`
  - `msp_unlock_frame` (function, line 605) `void msp_unlock_frame(msp_hub *h)`
  - `msp_new` (function, line 607) `msp_hub *msp_new(int audio)`
  - `msp_ref` (function, line 622) `msp_hub *msp_ref(msp_hub *h)`
  - `stop_locked` (function, line 631) `static void stop_locked(msp_hub *h)`
  - `msp_stop` (function, line 640) `void msp_stop(msp_hub *h)`
  - `msp_unref` (function, line 647) `void msp_unref(msp_hub *h)`
  - `_GNU_SOURCE` (macro, line 9) `#define _GNU_SOURCE`
  - `PICS` (macro, line 24) `#define PICS`
  - `AUDIO_LEAD_US` (macro, line 25) `#define AUDIO_LEAD_US`
  - `RESUME_US` (macro, line 26) `#define RESUME_US`
  - `POLL_MS` (macro, line 27) `#define POLL_MS`
  - `MAX_PCM` (macro, line 28) `#define MAX_PCM`
  - `MAX_PIC_BYTES` (macro, line 29) `#define MAX_PIC_BYTES`
  - `GET` (macro, line 300) `#define GET(v)`
- Depends on: `include/audio_sink.h`, `include/media_decoder.h`, `include/mse_player.h`, `include/util.h`

## src/mse_store.c
- Doc: free_init_slot: if (s == NULL) return; for (uint32_t i = 0; i < s->ninit; ++i)...
- Layer: data_access
- Language: c
- Symbols:
  - `mst_open` (function, line 9) `void mst_open(mst_store *s, size_t max_bytes)`
  - `mst_close` (function, line 15) `void mst_close(mst_store *s)`
  - `copy` (function, line 23) `static uint8_t *copy(const uint8_t *d, size_t len)`
  - `free_init_slot` (function, line 30) `static long free_init_slot(const mst_store *s)`
  - `mst_set_init` (function, line 40) `mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len)`
  - `drop` (function, line 55) `static void drop(mst_store *s, size_t from, size_t to)`
  - `lower` (function, line 63) `static size_t lower(const mst_store *s, int64_t t)`
  - `mst_add` (function, line 72) `mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,
           ...`
  - `mst_set_file` (function, line 98) `mst_status mst_set_file(mst_store *s, int64_t end_us, const uint8_t *d, size_t len)`
  - `mst_remove` (function, line 114) `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us)`
  - `mst_find` (function, line 121) `long mst_find(const mst_store *s, int64_t t_us)`
  - `mst_ranges` (function, line 130) `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max)`
- Depends on: `include/mse_store.h`


Next: [KB_src_p14.md](KB_src_p14.md)
