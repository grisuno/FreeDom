# Subsystem: src (page 8 of 14)
Previous: [KB_src_p7.md](KB_src_p7.md)

## src/js_native.c
- Doc: jn_css_ok: __cssOk(decl): 1 when the cascade keeps `decl` ("prop: value") whole.
- Layer: utility
- Language: c
- Symbols:
  - `jn_class_id` (function, line 16) `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)`
  - `jn_host_eval` (function, line 26) `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)`
  - `jn_css_ok` (function, line 36) `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jn_seal` (function, line 276) `int jn_seal(js_context *ctx)`
  - `IMPL` (function, line 144) `* implementations move to IMPL (reached by the receiver's prototype chain), never seen by the page. * A page...`
  - `JN_SUPPORTS_MAX` (macro, line 14) `#define JN_SUPPORTS_MAX`
- Depends on: `include/css.h`, `include/js_idl.h`, `include/js_native.h`, `src/js_idl_len.inc`, `src/js_idl_parent.inc`, `src/js_native_internal.h`

## src/js_native_internal.h
- Doc: js_context: One engine value the host keeps for the lifetime of a context, out of the page's...
- Layer: utility
- Language: h
- Symbols:
  - `js_context` (struct, line 20)
  - `js_host_slot` (function, line 21) `JSValue *js_host_slot(struct js_context *ctx);`
  - `FREEDOM_JS_NATIVE_INTERNAL_H` (macro, line 6) `#define FREEDOM_JS_NATIVE_INTERNAL_H`
- Imported by: `src/js_canvas.c`, `src/js_crypto.c`, `src/js_cssom.c`, `src/js_custom_elements.c`, `src/js_doc_all.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_event_model.c`, `src/js_event_target.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_idl.c`, `src/js_inner_text.c`, `src/js_link.c`, `src/js_location.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_native.c`, `src/js_reflect.c`, `src/js_trusted.c`, `src/js_url.c`, `src/js_wasm.c`, `src/js_webauthn.c`, `src/js_webgl.c`

## src/js_policy.c
- Doc: eq_ci: js_policy — implementation: pure per-host JavaScript policy decision.
- Layer: business_logic
- Language: c
- Symbols:
  - `eq_ci` (function, line 12) `static int eq_ci(const char *a, const char *b)`
  - `jsp_enabled` (function, line 22) `bool jsp_enabled(jsp_mode mode, int host_allowlisted)`
  - `jsp_trusted` (function, line 31) `bool jsp_trusted(bool js_enabled, int host_allowlisted)`
  - `jsp_present_trusted` (function, line 35) `bool jsp_present_trusted(int host_allowlisted)`
  - `jsp_mode_from_str` (function, line 39) `jsp_mode jsp_mode_from_str(const char *s)`
  - `jsp_mode_str` (function, line 51) `const char *jsp_mode_str(jsp_mode mode)`
- Depends on: `include/js_policy.h`

## src/js_reflect.c
- Layer: utility
- Language: c
- Symbols:
  - `run` (function, line 393) `static int run(js_context *jc, const char *src, size_t len, const char *name)`
  - `jrf_install` (function, line 403) `int jrf_install(js_context *ctx)`
  - `jrf_install_navigator` (function, line 407) `int jrf_install_navigator(js_context *ctx)`
- Depends on: `include/js_reflect.h`, `src/js_native_internal.h`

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
  - `js_stack_limit_for` (function, line 554) `size_t js_stack_limit_for(size_t soft_stack)`
  - `process_soft_stack` (function, line 565) `static size_t process_soft_stack(void)`
  - `js_prime_stack_limit` (function, line 575) `void js_prime_stack_limit(void)`
  - `js_limits_default` (function, line 577) `js_limits js_limits_default(void)`
  - `limits_resolve` (function, line 586) `static js_limits limits_resolve(const js_limits *lim)`
  - `js_validate_source` (function, line 595) `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)`
  - `js_host_hide` (function, line 608) `static JSValue js_host_hide(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `install_host_hide` (function, line 619) `static int install_host_hide(JSContext *c)`
  - `js_context_new` (function, line 629) `js_status js_context_new(const js_limits *lim, js_context **out)`
  - `js_set_memory_limit` (function, line 677) `js_status js_set_memory_limit(js_context *ctx, size_t bytes)`
  - `js_context_free` (function, line 684) `void js_context_free(js_context *ctx)`
  - `deadline_in` (function, line 697) `static struct timespec deadline_in(uint64_t ms)`
  - `arm_deadline` (function, line 709) `static void arm_deadline(js_context *ctx, uint64_t budget_ms)`
  - `js_task_begin` (function, line 715) `void js_task_begin(js_context *ctx)`
  - `disarm_deadline` (function, line 724) `static void disarm_deadline(js_context *ctx)`
  - `js_set_time_budget` (function, line 733) `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)`
  - `js_eval` (function, line 738) `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)`
  - `js_eval_named` (function, line 742) `js_status js_eval_named(js_context *ctx, const char *src, size_t len,
                        con...`
  - `js_eval_named_at` (function, line 747) `js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,
                        ...`
  - `js_pump_jobs` (function, line 832) `int js_pump_jobs(js_context *ctx, int max_jobs)`
  - `js_eval_once` (function, line 851) `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)`
  - `js_result_free` (function, line 864) `void js_result_free(js_result *res)`
  - `js_set_current_script` (function, line 892) `void js_set_current_script(js_context *ctx, const char *src, const char *type)`
  - `js_context_raw` (function, line 928) `void *js_context_raw(js_context *ctx)`
  - `mod_set_meta` (function, line 960) `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)`
  - `mod_loader` (function, line 969) `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)`
  - `js_set_module_host` (function, line 1008) `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,
                        js...`
  - `mod_fail` (function, line 1023) `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,
      ...`
  - `js_eval_module` (function, line 1038) `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,
        ...`
  - `realm_of` (function, line 1105) `static JSContext *realm_of(js_context *c, JSValueConst g)`
  - `throw_named` (function, line 1118) `static JSValue throw_named(JSContext *ctx, const char *name, const char *msg)`
  - `m_realm_new` (function, line 1128) `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,
                     ...`
  - `m_realm_eval` (function, line 1144) `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,
                    ...`
  - `m_realm_clone` (function, line 1180) `static JSValue m_realm_clone(JSContext *ctx, JSValueConst this_val, int argc,
                   ...`
  - `js_install_realms` (function, line 1202) `js_status js_install_realms(js_context *ctx)`
  - `undefined` (function, line 527) `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...`
  - `mod_normalize` (function, line 1005) `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `JS_PROFILE_SLOTS` (macro, line 35) `#define JS_PROFILE_SLOTS`
  - `JS_PROFILE_KEY_MAX` (macro, line 36) `#define JS_PROFILE_KEY_MAX`
  - `JS_MODULE_URL_MAX` (macro, line 933) `#define JS_MODULE_URL_MAX`
- Depends on: `include/js_sandbox.h`

## src/js_trusted.c
- Doc: ws_payload: } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for...
- Layer: utility
- Language: c
- Symbols:
  - `jt_seed_ctx` (struct, line 671)
  - `jt_enable_open` (function, line 47) `jd_status jt_enable_open(js_context *ctx)`
  - `jt_enable_observers` (function, line 143) `jd_status jt_enable_observers(js_context *ctx)`
  - `jt_viewport_hint` (function, line 156) `jd_status jt_viewport_hint(js_context *ctx, int width, int height)`
  - `jt_geometry_changed` (function, line 170) `jd_status jt_geometry_changed(js_context *ctx)`
  - `jt_enable_windows` (function, line 238) `jd_status jt_enable_windows(js_context *ctx, int has_opener)`
  - `jt_take_opens` (function, line 262) `char *jt_take_opens(js_context *ctx)`
  - `jt_enable_ws` (function, line 339) `jd_status jt_enable_ws(js_context *ctx)`
  - `jt_ws_ops_free` (function, line 350) `void jt_ws_ops_free(jt_ws_op *ops, size_t n)`
  - `hex_nibble` (function, line 355) `static int hex_nibble(char c)`
  - `ws_payload` (function, line 362) `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)`
  - `jt_take_ws` (function, line 386) `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)`
  - `jt_ws_event` (function, line 437) `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `jt_enable_frames` (function, line 625) `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
  - `jt_seed_pair` (function, line 673) `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
  - `jt_enable_storage` (function, line 683) `jd_status jt_enable_storage(js_context *ctx, const char *blob, size_t len)`
  - `jt_take_storage` (function, line 703) `int jt_take_storage(js_context *ctx, char **out, size_t *len)`
  - `explicitly` (function, line 751) `* explicitly (no window, no document). Delivery is always a timer task. */
static const char JT_W...`
  - `jt_enable_worker` (function, line 833) `jd_status jt_enable_worker(js_context *ctx)`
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
  - `wbuf` (struct, line 390)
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
  - `jsl_key_at` (function, line 362) `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len)`
  - `jsl_get` (function, line 370) `int jsl_get(const jsl_doc *d, int node, const char *key)`
  - `jsl_get_str` (function, line 382) `const char *jsl_get_str(const jsl_doc *d, int node, const char *key)`
  - `wput` (function, line 392) `static void wput(wbuf *w, const char *s, size_t len)`
  - `wstr` (function, line 401) `static void wstr(wbuf *w, const char *s, size_t len)`
  - `wnum` (function, line 423) `static void wnum(wbuf *w, double v)`
  - `jsl_write` (function, line 431) `char *jsl_write(const jsl_doc *d, int node, size_t *len)`
  - `jsl_free` (function, line 472) `void jsl_free(jsl_doc *d)`
- Depends on: `include/json_lite.h`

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
  - `lks_new` (function, line 53) `lks_set *lks_new(void)`
  - `lks_free` (function, line 59) `void lks_free(lks_set *s)`
  - `same_text` (function, line 65) `static int same_text(const char *a, const char *b)`
  - `lks_applies` (function, line 69) `int lks_applies(const lks_entry *e)`
  - `find_entry` (function, line 73) `static size_t find_entry(const lks_set *s, const lks_item *it, const unsigned char *used, size_t ...`
  - `composition_differs` (function, line 83) `static int composition_differs(const lks_entry *a, size_t na, const lks_entry *b, size_t nb)`
  - `lks_sync` (function, line 95) `int lks_sync(lks_set *s, const lks_item *items, size_t n)`
  - `lks_count` (function, line 143) `size_t lks_count(const lks_set *s)`
  - `lks_at` (function, line 145) `const lks_entry *lks_at(const lks_set *s, size_t i)`
  - `lks_take_new` (function, line 149) `const lks_entry *lks_take_new(lks_set *s)`
  - `lks_deliver` (function, line 158) `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
- Depends on: `include/link_sheets.h`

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


Next: [KB_src_p9.md](KB_src_p9.md)
