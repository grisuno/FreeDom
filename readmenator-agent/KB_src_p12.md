# Subsystem: src (page 12 of 22)
Previous: [KB_src_p11.md](KB_src_p11.md)

## src/js_link.c
- Doc: jl_hook: js_link -- see include/js_link.h and spec/link_sheets.md.  #include "js_link.h"...
- Layer: utility
- Language: c
- Symbols:
  - `jl_hook` (struct, line 13)
  - `fn` (type_alias, line 13) `typedef struct jl_hook { jl_reply_fn fn;`
  - `n_reply` (function, line 16) `static JSValue n_reply(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
     ...`
  - `jl_install` (function, line 52) `jd_status jl_install(js_context *ctx, jl_reply_fn fn, void *fn_ctx)`
  - `call_host` (function, line 71) `static int call_host(JSContext *c, uint32_t which, int argc, JSValue *argv)`
  - `jl_start` (function, line 89) `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest)`
  - `jl_fire` (function, line 96) `int jl_fire(js_context *ctx, dom_node_id h, int ok)`
  - `JL_SLOT` (macro, line 50) `#define JL_SLOT`
- Depends on: `include/js_link.h`, `include/js_sandbox.h`, `src/js_native_internal.h`

## src/js_location.c
- Doc: jd_lp_set: Defines a string property on the __locParts data object from a (ptr,len) span. * The...
- Layer: utility
- Language: c
- Symbols:
  - `jd_lp_set` (function, line 27) `static void jd_lp_set(JSContext *ctx, JSValue obj, const char *name,
                      const ...`
  - `jl_m_hist_target` (function, line 38) `JSValue jl_m_hist_target(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jd_set_location` (function, line 181) `jd_status jd_set_location(js_context *ctx, const char *href, const url_parts *parts)`
  - `jd_take_nav_request` (function, line 215) `int jd_take_nav_request(js_context *ctx, char *buf, size_t bufsz, int *replace)`
  - `jd_take_scroll` (function, line 258) `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])`
  - `jd_take_inner_scroll` (function, line 287) `size_t jd_take_inner_scroll(js_context *ctx, int32_t *out, size_t cap)`
  - `jd_take_history` (function, line 318) `char *jd_take_history(js_context *ctx, int *go)`
  - `jd_frag_push` (function, line 349) `int jd_frag_push(js_context *ctx, const char *url, int replace)`
  - `jd_pop_state` (function, line 373) `int jd_pop_state(js_context *ctx, int index)`
  - `numbers` (function, line 254) `* numbers (never as source);`
- Depends on: `include/js_dom.h`, `include/scroll_req.h`, `include/url.h`, `src/js_location_internal.h`, `src/js_native_internal.h`

## src/js_location_internal.h
- Doc: Private to js_dom.c / js_location.c: the dom.histTarget native lives with the
- Layer: utility
- Language: h
- Symbols:
  - `header` (function, line 6) `* stay out of every public header (include/ never sees quickjs.h). */ #include "quickjs.h" JSValue...`
  - `FREEDOM_JS_LOCATION_INTERNAL_H` (macro, line 2) `#define FREEDOM_JS_LOCATION_INTERNAL_H`
- Imported by: `src/js_dom.c`, `src/js_location.c`

## src/js_media.c
- Doc: jm_hook: The hook rides as the native function's own data (never reachable from page script): a...
- Layer: utility
- Language: c
- Symbols:
  - `jm_hook` (struct, line 38)
  - `fn` (type_alias, line 38) `typedef struct jm_hook { jm_frames_fn fn;`
  - `TimeRanges` (class, line 82)
  - `n_probe` (function, line 19) `static JSValue n_probe(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_frames` (function, line 41) `static JSValue n_frames(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
    ...`
  - `jm_touch` (function, line 166) `void jm_touch(js_context *ctx, dom_node_id node)`
  - `jm_install` (function, line 179) `jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx)`
- Depends on: `include/js_media.h`, `include/js_sandbox.h`, `include/media_probe.h`, `src/js_native_internal.h`

## src/js_mse.c
- Doc: state_of: if (s != NULL) { s->fn = fn; s->ctx = ctx; } return s; } static void...
- Layer: utility
- Language: c
- Symbols:
  - `parser` (struct, line 18)
  - `jme_state` (struct, line 26)
  - `window` (struct, line 113)
  - `init` (type_alias, line 17) `typedef struct parser { f4_init init;`
  - `to` (type_alias, line 112) `typedef struct window { int64_t offset, from, to;`
  - `jme_state_new` (function, line 32) `jme_state *jme_state_new(jme_request_fn fn, void *ctx)`
  - `parser_reset` (function, line 38) `static void parser_reset(parser *p)`
  - `jme_state_free` (function, line 40) `void jme_state_free(jme_state *s)`
  - `state_of` (function, line 48) `static jme_state *state_of(JSContext *ctx, JSValueConst *data)`
  - `to_us` (function, line 56) `static int64_t to_us(JSContext *ctx, JSValueConst v)`
  - `rep_value` (function, line 64) `static JSValue rep_value(JSContext *ctx, const mw_rep *r)`
  - `n_req` (function, line 78) `static JSValue n_req(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
       ...`
  - `grow` (function, line 99) `static int grow(parser *p, const uint8_t *d, size_t n)`
  - `forward` (function, line 116) `static int forward(jme_state *s, uint32_t pl, uint32_t sb, f4_kind kind, const f4_seg *g,
       ...`
  - `n_append` (function, line 133) `static JSValue n_append(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
    ...`
  - `n_reset` (function, line 180) `static JSValue n_reset(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
     ...`
  - `n_remux` (function, line 192) `static JSValue n_remux(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_file` (function, line 204) `static JSValue n_file(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
      ...`
  - `def` (function, line 371) `static void def(JSContext *ctx, JSValueConst o, const char *name, JSCFunctionData *fn, int argc, ...`
  - `jme_install` (function, line 375) `jd_status jme_install(js_context *jc, jme_state *s)`
  - `US` (macro, line 16) `#define US`
- Depends on: `include/fmp4.h`, `include/js_mse.h`, `include/js_sandbox.h`, `include/mp4_remux.h`, `src/js_native_internal.h`

## src/js_named.c
- Doc: answer: js_named -- see include/js_named.h and spec/js_named.md.  #include "js_named.h" #include...
- Layer: utility
- Language: c
- Symbols:
  - `answer` (function, line 15) `static int answer(JSContext *ctx, JSPropertyDescriptor *desc, JSValue v)`
  - `host_fn` (function, line 27) `static JSValue host_fn(JSContext *ctx, const char *name)`
  - `ask` (function, line 43) `static JSValue ask(JSContext *ctx, int what, JSValueConst obj, JSAtom prop)`
  - `member_own` (function, line 55) `static int member_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop)`
  - `m_named_obj` (function, line 72) `static JSValue m_named_obj(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `jnm_prepare` (function, line 78) `int jnm_prepare(js_context *jc)`
  - `named_own` (function, line 92) `static int named_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop)`
  - `jnm_install` (function, line 115) `int jnm_install(js_context *jc)`
- Depends on: `include/dom.h`, `include/js_dom.h`, `include/js_named.h`, `src/js_native_internal.h`

## src/js_native.c
- Doc: jn_css_ok: __cssOk(decl): 1 when the cascade keeps `decl` ("prop: value") whole.
- Layer: utility
- Language: c
- Symbols:
  - `jn_class_id` (function, line 16) `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)`
  - `jn_host_eval` (function, line 26) `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)`
  - `jn_css_ok` (function, line 36) `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jn_seal` (function, line 289) `int jn_seal(js_context *ctx)`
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
- Imported by: `src/js_addons.c`, `src/js_adopt.c`, `src/js_blob.c`, `src/js_canvas.c`, `src/js_clipboard.c`, `src/js_collection.c`, `src/js_console.c`, `src/js_cookie.c`, `src/js_crypto.c`, `src/js_cssom.c`, `src/js_cssrule.c`, `src/js_custom_elements.c`, `src/js_debug.c`, `src/js_doc_all.c`, `src/js_doc_write.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dynscript.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_event_model.c`, `src/js_event_target.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_idl.c`, `src/js_inner_text.c`, `src/js_link.c`, `src/js_location.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_named.c`, `src/js_native.c`, `src/js_navigation.c`, `src/js_range.c`, `src/js_reflect.c`, `src/js_repl.c`, `src/js_text.c`, `src/js_trusted.c`, `src/js_url.c`, `src/js_wasm.c`, `src/js_web.c`, `src/js_webaudio.c`, `src/js_webauthn.c`, `src/js_webgl.c`

## src/js_navigation.c
- Doc: L is js_location's side: list(), at(), href(), target(url), hop(kind,state,url)...
- Layer: utility
- Language: c
- Symbols:
  - `NavigationDestination` (class, line 39)
  - `NavigationTransition` (class, line 41)
  - `NavigationPrecommitController` (class, line 78)
  - `NavigationActivation` (class, line 108)
  - `jnv_install` (function, line 147) `int jnv_install(js_context *js)`
- Depends on: `include/js_navigation.h`, `src/js_native_internal.h`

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
  - `run` (function, line 438) `static int run(js_context *jc, const char *src, size_t len, const char *name)`
  - `jrf_install` (function, line 448) `int jrf_install(js_context *ctx)`
  - `jrf_install_navigator` (function, line 453) `int jrf_install_navigator(js_context *ctx)`
- Depends on: `include/js_reflect.h`, `src/js_native_internal.h`

## src/js_repl.c
- Doc: m_fb_sheet: __fbSheet(h[, text]): the CSS <link> h contributes, of any origin -- the tools read...
- Layer: utility
- Language: c
- Symbols:
  - `engine` (function, line 88) `* engine (el.matches) says which rules apply. A comment is blanked, not removed, so an offset int...`
  - `run` (function, line 235) `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
  - `m_fb_sheet` (function, line 245) `static JSValue m_fb_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jd_install_repl_api` (function, line 259) `jd_status jd_install_repl_api(js_context *ctx)`
  - `jd_set_repl_css` (function, line 271) `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)`
- Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`

## src/js_sandbox.c
- Doc: js_mem_state: We enforce the heap cap ourselves (not via JS_SetMemoryLimit, whose check runs...
- Layer: utility
- Language: c
- Symbols:
  - `js_mem_state` (struct, line 29)
  - `js_context` (struct, line 38)
  - `limit` (type_alias, line 29) `typedef struct js_mem_state { size_t limit;`
  - `js_host_slot` (function, line 86) `JSValue *js_host_slot(struct js_context *ctx)`
  - `rej_remove` (function, line 92) `static void rej_remove(js_context *c, size_t i)`
  - `js_rejection_cb` (function, line 101) `static void js_rejection_cb(JSContext *jc, JSValueConst promise, JSValueConst reason,
           ...`
  - `rej_report` (function, line 123) `static void rej_report(js_context *c)`
  - `jm_malloc` (function, line 150) `static void *jm_malloc(void *opaque, size_t size)`
  - `jm_calloc` (function, line 158) `static void *jm_calloc(void *opaque, size_t count, size_t size)`
  - `jm_free` (function, line 168) `static void jm_free(void *opaque, void *ptr)`
  - `jm_realloc` (function, line 174) `static void *jm_realloc(void *opaque, void *ptr, size_t size)`
  - `jm_usable_size` (function, line 184) `static size_t jm_usable_size(const void *ptr)`
  - `host_dup` (function, line 194) `static char *host_dup(const char *src, size_t len)`
  - `timespec_reached` (function, line 203) `static int timespec_reached(const struct timespec *now, const struct timespec *deadline)`
  - `timespec_diff_ms` (function, line 208) `static long timespec_diff_ms(const struct timespec *a, const struct timespec *b)`
  - `profile_sample` (function, line 213) `static void profile_sample(js_context *c, unsigned weight_ms)`
  - `js_profile_enable` (function, line 245) `void js_profile_enable(js_context *ctx)`
  - `js_profile_report` (function, line 251) `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
  - `throw_key` (function, line 274) `static void throw_key(JSContext *ctx, JSValueConst obj, char *key, size_t cap)`
  - `throw_hook_cb` (function, line 331) `static void throw_hook_cb(JSContext *ctx, JSValueConst obj, void *opaque)`
  - `js_throws_enable` (function, line 351) `void js_throws_enable(js_context *ctx)`
  - `js_throws_report` (function, line 357) `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
  - `m_fb_report` (function, line 379) `static JSValue m_fb_report(JSContext *jsctx, JSValueConst this_val, int argc, JSValueConst *argv,...`
  - `js_devtools_enable` (function, line 395) `void js_devtools_enable(js_context *ctx)`
  - `js_devtools_expose` (function, line 401) `js_status js_devtools_expose(js_context *ctx)`
  - `js_interrupt_cb` (function, line 417) `static int js_interrupt_cb(JSRuntime *rt, void *opaque)`
  - `is_ascii_digit` (function, line 441) `static int is_ascii_digit(char c)`
  - `js_loc_from_stack` (function, line 443) `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap,
                      i...`
  - `js_stack_limit_for` (function, line 568) `size_t js_stack_limit_for(size_t soft_stack)`
  - `process_soft_stack` (function, line 579) `static size_t process_soft_stack(void)`
  - `js_prime_stack_limit` (function, line 589) `void js_prime_stack_limit(void)`
  - `js_limits_default` (function, line 591) `js_limits js_limits_default(void)`
  - `limits_resolve` (function, line 600) `static js_limits limits_resolve(const js_limits *lim)`
  - `js_validate_source` (function, line 609) `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)`
  - `js_host_hide` (function, line 622) `static JSValue js_host_hide(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `install_host_hide` (function, line 633) `static int install_host_hide(JSContext *c)`
  - `js_context_new` (function, line 643) `js_status js_context_new(const js_limits *lim, js_context **out)`
  - `js_set_memory_limit` (function, line 691) `js_status js_set_memory_limit(js_context *ctx, size_t bytes)`
  - `js_context_free` (function, line 698) `void js_context_free(js_context *ctx)`
  - `later` (function, line 715) `static void later(struct timespec *t, unsigned long ms)`
  - `deadline_in` (function, line 721) `static struct timespec deadline_in(uint64_t ms)`
  - `arm_deadline` (function, line 728) `static void arm_deadline(js_context *ctx, uint64_t budget_ms)`
  - `js_task_begin` (function, line 734) `void js_task_begin(js_context *ctx)`
  - `js_task_count` (function, line 743) `unsigned js_task_count(const js_context *ctx)`
  - `js_extend_deadline` (function, line 745) `void js_extend_deadline(js_context *ctx, unsigned long ms)`
  - `js_set_source_hook` (function, line 751) `void js_set_source_hook(js_context *ctx, js_source_fn fn, void *opaque)`
  - `disarm_deadline` (function, line 758) `static void disarm_deadline(js_context *ctx)`
  - `js_set_time_budget` (function, line 767) `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)`
  - `js_eval` (function, line 772) `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)`
  - `js_eval_named` (function, line 776) `js_status js_eval_named(js_context *ctx, const char *src, size_t len,
                        con...`
  - `eval_in` (function, line 781) `static js_status eval_in(js_context *ctx, JSContext *jc, const char *src, size_t len,
           ...`
  - `js_eval_named_at` (function, line 866) `js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,
                        ...`
  - `world_find` (function, line 872) `static JSContext *world_find(const js_context *c, uint32_t key)`
  - `js_world_prepare` (function, line 878) `int js_world_prepare(js_context *ctx)`
  - `js_world_open` (function, line 911) `int js_world_open(js_context *ctx, uint32_t key)`
  - `js_world_share` (function, line 931) `int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name)`
  - `js_world_eval` (function, line 940) `js_status js_world_eval(js_context *ctx, uint32_t key, const char *src, size_t len,
             ...`
  - `js_pump_jobs` (function, line 947) `int js_pump_jobs(js_context *ctx, int max_jobs)`
  - `js_eval_once` (function, line 966) `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)`
  - `js_result_free` (function, line 979) `void js_result_free(js_result *res)`
  - `js_set_current_script` (function, line 1007) `void js_set_current_script(js_context *ctx, const char *src, const char *type)`
  - `js_context_raw` (function, line 1051) `void *js_context_raw(js_context *ctx)`
  - `mod_set_meta` (function, line 1084) `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)`
  - `blob_source` (function, line 1093) `static char *blob_source(js_context *c, const char *url, size_t *len)`
  - `mod_loader` (function, line 1109) `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)`
  - `js_set_module_host` (function, line 1149) `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,
                        js...`
  - `mod_fail` (function, line 1164) `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,
      ...`
  - `js_eval_module` (function, line 1179) `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,
        ...`
  - `realm_of` (function, line 1247) `static JSContext *realm_of(js_context *c, JSValueConst g)`
  - `make_named` (function, line 1260) `static JSValue make_named(JSContext *ctx, const char *name, const char *msg)`
  - `m_realm_new` (function, line 1270) `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,
                     ...`
  - `m_realm_eval` (function, line 1286) `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,
                    ...`
  - `m_realm_module` (function, line 1330) `static JSValue m_realm_module(JSContext *ctx, JSValueConst this_val, int argc,
                  ...`
  - `m_realm_adopt` (function, line 1356) `static JSValue m_realm_adopt(JSContext *ctx, JSValueConst this_val, int argc,
                   ...`
  - `js_install_realms` (function, line 1368) `js_status js_install_realms(js_context *ctx)`
  - `undefined` (function, line 541) `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...`
  - `mod_normalize` (function, line 1146) `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `JS_PROFILE_SLOTS` (macro, line 35) `#define JS_PROFILE_SLOTS`
  - `JS_PROFILE_KEY_MAX` (macro, line 36) `#define JS_PROFILE_KEY_MAX`
  - `JS_MODULE_URL_MAX` (macro, line 1056) `#define JS_MODULE_URL_MAX`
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
  - `jt_seed_ctx` (struct, line 700)
  - `jt_enable_open` (function, line 48) `jd_status jt_enable_open(js_context *ctx)`
  - `jt_enable_observers` (function, line 157) `jd_status jt_enable_observers(js_context *ctx)`
  - `jt_viewport_hint` (function, line 170) `jd_status jt_viewport_hint(js_context *ctx, int width, int height)`
  - `jt_geometry_changed` (function, line 184) `jd_status jt_geometry_changed(js_context *ctx)`
  - `jt_enable_windows` (function, line 252) `jd_status jt_enable_windows(js_context *ctx, int has_opener)`
  - `jt_take_opens` (function, line 276) `char *jt_take_opens(js_context *ctx)`
  - `jt_enable_ws` (function, line 354) `jd_status jt_enable_ws(js_context *ctx)`
  - `jt_ws_ops_free` (function, line 365) `void jt_ws_ops_free(jt_ws_op *ops, size_t n)`
  - `hex_nibble` (function, line 370) `static int hex_nibble(char c)`
  - `ws_payload` (function, line 377) `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)`
  - `jt_scan_frames` (function, line 401) `void jt_scan_frames(js_context *ctx)`
  - `jt_take_ws` (function, line 414) `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)`
  - `jt_ws_event` (function, line 469) `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `jt_enable_frames` (function, line 671) `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
  - `jt_seed_pair` (function, line 702) `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
  - `jt_enable_storage` (function, line 712) `jd_status jt_enable_storage(js_context *ctx)`
  - `jt_seed_storage` (function, line 723) `jd_status jt_seed_storage(js_context *ctx, wst_area area, const char *blob, size_t len)`
  - `jt_take_storage` (function, line 738) `int jt_take_storage(js_context *ctx, wst_area area, char **out, size_t *len)`
  - `jt_enable_worker` (function, line 785) `jd_status jt_enable_worker(js_context *ctx)`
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
  - `n_mod_imports` (function, line 267) `static JSValue n_mod_imports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_mod_exports` (function, line 288) `static JSValue n_mod_exports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_call` (function, line 348) `static JSValue n_call(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
      ...`
  - `inst_arg` (function, line 504) `static jw_inst *inst_arg(JSContext *ctx, int argc, JSValueConst *argv)`
  - `n_mem_buffer` (function, line 511) `static JSValue n_mem_buffer(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_mem_grow` (function, line 526) `static JSValue n_mem_grow(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `global_arg` (function, line 537) `static wasm_global_t *global_arg(JSContext *ctx, jw_inst *in, int argc, JSValueConst *argv)`
  - `n_global_get` (function, line 545) `static JSValue n_global_get(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_global_set` (function, line 557) `static JSValue n_global_set(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_table_len` (function, line 574) `static JSValue n_table_len(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jw_install` (function, line 679) `jd_status jw_install(js_context *ctx)`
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
  - `run_named` (function, line 133) `static int run_named(js_context *jc, const char *file, const char *name)`
  - `jwb_install_workers` (function, line 140) `int jwb_install_workers(js_context *jc)`
  - `jwb_install_inline` (function, line 142) `int jwb_install_inline(js_context *jc)`
  - `jwb_install_audio` (function, line 144) `int jwb_install_audio(js_context *jc)`
  - `jwb_install` (function, line 146) `int jwb_install(js_context *jc)`
  - `jwb_install_page` (function, line 159) `int jwb_install_page(js_context *jc)`
  - `jwb_no_network` (function, line 166) `int jwb_no_network(js_context *jc)`
- Depends on: `include/js_native.h`, `include/js_web.h`, `include/js_web_data.h`, `src/js_native_internal.h`

## src/js_webaudio.c
- Doc: state_of: static void slot_free(slot *s) { wau_free(s->c); free(s->pcm); memset(s, 0, sizeof...
- Layer: utility
- Language: c
- Symbols:
  - `slot` (struct, line 21)
  - `jau_state` (struct, line 30)
  - `jau_state_new` (function, line 38) `jau_state *jau_state_new(jme_request_fn play, jau_decode_fn decode, void *ctx)`
  - `slot_free` (function, line 44) `static void slot_free(slot *s)`
  - `jau_state_free` (function, line 50) `void jau_state_free(jau_state *s)`
  - `state_of` (function, line 57) `static jau_state *state_of(JSContext *ctx, JSValueConst *data)`
  - `num` (function, line 65) `static double num(JSContext *ctx, int argc, JSValueConst *argv, int i)`
  - `integer` (function, line 71) `static int integer(JSContext *ctx, int argc, JSValueConst *argv, int i)`
  - `slot_of` (function, line 76) `static slot *slot_of(JSContext *ctx, JSValueConst *data, int argc, JSValueConst *argv, jau_state ...`
  - `elements` (function, line 84) `static void *elements(JSContext *ctx, JSValueConst v, size_t size, size_t *n)`
  - `planes` (function, line 99) `static int planes(JSContext *ctx, JSValueConst arr, float *p[WAU_MAX_CH], size_t *n)`
  - `NATIVE` (function, line 117) `NATIVE(n_open)`
  - `hush` (function, line 130) `static void hush(jau_state *s, slot *t)`
  - `NATIVE` (function, line 142) `NATIVE(n_hush)`
  - `NATIVE` (function, line 219) `NATIVE(n_iir)`
  - `to_s16` (function, line 249) `static int16_t to_s16(float v)`
  - `flush` (function, line 254) `static void flush(jau_state *s, slot *t)`
  - `NATIVE` (function, line 317) `NATIVE(n_response)`
  - `jau_install` (function, line 384) `jd_status jau_install(js_context *jc, jau_state *s)`
  - `PCM_FRAMES` (macro, line 17) `#define PCM_FRAMES`
  - `QUIET_S` (macro, line 18) `#define QUIET_S`
  - `RENDER_MAX` (macro, line 19) `#define RENDER_MAX`
  - `NATIVE` (macro, line 114) `#define NATIVE(name)`
  - `UNUSED` (macro, line 115) `#define UNUSED`
  - `I` (macro, line 166) `#define I(k)`
  - `F` (macro, line 167) `#define F(k)`
- Depends on: `include/js_sandbox.h`, `include/js_web.h`, `include/js_webaudio.h`, `include/wa_dsp.h`, `include/web_audio.h`, `src/js_native_internal.h`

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
  - `n_size` (function, line 131) `static JSValue n_size(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jgl_install` (function, line 681) `jd_status jgl_install(js_context *ctx, jgl_exec_fn exec, void *user)`
- Depends on: `include/gl_wire.h`, `include/js_webgl.h`, `src/js_native_internal.h`, `src/js_webgl_consts.h`

## src/js_webgl_consts.h
- Doc: WebGL constants (generated once from the GLES 2/3 headers plus the WebGL-only names).
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_JS_WEBGL_CONSTS_H` (macro, line 3) `#define FREEDOM_JS_WEBGL_CONSTS_H`
- Imported by: `src/js_webgl.c`


Next: [KB_src_p13.md](KB_src_p13.md)
