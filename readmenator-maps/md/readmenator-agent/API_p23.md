# API (page 23 of 33)
Previous: [API_p22.md](API_p22.md)

## src/js_dom.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_adopt.h`, `include/js_blob.h`, `include/js_collection.h`, `include/js_console.h`, `include/js_cssom.h`, `include/js_cssrule.h`, `include/js_doc_all.h`, `include/js_doc_write.h`, `include/js_dom.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_named.h`, `include/js_range.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_text.h`, `include/js_url.h`, `include/js_web.h`, `include/sel_syntax.h`, `include/web_storage.h`, `src/js_custom_elements.h`, `src/js_dom_ext.h`, `src/js_dom_internal.h`, `src/js_location_internal.h`, `src/js_native_internal.h`
- `jd_opaque_get` (function) `src/js_dom.c:30` `jd_opaque *jd_opaque_get(JSContext *ctx)`
- `jd_idx` (function) `src/js_dom.c:34` `dom_index *jd_idx(JSContext *ctx)`
- `jd_handle` (function) `src/js_dom.c:43` `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)` -- Coerces a JS argument to a node handle.
- `jd_handle_or_null` (function) `src/js_dom.c:50` `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)`
- `m_node_count` (function) `src/js_dom.c:56` `static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,
                            in...`
- `m_get_element_by_id` (function) `src/js_dom.c:62` `static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,
                       ...`
- `jd_query_list` (function) `src/js_dom.c:73` `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)` -- return JS_NewInt64(ctx, (int64_t)dom_node_count(jd_idx(ctx))); } static JSValue m_get_element_by_id(JSContext *ctx...
- `m_get_by_tag` (function) `src/js_dom.c:105` `static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,
                            in...`
- `m_get_by_class` (function) `src/js_dom.c:111` `static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_tag_name` (function) `src/js_dom.c:117` `static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_ns_of` (function) `src/js_dom.c:127` `static JSValue m_ns_of(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_get_attribute` (function) `src/js_dom.c:134` `static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
- `m_parent` (function) `src/js_dom.c:147` `static JSValue m_parent(JSContext *ctx, JSValueConst this_val,
                        int argc, ...`
- `m_first_child` (function) `src/js_dom.c:155` `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,
                             ...`
- `m_node_kind` (function) `src/js_dom.c:164` `static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- dom_node_id h; if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION; return jd_handle_or_null(ctx...
- `m_child_node` (function) `src/js_dom.c:171` `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_child_count` (function) `src/js_dom.c:179` `static JSValue m_child_count(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- (void)this_val; (void)argc; dom_node_id h; if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION; return...
- `m_sibling_node` (function) `src/js_dom.c:186` `static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_create_char` (function) `src/js_dom.c:194` `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- (void)this_val; (void)argc; dom_node_id h; if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION; return...
- `m_next_sibling` (function) `src/js_dom.c:208` `static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_precedes` (function) `src/js_dom.c:216` `static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_text_content` (function) `src/js_dom.c:227` `static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_set_text` (function) `src/js_dom.c:237` `static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_get_title` (function) `src/js_dom.c:251` `static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,
                           int ...`
- `m_set_title` (function) `src/js_dom.c:259` `static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,
                           int ...`
- `m_create_element` (function) `src/js_dom.c:272` `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_append_child` (function) `src/js_dom.c:287` `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_move_children` (function) `src/js_dom.c:298` `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.moveChildren(src, parent, where, ref|null): every child node of src (text * included) into parent at where (0...
- `m_take_template` (function) `src/js_dom.c:312` `static JSValue m_take_template(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {...
- `m_set_defined` (function) `src/js_dom.c:321` `static JSValue m_set_defined(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (where < DOM_AT_END || where > DOM_AFTER_REF) return JS_FALSE; return JS_NewBool(ctx...
- `m_clone_node` (function) `src/js_dom.c:329` `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (argc < 2 || jd_handle(ctx, argv[0], &t) < 0 || jd_handle(ctx, argv[1], &h) < 0) return JS_EXCEPTION; return...
- `m_insert_before` (function) `src/js_dom.c:339` `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,
                           ...` -- return JS_NewBool(ctx, dom_set_custom_defined(jd_idx(ctx), h) == DOM_OK); } /* __dom.cloneNode(h, deep): a detached...
- `m_remove_child` (function) `src/js_dom.c:351` `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_set_attribute` (function) `src/js_dom.c:360` `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
- `m_remove_attribute` (function) `src/js_dom.c:378` `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,
                        ...`
- `m_set_inner_html` (function) `src/js_dom.c:390` `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_get_inner_html` (function) `src/js_dom.c:406` `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...` -- innerHTML getter (2026-07-11): serializes the node's children (bounded in dom.c; * over-cap or invalid handle yields...
- `m_quirks` (function) `src/js_dom.c:458` `static JSValue m_quirks(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.rect(h): [x, y, w, h, scrollWidth, scrollHeight, scrollTop, scrollTopMax, clientWidth, clientHeight...
- `m_rect` (function) `src/js_dom.c:464` `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_computed` (function) `src/js_dom.c:498` `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.computed(h, prop): the cascade's computed value of `prop` (kebab-case) for h as a string, "" for an unknown...
- `m_at` (function) `src/js_dom.c:520` `static JSValue m_at(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- prop = JS_ToCString(ctx, argv[1]); if (prop == NULL) return JS_EXCEPTION; } char buf[JD_COMPUTED_VALUE_MAX]; buf[0]...
- `m_sheet_off` (function) `src/js_dom.c:536` `static JSValue m_sheet_off(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- double x = 0, y = 0; if (argc < 2 || JS_ToFloat64(ctx, &x, argv[0]) != 0 || JS_ToFloat64(ctx, &y, argv[1]) != 0)...
- `m_link_sheet` (function) `src/js_dom.c:546` `static JSValue m_link_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.linkSheet(h, op, text): op 0 = the state (JD_LS_*), 1 = the author's text or null, 2 = text * replaces it.
- `m_focused` (function) `src/js_dom.c:563` `static JSValue m_focused(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- int32_t op = 0; if (argc < 2 || jd_handle(ctx, argv[0], &h) < 0 || JS_ToInt32(ctx, &op, argv[1]) != 0) return...
- `m_mutations` (function) `src/js_dom.c:581` `static JSValue m_mutations(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_scrollers` (function) `src/js_dom.c:602` `static JSValue m_scrollers(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- static JSValue m_viewport(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) { (void)this_val...
- `m_query_selector` (function) `src/js_dom.c:627` `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,
                          ...` -- return a; } /* --- install --- typedef struct jd_method { const char *name; JSCFunction *fn; int          nargs; }...
- `m_sel_ok` (function) `src/js_dom.c:641` `static JSValue m_sel_ok(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.selOk(sel): sel is a well-formed selectors string (spec/sel_syntax.md); the page-facing * wrappers throw...
- `query_all` (function) `src/js_dom.c:656` `static JSValue query_all(JSContext *ctx, JSValueConst *argv, int deep)` -- __dom.querySelectorAll(root, sel) -> array of handles, in root's own tree (a page query); __dom.queryAllDeep pierces...
- `m_query_selector_all` (function) `src/js_dom.c:690` `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,
                      ...`
- `m_query_all_deep` (function) `src/js_dom.c:696` `static JSValue m_query_all_deep(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_matches` (function) `src/js_dom.c:702` `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,
                         int argc...`
- `m_closest` (function) `src/js_dom.c:714` `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,
                         int argc...`
- `m_attr_names` (function) `src/js_dom.c:726` `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,
                            in...`
- `jd_is_mutator` (function) `src/js_dom.c:807` `static int jd_is_mutator(const char *name)`
- `jd_freeze_mutators` (function) `src/js_dom.c:813` `static int jd_freeze_mutators(JSContext *jsctx)`
- `table` (function) `src/js_dom.c:852` `* a table (__dom.viewport() non-null);`
- `access` (function) `src/js_dom.c:945` `* Named access (attrs['onsubmit']) and indexed access (attrs[0]) both return * the element's Attr (getAttributeNode);`
- `attrNames` (function) `src/js_dom.c:947` `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so
     * a missing '...`
- `scripts` (function) `src/js_dom.c:1161` `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...`
- `context` (function) `src/js_dom.c:1201` `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...`
- `line` (function) `src/js_dom.c:1237` `* Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */ " var NLN=new WeakMap(), NC=new...`
- `enough` (function) `src/js_dom.c:1328` `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...`
- `ms` (function) `src/js_dom.c:1481` `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);`
- `cancels` (function) `src/js_dom.c:1720` `* cancels (HTML 4.10.5.4 legacy pre-activation);`
- `empty` (function) `src/js_dom.c:1741` `* inert: DOM interface constructors are empty (instanceof yields false, harmless);`
- `geometry` (function) `src/js_dom.c:1743` `* constant geometry (zero real leak);`
- `size` (function) `src/js_dom.c:1746` `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);`
- `js_env` (function) `src/js_dom.c:1749` `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the
 * document shim (uses...`
- `jd_install` (function) `src/js_dom.c:2157` `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)`
- `jd_rebind` (function) `src/js_dom.c:2250` `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)`
- `jd_flush_custom_elements` (function) `src/js_dom.c:2260` `void jd_flush_custom_elements(js_context *ctx)`
- `jd_install_console` (function) `src/js_dom.c:2278` `jd_status jd_install_console(js_context *ctx, fb_buffer *log)`
- `jd_set_computed` (function) `src/js_dom.c:2287` `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)`
- `jd_set_rect` (function) `src/js_dom.c:2298` `jd_status jd_set_rect(js_context *ctx, jd_rect_fn fn, void *fn_ctx)`
- `jd_set_layout` (function) `src/js_dom.c:2308` `jd_status jd_set_layout(js_context *ctx, jd_layout_fn fn, void *fn_ctx)`
- `jd_set_link_sheet` (function) `src/js_dom.c:2318` `jd_status jd_set_link_sheet(js_context *ctx, jd_link_sheet_fn fn, void *fn_ctx)`
- `jd_set_point` (function) `src/js_dom.c:2328` `jd_status jd_set_point(js_context *ctx, jd_point_fn fn, void *fn_ctx)`
- `jd_set_geometry` (function) `src/js_dom.c:2338` `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)`

## src/js_dom_ext.c
Depends on: `include/js_dom.h`, `include/js_dynscript.h`, `include/js_sandbox.h`, `src/js_dom_ext.h`, `src/js_native_internal.h`
- `identity` (function) `src/js_dom_ext.c:110` `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...`
- `one` (function) `src/js_dom_ext.c:276` `* cascade parses one (spec/js_dom.md 7k.1). A root with no <style> yet keeps its own id. */ " var...`
- `id` (function) `src/js_dom_ext.c:297` `* reddit and left hosts on a stale scope id (spec/js_dom.md 7k.1). */
    "  g.__shRoots=function()`
- `registration` (function) `src/js_dom_ext.c:546` `* registration (options, attributeFilter, subtree) and delivered in one microtask. An
 * observer...`
- `cancels` (function) `src/js_dom_ext.c:1004` `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);`
- `run` (function) `src/js_dom_ext.c:1358` `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
- `focus` (function) `src/js_dom_ext.c:1370` `* focus() did nothing and activeElement was always <body>. */
static const char JDX_FOCUS_SHIM[] ...`
- `jdx_install` (function) `src/js_dom_ext.c:1495` `int jdx_install(JSContext *ctx)`
- `jd_install_geolocation` (function) `src/js_dom_ext.c:1505` `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)`
- `jd_install_indexeddb` (function) `src/js_dom_ext.c:1522` `jd_status jd_install_indexeddb(js_context *ctx)`
- `jd_parser_script` (function) `src/js_dom_ext.c:1529` `void jd_parser_script(js_context *ctx, const char *src, int ok)`

## src/js_dom_ext.h
Imported by: `src/js_dom.c`, `src/js_dom_ext.c`
- `jdx_install` (function) `src/js_dom_ext.h:10` `int jdx_install(JSContext *ctx);`

## src/js_dom_internal.h
Depends on: `include/dom.h`, `include/js_dom.h`
Imported by: `src/js_dom.c`, `src/js_dynscript.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_repl.c`
- `jd_opaque_get` (function) `src/js_dom_internal.h:11` `jd_opaque *jd_opaque_get(JSContext *ctx);`
- `jd_idx` (function) `src/js_dom_internal.h:12` `dom_index *jd_idx(JSContext *ctx);`
- `jd_handle` (function) `src/js_dom_internal.h:14` `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out);` -- Private to the js_dom family (js_dom.c, js_fetch.c, js_events.c, js_embed.c): * the context accessors every native...
- `jd_install_intact` (function) `src/js_dom_internal.h:19` `int jd_install_intact(JSContext *ctx);` -- The host key __intact(integrity, bytes or text, url) -> may it be used (spec/sri.md); a refusal is a console * error.

## src/js_dynscript.c
Depends on: `include/js_dynscript.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `order` (function) `src/js_dynscript.c:21` `* run in insertion order (HTML's "list of scripts that will execute in order as soon as
 * possib...`
- `eval_as` (function) `src/js_dynscript.c:115` `static JSValue eval_as(JSContext *ctx, int argc, JSValueConst *argv, int flags)`
- `m_run` (function) `src/js_dynscript.c:144` `static JSValue m_run(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- memcpy(base, name, n); base[n] = '\0'; JSValue meta = JS_GetImportMeta(ctx, (JSModuleDef *)JS_VALUE_GET_PTR(r)); if...
- `m_module` (function) `src/js_dynscript.c:153` `static JSValue m_module(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- JS_FreeCString(ctx, code); return r; } /* run(code, name): a classic script, a program of its own. static JSValue...
- `m_checkpoint` (function) `src/js_dynscript.c:158` `static JSValue m_checkpoint(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
- `jds_parser_done` (function) `src/js_dynscript.c:175` `void jds_parser_done(JSContext *ctx, const char *src, int ok)`
- `jds_install` (function) `src/js_dynscript.c:188` `int jds_install(JSContext *ctx)`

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
- `m_noop` (function) `src/js_env.c:91` `static JSValue m_noop(JSContext *ctx, JSValueConst this_val,
                      int argc, JSVa...`
- `m_get_random_values` (function) `src/js_env.c:109` `static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,
                       ...`
- `m_random_uuid` (function) `src/js_env.c:139` `static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,
                             ...`
- `reject_named` (function) `src/js_env.c:158` `static JSValue reject_named(JSContext *ctx, const char *name, const char *msg)` -- Rejected promise carrying an Error of the given name (WebCrypto reports through DOMException * names; the engine has...
- `m_subtle_digest` (function) `src/js_env.c:175` `static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,
                           ...` -- crypto.subtle.digest(algorithm, data): a Promise of the ArrayBuffer digest.
- `def_val` (function) `src/js_env.c:228` `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)` -- Always takes ownership of v: JS_DefinePropertyValueStr consumes it (freeing it even when the define fails).
- `def_str` (function) `src/js_env.c:234` `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)`
- `def_int` (function) `src/js_env.c:238` `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)`
- `def_fn` (function) `src/js_env.c:242` `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,
                  JSCFuncti...`
- `build_languages` (function) `src/js_env.c:249` `static JSValue build_languages(JSContext *ctx, const char *langs)` -- navigator.languages: a sealed array built by splitting fp_accept_language() * (e.g. "en-US,en") on commas.
- `m_branded` (function) `src/js_env.c:273` `static JSValue m_branded(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
   ...` -- if (JS_DefinePropertyValueUint32(ctx, arr, idx++, tok, JS_PROP_ENUMERABLE) < 0) { JS_FreeValue(ctx, arr); return...
- `iface_obj` (function) `src/js_env.c:289` `static JSValue iface_obj(JSContext *ctx, JSValue members, const char *iface)` -- Turns `members` (taken) into a singleton of the interface: an empty object whose own private prototype holds them...
- `build_navigator` (function) `src/js_env.c:325` `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,
        ...`
- `build_screen` (function) `src/js_env.c:411` `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)`
- `build_crypto` (function) `src/js_env.c:457` `static int build_crypto(JSContext *ctx, JSValueConst global)`
- `build_perf_timing` (function) `src/js_env.c:472` `static int build_perf_timing(JSContext *ctx, JSValueConst perf)`
- `build_perf_navigation` (function) `src/js_env.c:487` `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)`
- `build_performance` (function) `src/js_env.c:499` `static int build_performance(JSContext *ctx, JSValueConst global, int exact)`
- `override_date_now` (function) `src/js_env.c:524` `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)` -- Replaces the built-in Date.now with the coarsened version, non-writable and * non-configurable so a script cannot...
- `make_readback` (function) `src/js_env.c:568` `static JSValue make_readback(JSContext *ctx, uint64_t key)`
- `build_readback_obj` (function) `src/js_env.c:576` `static int build_readback_obj(JSContext *ctx, JSValueConst global,
                              ...`
- `je_install` (function) `src/js_env.c:589` `je_status je_install(js_context *ctx, int screen_w, int screen_h)`
- `je_install_identity` (function) `src/js_env.c:593` `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,
                      ...`
- `je_install_identity_trusted` (function) `src/js_env.c:598` `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,
              ...`
- `je_install_canvas` (function) `src/js_env.c:619` `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)`

## src/js_event_model.c
Depends on: `include/js_event_model.h`, `src/js_native_internal.h`
- `jev_install` (function) `src/js_event_model.c:168` `int jev_install(js_context *jc)`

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
- `task` (function) `src/js_fetch.c:429` `* current task (the page never waits on it);`
- `jd_install_xhr` (function) `src/js_fetch.c:453` `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)`
- `jd_net_deliver` (function) `src/js_fetch.c:457` `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...`
- `jd_install_xhr_ex` (function) `src/js_fetch.c:480` `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,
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
- `numbers` (function) `src/js_location.c:256` `* numbers (never as source);`
- `jd_take_scroll` (function) `src/js_location.c:260` `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])`
- `jd_take_inner_scroll` (function) `src/js_location.c:289` `size_t jd_take_inner_scroll(js_context *ctx, int32_t *out, size_t cap)`
- `jd_take_history` (function) `src/js_location.c:320` `char *jd_take_history(js_context *ctx, int *go)`
- `jd_frag_push` (function) `src/js_location.c:351` `int jd_frag_push(js_context *ctx, const char *url, int replace)`
- `jd_pop_state` (function) `src/js_location.c:375` `int jd_pop_state(js_context *ctx, int index)`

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
- `run` (function) `src/js_reflect.c:439` `static int run(js_context *jc, const char *src, size_t len, const char *name)`
- `jrf_install` (function) `src/js_reflect.c:449` `int jrf_install(js_context *ctx)`
- `jrf_install_navigator` (function) `src/js_reflect.c:454` `int jrf_install_navigator(js_context *ctx)`

## src/js_repl.c
Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `engine` (function) `src/js_repl.c:88` `* engine (el.matches) says which rules apply. A comment is blanked, not removed, so an offset int...`
- `run` (function) `src/js_repl.c:235` `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
- `m_fb_sheet` (function) `src/js_repl.c:245` `static JSValue m_fb_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __fbSheet(h[, text]): the CSS <link> h contributes, of any origin -- the tools read what the user * already sees...
- `jd_install_repl_api` (function) `src/js_repl.c:259` `jd_status jd_install_repl_api(js_context *ctx)`
- `jd_set_repl_css` (function) `src/js_repl.c:271` `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)`


Next: [API_p24.md](API_p24.md)
