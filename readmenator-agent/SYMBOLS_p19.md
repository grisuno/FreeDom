# Symbols (page 19 of 34)
Previous: [SYMBOLS_p18.md](SYMBOLS_p18.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `iq_take_key` | function | `src/input_queue.c:108` | `unsigned iq_take_key(iq_queue *q)` |
| `is_motion` | function | `src/input_queue.c:27` | `static int is_motion(const iq_item *it)` |
| `is_type` | function | `src/input_queue.c:33` | `static int is_type(const iq_item *it, const char *type)` |
| `anim_effective_dir` | function | `src/interp.c:232` | `static int anim_effective_dir(const ip_anim *a)` |
| `anim_effective_dir_for` | function | `src/interp.c:222` | `static int anim_effective_dir_for(const ip_anim *a, int iter)` |
| `ip_anim_current` | function | `src/interp.c:282` | `double ip_anim_current(const ip_anim *a)` |
| `ip_anim_done` | function | `src/interp.c:320` | `int ip_anim_done(const ip_anim *a)` |
| `ip_anim_init` | function | `src/interp.c:196` | `void ip_anim_init(ip_anim *a, ip_val_kind vk, const ip_ease_fn *ease,                   const ip_...` |
| `ip_anim_tick` | function | `src/interp.c:236` | `int ip_anim_tick(ip_anim *a, double dt_ms)` |
| `ip_ease` | function | `src/interp.c:55` | `double ip_ease(double t, const ip_ease_fn *fn)` |
| `ip_ease` | function | `src/interp.c:64` | `case IP_EASE_EASE:         return ip_ease(t, &(ip_ease_fn)` |
| `ip_ease` | function | `src/interp.c:70` | `case IP_EASE_EASE_IN:         return ip_ease(t, &(ip_ease_fn)` |
| `ip_ease` | function | `src/interp.c:76` | `case IP_EASE_EASE_OUT:         return ip_ease(t, &(ip_ease_fn)` |
| `ip_ease` | function | `src/interp.c:82` | `case IP_EASE_EASE_IN_OUT:         return ip_ease(t, &(ip_ease_fn)` |
| `ip_interp` | function | `src/interp.c:162` | `double ip_interp(ip_val_kind kind, double a, double b, double t)` |
| `ip_kf_interp` | function | `src/interp.c:175` | `double ip_kf_interp(ip_val_kind val_kind, const ip_keyframe *kf,                     int n_kf, do...` |
| `ip_lerp` | function | `src/interp.c:134` | `double ip_lerp(double a, double b, double t)` |
| `ip_lerp_color` | function | `src/interp.c:139` | `uint32_t ip_lerp_color(uint32_t c1, uint32_t c2, double t)` |
| `sample_bezier_dx` | function | `src/interp.c:23` | `static double sample_bezier_dx(double t, double cx1, double cx2)` |
| `sample_bezier_x` | function | `src/interp.c:18` | `static double sample_bezier_x(double t, double cx1, double cx2)` |
| `sample_bezier_y` | function | `src/interp.c:29` | `static double sample_bezier_y(double t, double cy1, double cy2)` |
| `solve_bezier_t` | function | `src/interp.c:35` | `static double solve_bezier_t(double x, double cx1, double cx2)` |
| `jam_install` | function | `src/js_addons.c:61` | `int jam_install(js_context *jc, const char *page_url)` |
| `jad_install` | function | `src/js_adopt.c:90` | `int jad_install(js_context *jc)` |
| `jad_take` | function | `src/js_adopt.c:100` | `int jad_take(js_context *jc, char **out, size_t *len)` |
| `_GNU_SOURCE` | macro | `src/js_canvas.c:5` | `#define _GNU_SOURCE` |
| `arg_num` | function | `src/js_canvas.c:105` | `static double arg_num(JSContext *ctx, int argc, JSValueConst *argv, int i)` |
| `array_len` | function | `src/js_canvas.c:292` | `static int array_len(JSContext *ctx, JSValueConst a, uint32_t *n)` |
| `canvas_alloc` | function | `src/js_canvas.c:117` | `static void canvas_alloc(jc_canvas *cv, uint32_t w, uint32_t h)` |
| `canvas_finalizer` | function | `src/js_canvas.c:75` | `static void canvas_finalizer(JSRuntime *rt, JSValue val)` |
| `canvas_of` | function | `src/js_canvas.c:101` | `static jc_canvas *canvas_of(JSValueConst v)` |
| `canvas_release` | function | `src/js_canvas.c:61` | `static void canvas_release(jc_canvas *cv)` |
| `decode_bytes` | function | `src/js_canvas.c:445` | `static JSValue decode_bytes(JSContext *ctx, jc_state *s, const uint8_t *b, size_t n)` |
| `dim_of` | function | `src/js_canvas.c:110` | `static uint32_t dim_of(double d)` |
| `image_finalizer` | function | `src/js_canvas.c:84` | `static void image_finalizer(JSRuntime *rt, JSValue val)` |
| `jc_canvas` | type_alias | `src/js_canvas.c:25` | `typedef struct jc_canvas jc_canvas;` |
| `jc_canvas` | struct | `src/js_canvas.c:36` | `` |
| `jc_canvas_pixels` | function | `src/js_canvas.c:893` | `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h)` |
| `jc_image` | struct | `src/js_canvas.c:43` | `` |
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
| `jcb_install` | function | `src/js_clipboard.c:50` | `int jcb_install(js_context *jc)` |
| `jcl_install` | function | `src/js_collection.c:58` | `int jcl_install(js_context *jc)` |
| `fn` | type_alias | `src/js_cookie.c:11` | `typedef struct jck_state { jck_fn fn;` |
| `jck_finalize` | function | `src/js_cookie.c:15` | `static void jck_finalize(JSRuntime *rt, JSValueConst v)` |
| `jck_install` | function | `src/js_cookie.c:55` | `jd_status jck_install(js_context *jc, jck_fn fn, void *user)` |
| `jck_io` | function | `src/js_cookie.c:19` | `static JSValue jck_io(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `jck_state` | struct | `src/js_cookie.c:12` | `` |
| `JCR_MAX_DATA` | macro | `src/js_crypto.c:18` | `#define JCR_MAX_DATA` |
| `ab` | function | `src/js_crypto.c:21` | `static const uint8_t *ab(JSContext *ctx, JSValueConst v, size_t *n)` |
| `buf` | function | `src/js_crypto.c:40` | `static JSValue buf(JSContext *ctx, const uint8_t *p, size_t n)` |
| `jcr_install` | function | `src/js_crypto.c:614` | `int jcr_install(JSContext *ctx, JSValueConst crypto, JSValueConst digest_fn)` |
| `n_cbc` | function | `src/js_crypto.c:160` | `static JSValue n_cbc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ctr` | function | `src/js_crypto.c:176` | `static JSValue n_ctr(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ec_check` | function | `src/js_crypto.c:68` | `static JSValue n_ec_check(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ec_gen` | function | `src/js_crypto.c:54` | `static JSValue n_ec_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ecdh` | function | `src/js_crypto.c:81` | `static JSValue n_ecdh(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ecdsa_sign` | function | `src/js_crypto.c:97` | `static JSValue n_ecdsa_sign(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_ecdsa_verify` | function | `src/js_crypto.c:112` | `static JSValue n_ecdsa_verify(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_gcm` | function | `src/js_crypto.c:142` | `static JSValue n_gcm(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_hkdf` | function | `src/js_crypto.c:192` | `static JSValue n_hkdf(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_hmac` | function | `src/js_crypto.c:124` | `static JSValue n_hmac(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_pbkdf2` | function | `src/js_crypto.c:208` | `static JSValue n_pbkdf2(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_pkcs8_dec` | function | `src/js_crypto.c:268` | `static JSValue n_pkcs8_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_pkcs8_enc` | function | `src/js_crypto.c:252` | `static JSValue n_pkcs8_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
| `n_random` | function | `src/js_crypto.c:44` | `static JSValue n_random(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` |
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
| `jcso_accessors` | function | `src/js_cssom.c:259` | `static int jcso_accessors(JSContext *ctx, JSValueConst sp, JSValueConst pget, JSValueConst pset)` |
| `jcso_install` | function | `src/js_cssom.c:283` | `int jcso_install(js_context *jc)` |
| `jcso_prop` | function | `src/js_cssom.c:250` | `static JSValue jcso_prop(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv, int mag...` |
| `jcso_ua_display` | function | `src/js_cssom.c:241` | `static JSValue jcso_ua_display(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `out` | function | `src/js_cssom.c:126` | `* was taken out (gone);` |
| `jcu_install` | function | `src/js_cssrule.c:157` | `int jcu_install(js_context *jc)` |
| `jdce_install` | function | `src/js_custom_elements.c:236` | `int jdce_install(JSContext *ctx)` |
| `FREEDOM_JS_CUSTOM_ELEMENTS_H` | macro | `src/js_custom_elements.h:2` | `#define FREEDOM_JS_CUSTOM_ELEMENTS_H` |
| `jdce_install` | function | `src/js_custom_elements.h:9` | `int jdce_install(JSContext *ctx);` |
| `jda_flag` | function | `src/js_doc_all.c:47` | `static JSValue jda_flag(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `jda_install` | function | `src/js_doc_all.c:53` | `int jda_install(js_context *jc)` |
| `jdw_install` | function | `src/js_doc_write.c:71` | `int jdw_install(js_context *jc)` |
| `JD_COMPUTED_VALUE_MAX` | macro | `src/js_dom.c:459` | `#define JD_COMPUTED_VALUE_MAX` |
| `JD_POINT_MAX` | macro | `src/js_dom.c:484` | `#define JD_POINT_MAX` |
| `JD_QSA_INLINE` | macro | `src/js_dom.c:617` | `#define JD_QSA_INLINE` |
| `_GNU_SOURCE` | macro | `src/js_dom.c:10` | `#define _GNU_SOURCE` |
| `attrNames` | function | `src/js_dom.c:909` | `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so      * a missing '...` |
| `cancels` | function | `src/js_dom.c:1679` | `* cancels (HTML 4.10.5.4 legacy pre-activation);` |
| `context` | function | `src/js_dom.c:1151` | `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...` |
| `empty` | function | `src/js_dom.c:1699` | `* inert: DOM interface constructors are empty (instanceof yields false, harmless);` |
| `enough` | function | `src/js_dom.c:1288` | `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...` |
| `fails` | function | `src/js_dom.c:2264` | `* cap is reached or an allocation fails (caller stops), else 0. */ static int cb_append(char **bu...` |
| `geometry` | function | `src/js_dom.c:1701` | `* constant geometry (zero real leak);` |
| `jd_flush_custom_elements` | function | `src/js_dom.c:2243` | `void jd_flush_custom_elements(js_context *ctx)` |
| `jd_freeze_mutators` | function | `src/js_dom.c:777` | `static int jd_freeze_mutators(JSContext *jsctx)` |
| `jd_handle` | function | `src/js_dom.c:42` | `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)` |
| `jd_handle_or_null` | function | `src/js_dom.c:49` | `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)` |
| `jd_idx` | function | `src/js_dom.c:33` | `dom_index *jd_idx(JSContext *ctx)` |
| `jd_install` | function | `src/js_dom.c:2143` | `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)` |
| `jd_install_console` | function | `src/js_dom.c:2378` | `jd_status jd_install_console(js_context *ctx, fb_buffer *log)` |
| `jd_is_mutator` | function | `src/js_dom.c:771` | `static int jd_is_mutator(const char *name)` |
| `jd_method` | struct | `src/js_dom.c:584` | `` |
| `jd_opaque_get` | function | `src/js_dom.c:29` | `jd_opaque *jd_opaque_get(JSContext *ctx)` |
| `jd_query_list` | function | `src/js_dom.c:72` | `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)` |
| `jd_rebind` | function | `src/js_dom.c:2233` | `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)` |
| `jd_set_computed` | function | `src/js_dom.c:2415` | `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)` |
| `jd_set_geometry` | function | `src/js_dom.c:2446` | `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)` |
| `jd_set_link_sheet` | function | `src/js_dom.c:2426` | `jd_status jd_set_link_sheet(js_context *ctx, jd_link_sheet_fn fn, void *fn_ctx)` |
| `jd_set_point` | function | `src/js_dom.c:2436` | `jd_status jd_set_point(js_context *ctx, jd_point_fn fn, void *fn_ctx)` |
| `js_env` | function | `src/js_dom.c:1707` | `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the  * document shim (uses...` |
| `line` | function | `src/js_dom.c:1187` | `* Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */ " var NLN=new WeakMap(), NC=new...` |
| `m_append_child` | function | `src/js_dom.c:276` | `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_at` | function | `src/js_dom.c:487` | `static JSValue m_at(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_attr_names` | function | `src/js_dom.c:692` | `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_child_count` | function | `src/js_dom.c:171` | `static JSValue m_child_count(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_child_node` | function | `src/js_dom.c:163` | `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_clone_node` | function | `src/js_dom.c:318` | `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_closest` | function | `src/js_dom.c:680` | `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_computed` | function | `src/js_dom.c:465` | `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_char` | function | `src/js_dom.c:186` | `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_element` | function | `src/js_dom.c:264` | `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_first_child` | function | `src/js_dom.c:147` | `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_focused` | function | `src/js_dom.c:529` | `static JSValue m_focused(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_get_attribute` | function | `src/js_dom.c:126` | `static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_get_by_class` | function | `src/js_dom.c:110` | `static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_get_by_tag` | function | `src/js_dom.c:104` | `static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_get_element_by_id` | function | `src/js_dom.c:61` | `static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,                        ...` |
| `m_get_inner_html` | function | `src/js_dom.c:393` | `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_get_title` | function | `src/js_dom.c:243` | `static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,                            int ...` |
| `m_insert_before` | function | `src/js_dom.c:328` | `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_link_sheet` | function | `src/js_dom.c:512` | `static JSValue m_link_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_matches` | function | `src/js_dom.c:668` | `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_move_children` | function | `src/js_dom.c:287` | `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_mutations` | function | `src/js_dom.c:547` | `static JSValue m_mutations(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_next_sibling` | function | `src/js_dom.c:200` | `static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_node_count` | function | `src/js_dom.c:55` | `static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_node_kind` | function | `src/js_dom.c:156` | `static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_parent` | function | `src/js_dom.c:139` | `static JSValue m_parent(JSContext *ctx, JSValueConst this_val,                         int argc, ...` |
| `m_precedes` | function | `src/js_dom.c:208` | `static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_query_all_deep` | function | `src/js_dom.c:662` | `static JSValue m_query_all_deep(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_query_selector` | function | `src/js_dom.c:593` | `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_query_selector_all` | function | `src/js_dom.c:656` | `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,                       ...` |
| `m_rect` | function | `src/js_dom.c:441` | `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_remove_attribute` | function | `src/js_dom.c:365` | `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,                         ...` |
| `m_remove_child` | function | `src/js_dom.c:340` | `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_scrollers` | function | `src/js_dom.c:568` | `static JSValue m_scrollers(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_sel_ok` | function | `src/js_dom.c:607` | `static JSValue m_sel_ok(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_set_attribute` | function | `src/js_dom.c:349` | `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_set_defined` | function | `src/js_dom.c:310` | `static JSValue m_set_defined(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_set_inner_html` | function | `src/js_dom.c:377` | `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_set_text` | function | `src/js_dom.c:229` | `static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_set_title` | function | `src/js_dom.c:251` | `static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,                            int ...` |
| `m_sheet_off` | function | `src/js_dom.c:502` | `static JSValue m_sheet_off(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_sibling_node` | function | `src/js_dom.c:178` | `static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_tag_name` | function | `src/js_dom.c:116` | `static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_take_template` | function | `src/js_dom.c:301` | `static JSValue m_take_template(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_text_content` | function | `src/js_dom.c:219` | `static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,                             ...` |
| `ms` | function | `src/js_dom.c:1449` | `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);` |
| `query_all` | function | `src/js_dom.c:622` | `static JSValue query_all(JSContext *ctx, JSValueConst *argv, int deep)` |
| `scripts` | function | `src/js_dom.c:1119` | `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...` |
| `size` | function | `src/js_dom.c:1704` | `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);` |
| `table` | function | `src/js_dom.c:816` | `* a table (__dom.viewport() non-null);` |
| `__async` | function | `src/js_dom_ext.c:1614` | `* The written value lives in __async (js_reflect);` |
| `cancels` | function | `src/js_dom_ext.c:1191` | `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);` |
| `focus` | function | `src/js_dom_ext.c:1642` | `* focus() did nothing and activeElement was always <body>. */ static const char JDX_FOCUS_SHIM[] ...` |
| `id` | function | `src/js_dom_ext.c:298` | `* reddit and left hosts on a stale scope id (spec/js_dom.md 7k.1). */     "  g.__shRoots=function()` |
| `identity` | function | `src/js_dom_ext.c:111` | `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...` |
| `jd_install_geolocation` | function | `src/js_dom_ext.c:1793` | `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)` |
| `jd_install_indexeddb` | function | `src/js_dom_ext.c:1812` | `jd_status jd_install_indexeddb(js_context *ctx)` |
| `jd_install_repl_api` | function | `src/js_dom_ext.c:1772` | `jd_status jd_install_repl_api(js_context *ctx)` |
| `jd_set_repl_css` | function | `src/js_dom_ext.c:1780` | `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)` |
| `jdx_install` | function | `src/js_dom_ext.c:1762` | `int jdx_install(JSContext *ctx)` |
| `one` | function | `src/js_dom_ext.c:277` | `* cascade parses one (spec/js_dom.md 7k.1). A root with no <style> yet keeps its own id. */ " var...` |
| `order` | function | `src/js_dom_ext.c:1569` | `* run in insertion order (HTML's "list of scripts that will execute in order as soon as  * possib...` |
| `registration` | function | `src/js_dom_ext.c:618` | `* registration (options, attributeFilter, subtree) and delivered in one microtask. An  * observer...` |
| `run` | function | `src/js_dom_ext.c:1554` | `static int run(JSContext *ctx, const char *src, size_t len, const char *name)` |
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
| `PERF_ORIGIN_EPOCH` | macro | `src/js_env.c:461` | `#define PERF_ORIGIN_EPOCH` |
| `_POSIX_C_SOURCE` | macro | `src/js_env.c:17` | `#define _POSIX_C_SOURCE` |
| `build_crypto` | function | `src/js_env.c:463` | `static int build_crypto(JSContext *ctx, JSValueConst global)` |
| `build_languages` | function | `src/js_env.c:258` | `static JSValue build_languages(JSContext *ctx, const char *langs)` |
| `build_navigator` | function | `src/js_env.c:326` | `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,         ...` |
| `build_perf_navigation` | function | `src/js_env.c:491` | `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)` |
| `build_perf_timing` | function | `src/js_env.c:477` | `static int build_perf_timing(JSContext *ctx, JSValueConst perf)` |
| `build_performance` | function | `src/js_env.c:503` | `static int build_performance(JSContext *ctx, JSValueConst global, int exact)` |
| `build_readback_obj` | function | `src/js_env.c:587` | `static int build_readback_obj(JSContext *ctx, JSValueConst global,                               ...` |
| `build_screen` | function | `src/js_env.c:419` | `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)` |
| `def_fn` | function | `src/js_env.c:251` | `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,                   JSCFuncti...` |
| `def_int` | function | `src/js_env.c:247` | `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)` |
| `def_str` | function | `src/js_env.c:243` | `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)` |
| `def_val` | function | `src/js_env.c:237` | `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)` |
| `je_install` | function | `src/js_env.c:600` | `je_status je_install(js_context *ctx, int screen_w, int screen_h)` |
| `je_install_canvas` | function | `src/js_env.c:630` | `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)` |
| `je_install_identity` | function | `src/js_env.c:604` | `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,                       ...` |
| `je_install_identity_trusted` | function | `src/js_env.c:609` | `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,               ...` |
| `m_captured` | function | `src/js_env.c:293` | `static JSValue m_captured(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,   ...` |
| `m_date_now` | function | `src/js_env.c:52` | `static JSValue m_date_now(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_date_now_exact` | function | `src/js_env.c:74` | `static JSValue m_date_now_exact(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_empty_array` | function | `src/js_env.c:100` | `static JSValue m_empty_array(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_get_random_values` | function | `src/js_env.c:118` | `static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,                        ...` |
| `m_perf_now` | function | `src/js_env.c:60` | `static JSValue m_perf_now(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_perf_now_exact` | function | `src/js_env.c:80` | `static JSValue m_perf_now_exact(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_random_uuid` | function | `src/js_env.c:148` | `static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_subtle_digest` | function | `src/js_env.c:184` | `static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,                            ...` |
| `make_readback` | function | `src/js_env.c:579` | `static JSValue make_readback(JSContext *ctx, uint64_t key)` |
| `monotonic_ms` | function | `src/js_env.c:44` | `static double monotonic_ms(void)` |
| `override_date_now` | function | `src/js_env.c:535` | `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)` |
| `primitives` | function | `src/js_env.c:6` | `* the pure anti_fp primitives (one audited source of normalized constants);` |
| `promote_to_getters` | function | `src/js_env.c:301` | `static int promote_to_getters(JSContext *ctx, JSValueConst vals, JSValueConst proto)` |
| `reject_named` | function | `src/js_env.c:167` | `static JSValue reject_named(JSContext *ctx, const char *name, const char *msg)` |
| `wall_clock_ms` | function | `src/js_env.c:38` | `static uint64_t wall_clock_ms(void)` |
| `jev_install` | function | `src/js_event_model.c:158` | `int jev_install(js_context *jc)` |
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
| `jd_fire_event` | function | `src/js_events.c:155` | `int jd_fire_event(js_context *ctx, dom_node_id node_id,                   const char *event_type,...` |
| `jd_fire_host_key` | function | `src/js_events.c:143` | `static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key...` |
| `jd_fire_mouse_event` | function | `src/js_events.c:204` | `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,                         const char ...` |
| `jd_fire_submit` | function | `src/js_events.c:97` | `int jd_fire_submit(js_context *ctx, dom_node_id form_node_id)` |
| `jd_fire_submit_from` | function | `src/js_events.c:85` | `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from)` |
| `jd_focus_node` | function | `src/js_events.c:192` | `dom_node_id jd_focus_node(js_context *ctx)` |
| `jd_install_events` | function | `src/js_events.c:39` | `jd_status jd_install_events(js_context *ctx, jd_click_state *state)` |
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
| `jd_install_xhr` | function | `src/js_fetch.c:378` | `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)` |
| `jd_install_xhr_ex` | function | `src/js_fetch.c:405` | `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,                    ...` |
| `jd_net_deliver` | function | `src/js_fetch.c:382` | `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...` |
| `jd_pack_ptr` | function | `src/js_fetch.c:29` | `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)` |
| `jd_reply_object` | function | `src/js_fetch.c:44` | `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,            ...` |
| `jd_unpack_ptr` | function | `src/js_fetch.c:34` | `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)` |
| `m_host_fetch` | function | `src/js_fetch.c:83` | `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_host_fetch_async` | function | `src/js_fetch.c:114` | `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,                         ...` |
| `send` | function | `src/js_fetch.c:137` | `* callbacks fire right after send();` |
| `task` | function | `src/js_fetch.c:354` | `* current task (the page never waits on it);` |
| `JG_EMPTY` | macro | `src/js_geom.c:45` | `#define JG_EMPTY` |
| `JG_INDEX_SLOTS` | macro | `src/js_geom.c:14` | `#define JG_INDEX_SLOTS` |
| `JG_SLOT_EMPTY` | macro | `src/js_geom.c:15` | `#define JG_SLOT_EMPTY` |
| `add` | function | `src/js_geom.c:54` | `static int add(jg_table *t, dom_node_id node, double x, double y, double w, double h, int32_t flags)` |
| `clamp_coord` | function | `src/js_geom.c:27` | `static int32_t clamp_coord(double v, double lo)` |
| `cmp_node` | function | `src/js_geom.c:123` | `static int cmp_node(const void *pa, const void *pb)` |
| `fnv` | function | `src/js_geom.c:279` | `static uint64_t fnv(uint64_t h, int32_t v)` |
| `grow` | function | `src/js_geom.c:33` | `static int grow(jg_table *t)` |
| `hold_extent` | function | `src/js_geom.c:170` | `static void hold_extent(jg_rect *r)` |
| `in_range` | function | `src/js_geom.c:244` | `static int in_range(int32_t v, int32_t lo)` |
| `index_of` | function | `src/js_geom.c:154` | `static size_t index_of(jg_table *t, uint32_t *slots, dom_node_id node, const jg_rect *seed,      ...` |
| `jg_add` | function | `src/js_geom.c:63` | `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h)` |
| `jg_add_box` | function | `src/js_geom.c:67` | `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof)` |
| `jg_aggregate` | function | `src/js_geom.c:175` | `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)` |
| `jg_decode` | function | `src/js_geom.c:248` | `int jg_decode(const int32_t *in, size_t n, jg_table *out)` |
| `jg_encode` | function | `src/js_geom.c:227` | `int jg_encode(const jg_table *t, int32_t *out, size_t cap)` |
| `jg_find` | function | `src/js_geom.c:141` | `const jg_rect *jg_find(const jg_table *t, dom_node_id node)` |
| `jg_finish` | function | `src/js_geom.c:128` | `int jg_finish(jg_table *t)` |
| `jg_free` | function | `src/js_geom.c:21` | `void jg_free(jg_table *t)` |
| `jg_hash` | function | `src/js_geom.c:288` | `uint64_t jg_hash(const jg_table *t)` |
| `jg_init` | function | `src/js_geom.c:17` | `void jg_init(jg_table *t)` |
| `jg_scroller` | function | `src/js_geom.c:71` | `void jg_scroller(jg_table *t, size_t i, double top, double max)` |
| `jg_wire_len` | function | `src/js_geom.c:223` | `size_t jg_wire_len(const jg_table *t)` |
| `merge_same_node` | function | `src/js_geom.c:109` | `static void merge_same_node(jg_rect *a, const jg_rect *b)` |
| `push` | function | `src/js_geom.c:47` | `static int push(jg_table *t, dom_node_id node, int32_t x, int32_t y, int32_t w, int32_t h,       ...` |
| `slot_of` | function | `src/js_geom.c:147` | `static uint32_t slot_of(dom_node_id n)` |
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
| `jn_seal` | function | `src/js_native.c:287` | `int jn_seal(js_context *ctx)` |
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
| `jrf_install` | function | `src/js_reflect.c:449` | `int jrf_install(js_context *ctx)` |
| `jrf_install_navigator` | function | `src/js_reflect.c:454` | `int jrf_install_navigator(js_context *ctx)` |
| `run` | function | `src/js_reflect.c:439` | `static int run(js_context *jc, const char *src, size_t len, const char *name)` |
| `JS_MODULE_URL_MAX` | macro | `src/js_sandbox.c:1036` | `#define JS_MODULE_URL_MAX` |
| `JS_PROFILE_KEY_MAX` | macro | `src/js_sandbox.c:36` | `#define JS_PROFILE_KEY_MAX` |
| `JS_PROFILE_SLOTS` | macro | `src/js_sandbox.c:35` | `#define JS_PROFILE_SLOTS` |
| `_POSIX_C_SOURCE` | macro | `src/js_sandbox.c:12` | `#define _POSIX_C_SOURCE` |
| `arm_deadline` | function | `src/js_sandbox.c:724` | `static void arm_deadline(js_context *ctx, uint64_t budget_ms)` |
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
| `js_eval_module` | function | `src/js_sandbox.c:1141` | `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,         ...` |
| `js_eval_named` | function | `src/js_sandbox.c:757` | `js_status js_eval_named(js_context *ctx, const char *src, size_t len,                         con...` |
| `js_eval_named_at` | function | `src/js_sandbox.c:846` | `js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,                         ...` |
| `js_eval_once` | function | `src/js_sandbox.c:946` | `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)` |
| `js_host_hide` | function | `src/js_sandbox.c:619` | `static JSValue js_host_hide(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `js_host_slot` | function | `src/js_sandbox.c:83` | `JSValue *js_host_slot(struct js_context *ctx)` |
| `js_install_realms` | function | `src/js_sandbox.c:1319` | `js_status js_install_realms(js_context *ctx)` |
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
| `js_set_module_host` | function | `src/js_sandbox.c:1111` | `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,                         js...` |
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
| `m_realm_adopt` | function | `src/js_sandbox.c:1307` | `static JSValue m_realm_adopt(JSContext *ctx, JSValueConst this_val, int argc,                    ...` |
| `m_realm_clone` | function | `src/js_sandbox.c:1283` | `static JSValue m_realm_clone(JSContext *ctx, JSValueConst this_val, int argc,                    ...` |
| `m_realm_eval` | function | `src/js_sandbox.c:1247` | `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,                     ...` |
| `m_realm_new` | function | `src/js_sandbox.c:1231` | `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,                      ...` |
| `mod_fail` | function | `src/js_sandbox.c:1126` | `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,       ...` |
| `mod_loader` | function | `src/js_sandbox.c:1072` | `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)` |
| `mod_normalize` | function | `src/js_sandbox.c:1108` | `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);` |
| `mod_set_meta` | function | `src/js_sandbox.c:1063` | `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)` |
| `process_soft_stack` | function | `src/js_sandbox.c:576` | `static size_t process_soft_stack(void)` |
| `profile_sample` | function | `src/js_sandbox.c:210` | `static void profile_sample(js_context *c, unsigned weight_ms)` |
| `realm_of` | function | `src/js_sandbox.c:1208` | `static JSContext *realm_of(js_context *c, JSValueConst g)` |
| `rej_remove` | function | `src/js_sandbox.c:89` | `static void rej_remove(js_context *c, size_t i)` |
| `rej_report` | function | `src/js_sandbox.c:120` | `static void rej_report(js_context *c)` |
| `throw_hook_cb` | function | `src/js_sandbox.c:328` | `static void throw_hook_cb(JSContext *ctx, JSValueConst obj, void *opaque)` |
| `throw_key` | function | `src/js_sandbox.c:271` | `static void throw_key(JSContext *ctx, JSValueConst obj, char *key, size_t cap)` |
| `throw_named` | function | `src/js_sandbox.c:1221` | `static JSValue throw_named(JSContext *ctx, const char *name, const char *msg)` |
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
| `JT_IO_MAX_STR` | macro | `src/js_trusted.c:60` | `#define JT_IO_MAX_STR` |
| `explicitly` | function | `src/js_trusted.c:775` | `* explicitly (no window, no document). Delivery is always a timer task. */ static const char JT_W...` |
| `hex_nibble` | function | `src/js_trusted.c:368` | `static int hex_nibble(char c)` |
| `jt_enable_frames` | function | `src/js_trusted.c:649` | `jd_status jt_enable_frames(js_context *ctx, int frame_id)` |

Next: [SYMBOLS_p20.md](SYMBOLS_p20.md)
