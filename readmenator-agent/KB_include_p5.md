# Subsystem: include (page 5 of 8)
Previous: [KB_include_p4.md](KB_include_p4.md)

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
  - `opaque` (function, line 73) `* the engine runtime opaque (unreachable from script);`
  - `global` (function, line 80) `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...`
  - `jd_install_repl_api` (function, line 89) `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...`
  - `place` (function, line 94) `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...`
  - `getComputedStyle` (function, line 115) `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...`
  - `jd_click_state_free` (function, line 125) `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);`
  - `run` (function, line 134) `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...`
  - `is` (function, line 139) `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...`
  - `preventDefault` (function, line 144) `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...`
  - `jd_fire_submit_from` (function, line 151) `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);`
  - `jd_fire_mouse_event` (function, line 174) `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...`
  - `host` (function, line 181) `* for a trusted host (allow.conf AND js.conf);`
  - `jd_get_cookies` (function, line 192) `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz);`
  - `out_status` (function, line 200) `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...`
  - `jd_process_iframes` (function, line 242) `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...`
  - `URLs` (function, line 249) `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...`
  - `jd_video_from_scripts` (function, line 263) `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...`
  - `jd_flush_custom_elements` (function, line 274) `void jd_flush_custom_elements(js_context *ctx);`
  - `FREEDOM_JS_DOM_H` (macro, line 2) `#define FREEDOM_JS_DOM_H`
  - `JD_IFRAME_TRACK_MAX` (macro, line 40) `#define JD_IFRAME_TRACK_MAX`
  - `JD_REPL_CSS_MAX` (macro, line 86) `#define JD_REPL_CSS_MAX`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/js_geom.h`, `include/js_location.h`, `include/js_sandbox.h`, `include/url.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `include/js_canvas.h`, `include/js_link.h`, `include/js_location.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_webgl.h`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`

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

## include/js_geom.h
- Doc: jg_init: int32_t     x, y, w, h;       /* document coordinates, px int32_t     flags...
- Layer: utility
- Language: h
- Symbols:
  - `jg_rect` (struct, line 33)
  - `jg_table` (struct, line 40)
  - `node` (type_alias, line 32) `typedef struct jg_rect { dom_node_id node;`
  - `jg_init` (function, line 49) `void jg_init(jg_table *t);`
  - `jg_free` (function, line 52) `void jg_free(jg_table *t);`
  - `jg_add` (function, line 57) `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);`
  - `jg_add_box` (function, line 60) `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof);`
  - `jg_finish` (function, line 64) `int jg_finish(jg_table *t);`
  - `jg_find` (function, line 67) `const jg_rect *jg_find(const jg_table *t, dom_node_id node);`
  - `jg_aggregate` (function, line 75) `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx);`
  - `jg_wire_len` (function, line 78) `size_t jg_wire_len(const jg_table *t);`
  - `jg_encode` (function, line 81) `int jg_encode(const jg_table *t, int32_t *out, size_t cap);`
  - `jg_decode` (function, line 87) `int jg_decode(const int32_t *in, size_t n, jg_table *out);`
  - `jg_hash` (function, line 90) `uint64_t jg_hash(const jg_table *t);`
  - `FREEDOM_JS_GEOM_H` (macro, line 2) `#define FREEDOM_JS_GEOM_H`
  - `JG_MAX_RECTS` (macro, line 24) `#define JG_MAX_RECTS`
  - `JG_MAX_DEPTH` (macro, line 25) `#define JG_MAX_DEPTH`
  - `JG_COORD_MAX` (macro, line 26) `#define JG_COORD_MAX`
  - `JG_HEADER_N` (macro, line 27) `#define JG_HEADER_N`
  - `JG_RECT_N` (macro, line 28) `#define JG_RECT_N`
  - `JG_BOX` (macro, line 30) `#define JG_BOX`
  - `JG_OOF` (macro, line 31) `#define JG_OOF`
- Depends on: `include/dom.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_geom.c`, `include/anchor.h`, `include/frame_host.h`, `include/js_dom.h`, `include/tab.h`, `src/js_geom.c`, `tests/test_anchor.c`, `tests/test_js_dom.c`, `tests/test_js_geom.c`, `tests/test_tab.c`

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
  - `url` (function, line 55) `* pushes url (resolved by the page's own same-origin check, dom.histTarget) as a new * entry of the page's history...`
  - `acting` (function, line 66) `* The caller MUST gate the raw target with ln_resolve before acting (Zero Trust). */ int...`
  - `FREEDOM_JS_LOCATION_H` (macro, line 2) `#define FREEDOM_JS_LOCATION_H`
  - `JD_HIST_MAX` (macro, line 31) `#define JD_HIST_MAX`
  - `JD_SCROLL_N` (macro, line 51) `#define JD_SCROLL_N`
- Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `include/url.h`
- Imported by: `include/js_dom.h`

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
  - `JS_REJECT_MAX` (macro, line 234) `#define JS_REJECT_MAX`
- Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_sandbox.c`, `include/js_cssom.h`, `include/js_doc_all.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_location.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_trusted.h`, `include/js_url.h`, `include/js_webauthn.h`, `src/js_canvas.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_link.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_sandbox.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_intl.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_js_sandbox.c`

## include/js_trusted.h
- Doc: jt_take_opens: Drains the recorded window.open targets as "token\turl\n" lines (token 0 =...
- Layer: utility
- Language: h
- Symbols:
  - `jt_ws_op` (struct, line 75)
  - `jt_ws_kind` (enum, line 55)
  - `jt_ws_event_kind` (enum, line 82)
  - `kind` (type_alias, line 74) `typedef struct jt_ws_op { int kind;`
  - `null` (function, line 24) `* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up...`
  - `scripts` (function, line 42) `* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status...`
  - `jt_take_opens` (function, line 47) `char *jt_take_opens(js_context *ctx);`
  - `parent` (function, line 104) `* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);`
  - `jt_take_ws` (function, line 110) `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);`
  - `jt_ws_ops_free` (function, line 111) `void jt_ws_ops_free(jt_ws_op *ops, size_t n);`
  - `jt_ws_event` (function, line 116) `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);`
  - `jt_take_storage` (function, line 128) `int jt_take_storage(js_context *ctx, char **out, size_t *len);`
  - `realm` (function, line 131) `* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and...`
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

## include/lazy_load.h
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_LAZY_LOAD_H` (macro, line 2) `#define FREEDOM_LAZY_LOAD_H`
- Imported by: `gui/bui_window.h`, `tests/test_ui.c`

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

## include/link_sheets.h
- Doc: lks_item: #include <stddef.h> #include <stdint.h> #define LKS_MAX 256u            /* links...
- Layer: utility
- Language: h
- Symbols:
  - `lks_item` (struct, line 25)
  - `lks_entry` (struct, line 33)
  - `node` (type_alias, line 25) `typedef struct lks_item { uint32_t node;`
  - `id` (type_alias, line 32) `typedef struct lks_entry { uint32_t id;`
  - `lks_set` (type_alias, line 44) `typedef struct lks_set lks_set;`
  - `lks_new` (function, line 47) `lks_set *lks_new(void);`
  - `lks_free` (function, line 48) `void lks_free(lks_set *s);`
  - `lks_sync` (function, line 53) `int lks_sync(lks_set *s, const lks_item *items, size_t n);`
  - `lks_count` (function, line 56) `size_t lks_count(const lks_set *s);`
  - `lks_at` (function, line 57) `const lks_entry *lks_at(const lks_set *s, size_t i);`
  - `lks_take_new` (function, line 60) `const lks_entry *lks_take_new(lks_set *s);`
  - `lks_deliver` (function, line 64) `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len);`
  - `lks_applies` (function, line 67) `int lks_applies(const lks_entry *e);`
  - `FREEDOM_LINK_SHEETS_H` (macro, line 2) `#define FREEDOM_LINK_SHEETS_H`
  - `LKS_MAX` (macro, line 16) `#define LKS_MAX`
- Imported by: `src/link_sheets.c`, `src/tab_child_css.c`, `src/tab_internal.h`, `tests/test_link_sheets.c`

## include/local_store.h
- Doc: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and...
- Layer: data_access
- Language: h
- Symbols:
  - `ls_aead` (enum, line 34)
  - `ls_status` (enum, line 39)
  - `ls_free` (function, line 80) `void ls_free(uint8_t *buf, size_t len);`
  - `FREEDOM_LOCAL_STORE_H` (macro, line 2) `#define FREEDOM_LOCAL_STORE_H`
  - `LS_KEY_LEN` (macro, line 26) `#define LS_KEY_LEN`
  - `LS_SALT_LEN` (macro, line 27) `#define LS_SALT_LEN`
  - `LS_NONCE_LEN` (macro, line 28) `#define LS_NONCE_LEN`
  - `LS_TAG_LEN` (macro, line 29) `#define LS_TAG_LEN`
  - `LS_HEADER_LEN` (macro, line 30) `#define LS_HEADER_LEN`
  - `LS_OVERHEAD` (macro, line 31) `#define LS_OVERHEAD`
  - `LS_MAX_PLAINTEXT` (macro, line 32) `#define LS_MAX_PLAINTEXT`
- Imported by: `include/disk_store.h`, `include/http_cache.h`, `include/pq_seal.h`, `include/profile.h`, `src/disk_store.c`, `src/local_store.c`, `tests/test_disk_store.c`, `tests/test_local_store.c`

## include/mask_cache.h
- Doc: mask_cache (mkc_) -- 8-bit alpha masks retained across frames (spec/mask_cache.md).
- Layer: infrastructure
- Language: h
- Symbols:
  - `mkc_key` (struct, line 17)
  - `h` (type_alias, line 17) `typedef struct mkc_key { int w, h;`
  - `mkc_cache` (type_alias, line 24) `typedef struct mkc_cache mkc_cache;`
  - `mkc_new` (function, line 29) `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries);`
  - `mkc_free` (function, line 32) `void mkc_free(mkc_cache *c);`
  - `mkc_clear` (function, line 35) `void mkc_clear(mkc_cache *c);`
  - `mkc_get` (function, line 39) `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride);`
  - `mkc_put` (function, line 45) `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride);`
  - `mkc_bytes` (function, line 48) `size_t mkc_bytes(const mkc_cache *c);`
  - `mkc_count` (function, line 49) `size_t mkc_count(const mkc_cache *c);`
  - `FREEDOM_MASK_CACHE_H` (macro, line 2) `#define FREEDOM_MASK_CACHE_H`
- Imported by: `fuzz/fuzz_mask_cache.c`, `gui/bui_window.h`, `src/mask_cache.c`, `tests/test_mask_cache.c`

## include/media_convert.h
- Doc: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may...
- Layer: utility
- Language: h
- Symbols:
  - `mcv_video_bytes` (function, line 22) `size_t mcv_video_bytes(int w, int h);`
  - `mcv_video` (function, line 26) `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h);`
  - `mcv_pcm_bytes` (function, line 29) `size_t mcv_pcm_bytes(int samples, int channels);`
  - `mcv_audio` (function, line 33) `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels);`
  - `FREEDOM_MEDIA_CONVERT_H` (macro, line 2) `#define FREEDOM_MEDIA_CONVERT_H`
  - `MCV_MAX_DIM` (macro, line 16) `#define MCV_MAX_DIM`
  - `MCV_MAX_CHANNELS` (macro, line 17) `#define MCV_MAX_CHANNELS`
  - `MCV_MAX_SAMPLES` (macro, line 18) `#define MCV_MAX_SAMPLES`
- Imported by: `fuzz/fuzz_media_convert.c`, `src/media_convert.c`, `src/media_decoder.c`, `tests/test_media_convert.c`

## include/media_decoder.h
- Doc: md_cmd: Communicates with the parent over two pipes: out_fd: decoder → parent (frames, stream...
- Layer: utility
- Language: h
- Symbols:
  - `md_pacer` (struct, line 70)
  - `md_cmd` (enum, line 29)
  - `md_resp` (enum, line 41)
  - `epoch_ms` (type_alias, line 69) `typedef struct md_pacer { uint64_t epoch_ms;`
  - `md_pace_due_ms` (function, line 82) `static inline uint64_t md_pace_due_ms(md_pacer *p, uint64_t now_ms,
                             ...`
  - `media_decoder_run` (function, line 102) `void media_decoder_run(int out_fd, int cmd_fd);`
  - `media_decoder_spawn` (function, line 107) `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd);`
  - `FREEDOM_MEDIA_DECODER_H` (macro, line 2) `#define FREEDOM_MEDIA_DECODER_H`
  - `MD_MAX_SEGMENT_BYTES` (macro, line 49) `#define MD_MAX_SEGMENT_BYTES`
  - `MD_PACE_MAX_LAG_MS` (macro, line 61) `#define MD_PACE_MAX_LAG_MS`
  - `MD_PACE_MAX_STEP_MS` (macro, line 65) `#define MD_PACE_MAX_STEP_MS`
  - `MD_MAX_CATCHUP_READS` (macro, line 68) `#define MD_MAX_CATCHUP_READS`
- Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/media_decoder.c`, `src/media_frames_run.c`, `src/mse_player.c`, `tests/test_media_decoder.c`, `tests/test_media_frames.c`

## include/media_frames.h
- Doc: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages...
- Layer: utility
- Language: h
- Symbols:
  - `mf_frame` (struct, line 26)
  - `mf_set` (struct, line 32)
  - `pts_us` (type_alias, line 26) `typedef struct mf_frame { int64_t pts_us;`
  - `f` (type_alias, line 31) `typedef struct mf_set { mf_frame f[MF_MAX_FRAMES];`
  - `mf_init` (function, line 38) `void mf_init(mf_set *s);`
  - `mf_free` (function, line 40) `void mf_free(mf_set *s);`
  - `mf_admit` (function, line 45) `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h);`
  - `mf_push` (function, line 49) `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb);`
  - `mf_at` (function, line 53) `int mf_at(const mf_set *s, int64_t t_us);`
  - `mf_write` (function, line 57) `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s);`
  - `mf_read` (function, line 60) `int mf_read(mf_io_fn rd, void *ctx, mf_set *out);`
  - `mf_decode_media` (function, line 64) `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out);`
  - `FREEDOM_MEDIA_FRAMES_H` (macro, line 2) `#define FREEDOM_MEDIA_FRAMES_H`
  - `MF_MAX_INPUT` (macro, line 17) `#define MF_MAX_INPUT`
  - `MF_MAX_FRAMES` (macro, line 18) `#define MF_MAX_FRAMES`
  - `MF_STEP_US` (macro, line 19) `#define MF_STEP_US`
  - `MF_MAX_SIDE` (macro, line 20) `#define MF_MAX_SIDE`
  - `MF_MAX_TOTAL_BYTES` (macro, line 21) `#define MF_MAX_TOTAL_BYTES`
  - `MF_DEADLINE_MS` (macro, line 22) `#define MF_DEADLINE_MS`
  - `MF_MAX_PTS_US` (macro, line 23) `#define MF_MAX_PTS_US`
- Imported by: `fuzz/fuzz_media_frames.c`, `gui/bui_window.h`, `include/js_media.h`, `src/media_frames.c`, `src/media_frames_run.c`, `src/tab_internal.h`, `tests/test_frame_host.c`, `tests/test_media_frames.c`, `tests/test_tab.c`

## include/media_probe.h
- Layer: utility
- Language: h
- Symbols:
  - `mpr_info` (struct, line 23)
  - `mpr_container` (enum, line 21)
  - `mpr_status` (enum, line 30)
  - `container` (type_alias, line 22) `typedef struct mpr_info { mpr_container container;`
  - `FREEDOM_MEDIA_PROBE_H` (macro, line 2) `#define FREEDOM_MEDIA_PROBE_H`
  - `MPR_MAX_DEPTH` (macro, line 16) `#define MPR_MAX_DEPTH`
  - `MPR_MAX_BOXES` (macro, line 17) `#define MPR_MAX_BOXES`
  - `MPR_MAX_DIM` (macro, line 18) `#define MPR_MAX_DIM`
  - `MPR_MAX_DURATION_S` (macro, line 19) `#define MPR_MAX_DURATION_S`
- Imported by: `fuzz/fuzz_media_probe.c`, `src/js_media.c`, `src/media_probe.c`, `tests/test_media_probe.c`


Next: [KB_include_p6.md](KB_include_p6.md)
