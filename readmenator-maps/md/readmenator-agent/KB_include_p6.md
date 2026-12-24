# Subsystem: include (page 6 of 11)
Previous: [KB_include_p5.md](KB_include_p5.md)

## include/image_loader.h
- Doc: il_result: #ifdef __cplusplus #error "Freedom is pure C (C11).
- Layer: utility
- Language: h
- Symbols:
  - `il_result` (struct, line 22)
  - `il_loader` (type_alias, line 18) `typedef struct il_loader il_loader;`
  - `uid` (type_alias, line 22) `typedef struct il_result { uint64_t uid;`
  - `il_new` (function, line 30) `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd);`
  - `il_request` (function, line 33) `int il_request(il_loader *l, const char *href, const char *data);`
  - `il_uid` (function, line 34) `uint64_t il_uid(const il_loader *l);`
  - `il_close` (function, line 37) `void il_close(il_loader *l);`
  - `il_result_free` (function, line 38) `void il_result_free(il_result *r);`
  - `FREEDOM_IMAGE_LOADER_H` (macro, line 6) `#define FREEDOM_IMAGE_LOADER_H`
  - `IL_MAX_PENDING` (macro, line 17) `#define IL_MAX_PENDING`
- Depends on: `include/tab.h`
- Imported by: `gui/bui_window.h`, `src/image_loader.c`, `tests/test_page_load.c`

## include/img_memo.h
- Doc: imc_new: img_memo -- a bounded LRU of decoded images by URL, reused across repaints of one page...
- Layer: utility
- Language: h
- Symbols:
  - `imc_cache` (type_alias, line 18) `typedef struct imc_cache imc_cache;`
  - `imc_new` (function, line 21) `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn);`
  - `imc_free` (function, line 22) `void imc_free(imc_cache *c);`
  - `imc_clear` (function, line 23) `void imc_clear(imc_cache *c);`
  - `imc_get` (function, line 26) `void *imc_get(imc_cache *c, const char *key, int *w, int *h);`
  - `imc_put` (function, line 29) `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes);`
  - `imc_count` (function, line 31) `size_t imc_count(const imc_cache *c);`
  - `imc_bytes` (function, line 32) `size_t imc_bytes(const imc_cache *c);`
  - `FREEDOM_IMG_MEMO_H` (macro, line 2) `#define FREEDOM_IMG_MEMO_H`
  - `IMC_KEY_MAX` (macro, line 15) `#define IMC_KEY_MAX`
- Imported by: `fuzz/fuzz_img_memo.c`, `gui/bui_window.h`, `src/img_memo.c`, `tests/test_img_memo.c`

## include/import_map.h
- Doc: im_resolve: Resolves specifier as imported from base (the importing module's URL).
- Layer: utility
- Language: h
- Symbols:
  - `im_map` (type_alias, line 23) `typedef struct im_map im_map;`
  - `algorithm` (function, line 13) `* resolution algorithm (scopes, exact and prefix matches). URL resolution is the * caller's (the same resolver the...`
  - `map` (function, line 28) `* map (fail closed = no mapping). NULL only on OOM. */ im_map *im_parse(const char *json, size_t len, const char...`
  - `im_resolve` (function, line 33) `int im_resolve(const im_map *m, const char *base, const char *specifier, im_url_fn resolve, void *ctx, char *out...`
  - `im_count` (function, line 37) `size_t im_count(const im_map *m);`
  - `im_free` (function, line 40) `void im_free(im_map *m);`
  - `FREEDOM_IMPORT_MAP_H` (macro, line 2) `#define FREEDOM_IMPORT_MAP_H`
  - `IM_MAX_TEXT` (macro, line 17) `#define IM_MAX_TEXT`
  - `IM_MAX_ENTRIES` (macro, line 18) `#define IM_MAX_ENTRIES`
  - `IM_MAX_SCOPES` (macro, line 19) `#define IM_MAX_SCOPES`
- Imported by: `fuzz/fuzz_import_map.c`, `src/import_map.c`, `src/prefetch.c`, `src/tab_internal.h`, `tests/test_import_map.c`

## include/inner_scroll.h
- Doc: isc_clamp: typedef struct isc_entry { uint32_t node; unsigned used; double top; } isc_entry...
- Layer: utility
- Language: h
- Symbols:
  - `isc_entry` (struct, line 22)
  - `isc_table` (struct, line 24)
  - `node` (type_alias, line 21) `typedef struct isc_entry { uint32_t node;`
  - `e` (type_alias, line 23) `typedef struct isc_table { isc_entry e[ISC_MAX];`
  - `isc_clear` (function, line 30) `void isc_clear(isc_table *t);`
  - `isc_get` (function, line 31) `double isc_get(const isc_table *t, uint32_t node);`
  - `isc_set` (function, line 32) `void isc_set(isc_table *t, uint32_t node, double top);`
  - `isc_clamp` (function, line 35) `double isc_clamp(double top, double max);`
  - `isc_can_move` (function, line 38) `int isc_can_move(double top, double max, double delta);`
  - `isc_thumb` (function, line 42) `int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h);`
  - `isc_from_thumb` (function, line 45) `double isc_from_thumb(double track_h, double thumb_h, double max, double y);`
  - `isc_stick` (function, line 50) `double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top, double inset_bottom...`
  - `FREEDOM_INNER_SCROLL_H` (macro, line 2) `#define FREEDOM_INNER_SCROLL_H`
  - `ISC_MAX` (macro, line 19) `#define ISC_MAX`
  - `ISC_THUMB_MIN` (macro, line 20) `#define ISC_THUMB_MIN`
- Imported by: `fuzz/fuzz_inner_scroll.c`, `gui/bui_field.c`, `gui/bui_window.h`, `src/inner_scroll.c`, `tests/test_inner_scroll.c`

## include/input_queue.h
- Doc: iq_push: } iq_item; typedef struct iq_queue { iq_item *v;             /* IQ_MAX slots, allocated...
- Layer: infrastructure
- Language: h
- Symbols:
  - `iq_item` (struct, line 27)
  - `iq_queue` (struct, line 43)
  - `iq_kind` (enum, line 25)
  - `kind` (type_alias, line 26) `typedef struct iq_item { iq_kind kind;`
  - `iq_item_init` (function, line 51) `void iq_item_init(iq_item *it, iq_kind kind, int node);`
  - `iq_item_free` (function, line 52) `void iq_item_free(iq_item *it);`
  - `iq_push` (function, line 55) `int iq_push(iq_queue *q, iq_item *it);`
  - `iq_pop` (function, line 57) `int iq_pop(iq_queue *q, iq_item *out);`
  - `iq_has_text` (function, line 59) `int iq_has_text(const iq_queue *q, int node);`
  - `iq_take_key` (function, line 61) `unsigned iq_take_key(iq_queue *q);`
  - `iq_clear` (function, line 62) `void iq_clear(iq_queue *q);`
  - `iq_hold` (function, line 65) `void iq_hold(iq_queue *q);`
  - `iq_release` (function, line 68) `int iq_release(iq_queue *q, iq_item *up);`
  - `FREEDOM_INPUT_QUEUE_H` (macro, line 6) `#define FREEDOM_INPUT_QUEUE_H`
  - `IQ_MAX` (macro, line 14) `#define IQ_MAX`
  - `IQ_MAX_BYTES` (macro, line 15) `#define IQ_MAX_BYTES`
  - `IQ_KEPT_MAX` (macro, line 16) `#define IQ_KEPT_MAX`
  - `IQ_T_MOVE` (macro, line 19) `#define IQ_T_MOVE`
  - `IQ_T_OVER` (macro, line 20) `#define IQ_T_OVER`
  - `IQ_T_OUT` (macro, line 21) `#define IQ_T_OUT`
  - `IQ_T_DOWN` (macro, line 22) `#define IQ_T_DOWN`
  - `IQ_T_UP` (macro, line 23) `#define IQ_T_UP`
- Imported by: `fuzz/fuzz_input_queue.c`, `include/tab.h`, `src/input_queue.c`, `tests/test_input_queue.c`

## include/js_addons.h
- Doc: js_addons (jam_) -- navigator.mozAddonManager for addons.mozilla.org (spec/ext_prompt.md).
- Layer: utility
- Language: h
- Symbols:
  - `jam_install` (function, line 14) `int jam_install(js_context *ctx, const char *page_url);`
  - `FREEDOM_JS_ADDONS_H` (macro, line 3) `#define FREEDOM_JS_ADDONS_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_addons.c`, `src/tab_internal.h`

## include/js_adopt.h
- Doc: jad_install: document or on a shadow root.
- Layer: utility
- Language: h
- Symbols:
  - `jad_install` (function, line 19) `int jad_install(js_context *ctx);`
  - `text` (function, line 22) `* composed text (owned, NUL-terminated, possibly empty: *out may be NULL with *len 0);`
  - `change` (function, line 23) `* change (nothing allocated). Shadow-root sheets come out rewritten to their scope. */ int jad_take(js_context *ctx...`
  - `FREEDOM_JS_ADOPT_H` (macro, line 9) `#define FREEDOM_JS_ADOPT_H`
  - `JAD_MAX_BYTES` (macro, line 16) `#define JAD_MAX_BYTES`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_adopt.c`, `src/js_dom.c`, `src/tab_child_css.c`

## include/js_blob.h
- Doc: jbl_install: #error "Freedom is pure C (C11).
- Layer: utility
- Language: h
- Symbols:
  - `jbl_install` (function, line 26) `int jbl_install(js_context *ctx);`
  - `jbl_install_input` (function, line 28) `int jbl_install_input(js_context *ctx);`
  - `FREEDOM_JS_BLOB_H` (macro, line 9) `#define FREEDOM_JS_BLOB_H`
  - `JBL_SCHEME` (macro, line 20) `#define JBL_SCHEME`
  - `JBL_PIECE_JS` (macro, line 22) `#define JBL_PIECE_JS`
  - `JBL_PIECE` (macro, line 23) `#define JBL_PIECE`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_blob.c`, `src/js_dom.c`

## include/js_canvas.h
- Doc: jc_take_dirty: Installs the 2D context for every scripted page; with load_images != 0 (a trusted...
- Layer: utility
- Language: h
- Symbols:
  - `jc_take_dirty` (function, line 28) `int jc_take_dirty(js_context *ctx);`
  - `jc_canvas_pixels` (function, line 33) `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h);`
  - `FREEDOM_JS_CANVAS_H` (macro, line 2) `#define FREEDOM_JS_CANVAS_H`
- Depends on: `include/canvas_text.h`, `include/js_dom.h`
- Imported by: `src/js_canvas.c`, `src/tab_internal.h`

## include/js_clipboard.h
- Doc: js_clipboard (jcb_) -- a page puts text on the clipboard (spec/js_clipboard.md).
- Layer: utility
- Language: h
- Symbols:
  - `jcb_install` (function, line 10) `int jcb_install(js_context *ctx);`
  - `FREEDOM_JS_CLIPBOARD_H` (macro, line 3) `#define FREEDOM_JS_CLIPBOARD_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_clipboard.c`, `src/tab_internal.h`

## include/js_collection.h
- Doc: js_collection -- live HTMLCollection objects (spec/js_collection.md).
- Layer: utility
- Language: h
- Symbols:
  - `jcl_install` (function, line 9) `int jcl_install(js_context *ctx);`
  - `FREEDOM_JS_COLLECTION_H` (macro, line 3) `#define FREEDOM_JS_COLLECTION_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_collection.c`, `src/js_dom.c`

## include/js_console.h
- Doc: jcn_page_frame: js_console -- the page's `console` (Console Standard) writing into Freebug.
- Layer: utility
- Language: h
- Symbols:
  - `code` (function, line 13) `* * What a page logs is formatted without running its code (no getter, no toString, no proxy trap) and stored with *...`
  - `jcn_page_frame` (function, line 22) `int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col);`
  - `FREEDOM_JS_CONSOLE_H` (macro, line 2) `#define FREEDOM_JS_CONSOLE_H`
- Imported by: `src/js_console.c`, `src/js_dom.c`

## include/js_cookie.h
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_JS_COOKIE_H` (macro, line 2) `#define FREEDOM_JS_COOKIE_H`
- Depends on: `include/js_dom.h`
- Imported by: `src/js_cookie.c`, `src/tab_internal.h`, `tests/test_js_dom.c`

## include/js_crypto.h
- Doc: js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).
- Layer: utility
- Language: h
- Symbols:
  - `digest` (function, line 10) `* digest_fn is the native digest(algorithm, data). 0 on success, -1 on failure. */ int jcr_install(JSContext *ctx...`
  - `FREEDOM_JS_CRYPTO_H` (macro, line 3) `#define FREEDOM_JS_CRYPTO_H`
- Imported by: `src/js_crypto.c`, `src/js_env.c`

## include/js_cssom.h
- Doc: js_cssom -- CSSStyleDeclaration objects shaped like Firefox's (spec/js_cssom.md).
- Layer: utility
- Language: h
- Symbols:
  - `jcso_install` (function, line 14) `int jcso_install(js_context *ctx);`
  - `FREEDOM_JS_CSSOM_H` (macro, line 3) `#define FREEDOM_JS_CSSOM_H`
- Depends on: `include/js_sandbox.h`
- Imported by: `src/js_cssom.c`, `src/js_dom.c`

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
  - `jd_opaque` (struct, line 48)
  - `jd_status` (enum, line 25)
  - `jd_click_state` (type_alias, line 35) `typedef struct jd_click_state jd_click_state;`
  - `processed` (type_alias, line 41) `typedef struct jd_iframe_track { dom_node_id processed[JD_IFRAME_TRACK_MAX];`
  - `opaque` (function, line 83) `* the engine runtime opaque (unreachable from script);`
  - `global` (function, line 90) `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...`
  - `jd_install_repl_api` (function, line 99) `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...`
  - `place` (function, line 104) `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...`
  - `getComputedStyle` (function, line 125) `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...`
  - `jd_click_state_free` (function, line 152) `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);`
  - `run` (function, line 161) `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...`
  - `is` (function, line 166) `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...`
  - `preventDefault` (function, line 171) `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...`
  - `jd_fire_submit_from` (function, line 178) `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);`
  - `jd_fire_motion` (function, line 182) `void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what, double after_ms...`
  - `jd_wants_motion` (function, line 184) `int jd_wants_motion(js_context *ctx);`
  - `jd_fire_mouse_event` (function, line 207) `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...`
  - `out_status` (function, line 218) `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...`
  - `jd_process_iframes` (function, line 260) `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...`
  - `URLs` (function, line 267) `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...`
  - `jd_video_from_scripts` (function, line 281) `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...`
  - `jd_flush_custom_elements` (function, line 292) `void jd_flush_custom_elements(js_context *ctx);`
  - `FREEDOM_JS_DOM_H` (macro, line 2) `#define FREEDOM_JS_DOM_H`
  - `JD_IFRAME_TRACK_MAX` (macro, line 40) `#define JD_IFRAME_TRACK_MAX`
  - `JD_REPL_CSS_MAX` (macro, line 96) `#define JD_REPL_CSS_MAX`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/js_geom.h`, `include/js_location.h`, `include/js_sandbox.h`, `include/url.h`
- Imported by: `fuzz/fuzz_js_dom.c`, `include/js_canvas.h`, `include/js_cookie.h`, `include/js_link.h`, `include/js_location.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_webgl.h`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/js_named.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`

## include/js_dynscript.h
- Layer: utility
- Language: h
- Symbols:
  - `own` (function, line 12) `* Each one runs as a program of its own (its let/const are global, its errors carry its address), from the *...`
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
- Doc: jg_init: int32_t     ex, ey, ew, eh;   /* the rect and everything below it (scrollWidth/Height)...
- Layer: utility
- Language: h
- Symbols:
  - `jg_rect` (struct, line 34)
  - `jg_table` (struct, line 43)
  - `node` (type_alias, line 33) `typedef struct jg_rect { dom_node_id node;`
  - `jg_init` (function, line 52) `void jg_init(jg_table *t);`
  - `jg_free` (function, line 55) `void jg_free(jg_table *t);`
  - `jg_add` (function, line 60) `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);`
  - `jg_add_box` (function, line 63) `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof);`
  - `jg_scroller` (function, line 67) `void jg_scroller(jg_table *t, size_t i, double top, double max);`
  - `jg_finish` (function, line 71) `int jg_finish(jg_table *t);`
  - `jg_find` (function, line 74) `const jg_rect *jg_find(const jg_table *t, dom_node_id node);`
  - `jg_aggregate` (function, line 82) `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx);`
  - `jg_wire_len` (function, line 85) `size_t jg_wire_len(const jg_table *t);`
  - `jg_encode` (function, line 88) `int jg_encode(const jg_table *t, int32_t *out, size_t cap);`
  - `jg_decode` (function, line 94) `int jg_decode(const int32_t *in, size_t n, jg_table *out);`
  - `jg_hash` (function, line 97) `uint64_t jg_hash(const jg_table *t);`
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
- Imported by: `fuzz/fuzz_js_dom.c`, `src/js_native.c`, `src/js_web.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`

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


Next: [KB_include_p7.md](KB_include_p7.md)
