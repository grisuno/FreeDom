# Symbols (page 10 of 34)
Previous: [SYMBOLS_p9.md](SYMBOLS_p9.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `FREEDOM_JS_DOM_H` | macro | `include/js_dom.h:2` | `#define FREEDOM_JS_DOM_H` |
| `JD_IFRAME_TRACK_MAX` | macro | `include/js_dom.h:40` | `#define JD_IFRAME_TRACK_MAX` |
| `JD_REPL_CSS_MAX` | macro | `include/js_dom.h:92` | `#define JD_REPL_CSS_MAX` |
| `URLs` | function | `include/js_dom.h:253` | `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...` |
| `getComputedStyle` | function | `include/js_dom.h:121` | `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...` |
| `global` | function | `include/js_dom.h:86` | `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...` |
| `is` | function | `include/js_dom.h:158` | `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...` |
| `jd_click_state` | type_alias | `include/js_dom.h:35` | `typedef struct jd_click_state jd_click_state;` |
| `jd_click_state_free` | function | `include/js_dom.h:144` | `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);` |
| `jd_fire_mouse_event` | function | `include/js_dom.h:193` | `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...` |
| `jd_fire_submit_from` | function | `include/js_dom.h:170` | `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);` |
| `jd_flush_custom_elements` | function | `include/js_dom.h:278` | `void jd_flush_custom_elements(js_context *ctx);` |
| `jd_iframe_track` | struct | `include/js_dom.h:41` | `` |
| `jd_install_repl_api` | function | `include/js_dom.h:95` | `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...` |
| `jd_opaque` | struct | `include/js_dom.h:46` | `` |
| `jd_process_iframes` | function | `include/js_dom.h:246` | `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...` |
| `jd_status` | enum | `include/js_dom.h:25` | `` |
| `jd_video_from_scripts` | function | `include/js_dom.h:267` | `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...` |
| `opaque` | function | `include/js_dom.h:79` | `* the engine runtime opaque (unreachable from script);` |
| `out_status` | function | `include/js_dom.h:204` | `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...` |
| `place` | function | `include/js_dom.h:100` | `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...` |
| `preventDefault` | function | `include/js_dom.h:163` | `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...` |
| `processed` | type_alias | `include/js_dom.h:41` | `typedef struct jd_iframe_track { dom_node_id processed[JD_IFRAME_TRACK_MAX];` |
| `run` | function | `include/js_dom.h:153` | `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...` |
| `FREEDOM_JS_ENV_H` | macro | `include/js_env.h:2` | `#define FREEDOM_JS_ENV_H` |
| `JE_READBACK_EXACT` | macro | `include/js_env.h:59` | `#define JE_READBACK_EXACT` |
| `je_status` | enum | `include/js_env.h:27` | `` |
| `poisoned` | function | `include/js_env.h:49` | `* readback is poisoned (deterministic within an origin, unlinkable across * sessions and across origins) to defeat...` |
| `FREEDOM_JS_EVENT_MODEL_H` | macro | `include/js_event_model.h:3` | `#define FREEDOM_JS_EVENT_MODEL_H` |
| `jev_install` | function | `include/js_event_model.h:10` | `int jev_install(js_context *ctx);` |
| `AbortController` | function | `include/js_event_target.h:10` | `* AbortController (spec/js_event_target.md). */ #include "js_sandbox.h" /* After jev_install, before the DOM shims...` |
| `FREEDOM_JS_EVENT_TARGET_H` | macro | `include/js_event_target.h:2` | `#define FREEDOM_JS_EVENT_TARGET_H` |
| `FREEDOM_JS_EXT_H` | macro | `include/js_ext.h:2` | `#define FREEDOM_JS_EXT_H` |
| `JX_MAX_DELIVER` | macro | `include/js_ext.h:22` | `#define JX_MAX_DELIVER` |
| `JX_MAX_LISTEN` | macro | `include/js_ext.h:24` | `#define JX_MAX_LISTEN` |
| `JX_MAX_MSG` | macro | `include/js_ext.h:25` | `#define JX_MAX_MSG` |
| `JX_MAX_PENDING` | macro | `include/js_ext.h:21` | `#define JX_MAX_PENDING` |
| `JX_MAX_PENDING_BYTES` | macro | `include/js_ext.h:23` | `#define JX_MAX_PENDING_BYTES` |
| `JX_MAX_QUEUE` | macro | `include/js_ext.h:19` | `#define JX_MAX_QUEUE` |
| `JX_MAX_QUEUE_BYTES` | macro | `include/js_ext.h:20` | `#define JX_MAX_QUEUE_BYTES` |
| `JX_NAME_LEN` | macro | `include/js_ext.h:18` | `#define JX_NAME_LEN` |
| `ch` | function | `include/js_ext.h:47` | `* ch(string) queues one message (false past the bounds);` |
| `ext` | type_alias | `include/js_ext.h:28` | `typedef struct jx_msg { uint16_t ext;` |
| `jx_msg` | struct | `include/js_ext.h:29` | `` |
| `jx_msgs_free` | function | `include/js_ext.h:59` | `void jx_msgs_free(jx_msg *m, size_t n);` |
| `jx_port` | type_alias | `include/js_ext.h:26` | `typedef struct jx_port jx_port;` |
| `jx_port_deliver` | function | `include/js_ext.h:63` | `int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len);` |
| `jx_port_free` | function | `include/js_ext.h:42` | `void jx_port_free(jx_port *p);` |
| `jx_port_new` | function | `include/js_ext.h:36` | `jx_port *jx_port_new(js_context *ctx);` |
| `jx_port_push` | function | `include/js_ext.h:54` | `int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len);` |
| `jx_port_seq` | function | `include/js_ext.h:40` | `int32_t jx_port_seq(const jx_port *p);` |
| `jx_port_set_seq` | function | `include/js_ext.h:41` | `void jx_port_set_seq(jx_port *p, int32_t seq);` |
| `jx_port_take` | function | `include/js_ext.h:58` | `size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap);` |
| `FREEDOM_JS_GEOM_H` | macro | `include/js_geom.h:2` | `#define FREEDOM_JS_GEOM_H` |
| `JG_BOX` | macro | `include/js_geom.h:30` | `#define JG_BOX` |
| `JG_COORD_MAX` | macro | `include/js_geom.h:26` | `#define JG_COORD_MAX` |
| `JG_HEADER_N` | macro | `include/js_geom.h:27` | `#define JG_HEADER_N` |
| `JG_MAX_DEPTH` | macro | `include/js_geom.h:25` | `#define JG_MAX_DEPTH` |
| `JG_MAX_RECTS` | macro | `include/js_geom.h:24` | `#define JG_MAX_RECTS` |
| `JG_OOF` | macro | `include/js_geom.h:31` | `#define JG_OOF` |
| `JG_RECT_N` | macro | `include/js_geom.h:28` | `#define JG_RECT_N` |
| `JG_SCROLL` | macro | `include/js_geom.h:32` | `#define JG_SCROLL` |
| `jg_add` | function | `include/js_geom.h:59` | `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);` |
| `jg_add_box` | function | `include/js_geom.h:62` | `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof);` |
| `jg_aggregate` | function | `include/js_geom.h:81` | `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx);` |
| `jg_decode` | function | `include/js_geom.h:93` | `int jg_decode(const int32_t *in, size_t n, jg_table *out);` |
| `jg_encode` | function | `include/js_geom.h:87` | `int jg_encode(const jg_table *t, int32_t *out, size_t cap);` |
| `jg_find` | function | `include/js_geom.h:73` | `const jg_rect *jg_find(const jg_table *t, dom_node_id node);` |
| `jg_finish` | function | `include/js_geom.h:70` | `int jg_finish(jg_table *t);` |
| `jg_free` | function | `include/js_geom.h:54` | `void jg_free(jg_table *t);` |
| `jg_hash` | function | `include/js_geom.h:96` | `uint64_t jg_hash(const jg_table *t);` |
| `jg_init` | function | `include/js_geom.h:51` | `void jg_init(jg_table *t);` |
| `jg_rect` | struct | `include/js_geom.h:34` | `` |
| `jg_scroller` | function | `include/js_geom.h:66` | `void jg_scroller(jg_table *t, size_t i, double top, double max);` |
| `jg_table` | struct | `include/js_geom.h:42` | `` |
| `jg_wire_len` | function | `include/js_geom.h:84` | `size_t jg_wire_len(const jg_table *t);` |
| `node` | type_alias | `include/js_geom.h:33` | `typedef struct jg_rect { dom_node_id node;` |
| `FREEDOM_JS_IDL_H` | macro | `include/js_idl.h:3` | `#define FREEDOM_JS_IDL_H` |
| `jid_finish` | function | `include/js_idl.h:13` | `int jid_finish(js_context *ctx);` |
| `jid_install` | function | `include/js_idl.h:9` | `int jid_install(js_context *ctx);` |
| `FREEDOM_JS_INNER_TEXT_H` | macro | `include/js_inner_text.h:3` | `#define FREEDOM_JS_INNER_TEXT_H` |
| `jit_install` | function | `include/js_inner_text.h:8` | `int jit_install(js_context *ctx);` |
| `FREEDOM_JS_INTL_H` | macro | `include/js_intl.h:6` | `#define FREEDOM_JS_INTL_H` |
| `ji_install` | function | `include/js_intl.h:16` | `int ji_install(js_context *ctx);` |
| `FREEDOM_JS_LINK_H` | macro | `include/js_link.h:2` | `#define FREEDOM_JS_LINK_H` |
| `accepted` | function | `include/js_link.h:20` | `* resource was accepted (load), 0 when refused (error), -1 when the link is gone (no event). */ typedef int...` |
| `jl_fire` | function | `include/js_link.h:32` | `int jl_fire(js_context *ctx, dom_node_id h, int ok);` |
| `jl_start` | function | `include/js_link.h:29` | `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest);` |
| `FREEDOM_JS_LOCATION_H` | macro | `include/js_location.h:2` | `#define FREEDOM_JS_LOCATION_H` |
| `JD_HIST_MAX` | macro | `include/js_location.h:31` | `#define JD_HIST_MAX` |
| `JD_INNER_MAX` | macro | `include/js_location.h:54` | `#define JD_INNER_MAX` |
| `JD_SCROLL_N` | macro | `include/js_location.h:51` | `#define JD_SCROLL_N` |
| `acting` | function | `include/js_location.h:73` | `* The caller MUST gate the raw target with ln_resolve before acting (Zero Trust). */ int...` |
| `jd_pop_state` | function | `include/js_location.h:44` | `int jd_pop_state(js_context *ctx, int index);` |
| `jd_take_history` | function | `include/js_location.h:38` | `char *jd_take_history(js_context *ctx, int *go);` |
| `jd_take_inner_scroll` | function | `include/js_location.h:59` | `size_t jd_take_inner_scroll(js_context *ctx, int32_t *out, size_t cap);` |
| `kind` | function | `include/js_location.h:48` | `* kind (srq_kind), y, behavior (srq_behavior), block (srq_block), element handle. Returns * 1 when one was pending...` |
| `reads` | function | `include/js_location.h:25` | `* reads (NULL => only href is known, the rest fall back to stub defaults). Call after * jd_install, on the page's...` |
| `url` | function | `include/js_location.h:62` | `* pushes url (resolved by the page's own same-origin check, dom.histTarget) as a new * entry of the page's history...` |
| `FREEDOM_JS_MEDIA_H` | macro | `include/js_media.h:2` | `#define FREEDOM_JS_MEDIA_H` |
| `NULL` | function | `include/js_media.h:25` | `* be NULL (drawImage(video) then draws nothing). Call before jn_seal. */ jd_status jm_install(js_context *ctx...` |
| `FREEDOM_JS_MSE_H` | macro | `include/js_mse.h:2` | `#define FREEDOM_JS_MSE_H` |
| `here` | function | `include/js_mse.h:10` | `* into segments here (fmp4) and stored, timed and played by the parent. js_media drives a <video> * whose source is...` |
| `jme_state` | type_alias | `include/js_mse.h:21` | `typedef struct jme_state jme_state;` |
| `jme_state_free` | function | `include/js_mse.h:23` | `void jme_state_free(jme_state *s);` |
| `jme_state_new` | function | `include/js_mse.h:22` | `jme_state *jme_state_new(jme_request_fn fn, void *ctx);` |
| `FREEDOM_JS_NAMED_H` | macro | `include/js_named.h:9` | `#define FREEDOM_JS_NAMED_H` |
| `jnm_install` | function | `include/js_named.h:14` | `int jnm_install(js_context *ctx);` |
| `FREEDOM_JS_NATIVE_H` | macro | `include/js_native.h:12` | `#define FREEDOM_JS_NATIVE_H` |
| `failure` | function | `include/js_native.h:22` | `* engine failure (the page then simply runs with the unsealed surface). */ int jn_seal(js_context *ctx);` |
| `FREEDOM_JS_POLICY_H` | macro | `include/js_policy.h:2` | `#define FREEDOM_JS_POLICY_H` |
| `allowlist` | function | `include/js_policy.h:34` | `* allowlist (e.g. hb_is_allowlisted over js.conf). Fails closed: an unknown mode * yields false. */ bool...` |
| `jsp_mode` | enum | `include/js_policy.h:27` | `` |
| `jsp_mode_str` | function | `include/js_policy.h:64` | `const char *jsp_mode_str(jsp_mode mode);` |
| `jsp_present_trusted` | function | `include/js_policy.h:54` | `bool jsp_present_trusted(int host_allowlisted);` |
| `jsp_trusted` | function | `include/js_policy.h:45` | `bool jsp_trusted(bool js_enabled, int host_allowlisted);` |
| `membership` | function | `include/js_policy.h:16` | `* membership (the allowlist itself is matched by the hostblock module, which * already covers subdomains). No I/O...` |
| `FREEDOM_JS_RANGE_H` | macro | `include/js_range.h:3` | `#define FREEDOM_JS_RANGE_H` |
| `jrg_install` | function | `include/js_range.h:13` | `int jrg_install(js_context *ctx);` |
| `FREEDOM_JS_REFLECT_H` | macro | `include/js_reflect.h:2` | `#define FREEDOM_JS_REFLECT_H` |
| `jrf_install` | function | `include/js_reflect.h:13` | `int jrf_install(js_context *ctx);` |
| `jrf_install_navigator` | function | `include/js_reflect.h:17` | `int jrf_install_navigator(js_context *ctx);` |
| `FREEDOM_JS_SANDBOX_H` | macro | `include/js_sandbox.h:2` | `#define FREEDOM_JS_SANDBOX_H` |
| `JS_DEFAULT_MAX_SOURCE` | macro | `include/js_sandbox.h:66` | `#define JS_DEFAULT_MAX_SOURCE` |
| `JS_DEFAULT_MEM_LIMIT` | macro | `include/js_sandbox.h:67` | `#define JS_DEFAULT_MEM_LIMIT` |
| `JS_DEFAULT_STACK_LIMIT` | macro | `include/js_sandbox.h:70` | `#define JS_DEFAULT_STACK_LIMIT` |
| `JS_DEFAULT_TIME_BUDGET` | macro | `include/js_sandbox.h:71` | `#define JS_DEFAULT_TIME_BUDGET` |
| `JS_LOC_FILE_MAX` | macro | `include/js_sandbox.h:64` | `#define JS_LOC_FILE_MAX` |
| `JS_MAX_STACK_LIMIT` | macro | `include/js_sandbox.h:69` | `#define JS_MAX_STACK_LIMIT` |
| `JS_MIN_STACK_LIMIT` | macro | `include/js_sandbox.h:68` | `#define JS_MIN_STACK_LIMIT` |
| `JS_MODULE_BYTES_MAX` | macro | `include/js_sandbox.h:126` | `#define JS_MODULE_BYTES_MAX` |
| `JS_MODULE_MAX` | macro | `include/js_sandbox.h:125` | `#define JS_MODULE_MAX` |
| `JS_PROFILE_PERIOD_MS` | macro | `include/js_sandbox.h:181` | `#define JS_PROFILE_PERIOD_MS` |
| `JS_REALM_MAX` | macro | `include/js_sandbox.h:231` | `#define JS_REALM_MAX` |
| `JS_REJECT_MAX` | macro | `include/js_sandbox.h:253` | `#define JS_REJECT_MAX` |
| `JS_THROW_SLOTS` | macro | `include/js_sandbox.h:190` | `#define JS_THROW_SLOTS` |
| `JS_WORLD_MAX` | macro | `include/js_sandbox.h:243` | `#define JS_WORLD_MAX` |
| `global` | function | `include/js_sandbox.h:197` | `* Freebug REPL installs: its shim takes them once and deletes them from the global (like * __netLog), because the...` |
| `handle` | function | `include/js_sandbox.h:214` | `* as an opaque handle (so this header stays free of backend types), or NULL. * Valid only while ctx is alive....` |
| `js_context` | type_alias | `include/js_sandbox.h:47` | `typedef struct js_context js_context;` |
| `js_context_free` | function | `include/js_sandbox.h:96` | `void js_context_free(js_context *ctx);` |
| `js_limits` | struct | `include/js_sandbox.h:39` | `` |
| `js_loc_from_stack` | function | `include/js_sandbox.h:161` | `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap, int *line, int *col);` |
| `js_prime_stack_limit` | function | `include/js_sandbox.h:79` | `void js_prime_stack_limit(void);` |
| `js_profile_enable` | function | `include/js_sandbox.h:182` | `void js_profile_enable(js_context *ctx);` |
| `js_profile_report` | function | `include/js_sandbox.h:183` | `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n);` |
| `js_pump_jobs` | function | `include/js_sandbox.h:211` | `int js_pump_jobs(js_context *ctx, int max_jobs);` |
| `js_result` | struct | `include/js_sandbox.h:49` | `` |
| `js_result_free` | function | `include/js_sandbox.h:203` | `void js_result_free(js_result *res);` |
| `js_set_current_script` | function | `include/js_sandbox.h:223` | `void js_set_current_script(js_context *ctx, const char *src, const char *type);` |
| `js_set_module_host` | function | `include/js_sandbox.h:139` | `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve, js_module_fetch_fn fetch, void *host);` |
| `js_set_time_budget` | function | `include/js_sandbox.h:174` | `void js_set_time_budget(js_context *ctx, uint64_t budget_ms);` |
| `js_stack_limit_for` | function | `include/js_sandbox.h:75` | `size_t js_stack_limit_for(size_t soft_stack);` |
| `js_status` | enum | `include/js_sandbox.h:24` | `` |
| `js_task_begin` | function | `include/js_sandbox.h:167` | `void js_task_begin(js_context *ctx);` |
| `js_throws_report` | function | `include/js_sandbox.h:192` | `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);` |
| `js_world_open` | function | `include/js_sandbox.h:245` | `int js_world_open(js_context *ctx, uint32_t key);` |
| `js_world_prepare` | function | `include/js_sandbox.h:244` | `int js_world_prepare(js_context *ctx);` |
| `js_world_share` | function | `include/js_sandbox.h:248` | `int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name);` |
| `loaded` | function | `include/js_sandbox.h:134` | `* NULL when it cannot be loaded (policy refusal, network error, not JavaScript). */ typedef char...` |
| `max_source_bytes` | type_alias | `include/js_sandbox.h:39` | `typedef struct js_limits { size_t max_source_bytes;` |
| `out` | function | `include/js_sandbox.h:179` | `* into out (NUL-terminated, truncated at cap);` |
| `silently` | function | `include/js_sandbox.h:187` | `* fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows * its real first...` |
| `status` | type_alias | `include/js_sandbox.h:48` | `typedef struct js_result { js_status status;` |
| `FREEDOM_JS_TEXT_H` | macro | `include/js_text.h:3` | `#define FREEDOM_JS_TEXT_H` |
| `jtx_install` | function | `include/js_text.h:8` | `int jtx_install(js_context *ctx);` |
| `FREEDOM_JS_TRUSTED_H` | macro | `include/js_trusted.h:2` | `#define FREEDOM_JS_TRUSTED_H` |
| `JT_WS_MAX` | macro | `include/js_trusted.h:51` | `#define JT_WS_MAX` |
| `JT_WS_MAX_BYTES` | macro | `include/js_trusted.h:53` | `#define JT_WS_MAX_BYTES` |
| `JT_WS_MAX_OPS` | macro | `include/js_trusted.h:52` | `#define JT_WS_MAX_OPS` |
| `jt_take_opens` | function | `include/js_trusted.h:47` | `char *jt_take_opens(js_context *ctx);` |
| `jt_take_storage` | function | `include/js_trusted.h:131` | `int jt_take_storage(js_context *ctx, char **out, size_t *len);` |
| `jt_take_ws` | function | `include/js_trusted.h:113` | `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);` |
| `jt_ws_event` | function | `include/js_trusted.h:119` | `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);` |
| `jt_ws_event_kind` | enum | `include/js_trusted.h:84` | `` |
| `jt_ws_kind` | enum | `include/js_trusted.h:55` | `` |
| `jt_ws_op` | struct | `include/js_trusted.h:77` | `` |
| `jt_ws_ops_free` | function | `include/js_trusted.h:114` | `void jt_ws_ops_free(jt_ws_op *ops, size_t n);` |
| `kind` | type_alias | `include/js_trusted.h:76` | `typedef struct jt_ws_op { int kind;` |
| `null` | function | `include/js_trusted.h:24` | `* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up...` |
| `parent` | function | `include/js_trusted.h:107` | `* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);` |
| `realm` | function | `include/js_trusted.h:134` | `* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and...` |
| `scripts` | function | `include/js_trusted.h:42` | `* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status...` |
| `FREEDOM_JS_URL_H` | macro | `include/js_url.h:3` | `#define FREEDOM_JS_URL_H` |
| `ju_install` | function | `include/js_url.h:8` | `int ju_install(js_context *ctx);` |
| `FREEDOM_JS_WASM_H` | macro | `include/js_wasm.h:2` | `#define FREEDOM_JS_WASM_H` |
| `page` | function | `include/js_wasm.h:12` | `* Installed for a trusted page (allow.conf AND js.conf) only, before the page's scripts. */ /* Installs...` |
| `FREEDOM_JS_WEBAUTHN_H` | macro | `include/js_webauthn.h:3` | `#define FREEDOM_JS_WEBAUTHN_H` |
| `jwa_install` | function | `include/js_webauthn.h:13` | `int jwa_install(js_context *ctx);` |
| `FREEDOM_JS_WEBGL_H` | macro | `include/js_webgl.h:2` | `#define FREEDOM_JS_WEBGL_H` |
| `FREEDOM_JSON_LITE_H` | macro | `include/json_lite.h:2` | `#define FREEDOM_JSON_LITE_H` |
| `JSL_COMMENTS` | macro | `include/json_lite.h:28` | `#define JSL_COMMENTS` |
| `JSL_LARGE` | macro | `include/json_lite.h:29` | `#define JSL_LARGE` |
| `JSL_MAX_DEPTH` | macro | `include/json_lite.h:21` | `#define JSL_MAX_DEPTH` |
| `JSL_MAX_NODES` | macro | `include/json_lite.h:19` | `#define JSL_MAX_NODES` |
| `JSL_MAX_NODES_LARGE` | macro | `include/json_lite.h:20` | `#define JSL_MAX_NODES_LARGE` |
| `JSL_MAX_TEXT` | macro | `include/json_lite.h:18` | `#define JSL_MAX_TEXT` |
| `expression` | function | `include/json_lite.h:74` | `* escaped so the text is also a valid JavaScript expression (U+2028/2029 escaped, '<' * escaped as <). NULL on OOM...` |
| `jsl_at` | function | `include/json_lite.h:53` | `int jsl_at(const jsl_doc *d, int node, size_t i);` |
| `jsl_doc` | type_alias | `include/json_lite.h:30` | `typedef struct jsl_doc jsl_doc;` |
| `jsl_first` | function | `include/json_lite.h:57` | `int jsl_first(const jsl_doc *d, int node);` |
| `jsl_free` | function | `include/json_lite.h:83` | `void jsl_free(jsl_doc *d);` |
| `jsl_get` | function | `include/json_lite.h:68` | `int jsl_get(const jsl_doc *d, int node, const char *key);` |
| `jsl_get_str` | function | `include/json_lite.h:71` | `const char *jsl_get_str(const jsl_doc *d, int node, const char *key);` |
| `jsl_key_at` | function | `include/json_lite.h:61` | `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len);` |
| `jsl_key_of` | function | `include/json_lite.h:65` | `const char *jsl_key_of(const jsl_doc *d, int child, size_t *len);` |
| `jsl_len` | function | `include/json_lite.h:50` | `size_t jsl_len(const jsl_doc *d, int node);` |
| `jsl_next` | function | `include/json_lite.h:58` | `int jsl_next(const jsl_doc *d, int child);` |
| `jsl_num` | function | `include/json_lite.h:47` | `double jsl_num(const jsl_doc *d, int node);` |
| `jsl_parse` | function | `include/json_lite.h:35` | `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags);` |
| `jsl_quote` | function | `include/json_lite.h:80` | `char *jsl_quote(const char *s, size_t n, size_t *len);` |
| `jsl_root` | function | `include/json_lite.h:38` | `int jsl_root(const jsl_doc *d);` |
| `jsl_str` | function | `include/json_lite.h:44` | `const char *jsl_str(const jsl_doc *d, int node, size_t *len);` |
| `FREEDOM_LAZY_LOAD_H` | macro | `include/lazy_load.h:2` | `#define FREEDOM_LAZY_LOAD_H` |
| `LINE_BREAK_H` | macro | `include/line_break.h:6` | `#define LINE_BREAK_H` |
| `lbk_between` | function | `include/line_break.h:33` | `int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all);` |
| `lbk_init` | function | `include/line_break.h:25` | `void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all);` |
| `lbk_iter` | struct | `include/line_break.h:15` | `` |
| `lbk_last` | function | `include/line_break.h:36` | `size_t lbk_last(const char *s, size_t n, int keep_all);` |
| `lbk_next` | function | `include/line_break.h:29` | `size_t lbk_next(lbk_iter *it);` |
| `lbk_soft_hyphen` | function | `include/line_break.h:39` | `int lbk_soft_hyphen(const char *s, size_t cut);` |
| `FREEDOM_LINK_NAV_H` | macro | `include/link_nav.h:2` | `#define FREEDOM_LINK_NAV_H` |
| `LN_MAX_FRAGMENT` | macro | `include/link_nav.h:38` | `#define LN_MAX_FRAGMENT` |
| `LN_MAX_TARGET` | macro | `include/link_nav.h:33` | `#define LN_MAX_TARGET` |
| `action` | type_alias | `include/link_nav.h:61` | `typedef struct ln_result { ln_action action;` |
| `dropped` | function | `include/link_nav.h:36` | `* A longer fragment is dropped (stored as "");` |
| `ln_action` | enum | `include/link_nav.h:40` | `` |
| `ln_block_reason` | enum | `include/link_nav.h:54` | `` |
| `ln_block_reason_text` | function | `include/link_nav.h:85` | `const char *ln_block_reason_text(ln_block_reason reason);` |
| `ln_result` | struct | `include/link_nav.h:62` | `` |
| `ln_status` | enum | `include/link_nav.h:70` | `` |
| `ln_target_kind` | enum | `include/link_nav.h:46` | `` |
| `FREEDOM_LINK_PREVIEW_H` | macro | `include/link_preview.h:2` | `#define FREEDOM_LINK_PREVIEW_H` |
| `LP_TEXT_MAX` | macro | `include/link_preview.h:21` | `#define LP_TEXT_MAX` |
| `kind` | type_alias | `include/link_preview.h:28` | `typedef struct lp_preview { lp_kind kind;` |
| `lp_kind` | enum | `include/link_preview.h:23` | `` |
| `lp_preview` | struct | `include/link_preview.h:29` | `` |
| `lp_status` | enum | `include/link_preview.h:36` | `` |
| `FREEDOM_LINK_SHEETS_H` | macro | `include/link_sheets.h:2` | `#define FREEDOM_LINK_SHEETS_H` |
| `LKS_MAX` | macro | `include/link_sheets.h:16` | `#define LKS_MAX` |
| `id` | type_alias | `include/link_sheets.h:32` | `typedef struct lks_entry { uint32_t id;` |
| `lks_applies` | function | `include/link_sheets.h:75` | `int lks_applies(const lks_entry *e);` |
| `lks_at` | function | `include/link_sheets.h:59` | `const lks_entry *lks_at(const lks_set *s, size_t i);` |
| `lks_count` | function | `include/link_sheets.h:58` | `size_t lks_count(const lks_set *s);` |
| `lks_deliver` | function | `include/link_sheets.h:66` | `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len);` |
| `lks_entry` | struct | `include/link_sheets.h:33` | `` |
| `lks_free` | function | `include/link_sheets.h:50` | `void lks_free(lks_set *s);` |
| `lks_item` | struct | `include/link_sheets.h:25` | `` |
| `lks_keep_source` | function | `include/link_sheets.h:69` | `int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len);` |
| `lks_new` | function | `include/link_sheets.h:49` | `lks_set *lks_new(void);` |
| `lks_replace` | function | `include/link_sheets.h:72` | `int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len);` |
| `lks_set` | type_alias | `include/link_sheets.h:46` | `typedef struct lks_set lks_set;` |
| `lks_sync` | function | `include/link_sheets.h:55` | `int lks_sync(lks_set *s, const lks_item *items, size_t n);` |
| `lks_take_new` | function | `include/link_sheets.h:62` | `const lks_entry *lks_take_new(lks_set *s);` |
| `node` | type_alias | `include/link_sheets.h:25` | `typedef struct lks_item { uint32_t node;` |
| `FREEDOM_LOAD_STATUS_H` | macro | `include/load_status.h:2` | `#define FREEDOM_LOAD_STATUS_H` |
| `LDS_FADE_MS` | macro | `include/load_status.h:17` | `#define LDS_FADE_MS` |
| `LDS_TEXT_MAX` | macro | `include/load_status.h:18` | `#define LDS_TEXT_MAX` |
| `lds_alpha` | function | `include/load_status.h:37` | `double lds_alpha(const lds_state *st, uint64_t t_ms);` |
| `lds_phase` | enum | `include/load_status.h:20` | `` |
| `lds_state` | struct | `include/load_status.h:23` | `` |
| `lds_step` | function | `include/load_status.h:34` | `double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_t t_ms);` |
| `lds_text` | function | `include/load_status.h:40` | `size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap);` |
| `nav` | type_alias | `include/load_status.h:23` | `typedef struct lds_state { uint64_t nav;` |
| `FREEDOM_LOCAL_STORE_H` | macro | `include/local_store.h:2` | `#define FREEDOM_LOCAL_STORE_H` |
| `LS_HEADER_LEN` | macro | `include/local_store.h:30` | `#define LS_HEADER_LEN` |
| `LS_KEY_LEN` | macro | `include/local_store.h:26` | `#define LS_KEY_LEN` |
| `LS_MAX_PLAINTEXT` | macro | `include/local_store.h:32` | `#define LS_MAX_PLAINTEXT` |
| `LS_NONCE_LEN` | macro | `include/local_store.h:28` | `#define LS_NONCE_LEN` |
| `LS_OVERHEAD` | macro | `include/local_store.h:31` | `#define LS_OVERHEAD` |
| `LS_SALT_LEN` | macro | `include/local_store.h:27` | `#define LS_SALT_LEN` |
| `LS_TAG_LEN` | macro | `include/local_store.h:29` | `#define LS_TAG_LEN` |
| `ls_aead` | enum | `include/local_store.h:34` | `` |
| `ls_free` | function | `include/local_store.h:80` | `void ls_free(uint8_t *buf, size_t len);` |
| `ls_status` | enum | `include/local_store.h:39` | `` |
| `FREEDOM_MASK_CACHE_H` | macro | `include/mask_cache.h:2` | `#define FREEDOM_MASK_CACHE_H` |
| `h` | type_alias | `include/mask_cache.h:17` | `typedef struct mkc_key { int w, h;` |
| `mkc_bytes` | function | `include/mask_cache.h:48` | `size_t mkc_bytes(const mkc_cache *c);` |
| `mkc_cache` | type_alias | `include/mask_cache.h:24` | `typedef struct mkc_cache mkc_cache;` |
| `mkc_clear` | function | `include/mask_cache.h:35` | `void mkc_clear(mkc_cache *c);` |
| `mkc_count` | function | `include/mask_cache.h:49` | `size_t mkc_count(const mkc_cache *c);` |
| `mkc_free` | function | `include/mask_cache.h:32` | `void mkc_free(mkc_cache *c);` |
| `mkc_get` | function | `include/mask_cache.h:39` | `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride);` |
| `mkc_key` | struct | `include/mask_cache.h:17` | `` |
| `mkc_new` | function | `include/mask_cache.h:29` | `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries);` |
| `mkc_put` | function | `include/mask_cache.h:45` | `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride);` |
| `FREEDOM_MEDIA_CONVERT_H` | macro | `include/media_convert.h:2` | `#define FREEDOM_MEDIA_CONVERT_H` |
| `MCV_MAX_CHANNELS` | macro | `include/media_convert.h:17` | `#define MCV_MAX_CHANNELS` |
| `MCV_MAX_DIM` | macro | `include/media_convert.h:16` | `#define MCV_MAX_DIM` |
| `MCV_MAX_SAMPLES` | macro | `include/media_convert.h:18` | `#define MCV_MAX_SAMPLES` |
| `mcv_audio` | function | `include/media_convert.h:33` | `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels);` |
| `mcv_pcm_bytes` | function | `include/media_convert.h:29` | `size_t mcv_pcm_bytes(int samples, int channels);` |
| `mcv_video` | function | `include/media_convert.h:26` | `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h);` |
| `mcv_video_bytes` | function | `include/media_convert.h:22` | `size_t mcv_video_bytes(int w, int h);` |
| `FREEDOM_MEDIA_DECODER_H` | macro | `include/media_decoder.h:2` | `#define FREEDOM_MEDIA_DECODER_H` |
| `MD_MAX_CATCHUP_READS` | macro | `include/media_decoder.h:68` | `#define MD_MAX_CATCHUP_READS` |
| `MD_MAX_SEGMENT_BYTES` | macro | `include/media_decoder.h:49` | `#define MD_MAX_SEGMENT_BYTES` |
| `MD_PACE_MAX_LAG_MS` | macro | `include/media_decoder.h:61` | `#define MD_PACE_MAX_LAG_MS` |
| `MD_PACE_MAX_STEP_MS` | macro | `include/media_decoder.h:65` | `#define MD_PACE_MAX_STEP_MS` |
| `epoch_ms` | type_alias | `include/media_decoder.h:69` | `typedef struct md_pacer { uint64_t epoch_ms;` |
| `md_cmd` | enum | `include/media_decoder.h:29` | `` |
| `md_pace_due_ms` | function | `include/media_decoder.h:82` | `static inline uint64_t md_pace_due_ms(md_pacer *p, uint64_t now_ms,                              ...` |
| `md_pacer` | struct | `include/media_decoder.h:70` | `` |
| `md_resp` | enum | `include/media_decoder.h:41` | `` |
| `media_decoder_run` | function | `include/media_decoder.h:102` | `void media_decoder_run(int out_fd, int cmd_fd);` |
| `media_decoder_spawn` | function | `include/media_decoder.h:107` | `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd);` |
| `FREEDOM_MEDIA_FRAMES_H` | macro | `include/media_frames.h:2` | `#define FREEDOM_MEDIA_FRAMES_H` |
| `MF_DEADLINE_MS` | macro | `include/media_frames.h:22` | `#define MF_DEADLINE_MS` |
| `MF_MAX_FRAMES` | macro | `include/media_frames.h:18` | `#define MF_MAX_FRAMES` |
| `MF_MAX_INPUT` | macro | `include/media_frames.h:17` | `#define MF_MAX_INPUT` |
| `MF_MAX_PTS_US` | macro | `include/media_frames.h:23` | `#define MF_MAX_PTS_US` |
| `MF_MAX_SIDE` | macro | `include/media_frames.h:20` | `#define MF_MAX_SIDE` |
| `MF_MAX_TOTAL_BYTES` | macro | `include/media_frames.h:21` | `#define MF_MAX_TOTAL_BYTES` |
| `MF_STEP_US` | macro | `include/media_frames.h:19` | `#define MF_STEP_US` |
| `f` | type_alias | `include/media_frames.h:31` | `typedef struct mf_set { mf_frame f[MF_MAX_FRAMES];` |
| `mf_admit` | function | `include/media_frames.h:45` | `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h);` |
| `mf_at` | function | `include/media_frames.h:53` | `int mf_at(const mf_set *s, int64_t t_us);` |
| `mf_decode_media` | function | `include/media_frames.h:64` | `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out);` |
| `mf_frame` | struct | `include/media_frames.h:26` | `` |
| `mf_free` | function | `include/media_frames.h:40` | `void mf_free(mf_set *s);` |
| `mf_init` | function | `include/media_frames.h:38` | `void mf_init(mf_set *s);` |
| `mf_push` | function | `include/media_frames.h:49` | `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb);` |
| `mf_read` | function | `include/media_frames.h:60` | `int mf_read(mf_io_fn rd, void *ctx, mf_set *out);` |
| `mf_set` | struct | `include/media_frames.h:32` | `` |
| `mf_write` | function | `include/media_frames.h:57` | `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s);` |
| `pts_us` | type_alias | `include/media_frames.h:26` | `typedef struct mf_frame { int64_t pts_us;` |
| `FREEDOM_MEDIA_PROBE_H` | macro | `include/media_probe.h:2` | `#define FREEDOM_MEDIA_PROBE_H` |
| `MPR_MAX_BOXES` | macro | `include/media_probe.h:17` | `#define MPR_MAX_BOXES` |
| `MPR_MAX_DEPTH` | macro | `include/media_probe.h:16` | `#define MPR_MAX_DEPTH` |
| `MPR_MAX_DIM` | macro | `include/media_probe.h:18` | `#define MPR_MAX_DIM` |
| `MPR_MAX_DURATION_S` | macro | `include/media_probe.h:19` | `#define MPR_MAX_DURATION_S` |
| `container` | type_alias | `include/media_probe.h:22` | `typedef struct mpr_info { mpr_container container;` |
| `mpr_container` | enum | `include/media_probe.h:21` | `` |
| `mpr_info` | struct | `include/media_probe.h:23` | `` |
| `mpr_status` | enum | `include/media_probe.h:30` | `` |
| `FREEDOM_MSE_PLAYER_H` | macro | `include/mse_player.h:2` | `#define FREEDOM_MSE_PLAYER_H` |
| `msp_advance` | function | `include/mse_player.h:37` | `int msp_advance(msp_hub *h);` |
| `msp_hub` | type_alias | `include/mse_player.h:20` | `typedef struct msp_hub msp_hub;` |
| `msp_lock_frame` | function | `include/mse_player.h:43` | `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px);` |
| `msp_new` | function | `include/mse_player.h:24` | `msp_hub *msp_new(int audio);` |
| `msp_next_ms` | function | `include/mse_player.h:39` | `int msp_next_ms(msp_hub *h);` |
| `msp_ref` | function | `include/mse_player.h:25` | `msp_hub *msp_ref(msp_hub *h);` |
| `msp_request` | function | `include/mse_player.h:34` | `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep);` |
| `msp_size_serial` | function | `include/mse_player.h:48` | `unsigned msp_size_serial(msp_hub *h);` |
| `msp_stop` | function | `include/mse_player.h:29` | `void msp_stop(msp_hub *h);` |
| `msp_unlock_frame` | function | `include/mse_player.h:44` | `void msp_unlock_frame(msp_hub *h);` |
| `msp_unref` | function | `include/mse_player.h:31` | `void msp_unref(msp_hub *h);` |
| `msp_video_size` | function | `include/mse_player.h:46` | `int msp_video_size(msp_hub *h, int node, int *w, int *h_px);` |
| `FREEDOM_MSE_STORE_H` | macro | `include/mse_store.h:2` | `#define FREEDOM_MSE_STORE_H` |
| `MST_GAP_US` | macro | `include/mse_store.h:23` | `#define MST_GAP_US` |
| `MST_MAX_BYTES_AUDIO` | macro | `include/mse_store.h:21` | `#define MST_MAX_BYTES_AUDIO` |
| `MST_MAX_BYTES_VIDEO` | macro | `include/mse_store.h:20` | `#define MST_MAX_BYTES_VIDEO` |
| `MST_MAX_INITS` | macro | `include/mse_store.h:18` | `#define MST_MAX_INITS` |
| `MST_MAX_INIT_BYTES` | macro | `include/mse_store.h:19` | `#define MST_MAX_INIT_BYTES` |
| `MST_MAX_SEGS` | macro | `include/mse_store.h:17` | `#define MST_MAX_SEGS` |
| `end_us` | type_alias | `include/mse_store.h:26` | `typedef struct mst_seg { int64_t start_us, end_us;` |
| `end_us` | type_alias | `include/mse_store.h:46` | `typedef struct mst_range { int64_t start_us, end_us;` |
| `init` | type_alias | `include/mse_store.h:34` | `typedef struct mst_store { mst_init init[MST_MAX_INITS];` |
| `mst_close` | function | `include/mse_store.h:50` | `void mst_close(mst_store *s);` |
| `mst_find` | function | `include/mse_store.h:63` | `long mst_find(const mst_store *s, int64_t t_us);` |
| `mst_init` | struct | `include/mse_store.h:25` | `` |
| `mst_open` | function | `include/mse_store.h:49` | `void mst_open(mst_store *s, size_t max_bytes);` |
| `mst_range` | struct | `include/mse_store.h:47` | `` |
| `mst_ranges` | function | `include/mse_store.h:65` | `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max);` |
| `mst_remove` | function | `include/mse_store.h:59` | `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us);` |
| `mst_seg` | struct | `include/mse_store.h:27` | `` |
| `mst_status` | enum | `include/mse_store.h:43` | `` |
| `mst_store` | struct | `include/mse_store.h:35` | `` |
| `FREEDOM_MSE_WIRE_H` | macro | `include/mse_wire.h:2` | `#define FREEDOM_MSE_WIRE_H` |
| `MW_F_ENDED` | macro | `include/mse_wire.h:52` | `#define MW_F_ENDED` |
| `MW_F_PLAYING` | macro | `include/mse_wire.h:50` | `#define MW_F_PLAYING` |
| `MW_F_SEEKING` | macro | `include/mse_wire.h:53` | `#define MW_F_SEEKING` |
| `MW_F_WAITING` | macro | `include/mse_wire.h:51` | `#define MW_F_WAITING` |
| `MW_MAX_PAYLOAD` | macro | `include/mse_wire.h:21` | `#define MW_MAX_PAYLOAD` |
| `MW_MAX_PLAYERS` | macro | `include/mse_wire.h:18` | `#define MW_MAX_PLAYERS` |
| `MW_MAX_RANGES` | macro | `include/mse_wire.h:20` | `#define MW_MAX_RANGES` |
| `MW_MAX_RATE` | macro | `include/mse_wire.h:24` | `#define MW_MAX_RATE` |
| `MW_MAX_SB` | macro | `include/mse_wire.h:19` | `#define MW_MAX_SB` |
| `MW_MAX_TIME_US` | macro | `include/mse_wire.h:22` | `#define MW_MAX_TIME_US` |
| `MW_RATE_ONE` | macro | `include/mse_wire.h:23` | `#define MW_RATE_ONE` |
| `mw_op` | enum | `include/mse_wire.h:26` | `` |
| `mw_read_rep` | function | `include/mse_wire.h:72` | `int mw_read_rep(mw_io r, void *ctx, mw_rep *p);` |
| `mw_read_req` | function | `include/mse_wire.h:70` | `int mw_read_req(mw_io r, void *ctx, mw_req *q);` |
| `mw_rep` | struct | `include/mse_wire.h:55` | `` |
| `mw_req` | struct | `include/mse_wire.h:42` | `` |
| `mw_req_ok` | function | `include/mse_wire.h:67` | `int mw_req_ok(const mw_req *q);` |
| `mw_write_rep` | function | `include/mse_wire.h:71` | `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p);` |
| `mw_write_req` | function | `include/mse_wire.h:69` | `int mw_write_req(mw_io w, void *ctx, const mw_req *q);` |
| `sb` | type_alias | `include/mse_wire.h:41` | `typedef struct mw_req { uint32_t op, player, sb;` |
| `status` | type_alias | `include/mse_wire.h:54` | `typedef struct mw_rep { int32_t status;` |
| `FREEDOM_MSG_PORT_H` | macro | `include/msg_port.h:2` | `#define FREEDOM_MSG_PORT_H` |
| `MP_GID_MAX` | macro | `include/msg_port.h:19` | `#define MP_GID_MAX` |
| `MP_MAX_CHANNELS` | macro | `include/msg_port.h:17` | `#define MP_MAX_CHANNELS` |
| `MP_MAX_PER_MSG` | macro | `include/msg_port.h:18` | `#define MP_MAX_PER_MSG` |
| `c` | type_alias | `include/msg_port.h:25` | `typedef struct mp_table { mp_chan c[MP_MAX_CHANNELS];` |
| `gid` | type_alias | `include/msg_port.h:20` | `typedef struct mp_chan { uint64_t gid;` |
| `gid` | type_alias | `include/msg_port.h:27` | `typedef struct mp_ref { uint64_t gid;` |
| `mp_chan` | struct | `include/msg_port.h:21` | `` |
| `mp_close` | function | `include/msg_port.h:40` | `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side);` |
| `mp_gone` | function | `include/msg_port.h:43` | `void mp_gone(mp_table *t, uint32_t uid);` |
| `mp_init` | function | `include/msg_port.h:30` | `void mp_init(mp_table *t);` |
| `mp_parse` | function | `include/msg_port.h:48` | `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap);` |
| `mp_ref` | struct | `include/msg_port.h:28` | `` |
| `mp_route` | function | `include/msg_port.h:37` | `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest);` |
| `mp_table` | struct | `include/msg_port.h:26` | `` |
| `mp_transfer` | function | `include/msg_port.h:34` | `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side);` |
| `FREEDOM_NAV_TOKEN_H` | macro | `include/nav_token.h:2` | `#define FREEDOM_NAV_TOKEN_H` |
| `nt_cancel` | function | `include/nav_token.h:23` | `void nt_cancel(nt_token *t);` |
| `nt_cancelled` | function | `include/nav_token.h:24` | `int nt_cancelled(const nt_token *t);` |
| `nt_foreground` | function | `include/nav_token.h:26` | `int nt_foreground(const nt_token *t);` |
| `nt_id` | function | `include/nav_token.h:27` | `uint64_t nt_id(const nt_token *t);` |
| `nt_new` | function | `include/nav_token.h:20` | `nt_token *nt_new(void);` |
| `nt_progress` | function | `include/nav_token.h:32` | `int nt_progress(const nt_token *t, int64_t *now, int64_t *total);` |
| `nt_ref` | function | `include/nav_token.h:21` | `nt_token *nt_ref(nt_token *t);` |
| `nt_route_kind` | enum | `include/nav_token.h:18` | `` |
| `nt_set_foreground` | function | `include/nav_token.h:25` | `void nt_set_foreground(nt_token *t, int on);` |
| `nt_set_progress` | function | `include/nav_token.h:31` | `void nt_set_progress(nt_token *t, int phase, int64_t now, int64_t total);` |
| `nt_token` | type_alias | `include/nav_token.h:15` | `typedef struct nt_token nt_token;` |
| `nt_unref` | function | `include/nav_token.h:22` | `void nt_unref(nt_token **t);` |
| `FREEDOM_NET_GUARD_H` | macro | `include/net_guard.h:9` | `#define FREEDOM_NET_GUARD_H` |
| `NG_FAMILY_V4` | macro | `include/net_guard.h:22` | `#define NG_FAMILY_V4` |
| `NG_FAMILY_V6` | macro | `include/net_guard.h:23` | `#define NG_FAMILY_V6` |
| `ng_addr_is_private` | function | `include/net_guard.h:38` | `int ng_addr_is_private(int family, const unsigned char *addr, size_t len);` |
| `ng_host_is_ip` | function | `include/net_guard.h:46` | `int ng_host_is_ip(const char *host);` |
| `ng_host_is_local` | function | `include/net_guard.h:50` | `int ng_host_is_local(const char *host);` |
| `ng_request` | struct | `include/net_guard.h:26` | `` |
| `ng_text_is_private` | function | `include/net_guard.h:42` | `int ng_text_is_private(const char *ip_text);` |
| `ng_verdict` | enum | `include/net_guard.h:20` | `` |
| `FREEDOM_NET_REALM_H` | macro | `include/net_realm.h:2` | `#define FREEDOM_NET_REALM_H` |
| `NR_ROUTE_BLOCKED` | function | `include/net_realm.h:57` | `* NR_ROUTE_BLOCKED (fail closed: never route what cannot be classified). A realm * whose proxy is not enabled =>...` |
| `address` | function | `include/net_realm.h:62` | `* and encrypts by its address (the I2P destination / onion key), so http over it is * not a downgrade. Currently...` |
| `nr_config` | struct | `include/net_realm.h:42` | `` |
| `nr_realm` | enum | `include/net_realm.h:29` | `` |
| `nr_realm_allows_http` | function | `include/net_realm.h:66` | `int nr_realm_allows_http(nr_realm r);` |
| `nr_realm_name` | function | `include/net_realm.h:69` | `const char *nr_realm_name(nr_realm r);` |
| `nr_route` | enum | `include/net_realm.h:35` | `` |
| `nr_route_name` | function | `include/net_realm.h:70` | `const char *nr_route_name(nr_route r);` |
| `tor_enabled` | type_alias | `include/net_realm.h:41` | `typedef struct nr_config { int tor_enabled;` |
| `FREEDOM_OS_SANDBOX_H` | macro | `include/os_sandbox.h:2` | `#define FREEDOM_OS_SANDBOX_H` |
| `denied` | function | `include/os_sandbox.h:60` | `* request PROT_EXEC are denied (see os_prot_allowed). * Returns OS_ERR_UNSUPPORTED on platforms without seccomp-bpf...` |
| `flags` | function | `include/os_sandbox.h:40` | `* permission also depends on the protection flags (see os_prot_allowed / W^X). */ int os_policy_allows(long syscall_nr);` |
| `namespace` | function | `include/os_sandbox.h:98` | `* namespace (the unprivileged enabler), network (the worker never needs the * network -- the parent fetches and...` |
| `os_decoder_soft_denies` | function | `include/os_sandbox.h:69` | `int os_decoder_soft_denies(long syscall_nr);` |
| `os_fs_access` | enum | `include/os_sandbox.h:125` | `` |
| `os_fs_rule` | struct | `include/os_sandbox.h:131` | `` |
| `os_helper_denies` | function | `include/os_sandbox.h:92` | `int os_helper_denies(long syscall_nr);` |
| `os_landlock_abi` | function | `include/os_sandbox.h:137` | `int os_landlock_abi(void);` |
| `os_namespace_flags` | function | `include/os_sandbox.h:104` | `int os_namespace_flags(void);` |
| `os_policy_size` | function | `include/os_sandbox.h:44` | `size_t os_policy_size(void);` |
| `os_prot_allowed` | function | `include/os_sandbox.h:53` | `int os_prot_allowed(long syscall_nr, unsigned long prot);` |
| `os_status` | enum | `include/os_sandbox.h:21` | `` |
| `os_violation` | enum | `include/os_sandbox.h:31` | `` |
| `rights` | function | `include/os_sandbox.h:142` | `* rights (read/write/execute/truncate/ioctl on a device). Irreversible. Must be called BEFORE os_harden * (it uses...` |
| `FREEDOM_PAGE_LOAD_H` | macro | `include/page_load.h:6` | `#define FREEDOM_PAGE_LOAD_H` |
| `caller` | type_alias | `include/page_load.h:25` | `typedef struct pgl_load { /* In. t is configured (grants, identity, cookies, viewport) by the caller;` |
| `pgl_css` | struct | `include/page_load.h:17` | `` |
| `pgl_css_free` | function | `include/page_load.h:24` | `void pgl_css_free(pgl_css *c);` |
| `pgl_fonts` | type_alias | `include/page_load.h:51` | `typedef struct pgl_fonts pgl_fonts;` |
| `pgl_fonts_apply` | function | `include/page_load.h:58` | `int pgl_fonts_apply(pgl_fonts *f);` |
| `pgl_fonts_free` | function | `include/page_load.h:60` | `void pgl_fonts_free(pgl_fonts *f);` |
| `pgl_fonts_run` | function | `include/page_load.h:57` | `void pgl_fonts_run(pgl_fonts *f);` |
| `pgl_fonts_url` | function | `include/page_load.h:59` | `const char *pgl_fonts_url(const pgl_fonts *f);` |
| `pgl_load` | struct | `include/page_load.h:26` | `` |
| `pgl_run` | function | `include/page_load.h:48` | `void pgl_run(pgl_load *l);` |
| `scan` | function | `include/page_load.h:54` | `* there is nothing to scan (css and fetch_ctx are then released too). */ pgl_fonts *pgl_fonts_new(pgl_css *css...` |
| `FREEDOM_PAGE_MENU_H` | macro | `include/page_menu.h:6` | `#define FREEDOM_PAGE_MENU_H` |
| `PM_MAX_ROWS` | macro | `include/page_menu.h:12` | `#define PM_MAX_ROWS` |
| `PM_PAD` | macro | `include/page_menu.h:16` | `#define PM_PAD` |
| `PM_ROW_H` | macro | `include/page_menu.h:13` | `#define PM_ROW_H` |
| `PM_ROW_MIN_H` | macro | `include/page_menu.h:14` | `#define PM_ROW_MIN_H` |
| `PM_SEP_H` | macro | `include/page_menu.h:15` | `#define PM_SEP_H` |
| `action` | type_alias | `include/page_menu.h:38` | `typedef struct pm_row { pm_action action;` |
| `ext` | type_alias | `include/page_menu.h:37` | `typedef struct pm_ext { int ext;` |
| `image_fetchable` | type_alias | `include/page_menu.h:28` | `typedef struct pm_ctx { int link, link_fetchable, image, image_fetchable;` |
| `pm_action` | enum | `include/page_menu.h:18` | `` |
| `pm_box` | struct | `include/page_menu.h:48` | `` |
| `pm_build` | function | `include/page_menu.h:51` | `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap);` |
| `pm_ctx` | struct | `include/page_menu.h:28` | `` |
| `pm_ext` | struct | `include/page_menu.h:37` | `` |
| `pm_place` | function | `include/page_menu.h:54` | `void pm_place(double px, double py, double w, const pm_row *rows, size_t n, double bx, double by, double bw, double...` |
| `pm_row` | struct | `include/page_menu.h:39` | `` |
| `pm_row_at` | function | `include/page_menu.h:59` | `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y);` |
| `pm_row_y` | function | `include/page_menu.h:58` | `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i);` |
| `pm_step` | function | `include/page_menu.h:61` | `int pm_step(const pm_row *rows, size_t n, int from, int dir);` |
| `pm_takes` | function | `include/page_menu.h:60` | `int pm_takes(const pm_row *r);` |
| `row_h` | type_alias | `include/page_menu.h:47` | `typedef struct pm_box { double x, y, w, h, row_h;` |
| `CSS_LEN_UNSET` | function | `include/page_view.h:653` | `* CSS_LEN_UNSET (unset) / CSS_LEN_AUTO. z_index is signed, or CSS_LEN_UNSET. v1 * paints only position:relative (an...` |
| `FREEDOM_PAGE_VIEW_H` | macro | `include/page_view.h:2` | `#define FREEDOM_PAGE_VIEW_H` |
| `PV_ADOPTED_MARK` | macro | `include/page_view.h:14` | `#define PV_ADOPTED_MARK` |
| `PV_BG_URL_MAX` | macro | `include/page_view.h:110` | `#define PV_BG_URL_MAX` |
| `PV_BR_ATOM_SPACE` | macro | `include/page_view.h:1420` | `#define PV_BR_ATOM_SPACE` |
| `PV_BR_CONT` | macro | `include/page_view.h:1416` | `#define PV_BR_CONT` |
| `PV_BR_EMPTY` | macro | `include/page_view.h:1415` | `#define PV_BR_EMPTY` |

Next: [SYMBOLS_p11.md](SYMBOLS_p11.md)
