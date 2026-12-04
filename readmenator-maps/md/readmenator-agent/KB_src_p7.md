# Subsystem: src (page 7 of 11)
Previous: [KB_src_p6.md](KB_src_p6.md)

## src/js_sandbox.c
- Doc: js_mem_state: We enforce the heap cap ourselves (not via JS_SetMemoryLimit, whose check runs...
- Layer: utility
- Language: c
- Symbols:
  - `js_mem_state` (struct, line 29)
  - `js_context` (struct, line 38)
  - `limit` (type_alias, line 29) `typedef struct js_mem_state { size_t limit;`
  - `js_host_slot` (function, line 78) `JSValue *js_host_slot(struct js_context *ctx)`
  - `rej_remove` (function, line 84) `static void rej_remove(js_context *c, size_t i)`
  - `js_rejection_cb` (function, line 92) `static void js_rejection_cb(JSContext *jc, JSValueConst promise, JSValueConst reason,
           ...`
  - `rej_report` (function, line 111) `static void rej_report(js_context *c)`
  - `jm_malloc` (function, line 136) `static void *jm_malloc(void *opaque, size_t size)`
  - `jm_calloc` (function, line 144) `static void *jm_calloc(void *opaque, size_t count, size_t size)`
  - `jm_free` (function, line 154) `static void jm_free(void *opaque, void *ptr)`
  - `jm_realloc` (function, line 160) `static void *jm_realloc(void *opaque, void *ptr, size_t size)`
  - `jm_usable_size` (function, line 170) `static size_t jm_usable_size(const void *ptr)`
  - `host_dup` (function, line 180) `static char *host_dup(const char *src, size_t len)`
  - `timespec_reached` (function, line 189) `static int timespec_reached(const struct timespec *now, const struct timespec *deadline)`
  - `timespec_diff_ms` (function, line 194) `static long timespec_diff_ms(const struct timespec *a, const struct timespec *b)`
  - `profile_sample` (function, line 199) `static void profile_sample(js_context *c, unsigned weight_ms)`
  - `js_profile_enable` (function, line 231) `void js_profile_enable(js_context *ctx)`
  - `js_profile_report` (function, line 237) `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
  - `throw_key` (function, line 260) `static void throw_key(JSContext *ctx, JSValueConst obj, char *key, size_t cap)`
  - `throw_hook_cb` (function, line 317) `static void throw_hook_cb(JSContext *ctx, JSValueConst obj, void *opaque)`
  - `js_throws_enable` (function, line 337) `void js_throws_enable(js_context *ctx)`
  - `js_throws_report` (function, line 343) `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
  - `m_fb_report` (function, line 365) `static JSValue m_fb_report(JSContext *jsctx, JSValueConst this_val, int argc, JSValueConst *argv,...`
  - `js_devtools_enable` (function, line 381) `void js_devtools_enable(js_context *ctx)`
  - `js_devtools_expose` (function, line 387) `js_status js_devtools_expose(js_context *ctx)`
  - `js_interrupt_cb` (function, line 403) `static int js_interrupt_cb(JSRuntime *rt, void *opaque)`
  - `is_ascii_digit` (function, line 427) `static int is_ascii_digit(char c)`
  - `js_loc_from_stack` (function, line 429) `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap,
                      i...`
  - `js_stack_limit_for` (function, line 548) `size_t js_stack_limit_for(size_t soft_stack)`
  - `process_soft_stack` (function, line 559) `static size_t process_soft_stack(void)`
  - `js_prime_stack_limit` (function, line 569) `void js_prime_stack_limit(void)`
  - `js_limits_default` (function, line 571) `js_limits js_limits_default(void)`
  - `limits_resolve` (function, line 580) `static js_limits limits_resolve(const js_limits *lim)`
  - `js_validate_source` (function, line 589) `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)`
  - `js_context_new` (function, line 600) `js_status js_context_new(const js_limits *lim, js_context **out)`
  - `js_context_free` (function, line 641) `void js_context_free(js_context *ctx)`
  - `deadline_in` (function, line 654) `static struct timespec deadline_in(uint64_t ms)`
  - `arm_deadline` (function, line 666) `static void arm_deadline(js_context *ctx, uint64_t budget_ms)`
  - `js_task_begin` (function, line 672) `void js_task_begin(js_context *ctx)`
  - `disarm_deadline` (function, line 681) `static void disarm_deadline(js_context *ctx)`
  - `js_set_time_budget` (function, line 690) `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)`
  - `js_eval` (function, line 695) `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)`
  - `js_eval_named` (function, line 699) `js_status js_eval_named(js_context *ctx, const char *src, size_t len,
                        con...`
  - `js_pump_jobs` (function, line 782) `int js_pump_jobs(js_context *ctx, int max_jobs)`
  - `js_eval_once` (function, line 801) `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)`
  - `js_result_free` (function, line 814) `void js_result_free(js_result *res)`
  - `js_set_current_script` (function, line 842) `void js_set_current_script(js_context *ctx, const char *src, const char *type)`
  - `js_context_raw` (function, line 878) `void *js_context_raw(js_context *ctx)`
  - `mod_set_meta` (function, line 910) `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)`
  - `mod_loader` (function, line 919) `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)`
  - `js_set_module_host` (function, line 958) `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,
                        js...`
  - `mod_fail` (function, line 973) `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,
      ...`
  - `js_eval_module` (function, line 988) `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,
        ...`
  - `realm_of` (function, line 1055) `static JSContext *realm_of(js_context *c, JSValueConst g)`
  - `throw_named` (function, line 1068) `static JSValue throw_named(JSContext *ctx, const char *name, const char *msg)`
  - `m_realm_new` (function, line 1078) `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,
                     ...`
  - `m_realm_eval` (function, line 1092) `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,
                    ...`
  - `m_realm_clone` (function, line 1128) `static JSValue m_realm_clone(JSContext *ctx, JSValueConst this_val, int argc,
                   ...`
  - `js_install_realms` (function, line 1150) `js_status js_install_realms(js_context *ctx)`
  - `undefined` (function, line 521) `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...`
  - `mod_normalize` (function, line 955) `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `JS_PROFILE_SLOTS` (macro, line 35) `#define JS_PROFILE_SLOTS`
  - `JS_PROFILE_KEY_MAX` (macro, line 36) `#define JS_PROFILE_KEY_MAX`
  - `JS_MODULE_URL_MAX` (macro, line 883) `#define JS_MODULE_URL_MAX`
- Depends on: `include/js_sandbox.h`

## src/js_trusted.c
- Doc: ws_payload: } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for...
- Layer: utility
- Language: c
- Symbols:
  - `jt_seed_ctx` (struct, line 633)
  - `jt_enable_open` (function, line 44) `jd_status jt_enable_open(js_context *ctx)`
  - `jt_enable_observers` (function, line 124) `jd_status jt_enable_observers(js_context *ctx)`
  - `jt_viewport_hint` (function, line 137) `jd_status jt_viewport_hint(js_context *ctx, int width)`
  - `jt_geometry_changed` (function, line 151) `jd_status jt_geometry_changed(js_context *ctx)`
  - `jt_enable_windows` (function, line 219) `jd_status jt_enable_windows(js_context *ctx, int has_opener)`
  - `jt_take_opens` (function, line 243) `char *jt_take_opens(js_context *ctx)`
  - `jt_enable_ws` (function, line 320) `jd_status jt_enable_ws(js_context *ctx)`
  - `jt_ws_ops_free` (function, line 331) `void jt_ws_ops_free(jt_ws_op *ops, size_t n)`
  - `hex_nibble` (function, line 336) `static int hex_nibble(char c)`
  - `ws_payload` (function, line 343) `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)`
  - `jt_take_ws` (function, line 367) `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)`
  - `jt_ws_event` (function, line 418) `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `jt_enable_frames` (function, line 589) `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
  - `jt_seed_pair` (function, line 635) `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
  - `jt_enable_storage` (function, line 645) `jd_status jt_enable_storage(js_context *ctx, const char *blob, size_t len)`
  - `jt_take_storage` (function, line 665) `int jt_take_storage(js_context *ctx, char **out, size_t *len)`
  - `explicitly` (function, line 713) `* explicitly (no window, no document). Delivery is always a timer task. */
static const char JT_W...`
  - `jt_enable_worker` (function, line 795) `jd_status jt_enable_worker(js_context *ctx)`
  - `JT_IO_MAX_STR` (macro, line 57) `#define JT_IO_MAX_STR`
- Depends on: `include/js_trusted.h`, `include/web_storage.h`, `src/js_native_internal.h`

## src/js_wasm.c
- Doc: name_js: } } static JSValue to_js(JSContext *ctx, const wasm_val_t *v) { switch (v->kind) { case...
- Layer: utility
- Language: c
- Symbols:
  - `jw_mod` (struct, line 30)
  - `jw_host` (struct, line 37)
  - `jw_inst` (struct, line 45)
  - `refs` (type_alias, line 29) `typedef struct jw_mod { int refs;`
  - `jw_inst` (type_alias, line 34) `typedef struct jw_inst jw_inst;`
  - `jw_throw` (function, line 64) `static JSValue jw_throw(JSContext *ctx, const char *name, const char *msg)`
  - `jw_ready` (function, line 71) `static int jw_ready(void)`
  - `mod_unref` (function, line 82) `static void mod_unref(jw_mod *m)`
  - `inst_unref` (function, line 88) `static void inst_unref(JSRuntime *rt, jw_inst *in)`
  - `mod_finalizer` (function, line 132) `static void mod_finalizer(JSRuntime *rt, JSValue v)`
  - `inst_finalizer` (function, line 137) `static void inst_finalizer(JSRuntime *rt, JSValue v)`
  - `inst_mark` (function, line 146) `static void inst_mark(JSRuntime *rt, JSValueConst v, JS_MarkFunc *mark)`
  - `bytes_of` (function, line 159) `static int bytes_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n)`
  - `to_wasm` (function, line 182) `static int to_wasm(JSContext *ctx, JSValueConst v, wasm_valkind_t k, wasm_val_t *out)`
  - `to_js` (function, line 194) `static JSValue to_js(JSContext *ctx, const wasm_val_t *v)`
  - `name_js` (function, line 205) `static JSValue name_js(JSContext *ctx, const wasm_name_t *n)`
  - `kind_name` (function, line 212) `static const char *kind_name(wasm_externkind_t k)`
  - `export_of` (function, line 223) `static wasm_extern_t *export_of(const jw_inst *in, int32_t idx, wasm_externkind_t k)`
  - `n_validate` (function, line 231) `static JSValue n_validate(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_compile` (function, line 243) `static JSValue n_compile(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_mod_imports` (function, line 266) `static JSValue n_mod_imports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_mod_exports` (function, line 287) `static JSValue n_mod_exports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_call` (function, line 347) `static JSValue n_call(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
      ...`
  - `inst_arg` (function, line 503) `static jw_inst *inst_arg(JSContext *ctx, int argc, JSValueConst *argv)`
  - `n_mem_buffer` (function, line 510) `static JSValue n_mem_buffer(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_mem_grow` (function, line 525) `static JSValue n_mem_grow(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `global_arg` (function, line 536) `static wasm_global_t *global_arg(JSContext *ctx, jw_inst *in, int argc, JSValueConst *argv)`
  - `n_global_get` (function, line 544) `static JSValue n_global_get(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_global_set` (function, line 556) `static JSValue n_global_set(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_table_len` (function, line 573) `static JSValue n_table_len(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jw_install` (function, line 657) `jd_status jw_install(js_context *ctx)`
- Depends on: `include/freedom_config.h`, `include/js_wasm.h`, `include/wamr_glue.h`, `src/js_native_internal.h`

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

## src/media_decoder.c
- Doc: mem_pb_free: Frees what mem_open attached to a context (the copy and the AVIO); the context...
- Layer: utility
- Language: c
- Symbols:
  - `mem_src` (struct, line 54)
  - `decoder_ctx` (struct, line 122)
  - `out_fd` (type_alias, line 121) `typedef struct decoder_ctx { int out_fd;`
  - `open` (function, line 18) `*
 * Sandbox: the decoder needs open() for shared libraries (.so loading) and
 * brk/mmap for FFm...`
  - `mem_read` (function, line 56) `static int mem_read(void *o, uint8_t *buf, int n)`
  - `mem_seek` (function, line 66) `static int64_t mem_seek(void *o, int64_t off, int whence)`
  - `mem_pb_free` (function, line 79) `static void mem_pb_free(AVIOContext *pb)`
  - `mem_close` (function, line 87) `static void mem_close(AVFormatContext **f)`
  - `mem_open` (function, line 95) `static AVFormatContext *mem_open(const uint8_t *data, size_t len)`
  - `decoder_close` (function, line 146) `static void decoder_close(decoder_ctx *dc)`
  - `decoder_init` (function, line 164) `static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len)`
  - `frame_pts_us` (function, line 254) `static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback)`
  - `av_rescale_q` (function, line 256) `return av_rescale_q(f->pts, tb, (AVRational)`
  - `send_video_frame` (function, line 261) `static void send_video_frame(decoder_ctx *dc, int64_t pts_us)`
  - `send_audio_frame` (function, line 281) `static void send_audio_frame(decoder_ctx *dc, int64_t pts_us)`
  - `decode_segment` (function, line 315) `static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len)`
  - `media_decoder_run` (function, line 404) `void media_decoder_run(int out_fd, int cmd_fd)`
  - `media_decoder_spawn` (function, line 474) `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd)`
  - `dropped` (function, line 394) `* the codec in permanent EOF state: every segment after the first decoded * one was silently dropped ("plays a...`
  - `fd` (function, line 494) `* prevent the Wayland display fd (inherited from the parent) from * surviving the exec. An inherited Wayland fd...`
  - `_POSIX_C_SOURCE` (macro, line 23) `#define _POSIX_C_SOURCE`
- Depends on: `include/media_decoder.h`, `include/util.h`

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
  - `os_policy_allows` (function, line 52) `int os_policy_allows(long syscall_nr)`
  - `os_policy_size` (function, line 59) `size_t os_policy_size(void)`
  - `os_prot_allowed` (function, line 65) `int os_prot_allowed(long syscall_nr, unsigned long prot)`
  - `os_no_dump` (function, line 75) `os_status os_no_dump(void)`
  - `excluded` (function, line 89) `* intentionally excluded (they need /proc remounting and a post-unshare fork). */
int os_namespac...`
  - `os_isolate_namespaces` (function, line 94) `os_status os_isolate_namespaces(void)`
  - `os_policy_allows` (function, line 106) `int os_policy_allows(long syscall_nr)`
  - `os_policy_size` (function, line 107) `size_t os_policy_size(void)`
  - `os_prot_allowed` (function, line 108) `int os_prot_allowed(long syscall_nr, unsigned long prot)`
  - `os_no_dump` (function, line 111) `os_status os_no_dump(void)`
  - `os_harden` (function, line 113) `os_status os_harden(os_violation action)`
  - `os_namespace_flags` (function, line 115) `int os_namespace_flags(void)`
  - `os_isolate_namespaces` (function, line 116) `os_status os_isolate_namespaces(void)`
  - `os_harden` (function, line 145) `os_status os_harden(os_violation action)`
  - `ll_create_ruleset` (function, line 239) `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,
                         ...`
  - `ll_add_rule` (function, line 244) `static long ll_add_rule(int fd, enum landlock_rule_type type,
                        const void ...`
  - `ll_restrict_self` (function, line 249) `static long ll_restrict_self(int fd, uint32_t flags)`
  - `ll_handled` (function, line 265) `static uint64_t ll_handled(int abi)`
  - `ll_read_access` (function, line 279) `static uint64_t ll_read_access(uint64_t handled)`
  - `os_landlock_abi` (function, line 285) `int os_landlock_abi(void)`
  - `os_landlock_restrict` (function, line 291) `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
  - `os_landlock_abi` (function, line 331) `int os_landlock_abi(void)`
  - `os_landlock_restrict` (function, line 332) `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
  - `number` (function, line 157) `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD | BPF_W |...`
  - `headroom` (function, line 203) `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));`
  - `fields` (function, line 303) `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...`
  - `_GNU_SOURCE` (macro, line 13) `#define _GNU_SOURCE`
  - `OS_ALLOWED_N` (macro, line 50) `#define OS_ALLOWED_N`
  - `OS_SECCOMP_ARCH` (macro, line 140) `#  define OS_SECCOMP_ARCH`
  - `OS_SECCOMP_ARCH` (macro, line 142) `#  define OS_SECCOMP_ARCH`
  - `LL_FS_BASE` (macro, line 254) `#define LL_FS_BASE`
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


Next: [KB_src_p8.md](KB_src_p8.md)
