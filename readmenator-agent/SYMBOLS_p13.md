# Symbols (page 13 of 24)
Previous: [SYMBOLS_p12.md](SYMBOLS_p12.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `jc_install` | function | `src/js_canvas.c:834` | `jd_status jc_install(js_context *ctx, int load_images)` |
| `jc_state` | struct | `src/js_canvas.c:26` | `` |
| `jc_take_dirty` | function | `src/js_canvas.c:885` | `int jc_take_dirty(js_context *ctx)` |
| `n_bind` | function | `src/js_canvas.c:160` | `static JSValue n_bind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_color` | function | `src/js_canvas.c:276` | `static JSValue n_color(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_composite` | function | `src/js_canvas.c:250` | `static JSValue n_composite(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_create` | function | `src/js_canvas.c:135` | `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_dash` | function | `src/js_canvas.c:337` | `static JSValue n_dash(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_decode` | function | `src/js_canvas.c:454` | `static JSValue n_decode(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_decode_data` | function | `src/js_canvas.c:463` | `static JSValue n_decode_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_dims` | function | `src/js_canvas.c:222` | `static JSValue n_dims(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_draw` | function | `src/js_canvas.c:357` | `static JSValue n_draw(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_from_argb` | function | `src/js_canvas.c:501` | `static JSValue n_from_argb(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_from_rgba` | function | `src/js_canvas.c:479` | `static JSValue n_from_rgba(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_get_data` | function | `src/js_canvas.c:386` | `static JSValue n_get_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_get_transform` | function | `src/js_canvas.c:240` | `static JSValue n_get_transform(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_grad` | function | `src/js_canvas.c:300` | `static JSValue n_grad(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_norm` | function | `src/js_canvas.c:262` | `static JSValue n_norm(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_op` | function | `src/js_canvas.c:176` | `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_put_data` | function | `src/js_canvas.c:405` | `static JSValue n_put_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_resize` | function | `src/js_canvas.c:152` | `static JSValue n_resize(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_snap` | function | `src/js_canvas.c:516` | `static JSValue n_snap(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `new_image` | function | `src/js_canvas.c:425` | `static JSValue new_image(JSContext *ctx, jc_state *s, img_pixels *px)` |
| `refs` | type_alias | `src/js_canvas.c:26` | `typedef struct jc_state { int refs;` |
| `state_finalizer` | function | `src/js_canvas.c:71` | `static void state_finalizer(JSRuntime *rt, JSValue val)` |
| `state_from` | function | `src/js_canvas.c:874` | `static jc_state *state_from(js_context *ctx)` |
| `state_of` | function | `src/js_canvas.c:98` | `static jc_state *state_of(JSValueConst this_val)` |
| `state_unref` | function | `src/js_canvas.c:50` | `static void state_unref(jc_state *s)` |
| `unbind` | function | `src/js_canvas.c:54` | `static void unbind(jc_canvas *cv)` |
| `jdce_install` | function | `src/js_custom_elements.c:213` | `int jdce_install(JSContext *ctx)` |
| `FREEDOM_JS_CUSTOM_ELEMENTS_H` | macro | `src/js_custom_elements.h:2` | `#define FREEDOM_JS_CUSTOM_ELEMENTS_H` |
| `jdce_install` | function | `src/js_custom_elements.h:9` | `int jdce_install(JSContext *ctx);` |
| `jda_flag` | function | `src/js_doc_all.c:47` | `static JSValue jda_flag(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `jda_install` | function | `src/js_doc_all.c:53` | `int jda_install(js_context *jc)` |
| `JD_COMPUTED_VALUE_MAX` | macro | `src/js_dom.c:437` | `#define JD_COMPUTED_VALUE_MAX` |
| `JD_QSA_INLINE` | macro | `src/js_dom.c:507` | `#define JD_QSA_INLINE` |
| `_GNU_SOURCE` | macro | `src/js_dom.c:10` | `#define _GNU_SOURCE` |
| `attrNames` | function | `src/js_dom.c:750` | `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so      * a missing '...` |
| `cancels` | function | `src/js_dom.c:1546` | `* cancels (HTML 4.10.5.4 legacy pre-activation);` |
| `context` | function | `src/js_dom.c:1038` | `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...` |
| `empty` | function | `src/js_dom.c:1565` | `* inert: DOM interface constructors are empty (instanceof yields false, harmless);` |
| `enough` | function | `src/js_dom.c:1179` | `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...` |
| `fails` | function | `src/js_dom.c:2146` | `* cap is reached or an allocation fails (caller stops), else 0. */ static int cb_append(char **bu...` |
| `geometry` | function | `src/js_dom.c:1567` | `* constant geometry (zero real leak);` |
| `jd_flush_custom_elements` | function | `src/js_dom.c:2132` | `void jd_flush_custom_elements(js_context *ctx)` |
| `jd_freeze_mutators` | function | `src/js_dom.c:644` | `static int jd_freeze_mutators(JSContext *jsctx)` |
| `jd_get_cookies` | function | `src/js_dom.c:2317` | `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz)` |
| `jd_handle` | function | `src/js_dom.c:40` | `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)` |
| `jd_handle_or_null` | function | `src/js_dom.c:47` | `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)` |
| `jd_idx` | function | `src/js_dom.c:31` | `dom_index *jd_idx(JSContext *ctx)` |
| `jd_install` | function | `src/js_dom.c:2038` | `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)` |
| `jd_install_console` | function | `src/js_dom.c:2260` | `jd_status jd_install_console(js_context *ctx, fb_buffer *log)` |
| `jd_is_mutator` | function | `src/js_dom.c:638` | `static int jd_is_mutator(const char *name)` |
| `jd_method` | struct | `src/js_dom.c:486` | `` |
| `jd_opaque_get` | function | `src/js_dom.c:27` | `jd_opaque *jd_opaque_get(JSContext *ctx)` |
| `jd_query_list` | function | `src/js_dom.c:70` | `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)` |
| `jd_rebind` | function | `src/js_dom.c:2122` | `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)` |
| `jd_set_computed` | function | `src/js_dom.c:2340` | `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)` |
| `jd_set_cookies` | function | `src/js_dom.c:2297` | `jd_status jd_set_cookies(js_context *ctx, const char *cookies)` |
| `jd_set_geometry` | function | `src/js_dom.c:2351` | `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)` |
| `js_env` | function | `src/js_dom.c:1573` | `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the  * document shim (uses...` |
| `m_append_child` | function | `src/js_dom.c:264` | `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_attr_names` | function | `src/js_dom.c:568` | `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_child_node` | function | `src/js_dom.c:159` | `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_clone_node` | function | `src/js_dom.c:306` | `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_closest` | function | `src/js_dom.c:556` | `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_computed` | function | `src/js_dom.c:443` | `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_char` | function | `src/js_dom.c:174` | `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_element` | function | `src/js_dom.c:252` | `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_first_child` | function | `src/js_dom.c:143` | `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_get_attribute` | function | `src/js_dom.c:122` | `static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_get_by_class` | function | `src/js_dom.c:106` | `static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_get_by_tag` | function | `src/js_dom.c:100` | `static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_get_element_by_id` | function | `src/js_dom.c:59` | `static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,                        ...` |
| `m_get_inner_html` | function | `src/js_dom.c:381` | `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_get_title` | function | `src/js_dom.c:231` | `static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,                            int ...` |
| `m_insert_before` | function | `src/js_dom.c:316` | `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_matches` | function | `src/js_dom.c:544` | `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_move_children` | function | `src/js_dom.c:275` | `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_next_sibling` | function | `src/js_dom.c:188` | `static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_node_count` | function | `src/js_dom.c:53` | `static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_node_kind` | function | `src/js_dom.c:152` | `static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_parent` | function | `src/js_dom.c:135` | `static JSValue m_parent(JSContext *ctx, JSValueConst this_val,                         int argc, ...` |
| `m_precedes` | function | `src/js_dom.c:196` | `static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_query_selector` | function | `src/js_dom.c:495` | `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_query_selector_all` | function | `src/js_dom.c:510` | `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,                       ...` |
| `m_rect` | function | `src/js_dom.c:422` | `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_remove_attribute` | function | `src/js_dom.c:353` | `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,                         ...` |
| `m_remove_child` | function | `src/js_dom.c:328` | `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_set_attribute` | function | `src/js_dom.c:337` | `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_set_defined` | function | `src/js_dom.c:298` | `static JSValue m_set_defined(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_set_inner_html` | function | `src/js_dom.c:365` | `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_set_text` | function | `src/js_dom.c:217` | `static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_set_title` | function | `src/js_dom.c:239` | `static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,                            int ...` |
| `m_sibling_node` | function | `src/js_dom.c:166` | `static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_tag_name` | function | `src/js_dom.c:112` | `static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_take_template` | function | `src/js_dom.c:289` | `static JSValue m_take_template(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_text_content` | function | `src/js_dom.c:207` | `static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,                             ...` |
| `ms` | function | `src/js_dom.c:1325` | `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);` |
| `scripts` | function | `src/js_dom.c:1003` | `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...` |
| `size` | function | `src/js_dom.c:1570` | `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);` |
| `table` | function | `src/js_dom.c:678` | `* a table (__dom.viewport() non-null);` |
| `__async` | function | `src/js_dom_ext.c:1515` | `* The written value lives in __async (js_reflect);` |
| `cancels` | function | `src/js_dom_ext.c:1100` | `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);` |
| `focus` | function | `src/js_dom_ext.c:1541` | `* focus() did nothing and activeElement was always <body>. */ static const char JDX_FOCUS_SHIM[] ...` |
| `identity` | function | `src/js_dom_ext.c:109` | `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...` |
| `jd_install_geolocation` | function | `src/js_dom_ext.c:1623` | `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)` |
| `jd_install_indexeddb` | function | `src/js_dom_ext.c:1642` | `jd_status jd_install_indexeddb(js_context *ctx)` |
| `jd_install_repl_api` | function | `src/js_dom_ext.c:1602` | `jd_status jd_install_repl_api(js_context *ctx)` |
| `jd_set_repl_css` | function | `src/js_dom_ext.c:1610` | `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)` |
| `jdx_install` | function | `src/js_dom_ext.c:1592` | `int jdx_install(JSContext *ctx)` |
| `one` | function | `src/js_dom_ext.c:243` | `* cascade parses one (spec/js_dom.md 7k.1). A root with no <style> yet keeps its own id. */ " var...` |
| `order` | function | `src/js_dom_ext.c:1473` | `* run in insertion order (HTML's "list of scripts that will execute in order as soon as  * possib...` |
| `registration` | function | `src/js_dom_ext.c:586` | `* registration (options, attributeFilter, subtree) and delivered in one microtask. An  * observer...` |
| `run` | function | `src/js_dom_ext.c:1458` | `static int run(JSContext *ctx, const char *src, size_t len, const char *name)` |
| `FREEDOM_JS_DOM_EXT_H` | macro | `src/js_dom_ext.h:2` | `#define FREEDOM_JS_DOM_EXT_H` |
| `jdx_install` | function | `src/js_dom_ext.h:10` | `int jdx_install(JSContext *ctx);` |
| `FREEDOM_JS_DOM_INTERNAL_H` | macro | `src/js_dom_internal.h:2` | `#define FREEDOM_JS_DOM_INTERNAL_H` |
| `jd_handle` | function | `src/js_dom_internal.h:14` | `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out);` |
| `jd_idx` | function | `src/js_dom_internal.h:12` | `dom_index *jd_idx(JSContext *ctx);` |
| `jd_opaque_get` | function | `src/js_dom_internal.h:11` | `jd_opaque *jd_opaque_get(JSContext *ctx);` |
| `_GNU_SOURCE` | macro | `src/js_embed.c:6` | `#define _GNU_SOURCE` |
| `jd_inject_video_shim` | function | `src/js_embed.c:244` | `jd_status jd_inject_video_shim(js_context *ctx)` |
| `jd_process_iframes` | function | `src/js_embed.c:255` | `void jd_process_iframes(js_context *ctx, dom_index *idx,                         jd_fetch_fn fn, ...` |
| `jd_video_from_scripts` | function | `src/js_embed.c:205` | `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts,                    ...` |
| `try_create_iframe_from_script` | function | `src/js_embed.c:88` | `static int try_create_iframe_from_script(dom_index *idx,                                         ...` |
| `PERF_ORIGIN_EPOCH` | macro | `src/js_env.c:467` | `#define PERF_ORIGIN_EPOCH` |
| `_POSIX_C_SOURCE` | macro | `src/js_env.c:17` | `#define _POSIX_C_SOURCE` |
| `build_crypto` | function | `src/js_env.c:469` | `static int build_crypto(JSContext *ctx, JSValueConst global)` |
| `build_languages` | function | `src/js_env.c:264` | `static JSValue build_languages(JSContext *ctx, const char *langs)` |
| `build_navigator` | function | `src/js_env.c:332` | `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,         ...` |
| `build_perf_navigation` | function | `src/js_env.c:511` | `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)` |
| `build_perf_timing` | function | `src/js_env.c:497` | `static int build_perf_timing(JSContext *ctx, JSValueConst perf)` |
| `build_performance` | function | `src/js_env.c:523` | `static int build_performance(JSContext *ctx, JSValueConst global, int exact)` |
| `build_readback_obj` | function | `src/js_env.c:607` | `static int build_readback_obj(JSContext *ctx, JSValueConst global,                               ...` |
| `build_screen` | function | `src/js_env.c:425` | `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)` |
| `def_fn` | function | `src/js_env.c:257` | `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,                   JSCFuncti...` |
| `def_int` | function | `src/js_env.c:253` | `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)` |
| `def_str` | function | `src/js_env.c:249` | `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)` |
| `def_val` | function | `src/js_env.c:243` | `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)` |
| `je_install` | function | `src/js_env.c:620` | `je_status je_install(js_context *ctx, int screen_w, int screen_h)` |
| `je_install_canvas` | function | `src/js_env.c:650` | `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)` |
| `je_install_identity` | function | `src/js_env.c:624` | `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,                       ...` |
| `je_install_identity_trusted` | function | `src/js_env.c:629` | `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,               ...` |
| `m_captured` | function | `src/js_env.c:299` | `static JSValue m_captured(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,   ...` |
| `m_date_now` | function | `src/js_env.c:51` | `static JSValue m_date_now(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_date_now_exact` | function | `src/js_env.c:73` | `static JSValue m_date_now_exact(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_empty_array` | function | `src/js_env.c:99` | `static JSValue m_empty_array(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_get_random_values` | function | `src/js_env.c:117` | `static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,                        ...` |
| `m_perf_now` | function | `src/js_env.c:59` | `static JSValue m_perf_now(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_perf_now_exact` | function | `src/js_env.c:79` | `static JSValue m_perf_now_exact(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_random_uuid` | function | `src/js_env.c:147` | `static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_subtle_digest` | function | `src/js_env.c:190` | `static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_subtle_null` | function | `src/js_env.c:164` | `static JSValue m_subtle_null(JSContext *ctx, JSValueConst this_val,                              ...` |
| `make_readback` | function | `src/js_env.c:599` | `static JSValue make_readback(JSContext *ctx, uint64_t key)` |
| `monotonic_ms` | function | `src/js_env.c:43` | `static double monotonic_ms(void)` |
| `override_date_now` | function | `src/js_env.c:555` | `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)` |
| `primitives` | function | `src/js_env.c:6` | `* the pure anti_fp primitives (one audited source of normalized constants);` |
| `promote_to_getters` | function | `src/js_env.c:307` | `static int promote_to_getters(JSContext *ctx, JSValueConst vals, JSValueConst proto)` |
| `reject_named` | function | `src/js_env.c:173` | `static JSValue reject_named(JSContext *ctx, const char *name, const char *msg)` |
| `wall_clock_ms` | function | `src/js_env.c:37` | `static uint64_t wall_clock_ms(void)` |
| `jev_install` | function | `src/js_event_model.c:158` | `int jev_install(js_context *jc)` |
| `_GNU_SOURCE` | macro | `src/js_events.c:6` | `#define _GNU_SOURCE` |
| `jd_call_host` | function | `src/js_events.c:115` | `static int32_t jd_call_host(JSContext *jsctx, const char *name, int argc, JSValue *argv, int32_t ...` |
| `jd_click_state` | struct | `src/js_events.c:26` | `` |
| `jd_click_state_free` | function | `src/js_events.c:35` | `void jd_click_state_free(jd_click_state *s)` |
| `jd_click_state_new` | function | `src/js_events.c:30` | `jd_click_state *jd_click_state_new(void)` |
| `jd_eval_default_action` | function | `src/js_events.c:53` | `static int jd_eval_default_action(JSContext *jsctx, const char *src, size_t n,                   ...` |
| `jd_fire_click` | function | `src/js_events.c:67` | `int jd_fire_click(js_context *ctx, dom_node_id node_id)` |
| `jd_fire_click_at` | function | `src/js_events.c:71` | `int jd_fire_click_at(js_context *ctx, dom_node_id node_id, int client_x, int client_y)` |
| `jd_fire_event` | function | `src/js_events.c:150` | `int jd_fire_event(js_context *ctx, dom_node_id node_id,                   const char *event_type,...` |
| `jd_fire_host_key` | function | `src/js_events.c:138` | `static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key...` |
| `jd_fire_mouse_event` | function | `src/js_events.c:199` | `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,                         const char ...` |
| `jd_fire_submit` | function | `src/js_events.c:97` | `int jd_fire_submit(js_context *ctx, dom_node_id form_node_id)` |
| `jd_fire_submit_from` | function | `src/js_events.c:85` | `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from)` |
| `jd_focus_node` | function | `src/js_events.c:187` | `dom_node_id jd_focus_node(js_context *ctx)` |
| `jd_install_events` | function | `src/js_events.c:39` | `jd_status jd_install_events(js_context *ctx, jd_click_state *state)` |
| `_GNU_SOURCE` | macro | `src/js_fetch.c:6` | `#define _GNU_SOURCE` |
| `jd_body_arg` | function | `src/js_fetch.c:71` | `static const char *jd_body_arg(JSContext *ctx, JSValueConst v, size_t *len, const char **owned)` |
| `jd_install_xhr` | function | `src/js_fetch.c:373` | `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)` |
| `jd_install_xhr_ex` | function | `src/js_fetch.c:400` | `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,                    ...` |
| `jd_net_deliver` | function | `src/js_fetch.c:377` | `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...` |
| `jd_pack_ptr` | function | `src/js_fetch.c:29` | `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)` |
| `jd_reply_object` | function | `src/js_fetch.c:44` | `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,            ...` |
| `jd_unpack_ptr` | function | `src/js_fetch.c:34` | `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)` |
| `m_host_fetch` | function | `src/js_fetch.c:83` | `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_host_fetch_async` | function | `src/js_fetch.c:114` | `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,                         ...` |
| `send` | function | `src/js_fetch.c:137` | `* callbacks fire right after send();` |
| `task` | function | `src/js_fetch.c:349` | `* current task (the page never waits on it);` |
| `JG_INDEX_SLOTS` | macro | `src/js_geom.c:14` | `#define JG_INDEX_SLOTS` |
| `JG_SLOT_EMPTY` | macro | `src/js_geom.c:15` | `#define JG_SLOT_EMPTY` |
| `clamp_coord` | function | `src/js_geom.c:27` | `static int32_t clamp_coord(double v, double lo)` |
| `cmp_node` | function | `src/js_geom.c:78` | `static int cmp_node(const void *pa, const void *pb)` |
| `fnv` | function | `src/js_geom.c:212` | `static uint64_t fnv(uint64_t h, int32_t v)` |
| `grow` | function | `src/js_geom.c:33` | `static int grow(jg_table *t)` |
| `in_range` | function | `src/js_geom.c:182` | `static int in_range(int32_t v, int32_t lo)` |
| `index_of` | function | `src/js_geom.c:109` | `static size_t index_of(jg_table *t, uint32_t *slots, dom_node_id node, const jg_rect *seed,      ...` |
| `jg_add` | function | `src/js_geom.c:52` | `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h)` |
| `jg_aggregate` | function | `src/js_geom.c:124` | `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)` |
| `jg_decode` | function | `src/js_geom.c:186` | `int jg_decode(const int32_t *in, size_t n, jg_table *out)` |
| `jg_encode` | function | `src/js_geom.c:167` | `int jg_encode(const jg_table *t, int32_t *out, size_t cap)` |
| `jg_find` | function | `src/js_geom.c:96` | `const jg_rect *jg_find(const jg_table *t, dom_node_id node)` |
| `jg_finish` | function | `src/js_geom.c:83` | `int jg_finish(jg_table *t)` |
| `jg_free` | function | `src/js_geom.c:21` | `void jg_free(jg_table *t)` |
| `jg_hash` | function | `src/js_geom.c:221` | `uint64_t jg_hash(const jg_table *t)` |
| `jg_init` | function | `src/js_geom.c:17` | `void jg_init(jg_table *t)` |
| `jg_wire_len` | function | `src/js_geom.c:163` | `size_t jg_wire_len(const jg_table *t)` |
| `push` | function | `src/js_geom.c:45` | `static int push(jg_table *t, dom_node_id node, int32_t x, int32_t y, int32_t w, int32_t h)` |
| `slot_of` | function | `src/js_geom.c:102` | `static uint32_t slot_of(dom_node_id n)` |
| `unite` | function | `src/js_geom.c:63` | `static int unite(jg_rect *a, const jg_rect *b)` |
| `jid_finish` | function | `src/js_idl.c:168` | `int jid_finish(js_context *jc)` |
| `jid_install` | function | `src/js_idl.c:158` | `int jid_install(js_context *jc)` |
| `jit_install` | function | `src/js_inner_text.c:69` | `int jit_install(js_context *jc)` |
| `ji_install` | function | `src/js_intl.c:423` | `int ji_install(js_context *ctx)` |
| `jd_frag_push` | function | `src/js_location.c:308` | `int jd_frag_push(js_context *ctx, const char *url, int replace)` |
| `jd_lp_set` | function | `src/js_location.c:25` | `static void jd_lp_set(JSContext *ctx, JSValue obj, const char *name,                       const ...` |
| `jd_pop_state` | function | `src/js_location.c:332` | `int jd_pop_state(js_context *ctx, int index)` |
| `jd_set_location` | function | `src/js_location.c:165` | `jd_status jd_set_location(js_context *ctx, const char *href, const url_parts *parts)` |
| `jd_take_history` | function | `src/js_location.c:277` | `char *jd_take_history(js_context *ctx, int *go)` |
| `jd_take_nav_request` | function | `src/js_location.c:199` | `int jd_take_nav_request(js_context *ctx, char *buf, size_t bufsz, int *replace)` |
| `jd_take_scroll` | function | `src/js_location.c:242` | `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])` |
| `jl_m_hist_target` | function | `src/js_location.c:36` | `JSValue jl_m_hist_target(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `numbers` | function | `src/js_location.c:238` | `* numbers (never as source);` |
| `FREEDOM_JS_LOCATION_INTERNAL_H` | macro | `src/js_location_internal.h:2` | `#define FREEDOM_JS_LOCATION_INTERNAL_H` |
| `header` | function | `src/js_location_internal.h:6` | `* stay out of every public header (include/ never sees quickjs.h). */ #include "quickjs.h" JSValue...` |
| `fn` | type_alias | `src/js_media.c:38` | `typedef struct jm_hook { jm_frames_fn fn;` |
| `jm_hook` | struct | `src/js_media.c:38` | `` |
| `jm_install` | function | `src/js_media.c:141` | `jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx)` |
| `n_frames` | function | `src/js_media.c:41` | `static JSValue n_frames(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,     ...` |
| `n_probe` | function | `src/js_media.c:19` | `static JSValue n_probe(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `JN_SUPPORTS_MAX` | macro | `src/js_native.c:14` | `#define JN_SUPPORTS_MAX` |
| `jn_class_id` | function | `src/js_native.c:16` | `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)` |
| `jn_css_ok` | function | `src/js_native.c:36` | `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `jn_host_eval` | function | `src/js_native.c:26` | `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)` |
| `jn_seal` | function | `src/js_native.c:218` | `int jn_seal(js_context *ctx)` |
| `FREEDOM_JS_NATIVE_INTERNAL_H` | macro | `src/js_native_internal.h:6` | `#define FREEDOM_JS_NATIVE_INTERNAL_H` |
| `js_context` | struct | `src/js_native_internal.h:20` | `` |
| `js_host_slot` | function | `src/js_native_internal.h:21` | `JSValue *js_host_slot(struct js_context *ctx);` |
| `eq_ci` | function | `src/js_policy.c:12` | `static int eq_ci(const char *a, const char *b)` |
| `jsp_enabled` | function | `src/js_policy.c:22` | `bool jsp_enabled(jsp_mode mode, int host_allowlisted)` |
| `jsp_mode_from_str` | function | `src/js_policy.c:39` | `jsp_mode jsp_mode_from_str(const char *s)` |
| `jsp_mode_str` | function | `src/js_policy.c:51` | `const char *jsp_mode_str(jsp_mode mode)` |
| `jsp_present_trusted` | function | `src/js_policy.c:35` | `bool jsp_present_trusted(int host_allowlisted)` |
| `jsp_trusted` | function | `src/js_policy.c:31` | `bool jsp_trusted(bool js_enabled, int host_allowlisted)` |
| `jrf_install` | function | `src/js_reflect.c:403` | `int jrf_install(js_context *ctx)` |
| `jrf_install_navigator` | function | `src/js_reflect.c:407` | `int jrf_install_navigator(js_context *ctx)` |
| `run` | function | `src/js_reflect.c:393` | `static int run(js_context *jc, const char *src, size_t len, const char *name)` |
| `JS_MODULE_URL_MAX` | macro | `src/js_sandbox.c:933` | `#define JS_MODULE_URL_MAX` |
| `JS_PROFILE_KEY_MAX` | macro | `src/js_sandbox.c:36` | `#define JS_PROFILE_KEY_MAX` |
| `JS_PROFILE_SLOTS` | macro | `src/js_sandbox.c:35` | `#define JS_PROFILE_SLOTS` |
| `_POSIX_C_SOURCE` | macro | `src/js_sandbox.c:12` | `#define _POSIX_C_SOURCE` |
| `arm_deadline` | function | `src/js_sandbox.c:709` | `static void arm_deadline(js_context *ctx, uint64_t budget_ms)` |
| `deadline_in` | function | `src/js_sandbox.c:697` | `static struct timespec deadline_in(uint64_t ms)` |
| `disarm_deadline` | function | `src/js_sandbox.c:724` | `static void disarm_deadline(js_context *ctx)` |
| `host_dup` | function | `src/js_sandbox.c:180` | `static char *host_dup(const char *src, size_t len)` |
| `install_host_hide` | function | `src/js_sandbox.c:619` | `static int install_host_hide(JSContext *c)` |
| `is_ascii_digit` | function | `src/js_sandbox.c:427` | `static int is_ascii_digit(char c)` |
| `jm_calloc` | function | `src/js_sandbox.c:144` | `static void *jm_calloc(void *opaque, size_t count, size_t size)` |
| `jm_free` | function | `src/js_sandbox.c:154` | `static void jm_free(void *opaque, void *ptr)` |
| `jm_malloc` | function | `src/js_sandbox.c:136` | `static void *jm_malloc(void *opaque, size_t size)` |
| `jm_realloc` | function | `src/js_sandbox.c:160` | `static void *jm_realloc(void *opaque, void *ptr, size_t size)` |
| `jm_usable_size` | function | `src/js_sandbox.c:170` | `static size_t jm_usable_size(const void *ptr)` |
| `js_context` | struct | `src/js_sandbox.c:38` | `` |
| `js_context_free` | function | `src/js_sandbox.c:684` | `void js_context_free(js_context *ctx)` |
| `js_context_new` | function | `src/js_sandbox.c:629` | `js_status js_context_new(const js_limits *lim, js_context **out)` |
| `js_context_raw` | function | `src/js_sandbox.c:928` | `void *js_context_raw(js_context *ctx)` |
| `js_devtools_enable` | function | `src/js_sandbox.c:381` | `void js_devtools_enable(js_context *ctx)` |
| `js_devtools_expose` | function | `src/js_sandbox.c:387` | `js_status js_devtools_expose(js_context *ctx)` |
| `js_eval` | function | `src/js_sandbox.c:738` | `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)` |
| `js_eval_module` | function | `src/js_sandbox.c:1038` | `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,         ...` |
| `js_eval_named` | function | `src/js_sandbox.c:742` | `js_status js_eval_named(js_context *ctx, const char *src, size_t len,                         con...` |
| `js_eval_named_at` | function | `src/js_sandbox.c:747` | `js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,                         ...` |
| `js_eval_once` | function | `src/js_sandbox.c:851` | `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)` |
| `js_host_hide` | function | `src/js_sandbox.c:608` | `static JSValue js_host_hide(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `js_host_slot` | function | `src/js_sandbox.c:78` | `JSValue *js_host_slot(struct js_context *ctx)` |
| `js_install_realms` | function | `src/js_sandbox.c:1202` | `js_status js_install_realms(js_context *ctx)` |
| `js_interrupt_cb` | function | `src/js_sandbox.c:403` | `static int js_interrupt_cb(JSRuntime *rt, void *opaque)` |
| `js_limits_default` | function | `src/js_sandbox.c:577` | `js_limits js_limits_default(void)` |
| `js_loc_from_stack` | function | `src/js_sandbox.c:429` | `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap,                       i...` |
| `js_mem_state` | struct | `src/js_sandbox.c:29` | `` |
| `js_prime_stack_limit` | function | `src/js_sandbox.c:575` | `void js_prime_stack_limit(void)` |
| `js_profile_enable` | function | `src/js_sandbox.c:231` | `void js_profile_enable(js_context *ctx)` |
| `js_profile_report` | function | `src/js_sandbox.c:237` | `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n)` |
| `js_pump_jobs` | function | `src/js_sandbox.c:832` | `int js_pump_jobs(js_context *ctx, int max_jobs)` |
| `js_rejection_cb` | function | `src/js_sandbox.c:92` | `static void js_rejection_cb(JSContext *jc, JSValueConst promise, JSValueConst reason,            ...` |
| `js_result_free` | function | `src/js_sandbox.c:864` | `void js_result_free(js_result *res)` |
| `js_set_current_script` | function | `src/js_sandbox.c:892` | `void js_set_current_script(js_context *ctx, const char *src, const char *type)` |
| `js_set_memory_limit` | function | `src/js_sandbox.c:677` | `js_status js_set_memory_limit(js_context *ctx, size_t bytes)` |
| `js_set_module_host` | function | `src/js_sandbox.c:1008` | `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,                         js...` |
| `js_set_time_budget` | function | `src/js_sandbox.c:733` | `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)` |
| `js_stack_limit_for` | function | `src/js_sandbox.c:554` | `size_t js_stack_limit_for(size_t soft_stack)` |
| `js_task_begin` | function | `src/js_sandbox.c:715` | `void js_task_begin(js_context *ctx)` |
| `js_throws_enable` | function | `src/js_sandbox.c:337` | `void js_throws_enable(js_context *ctx)` |
| `js_throws_report` | function | `src/js_sandbox.c:343` | `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n)` |
| `js_validate_source` | function | `src/js_sandbox.c:595` | `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)` |
| `limit` | type_alias | `src/js_sandbox.c:29` | `typedef struct js_mem_state { size_t limit;` |
| `limits_resolve` | function | `src/js_sandbox.c:586` | `static js_limits limits_resolve(const js_limits *lim)` |
| `m_fb_report` | function | `src/js_sandbox.c:365` | `static JSValue m_fb_report(JSContext *jsctx, JSValueConst this_val, int argc, JSValueConst *argv,...` |
| `m_realm_clone` | function | `src/js_sandbox.c:1180` | `static JSValue m_realm_clone(JSContext *ctx, JSValueConst this_val, int argc,                    ...` |
| `m_realm_eval` | function | `src/js_sandbox.c:1144` | `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,                     ...` |
| `m_realm_new` | function | `src/js_sandbox.c:1128` | `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,                      ...` |
| `mod_fail` | function | `src/js_sandbox.c:1023` | `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,       ...` |
| `mod_loader` | function | `src/js_sandbox.c:969` | `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)` |
| `mod_normalize` | function | `src/js_sandbox.c:1005` | `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);` |
| `mod_set_meta` | function | `src/js_sandbox.c:960` | `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)` |
| `process_soft_stack` | function | `src/js_sandbox.c:565` | `static size_t process_soft_stack(void)` |
| `profile_sample` | function | `src/js_sandbox.c:199` | `static void profile_sample(js_context *c, unsigned weight_ms)` |
| `realm_of` | function | `src/js_sandbox.c:1105` | `static JSContext *realm_of(js_context *c, JSValueConst g)` |
| `rej_remove` | function | `src/js_sandbox.c:84` | `static void rej_remove(js_context *c, size_t i)` |
| `rej_report` | function | `src/js_sandbox.c:111` | `static void rej_report(js_context *c)` |
| `throw_hook_cb` | function | `src/js_sandbox.c:317` | `static void throw_hook_cb(JSContext *ctx, JSValueConst obj, void *opaque)` |
| `throw_key` | function | `src/js_sandbox.c:260` | `static void throw_key(JSContext *ctx, JSValueConst obj, char *key, size_t cap)` |
| `throw_named` | function | `src/js_sandbox.c:1118` | `static JSValue throw_named(JSContext *ctx, const char *name, const char *msg)` |
| `timespec_diff_ms` | function | `src/js_sandbox.c:194` | `static long timespec_diff_ms(const struct timespec *a, const struct timespec *b)` |
| `timespec_reached` | function | `src/js_sandbox.c:189` | `static int timespec_reached(const struct timespec *now, const struct timespec *deadline)` |
| `undefined` | function | `src/js_sandbox.c:527` | `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...` |
| `JT_IO_MAX_STR` | macro | `src/js_trusted.c:60` | `#define JT_IO_MAX_STR` |
| `explicitly` | function | `src/js_trusted.c:750` | `* explicitly (no window, no document). Delivery is always a timer task. */ static const char JT_W...` |
| `hex_nibble` | function | `src/js_trusted.c:354` | `static int hex_nibble(char c)` |
| `jt_enable_frames` | function | `src/js_trusted.c:624` | `jd_status jt_enable_frames(js_context *ctx, int frame_id)` |
| `jt_enable_observers` | function | `src/js_trusted.c:142` | `jd_status jt_enable_observers(js_context *ctx)` |
| `jt_enable_open` | function | `src/js_trusted.c:47` | `jd_status jt_enable_open(js_context *ctx)` |
| `jt_enable_storage` | function | `src/js_trusted.c:682` | `jd_status jt_enable_storage(js_context *ctx, const char *blob, size_t len)` |
| `jt_enable_windows` | function | `src/js_trusted.c:237` | `jd_status jt_enable_windows(js_context *ctx, int has_opener)` |
| `jt_enable_worker` | function | `src/js_trusted.c:832` | `jd_status jt_enable_worker(js_context *ctx)` |
| `jt_enable_ws` | function | `src/js_trusted.c:338` | `jd_status jt_enable_ws(js_context *ctx)` |
| `jt_geometry_changed` | function | `src/js_trusted.c:169` | `jd_status jt_geometry_changed(js_context *ctx)` |
| `jt_seed_ctx` | struct | `src/js_trusted.c:670` | `` |
| `jt_seed_pair` | function | `src/js_trusted.c:672` | `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)` |
| `jt_take_opens` | function | `src/js_trusted.c:261` | `char *jt_take_opens(js_context *ctx)` |
| `jt_take_storage` | function | `src/js_trusted.c:702` | `int jt_take_storage(js_context *ctx, char **out, size_t *len)` |
| `jt_take_ws` | function | `src/js_trusted.c:385` | `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)` |
| `jt_viewport_hint` | function | `src/js_trusted.c:155` | `jd_status jt_viewport_hint(js_context *ctx, int width, int height)` |
| `jt_ws_event` | function | `src/js_trusted.c:436` | `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)` |
| `jt_ws_ops_free` | function | `src/js_trusted.c:349` | `void jt_ws_ops_free(jt_ws_op *ops, size_t n)` |
| `ws_payload` | function | `src/js_trusted.c:361` | `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)` |
| `URL` | class | `src/js_url.c:56` | `` |
| `URLSearchParams` | class | `src/js_url.c:28` | `` |
| `ju_install` | function | `src/js_url.c:129` | `int ju_install(js_context *jc)` |
| `ju_parse` | function | `src/js_url.c:90` | `static JSValue ju_parse(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `ju_set` | function | `src/js_url.c:108` | `static JSValue ju_set(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `parts` | function | `src/js_url.c:77` | `static JSValue parts(JSContext *ctx, uw_status st, uw_url *u)` |
| `bytes_of` | function | `src/js_wasm.c:159` | `static int bytes_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n)` |
| `export_of` | function | `src/js_wasm.c:223` | `static wasm_extern_t *export_of(const jw_inst *in, int32_t idx, wasm_externkind_t k)` |
| `global_arg` | function | `src/js_wasm.c:536` | `static wasm_global_t *global_arg(JSContext *ctx, jw_inst *in, int argc, JSValueConst *argv)` |
| `inst_arg` | function | `src/js_wasm.c:503` | `static jw_inst *inst_arg(JSContext *ctx, int argc, JSValueConst *argv)` |
| `inst_finalizer` | function | `src/js_wasm.c:137` | `static void inst_finalizer(JSRuntime *rt, JSValue v)` |
| `inst_mark` | function | `src/js_wasm.c:146` | `static void inst_mark(JSRuntime *rt, JSValueConst v, JS_MarkFunc *mark)` |
| `inst_unref` | function | `src/js_wasm.c:88` | `static void inst_unref(JSRuntime *rt, jw_inst *in)` |
| `jw_host` | struct | `src/js_wasm.c:37` | `` |
| `jw_inst` | type_alias | `src/js_wasm.c:34` | `typedef struct jw_inst jw_inst;` |
| `jw_inst` | struct | `src/js_wasm.c:45` | `` |
| `jw_install` | function | `src/js_wasm.c:676` | `jd_status jw_install(js_context *ctx)` |
| `jw_mod` | struct | `src/js_wasm.c:30` | `` |
| `jw_ready` | function | `src/js_wasm.c:71` | `static int jw_ready(void)` |
| `jw_throw` | function | `src/js_wasm.c:64` | `static JSValue jw_throw(JSContext *ctx, const char *name, const char *msg)` |
| `kind_name` | function | `src/js_wasm.c:212` | `static const char *kind_name(wasm_externkind_t k)` |
| `mod_finalizer` | function | `src/js_wasm.c:132` | `static void mod_finalizer(JSRuntime *rt, JSValue v)` |
| `mod_unref` | function | `src/js_wasm.c:82` | `static void mod_unref(jw_mod *m)` |
| `n_call` | function | `src/js_wasm.c:347` | `static JSValue n_call(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,       ...` |
| `n_compile` | function | `src/js_wasm.c:243` | `static JSValue n_compile(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_global_get` | function | `src/js_wasm.c:544` | `static JSValue n_global_get(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_global_set` | function | `src/js_wasm.c:556` | `static JSValue n_global_set(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_mem_buffer` | function | `src/js_wasm.c:510` | `static JSValue n_mem_buffer(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_mem_grow` | function | `src/js_wasm.c:525` | `static JSValue n_mem_grow(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_mod_exports` | function | `src/js_wasm.c:287` | `static JSValue n_mod_exports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_mod_imports` | function | `src/js_wasm.c:266` | `static JSValue n_mod_imports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_table_len` | function | `src/js_wasm.c:573` | `static JSValue n_table_len(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_validate` | function | `src/js_wasm.c:231` | `static JSValue n_validate(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `name_js` | function | `src/js_wasm.c:205` | `static JSValue name_js(JSContext *ctx, const wasm_name_t *n)` |
| `refs` | type_alias | `src/js_wasm.c:29` | `typedef struct jw_mod { int refs;` |
| `to_js` | function | `src/js_wasm.c:194` | `static JSValue to_js(JSContext *ctx, const wasm_val_t *v)` |
| `to_wasm` | function | `src/js_wasm.c:182` | `static int to_wasm(JSContext *ctx, JSValueConst v, wasm_valkind_t k, wasm_val_t *out)` |
| `blob_of` | function | `src/js_webgl.c:61` | `static int blob_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n, const char **tmp)` |
| `exec` | type_alias | `src/js_webgl.c:17` | `typedef struct jgl_state { jgl_exec_fn exec;` |
| `jgl_finalizer` | function | `src/js_webgl.c:26` | `static void jgl_finalizer(JSRuntime *rt, JSValue val)` |
| `jgl_install` | function | `src/js_webgl.c:479` | `jd_status jgl_install(js_context *ctx, jgl_exec_fn exec, void *user)` |
| `jgl_state` | struct | `src/js_webgl.c:18` | `` |
| `jgl_stream` | struct | `src/js_webgl.c:16` | `` |
| `n_create` | function | `src/js_webgl.c:44` | `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_op` | function | `src/js_webgl.c:88` | `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_size` | function | `src/js_webgl.c:130` | `static JSValue n_size(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `st_of` | function | `src/js_webgl.c:35` | `static jgl_state *st_of(JSValueConst v)` |
| `stream_of` | function | `src/js_webgl.c:37` | `static jgl_stream *stream_of(JSContext *ctx, jgl_state *st, JSValueConst id)` |
| `FREEDOM_JS_WEBGL_CONSTS_H` | macro | `src/js_webgl_consts.h:3` | `#define FREEDOM_JS_WEBGL_CONSTS_H` |
| `append_seg` | function | `src/link_nav.c:86` | `static int append_seg(char *body, size_t bodysz, size_t *blen,                       const char *...` |
| `ci_prefix` | function | `src/link_nav.c:38` | `static int ci_prefix(const char *s, const char *prefix)` |
| `classify_block` | function | `src/link_nav.c:62` | `static ln_block_reason classify_block(const char *ref)` |
| `clean_href` | function | `src/link_nav.c:19` | `static int clean_href(const char *href, char *out, size_t outsz)` |
| `file_dir_len` | function | `src/link_nav.c:69` | `static size_t file_dir_len(const char *base)` |
| `last_seg_is_dotdot` | function | `src/link_nav.c:79` | `static int last_seg_is_dotdot(const char *body, size_t blen)` |
| `ln_block_reason_text` | function | `src/link_nav.c:241` | `const char *ln_block_reason_text(ln_block_reason reason)` |
| `ln_resolve` | function | `src/link_nav.c:172` | `ln_status ln_resolve(const char *base, const char *href, ln_result *out)` |
| `pop_seg` | function | `src/link_nav.c:98` | `static void pop_seg(char *body, size_t *blen)` |
| `resolve_file` | function | `src/link_nav.c:149` | `static int resolve_file(const char *base, const char *ref, char *out, size_t outsz)` |
| `fit` | function | `src/link_preview.c:64` | `static void fit(const char *s, size_t n, size_t hoff, size_t hlen, lp_preview *out)` |
| `frag_free_len` | function | `src/link_preview.c:100` | `static size_t frag_free_len(const char *base)` |
| `host_span` | function | `src/link_preview.c:37` | `static void host_span(const char *s, size_t n, size_t *off, size_t *len)` |
| `lp_describe` | function | `src/link_preview.c:105` | `lp_status lp_describe(const char *base, const char *href, lp_preview *out)` |
| `lp_sink` | struct | `src/link_preview.c:12` | `` |
| `put_escaped` | function | `src/link_preview.c:22` | `static void put_escaped(lp_sink *s, const char *src, size_t n)` |
| `put_raw` | function | `src/link_preview.c:17` | `static void put_raw(lp_sink *s, const char *src, size_t n)` |
| `LS_ARGON2_M_KIB` | macro | `src/local_store.c:54` | `#define LS_ARGON2_M_KIB` |
| `LS_ARGON2_P` | macro | `src/local_store.c:55` | `#define LS_ARGON2_P` |
| `LS_ARGON2_T` | macro | `src/local_store.c:53` | `#define LS_ARGON2_T` |
| `LS_KDF_ARGON2ID` | macro | `src/local_store.c:50` | `#define LS_KDF_ARGON2ID` |
| `LS_KDF_NONE` | macro | `src/local_store.c:49` | `#define LS_KDF_NONE` |
| `LS_VERSION` | macro | `src/local_store.c:48` | `#define LS_VERSION` |
| `OFF_AEAD` | macro | `src/local_store.c:60` | `#define OFF_AEAD` |
| `OFF_KDF` | macro | `src/local_store.c:61` | `#define OFF_KDF` |
| `OFF_MAGIC` | macro | `src/local_store.c:58` | `#define OFF_MAGIC` |
| `OFF_NONCE` | macro | `src/local_store.c:63` | `#define OFF_NONCE` |
| `OFF_SALT` | macro | `src/local_store.c:62` | `#define OFF_SALT` |
| `OFF_VERSION` | macro | `src/local_store.c:59` | `#define OFF_VERSION` |
| `OSSL_KDF_PARAM_ARGON2_LANES` | macro | `src/local_store.c:25` | `#define OSSL_KDF_PARAM_ARGON2_LANES` |
| `OSSL_KDF_PARAM_ARGON2_LANES` | macro | `src/local_store.c:39` | `#define OSSL_KDF_PARAM_ARGON2_LANES` |
| `OSSL_KDF_PARAM_ARGON2_MEMCOST` | macro | `src/local_store.c:28` | `#define OSSL_KDF_PARAM_ARGON2_MEMCOST` |
| `OSSL_KDF_PARAM_ARGON2_MEMCOST` | macro | `src/local_store.c:42` | `#define OSSL_KDF_PARAM_ARGON2_MEMCOST` |
| `OSSL_KDF_PARAM_THREADS` | macro | `src/local_store.c:31` | `#define OSSL_KDF_PARAM_THREADS` |
| `OSSL_KDF_PARAM_THREADS` | macro | `src/local_store.c:45` | `#define OSSL_KDF_PARAM_THREADS` |
| `_GNU_SOURCE` | macro | `src/local_store.c:13` | `#define _GNU_SOURCE` |
| `aead_decrypt` | function | `src/local_store.c:143` | `static ls_status aead_decrypt(const EVP_CIPHER *cipher, const uint8_t *key,                      ...` |
| `aead_encrypt` | function | `src/local_store.c:117` | `static ls_status aead_encrypt(const EVP_CIPHER *cipher, const uint8_t *key,                      ...` |
| `argon2id_derive` | function | `src/local_store.c:79` | `static ls_status argon2id_derive(const uint8_t *pass, size_t pass_len,                           ...` |
| `cipher_for` | function | `src/local_store.c:69` | `static const EVP_CIPHER *cipher_for(ls_aead aead)` |
| `decrypt_blob` | function | `src/local_store.c:208` | `static ls_status decrypt_blob(const uint8_t *key, const uint8_t *blob, size_t blob_len,          ...` |
| `ls_derive_key` | function | `src/local_store.c:108` | `ls_status ls_derive_key(const uint8_t *passphrase, size_t pass_len,                         const...` |
| `ls_free` | function | `src/local_store.c:304` | `void ls_free(uint8_t *buf, size_t len)` |
| `ls_open` | function | `src/local_store.c:252` | `ls_status ls_open(const uint8_t key[LS_KEY_LEN],                   const uint8_t *blob, size_t bl...` |
| `ls_open_passphrase` | function | `src/local_store.c:284` | `ls_status ls_open_passphrase(const uint8_t *passphrase, size_t pass_len,                         ...` |
| `ls_seal` | function | `src/local_store.c:239` | `ls_status ls_seal(const uint8_t key[LS_KEY_LEN], ls_aead aead,                   const uint8_t *p...` |
| `ls_seal_passphrase` | function | `src/local_store.c:263` | `ls_status ls_seal_passphrase(const uint8_t *passphrase, size_t pass_len, ls_aead aead,           ...` |
| `seal_core` | function | `src/local_store.c:171` | `static ls_status seal_core(const uint8_t *key, ls_aead aead, uint8_t kdf_id,                     ...` |
| `drop` | function | `src/mask_cache.c:28` | `static void drop(mkc_cache *c, mkc_entry *e)` |
| `find` | function | `src/mask_cache.c:36` | `static mkc_entry *find(mkc_cache *c, const mkc_key *k)` |
| `key` | type_alias | `src/mask_cache.c:7` | `typedef struct mkc_entry { mkc_key key;` |
| `key_eq` | function | `src/mask_cache.c:22` | `static int key_eq(const mkc_key *a, const mkc_key *b)` |
| `mkc_bytes` | function | `src/mask_cache.c:111` | `size_t mkc_bytes(const mkc_cache *c)` |
| `mkc_cache` | struct | `src/mask_cache.c:15` | `` |
| `mkc_clear` | function | `src/mask_cache.c:60` | `void mkc_clear(mkc_cache *c)` |
| `mkc_count` | function | `src/mask_cache.c:113` | `size_t mkc_count(const mkc_cache *c)` |
| `mkc_entry` | struct | `src/mask_cache.c:7` | `` |
| `mkc_free` | function | `src/mask_cache.c:65` | `void mkc_free(mkc_cache *c)` |
| `mkc_get` | function | `src/mask_cache.c:72` | `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride)` |
| `mkc_new` | function | `src/mask_cache.c:49` | `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries)` |
| `mkc_put` | function | `src/mask_cache.c:81` | `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride)` |
| `oldest` | function | `src/mask_cache.c:42` | `static mkc_entry *oldest(mkc_cache *c)` |
| `MCV_ALIGN` | macro | `src/media_convert.c:11` | `#define MCV_ALIGN` |
| `MCV_BGRA_BYTES` | macro | `src/media_convert.c:12` | `#define MCV_BGRA_BYTES` |
| `MCV_S16_MAX` | macro | `src/media_convert.c:13` | `#define MCV_S16_MAX` |
| `dim_ok` | function | `src/media_convert.c:15` | `static int dim_ok(int v)` |
| `mcv_audio` | function | `src/media_convert.c:55` | `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels)` |
| `mcv_pcm_bytes` | function | `src/media_convert.c:43` | `size_t mcv_pcm_bytes(int samples, int channels)` |
| `mcv_video` | function | `src/media_convert.c:26` | `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h)` |
| `mcv_video_bytes` | function | `src/media_convert.c:21` | `size_t mcv_video_bytes(int w, int h)` |
| `row_stride` | function | `src/media_convert.c:17` | `static size_t row_stride(int w)` |
| `to_s16` | function | `src/media_convert.c:48` | `static int16_t to_s16(float v)` |
| `_POSIX_C_SOURCE` | macro | `src/media_decoder.c:23` | `#define _POSIX_C_SOURCE` |
| `av_rescale_q` | function | `src/media_decoder.c:247` | `return av_rescale_q(f->pts, tb, (AVRational)` |
| `decode_segment` | function | `src/media_decoder.c:291` | `static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len)` |
| `decoder_close` | function | `src/media_decoder.c:148` | `static void decoder_close(decoder_ctx *dc)` |
| `decoder_confine` | function | `src/media_decoder.c:387` | `static int decoder_confine(void)` |
| `decoder_ctx` | struct | `src/media_decoder.c:124` | `` |
| `decoder_init` | function | `src/media_decoder.c:166` | `static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len)` |
| `dropped` | function | `src/media_decoder.c:370` | `* the codec in permanent EOF state: every segment after the first decoded * one was silently dropped ("plays a...` |
| `fd` | function | `src/media_decoder.c:490` | `* prevent the Wayland display fd (inherited from the parent) from * surviving the exec. An inherited Wayland fd...` |
| `frame_pts_us` | function | `src/media_decoder.c:245` | `static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback)` |
| `media_decoder_run` | function | `src/media_decoder.c:399` | `void media_decoder_run(int out_fd, int cmd_fd)` |
| `media_decoder_spawn` | function | `src/media_decoder.c:470` | `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd)` |
| `mem_close` | function | `src/media_decoder.c:89` | `static void mem_close(AVFormatContext **f)` |
| `mem_open` | function | `src/media_decoder.c:97` | `static AVFormatContext *mem_open(const uint8_t *data, size_t len)` |
| `mem_pb_free` | function | `src/media_decoder.c:81` | `static void mem_pb_free(AVIOContext *pb)` |
| `mem_read` | function | `src/media_decoder.c:58` | `static int mem_read(void *o, uint8_t *buf, int n)` |
| `mem_seek` | function | `src/media_decoder.c:68` | `static int64_t mem_seek(void *o, int64_t off, int whence)` |
| `mem_src` | struct | `src/media_decoder.c:56` | `` |
| `out_fd` | type_alias | `src/media_decoder.c:123` | `typedef struct decoder_ctx { int out_fd;` |
| `send_audio_frame` | function | `src/media_decoder.c:269` | `static void send_audio_frame(decoder_ctx *dc, int64_t pts_us)` |
| `send_error` | function | `src/media_decoder.c:46` | `static void send_error(int fd, const char *msg)` |
| `send_video_frame` | function | `src/media_decoder.c:252` | `static void send_video_frame(decoder_ctx *dc, int64_t pts_us)` |
| `frame_bytes` | function | `src/media_frames.c:20` | `static size_t frame_bytes(uint32_t w, uint32_t h)` |
| `mf_admit` | function | `src/media_frames.c:22` | `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h)` |
| `mf_at` | function | `src/media_frames.c:40` | `int mf_at(const mf_set *s, int64_t t_us)` |
| `mf_free` | function | `src/media_frames.c:14` | `void mf_free(mf_set *s)` |
| `mf_init` | function | `src/media_frames.c:10` | `void mf_init(mf_set *s)` |
| `mf_push` | function | `src/media_frames.c:32` | `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb)` |
| `mf_read` | function | `src/media_frames.c:63` | `int mf_read(mf_io_fn rd, void *ctx, mf_set *out)` |
| `mf_write` | function | `src/media_frames.c:48` | `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s)` |
| `_GNU_SOURCE` | macro | `src/media_frames_run.c:6` | `#define _GNU_SOURCE` |
| `collect` | function | `src/media_frames_run.c:60` | `static void collect(int fd, mf_set *out, int64_t deadline)` |
| `mf_decode_media` | function | `src/media_frames_run.c:93` | `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out)` |
| `now_ms` | function | `src/media_frames_run.c:20` | `static int64_t now_ms(void)` |
| `rd_until` | function | `src/media_frames_run.c:27` | `static int rd_until(int fd, void *dst, size_t n, int64_t deadline)` |
| `wr_all` | function | `src/media_frames_run.c:48` | `static int wr_all(int fd, const void *src, size_t n)` |

Next: [SYMBOLS_p14.md](SYMBOLS_p14.md)
