# API (page 13 of 18)
Previous: [API_p12.md](API_p12.md)

## src/js_canvas.c
Depends on: `include/canvas2d.h`, `include/data_url.h`, `include/freedom_config.h`, `include/image_decode.h`, `include/js_canvas.h`, `include/js_sandbox.h`, `include/svg_raster.h`, `src/js_native_internal.h`
- `state_unref` (function) `src/js_canvas.c:50` `static void state_unref(jc_state *s)`
- `unbind` (function) `src/js_canvas.c:54` `static void unbind(jc_canvas *cv)`
- `canvas_release` (function) `src/js_canvas.c:61` `static void canvas_release(jc_canvas *cv)`
- `state_finalizer` (function) `src/js_canvas.c:71` `static void state_finalizer(JSRuntime *rt, JSValue val)`
- `canvas_finalizer` (function) `src/js_canvas.c:75` `static void canvas_finalizer(JSRuntime *rt, JSValue val)`
- `image_finalizer` (function) `src/js_canvas.c:84` `static void image_finalizer(JSRuntime *rt, JSValue val)`
- `state_of` (function) `src/js_canvas.c:98` `static jc_state *state_of(JSValueConst this_val)`
- `canvas_of` (function) `src/js_canvas.c:101` `static jc_canvas *canvas_of(JSValueConst v)`
- `arg_num` (function) `src/js_canvas.c:105` `static double arg_num(JSContext *ctx, int argc, JSValueConst *argv, int i)`
- `dim_of` (function) `src/js_canvas.c:110` `static uint32_t dim_of(double d)`
- `canvas_alloc` (function) `src/js_canvas.c:117` `static void canvas_alloc(jc_canvas *cv, uint32_t w, uint32_t h)` -- return cv; } static double arg_num(JSContext *ctx, int argc, JSValueConst *argv, int i) { double d = NAN; if (i <...
- `n_create` (function) `src/js_canvas.c:135` `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_resize` (function) `src/js_canvas.c:152` `static JSValue n_resize(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_bind` (function) `src/js_canvas.c:160` `static JSValue n_bind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_op` (function) `src/js_canvas.c:176` `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL; int32_t node = -1; if (cv == NULL || argc < 2 ||...
- `n_dims` (function) `src/js_canvas.c:222` `static JSValue n_dims(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_get_transform` (function) `src/js_canvas.c:240` `static JSValue n_get_transform(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_composite` (function) `src/js_canvas.c:250` `static JSValue n_composite(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_norm` (function) `src/js_canvas.c:262` `static JSValue n_norm(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- } static JSValue n_composite(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) { (void)this_val...
- `n_color` (function) `src/js_canvas.c:276` `static JSValue n_color(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- N.color(canvas, which, str): sets the style, returns its serialization (null = invalid, * style unchanged).
- `array_len` (function) `src/js_canvas.c:292` `static int array_len(JSContext *ctx, JSValueConst a, uint32_t *n)`
- `n_grad` (function) `src/js_canvas.c:300` `static JSValue n_grad(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- JS_FreeCString(ctx, s); if (!ok) return JS_NULL; c2d_set_color(cv->c, which == 1, rgba); return JS_NewString(ctx...
- `n_dash` (function) `src/js_canvas.c:337` `static JSValue n_dash(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_draw` (function) `src/js_canvas.c:357` `static JSValue n_draw(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (n > C2D_MAX_DASH) return JS_FALSE; double seg[C2D_MAX_DASH]; for (uint32_t i = 0; i < n; ++i) { JSValue v =...
- `n_get_data` (function) `src/js_canvas.c:386` `static JSValue n_get_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_put_data` (function) `src/js_canvas.c:405` `static JSValue n_put_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `new_image` (function) `src/js_canvas.c:425` `static JSValue new_image(JSContext *ctx, jc_state *s, img_pixels *px)` -- if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return JS_UNDEFINED; } double v[8]; for (int i = 0; i < 8...
- `decode_bytes` (function) `src/js_canvas.c:445` `static JSValue decode_bytes(JSContext *ctx, jc_state *s, const uint8_t *b, size_t n)`
- `n_decode` (function) `src/js_canvas.c:454` `static JSValue n_decode(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_decode_data` (function) `src/js_canvas.c:463` `static JSValue n_decode_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_from_rgba` (function) `src/js_canvas.c:479` `static JSValue n_from_rgba(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (s == NULL || argc < 1) return JS_NULL; const char *u = JS_ToCString(ctx, argv[0]); if (u == NULL) return...
- `n_from_argb` (function) `src/js_canvas.c:501` `static JSValue n_from_argb(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- || w > C2D_MAX_SIDE || h > C2D_MAX_SIDE || (size_t)w * (size_t)h * 4u > len) return JS_NULL; c2d_canvas *tmp = NULL...
- `n_snap` (function) `src/js_canvas.c:516` `static JSValue n_snap(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `jc_install` (function) `src/js_canvas.c:834` `jd_status jc_install(js_context *ctx, int load_images)`
- `state_from` (function) `src/js_canvas.c:874` `static jc_state *state_from(js_context *ctx)`
- `jc_take_dirty` (function) `src/js_canvas.c:885` `int jc_take_dirty(js_context *ctx)`
- `jc_canvas_pixels` (function) `src/js_canvas.c:893` `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h)`

## src/js_custom_elements.c
Depends on: `src/js_custom_elements.h`, `src/js_native_internal.h`
- `jdce_install` (function) `src/js_custom_elements.c:213` `int jdce_install(JSContext *ctx)`

## src/js_custom_elements.h
Imported by: `src/js_custom_elements.c`, `src/js_dom.c`
- `jdce_install` (function) `src/js_custom_elements.h:9` `int jdce_install(JSContext *ctx);`

## src/js_doc_all.c
Depends on: `include/js_doc_all.h`, `src/js_native_internal.h`
- `jda_flag` (function) `src/js_doc_all.c:47` `static JSValue jda_flag(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
- `jda_install` (function) `src/js_doc_all.c:53` `int jda_install(js_context *jc)`

## src/js_dom.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_doc_all.h`, `include/js_dom.h`, `include/js_event_model.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_url.h`, `include/web_storage.h`, `src/js_custom_elements.h`, `src/js_dom_ext.h`, `src/js_dom_internal.h`, `src/js_location_internal.h`, `src/js_native_internal.h`
- `jd_opaque_get` (function) `src/js_dom.c:27` `jd_opaque *jd_opaque_get(JSContext *ctx)`
- `jd_idx` (function) `src/js_dom.c:31` `dom_index *jd_idx(JSContext *ctx)`
- `jd_handle` (function) `src/js_dom.c:40` `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)` -- Coerces a JS argument to a node handle.
- `jd_handle_or_null` (function) `src/js_dom.c:47` `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)`
- `m_node_count` (function) `src/js_dom.c:53` `static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,
                            in...`
- `m_get_element_by_id` (function) `src/js_dom.c:59` `static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,
                       ...`
- `jd_query_list` (function) `src/js_dom.c:70` `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)` -- return JS_NewInt64(ctx, (int64_t)dom_node_count(jd_idx(ctx))); } static JSValue m_get_element_by_id(JSContext *ctx...
- `m_get_by_tag` (function) `src/js_dom.c:100` `static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,
                            in...`
- `m_get_by_class` (function) `src/js_dom.c:106` `static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_tag_name` (function) `src/js_dom.c:112` `static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_get_attribute` (function) `src/js_dom.c:122` `static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
- `m_parent` (function) `src/js_dom.c:135` `static JSValue m_parent(JSContext *ctx, JSValueConst this_val,
                        int argc, ...`
- `m_first_child` (function) `src/js_dom.c:143` `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,
                             ...`
- `m_node_kind` (function) `src/js_dom.c:152` `static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- dom_node_id h; if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION; return jd_handle_or_null(ctx...
- `m_child_node` (function) `src/js_dom.c:159` `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_sibling_node` (function) `src/js_dom.c:166` `static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_create_char` (function) `src/js_dom.c:174` `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- (void)this_val; (void)argc; dom_node_id h; if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION; return...
- `m_next_sibling` (function) `src/js_dom.c:188` `static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_precedes` (function) `src/js_dom.c:196` `static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_text_content` (function) `src/js_dom.c:207` `static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_set_text` (function) `src/js_dom.c:217` `static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_get_title` (function) `src/js_dom.c:231` `static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,
                           int ...`
- `m_set_title` (function) `src/js_dom.c:239` `static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,
                           int ...`
- `m_create_element` (function) `src/js_dom.c:252` `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_append_child` (function) `src/js_dom.c:264` `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_move_children` (function) `src/js_dom.c:275` `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.moveChildren(src, parent, where, ref|null): every child node of src (text * included) into parent at where (0...
- `m_take_template` (function) `src/js_dom.c:289` `static JSValue m_take_template(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {...
- `m_set_defined` (function) `src/js_dom.c:298` `static JSValue m_set_defined(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (where < DOM_AT_END || where > DOM_AFTER_REF) return JS_FALSE; return JS_NewBool(ctx...
- `m_clone_node` (function) `src/js_dom.c:306` `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (argc < 2 || jd_handle(ctx, argv[0], &t) < 0 || jd_handle(ctx, argv[1], &h) < 0) return JS_EXCEPTION; return...
- `m_insert_before` (function) `src/js_dom.c:316` `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,
                           ...` -- return JS_NewBool(ctx, dom_set_custom_defined(jd_idx(ctx), h) == DOM_OK); } /* __dom.cloneNode(h, deep): a detached...
- `m_remove_child` (function) `src/js_dom.c:328` `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_set_attribute` (function) `src/js_dom.c:337` `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
- `m_remove_attribute` (function) `src/js_dom.c:353` `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,
                        ...`
- `m_set_inner_html` (function) `src/js_dom.c:365` `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_get_inner_html` (function) `src/js_dom.c:381` `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...` -- innerHTML getter (2026-07-11): serializes the node's children (bounded in dom.c; * over-cap or invalid handle yields...
- `m_rect` (function) `src/js_dom.c:422` `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.rect(h): [x, y, w, h] of h in document coordinates from the installed * layout geometry, or null (no table, or...
- `m_computed` (function) `src/js_dom.c:443` `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.computed(h, prop): the cascade's computed value of `prop` (kebab-case) for h as a string, "" for an unknown...
- `m_query_selector` (function) `src/js_dom.c:495` `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,
                          ...` -- return a; } /* --- install --- typedef struct jd_method { const char *name; JSCFunction *fn; int          nargs; }...
- `m_query_selector_all` (function) `src/js_dom.c:510` `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,
                      ...` -- int argc, JSValueConst *argv) { (void)this_val; (void)argc; dom_node_id root; if (jd_handle(ctx, argv[0], &root) <...
- `m_matches` (function) `src/js_dom.c:544` `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,
                         int argc...`
- `m_closest` (function) `src/js_dom.c:556` `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,
                         int argc...`
- `m_attr_names` (function) `src/js_dom.c:568` `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,
                            in...`
- `jd_is_mutator` (function) `src/js_dom.c:638` `static int jd_is_mutator(const char *name)`
- `jd_freeze_mutators` (function) `src/js_dom.c:644` `static int jd_freeze_mutators(JSContext *jsctx)`
- `table` (function) `src/js_dom.c:678` `* a table (__dom.viewport() non-null);`
- `attrNames` (function) `src/js_dom.c:750` `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so
     * a missing '...`
- `scripts` (function) `src/js_dom.c:1003` `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...`
- `context` (function) `src/js_dom.c:1038` `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...`
- `enough` (function) `src/js_dom.c:1179` `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...`
- `ms` (function) `src/js_dom.c:1325` `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);`
- `cancels` (function) `src/js_dom.c:1546` `* cancels (HTML 4.10.5.4 legacy pre-activation);`
- `empty` (function) `src/js_dom.c:1565` `* inert: DOM interface constructors are empty (instanceof yields false, harmless);`
- `geometry` (function) `src/js_dom.c:1567` `* constant geometry (zero real leak);`
- `size` (function) `src/js_dom.c:1570` `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);`
- `js_env` (function) `src/js_dom.c:1573` `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the
 * document shim (uses...`
- `jd_install` (function) `src/js_dom.c:2038` `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)`
- `jd_rebind` (function) `src/js_dom.c:2122` `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)`
- `jd_flush_custom_elements` (function) `src/js_dom.c:2132` `void jd_flush_custom_elements(js_context *ctx)`
- `fails` (function) `src/js_dom.c:2146` `* cap is reached or an allocation fails (caller stops), else 0. */
static int cb_append(char **bu...`
- `jd_install_console` (function) `src/js_dom.c:2260` `jd_status jd_install_console(js_context *ctx, fb_buffer *log)`
- `jd_set_cookies` (function) `src/js_dom.c:2297` `jd_status jd_set_cookies(js_context *ctx, const char *cookies)`
- `jd_get_cookies` (function) `src/js_dom.c:2317` `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz)`
- `jd_set_computed` (function) `src/js_dom.c:2340` `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)`
- `jd_set_geometry` (function) `src/js_dom.c:2351` `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)`

## src/js_dom_ext.c
Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_ext.h`, `src/js_native_internal.h`
- `identity` (function) `src/js_dom_ext.c:109` `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...`
- `one` (function) `src/js_dom_ext.c:243` `* cascade parses one (spec/js_dom.md 7k.1). A root with no <style> yet keeps its own id. */ " var...`
- `registration` (function) `src/js_dom_ext.c:586` `* registration (options, attributeFilter, subtree) and delivered in one microtask. An
 * observer...`
- `cancels` (function) `src/js_dom_ext.c:1100` `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);`
- `run` (function) `src/js_dom_ext.c:1458` `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
- `order` (function) `src/js_dom_ext.c:1473` `* run in insertion order (HTML's "list of scripts that will execute in order as soon as
 * possib...`
- `focus` (function) `src/js_dom_ext.c:1541` `* focus() did nothing and activeElement was always <body>. */
static const char JDX_FOCUS_SHIM[] ...`
- `jdx_install` (function) `src/js_dom_ext.c:1592` `int jdx_install(JSContext *ctx)`
- `jd_install_repl_api` (function) `src/js_dom_ext.c:1602` `jd_status jd_install_repl_api(js_context *ctx)`
- `jd_set_repl_css` (function) `src/js_dom_ext.c:1610` `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)`
- `jd_install_geolocation` (function) `src/js_dom_ext.c:1623` `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)`
- `jd_install_indexeddb` (function) `src/js_dom_ext.c:1642` `jd_status jd_install_indexeddb(js_context *ctx)`

## src/js_dom_ext.h
Imported by: `src/js_dom.c`, `src/js_dom_ext.c`
- `jdx_install` (function) `src/js_dom_ext.h:10` `int jdx_install(JSContext *ctx);`

## src/js_dom_internal.h
Depends on: `include/dom.h`, `include/js_dom.h`
Imported by: `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`
- `jd_opaque_get` (function) `src/js_dom_internal.h:11` `jd_opaque *jd_opaque_get(JSContext *ctx);`
- `jd_idx` (function) `src/js_dom_internal.h:12` `dom_index *jd_idx(JSContext *ctx);`
- `jd_handle` (function) `src/js_dom_internal.h:14` `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out);` -- Private to the js_dom family (js_dom.c, js_fetch.c, js_events.c, js_embed.c): * the context accessors every native...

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
Depends on: `include/anti_fp.h`, `include/js_env.h`, `include/js_sandbox.h`, `include/sha2.h`, `src/js_native_internal.h`
- `primitives` (function) `src/js_env.c:6` `* the pure anti_fp primitives (one audited source of normalized constants);`
- `wall_clock_ms` (function) `src/js_env.c:37` `static uint64_t wall_clock_ms(void)`
- `monotonic_ms` (function) `src/js_env.c:43` `static double monotonic_ms(void)`
- `m_date_now` (function) `src/js_env.c:51` `static JSValue m_date_now(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_perf_now` (function) `src/js_env.c:59` `static JSValue m_perf_now(JSContext *ctx, JSValueConst this_val,
                          int ar...` -- performance.now: coarsened elapsed since the origin bound at install time, so * it never leaks the host uptime.
- `m_date_now_exact` (function) `src/js_env.c:73` `static JSValue m_date_now_exact(JSContext *ctx, JSValueConst this_val,
                          ...` -- Trusted-host clocks (owner decision 2026-10-26): 1 ms like a stock Firefox, no coarse grid, and *...
- `m_perf_now_exact` (function) `src/js_env.c:79` `static JSValue m_perf_now_exact(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_empty_array` (function) `src/js_env.c:99` `static JSValue m_empty_array(JSContext *ctx, JSValueConst this_val,
                             ...`
- `m_get_random_values` (function) `src/js_env.c:117` `static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,
                       ...`
- `m_random_uuid` (function) `src/js_env.c:147` `static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,
                             ...`
- `m_subtle_null` (function) `src/js_env.c:164` `static JSValue m_subtle_null(JSContext *ctx, JSValueConst this_val,
                             ...`
- `reject_named` (function) `src/js_env.c:173` `static JSValue reject_named(JSContext *ctx, const char *name, const char *msg)` -- Rejected promise carrying an Error of the given name (WebCrypto reports through DOMException * names; the engine has...
- `m_subtle_digest` (function) `src/js_env.c:190` `static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,
                           ...` -- crypto.subtle.digest(algorithm, data): a Promise of the ArrayBuffer digest.
- `def_val` (function) `src/js_env.c:243` `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)` -- Always takes ownership of v: JS_DefinePropertyValueStr consumes it (freeing it even when the define fails).
- `def_str` (function) `src/js_env.c:249` `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)`
- `def_int` (function) `src/js_env.c:253` `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)`
- `def_fn` (function) `src/js_env.c:257` `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,
                  JSCFuncti...`
- `build_languages` (function) `src/js_env.c:264` `static JSValue build_languages(JSContext *ctx, const char *langs)` -- navigator.languages: a sealed array built by splitting fp_accept_language() * (e.g. "en-US,en") on commas.
- `m_captured` (function) `src/js_env.c:299` `static JSValue m_captured(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
  ...` -- An object with a prototype of its own. jn_seal turns that private prototype into the interface prototype...
- `promote_to_getters` (function) `src/js_env.c:307` `static int promote_to_getters(JSContext *ctx, JSValueConst vals, JSValueConst proto)` -- Moves every own property of `vals` onto `proto` as an enumerable, configurable getter * named "get <key>" with no...
- `build_navigator` (function) `src/js_env.c:332` `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,
        ...`
- `build_screen` (function) `src/js_env.c:425` `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)`
- `build_crypto` (function) `src/js_env.c:469` `static int build_crypto(JSContext *ctx, JSValueConst global)`
- `build_perf_timing` (function) `src/js_env.c:497` `static int build_perf_timing(JSContext *ctx, JSValueConst perf)`
- `build_perf_navigation` (function) `src/js_env.c:511` `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)`
- `build_performance` (function) `src/js_env.c:523` `static int build_performance(JSContext *ctx, JSValueConst global, int exact)`
- `override_date_now` (function) `src/js_env.c:555` `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)` -- Replaces the built-in Date.now with the coarsened version, non-writable and * non-configurable so a script cannot...
- `make_readback` (function) `src/js_env.c:599` `static JSValue make_readback(JSContext *ctx, uint64_t key)`
- `build_readback_obj` (function) `src/js_env.c:607` `static int build_readback_obj(JSContext *ctx, JSValueConst global,
                              ...`
- `je_install` (function) `src/js_env.c:620` `je_status je_install(js_context *ctx, int screen_w, int screen_h)`
- `je_install_identity` (function) `src/js_env.c:624` `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,
                      ...`
- `je_install_identity_trusted` (function) `src/js_env.c:629` `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,
              ...`
- `je_install_canvas` (function) `src/js_env.c:650` `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)`

## src/js_event_model.c
Depends on: `include/js_event_model.h`, `src/js_native_internal.h`
- `jev_install` (function) `src/js_event_model.c:158` `int jev_install(js_context *jc)`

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
- `jd_fire_host_key` (function) `src/js_events.c:138` `static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key...` -- One key of the window (spec/js_dom.md 7d). "hostkey": sent to document.activeElement, where `value` is the character...
- `jd_fire_event` (function) `src/js_events.c:150` `int jd_fire_event(js_context *ctx, dom_node_id node_id,
                  const char *event_type,...`
- `jd_focus_node` (function) `src/js_events.c:187` `dom_node_id jd_focus_node(js_context *ctx)`
- `jd_fire_mouse_event` (function) `src/js_events.c:199` `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,
                        const char ...`

## src/js_fetch.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `jd_pack_ptr` (function) `src/js_fetch.c:29` `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)` -- Carry the host fetch fn + its ctx as a function's closure data, each split into 32-bit halves (no assumption about...
- `jd_unpack_ptr` (function) `src/js_fetch.c:34` `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)`
- `jd_reply_object` (function) `src/js_fetch.c:44` `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,
           ...` -- The object the shim sees for one reply (shared by the synchronous host call and the deferred * delivery).
- `jd_body_arg` (function) `src/js_fetch.c:71` `static const char *jd_body_arg(JSContext *ctx, JSValueConst v, size_t *len, const char **owned)` -- A request body: a Uint8Array crosses as its bytes (borrowed: valid while argv lives and no script * runs), anything...
- `m_host_fetch` (function) `src/js_fetch.c:83` `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,
                            in...` -- __hostFetch(method, url, body) -> { status, body, contentType }.
- `m_host_fetch_async` (function) `src/js_fetch.c:114` `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,
                        ...` -- __hostFetchAsync(method, url, body, headers) -> bool: queues the request with the host and * returns at once; the...
- `send` (function) `src/js_fetch.c:137` `* callbacks fire right after send();`
- `task` (function) `src/js_fetch.c:349` `* current task (the page never waits on it);`
- `jd_install_xhr` (function) `src/js_fetch.c:373` `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)`
- `jd_net_deliver` (function) `src/js_fetch.c:377` `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...`
- `jd_install_xhr_ex` (function) `src/js_fetch.c:400` `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,
                   ...`

## src/js_geom.c
Depends on: `include/js_geom.h`
- `jg_init` (function) `src/js_geom.c:17` `void jg_init(jg_table *t)`
- `jg_free` (function) `src/js_geom.c:21` `void jg_free(jg_table *t)`
- `clamp_coord` (function) `src/js_geom.c:27` `static int32_t clamp_coord(double v, double lo)`
- `grow` (function) `src/js_geom.c:33` `static int grow(jg_table *t)`
- `push` (function) `src/js_geom.c:45` `static int push(jg_table *t, dom_node_id node, int32_t x, int32_t y, int32_t w, int32_t h)`
- `jg_add` (function) `src/js_geom.c:52` `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h)`
- `unite` (function) `src/js_geom.c:63` `static int unite(jg_rect *a, const jg_rect *b)` -- Bounding box of a and b into a; returns 1 if a changed.
- `cmp_node` (function) `src/js_geom.c:78` `static int cmp_node(const void *pa, const void *pb)`
- `jg_finish` (function) `src/js_geom.c:83` `int jg_finish(jg_table *t)`
- `jg_find` (function) `src/js_geom.c:96` `const jg_rect *jg_find(const jg_table *t, dom_node_id node)`
- `slot_of` (function) `src/js_geom.c:102` `static uint32_t slot_of(dom_node_id n)`
- `index_of` (function) `src/js_geom.c:109` `static size_t index_of(jg_table *t, uint32_t *slots, dom_node_id node, const jg_rect *seed,
     ...` -- Index of node in t->r via the local hash, inserting an empty-at-rect entry * (a copy of seed) when absent.
- `jg_aggregate` (function) `src/js_geom.c:124` `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)`
- `jg_wire_len` (function) `src/js_geom.c:163` `size_t jg_wire_len(const jg_table *t)`
- `jg_encode` (function) `src/js_geom.c:167` `int jg_encode(const jg_table *t, int32_t *out, size_t cap)`
- `in_range` (function) `src/js_geom.c:182` `static int in_range(int32_t v, int32_t lo)`
- `jg_decode` (function) `src/js_geom.c:186` `int jg_decode(const int32_t *in, size_t n, jg_table *out)`
- `fnv` (function) `src/js_geom.c:212` `static uint64_t fnv(uint64_t h, int32_t v)`
- `jg_hash` (function) `src/js_geom.c:221` `uint64_t jg_hash(const jg_table *t)`

## src/js_idl.c
Depends on: `include/js_idl.h`, `src/js_native_internal.h`
- `jid_install` (function) `src/js_idl.c:158` `int jid_install(js_context *jc)`
- `jid_finish` (function) `src/js_idl.c:168` `int jid_finish(js_context *jc)`

## src/js_inner_text.c
Depends on: `include/js_inner_text.h`, `src/js_native_internal.h`
- `jit_install` (function) `src/js_inner_text.c:69` `int jit_install(js_context *jc)`

## src/js_intl.c
Depends on: `include/js_intl.h`
- `ji_install` (function) `src/js_intl.c:423` `int ji_install(js_context *ctx)`

## src/js_location.c
Depends on: `include/js_dom.h`, `include/url.h`, `src/js_location_internal.h`, `src/js_native_internal.h`
- `jd_lp_set` (function) `src/js_location.c:25` `static void jd_lp_set(JSContext *ctx, JSValue obj, const char *name,
                      const ...` -- Defines a string property on the __locParts data object from a (ptr,len) span. * The span is copied into an engine...
- `jl_m_hist_target` (function) `src/js_location.c:36` `JSValue jl_m_hist_target(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.histTarget(base, ref): the same-origin target of history.pushState/replaceState (url_history_target) as a...
- `jd_set_location` (function) `src/js_location.c:165` `jd_status jd_set_location(js_context *ctx, const char *href, const url_parts *parts)`
- `jd_take_nav_request` (function) `src/js_location.c:199` `int jd_take_nav_request(js_context *ctx, char *buf, size_t bufsz, int *replace)`
- `numbers` (function) `src/js_location.c:238` `* numbers (never as source);`
- `jd_take_scroll` (function) `src/js_location.c:242` `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])`
- `jd_take_history` (function) `src/js_location.c:277` `char *jd_take_history(js_context *ctx, int *go)`
- `jd_frag_push` (function) `src/js_location.c:308` `int jd_frag_push(js_context *ctx, const char *url, int replace)`
- `jd_pop_state` (function) `src/js_location.c:332` `int jd_pop_state(js_context *ctx, int index)`

## src/js_location_internal.h
Imported by: `src/js_dom.c`, `src/js_location.c`
- `header` (function) `src/js_location_internal.h:6` `* stay out of every public header (include/ never sees quickjs.h). */ #include "quickjs.h" JSValue...`

## src/js_media.c
Depends on: `include/js_media.h`, `include/js_sandbox.h`, `include/media_probe.h`, `src/js_native_internal.h`
- `n_probe` (function) `src/js_media.c:19` `static JSValue n_probe(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- window's media pipeline's business (the worker never decodes).
- `n_frames` (function) `src/js_media.c:41` `static JSValue n_frames(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
    ...` -- The hook rides as the native function's own data (never reachable from page script): a custom * class would need a...
- `jm_install` (function) `src/js_media.c:141` `jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx)`

## src/js_native.c
Depends on: `include/css.h`, `include/js_idl.h`, `include/js_native.h`, `src/js_native_internal.h`
- `jn_class_id` (function) `src/js_native.c:16` `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)`
- `jn_host_eval` (function) `src/js_native.c:26` `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)`
- `jn_css_ok` (function) `src/js_native.c:36` `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` -- __cssOk(decl): 1 when the cascade keeps `decl` ("prop: value") whole.
- `jn_seal` (function) `src/js_native.c:218` `int jn_seal(js_context *ctx)`

## src/js_native_internal.h
Imported by: `src/js_canvas.c`, `src/js_custom_elements.c`, `src/js_doc_all.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_event_model.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_idl.c`, `src/js_inner_text.c`, `src/js_location.c`, `src/js_media.c`, `src/js_native.c`, `src/js_reflect.c`, `src/js_trusted.c`, `src/js_url.c`, `src/js_wasm.c`, `src/js_webgl.c`
- `js_host_slot` (function) `src/js_native_internal.h:21` `JSValue *js_host_slot(struct js_context *ctx);`

## src/js_policy.c
Depends on: `include/js_policy.h`
- `eq_ci` (function) `src/js_policy.c:12` `static int eq_ci(const char *a, const char *b)` -- js_policy — implementation: pure per-host JavaScript policy decision.
- `jsp_enabled` (function) `src/js_policy.c:22` `bool jsp_enabled(jsp_mode mode, int host_allowlisted)`
- `jsp_trusted` (function) `src/js_policy.c:31` `bool jsp_trusted(bool js_enabled, int host_allowlisted)`
- `jsp_present_trusted` (function) `src/js_policy.c:35` `bool jsp_present_trusted(int host_allowlisted)`
- `jsp_mode_from_str` (function) `src/js_policy.c:39` `jsp_mode jsp_mode_from_str(const char *s)`
- `jsp_mode_str` (function) `src/js_policy.c:51` `const char *jsp_mode_str(jsp_mode mode)`

## src/js_reflect.c
Depends on: `include/js_reflect.h`, `src/js_native_internal.h`
- `run` (function) `src/js_reflect.c:393` `static int run(js_context *jc, const char *src, size_t len, const char *name)`
- `jrf_install` (function) `src/js_reflect.c:403` `int jrf_install(js_context *ctx)`
- `jrf_install_navigator` (function) `src/js_reflect.c:407` `int jrf_install_navigator(js_context *ctx)`

## src/js_sandbox.c
Depends on: `include/js_sandbox.h`
- `js_host_slot` (function) `src/js_sandbox.c:78` `JSValue *js_host_slot(struct js_context *ctx)` -- int                  prof_on; struct timespec      prof_last; unsigned             prof_total; size_t...
- `rej_remove` (function) `src/js_sandbox.c:84` `static void rej_remove(js_context *c, size_t i)`
- `js_rejection_cb` (function) `src/js_sandbox.c:92` `static void js_rejection_cb(JSContext *jc, JSValueConst promise, JSValueConst reason,
           ...`
- `rej_report` (function) `src/js_sandbox.c:111` `static void rej_report(js_context *c)` -- Hands each still-unhandled rejection to the page, oldest first.
- `jm_malloc` (function) `src/js_sandbox.c:136` `static void *jm_malloc(void *opaque, size_t size)`
- `jm_calloc` (function) `src/js_sandbox.c:144` `static void *jm_calloc(void *opaque, size_t count, size_t size)`
- `jm_free` (function) `src/js_sandbox.c:154` `static void jm_free(void *opaque, void *ptr)`
- `jm_realloc` (function) `src/js_sandbox.c:160` `static void *jm_realloc(void *opaque, void *ptr, size_t size)`
- `jm_usable_size` (function) `src/js_sandbox.c:170` `static size_t jm_usable_size(const void *ptr)`
- `host_dup` (function) `src/js_sandbox.c:180` `static char *host_dup(const char *src, size_t len)`
- `timespec_reached` (function) `src/js_sandbox.c:189` `static int timespec_reached(const struct timespec *now, const struct timespec *deadline)`
- `timespec_diff_ms` (function) `src/js_sandbox.c:194` `static long timespec_diff_ms(const struct timespec *a, const struct timespec *b)`
- `profile_sample` (function) `src/js_sandbox.c:199` `static void profile_sample(js_context *c, unsigned weight_ms)` -- out[len] = '\0'; return out; } static int timespec_reached(const struct timespec *now, const struct timespec...
- `js_profile_enable` (function) `src/js_sandbox.c:231` `void js_profile_enable(js_context *ctx)`
- `js_profile_report` (function) `src/js_sandbox.c:237` `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
- `throw_key` (function) `src/js_sandbox.c:260` `static void throw_key(JSContext *ctx, JSValueConst obj, char *key, size_t cap)` -- if (!used[i] && (best == ctx->prof_n || ctx->prof[i].hits > ctx->prof[best].hits)) best = i; if (best ==...
- `throw_hook_cb` (function) `src/js_sandbox.c:317` `static void throw_hook_cb(JSContext *ctx, JSValueConst obj, void *opaque)`
- `js_throws_enable` (function) `src/js_sandbox.c:337` `void js_throws_enable(js_context *ctx)`
- `js_throws_report` (function) `src/js_sandbox.c:343` `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n)`
- `m_fb_report` (function) `src/js_sandbox.c:365` `static JSValue m_fb_report(JSContext *jsctx, JSValueConst this_val, int argc, JSValueConst *argv,...` -- for (size_t i = 0; i < ctx->thr_n; i++) if (!used[i] && (best == ctx->thr_n || ctx->thr[i].hits >...
- `js_devtools_enable` (function) `src/js_sandbox.c:381` `void js_devtools_enable(js_context *ctx)`
- `js_devtools_expose` (function) `src/js_sandbox.c:387` `js_status js_devtools_expose(js_context *ctx)`
- `js_interrupt_cb` (function) `src/js_sandbox.c:403` `static int js_interrupt_cb(JSRuntime *rt, void *opaque)` -- uint64_t u = (uint64_t)(uintptr_t)ctx; static const char *const names[2] = { "__fbProfile", "__fbThrows" }; JSValue...
- `is_ascii_digit` (function) `src/js_sandbox.c:427` `static int is_ascii_digit(char c)`
- `js_loc_from_stack` (function) `src/js_sandbox.c:429` `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap,
                      i...`
- `undefined` (function) `src/js_sandbox.c:527` `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...`
- `js_stack_limit_for` (function) `src/js_sandbox.c:554` `size_t js_stack_limit_for(size_t soft_stack)`
- `process_soft_stack` (function) `src/js_sandbox.c:565` `static size_t process_soft_stack(void)`
- `js_prime_stack_limit` (function) `src/js_sandbox.c:575` `void js_prime_stack_limit(void)`
- `js_limits_default` (function) `src/js_sandbox.c:577` `js_limits js_limits_default(void)`
- `limits_resolve` (function) `src/js_sandbox.c:586` `static js_limits limits_resolve(const js_limits *lim)`
- `js_validate_source` (function) `src/js_sandbox.c:595` `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)`
- `js_host_hide` (function) `src/js_sandbox.c:608` `static JSValue js_host_hide(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` -- __hostHide(obj[, prefix]): the host marks one of its own objects (a node wrapper, the window) so its internal keys...
- `install_host_hide` (function) `src/js_sandbox.c:619` `static int install_host_hide(JSContext *c)`
- `js_context_new` (function) `src/js_sandbox.c:629` `js_status js_context_new(const js_limits *lim, js_context **out)`
- `js_set_memory_limit` (function) `src/js_sandbox.c:677` `js_status js_set_memory_limit(js_context *ctx, size_t bytes)`
- `js_context_free` (function) `src/js_sandbox.c:684` `void js_context_free(js_context *ctx)`
- `deadline_in` (function) `src/js_sandbox.c:697` `static struct timespec deadline_in(uint64_t ms)`
- `arm_deadline` (function) `src/js_sandbox.c:709` `static void arm_deadline(js_context *ctx, uint64_t budget_ms)`
- `js_task_begin` (function) `src/js_sandbox.c:715` `void js_task_begin(js_context *ctx)`
- `disarm_deadline` (function) `src/js_sandbox.c:724` `static void disarm_deadline(js_context *ctx)` -- ctx->deadline = deadline_in(budget_ms); ctx->interrupted = 0; ctx->has_deadline = 1; } void js_task_begin(js_context...
- `js_set_time_budget` (function) `src/js_sandbox.c:733` `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)`
- `js_eval` (function) `src/js_sandbox.c:738` `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)`
- `js_eval_named` (function) `src/js_sandbox.c:742` `js_status js_eval_named(js_context *ctx, const char *src, size_t len,
                        con...`
- `js_eval_named_at` (function) `src/js_sandbox.c:747` `js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,
                        ...`
- `js_pump_jobs` (function) `src/js_sandbox.c:832` `int js_pump_jobs(js_context *ctx, int max_jobs)`
- `js_eval_once` (function) `src/js_sandbox.c:851` `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)`
- `js_result_free` (function) `src/js_sandbox.c:864` `void js_result_free(js_result *res)`
- `js_set_current_script` (function) `src/js_sandbox.c:892` `void js_set_current_script(js_context *ctx, const char *src, const char *type)`
- `js_context_raw` (function) `src/js_sandbox.c:928` `void *js_context_raw(js_context *ctx)`
- `mod_set_meta` (function) `src/js_sandbox.c:960` `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)` -- size_t cap = nlen + JS_MODULE_URL_MAX; char *out = (char *)calloc(cap, 1); if (out == NULL) {...
- `mod_loader` (function) `src/js_sandbox.c:969` `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)` -- free(out); return r; } /* Sets import.meta.url of a compiled module to its absolute URL. static void...
- `mod_normalize` (function) `src/js_sandbox.c:1005` `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);`
- `js_set_module_host` (function) `src/js_sandbox.c:1008` `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,
                        js...`
- `mod_fail` (function) `src/js_sandbox.c:1023` `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,
      ...` -- Fills res from the pending exception (or the given rejection value, which is * thrown first so the one capture path...
- `js_eval_module` (function) `src/js_sandbox.c:1038` `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,
        ...`
- `realm_of` (function) `src/js_sandbox.c:1105` `static JSContext *realm_of(js_context *c, JSValueConst g)` -- The owning js_context rides in each native's closure data, split into 32-bit * halves (no assumption about JS number...
- `throw_named` (function) `src/js_sandbox.c:1118` `static JSValue throw_named(JSContext *ctx, const char *name, const char *msg)`
- `m_realm_new` (function) `src/js_sandbox.c:1128` `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,
                     ...`
- `m_realm_eval` (function) `src/js_sandbox.c:1144` `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,
                    ...` -- __realmEval(global, code, name): a classic script in that realm.
- `m_realm_clone` (function) `src/js_sandbox.c:1180` `static JSValue m_realm_clone(JSContext *ctx, JSValueConst this_val, int argc,
                   ...` -- __realmClone(value, global): structured copy into global's realm through the * serializer WITHOUT bytecode -- a...
- `js_install_realms` (function) `src/js_sandbox.c:1202` `js_status js_install_realms(js_context *ctx)`

## src/js_trusted.c
Depends on: `include/js_trusted.h`, `include/web_storage.h`, `src/js_native_internal.h`
- `jt_enable_open` (function) `src/js_trusted.c:47` `jd_status jt_enable_open(js_context *ctx)`
- `jt_enable_observers` (function) `src/js_trusted.c:142` `jd_status jt_enable_observers(js_context *ctx)`
- `jt_viewport_hint` (function) `src/js_trusted.c:155` `jd_status jt_viewport_hint(js_context *ctx, int width, int height)`
- `jt_geometry_changed` (function) `src/js_trusted.c:169` `jd_status jt_geometry_changed(js_context *ctx)`
- `jt_enable_windows` (function) `src/js_trusted.c:237` `jd_status jt_enable_windows(js_context *ctx, int has_opener)`
- `jt_take_opens` (function) `src/js_trusted.c:261` `char *jt_take_opens(js_context *ctx)`
- `jt_enable_ws` (function) `src/js_trusted.c:338` `jd_status jt_enable_ws(js_context *ctx)`
- `jt_ws_ops_free` (function) `src/js_trusted.c:349` `void jt_ws_ops_free(jt_ws_op *ops, size_t n)`
- `hex_nibble` (function) `src/js_trusted.c:354` `static int hex_nibble(char c)`
- `ws_payload` (function) `src/js_trusted.c:361` `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)` -- } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for (size_t i = 0; i < n; ++i) {...
- `jt_take_ws` (function) `src/js_trusted.c:385` `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)`
- `jt_ws_event` (function) `src/js_trusted.c:436` `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)`
- `jt_enable_frames` (function) `src/js_trusted.c:624` `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
- `jt_seed_pair` (function) `src/js_trusted.c:672` `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
- `jt_enable_storage` (function) `src/js_trusted.c:682` `jd_status jt_enable_storage(js_context *ctx, const char *blob, size_t len)`
- `jt_take_storage` (function) `src/js_trusted.c:702` `int jt_take_storage(js_context *ctx, char **out, size_t *len)`
- `explicitly` (function) `src/js_trusted.c:750` `* explicitly (no window, no document). Delivery is always a timer task. */
static const char JT_W...`
- `jt_enable_worker` (function) `src/js_trusted.c:832` `jd_status jt_enable_worker(js_context *ctx)`

## src/js_url.c
Depends on: `include/js_url.h`, `include/url_whatwg.h`, `src/js_native_internal.h`
- `parts` (function) `src/js_url.c:77` `static JSValue parts(JSContext *ctx, uw_status st, uw_url *u)` -- "    toJSON(){ return V(this)[HREF]; }\n" "    static canParse(url,base=undefined){ return...
- `ju_parse` (function) `src/js_url.c:90` `static JSValue ju_parse(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
- `ju_set` (function) `src/js_url.c:108` `static JSValue ju_set(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- const char *s = JS_ToCStringLen(ctx, &n, argv[0]), *b = NULL; if (s == NULL) return JS_EXCEPTION; if (argc > 1 &&...
- `ju_install` (function) `src/js_url.c:129` `int ju_install(js_context *jc)`


Next: [API_p14.md](API_p14.md)
