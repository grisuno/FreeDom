# Subsystem: src (page 7 of 15)
Previous: [KB_src_p6.md](KB_src_p6.md)

## src/input_queue.c
- Doc: is_motion: it->submit_node = -1; } void iq_item_free(iq_item *it) { if (it == NULL) return...
- Layer: infrastructure
- Language: c
- Symbols:
  - `iq_item_init` (function, line 9) `void iq_item_init(iq_item *it, iq_kind kind, int node)`
  - `iq_item_free` (function, line 16) `void iq_item_free(iq_item *it)`
  - `at` (function, line 24) `static iq_item *at(const iq_queue *q, size_t i)`
  - `is_motion` (function, line 27) `static int is_motion(const iq_item *it)`
  - `is_type` (function, line 33) `static int is_type(const iq_item *it, const char *type)`
  - `drop_tail` (function, line 37) `static void drop_tail(iq_queue *q)`
  - `coalesce` (function, line 45) `static int coalesce(iq_queue *q, const iq_item *it)`
  - `iq_push` (function, line 64) `int iq_push(iq_queue *q, iq_item *it)`
  - `iq_pop` (function, line 92) `int iq_pop(iq_queue *q, iq_item *out)`
  - `iq_has_text` (function, line 102) `int iq_has_text(const iq_queue *q, int node)`
  - `iq_take_key` (function, line 108) `unsigned iq_take_key(iq_queue *q)`
  - `iq_hold` (function, line 118) `void iq_hold(iq_queue *q)`
  - `iq_release` (function, line 122) `int iq_release(iq_queue *q, iq_item *up)`
  - `iq_clear` (function, line 132) `void iq_clear(iq_queue *q)`
- Depends on: `include/input_queue.h`

## src/interp.c
- Doc: solve_bezier_t: } static double sample_bezier_dx(double t, double cx1, double cx2) { return 3.0...
- Layer: utility
- Language: c
- Symbols:
  - `sample_bezier_x` (function, line 18) `static double sample_bezier_x(double t, double cx1, double cx2)`
  - `sample_bezier_dx` (function, line 23) `static double sample_bezier_dx(double t, double cx1, double cx2)`
  - `sample_bezier_y` (function, line 29) `static double sample_bezier_y(double t, double cy1, double cy2)`
  - `solve_bezier_t` (function, line 35) `static double solve_bezier_t(double x, double cx1, double cx2)`
  - `ip_ease` (function, line 55) `double ip_ease(double t, const ip_ease_fn *fn)`
  - `ip_ease` (function, line 64) `case IP_EASE_EASE:
        return ip_ease(t, &(ip_ease_fn)`
  - `ip_ease` (function, line 70) `case IP_EASE_EASE_IN:
        return ip_ease(t, &(ip_ease_fn)`
  - `ip_ease` (function, line 76) `case IP_EASE_EASE_OUT:
        return ip_ease(t, &(ip_ease_fn)`
  - `ip_ease` (function, line 82) `case IP_EASE_EASE_IN_OUT:
        return ip_ease(t, &(ip_ease_fn)`
  - `ip_lerp` (function, line 134) `double ip_lerp(double a, double b, double t)`
  - `ip_lerp_color` (function, line 139) `uint32_t ip_lerp_color(uint32_t c1, uint32_t c2, double t)`
  - `ip_interp` (function, line 162) `double ip_interp(ip_val_kind kind, double a, double b, double t)`
  - `ip_kf_interp` (function, line 175) `double ip_kf_interp(ip_val_kind val_kind, const ip_keyframe *kf,
                    int n_kf, do...`
  - `ip_anim_init` (function, line 196) `void ip_anim_init(ip_anim *a, ip_val_kind vk, const ip_ease_fn *ease,
                  const ip_...`
  - `anim_effective_dir_for` (function, line 222) `static int anim_effective_dir_for(const ip_anim *a, int iter)`
  - `anim_effective_dir` (function, line 232) `static int anim_effective_dir(const ip_anim *a)`
  - `ip_anim_tick` (function, line 236) `int ip_anim_tick(ip_anim *a, double dt_ms)`
  - `ip_anim_current` (function, line 282) `double ip_anim_current(const ip_anim *a)`
  - `ip_anim_done` (function, line 320) `int ip_anim_done(const ip_anim *a)`
- Depends on: `include/interp.h`

## src/js_adopt.c
- Layer: utility
- Language: c
- Symbols:
  - `jad_install` (function, line 92) `int jad_install(js_context *jc)`
  - `jad_take` (function, line 102) `int jad_take(js_context *jc, char **out, size_t *len)`
- Depends on: `include/js_adopt.h`, `src/js_native_internal.h`

## src/js_canvas.c
- Doc: canvas_alloc: return cv; } static double arg_num(JSContext *ctx, int argc, JSValueConst *argv...
- Layer: utility
- Language: c
- Symbols:
  - `jc_state` (struct, line 26)
  - `jc_canvas` (struct, line 36)
  - `jc_image` (struct, line 43)
  - `jc_canvas` (type_alias, line 25) `typedef struct jc_canvas jc_canvas;`
  - `refs` (type_alias, line 26) `typedef struct jc_state { int refs;`
  - `state_unref` (function, line 50) `static void state_unref(jc_state *s)`
  - `unbind` (function, line 54) `static void unbind(jc_canvas *cv)`
  - `canvas_release` (function, line 61) `static void canvas_release(jc_canvas *cv)`
  - `state_finalizer` (function, line 71) `static void state_finalizer(JSRuntime *rt, JSValue val)`
  - `canvas_finalizer` (function, line 75) `static void canvas_finalizer(JSRuntime *rt, JSValue val)`
  - `image_finalizer` (function, line 84) `static void image_finalizer(JSRuntime *rt, JSValue val)`
  - `state_of` (function, line 98) `static jc_state *state_of(JSValueConst this_val)`
  - `canvas_of` (function, line 101) `static jc_canvas *canvas_of(JSValueConst v)`
  - `arg_num` (function, line 105) `static double arg_num(JSContext *ctx, int argc, JSValueConst *argv, int i)`
  - `dim_of` (function, line 110) `static uint32_t dim_of(double d)`
  - `canvas_alloc` (function, line 117) `static void canvas_alloc(jc_canvas *cv, uint32_t w, uint32_t h)`
  - `n_create` (function, line 135) `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_resize` (function, line 152) `static JSValue n_resize(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_bind` (function, line 160) `static JSValue n_bind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_op` (function, line 176) `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_dims` (function, line 222) `static JSValue n_dims(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_get_transform` (function, line 240) `static JSValue n_get_transform(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_composite` (function, line 250) `static JSValue n_composite(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_norm` (function, line 262) `static JSValue n_norm(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_color` (function, line 276) `static JSValue n_color(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `array_len` (function, line 292) `static int array_len(JSContext *ctx, JSValueConst a, uint32_t *n)`
  - `n_grad` (function, line 300) `static JSValue n_grad(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_dash` (function, line 337) `static JSValue n_dash(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_draw` (function, line 357) `static JSValue n_draw(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_get_data` (function, line 386) `static JSValue n_get_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_put_data` (function, line 405) `static JSValue n_put_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `new_image` (function, line 425) `static JSValue new_image(JSContext *ctx, jc_state *s, img_pixels *px)`
  - `decode_bytes` (function, line 445) `static JSValue decode_bytes(JSContext *ctx, jc_state *s, const uint8_t *b, size_t n)`
  - `n_decode` (function, line 454) `static JSValue n_decode(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_decode_data` (function, line 463) `static JSValue n_decode_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_from_rgba` (function, line 479) `static JSValue n_from_rgba(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_from_argb` (function, line 501) `static JSValue n_from_argb(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `n_snap` (function, line 516) `static JSValue n_snap(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `jc_install` (function, line 834) `jd_status jc_install(js_context *ctx, int load_images)`
  - `state_from` (function, line 874) `static jc_state *state_from(js_context *ctx)`
  - `jc_take_dirty` (function, line 885) `int jc_take_dirty(js_context *ctx)`
  - `jc_canvas_pixels` (function, line 893) `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
- Depends on: `include/canvas2d.h`, `include/data_url.h`, `include/freedom_config.h`, `include/image_decode.h`, `include/js_canvas.h`, `include/js_sandbox.h`, `include/svg_raster.h`, `src/js_native_internal.h`

## src/js_crypto.c
- Doc: js_crypto -- crypto.subtle over the webcrypto primitives (spec/webcrypto.md).
- Layer: utility
- Language: c
- Symbols:
  - `ab` (function, line 20) `static const uint8_t *ab(JSContext *ctx, JSValueConst v, size_t *n)`
  - `to_int` (function, line 31) `static int to_int(JSContext *ctx, JSValueConst v, int lo, int hi, int *out)`
  - `buf` (function, line 39) `static JSValue buf(JSContext *ctx, const uint8_t *p, size_t n)`
  - `n_random` (function, line 43) `static JSValue n_random(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_ec_gen` (function, line 53) `static JSValue n_ec_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_ec_check` (function, line 67) `static JSValue n_ec_check(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_ecdh` (function, line 80) `static JSValue n_ecdh(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_ecdsa_sign` (function, line 96) `static JSValue n_ecdsa_sign(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_ecdsa_verify` (function, line 111) `static JSValue n_ecdsa_verify(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_hmac` (function, line 123) `static JSValue n_hmac(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `scratch` (function, line 135) `static uint8_t *scratch(JSContext *ctx, size_t n, size_t slack)`
  - `n_gcm` (function, line 141) `static JSValue n_gcm(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_cbc` (function, line 159) `static JSValue n_cbc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_ctr` (function, line 175) `static JSValue n_ctr(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_hkdf` (function, line 191) `static JSValue n_hkdf(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_pbkdf2` (function, line 207) `static JSValue n_pbkdf2(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_spki_enc` (function, line 224) `static JSValue n_spki_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_spki_dec` (function, line 237) `static JSValue n_spki_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_pkcs8_enc` (function, line 251) `static JSValue n_pkcs8_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `n_pkcs8_dec` (function, line 267) `static JSValue n_pkcs8_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
  - `jcr_install` (function, line 437) `int jcr_install(JSContext *ctx, JSValueConst crypto, JSValueConst digest_fn)`
  - `JCR_MAX_DATA` (macro, line 17) `#define JCR_MAX_DATA`
- Depends on: `include/js_crypto.h`, `include/webcrypto.h`, `src/js_native_internal.h`

## src/js_css_props.inc
- Doc: Generated by tools/css_props.py from a Firefox 153 dump (make css-props).
- Layer: utility
- Language: inc
- Symbols:
  - `JCS_COMPUTED` (macro, line 2) `#define JCS_COMPUTED`
  - `JCS_PROTO` (macro, line 387) `#define JCS_PROTO`
  - `JCS_NPROTO` (macro, line 1540) `#define JCS_NPROTO`
  - `JCS_PROTO_NAMES` (macro, line 1541) `#define JCS_PROTO_NAMES`
- Imported by: `src/js_cssom.c`

## src/js_cssom.c
- Doc: jcso_ua_display: "  var gcs=function getComputedStyle(el){ var pseudo=arguments[1];\n" "...
- Layer: utility
- Language: c
- Symbols:
  - `jcso_ua_display` (function, line 150) `static JSValue jcso_ua_display(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `jcso_prop` (function, line 159) `static JSValue jcso_prop(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv, int mag...`
  - `jcso_accessors` (function, line 168) `static int jcso_accessors(JSContext *ctx, JSValueConst sp, JSValueConst pget, JSValueConst pset)`
  - `jcso_install` (function, line 192) `int jcso_install(js_context *jc)`
- Depends on: `include/css_computed.h`, `include/js_cssom.h`, `src/js_css_props.inc`, `src/js_native_internal.h`

## src/js_custom_elements.c
- Layer: utility
- Language: c
- Symbols:
  - `jdce_install` (function, line 213) `int jdce_install(JSContext *ctx)`
- Depends on: `src/js_custom_elements.h`, `src/js_native_internal.h`

## src/js_custom_elements.h
- Doc: Private to js_dom.c: installs Custom Elements v1 (spec/js_custom_elements.md) on top of the...
- Layer: utility
- Language: h
- Symbols:
  - `jdce_install` (function, line 9) `int jdce_install(JSContext *ctx);`
  - `FREEDOM_JS_CUSTOM_ELEMENTS_H` (macro, line 2) `#define FREEDOM_JS_CUSTOM_ELEMENTS_H`
- Imported by: `src/js_custom_elements.c`, `src/js_dom.c`

## src/js_doc_all.c
- Layer: utility
- Language: c
- Symbols:
  - `jda_flag` (function, line 47) `static JSValue jda_flag(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
  - `jda_install` (function, line 53) `int jda_install(js_context *jc)`
- Depends on: `include/js_doc_all.h`, `src/js_native_internal.h`

## src/js_dom.c
- Doc: jd_handle: Coerces a JS argument to a node handle.
- Layer: utility
- Language: c
- Symbols:
  - `jd_method` (struct, line 492)
  - `jd_opaque_get` (function, line 29) `jd_opaque *jd_opaque_get(JSContext *ctx)`
  - `jd_idx` (function, line 33) `dom_index *jd_idx(JSContext *ctx)`
  - `jd_handle` (function, line 42) `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)`
  - `jd_handle_or_null` (function, line 49) `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)`
  - `m_node_count` (function, line 55) `static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,
                            in...`
  - `m_get_element_by_id` (function, line 61) `static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,
                       ...`
  - `jd_query_list` (function, line 72) `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)`
  - `m_get_by_tag` (function, line 102) `static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,
                            in...`
  - `m_get_by_class` (function, line 108) `static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,
                            ...`
  - `m_tag_name` (function, line 114) `static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,
                          int ar...`
  - `m_get_attribute` (function, line 124) `static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
  - `m_parent` (function, line 137) `static JSValue m_parent(JSContext *ctx, JSValueConst this_val,
                        int argc, ...`
  - `m_first_child` (function, line 145) `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,
                             ...`
  - `m_node_kind` (function, line 154) `static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_child_node` (function, line 161) `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_sibling_node` (function, line 168) `static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_create_char` (function, line 176) `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_next_sibling` (function, line 190) `static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,
                            ...`
  - `m_precedes` (function, line 198) `static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,
                          int ar...`
  - `m_text_content` (function, line 209) `static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,
                            ...`
  - `m_set_text` (function, line 219) `static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,
                          int ar...`
  - `m_get_title` (function, line 233) `static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,
                           int ...`
  - `m_set_title` (function, line 241) `static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,
                           int ...`
  - `m_create_element` (function, line 254) `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_append_child` (function, line 266) `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,
                            ...`
  - `m_move_children` (function, line 277) `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_take_template` (function, line 291) `static JSValue m_take_template(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_set_defined` (function, line 300) `static JSValue m_set_defined(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_clone_node` (function, line 308) `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_insert_before` (function, line 318) `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,
                           ...`
  - `m_remove_child` (function, line 330) `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,
                            ...`
  - `m_set_attribute` (function, line 339) `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
  - `m_remove_attribute` (function, line 355) `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,
                        ...`
  - `m_set_inner_html` (function, line 367) `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_get_inner_html` (function, line 383) `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_rect` (function, line 426) `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_computed` (function, line 449) `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_query_selector` (function, line 501) `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,
                          ...`
  - `m_sel_ok` (function, line 515) `static JSValue m_sel_ok(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
  - `m_query_selector_all` (function, line 528) `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,
                      ...`
  - `m_matches` (function, line 562) `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,
                         int argc...`
  - `m_closest` (function, line 574) `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,
                         int argc...`
  - `m_attr_names` (function, line 586) `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,
                            in...`
  - `jd_is_mutator` (function, line 657) `static int jd_is_mutator(const char *name)`
  - `jd_freeze_mutators` (function, line 663) `static int jd_freeze_mutators(JSContext *jsctx)`
  - `attrNames` (function, line 769) `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so
     * a missing '...`
  - `js_env` (function, line 1582) `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the
 * document shim (uses...`
  - `jd_install` (function, line 2033) `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)`
  - `jd_rebind` (function, line 2119) `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)`
  - `jd_flush_custom_elements` (function, line 2129) `void jd_flush_custom_elements(js_context *ctx)`
  - `fails` (function, line 2143) `* cap is reached or an allocation fails (caller stops), else 0. */
static int cb_append(char **bu...`
  - `jd_install_console` (function, line 2257) `jd_status jd_install_console(js_context *ctx, fb_buffer *log)`
  - `jd_set_cookies` (function, line 2294) `jd_status jd_set_cookies(js_context *ctx, const char *cookies)`
  - `jd_get_cookies` (function, line 2314) `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz)`
  - `jd_set_computed` (function, line 2337) `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)`
  - `jd_set_geometry` (function, line 2348) `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)`
  - `table` (function, line 697) `* a table (__dom.viewport() non-null);`
  - `scripts` (function, line 993) `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...`
  - `context` (function, line 1025) `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...`
  - `line` (function, line 1059) `* Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */ " var NLN=new WeakMap();`
  - `enough` (function, line 1173) `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...`
  - `ms` (function, line 1330) `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);`
  - `cancels` (function, line 1555) `* cancels (HTML 4.10.5.4 legacy pre-activation);`
  - `empty` (function, line 1574) `* inert: DOM interface constructors are empty (instanceof yields false, harmless);`
  - `geometry` (function, line 1576) `* constant geometry (zero real leak);`
  - `size` (function, line 1579) `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);`
  - `_GNU_SOURCE` (macro, line 10) `#define _GNU_SOURCE`
  - `JD_COMPUTED_VALUE_MAX` (macro, line 443) `#define JD_COMPUTED_VALUE_MAX`
  - `JD_QSA_INLINE` (macro, line 525) `#define JD_QSA_INLINE`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_adopt.h`, `include/js_cssom.h`, `include/js_doc_all.h`, `include/js_dom.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_url.h`, `include/sel_syntax.h`, `include/web_storage.h`, `src/js_custom_elements.h`, `src/js_dom_ext.h`, `src/js_dom_internal.h`, `src/js_location_internal.h`, `src/js_native_internal.h`

## src/js_dom_ext.c
- Layer: utility
- Language: c
- Symbols:
  - `id` (function, line 261) `* reddit and left hosts on a stale scope id (spec/js_dom.md 7k.1). */
    "  g.__shRoots=function()`
  - `registration` (function, line 590) `* registration (options, attributeFilter, subtree) and delivered in one microtask. An
 * observer...`
  - `run` (function, line 1463) `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
  - `order` (function, line 1478) `* run in insertion order (HTML's "list of scripts that will execute in order as soon as
 * possib...`
  - `focus` (function, line 1546) `* focus() did nothing and activeElement was always <body>. */
static const char JDX_FOCUS_SHIM[] ...`
  - `jdx_install` (function, line 1597) `int jdx_install(JSContext *ctx)`
  - `jd_install_repl_api` (function, line 1607) `jd_status jd_install_repl_api(js_context *ctx)`
  - `jd_set_repl_css` (function, line 1615) `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)`
  - `jd_install_geolocation` (function, line 1628) `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)`
  - `jd_install_indexeddb` (function, line 1647) `jd_status jd_install_indexeddb(js_context *ctx)`
  - `identity` (function, line 109) `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...`
  - `one` (function, line 243) `* cascade parses one (spec/js_dom.md 7k.1). A root with no <style> yet keeps its own id. */ " var...`
  - `cancels` (function, line 1105) `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);`
  - `__async` (function, line 1520) `* The written value lives in __async (js_reflect);`
- Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_ext.h`, `src/js_native_internal.h`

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
  - `FREEDOM_JS_DOM_INTERNAL_H` (macro, line 2) `#define FREEDOM_JS_DOM_INTERNAL_H`
- Depends on: `include/dom.h`, `include/js_dom.h`
- Imported by: `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`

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
  - `m_empty_array` (function, line 100) `static JSValue m_empty_array(JSContext *ctx, JSValueConst this_val,
                             ...`
  - `m_get_random_values` (function, line 118) `static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,
                       ...`
  - `m_random_uuid` (function, line 148) `static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,
                             ...`
  - `reject_named` (function, line 167) `static JSValue reject_named(JSContext *ctx, const char *name, const char *msg)`
  - `m_subtle_digest` (function, line 184) `static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,
                           ...`
  - `def_val` (function, line 237) `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)`
  - `def_str` (function, line 243) `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)`
  - `def_int` (function, line 247) `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)`
  - `def_fn` (function, line 251) `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,
                  JSCFuncti...`
  - `build_languages` (function, line 258) `static JSValue build_languages(JSContext *ctx, const char *langs)`
  - `m_captured` (function, line 293) `static JSValue m_captured(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
  ...`
  - `promote_to_getters` (function, line 301) `static int promote_to_getters(JSContext *ctx, JSValueConst vals, JSValueConst proto)`
  - `build_navigator` (function, line 326) `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,
        ...`
  - `build_screen` (function, line 419) `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)`
  - `build_crypto` (function, line 463) `static int build_crypto(JSContext *ctx, JSValueConst global)`
  - `build_perf_timing` (function, line 477) `static int build_perf_timing(JSContext *ctx, JSValueConst perf)`
  - `build_perf_navigation` (function, line 491) `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)`
  - `build_performance` (function, line 503) `static int build_performance(JSContext *ctx, JSValueConst global, int exact)`
  - `override_date_now` (function, line 535) `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)`
  - `make_readback` (function, line 579) `static JSValue make_readback(JSContext *ctx, uint64_t key)`
  - `build_readback_obj` (function, line 587) `static int build_readback_obj(JSContext *ctx, JSValueConst global,
                              ...`
  - `je_install` (function, line 600) `je_status je_install(js_context *ctx, int screen_w, int screen_h)`
  - `je_install_identity` (function, line 604) `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,
                      ...`
  - `je_install_identity_trusted` (function, line 609) `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,
              ...`
  - `je_install_canvas` (function, line 630) `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)`
  - `primitives` (function, line 6) `* the pure anti_fp primitives (one audited source of normalized constants);`
  - `_POSIX_C_SOURCE` (macro, line 17) `#define _POSIX_C_SOURCE`
  - `PERF_ORIGIN_EPOCH` (macro, line 461) `#define PERF_ORIGIN_EPOCH`
- Depends on: `include/anti_fp.h`, `include/js_crypto.h`, `include/js_env.h`, `include/js_sandbox.h`, `include/sha2.h`, `src/js_native_internal.h`

## src/js_event_model.c
- Layer: business_logic
- Language: c
- Symbols:
  - `jev_install` (function, line 158) `int jev_install(js_context *jc)`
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
  - `jd_fire_host_key` (function, line 138) `static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key...`
  - `jd_fire_event` (function, line 150) `int jd_fire_event(js_context *ctx, dom_node_id node_id,
                  const char *event_type,...`
  - `jd_focus_node` (function, line 187) `dom_node_id jd_focus_node(js_context *ctx)`
  - `jd_fire_mouse_event` (function, line 199) `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,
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
  - `jx_port_offer` (function, line 102) `int jx_port_offer(jx_port *p, uint16_t ext, char *name)`
  - `jx_port_push` (function, line 129) `int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len)`
  - `jx_port_take` (function, line 141) `size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap)`
  - `jx_msgs_free` (function, line 171) `void jx_msgs_free(jx_msg *m, size_t n)`
  - `jx_port_deliver` (function, line 176) `int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
- Depends on: `include/js_ext.h`

## src/js_fetch.c
- Doc: jd_pack_ptr: Carry the host fetch fn + its ctx as a function's closure data, each split into...
- Layer: utility
- Language: c
- Symbols:
  - `jd_pack_ptr` (function, line 29) `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)`
  - `jd_unpack_ptr` (function, line 34) `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)`
  - `jd_reply_object` (function, line 44) `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,
           ...`
  - `jd_body_arg` (function, line 71) `static const char *jd_body_arg(JSContext *ctx, JSValueConst v, size_t *len, const char **owned)`
  - `m_host_fetch` (function, line 83) `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,
                            in...`
  - `m_host_fetch_async` (function, line 114) `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,
                        ...`
  - `jd_install_xhr` (function, line 373) `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)`
  - `jd_net_deliver` (function, line 377) `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...`
  - `jd_install_xhr_ex` (function, line 400) `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,
                   ...`
  - `send` (function, line 137) `* callbacks fire right after send();`
  - `task` (function, line 349) `* current task (the page never waits on it);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`


Next: [KB_src_p8.md](KB_src_p8.md)
