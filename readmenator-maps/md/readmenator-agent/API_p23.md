# API (page 23 of 32)
Previous: [API_p22.md](API_p22.md)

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
- `jd_fire_motion` (function) `src/js_events.c:132` `void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what...`
- `jd_wants_motion` (function) `src/js_events.c:140` `int jd_wants_motion(js_context *ctx)`
- `jd_fire_host_key` (function) `src/js_events.c:158` `static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key...` -- One key of the window (spec/js_dom.md 7d). "hostkey": sent to document.activeElement, where `value` is the character...
- `jd_fire_event` (function) `src/js_events.c:170` `int jd_fire_event(js_context *ctx, dom_node_id node_id,
                  const char *event_type,...`
- `jd_focus_node` (function) `src/js_events.c:207` `dom_node_id jd_focus_node(js_context *ctx)`
- `jd_fire_mouse_event` (function) `src/js_events.c:219` `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,
                        const char ...`

## src/js_ext.c
Depends on: `include/js_ext.h`
- `jx_port_new` (function) `src/js_ext.c:22` `jx_port *jx_port_new(js_context *ctx)`
- `jx_port_free` (function) `src/js_ext.c:40` `void jx_port_free(jx_port *p)`
- `jx_port_seq` (function) `src/js_ext.c:48` `int32_t jx_port_seq(const jx_port *p)`
- `jx_port_set_seq` (function) `src/js_ext.c:57` `void jx_port_set_seq(jx_port *p, int32_t seq)`
- `arr_len` (function) `src/js_ext.c:61` `static uint32_t arr_len(JSContext *js, JSValueConst a)`
- `jx_channel` (function) `src/js_ext.c:70` `static JSValue jx_channel(JSContext *js, JSValueConst this_val, int argc, JSValueConst *argv,
   ...` -- void jx_port_set_seq(jx_port *p, int32_t seq) { if (p != NULL && seq >= 0 && seq < 0x7ffffff0)...
- `jx_port_offer` (function) `src/js_ext.c:108` `int jx_port_offer(jx_port *p, uint16_t ext, char *name)`
- `queued_bytes` (function) `src/js_ext.c:135` `static size_t queued_bytes(jx_port *p)`
- `jx_port_push` (function) `src/js_ext.c:143` `int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len)`
- `jx_port_take` (function) `src/js_ext.c:156` `size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap)`
- `jx_msgs_free` (function) `src/js_ext.c:199` `void jx_msgs_free(jx_msg *m, size_t n)`
- `jx_port_deliver` (function) `src/js_ext.c:204` `int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len)`

## src/js_fetch.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `include/sri.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `m_sri_ok` (function) `src/js_fetch.c:25` `static JSValue m_sri_ok(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
- `jd_install_intact` (function) `src/js_fetch.c:38` `int jd_install_intact(JSContext *ctx)`
- `jd_pack_ptr` (function) `src/js_fetch.c:57` `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)` -- Carry the host fetch fn + its ctx as a function's closure data, each split into 32-bit halves (no assumption about...
- `jd_unpack_ptr` (function) `src/js_fetch.c:62` `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)`
- `jd_reply_object` (function) `src/js_fetch.c:72` `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,
           ...` -- The object the shim sees for one reply (shared by the synchronous host call and the deferred * delivery).
- `jd_body_arg` (function) `src/js_fetch.c:99` `static const char *jd_body_arg(JSContext *ctx, JSValueConst v, size_t *len, const char **owned)` -- A request body: a Uint8Array crosses as its bytes (borrowed: valid while argv lives and no script * runs), anything...
- `m_host_fetch` (function) `src/js_fetch.c:111` `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,
                            in...` -- __hostFetch(method, url, body) -> { status, body, contentType }.
- `m_host_fetch_async` (function) `src/js_fetch.c:142` `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,
                        ...` -- __hostFetchAsync(method, url, body, headers) -> bool: queues the request with the host and * returns at once; the...
- `send` (function) `src/js_fetch.c:165` `* callbacks fire right after send();`
- `task` (function) `src/js_fetch.c:422` `* current task (the page never waits on it);`
- `jd_install_xhr` (function) `src/js_fetch.c:446` `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)`
- `jd_net_deliver` (function) `src/js_fetch.c:450` `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...`
- `jd_install_xhr_ex` (function) `src/js_fetch.c:473` `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,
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
- `jg_scroller` (function) `src/js_geom.c:71` `void jg_scroller(jg_table *t, size_t i, double top, double max)`
- `through` (function) `src/js_geom.c:82` `static jg_span through(const double m[6], double x, double y, double w, double h)` -- return add(t, node, x, y, w, h, JG_BOX | (oof ?
- `coord` (function) `src/js_geom.c:95` `static int32_t coord(double v)`
- `sub_coord` (function) `src/js_geom.c:97` `static int32_t sub_coord(double v)`
- `jg_move` (function) `src/js_geom.c:103` `void jg_move(jg_table *t, size_t i, const double m[6], const double around[6])`
- `jg_local` (function) `src/js_geom.c:134` `int jg_local(const jg_rect *r, double px, double py, double *lx, double *ly)`
- `unite` (function) `src/js_geom.c:148` `static int unite(int32_t *x, int32_t *y, int32_t *w, int32_t *h,
                 int32_t bx, int...` -- Grows the rect at *x..*h to contain bx..bh; returns 1 if it changed.
- `unite_extent` (function) `src/js_geom.c:162` `static int unite_extent(jg_rect *a, const jg_rect *b)`
- `take_own` (function) `src/js_geom.c:167` `static void take_own(jg_rect *a, const jg_rect *b)` -- int64_t ay1 = (int64_t)*y + *h, by1 = (int64_t)by + bh; int64_t nw = (ax1 > bx1 ? ax1 : bx1) - x0, nh = (ay1 > by1 ?...
- `unite_own` (function) `src/js_geom.c:175` `static int unite_own(jg_rect *a, int32_t bx, int32_t by, int32_t bw, int32_t bh)` -- static int unite_extent(jg_rect *a, const jg_rect *b) { return unite(&a->ex, &a->ey, &a->ew, &a->eh, b->ex, b->ey...
- `unite_flow` (function) `src/js_geom.c:185` `static int unite_flow(jg_rect *a, const jg_rect *b)` -- a->flags = (a->flags & ~JG_MOVED) | (b->flags & JG_MOVED); } /* A box laid around (bx..bh): a parallelogram no more...
- `merge_same_node` (function) `src/js_geom.c:195` `static void merge_same_node(jg_rect *a, const jg_rect *b)` -- return 1; } /* A boxless ancestor grows by the room b takes in the flow; the first one is taken over whole. static...
- `cmp_node` (function) `src/js_geom.c:209` `static int cmp_node(const void *pa, const void *pb)`
- `jg_finish` (function) `src/js_geom.c:214` `int jg_finish(jg_table *t)`
- `jg_find` (function) `src/js_geom.c:227` `const jg_rect *jg_find(const jg_table *t, dom_node_id node)`
- `slot_of` (function) `src/js_geom.c:233` `static uint32_t slot_of(dom_node_id n)`
- `index_of` (function) `src/js_geom.c:240` `static size_t index_of(jg_table *t, uint32_t *slots, dom_node_id node, const jg_rect *seed,
     ...` -- Index of node in t->r via the local hash, inserting an entry with only seed's extent * when absent.
- `hold_extent` (function) `src/js_geom.c:256` `static void hold_extent(jg_rect *r)` -- uint32_t s = slot_of(node); for (;;) { uint32_t v = slots[s]; if (v == JG_SLOT_EMPTY) break; if (t->r[v].node ==...
- `jg_aggregate` (function) `src/js_geom.c:261` `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)`
- `jg_wire_len` (function) `src/js_geom.c:309` `size_t jg_wire_len(const jg_table *t)`
- `jg_encode` (function) `src/js_geom.c:316` `int jg_encode(const jg_table *t, int32_t *out, size_t cap)`
- `in_range` (function) `src/js_geom.c:337` `static int in_range(int32_t v, int32_t lo)`
- `jg_decode` (function) `src/js_geom.c:341` `int jg_decode(const int32_t *in, size_t n, jg_table *out)`
- `fnv` (function) `src/js_geom.c:385` `static uint64_t fnv(uint64_t h, int32_t v)`
- `jg_hash` (function) `src/js_geom.c:394` `uint64_t jg_hash(const jg_table *t)`

## src/js_idl.c
Depends on: `include/js_idl.h`, `src/js_native_internal.h`
- `jid_install` (function) `src/js_idl.c:212` `int jid_install(js_context *jc)`
- `jid_finish` (function) `src/js_idl.c:222` `int jid_finish(js_context *jc)`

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
- `jl_install` (function) `src/js_link.c:52` `jd_status jl_install(js_context *ctx, jl_reply_fn fn, void *fn_ctx)`
- `call_host` (function) `src/js_link.c:71` `static int call_host(JSContext *c, uint32_t which, int argc, JSValue *argv)` -- JSValue hd = JS_NewArrayBufferCopy(c, (const uint8_t *)&hk, sizeof hk); JSValue f = JS_NewCFunctionData(c, n_reply...
- `jl_start` (function) `src/js_link.c:89` `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest)`
- `jl_fire` (function) `src/js_link.c:96` `int jl_fire(js_context *ctx, dom_node_id h, int ok)`

## src/js_location.c
Depends on: `include/js_dom.h`, `include/scroll_req.h`, `include/url.h`, `src/js_location_internal.h`, `src/js_native_internal.h`
- `jd_lp_set` (function) `src/js_location.c:27` `static void jd_lp_set(JSContext *ctx, JSValue obj, const char *name,
                      const ...` -- Defines a string property on the __locParts data object from a (ptr,len) span. * The span is copied into an engine...
- `jl_m_hist_target` (function) `src/js_location.c:38` `JSValue jl_m_hist_target(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.histTarget(base, ref): the same-origin target of history.pushState/replaceState (url_history_target) as a...
- `jd_set_location` (function) `src/js_location.c:181` `jd_status jd_set_location(js_context *ctx, const char *href, const url_parts *parts)`
- `jd_take_nav_request` (function) `src/js_location.c:215` `int jd_take_nav_request(js_context *ctx, char *buf, size_t bufsz, int *replace)`
- `numbers` (function) `src/js_location.c:254` `* numbers (never as source);`
- `jd_take_scroll` (function) `src/js_location.c:258` `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])`
- `jd_take_inner_scroll` (function) `src/js_location.c:287` `size_t jd_take_inner_scroll(js_context *ctx, int32_t *out, size_t cap)`
- `jd_take_history` (function) `src/js_location.c:318` `char *jd_take_history(js_context *ctx, int *go)`
- `jd_frag_push` (function) `src/js_location.c:349` `int jd_frag_push(js_context *ctx, const char *url, int replace)`
- `jd_pop_state` (function) `src/js_location.c:373` `int jd_pop_state(js_context *ctx, int index)`

## src/js_location_internal.h
Imported by: `src/js_dom.c`, `src/js_location.c`
- `header` (function) `src/js_location_internal.h:6` `* stay out of every public header (include/ never sees quickjs.h). */ #include "quickjs.h" JSValue...`

## src/js_media.c
Depends on: `include/js_media.h`, `include/js_sandbox.h`, `include/media_probe.h`, `src/js_native_internal.h`
- `n_probe` (function) `src/js_media.c:19` `static JSValue n_probe(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- window's media pipeline's business (the worker never decodes).
- `n_frames` (function) `src/js_media.c:41` `static JSValue n_frames(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
    ...` -- The hook rides as the native function's own data (never reachable from page script): a custom * class would need a...
- `jm_touch` (function) `src/js_media.c:166` `void jm_touch(js_context *ctx, dom_node_id node)`
- `jm_install` (function) `src/js_media.c:179` `jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx)`

## src/js_mse.c
Depends on: `include/fmp4.h`, `include/js_mse.h`, `include/js_sandbox.h`, `include/mp4_remux.h`, `src/js_native_internal.h`
- `jme_state_new` (function) `src/js_mse.c:32` `jme_state *jme_state_new(jme_request_fn fn, void *ctx)`
- `parser_reset` (function) `src/js_mse.c:38` `static void parser_reset(parser *p)`
- `jme_state_free` (function) `src/js_mse.c:40` `void jme_state_free(jme_state *s)`
- `state_of` (function) `src/js_mse.c:48` `static jme_state *state_of(JSContext *ctx, JSValueConst *data)` -- if (s != NULL) { s->fn = fn; s->ctx = ctx; } return s; } static void parser_reset(parser *p) { free(p->b); memset(p...
- `to_us` (function) `src/js_mse.c:56` `static int64_t to_us(JSContext *ctx, JSValueConst v)`
- `rep_value` (function) `src/js_mse.c:64` `static JSValue rep_value(JSContext *ctx, const mw_rep *r)` -- uint8_t *b = JS_GetArrayBuffer(ctx, &n, data[0]); jme_state *s = NULL; if (b != NULL && n == sizeof s) memcpy(&s, b...
- `n_req` (function) `src/js_mse.c:78` `static JSValue n_req(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
       ...` -- static JSValue rep_value(JSContext *ctx, const mw_rep *r) { JSValue a = JS_NewArray(ctx), g = JS_NewArray(ctx); for...
- `grow` (function) `src/js_mse.c:99` `static int grow(parser *p, const uint8_t *d, size_t n)`
- `forward` (function) `src/js_mse.c:116` `static int forward(jme_state *s, uint32_t pl, uint32_t sb, f4_kind kind, const f4_seg *g,
       ...` -- size_t nc = (p->n + n) * 2; uint8_t *b = (uint8_t *)realloc(p->b, nc); if (b == NULL) return -1; p->b = b; p->cap =...
- `n_append` (function) `src/js_mse.c:133` `static JSValue n_append(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
    ...` -- N.append(player, sb, u8, timestampOffset, windowStart, windowEnd) -> [status, inits, duration, width, height, video...
- `n_reset` (function) `src/js_mse.c:180` `static JSValue n_reset(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
     ...` -- JSValue a = JS_NewArray(ctx), rv = rep_value(ctx, &rep); JS_SetPropertyUint32(ctx, a, 0, JS_NewInt32(ctx, st))...
- `n_remux` (function) `src/js_mse.c:192` `static JSValue n_remux(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- N.remux(u8, audio): one track of a progressive MP4 as a fragmented stream (spec/mp4_remux.md), or * null when there...
- `n_file` (function) `src/js_mse.c:204` `static JSValue n_file(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
      ...` -- N.remux(u8, audio): one track of a progressive MP4 as a fragmented stream (spec/mp4_remux.md), or * null when there...
- `def` (function) `src/js_mse.c:371` `static void def(JSContext *ctx, JSValueConst o, const char *name, JSCFunctionData *fn, int argc, ...`
- `jme_install` (function) `src/js_mse.c:375` `jd_status jme_install(js_context *jc, jme_state *s)`

## src/js_named.c
Depends on: `include/dom.h`, `include/js_dom.h`, `include/js_named.h`, `src/js_native_internal.h`
- `answer` (function) `src/js_named.c:15` `static int answer(JSContext *ctx, JSPropertyDescriptor *desc, JSValue v)` -- js_named -- see include/js_named.h and spec/js_named.md.  #include "js_named.h" #include <string.h> #include "dom.h"...
- `host_fn` (function) `src/js_named.c:27` `static JSValue host_fn(JSContext *ctx, const char *name)` -- A host function of the window by its own name, or undefined.
- `ask` (function) `src/js_named.c:43` `static JSValue ask(JSContext *ctx, int what, JSValueConst obj, JSAtom prop)` -- JSAtom a = JS_NewAtom(ctx, name); JSPropertyDescriptor d; if (a != JS_ATOM_NULL && JS_GetOwnProperty(ctx, &d, g, a)...
- `member_own` (function) `src/js_named.c:55` `static int member_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop)` -- /* __namedOf(what, object, name): what the live tree calls by that name; undefined before the page is ready. static...
- `m_named_obj` (function) `src/js_named.c:72` `static JSValue m_named_obj(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- JS_FreeValue(ctx, key); if (!is_name) return 0; JSValue up = JS_GetPrototype(ctx, obj); int known = JS_IsObject(up) ?
- `jnm_prepare` (function) `src/js_named.c:78` `int jnm_prepare(js_context *jc)`
- `named_own` (function) `src/js_named.c:92` `static int named_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop)`
- `jnm_install` (function) `src/js_named.c:115` `int jnm_install(js_context *jc)`

## src/js_native.c
Depends on: `include/css.h`, `include/js_idl.h`, `include/js_native.h`, `src/js_idl_len.inc`, `src/js_idl_parent.inc`, `src/js_native_internal.h`
- `jn_class_id` (function) `src/js_native.c:16` `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)`
- `jn_host_eval` (function) `src/js_native.c:26` `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)`
- `jn_css_ok` (function) `src/js_native.c:36` `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` -- __cssOk(decl): 1 when the cascade keeps `decl` ("prop: value") whole.
- `IMPL` (function) `src/js_native.c:144` `* implementations move to IMPL (reached by the receiver's prototype chain), never seen by the page. * A page...`
- `jn_seal` (function) `src/js_native.c:289` `int jn_seal(js_context *ctx)`

## src/js_native_internal.h
Imported by: `src/js_addons.c`, `src/js_adopt.c`, `src/js_blob.c`, `src/js_canvas.c`, `src/js_clipboard.c`, `src/js_collection.c`, `src/js_console.c`, `src/js_cookie.c`, `src/js_crypto.c`, `src/js_cssom.c`, `src/js_cssrule.c`, `src/js_custom_elements.c`, `src/js_debug.c`, `src/js_doc_all.c`, `src/js_doc_write.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dynscript.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_event_model.c`, `src/js_event_target.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_idl.c`, `src/js_inner_text.c`, `src/js_link.c`, `src/js_location.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_named.c`, `src/js_native.c`, `src/js_navigation.c`, `src/js_range.c`, `src/js_reflect.c`, `src/js_repl.c`, `src/js_text.c`, `src/js_trusted.c`, `src/js_url.c`, `src/js_wasm.c`, `src/js_web.c`, `src/js_webaudio.c`, `src/js_webauthn.c`, `src/js_webgl.c`
- `js_host_slot` (function) `src/js_native_internal.h:21` `JSValue *js_host_slot(struct js_context *ctx);`

## src/js_navigation.c
Depends on: `include/js_navigation.h`, `src/js_native_internal.h`
- `jnv_install` (function) `src/js_navigation.c:147` `int jnv_install(js_context *js)`

## src/js_policy.c
Depends on: `include/js_policy.h`
- `eq_ci` (function) `src/js_policy.c:12` `static int eq_ci(const char *a, const char *b)` -- js_policy — implementation: pure per-host JavaScript policy decision.
- `jsp_enabled` (function) `src/js_policy.c:22` `bool jsp_enabled(jsp_mode mode, int host_allowlisted)`
- `jsp_trusted` (function) `src/js_policy.c:31` `bool jsp_trusted(bool js_enabled, int host_allowlisted)`
- `jsp_present_trusted` (function) `src/js_policy.c:35` `bool jsp_present_trusted(int host_allowlisted)`
- `jsp_mode_from_str` (function) `src/js_policy.c:39` `jsp_mode jsp_mode_from_str(const char *s)`
- `jsp_mode_str` (function) `src/js_policy.c:51` `const char *jsp_mode_str(jsp_mode mode)`

## src/js_range.c
Depends on: `include/js_range.h`, `src/js_native_internal.h`
- `jrg_install` (function) `src/js_range.c:169` `int jrg_install(js_context *jc)`

## src/js_reflect.c
Depends on: `include/js_reflect.h`, `src/js_native_internal.h`
- `run` (function) `src/js_reflect.c:438` `static int run(js_context *jc, const char *src, size_t len, const char *name)`
- `jrf_install` (function) `src/js_reflect.c:448` `int jrf_install(js_context *ctx)`
- `jrf_install_navigator` (function) `src/js_reflect.c:453` `int jrf_install_navigator(js_context *ctx)`

## src/js_repl.c
Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `engine` (function) `src/js_repl.c:88` `* engine (el.matches) says which rules apply. A comment is blanked, not removed, so an offset int...`
- `run` (function) `src/js_repl.c:235` `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
- `m_fb_sheet` (function) `src/js_repl.c:245` `static JSValue m_fb_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __fbSheet(h[, text]): the CSS <link> h contributes, of any origin -- the tools read what the user * already sees...
- `jd_install_repl_api` (function) `src/js_repl.c:259` `jd_status jd_install_repl_api(js_context *ctx)`
- `jd_set_repl_css` (function) `src/js_repl.c:271` `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)`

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
- `jt_enable_frames` (function) `src/js_trusted.c:671` `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
- `jt_seed_pair` (function) `src/js_trusted.c:702` `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
- `jt_enable_storage` (function) `src/js_trusted.c:712` `jd_status jt_enable_storage(js_context *ctx)`
- `jt_seed_storage` (function) `src/js_trusted.c:723` `jd_status jt_seed_storage(js_context *ctx, wst_area area, const char *blob, size_t len)`
- `jt_take_storage` (function) `src/js_trusted.c:738` `int jt_take_storage(js_context *ctx, wst_area area, char **out, size_t *len)`
- `jt_enable_worker` (function) `src/js_trusted.c:785` `jd_status jt_enable_worker(js_context *ctx)`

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


Next: [API_p24.md](API_p24.md)
