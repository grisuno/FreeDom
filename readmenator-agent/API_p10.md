# API (page 10 of 25)
Previous: [API_p9.md](API_p9.md)

## include/js_doc_all.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_doc_all.c`, `src/js_dom.c`
- `prototypes` (function) `include/js_doc_all.h:8` `* prototypes (jrf_install). 0 or -1. */ int jda_install(js_context *ctx);`

## include/js_dom.h
Depends on: `include/dom.h`, `include/freebug.h`, `include/js_geom.h`, `include/js_location.h`, `include/js_sandbox.h`, `include/url.h`
Imported by: `fuzz/fuzz_js_dom.c`, `include/js_canvas.h`, `include/js_link.h`, `include/js_location.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_webgl.h`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/js_named.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`
- `opaque` (function) `include/js_dom.h:79` `* the engine runtime opaque (unreachable from script);`
- `global` (function) `include/js_dom.h:86` `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...`
- `jd_install_repl_api` (function) `include/js_dom.h:95` `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...`
- `place` (function) `include/js_dom.h:100` `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...`
- `getComputedStyle` (function) `include/js_dom.h:121` `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...`
- `jd_click_state_free` (function) `include/js_dom.h:144` `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);`
- `run` (function) `include/js_dom.h:153` `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...`
- `is` (function) `include/js_dom.h:158` `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...`
- `preventDefault` (function) `include/js_dom.h:163` `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...`
- `jd_fire_submit_from` (function) `include/js_dom.h:170` `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);` -- A submission the user started on control `from` (Enter in a field, a press on a submit input): the form's button...
- `jd_fire_mouse_event` (function) `include/js_dom.h:193` `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...`
- `host` (function) `include/js_dom.h:200` `* for a trusted host (allow.conf AND js.conf);`
- `jd_get_cookies` (function) `include/js_dom.h:211` `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz);` -- Serialises the page's current cookie jar ("name=value; ...") into buf (bounded, NUL-terminated) and returns its...
- `out_status` (function) `include/js_dom.h:219` `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...`
- `jd_process_iframes` (function) `include/js_dom.h:261` `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...`
- `URLs` (function) `include/js_dom.h:268` `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...`
- `jd_video_from_scripts` (function) `include/js_dom.h:282` `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...` -- Creates <iframe> elements in the DOM from video data (`video[N]` / `video_data`) found in inline script text...
- `jd_flush_custom_elements` (function) `include/js_dom.h:293` `void jd_flush_custom_elements(js_context *ctx);` -- Reconciles Custom Elements (spec/js_custom_elements.md): upgrades the elements whose tag was just defined and fires...

## include/js_env.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_env.c`, `src/tab_internal.h`, `tests/test_js_env.c`, `tests/test_js_native.c`
- `poisoned` (function) `include/js_env.h:49` `* readback is poisoned (deterministic within an origin, unlinkable across * sessions and across origins) to defeat...`

## include/js_event_model.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_event_model.c`
- `jev_install` (function) `include/js_event_model.h:10` `int jev_install(js_context *ctx);` -- Defines Event and its subclasses, document-independent, and the host's side of them: __mkEvent, __hostEvent...

## include/js_event_target.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_event_target.c`
- `AbortController` (function) `include/js_event_target.h:10` `* AbortController (spec/js_event_target.md). */ #include "js_sandbox.h" /* After jev_install, before the DOM shims...`

## include/js_ext.h
Depends on: `include/js_sandbox.h`
Imported by: `src/ext_host.c`, `src/js_ext.c`, `src/tab_internal.h`, `tests/test_webext.c`
- `jx_port_new` (function) `include/js_ext.h:36` `jx_port *jx_port_new(js_context *ctx);` -- #define JX_MAX_DELIVER ((size_t)72u << 20)   /* one message INTO a worker: storage.get(null) of a full area #define...
- `jx_port_seq` (function) `include/js_ext.h:40` `int32_t jx_port_seq(const jx_port *p);` -- The last id ch() handed out, and seeding it: a worker carries it from one document's port to * the next so a late...
- `jx_port_set_seq` (function) `include/js_ext.h:41` `void jx_port_set_seq(jx_port *p, int32_t seq);`
- `jx_port_free` (function) `include/js_ext.h:42` `void jx_port_free(jx_port *p);`
- `ch` (function) `include/js_ext.h:47` `* ch(string) queues one message (false past the bounds);`
- `jx_port_push` (function) `include/js_ext.h:54` `int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len);` -- Defines a global with a fresh random name (written to name, JX_NAME_LEN + 1 bytes) holding the channel of extension ext.
- `jx_port_take` (function) `include/js_ext.h:58` `size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap);` -- Moves out up to cap queued messages and at most JX_MAX_QUEUE_BYTES of them (release with * jx_msgs_free); the rest...
- `jx_msgs_free` (function) `include/js_ext.h:59` `void jx_msgs_free(jx_msg *m, size_t n);`
- `jx_port_deliver` (function) `include/js_ext.h:63` `int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len);` -- Calls every receiver of ext with data (a JS string VALUE, never source) and runs the * microtasks.

## include/js_geom.h
Depends on: `include/dom.h`
Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_geom.c`, `include/anchor.h`, `include/frame_host.h`, `include/js_dom.h`, `include/tab.h`, `src/js_geom.c`, `src/tab_child_point.c`, `tests/test_anchor.c`, `tests/test_js_dom.c`, `tests/test_js_geom.c`, `tests/test_tab.c`
- `jg_init` (function) `include/js_geom.h:51` `void jg_init(jg_table *t);` -- int32_t     flags;            /* JG_BOX | JG_OOF int32_t     ex, ey, ew, eh;   /* the rect and everything below it...
- `jg_free` (function) `include/js_geom.h:54` `void jg_free(jg_table *t);` -- } jg_rect; typedef struct jg_table { jg_rect *r; size_t   n, cap; int32_t  scroll_x, scroll_y;  /* document scroll...
- `jg_add` (function) `include/js_geom.h:59` `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);` -- Appends one rect.
- `jg_add_box` (function) `include/js_geom.h:62` `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof);` -- Appends one rect.
- `jg_scroller` (function) `include/js_geom.h:66` `void jg_scroller(jg_table *t, size_t i, double top, double max);` -- Makes rect i a scroll container at offset top of max (> 0).
- `jg_finish` (function) `include/js_geom.h:70` `int jg_finish(jg_table *t);` -- Sorts by node and merges rects of the same node into their bounding box; a JG_BOX rect * stands for the node...
- `jg_find` (function) `include/js_geom.h:73` `const jg_rect *jg_find(const jg_table *t, dom_node_id node);` -- Sorts by node and merges rects of the same node into their bounding box; a JG_BOX rect * stands for the node...
- `jg_aggregate` (function) `include/js_geom.h:81` `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx);` -- Carries every rect to its ancestors (parent(ctx, n) until DOM_NODE_NONE, at most JG_MAX_DEPTH steps, so a cyclic...
- `jg_wire_len` (function) `include/js_geom.h:84` `size_t jg_wire_len(const jg_table *t);` -- Carries every rect to its ancestors (parent(ctx, n) until DOM_NODE_NONE, at most JG_MAX_DEPTH steps, so a cyclic...
- `jg_encode` (function) `include/js_geom.h:87` `int jg_encode(const jg_table *t, int32_t *out, size_t cap);` -- Carries every rect to its ancestors (parent(ctx, n) until DOM_NODE_NONE, at most JG_MAX_DEPTH steps, so a cyclic...
- `jg_decode` (function) `include/js_geom.h:93` `int jg_decode(const int32_t *in, size_t n, jg_table *out);` -- Parses a wire array into out (which must be jg_init'ed or empty; previous contents are freed).
- `jg_hash` (function) `include/js_geom.h:96` `uint64_t jg_hash(const jg_table *t);` -- Parses a wire array into out (which must be jg_init'ed or empty; previous contents are freed).

## include/js_idl.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_idl.c`, `src/js_native.c`
- `jid_install` (function) `include/js_idl.h:9` `int jid_install(js_context *ctx);` -- Host helper for the shims, defined before them: __idlNew(interface, fields) builds an object whose * fields the...
- `jid_finish` (function) `include/js_idl.h:13` `int jid_finish(js_context *ctx);` -- After every other shim: prototype accessors for the members the instances already carry, and the * window members...

## include/js_inner_text.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_inner_text.c`
- `jit_install` (function) `include/js_inner_text.h:8` `int jit_install(js_context *ctx);` -- /* js_inner_text -- HTMLElement.innerText as rendered (HTML 3.2.7, spec/js_inner_text.md). #ifndef...

## include/js_intl.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_intl.c`, `tests/test_js_intl.c`
- `ji_install` (function) `include/js_intl.h:16` `int ji_install(js_context *ctx);` -- Installs `Intl` and the Number/BigInt/Date toLocale* methods that delegate to it. * Returns 0, or -1 on a NULL...

## include/js_link.h
Depends on: `include/js_dom.h`
Imported by: `src/js_link.c`, `src/tab_child_css.c`
- `accepted` (function) `include/js_link.h:20` `* resource was accepted (load), 0 when refused (error), -1 when the link is gone (no event). */ typedef int...`
- `jl_start` (function) `include/js_link.h:29` `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest);` -- Starts the request of link id on element h. dest is "style" or "script"; a data: url is the * caller's to answer...
- `jl_fire` (function) `include/js_link.h:32` `int jl_fire(js_context *ctx, dom_node_id h, int ok);` -- Starts the request of link id on element h. dest is "style" or "script"; a data: url is the * caller's to answer...

## include/js_location.h
Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `include/url.h`
Imported by: `include/js_dom.h`, `tests/test_js_dom.c`
- `reads` (function) `include/js_location.h:25` `* reads (NULL => only href is known, the rest fall back to stub defaults). Call after * jd_install, on the page's...`
- `jd_take_history` (function) `include/js_location.h:38` `char *jd_take_history(js_context *ctx, int *go);` -- Drains the history operations page JS performed since the last call: an owned string of lines "P <url>\n"...
- `jd_pop_state` (function) `include/js_location.h:44` `int jd_pop_state(js_context *ctx, int index);` -- Moves the page's history to entry index (the parent went Back/Forward within the same document): updates location...
- `kind` (function) `include/js_location.h:48` `* kind (srq_kind), y, behavior (srq_behavior), block (srq_block), element handle. Returns * 1 when one was pending...`
- `jd_take_inner_scroll` (function) `include/js_location.h:59` `size_t jd_take_inner_scroll(js_context *ctx, int32_t *out, size_t cap);` -- Takes and clears the offsets the page asked for its inner scroll containers (spec/inner_scroll.md): (handle...
- `url` (function) `include/js_location.h:62` `* pushes url (resolved by the page's own same-origin check, dom.histTarget) as a new * entry of the page's history...`
- `acting` (function) `include/js_location.h:73` `* The caller MUST gate the raw target with ln_resolve before acting (Zero Trust). */ int...`

## include/js_media.h
Depends on: `include/js_dom.h`, `include/media_frames.h`
Imported by: `src/js_media.c`, `src/tab_internal.h`
- `NULL` (function) `include/js_media.h:25` `* be NULL (drawImage(video) then draws nothing). Call before jn_seal. */ jd_status jm_install(js_context *ctx...`

## include/js_mse.h
Depends on: `include/js_dom.h`, `include/mse_wire.h`
Imported by: `src/js_mse.c`, `src/tab_internal.h`
- `here` (function) `include/js_mse.h:10` `* into segments here (fmp4) and stored, timed and played by the parent. js_media drives a <video> * whose source is...`
- `jme_state_new` (function) `include/js_mse.h:22` `jme_state *jme_state_new(jme_request_fn fn, void *ctx);`
- `jme_state_free` (function) `include/js_mse.h:23` `void jme_state_free(jme_state *s);`

## include/js_named.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_named.c`, `src/tab_internal.h`
- `jnm_install` (function) `include/js_named.h:14` `int jnm_install(js_context *ctx);` -- js_named -- named access on the Window object (HTML 7.2.2.3, spec/js_named.md).

## include/js_native.h
Depends on: `include/js_sandbox.h`
Imported by: `fuzz/fuzz_js_dom.c`, `src/js_native.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`
- `failure` (function) `include/js_native.h:22` `* engine failure (the page then simply runs with the unsealed surface). */ int jn_seal(js_context *ctx);`

## include/js_policy.h
Imported by: `gui/bui_window.h`, `include/webcaps.h`, `src/freedom.c`, `src/js_policy.c`, `tests/test_js_policy.c`
- `membership` (function) `include/js_policy.h:16` `* membership (the allowlist itself is matched by the hostblock module, which * already covers subdomains). No I/O...`
- `allowlist` (function) `include/js_policy.h:34` `* allowlist (e.g. hb_is_allowlisted over js.conf). Fails closed: an unknown mode * yields false. */ bool...`
- `jsp_trusted` (function) `include/js_policy.h:45` `bool jsp_trusted(bool js_enabled, int host_allowlisted);` -- Trusted-host doctrine (Hito 28): a host the user declared trustworthy TWICE -- its JS is enabled (js_enabled, e.g....
- `jsp_present_trusted` (function) `include/js_policy.h:54` `bool jsp_present_trusted(int host_allowlisted);` -- Presentation-trust (2026-07-11): a host EXPLICITLY on allow.conf (host_allowlisted, e.g. hb_is_allowlisted over...
- `jsp_mode_str` (function) `include/js_policy.h:64` `const char *jsp_mode_str(jsp_mode mode);` -- Stable lowercase name of a mode ("off"/"allowlist"/"on"); an unknown value * yields "off" (fail closed).

## include/js_range.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_range.c`
- `jrg_install` (function) `include/js_range.h:13` `int jrg_install(js_context *ctx);` -- Installs the interfaces, document.createRange/getSelection, and the host-private __ceKey (a key * typed in an...

## include/js_reflect.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_reflect.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_reflect.c`
- `jrf_install` (function) `include/js_reflect.h:13` `int jrf_install(js_context *ctx);` -- js_reflect -- the DOM surface every browser has and pages call unguarded: namespaced attributes, reflected...
- `jrf_install_navigator` (function) `include/js_reflect.h:17` `int jrf_install_navigator(js_context *ctx);` -- navigator's permission-gated APIs, which exist and answer "denied".

## include/js_sandbox.h
Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_sandbox.c`, `include/js_adopt.h`, `include/js_clipboard.h`, `include/js_collection.h`, `include/js_cssom.h`, `include/js_cssrule.h`, `include/js_doc_all.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_ext.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_location.h`, `include/js_named.h`, `include/js_native.h`, `include/js_range.h`, `include/js_reflect.h`, `include/js_trusted.h`, `include/js_url.h`, `include/js_webauthn.h`, `src/js_canvas.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_link.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_sandbox.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_intl.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_js_sandbox.c`
- `js_stack_limit_for` (function) `include/js_sandbox.h:75` `size_t js_stack_limit_for(size_t soft_stack);` -- Engine stack cap for a process whose soft stack limit is `soft_stack` bytes (0 = unknown): * 75 % of it (the rest is...
- `js_prime_stack_limit` (function) `include/js_sandbox.h:79` `void js_prime_stack_limit(void);` -- Reads the process stack limit now.
- `js_context_free` (function) `include/js_sandbox.h:96` `void js_context_free(js_context *ctx);` -- Creates an isolated, hardened sandbox (memory/stack/time limits armed; no I/O modules). lim == NULL =>...
- `loaded` (function) `include/js_sandbox.h:134` `* NULL when it cannot be loaded (policy refusal, network error, not JavaScript). */ typedef char...`
- `js_set_module_host` (function) `include/js_sandbox.h:139` `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve, js_module_fetch_fn fetch, void *host);` -- Installs the host every static import and dynamic import() goes through. host must * outlive ctx.
- `js_loc_from_stack` (function) `include/js_sandbox.h:161` `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap, int *line, int *col);` -- Pure parser: extracts the throw site (file, line, column) from the FIRST frame of a QuickJS .stack string.
- `js_task_begin` (function) `include/js_sandbox.h:167` `void js_task_begin(js_context *ctx);` -- Starts one host task (an event, a message, a tick): JS the host enters without a deadline of its own -- a listener...
- `js_set_time_budget` (function) `include/js_sandbox.h:174` `void js_set_time_budget(js_context *ctx, uint64_t budget_ms);` -- Adjusts the wall-clock budget armed on each subsequent js_eval.
- `out` (function) `include/js_sandbox.h:179` `* into out (NUL-terminated, truncated at cap);`
- `js_profile_enable` (function) `include/js_sandbox.h:182` `void js_profile_enable(js_context *ctx);` -- Sampling profiler (FREEDOM_JS_PROFILE=2).
- `js_profile_report` (function) `include/js_sandbox.h:183` `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
- `silently` (function) `include/js_sandbox.h:187` `* fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows * its real first...`
- `js_throws_report` (function) `include/js_sandbox.h:192` `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
- `global` (function) `include/js_sandbox.h:197` `* Freebug REPL installs: its shim takes them once and deletes them from the global (like * __netLog), because the...`
- `js_result_free` (function) `include/js_sandbox.h:203` `void js_result_free(js_result *res);` -- Devtools for a TRUSTED page. js_devtools_enable turns the profiler and the throw tracer on when the page loads...
- `js_pump_jobs` (function) `include/js_sandbox.h:211` `int js_pump_jobs(js_context *ctx, int max_jobs);` -- Runs up to max_jobs pending microtasks/jobs (promise reactions queued by the last eval), under the context's current...
- `handle` (function) `include/js_sandbox.h:214` `* as an opaque handle (so this header stays free of backend types), or NULL. * Valid only while ctx is alive....`
- `js_set_current_script` (function) `include/js_sandbox.h:223` `void js_set_current_script(js_context *ctx, const char *src, const char *type);` -- Sets document.currentScript on the global object so external scripts can read their own src / type / data-*...
- `js_world_prepare` (function) `include/js_sandbox.h:244` `int js_world_prepare(js_context *ctx);` -- -- isolated worlds (spec/webext.md 6) --- A world is a realm of this runtime for host code that must not share a...
- `js_world_open` (function) `include/js_sandbox.h:245` `int js_world_open(js_context *ctx, uint32_t key);`

## include/js_trusted.h
Depends on: `include/js_dom.h`, `include/js_sandbox.h`
Imported by: `fuzz/fuzz_js_dom.c`, `src/js_trusted.c`, `src/tab_internal.h`, `tests/test_js_dom.c`
- `null` (function) `include/js_trusted.h:24` `* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up...`
- `scripts` (function) `include/js_trusted.h:42` `* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status...`
- `jt_take_opens` (function) `include/js_trusted.h:47` `char *jt_take_opens(js_context *ctx);` -- Drains the recorded window.open targets as "token\turl\n" lines (token 0 = noopener, url * "" = about:blank), or...
- `parent` (function) `include/js_trusted.h:105` `* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);`
- `jt_take_ws` (function) `include/js_trusted.h:111` `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);` -- Drains up to cap recorded operations into ops (each data owned; release with jt_ws_ops_free).
- `jt_ws_ops_free` (function) `include/js_trusted.h:112` `void jt_ws_ops_free(jt_ws_op *ops, size_t n);`
- `jt_ws_event` (function) `include/js_trusted.h:117` `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);` -- Delivers a socket event from the parent: data enters JS as a VALUE (a string for text, an ArrayBuffer for binary...
- `jt_take_storage` (function) `include/js_trusted.h:129` `int jt_take_storage(js_context *ctx, char **out, size_t *len);` -- When the store changed since the last call, returns 1 with an owned snapshot of * the whole store in *out (length...
- `realm` (function) `include/js_trusted.h:132` `* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and...`

## include/js_url.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_url.c`
- `ju_install` (function) `include/js_url.h:8` `int ju_install(js_context *ctx);` -- /* js_url -- the page-visible URL and URLSearchParams classes (spec/url_whatwg.md). #ifndef FREEDOM_JS_URL_H #define...

## include/js_wasm.h
Depends on: `include/js_dom.h`
Imported by: `src/js_wasm.c`, `src/tab_internal.h`
- `page` (function) `include/js_wasm.h:12` `* Installed for a trusted page (allow.conf AND js.conf) only, before the page's scripts. */ /* Installs...`

## include/js_webauthn.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_webauthn.c`, `src/tab_child.c`, `tests/test_js_dom.c`
- `jwa_install` (function) `include/js_webauthn.h:13` `int jwa_install(js_context *ctx);` -- Defines Credential, PublicKeyCredential and the authenticator responses, and replaces the * CredentialsContainer...

## include/json_lite.h
Imported by: `fuzz/fuzz_ext_api.c`, `fuzz/fuzz_ext_inject.c`, `fuzz/fuzz_json_lite.c`, `fuzz/fuzz_web_request.c`, `include/dnr_redirect.h`, `include/ext_action.h`, `include/ext_menu.h`, `src/dnr.c`, `src/ext_api.c`, `src/ext_inject.c`, `src/ext_install.c`, `src/json_lite.c`, `src/tab_child_css.c`, `src/tab_child_js.c`, `src/web_request.c`, `src/webext.c`, `src/webext_store.c`, `tests/test_json_lite.c`, `tests/test_web_request.c`
- `jsl_parse` (function) `include/json_lite.h:35` `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags);` -- Parses one JSON value (surrounding whitespace allowed, nothing else).
- `jsl_root` (function) `include/json_lite.h:38` `int jsl_root(const jsl_doc *d);` -- Parses one JSON value (surrounding whitespace allowed, nothing else).
- `jsl_str` (function) `include/json_lite.h:44` `const char *jsl_str(const jsl_doc *d, int node, size_t *len);` -- Parses one JSON value (surrounding whitespace allowed, nothing else).
- `jsl_num` (function) `include/json_lite.h:47` `double jsl_num(const jsl_doc *d, int node);` -- Parses one JSON value (surrounding whitespace allowed, nothing else).
- `jsl_len` (function) `include/json_lite.h:50` `size_t jsl_len(const jsl_doc *d, int node);` -- /* The root node (always 0 for a parsed document); -1 for NULL. int jsl_root(const jsl_doc *d); /* Type of node...
- `jsl_at` (function) `include/json_lite.h:53` `int jsl_at(const jsl_doc *d, int node, size_t i);` -- /* Type of node; JSL_NULL for an invalid node. jsl_type jsl_type_of(const jsl_doc *d, int node); /* String value...
- `jsl_first` (function) `include/json_lite.h:57` `int jsl_first(const jsl_doc *d, int node);` -- O(1) iteration over an array's elements / an object's member values: the first child of * node and the sibling after...
- `jsl_next` (function) `include/json_lite.h:58` `int jsl_next(const jsl_doc *d, int child);`
- `jsl_key_at` (function) `include/json_lite.h:61` `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len);` -- O(1) iteration over an array's elements / an object's member values: the first child of * node and the sibling after...
- `jsl_key_of` (function) `include/json_lite.h:65` `const char *jsl_key_of(const jsl_doc *d, int child, size_t *len);` -- The member KEY of child (an object member value from jsl_first/jsl_next), O(1); NULL if child * is not an object member.
- `jsl_get` (function) `include/json_lite.h:68` `int jsl_get(const jsl_doc *d, int node, const char *key);` -- The member KEY of child (an object member value from jsl_first/jsl_next), O(1); NULL if child * is not an object...
- `jsl_get_str` (function) `include/json_lite.h:71` `const char *jsl_get_str(const jsl_doc *d, int node, const char *key);` -- The member KEY of child (an object member value from jsl_first/jsl_next), O(1); NULL if child * is not an object...
- `expression` (function) `include/json_lite.h:74` `* escaped so the text is also a valid JavaScript expression (U+2028/2029 escaped, '<' * escaped as <). NULL on OOM...`
- `jsl_quote` (function) `include/json_lite.h:80` `char *jsl_quote(const char *s, size_t n, size_t *len);` -- s[0..n) as one JSON string literal, quotes included, with jsl_write's escaping (malloc'd, * NUL-terminated).
- `jsl_free` (function) `include/json_lite.h:83` `void jsl_free(jsl_doc *d);` -- s[0..n) as one JSON string literal, quotes included, with jsl_write's escaping (malloc'd, * NUL-terminated).

## include/line_break.h
Imported by: `fuzz/fuzz_line_break.c`, `gui/bui_window.h`, `src/line_break.c`, `tests/test_line_break.c`
- `lbk_init` (function) `include/line_break.h:25` `void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all);` -- #include <stddef.h> #include <stdint.h> typedef struct lbk_iter { const char *s; size_t      n, pos;      /* text...
- `lbk_next` (function) `include/line_break.h:29` `size_t lbk_next(lbk_iter *it);` -- Byte offset of the next opportunity: strictly growing, on a code point boundary, n at the * end of the text and ever...
- `lbk_between` (function) `include/line_break.h:33` `int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all);` -- 1 when a line may break between the end of a and the start of b, two pieces of one word that * different inline...
- `lbk_last` (function) `include/line_break.h:36` `size_t lbk_last(const char *s, size_t n, int keep_all);` -- 1 when a line may break between the end of a and the start of b, two pieces of one word that * different inline...
- `lbk_soft_hyphen` (function) `include/line_break.h:39` `int lbk_soft_hyphen(const char *s, size_t cut);` -- 1 when a line may break between the end of a and the start of b, two pieces of one word that * different inline...

## include/link_nav.h
Imported by: `fuzz/fuzz_link_preview.c`, `fuzz/fuzz_url.c`, `gui/bui_window.h`, `src/freedom.c`, `src/link_nav.c`, `src/link_preview.c`, `src/page_load.c`, `src/tab_internal.h`, `tests/test_link_nav.c`
- `dropped` (function) `include/link_nav.h:36` `* A longer fragment is dropped (stored as "");`
- `ln_block_reason_text` (function) `include/link_nav.h:85` `const char *ln_block_reason_text(ln_block_reason reason);` -- Stable, short English notice for a block reason (e.g. for a UI toast or agent * output).

## include/link_sheets.h
Imported by: `src/link_sheets.c`, `src/tab_child_css.c`, `src/tab_internal.h`, `tests/test_link_sheets.c`
- `lks_new` (function) `include/link_sheets.h:49` `lks_set *lks_new(void);`
- `lks_free` (function) `include/link_sheets.h:50` `void lks_free(lks_set *s);`
- `lks_sync` (function) `include/link_sheets.h:55` `int lks_sync(lks_set *s, const lks_item *items, size_t n);` -- Makes the set describe exactly items[0,n), in that order: an entry with the same node, url and kind keeps its id...
- `lks_count` (function) `include/link_sheets.h:58` `size_t lks_count(const lks_set *s);` -- Makes the set describe exactly items[0,n), in that order: an entry with the same node, url and kind keeps its id...
- `lks_at` (function) `include/link_sheets.h:59` `const lks_entry *lks_at(const lks_set *s, size_t i);`
- `lks_take_new` (function) `include/link_sheets.h:62` `const lks_entry *lks_take_new(lks_set *s);` -- Makes the set describe exactly items[0,n), in that order: an entry with the same node, url and kind keeps its id...
- `lks_deliver` (function) `include/link_sheets.h:66` `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len);` -- The reply of entry id: text[0,len) copied and READY, or FAILED when text is NULL.
- `lks_keep_source` (function) `include/link_sheets.h:69` `int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len);` -- The reply of entry id: text[0,len) copied and READY, or FAILED when text is NULL.
- `lks_replace` (function) `include/link_sheets.h:72` `int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len);` -- The reply of entry id: text[0,len) copied and READY, or FAILED when text is NULL.
- `lks_applies` (function) `include/link_sheets.h:75` `int lks_applies(const lks_entry *e);` -- The reply of entry id: text[0,len) copied and READY, or FAILED when text is NULL.

## include/local_store.h
Imported by: `include/disk_store.h`, `include/ext_persist.h`, `include/http_cache.h`, `include/pq_seal.h`, `include/profile.h`, `src/disk_store.c`, `src/local_store.c`, `tests/test_disk_store.c`, `tests/test_local_store.c`
- `ls_free` (function) `include/local_store.h:80` `void ls_free(uint8_t *buf, size_t len);` -- Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container...

## include/mask_cache.h
Imported by: `fuzz/fuzz_mask_cache.c`, `gui/bui_window.h`, `src/mask_cache.c`, `tests/test_mask_cache.c`
- `mkc_new` (function) `include/mask_cache.h:29` `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries);` -- A cache holding at most byte_budget bytes of mask buffers in at most max_entries masks. * NULL when either bound is...
- `mkc_free` (function) `include/mask_cache.h:32` `void mkc_free(mkc_cache *c);` -- A cache holding at most byte_budget bytes of mask buffers in at most max_entries masks. * NULL when either bound is...
- `mkc_clear` (function) `include/mask_cache.h:35` `void mkc_clear(mkc_cache *c);` -- A cache holding at most byte_budget bytes of mask buffers in at most max_entries masks. * NULL when either bound is...
- `mkc_get` (function) `include/mask_cache.h:39` `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride);` -- The buffer retained for k (stride bytes per row) and makes it the most recent, or NULL. * Valid until the next...
- `mkc_put` (function) `include/mask_cache.h:45` `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride);` -- Reserves a zeroed buffer of stride * k->h bytes owned by the cache for k (replacing any entry for k), evicting...
- `mkc_bytes` (function) `include/mask_cache.h:48` `size_t mkc_bytes(const mkc_cache *c);` -- Reserves a zeroed buffer of stride * k->h bytes owned by the cache for k (replacing any entry for k), evicting...
- `mkc_count` (function) `include/mask_cache.h:49` `size_t mkc_count(const mkc_cache *c);`

## include/media_convert.h
Imported by: `fuzz/fuzz_media_convert.c`, `src/media_convert.c`, `src/media_decoder.c`, `tests/test_media_convert.c`
- `mcv_video_bytes` (function) `include/media_convert.h:22` `size_t mcv_video_bytes(int w, int h);` -- Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on. * 0 when a dimension is...
- `mcv_video` (function) `include/media_convert.h:26` `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h);` -- Writes `f` scaled to w x h as tightly packed BGRA at the start of `dst` (mcv_video_bytes(w,h) * bytes). *sws is the...
- `mcv_pcm_bytes` (function) `include/media_convert.h:29` `size_t mcv_pcm_bytes(int samples, int channels);` -- Writes `f` scaled to w x h as tightly packed BGRA at the start of `dst` (mcv_video_bytes(w,h) * bytes). *sws is the...
- `mcv_audio` (function) `include/media_convert.h:33` `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels);` -- Fills mcv_pcm_bytes(f->nb_samples, channels) bytes.

## include/media_decoder.h
Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/media_decoder.c`, `src/media_frames_run.c`, `src/mse_player.c`, `tests/test_media_decoder.c`, `tests/test_media_frames.c`
- `md_pace_due_ms` (function) `include/media_decoder.h:82` `static inline uint64_t md_pace_due_ms(md_pacer *p, uint64_t now_ms,
                             ...` -- Returns the wall-clock instant (ms) at which the frame carrying pts_us is due for display.
- `media_decoder_run` (function) `include/media_decoder.h:102` `void media_decoder_run(int out_fd, int cmd_fd);` -- Entry point for the decoder child process.
- `media_decoder_spawn` (function) `include/media_decoder.h:107` `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd);` -- Spawns a media decoder child via fork+exec.

## include/media_frames.h
Imported by: `fuzz/fuzz_media_frames.c`, `gui/bui_window.h`, `include/js_media.h`, `src/media_frames.c`, `src/media_frames_run.c`, `src/tab_internal.h`, `tests/test_frame_host.c`, `tests/test_media_frames.c`, `tests/test_tab.c`
- `mf_init` (function) `include/media_frames.h:38` `void mf_init(mf_set *s);`
- `mf_free` (function) `include/media_frames.h:40` `void mf_free(mf_set *s);` -- typedef struct mf_frame { int64_t  pts_us; uint32_t w, h; uint8_t *argb; } mf_frame; typedef struct mf_set {...
- `mf_admit` (function) `include/media_frames.h:45` `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h);` -- 1 = keep a w x h frame at pts_us, 0 = skip it (too soon after the last kept frame, or the set is full), -1 = invalid...
- `mf_push` (function) `include/media_frames.h:49` `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb);` -- Appends a frame mf_admit returned 1 for, taking ownership of argb (w*h*4 bytes).
- `mf_at` (function) `include/media_frames.h:53` `int mf_at(const mf_set *s, int64_t t_us);` -- The frame to show at t_us: the last one with pts <= t_us, the first when t_us precedes all; * -1 when empty.
- `mf_write` (function) `include/media_frames.h:57` `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s);`
- `mf_read` (function) `include/media_frames.h:60` `int mf_read(mf_io_fn rd, void *ctx, mf_set *out);` -- Reads and validates (every frame must pass mf_admit against the frames before it).
- `mf_decode_media` (function) `include/media_frames.h:64` `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out);` -- Decodes the media bytes in a fresh isolated decoder process (media_decoder_spawn), keeping * frames by mf_admit...

## include/mse_player.h
Depends on: `include/mse_wire.h`
Imported by: `gui/bui_window.h`, `src/mse_player.c`
- `msp_new` (function) `include/mse_player.h:24` `msp_hub *msp_new(int audio);` -- page.
- `msp_ref` (function) `include/mse_player.h:25` `msp_hub *msp_ref(msp_hub *h);`
- `msp_stop` (function) `include/mse_player.h:29` `void msp_stop(msp_hub *h);` -- Ends playback for good: no decoder, sound or thread outlives the call and every later request is refused.
- `msp_unref` (function) `include/mse_player.h:31` `void msp_unref(msp_hub *h);` -- Ends playback for good: no decoder, sound or thread outlives the call and every later request is refused.
- `msp_request` (function) `include/mse_player.h:34` `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep);` -- Ends playback for good: no decoder, sound or thread outlives the call and every later request is refused.
- `msp_advance` (function) `include/mse_player.h:37` `int msp_advance(msp_hub *h);` -- Ends playback for good: no decoder, sound or thread outlives the call and every later request is refused.
- `msp_next_ms` (function) `include/mse_player.h:39` `int msp_next_ms(msp_hub *h);` -- Ends playback for good: no decoder, sound or thread outlives the call and every later request is refused.
- `msp_lock_frame` (function) `include/mse_player.h:43` `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px);` -- The picture of the element with this node handle, locked until msp_unlock_frame; NULL (nothing * locked) when it has...
- `msp_unlock_frame` (function) `include/mse_player.h:44` `void msp_unlock_frame(msp_hub *h);`
- `msp_video_size` (function) `include/mse_player.h:46` `int msp_video_size(msp_hub *h, int node, int *w, int *h_px);` -- The picture of the element with this node handle, locked until msp_unlock_frame; NULL (nothing * locked) when it has...
- `msp_size_serial` (function) `include/mse_player.h:48` `unsigned msp_size_serial(msp_hub *h);` -- The picture of the element with this node handle, locked until msp_unlock_frame; NULL (nothing * locked) when it has...

## include/mse_store.h
Imported by: `fuzz/fuzz_fmp4.c`, `include/mse_wire.h`, `src/mse_store.c`, `tests/test_mse.c`
- `mst_open` (function) `include/mse_store.h:49` `void mst_open(mst_store *s, size_t max_bytes);`
- `mst_close` (function) `include/mse_store.h:50` `void mst_close(mst_store *s);`
- `mst_remove` (function) `include/mse_store.h:59` `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us);` -- Copies a media segment in.
- `mst_find` (function) `include/mse_store.h:63` `long mst_find(const mst_store *s, int64_t t_us);` -- Index of the segment presenting t, or of the first one starting within MST_GAP_US after it; * -1 when nothing does.
- `mst_ranges` (function) `include/mse_store.h:65` `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max);` -- Index of the segment presenting t, or of the first one starting within MST_GAP_US after it; * -1 when nothing does....

## include/mse_wire.h
Depends on: `include/mse_store.h`
Imported by: `fuzz/fuzz_mse_wire.c`, `include/js_mse.h`, `include/mse_player.h`, `include/tab.h`, `src/mse_wire.c`, `tests/test_mse.c`
- `mw_req_ok` (function) `include/mse_wire.h:67` `int mw_req_ok(const mw_req *q);` -- #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1...
- `mw_write_req` (function) `include/mse_wire.h:69` `int mw_write_req(mw_io w, void *ctx, const mw_req *q);` -- typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t...
- `mw_read_req` (function) `include/mse_wire.h:70` `int mw_read_req(mw_io r, void *ctx, mw_req *q);`
- `mw_write_rep` (function) `include/mse_wire.h:71` `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p);`
- `mw_read_rep` (function) `include/mse_wire.h:72` `int mw_read_rep(mw_io r, void *ctx, mw_rep *p);`

## include/msg_port.h
Imported by: `fuzz/fuzz_msg_port.c`, `gui/bui_window.h`, `src/msg_port.c`, `tests/test_frame_host.c`, `tests/test_msg_port.c`
- `mp_init` (function) `include/msg_port.h:30` `void mp_init(mp_table *t);`
- `mp_transfer` (function) `include/msg_port.h:34` `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side);` -- End `side` of channel gid moves from window `from` to window `to` (registers a new channel whose * other end stays...
- `mp_route` (function) `include/msg_port.h:37` `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest);` -- End `side` of channel gid moves from window `from` to window `to` (registers a new channel whose * other end stays...
- `mp_close` (function) `include/msg_port.h:40` `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side);` -- End `side` of channel gid moves from window `from` to window `to` (registers a new channel whose * other end stays...
- `mp_gone` (function) `include/msg_port.h:43` `void mp_gone(mp_table *t, uint32_t uid);` -- End `side` of channel gid moves from window `from` to window `to` (registers a new channel whose * other end stays...
- `mp_parse` (function) `include/msg_port.h:48` `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap);` -- Parses "gid:side,gid:side" (n bytes, may be empty) into out.

## include/nav_token.h
Imported by: `fuzz/fuzz_nav_token.c`, `gui/bui_window.h`, `src/nav_token.c`, `tests/test_nav_token.c`
- `nt_new` (function) `include/nav_token.h:20` `nt_token *nt_new(void);`
- `nt_ref` (function) `include/nav_token.h:21` `nt_token *nt_ref(nt_token *t);`
- `nt_unref` (function) `include/nav_token.h:22` `void nt_unref(nt_token **t);`
- `nt_cancel` (function) `include/nav_token.h:23` `void nt_cancel(nt_token *t);`
- `nt_cancelled` (function) `include/nav_token.h:24` `int nt_cancelled(const nt_token *t);`
- `nt_set_foreground` (function) `include/nav_token.h:25` `void nt_set_foreground(nt_token *t, int on);`
- `nt_foreground` (function) `include/nav_token.h:26` `int nt_foreground(const nt_token *t);`
- `nt_id` (function) `include/nav_token.h:27` `uint64_t nt_id(const nt_token *t);`

## include/net_guard.h
Imported by: `fuzz/fuzz_net_guard.c`, `src/net_guard.c`, `src/secure_fetch.c`, `tests/test_net_guard.c`
- `ng_addr_is_private` (function) `include/net_guard.h:38` `int ng_addr_is_private(int family, const unsigned char *addr, size_t len);` -- 1 when the address is not globally routable (loopback, RFC 1918, link-local, CGNAT, documentation, multicast...
- `ng_text_is_private` (function) `include/net_guard.h:42` `int ng_text_is_private(const char *ip_text);` -- As ng_addr_is_private over a textual IPv4/IPv6 address (optionally bracketed).
- `ng_host_is_ip` (function) `include/net_guard.h:46` `int ng_host_is_ip(const char *host);` -- 1 when host is an IPv4/IPv6 literal (optionally bracketed), 0 for a name or NULL.
- `ng_host_is_local` (function) `include/net_guard.h:50` `int ng_host_is_local(const char *host);` -- 1 when host names this machine or a private address without resolving anything: * "localhost", any "*.localhost", or...

## include/net_realm.h
Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/net_realm.c`, `tests/test_net_realm.c`
- `NR_ROUTE_BLOCKED` (function) `include/net_realm.h:57` `* NR_ROUTE_BLOCKED (fail closed: never route what cannot be classified). A realm * whose proxy is not enabled =>...`
- `address` (function) `include/net_realm.h:62` `* and encrypts by its address (the I2P destination / onion key), so http over it is * not a downgrade. Currently...`
- `nr_realm_allows_http` (function) `include/net_realm.h:66` `int nr_realm_allows_http(nr_realm r);` -- 1 iff plain http:// is acceptable for this realm.
- `nr_realm_name` (function) `include/net_realm.h:69` `const char *nr_realm_name(nr_realm r);` -- 1 iff plain http:// is acceptable for this realm.
- `nr_route_name` (function) `include/net_realm.h:70` `const char *nr_route_name(nr_route r);`

## include/os_sandbox.h
Imported by: `src/gpu_proc.c`, `src/media_decoder.c`, `src/os_sandbox.c`, `src/renderer.c`, `src/tab_internal.h`, `tests/test_os_sandbox.c`
- `flags` (function) `include/os_sandbox.h:40` `* permission also depends on the protection flags (see os_prot_allowed / W^X). */ int os_policy_allows(long syscall_nr);`
- `os_policy_size` (function) `include/os_sandbox.h:44` `size_t os_policy_size(void);` -- Nonzero iff syscall_nr is on the strict allowlist (mirrors the BPF program).
- `os_prot_allowed` (function) `include/os_sandbox.h:53` `int os_prot_allowed(long syscall_nr, unsigned long prot);` -- Pure mirror of the BPF program's EFFECTIVE decision for memory syscalls (W^X).
- `denied` (function) `include/os_sandbox.h:60` `* request PROT_EXEC are denied (see os_prot_allowed). * Returns OS_ERR_UNSUPPORTED on platforms without seccomp-bpf...`
- `os_decoder_soft_denies` (function) `include/os_sandbox.h:69` `int os_decoder_soft_denies(long syscall_nr);`
- `os_helper_denies` (function) `include/os_sandbox.h:92` `int os_helper_denies(long syscall_nr);` -- -- Helper processes that load a vendor library (the GPU driver; spec/os_sandbox.md). --- A denylist, not an...
- `namespace` (function) `include/os_sandbox.h:98` `* namespace (the unprivileged enabler), network (the worker never needs the * network -- the parent fetches and...`
- `os_namespace_flags` (function) `include/os_sandbox.h:104` `int os_namespace_flags(void);` -- The set of CLONE_* namespace flags the worker isolates into: a new user namespace (the unprivileged enabler)...
- `os_landlock_abi` (function) `include/os_sandbox.h:137` `int os_landlock_abi(void);` -- /* What a Landlock rule permits at/below a path. typedef enum os_fs_access { OS_FS_NONE       = 0, /* no access (not...
- `rights` (function) `include/os_sandbox.h:142` `* rights (read/write/execute/truncate/ioctl on a device). Irreversible. Must be called BEFORE os_harden * (it uses...`

## include/page_load.h
Depends on: `include/tab.h`
Imported by: `gui/bui_window.h`, `src/page_load.c`, `tests/test_page_load.c`
- `pgl_css_free` (function) `include/page_load.h:24` `void pgl_css_free(pgl_css *c);`
- `pgl_run` (function) `include/page_load.h:48` `void pgl_run(pgl_load *l);`
- `scan` (function) `include/page_load.h:54` `* there is nothing to scan (css and fetch_ctx are then released too). */ pgl_fonts *pgl_fonts_new(pgl_css *css...`
- `pgl_fonts_run` (function) `include/page_load.h:57` `void pgl_fonts_run(pgl_fonts *f);`
- `pgl_fonts_apply` (function) `include/page_load.h:58` `int pgl_fonts_apply(pgl_fonts *f);` -- Takes *css (emptied) and copies html and url. free_ctx releases fetch_ctx.
- `pgl_fonts_url` (function) `include/page_load.h:59` `const char *pgl_fonts_url(const pgl_fonts *f);` -- Takes *css (emptied) and copies html and url. free_ctx releases fetch_ctx.
- `pgl_fonts_free` (function) `include/page_load.h:60` `void pgl_fonts_free(pgl_fonts *f);` -- Takes *css (emptied) and copies html and url. free_ctx releases fetch_ctx.

## include/page_menu.h
Depends on: `include/ext_menu.h`
Imported by: `gui/bui_pagemenu.c`, `src/page_menu.c`, `tests/test_page_menu.c`
- `pm_build` (function) `include/page_menu.h:51` `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap);` -- typedef struct pm_ext { int ext; const char *name; const xu_row *rows; size_t n; } pm_ext; typedef struct pm_row {...
- `pm_place` (function) `include/page_menu.h:54` `void pm_place(double px, double py, double w, const pm_row *rows, size_t n, double bx, double by, double bw, double...` -- pm_action action; char      label[XU_LABEL_MAX]; const char *keys;                   /* its shortcut, or "" int...
- `pm_row_y` (function) `include/page_menu.h:58` `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i);` -- int       ext;                      /* PM_EXTENSION: whose, char      id[XU_ID_MAX];            /* ...and which item...
- `pm_row_at` (function) `include/page_menu.h:59` `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y);`
- `pm_takes` (function) `include/page_menu.h:60` `int pm_takes(const pm_row *r);`
- `pm_step` (function) `include/page_menu.h:61` `int pm_step(const pm_row *rows, size_t n, int from, int dir);`

## include/page_view.h
Depends on: `include/css.h`, `include/data_refs.h`, `include/dom.h`, `include/html_parse.h`
Imported by: `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_dom_debug.c`, `fuzz/fuzz_page_view.c`, `include/box_tree.h`, `include/frame_host.h`, `include/render_doc.h`, `include/tab.h`, `include/video_pick.h`, `src/dom_debug.c`, `src/freedom.c`, `src/page_view_internal.h`, `src/pv_canvas.c`, `src/pv_links.c`, `src/tab_internal.h`, `tests/test_box_tree.c`, `tests/test_dom_debug.c`, `tests/test_js_adopt.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`
- `container` (function) `include/page_view.h:280` `* cont_id groups runs of one container (-1 = none);`
- `bx_display` (function) `include/page_view.h:281` `* bx_display (flex/grid);`
- `order` (function) `include/page_view.h:345` `* groups the runs of ONE floated element in document order (-1 = not in a float);`
- `itself` (function) `include/page_view.h:409` `* by itself (bx_width_cap2);`
- `box` (function) `include/page_view.h:540` `* middle of this box (HTML 15.3.13);`
- `CSS_LEN_UNSET` (function) `include/page_view.h:641` `* CSS_LEN_UNSET (unset) / CSS_LEN_AUTO. z_index is signed, or CSS_LEN_UNSET. v1 * paints only position:relative (an...`
- `scale` (function) `include/page_view.h:716` `* scale(1)) and rotate in whole degrees (transform_rotate);`
- `tree` (function) `include/page_view.h:761` `* box tree (a mask covers its whole subtree);`
- `declare` (function) `include/page_view.h:987` `* margin the author did not declare (px or %), 0 on a declared side (the body's * own box, or nothing for 0, owns...`
- `nonzero` (function) `include/page_view.h:999` `* when nonzero (JS allowed for this page) the <noscript> subtree is suppressed. */ pv_status pv_build_ex(const...`
- `resolved` (function) `include/page_view.h:1006` `* author CSS is still resolved (the presentation layer decides whether to apply it). * pv_build_ex is pv_build_full...`
- `policy` (function) `include/page_view.h:1014` `* TRUSTED parent under full network policy (spec/tab.md §8) -- page_view stays * pure and never fetches. The...`
- `pv_computed_new` (function) `include/page_view.h:1092` `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len...`
- `pv_computed_new_cached` (function) `include/page_view.h:1095` `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark, const char *extern_css, size_t...` -- getComputedStyle bridge (spec/js_computed_style.md).
- `pv_computed_get` (function) `include/page_view.h:1103` `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st, double *font_px, int *inherited_color...` -- Resolves native_el (a dom_native_node pointer of the SAME document) into *st; when non-NULL, *font_px receives its...
- `pv_computed_var` (function) `include/page_view.h:1108` `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap);` -- The computed value of the custom property `name` ("--x") of native_el, var() substituted.
- `pv_computed_free` (function) `include/page_view.h:1110` `void pv_computed_free(pv_computed *pc);`
- `cause` (function) `include/page_view.h:1114` `* cause (spec/css_drops.md). Builds no view and changes nothing -- it exists so * "what is this page's CSS losing?"...`
- `pv_new` (function) `include/page_view.h:1126` `pv_view *pv_new(void);` -- Allocates an empty view (used by the IPC deserialiser to rebuild a view on the * receiving side).
- `form` (function) `include/page_view.h:1145` `* form (-1 if none);`
- `pv_set_emphasis` (function) `include/page_view.h:1177` `void pv_set_emphasis(pv_view *v, int bold, int italic);` -- Sets the inline emphasis flags (bold from <b>/<strong>/<th>, italic from <i>/<em>) on the most recently appended run.
- `default` (function) `include/page_view.h:1182` `* structure is carried by default (not gated by caps.css). */ void pv_set_indent(pv_view *v, int indent);`
- `pv_set_color` (function) `include/page_view.h:1185` `void pv_set_color(pv_view *v, int fg_rgb);`
- `pv_set_bgcolor` (function) `include/page_view.h:1192` `void pv_set_bgcolor(pv_view *v, int bg_rgb);` -- Sets the author background-color (packed 0xRRGGBB, or -1 for none) on the most recently appended run.
- `pv_set_text_style` (function) `include/page_view.h:1201` `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` -- Sets the author text presentation (text_align as a css_align, font_scale as a font-size percent or 0, font_abs as 1...
- `pv_text_ext_reset` (function) `include/page_view.h:1272` `void pv_text_ext_reset(pv_text_ext *e);` -- Gradient text (2026-07-19). text_fill: -webkit-text-fill-color from the nearest ancestor that sets it (packed /...
- `ancestors` (function) `include/page_view.h:1277` `* itself by walking its ancestors (css_visibility, 0 = unset). * * An explicit value on the run WINS over the box...`
- `pv_set_text_ext` (function) `include/page_view.h:1287` `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);`
- `pv_set_grad_text` (function) `include/page_view.h:1293` `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4);` -- Sets the gradient-text fill (grad_text_*) verbatim on the most recently appended run. n < 2 is a no-op (no gradient).
- `run` (function) `include/page_view.h:1296` `* run (cont_id, the bx_display, the parsed gap/justify/cols, plus flex-wrap/ * row-gap/align-items). No-op on an...`
- `pv_set_row_span` (function) `include/page_view.h:1309` `void pv_set_row_span(pv_view *v, int row_span);` -- Sets the container's grid track sizes and this run's ITEM column span on the most recently appended run...
- `pv_set_grid_area` (function) `include/page_view.h:1313` `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` -- Sets the last run's RESOLVED named-grid cell (-1, -1 = auto-placed).
- `pv_set_grid_rows` (function) `include/page_view.h:1314` `void pv_set_grid_rows(pv_view *v, int grid_rows);`
- `pv_set_ua_tag` (function) `include/page_view.h:1319` `void pv_set_ua_tag(pv_view *v, int ua_tag);` -- Sets the last run's ua_tag (a bx_ua_tag code: the user-agent box identity of its nearest block-level ancestor).
- `pv_set_cont_box` (function) `include/page_view.h:1323` `void pv_set_cont_box(pv_view *v, int cont_box_id);` -- Sets the last run's cont_box_id (the box enclosing its container's items; -1 = * none).
- `pv_set_grid` (function) `include/page_view.h:1324` `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);`
- `pv_set_flex` (function) `include/page_view.h:1332` `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` -- Stage 3: sets the flex per-item values on the most recently appended run — the ITEM's resolved grow/shrink (x100, -1...
- `pv_set_flex_mauto` (function) `include/page_view.h:1335` `void pv_set_flex_mauto(pv_view *v, int mauto);` -- Stage 3: sets the flex per-item values on the most recently appended run — the ITEM's resolved grow/shrink (x100, -1...
- `pv_set_cont_item` (function) `include/page_view.h:1339` `void pv_set_cont_item(pv_view *v, int cont_item);` -- Sets the container-item ordinal on the most recently appended run (-1 = none). * No-op on an empty or NULL view; the...
- `pv_set_float_w` (function) `include/page_view.h:1350` `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` -- Stamps the float founder's own declared width halves (pv_run.float_w) on the * most recently appended run.
- `pv_set_float` (function) `include/page_view.h:1353` `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...`
- `pv_set_box` (function) `include/page_view.h:1363` `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` -- Sets the author box model on the most recently appended run (left/right insets, width cap, centered flag, and...
- `pv_set_box_pct` (function) `include/page_view.h:1369` `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` -- Sets the symbolic percentage width cap (per-mille, 0 = none; Hito 32) on the most recently appended run.
- `pv_set_box_maxw` (function) `include/page_view.h:1374` `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` -- Sets the max-width cap (px half, 0 = none; per-mille half, 0 = none) on the most * recently appended run.
- `pv_set_node_id` (function) `include/page_view.h:1379` `void pv_set_node_id(pv_view *v, dom_node_id node_id);` -- Keystone (Stage 0) setter for the most recently appended run: the dom_node_id of the source element.
- `pv_set_block_id` (function) `include/page_view.h:1384` `void pv_set_block_id(pv_view *v, int block_id);` -- Box engine (Hito 23b-8) setter for the most recently appended run: the block_id of the box-carrying block it belongs...
- `pv_set_own_box` (function) `include/page_view.h:1388` `void pv_set_own_box(pv_view *v, int box_id);` -- Records the replaced element's own box def index on the last appended run.
- `pv_set_oof` (function) `include/page_view.h:1392` `void pv_set_oof(pv_view *v, int oof);` -- Records out-of-flow subtree membership on the last appended run (see * pv_run.oof_subtree).
- `pv_set_justify_self` (function) `include/page_view.h:1395` `void pv_set_justify_self(pv_view *v, int justify_self);` -- Records out-of-flow subtree membership on the last appended run (see * pv_run.oof_subtree).
- `pv_set_block_node` (function) `include/page_view.h:1398` `void pv_set_block_node(pv_view *v, dom_node_id id);` -- Records out-of-flow subtree membership on the last appended run (see * pv_run.oof_subtree).
- `pv_set_br_line` (function) `include/page_view.h:1410` `void pv_set_br_line(pv_view *v, int br_line);` -- Sets the last appended run's PV_BR_* flags (see pv_run.br_line); other bits * are dropped.
- `pv_ua_control_def` (function) `include/page_view.h:1420` `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out);` -- The box the user agent's sheet alone gives a form control of this type: no value of the author's * (what a page...
- `pv_cont_count` (function) `include/page_view.h:1428` `size_t pv_cont_count(const pv_view *v);` -- pv_cont_count is v->ncont (0 when v is NULL); pv_cont_at returns conts[i] * (i == a cont_id) or NULL when out of...
- `pv_cont_at` (function) `include/page_view.h:1429` `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i);`
- `pv_set_input_checked` (function) `include/page_view.h:1433` `void pv_set_input_checked(pv_view *v, int checked);` -- Sets the input's checked state (-1 n/a, 0 unchecked, 1 checked) on the most * recently appended run.
- `pv_set_input_extent` (function) `include/page_view.h:1437` `void pv_set_input_extent(pv_view *v, int cols, int rows);` -- Sets the input's checked state (-1 n/a, 0 unchecked, 1 checked) on the most * recently appended run.
- `pv_set_input_placeholder` (function) `include/page_view.h:1438` `void pv_set_input_placeholder(pv_view *v, int ph_color);`
- `pv_svg_append_root_attrs` (function) `include/page_view.h:1444` `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` -- Appends attrs (e.g.
- `pv_placeholder_color` (function) `include/page_view.h:1447` `int pv_placeholder_color(const css_style *ph);` -- Appends attrs (e.g.
- `pv_set_input_select_opts` (function) `include/page_view.h:1451` `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` -- Sets the <select> options string ("opt||label||opt||label") on the most recently * appended run, taking an owned copy.
- `pv_free` (function) `include/page_view.h:1454` `void pv_free(pv_view *v);` -- Sets the <select> options string ("opt||label||opt||label") on the most recently * appended run, taking an owned copy.
- `pv_count` (function) `include/page_view.h:1457` `size_t pv_count(const pv_view *v);` -- Sets the <select> options string ("opt||label||opt||label") on the most recently * appended run, taking an owned copy.
- `pv_at` (function) `include/page_view.h:1458` `const pv_run *pv_at(const pv_view *v, size_t i);`
- `pv_box_count` (function) `include/page_view.h:1462` `size_t pv_box_count(const pv_view *v);` -- Box tree accessors (Step D). pv_box_count is the number of box definitions; * pv_box_at returns boxes[i] (i == a...
- `pv_box_at` (function) `include/page_view.h:1463` `const pv_box_def *pv_box_at(const pv_view *v, size_t i);`
- `img_h` (function) `include/page_view.h:1472` `* img_h (a px height, or -1 unset) is above the base. */ #define PV_SVG_H_PCT_BASE (-1000000) #define...`
- `pv_links_add` (function) `include/page_view.h:1485` `int pv_links_add(pv_links *l, dom_node_id node, int32_t href);` -- PV_SVG_H_PCT_BASE - per-mille, so the layout resolves it against the box it lays out in.
- `pv_links_find` (function) `include/page_view.h:1487` `const char *pv_links_find(const pv_links *l, dom_node_id node);` -- #define PV_SVG_H_PCT_BASE (-1000000) #define PV_SVG_H_PCT_MAX  100000      /* 10000 %: past it the marker would not...
- `pv_links_copy` (function) `include/page_view.h:1488` `int pv_links_copy(pv_links *dst, const pv_links *src);`
- `pv_links_clear` (function) `include/page_view.h:1489` `void pv_links_clear(pv_links *l);`
- `pv_canvas_find` (function) `include/page_view.h:1507` `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node);`
- `pv_canvas_count` (function) `include/page_view.h:1508` `size_t pv_canvas_count(const pv_view *v);`
- `pv_canvas_at` (function) `include/page_view.h:1509` `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i);`
- `pv_canvas_clear` (function) `include/page_view.h:1510` `void pv_canvas_clear(pv_view *v);`
- `pv_canvas_src_node` (function) `include/page_view.h:1512` `int32_t pv_canvas_src_node(const char *src);` -- Attaches a copy of a canvas bitmap (src/pv_canvas.c).

## include/pdf_export.h
Imported by: `fuzz/fuzz_pdf_export.c`, `gui/bui_window.h`, `src/download.c`, `src/pdf_export.c`, `tests/test_pdf_export.c`
- `fallback` (function) `include/pdf_export.h:46` `* fallback (PE_ERR_OVERFLOW, out left empty). title == NULL is treated as empty. * Does NOT append the extension...`
- `trusted` (function) `include/pdf_export.h:51` `* dir is trusted (chosen by the app from XDG/$HOME);`
- `literal` (function) `include/pdf_export.h:52` `* trusted literal (e.g. PE_EXT / PE_EXT_PNG);`
- `pe_paginate` (function) `include/pdf_export.h:70` `size_t pe_paginate(const double *tops, const double *heights, size_t n, double page_h, int *out_page, double...` -- Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h...

## include/perf_trace.h
Imported by: `src/freedom.c`, `src/perf_trace.c`, `tests/test_perf_trace.c`
- `pt_init` (function) `include/perf_trace.h:46` `void pt_init(pt_trace *t);` -- #define PT_MAX_SAMPLES 256 typedef struct pt_stage_stats { uint64_t samples[PT_MAX_SAMPLES]; size_t   fill;   /*...
- `pt_elapsed_us` (function) `include/perf_trace.h:50` `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us);` -- end_us - start_us with an anti-underflow guard: end < start yields 0 * instead of wrapping to a huge uint64_t.
- `pt_record` (function) `include/perf_trace.h:54` `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us);` -- Record one sample (microseconds) for the given stage.
- `pt_count` (function) `include/perf_trace.h:57` `size_t pt_count(const pt_trace *t, pt_stage stage);` -- Record one sample (microseconds) for the given stage.
- `pt_last_us` (function) `include/perf_trace.h:60` `uint64_t pt_last_us(const pt_trace *t, pt_stage stage);` -- Record one sample (microseconds) for the given stage.
- `pt_min_us` (function) `include/perf_trace.h:63` `uint64_t pt_min_us(const pt_trace *t, pt_stage stage);` -- Record one sample (microseconds) for the given stage.
- `pt_max_us` (function) `include/perf_trace.h:64` `uint64_t pt_max_us(const pt_trace *t, pt_stage stage);`
- `pt_median_us` (function) `include/perf_trace.h:65` `uint64_t pt_median_us(const pt_trace *t, pt_stage stage);`
- `pt_stage_name` (function) `include/perf_trace.h:69` `const char *pt_stage_name(pt_stage stage);` -- Short lowercase stage name ("fetch".."shape"); "unknown" if out of range. * Static string, never NULL.
- `pt_format` (function) `include/perf_trace.h:76` `size_t pt_format(const pt_trace *t, char *buf, size_t cap);` -- Deterministic dump, one line per stage with count > 0, enum order: stage=<name> n=<total> last_us=<n> min_us=<n>...

## include/popup_link.h
Imported by: `fuzz/fuzz_popup_link.c`, `gui/bui_window.h`, `src/popup_link.c`, `tests/test_popup_link.c`
- `pl_init` (function) `include/popup_link.h:32` `void pl_init(pl_table *t);`
- `pl_link` (function) `include/popup_link.h:36` `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token);` -- Records that opener_uid opened popup_uid as `token`.
- `pl_opener_of` (function) `include/popup_link.h:39` `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token);` -- Records that opener_uid opened popup_uid as `token`.
- `pl_popup_of` (function) `include/popup_link.h:42` `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token);` -- Records that opener_uid opened popup_uid as `token`.
- `pl_route` (function) `include/popup_link.h:46` `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t cap);` -- Routes a message from from_uid. id == 0: to its opener, rel "w<token>". id > 0: to its popup * `id`, rel "o".
- `pl_gone` (function) `include/popup_link.h:51` `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap);` -- Tab uid is gone: removes every link it is part of and writes up to cap notifications (openers learn their popup...

## include/pq_seal.h
Depends on: `include/local_store.h`
Imported by: `src/http_cache.c`, `src/pq_seal.c`, `tests/test_pq_seal.c`
- `pqs_free` (function) `include/pq_seal.h:41` `void pqs_free(pqs_keys *k);`
- `pqs_buf_free` (function) `include/pq_seal.h:51` `void pqs_buf_free(uint8_t *buf, size_t len);` -- DER of the PRIVATE key: secret, the caller seals it before it touches disk. *der is owned * (release with...


Next: [API_p11.md](API_p11.md)
