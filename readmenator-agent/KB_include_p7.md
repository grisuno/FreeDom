# Subsystem: include (page 7 of 12)
Previous: [KB_include_p6.md](KB_include_p6.md)

## include/js_debug.h
- Doc: jdbg_new: A script stopped: state[0,n) says where ("<line>\t<file>\n", then the text the panel...
- Layer: utility
- Language: h
- Symbols:
  - `js_debug` (type_alias, line 19) `typedef struct js_debug js_debug;`
  - `jdbg_new` (function, line 27) `js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx);`
  - `jdbg_free` (function, line 28) `void jdbg_free(js_debug *d);`
  - `jdbg_set_breaks` (function, line 31) `int jdbg_set_breaks(js_debug *d, const char *text, size_t n);`
  - `jdbg_paused_ms` (function, line 34) `unsigned long jdbg_paused_ms(const js_debug *d);`
  - `jdbg_expose` (function, line 38) `int jdbg_expose(js_debug *d);`
  - `FREEDOM_JS_DEBUG_H` (macro, line 2) `#define FREEDOM_JS_DEBUG_H`
  - `JDBG_MAX_SOURCES` (macro, line 17) `#define JDBG_MAX_SOURCES`
  - `JDBG_MAX_BYTES` (macro, line 18) `#define JDBG_MAX_BYTES`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_debug.c`, `src/tab_internal.h`, `tests/test_js_debug.c`

## include/js_doc_all.h
- Doc: js_doc_all -- document.all, the one [[IsHTMLDDA]] object of the platform (spec/js_doc_all.md).
- Layer: utility
- Language: h
- Symbols:
  - `prototypes` (function, line 8) `* prototypes (jrf_install). 0 or -1. */ int jda_install(js_context *ctx);`
  - `FREEDOM_JS_DOC_ALL_H` (macro, line 3) `#define FREEDOM_JS_DOC_ALL_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_doc_all.c`, `src/js_dom.c`

## include/js_doc_write.h
- Doc: jdw_install: js_doc_write -- document.write, writeln, open and close (spec/js_doc_write.md)....
- Layer: utility
- Language: h
- Symbols:
  - `jdw_install` (function, line 15) `int jdw_install(js_context *jc);`
  - `FREEDOM_JS_DOC_WRITE_H` (macro, line 2) `#define FREEDOM_JS_DOC_WRITE_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_doc_write.c`, `src/js_dom.c`

## include/js_dom.h
- Doc: jd_iframe_track: Tracks iframes already processed by jd_process_iframes, to avoid re-fetching...
- Layer: utility
- Language: h
- Symbols:
  - `jd_iframe_track` (struct, line 41)
  - `jd_opaque` (struct, line 50)
  - `jd_status` (enum, line 25)
  - `jd_click_state` (type_alias, line 35) `typedef struct jd_click_state jd_click_state;`
  - `processed` (type_alias, line 41) `typedef struct jd_iframe_track { dom_node_id processed[JD_IFRAME_TRACK_MAX];`
  - `opaque` (function, line 87) `* the engine runtime opaque (unreachable from script);`
  - `global` (function, line 94) `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...`
  - `jd_install_repl_api` (function, line 103) `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...`
  - `place` (function, line 108) `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...`
  - `getComputedStyle` (function, line 129) `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...`
  - `date` (function, line 142) `* date (jd_set_geometry). */ jd_status jd_set_layout(js_context *ctx, jd_layout_fn fn, void *fn_ctx);`
  - `jd_click_state_free` (function, line 162) `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);`
  - `run` (function, line 171) `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...`
  - `is` (function, line 176) `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...`
  - `preventDefault` (function, line 181) `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...`
  - `jd_fire_submit_from` (function, line 188) `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);`
  - `jd_fire_motion` (function, line 192) `void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what, double after_ms...`
  - `jd_wants_motion` (function, line 194) `int jd_wants_motion(js_context *ctx);`
  - `jd_fire_mouse_event` (function, line 217) `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...`
  - `out_status` (function, line 228) `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...`
  - `jd_process_iframes` (function, line 270) `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...`
  - `URLs` (function, line 277) `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...`
  - `jd_video_from_scripts` (function, line 291) `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...`
  - `jd_flush_custom_elements` (function, line 302) `void jd_flush_custom_elements(js_context *ctx);`
  - `jd_parser_script` (function, line 305) `void jd_parser_script(js_context *ctx, const char *src, int ok);`
  - `FREEDOM_JS_DOM_H` (macro, line 2) `#define FREEDOM_JS_DOM_H`
  - `JD_IFRAME_TRACK_MAX` (macro, line 40) `#define JD_IFRAME_TRACK_MAX`
  - `JD_REPL_CSS_MAX` (macro, line 100) `#define JD_REPL_CSS_MAX`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/js_geom.h`, `include/js_location.h`, `include/js_sandbox.h`, `include/url.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `include/js_canvas.h`, `include/js_cookie.h`, `include/js_link.h`, `include/js_location.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_webaudio.h`, `include/js_webgl.h`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/js_named.c`, `src/js_repl.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`

## include/js_dynscript.h
- Doc: jds_parser_done: js_dynscript -- the <script> elements a script inserts (HTML 4.12.1).
- Layer: utility
- Language: h
- Symbols:
  - `own` (function, line 12) `* Each one runs as a program of its own (its let/const are global, its errors carry its address), from the *...`
  - `jds_parser_done` (function, line 20) `void jds_parser_done(JSContext *ctx, const char *src, int ok);`
  - `FREEDOM_JS_DYNSCRIPT_H` (macro, line 2) `#define FREEDOM_JS_DYNSCRIPT_H`
- Imported by: `src/js_dom_ext.c`, `src/js_dynscript.c`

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
- Doc: jg_init: int32_t     lw, lh;           /* w, h before any transform: offsetWidth (CSSOM View 7)...
- Layer: utility
- Language: h
- Symbols:
  - `jg_rect` (struct, line 38)
  - `jg_table` (struct, line 49)
  - `node` (type_alias, line 37) `typedef struct jg_rect { dom_node_id node;`
  - `jg_init` (function, line 58) `void jg_init(jg_table *t);`
  - `jg_free` (function, line 61) `void jg_free(jg_table *t);`
  - `jg_add` (function, line 66) `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);`
  - `jg_add_box` (function, line 69) `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof);`
  - `jg_scroller` (function, line 73) `void jg_scroller(jg_table *t, size_t i, double top, double max);`
  - `transform` (function, line 76) `* transform (== m for what lies inside the transformed box): transforms do not move the flow, so a boxless *...`
  - `jg_local` (function, line 82) `int jg_local(const jg_rect *r, double px, double py, double *lx, double *ly);`
  - `jg_finish` (function, line 86) `int jg_finish(jg_table *t);`
  - `jg_find` (function, line 89) `const jg_rect *jg_find(const jg_table *t, dom_node_id node);`
  - `jg_aggregate` (function, line 97) `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx);`
  - `jg_wire_len` (function, line 100) `size_t jg_wire_len(const jg_table *t);`
  - `jg_encode` (function, line 103) `int jg_encode(const jg_table *t, int32_t *out, size_t cap);`
  - `jg_decode` (function, line 109) `int jg_decode(const int32_t *in, size_t n, jg_table *out);`
  - `jg_hash` (function, line 112) `uint64_t jg_hash(const jg_table *t);`
  - `FREEDOM_JS_GEOM_H` (macro, line 2) `#define FREEDOM_JS_GEOM_H`
  - `JG_MAX_RECTS` (macro, line 24) `#define JG_MAX_RECTS`
  - `JG_MAX_DEPTH` (macro, line 25) `#define JG_MAX_DEPTH`
  - `JG_COORD_MAX` (macro, line 26) `#define JG_COORD_MAX`
  - `JG_HEADER_N` (macro, line 27) `#define JG_HEADER_N`
  - `JG_RECT_N` (macro, line 28) `#define JG_RECT_N`
  - `JG_MOVED_N` (macro, line 29) `#define JG_MOVED_N`
  - `JG_SUB` (macro, line 30) `#define JG_SUB`
  - `JG_BOX` (macro, line 32) `#define JG_BOX`
  - `JG_OOF` (macro, line 33) `#define JG_OOF`
  - `JG_MOVED` (macro, line 34) `#define JG_MOVED`
  - `JG_SETTLED` (macro, line 35) `#define JG_SETTLED`
  - `JG_SCROLL` (macro, line 36) `#define JG_SCROLL`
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
- Doc: jm_touch: The page shows this <video>: it loads as its attributes say, even when no script ever...
- Layer: utility
- Language: h
- Symbols:
  - `NULL` (function, line 25) `* be NULL (drawImage(video) then draws nothing). Call before jn_seal. */ jd_status jm_install(js_context *ctx...`
  - `jm_touch` (function, line 30) `void jm_touch(js_context *ctx, dom_node_id node);`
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
- Imported by: `include/js_webaudio.h`, `src/js_mse.c`, `src/tab_internal.h`

## include/js_named.h
- Doc: jnm_install: js_named -- named access on the Window object (HTML 7.2.2.3, spec/js_named.md).
- Layer: utility
- Language: h
- Symbols:
  - `jnm_install` (function, line 14) `int jnm_install(js_context *ctx);`
  - `field` (function, line 17) `* field (HTML 3.1.7, 4.10.3). Names resolve once jnm_install ran. 0, or -1. */ int jnm_prepare(js_context *ctx);`
  - `FREEDOM_JS_NAMED_H` (macro, line 9) `#define FREEDOM_JS_NAMED_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_named.c`, `src/tab_internal.h`, `tests/test_js_dom.c`

## include/js_native.h
- Layer: utility
- Language: h
- Symbols:
  - `failure` (function, line 22) `* engine failure (the page then simply runs with the unsealed surface). */ int jn_seal(js_context *ctx);`
  - `FREEDOM_JS_NATIVE_H` (macro, line 12) `#define FREEDOM_JS_NATIVE_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `src/js_native.c`, `src/js_web.c`, `src/tab_internal.h`, `tests/test_js_debug.c`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`

## include/js_navigation.h
- Doc: jnv_install: js_navigation -- window.navigation (HTML 7.2.6, spec/js_navigation.md) over the...
- Layer: utility
- Language: h
- Symbols:
  - `jnv_install` (function, line 16) `int jnv_install(js_context *js);`
  - `FREEDOM_JS_NAVIGATION_H` (macro, line 2) `#define FREEDOM_JS_NAVIGATION_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_navigation.c`, `src/tab_internal.h`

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
  - `js_task_count` (function, line 170) `unsigned js_task_count(const js_context *ctx);`
  - `js_extend_deadline` (function, line 173) `void js_extend_deadline(js_context *ctx, unsigned long ms);`
  - `js_set_source_hook` (function, line 177) `void js_set_source_hook(js_context *ctx, js_source_fn fn, void *opaque);`
  - `js_set_time_budget` (function, line 184) `void js_set_time_budget(js_context *ctx, uint64_t budget_ms);`
  - `out` (function, line 189) `* into out (NUL-terminated, truncated at cap);`
  - `js_profile_enable` (function, line 192) `void js_profile_enable(js_context *ctx);`
  - `js_profile_report` (function, line 193) `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
  - `silently` (function, line 197) `* fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows * its real first...`
  - `js_throws_report` (function, line 202) `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
  - `global` (function, line 207) `* Freebug REPL installs: its shim takes them once and deletes them from the global (like * __netLog), because the...`
  - `js_result_free` (function, line 213) `void js_result_free(js_result *res);`
  - `js_pump_jobs` (function, line 221) `int js_pump_jobs(js_context *ctx, int max_jobs);`
  - `handle` (function, line 224) `* as an opaque handle (so this header stays free of backend types), or NULL. * Valid only while ctx is alive....`
  - `js_set_current_script` (function, line 233) `void js_set_current_script(js_context *ctx, const char *src, const char *type);`
  - `js_world_prepare` (function, line 254) `int js_world_prepare(js_context *ctx);`
  - `js_world_open` (function, line 255) `int js_world_open(js_context *ctx, uint32_t key);`
  - `js_world_share` (function, line 258) `int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name);`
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
  - `JS_PROFILE_PERIOD_MS` (macro, line 191) `#define JS_PROFILE_PERIOD_MS`
  - `JS_THROW_SLOTS` (macro, line 200) `#define JS_THROW_SLOTS`
  - `JS_REALM_MAX` (macro, line 241) `#define JS_REALM_MAX`
  - `JS_WORLD_MAX` (macro, line 253) `#define JS_WORLD_MAX`
  - `JS_REJECT_MAX` (macro, line 263) `#define JS_REJECT_MAX`
- Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_sandbox.c`, `include/js_addons.h`, `include/js_adopt.h`, `include/js_blob.h`, `include/js_clipboard.h`, `include/js_collection.h`, `include/js_csp.h`, `include/js_cssom.h`, `include/js_cssrule.h`, `include/js_debug.h`, `include/js_doc_all.h`, `include/js_doc_write.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_ext.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_location.h`, `include/js_named.h`, `include/js_native.h`, `include/js_navigation.h`, `include/js_range.h`, `include/js_reflect.h`, `include/js_text.h`, `include/js_trusted.h`, `include/js_url.h`, `include/js_web.h`, `include/js_webauthn.h`, `src/js_canvas.c`, `src/js_console.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_link.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_repl.c`, `src/js_sandbox.c`, `src/js_webaudio.c`, `src/tab_internal.h`, `tests/test_js_debug.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_intl.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_js_sandbox.c`

## include/js_text.h
- Doc: js_text -- the page-visible TextDecoder and TextEncoder classes (spec/text_codec.md).
- Layer: utility
- Language: h
- Symbols:
  - `jtx_install` (function, line 8) `int jtx_install(js_context *ctx);`
  - `FREEDOM_JS_TEXT_H` (macro, line 3) `#define FREEDOM_JS_TEXT_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_text.c`

## include/js_trusted.h
- Doc: jt_scan_frames: Marks the <iframe> elements added since the last scan and queues their opens and...
- Layer: utility
- Language: h
- Symbols:
  - `jt_ws_op` (struct, line 87)
  - `jt_ws_kind` (enum, line 61)
  - `jt_ws_event_kind` (enum, line 94)
  - `kind` (type_alias, line 86) `typedef struct jt_ws_op { int kind;`
  - `null` (function, line 25) `* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up...`
  - `jt_scan_frames` (function, line 44) `void jt_scan_frames(js_context *ctx);`
  - `scripts` (function, line 47) `* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status...`
  - `jt_take_opens` (function, line 52) `char *jt_take_opens(js_context *ctx);`
  - `parent` (function, line 119) `* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);`
  - `jt_take_ws` (function, line 125) `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);`
  - `jt_ws_ops_free` (function, line 126) `void jt_ws_ops_free(jt_ws_op *ops, size_t n);`
  - `jt_ws_event` (function, line 131) `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);`
  - `jt_take_storage` (function, line 145) `int jt_take_storage(js_context *ctx, wst_area area, char **out, size_t *len);`
  - `realm` (function, line 148) `* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and...`
  - `FREEDOM_JS_TRUSTED_H` (macro, line 2) `#define FREEDOM_JS_TRUSTED_H`
  - `JT_WS_MAX` (macro, line 56) `#define JT_WS_MAX`
  - `JT_WS_MAX_OPS` (macro, line 57) `#define JT_WS_MAX_OPS`
  - `JT_WS_MAX_UPLOAD` (macro, line 58) `#define JT_WS_MAX_UPLOAD`
  - `JT_WS_MAX_BYTES` (macro, line 59) `#define JT_WS_MAX_BYTES`
- Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `include/web_storage.h`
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

## include/js_web.h
- Doc: jwb_install: #ifndef FREEDOM_JS_WEB_H #define FREEDOM_JS_WEB_H #ifdef __cplusplus #error "C...
- Layer: utility
- Language: h
- Symbols:
  - `jwb_install` (function, line 22) `int jwb_install(js_context *ctx);`
  - `jwb_install_page` (function, line 24) `int jwb_install_page(js_context *ctx);`
  - `jwb_install_workers` (function, line 26) `int jwb_install_workers(js_context *ctx);`
  - `jwb_no_network` (function, line 28) `int jwb_no_network(js_context *ctx);`
  - `jwb_install_inline` (function, line 32) `int jwb_install_inline(js_context *jc);`
  - `jwb_install_audio` (function, line 35) `int jwb_install_audio(js_context *jc);`
  - `FREEDOM_JS_WEB_H` (macro, line 10) `#define FREEDOM_JS_WEB_H`
  - `JWB_MAX_INFLATE` (macro, line 19) `#define JWB_MAX_INFLATE`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_dom.c`, `src/js_trusted.c`, `src/js_web.c`, `src/js_webaudio.c`, `src/tab_internal.h`

## include/js_web_data.h
- Doc: The host scripts of src/shims, embedded by tools/gen_shims.c in the order the Makefile lists them.
- Layer: data_access
- Language: h
- Symbols:
  - `jwb_source` (struct, line 7)
  - `JWB_SOURCES` (variable, line 13) `extern const jwb_source JWB_SOURCES[];`
  - `JWB_NSOURCES` (variable, line 14) `extern const size_t JWB_NSOURCES;`
  - `FREEDOM_JS_WEB_DATA_H` (macro, line 3) `#define FREEDOM_JS_WEB_DATA_H`
- Imported by: `src/js_web.c`

## include/js_webaudio.h
- Doc: jau_state: over the engine (web_audio.h), whose contexts live here, in the confined worker.
- Layer: utility
- Language: h
- Symbols:
  - `jau_state` (type_alias, line 24) `typedef struct jau_state jau_state;`
  - `jau_state_new` (function, line 25) `jau_state *jau_state_new(jme_request_fn play, jau_decode_fn decode, void *ctx);`
  - `jau_state_free` (function, line 26) `void jau_state_free(jau_state *s);`
  - `FREEDOM_JS_WEBAUDIO_H` (macro, line 2) `#define FREEDOM_JS_WEBAUDIO_H`
  - `JAU_MAX_CONTEXTS` (macro, line 18) `#define JAU_MAX_CONTEXTS`
- Depends on: `include/js_dom.h`, `include/js_mse.h`, `include/media_pcm.h`
- Imported by: `src/js_webaudio.c`, `src/tab_internal.h`

## include/js_webauthn.h
- Doc: js_webauthn -- WebAuthn as Firefox on Linux answers with no authenticator (spec/js_webauthn.md).
- Layer: utility
- Language: h
- Symbols:
  - `jwa_install` (function, line 13) `int jwa_install(js_context *ctx);`
  - `FREEDOM_JS_WEBAUTHN_H` (macro, line 3) `#define FREEDOM_JS_WEBAUTHN_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_webauthn.c`, `src/tab_child.c`, `tests/test_js_dom.c`


Next: [KB_include_p8.md](KB_include_p8.md)
