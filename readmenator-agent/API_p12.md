# API (page 12 of 33)
Previous: [API_p11.md](API_p11.md)

## include/js_adopt.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_adopt.c`, `src/js_dom.c`, `src/tab_child_css.c`
- `jad_install` (function) `include/js_adopt.h:19` `int jad_install(js_context *ctx);` -- document or on a shadow root.
- `text` (function) `include/js_adopt.h:22` `* composed text (owned, NUL-terminated, possibly empty: *out may be NULL with *len 0);`
- `change` (function) `include/js_adopt.h:23` `* change (nothing allocated). Shadow-root sheets come out rewritten to their scope. */ int jad_take(js_context *ctx...`

## include/js_blob.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_blob.c`, `src/js_dom.c`
- `jbl_install` (function) `include/js_blob.h:26` `int jbl_install(js_context *ctx);` -- #error "Freedom is pure C (C11).
- `jbl_install_input` (function) `include/js_blob.h:28` `int jbl_install_input(js_context *ctx);` -- #include <stddef.h> #include "js_sandbox.h" /* The address the worker asks the parent for a picked file's bytes...

## include/js_canvas.h
Depends on: `include/canvas_text.h`, `include/js_dom.h`
Imported by: `src/js_canvas.c`, `src/tab_internal.h`
- `jc_take_dirty` (function) `include/js_canvas.h:28` `int jc_take_dirty(js_context *ctx);` -- Installs the 2D context for every scripted page; with load_images != 0 (a trusted page, where fetch exists) <img>...
- `jc_canvas_pixels` (function) `include/js_canvas.h:33` `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h);` -- The pixels of the canvas whose element is live handle `node`: premultiplied ARGB32 with stride == width*4, valid...

## include/js_clipboard.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_clipboard.c`, `src/tab_internal.h`
- `jcb_install` (function) `include/js_clipboard.h:10` `int jcb_install(js_context *ctx);` -- navigator.clipboard.write/writeText, ClipboardItem and execCommand('copy'|'cut') for a page with the network...

## include/js_collection.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_collection.c`, `src/js_dom.c`
- `jcl_install` (function) `include/js_collection.h:9` `int jcl_install(js_context *ctx);` -- Defines __liveColl(read), a collection over what read() returns now, and the members of * HTMLCollection.prototype.

## include/js_console.h
Imported by: `src/js_console.c`, `src/js_dom.c`
- `code` (function) `include/js_console.h:13` `* * What a page logs is formatted without running its code (no getter, no toString, no proxy trap) and stored with *...`
- `jcn_page_frame` (function) `include/js_console.h:22` `int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col);` -- js_console -- the page's `console` (Console Standard) writing into Freebug.

## include/js_crypto.h
Imported by: `src/js_crypto.c`, `src/js_env.c`
- `digest` (function) `include/js_crypto.h:10` `* digest_fn is the native digest(algorithm, data). 0 on success, -1 on failure. */ int jcr_install(JSContext *ctx...`

## include/js_csp.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_csp.c`, `src/tab_child_csp.c`
- `js_csp` (function) `include/js_csp.h:11` `* js_csp (jcsp_) -- a page's Content-Security-Policy where its own script asks (spec/csp.md): eval and Function, *...`

## include/js_cssom.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_cssom.c`, `src/js_dom.c`
- `jcso_install` (function) `include/js_cssom.h:14` `int jcso_install(js_context *ctx);` -- Installs getComputedStyle and the factory behind every element's `style` (__cssInline), and rebuilds...

## include/js_cssrule.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_cssrule.c`, `src/js_dom.c`
- `jcu_install` (function) `include/js_cssrule.h:15` `int jcu_install(js_context *ctx);` -- js_cssrule -- the CSSOM rule tree behind every sheet script can read (spec/js_cssrule.md).

## include/js_debug.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_debug.c`, `src/tab_internal.h`, `tests/test_js_debug.c`
- `jdbg_new` (function) `include/js_debug.h:27` `js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx);` -- A script stopped: state[0,n) says where ("<line>\t<file>\n", then the text the panel shows).
- `jdbg_free` (function) `include/js_debug.h:28` `void jdbg_free(js_debug *d);`
- `jdbg_set_breaks` (function) `include/js_debug.h:31` `int jdbg_set_breaks(js_debug *d, const char *text, size_t n);` -- A script stopped: state[0,n) says where ("<line>\t<file>\n", then the text the panel shows).
- `jdbg_paused_ms` (function) `include/js_debug.h:34` `unsigned long jdbg_paused_ms(const js_debug *d);` -- A script stopped: state[0,n) says where ("<line>\t<file>\n", then the text the panel shows).
- `jdbg_expose` (function) `include/js_debug.h:38` `int jdbg_expose(js_debug *d);` -- Puts __fbSources on the global for the REPL's shim to take: () = [{name,line,chars}], (i) = the text or null, * (i...

## include/js_doc_all.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_doc_all.c`, `src/js_dom.c`
- `prototypes` (function) `include/js_doc_all.h:8` `* prototypes (jrf_install). 0 or -1. */ int jda_install(js_context *ctx);`

## include/js_doc_write.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_doc_write.c`, `src/js_dom.c`
- `jdw_install` (function) `include/js_doc_write.h:15` `int jdw_install(js_context *jc);` -- js_doc_write -- document.write, writeln, open and close (spec/js_doc_write.md).  #include "js_sandbox.h" /* After...

## include/js_dom.h
Depends on: `include/dom.h`, `include/freebug.h`, `include/js_geom.h`, `include/js_location.h`, `include/js_sandbox.h`, `include/url.h`
Imported by: `fuzz/fuzz_js_dom.c`, `include/js_canvas.h`, `include/js_cookie.h`, `include/js_link.h`, `include/js_location.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_webaudio.h`, `include/js_webgl.h`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/js_named.c`, `src/js_repl.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`
- `opaque` (function) `include/js_dom.h:87` `* the engine runtime opaque (unreachable from script);`
- `global` (function) `include/js_dom.h:94` `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...`
- `jd_install_repl_api` (function) `include/js_dom.h:103` `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...`
- `place` (function) `include/js_dom.h:108` `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...`
- `getComputedStyle` (function) `include/js_dom.h:129` `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...`
- `date` (function) `include/js_dom.h:142` `* date (jd_set_geometry). */ jd_status jd_set_layout(js_context *ctx, jd_layout_fn fn, void *fn_ctx);`
- `jd_click_state_free` (function) `include/js_dom.h:162` `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);`
- `run` (function) `include/js_dom.h:171` `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...`
- `is` (function) `include/js_dom.h:176` `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...`
- `preventDefault` (function) `include/js_dom.h:181` `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...`
- `jd_fire_submit_from` (function) `include/js_dom.h:188` `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);` -- A submission the user started on control `from` (Enter in a field, a press on a submit input): the form's button...
- `jd_fire_motion` (function) `include/js_dom.h:192` `void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what, double after_ms...` -- An event of a CSS animation or transition of node will happen after_ms from now (spec/motion.md 5): ev and * what as...
- `jd_wants_motion` (function) `include/js_dom.h:194` `int jd_wants_motion(js_context *ctx);` -- An event of a CSS animation or transition of node will happen after_ms from now (spec/motion.md 5): ev and * what as...
- `jd_fire_mouse_event` (function) `include/js_dom.h:217` `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...`
- `out_status` (function) `include/js_dom.h:228` `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...`
- `jd_process_iframes` (function) `include/js_dom.h:270` `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...`
- `URLs` (function) `include/js_dom.h:277` `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...`
- `jd_video_from_scripts` (function) `include/js_dom.h:291` `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...` -- Creates <iframe> elements in the DOM from video data (`video[N]` / `video_data`) found in inline script text...
- `jd_flush_custom_elements` (function) `include/js_dom.h:302` `void jd_flush_custom_elements(js_context *ctx);` -- Reconciles Custom Elements (spec/js_custom_elements.md): upgrades the elements whose tag was just defined and fires...
- `jd_parser_script` (function) `include/js_dom.h:305` `void jd_parser_script(js_context *ctx, const char *src, int ok);` -- Reconciles Custom Elements (spec/js_custom_elements.md): upgrades the elements whose tag was just defined and fires...

## include/js_dynscript.h
Imported by: `src/js_dom_ext.c`, `src/js_dynscript.c`
- `own` (function) `include/js_dynscript.h:12` `* Each one runs as a program of its own (its let/const are global, its errors carry its address), from the *...`
- `jds_parser_done` (function) `include/js_dynscript.h:20` `void jds_parser_done(JSContext *ctx, const char *src, int ok);` -- js_dynscript -- the <script> elements a script inserts (HTML 4.12.1).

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
- `jg_init` (function) `include/js_geom.h:58` `void jg_init(jg_table *t);` -- int32_t     lw, lh;           /* w, h before any transform: offsetWidth (CSSOM View 7) int32_t     fx, fy, fw, fh...
- `jg_free` (function) `include/js_geom.h:61` `void jg_free(jg_table *t);` -- } jg_rect; typedef struct jg_table { jg_rect *r; size_t   n, cap; int32_t  scroll_x, scroll_y;  /* document scroll...
- `jg_add` (function) `include/js_geom.h:66` `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);` -- Appends one rect.
- `jg_add_box` (function) `include/js_geom.h:69` `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof);` -- Appends one rect.
- `jg_scroller` (function) `include/js_geom.h:73` `void jg_scroller(jg_table *t, size_t i, double top, double max);` -- Makes rect i a scroll container at offset top of max (> 0).
- `transform` (function) `include/js_geom.h:76` `* transform (== m for what lies inside the transformed box): transforms do not move the flow, so a boxless *...`
- `jg_local` (function) `include/js_geom.h:82` `int jg_local(const jg_rect *r, double px, double py, double *lx, double *ly);` -- The point (px, py) in r's own box, (0, 0) its top-left corner and (lw, lh) its bottom-right, whatever * transform it...
- `jg_finish` (function) `include/js_geom.h:86` `int jg_finish(jg_table *t);` -- Sorts by node and merges rects of the same node into their bounding box; a JG_BOX rect * stands for the node...
- `jg_find` (function) `include/js_geom.h:89` `const jg_rect *jg_find(const jg_table *t, dom_node_id node);` -- Sorts by node and merges rects of the same node into their bounding box; a JG_BOX rect * stands for the node...
- `jg_aggregate` (function) `include/js_geom.h:97` `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx);` -- Carries every rect to its ancestors (parent(ctx, n) until DOM_NODE_NONE, at most JG_MAX_DEPTH steps, so a cyclic...
- `jg_wire_len` (function) `include/js_geom.h:100` `size_t jg_wire_len(const jg_table *t);` -- Carries every rect to its ancestors (parent(ctx, n) until DOM_NODE_NONE, at most JG_MAX_DEPTH steps, so a cyclic...
- `jg_encode` (function) `include/js_geom.h:103` `int jg_encode(const jg_table *t, int32_t *out, size_t cap);` -- Carries every rect to its ancestors (parent(ctx, n) until DOM_NODE_NONE, at most JG_MAX_DEPTH steps, so a cyclic...
- `jg_decode` (function) `include/js_geom.h:109` `int jg_decode(const int32_t *in, size_t n, jg_table *out);` -- Parses a wire array into out (which must be jg_init'ed or empty; previous contents are freed).
- `jg_hash` (function) `include/js_geom.h:112` `uint64_t jg_hash(const jg_table *t);` -- Parses a wire array into out (which must be jg_init'ed or empty; previous contents are freed).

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
- `jm_touch` (function) `include/js_media.h:30` `void jm_touch(js_context *ctx, dom_node_id node);` -- The page shows this <video>: it loads as its attributes say, even when no script ever touched it. * DOM_NODE_NONE...

## include/js_mse.h
Depends on: `include/js_dom.h`, `include/mse_wire.h`
Imported by: `include/js_webaudio.h`, `src/js_mse.c`, `src/tab_internal.h`
- `here` (function) `include/js_mse.h:10` `* into segments here (fmp4) and stored, timed and played by the parent. js_media drives a <video> * whose source is...`
- `jme_state_new` (function) `include/js_mse.h:22` `jme_state *jme_state_new(jme_request_fn fn, void *ctx);`
- `jme_state_free` (function) `include/js_mse.h:23` `void jme_state_free(jme_state *s);`

## include/js_named.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_named.c`, `src/tab_internal.h`, `tests/test_js_dom.c`
- `jnm_install` (function) `include/js_named.h:14` `int jnm_install(js_context *ctx);` -- js_named -- named access on the Window object (HTML 7.2.2.3, spec/js_named.md).
- `field` (function) `include/js_named.h:17` `* field (HTML 3.1.7, 4.10.3). Names resolve once jnm_install ran. 0, or -1. */ int jnm_prepare(js_context *ctx);`

## include/js_native.h
Depends on: `include/js_sandbox.h`
Imported by: `fuzz/fuzz_js_dom.c`, `src/js_native.c`, `src/js_web.c`, `src/tab_internal.h`, `tests/test_js_debug.c`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`
- `failure` (function) `include/js_native.h:22` `* engine failure (the page then simply runs with the unsealed surface). */ int jn_seal(js_context *ctx);`

## include/js_navigation.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_navigation.c`, `src/tab_internal.h`
- `jnv_install` (function) `include/js_navigation.h:16` `int jnv_install(js_context *js);` -- js_navigation -- window.navigation (HTML 7.2.6, spec/js_navigation.md) over the page's own history (js_location).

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
Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_sandbox.c`, `include/js_addons.h`, `include/js_adopt.h`, `include/js_blob.h`, `include/js_clipboard.h`, `include/js_collection.h`, `include/js_csp.h`, `include/js_cssom.h`, `include/js_cssrule.h`, `include/js_debug.h`, `include/js_doc_all.h`, `include/js_doc_write.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_ext.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_location.h`, `include/js_named.h`, `include/js_native.h`, `include/js_navigation.h`, `include/js_range.h`, `include/js_reflect.h`, `include/js_text.h`, `include/js_trusted.h`, `include/js_url.h`, `include/js_web.h`, `include/js_webauthn.h`, `src/js_canvas.c`, `src/js_console.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_link.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_repl.c`, `src/js_sandbox.c`, `src/js_webaudio.c`, `src/tab_internal.h`, `tests/test_js_debug.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_intl.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_js_sandbox.c`
- `js_stack_limit_for` (function) `include/js_sandbox.h:75` `size_t js_stack_limit_for(size_t soft_stack);` -- Engine stack cap for a process whose soft stack limit is `soft_stack` bytes (0 = unknown): * 75 % of it (the rest is...
- `js_prime_stack_limit` (function) `include/js_sandbox.h:79` `void js_prime_stack_limit(void);` -- Reads the process stack limit now.
- `js_context_free` (function) `include/js_sandbox.h:96` `void js_context_free(js_context *ctx);` -- Creates an isolated, hardened sandbox (memory/stack/time limits armed; no I/O modules). lim == NULL =>...
- `loaded` (function) `include/js_sandbox.h:134` `* NULL when it cannot be loaded (policy refusal, network error, not JavaScript). */ typedef char...`
- `js_set_module_host` (function) `include/js_sandbox.h:139` `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve, js_module_fetch_fn fetch, void *host);` -- Installs the host every static import and dynamic import() goes through. host must * outlive ctx.
- `js_loc_from_stack` (function) `include/js_sandbox.h:161` `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap, int *line, int *col);` -- Pure parser: extracts the throw site (file, line, column) from the FIRST frame of a QuickJS .stack string.
- `js_task_begin` (function) `include/js_sandbox.h:167` `void js_task_begin(js_context *ctx);` -- Starts one host task (an event, a message, a tick): JS the host enters without a deadline of its own -- a listener...
- `js_task_count` (function) `include/js_sandbox.h:170` `unsigned js_task_count(const js_context *ctx);` -- Starts one host task (an event, a message, a tick): JS the host enters without a deadline of its own -- a listener...
- `js_extend_deadline` (function) `include/js_sandbox.h:173` `void js_extend_deadline(js_context *ctx, unsigned long ms);` -- Starts one host task (an event, a message, a tick): JS the host enters without a deadline of its own -- a listener...
- `js_set_source_hook` (function) `include/js_sandbox.h:177` `void js_set_source_hook(js_context *ctx, js_source_fn fn, void *opaque);`
- `js_set_time_budget` (function) `include/js_sandbox.h:184` `void js_set_time_budget(js_context *ctx, uint64_t budget_ms);` -- Adjusts the wall-clock budget armed on each subsequent js_eval.
- `out` (function) `include/js_sandbox.h:189` `* into out (NUL-terminated, truncated at cap);`
- `js_profile_enable` (function) `include/js_sandbox.h:192` `void js_profile_enable(js_context *ctx);` -- Sampling profiler (FREEDOM_JS_PROFILE=2).
- `js_profile_report` (function) `include/js_sandbox.h:193` `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
- `silently` (function) `include/js_sandbox.h:197` `* fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows * its real first...`
- `js_throws_report` (function) `include/js_sandbox.h:202` `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
- `global` (function) `include/js_sandbox.h:207` `* Freebug REPL installs: its shim takes them once and deletes them from the global (like * __netLog), because the...`
- `js_result_free` (function) `include/js_sandbox.h:213` `void js_result_free(js_result *res);` -- Devtools for a TRUSTED page. js_devtools_enable turns the profiler and the throw tracer on when the page loads...
- `js_pump_jobs` (function) `include/js_sandbox.h:221` `int js_pump_jobs(js_context *ctx, int max_jobs);` -- Runs up to max_jobs pending microtasks/jobs (promise reactions queued by the last eval), under the context's current...
- `handle` (function) `include/js_sandbox.h:224` `* as an opaque handle (so this header stays free of backend types), or NULL. * Valid only while ctx is alive....`
- `js_set_current_script` (function) `include/js_sandbox.h:233` `void js_set_current_script(js_context *ctx, const char *src, const char *type);` -- Sets document.currentScript on the global object so external scripts can read their own src / type / data-*...
- `js_world_prepare` (function) `include/js_sandbox.h:254` `int js_world_prepare(js_context *ctx);` -- -- isolated worlds (spec/webext.md 6) --- A world is a realm of this runtime for host code that must not share a...
- `js_world_open` (function) `include/js_sandbox.h:255` `int js_world_open(js_context *ctx, uint32_t key);`
- `js_world_share` (function) `include/js_sandbox.h:258` `int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name);` -- js_world_share: defines, on the global of world `to`, a configurable property `name` holding the * global of world...

## include/js_text.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_text.c`
- `jtx_install` (function) `include/js_text.h:8` `int jtx_install(js_context *ctx);` -- /* js_text -- the page-visible TextDecoder and TextEncoder classes (spec/text_codec.md). #ifndef FREEDOM_JS_TEXT_H...

## include/js_trusted.h
Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `include/web_storage.h`
Imported by: `fuzz/fuzz_js_dom.c`, `src/js_trusted.c`, `src/tab_internal.h`, `tests/test_js_dom.c`
- `null` (function) `include/js_trusted.h:25` `* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up...`
- `jt_scan_frames` (function) `include/js_trusted.h:44` `void jt_scan_frames(js_context *ctx);` -- Marks the <iframe> elements added since the last scan and queues their opens and closes.
- `scripts` (function) `include/js_trusted.h:47` `* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status...`
- `jt_take_opens` (function) `include/js_trusted.h:52` `char *jt_take_opens(js_context *ctx);` -- Drains the recorded window.open targets as "token\turl\n" lines (token 0 = noopener, url * "" = about:blank), or...
- `parent` (function) `include/js_trusted.h:119` `* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);`
- `jt_take_ws` (function) `include/js_trusted.h:125` `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);` -- Drains up to cap recorded operations into ops (each data owned; release with jt_ws_ops_free).
- `jt_ws_ops_free` (function) `include/js_trusted.h:126` `void jt_ws_ops_free(jt_ws_op *ops, size_t n);`
- `jt_ws_event` (function) `include/js_trusted.h:131` `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);` -- Delivers a socket event from the parent: data enters JS as a VALUE (a string for text, an ArrayBuffer for binary...
- `jt_take_storage` (function) `include/js_trusted.h:145` `int jt_take_storage(js_context *ctx, wst_area area, char **out, size_t *len);` -- When the store changed since the last call, returns 1 with an owned snapshot of * the whole store in *out (length...
- `realm` (function) `include/js_trusted.h:148` `* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and...`

## include/js_url.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_url.c`
- `ju_install` (function) `include/js_url.h:8` `int ju_install(js_context *ctx);` -- /* js_url -- the page-visible URL and URLSearchParams classes (spec/url_whatwg.md). #ifndef FREEDOM_JS_URL_H #define...

## include/js_wasm.h
Depends on: `include/js_dom.h`
Imported by: `src/js_wasm.c`, `src/tab_internal.h`
- `page` (function) `include/js_wasm.h:12` `* Installed for a trusted page (allow.conf AND js.conf) only, before the page's scripts. */ /* Installs...`

## include/js_web.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_trusted.c`, `src/js_web.c`, `src/js_webaudio.c`, `src/tab_internal.h`
- `jwb_install` (function) `include/js_web.h:22` `int jwb_install(js_context *ctx);` -- #ifndef FREEDOM_JS_WEB_H #define FREEDOM_JS_WEB_H #ifdef __cplusplus #error "C only" #endif #include "js_sandbox.h"...
- `jwb_install_page` (function) `include/js_web.h:24` `int jwb_install_page(js_context *ctx);` -- #define FREEDOM_JS_WEB_H #ifdef __cplusplus #error "C only" #endif #include "js_sandbox.h" /* Most bytes one chunk...
- `jwb_install_workers` (function) `include/js_web.h:26` `int jwb_install_workers(js_context *ctx);` -- #ifdef __cplusplus #error "C only" #endif #include "js_sandbox.h" /* Most bytes one chunk may inflate to before the...
- `jwb_no_network` (function) `include/js_web.h:28` `int jwb_no_network(js_context *ctx);` -- #endif #include "js_sandbox.h" /* Most bytes one chunk may inflate to before the stream errors. #define...
- `jwb_install_inline` (function) `include/js_web.h:32` `int jwb_install_inline(js_context *jc);` -- Compiles the page's on<type>="..." attributes (spec/js_dom.md).
- `jwb_install_audio` (function) `include/js_web.h:35` `int jwb_install_audio(js_context *jc);` -- Compiles the page's on<type>="..." attributes (spec/js_dom.md).

## include/js_webaudio.h
Depends on: `include/js_dom.h`, `include/js_mse.h`, `include/media_pcm.h`
Imported by: `src/js_webaudio.c`, `src/tab_internal.h`
- `jau_state_new` (function) `include/js_webaudio.h:25` `jau_state *jau_state_new(jme_request_fn play, jau_decode_fn decode, void *ctx);`
- `jau_state_free` (function) `include/js_webaudio.h:26` `void jau_state_free(jau_state *s);`

## include/js_webauthn.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_webauthn.c`, `src/tab_child.c`, `tests/test_js_dom.c`
- `jwa_install` (function) `include/js_webauthn.h:13` `int jwa_install(js_context *ctx);` -- Defines Credential, PublicKeyCredential and the authenticator responses, and replaces the * CredentialsContainer...

## include/json_lite.h
Imported by: `fuzz/fuzz_ext_api.c`, `fuzz/fuzz_ext_inject.c`, `fuzz/fuzz_json_lite.c`, `fuzz/fuzz_web_request.c`, `include/dnr_redirect.h`, `include/ext_action.h`, `include/ext_menu.h`, `src/bookmark_io.c`, `src/dnr.c`, `src/ext_api.c`, `src/ext_inject.c`, `src/ext_install.c`, `src/json_lite.c`, `src/tab_child_css.c`, `src/tab_child_js.c`, `src/web_request.c`, `src/webext.c`, `src/webext_store.c`, `tests/test_json_lite.c`, `tests/test_web_request.c`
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
Imported by: `fuzz/fuzz_link_preview.c`, `fuzz/fuzz_url.c`, `gui/bui_window.h`, `src/frame_host.c`, `src/freedom.c`, `src/link_nav.c`, `src/link_preview.c`, `src/page_load.c`, `src/tab_internal.h`, `tests/test_link_nav.c`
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

## include/load_status.h
Imported by: `fuzz/fuzz_ext_prompt.c`, `gui/bui_window.h`, `src/load_status.c`, `tests/test_load_status.c`
- `lds_step` (function) `include/load_status.h:34` `double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_t t_ms);` -- Advances st to what navigation nav (0: none is loading) shows at t_ms; returns the fraction in * [0, 1]. now/total...
- `lds_alpha` (function) `include/load_status.h:37` `double lds_alpha(const lds_state *st, uint64_t t_ms);` -- Advances st to what navigation nav (0: none is loading) shows at t_ms; returns the fraction in * [0, 1]. now/total...
- `lds_text` (function) `include/load_status.h:40` `size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap);` -- Advances st to what navigation nav (0: none is loading) shows at t_ms; returns the fraction in * [0, 1]. now/total...

## include/local_store.h
Imported by: `gui/bui_unlock.c`, `include/disk_store.h`, `include/ext_persist.h`, `include/http_cache.h`, `include/pq_seal.h`, `include/profile.h`, `src/disk_store.c`, `src/local_store.c`, `tests/test_disk_store.c`, `tests/test_local_store.c`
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
- `md_pace_due_ms` (function) `include/media_decoder.h:84` `static inline uint64_t md_pace_due_ms(md_pacer *p, uint64_t now_ms,
                             ...` -- Returns the wall-clock instant (ms) at which the frame carrying pts_us is due for display.
- `media_decoder_run` (function) `include/media_decoder.h:104` `void media_decoder_run(int out_fd, int cmd_fd);` -- Entry point for the decoder child process.
- `media_decoder_spawn` (function) `include/media_decoder.h:109` `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd);` -- Spawns a media decoder child via fork+exec.

## include/media_frames.h
Imported by: `fuzz/fuzz_media_frames.c`, `gui/bui_window.h`, `include/js_media.h`, `include/media_pcm.h`, `src/media_frames.c`, `src/media_frames_run.c`, `src/tab_internal.h`, `tests/test_frame_host.c`, `tests/test_media_frames.c`, `tests/test_tab.c`
- `mf_init` (function) `include/media_frames.h:38` `void mf_init(mf_set *s);`
- `mf_free` (function) `include/media_frames.h:40` `void mf_free(mf_set *s);` -- typedef struct mf_frame { int64_t  pts_us; uint32_t w, h; uint8_t *argb; } mf_frame; typedef struct mf_set {...
- `mf_admit` (function) `include/media_frames.h:45` `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h);` -- 1 = keep a w x h frame at pts_us, 0 = skip it (too soon after the last kept frame, or the set is full), -1 = invalid...
- `mf_push` (function) `include/media_frames.h:49` `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb);` -- Appends a frame mf_admit returned 1 for, taking ownership of argb (w*h*4 bytes).
- `mf_at` (function) `include/media_frames.h:53` `int mf_at(const mf_set *s, int64_t t_us);` -- The frame to show at t_us: the last one with pts <= t_us, the first when t_us precedes all; * -1 when empty.
- `mf_write` (function) `include/media_frames.h:57` `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s);`
- `mf_read` (function) `include/media_frames.h:60` `int mf_read(mf_io_fn rd, void *ctx, mf_set *out);` -- Reads and validates (every frame must pass mf_admit against the frames before it).
- `mf_decode_media` (function) `include/media_frames.h:64` `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out);` -- Decodes the media bytes in a fresh isolated decoder process (media_decoder_spawn), keeping * frames by mf_admit...

## include/media_pcm.h
Depends on: `include/media_frames.h`
Imported by: `fuzz/fuzz_media_frames.c`, `gui/bui_window.h`, `include/js_webaudio.h`, `src/media_frames_run.c`, `src/media_pcm.c`, `tests/test_media_frames.c`, `tests/test_tab.c`
- `mpc_init` (function) `include/media_pcm.h:31` `void mpc_init(mpc_set *s);`
- `mpc_free` (function) `include/media_pcm.h:32` `void mpc_free(mpc_set *s);`
- `mpc_push` (function) `include/media_pcm.h:35` `int mpc_push(mpc_set *s, uint32_t rate, uint32_t ch, const uint8_t *b, size_t n);` -- Appends n bytes at rate/ch; the first call fixes the format.
- `mpc_write` (function) `include/media_pcm.h:39` `int mpc_write(mf_io_fn wr, void *ctx, const mpc_set *s);` -- Wire: [u32 rate][u32 ch][u64 bytes][bytes]; an empty set is all zero.
- `mpc_read` (function) `include/media_pcm.h:40` `int mpc_read(mf_io_fn rd, void *ctx, mpc_set *out);`
- `mpc_decode_media` (function) `include/media_pcm.h:43` `int mpc_decode_media(const uint8_t *bytes, size_t len, mpc_set *out);` -- Wire: [u32 rate][u32 ch][u64 bytes][bytes]; an empty set is all zero.

## include/media_probe_audio.h
Imported by: `src/media_probe.c`, `src/media_probe_audio.c`
- `mpra_probe` (function) `include/media_probe_audio.h:19` `int mpra_probe(const uint8_t *d, size_t n, double *seconds);` -- 1 when it is one of them, with *seconds its length (0 = unknown, may be not finite: the caller * bounds it); 0...

## include/motion.h
Depends on: `include/css_motion.h`
Imported by: `fuzz/fuzz_motion.c`, `include/render_doc.h`, `src/motion.c`, `src/tab_internal.h`, `tests/test_motion.c`
- `mo_new` (function) `include/motion.h:22` `mo_state *mo_new(void);`
- `mo_free` (function) `include/motion.h:23` `void mo_free(mo_state *s);`
- `mo_reset` (function) `include/motion.h:25` `void mo_reset(mo_state *s);` -- #endif #include "css_motion.h" typedef struct mo_state mo_state; /* Events to fire after_ms from now.
- `mo_update` (function) `include/motion.h:29` `int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user);` -- The document as derived now.
- `mo_frame` (function) `include/motion.h:31` `int mo_frame(mo_state *s, double now);` -- The document as derived now.
- `mo_get` (function) `include/motion.h:33` `const cmo_vals *mo_get(const mo_state *s, int32_t node);` -- The document as derived now.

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
- `msp_size_serial` (function) `include/mse_player.h:52` `unsigned msp_size_serial(msp_hub *h);` -- What the browser's own controls show of an element; known = the page plays it here, playing = it * does so now or...

## include/mse_store.h
Imported by: `fuzz/fuzz_fmp4.c`, `include/mse_wire.h`, `src/mse_store.c`, `tests/test_mse.c`
- `mst_open` (function) `include/mse_store.h:51` `void mst_open(mst_store *s, size_t max_bytes);`
- `mst_close` (function) `include/mse_store.h:52` `void mst_close(mst_store *s);`
- `mst_remove` (function) `include/mse_store.h:63` `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us);` -- Copies a media segment in.
- `mst_find` (function) `include/mse_store.h:67` `long mst_find(const mst_store *s, int64_t t_us);` -- Index of the segment presenting t, or of the first one starting within MST_GAP_US after it; * -1 when nothing does.
- `mst_ranges` (function) `include/mse_store.h:69` `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max);` -- Index of the segment presenting t, or of the first one starting within MST_GAP_US after it; * -1 when nothing does....

## include/mse_wire.h
Depends on: `include/mse_store.h`
Imported by: `fuzz/fuzz_mse_wire.c`, `include/js_mse.h`, `include/mse_player.h`, `include/tab.h`, `src/mse_wire.c`, `tests/test_mse.c`
- `mw_req_ok` (function) `include/mse_wire.h:72` `int mw_req_ok(const mw_req *q);` -- #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1...
- `mw_write_req` (function) `include/mse_wire.h:74` `int mw_write_req(mw_io w, void *ctx, const mw_req *q);` -- typedef struct mw_rep { int32_t   status;             /* 0, or a positive mst_status, or -1: no player here uint32_t...
- `mw_read_req` (function) `include/mse_wire.h:75` `int mw_read_req(mw_io r, void *ctx, mw_req *q);`
- `mw_write_rep` (function) `include/mse_wire.h:76` `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p);`
- `mw_read_rep` (function) `include/mse_wire.h:77` `int mw_read_rep(mw_io r, void *ctx, mw_rep *p);`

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
- `nt_set_progress` (function) `include/nav_token.h:31` `void nt_set_progress(nt_token *t, int phase, int64_t now, int64_t total);` -- How far the navigation is (spec/load_status.md): written by its threads, read by the window. * phase is an...
- `nt_progress` (function) `include/nav_token.h:32` `int nt_progress(const nt_token *t, int64_t *now, int64_t *total);`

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


Next: [API_p13.md](API_p13.md)
