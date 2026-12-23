# Subsystem: src (page 11 of 19)
Previous: [KB_src_p10.md](KB_src_p10.md)

## src/js_trusted.c
- Doc: ws_payload: } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for...
- Layer: utility
- Language: c
- Symbols:
  - `jt_seed_ctx` (struct, line 695)
  - `jt_enable_open` (function, line 47) `jd_status jt_enable_open(js_context *ctx)`
  - `jt_enable_observers` (function, line 156) `jd_status jt_enable_observers(js_context *ctx)`
  - `jt_viewport_hint` (function, line 169) `jd_status jt_viewport_hint(js_context *ctx, int width, int height)`
  - `jt_geometry_changed` (function, line 183) `jd_status jt_geometry_changed(js_context *ctx)`
  - `jt_enable_windows` (function, line 251) `jd_status jt_enable_windows(js_context *ctx, int has_opener)`
  - `jt_take_opens` (function, line 275) `char *jt_take_opens(js_context *ctx)`
  - `jt_enable_ws` (function, line 352) `jd_status jt_enable_ws(js_context *ctx)`
  - `jt_ws_ops_free` (function, line 363) `void jt_ws_ops_free(jt_ws_op *ops, size_t n)`
  - `hex_nibble` (function, line 368) `static int hex_nibble(char c)`
  - `ws_payload` (function, line 375) `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)`
  - `jt_take_ws` (function, line 399) `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)`
  - `jt_ws_event` (function, line 450) `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `jt_enable_frames` (function, line 649) `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
  - `jt_seed_pair` (function, line 697) `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
  - `jt_enable_storage` (function, line 707) `jd_status jt_enable_storage(js_context *ctx, const char *blob, size_t len)`
  - `jt_take_storage` (function, line 727) `int jt_take_storage(js_context *ctx, char **out, size_t *len)`
  - `explicitly` (function, line 775) `* explicitly (no window, no document). Delivery is always a timer task. */
static const char JT_W...`
  - `jt_enable_worker` (function, line 863) `jd_status jt_enable_worker(js_context *ctx)`
  - `JT_IO_MAX_STR` (macro, line 60) `#define JT_IO_MAX_STR`
- Depends on: `include/js_trusted.h`, `include/web_storage.h`, `src/js_native_internal.h`

## src/js_url.c
- Doc: parts: "    toJSON(){ return V(this)[HREF]; }\n" "    static canParse(url,base=undefined){...
- Layer: utility
- Language: c
- Symbols:
  - `URLSearchParams` (class, line 28)
  - `URL` (class, line 56)
  - `parts` (function, line 77) `static JSValue parts(JSContext *ctx, uw_status st, uw_url *u)`
  - `ju_parse` (function, line 90) `static JSValue ju_parse(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `ju_set` (function, line 108) `static JSValue ju_set(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `ju_install` (function, line 129) `int ju_install(js_context *jc)`
- Depends on: `include/js_url.h`, `include/url_whatwg.h`, `src/js_native_internal.h`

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
  - `jw_install` (function, line 676) `jd_status jw_install(js_context *ctx)`
- Depends on: `include/freedom_config.h`, `include/js_wasm.h`, `include/wamr_glue.h`, `src/js_native_internal.h`

## src/js_webauthn.c
- Layer: utility
- Language: c
- Symbols:
  - `jwa_install` (function, line 102) `int jwa_install(js_context *jc)`
- Depends on: `include/js_webauthn.h`, `src/js_native_internal.h`

## src/js_webgl.c
- Doc: n_create: for (uint32_t i = 0; i < GLW_MAX_CONTEXTS; ++i) free(st->s[i].b); free(st); } static...
- Layer: utility
- Language: c
- Symbols:
  - `jgl_stream` (struct, line 16)
  - `jgl_state` (struct, line 18)
  - `exec` (type_alias, line 17) `typedef struct jgl_state { jgl_exec_fn exec;`
  - `jgl_finalizer` (function, line 26) `static void jgl_finalizer(JSRuntime *rt, JSValue val)`
  - `st_of` (function, line 35) `static jgl_state *st_of(JSValueConst v)`
  - `stream_of` (function, line 37) `static jgl_stream *stream_of(JSContext *ctx, jgl_state *st, JSValueConst id)`
  - `n_create` (function, line 44) `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `blob_of` (function, line 61) `static int blob_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n, const char **tmp)`
  - `n_op` (function, line 88) `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_size` (function, line 130) `static JSValue n_size(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jgl_install` (function, line 479) `jd_status jgl_install(js_context *ctx, jgl_exec_fn exec, void *user)`
- Depends on: `include/gl_wire.h`, `include/js_webgl.h`, `src/js_native_internal.h`, `src/js_webgl_consts.h`

## src/js_webgl_consts.h
- Doc: WebGL constants (generated once from the GLES 2/3 headers plus the WebGL-only names).
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_JS_WEBGL_CONSTS_H` (macro, line 3) `#define FREEDOM_JS_WEBGL_CONSTS_H`
- Imported by: `src/js_webgl.c`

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
  - `decoder_close` (function, line 150) `static void decoder_close(decoder_ctx *dc)`
  - `video_init` (function, line 166) `static int video_init(decoder_ctx *dc)`
  - `decoder_init` (function, line 189) `static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len)`
  - `frame_pts_us` (function, line 250) `static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback)`
  - `av_rescale_q` (function, line 252) `return av_rescale_q(f->pts, tb, (AVRational)`
  - `shifted` (function, line 256) `static int64_t shifted(int64_t pts_us, int64_t by_us)`
  - `send_video_frame` (function, line 262) `static void send_video_frame(decoder_ctx *dc, int64_t pts_us)`
  - `send_audio_frame` (function, line 280) `static void send_audio_frame(decoder_ctx *dc, int64_t pts_us)`
  - `decode_segment` (function, line 303) `static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len)`
  - `drain` (function, line 397) `static void drain(decoder_ctx *dc)`
  - `restart` (function, line 417) `static void restart(decoder_ctx *dc)`
  - `decoder_confine` (function, line 434) `static int decoder_confine(void)`
  - `media_decoder_run` (function, line 446) `void media_decoder_run(int out_fd, int cmd_fd)`
  - `media_decoder_spawn` (function, line 511) `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd)`
  - `dropped` (function, line 388) `* the codec in permanent EOF state: every segment after the first decoded * one was silently dropped ("plays a...`
  - `fd` (function, line 531) `* prevent the Wayland display fd (inherited from the parent) from * surviving the exec. An inherited Wayland fd...`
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
  - `now_ns` (function, line 75) `static uint64_t now_ns(void)`
  - `raw_pos` (function, line 83) `static int64_t raw_pos(const player *p, uint64_t t)`
  - `set_pos` (function, line 90) `static void set_pos(player *p, int64_t us, uint64_t t)`
  - `run` (function, line 92) `static void run(player *p, int on, uint64_t t)`
  - `data_end` (function, line 101) `static int64_t data_end(const player *p, int64_t pos)`
  - `tracks_ready` (function, line 122) `static int tracks_ready(const player *p)`
  - `pic_free` (function, line 128) `static void pic_free(pic *c)`
  - `show` (function, line 130) `static void show(player *p, track *k)`
  - `step` (function, line 140) `static void step(player *p, uint64_t t)`
  - `wait_ms` (function, line 171) `static void wait_ms(msp_hub *h, int ms)`
  - `put` (function, line 179) `static int put(int fd, uint8_t cmd, const void *p, size_t n)`
  - `feeder_main` (function, line 183) `static void *feeder_main(void *arg)`
  - `scale_pcm` (function, line 237) `static void scale_pcm(uint8_t *b, size_t len, int volume)`
  - `play_pcm` (function, line 248) `static void play_pcm(track *k, int64_t pts, uint8_t *b, size_t len, int rate, int ch)`
  - `queue_pic` (function, line 280) `static void queue_pic(track *k, pic c)`
  - `read_msg` (function, line 299) `static int read_msg(track *k)`
  - `queue_pic` (function, line 312) `queue_pic(k, (pic)`
  - `reader_main` (function, line 338) `static void *reader_main(void *arg)`
  - `track_down` (function, line 350) `static void track_down(track *k)`
  - `track_up` (function, line 372) `static void track_up(track *k, int64_t from_us)`
  - `seek` (function, line 396) `static void seek(player *p, int64_t us)`
  - `player_close` (function, line 406) `static void player_close(player *p)`
  - `player_open` (function, line 421) `static void player_open(player *p, int node)`
  - `store` (function, line 428) `static int store(player *p, track *k, const mw_req *q)`
  - `serve` (function, line 436) `static void serve(msp_hub *h, const mw_req *q, mw_rep *rep)`
  - `msp_request` (function, line 487) `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep)`
  - `msp_advance` (function, line 499) `int msp_advance(msp_hub *h)`
  - `msp_next_ms` (function, line 515) `int msp_next_ms(msp_hub *h)`
  - `msp_lock_frame` (function, line 539) `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px)`
  - `msp_video_size` (function, line 553) `int msp_video_size(msp_hub *h, int node, int *w, int *h_px)`
  - `msp_size_serial` (function, line 559) `unsigned msp_size_serial(msp_hub *h)`
  - `msp_unlock_frame` (function, line 567) `void msp_unlock_frame(msp_hub *h)`
  - `msp_new` (function, line 569) `msp_hub *msp_new(int audio)`
  - `msp_ref` (function, line 584) `msp_hub *msp_ref(msp_hub *h)`
  - `stop_locked` (function, line 593) `static void stop_locked(msp_hub *h)`
  - `msp_stop` (function, line 599) `void msp_stop(msp_hub *h)`
  - `msp_unref` (function, line 606) `void msp_unref(msp_hub *h)`
  - `_GNU_SOURCE` (macro, line 9) `#define _GNU_SOURCE`
  - `PICS` (macro, line 24) `#define PICS`
  - `AUDIO_LEAD_US` (macro, line 25) `#define AUDIO_LEAD_US`
  - `RESUME_US` (macro, line 26) `#define RESUME_US`
  - `POLL_MS` (macro, line 27) `#define POLL_MS`
  - `MAX_PCM` (macro, line 28) `#define MAX_PCM`
  - `MAX_PIC_BYTES` (macro, line 29) `#define MAX_PIC_BYTES`
  - `GET` (macro, line 296) `#define GET(v)`
- Depends on: `include/audio_sink.h`, `include/media_decoder.h`, `include/mse_player.h`, `include/util.h`


Next: [KB_src_p12.md](KB_src_p12.md)
