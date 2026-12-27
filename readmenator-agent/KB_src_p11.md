# Subsystem: src (page 11 of 22)
Previous: [KB_src_p10.md](KB_src_p10.md)

## src/js_custom_elements.h
- Doc: Private to js_dom.c: installs Custom Elements v1 (spec/js_custom_elements.md) on top of the...
- Layer: utility
- Language: h
- Symbols:
  - `jdce_install` (function, line 9) `int jdce_install(JSContext *ctx);`
  - `FREEDOM_JS_CUSTOM_ELEMENTS_H` (macro, line 2) `#define FREEDOM_JS_CUSTOM_ELEMENTS_H`
- Imported by: `src/js_custom_elements.c`, `src/js_dom.c`

## src/js_debug.c
- Doc: put_line: size_t cap = t->cap != 0 ? t->cap : 4096; while (cap < t->n + n + 1) cap *= 2; char *p...
- Layer: utility
- Language: c
- Symbols:
  - `source` (struct, line 20)
  - `js_debug` (struct, line 27)
  - `text` (struct, line 44)
  - `var` (struct, line 106)
  - `vars` (struct, line 107)
  - `at` (type_alias, line 107) `typedef struct vars { var at[MAX_VARS];`
  - `put` (function, line 46) `static void put(text *t, const char *s, size_t n)`
  - `puts_` (function, line 60) `static void puts_(text *t, const char *s)`
  - `put_line` (function, line 63) `static void put_line(text *t, const char *s, size_t n, size_t max)`
  - `put_value` (function, line 96) `static void put_value(js_debug *d, text *t, JSValueConst v)`
  - `is_name` (function, line 109) `static int is_name(const char *s)`
  - `take_var` (function, line 120) `static void take_var(void *opaque, JSContext *ctx, JSAtom name, JSValueConst v, bool outer)`
  - `vars_free` (function, line 140) `static void vars_free(JSContext *ctx, vars *V)`
  - `put_watch` (function, line 146) `static void put_watch(js_debug *d, text *t, const vars *V, const char *expr, size_t n)`
  - `puts_` (function, line 155) `puts_(&code, ")`
  - `line_at` (function, line 177) `static const char *line_at(const source *s, int line, size_t *n)`
  - `put_source` (function, line 189) `static void put_source(js_debug *d, text *t, const char *file, int line)`
  - `keep_source` (function, line 211) `static void keep_source(void *opaque, const char *name, int line, const char *src, size_t len)`
  - `on_line` (function, line 233) `static void on_line(void *opaque, const char *file, int line)`
  - `put_atom` (function, line 243) `static void put_atom(js_debug *d, text *t, JSAtom a, const char *none, size_t max)`
  - `write_state` (function, line 249) `static void write_state(js_debug *d, text *t, dbg_why why, const dbg_place *at, const char *file,...`
  - `ms_since` (function, line 282) `static unsigned long ms_since(const struct timespec *a)`
  - `stop_here` (function, line 288) `static void stop_here(js_debug *d, dbg_why why, const dbg_place *at, JSAtom file_atom)`
  - `on_statement` (function, line 321) `static int on_statement(JSContext *ctx, void *opaque, JSAtom file, int line, bool debugger_statem...`
  - `jdbg_new` (function, line 334) `js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx)`
  - `drop_ids` (function, line 353) `static void drop_ids(js_debug *d)`
  - `jdbg_free` (function, line 358) `void jdbg_free(js_debug *d)`
  - `jdbg_set_breaks` (function, line 369) `int jdbg_set_breaks(js_debug *d, const char *text_, size_t n)`
  - `jdbg_paused_ms` (function, line 381) `unsigned long jdbg_paused_ms(const js_debug *d)`
  - `m_sources` (function, line 383) `static JSValue m_sources(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv, int...`
  - `jdbg_expose` (function, line 410) `int jdbg_expose(js_debug *d)`
  - `_GNU_SOURCE` (macro, line 1) `#define _GNU_SOURCE`
  - `MAX_FRAMES` (macro, line 14) `#define MAX_FRAMES`
  - `MAX_VARS` (macro, line 15) `#define MAX_VARS`
  - `AROUND` (macro, line 16) `#define AROUND`
  - `LINE_SHOWN` (macro, line 17) `#define LINE_SHOWN`
  - `EXPR_NAME` (macro, line 18) `#define EXPR_NAME`
- Depends on: `include/dbg_core.h`, `include/js_debug.h`, `src/js_native_internal.h`

## src/js_doc_all.c
- Layer: utility
- Language: c
- Symbols:
  - `jda_flag` (function, line 47) `static JSValue jda_flag(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `jda_install` (function, line 53) `int jda_install(js_context *jc)`
- Depends on: `include/js_doc_all.h`, `src/js_native_internal.h`

## src/js_doc_write.c
- Layer: utility
- Language: c
- Symbols:
  - `jdw_install` (function, line 71) `int jdw_install(js_context *jc)`
- Depends on: `include/js_doc_write.h`, `src/js_native_internal.h`

## src/js_dom.c
- Doc: jd_handle: Coerces a JS argument to a node handle.
- Layer: utility
- Language: c
- Symbols:
  - `jd_method` (struct, line 618)
  - `jd_opaque_get` (function, line 30) `jd_opaque *jd_opaque_get(JSContext *ctx)`
  - `jd_idx` (function, line 34) `dom_index *jd_idx(JSContext *ctx)`
  - `jd_handle` (function, line 43) `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)`
  - `jd_handle_or_null` (function, line 50) `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)`
  - `m_node_count` (function, line 56) `static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,
                            in...`
  - `m_get_element_by_id` (function, line 62) `static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,
                       ...`
  - `jd_query_list` (function, line 73) `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)`
  - `m_get_by_tag` (function, line 105) `static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,
                            in...`
  - `m_get_by_class` (function, line 111) `static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,
                            ...`
  - `m_tag_name` (function, line 117) `static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,
                          int ar...`
  - `m_ns_of` (function, line 127) `static JSValue m_ns_of(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_get_attribute` (function, line 134) `static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
  - `m_parent` (function, line 147) `static JSValue m_parent(JSContext *ctx, JSValueConst this_val,
                        int argc, ...`
  - `m_first_child` (function, line 155) `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,
                             ...`
  - `m_node_kind` (function, line 164) `static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_child_node` (function, line 171) `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_child_count` (function, line 179) `static JSValue m_child_count(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_sibling_node` (function, line 186) `static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_create_char` (function, line 194) `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_next_sibling` (function, line 208) `static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,
                            ...`
  - `m_precedes` (function, line 216) `static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,
                          int ar...`
  - `m_text_content` (function, line 227) `static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,
                            ...`
  - `m_set_text` (function, line 237) `static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,
                          int ar...`
  - `m_get_title` (function, line 251) `static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,
                           int ...`
  - `m_set_title` (function, line 259) `static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,
                           int ...`
  - `m_create_element` (function, line 272) `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_append_child` (function, line 287) `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,
                            ...`
  - `m_move_children` (function, line 298) `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_take_template` (function, line 312) `static JSValue m_take_template(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_set_defined` (function, line 321) `static JSValue m_set_defined(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_clone_node` (function, line 329) `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_insert_before` (function, line 339) `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,
                           ...`
  - `m_remove_child` (function, line 351) `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,
                            ...`
  - `m_set_attribute` (function, line 360) `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
  - `m_remove_attribute` (function, line 378) `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,
                        ...`
  - `m_set_inner_html` (function, line 390) `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_get_inner_html` (function, line 406) `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_quirks` (function, line 458) `static JSValue m_quirks(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_rect` (function, line 464) `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_computed` (function, line 498) `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_at` (function, line 520) `static JSValue m_at(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_sheet_off` (function, line 536) `static JSValue m_sheet_off(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_link_sheet` (function, line 546) `static JSValue m_link_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_focused` (function, line 563) `static JSValue m_focused(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_mutations` (function, line 581) `static JSValue m_mutations(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_scrollers` (function, line 602) `static JSValue m_scrollers(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_query_selector` (function, line 627) `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_sel_ok` (function, line 641) `static JSValue m_sel_ok(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `query_all` (function, line 656) `static JSValue query_all(JSContext *ctx, JSValueConst *argv, int deep)`
  - `m_query_selector_all` (function, line 690) `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,
                      ...`
  - `m_query_all_deep` (function, line 696) `static JSValue m_query_all_deep(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_matches` (function, line 702) `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,
                         int argc...`
  - `m_closest` (function, line 714) `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,
                         int argc...`
  - `m_attr_names` (function, line 726) `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,
                            in...`
  - `jd_is_mutator` (function, line 807) `static int jd_is_mutator(const char *name)`
  - `jd_freeze_mutators` (function, line 813) `static int jd_freeze_mutators(JSContext *jsctx)`
  - `attrNames` (function, line 947) `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so
     * a missing '...`
  - `js_env` (function, line 1749) `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the
 * document shim (uses...`
  - `jd_install` (function, line 2157) `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)`
  - `jd_rebind` (function, line 2250) `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)`
  - `jd_flush_custom_elements` (function, line 2260) `void jd_flush_custom_elements(js_context *ctx)`
  - `jd_install_console` (function, line 2278) `jd_status jd_install_console(js_context *ctx, fb_buffer *log)`
  - `jd_set_computed` (function, line 2287) `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)`
  - `jd_set_rect` (function, line 2298) `jd_status jd_set_rect(js_context *ctx, jd_rect_fn fn, void *fn_ctx)`
  - `jd_set_layout` (function, line 2308) `jd_status jd_set_layout(js_context *ctx, jd_layout_fn fn, void *fn_ctx)`
  - `jd_set_link_sheet` (function, line 2318) `jd_status jd_set_link_sheet(js_context *ctx, jd_link_sheet_fn fn, void *fn_ctx)`
  - `jd_set_point` (function, line 2328) `jd_status jd_set_point(js_context *ctx, jd_point_fn fn, void *fn_ctx)`
  - `jd_set_geometry` (function, line 2338) `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)`
  - `table` (function, line 852) `* a table (__dom.viewport() non-null);`
  - `access` (function, line 945) `* Named access (attrs['onsubmit']) and indexed access (attrs[0]) both return * the element's Attr (getAttributeNode);`
  - `scripts` (function, line 1161) `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...`
  - `context` (function, line 1201) `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...`
  - `line` (function, line 1237) `* Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */ " var NLN=new WeakMap(), NC=new...`
  - `enough` (function, line 1328) `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...`
  - `ms` (function, line 1481) `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);`
  - `cancels` (function, line 1720) `* cancels (HTML 4.10.5.4 legacy pre-activation);`
  - `empty` (function, line 1741) `* inert: DOM interface constructors are empty (instanceof yields false, harmless);`
  - `geometry` (function, line 1743) `* constant geometry (zero real leak);`
  - `size` (function, line 1746) `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);`
  - `_GNU_SOURCE` (macro, line 10) `#define _GNU_SOURCE`
  - `JD_COMPUTED_VALUE_MAX` (macro, line 492) `#define JD_COMPUTED_VALUE_MAX`
  - `JD_POINT_MAX` (macro, line 517) `#define JD_POINT_MAX`
  - `JD_QSA_INLINE` (macro, line 651) `#define JD_QSA_INLINE`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_adopt.h`, `include/js_blob.h`, `include/js_collection.h`, `include/js_console.h`, `include/js_cssom.h`, `include/js_cssrule.h`, `include/js_doc_all.h`, `include/js_doc_write.h`, `include/js_dom.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_named.h`, `include/js_range.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_text.h`, `include/js_url.h`, `include/js_web.h`, `include/sel_syntax.h`, `include/web_storage.h`, `src/js_custom_elements.h`, `src/js_dom_ext.h`, `src/js_dom_internal.h`, `src/js_location_internal.h`, `src/js_native_internal.h`

## src/js_dom_ext.c
- Layer: utility
- Language: c
- Symbols:
  - `id` (function, line 297) `* reddit and left hosts on a stale scope id (spec/js_dom.md 7k.1). */
    "  g.__shRoots=function()`
  - `registration` (function, line 546) `* registration (options, attributeFilter, subtree) and delivered in one microtask. An
 * observer...`
  - `run` (function, line 1358) `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
  - `focus` (function, line 1370) `* focus() did nothing and activeElement was always <body>. */
static const char JDX_FOCUS_SHIM[] ...`
  - `jdx_install` (function, line 1495) `int jdx_install(JSContext *ctx)`
  - `jd_install_geolocation` (function, line 1505) `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)`
  - `jd_install_indexeddb` (function, line 1522) `jd_status jd_install_indexeddb(js_context *ctx)`
  - `jd_parser_script` (function, line 1529) `void jd_parser_script(js_context *ctx, const char *src, int ok)`
  - `identity` (function, line 110) `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...`
  - `one` (function, line 276) `* cascade parses one (spec/js_dom.md 7k.1). A root with no <style> yet keeps its own id. */ " var...`
  - `cancels` (function, line 1004) `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);`
- Depends on: `include/js_dom.h`, `include/js_dynscript.h`, `include/js_sandbox.h`, `src/js_dom_ext.h`, `src/js_native_internal.h`

## src/js_dom_ext.h
- Doc: Private to js_dom.c / js_dom_ext.c: installs the DOM Standard extras (tree
- Layer: utility
- Language: h
- Symbols:
  - `jdx_install` (function, line 10) `int jdx_install(JSContext *ctx);`
  - `FREEDOM_JS_DOM_EXT_H` (macro, line 2) `#define FREEDOM_JS_DOM_EXT_H`
- Imported by: `src/js_dom.c`, `src/js_dom_ext.c`

## src/js_dom_internal.h
- Doc: Private to the js_dom family (js_dom.c, js_fetch.c, js_events.c, js_embed.c): the context...
- Layer: utility
- Language: h
- Symbols:
  - `jd_opaque_get` (function, line 11) `jd_opaque *jd_opaque_get(JSContext *ctx);`
  - `jd_idx` (function, line 12) `dom_index *jd_idx(JSContext *ctx);`
  - `jd_handle` (function, line 14) `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out);`
  - `jd_install_intact` (function, line 19) `int jd_install_intact(JSContext *ctx);`
  - `FREEDOM_JS_DOM_INTERNAL_H` (macro, line 2) `#define FREEDOM_JS_DOM_INTERNAL_H`
- Depends on: `include/dom.h`, `include/js_dom.h`
- Imported by: `src/js_dom.c`, `src/js_dynscript.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_repl.c`

## src/js_dynscript.c
- Doc: m_run: memcpy(base, name, n); base[n] = '\0'; JSValue meta = JS_GetImportMeta(ctx, (JSModuleDef...
- Layer: utility
- Language: c
- Symbols:
  - `order` (function, line 21) `* run in insertion order (HTML's "list of scripts that will execute in order as soon as
 * possib...`
  - `eval_as` (function, line 115) `static JSValue eval_as(JSContext *ctx, int argc, JSValueConst *argv, int flags)`
  - `m_run` (function, line 144) `static JSValue m_run(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `m_module` (function, line 153) `static JSValue m_module(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `m_checkpoint` (function, line 158) `static JSValue m_checkpoint(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `jds_parser_done` (function, line 175) `void jds_parser_done(JSContext *ctx, const char *src, int ok)`
  - `jds_install` (function, line 188) `int jds_install(JSContext *ctx)`
  - `__async` (function, line 88) `* The written value lives in __async (js_reflect);`
  - `JDS_MAX_JOBS` (macro, line 12) `#define JDS_MAX_JOBS`
- Depends on: `include/js_dynscript.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`

## src/js_embed.c
- Doc: try_create_iframe_from_script: Scans an inline script body for `video[N]` or `video_data`...
- Layer: utility
- Language: c
- Symbols:
  - `try_create_iframe_from_script` (function, line 88) `static int try_create_iframe_from_script(dom_index *idx,
                                        ...`
  - `jd_video_from_scripts` (function, line 205) `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts,
                   ...`
  - `jd_inject_video_shim` (function, line 244) `jd_status jd_inject_video_shim(js_context *ctx)`
  - `jd_process_iframes` (function, line 255) `void jd_process_iframes(js_context *ctx, dom_index *idx,
                        jd_fetch_fn fn, ...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `include/video_scan.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`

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
  - `m_noop` (function, line 91) `static JSValue m_noop(JSContext *ctx, JSValueConst this_val,
                      int argc, JSVa...`
  - `m_get_random_values` (function, line 109) `static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,
                       ...`
  - `m_random_uuid` (function, line 139) `static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,
                             ...`
  - `reject_named` (function, line 158) `static JSValue reject_named(JSContext *ctx, const char *name, const char *msg)`
  - `m_subtle_digest` (function, line 175) `static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,
                           ...`
  - `def_val` (function, line 228) `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)`
  - `def_str` (function, line 234) `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)`
  - `def_int` (function, line 238) `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)`
  - `def_fn` (function, line 242) `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,
                  JSCFuncti...`
  - `build_languages` (function, line 249) `static JSValue build_languages(JSContext *ctx, const char *langs)`
  - `m_branded` (function, line 273) `static JSValue m_branded(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
   ...`
  - `iface_obj` (function, line 289) `static JSValue iface_obj(JSContext *ctx, JSValue members, const char *iface)`
  - `build_navigator` (function, line 325) `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,
        ...`
  - `build_screen` (function, line 411) `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)`
  - `build_crypto` (function, line 457) `static int build_crypto(JSContext *ctx, JSValueConst global)`
  - `build_perf_timing` (function, line 472) `static int build_perf_timing(JSContext *ctx, JSValueConst perf)`
  - `build_perf_navigation` (function, line 487) `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)`
  - `build_performance` (function, line 499) `static int build_performance(JSContext *ctx, JSValueConst global, int exact)`
  - `override_date_now` (function, line 524) `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)`
  - `make_readback` (function, line 568) `static JSValue make_readback(JSContext *ctx, uint64_t key)`
  - `build_readback_obj` (function, line 576) `static int build_readback_obj(JSContext *ctx, JSValueConst global,
                              ...`
  - `je_install` (function, line 589) `je_status je_install(js_context *ctx, int screen_w, int screen_h)`
  - `je_install_identity` (function, line 593) `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,
                      ...`
  - `je_install_identity_trusted` (function, line 598) `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,
              ...`
  - `je_install_canvas` (function, line 619) `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)`
  - `primitives` (function, line 6) `* the pure anti_fp primitives (one audited source of normalized constants);`
  - `_POSIX_C_SOURCE` (macro, line 17) `#define _POSIX_C_SOURCE`
  - `PERF_ORIGIN_EPOCH` (macro, line 455) `#define PERF_ORIGIN_EPOCH`
- Depends on: `include/anti_fp.h`, `include/js_crypto.h`, `include/js_env.h`, `include/js_sandbox.h`, `include/sha2.h`, `src/js_native_internal.h`

## src/js_event_model.c
- Layer: business_logic
- Language: c
- Symbols:
  - `jev_install` (function, line 168) `int jev_install(js_context *jc)`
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
  - `jd_fire_motion` (function, line 132) `void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what...`
  - `jd_wants_motion` (function, line 140) `int jd_wants_motion(js_context *ctx)`
  - `jd_fire_host_key` (function, line 158) `static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key...`
  - `jd_fire_event` (function, line 170) `int jd_fire_event(js_context *ctx, dom_node_id node_id,
                  const char *event_type,...`
  - `jd_focus_node` (function, line 207) `dom_node_id jd_focus_node(js_context *ctx)`
  - `jd_fire_mouse_event` (function, line 219) `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,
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
  - `m_sri_ok` (function, line 25) `static JSValue m_sri_ok(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `jd_install_intact` (function, line 38) `int jd_install_intact(JSContext *ctx)`
  - `jd_pack_ptr` (function, line 57) `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)`
  - `jd_unpack_ptr` (function, line 62) `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)`
  - `jd_reply_object` (function, line 72) `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,
           ...`
  - `jd_body_arg` (function, line 99) `static const char *jd_body_arg(JSContext *ctx, JSValueConst v, size_t *len, const char **owned)`
  - `m_host_fetch` (function, line 111) `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,
                            in...`
  - `m_host_fetch_async` (function, line 142) `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,
                        ...`
  - `jd_install_xhr` (function, line 453) `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)`
  - `jd_net_deliver` (function, line 457) `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...`
  - `jd_install_xhr_ex` (function, line 480) `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,
                   ...`
  - `send` (function, line 165) `* callbacks fire right after send();`
  - `task` (function, line 429) `* current task (the page never waits on it);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `include/sri.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`

## src/js_geom.c
- Doc: through: return add(t, node, x, y, w, h, JG_BOX | (oof ?
- Layer: utility
- Language: c
- Symbols:
  - `jg_span` (struct, line 79)
  - `y1` (type_alias, line 78) `typedef struct jg_span { double x0, y0, x1, y1;`
  - `jg_init` (function, line 17) `void jg_init(jg_table *t)`
  - `jg_free` (function, line 21) `void jg_free(jg_table *t)`
  - `clamp_coord` (function, line 27) `static int32_t clamp_coord(double v, double lo)`
  - `grow` (function, line 33) `static int grow(jg_table *t)`
  - `push` (function, line 47) `static int push(jg_table *t, dom_node_id node, int32_t x, int32_t y, int32_t w, int32_t h,
      ...`
  - `add` (function, line 54) `static int add(jg_table *t, dom_node_id node, double x, double y, double w, double h, int32_t flags)`
  - `jg_add` (function, line 63) `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h)`
  - `jg_add_box` (function, line 67) `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof)`
  - `jg_scroller` (function, line 71) `void jg_scroller(jg_table *t, size_t i, double top, double max)`
  - `through` (function, line 82) `static jg_span through(const double m[6], double x, double y, double w, double h)`
  - `coord` (function, line 95) `static int32_t coord(double v)`
  - `sub_coord` (function, line 97) `static int32_t sub_coord(double v)`
  - `jg_move` (function, line 103) `void jg_move(jg_table *t, size_t i, const double m[6], const double around[6])`
  - `jg_local` (function, line 134) `int jg_local(const jg_rect *r, double px, double py, double *lx, double *ly)`
  - `unite` (function, line 148) `static int unite(int32_t *x, int32_t *y, int32_t *w, int32_t *h,
                 int32_t bx, int...`
  - `unite_extent` (function, line 162) `static int unite_extent(jg_rect *a, const jg_rect *b)`
  - `take_own` (function, line 167) `static void take_own(jg_rect *a, const jg_rect *b)`
  - `unite_own` (function, line 175) `static int unite_own(jg_rect *a, int32_t bx, int32_t by, int32_t bw, int32_t bh)`
  - `unite_flow` (function, line 185) `static int unite_flow(jg_rect *a, const jg_rect *b)`
  - `merge_same_node` (function, line 195) `static void merge_same_node(jg_rect *a, const jg_rect *b)`
  - `cmp_node` (function, line 209) `static int cmp_node(const void *pa, const void *pb)`
  - `jg_finish` (function, line 214) `int jg_finish(jg_table *t)`
  - `jg_find` (function, line 227) `const jg_rect *jg_find(const jg_table *t, dom_node_id node)`
  - `slot_of` (function, line 233) `static uint32_t slot_of(dom_node_id n)`
  - `index_of` (function, line 240) `static size_t index_of(jg_table *t, uint32_t *slots, dom_node_id node, const jg_rect *seed,
     ...`
  - `hold_extent` (function, line 256) `static void hold_extent(jg_rect *r)`
  - `jg_aggregate` (function, line 261) `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)`
  - `jg_wire_len` (function, line 309) `size_t jg_wire_len(const jg_table *t)`
  - `jg_encode` (function, line 316) `int jg_encode(const jg_table *t, int32_t *out, size_t cap)`
  - `in_range` (function, line 337) `static int in_range(int32_t v, int32_t lo)`
  - `jg_decode` (function, line 341) `int jg_decode(const int32_t *in, size_t n, jg_table *out)`
  - `fnv` (function, line 385) `static uint64_t fnv(uint64_t h, int32_t v)`
  - `jg_hash` (function, line 394) `uint64_t jg_hash(const jg_table *t)`
  - `JG_INDEX_SLOTS` (macro, line 14) `#define JG_INDEX_SLOTS`
  - `JG_SLOT_EMPTY` (macro, line 15) `#define JG_SLOT_EMPTY`
  - `JG_EMPTY` (macro, line 45) `#define JG_EMPTY`
- Depends on: `include/js_geom.h`

## src/js_idl.c
- Layer: utility
- Language: c
- Symbols:
  - `jid_install` (function, line 212) `int jid_install(js_context *jc)`
  - `jid_finish` (function, line 222) `int jid_finish(js_context *jc)`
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


Next: [KB_src_p12.md](KB_src_p12.md)
