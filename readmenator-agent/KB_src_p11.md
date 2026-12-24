# Subsystem: src (page 11 of 19)
Previous: [KB_src_p10.md](KB_src_p10.md)

## src/js_named.c
- Layer: utility
- Language: c
- Symbols:
  - `named_own` (function, line 14) `static int named_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop)`
  - `jnm_install` (function, line 45) `int jnm_install(js_context *jc)`
- Depends on: `include/dom.h`, `include/js_dom.h`, `include/js_named.h`, `src/js_native_internal.h`

## src/js_native.c
- Doc: jn_css_ok: __cssOk(decl): 1 when the cascade keeps `decl` ("prop: value") whole.
- Layer: utility
- Language: c
- Symbols:
  - `jn_class_id` (function, line 16) `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)`
  - `jn_host_eval` (function, line 26) `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)`
  - `jn_css_ok` (function, line 36) `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jn_seal` (function, line 288) `int jn_seal(js_context *ctx)`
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
- Imported by: `src/js_addons.c`, `src/js_adopt.c`, `src/js_blob.c`, `src/js_canvas.c`, `src/js_clipboard.c`, `src/js_collection.c`, `src/js_console.c`, `src/js_cookie.c`, `src/js_crypto.c`, `src/js_cssom.c`, `src/js_cssrule.c`, `src/js_custom_elements.c`, `src/js_doc_all.c`, `src/js_doc_write.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dynscript.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_event_model.c`, `src/js_event_target.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_idl.c`, `src/js_inner_text.c`, `src/js_link.c`, `src/js_location.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_named.c`, `src/js_native.c`, `src/js_range.c`, `src/js_reflect.c`, `src/js_text.c`, `src/js_trusted.c`, `src/js_url.c`, `src/js_wasm.c`, `src/js_web.c`, `src/js_webauthn.c`, `src/js_webgl.c`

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

## src/js_range.c
- Layer: utility
- Language: c
- Symbols:
  - `jrg_install` (function, line 169) `int jrg_install(js_context *jc)`
- Depends on: `include/js_range.h`, `src/js_native_internal.h`

## src/js_reflect.c
- Layer: utility
- Language: c
- Symbols:
  - `run` (function, line 437) `static int run(js_context *jc, const char *src, size_t len, const char *name)`
  - `jrf_install` (function, line 447) `int jrf_install(js_context *ctx)`
  - `jrf_install_navigator` (function, line 452) `int jrf_install_navigator(js_context *ctx)`
- Depends on: `include/js_reflect.h`, `src/js_native_internal.h`

## src/js_sandbox.c
- Doc: js_mem_state: We enforce the heap cap ourselves (not via JS_SetMemoryLimit, whose check runs...
- Layer: utility
- Language: c
- Symbols:
  - `js_mem_state` (struct, line 29)
  - `js_context` (struct, line 38)
  - `limit` (type_alias, line 29) `typedef struct js_mem_state { size_t limit;`
  - `js_host_slot` (function, line 83) `JSValue *js_host_slot(struct js_context *ctx)`
  - `rej_remove` (function, line 89) `static void rej_remove(js_context *c, size_t i)`
  - `js_rejection_cb` (function, line 98) `static void js_rejection_cb(JSContext *jc, JSValueConst promise, JSValueConst reason,
           ...`
  - `rej_report` (function, line 120) `static void rej_report(js_context *c)`
  - `jm_malloc` (function, line 147) `static void *jm_malloc(void *opaque, size_t size)`
  - `jm_calloc` (function, line 155) `static void *jm_calloc(void *opaque, size_t count, size_t size)`
  - `jm_free` (function, line 165) `static void jm_free(void *opaque, void *ptr)`
  - `jm_realloc` (function, line 171) `static void *jm_realloc(void *opaque, void *ptr, size_t size)`
  - `jm_usable_size` (function, line 181) `static size_t jm_usable_size(const void *ptr)`
  - `host_dup` (function, line 191) `static char *host_dup(const char *src, size_t len)`
  - `timespec_reached` (function, line 200) `static int timespec_reached(const struct timespec *now, const struct timespec *deadline)`
  - `timespec_diff_ms` (function, line 205) `static long timespec_diff_ms(const struct timespec *a, const struct timespec *b)`
  - `profile_sample` (function, line 210) `static void profile_sample(js_context *c, unsigned weight_ms)`
  - `js_profile_enable` (function, line 242) `void js_profile_enable(js_context *ctx)`
  - `js_profile_report` (function, line 248) `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
  - `throw_key` (function, line 271) `static void throw_key(JSContext *ctx, JSValueConst obj, char *key, size_t cap)`
  - `throw_hook_cb` (function, line 328) `static void throw_hook_cb(JSContext *ctx, JSValueConst obj, void *opaque)`
  - `js_throws_enable` (function, line 348) `void js_throws_enable(js_context *ctx)`
  - `js_throws_report` (function, line 354) `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
  - `m_fb_report` (function, line 376) `static JSValue m_fb_report(JSContext *jsctx, JSValueConst this_val, int argc, JSValueConst *argv,...`
  - `js_devtools_enable` (function, line 392) `void js_devtools_enable(js_context *ctx)`
  - `js_devtools_expose` (function, line 398) `js_status js_devtools_expose(js_context *ctx)`
  - `js_interrupt_cb` (function, line 414) `static int js_interrupt_cb(JSRuntime *rt, void *opaque)`
  - `is_ascii_digit` (function, line 438) `static int is_ascii_digit(char c)`
  - `js_loc_from_stack` (function, line 440) `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap,
                      i...`
  - `js_stack_limit_for` (function, line 565) `size_t js_stack_limit_for(size_t soft_stack)`
  - `process_soft_stack` (function, line 576) `static size_t process_soft_stack(void)`
  - `js_prime_stack_limit` (function, line 586) `void js_prime_stack_limit(void)`
  - `js_limits_default` (function, line 588) `js_limits js_limits_default(void)`
  - `limits_resolve` (function, line 597) `static js_limits limits_resolve(const js_limits *lim)`
  - `js_validate_source` (function, line 606) `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)`
  - `js_host_hide` (function, line 619) `static JSValue js_host_hide(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `install_host_hide` (function, line 630) `static int install_host_hide(JSContext *c)`
  - `js_context_new` (function, line 640) `js_status js_context_new(const js_limits *lim, js_context **out)`
  - `js_set_memory_limit` (function, line 688) `js_status js_set_memory_limit(js_context *ctx, size_t bytes)`
  - `js_context_free` (function, line 695) `void js_context_free(js_context *ctx)`
  - `deadline_in` (function, line 712) `static struct timespec deadline_in(uint64_t ms)`
  - `arm_deadline` (function, line 724) `static void arm_deadline(js_context *ctx, uint64_t budget_ms)`
  - `js_task_begin` (function, line 730) `void js_task_begin(js_context *ctx)`
  - `disarm_deadline` (function, line 739) `static void disarm_deadline(js_context *ctx)`
  - `js_set_time_budget` (function, line 748) `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)`
  - `js_eval` (function, line 753) `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)`
  - `js_eval_named` (function, line 757) `js_status js_eval_named(js_context *ctx, const char *src, size_t len,
                        con...`
  - `eval_in` (function, line 762) `static js_status eval_in(js_context *ctx, JSContext *jc, const char *src, size_t len,
           ...`
  - `js_eval_named_at` (function, line 846) `js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,
                        ...`
  - `world_find` (function, line 852) `static JSContext *world_find(const js_context *c, uint32_t key)`
  - `js_world_prepare` (function, line 858) `int js_world_prepare(js_context *ctx)`
  - `js_world_open` (function, line 891) `int js_world_open(js_context *ctx, uint32_t key)`
  - `js_world_share` (function, line 911) `int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name)`
  - `js_world_eval` (function, line 920) `js_status js_world_eval(js_context *ctx, uint32_t key, const char *src, size_t len,
             ...`
  - `js_pump_jobs` (function, line 927) `int js_pump_jobs(js_context *ctx, int max_jobs)`
  - `js_eval_once` (function, line 946) `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)`
  - `js_result_free` (function, line 959) `void js_result_free(js_result *res)`
  - `js_set_current_script` (function, line 987) `void js_set_current_script(js_context *ctx, const char *src, const char *type)`
  - `js_context_raw` (function, line 1031) `void *js_context_raw(js_context *ctx)`
  - `mod_set_meta` (function, line 1064) `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)`
  - `blob_source` (function, line 1073) `static char *blob_source(js_context *c, const char *url, size_t *len)`
  - `mod_loader` (function, line 1089) `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)`
  - `js_set_module_host` (function, line 1128) `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,
                        js...`
  - `mod_fail` (function, line 1143) `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,
      ...`
  - `js_eval_module` (function, line 1158) `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,
        ...`
  - `realm_of` (function, line 1225) `static JSContext *realm_of(js_context *c, JSValueConst g)`
  - `make_named` (function, line 1238) `static JSValue make_named(JSContext *ctx, const char *name, const char *msg)`
  - `m_realm_new` (function, line 1248) `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,
                     ...`
  - `m_realm_eval` (function, line 1264) `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,
                    ...`
  - `m_realm_module` (function, line 1308) `static JSValue m_realm_module(JSContext *ctx, JSValueConst this_val, int argc,
                  ...`
  - `m_realm_adopt` (function, line 1334) `static JSValue m_realm_adopt(JSContext *ctx, JSValueConst this_val, int argc,
                   ...`
  - `js_install_realms` (function, line 1346) `js_status js_install_realms(js_context *ctx)`
  - `undefined` (function, line 538) `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...`
  - `mod_normalize` (function, line 1125) `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `JS_PROFILE_SLOTS` (macro, line 35) `#define JS_PROFILE_SLOTS`
  - `JS_PROFILE_KEY_MAX` (macro, line 36) `#define JS_PROFILE_KEY_MAX`
  - `JS_MODULE_URL_MAX` (macro, line 1036) `#define JS_MODULE_URL_MAX`
- Depends on: `include/js_sandbox.h`

## src/js_text.c
- Doc: n_start: static tcd_encoding label_of(JSContext *ctx, JSValueConst v) { size_t n = 0; const char...
- Layer: utility
- Language: c
- Symbols:
  - `TextDecoder` (class, line 16)
  - `TextEncoder` (class, line 27)
  - `label_of` (function, line 38) `static tcd_encoding label_of(JSContext *ctx, JSValueConst v)`
  - `n_label` (function, line 46) `static JSValue n_label(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `n_start` (function, line 52) `static JSValue n_start(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `n_decode` (function, line 64) `static JSValue n_decode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `n_encode` (function, line 97) `static JSValue n_encode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `n_into` (function, line 111) `static JSValue n_into(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `jtx_install` (function, line 137) `int jtx_install(js_context *jc)`
- Depends on: `include/js_text.h`, `include/text_codec.h`, `src/js_native_internal.h`

## src/js_trusted.c
- Doc: ws_payload: } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for...
- Layer: utility
- Language: c
- Symbols:
  - `jt_seed_ctx` (struct, line 707)
  - `jt_enable_open` (function, line 48) `jd_status jt_enable_open(js_context *ctx)`
  - `jt_enable_observers` (function, line 157) `jd_status jt_enable_observers(js_context *ctx)`
  - `jt_viewport_hint` (function, line 170) `jd_status jt_viewport_hint(js_context *ctx, int width, int height)`
  - `jt_geometry_changed` (function, line 184) `jd_status jt_geometry_changed(js_context *ctx)`
  - `jt_enable_windows` (function, line 252) `jd_status jt_enable_windows(js_context *ctx, int has_opener)`
  - `jt_take_opens` (function, line 276) `char *jt_take_opens(js_context *ctx)`
  - `jt_enable_ws` (function, line 353) `jd_status jt_enable_ws(js_context *ctx)`
  - `jt_ws_ops_free` (function, line 364) `void jt_ws_ops_free(jt_ws_op *ops, size_t n)`
  - `hex_nibble` (function, line 369) `static int hex_nibble(char c)`
  - `ws_payload` (function, line 376) `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)`
  - `jt_take_ws` (function, line 400) `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)`
  - `jt_ws_event` (function, line 463) `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `jt_enable_frames` (function, line 661) `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
  - `jt_seed_pair` (function, line 709) `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
  - `jt_enable_storage` (function, line 719) `jd_status jt_enable_storage(js_context *ctx, const char *blob, size_t len)`
  - `jt_take_storage` (function, line 739) `int jt_take_storage(js_context *ctx, char **out, size_t *len)`
  - `jt_enable_worker` (function, line 784) `jd_status jt_enable_worker(js_context *ctx)`
  - `JT_IO_MAX_STR` (macro, line 61) `#define JT_IO_MAX_STR`
- Depends on: `include/js_trusted.h`, `include/js_web.h`, `include/web_storage.h`, `src/js_native_internal.h`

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

## src/js_web.c
- Doc: z_step: if (s == NULL) return; if (s->inflating) (void)inflateEnd(&s->z); else...
- Layer: utility
- Language: c
- Symbols:
  - `jwb_z` (struct, line 18)
  - `z` (type_alias, line 17) `typedef struct jwb_z { z_stream z;`
  - `z_free` (function, line 25) `static void z_free(JSRuntime *rt, JSValueConst v)`
  - `z_emit` (function, line 35) `static int z_emit(JSContext *ctx, JSValueConst out, uint32_t *n, const uint8_t *buf, size_t len)`
  - `z_step` (function, line 42) `static JSValue z_step(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv, int ma...`
  - `z_new` (function, line 80) `static JSValue z_new(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `z_install` (function, line 105) `static int z_install(JSContext *ctx)`
  - `run` (function, line 117) `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
  - `m_is_proxy` (function, line 125) `static JSValue m_is_proxy(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jwb_install_workers` (function, line 133) `int jwb_install_workers(js_context *jc)`
  - `jwb_install` (function, line 140) `int jwb_install(js_context *jc)`
  - `jwb_install_page` (function, line 152) `int jwb_install_page(js_context *jc)`
  - `jwb_no_network` (function, line 159) `int jwb_no_network(js_context *jc)`
- Depends on: `include/js_native.h`, `include/js_web.h`, `include/js_web_data.h`, `src/js_native_internal.h`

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


Next: [KB_src_p12.md](KB_src_p12.md)
