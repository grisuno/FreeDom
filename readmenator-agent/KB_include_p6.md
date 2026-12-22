# Subsystem: include (page 6 of 11)
Previous: [KB_include_p5.md](KB_include_p5.md)

## include/js_cssrule.h
- Doc: jcu_install: js_cssrule -- the CSSOM rule tree behind every sheet script can read...
- Layer: utility
- Language: h
- Symbols:
  - `jcu_install` (function, line 15) `int jcu_install(js_context *ctx);`
  - `FREEDOM_JS_CSSRULE_H` (macro, line 10) `#define FREEDOM_JS_CSSRULE_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_cssrule.c`, `src/js_dom.c`

## include/js_doc_all.h
- Doc: js_doc_all -- document.all, the one [[IsHTMLDDA]] object of the platform (spec/js_doc_all.md).
- Layer: utility
- Language: h
- Symbols:
  - `prototypes` (function, line 8) `* prototypes (jrf_install). 0 or -1. */ int jda_install(js_context *ctx);`
  - `FREEDOM_JS_DOC_ALL_H` (macro, line 3) `#define FREEDOM_JS_DOC_ALL_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_doc_all.c`, `src/js_dom.c`

## include/js_dom.h
- Doc: jd_iframe_track: Tracks iframes already processed by jd_process_iframes, to avoid re-fetching...
- Layer: utility
- Language: h
- Symbols:
  - `jd_iframe_track` (struct, line 41)
  - `jd_opaque` (struct, line 46)
  - `jd_status` (enum, line 25)
  - `jd_click_state` (type_alias, line 35) `typedef struct jd_click_state jd_click_state;`
  - `processed` (type_alias, line 41) `typedef struct jd_iframe_track { dom_node_id processed[JD_IFRAME_TRACK_MAX];`
  - `opaque` (function, line 79) `* the engine runtime opaque (unreachable from script);`
  - `global` (function, line 86) `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...`
  - `jd_install_repl_api` (function, line 95) `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...`
  - `place` (function, line 100) `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...`
  - `getComputedStyle` (function, line 121) `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...`
  - `jd_click_state_free` (function, line 144) `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);`
  - `run` (function, line 153) `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...`
  - `is` (function, line 158) `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...`
  - `preventDefault` (function, line 163) `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...`
  - `jd_fire_submit_from` (function, line 170) `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);`
  - `jd_fire_mouse_event` (function, line 193) `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...`
  - `host` (function, line 200) `* for a trusted host (allow.conf AND js.conf);`
  - `jd_get_cookies` (function, line 211) `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz);`
  - `out_status` (function, line 219) `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...`
  - `jd_process_iframes` (function, line 261) `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...`
  - `URLs` (function, line 268) `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...`
  - `jd_video_from_scripts` (function, line 282) `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...`
  - `jd_flush_custom_elements` (function, line 293) `void jd_flush_custom_elements(js_context *ctx);`
  - `FREEDOM_JS_DOM_H` (macro, line 2) `#define FREEDOM_JS_DOM_H`
  - `JD_IFRAME_TRACK_MAX` (macro, line 40) `#define JD_IFRAME_TRACK_MAX`
  - `JD_REPL_CSS_MAX` (macro, line 92) `#define JD_REPL_CSS_MAX`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/js_geom.h`, `include/js_location.h`, `include/js_sandbox.h`, `include/url.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `include/js_canvas.h`, `include/js_link.h`, `include/js_location.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_webgl.h`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/js_named.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`

## include/js_env.h
- Layer: infrastructure
- Language: h
- Symbols:
  - `je_status` (enum, line 27)
  - `poisoned` (function, line 49) `* readback is poisoned (deterministic within an origin, unlinkable across * sessions and across origins) to defeat...`
  - `FREEDOM_JS_ENV_H` (macro, line 2) `#define FREEDOM_JS_ENV_H`
  - `JE_READBACK_EXACT` (macro, line 59) `#define JE_READBACK_EXACT`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_env.c`, `src/tab_internal.h`, `tests/test_js_env.c`, `tests/test_js_native.c`

## include/js_event_model.h
- Doc: js_event_model -- the DOM event interfaces (spec/js_event_model.md).
- Layer: business_logic
- Language: h
- Symbols:
  - `jev_install` (function, line 10) `int jev_install(js_context *ctx);`
  - `FREEDOM_JS_EVENT_MODEL_H` (macro, line 3) `#define FREEDOM_JS_EVENT_MODEL_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_event_model.c`

## include/js_event_target.h
- Layer: infrastructure
- Language: h
- Symbols:
  - `AbortController` (function, line 10) `* AbortController (spec/js_event_target.md). */ #include "js_sandbox.h" /* After jev_install, before the DOM shims...`
  - `FREEDOM_JS_EVENT_TARGET_H` (macro, line 2) `#define FREEDOM_JS_EVENT_TARGET_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_event_target.c`

## include/js_ext.h
- Doc: jx_port_new: #define JX_MAX_DELIVER ((size_t)72u << 20)   /* one message INTO a worker...
- Layer: utility
- Language: h
- Symbols:
  - `jx_msg` (struct, line 29)
  - `jx_port` (type_alias, line 26) `typedef struct jx_port jx_port;`
  - `ext` (type_alias, line 28) `typedef struct jx_msg { uint16_t ext;`
  - `jx_port_new` (function, line 36) `jx_port *jx_port_new(js_context *ctx);`
  - `jx_port_seq` (function, line 40) `int32_t jx_port_seq(const jx_port *p);`
  - `jx_port_set_seq` (function, line 41) `void jx_port_set_seq(jx_port *p, int32_t seq);`
  - `jx_port_free` (function, line 42) `void jx_port_free(jx_port *p);`
  - `ch` (function, line 47) `* ch(string) queues one message (false past the bounds);`
  - `jx_port_push` (function, line 54) `int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len);`
  - `jx_port_take` (function, line 58) `size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap);`
  - `jx_msgs_free` (function, line 59) `void jx_msgs_free(jx_msg *m, size_t n);`
  - `jx_port_deliver` (function, line 63) `int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len);`
  - `FREEDOM_JS_EXT_H` (macro, line 2) `#define FREEDOM_JS_EXT_H`
  - `JX_NAME_LEN` (macro, line 18) `#define JX_NAME_LEN`
  - `JX_MAX_QUEUE` (macro, line 19) `#define JX_MAX_QUEUE`
  - `JX_MAX_QUEUE_BYTES` (macro, line 20) `#define JX_MAX_QUEUE_BYTES`
  - `JX_MAX_PENDING` (macro, line 21) `#define JX_MAX_PENDING`
  - `JX_MAX_DELIVER` (macro, line 22) `#define JX_MAX_DELIVER`
  - `JX_MAX_PENDING_BYTES` (macro, line 23) `#define JX_MAX_PENDING_BYTES`
  - `JX_MAX_LISTEN` (macro, line 24) `#define JX_MAX_LISTEN`
  - `JX_MAX_MSG` (macro, line 25) `#define JX_MAX_MSG`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/ext_host.c`, `src/js_ext.c`, `src/tab_internal.h`, `tests/test_webext.c`

## include/js_geom.h
- Doc: jg_init: int32_t     flags;            /* JG_BOX | JG_OOF int32_t     ex, ey, ew, eh;   /* the...
- Layer: utility
- Language: h
- Symbols:
  - `jg_rect` (struct, line 34)
  - `jg_table` (struct, line 42)
  - `node` (type_alias, line 33) `typedef struct jg_rect { dom_node_id node;`
  - `jg_init` (function, line 51) `void jg_init(jg_table *t);`
  - `jg_free` (function, line 54) `void jg_free(jg_table *t);`
  - `jg_add` (function, line 59) `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);`
  - `jg_add_box` (function, line 62) `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof);`
  - `jg_scroller` (function, line 66) `void jg_scroller(jg_table *t, size_t i, double top, double max);`
  - `jg_finish` (function, line 70) `int jg_finish(jg_table *t);`
  - `jg_find` (function, line 73) `const jg_rect *jg_find(const jg_table *t, dom_node_id node);`
  - `jg_aggregate` (function, line 81) `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx);`
  - `jg_wire_len` (function, line 84) `size_t jg_wire_len(const jg_table *t);`
  - `jg_encode` (function, line 87) `int jg_encode(const jg_table *t, int32_t *out, size_t cap);`
  - `jg_decode` (function, line 93) `int jg_decode(const int32_t *in, size_t n, jg_table *out);`
  - `jg_hash` (function, line 96) `uint64_t jg_hash(const jg_table *t);`
  - `FREEDOM_JS_GEOM_H` (macro, line 2) `#define FREEDOM_JS_GEOM_H`
  - `JG_MAX_RECTS` (macro, line 24) `#define JG_MAX_RECTS`
  - `JG_MAX_DEPTH` (macro, line 25) `#define JG_MAX_DEPTH`
  - `JG_COORD_MAX` (macro, line 26) `#define JG_COORD_MAX`
  - `JG_HEADER_N` (macro, line 27) `#define JG_HEADER_N`
  - `JG_RECT_N` (macro, line 28) `#define JG_RECT_N`
  - `JG_BOX` (macro, line 30) `#define JG_BOX`
  - `JG_OOF` (macro, line 31) `#define JG_OOF`
  - `JG_SCROLL` (macro, line 32) `#define JG_SCROLL`
- Depends on: `include/dom.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_geom.c`, `include/anchor.h`, `include/frame_host.h`, `include/js_dom.h`, `include/tab.h`, `src/js_geom.c`, `src/tab_child_point.c`, `tests/test_anchor.c`, `tests/test_js_dom.c`, `tests/test_js_geom.c`, `tests/test_tab.c`

## include/js_idl.h
- Doc: js_idl -- what the platform's interfaces declare, over the host's own objects (spec/js_idl.md).
- Layer: utility
- Language: h
- Symbols:
  - `jid_install` (function, line 9) `int jid_install(js_context *ctx);`
  - `jid_finish` (function, line 13) `int jid_finish(js_context *ctx);`
  - `FREEDOM_JS_IDL_H` (macro, line 3) `#define FREEDOM_JS_IDL_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_idl.c`, `src/js_native.c`

## include/js_inner_text.h
- Doc: js_inner_text -- HTMLElement.innerText as rendered (HTML 3.2.7, spec/js_inner_text.md).
- Layer: utility
- Language: h
- Symbols:
  - `jit_install` (function, line 8) `int jit_install(js_context *ctx);`
  - `FREEDOM_JS_INNER_TEXT_H` (macro, line 3) `#define FREEDOM_JS_INNER_TEXT_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_inner_text.c`

## include/js_intl.h
- Doc: ji_install: Installs `Intl` and the Number/BigInt/Date toLocale* methods that delegate to it. *...
- Layer: utility
- Language: h
- Symbols:
  - `ji_install` (function, line 16) `int ji_install(js_context *ctx);`
  - `FREEDOM_JS_INTL_H` (macro, line 6) `#define FREEDOM_JS_INTL_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_intl.c`, `tests/test_js_intl.c`

## include/js_link.h
- Doc: jl_start: Starts the request of link id on element h. dest is "style" or "script"; a data: url...
- Layer: utility
- Language: h
- Symbols:
  - `accepted` (function, line 20) `* resource was accepted (load), 0 when refused (error), -1 when the link is gone (no event). */ typedef int...`
  - `jl_start` (function, line 29) `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest);`
  - `jl_fire` (function, line 32) `int jl_fire(js_context *ctx, dom_node_id h, int ok);`
  - `FREEDOM_JS_LINK_H` (macro, line 2) `#define FREEDOM_JS_LINK_H`
- Depends on: `include/js_dom.h`
- Imported by: `src/js_link.c`, `src/tab_child_css.c`

## include/js_location.h
- Doc: jd_take_history: Drains the history operations page JS performed since the last call: an owned...
- Layer: utility
- Language: h
- Symbols:
  - `reads` (function, line 25) `* reads (NULL => only href is known, the rest fall back to stub defaults). Call after * jd_install, on the page's...`
  - `jd_take_history` (function, line 38) `char *jd_take_history(js_context *ctx, int *go);`
  - `jd_pop_state` (function, line 44) `int jd_pop_state(js_context *ctx, int index);`
  - `kind` (function, line 48) `* kind (srq_kind), y, behavior (srq_behavior), block (srq_block), element handle. Returns * 1 when one was pending...`
  - `jd_take_inner_scroll` (function, line 59) `size_t jd_take_inner_scroll(js_context *ctx, int32_t *out, size_t cap);`
  - `url` (function, line 62) `* pushes url (resolved by the page's own same-origin check, dom.histTarget) as a new * entry of the page's history...`
  - `acting` (function, line 73) `* The caller MUST gate the raw target with ln_resolve before acting (Zero Trust). */ int...`
  - `FREEDOM_JS_LOCATION_H` (macro, line 2) `#define FREEDOM_JS_LOCATION_H`
  - `JD_HIST_MAX` (macro, line 31) `#define JD_HIST_MAX`
  - `JD_SCROLL_N` (macro, line 51) `#define JD_SCROLL_N`
  - `JD_INNER_MAX` (macro, line 54) `#define JD_INNER_MAX`
- Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `include/url.h`
- Imported by: `include/js_dom.h`, `tests/test_js_dom.c`

## include/js_media.h
- Layer: utility
- Language: h
- Symbols:
  - `NULL` (function, line 25) `* be NULL (drawImage(video) then draws nothing). Call before jn_seal. */ jd_status jm_install(js_context *ctx...`
  - `FREEDOM_JS_MEDIA_H` (macro, line 2) `#define FREEDOM_JS_MEDIA_H`
- Depends on: `include/js_dom.h`, `include/media_frames.h`
- Imported by: `src/js_media.c`, `src/tab_internal.h`

## include/js_mse.h
- Doc: jme_state: js_mse -- MediaSource / SourceBuffer for a trusted page (spec/mse.md): the appended...
- Layer: utility
- Language: h
- Symbols:
  - `jme_state` (type_alias, line 21) `typedef struct jme_state jme_state;`
  - `here` (function, line 10) `* into segments here (fmp4) and stored, timed and played by the parent. js_media drives a <video> * whose source is...`
  - `jme_state_new` (function, line 22) `jme_state *jme_state_new(jme_request_fn fn, void *ctx);`
  - `jme_state_free` (function, line 23) `void jme_state_free(jme_state *s);`
  - `FREEDOM_JS_MSE_H` (macro, line 2) `#define FREEDOM_JS_MSE_H`
- Depends on: `include/js_dom.h`, `include/mse_wire.h`
- Imported by: `src/js_mse.c`, `src/tab_internal.h`

## include/js_named.h
- Doc: jnm_install: js_named -- named access on the Window object (HTML 7.2.2.3, spec/js_named.md).
- Layer: utility
- Language: h
- Symbols:
  - `jnm_install` (function, line 14) `int jnm_install(js_context *ctx);`
  - `FREEDOM_JS_NAMED_H` (macro, line 9) `#define FREEDOM_JS_NAMED_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_named.c`, `src/tab_internal.h`

## include/js_native.h
- Layer: utility
- Language: h
- Symbols:
  - `failure` (function, line 22) `* engine failure (the page then simply runs with the unsealed surface). */ int jn_seal(js_context *ctx);`
  - `FREEDOM_JS_NATIVE_H` (macro, line 12) `#define FREEDOM_JS_NATIVE_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `src/js_native.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`

## include/js_policy.h
- Doc: jsp_trusted: Trusted-host doctrine (Hito 28): a host the user declared trustworthy TWICE -- its...
- Layer: business_logic
- Language: h
- Symbols:
  - `jsp_mode` (enum, line 27)
  - `membership` (function, line 16) `* membership (the allowlist itself is matched by the hostblock module, which * already covers subdomains). No I/O...`
  - `allowlist` (function, line 34) `* allowlist (e.g. hb_is_allowlisted over js.conf). Fails closed: an unknown mode * yields false. */ bool...`
  - `jsp_trusted` (function, line 45) `bool jsp_trusted(bool js_enabled, int host_allowlisted);`
  - `jsp_present_trusted` (function, line 54) `bool jsp_present_trusted(int host_allowlisted);`
  - `jsp_mode_str` (function, line 64) `const char *jsp_mode_str(jsp_mode mode);`
  - `FREEDOM_JS_POLICY_H` (macro, line 2) `#define FREEDOM_JS_POLICY_H`
- Imported by: `gui/bui_window.h`, `include/webcaps.h`, `src/freedom.c`, `src/js_policy.c`, `tests/test_js_policy.c`

## include/js_range.h
- Doc: js_range -- Range, StaticRange and Selection (DOM Standard 5, spec/js_range.md).
- Layer: utility
- Language: h
- Symbols:
  - `jrg_install` (function, line 13) `int jrg_install(js_context *ctx);`
  - `FREEDOM_JS_RANGE_H` (macro, line 3) `#define FREEDOM_JS_RANGE_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_range.c`

## include/js_reflect.h
- Doc: jrf_install: js_reflect -- the DOM surface every browser has and pages call unguarded...
- Layer: utility
- Language: h
- Symbols:
  - `jrf_install` (function, line 13) `int jrf_install(js_context *ctx);`
  - `jrf_install_navigator` (function, line 17) `int jrf_install_navigator(js_context *ctx);`
  - `FREEDOM_JS_REFLECT_H` (macro, line 2) `#define FREEDOM_JS_REFLECT_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_reflect.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_reflect.c`

## include/js_sandbox.h
- Doc: js_limits: Per-evaluation resource limits.
- Layer: utility
- Language: h
- Symbols:
  - `js_limits` (struct, line 39)
  - `js_result` (struct, line 49)
  - `js_status` (enum, line 24)
  - `max_source_bytes` (type_alias, line 39) `typedef struct js_limits { size_t max_source_bytes;`
  - `js_context` (type_alias, line 47) `typedef struct js_context js_context;`
  - `status` (type_alias, line 48) `typedef struct js_result { js_status status;`
  - `js_stack_limit_for` (function, line 75) `size_t js_stack_limit_for(size_t soft_stack);`
  - `js_prime_stack_limit` (function, line 79) `void js_prime_stack_limit(void);`
  - `js_context_free` (function, line 96) `void js_context_free(js_context *ctx);`
  - `loaded` (function, line 134) `* NULL when it cannot be loaded (policy refusal, network error, not JavaScript). */ typedef char...`
  - `js_set_module_host` (function, line 139) `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve, js_module_fetch_fn fetch, void *host);`
  - `js_loc_from_stack` (function, line 161) `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap, int *line, int *col);`
  - `js_task_begin` (function, line 167) `void js_task_begin(js_context *ctx);`
  - `js_set_time_budget` (function, line 174) `void js_set_time_budget(js_context *ctx, uint64_t budget_ms);`
  - `out` (function, line 179) `* into out (NUL-terminated, truncated at cap);`
  - `js_profile_enable` (function, line 182) `void js_profile_enable(js_context *ctx);`
  - `js_profile_report` (function, line 183) `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
  - `silently` (function, line 187) `* fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows * its real first...`
  - `js_throws_report` (function, line 192) `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
  - `global` (function, line 197) `* Freebug REPL installs: its shim takes them once and deletes them from the global (like * __netLog), because the...`
  - `js_result_free` (function, line 203) `void js_result_free(js_result *res);`
  - `js_pump_jobs` (function, line 211) `int js_pump_jobs(js_context *ctx, int max_jobs);`
  - `handle` (function, line 214) `* as an opaque handle (so this header stays free of backend types), or NULL. * Valid only while ctx is alive....`
  - `js_set_current_script` (function, line 223) `void js_set_current_script(js_context *ctx, const char *src, const char *type);`
  - `js_world_prepare` (function, line 244) `int js_world_prepare(js_context *ctx);`
  - `js_world_open` (function, line 245) `int js_world_open(js_context *ctx, uint32_t key);`
  - `FREEDOM_JS_SANDBOX_H` (macro, line 2) `#define FREEDOM_JS_SANDBOX_H`
  - `JS_LOC_FILE_MAX` (macro, line 64) `#define JS_LOC_FILE_MAX`
  - `JS_DEFAULT_MAX_SOURCE` (macro, line 66) `#define JS_DEFAULT_MAX_SOURCE`
  - `JS_DEFAULT_MEM_LIMIT` (macro, line 67) `#define JS_DEFAULT_MEM_LIMIT`
  - `JS_MIN_STACK_LIMIT` (macro, line 68) `#define JS_MIN_STACK_LIMIT`
  - `JS_MAX_STACK_LIMIT` (macro, line 69) `#define JS_MAX_STACK_LIMIT`
  - `JS_DEFAULT_STACK_LIMIT` (macro, line 70) `#define JS_DEFAULT_STACK_LIMIT`
  - `JS_DEFAULT_TIME_BUDGET` (macro, line 71) `#define JS_DEFAULT_TIME_BUDGET`
  - `JS_MODULE_MAX` (macro, line 125) `#define JS_MODULE_MAX`
  - `JS_MODULE_BYTES_MAX` (macro, line 126) `#define JS_MODULE_BYTES_MAX`
  - `JS_PROFILE_PERIOD_MS` (macro, line 181) `#define JS_PROFILE_PERIOD_MS`
  - `JS_THROW_SLOTS` (macro, line 190) `#define JS_THROW_SLOTS`
  - `JS_REALM_MAX` (macro, line 231) `#define JS_REALM_MAX`
  - `JS_WORLD_MAX` (macro, line 243) `#define JS_WORLD_MAX`
  - `JS_REJECT_MAX` (macro, line 250) `#define JS_REJECT_MAX`
- Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_sandbox.c`, `include/js_adopt.h`, `include/js_clipboard.h`, `include/js_collection.h`, `include/js_cssom.h`, `include/js_cssrule.h`, `include/js_doc_all.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_ext.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_location.h`, `include/js_named.h`, `include/js_native.h`, `include/js_range.h`, `include/js_reflect.h`, `include/js_trusted.h`, `include/js_url.h`, `include/js_webauthn.h`, `src/js_canvas.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_link.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_sandbox.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_intl.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_js_sandbox.c`

## include/js_trusted.h
- Doc: jt_take_opens: Drains the recorded window.open targets as "token\turl\n" lines (token 0 =...
- Layer: utility
- Language: h
- Symbols:
  - `jt_ws_op` (struct, line 76)
  - `jt_ws_kind` (enum, line 55)
  - `jt_ws_event_kind` (enum, line 83)
  - `kind` (type_alias, line 75) `typedef struct jt_ws_op { int kind;`
  - `null` (function, line 24) `* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up...`
  - `scripts` (function, line 42) `* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status...`
  - `jt_take_opens` (function, line 47) `char *jt_take_opens(js_context *ctx);`
  - `parent` (function, line 105) `* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);`
  - `jt_take_ws` (function, line 111) `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);`
  - `jt_ws_ops_free` (function, line 112) `void jt_ws_ops_free(jt_ws_op *ops, size_t n);`
  - `jt_ws_event` (function, line 117) `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);`
  - `jt_take_storage` (function, line 129) `int jt_take_storage(js_context *ctx, char **out, size_t *len);`
  - `realm` (function, line 132) `* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and...`
  - `FREEDOM_JS_TRUSTED_H` (macro, line 2) `#define FREEDOM_JS_TRUSTED_H`
  - `JT_WS_MAX` (macro, line 51) `#define JT_WS_MAX`
  - `JT_WS_MAX_OPS` (macro, line 52) `#define JT_WS_MAX_OPS`
  - `JT_WS_MAX_BYTES` (macro, line 53) `#define JT_WS_MAX_BYTES`
- Depends on: `include/js_dom.h`, `include/js_sandbox.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `src/js_trusted.c`, `src/tab_internal.h`, `tests/test_js_dom.c`

## include/js_url.h
- Doc: js_url -- the page-visible URL and URLSearchParams classes (spec/url_whatwg.md).
- Layer: utility
- Language: h
- Symbols:
  - `ju_install` (function, line 8) `int ju_install(js_context *ctx);`
  - `FREEDOM_JS_URL_H` (macro, line 3) `#define FREEDOM_JS_URL_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_url.c`

## include/js_wasm.h
- Layer: utility
- Language: h
- Symbols:
  - `page` (function, line 12) `* Installed for a trusted page (allow.conf AND js.conf) only, before the page's scripts. */ /* Installs...`
  - `FREEDOM_JS_WASM_H` (macro, line 2) `#define FREEDOM_JS_WASM_H`
- Depends on: `include/js_dom.h`
- Imported by: `src/js_wasm.c`, `src/tab_internal.h`

## include/js_webauthn.h
- Doc: js_webauthn -- WebAuthn as Firefox on Linux answers with no authenticator (spec/js_webauthn.md).
- Layer: utility
- Language: h
- Symbols:
  - `jwa_install` (function, line 13) `int jwa_install(js_context *ctx);`
  - `FREEDOM_JS_WEBAUTHN_H` (macro, line 3) `#define FREEDOM_JS_WEBAUTHN_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_webauthn.c`, `src/tab_child.c`, `tests/test_js_dom.c`

## include/js_webgl.h
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_JS_WEBGL_H` (macro, line 2) `#define FREEDOM_JS_WEBGL_H`
- Depends on: `include/js_dom.h`
- Imported by: `src/js_webgl.c`, `src/tab_child_js.c`

## include/json_lite.h
- Doc: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- Layer: utility
- Language: h
- Symbols:
  - `jsl_doc` (type_alias, line 30) `typedef struct jsl_doc jsl_doc;`
  - `jsl_parse` (function, line 35) `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags);`
  - `jsl_root` (function, line 38) `int jsl_root(const jsl_doc *d);`
  - `jsl_str` (function, line 44) `const char *jsl_str(const jsl_doc *d, int node, size_t *len);`
  - `jsl_num` (function, line 47) `double jsl_num(const jsl_doc *d, int node);`
  - `jsl_len` (function, line 50) `size_t jsl_len(const jsl_doc *d, int node);`
  - `jsl_at` (function, line 53) `int jsl_at(const jsl_doc *d, int node, size_t i);`
  - `jsl_first` (function, line 57) `int jsl_first(const jsl_doc *d, int node);`
  - `jsl_next` (function, line 58) `int jsl_next(const jsl_doc *d, int child);`
  - `jsl_key_at` (function, line 61) `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len);`
  - `jsl_key_of` (function, line 65) `const char *jsl_key_of(const jsl_doc *d, int child, size_t *len);`
  - `jsl_get` (function, line 68) `int jsl_get(const jsl_doc *d, int node, const char *key);`
  - `jsl_get_str` (function, line 71) `const char *jsl_get_str(const jsl_doc *d, int node, const char *key);`
  - `expression` (function, line 74) `* escaped so the text is also a valid JavaScript expression (U+2028/2029 escaped, '<' * escaped as <). NULL on OOM...`
  - `jsl_quote` (function, line 80) `char *jsl_quote(const char *s, size_t n, size_t *len);`
  - `jsl_free` (function, line 83) `void jsl_free(jsl_doc *d);`
  - `FREEDOM_JSON_LITE_H` (macro, line 2) `#define FREEDOM_JSON_LITE_H`
  - `JSL_MAX_TEXT` (macro, line 18) `#define JSL_MAX_TEXT`
  - `JSL_MAX_NODES` (macro, line 19) `#define JSL_MAX_NODES`
  - `JSL_MAX_NODES_LARGE` (macro, line 20) `#define JSL_MAX_NODES_LARGE`
  - `JSL_MAX_DEPTH` (macro, line 21) `#define JSL_MAX_DEPTH`
  - `JSL_COMMENTS` (macro, line 28) `#define JSL_COMMENTS`
  - `JSL_LARGE` (macro, line 29) `#define JSL_LARGE`
- Imported by: `fuzz/fuzz_ext_api.c`, `fuzz/fuzz_ext_inject.c`, `fuzz/fuzz_json_lite.c`, `fuzz/fuzz_web_request.c`, `include/dnr_redirect.h`, `include/ext_action.h`, `include/ext_menu.h`, `src/dnr.c`, `src/ext_api.c`, `src/ext_inject.c`, `src/ext_install.c`, `src/json_lite.c`, `src/tab_child_css.c`, `src/tab_child_js.c`, `src/web_request.c`, `src/webext.c`, `src/webext_store.c`, `tests/test_json_lite.c`, `tests/test_web_request.c`

## include/lazy_load.h
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_LAZY_LOAD_H` (macro, line 2) `#define FREEDOM_LAZY_LOAD_H`
- Imported by: `gui/bui_window.h`, `tests/test_ui.c`

## include/line_break.h
- Doc: soft wrap opportunities inside a word (UAX 14, as Firefox takes them).
- Layer: utility
- Language: h
- Symbols:
  - `lbk_iter` (struct, line 15)
  - `lbk_init` (function, line 25) `void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all);`
  - `lbk_next` (function, line 29) `size_t lbk_next(lbk_iter *it);`
  - `lbk_between` (function, line 33) `int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all);`
  - `lbk_last` (function, line 36) `size_t lbk_last(const char *s, size_t n, int keep_all);`
  - `lbk_soft_hyphen` (function, line 39) `int lbk_soft_hyphen(const char *s, size_t cut);`
  - `LINE_BREAK_H` (macro, line 6) `#define LINE_BREAK_H`
- Imported by: `fuzz/fuzz_line_break.c`, `gui/bui_window.h`, `src/line_break.c`, `tests/test_line_break.c`

## include/link_nav.h
- Doc: ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for *...
- Layer: utility
- Language: h
- Symbols:
  - `ln_result` (struct, line 62)
  - `ln_action` (enum, line 40)
  - `ln_target_kind` (enum, line 46)
  - `ln_block_reason` (enum, line 54)
  - `ln_status` (enum, line 70)
  - `action` (type_alias, line 61) `typedef struct ln_result { ln_action action;`
  - `dropped` (function, line 36) `* A longer fragment is dropped (stored as "");`
  - `ln_block_reason_text` (function, line 85) `const char *ln_block_reason_text(ln_block_reason reason);`
  - `FREEDOM_LINK_NAV_H` (macro, line 2) `#define FREEDOM_LINK_NAV_H`
  - `LN_MAX_TARGET` (macro, line 33) `#define LN_MAX_TARGET`
  - `LN_MAX_FRAGMENT` (macro, line 38) `#define LN_MAX_FRAGMENT`
- Imported by: `fuzz/fuzz_link_preview.c`, `fuzz/fuzz_url.c`, `gui/bui_window.h`, `src/freedom.c`, `src/link_nav.c`, `src/link_preview.c`, `src/page_load.c`, `src/tab_internal.h`, `tests/test_link_nav.c`

## include/link_preview.h
- Layer: utility
- Language: h
- Symbols:
  - `lp_preview` (struct, line 29)
  - `lp_kind` (enum, line 23)
  - `lp_status` (enum, line 36)
  - `kind` (type_alias, line 28) `typedef struct lp_preview { lp_kind kind;`
  - `FREEDOM_LINK_PREVIEW_H` (macro, line 2) `#define FREEDOM_LINK_PREVIEW_H`
  - `LP_TEXT_MAX` (macro, line 21) `#define LP_TEXT_MAX`
- Imported by: `fuzz/fuzz_link_preview.c`, `gui/browser_ui_internal.h`, `src/link_preview.c`, `tests/test_link_preview.c`


Next: [KB_include_p7.md](KB_include_p7.md)
