# API (page 13 of 17)
Previous: [API_p12.md](API_p12.md)

## src/js_events.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `jd_click_state_new` (function) `src/js_events.c:30` `jd_click_state *jd_click_state_new(void)`
- `jd_click_state_free` (function) `src/js_events.c:35` `void jd_click_state_free(jd_click_state *s)`
- `jd_install_events` (function) `src/js_events.c:39` `jd_status jd_install_events(js_context *ctx, jd_click_state *state)`
- `jd_eval_default_action` (function) `src/js_events.c:53` `static int jd_eval_default_action(JSContext *jsctx, const char *src, size_t n,
                  ...` -- Runs one engine event-dispatch expression and maps its result to the C contract: 1 = default action proceeds, 0 = a...
- `jd_fire_click` (function) `src/js_events.c:67` `int jd_fire_click(js_context *ctx, dom_node_id node_id)`
- `jd_fire_click_at` (function) `src/js_events.c:71` `int jd_fire_click_at(js_context *ctx, dom_node_id node_id, int client_x, int client_y)`
- `jd_fire_submit_from` (function) `src/js_events.c:85` `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from)` -- Fires the submit event for form_node_id.
- `jd_fire_submit` (function) `src/js_events.c:97` `int jd_fire_submit(js_context *ctx, dom_node_id form_node_id)`
- `jd_escape_js_str` (function) `src/js_events.c:110` `static size_t jd_escape_js_str(const char *src, char *dst, size_t dstsz)` -- Escapes a string for safe interpolation into JS double-quoted string literal: replaces backslash with \\ and...
- `jd_fire_event` (function) `src/js_events.c:167` `int jd_fire_event(js_context *ctx, dom_node_id node_id,
                  const char *event_type,...`
- `jd_fire_mouse_event` (function) `src/js_events.c:216` `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,
                        const char ...`

## src/js_fetch.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `jd_pack_ptr` (function) `src/js_fetch.c:29` `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)` -- Carry the host fetch fn + its ctx as a function's closure data, each split into 32-bit halves (no assumption about...
- `jd_unpack_ptr` (function) `src/js_fetch.c:34` `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)`
- `jd_reply_object` (function) `src/js_fetch.c:44` `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,
           ...` -- The object the shim sees for one reply (shared by the synchronous host call and the deferred * delivery).
- `jd_body_arg` (function) `src/js_fetch.c:71` `static const char *jd_body_arg(JSContext *ctx, JSValueConst v, size_t *len, const char **owned)` -- A request body: a Uint8Array crosses as its bytes (borrowed: valid while argv lives and no script * runs), anything...
- `m_host_fetch` (function) `src/js_fetch.c:83` `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,
                            in...` -- __hostFetch(method, url, body) -> { status, body, contentType }.
- `m_host_fetch_async` (function) `src/js_fetch.c:114` `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,
                        ...` -- __hostFetchAsync(method, url, body, headers) -> bool: queues the request with the host and * returns at once; the...
- `send` (function) `src/js_fetch.c:137` `* callbacks fire right after send();`
- `task` (function) `src/js_fetch.c:342` `* current task (the page never waits on it);`
- `jd_install_xhr` (function) `src/js_fetch.c:366` `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)`
- `jd_net_deliver` (function) `src/js_fetch.c:370` `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...`
- `jd_install_xhr_ex` (function) `src/js_fetch.c:393` `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,
                   ...`

## src/js_geom.c
Depends on: `include/js_geom.h`
- `jg_init` (function) `src/js_geom.c:17` `void jg_init(jg_table *t)`
- `jg_free` (function) `src/js_geom.c:21` `void jg_free(jg_table *t)`
- `clamp_coord` (function) `src/js_geom.c:27` `static int32_t clamp_coord(double v, double lo)`
- `grow` (function) `src/js_geom.c:33` `static int grow(jg_table *t)`
- `push` (function) `src/js_geom.c:45` `static int push(jg_table *t, dom_node_id node, int32_t x, int32_t y, int32_t w, int32_t h)`
- `jg_add` (function) `src/js_geom.c:52` `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h)`
- `unite` (function) `src/js_geom.c:63` `static int unite(jg_rect *a, const jg_rect *b)` -- Bounding box of a and b into a; returns 1 if a changed.
- `cmp_node` (function) `src/js_geom.c:78` `static int cmp_node(const void *pa, const void *pb)`
- `jg_finish` (function) `src/js_geom.c:83` `int jg_finish(jg_table *t)`
- `jg_find` (function) `src/js_geom.c:96` `const jg_rect *jg_find(const jg_table *t, dom_node_id node)`
- `slot_of` (function) `src/js_geom.c:102` `static uint32_t slot_of(dom_node_id n)`
- `index_of` (function) `src/js_geom.c:109` `static size_t index_of(jg_table *t, uint32_t *slots, dom_node_id node, const jg_rect *seed,
     ...` -- Index of node in t->r via the local hash, inserting an empty-at-rect entry * (a copy of seed) when absent.
- `jg_aggregate` (function) `src/js_geom.c:124` `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)`
- `jg_wire_len` (function) `src/js_geom.c:163` `size_t jg_wire_len(const jg_table *t)`
- `jg_encode` (function) `src/js_geom.c:167` `int jg_encode(const jg_table *t, int32_t *out, size_t cap)`
- `in_range` (function) `src/js_geom.c:182` `static int in_range(int32_t v, int32_t lo)`
- `jg_decode` (function) `src/js_geom.c:186` `int jg_decode(const int32_t *in, size_t n, jg_table *out)`
- `fnv` (function) `src/js_geom.c:212` `static uint64_t fnv(uint64_t h, int32_t v)`
- `jg_hash` (function) `src/js_geom.c:221` `uint64_t jg_hash(const jg_table *t)`

## src/js_intl.c
Depends on: `include/js_intl.h`
- `ji_install` (function) `src/js_intl.c:423` `int ji_install(js_context *ctx)`

## src/js_location.c
Depends on: `include/js_dom.h`, `include/url.h`, `src/js_location_internal.h`, `src/js_native_internal.h`
- `jd_lp_set` (function) `src/js_location.c:25` `static void jd_lp_set(JSContext *ctx, JSValue obj, const char *name,
                      const ...` -- Defines a string property on the __locParts data object from a (ptr,len) span. * The span is copied into an engine...
- `jl_m_hist_target` (function) `src/js_location.c:36` `JSValue jl_m_hist_target(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- dom.histTarget(base, ref): the same-origin target of history.pushState/replaceState (url_history_target) as a...
- `jd_set_location` (function) `src/js_location.c:160` `jd_status jd_set_location(js_context *ctx, const char *href, const url_parts *parts)`
- `jd_take_nav_request` (function) `src/js_location.c:194` `int jd_take_nav_request(js_context *ctx, char *buf, size_t bufsz, int *replace)`
- `numbers` (function) `src/js_location.c:233` `* numbers (never as source);`
- `jd_take_scroll` (function) `src/js_location.c:237` `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])`
- `jd_take_history` (function) `src/js_location.c:272` `char *jd_take_history(js_context *ctx, int *go)`
- `jd_frag_push` (function) `src/js_location.c:303` `int jd_frag_push(js_context *ctx, const char *url, int replace)`
- `jd_pop_state` (function) `src/js_location.c:327` `int jd_pop_state(js_context *ctx, int index)`

## src/js_location_internal.h
Imported by: `src/js_dom.c`, `src/js_location.c`
- `header` (function) `src/js_location_internal.h:6` `* stay out of every public header (include/ never sees quickjs.h). */ #include "quickjs.h" JSValue...`

## src/js_media.c
Depends on: `include/js_media.h`, `include/js_sandbox.h`, `include/media_probe.h`, `src/js_native_internal.h`
- `n_probe` (function) `src/js_media.c:19` `static JSValue n_probe(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- window's media pipeline's business (the worker never decodes).
- `n_frames` (function) `src/js_media.c:41` `static JSValue n_frames(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
    ...` -- The hook rides as the native function's own data (never reachable from page script): a custom * class would need a...
- `jm_install` (function) `src/js_media.c:141` `jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx)`

## src/js_native.c
Depends on: `include/css.h`, `include/js_native.h`, `src/js_native_internal.h`
- `jn_class_id` (function) `src/js_native.c:15` `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)`
- `jn_host_eval` (function) `src/js_native.c:25` `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)`
- `jn_css_ok` (function) `src/js_native.c:35` `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` -- __cssOk(decl): 1 when the cascade keeps `decl` ("prop: value") whole.
- `jn_seal` (function) `src/js_native.c:175` `int jn_seal(js_context *ctx)`

## src/js_native_internal.h
Imported by: `src/js_canvas.c`, `src/js_custom_elements.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/js_media.c`, `src/js_native.c`, `src/js_trusted.c`, `src/js_wasm.c`
- `js_host_slot` (function) `src/js_native_internal.h:21` `JSValue *js_host_slot(struct js_context *ctx);`

## src/js_policy.c
Depends on: `include/js_policy.h`
- `eq_ci` (function) `src/js_policy.c:12` `static int eq_ci(const char *a, const char *b)` -- js_policy — implementation: pure per-host JavaScript policy decision.
- `jsp_enabled` (function) `src/js_policy.c:22` `bool jsp_enabled(jsp_mode mode, int host_allowlisted)`
- `jsp_trusted` (function) `src/js_policy.c:31` `bool jsp_trusted(bool js_enabled, int host_allowlisted)`
- `jsp_present_trusted` (function) `src/js_policy.c:35` `bool jsp_present_trusted(int host_allowlisted)`
- `jsp_mode_from_str` (function) `src/js_policy.c:39` `jsp_mode jsp_mode_from_str(const char *s)`
- `jsp_mode_str` (function) `src/js_policy.c:51` `const char *jsp_mode_str(jsp_mode mode)`

## src/js_sandbox.c
Depends on: `include/js_sandbox.h`
- `js_host_slot` (function) `src/js_sandbox.c:78` `JSValue *js_host_slot(struct js_context *ctx)` -- int                  prof_on; struct timespec      prof_last; unsigned             prof_total; size_t...
- `rej_remove` (function) `src/js_sandbox.c:84` `static void rej_remove(js_context *c, size_t i)`
- `js_rejection_cb` (function) `src/js_sandbox.c:92` `static void js_rejection_cb(JSContext *jc, JSValueConst promise, JSValueConst reason,
           ...`
- `rej_report` (function) `src/js_sandbox.c:111` `static void rej_report(js_context *c)` -- Hands each still-unhandled rejection to the page, oldest first.
- `jm_malloc` (function) `src/js_sandbox.c:136` `static void *jm_malloc(void *opaque, size_t size)`
- `jm_calloc` (function) `src/js_sandbox.c:144` `static void *jm_calloc(void *opaque, size_t count, size_t size)`
- `jm_free` (function) `src/js_sandbox.c:154` `static void jm_free(void *opaque, void *ptr)`
- `jm_realloc` (function) `src/js_sandbox.c:160` `static void *jm_realloc(void *opaque, void *ptr, size_t size)`
- `jm_usable_size` (function) `src/js_sandbox.c:170` `static size_t jm_usable_size(const void *ptr)`
- `host_dup` (function) `src/js_sandbox.c:180` `static char *host_dup(const char *src, size_t len)`
- `timespec_reached` (function) `src/js_sandbox.c:189` `static int timespec_reached(const struct timespec *now, const struct timespec *deadline)`
- `timespec_diff_ms` (function) `src/js_sandbox.c:194` `static long timespec_diff_ms(const struct timespec *a, const struct timespec *b)`
- `profile_sample` (function) `src/js_sandbox.c:199` `static void profile_sample(js_context *c, unsigned weight_ms)` -- out[len] = '\0'; return out; } static int timespec_reached(const struct timespec *now, const struct timespec...
- `js_profile_enable` (function) `src/js_sandbox.c:231` `void js_profile_enable(js_context *ctx)`
- `js_profile_report` (function) `src/js_sandbox.c:237` `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
- `throw_key` (function) `src/js_sandbox.c:260` `static void throw_key(JSContext *ctx, JSValueConst obj, char *key, size_t cap)` -- if (!used[i] && (best == ctx->prof_n || ctx->prof[i].hits > ctx->prof[best].hits)) best = i; if (best ==...
- `throw_hook_cb` (function) `src/js_sandbox.c:317` `static void throw_hook_cb(JSContext *ctx, JSValueConst obj, void *opaque)`
- `js_throws_enable` (function) `src/js_sandbox.c:337` `void js_throws_enable(js_context *ctx)`
- `js_throws_report` (function) `src/js_sandbox.c:343` `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
- `m_fb_report` (function) `src/js_sandbox.c:365` `static JSValue m_fb_report(JSContext *jsctx, JSValueConst this_val, int argc, JSValueConst *argv,...` -- for (size_t i = 0; i < ctx->thr_n; i++) if (!used[i] && (best == ctx->thr_n || ctx->thr[i].hits >...
- `js_devtools_enable` (function) `src/js_sandbox.c:381` `void js_devtools_enable(js_context *ctx)`
- `js_devtools_expose` (function) `src/js_sandbox.c:387` `js_status js_devtools_expose(js_context *ctx)`
- `js_interrupt_cb` (function) `src/js_sandbox.c:403` `static int js_interrupt_cb(JSRuntime *rt, void *opaque)` -- uint64_t u = (uint64_t)(uintptr_t)ctx; static const char *const names[2] = { "__fbProfile", "__fbThrows" }; JSValue...
- `is_ascii_digit` (function) `src/js_sandbox.c:427` `static int is_ascii_digit(char c)`
- `js_loc_from_stack` (function) `src/js_sandbox.c:429` `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap,
                      i...`
- `undefined` (function) `src/js_sandbox.c:521` `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...`
- `js_stack_limit_for` (function) `src/js_sandbox.c:548` `size_t js_stack_limit_for(size_t soft_stack)`
- `process_soft_stack` (function) `src/js_sandbox.c:559` `static size_t process_soft_stack(void)`
- `js_prime_stack_limit` (function) `src/js_sandbox.c:569` `void js_prime_stack_limit(void)`
- `js_limits_default` (function) `src/js_sandbox.c:571` `js_limits js_limits_default(void)`
- `limits_resolve` (function) `src/js_sandbox.c:580` `static js_limits limits_resolve(const js_limits *lim)`
- `js_validate_source` (function) `src/js_sandbox.c:589` `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)`
- `js_context_new` (function) `src/js_sandbox.c:600` `js_status js_context_new(const js_limits *lim, js_context **out)`
- `js_context_free` (function) `src/js_sandbox.c:641` `void js_context_free(js_context *ctx)`
- `deadline_in` (function) `src/js_sandbox.c:654` `static struct timespec deadline_in(uint64_t ms)`
- `arm_deadline` (function) `src/js_sandbox.c:666` `static void arm_deadline(js_context *ctx, uint64_t budget_ms)`
- `js_task_begin` (function) `src/js_sandbox.c:672` `void js_task_begin(js_context *ctx)`
- `disarm_deadline` (function) `src/js_sandbox.c:681` `static void disarm_deadline(js_context *ctx)` -- ctx->deadline = deadline_in(budget_ms); ctx->interrupted = 0; ctx->has_deadline = 1; } void js_task_begin(js_context...
- `js_set_time_budget` (function) `src/js_sandbox.c:690` `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)`
- `js_eval` (function) `src/js_sandbox.c:695` `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)`
- `js_eval_named` (function) `src/js_sandbox.c:699` `js_status js_eval_named(js_context *ctx, const char *src, size_t len,
                        con...`
- `js_pump_jobs` (function) `src/js_sandbox.c:782` `int js_pump_jobs(js_context *ctx, int max_jobs)`
- `js_eval_once` (function) `src/js_sandbox.c:801` `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)`
- `js_result_free` (function) `src/js_sandbox.c:814` `void js_result_free(js_result *res)`
- `js_set_current_script` (function) `src/js_sandbox.c:842` `void js_set_current_script(js_context *ctx, const char *src, const char *type)`
- `js_context_raw` (function) `src/js_sandbox.c:878` `void *js_context_raw(js_context *ctx)`
- `mod_set_meta` (function) `src/js_sandbox.c:910` `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)` -- size_t cap = nlen + JS_MODULE_URL_MAX; char *out = (char *)calloc(cap, 1); if (out == NULL) {...
- `mod_loader` (function) `src/js_sandbox.c:919` `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)` -- free(out); return r; } /* Sets import.meta.url of a compiled module to its absolute URL. static void...
- `mod_normalize` (function) `src/js_sandbox.c:955` `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);`
- `js_set_module_host` (function) `src/js_sandbox.c:958` `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,
                        js...`
- `mod_fail` (function) `src/js_sandbox.c:973` `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,
      ...` -- Fills res from the pending exception (or the given rejection value, which is * thrown first so the one capture path...
- `js_eval_module` (function) `src/js_sandbox.c:988` `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,
        ...`
- `realm_of` (function) `src/js_sandbox.c:1055` `static JSContext *realm_of(js_context *c, JSValueConst g)` -- The owning js_context rides in each native's closure data, split into 32-bit * halves (no assumption about JS number...
- `throw_named` (function) `src/js_sandbox.c:1068` `static JSValue throw_named(JSContext *ctx, const char *name, const char *msg)`
- `m_realm_new` (function) `src/js_sandbox.c:1078` `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,
                     ...`
- `m_realm_eval` (function) `src/js_sandbox.c:1092` `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,
                    ...` -- __realmEval(global, code, name): a classic script in that realm.
- `m_realm_clone` (function) `src/js_sandbox.c:1128` `static JSValue m_realm_clone(JSContext *ctx, JSValueConst this_val, int argc,
                   ...` -- __realmClone(value, global): structured copy into global's realm through the * serializer WITHOUT bytecode -- a...
- `js_install_realms` (function) `src/js_sandbox.c:1150` `js_status js_install_realms(js_context *ctx)`

## src/js_trusted.c
Depends on: `include/js_trusted.h`, `include/web_storage.h`, `src/js_native_internal.h`
- `jt_enable_open` (function) `src/js_trusted.c:44` `jd_status jt_enable_open(js_context *ctx)`
- `jt_enable_observers` (function) `src/js_trusted.c:124` `jd_status jt_enable_observers(js_context *ctx)`
- `jt_viewport_hint` (function) `src/js_trusted.c:137` `jd_status jt_viewport_hint(js_context *ctx, int width)`
- `jt_geometry_changed` (function) `src/js_trusted.c:151` `jd_status jt_geometry_changed(js_context *ctx)`
- `jt_enable_windows` (function) `src/js_trusted.c:219` `jd_status jt_enable_windows(js_context *ctx, int has_opener)`
- `jt_take_opens` (function) `src/js_trusted.c:243` `char *jt_take_opens(js_context *ctx)`
- `jt_enable_ws` (function) `src/js_trusted.c:320` `jd_status jt_enable_ws(js_context *ctx)`
- `jt_ws_ops_free` (function) `src/js_trusted.c:331` `void jt_ws_ops_free(jt_ws_op *ops, size_t n)`
- `hex_nibble` (function) `src/js_trusted.c:336` `static int hex_nibble(char c)`
- `ws_payload` (function) `src/js_trusted.c:343` `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)` -- } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for (size_t i = 0; i < n; ++i) {...
- `jt_take_ws` (function) `src/js_trusted.c:367` `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)`
- `jt_ws_event` (function) `src/js_trusted.c:418` `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)`
- `jt_enable_frames` (function) `src/js_trusted.c:589` `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
- `jt_seed_pair` (function) `src/js_trusted.c:635` `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
- `jt_enable_storage` (function) `src/js_trusted.c:645` `jd_status jt_enable_storage(js_context *ctx, const char *blob, size_t len)`
- `jt_take_storage` (function) `src/js_trusted.c:665` `int jt_take_storage(js_context *ctx, char **out, size_t *len)`
- `explicitly` (function) `src/js_trusted.c:713` `* explicitly (no window, no document). Delivery is always a timer task. */
static const char JT_W...`
- `jt_enable_worker` (function) `src/js_trusted.c:795` `jd_status jt_enable_worker(js_context *ctx)`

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
- `n_mod_imports` (function) `src/js_wasm.c:266` `static JSValue n_mod_imports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (m == NULL) return jw_throw(ctx, "CompileError", "invalid WebAssembly module"); jw_mod *jm = (jw_mod *)calloc(1...
- `n_mod_exports` (function) `src/js_wasm.c:287` `static JSValue n_mod_exports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- for (size_t i = 0; i < v.num_elems && i < FC_WASM_MAX_IMPORTS; ++i) { const wasm_importtype_t *it = v.data[i]...
- `n_call` (function) `src/js_wasm.c:347` `static JSValue n_call(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
      ...` -- results->num_elems = h->nres; } JS_FreeValue(ctx, r); if (in->has_pending) { wasm_message_t msg...
- `inst_arg` (function) `src/js_wasm.c:503` `static jw_inst *inst_arg(JSContext *ctx, int argc, JSValueConst *argv)`
- `n_mem_buffer` (function) `src/js_wasm.c:510` `static JSValue n_mem_buffer(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- wasm_exporttype_vec_delete(&ev); JSValue pair = JS_NewArray(ctx); JS_SetPropertyUint32(ctx, pair, 0, obj)...
- `n_mem_grow` (function) `src/js_wasm.c:525` `static JSValue n_mem_grow(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `global_arg` (function) `src/js_wasm.c:536` `static wasm_global_t *global_arg(JSContext *ctx, jw_inst *in, int argc, JSValueConst *argv)`
- `n_global_get` (function) `src/js_wasm.c:544` `static JSValue n_global_get(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_global_set` (function) `src/js_wasm.c:556` `static JSValue n_global_set(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_table_len` (function) `src/js_wasm.c:573` `static JSValue n_table_len(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `jw_install` (function) `src/js_wasm.c:657` `jd_status jw_install(js_context *ctx)`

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

## src/media_decoder.c
Depends on: `include/media_decoder.h`, `include/util.h`
- `open` (function) `src/media_decoder.c:18` `*
 * Sandbox: the decoder needs open() for shared libraries (.so loading) and
 * brk/mmap for FFm...`
- `mem_read` (function) `src/media_decoder.c:56` `static int mem_read(void *o, uint8_t *buf, int n)`
- `mem_seek` (function) `src/media_decoder.c:66` `static int64_t mem_seek(void *o, int64_t off, int whence)`
- `mem_pb_free` (function) `src/media_decoder.c:79` `static void mem_pb_free(AVIOContext *pb)` -- Frees what mem_open attached to a context (the copy and the AVIO); the context itself is the * caller's (avformat...
- `mem_close` (function) `src/media_decoder.c:87` `static void mem_close(AVFormatContext **f)`
- `mem_open` (function) `src/media_decoder.c:95` `static AVFormatContext *mem_open(const uint8_t *data, size_t len)` -- mem_src *m = (mem_src *)pb->opaque; if (m != NULL) { free(m->d); free(m); } av_freep(&pb->buffer)...
- `decoder_close` (function) `src/media_decoder.c:146` `static void decoder_close(decoder_ctx *dc)` -- AVFrame         *frame;  /* decoded frame (YUV) AVFrame         *rgb;    /* converted frame (ARGB) AVFrame...
- `decoder_init` (function) `src/media_decoder.c:164` `static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len)` -- Initialises the decoder from the first TS segment bytes.
- `frame_pts_us` (function) `src/media_decoder.c:254` `static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback)` -- Rescales a decoded frame's PTS to microseconds using the time base of the * stream it came from; frames without a...
- `av_rescale_q` (function) `src/media_decoder.c:256` `return av_rescale_q(f->pts, tb, (AVRational)`
- `send_video_frame` (function) `src/media_decoder.c:261` `static void send_video_frame(decoder_ctx *dc, int64_t pts_us)` -- Converts the current dc->frame (YUV) to BGRA and sends it as MD_FRAME with * the given PTS in microseconds.
- `send_audio_frame` (function) `src/media_decoder.c:281` `static void send_audio_frame(decoder_ctx *dc, int64_t pts_us)` -- Converts the current dc->audio_frame to interleaved S16LE PCM and sends it as MD_AUDIO_FRAME with the given PTS in...
- `decode_segment` (function) `src/media_decoder.c:315` `static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len)` -- Decodes one segment of TS data and sends frames.
- `dropped` (function) `src/media_decoder.c:394` `* the codec in permanent EOF state: every segment after the first decoded * one was silently dropped ("plays a...`
- `media_decoder_run` (function) `src/media_decoder.c:404` `void media_decoder_run(int out_fd, int cmd_fd)`
- `media_decoder_spawn` (function) `src/media_decoder.c:474` `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd)`
- `fd` (function) `src/media_decoder.c:494` `* prevent the Wayland display fd (inherited from the parent) from * surviving the exec. An inherited Wayland fd...`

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
- `os_policy_allows` (function) `src/os_sandbox.c:52` `int os_policy_allows(long syscall_nr)`
- `os_policy_size` (function) `src/os_sandbox.c:59` `size_t os_policy_size(void)`
- `os_prot_allowed` (function) `src/os_sandbox.c:65` `int os_prot_allowed(long syscall_nr, unsigned long prot)` -- W^X mirror: mmap/mprotect keep their membership but lose any request that asks * for executable memory.
- `os_no_dump` (function) `src/os_sandbox.c:75` `os_status os_no_dump(void)` -- Anti-dump defense in depth: undumpable + no core file, so neither a crash nor a foreign ptrace can exfiltrate worker...
- `excluded` (function) `src/os_sandbox.c:89` `* intentionally excluded (they need /proc remounting and a post-unshare fork). */
int os_namespac...`
- `os_isolate_namespaces` (function) `src/os_sandbox.c:94` `os_status os_isolate_namespaces(void)`
- `os_policy_allows` (function) `src/os_sandbox.c:106` `int os_policy_allows(long syscall_nr)`
- `os_policy_size` (function) `src/os_sandbox.c:107` `size_t os_policy_size(void)`
- `os_prot_allowed` (function) `src/os_sandbox.c:108` `int os_prot_allowed(long syscall_nr, unsigned long prot)`
- `os_no_dump` (function) `src/os_sandbox.c:111` `os_status os_no_dump(void)`
- `os_harden` (function) `src/os_sandbox.c:113` `os_status os_harden(os_violation action)`
- `os_namespace_flags` (function) `src/os_sandbox.c:115` `int os_namespace_flags(void)`
- `os_isolate_namespaces` (function) `src/os_sandbox.c:116` `os_status os_isolate_namespaces(void)`
- `os_harden` (function) `src/os_sandbox.c:145` `os_status os_harden(os_violation action)`
- `number` (function) `src/os_sandbox.c:157` `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD | BPF_W |...`
- `headroom` (function) `src/os_sandbox.c:203` `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));`
- `ll_create_ruleset` (function) `src/os_sandbox.c:239` `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,
                         ...`
- `ll_add_rule` (function) `src/os_sandbox.c:244` `static long ll_add_rule(int fd, enum landlock_rule_type type,
                        const void ...`
- `ll_restrict_self` (function) `src/os_sandbox.c:249` `static long ll_restrict_self(int fd, uint32_t flags)`
- `ll_handled` (function) `src/os_sandbox.c:265` `static uint64_t ll_handled(int abi)` -- The set of FS rights the ruleset handles, masked to what this ABI supports so * landlock_create_ruleset does not...
- `ll_read_access` (function) `src/os_sandbox.c:279` `static uint64_t ll_read_access(uint64_t handled)`
- `os_landlock_abi` (function) `src/os_sandbox.c:285` `int os_landlock_abi(void)`
- `os_landlock_restrict` (function) `src/os_sandbox.c:291` `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
- `fields` (function) `src/os_sandbox.c:303` `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...`
- `os_landlock_abi` (function) `src/os_sandbox.c:331` `int os_landlock_abi(void)`
- `os_landlock_restrict` (function) `src/os_sandbox.c:332` `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`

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


Next: [API_p14.md](API_p14.md)
