# Subsystem: src (page 8 of 15)
Previous: [KB_src_p7.md](KB_src_p7.md)

## src/js_env.c
- Doc: m_perf_now: performance.now: coarsened elapsed since the origin bound at install time, so * it...
- Layer: infrastructure
- Language: c
- Symbols:
  - `wall_clock_ms` (function, line 38) `static uint64_t wall_clock_ms(void)`
  - `monotonic_ms` (function, line 44) `static double monotonic_ms(void)`
  - `m_date_now` (function, line 52) `static JSValue m_date_now(JSContext *ctx, JSValueConst this_val,
                          int ar...`
  - `m_perf_now` (function, line 60) `static JSValue m_perf_now(JSContext *ctx, JSValueConst this_val,
                          int ar...`
  - `m_date_now_exact` (function, line 74) `static JSValue m_date_now_exact(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_perf_now_exact` (function, line 80) `static JSValue m_perf_now_exact(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_empty_array` (function, line 100) `static JSValue m_empty_array(JSContext *ctx, JSValueConst this_val,
                             ...`
  - `m_get_random_values` (function, line 118) `static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,
                       ...`
  - `m_random_uuid` (function, line 148) `static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,
                             ...`
  - `reject_named` (function, line 167) `static JSValue reject_named(JSContext *ctx, const char *name, const char *msg)`
  - `m_subtle_digest` (function, line 184) `static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,
                           ...`
  - `def_val` (function, line 237) `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)`
  - `def_str` (function, line 243) `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)`
  - `def_int` (function, line 247) `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)`
  - `def_fn` (function, line 251) `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,
                  JSCFuncti...`
  - `build_languages` (function, line 258) `static JSValue build_languages(JSContext *ctx, const char *langs)`
  - `m_captured` (function, line 293) `static JSValue m_captured(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
  ...`
  - `promote_to_getters` (function, line 301) `static int promote_to_getters(JSContext *ctx, JSValueConst vals, JSValueConst proto)`
  - `build_navigator` (function, line 326) `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,
        ...`
  - `build_screen` (function, line 419) `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)`
  - `build_crypto` (function, line 463) `static int build_crypto(JSContext *ctx, JSValueConst global)`
  - `build_perf_timing` (function, line 477) `static int build_perf_timing(JSContext *ctx, JSValueConst perf)`
  - `build_perf_navigation` (function, line 491) `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)`
  - `build_performance` (function, line 503) `static int build_performance(JSContext *ctx, JSValueConst global, int exact)`
  - `override_date_now` (function, line 535) `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)`
  - `make_readback` (function, line 579) `static JSValue make_readback(JSContext *ctx, uint64_t key)`
  - `build_readback_obj` (function, line 587) `static int build_readback_obj(JSContext *ctx, JSValueConst global,
                              ...`
  - `je_install` (function, line 600) `je_status je_install(js_context *ctx, int screen_w, int screen_h)`
  - `je_install_identity` (function, line 604) `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,
                      ...`
  - `je_install_identity_trusted` (function, line 609) `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,
              ...`
  - `je_install_canvas` (function, line 630) `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)`
  - `primitives` (function, line 6) `* the pure anti_fp primitives (one audited source of normalized constants);`
  - `_POSIX_C_SOURCE` (macro, line 17) `#define _POSIX_C_SOURCE`
  - `PERF_ORIGIN_EPOCH` (macro, line 461) `#define PERF_ORIGIN_EPOCH`
- Depends on: `include/anti_fp.h`, `include/js_crypto.h`, `include/js_env.h`, `include/js_sandbox.h`, `include/sha2.h`, `src/js_native_internal.h`

## src/js_event_model.c
- Layer: business_logic
- Language: c
- Symbols:
  - `jev_install` (function, line 158) `int jev_install(js_context *jc)`
- Depends on: `include/js_event_model.h`, `src/js_native_internal.h`

## src/js_event_target.c
- Doc: EventTarget: "    a.push({f:f,c:c,once:!!(o&&typeof o==='object'&&o.once),gone:false}); }\n" "...
- Layer: infrastructure
- Language: c
- Symbols:
  - `EventTarget` (class, line 39)
  - `AbortController` (class, line 55)
  - `jet_install` (function, line 63) `int jet_install(js_context *jc)`
- Depends on: `include/js_event_target.h`, `src/js_native_internal.h`

## src/js_events.c
- Doc: jd_eval_default_action: Runs one engine event-dispatch expression and maps its result to the C...
- Layer: infrastructure
- Language: c
- Symbols:
  - `jd_click_state` (struct, line 26)
  - `jd_click_state_new` (function, line 30) `jd_click_state *jd_click_state_new(void)`
  - `jd_click_state_free` (function, line 35) `void jd_click_state_free(jd_click_state *s)`
  - `jd_install_events` (function, line 39) `jd_status jd_install_events(js_context *ctx, jd_click_state *state)`
  - `jd_eval_default_action` (function, line 53) `static int jd_eval_default_action(JSContext *jsctx, const char *src, size_t n,
                  ...`
  - `jd_fire_click` (function, line 67) `int jd_fire_click(js_context *ctx, dom_node_id node_id)`
  - `jd_fire_click_at` (function, line 71) `int jd_fire_click_at(js_context *ctx, dom_node_id node_id, int client_x, int client_y)`
  - `jd_fire_submit_from` (function, line 85) `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from)`
  - `jd_fire_submit` (function, line 97) `int jd_fire_submit(js_context *ctx, dom_node_id form_node_id)`
  - `jd_call_host` (function, line 115) `static int32_t jd_call_host(JSContext *jsctx, const char *name, int argc, JSValue *argv, int32_t ...`
  - `jd_fire_host_key` (function, line 138) `static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key...`
  - `jd_fire_event` (function, line 150) `int jd_fire_event(js_context *ctx, dom_node_id node_id,
                  const char *event_type,...`
  - `jd_focus_node` (function, line 187) `dom_node_id jd_focus_node(js_context *ctx)`
  - `jd_fire_mouse_event` (function, line 199) `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,
                        const char ...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`

## src/js_ext.c
- Doc: jx_channel: void jx_port_set_seq(jx_port *p, int32_t seq) { if (p != NULL && seq >= 0 && seq <...
- Layer: utility
- Language: c
- Symbols:
  - `jx_port` (struct, line 14)
  - `jx_port_new` (function, line 22) `jx_port *jx_port_new(js_context *ctx)`
  - `jx_port_free` (function, line 40) `void jx_port_free(jx_port *p)`
  - `jx_port_seq` (function, line 48) `int32_t jx_port_seq(const jx_port *p)`
  - `jx_port_set_seq` (function, line 57) `void jx_port_set_seq(jx_port *p, int32_t seq)`
  - `arr_len` (function, line 61) `static uint32_t arr_len(JSContext *js, JSValueConst a)`
  - `jx_channel` (function, line 70) `static JSValue jx_channel(JSContext *js, JSValueConst this_val, int argc, JSValueConst *argv,
   ...`
  - `jx_port_offer` (function, line 108) `int jx_port_offer(jx_port *p, uint16_t ext, char *name)`
  - `queued_bytes` (function, line 135) `static size_t queued_bytes(jx_port *p)`
  - `jx_port_push` (function, line 143) `int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len)`
  - `jx_port_take` (function, line 156) `size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap)`
  - `jx_msgs_free` (function, line 199) `void jx_msgs_free(jx_msg *m, size_t n)`
  - `jx_port_deliver` (function, line 204) `int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
- Depends on: `include/js_ext.h`

## src/js_fetch.c
- Doc: jd_pack_ptr: Carry the host fetch fn + its ctx as a function's closure data, each split into...
- Layer: utility
- Language: c
- Symbols:
  - `jd_pack_ptr` (function, line 29) `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)`
  - `jd_unpack_ptr` (function, line 34) `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)`
  - `jd_reply_object` (function, line 44) `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,
           ...`
  - `jd_body_arg` (function, line 71) `static const char *jd_body_arg(JSContext *ctx, JSValueConst v, size_t *len, const char **owned)`
  - `m_host_fetch` (function, line 83) `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,
                            in...`
  - `m_host_fetch_async` (function, line 114) `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,
                        ...`
  - `jd_install_xhr` (function, line 373) `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)`
  - `jd_net_deliver` (function, line 377) `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...`
  - `jd_install_xhr_ex` (function, line 400) `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,
                   ...`
  - `send` (function, line 137) `* callbacks fire right after send();`
  - `task` (function, line 349) `* current task (the page never waits on it);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`

## src/js_geom.c
- Doc: unite: Grows the rect at *x..*h to contain bx..bh; returns 1 if it changed.
- Layer: utility
- Language: c
- Symbols:
  - `jg_init` (function, line 17) `void jg_init(jg_table *t)`
  - `jg_free` (function, line 21) `void jg_free(jg_table *t)`
  - `clamp_coord` (function, line 27) `static int32_t clamp_coord(double v, double lo)`
  - `grow` (function, line 33) `static int grow(jg_table *t)`
  - `push` (function, line 47) `static int push(jg_table *t, dom_node_id node, int32_t x, int32_t y, int32_t w, int32_t h,
      ...`
  - `add` (function, line 54) `static int add(jg_table *t, dom_node_id node, double x, double y, double w, double h, int32_t flags)`
  - `jg_add` (function, line 63) `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h)`
  - `jg_add_box` (function, line 67) `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof)`
  - `unite` (function, line 73) `static int unite(int32_t *x, int32_t *y, int32_t *w, int32_t *h,
                 int32_t bx, int...`
  - `unite_extent` (function, line 87) `static int unite_extent(jg_rect *a, const jg_rect *b)`
  - `unite_own` (function, line 92) `static int unite_own(jg_rect *a, const jg_rect *b)`
  - `merge_same_node` (function, line 101) `static void merge_same_node(jg_rect *a, const jg_rect *b)`
  - `cmp_node` (function, line 111) `static int cmp_node(const void *pa, const void *pb)`
  - `jg_finish` (function, line 116) `int jg_finish(jg_table *t)`
  - `jg_find` (function, line 129) `const jg_rect *jg_find(const jg_table *t, dom_node_id node)`
  - `slot_of` (function, line 135) `static uint32_t slot_of(dom_node_id n)`
  - `index_of` (function, line 142) `static size_t index_of(jg_table *t, uint32_t *slots, dom_node_id node, const jg_rect *seed,
     ...`
  - `jg_aggregate` (function, line 157) `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)`
  - `jg_wire_len` (function, line 203) `size_t jg_wire_len(const jg_table *t)`
  - `jg_encode` (function, line 207) `int jg_encode(const jg_table *t, int32_t *out, size_t cap)`
  - `in_range` (function, line 223) `static int in_range(int32_t v, int32_t lo)`
  - `jg_decode` (function, line 227) `int jg_decode(const int32_t *in, size_t n, jg_table *out)`
  - `fnv` (function, line 254) `static uint64_t fnv(uint64_t h, int32_t v)`
  - `jg_hash` (function, line 263) `uint64_t jg_hash(const jg_table *t)`
  - `JG_INDEX_SLOTS` (macro, line 14) `#define JG_INDEX_SLOTS`
  - `JG_SLOT_EMPTY` (macro, line 15) `#define JG_SLOT_EMPTY`
  - `JG_EMPTY` (macro, line 45) `#define JG_EMPTY`
- Depends on: `include/js_geom.h`

## src/js_idl.c
- Layer: utility
- Language: c
- Symbols:
  - `jid_install` (function, line 168) `int jid_install(js_context *jc)`
  - `jid_finish` (function, line 178) `int jid_finish(js_context *jc)`
- Depends on: `include/js_idl.h`, `src/js_native_internal.h`

## src/js_idl_len.inc
- Doc: Generated by tools/idl_lengths.py from Firefox 153 (make idl-lengths).
- Layer: utility
- Language: inc
- Imported by: `src/js_native.c`

## src/js_idl_parent.inc
- Doc: Generated by tools/idl_parents.py from Firefox 153 (make idl-parents).
- Layer: utility
- Language: inc
- Imported by: `src/js_native.c`

## src/js_inner_text.c
- Layer: utility
- Language: c
- Symbols:
  - `jit_install` (function, line 69) `int jit_install(js_context *jc)`
- Depends on: `include/js_inner_text.h`, `src/js_native_internal.h`

## src/js_intl.c
- Layer: utility
- Language: c
- Symbols:
  - `ji_install` (function, line 423) `int ji_install(js_context *ctx)`
- Depends on: `include/js_intl.h`

## src/js_link.c
- Doc: jl_hook: js_link -- see include/js_link.h and spec/link_sheets.md.  #include "js_link.h"...
- Layer: utility
- Language: c
- Symbols:
  - `jl_hook` (struct, line 13)
  - `fn` (type_alias, line 13) `typedef struct jl_hook { jl_reply_fn fn;`
  - `n_reply` (function, line 16) `static JSValue n_reply(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
     ...`
  - `jl_install` (function, line 50) `jd_status jl_install(js_context *ctx, jl_reply_fn fn, void *fn_ctx)`
  - `call_host` (function, line 69) `static int call_host(JSContext *c, uint32_t which, int argc, JSValue *argv)`
  - `jl_start` (function, line 87) `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest)`
  - `jl_fire` (function, line 94) `int jl_fire(js_context *ctx, dom_node_id h, int ok)`
  - `JL_SLOT` (macro, line 48) `#define JL_SLOT`
- Depends on: `include/js_link.h`, `include/js_sandbox.h`, `src/js_native_internal.h`

## src/js_location.c
- Doc: jd_lp_set: Defines a string property on the __locParts data object from a (ptr,len) span. * The...
- Layer: utility
- Language: c
- Symbols:
  - `jd_lp_set` (function, line 25) `static void jd_lp_set(JSContext *ctx, JSValue obj, const char *name,
                      const ...`
  - `jl_m_hist_target` (function, line 36) `JSValue jl_m_hist_target(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jd_set_location` (function, line 165) `jd_status jd_set_location(js_context *ctx, const char *href, const url_parts *parts)`
  - `jd_take_nav_request` (function, line 199) `int jd_take_nav_request(js_context *ctx, char *buf, size_t bufsz, int *replace)`
  - `jd_take_scroll` (function, line 242) `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])`
  - `jd_take_history` (function, line 277) `char *jd_take_history(js_context *ctx, int *go)`
  - `jd_frag_push` (function, line 308) `int jd_frag_push(js_context *ctx, const char *url, int replace)`
  - `jd_pop_state` (function, line 332) `int jd_pop_state(js_context *ctx, int index)`
  - `numbers` (function, line 238) `* numbers (never as source);`
- Depends on: `include/js_dom.h`, `include/url.h`, `src/js_location_internal.h`, `src/js_native_internal.h`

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
  - `n_probe` (function, line 19) `static JSValue n_probe(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_frames` (function, line 41) `static JSValue n_frames(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
    ...`
  - `jm_install` (function, line 144) `jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx)`
- Depends on: `include/js_media.h`, `include/js_sandbox.h`, `include/media_probe.h`, `src/js_native_internal.h`

## src/js_mse.c
- Doc: state_of: if (s != NULL) { s->fn = fn; s->ctx = ctx; } return s; } static void...
- Layer: utility
- Language: c
- Symbols:
  - `parser` (struct, line 17)
  - `jme_state` (struct, line 25)
  - `window` (struct, line 112)
  - `init` (type_alias, line 16) `typedef struct parser { f4_init init;`
  - `to` (type_alias, line 111) `typedef struct window { int64_t offset, from, to;`
  - `jme_state_new` (function, line 31) `jme_state *jme_state_new(jme_request_fn fn, void *ctx)`
  - `parser_reset` (function, line 37) `static void parser_reset(parser *p)`
  - `jme_state_free` (function, line 39) `void jme_state_free(jme_state *s)`
  - `state_of` (function, line 47) `static jme_state *state_of(JSContext *ctx, JSValueConst *data)`
  - `to_us` (function, line 55) `static int64_t to_us(JSContext *ctx, JSValueConst v)`
  - `rep_value` (function, line 63) `static JSValue rep_value(JSContext *ctx, const mw_rep *r)`
  - `n_req` (function, line 77) `static JSValue n_req(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
       ...`
  - `grow` (function, line 98) `static int grow(parser *p, const uint8_t *d, size_t n)`
  - `forward` (function, line 115) `static int forward(jme_state *s, uint32_t pl, uint32_t sb, f4_kind kind, const f4_seg *g,
       ...`
  - `n_append` (function, line 132) `static JSValue n_append(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
    ...`
  - `n_reset` (function, line 179) `static JSValue n_reset(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
     ...`
  - `def` (function, line 326) `static void def(JSContext *ctx, JSValueConst o, const char *name, JSCFunctionData *fn, int argc, ...`
  - `jme_install` (function, line 330) `jd_status jme_install(js_context *jc, jme_state *s)`
  - `US` (macro, line 15) `#define US`
- Depends on: `include/fmp4.h`, `include/js_mse.h`, `include/js_sandbox.h`, `src/js_native_internal.h`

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
- Imported by: `src/js_adopt.c`, `src/js_canvas.c`, `src/js_crypto.c`, `src/js_cssom.c`, `src/js_custom_elements.c`, `src/js_doc_all.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_event_model.c`, `src/js_event_target.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_idl.c`, `src/js_inner_text.c`, `src/js_link.c`, `src/js_location.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_native.c`, `src/js_reflect.c`, `src/js_trusted.c`, `src/js_url.c`, `src/js_wasm.c`, `src/js_webauthn.c`, `src/js_webgl.c`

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


Next: [KB_src_p9.md](KB_src_p9.md)
