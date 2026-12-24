# Symbols (page 20 of 36)
Previous: [SYMBOLS_p19.md](SYMBOLS_p19.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `n_rsa_from` | function | `src/js_crypto.c:352` | `static JSValue n_rsa_from(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_rsa_gen` | function | `src/js_crypto.c:303` | `static JSValue n_rsa_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_rsa_import` | function | `src/js_crypto.c:320` | `static JSValue n_rsa_import(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_rsa_oaep` | function | `src/js_crypto.c:373` | `static JSValue n_rsa_oaep(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_rsa_parts` | function | `src/js_crypto.c:333` | `static JSValue n_rsa_parts(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_rsa_sign` | function | `src/js_crypto.c:391` | `static JSValue n_rsa_sign(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_rsa_verify` | function | `src/js_crypto.c:406` | `static JSValue n_rsa_verify(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_spki_dec` | function | `src/js_crypto.c:238` | `static JSValue n_spki_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_spki_enc` | function | `src/js_crypto.c:225` | `static JSValue n_spki_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `rsa_free` | function | `src/js_crypto.c:296` | `static void rsa_free(JSContext *ctx, wrs_key *k)` |
| `rsa_key` | function | `src/js_crypto.c:285` | `static wrs_key *rsa_key(JSContext *ctx, JSValueConst v, int priv)` |
| `scratch` | function | `src/js_crypto.c:136` | `static uint8_t *scratch(JSContext *ctx, size_t n, size_t slack)` |
| `to_int` | function | `src/js_crypto.c:32` | `static int to_int(JSContext *ctx, JSValueConst v, int lo, int hi, int *out)` |
| `JCS_COMPUTED` | macro | `src/js_css_props.inc:2` | `#define JCS_COMPUTED` |
| `JCS_NPROTO` | macro | `src/js_css_props.inc:1540` | `#define JCS_NPROTO` |
| `JCS_PROTO` | macro | `src/js_css_props.inc:387` | `#define JCS_PROTO` |
| `JCS_PROTO_NAMES` | macro | `src/js_css_props.inc:1541` | `#define JCS_PROTO_NAMES` |
| `jcso_accessors` | function | `src/js_cssom.c:261` | `static int jcso_accessors(JSContext *ctx, JSValueConst sp, JSValueConst pget, JSValueConst pset)` |
| `jcso_install` | function | `src/js_cssom.c:285` | `int jcso_install(js_context *jc)` |
| `jcso_prop` | function | `src/js_cssom.c:252` | `static JSValue jcso_prop(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv, int mag...` |
| `jcso_ua_display` | function | `src/js_cssom.c:243` | `static JSValue jcso_ua_display(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `out` | function | `src/js_cssom.c:126` | `* was taken out (gone);` |
| `jcu_install` | function | `src/js_cssrule.c:157` | `int jcu_install(js_context *jc)` |
| `jdce_install` | function | `src/js_custom_elements.c:236` | `int jdce_install(JSContext *ctx)` |
| `FREEDOM_JS_CUSTOM_ELEMENTS_H` | macro | `src/js_custom_elements.h:2` | `#define FREEDOM_JS_CUSTOM_ELEMENTS_H` |
| `jdce_install` | function | `src/js_custom_elements.h:9` | `int jdce_install(JSContext *ctx);` |
| `jda_flag` | function | `src/js_doc_all.c:47` | `static JSValue jda_flag(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `jda_install` | function | `src/js_doc_all.c:53` | `int jda_install(js_context *jc)` |
| `jdw_install` | function | `src/js_doc_write.c:71` | `int jdw_install(js_context *jc)` |
| `JD_COMPUTED_VALUE_MAX` | macro | `src/js_dom.c:488` | `#define JD_COMPUTED_VALUE_MAX` |
| `JD_POINT_MAX` | macro | `src/js_dom.c:513` | `#define JD_POINT_MAX` |
| `JD_QSA_INLINE` | macro | `src/js_dom.c:646` | `#define JD_QSA_INLINE` |
| `_GNU_SOURCE` | macro | `src/js_dom.c:10` | `#define _GNU_SOURCE` |
| `attrNames` | function | `src/js_dom.c:942` | `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so      * a missing '...` |
| `cancels` | function | `src/js_dom.c:1711` | `* cancels (HTML 4.10.5.4 legacy pre-activation);` |
| `context` | function | `src/js_dom.c:1184` | `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...` |
| `empty` | function | `src/js_dom.c:1731` | `* inert: DOM interface constructors are empty (instanceof yields false, harmless);` |
| `enough` | function | `src/js_dom.c:1320` | `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...` |
| `geometry` | function | `src/js_dom.c:1733` | `* constant geometry (zero real leak);` |
| `jd_flush_custom_elements` | function | `src/js_dom.c:2248` | `void jd_flush_custom_elements(js_context *ctx)` |
| `jd_freeze_mutators` | function | `src/js_dom.c:808` | `static int jd_freeze_mutators(JSContext *jsctx)` |
| `jd_handle` | function | `src/js_dom.c:43` | `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)` |
| `jd_handle_or_null` | function | `src/js_dom.c:50` | `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)` |
| `jd_idx` | function | `src/js_dom.c:34` | `dom_index *jd_idx(JSContext *ctx)` |
| `jd_install` | function | `src/js_dom.c:2147` | `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)` |
| `jd_install_console` | function | `src/js_dom.c:2266` | `jd_status jd_install_console(js_context *ctx, fb_buffer *log)` |
| `jd_is_mutator` | function | `src/js_dom.c:802` | `static int jd_is_mutator(const char *name)` |
| `jd_method` | struct | `src/js_dom.c:613` | `` |
| `jd_opaque_get` | function | `src/js_dom.c:30` | `jd_opaque *jd_opaque_get(JSContext *ctx)` |
| `jd_query_list` | function | `src/js_dom.c:73` | `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)` |
| `jd_rebind` | function | `src/js_dom.c:2238` | `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)` |
| `jd_set_computed` | function | `src/js_dom.c:2275` | `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)` |
| `jd_set_geometry` | function | `src/js_dom.c:2316` | `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)` |
| `jd_set_link_sheet` | function | `src/js_dom.c:2296` | `jd_status jd_set_link_sheet(js_context *ctx, jd_link_sheet_fn fn, void *fn_ctx)` |
| `jd_set_point` | function | `src/js_dom.c:2306` | `jd_status jd_set_point(js_context *ctx, jd_point_fn fn, void *fn_ctx)` |
| `jd_set_rect` | function | `src/js_dom.c:2286` | `jd_status jd_set_rect(js_context *ctx, jd_rect_fn fn, void *fn_ctx)` |
| `js_env` | function | `src/js_dom.c:1739` | `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the  * document shim (uses...` |
| `line` | function | `src/js_dom.c:1220` | `* Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */ " var NLN=new WeakMap(), NC=new...` |
| `m_append_child` | function | `src/js_dom.c:287` | `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_at` | function | `src/js_dom.c:516` | `static JSValue m_at(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_attr_names` | function | `src/js_dom.c:721` | `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_child_count` | function | `src/js_dom.c:179` | `static JSValue m_child_count(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_child_node` | function | `src/js_dom.c:171` | `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_clone_node` | function | `src/js_dom.c:329` | `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_closest` | function | `src/js_dom.c:709` | `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_computed` | function | `src/js_dom.c:494` | `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_char` | function | `src/js_dom.c:194` | `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_element` | function | `src/js_dom.c:272` | `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_first_child` | function | `src/js_dom.c:155` | `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_focused` | function | `src/js_dom.c:558` | `static JSValue m_focused(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_get_attribute` | function | `src/js_dom.c:134` | `static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_get_by_class` | function | `src/js_dom.c:111` | `static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_get_by_tag` | function | `src/js_dom.c:105` | `static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_get_element_by_id` | function | `src/js_dom.c:62` | `static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,                        ...` |
| `m_get_inner_html` | function | `src/js_dom.c:404` | `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_get_title` | function | `src/js_dom.c:251` | `static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,                            int ...` |
| `m_insert_before` | function | `src/js_dom.c:339` | `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_link_sheet` | function | `src/js_dom.c:541` | `static JSValue m_link_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_matches` | function | `src/js_dom.c:697` | `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_move_children` | function | `src/js_dom.c:298` | `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_mutations` | function | `src/js_dom.c:576` | `static JSValue m_mutations(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_next_sibling` | function | `src/js_dom.c:208` | `static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_node_count` | function | `src/js_dom.c:56` | `static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_node_kind` | function | `src/js_dom.c:164` | `static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_ns_of` | function | `src/js_dom.c:127` | `static JSValue m_ns_of(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_parent` | function | `src/js_dom.c:147` | `static JSValue m_parent(JSContext *ctx, JSValueConst this_val,                         int argc, ...` |
| `m_precedes` | function | `src/js_dom.c:216` | `static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_query_all_deep` | function | `src/js_dom.c:691` | `static JSValue m_query_all_deep(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_query_selector` | function | `src/js_dom.c:622` | `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_query_selector_all` | function | `src/js_dom.c:685` | `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,                       ...` |
| `m_quirks` | function | `src/js_dom.c:455` | `static JSValue m_quirks(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_rect` | function | `src/js_dom.c:461` | `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_remove_attribute` | function | `src/js_dom.c:376` | `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,                         ...` |
| `m_remove_child` | function | `src/js_dom.c:351` | `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_scrollers` | function | `src/js_dom.c:597` | `static JSValue m_scrollers(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_sel_ok` | function | `src/js_dom.c:636` | `static JSValue m_sel_ok(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_set_attribute` | function | `src/js_dom.c:360` | `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_set_defined` | function | `src/js_dom.c:321` | `static JSValue m_set_defined(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_set_inner_html` | function | `src/js_dom.c:388` | `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_set_text` | function | `src/js_dom.c:237` | `static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_set_title` | function | `src/js_dom.c:259` | `static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,                            int ...` |
| `m_sheet_off` | function | `src/js_dom.c:531` | `static JSValue m_sheet_off(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_sibling_node` | function | `src/js_dom.c:186` | `static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_tag_name` | function | `src/js_dom.c:117` | `static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_take_template` | function | `src/js_dom.c:312` | `static JSValue m_take_template(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_text_content` | function | `src/js_dom.c:227` | `static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,                             ...` |
| `ms` | function | `src/js_dom.c:1481` | `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);` |
| `query_all` | function | `src/js_dom.c:651` | `static JSValue query_all(JSContext *ctx, JSValueConst *argv, int deep)` |
| `scripts` | function | `src/js_dom.c:1154` | `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...` |
| `size` | function | `src/js_dom.c:1736` | `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);` |
| `table` | function | `src/js_dom.c:847` | `* a table (__dom.viewport() non-null);` |
| `cancels` | function | `src/js_dom_ext.c:1147` | `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);` |
| `focus` | function | `src/js_dom_ext.c:1513` | `* focus() did nothing and activeElement was always <body>. */ static const char JDX_FOCUS_SHIM[] ...` |
| `id` | function | `src/js_dom_ext.c:299` | `* reddit and left hosts on a stale scope id (spec/js_dom.md 7k.1). */     "  g.__shRoots=function()` |
| `identity` | function | `src/js_dom_ext.c:112` | `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...` |
| `jd_install_geolocation` | function | `src/js_dom_ext.c:1664` | `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)` |
| `jd_install_indexeddb` | function | `src/js_dom_ext.c:1681` | `jd_status jd_install_indexeddb(js_context *ctx)` |
| `jd_install_repl_api` | function | `src/js_dom_ext.c:1643` | `jd_status jd_install_repl_api(js_context *ctx)` |
| `jd_set_repl_css` | function | `src/js_dom_ext.c:1651` | `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)` |
| `jdx_install` | function | `src/js_dom_ext.c:1633` | `int jdx_install(JSContext *ctx)` |
| `one` | function | `src/js_dom_ext.c:278` | `* cascade parses one (spec/js_dom.md 7k.1). A root with no <style> yet keeps its own id. */ " var...` |
| `registration` | function | `src/js_dom_ext.c:548` | `* registration (options, attributeFilter, subtree) and delivered in one microtask. An  * observer...` |
| `run` | function | `src/js_dom_ext.c:1501` | `static int run(JSContext *ctx, const char *src, size_t len, const char *name)` |
| `FREEDOM_JS_DOM_EXT_H` | macro | `src/js_dom_ext.h:2` | `#define FREEDOM_JS_DOM_EXT_H` |
| `jdx_install` | function | `src/js_dom_ext.h:10` | `int jdx_install(JSContext *ctx);` |
| `FREEDOM_JS_DOM_INTERNAL_H` | macro | `src/js_dom_internal.h:2` | `#define FREEDOM_JS_DOM_INTERNAL_H` |
| `jd_handle` | function | `src/js_dom_internal.h:14` | `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out);` |
| `jd_idx` | function | `src/js_dom_internal.h:12` | `dom_index *jd_idx(JSContext *ctx);` |
| `jd_opaque_get` | function | `src/js_dom_internal.h:11` | `jd_opaque *jd_opaque_get(JSContext *ctx);` |
| `JDS_MAX_JOBS` | macro | `src/js_dynscript.c:11` | `#define JDS_MAX_JOBS` |
| `__async` | function | `src/js_dynscript.c:73` | `* The written value lives in __async (js_reflect);` |
| `eval_as` | function | `src/js_dynscript.c:96` | `static JSValue eval_as(JSContext *ctx, int argc, JSValueConst *argv, int flags)` |
| `jds_install` | function | `src/js_dynscript.c:156` | `int jds_install(JSContext *ctx)` |
| `m_checkpoint` | function | `src/js_dynscript.c:139` | `static JSValue m_checkpoint(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `m_module` | function | `src/js_dynscript.c:134` | `static JSValue m_module(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `m_run` | function | `src/js_dynscript.c:125` | `static JSValue m_run(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `order` | function | `src/js_dynscript.c:20` | `* run in insertion order (HTML's "list of scripts that will execute in order as soon as  * possib...` |
| `_GNU_SOURCE` | macro | `src/js_embed.c:6` | `#define _GNU_SOURCE` |
| `jd_inject_video_shim` | function | `src/js_embed.c:244` | `jd_status jd_inject_video_shim(js_context *ctx)` |
| `jd_process_iframes` | function | `src/js_embed.c:255` | `void jd_process_iframes(js_context *ctx, dom_index *idx,                         jd_fetch_fn fn, ...` |
| `jd_video_from_scripts` | function | `src/js_embed.c:205` | `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts,                    ...` |
| `try_create_iframe_from_script` | function | `src/js_embed.c:88` | `static int try_create_iframe_from_script(dom_index *idx,                                         ...` |
| `PERF_ORIGIN_EPOCH` | macro | `src/js_env.c:452` | `#define PERF_ORIGIN_EPOCH` |
| `_POSIX_C_SOURCE` | macro | `src/js_env.c:17` | `#define _POSIX_C_SOURCE` |
| `build_crypto` | function | `src/js_env.c:454` | `static int build_crypto(JSContext *ctx, JSValueConst global)` |
| `build_languages` | function | `src/js_env.c:249` | `static JSValue build_languages(JSContext *ctx, const char *langs)` |
| `build_navigator` | function | `src/js_env.c:317` | `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,         ...` |
| `build_perf_navigation` | function | `src/js_env.c:482` | `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)` |
| `build_perf_timing` | function | `src/js_env.c:468` | `static int build_perf_timing(JSContext *ctx, JSValueConst perf)` |
| `build_performance` | function | `src/js_env.c:494` | `static int build_performance(JSContext *ctx, JSValueConst global, int exact)` |
| `build_readback_obj` | function | `src/js_env.c:570` | `static int build_readback_obj(JSContext *ctx, JSValueConst global,                               ...` |
| `build_screen` | function | `src/js_env.c:410` | `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)` |
| `def_fn` | function | `src/js_env.c:242` | `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,                   JSCFuncti...` |
| `def_int` | function | `src/js_env.c:238` | `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)` |
| `def_str` | function | `src/js_env.c:234` | `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)` |
| `def_val` | function | `src/js_env.c:228` | `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)` |
| `je_install` | function | `src/js_env.c:583` | `je_status je_install(js_context *ctx, int screen_w, int screen_h)` |
| `je_install_canvas` | function | `src/js_env.c:613` | `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)` |
| `je_install_identity` | function | `src/js_env.c:587` | `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,                       ...` |
| `je_install_identity_trusted` | function | `src/js_env.c:592` | `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,               ...` |
| `m_captured` | function | `src/js_env.c:284` | `static JSValue m_captured(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,   ...` |
| `m_date_now` | function | `src/js_env.c:52` | `static JSValue m_date_now(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_date_now_exact` | function | `src/js_env.c:74` | `static JSValue m_date_now_exact(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_get_random_values` | function | `src/js_env.c:109` | `static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,                        ...` |
| `m_noop` | function | `src/js_env.c:91` | `static JSValue m_noop(JSContext *ctx, JSValueConst this_val,                       int argc, JSVa...` |
| `m_perf_now` | function | `src/js_env.c:60` | `static JSValue m_perf_now(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_perf_now_exact` | function | `src/js_env.c:80` | `static JSValue m_perf_now_exact(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_random_uuid` | function | `src/js_env.c:139` | `static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_subtle_digest` | function | `src/js_env.c:175` | `static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,                            ...` |
| `make_readback` | function | `src/js_env.c:562` | `static JSValue make_readback(JSContext *ctx, uint64_t key)` |
| `monotonic_ms` | function | `src/js_env.c:44` | `static double monotonic_ms(void)` |
| `override_date_now` | function | `src/js_env.c:518` | `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)` |
| `primitives` | function | `src/js_env.c:6` | `* the pure anti_fp primitives (one audited source of normalized constants);` |
| `promote_to_getters` | function | `src/js_env.c:292` | `static int promote_to_getters(JSContext *ctx, JSValueConst vals, JSValueConst proto)` |
| `reject_named` | function | `src/js_env.c:158` | `static JSValue reject_named(JSContext *ctx, const char *name, const char *msg)` |
| `wall_clock_ms` | function | `src/js_env.c:38` | `static uint64_t wall_clock_ms(void)` |
| `jev_install` | function | `src/js_event_model.c:160` | `int jev_install(js_context *jc)` |
| `AbortController` | class | `src/js_event_target.c:55` | `` |
| `EventTarget` | class | `src/js_event_target.c:39` | `` |
| `jet_install` | function | `src/js_event_target.c:63` | `int jet_install(js_context *jc)` |
| `_GNU_SOURCE` | macro | `src/js_events.c:6` | `#define _GNU_SOURCE` |
| `jd_call_host` | function | `src/js_events.c:115` | `static int32_t jd_call_host(JSContext *jsctx, const char *name, int argc, JSValue *argv, int32_t ...` |
| `jd_click_state` | struct | `src/js_events.c:26` | `` |
| `jd_click_state_free` | function | `src/js_events.c:35` | `void jd_click_state_free(jd_click_state *s)` |
| `jd_click_state_new` | function | `src/js_events.c:30` | `jd_click_state *jd_click_state_new(void)` |
| `jd_eval_default_action` | function | `src/js_events.c:53` | `static int jd_eval_default_action(JSContext *jsctx, const char *src, size_t n,                   ...` |
| `jd_fire_click` | function | `src/js_events.c:67` | `int jd_fire_click(js_context *ctx, dom_node_id node_id)` |
| `jd_fire_click_at` | function | `src/js_events.c:71` | `int jd_fire_click_at(js_context *ctx, dom_node_id node_id, int client_x, int client_y)` |
| `jd_fire_event` | function | `src/js_events.c:168` | `int jd_fire_event(js_context *ctx, dom_node_id node_id,                   const char *event_type,...` |
| `jd_fire_host_key` | function | `src/js_events.c:156` | `static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key...` |
| `jd_fire_motion` | function | `src/js_events.c:132` | `void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what...` |
| `jd_fire_mouse_event` | function | `src/js_events.c:217` | `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,                         const char ...` |
| `jd_fire_submit` | function | `src/js_events.c:97` | `int jd_fire_submit(js_context *ctx, dom_node_id form_node_id)` |
| `jd_fire_submit_from` | function | `src/js_events.c:85` | `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from)` |
| `jd_focus_node` | function | `src/js_events.c:205` | `dom_node_id jd_focus_node(js_context *ctx)` |
| `jd_install_events` | function | `src/js_events.c:39` | `jd_status jd_install_events(js_context *ctx, jd_click_state *state)` |
| `jd_wants_motion` | function | `src/js_events.c:140` | `int jd_wants_motion(js_context *ctx)` |
| `_GNU_SOURCE` | macro | `src/js_ext.c:4` | `#define _GNU_SOURCE` |
| `arr_len` | function | `src/js_ext.c:61` | `static uint32_t arr_len(JSContext *js, JSValueConst a)` |
| `jx_channel` | function | `src/js_ext.c:70` | `static JSValue jx_channel(JSContext *js, JSValueConst this_val, int argc, JSValueConst *argv,    ...` |
| `jx_msgs_free` | function | `src/js_ext.c:199` | `void jx_msgs_free(jx_msg *m, size_t n)` |
| `jx_port` | struct | `src/js_ext.c:14` | `` |
| `jx_port_deliver` | function | `src/js_ext.c:204` | `int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len)` |
| `jx_port_free` | function | `src/js_ext.c:40` | `void jx_port_free(jx_port *p)` |
| `jx_port_new` | function | `src/js_ext.c:22` | `jx_port *jx_port_new(js_context *ctx)` |
| `jx_port_offer` | function | `src/js_ext.c:108` | `int jx_port_offer(jx_port *p, uint16_t ext, char *name)` |
| `jx_port_push` | function | `src/js_ext.c:143` | `int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len)` |
| `jx_port_seq` | function | `src/js_ext.c:48` | `int32_t jx_port_seq(const jx_port *p)` |
| `jx_port_set_seq` | function | `src/js_ext.c:57` | `void jx_port_set_seq(jx_port *p, int32_t seq)` |
| `jx_port_take` | function | `src/js_ext.c:156` | `size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap)` |
| `queued_bytes` | function | `src/js_ext.c:135` | `static size_t queued_bytes(jx_port *p)` |
| `_GNU_SOURCE` | macro | `src/js_fetch.c:6` | `#define _GNU_SOURCE` |
| `jd_body_arg` | function | `src/js_fetch.c:71` | `static const char *jd_body_arg(JSContext *ctx, JSValueConst v, size_t *len, const char **owned)` |
| `jd_install_xhr` | function | `src/js_fetch.c:408` | `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)` |
| `jd_install_xhr_ex` | function | `src/js_fetch.c:435` | `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,                    ...` |
| `jd_net_deliver` | function | `src/js_fetch.c:412` | `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...` |
| `jd_pack_ptr` | function | `src/js_fetch.c:29` | `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)` |
| `jd_reply_object` | function | `src/js_fetch.c:44` | `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,            ...` |
| `jd_unpack_ptr` | function | `src/js_fetch.c:34` | `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)` |
| `m_host_fetch` | function | `src/js_fetch.c:83` | `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_host_fetch_async` | function | `src/js_fetch.c:114` | `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,                         ...` |
| `send` | function | `src/js_fetch.c:137` | `* callbacks fire right after send();` |
| `task` | function | `src/js_fetch.c:384` | `* current task (the page never waits on it);` |
| `JG_EMPTY` | macro | `src/js_geom.c:45` | `#define JG_EMPTY` |
| `JG_INDEX_SLOTS` | macro | `src/js_geom.c:14` | `#define JG_INDEX_SLOTS` |
| `JG_SLOT_EMPTY` | macro | `src/js_geom.c:15` | `#define JG_SLOT_EMPTY` |
| `add` | function | `src/js_geom.c:54` | `static int add(jg_table *t, dom_node_id node, double x, double y, double w, double h, int32_t flags)` |
| `clamp_coord` | function | `src/js_geom.c:27` | `static int32_t clamp_coord(double v, double lo)` |
| `cmp_node` | function | `src/js_geom.c:127` | `static int cmp_node(const void *pa, const void *pb)` |
| `fnv` | function | `src/js_geom.c:286` | `static uint64_t fnv(uint64_t h, int32_t v)` |
| `grow` | function | `src/js_geom.c:33` | `static int grow(jg_table *t)` |
| `hold_extent` | function | `src/js_geom.c:174` | `static void hold_extent(jg_rect *r)` |
| `in_range` | function | `src/js_geom.c:249` | `static int in_range(int32_t v, int32_t lo)` |
| `index_of` | function | `src/js_geom.c:158` | `static size_t index_of(jg_table *t, uint32_t *slots, dom_node_id node, const jg_rect *seed,      ...` |
| `jg_add` | function | `src/js_geom.c:63` | `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h)` |
| `jg_add_box` | function | `src/js_geom.c:67` | `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof)` |
| `jg_aggregate` | function | `src/js_geom.c:179` | `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)` |
| `jg_decode` | function | `src/js_geom.c:253` | `int jg_decode(const int32_t *in, size_t n, jg_table *out)` |
| `jg_encode` | function | `src/js_geom.c:231` | `int jg_encode(const jg_table *t, int32_t *out, size_t cap)` |
| `jg_find` | function | `src/js_geom.c:145` | `const jg_rect *jg_find(const jg_table *t, dom_node_id node)` |
| `jg_finish` | function | `src/js_geom.c:132` | `int jg_finish(jg_table *t)` |
| `jg_free` | function | `src/js_geom.c:21` | `void jg_free(jg_table *t)` |
| `jg_hash` | function | `src/js_geom.c:295` | `uint64_t jg_hash(const jg_table *t)` |
| `jg_init` | function | `src/js_geom.c:17` | `void jg_init(jg_table *t)` |
| `jg_scroller` | function | `src/js_geom.c:71` | `void jg_scroller(jg_table *t, size_t i, double top, double max)` |
| `jg_wire_len` | function | `src/js_geom.c:227` | `size_t jg_wire_len(const jg_table *t)` |
| `merge_same_node` | function | `src/js_geom.c:113` | `static void merge_same_node(jg_rect *a, const jg_rect *b)` |
| `push` | function | `src/js_geom.c:47` | `static int push(jg_table *t, dom_node_id node, int32_t x, int32_t y, int32_t w, int32_t h,       ...` |
| `slot_of` | function | `src/js_geom.c:151` | `static uint32_t slot_of(dom_node_id n)` |
| `unite` | function | `src/js_geom.c:81` | `static int unite(int32_t *x, int32_t *y, int32_t *w, int32_t *h,                  int32_t bx, int...` |
| `unite_extent` | function | `src/js_geom.c:95` | `static int unite_extent(jg_rect *a, const jg_rect *b)` |
| `unite_own` | function | `src/js_geom.c:100` | `static int unite_own(jg_rect *a, const jg_rect *b)` |
| `jid_finish` | function | `src/js_idl.c:195` | `int jid_finish(js_context *jc)` |
| `jid_install` | function | `src/js_idl.c:185` | `int jid_install(js_context *jc)` |
| `jit_install` | function | `src/js_inner_text.c:69` | `int jit_install(js_context *jc)` |
| `ji_install` | function | `src/js_intl.c:423` | `int ji_install(js_context *ctx)` |
| `JL_SLOT` | macro | `src/js_link.c:48` | `#define JL_SLOT` |
| `call_host` | function | `src/js_link.c:69` | `static int call_host(JSContext *c, uint32_t which, int argc, JSValue *argv)` |
| `fn` | type_alias | `src/js_link.c:13` | `typedef struct jl_hook { jl_reply_fn fn;` |
| `jl_fire` | function | `src/js_link.c:94` | `int jl_fire(js_context *ctx, dom_node_id h, int ok)` |
| `jl_hook` | struct | `src/js_link.c:13` | `` |
| `jl_install` | function | `src/js_link.c:50` | `jd_status jl_install(js_context *ctx, jl_reply_fn fn, void *fn_ctx)` |
| `jl_start` | function | `src/js_link.c:87` | `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest)` |
| `n_reply` | function | `src/js_link.c:16` | `static JSValue n_reply(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,      ...` |
| `jd_frag_push` | function | `src/js_location.c:335` | `int jd_frag_push(js_context *ctx, const char *url, int replace)` |
| `jd_lp_set` | function | `src/js_location.c:27` | `static void jd_lp_set(JSContext *ctx, JSValue obj, const char *name,                       const ...` |
| `jd_pop_state` | function | `src/js_location.c:359` | `int jd_pop_state(js_context *ctx, int index)` |
| `jd_set_location` | function | `src/js_location.c:167` | `jd_status jd_set_location(js_context *ctx, const char *href, const url_parts *parts)` |
| `jd_take_history` | function | `src/js_location.c:304` | `char *jd_take_history(js_context *ctx, int *go)` |
| `jd_take_inner_scroll` | function | `src/js_location.c:273` | `size_t jd_take_inner_scroll(js_context *ctx, int32_t *out, size_t cap)` |
| `jd_take_nav_request` | function | `src/js_location.c:201` | `int jd_take_nav_request(js_context *ctx, char *buf, size_t bufsz, int *replace)` |
| `jd_take_scroll` | function | `src/js_location.c:244` | `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])` |
| `jl_m_hist_target` | function | `src/js_location.c:38` | `JSValue jl_m_hist_target(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `numbers` | function | `src/js_location.c:240` | `* numbers (never as source);` |
| `FREEDOM_JS_LOCATION_INTERNAL_H` | macro | `src/js_location_internal.h:2` | `#define FREEDOM_JS_LOCATION_INTERNAL_H` |
| `header` | function | `src/js_location_internal.h:6` | `* stay out of every public header (include/ never sees quickjs.h). */ #include "quickjs.h" JSValue...` |
| `fn` | type_alias | `src/js_media.c:38` | `typedef struct jm_hook { jm_frames_fn fn;` |
| `jm_hook` | struct | `src/js_media.c:38` | `` |
| `jm_install` | function | `src/js_media.c:144` | `jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx)` |
| `n_frames` | function | `src/js_media.c:41` | `static JSValue n_frames(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,     ...` |
| `n_probe` | function | `src/js_media.c:19` | `static JSValue n_probe(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `US` | macro | `src/js_mse.c:15` | `#define US` |
| `def` | function | `src/js_mse.c:326` | `static void def(JSContext *ctx, JSValueConst o, const char *name, JSCFunctionData *fn, int argc, ...` |
| `forward` | function | `src/js_mse.c:115` | `static int forward(jme_state *s, uint32_t pl, uint32_t sb, f4_kind kind, const f4_seg *g,        ...` |
| `grow` | function | `src/js_mse.c:98` | `static int grow(parser *p, const uint8_t *d, size_t n)` |
| `init` | type_alias | `src/js_mse.c:16` | `typedef struct parser { f4_init init;` |
| `jme_install` | function | `src/js_mse.c:330` | `jd_status jme_install(js_context *jc, jme_state *s)` |
| `jme_state` | struct | `src/js_mse.c:25` | `` |
| `jme_state_free` | function | `src/js_mse.c:39` | `void jme_state_free(jme_state *s)` |
| `jme_state_new` | function | `src/js_mse.c:31` | `jme_state *jme_state_new(jme_request_fn fn, void *ctx)` |
| `n_append` | function | `src/js_mse.c:132` | `static JSValue n_append(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,     ...` |
| `n_req` | function | `src/js_mse.c:77` | `static JSValue n_req(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,        ...` |
| `n_reset` | function | `src/js_mse.c:179` | `static JSValue n_reset(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,      ...` |
| `parser` | struct | `src/js_mse.c:17` | `` |
| `parser_reset` | function | `src/js_mse.c:37` | `static void parser_reset(parser *p)` |
| `rep_value` | function | `src/js_mse.c:63` | `static JSValue rep_value(JSContext *ctx, const mw_rep *r)` |
| `state_of` | function | `src/js_mse.c:47` | `static jme_state *state_of(JSContext *ctx, JSValueConst *data)` |
| `to` | type_alias | `src/js_mse.c:111` | `typedef struct window { int64_t offset, from, to;` |
| `to_us` | function | `src/js_mse.c:55` | `static int64_t to_us(JSContext *ctx, JSValueConst v)` |
| `window` | struct | `src/js_mse.c:112` | `` |
| `jnm_install` | function | `src/js_named.c:45` | `int jnm_install(js_context *jc)` |
| `named_own` | function | `src/js_named.c:14` | `static int named_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop)` |
| `IMPL` | function | `src/js_native.c:144` | `* implementations move to IMPL (reached by the receiver's prototype chain), never seen by the page. * A page...` |
| `JN_SUPPORTS_MAX` | macro | `src/js_native.c:14` | `#define JN_SUPPORTS_MAX` |
| `jn_class_id` | function | `src/js_native.c:16` | `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)` |
| `jn_css_ok` | function | `src/js_native.c:36` | `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `jn_host_eval` | function | `src/js_native.c:26` | `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)` |
| `jn_seal` | function | `src/js_native.c:288` | `int jn_seal(js_context *ctx)` |
| `FREEDOM_JS_NATIVE_INTERNAL_H` | macro | `src/js_native_internal.h:6` | `#define FREEDOM_JS_NATIVE_INTERNAL_H` |
| `js_context` | struct | `src/js_native_internal.h:20` | `` |
| `js_host_slot` | function | `src/js_native_internal.h:21` | `JSValue *js_host_slot(struct js_context *ctx);` |
| `eq_ci` | function | `src/js_policy.c:12` | `static int eq_ci(const char *a, const char *b)` |
| `jsp_enabled` | function | `src/js_policy.c:22` | `bool jsp_enabled(jsp_mode mode, int host_allowlisted)` |
| `jsp_mode_from_str` | function | `src/js_policy.c:39` | `jsp_mode jsp_mode_from_str(const char *s)` |
| `jsp_mode_str` | function | `src/js_policy.c:51` | `const char *jsp_mode_str(jsp_mode mode)` |
| `jsp_present_trusted` | function | `src/js_policy.c:35` | `bool jsp_present_trusted(int host_allowlisted)` |
| `jsp_trusted` | function | `src/js_policy.c:31` | `bool jsp_trusted(bool js_enabled, int host_allowlisted)` |
| `jrg_install` | function | `src/js_range.c:169` | `int jrg_install(js_context *jc)` |
| `jrf_install` | function | `src/js_reflect.c:447` | `int jrf_install(js_context *ctx)` |
| `jrf_install_navigator` | function | `src/js_reflect.c:452` | `int jrf_install_navigator(js_context *ctx)` |
| `run` | function | `src/js_reflect.c:437` | `static int run(js_context *jc, const char *src, size_t len, const char *name)` |
| `JS_MODULE_URL_MAX` | macro | `src/js_sandbox.c:1036` | `#define JS_MODULE_URL_MAX` |
| `JS_PROFILE_KEY_MAX` | macro | `src/js_sandbox.c:36` | `#define JS_PROFILE_KEY_MAX` |
| `JS_PROFILE_SLOTS` | macro | `src/js_sandbox.c:35` | `#define JS_PROFILE_SLOTS` |
| `_POSIX_C_SOURCE` | macro | `src/js_sandbox.c:12` | `#define _POSIX_C_SOURCE` |
| `arm_deadline` | function | `src/js_sandbox.c:724` | `static void arm_deadline(js_context *ctx, uint64_t budget_ms)` |
| `blob_source` | function | `src/js_sandbox.c:1073` | `static char *blob_source(js_context *c, const char *url, size_t *len)` |
| `deadline_in` | function | `src/js_sandbox.c:712` | `static struct timespec deadline_in(uint64_t ms)` |
| `disarm_deadline` | function | `src/js_sandbox.c:739` | `static void disarm_deadline(js_context *ctx)` |
| `eval_in` | function | `src/js_sandbox.c:762` | `static js_status eval_in(js_context *ctx, JSContext *jc, const char *src, size_t len,            ...` |
| `host_dup` | function | `src/js_sandbox.c:191` | `static char *host_dup(const char *src, size_t len)` |
| `install_host_hide` | function | `src/js_sandbox.c:630` | `static int install_host_hide(JSContext *c)` |
| `is_ascii_digit` | function | `src/js_sandbox.c:438` | `static int is_ascii_digit(char c)` |
| `jm_calloc` | function | `src/js_sandbox.c:155` | `static void *jm_calloc(void *opaque, size_t count, size_t size)` |
| `jm_free` | function | `src/js_sandbox.c:165` | `static void jm_free(void *opaque, void *ptr)` |
| `jm_malloc` | function | `src/js_sandbox.c:147` | `static void *jm_malloc(void *opaque, size_t size)` |
| `jm_realloc` | function | `src/js_sandbox.c:171` | `static void *jm_realloc(void *opaque, void *ptr, size_t size)` |
| `jm_usable_size` | function | `src/js_sandbox.c:181` | `static size_t jm_usable_size(const void *ptr)` |
| `js_context` | struct | `src/js_sandbox.c:38` | `` |
| `js_context_free` | function | `src/js_sandbox.c:695` | `void js_context_free(js_context *ctx)` |
| `js_context_new` | function | `src/js_sandbox.c:640` | `js_status js_context_new(const js_limits *lim, js_context **out)` |
| `js_context_raw` | function | `src/js_sandbox.c:1031` | `void *js_context_raw(js_context *ctx)` |
| `js_devtools_enable` | function | `src/js_sandbox.c:392` | `void js_devtools_enable(js_context *ctx)` |
| `js_devtools_expose` | function | `src/js_sandbox.c:398` | `js_status js_devtools_expose(js_context *ctx)` |
| `js_eval` | function | `src/js_sandbox.c:753` | `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)` |
| `js_eval_module` | function | `src/js_sandbox.c:1158` | `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,         ...` |
| `js_eval_named` | function | `src/js_sandbox.c:757` | `js_status js_eval_named(js_context *ctx, const char *src, size_t len,                         con...` |
| `js_eval_named_at` | function | `src/js_sandbox.c:846` | `js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,                         ...` |
| `js_eval_once` | function | `src/js_sandbox.c:946` | `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)` |
| `js_host_hide` | function | `src/js_sandbox.c:619` | `static JSValue js_host_hide(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `js_host_slot` | function | `src/js_sandbox.c:83` | `JSValue *js_host_slot(struct js_context *ctx)` |
| `js_install_realms` | function | `src/js_sandbox.c:1346` | `js_status js_install_realms(js_context *ctx)` |
| `js_interrupt_cb` | function | `src/js_sandbox.c:414` | `static int js_interrupt_cb(JSRuntime *rt, void *opaque)` |
| `js_limits_default` | function | `src/js_sandbox.c:588` | `js_limits js_limits_default(void)` |
| `js_loc_from_stack` | function | `src/js_sandbox.c:440` | `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap,                       i...` |
| `js_mem_state` | struct | `src/js_sandbox.c:29` | `` |
| `js_prime_stack_limit` | function | `src/js_sandbox.c:586` | `void js_prime_stack_limit(void)` |
| `js_profile_enable` | function | `src/js_sandbox.c:242` | `void js_profile_enable(js_context *ctx)` |
| `js_profile_report` | function | `src/js_sandbox.c:248` | `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n)` |
| `js_pump_jobs` | function | `src/js_sandbox.c:927` | `int js_pump_jobs(js_context *ctx, int max_jobs)` |
| `js_rejection_cb` | function | `src/js_sandbox.c:98` | `static void js_rejection_cb(JSContext *jc, JSValueConst promise, JSValueConst reason,            ...` |
| `js_result_free` | function | `src/js_sandbox.c:959` | `void js_result_free(js_result *res)` |
| `js_set_current_script` | function | `src/js_sandbox.c:987` | `void js_set_current_script(js_context *ctx, const char *src, const char *type)` |
| `js_set_memory_limit` | function | `src/js_sandbox.c:688` | `js_status js_set_memory_limit(js_context *ctx, size_t bytes)` |
| `js_set_module_host` | function | `src/js_sandbox.c:1128` | `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,                         js...` |
| `js_set_time_budget` | function | `src/js_sandbox.c:748` | `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)` |
| `js_stack_limit_for` | function | `src/js_sandbox.c:565` | `size_t js_stack_limit_for(size_t soft_stack)` |
| `js_task_begin` | function | `src/js_sandbox.c:730` | `void js_task_begin(js_context *ctx)` |
| `js_throws_enable` | function | `src/js_sandbox.c:348` | `void js_throws_enable(js_context *ctx)` |
| `js_throws_report` | function | `src/js_sandbox.c:354` | `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n)` |
| `js_validate_source` | function | `src/js_sandbox.c:606` | `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)` |
| `js_world_eval` | function | `src/js_sandbox.c:920` | `js_status js_world_eval(js_context *ctx, uint32_t key, const char *src, size_t len,              ...` |
| `js_world_open` | function | `src/js_sandbox.c:891` | `int js_world_open(js_context *ctx, uint32_t key)` |
| `js_world_prepare` | function | `src/js_sandbox.c:858` | `int js_world_prepare(js_context *ctx)` |
| `js_world_share` | function | `src/js_sandbox.c:911` | `int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name)` |
| `limit` | type_alias | `src/js_sandbox.c:29` | `typedef struct js_mem_state { size_t limit;` |
| `limits_resolve` | function | `src/js_sandbox.c:597` | `static js_limits limits_resolve(const js_limits *lim)` |
| `m_fb_report` | function | `src/js_sandbox.c:376` | `static JSValue m_fb_report(JSContext *jsctx, JSValueConst this_val, int argc, JSValueConst *argv,...` |
| `m_realm_adopt` | function | `src/js_sandbox.c:1334` | `static JSValue m_realm_adopt(JSContext *ctx, JSValueConst this_val, int argc,                    ...` |
| `m_realm_eval` | function | `src/js_sandbox.c:1264` | `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,                     ...` |
| `m_realm_module` | function | `src/js_sandbox.c:1308` | `static JSValue m_realm_module(JSContext *ctx, JSValueConst this_val, int argc,                   ...` |
| `m_realm_new` | function | `src/js_sandbox.c:1248` | `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,                      ...` |
| `make_named` | function | `src/js_sandbox.c:1238` | `static JSValue make_named(JSContext *ctx, const char *name, const char *msg)` |
| `mod_fail` | function | `src/js_sandbox.c:1143` | `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,       ...` |
| `mod_loader` | function | `src/js_sandbox.c:1089` | `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)` |
| `mod_normalize` | function | `src/js_sandbox.c:1125` | `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);` |
| `mod_set_meta` | function | `src/js_sandbox.c:1064` | `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)` |
| `process_soft_stack` | function | `src/js_sandbox.c:576` | `static size_t process_soft_stack(void)` |
| `profile_sample` | function | `src/js_sandbox.c:210` | `static void profile_sample(js_context *c, unsigned weight_ms)` |
| `realm_of` | function | `src/js_sandbox.c:1225` | `static JSContext *realm_of(js_context *c, JSValueConst g)` |
| `rej_remove` | function | `src/js_sandbox.c:89` | `static void rej_remove(js_context *c, size_t i)` |
| `rej_report` | function | `src/js_sandbox.c:120` | `static void rej_report(js_context *c)` |
| `throw_hook_cb` | function | `src/js_sandbox.c:328` | `static void throw_hook_cb(JSContext *ctx, JSValueConst obj, void *opaque)` |
| `throw_key` | function | `src/js_sandbox.c:271` | `static void throw_key(JSContext *ctx, JSValueConst obj, char *key, size_t cap)` |
| `timespec_diff_ms` | function | `src/js_sandbox.c:205` | `static long timespec_diff_ms(const struct timespec *a, const struct timespec *b)` |
| `timespec_reached` | function | `src/js_sandbox.c:200` | `static int timespec_reached(const struct timespec *now, const struct timespec *deadline)` |
| `undefined` | function | `src/js_sandbox.c:538` | `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...` |
| `world_find` | function | `src/js_sandbox.c:852` | `static JSContext *world_find(const js_context *c, uint32_t key)` |
| `TextDecoder` | class | `src/js_text.c:16` | `` |
| `TextEncoder` | class | `src/js_text.c:27` | `` |
| `jtx_install` | function | `src/js_text.c:137` | `int jtx_install(js_context *jc)` |
| `label_of` | function | `src/js_text.c:38` | `static tcd_encoding label_of(JSContext *ctx, JSValueConst v)` |
| `n_decode` | function | `src/js_text.c:64` | `static JSValue n_decode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `n_encode` | function | `src/js_text.c:97` | `static JSValue n_encode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `n_into` | function | `src/js_text.c:111` | `static JSValue n_into(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `n_label` | function | `src/js_text.c:46` | `static JSValue n_label(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `n_start` | function | `src/js_text.c:52` | `static JSValue n_start(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `JT_IO_MAX_STR` | macro | `src/js_trusted.c:61` | `#define JT_IO_MAX_STR` |
| `hex_nibble` | function | `src/js_trusted.c:369` | `static int hex_nibble(char c)` |
| `jt_enable_frames` | function | `src/js_trusted.c:661` | `jd_status jt_enable_frames(js_context *ctx, int frame_id)` |
| `jt_enable_observers` | function | `src/js_trusted.c:157` | `jd_status jt_enable_observers(js_context *ctx)` |
| `jt_enable_open` | function | `src/js_trusted.c:48` | `jd_status jt_enable_open(js_context *ctx)` |
| `jt_enable_storage` | function | `src/js_trusted.c:719` | `jd_status jt_enable_storage(js_context *ctx, const char *blob, size_t len)` |
| `jt_enable_windows` | function | `src/js_trusted.c:252` | `jd_status jt_enable_windows(js_context *ctx, int has_opener)` |
| `jt_enable_worker` | function | `src/js_trusted.c:784` | `jd_status jt_enable_worker(js_context *ctx)` |
| `jt_enable_ws` | function | `src/js_trusted.c:353` | `jd_status jt_enable_ws(js_context *ctx)` |
| `jt_geometry_changed` | function | `src/js_trusted.c:184` | `jd_status jt_geometry_changed(js_context *ctx)` |
| `jt_seed_ctx` | struct | `src/js_trusted.c:707` | `` |
| `jt_seed_pair` | function | `src/js_trusted.c:709` | `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)` |
| `jt_take_opens` | function | `src/js_trusted.c:276` | `char *jt_take_opens(js_context *ctx)` |
| `jt_take_storage` | function | `src/js_trusted.c:739` | `int jt_take_storage(js_context *ctx, char **out, size_t *len)` |
| `jt_take_ws` | function | `src/js_trusted.c:400` | `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)` |
| `jt_viewport_hint` | function | `src/js_trusted.c:170` | `jd_status jt_viewport_hint(js_context *ctx, int width, int height)` |
| `jt_ws_event` | function | `src/js_trusted.c:463` | `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)` |
| `jt_ws_ops_free` | function | `src/js_trusted.c:364` | `void jt_ws_ops_free(jt_ws_op *ops, size_t n)` |
| `ws_payload` | function | `src/js_trusted.c:376` | `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)` |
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
| `jwb_install` | function | `src/js_web.c:140` | `int jwb_install(js_context *jc)` |
| `jwb_install_page` | function | `src/js_web.c:152` | `int jwb_install_page(js_context *jc)` |
| `jwb_install_workers` | function | `src/js_web.c:133` | `int jwb_install_workers(js_context *jc)` |
| `jwb_no_network` | function | `src/js_web.c:159` | `int jwb_no_network(js_context *jc)` |
| `jwb_z` | struct | `src/js_web.c:18` | `` |
| `m_is_proxy` | function | `src/js_web.c:125` | `static JSValue m_is_proxy(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `run` | function | `src/js_web.c:117` | `static int run(JSContext *ctx, const char *src, size_t len, const char *name)` |
| `z` | type_alias | `src/js_web.c:17` | `typedef struct jwb_z { z_stream z;` |
| `z_emit` | function | `src/js_web.c:35` | `static int z_emit(JSContext *ctx, JSValueConst out, uint32_t *n, const uint8_t *buf, size_t len)` |
| `z_free` | function | `src/js_web.c:25` | `static void z_free(JSRuntime *rt, JSValueConst v)` |
| `z_install` | function | `src/js_web.c:105` | `static int z_install(JSContext *ctx)` |
| `z_new` | function | `src/js_web.c:80` | `static JSValue z_new(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `z_step` | function | `src/js_web.c:42` | `static JSValue z_step(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv, int ma...` |
| `jwa_install` | function | `src/js_webauthn.c:102` | `int jwa_install(js_context *jc)` |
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
| `arena_put` | function | `src/json_lite.c:48` | `static int arena_put(jsl_doc *d, const char *b, size_t len)` |
| `at` | function | `src/json_lite.c:314` | `static const jsl_node *at(const jsl_doc *d, int node)` |
| `grow` | function | `src/json_lite.c:35` | `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)` |
| `hex4` | function | `src/json_lite.c:106` | `static int hex4(parser *p, uint32_t *out)` |

Next: [SYMBOLS_p21.md](SYMBOLS_p21.md)
