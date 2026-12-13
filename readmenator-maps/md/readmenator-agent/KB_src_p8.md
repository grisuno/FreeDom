# Subsystem: src (page 8 of 13)
Previous: [KB_src_p7.md](KB_src_p7.md)

## src/js_webgl_consts.h
- Doc: WebGL constants (generated once from the GLES 2/3 headers plus the WebGL-only names).
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_JS_WEBGL_CONSTS_H` (macro, line 3) `#define FREEDOM_JS_WEBGL_CONSTS_H`
- Imported by: `src/js_webgl.c`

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
  - `mcv_audio` (function, line 55) `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels)`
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
  - `decoder_close` (function, line 148) `static void decoder_close(decoder_ctx *dc)`
  - `decoder_init` (function, line 166) `static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len)`
  - `frame_pts_us` (function, line 245) `static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback)`
  - `av_rescale_q` (function, line 247) `return av_rescale_q(f->pts, tb, (AVRational)`
  - `send_video_frame` (function, line 252) `static void send_video_frame(decoder_ctx *dc, int64_t pts_us)`
  - `send_audio_frame` (function, line 269) `static void send_audio_frame(decoder_ctx *dc, int64_t pts_us)`
  - `decode_segment` (function, line 291) `static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len)`
  - `decoder_confine` (function, line 387) `static int decoder_confine(void)`
  - `media_decoder_run` (function, line 399) `void media_decoder_run(int out_fd, int cmd_fd)`
  - `media_decoder_spawn` (function, line 470) `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd)`
  - `dropped` (function, line 370) `* the codec in permanent EOF state: every segment after the first decoded * one was silently dropped ("plays a...`
  - `fd` (function, line 490) `* prevent the Wayland display fd (inherited from the parent) from * surviving the exec. An inherited Wayland fd...`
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
- Doc: rd_until: #include <string.h> #include <sys/wait.h> #include <time.h> #include <unistd.h>...
- Layer: utility
- Language: c
- Symbols:
  - `now_ms` (function, line 20) `static int64_t now_ms(void)`
  - `rd_until` (function, line 27) `static int rd_until(int fd, void *dst, size_t n, int64_t deadline)`
  - `wr_all` (function, line 48) `static int wr_all(int fd, const void *src, size_t n)`
  - `collect` (function, line 60) `static void collect(int fd, mf_set *out, int64_t deadline)`
  - `mf_decode_media` (function, line 93) `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/media_decoder.h`, `include/media_frames.h`

## src/media_probe.c
- Doc: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void...
- Layer: utility
- Language: c
- Symbols:
  - `walk` (struct, line 14)
  - `mkv` (struct, line 113)
  - `boxes` (type_alias, line 13) `typedef struct walk { int boxes;`
  - `scale` (type_alias, line 112) `typedef struct mkv { uint64_t scale;`
  - `be32` (function, line 9) `static uint32_t be32(const uint8_t *p)`
  - `be64` (function, line 12) `static uint64_t be64(const uint8_t *p)`
  - `set_duration` (function, line 16) `static void set_duration(mpr_info *o, double d)`
  - `set_dims` (function, line 19) `static void set_dims(mpr_info *o, uint32_t w, uint32_t h)`
  - `mp4_walk` (function, line 28) `static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *tw, uint32_t *th,...`
  - `is_mp4` (function, line 77) `static int is_mp4(const uint8_t *d, size_t n)`
  - `vint` (function, line 87) `static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int *unknown)`
  - `ebml_uint` (function, line 101) `static uint64_t ebml_uint(const uint8_t *p, size_t n)`
  - `ebml_float` (function, line 107) `static double ebml_float(const uint8_t *p, size_t n)`
  - `mkv_walk` (function, line 115) `static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,
                   ...`
  - `mpr_probe` (function, line 161) `mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)`
- Depends on: `include/media_probe.h`

## src/msg_port.c
- Layer: utility
- Language: c
- Symbols:
  - `mp_init` (function, line 9) `void mp_init(mp_table *t)`
  - `find` (function, line 13) `static mp_chan *find(mp_table *t, uint64_t gid)`
  - `ok_ref` (function, line 19) `static int ok_ref(uint64_t gid, int side)`
  - `mp_transfer` (function, line 23) `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side)`
  - `mp_route` (function, line 39) `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest)`
  - `mp_close` (function, line 47) `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side)`
  - `mp_gone` (function, line 53) `void mp_gone(mp_table *t, uint32_t uid)`
  - `mp_parse` (function, line 60) `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap)`
- Depends on: `include/msg_port.h`

## src/nav_token.c
- Doc: nav_token -- per-tab navigation identity shared with fetch threads. spec/nav_token.md
- Layer: utility
- Language: c
- Symbols:
  - `nt_token` (struct, line 7)
  - `nt_new` (function, line 16) `nt_token *nt_new(void)`
  - `nt_ref` (function, line 26) `nt_token *nt_ref(nt_token *t)`
  - `nt_unref` (function, line 31) `void nt_unref(nt_token **tp)`
  - `nt_cancel` (function, line 38) `void nt_cancel(nt_token *t)`
  - `nt_cancelled` (function, line 42) `int nt_cancelled(const nt_token *t)`
  - `nt_set_foreground` (function, line 47) `void nt_set_foreground(nt_token *t, int on)`
  - `nt_foreground` (function, line 51) `int nt_foreground(const nt_token *t)`
  - `nt_id` (function, line 56) `uint64_t nt_id(const nt_token *t)`
  - `nt_route` (function, line 58) `nt_route_kind nt_route(const nt_token *job, const nt_token *active, nt_token *const *parked,
    ...`
- Depends on: `include/nav_token.h`

## src/net_guard.c
- Doc: net_guard -- see include/net_guard.h and spec/net_guard.md.
- Layer: utility
- Language: c
- Symbols:
  - `ng_v4_is_private` (function, line 12) `static int ng_v4_is_private(const unsigned char o[NG_V4_LEN])`
  - `ng_seg` (function, line 29) `static unsigned ng_seg(const unsigned char a[NG_V6_LEN], int i)`
  - `ng_v6_is_private` (function, line 33) `static int ng_v6_is_private(const unsigned char a[NG_V6_LEN])`
  - `ng_addr_is_private` (function, line 63) `int ng_addr_is_private(int family, const unsigned char *addr, size_t len)`
  - `ng_parse` (function, line 71) `static int ng_parse(const char *text, int *family, unsigned char out[NG_V6_LEN])`
  - `ng_text_is_private` (function, line 84) `int ng_text_is_private(const char *ip_text)`
  - `ng_host_is_ip` (function, line 91) `int ng_host_is_ip(const char *host)`
  - `ng_ci_eq` (function, line 97) `static int ng_ci_eq(const char *a, const char *b, size_t n)`
  - `ng_host_is_local` (function, line 107) `int ng_host_is_local(const char *host)`
  - `ng_decide` (function, line 121) `ng_verdict ng_decide(const ng_request *r, int peer_private)`
  - `decides` (function, line 40) `* IPv4 decides (:: and ::1 embed 0.0.0.0 and 0.0.0.1, both in 0/8). */ if (head_zero && (s[5] == 0 || s[5] ==...`
  - `NG_V4_LEN` (macro, line 8) `#define NG_V4_LEN`
  - `NG_V6_LEN` (macro, line 9) `#define NG_V6_LEN`
  - `NG_TEXT_MAX` (macro, line 10) `#define NG_TEXT_MAX`
- Depends on: `include/net_guard.h`

## src/net_realm.c
- Doc: ends_with_realm: True if the lowercased host (length n) ends with ".suffix" AND has at least one...
- Layer: utility
- Language: c
- Symbols:
  - `lower` (function, line 17) `static char lower(char c)`
  - `ends_with_realm` (function, line 23) `static int ends_with_realm(const char *host, size_t n, const char *suffix)`
  - `nr_classify_host` (function, line 34) `nr_realm nr_classify_host(const char *host)`
  - `host_of` (function, line 52) `static int host_of(const char *url, char *out, size_t out_size)`
  - `nr_classify_url` (function, line 68) `nr_realm nr_classify_url(const char *url)`
  - `nr_route_for` (function, line 74) `nr_route nr_route_for(const char *url, nr_config cfg)`
  - `nr_realm_allows_http` (function, line 88) `int nr_realm_allows_http(nr_realm r)`
  - `nr_realm_name` (function, line 94) `const char *nr_realm_name(nr_realm r)`
  - `nr_route_name` (function, line 103) `const char *nr_route_name(nr_route r)`
  - `NR_MAX_HOST` (macro, line 15) `#define NR_MAX_HOST`
- Depends on: `include/net_realm.h`

## src/os_sandbox.c
- Doc: os_prot_allowed: W^X mirror: mmap/mprotect keep their membership but lose any request that asks...
- Layer: utility
- Language: c
- Symbols:
  - `os_decoder_soft_denies` (function, line 63) `int os_decoder_soft_denies(long syscall_nr)`
  - `os_policy_allows` (function, line 69) `int os_policy_allows(long syscall_nr)`
  - `os_policy_size` (function, line 76) `size_t os_policy_size(void)`
  - `os_prot_allowed` (function, line 82) `int os_prot_allowed(long syscall_nr, unsigned long prot)`
  - `os_no_dump` (function, line 92) `os_status os_no_dump(void)`
  - `os_cap_memory` (function, line 110) `os_status os_cap_memory(size_t bytes)`
  - `excluded` (function, line 129) `* intentionally excluded (they need /proc remounting and a post-unshare fork). */
int os_namespac...`
  - `os_isolate_namespaces` (function, line 134) `os_status os_isolate_namespaces(void)`
  - `os_policy_allows` (function, line 146) `int os_policy_allows(long syscall_nr)`
  - `os_policy_size` (function, line 147) `size_t os_policy_size(void)`
  - `os_prot_allowed` (function, line 148) `int os_prot_allowed(long syscall_nr, unsigned long prot)`
  - `os_no_dump` (function, line 151) `os_status os_no_dump(void)`
  - `os_cap_memory` (function, line 152) `os_status os_cap_memory(size_t bytes)`
  - `os_harden` (function, line 154) `os_status os_harden(os_violation action)`
  - `os_harden_decoder` (function, line 155) `os_status os_harden_decoder(void)`
  - `os_namespace_flags` (function, line 157) `int os_namespace_flags(void)`
  - `os_isolate_namespaces` (function, line 158) `os_status os_isolate_namespaces(void)`
  - `os_helper_denies` (function, line 159) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 160) `os_status os_helper_harden(void)`
  - `harden_filter` (function, line 189) `static os_status harden_filter(os_violation action, int soft_open)`
  - `os_harden` (function, line 269) `os_status os_harden(os_violation action)`
  - `os_harden_decoder` (function, line 271) `os_status os_harden_decoder(void)`
  - `os_helper_denies` (function, line 291) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 297) `os_status os_helper_harden(void)`
  - `os_helper_denies` (function, line 329) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 330) `os_status os_helper_harden(void)`
  - `os_harden_decoder` (function, line 336) `os_status os_harden_decoder(void)`
  - `ll_create_ruleset` (function, line 354) `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,
                         ...`
  - `ll_add_rule` (function, line 359) `static long ll_add_rule(int fd, enum landlock_rule_type type,
                        const void ...`
  - `ll_restrict_self` (function, line 364) `static long ll_restrict_self(int fd, uint32_t flags)`
  - `ll_handled` (function, line 380) `static uint64_t ll_handled(int abi)`
  - `ll_read_access` (function, line 394) `static uint64_t ll_read_access(uint64_t handled)`
  - `ll_file_access` (function, line 400) `static uint64_t ll_file_access(uint64_t handled)`
  - `os_landlock_abi` (function, line 411) `int os_landlock_abi(void)`
  - `os_landlock_restrict` (function, line 417) `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
  - `os_landlock_abi` (function, line 460) `int os_landlock_abi(void)`
  - `os_landlock_restrict` (function, line 461) `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
  - `number` (function, line 201) `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD | BPF_W |...`
  - `headroom` (function, line 256) `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));`
  - `fields` (function, line 429) `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...`
  - `_GNU_SOURCE` (macro, line 13) `#define _GNU_SOURCE`
  - `OS_ALLOWED_N` (macro, line 51) `#define OS_ALLOWED_N`
  - `OS_SOFT_OPEN_N` (macro, line 61) `#define OS_SOFT_OPEN_N`
  - `__has_feature` (macro, line 103) `#define __has_feature(x)`
  - `OS_UNDER_ASAN` (macro, line 106) `#define OS_UNDER_ASAN`
  - `OS_SECCOMP_ARCH` (macro, line 184) `#  define OS_SECCOMP_ARCH`
  - `OS_SECCOMP_ARCH` (macro, line 186) `#  define OS_SECCOMP_ARCH`
  - `OS_HELPER_DENIED_N` (macro, line 289) `#define OS_HELPER_DENIED_N`
  - `LL_FS_BASE` (macro, line 369) `#define LL_FS_BASE`
- Depends on: `include/os_sandbox.h`

## src/page_load.c
- Doc: css_sink: c[n] = '\0'; return c; } void pgl_css_free(pgl_css *c) { if (c == NULL) return; for...
- Layer: presentation
- Language: c
- Symbols:
  - `pgl_fonts` (struct, line 96)
  - `dup_n` (function, line 21) `static char *dup_n(const char *s, size_t n)`
  - `pgl_css_free` (function, line 30) `void pgl_css_free(pgl_css *c)`
  - `css_sink` (function, line 40) `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)`
  - `pgl_run` (function, line 70) `void pgl_run(pgl_load *l)`
  - `pgl_fonts_new` (function, line 108) `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
      ...`
  - `fetch_keep` (function, line 130) `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `fetch_kept` (function, line 144) `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `pgl_fonts_run` (function, line 157) `void pgl_fonts_run(pgl_fonts *f)`
  - `pgl_fonts_apply` (function, line 162) `int pgl_fonts_apply(pgl_fonts *f)`
  - `pgl_fonts_url` (function, line 167) `const char *pgl_fonts_url(const pgl_fonts *f)`
  - `pgl_fonts_free` (function, line 169) `void pgl_fonts_free(pgl_fonts *f)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
  - `PGL_CSS_MAX_SHEETS` (macro, line 17) `#define PGL_CSS_MAX_SHEETS`
  - `PGL_CSS_MAX_BYTES` (macro, line 18) `#define PGL_CSS_MAX_BYTES`
  - `PGL_FONTS_MAX` (macro, line 19) `#define PGL_FONTS_MAX`
- Depends on: `include/link_nav.h`, `include/page_load.h`, `include/prefetch.h`, `include/url.h`, `include/webfont_load.h`


Next: [KB_src_p9.md](KB_src_p9.md)
