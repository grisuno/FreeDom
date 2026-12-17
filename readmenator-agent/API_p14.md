# API (page 14 of 19)
Previous: [API_p13.md](API_p13.md)

## src/js_dom_internal.h
Depends on: `include/dom.h`, `include/js_dom.h`
Imported by: `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`
- `jd_opaque_get` (function) `src/js_dom_internal.h:11` `jd_opaque *jd_opaque_get(JSContext *ctx);`
- `jd_idx` (function) `src/js_dom_internal.h:12` `dom_index *jd_idx(JSContext *ctx);`
- `jd_handle` (function) `src/js_dom_internal.h:14` `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out);` -- Private to the js_dom family (js_dom.c, js_fetch.c, js_events.c, js_embed.c): * the context accessors every native...

## src/js_embed.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `include/video_scan.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `try_create_iframe_from_script` (function) `src/js_embed.c:88` `static int try_create_iframe_from_script(dom_index *idx,
                                        ...` -- Scans an inline script body for `video[N]` or `video_data` assignment and extracts the first usable iframe src.
- `jd_video_from_scripts` (function) `src/js_embed.c:205` `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts,
                   ...`
- `jd_inject_video_shim` (function) `src/js_embed.c:244` `jd_status jd_inject_video_shim(js_context *ctx)`
- `jd_process_iframes` (function) `src/js_embed.c:255` `void jd_process_iframes(js_context *ctx, dom_index *idx,
                        jd_fetch_fn fn, ...`

## src/js_env.c
Depends on: `include/anti_fp.h`, `include/js_crypto.h`, `include/js_env.h`, `include/js_sandbox.h`, `include/sha2.h`, `src/js_native_internal.h`
- `primitives` (function) `src/js_env.c:6` `* the pure anti_fp primitives (one audited source of normalized constants);`
- `wall_clock_ms` (function) `src/js_env.c:38` `static uint64_t wall_clock_ms(void)`
- `monotonic_ms` (function) `src/js_env.c:44` `static double monotonic_ms(void)`
- `m_date_now` (function) `src/js_env.c:52` `static JSValue m_date_now(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_perf_now` (function) `src/js_env.c:60` `static JSValue m_perf_now(JSContext *ctx, JSValueConst this_val,
                          int ar...` -- performance.now: coarsened elapsed since the origin bound at install time, so * it never leaks the host uptime.
- `m_date_now_exact` (function) `src/js_env.c:74` `static JSValue m_date_now_exact(JSContext *ctx, JSValueConst this_val,
                          ...` -- Trusted-host clocks (owner decision 2026-10-26): 1 ms like a stock Firefox, no coarse grid, and *...
- `m_perf_now_exact` (function) `src/js_env.c:80` `static JSValue m_perf_now_exact(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_empty_array` (function) `src/js_env.c:100` `static JSValue m_empty_array(JSContext *ctx, JSValueConst this_val,
                             ...`
- `m_get_random_values` (function) `src/js_env.c:118` `static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,
                       ...`
- `m_random_uuid` (function) `src/js_env.c:148` `static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,
                             ...`
- `reject_named` (function) `src/js_env.c:167` `static JSValue reject_named(JSContext *ctx, const char *name, const char *msg)` -- Rejected promise carrying an Error of the given name (WebCrypto reports through DOMException * names; the engine has...
- `m_subtle_digest` (function) `src/js_env.c:184` `static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,
                           ...` -- crypto.subtle.digest(algorithm, data): a Promise of the ArrayBuffer digest.
- `def_val` (function) `src/js_env.c:237` `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)` -- Always takes ownership of v: JS_DefinePropertyValueStr consumes it (freeing it even when the define fails).
- `def_str` (function) `src/js_env.c:243` `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)`
- `def_int` (function) `src/js_env.c:247` `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)`
- `def_fn` (function) `src/js_env.c:251` `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,
                  JSCFuncti...`
- `build_languages` (function) `src/js_env.c:258` `static JSValue build_languages(JSContext *ctx, const char *langs)` -- navigator.languages: a sealed array built by splitting fp_accept_language() * (e.g. "en-US,en") on commas.
- `m_captured` (function) `src/js_env.c:293` `static JSValue m_captured(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
  ...` -- An object with a prototype of its own. jn_seal turns that private prototype into the interface prototype...
- `promote_to_getters` (function) `src/js_env.c:301` `static int promote_to_getters(JSContext *ctx, JSValueConst vals, JSValueConst proto)` -- Moves every own property of `vals` onto `proto` as an enumerable, configurable getter * named "get <key>" with no...
- `build_navigator` (function) `src/js_env.c:326` `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,
        ...`
- `build_screen` (function) `src/js_env.c:419` `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)`
- `build_crypto` (function) `src/js_env.c:463` `static int build_crypto(JSContext *ctx, JSValueConst global)`
- `build_perf_timing` (function) `src/js_env.c:477` `static int build_perf_timing(JSContext *ctx, JSValueConst perf)`
- `build_perf_navigation` (function) `src/js_env.c:491` `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)`
- `build_performance` (function) `src/js_env.c:503` `static int build_performance(JSContext *ctx, JSValueConst global, int exact)`
- `override_date_now` (function) `src/js_env.c:535` `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)` -- Replaces the built-in Date.now with the coarsened version, non-writable and * non-configurable so a script cannot...
- `make_readback` (function) `src/js_env.c:579` `static JSValue make_readback(JSContext *ctx, uint64_t key)`
- `build_readback_obj` (function) `src/js_env.c:587` `static int build_readback_obj(JSContext *ctx, JSValueConst global,
                              ...`
- `je_install` (function) `src/js_env.c:600` `je_status je_install(js_context *ctx, int screen_w, int screen_h)`
- `je_install_identity` (function) `src/js_env.c:604` `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,
                      ...`
- `je_install_identity_trusted` (function) `src/js_env.c:609` `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,
              ...`
- `je_install_canvas` (function) `src/js_env.c:630` `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)`

## src/js_event_model.c
Depends on: `include/js_event_model.h`, `src/js_native_internal.h`
- `jev_install` (function) `src/js_event_model.c:158` `int jev_install(js_context *jc)`

## src/js_event_target.c
Depends on: `include/js_event_target.h`, `src/js_native_internal.h`
- `jet_install` (function) `src/js_event_target.c:63` `int jet_install(js_context *jc)`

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
- `jd_call_host` (function) `src/js_events.c:115` `static int32_t jd_call_host(JSContext *jsctx, const char *name, int argc, JSValue *argv, int32_t ...` -- Calls the host function `name` (a private member of __G) with args it takes over; *out gets its integer result, or...
- `jd_fire_host_key` (function) `src/js_events.c:138` `static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key...` -- One key of the window (spec/js_dom.md 7d). "hostkey": sent to document.activeElement, where `value` is the character...
- `jd_fire_event` (function) `src/js_events.c:150` `int jd_fire_event(js_context *ctx, dom_node_id node_id,
                  const char *event_type,...`
- `jd_focus_node` (function) `src/js_events.c:187` `dom_node_id jd_focus_node(js_context *ctx)`
- `jd_fire_mouse_event` (function) `src/js_events.c:199` `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,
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
- `task` (function) `src/js_fetch.c:349` `* current task (the page never waits on it);`
- `jd_install_xhr` (function) `src/js_fetch.c:373` `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)`
- `jd_net_deliver` (function) `src/js_fetch.c:377` `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...`
- `jd_install_xhr_ex` (function) `src/js_fetch.c:400` `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,
                   ...`

## src/js_geom.c
Depends on: `include/js_geom.h`
- `jg_init` (function) `src/js_geom.c:17` `void jg_init(jg_table *t)`
- `jg_free` (function) `src/js_geom.c:21` `void jg_free(jg_table *t)`
- `clamp_coord` (function) `src/js_geom.c:27` `static int32_t clamp_coord(double v, double lo)`
- `grow` (function) `src/js_geom.c:33` `static int grow(jg_table *t)`
- `push` (function) `src/js_geom.c:47` `static int push(jg_table *t, dom_node_id node, int32_t x, int32_t y, int32_t w, int32_t h,
      ...`
- `add` (function) `src/js_geom.c:54` `static int add(jg_table *t, dom_node_id node, double x, double y, double w, double h, int32_t flags)`
- `jg_add` (function) `src/js_geom.c:63` `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h)`
- `jg_add_box` (function) `src/js_geom.c:67` `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof)`
- `unite` (function) `src/js_geom.c:73` `static int unite(int32_t *x, int32_t *y, int32_t *w, int32_t *h,
                 int32_t bx, int...` -- Grows the rect at *x..*h to contain bx..bh; returns 1 if it changed.
- `unite_extent` (function) `src/js_geom.c:87` `static int unite_extent(jg_rect *a, const jg_rect *b)`
- `unite_own` (function) `src/js_geom.c:92` `static int unite_own(jg_rect *a, const jg_rect *b)` -- int64_t ay1 = (int64_t)*y + *h, by1 = (int64_t)by + bh; int64_t nw = (ax1 > bx1 ? ax1 : bx1) - x0, nh = (ay1 > by1 ?...
- `merge_same_node` (function) `src/js_geom.c:101` `static void merge_same_node(jg_rect *a, const jg_rect *b)` -- static int unite_extent(jg_rect *a, const jg_rect *b) { return unite(&a->ex, &a->ey, &a->ew, &a->eh, b->ex, b->ey...
- `cmp_node` (function) `src/js_geom.c:111` `static int cmp_node(const void *pa, const void *pb)`
- `jg_finish` (function) `src/js_geom.c:116` `int jg_finish(jg_table *t)`
- `jg_find` (function) `src/js_geom.c:129` `const jg_rect *jg_find(const jg_table *t, dom_node_id node)`
- `slot_of` (function) `src/js_geom.c:135` `static uint32_t slot_of(dom_node_id n)`
- `index_of` (function) `src/js_geom.c:142` `static size_t index_of(jg_table *t, uint32_t *slots, dom_node_id node, const jg_rect *seed,
     ...` -- Index of node in t->r via the local hash, inserting an entry with only seed's extent * when absent.
- `jg_aggregate` (function) `src/js_geom.c:157` `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)`
- `jg_wire_len` (function) `src/js_geom.c:203` `size_t jg_wire_len(const jg_table *t)`
- `jg_encode` (function) `src/js_geom.c:207` `int jg_encode(const jg_table *t, int32_t *out, size_t cap)`
- `in_range` (function) `src/js_geom.c:223` `static int in_range(int32_t v, int32_t lo)`
- `jg_decode` (function) `src/js_geom.c:227` `int jg_decode(const int32_t *in, size_t n, jg_table *out)`
- `fnv` (function) `src/js_geom.c:254` `static uint64_t fnv(uint64_t h, int32_t v)`
- `jg_hash` (function) `src/js_geom.c:263` `uint64_t jg_hash(const jg_table *t)`

## src/js_idl.c
Depends on: `include/js_idl.h`, `src/js_native_internal.h`
- `jid_install` (function) `src/js_idl.c:168` `int jid_install(js_context *jc)`
- `jid_finish` (function) `src/js_idl.c:178` `int jid_finish(js_context *jc)`

## src/js_inner_text.c
Depends on: `include/js_inner_text.h`, `src/js_native_internal.h`
- `jit_install` (function) `src/js_inner_text.c:69` `int jit_install(js_context *jc)`

## src/js_intl.c
Depends on: `include/js_intl.h`
- `ji_install` (function) `src/js_intl.c:423` `int ji_install(js_context *ctx)`

## src/js_link.c
Depends on: `include/js_link.h`, `include/js_sandbox.h`, `src/js_native_internal.h`
- `n_reply` (function) `src/js_link.c:16` `static JSValue n_reply(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
     ...` -- js_link -- see include/js_link.h and spec/link_sheets.md.  #include "js_link.h" #include <string.h> #include...
- `jl_install` (function) `src/js_link.c:50` `jd_status jl_install(js_context *ctx, jl_reply_fn fn, void *fn_ctx)`
- `call_host` (function) `src/js_link.c:69` `static int call_host(JSContext *c, uint32_t which, int argc, JSValue *argv)` -- JSValue hd = JS_NewArrayBufferCopy(c, (const uint8_t *)&hk, sizeof hk); JSValue f = JS_NewCFunctionData(c, n_reply...
- `jl_start` (function) `src/js_link.c:87` `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest)`
- `jl_fire` (function) `src/js_link.c:94` `int jl_fire(js_context *ctx, dom_node_id h, int ok)`

## src/js_location.c
Depends on: `include/js_dom.h`, `include/url.h`, `src/js_location_internal.h`, `src/js_native_internal.h`
- `jd_lp_set` (function) `src/js_location.c:25` `static void jd_lp_set(JSContext *ctx, JSValue obj, const char *name,
                      const ...` -- Defines a string property on the __locParts data object from a (ptr,len) span. * The span is copied into an engine...
- `jl_m_hist_target` (function) `src/js_location.c:36` `JSValue jl_m_hist_target(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.histTarget(base, ref): the same-origin target of history.pushState/replaceState (url_history_target) as a...
- `jd_set_location` (function) `src/js_location.c:165` `jd_status jd_set_location(js_context *ctx, const char *href, const url_parts *parts)`
- `jd_take_nav_request` (function) `src/js_location.c:199` `int jd_take_nav_request(js_context *ctx, char *buf, size_t bufsz, int *replace)`
- `numbers` (function) `src/js_location.c:238` `* numbers (never as source);`
- `jd_take_scroll` (function) `src/js_location.c:242` `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])`
- `jd_take_history` (function) `src/js_location.c:277` `char *jd_take_history(js_context *ctx, int *go)`
- `jd_frag_push` (function) `src/js_location.c:308` `int jd_frag_push(js_context *ctx, const char *url, int replace)`
- `jd_pop_state` (function) `src/js_location.c:332` `int jd_pop_state(js_context *ctx, int index)`

## src/js_location_internal.h
Imported by: `src/js_dom.c`, `src/js_location.c`
- `header` (function) `src/js_location_internal.h:6` `* stay out of every public header (include/ never sees quickjs.h). */ #include "quickjs.h" JSValue...`

## src/js_media.c
Depends on: `include/js_media.h`, `include/js_sandbox.h`, `include/media_probe.h`, `src/js_native_internal.h`
- `n_probe` (function) `src/js_media.c:19` `static JSValue n_probe(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- window's media pipeline's business (the worker never decodes).
- `n_frames` (function) `src/js_media.c:41` `static JSValue n_frames(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
    ...` -- The hook rides as the native function's own data (never reachable from page script): a custom * class would need a...
- `jm_install` (function) `src/js_media.c:144` `jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx)`

## src/js_mse.c
Depends on: `include/fmp4.h`, `include/js_mse.h`, `include/js_sandbox.h`, `src/js_native_internal.h`
- `jme_state_new` (function) `src/js_mse.c:31` `jme_state *jme_state_new(jme_request_fn fn, void *ctx)`
- `parser_reset` (function) `src/js_mse.c:37` `static void parser_reset(parser *p)`
- `jme_state_free` (function) `src/js_mse.c:39` `void jme_state_free(jme_state *s)`
- `state_of` (function) `src/js_mse.c:47` `static jme_state *state_of(JSContext *ctx, JSValueConst *data)` -- if (s != NULL) { s->fn = fn; s->ctx = ctx; } return s; } static void parser_reset(parser *p) { free(p->b); memset(p...
- `to_us` (function) `src/js_mse.c:55` `static int64_t to_us(JSContext *ctx, JSValueConst v)`
- `rep_value` (function) `src/js_mse.c:63` `static JSValue rep_value(JSContext *ctx, const mw_rep *r)` -- uint8_t *b = JS_GetArrayBuffer(ctx, &n, data[0]); jme_state *s = NULL; if (b != NULL && n == sizeof s) memcpy(&s, b...
- `n_req` (function) `src/js_mse.c:77` `static JSValue n_req(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
       ...` -- static JSValue rep_value(JSContext *ctx, const mw_rep *r) { JSValue a = JS_NewArray(ctx), g = JS_NewArray(ctx); for...
- `grow` (function) `src/js_mse.c:98` `static int grow(parser *p, const uint8_t *d, size_t n)`
- `forward` (function) `src/js_mse.c:115` `static int forward(jme_state *s, uint32_t pl, uint32_t sb, f4_kind kind, const f4_seg *g,
       ...` -- size_t nc = (p->n + n) * 2; uint8_t *b = (uint8_t *)realloc(p->b, nc); if (b == NULL) return -1; p->b = b; p->cap =...
- `n_append` (function) `src/js_mse.c:132` `static JSValue n_append(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
    ...` -- N.append(player, sb, u8, timestampOffset, windowStart, windowEnd) -> [status, inits, duration, width, height, video...
- `n_reset` (function) `src/js_mse.c:179` `static JSValue n_reset(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
     ...` -- JSValue a = JS_NewArray(ctx), rv = rep_value(ctx, &rep); JS_SetPropertyUint32(ctx, a, 0, JS_NewInt32(ctx, st))...
- `def` (function) `src/js_mse.c:326` `static void def(JSContext *ctx, JSValueConst o, const char *name, JSCFunctionData *fn, int argc, ...`
- `jme_install` (function) `src/js_mse.c:330` `jd_status jme_install(js_context *jc, jme_state *s)`

## src/js_native.c
Depends on: `include/css.h`, `include/js_idl.h`, `include/js_native.h`, `src/js_idl_len.inc`, `src/js_idl_parent.inc`, `src/js_native_internal.h`
- `jn_class_id` (function) `src/js_native.c:16` `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)`
- `jn_host_eval` (function) `src/js_native.c:26` `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)`
- `jn_css_ok` (function) `src/js_native.c:36` `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` -- __cssOk(decl): 1 when the cascade keeps `decl` ("prop: value") whole.
- `IMPL` (function) `src/js_native.c:144` `* implementations move to IMPL (reached by the receiver's prototype chain), never seen by the page. * A page...`
- `jn_seal` (function) `src/js_native.c:276` `int jn_seal(js_context *ctx)`

## src/js_native_internal.h
Imported by: `src/js_canvas.c`, `src/js_crypto.c`, `src/js_cssom.c`, `src/js_custom_elements.c`, `src/js_doc_all.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_event_model.c`, `src/js_event_target.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_idl.c`, `src/js_inner_text.c`, `src/js_link.c`, `src/js_location.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_native.c`, `src/js_reflect.c`, `src/js_trusted.c`, `src/js_url.c`, `src/js_wasm.c`, `src/js_webauthn.c`, `src/js_webgl.c`
- `js_host_slot` (function) `src/js_native_internal.h:21` `JSValue *js_host_slot(struct js_context *ctx);`

## src/js_policy.c
Depends on: `include/js_policy.h`
- `eq_ci` (function) `src/js_policy.c:12` `static int eq_ci(const char *a, const char *b)` -- js_policy — implementation: pure per-host JavaScript policy decision.
- `jsp_enabled` (function) `src/js_policy.c:22` `bool jsp_enabled(jsp_mode mode, int host_allowlisted)`
- `jsp_trusted` (function) `src/js_policy.c:31` `bool jsp_trusted(bool js_enabled, int host_allowlisted)`
- `jsp_present_trusted` (function) `src/js_policy.c:35` `bool jsp_present_trusted(int host_allowlisted)`
- `jsp_mode_from_str` (function) `src/js_policy.c:39` `jsp_mode jsp_mode_from_str(const char *s)`
- `jsp_mode_str` (function) `src/js_policy.c:51` `const char *jsp_mode_str(jsp_mode mode)`

## src/js_reflect.c
Depends on: `include/js_reflect.h`, `src/js_native_internal.h`
- `run` (function) `src/js_reflect.c:393` `static int run(js_context *jc, const char *src, size_t len, const char *name)`
- `jrf_install` (function) `src/js_reflect.c:403` `int jrf_install(js_context *ctx)`
- `jrf_install_navigator` (function) `src/js_reflect.c:407` `int jrf_install_navigator(js_context *ctx)`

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
- `undefined` (function) `src/js_sandbox.c:527` `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...`
- `js_stack_limit_for` (function) `src/js_sandbox.c:554` `size_t js_stack_limit_for(size_t soft_stack)`
- `process_soft_stack` (function) `src/js_sandbox.c:565` `static size_t process_soft_stack(void)`
- `js_prime_stack_limit` (function) `src/js_sandbox.c:575` `void js_prime_stack_limit(void)`
- `js_limits_default` (function) `src/js_sandbox.c:577` `js_limits js_limits_default(void)`
- `limits_resolve` (function) `src/js_sandbox.c:586` `static js_limits limits_resolve(const js_limits *lim)`
- `js_validate_source` (function) `src/js_sandbox.c:595` `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)`
- `js_host_hide` (function) `src/js_sandbox.c:608` `static JSValue js_host_hide(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` -- __hostHide(obj[, prefix]): the host marks one of its own objects (a node wrapper, the window) so its internal keys...
- `install_host_hide` (function) `src/js_sandbox.c:619` `static int install_host_hide(JSContext *c)`
- `js_context_new` (function) `src/js_sandbox.c:629` `js_status js_context_new(const js_limits *lim, js_context **out)`
- `js_set_memory_limit` (function) `src/js_sandbox.c:677` `js_status js_set_memory_limit(js_context *ctx, size_t bytes)`
- `js_context_free` (function) `src/js_sandbox.c:684` `void js_context_free(js_context *ctx)`
- `deadline_in` (function) `src/js_sandbox.c:697` `static struct timespec deadline_in(uint64_t ms)`
- `arm_deadline` (function) `src/js_sandbox.c:709` `static void arm_deadline(js_context *ctx, uint64_t budget_ms)`
- `js_task_begin` (function) `src/js_sandbox.c:715` `void js_task_begin(js_context *ctx)`
- `disarm_deadline` (function) `src/js_sandbox.c:724` `static void disarm_deadline(js_context *ctx)` -- ctx->deadline = deadline_in(budget_ms); ctx->interrupted = 0; ctx->has_deadline = 1; } void js_task_begin(js_context...
- `js_set_time_budget` (function) `src/js_sandbox.c:733` `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)`
- `js_eval` (function) `src/js_sandbox.c:738` `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)`
- `js_eval_named` (function) `src/js_sandbox.c:742` `js_status js_eval_named(js_context *ctx, const char *src, size_t len,
                        con...`
- `js_eval_named_at` (function) `src/js_sandbox.c:747` `js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,
                        ...`
- `js_pump_jobs` (function) `src/js_sandbox.c:832` `int js_pump_jobs(js_context *ctx, int max_jobs)`
- `js_eval_once` (function) `src/js_sandbox.c:851` `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)`
- `js_result_free` (function) `src/js_sandbox.c:864` `void js_result_free(js_result *res)`
- `js_set_current_script` (function) `src/js_sandbox.c:892` `void js_set_current_script(js_context *ctx, const char *src, const char *type)`
- `js_context_raw` (function) `src/js_sandbox.c:928` `void *js_context_raw(js_context *ctx)`
- `mod_set_meta` (function) `src/js_sandbox.c:960` `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)` -- size_t cap = nlen + JS_MODULE_URL_MAX; char *out = (char *)calloc(cap, 1); if (out == NULL) {...
- `mod_loader` (function) `src/js_sandbox.c:969` `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)` -- free(out); return r; } /* Sets import.meta.url of a compiled module to its absolute URL. static void...
- `mod_normalize` (function) `src/js_sandbox.c:1005` `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);`
- `js_set_module_host` (function) `src/js_sandbox.c:1008` `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,
                        js...`
- `mod_fail` (function) `src/js_sandbox.c:1023` `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,
      ...` -- Fills res from the pending exception (or the given rejection value, which is * thrown first so the one capture path...
- `js_eval_module` (function) `src/js_sandbox.c:1038` `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,
        ...`
- `realm_of` (function) `src/js_sandbox.c:1105` `static JSContext *realm_of(js_context *c, JSValueConst g)` -- The owning js_context rides in each native's closure data, split into 32-bit * halves (no assumption about JS number...
- `throw_named` (function) `src/js_sandbox.c:1118` `static JSValue throw_named(JSContext *ctx, const char *name, const char *msg)`
- `m_realm_new` (function) `src/js_sandbox.c:1128` `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,
                     ...`
- `m_realm_eval` (function) `src/js_sandbox.c:1144` `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,
                    ...` -- __realmEval(global, code, name): a classic script in that realm.
- `m_realm_clone` (function) `src/js_sandbox.c:1180` `static JSValue m_realm_clone(JSContext *ctx, JSValueConst this_val, int argc,
                   ...` -- __realmClone(value, global): structured copy into global's realm through the * serializer WITHOUT bytecode -- a...
- `js_install_realms` (function) `src/js_sandbox.c:1202` `js_status js_install_realms(js_context *ctx)`

## src/js_trusted.c
Depends on: `include/js_trusted.h`, `include/web_storage.h`, `src/js_native_internal.h`
- `jt_enable_open` (function) `src/js_trusted.c:47` `jd_status jt_enable_open(js_context *ctx)`
- `jt_enable_observers` (function) `src/js_trusted.c:143` `jd_status jt_enable_observers(js_context *ctx)`
- `jt_viewport_hint` (function) `src/js_trusted.c:156` `jd_status jt_viewport_hint(js_context *ctx, int width, int height)`
- `jt_geometry_changed` (function) `src/js_trusted.c:170` `jd_status jt_geometry_changed(js_context *ctx)`
- `jt_enable_windows` (function) `src/js_trusted.c:238` `jd_status jt_enable_windows(js_context *ctx, int has_opener)`
- `jt_take_opens` (function) `src/js_trusted.c:262` `char *jt_take_opens(js_context *ctx)`
- `jt_enable_ws` (function) `src/js_trusted.c:339` `jd_status jt_enable_ws(js_context *ctx)`
- `jt_ws_ops_free` (function) `src/js_trusted.c:350` `void jt_ws_ops_free(jt_ws_op *ops, size_t n)`
- `hex_nibble` (function) `src/js_trusted.c:355` `static int hex_nibble(char c)`
- `ws_payload` (function) `src/js_trusted.c:362` `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)` -- } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for (size_t i = 0; i < n; ++i) {...
- `jt_take_ws` (function) `src/js_trusted.c:386` `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)`
- `jt_ws_event` (function) `src/js_trusted.c:437` `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)`
- `jt_enable_frames` (function) `src/js_trusted.c:625` `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
- `jt_seed_pair` (function) `src/js_trusted.c:673` `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
- `jt_enable_storage` (function) `src/js_trusted.c:683` `jd_status jt_enable_storage(js_context *ctx, const char *blob, size_t len)`
- `jt_take_storage` (function) `src/js_trusted.c:703` `int jt_take_storage(js_context *ctx, char **out, size_t *len)`
- `explicitly` (function) `src/js_trusted.c:751` `* explicitly (no window, no document). Delivery is always a timer task. */
static const char JT_W...`
- `jt_enable_worker` (function) `src/js_trusted.c:833` `jd_status jt_enable_worker(js_context *ctx)`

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
- `jw_install` (function) `src/js_wasm.c:676` `jd_status jw_install(js_context *ctx)`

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
- `n_size` (function) `src/js_webgl.c:130` `static JSValue n_size(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `jgl_install` (function) `src/js_webgl.c:479` `jd_status jgl_install(js_context *ctx, jgl_exec_fn exec, void *user)`

## src/json_lite.c
Depends on: `include/json_lite.h`
- `grow` (function) `src/json_lite.c:34` `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)`
- `arena_put` (function) `src/json_lite.c:47` `static int arena_put(jsl_doc *d, const char *b, size_t len)`
- `new_node` (function) `src/json_lite.c:55` `static int new_node(jsl_doc *d, jsl_type t, int parent)`
- `skip_ws` (function) `src/json_lite.c:72` `static void skip_ws(parser *p)`
- `put_utf8` (function) `src/json_lite.c:90` `static int put_utf8(jsl_doc *d, uint32_t cp)`
- `hex4` (function) `src/json_lite.c:105` `static int hex4(parser *p, uint32_t *out)`
- `parse_string` (function) `src/json_lite.c:122` `static int parse_string(parser *p, size_t *off, size_t *len)` -- for (int k = 0; k < 4; ++k) { char c = p->s[p->i + (size_t)k]; v <<= 4; if (c >= '0' && c <= '9') v |= (uint32_t)(c...
- `parse_number` (function) `src/json_lite.c:178` `static int parse_number(parser *p, double *out)`
- `lit` (function) `src/json_lite.c:210` `static int lit(parser *p, const char *w)`
- `parse_value` (function) `src/json_lite.c:218` `static int parse_value(parser *p)` -- memcpy(buf, p->s + st, len); buf[len] = '\0'; out = strtod(buf, NULL); return 0; } static int lit(parser *p, const...
- `jsl_parse` (function) `src/json_lite.c:301` `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags)`
- `at` (function) `src/json_lite.c:312` `static const jsl_node *at(const jsl_doc *d, int node)`
- `jsl_root` (function) `src/json_lite.c:317` `int jsl_root(const jsl_doc *d)`
- `jsl_type_of` (function) `src/json_lite.c:319` `jsl_type jsl_type_of(const jsl_doc *d, int node)`
- `jsl_str` (function) `src/json_lite.c:324` `const char *jsl_str(const jsl_doc *d, int node, size_t *len)`
- `jsl_num` (function) `src/json_lite.c:331` `double jsl_num(const jsl_doc *d, int node)`
- `jsl_len` (function) `src/json_lite.c:336` `size_t jsl_len(const jsl_doc *d, int node)`
- `jsl_at` (function) `src/json_lite.c:341` `int jsl_at(const jsl_doc *d, int node, size_t i)`
- `jsl_key_at` (function) `src/json_lite.c:349` `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len)`
- `jsl_get` (function) `src/json_lite.c:357` `int jsl_get(const jsl_doc *d, int node, const char *key)`
- `jsl_get_str` (function) `src/json_lite.c:369` `const char *jsl_get_str(const jsl_doc *d, int node, const char *key)`
- `wput` (function) `src/json_lite.c:379` `static void wput(wbuf *w, const char *s, size_t len)`
- `wstr` (function) `src/json_lite.c:388` `static void wstr(wbuf *w, const char *s, size_t len)`
- `wnum` (function) `src/json_lite.c:410` `static void wnum(wbuf *w, double v)`
- `jsl_write` (function) `src/json_lite.c:418` `char *jsl_write(const jsl_doc *d, int node, size_t *len)`
- `jsl_free` (function) `src/json_lite.c:459` `void jsl_free(jsl_doc *d)`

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
- `lks_new` (function) `src/link_sheets.c:53` `lks_set *lks_new(void)`
- `lks_free` (function) `src/link_sheets.c:59` `void lks_free(lks_set *s)`
- `same_text` (function) `src/link_sheets.c:65` `static int same_text(const char *a, const char *b)`
- `lks_applies` (function) `src/link_sheets.c:69` `int lks_applies(const lks_entry *e)`
- `find_entry` (function) `src/link_sheets.c:73` `static size_t find_entry(const lks_set *s, const lks_item *it, const unsigned char *used, size_t ...`
- `composition_differs` (function) `src/link_sheets.c:83` `static int composition_differs(const lks_entry *a, size_t na, const lks_entry *b, size_t nb)` -- int lks_applies(const lks_entry *e) { return e != NULL && e->kind == LKS_SHEET && e->state == LKS_READY &&...
- `lks_sync` (function) `src/link_sheets.c:95` `int lks_sync(lks_set *s, const lks_item *items, size_t n)`
- `lks_count` (function) `src/link_sheets.c:143` `size_t lks_count(const lks_set *s)`
- `lks_at` (function) `src/link_sheets.c:145` `const lks_entry *lks_at(const lks_set *s, size_t i)`
- `lks_take_new` (function) `src/link_sheets.c:149` `const lks_entry *lks_take_new(lks_set *s)`
- `lks_deliver` (function) `src/link_sheets.c:158` `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len)`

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


Next: [API_p15.md](API_p15.md)
