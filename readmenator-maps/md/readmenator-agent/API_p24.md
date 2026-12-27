# API (page 24 of 33)
Previous: [API_p23.md](API_p23.md)

## src/js_sandbox.c
Depends on: `include/js_sandbox.h`
- `js_host_slot` (function) `src/js_sandbox.c:86` `JSValue *js_host_slot(struct js_context *ctx)` -- int                  prof_on; struct timespec      prof_last; unsigned             prof_total; size_t...
- `rej_remove` (function) `src/js_sandbox.c:92` `static void rej_remove(js_context *c, size_t i)`
- `js_rejection_cb` (function) `src/js_sandbox.c:101` `static void js_rejection_cb(JSContext *jc, JSValueConst promise, JSValueConst reason,
           ...`
- `rej_report` (function) `src/js_sandbox.c:123` `static void rej_report(js_context *c)` -- Hands each still-unhandled rejection to the page, oldest first.
- `jm_malloc` (function) `src/js_sandbox.c:150` `static void *jm_malloc(void *opaque, size_t size)`
- `jm_calloc` (function) `src/js_sandbox.c:158` `static void *jm_calloc(void *opaque, size_t count, size_t size)`
- `jm_free` (function) `src/js_sandbox.c:168` `static void jm_free(void *opaque, void *ptr)`
- `jm_realloc` (function) `src/js_sandbox.c:174` `static void *jm_realloc(void *opaque, void *ptr, size_t size)`
- `jm_usable_size` (function) `src/js_sandbox.c:184` `static size_t jm_usable_size(const void *ptr)`
- `host_dup` (function) `src/js_sandbox.c:194` `static char *host_dup(const char *src, size_t len)`
- `timespec_reached` (function) `src/js_sandbox.c:203` `static int timespec_reached(const struct timespec *now, const struct timespec *deadline)`
- `timespec_diff_ms` (function) `src/js_sandbox.c:208` `static long timespec_diff_ms(const struct timespec *a, const struct timespec *b)`
- `profile_sample` (function) `src/js_sandbox.c:213` `static void profile_sample(js_context *c, unsigned weight_ms)` -- out[len] = '\0'; return out; } static int timespec_reached(const struct timespec *now, const struct timespec...
- `js_profile_enable` (function) `src/js_sandbox.c:245` `void js_profile_enable(js_context *ctx)`
- `js_profile_report` (function) `src/js_sandbox.c:251` `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
- `throw_key` (function) `src/js_sandbox.c:274` `static void throw_key(JSContext *ctx, JSValueConst obj, char *key, size_t cap)` -- if (!used[i] && (best == ctx->prof_n || ctx->prof[i].hits > ctx->prof[best].hits)) best = i; if (best ==...
- `throw_hook_cb` (function) `src/js_sandbox.c:331` `static void throw_hook_cb(JSContext *ctx, JSValueConst obj, void *opaque)`
- `js_throws_enable` (function) `src/js_sandbox.c:351` `void js_throws_enable(js_context *ctx)`
- `js_throws_report` (function) `src/js_sandbox.c:357` `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
- `m_fb_report` (function) `src/js_sandbox.c:379` `static JSValue m_fb_report(JSContext *jsctx, JSValueConst this_val, int argc, JSValueConst *argv,...` -- for (size_t i = 0; i < ctx->thr_n; i++) if (!used[i] && (best == ctx->thr_n || ctx->thr[i].hits >...
- `js_devtools_enable` (function) `src/js_sandbox.c:395` `void js_devtools_enable(js_context *ctx)`
- `js_devtools_expose` (function) `src/js_sandbox.c:401` `js_status js_devtools_expose(js_context *ctx)`
- `js_interrupt_cb` (function) `src/js_sandbox.c:417` `static int js_interrupt_cb(JSRuntime *rt, void *opaque)` -- uint64_t u = (uint64_t)(uintptr_t)ctx; static const char *const names[2] = { "__fbProfile", "__fbThrows" }; JSValue...
- `is_ascii_digit` (function) `src/js_sandbox.c:441` `static int is_ascii_digit(char c)`
- `js_loc_from_stack` (function) `src/js_sandbox.c:443` `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap,
                      i...`
- `undefined` (function) `src/js_sandbox.c:541` `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...`
- `js_stack_limit_for` (function) `src/js_sandbox.c:568` `size_t js_stack_limit_for(size_t soft_stack)`
- `process_soft_stack` (function) `src/js_sandbox.c:579` `static size_t process_soft_stack(void)`
- `js_prime_stack_limit` (function) `src/js_sandbox.c:589` `void js_prime_stack_limit(void)`
- `js_limits_default` (function) `src/js_sandbox.c:591` `js_limits js_limits_default(void)`
- `limits_resolve` (function) `src/js_sandbox.c:600` `static js_limits limits_resolve(const js_limits *lim)`
- `js_validate_source` (function) `src/js_sandbox.c:609` `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)`
- `js_host_hide` (function) `src/js_sandbox.c:622` `static JSValue js_host_hide(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` -- __hostHide(obj[, prefix]): the host marks one of its own objects (a node wrapper, the window) so its internal keys...
- `install_host_hide` (function) `src/js_sandbox.c:633` `static int install_host_hide(JSContext *c)`
- `js_context_new` (function) `src/js_sandbox.c:643` `js_status js_context_new(const js_limits *lim, js_context **out)`
- `js_set_memory_limit` (function) `src/js_sandbox.c:691` `js_status js_set_memory_limit(js_context *ctx, size_t bytes)`
- `js_context_free` (function) `src/js_sandbox.c:698` `void js_context_free(js_context *ctx)`
- `later` (function) `src/js_sandbox.c:715` `static void later(struct timespec *t, unsigned long ms)`
- `deadline_in` (function) `src/js_sandbox.c:721` `static struct timespec deadline_in(uint64_t ms)`
- `arm_deadline` (function) `src/js_sandbox.c:728` `static void arm_deadline(js_context *ctx, uint64_t budget_ms)`
- `js_task_begin` (function) `src/js_sandbox.c:734` `void js_task_begin(js_context *ctx)`
- `js_task_count` (function) `src/js_sandbox.c:743` `unsigned js_task_count(const js_context *ctx)`
- `js_extend_deadline` (function) `src/js_sandbox.c:745` `void js_extend_deadline(js_context *ctx, unsigned long ms)`
- `js_set_source_hook` (function) `src/js_sandbox.c:751` `void js_set_source_hook(js_context *ctx, js_source_fn fn, void *opaque)`
- `disarm_deadline` (function) `src/js_sandbox.c:758` `static void disarm_deadline(js_context *ctx)` -- void js_extend_deadline(js_context *ctx, unsigned long ms) { if (ctx == NULL) return; if (ctx->has_deadline)...
- `js_set_time_budget` (function) `src/js_sandbox.c:767` `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)`
- `js_eval` (function) `src/js_sandbox.c:772` `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)`
- `js_eval_named` (function) `src/js_sandbox.c:776` `js_status js_eval_named(js_context *ctx, const char *src, size_t len,
                        con...`
- `eval_in` (function) `src/js_sandbox.c:781` `static js_status eval_in(js_context *ctx, JSContext *jc, const char *src, size_t len,
           ...`
- `js_eval_named_at` (function) `src/js_sandbox.c:866` `js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,
                        ...`
- `world_find` (function) `src/js_sandbox.c:872` `static JSContext *world_find(const js_context *c, uint32_t key)`
- `js_world_prepare` (function) `src/js_sandbox.c:878` `int js_world_prepare(js_context *ctx)`
- `js_world_open` (function) `src/js_sandbox.c:911` `int js_world_open(js_context *ctx, uint32_t key)`
- `js_world_share` (function) `src/js_sandbox.c:931` `int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name)`
- `js_world_eval` (function) `src/js_sandbox.c:940` `js_status js_world_eval(js_context *ctx, uint32_t key, const char *src, size_t len,
             ...`
- `js_pump_jobs` (function) `src/js_sandbox.c:947` `int js_pump_jobs(js_context *ctx, int max_jobs)`
- `js_eval_once` (function) `src/js_sandbox.c:966` `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)`
- `js_result_free` (function) `src/js_sandbox.c:979` `void js_result_free(js_result *res)`
- `js_set_current_script` (function) `src/js_sandbox.c:1007` `void js_set_current_script(js_context *ctx, const char *src, const char *type)`
- `js_context_raw` (function) `src/js_sandbox.c:1051` `void *js_context_raw(js_context *ctx)`
- `mod_set_meta` (function) `src/js_sandbox.c:1084` `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)` -- size_t cap = nlen + JS_MODULE_URL_MAX; char *out = (char *)calloc(cap, 1); if (out == NULL) {...
- `blob_source` (function) `src/js_sandbox.c:1093` `static char *blob_source(js_context *c, const char *url, size_t *len)` -- free(out); return r; } /* Sets import.meta.url of a compiled module to its absolute URL. static void...
- `mod_loader` (function) `src/js_sandbox.c:1109` `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)` -- JSValue g = JS_GetGlobalObject(jc), f = JS_GetPropertyStr(jc, g, "__blobText"), a = JS_NewString(jc, url); JSValue r...
- `mod_normalize` (function) `src/js_sandbox.c:1146` `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);`
- `js_set_module_host` (function) `src/js_sandbox.c:1149` `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,
                        js...`
- `mod_fail` (function) `src/js_sandbox.c:1164` `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,
      ...` -- Fills res from the pending exception (or the given rejection value, which is * thrown first so the one capture path...
- `js_eval_module` (function) `src/js_sandbox.c:1179` `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,
        ...`
- `realm_of` (function) `src/js_sandbox.c:1247` `static JSContext *realm_of(js_context *c, JSValueConst g)` -- The owning js_context rides in each native's closure data, split into 32-bit * halves (no assumption about JS number...
- `make_named` (function) `src/js_sandbox.c:1260` `static JSValue make_named(JSContext *ctx, const char *name, const char *msg)`
- `m_realm_new` (function) `src/js_sandbox.c:1270` `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,
                     ...`
- `m_realm_eval` (function) `src/js_sandbox.c:1286` `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,
                    ...` -- __realmEval(global, code, name): a classic script in that realm.
- `m_realm_module` (function) `src/js_sandbox.c:1330` `static JSValue m_realm_module(JSContext *ctx, JSValueConst this_val, int argc,
                  ...` -- } else { const char *ms = JS_ToCString(r, exc); if (ms != NULL) { snprintf(mbuf, sizeof mbuf, "%s", ms)...
- `m_realm_adopt` (function) `src/js_sandbox.c:1356` `static JSValue m_realm_adopt(JSContext *ctx, JSValueConst this_val, int argc,
                   ...` -- __realmAdopt(global, sample): what that realm creates of sample's class takes sample's prototype, so * a value made...
- `js_install_realms` (function) `src/js_sandbox.c:1368` `js_status js_install_realms(js_context *ctx)`

## src/js_text.c
Depends on: `include/js_text.h`, `include/text_codec.h`, `src/js_native_internal.h`
- `label_of` (function) `src/js_text.c:38` `static tcd_encoding label_of(JSContext *ctx, JSValueConst v)`
- `n_label` (function) `src/js_text.c:46` `static JSValue n_label(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
- `n_start` (function) `src/js_text.c:52` `static JSValue n_start(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- static tcd_encoding label_of(JSContext *ctx, JSValueConst v) { size_t n = 0; const char *s = JS_ToCStringLen(ctx...
- `n_decode` (function) `src/js_text.c:64` `static JSValue n_decode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- /* A decoder's state is a buffer the page never sees. static JSValue n_start(JSContext *ctx, JSValueConst self, int...
- `n_encode` (function) `src/js_text.c:97` `static JSValue n_encode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
- `n_into` (function) `src/js_text.c:111` `static JSValue n_into(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- static JSValue n_encode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) { (void)self; size_t n = 0...
- `jtx_install` (function) `src/js_text.c:137` `int jtx_install(js_context *jc)`

## src/js_trusted.c
Depends on: `include/js_trusted.h`, `include/js_web.h`, `include/web_storage.h`, `src/js_native_internal.h`
- `jt_enable_open` (function) `src/js_trusted.c:48` `jd_status jt_enable_open(js_context *ctx)`
- `jt_enable_observers` (function) `src/js_trusted.c:157` `jd_status jt_enable_observers(js_context *ctx)`
- `jt_viewport_hint` (function) `src/js_trusted.c:170` `jd_status jt_viewport_hint(js_context *ctx, int width, int height)`
- `jt_geometry_changed` (function) `src/js_trusted.c:184` `jd_status jt_geometry_changed(js_context *ctx)`
- `jt_enable_windows` (function) `src/js_trusted.c:252` `jd_status jt_enable_windows(js_context *ctx, int has_opener)`
- `jt_take_opens` (function) `src/js_trusted.c:276` `char *jt_take_opens(js_context *ctx)`
- `jt_enable_ws` (function) `src/js_trusted.c:354` `jd_status jt_enable_ws(js_context *ctx)`
- `jt_ws_ops_free` (function) `src/js_trusted.c:365` `void jt_ws_ops_free(jt_ws_op *ops, size_t n)`
- `hex_nibble` (function) `src/js_trusted.c:370` `static int hex_nibble(char c)`
- `ws_payload` (function) `src/js_trusted.c:377` `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)` -- } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for (size_t i = 0; i < n; ++i) {...
- `jt_scan_frames` (function) `src/js_trusted.c:401` `void jt_scan_frames(js_context *ctx)`
- `jt_take_ws` (function) `src/js_trusted.c:414` `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)`
- `jt_ws_event` (function) `src/js_trusted.c:469` `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)`
- `jt_enable_frames` (function) `src/js_trusted.c:678` `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
- `jt_seed_pair` (function) `src/js_trusted.c:709` `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
- `jt_enable_storage` (function) `src/js_trusted.c:719` `jd_status jt_enable_storage(js_context *ctx)`
- `jt_seed_storage` (function) `src/js_trusted.c:730` `jd_status jt_seed_storage(js_context *ctx, wst_area area, const char *blob, size_t len)`
- `jt_take_storage` (function) `src/js_trusted.c:745` `int jt_take_storage(js_context *ctx, wst_area area, char **out, size_t *len)`
- `jt_enable_worker` (function) `src/js_trusted.c:792` `jd_status jt_enable_worker(js_context *ctx)`

## src/js_url.c
Depends on: `include/js_url.h`, `include/url_whatwg.h`, `src/js_native_internal.h`
- `parts` (function) `src/js_url.c:77` `static JSValue parts(JSContext *ctx, uw_status st, uw_url *u)` -- "    toJSON(){ return V(this)[HREF]; }\n" "    static canParse(url,base=undefined){ return...
- `ju_parse` (function) `src/js_url.c:90` `static JSValue ju_parse(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
- `ju_set` (function) `src/js_url.c:108` `static JSValue ju_set(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- const char *s = JS_ToCStringLen(ctx, &n, argv[0]), *b = NULL; if (s == NULL) return JS_EXCEPTION; if (argc > 1 &&...
- `ju_install` (function) `src/js_url.c:129` `int ju_install(js_context *jc)`

## src/js_wasm.c
Depends on: `include/freedom_config.h`, `include/js_wasm.h`, `include/wamr_glue.h`, `src/js_native_internal.h`
- `jw_throw` (function) `src/js_wasm.c:64` `static JSValue jw_throw(JSContext *ctx, const char *name, const char *msg)`
- `jw_ready` (function) `src/js_wasm.c:71` `static int jw_ready(void)`
- `mod_unref` (function) `src/js_wasm.c:82` `static void mod_unref(jw_mod *m)`
- `inst_unref` (function) `src/js_wasm.c:88` `static void inst_unref(JSRuntime *rt, jw_inst *in)`
- `mod_finalizer` (function) `src/js_wasm.c:132` `static void mod_finalizer(JSRuntime *rt, JSValue v)`
- `inst_finalizer` (function) `src/js_wasm.c:137` `static void inst_finalizer(JSRuntime *rt, JSValue v)`
- `inst_mark` (function) `src/js_wasm.c:146` `static void inst_mark(JSRuntime *rt, JSValueConst v, JS_MarkFunc *mark)`
- `bytes_of` (function) `src/js_wasm.c:159` `static int bytes_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n)`
- `to_wasm` (function) `src/js_wasm.c:182` `static int to_wasm(JSContext *ctx, JSValueConst v, wasm_valkind_t k, wasm_val_t *out)`
- `to_js` (function) `src/js_wasm.c:194` `static JSValue to_js(JSContext *ctx, const wasm_val_t *v)`
- `name_js` (function) `src/js_wasm.c:205` `static JSValue name_js(JSContext *ctx, const wasm_name_t *n)` -- } } static JSValue to_js(JSContext *ctx, const wasm_val_t *v) { switch (v->kind) { case WASM_I32: return...
- `kind_name` (function) `src/js_wasm.c:212` `static const char *kind_name(wasm_externkind_t k)`
- `export_of` (function) `src/js_wasm.c:223` `static wasm_extern_t *export_of(const jw_inst *in, int32_t idx, wasm_externkind_t k)` -- Export idx of `in` when it is of kind k (WAMR's wasm_extern_as_* do NOT check the kind: casting a * memory to a func...
- `n_validate` (function) `src/js_wasm.c:231` `static JSValue n_validate(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_compile` (function) `src/js_wasm.c:243` `static JSValue n_compile(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_mod_imports` (function) `src/js_wasm.c:267` `static JSValue n_mod_imports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (m == NULL) return jw_throw(ctx, "CompileError", "invalid WebAssembly module"); jw_mod *jm = (jw_mod *)calloc(1...
- `n_mod_exports` (function) `src/js_wasm.c:288` `static JSValue n_mod_exports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- for (size_t i = 0; i < v.num_elems && i < FC_WASM_MAX_IMPORTS; ++i) { const wasm_importtype_t *it = v.data[i]...
- `n_call` (function) `src/js_wasm.c:348` `static JSValue n_call(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
      ...` -- results->num_elems = h->nres; } JS_FreeValue(ctx, r); if (in->has_pending) { wasm_message_t msg...
- `inst_arg` (function) `src/js_wasm.c:504` `static jw_inst *inst_arg(JSContext *ctx, int argc, JSValueConst *argv)`
- `n_mem_buffer` (function) `src/js_wasm.c:511` `static JSValue n_mem_buffer(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- wasm_exporttype_vec_delete(&ev); JSValue pair = JS_NewArray(ctx); JS_SetPropertyUint32(ctx, pair, 0, obj)...
- `n_mem_grow` (function) `src/js_wasm.c:526` `static JSValue n_mem_grow(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `global_arg` (function) `src/js_wasm.c:537` `static wasm_global_t *global_arg(JSContext *ctx, jw_inst *in, int argc, JSValueConst *argv)`
- `n_global_get` (function) `src/js_wasm.c:545` `static JSValue n_global_get(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_global_set` (function) `src/js_wasm.c:557` `static JSValue n_global_set(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_table_len` (function) `src/js_wasm.c:574` `static JSValue n_table_len(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `jw_install` (function) `src/js_wasm.c:679` `jd_status jw_install(js_context *ctx)`

## src/js_web.c
Depends on: `include/js_native.h`, `include/js_web.h`, `include/js_web_data.h`, `src/js_native_internal.h`
- `z_free` (function) `src/js_web.c:25` `static void z_free(JSRuntime *rt, JSValueConst v)`
- `z_emit` (function) `src/js_web.c:35` `static int z_emit(JSContext *ctx, JSValueConst out, uint32_t *n, const uint8_t *buf, size_t len)`
- `z_step` (function) `src/js_web.c:42` `static JSValue z_step(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv, int ma...` -- if (s == NULL) return; if (s->inflating) (void)inflateEnd(&s->z); else (void)deflateEnd(&s->z); free(s); } static...
- `z_new` (function) `src/js_web.c:80` `static JSValue z_new(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- else if ((s->inflating && total > JWB_MAX_INFLATE) || z_emit(ctx, out, &n, buf, got) != 0) bad = 1; if (rc ==...
- `z_install` (function) `src/js_web.c:105` `static int z_install(JSContext *ctx)`
- `run` (function) `src/js_web.c:117` `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
- `m_is_proxy` (function) `src/js_web.c:125` `static JSValue m_is_proxy(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `run_named` (function) `src/js_web.c:133` `static int run_named(js_context *jc, const char *file, const char *name)`
- `jwb_install_workers` (function) `src/js_web.c:140` `int jwb_install_workers(js_context *jc)`
- `jwb_install_inline` (function) `src/js_web.c:142` `int jwb_install_inline(js_context *jc)`
- `jwb_install_audio` (function) `src/js_web.c:144` `int jwb_install_audio(js_context *jc)`
- `jwb_install` (function) `src/js_web.c:146` `int jwb_install(js_context *jc)`
- `jwb_install_page` (function) `src/js_web.c:159` `int jwb_install_page(js_context *jc)`
- `jwb_no_network` (function) `src/js_web.c:166` `int jwb_no_network(js_context *jc)`

## src/js_webaudio.c
Depends on: `include/js_sandbox.h`, `include/js_web.h`, `include/js_webaudio.h`, `include/wa_dsp.h`, `include/web_audio.h`, `src/js_native_internal.h`
- `jau_state_new` (function) `src/js_webaudio.c:38` `jau_state *jau_state_new(jme_request_fn play, jau_decode_fn decode, void *ctx)`
- `slot_free` (function) `src/js_webaudio.c:44` `static void slot_free(slot *s)`
- `jau_state_free` (function) `src/js_webaudio.c:50` `void jau_state_free(jau_state *s)`
- `state_of` (function) `src/js_webaudio.c:57` `static jau_state *state_of(JSContext *ctx, JSValueConst *data)` -- static void slot_free(slot *s) { wau_free(s->c); free(s->pcm); memset(s, 0, sizeof *s); } void...
- `num` (function) `src/js_webaudio.c:65` `static double num(JSContext *ctx, int argc, JSValueConst *argv, int i)`
- `integer` (function) `src/js_webaudio.c:71` `static int integer(JSContext *ctx, int argc, JSValueConst *argv, int i)`
- `slot_of` (function) `src/js_webaudio.c:76` `static slot *slot_of(JSContext *ctx, JSValueConst *data, int argc, JSValueConst *argv, jau_state ...`
- `elements` (function) `src/js_webaudio.c:84` `static void *elements(JSContext *ctx, JSValueConst v, size_t size, size_t *n)` -- } static int integer(JSContext *ctx, int argc, JSValueConst *argv, int i) { double d = num(ctx, argc, argv, i)...
- `planes` (function) `src/js_webaudio.c:99` `static int planes(JSContext *ctx, JSValueConst arr, float *p[WAU_MAX_CH], size_t *n)` -- size_t off = 0, len = 0, bpe = 0, ablen = 0; n = 0; if (JS_GetTypedArrayType(v) < 0) return NULL; JSValue ab =...
- `NATIVE` (function) `src/js_webaudio.c:117` `NATIVE(n_open)`
- `hush` (function) `src/js_webaudio.c:130` `static void hush(jau_state *s, slot *t)`
- `NATIVE` (function) `src/js_webaudio.c:142` `NATIVE(n_hush)`
- `NATIVE` (function) `src/js_webaudio.c:219` `NATIVE(n_iir)`
- `to_s16` (function) `src/js_webaudio.c:249` `static int16_t to_s16(float v)`
- `flush` (function) `src/js_webaudio.c:254` `static void flush(jau_state *s, slot *t)`
- `NATIVE` (function) `src/js_webaudio.c:317` `NATIVE(n_response)`
- `jau_install` (function) `src/js_webaudio.c:384` `jd_status jau_install(js_context *jc, jau_state *s)`

## src/js_webauthn.c
Depends on: `include/js_webauthn.h`, `src/js_native_internal.h`
- `jwa_install` (function) `src/js_webauthn.c:102` `int jwa_install(js_context *jc)`

## src/js_webgl.c
Depends on: `include/gl_wire.h`, `include/js_webgl.h`, `src/js_native_internal.h`, `src/js_webgl_consts.h`
- `jgl_finalizer` (function) `src/js_webgl.c:26` `static void jgl_finalizer(JSRuntime *rt, JSValue val)`
- `st_of` (function) `src/js_webgl.c:35` `static jgl_state *st_of(JSValueConst v)`
- `stream_of` (function) `src/js_webgl.c:37` `static jgl_stream *stream_of(JSContext *ctx, jgl_state *st, JSValueConst id)`
- `n_create` (function) `src/js_webgl.c:44` `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- for (uint32_t i = 0; i < GLW_MAX_CONTEXTS; ++i) free(st->s[i].b); free(st); } static JSClassDef JGL_CLASS = {...
- `blob_of` (function) `src/js_webgl.c:61` `static int blob_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n, const char **tmp)` -- The bytes of a blob argument: undefined/null = none, a string = its UTF-8, an ArrayBuffer or a typed array view =...
- `n_op` (function) `src/js_webgl.c:88` `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- N.op(id, op, [args], blob) -> 0, or the glw_status that refused the record (nothing kept).
- `n_size` (function) `src/js_webgl.c:131` `static JSValue n_size(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `jgl_install` (function) `src/js_webgl.c:681` `jd_status jgl_install(js_context *ctx, jgl_exec_fn exec, void *user)`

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
- `jsl_key_of` (function) `src/json_lite.c:362` `const char *jsl_key_of(const jsl_doc *d, int child, size_t *len)`
- `jsl_key_at` (function) `src/json_lite.c:369` `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len)`
- `jsl_get` (function) `src/json_lite.c:377` `int jsl_get(const jsl_doc *d, int node, const char *key)`
- `jsl_get_str` (function) `src/json_lite.c:389` `const char *jsl_get_str(const jsl_doc *d, int node, const char *key)`
- `wput` (function) `src/json_lite.c:399` `static void wput(wbuf *w, const char *s, size_t len)`
- `wstr` (function) `src/json_lite.c:408` `static void wstr(wbuf *w, const char *s, size_t len)`
- `wnum` (function) `src/json_lite.c:430` `static void wnum(wbuf *w, double v)`
- `jsl_write` (function) `src/json_lite.c:438` `char *jsl_write(const jsl_doc *d, int node, size_t *len)`
- `jsl_quote` (function) `src/json_lite.c:479` `char *jsl_quote(const char *s, size_t n, size_t *len)`
- `jsl_free` (function) `src/json_lite.c:489` `void jsl_free(jsl_doc *d)`

## src/line_break.c
Depends on: `include/line_break.h`
- `ascii_class` (function) `src/line_break.c:117` `static int ascii_class(uint32_t c)`
- `class_of` (function) `src/line_break.c:135` `static int class_of(uint32_t c)`
- `decode` (function) `src/line_break.c:148` `static uint32_t decode(const char *s, size_t n, size_t i, size_t *len)` -- static int class_of(uint32_t c) { if (c < 0x80) return ascii_class(c); size_t lo = 0, hi = sizeof k_ranges / sizeof...
- `is_wide` (function) `src/line_break.c:171` `static int is_wide(uint32_t c)`
- `is_lead_vowel` (function) `src/line_break.c:172` `static int is_lead_vowel(uint32_t c)`
- `is_letter` (function) `src/line_break.c:173` `static int is_letter(int c)`
- `breaks` (function) `src/line_break.c:176` `static int breaks(int before, int a, int b, int flags, uint32_t cp)` -- } /* lbk_iter.flags #define F_ZWJ    1   /* the last code point was a ZWJ: it joins what follows (LB8a) #define...
- `lbk_init` (function) `src/line_break.c:211` `void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all)`
- `lbk_next` (function) `src/line_break.c:215` `size_t lbk_next(lbk_iter *it)`
- `tail_from` (function) `src/line_break.c:242` `static size_t tail_from(const char *s, size_t n, unsigned k)` -- int wide = is_wide(cp); int cut = it->cls >= 0 && breaks(it->before, it->cls, c, it->flags, cp); int f = joins | (wide ?
- `lbk_between` (function) `src/line_break.c:250` `int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all)`
- `lbk_last` (function) `src/line_break.c:263` `size_t lbk_last(const char *s, size_t n, int keep_all)`
- `lbk_soft_hyphen` (function) `src/line_break.c:271` `int lbk_soft_hyphen(const char *s, size_t cut)`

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
- `lks_new` (function) `src/link_sheets.c:54` `lks_set *lks_new(void)`
- `lks_free` (function) `src/link_sheets.c:60` `void lks_free(lks_set *s)`
- `same_text` (function) `src/link_sheets.c:66` `static int same_text(const char *a, const char *b)`
- `lks_applies` (function) `src/link_sheets.c:70` `int lks_applies(const lks_entry *e)`
- `find_entry` (function) `src/link_sheets.c:74` `static size_t find_entry(const lks_set *s, const lks_item *it, const unsigned char *used, size_t ...`
- `composition_differs` (function) `src/link_sheets.c:84` `static int composition_differs(const lks_entry *a, size_t na, const lks_entry *b, size_t nb)` -- int lks_applies(const lks_entry *e) { return e != NULL && e->kind == LKS_SHEET && e->state == LKS_READY &&...
- `lks_sync` (function) `src/link_sheets.c:96` `int lks_sync(lks_set *s, const lks_item *items, size_t n)`
- `lks_count` (function) `src/link_sheets.c:144` `size_t lks_count(const lks_set *s)`
- `lks_at` (function) `src/link_sheets.c:146` `const lks_entry *lks_at(const lks_set *s, size_t i)`
- `lks_take_new` (function) `src/link_sheets.c:150` `const lks_entry *lks_take_new(lks_set *s)`
- `dup_text` (function) `src/link_sheets.c:159` `static char *dup_text(const char *text, size_t len)`
- `lks_deliver` (function) `src/link_sheets.c:168` `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len)`
- `ready_sheet` (function) `src/link_sheets.c:182` `static lks_entry *ready_sheet(lks_set *s, uint32_t id)`
- `lks_keep_source` (function) `src/link_sheets.c:188` `int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len)`
- `lks_replace` (function) `src/link_sheets.c:199` `int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len)`

## src/load_status.c
Depends on: `include/load_status.h`
- `lds_step` (function) `src/load_status.c:18` `double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_...`
- `lds_alpha` (function) `src/load_status.c:47` `double lds_alpha(const lds_state *st, uint64_t t_ms)`
- `host_text` (function) `src/load_status.c:55` `static size_t host_text(const char *url, char *out, size_t cap)` -- if (phase == LDS_RECEIVE && total > 0 && now >= 0 && now <= total) k = (double)now / (double)total; double f =...
- `lds_text` (function) `src/load_status.c:81` `size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap)`

## src/local_store.c
Depends on: `include/local_store.h`
- `cipher_for` (function) `src/local_store.c:72` `static const EVP_CIPHER *cipher_for(ls_aead aead)`
- `argon2id_derive` (function) `src/local_store.c:82` `static ls_status argon2id_derive(uint8_t kdf_id, const uint8_t *pass, size_t pass_len,
          ...`
- `ls_derive_key` (function) `src/local_store.c:112` `ls_status ls_derive_key(const uint8_t *passphrase, size_t pass_len,
                        const...`
- `aead_encrypt` (function) `src/local_store.c:121` `static ls_status aead_encrypt(const EVP_CIPHER *cipher, const uint8_t *key,
                     ...`
- `aead_decrypt` (function) `src/local_store.c:147` `static ls_status aead_decrypt(const EVP_CIPHER *cipher, const uint8_t *key,
                     ...`
- `seal_core` (function) `src/local_store.c:175` `static ls_status seal_core(const uint8_t *key, ls_aead aead, uint8_t kdf_id,
                    ...`
- `decrypt_blob` (function) `src/local_store.c:212` `static ls_status decrypt_blob(const uint8_t *key, const uint8_t *blob, size_t blob_len,
         ...`
- `ls_seal` (function) `src/local_store.c:243` `ls_status ls_seal(const uint8_t key[LS_KEY_LEN], ls_aead aead,
                  const uint8_t *p...`
- `ls_open` (function) `src/local_store.c:256` `ls_status ls_open(const uint8_t key[LS_KEY_LEN],
                  const uint8_t *blob, size_t bl...`
- `ls_seal_passphrase` (function) `src/local_store.c:267` `ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len, ls_aead aead,
          ...`
- `ls_open_passphrase` (function) `src/local_store.c:288` `ls_status ls_open_passphrase(const uint8_t *passphrase, size_t pass_len,
                        ...`
- `ls_free` (function) `src/local_store.c:308` `void ls_free(uint8_t *buf, size_t len)`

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
- `sample` (function) `src/media_convert.c:56` `static int16_t sample(const uint8_t *in, int fmt, size_t i)` -- size_t mcv_pcm_bytes(int samples, int channels) { if (samples < 1 || samples > MCV_MAX_SAMPLES || channels < 1 ||...
- `mcv_audio` (function) `src/media_convert.c:71` `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels)`

## src/media_decoder.c
Depends on: `include/media_convert.h`, `include/media_decoder.h`, `include/os_sandbox.h`, `include/util.h`
- `send_error` (function) `src/media_decoder.c:46` `static void send_error(int fd, const char *msg)` -- #include <signal.h> #include <stdint.h> #include <stdio.h> #include <stdlib.h> #include <string.h> #include...
- `mem_read` (function) `src/media_decoder.c:58` `static int mem_read(void *o, uint8_t *buf, int n)`
- `mem_seek` (function) `src/media_decoder.c:68` `static int64_t mem_seek(void *o, int64_t off, int whence)`
- `mem_pb_free` (function) `src/media_decoder.c:81` `static void mem_pb_free(AVIOContext *pb)` -- Frees what mem_open attached to a context (the copy and the AVIO); the context itself is the * caller's (avformat...
- `mem_close` (function) `src/media_decoder.c:89` `static void mem_close(AVFormatContext **f)`
- `mem_open` (function) `src/media_decoder.c:97` `static AVFormatContext *mem_open(const uint8_t *data, size_t len)` -- mem_src *m = (mem_src *)pb->opaque; if (m != NULL) { free(m->d); free(m); } av_freep(&pb->buffer)...
- `decoder_close` (function) `src/media_decoder.c:151` `static void decoder_close(decoder_ctx *dc)` -- struct SwsContext *sws;  /* colour converter AVPacket        *pkt; uint8_t          only;          /* MD_ONLY: 0...
- `video_init` (function) `src/media_decoder.c:167` `static int video_init(decoder_ctx *dc)` -- free(dc->rgb); av_frame_free(&dc->frame); av_frame_free(&dc->audio_frame)...
- `decoder_init` (function) `src/media_decoder.c:190` `static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len)` -- Initialises the decoder from the first TS segment bytes.
- `frame_pts_us` (function) `src/media_decoder.c:251` `static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback)` -- Rescales a decoded frame's PTS to microseconds using the time base of the * stream it came from; frames without a...
- `av_rescale_q` (function) `src/media_decoder.c:253` `return av_rescale_q(f->pts, tb, (AVRational)`
- `shifted` (function) `src/media_decoder.c:257` `static int64_t shifted(int64_t pts_us, int64_t by_us)` -- Rescales a decoded frame's PTS to microseconds using the time base of the * stream it came from; frames without a...
- `send_video_frame` (function) `src/media_decoder.c:263` `static void send_video_frame(decoder_ctx *dc, int64_t pts_us)` -- Converts the current dc->frame (YUV) to BGRA and sends it as MD_FRAME with * the given PTS in microseconds.
- `send_audio_frame` (function) `src/media_decoder.c:281` `static void send_audio_frame(decoder_ctx *dc, int64_t pts_us)` -- Converts the current dc->audio_frame to interleaved S16LE PCM and sends it as MD_AUDIO_FRAME with the given PTS in...
- `decode_segment` (function) `src/media_decoder.c:304` `static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len)` -- Decodes one segment of TS data and sends frames.
- `dropped` (function) `src/media_decoder.c:389` `* the codec in permanent EOF state: every segment after the first decoded * one was silently dropped ("plays a...`
- `drain` (function) `src/media_decoder.c:398` `static void drain(decoder_ctx *dc)` -- v2: NO per-segment codec drain. v1 sent a NULL packet here, which put the codec in permanent EOF state: every...
- `restart` (function) `src/media_decoder.c:418` `static void restart(decoder_ctx *dc)` -- dc->pts_offset_us = pts + 40000; av_frame_unref(dc->frame); } } if (dc->audio_codec_ctx != NULL) {...
- `decoder_confine` (function) `src/media_decoder.c:437` `static int decoder_confine(void)`
- `media_decoder_run` (function) `src/media_decoder.c:449` `void media_decoder_run(int out_fd, int cmd_fd)`
- `media_decoder_spawn` (function) `src/media_decoder.c:519` `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd)`
- `fd` (function) `src/media_decoder.c:540` `* prevent the Wayland display fd (inherited from the parent) from * surviving the exec. An inherited Wayland fd...`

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
Depends on: `include/media_decoder.h`, `include/media_frames.h`, `include/media_pcm.h`
- `now_ms` (function) `src/media_frames_run.c:21` `static int64_t now_ms(void)`
- `rd_until` (function) `src/media_frames_run.c:28` `static int rd_until(int fd, void *dst, size_t n, int64_t deadline)` -- #include <sys/wait.h> #include <time.h> #include <unistd.h> #include "media_decoder.h" #include "media_pcm.h" static...
- `wr_all` (function) `src/media_frames_run.c:49` `static int wr_all(int fd, const void *src, size_t n)`
- `collect` (function) `src/media_frames_run.c:61` `static void collect(int fd, mf_set *out, mpc_set *pcm, int64_t deadline)` -- } static int wr_all(int fd, const void *src, size_t n) { const uint8_t *p = (const uint8_t *)src; while (n > 0) {...
- `run_decoder` (function) `src/media_frames_run.c:99` `static int run_decoder(const uint8_t *bytes, size_t len, mf_set *out, mpc_set *pcm, int64_t ms)` -- || rd_until(fd, &ch, sizeof ch, deadline) != 0 || rd_until(fd, &l, sizeof l, deadline) != 0 || l > ((size_t)64 <<...
- `mf_decode_media` (function) `src/media_frames_run.c:118` `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out)`
- `mpc_decode_media` (function) `src/media_frames_run.c:124` `int mpc_decode_media(const uint8_t *bytes, size_t len, mpc_set *out)`

## src/media_pcm.c
Depends on: `include/media_pcm.h`
- `mpc_init` (function) `src/media_pcm.c:9` `void mpc_init(mpc_set *s)`
- `mpc_free` (function) `src/media_pcm.c:11` `void mpc_free(mpc_set *s)`
- `format_ok` (function) `src/media_pcm.c:17` `static int format_ok(uint32_t rate, uint32_t ch, uint64_t bytes)`
- `mpc_push` (function) `src/media_pcm.c:22` `int mpc_push(mpc_set *s, uint32_t rate, uint32_t ch, const uint8_t *b, size_t n)`
- `mpc_write` (function) `src/media_pcm.c:40` `int mpc_write(mf_io_fn wr, void *ctx, const mpc_set *s)`
- `mpc_read` (function) `src/media_pcm.c:49` `int mpc_read(mf_io_fn rd, void *ctx, mpc_set *out)`

## src/media_probe.c
Depends on: `include/media_probe.h`, `include/media_probe_audio.h`
- `be32` (function) `src/media_probe.c:10` `static uint32_t be32(const uint8_t *p)`
- `be64` (function) `src/media_probe.c:13` `static uint64_t be64(const uint8_t *p)`
- `set_duration` (function) `src/media_probe.c:17` `static void set_duration(mpr_info *o, double d)`
- `set_dims` (function) `src/media_probe.c:20` `static void set_dims(mpr_info *o, uint32_t w, uint32_t h)`
- `mp4_walk` (function) `src/media_probe.c:29` `static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *tw, uint32_t *th,...` -- typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double...
- `is_mp4` (function) `src/media_probe.c:78` `static int is_mp4(const uint8_t *d, size_t n)`
- `vint` (function) `src/media_probe.c:88` `static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int *unknown)` -- off += (size_t)size; } } static int is_mp4(const uint8_t *d, size_t n) { if (n < 8) return 0; const uint8_t *t = d +...
- `ebml_uint` (function) `src/media_probe.c:102` `static uint64_t ebml_uint(const uint8_t *p, size_t n)`
- `ebml_float` (function) `src/media_probe.c:108` `static double ebml_float(const uint8_t *p, size_t n)`
- `mkv_walk` (function) `src/media_probe.c:116` `static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,
                   ...`
- `mpr_probe` (function) `src/media_probe.c:162` `mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)`

## src/media_probe_audio.c
Depends on: `include/media_probe_audio.h`
- `le32` (function) `src/media_probe_audio.c:8` `static uint32_t le32(const uint8_t *p)`
- `be32` (function) `src/media_probe_audio.c:9` `static uint32_t be32(const uint8_t *p)`
- `le64` (function) `src/media_probe_audio.c:10` `static uint64_t le64(const uint8_t *p)`
- `wav` (function) `src/media_probe_audio.c:14` `static double wav(const uint8_t *d, size_t n)`
- `flac_info` (function) `src/media_probe_audio.c:32` `static double flac_info(const uint8_t *p)` -- const uint8_t *b = d + at + 8; size_t left = n - at - 8; if (memcmp(d + at, "fmt ", 4) == 0 && left >= 16) rate =...
- `ogg` (function) `src/media_probe_audio.c:43` `static double ogg(const uint8_t *d, size_t n)`
- `mpeg_frame` (function) `src/media_probe_audio.c:71` `static int mpeg_frame(const uint8_t *p, frame *f)` -- for (size_t at = n - OGG_PAGE + 1; at-- > floor;) { if (d[at] != 'O' || memcmp(d + at, "OggS", 4) != 0 || memcmp(d +...
- `mpeg` (function) `src/media_probe_audio.c:95` `static double mpeg(const uint8_t *d, size_t n)` -- int ver = (p[1] >> 3) & 3, layer = 4 - ((p[1] >> 1) & 3), br = p[2] >> 4, sr = (p[2] >> 2) & 3; if (ver == 1 ||...
- `adts` (function) `src/media_probe_audio.c:113` `static double adts(const uint8_t *d, size_t n)`
- `mpra_probe` (function) `src/media_probe_audio.c:130` `int mpra_probe(const uint8_t *d, size_t n, double *seconds)`

## src/motion.c
Depends on: `include/motion.h`
- `mo_new` (function) `src/motion.c:33` `mo_state *mo_new(void)`
- `mo_reset` (function) `src/motion.c:35` `void mo_reset(mo_state *s)`
- `mo_free` (function) `src/motion.c:42` `void mo_free(mo_state *s)`
- `by_node` (function) `src/motion.c:44` `static int by_node(const void *a, const void *b)`
- `find` (function) `src/motion.c:49` `static mo_el *find(const mo_state *s, int32_t node)`
- `progress` (function) `src/motion.c:58` `static double progress(const mo_run *r, double now)`
- `sample` (function) `src/motion.c:64` `static uint32_t sample(const mo_state *s, const mo_el *e, double now, cmo_vals *out, int *moving)` -- size_t lo = 0, hi = s->n; while (lo < hi) { size_t m = lo + (hi - lo) / 2; if (s->el[m].node < node) lo = m + 1...
- `trans_of` (function) `src/motion.c:111` `static int trans_of(const cmo_css *c, uint32_t bit, double *dur, double *delay, cmo_ease *ease)` -- else { b = &k->stop[j]; break; } } if (a == NULL && b == NULL) continue; double x0 = a ? a->at : 0, x1 = b ? b->at...
- `trans_events` (function) `src/motion.c:124` `static void trans_events(int32_t node, uint32_t bit, double dur, double delay, mo_event_fn fn, vo...`
- `transitions` (function) `src/motion.c:131` `static void transitions(const mo_state *s, const mo_el *o, mo_el *e, double now, mo_event_fn fn, ...`
- `anim_events` (function) `src/motion.c:177` `static void anim_events(const cmo_css *c, int i, const mo_el *e, double now, mo_event_fn fn, void...`
- `animations` (function) `src/motion.c:188` `static void animations(const mo_state *s, const mo_state *old, const mo_el *o, mo_el *e, double n...`
- `mo_update` (function) `src/motion.c:217` `int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user)`
- `mo_frame` (function) `src/motion.c:252` `int mo_frame(mo_state *s, double now)`
- `mo_get` (function) `src/motion.c:258` `const cmo_vals *mo_get(const mo_state *s, int32_t node)`

## src/mp4_remux.c
Depends on: `include/mp4_remux.h`
- `be32` (function) `src/mp4_remux.c:15` `static uint32_t be32(const uint8_t *p)`
- `be64` (function) `src/mp4_remux.c:18` `static uint64_t be64(const uint8_t *p)`
- `is` (function) `src/mp4_remux.c:23` `static int is(const box *b, const char *t)`
- `box_at` (function) `src/mp4_remux.c:26` `static int box_at(span s, box *b)` -- #define TRUN_REC    16u #define TFHD_BASE_IS_MOOF 0x020000u static uint32_t be32(const uint8_t *p) { return...
- `find` (function) `src/mp4_remux.c:44` `static int find(span s, const char *t, box *b)`
- `table` (function) `src/mp4_remux.c:54` `static int table(span stbl, const char *t, size_t head, size_t rec, const uint8_t **at, uint32_t ...` -- b->len = (size_t)size; return 1; } static int find(span s, const char *t, box *b) { for (int i = 0; i <...
- `edit_shift` (function) `src/mp4_remux.c:75` `static int64_t edit_shift(span trak)`
- `track_open` (function) `src/mp4_remux.c:87` `static int track_open(const box *trak, mrx_kind kind, track *t)`
- `times` (function) `src/mp4_remux.c:108` `static int times(track *t)` -- if (b.body.n < at + 4) return 0; t->timescale = be32(b.body.p + at); if (!find(trak->body, "tkhd", &b) || b.body.n <...
- `keys` (function) `src/mp4_remux.c:130` `static int keys(track *t)`
- `places` (function) `src/mp4_remux.c:148` `static int places(track *t, size_t file)` -- Sizes, then where each chunk lays its samples.
- `room` (function) `src/mp4_remux.c:177` `static uint8_t *room(sink *o, size_t n)`
- `put` (function) `src/mp4_remux.c:191` `static void put(sink *o, const void *src, size_t n)`
- `set32` (function) `src/mp4_remux.c:195` `static void set32(uint8_t *p, uint32_t v)`
- `put32` (function) `src/mp4_remux.c:198` `static void put32(sink *o, uint32_t v)`
- `open_box` (function) `src/mp4_remux.c:200` `static size_t open_box(sink *o, const char *t)`
- `close_box` (function) `src/mp4_remux.c:206` `static void close_box(sink *o, size_t at)`
- `words` (function) `src/mp4_remux.c:212` `static void words(sink *o, const char *t, const uint32_t *w, size_t n)` -- static void put32(sink *o, uint32_t v) { uint8_t b[4]; set32(b, v); put(o, b, 4); } static size_t open_box(sink *o...
- `copy_trak` (function) `src/mp4_remux.c:220` `static void copy_trak(sink *o, span s, int depth)` -- The track header without what moves elsewhere: its sample tables come out empty (the fragments * carry them) and its...
- `header` (function) `src/mp4_remux.c:245` `static void header(sink *o, span moov, const track *t)`
- `fragment` (function) `src/mp4_remux.c:263` `static void fragment(sink *o, const uint8_t *d, const track *t, uint32_t from, uint32_t to, uint3...`
- `sample_table` (function) `src/mp4_remux.c:294` `static mrx_status sample_table(track *t, size_t file)`
- `mrx_track` (function) `src/mp4_remux.c:305` `mrx_status mrx_track(const uint8_t *d, size_t n, mrx_kind kind, uint8_t **out, size_t *out_len)`


Next: [API_p25.md](API_p25.md)
