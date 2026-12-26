# Symbols (page 23 of 41)
Previous: [SYMBOLS_p22.md](SYMBOLS_p22.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `FREEDOM_JS_LOCATION_INTERNAL_H` | macro | `src/js_location_internal.h:2` | `#define FREEDOM_JS_LOCATION_INTERNAL_H` |
| `header` | function | `src/js_location_internal.h:6` | `* stay out of every public header (include/ never sees quickjs.h). */ #include "quickjs.h" JSValue...` |
| `TimeRanges` | class | `src/js_media.c:82` | `` |
| `fn` | type_alias | `src/js_media.c:38` | `typedef struct jm_hook { jm_frames_fn fn;` |
| `jm_hook` | struct | `src/js_media.c:38` | `` |
| `jm_install` | function | `src/js_media.c:179` | `jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx)` |
| `jm_touch` | function | `src/js_media.c:166` | `void jm_touch(js_context *ctx, dom_node_id node)` |
| `n_frames` | function | `src/js_media.c:41` | `static JSValue n_frames(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,     ...` |
| `n_probe` | function | `src/js_media.c:19` | `static JSValue n_probe(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `US` | macro | `src/js_mse.c:16` | `#define US` |
| `def` | function | `src/js_mse.c:371` | `static void def(JSContext *ctx, JSValueConst o, const char *name, JSCFunctionData *fn, int argc, ...` |
| `forward` | function | `src/js_mse.c:116` | `static int forward(jme_state *s, uint32_t pl, uint32_t sb, f4_kind kind, const f4_seg *g,        ...` |
| `grow` | function | `src/js_mse.c:99` | `static int grow(parser *p, const uint8_t *d, size_t n)` |
| `init` | type_alias | `src/js_mse.c:17` | `typedef struct parser { f4_init init;` |
| `jme_install` | function | `src/js_mse.c:375` | `jd_status jme_install(js_context *jc, jme_state *s)` |
| `jme_state` | struct | `src/js_mse.c:26` | `` |
| `jme_state_free` | function | `src/js_mse.c:40` | `void jme_state_free(jme_state *s)` |
| `jme_state_new` | function | `src/js_mse.c:32` | `jme_state *jme_state_new(jme_request_fn fn, void *ctx)` |
| `n_append` | function | `src/js_mse.c:133` | `static JSValue n_append(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,     ...` |
| `n_file` | function | `src/js_mse.c:204` | `static JSValue n_file(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,       ...` |
| `n_remux` | function | `src/js_mse.c:192` | `static JSValue n_remux(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_req` | function | `src/js_mse.c:78` | `static JSValue n_req(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,        ...` |
| `n_reset` | function | `src/js_mse.c:180` | `static JSValue n_reset(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,      ...` |
| `parser` | struct | `src/js_mse.c:18` | `` |
| `parser_reset` | function | `src/js_mse.c:38` | `static void parser_reset(parser *p)` |
| `rep_value` | function | `src/js_mse.c:64` | `static JSValue rep_value(JSContext *ctx, const mw_rep *r)` |
| `state_of` | function | `src/js_mse.c:48` | `static jme_state *state_of(JSContext *ctx, JSValueConst *data)` |
| `to` | type_alias | `src/js_mse.c:112` | `typedef struct window { int64_t offset, from, to;` |
| `to_us` | function | `src/js_mse.c:56` | `static int64_t to_us(JSContext *ctx, JSValueConst v)` |
| `window` | struct | `src/js_mse.c:113` | `` |
| `answer` | function | `src/js_named.c:15` | `static int answer(JSContext *ctx, JSPropertyDescriptor *desc, JSValue v)` |
| `ask` | function | `src/js_named.c:43` | `static JSValue ask(JSContext *ctx, int what, JSValueConst obj, JSAtom prop)` |
| `host_fn` | function | `src/js_named.c:27` | `static JSValue host_fn(JSContext *ctx, const char *name)` |
| `jnm_install` | function | `src/js_named.c:115` | `int jnm_install(js_context *jc)` |
| `jnm_prepare` | function | `src/js_named.c:78` | `int jnm_prepare(js_context *jc)` |
| `m_named_obj` | function | `src/js_named.c:72` | `static JSValue m_named_obj(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `member_own` | function | `src/js_named.c:55` | `static int member_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop)` |
| `named_own` | function | `src/js_named.c:92` | `static int named_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop)` |
| `IMPL` | function | `src/js_native.c:144` | `* implementations move to IMPL (reached by the receiver's prototype chain), never seen by the page. * A page...` |
| `JN_SUPPORTS_MAX` | macro | `src/js_native.c:14` | `#define JN_SUPPORTS_MAX` |
| `jn_class_id` | function | `src/js_native.c:16` | `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)` |
| `jn_css_ok` | function | `src/js_native.c:36` | `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `jn_host_eval` | function | `src/js_native.c:26` | `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)` |
| `jn_seal` | function | `src/js_native.c:289` | `int jn_seal(js_context *ctx)` |
| `FREEDOM_JS_NATIVE_INTERNAL_H` | macro | `src/js_native_internal.h:6` | `#define FREEDOM_JS_NATIVE_INTERNAL_H` |
| `js_context` | struct | `src/js_native_internal.h:20` | `` |
| `js_host_slot` | function | `src/js_native_internal.h:21` | `JSValue *js_host_slot(struct js_context *ctx);` |
| `NavigationActivation` | class | `src/js_navigation.c:108` | `` |
| `NavigationDestination` | class | `src/js_navigation.c:39` | `` |
| `NavigationPrecommitController` | class | `src/js_navigation.c:78` | `` |
| `NavigationTransition` | class | `src/js_navigation.c:41` | `` |
| `jnv_install` | function | `src/js_navigation.c:147` | `int jnv_install(js_context *js)` |
| `eq_ci` | function | `src/js_policy.c:12` | `static int eq_ci(const char *a, const char *b)` |
| `jsp_enabled` | function | `src/js_policy.c:22` | `bool jsp_enabled(jsp_mode mode, int host_allowlisted)` |
| `jsp_mode_from_str` | function | `src/js_policy.c:39` | `jsp_mode jsp_mode_from_str(const char *s)` |
| `jsp_mode_str` | function | `src/js_policy.c:51` | `const char *jsp_mode_str(jsp_mode mode)` |
| `jsp_present_trusted` | function | `src/js_policy.c:35` | `bool jsp_present_trusted(int host_allowlisted)` |
| `jsp_trusted` | function | `src/js_policy.c:31` | `bool jsp_trusted(bool js_enabled, int host_allowlisted)` |
| `jrg_install` | function | `src/js_range.c:169` | `int jrg_install(js_context *jc)` |
| `jrf_install` | function | `src/js_reflect.c:448` | `int jrf_install(js_context *ctx)` |
| `jrf_install_navigator` | function | `src/js_reflect.c:453` | `int jrf_install_navigator(js_context *ctx)` |
| `run` | function | `src/js_reflect.c:438` | `static int run(js_context *jc, const char *src, size_t len, const char *name)` |
| `engine` | function | `src/js_repl.c:88` | `* engine (el.matches) says which rules apply. A comment is blanked, not removed, so an offset int...` |
| `jd_install_repl_api` | function | `src/js_repl.c:259` | `jd_status jd_install_repl_api(js_context *ctx)` |
| `jd_set_repl_css` | function | `src/js_repl.c:271` | `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)` |
| `m_fb_sheet` | function | `src/js_repl.c:245` | `static JSValue m_fb_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `run` | function | `src/js_repl.c:235` | `static int run(JSContext *ctx, const char *src, size_t len, const char *name)` |
| `JS_MODULE_URL_MAX` | macro | `src/js_sandbox.c:1056` | `#define JS_MODULE_URL_MAX` |
| `JS_PROFILE_KEY_MAX` | macro | `src/js_sandbox.c:36` | `#define JS_PROFILE_KEY_MAX` |
| `JS_PROFILE_SLOTS` | macro | `src/js_sandbox.c:35` | `#define JS_PROFILE_SLOTS` |
| `_POSIX_C_SOURCE` | macro | `src/js_sandbox.c:12` | `#define _POSIX_C_SOURCE` |
| `arm_deadline` | function | `src/js_sandbox.c:728` | `static void arm_deadline(js_context *ctx, uint64_t budget_ms)` |
| `blob_source` | function | `src/js_sandbox.c:1093` | `static char *blob_source(js_context *c, const char *url, size_t *len)` |
| `deadline_in` | function | `src/js_sandbox.c:721` | `static struct timespec deadline_in(uint64_t ms)` |
| `disarm_deadline` | function | `src/js_sandbox.c:758` | `static void disarm_deadline(js_context *ctx)` |
| `eval_in` | function | `src/js_sandbox.c:781` | `static js_status eval_in(js_context *ctx, JSContext *jc, const char *src, size_t len,            ...` |
| `host_dup` | function | `src/js_sandbox.c:194` | `static char *host_dup(const char *src, size_t len)` |
| `install_host_hide` | function | `src/js_sandbox.c:633` | `static int install_host_hide(JSContext *c)` |
| `is_ascii_digit` | function | `src/js_sandbox.c:441` | `static int is_ascii_digit(char c)` |
| `jm_calloc` | function | `src/js_sandbox.c:158` | `static void *jm_calloc(void *opaque, size_t count, size_t size)` |
| `jm_free` | function | `src/js_sandbox.c:168` | `static void jm_free(void *opaque, void *ptr)` |
| `jm_malloc` | function | `src/js_sandbox.c:150` | `static void *jm_malloc(void *opaque, size_t size)` |
| `jm_realloc` | function | `src/js_sandbox.c:174` | `static void *jm_realloc(void *opaque, void *ptr, size_t size)` |
| `jm_usable_size` | function | `src/js_sandbox.c:184` | `static size_t jm_usable_size(const void *ptr)` |
| `js_context` | struct | `src/js_sandbox.c:38` | `` |
| `js_context_free` | function | `src/js_sandbox.c:698` | `void js_context_free(js_context *ctx)` |
| `js_context_new` | function | `src/js_sandbox.c:643` | `js_status js_context_new(const js_limits *lim, js_context **out)` |
| `js_context_raw` | function | `src/js_sandbox.c:1051` | `void *js_context_raw(js_context *ctx)` |
| `js_devtools_enable` | function | `src/js_sandbox.c:395` | `void js_devtools_enable(js_context *ctx)` |
| `js_devtools_expose` | function | `src/js_sandbox.c:401` | `js_status js_devtools_expose(js_context *ctx)` |
| `js_eval` | function | `src/js_sandbox.c:772` | `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)` |
| `js_eval_module` | function | `src/js_sandbox.c:1179` | `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,         ...` |
| `js_eval_named` | function | `src/js_sandbox.c:776` | `js_status js_eval_named(js_context *ctx, const char *src, size_t len,                         con...` |
| `js_eval_named_at` | function | `src/js_sandbox.c:866` | `js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,                         ...` |
| `js_eval_once` | function | `src/js_sandbox.c:966` | `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)` |
| `js_extend_deadline` | function | `src/js_sandbox.c:745` | `void js_extend_deadline(js_context *ctx, unsigned long ms)` |
| `js_host_hide` | function | `src/js_sandbox.c:622` | `static JSValue js_host_hide(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `js_host_slot` | function | `src/js_sandbox.c:86` | `JSValue *js_host_slot(struct js_context *ctx)` |
| `js_install_realms` | function | `src/js_sandbox.c:1368` | `js_status js_install_realms(js_context *ctx)` |
| `js_interrupt_cb` | function | `src/js_sandbox.c:417` | `static int js_interrupt_cb(JSRuntime *rt, void *opaque)` |
| `js_limits_default` | function | `src/js_sandbox.c:591` | `js_limits js_limits_default(void)` |
| `js_loc_from_stack` | function | `src/js_sandbox.c:443` | `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap,                       i...` |
| `js_mem_state` | struct | `src/js_sandbox.c:29` | `` |
| `js_prime_stack_limit` | function | `src/js_sandbox.c:589` | `void js_prime_stack_limit(void)` |
| `js_profile_enable` | function | `src/js_sandbox.c:245` | `void js_profile_enable(js_context *ctx)` |
| `js_profile_report` | function | `src/js_sandbox.c:251` | `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n)` |
| `js_pump_jobs` | function | `src/js_sandbox.c:947` | `int js_pump_jobs(js_context *ctx, int max_jobs)` |
| `js_rejection_cb` | function | `src/js_sandbox.c:101` | `static void js_rejection_cb(JSContext *jc, JSValueConst promise, JSValueConst reason,            ...` |
| `js_result_free` | function | `src/js_sandbox.c:979` | `void js_result_free(js_result *res)` |
| `js_set_current_script` | function | `src/js_sandbox.c:1007` | `void js_set_current_script(js_context *ctx, const char *src, const char *type)` |
| `js_set_memory_limit` | function | `src/js_sandbox.c:691` | `js_status js_set_memory_limit(js_context *ctx, size_t bytes)` |
| `js_set_module_host` | function | `src/js_sandbox.c:1149` | `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,                         js...` |
| `js_set_source_hook` | function | `src/js_sandbox.c:751` | `void js_set_source_hook(js_context *ctx, js_source_fn fn, void *opaque)` |
| `js_set_time_budget` | function | `src/js_sandbox.c:767` | `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)` |
| `js_stack_limit_for` | function | `src/js_sandbox.c:568` | `size_t js_stack_limit_for(size_t soft_stack)` |
| `js_task_begin` | function | `src/js_sandbox.c:734` | `void js_task_begin(js_context *ctx)` |
| `js_task_count` | function | `src/js_sandbox.c:743` | `unsigned js_task_count(const js_context *ctx)` |
| `js_throws_enable` | function | `src/js_sandbox.c:351` | `void js_throws_enable(js_context *ctx)` |
| `js_throws_report` | function | `src/js_sandbox.c:357` | `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n)` |
| `js_validate_source` | function | `src/js_sandbox.c:609` | `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)` |
| `js_world_eval` | function | `src/js_sandbox.c:940` | `js_status js_world_eval(js_context *ctx, uint32_t key, const char *src, size_t len,              ...` |
| `js_world_open` | function | `src/js_sandbox.c:911` | `int js_world_open(js_context *ctx, uint32_t key)` |
| `js_world_prepare` | function | `src/js_sandbox.c:878` | `int js_world_prepare(js_context *ctx)` |
| `js_world_share` | function | `src/js_sandbox.c:931` | `int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name)` |
| `later` | function | `src/js_sandbox.c:715` | `static void later(struct timespec *t, unsigned long ms)` |
| `limit` | type_alias | `src/js_sandbox.c:29` | `typedef struct js_mem_state { size_t limit;` |
| `limits_resolve` | function | `src/js_sandbox.c:600` | `static js_limits limits_resolve(const js_limits *lim)` |
| `m_fb_report` | function | `src/js_sandbox.c:379` | `static JSValue m_fb_report(JSContext *jsctx, JSValueConst this_val, int argc, JSValueConst *argv,...` |
| `m_realm_adopt` | function | `src/js_sandbox.c:1356` | `static JSValue m_realm_adopt(JSContext *ctx, JSValueConst this_val, int argc,                    ...` |
| `m_realm_eval` | function | `src/js_sandbox.c:1286` | `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,                     ...` |
| `m_realm_module` | function | `src/js_sandbox.c:1330` | `static JSValue m_realm_module(JSContext *ctx, JSValueConst this_val, int argc,                   ...` |
| `m_realm_new` | function | `src/js_sandbox.c:1270` | `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,                      ...` |
| `make_named` | function | `src/js_sandbox.c:1260` | `static JSValue make_named(JSContext *ctx, const char *name, const char *msg)` |
| `mod_fail` | function | `src/js_sandbox.c:1164` | `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,       ...` |
| `mod_loader` | function | `src/js_sandbox.c:1109` | `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)` |
| `mod_normalize` | function | `src/js_sandbox.c:1146` | `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);` |
| `mod_set_meta` | function | `src/js_sandbox.c:1084` | `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)` |
| `process_soft_stack` | function | `src/js_sandbox.c:579` | `static size_t process_soft_stack(void)` |
| `profile_sample` | function | `src/js_sandbox.c:213` | `static void profile_sample(js_context *c, unsigned weight_ms)` |
| `realm_of` | function | `src/js_sandbox.c:1247` | `static JSContext *realm_of(js_context *c, JSValueConst g)` |
| `rej_remove` | function | `src/js_sandbox.c:92` | `static void rej_remove(js_context *c, size_t i)` |
| `rej_report` | function | `src/js_sandbox.c:123` | `static void rej_report(js_context *c)` |
| `throw_hook_cb` | function | `src/js_sandbox.c:331` | `static void throw_hook_cb(JSContext *ctx, JSValueConst obj, void *opaque)` |
| `throw_key` | function | `src/js_sandbox.c:274` | `static void throw_key(JSContext *ctx, JSValueConst obj, char *key, size_t cap)` |
| `timespec_diff_ms` | function | `src/js_sandbox.c:208` | `static long timespec_diff_ms(const struct timespec *a, const struct timespec *b)` |
| `timespec_reached` | function | `src/js_sandbox.c:203` | `static int timespec_reached(const struct timespec *now, const struct timespec *deadline)` |
| `undefined` | function | `src/js_sandbox.c:541` | `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...` |
| `world_find` | function | `src/js_sandbox.c:872` | `static JSContext *world_find(const js_context *c, uint32_t key)` |
| `TextDecoder` | class | `src/js_text.c:16` | `` |
| `TextEncoder` | class | `src/js_text.c:27` | `` |
| `jtx_install` | function | `src/js_text.c:137` | `int jtx_install(js_context *jc)` |
| `label_of` | function | `src/js_text.c:38` | `static tcd_encoding label_of(JSContext *ctx, JSValueConst v)` |
| `n_decode` | function | `src/js_text.c:64` | `static JSValue n_decode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `n_encode` | function | `src/js_text.c:97` | `static JSValue n_encode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `n_into` | function | `src/js_text.c:111` | `static JSValue n_into(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `n_label` | function | `src/js_text.c:46` | `static JSValue n_label(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `n_start` | function | `src/js_text.c:52` | `static JSValue n_start(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `JT_IO_MAX_STR` | macro | `src/js_trusted.c:61` | `#define JT_IO_MAX_STR` |
| `hex_nibble` | function | `src/js_trusted.c:370` | `static int hex_nibble(char c)` |
| `jt_enable_frames` | function | `src/js_trusted.c:671` | `jd_status jt_enable_frames(js_context *ctx, int frame_id)` |
| `jt_enable_observers` | function | `src/js_trusted.c:157` | `jd_status jt_enable_observers(js_context *ctx)` |
| `jt_enable_open` | function | `src/js_trusted.c:48` | `jd_status jt_enable_open(js_context *ctx)` |
| `jt_enable_storage` | function | `src/js_trusted.c:712` | `jd_status jt_enable_storage(js_context *ctx)` |
| `jt_enable_windows` | function | `src/js_trusted.c:252` | `jd_status jt_enable_windows(js_context *ctx, int has_opener)` |
| `jt_enable_worker` | function | `src/js_trusted.c:785` | `jd_status jt_enable_worker(js_context *ctx)` |
| `jt_enable_ws` | function | `src/js_trusted.c:354` | `jd_status jt_enable_ws(js_context *ctx)` |
| `jt_geometry_changed` | function | `src/js_trusted.c:184` | `jd_status jt_geometry_changed(js_context *ctx)` |
| `jt_scan_frames` | function | `src/js_trusted.c:401` | `void jt_scan_frames(js_context *ctx)` |
| `jt_seed_ctx` | struct | `src/js_trusted.c:700` | `` |
| `jt_seed_pair` | function | `src/js_trusted.c:702` | `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)` |
| `jt_seed_storage` | function | `src/js_trusted.c:723` | `jd_status jt_seed_storage(js_context *ctx, wst_area area, const char *blob, size_t len)` |
| `jt_take_opens` | function | `src/js_trusted.c:276` | `char *jt_take_opens(js_context *ctx)` |
| `jt_take_storage` | function | `src/js_trusted.c:738` | `int jt_take_storage(js_context *ctx, wst_area area, char **out, size_t *len)` |
| `jt_take_ws` | function | `src/js_trusted.c:414` | `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)` |
| `jt_viewport_hint` | function | `src/js_trusted.c:170` | `jd_status jt_viewport_hint(js_context *ctx, int width, int height)` |
| `jt_ws_event` | function | `src/js_trusted.c:469` | `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)` |
| `jt_ws_ops_free` | function | `src/js_trusted.c:365` | `void jt_ws_ops_free(jt_ws_op *ops, size_t n)` |
| `ws_payload` | function | `src/js_trusted.c:377` | `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)` |
| `URL` | class | `src/js_url.c:56` | `` |
| `URLSearchParams` | class | `src/js_url.c:28` | `` |
| `ju_install` | function | `src/js_url.c:129` | `int ju_install(js_context *jc)` |
| `ju_parse` | function | `src/js_url.c:90` | `static JSValue ju_parse(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `ju_set` | function | `src/js_url.c:108` | `static JSValue ju_set(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `parts` | function | `src/js_url.c:77` | `static JSValue parts(JSContext *ctx, uw_status st, uw_url *u)` |
| `bytes_of` | function | `src/js_wasm.c:159` | `static int bytes_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n)` |
| `export_of` | function | `src/js_wasm.c:223` | `static wasm_extern_t *export_of(const jw_inst *in, int32_t idx, wasm_externkind_t k)` |
| `global_arg` | function | `src/js_wasm.c:537` | `static wasm_global_t *global_arg(JSContext *ctx, jw_inst *in, int argc, JSValueConst *argv)` |
| `inst_arg` | function | `src/js_wasm.c:504` | `static jw_inst *inst_arg(JSContext *ctx, int argc, JSValueConst *argv)` |
| `inst_finalizer` | function | `src/js_wasm.c:137` | `static void inst_finalizer(JSRuntime *rt, JSValue v)` |
| `inst_mark` | function | `src/js_wasm.c:146` | `static void inst_mark(JSRuntime *rt, JSValueConst v, JS_MarkFunc *mark)` |
| `inst_unref` | function | `src/js_wasm.c:88` | `static void inst_unref(JSRuntime *rt, jw_inst *in)` |
| `jw_host` | struct | `src/js_wasm.c:37` | `` |
| `jw_inst` | type_alias | `src/js_wasm.c:34` | `typedef struct jw_inst jw_inst;` |
| `jw_inst` | struct | `src/js_wasm.c:45` | `` |
| `jw_install` | function | `src/js_wasm.c:679` | `jd_status jw_install(js_context *ctx)` |
| `jw_mod` | struct | `src/js_wasm.c:30` | `` |
| `jw_ready` | function | `src/js_wasm.c:71` | `static int jw_ready(void)` |
| `jw_throw` | function | `src/js_wasm.c:64` | `static JSValue jw_throw(JSContext *ctx, const char *name, const char *msg)` |
| `kind_name` | function | `src/js_wasm.c:212` | `static const char *kind_name(wasm_externkind_t k)` |
| `mod_finalizer` | function | `src/js_wasm.c:132` | `static void mod_finalizer(JSRuntime *rt, JSValue v)` |
| `mod_unref` | function | `src/js_wasm.c:82` | `static void mod_unref(jw_mod *m)` |
| `n_call` | function | `src/js_wasm.c:348` | `static JSValue n_call(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,       ...` |
| `n_compile` | function | `src/js_wasm.c:243` | `static JSValue n_compile(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_global_get` | function | `src/js_wasm.c:545` | `static JSValue n_global_get(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_global_set` | function | `src/js_wasm.c:557` | `static JSValue n_global_set(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_mem_buffer` | function | `src/js_wasm.c:511` | `static JSValue n_mem_buffer(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_mem_grow` | function | `src/js_wasm.c:526` | `static JSValue n_mem_grow(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_mod_exports` | function | `src/js_wasm.c:288` | `static JSValue n_mod_exports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_mod_imports` | function | `src/js_wasm.c:267` | `static JSValue n_mod_imports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_table_len` | function | `src/js_wasm.c:574` | `static JSValue n_table_len(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_validate` | function | `src/js_wasm.c:231` | `static JSValue n_validate(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `name_js` | function | `src/js_wasm.c:205` | `static JSValue name_js(JSContext *ctx, const wasm_name_t *n)` |
| `refs` | type_alias | `src/js_wasm.c:29` | `typedef struct jw_mod { int refs;` |
| `to_js` | function | `src/js_wasm.c:194` | `static JSValue to_js(JSContext *ctx, const wasm_val_t *v)` |
| `to_wasm` | function | `src/js_wasm.c:182` | `static int to_wasm(JSContext *ctx, JSValueConst v, wasm_valkind_t k, wasm_val_t *out)` |
| `jwb_install` | function | `src/js_web.c:146` | `int jwb_install(js_context *jc)` |
| `jwb_install_audio` | function | `src/js_web.c:144` | `int jwb_install_audio(js_context *jc)` |
| `jwb_install_inline` | function | `src/js_web.c:142` | `int jwb_install_inline(js_context *jc)` |
| `jwb_install_page` | function | `src/js_web.c:159` | `int jwb_install_page(js_context *jc)` |
| `jwb_install_workers` | function | `src/js_web.c:140` | `int jwb_install_workers(js_context *jc)` |
| `jwb_no_network` | function | `src/js_web.c:166` | `int jwb_no_network(js_context *jc)` |
| `jwb_z` | struct | `src/js_web.c:18` | `` |
| `m_is_proxy` | function | `src/js_web.c:125` | `static JSValue m_is_proxy(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `run` | function | `src/js_web.c:117` | `static int run(JSContext *ctx, const char *src, size_t len, const char *name)` |
| `run_named` | function | `src/js_web.c:133` | `static int run_named(js_context *jc, const char *file, const char *name)` |
| `z` | type_alias | `src/js_web.c:17` | `typedef struct jwb_z { z_stream z;` |
| `z_emit` | function | `src/js_web.c:35` | `static int z_emit(JSContext *ctx, JSValueConst out, uint32_t *n, const uint8_t *buf, size_t len)` |
| `z_free` | function | `src/js_web.c:25` | `static void z_free(JSRuntime *rt, JSValueConst v)` |
| `z_install` | function | `src/js_web.c:105` | `static int z_install(JSContext *ctx)` |
| `z_new` | function | `src/js_web.c:80` | `static JSValue z_new(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `z_step` | function | `src/js_web.c:42` | `static JSValue z_step(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv, int ma...` |
| `F` | macro | `src/js_webaudio.c:167` | `#define F(k)` |
| `I` | macro | `src/js_webaudio.c:166` | `#define I(k)` |
| `NATIVE` | macro | `src/js_webaudio.c:114` | `#define NATIVE(name)` |
| `NATIVE` | function | `src/js_webaudio.c:117` | `NATIVE(n_open)` |
| `NATIVE` | function | `src/js_webaudio.c:142` | `NATIVE(n_hush)` |
| `NATIVE` | function | `src/js_webaudio.c:219` | `NATIVE(n_iir)` |
| `NATIVE` | function | `src/js_webaudio.c:317` | `NATIVE(n_response)` |
| `PCM_FRAMES` | macro | `src/js_webaudio.c:17` | `#define PCM_FRAMES` |
| `QUIET_S` | macro | `src/js_webaudio.c:18` | `#define QUIET_S` |
| `RENDER_MAX` | macro | `src/js_webaudio.c:19` | `#define RENDER_MAX` |
| `UNUSED` | macro | `src/js_webaudio.c:115` | `#define UNUSED` |
| `elements` | function | `src/js_webaudio.c:84` | `static void *elements(JSContext *ctx, JSValueConst v, size_t size, size_t *n)` |
| `flush` | function | `src/js_webaudio.c:254` | `static void flush(jau_state *s, slot *t)` |
| `hush` | function | `src/js_webaudio.c:130` | `static void hush(jau_state *s, slot *t)` |
| `integer` | function | `src/js_webaudio.c:71` | `static int integer(JSContext *ctx, int argc, JSValueConst *argv, int i)` |
| `jau_install` | function | `src/js_webaudio.c:384` | `jd_status jau_install(js_context *jc, jau_state *s)` |
| `jau_state` | struct | `src/js_webaudio.c:30` | `` |
| `jau_state_free` | function | `src/js_webaudio.c:50` | `void jau_state_free(jau_state *s)` |
| `jau_state_new` | function | `src/js_webaudio.c:38` | `jau_state *jau_state_new(jme_request_fn play, jau_decode_fn decode, void *ctx)` |
| `num` | function | `src/js_webaudio.c:65` | `static double num(JSContext *ctx, int argc, JSValueConst *argv, int i)` |
| `planes` | function | `src/js_webaudio.c:99` | `static int planes(JSContext *ctx, JSValueConst arr, float *p[WAU_MAX_CH], size_t *n)` |
| `slot` | struct | `src/js_webaudio.c:21` | `` |
| `slot_free` | function | `src/js_webaudio.c:44` | `static void slot_free(slot *s)` |
| `slot_of` | function | `src/js_webaudio.c:76` | `static slot *slot_of(JSContext *ctx, JSValueConst *data, int argc, JSValueConst *argv, jau_state ...` |
| `state_of` | function | `src/js_webaudio.c:57` | `static jau_state *state_of(JSContext *ctx, JSValueConst *data)` |
| `to_s16` | function | `src/js_webaudio.c:249` | `static int16_t to_s16(float v)` |
| `jwa_install` | function | `src/js_webauthn.c:102` | `int jwa_install(js_context *jc)` |
| `blob_of` | function | `src/js_webgl.c:61` | `static int blob_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n, const char **tmp)` |
| `exec` | type_alias | `src/js_webgl.c:17` | `typedef struct jgl_state { jgl_exec_fn exec;` |
| `jgl_finalizer` | function | `src/js_webgl.c:26` | `static void jgl_finalizer(JSRuntime *rt, JSValue val)` |
| `jgl_install` | function | `src/js_webgl.c:681` | `jd_status jgl_install(js_context *ctx, jgl_exec_fn exec, void *user)` |
| `jgl_state` | struct | `src/js_webgl.c:18` | `` |
| `jgl_stream` | struct | `src/js_webgl.c:16` | `` |
| `n_create` | function | `src/js_webgl.c:44` | `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_op` | function | `src/js_webgl.c:88` | `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_size` | function | `src/js_webgl.c:131` | `static JSValue n_size(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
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

Next: [SYMBOLS_p24.md](SYMBOLS_p24.md)
