# API (page 11 of 16)
Previous: [API_p10.md](API_p10.md)

## src/import_map.c
Depends on: `include/import_map.h`
- `ws` (function) `src/import_map.c:39` `static void ws(jr *r)`
- `eat` (function) `src/import_map.c:44` `static int eat(jr *r, char c)`
- `hex4` (function) `src/import_map.c:50` `static int hex4(const char *s, uint32_t *out)`
- `put_utf8` (function) `src/import_map.c:64` `static size_t put_utf8(char *o, uint32_t cp)`
- `str` (function) `src/import_map.c:78` `static char *str(jr *r)` -- A JSON string into an owned UTF-8 buffer (escapes decoded; a lone surrogate or a * raw control character is malformed).
- `skip` (function) `src/import_map.c:128` `static void skip(jr *r, int depth)` -- } n += put_utf8(o + n, cp);   /* <= the 6/12 escape bytes it replaces break; } default: goto fail; } } fail...
- `url_like` (function) `src/import_map.c:156` `static int url_like(const char *s)`
- `dup_s` (function) `src/import_map.c:168` `static char *dup_s(const char *s)`
- `clear` (function) `src/import_map.c:175` `static void clear(im_map *m)`
- `add` (function) `src/import_map.c:185` `static int add(im_map *m, int scope, const char *key, const char *addr, const char *doc_url,
    ...` -- if (d != NULL) memcpy(d, s, n + 1); return d; } static void clear(im_map *m) { for (size_t i = 0; i < m->n; ++i) {...
- `specifier_map` (function) `src/import_map.c:209` `static void specifier_map(jr *r, im_map *m, int scope, const char *doc_url,
                     ...` -- if (m->n == m->cap) { size_t nc = m->cap ? m->cap * 2 : 16; im_entry *g = (im_entry *)realloc(m->e, nc * sizeof *g)...
- `im_parse` (function) `src/import_map.c:225` `im_map *im_parse(const char *json, size_t len, const char *doc_url, im_url_fn resolve, void *ctx)`
- `match` (function) `src/import_map.c:272` `static int match(const im_map *m, int scope, const char *key, char *out, size_t outsz)` -- WHATWG "resolve an imports match" within one specifier map (scope).
- `im_resolve` (function) `src/import_map.c:301` `int im_resolve(const im_map *m, const char *base, const char *specifier,
               im_url_fn...`
- `im_count` (function) `src/import_map.c:339` `size_t im_count(const im_map *m)`
- `im_free` (function) `src/import_map.c:343` `void im_free(im_map *m)`

## src/input_queue.c
Depends on: `include/input_queue.h`
- `iq_item_init` (function) `src/input_queue.c:9` `void iq_item_init(iq_item *it, iq_kind kind, int node)`
- `iq_item_free` (function) `src/input_queue.c:16` `void iq_item_free(iq_item *it)`
- `at` (function) `src/input_queue.c:24` `static iq_item *at(const iq_queue *q, size_t i)`
- `is_motion` (function) `src/input_queue.c:27` `static int is_motion(const iq_item *it)` -- it->submit_node = -1; } void iq_item_free(iq_item *it) { if (it == NULL) return; free(it->value); free(it->href)...
- `is_type` (function) `src/input_queue.c:32` `static int is_type(const iq_item *it, const char *type)`
- `drop_tail` (function) `src/input_queue.c:36` `static void drop_tail(iq_queue *q)`
- `coalesce` (function) `src/input_queue.c:44` `static int coalesce(iq_queue *q, const iq_item *it)` -- } static int is_type(const iq_item *it, const char *type) { return it->kind == IQ_MOUSE && strcmp(it->type, type) ==...
- `iq_push` (function) `src/input_queue.c:62` `int iq_push(iq_queue *q, iq_item *it)`
- `iq_pop` (function) `src/input_queue.c:78` `int iq_pop(iq_queue *q, iq_item *out)`
- `iq_has_text` (function) `src/input_queue.c:88` `int iq_has_text(const iq_queue *q, int node)`
- `iq_take_key` (function) `src/input_queue.c:94` `unsigned iq_take_key(iq_queue *q)`
- `iq_clear` (function) `src/input_queue.c:104` `void iq_clear(iq_queue *q)`

## src/interp.c
Depends on: `include/interp.h`
- `sample_bezier_x` (function) `src/interp.c:18` `static double sample_bezier_x(double t, double cx1, double cx2)`
- `sample_bezier_dx` (function) `src/interp.c:23` `static double sample_bezier_dx(double t, double cx1, double cx2)`
- `sample_bezier_y` (function) `src/interp.c:29` `static double sample_bezier_y(double t, double cy1, double cy2)`
- `solve_bezier_t` (function) `src/interp.c:35` `static double solve_bezier_t(double x, double cx1, double cx2)` -- } static double sample_bezier_dx(double t, double cx1, double cx2) { return 3.0 * cx1 * (1.0 - 4.0 * t + 3.0 * t *...
- `ip_ease` (function) `src/interp.c:55` `double ip_ease(double t, const ip_ease_fn *fn)`
- `ip_ease` (function) `src/interp.c:64` `case IP_EASE_EASE:
        return ip_ease(t, &(ip_ease_fn)`
- `ip_ease` (function) `src/interp.c:70` `case IP_EASE_EASE_IN:
        return ip_ease(t, &(ip_ease_fn)`
- `ip_ease` (function) `src/interp.c:76` `case IP_EASE_EASE_OUT:
        return ip_ease(t, &(ip_ease_fn)`
- `ip_ease` (function) `src/interp.c:82` `case IP_EASE_EASE_IN_OUT:
        return ip_ease(t, &(ip_ease_fn)`
- `ip_lerp` (function) `src/interp.c:134` `double ip_lerp(double a, double b, double t)`
- `ip_lerp_color` (function) `src/interp.c:139` `uint32_t ip_lerp_color(uint32_t c1, uint32_t c2, double t)`
- `ip_interp` (function) `src/interp.c:162` `double ip_interp(ip_val_kind kind, double a, double b, double t)`
- `ip_kf_interp` (function) `src/interp.c:175` `double ip_kf_interp(ip_val_kind val_kind, const ip_keyframe *kf,
                    int n_kf, do...`
- `ip_anim_init` (function) `src/interp.c:196` `void ip_anim_init(ip_anim *a, ip_val_kind vk, const ip_ease_fn *ease,
                  const ip_...`
- `anim_effective_dir_for` (function) `src/interp.c:222` `static int anim_effective_dir_for(const ip_anim *a, int iter)`
- `anim_effective_dir` (function) `src/interp.c:232` `static int anim_effective_dir(const ip_anim *a)`
- `ip_anim_tick` (function) `src/interp.c:236` `int ip_anim_tick(ip_anim *a, double dt_ms)`
- `ip_anim_current` (function) `src/interp.c:282` `double ip_anim_current(const ip_anim *a)`
- `ip_anim_done` (function) `src/interp.c:320` `int ip_anim_done(const ip_anim *a)`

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
- `jc_install` (function) `src/js_canvas.c:823` `jd_status jc_install(js_context *ctx, int load_images)`
- `state_from` (function) `src/js_canvas.c:863` `static jc_state *state_from(js_context *ctx)`
- `jc_take_dirty` (function) `src/js_canvas.c:874` `int jc_take_dirty(js_context *ctx)`
- `jc_canvas_pixels` (function) `src/js_canvas.c:882` `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h)`

## src/js_custom_elements.c
Depends on: `src/js_custom_elements.h`, `src/js_native_internal.h`
- `jdce_install` (function) `src/js_custom_elements.c:200` `int jdce_install(JSContext *ctx)`

## src/js_custom_elements.h
Imported by: `src/js_custom_elements.c`, `src/js_dom.c`
- `jdce_install` (function) `src/js_custom_elements.h:9` `int jdce_install(JSContext *ctx);`

## src/js_dom.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_intl.h`, `include/js_sandbox.h`, `include/web_storage.h`, `src/js_custom_elements.h`, `src/js_dom_ext.h`, `src/js_dom_internal.h`, `src/js_location_internal.h`, `src/js_native_internal.h`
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
- `m_move_children` (function) `src/js_dom.c:275` `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- dom.moveChildren(src, parent, where, ref|null): every child node of src (text * included) into parent at where (0...
- `m_clone_node` (function) `src/js_dom.c:289` `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {...
- `m_insert_before` (function) `src/js_dom.c:299` `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,
                           ...` -- return JS_NewBool(ctx, dom_move_children(jd_idx(ctx), src, parent, (dom_place)where, ref) == DOM_OK); } /*...
- `m_remove_child` (function) `src/js_dom.c:311` `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_set_attribute` (function) `src/js_dom.c:320` `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
- `m_remove_attribute` (function) `src/js_dom.c:336` `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,
                        ...`
- `m_set_inner_html` (function) `src/js_dom.c:348` `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_get_inner_html` (function) `src/js_dom.c:364` `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...` -- innerHTML getter (2026-07-11): serializes the node's children (bounded in dom.c; * over-cap or invalid handle yields...
- `m_rect` (function) `src/js_dom.c:399` `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- dom.rect(h): [x, y, w, h] of h in document coordinates from the installed * layout geometry, or null (no table, or...
- `m_computed` (function) `src/js_dom.c:420` `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- dom.computed(h, prop): the cascade's computed value of `prop` (kebab-case) for h as a string, "" for an unknown...
- `m_query_selector` (function) `src/js_dom.c:465` `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,
                          ...` -- return a; } /* --- install --- typedef struct jd_method { const char *name; JSCFunction *fn; int          nargs; }...
- `m_query_selector_all` (function) `src/js_dom.c:480` `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,
                      ...` -- int argc, JSValueConst *argv) { (void)this_val; (void)argc; dom_node_id root; if (jd_handle(ctx, argv[0], &root) <...
- `m_matches` (function) `src/js_dom.c:514` `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,
                         int argc...`
- `m_closest` (function) `src/js_dom.c:526` `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,
                         int argc...`
- `m_attr_names` (function) `src/js_dom.c:538` `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,
                            in...`
- `jd_is_mutator` (function) `src/js_dom.c:605` `static int jd_is_mutator(const char *name)`
- `jd_freeze_mutators` (function) `src/js_dom.c:611` `static int jd_freeze_mutators(JSContext *jsctx)`
- `table` (function) `src/js_dom.c:645` `* a table (dom.viewport() non-null);`
- `attrNames` (function) `src/js_dom.c:697` `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so
     * a missing '...`
- `scripts` (function) `src/js_dom.c:938` `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...`
- `context` (function) `src/js_dom.c:975` `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...`
- `enough` (function) `src/js_dom.c:1113` `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...`
- `ms` (function) `src/js_dom.c:1260` `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);`
- `empty` (function) `src/js_dom.c:1471` `* inert: DOM interface constructors are empty (instanceof yields false, harmless);`
- `geometry` (function) `src/js_dom.c:1473` `* constant geometry (zero real leak);`
- `size` (function) `src/js_dom.c:1476` `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);`
- `js_env` (function) `src/js_dom.c:1479` `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the
 * document shim (uses...`
- `jd_install` (function) `src/js_dom.c:2047` `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)`
- `jd_rebind` (function) `src/js_dom.c:2131` `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)`
- `jd_flush_custom_elements` (function) `src/js_dom.c:2141` `void jd_flush_custom_elements(js_context *ctx)`
- `fails` (function) `src/js_dom.c:2155` `* cap is reached or an allocation fails (caller stops), else 0. */
static int cb_append(char **bu...`
- `jd_install_console` (function) `src/js_dom.c:2269` `jd_status jd_install_console(js_context *ctx, fb_buffer *log)`
- `jd_set_cookies` (function) `src/js_dom.c:2306` `jd_status jd_set_cookies(js_context *ctx, const char *cookies)`
- `jd_get_cookies` (function) `src/js_dom.c:2326` `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz)`
- `jd_set_computed` (function) `src/js_dom.c:2349` `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)`
- `jd_set_geometry` (function) `src/js_dom.c:2360` `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)`

## src/js_dom_ext.c
Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_ext.h`, `src/js_native_internal.h`
- `identity` (function) `src/js_dom_ext.c:109` `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...`
- `registration` (function) `src/js_dom_ext.c:518` `* registration (options, attributeFilter, subtree) and delivered in one microtask. An
 * observer...`
- `cancels` (function) `src/js_dom_ext.c:1051` `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);`
- `run` (function) `src/js_dom_ext.c:1400` `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
- `order` (function) `src/js_dom_ext.c:1415` `* run in insertion order (HTML's "list of scripts that will execute in order as soon as
 * possib...`
- `focus` (function) `src/js_dom_ext.c:1485` `* focus() did nothing and activeElement was always <body>. */
static const char JDX_FOCUS_SHIM[] ...`
- `jdx_install` (function) `src/js_dom_ext.c:1516` `int jdx_install(JSContext *ctx)`
- `jd_install_repl_api` (function) `src/js_dom_ext.c:1526` `jd_status jd_install_repl_api(js_context *ctx)`
- `jd_set_repl_css` (function) `src/js_dom_ext.c:1534` `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)`
- `jd_install_geolocation` (function) `src/js_dom_ext.c:1547` `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)`
- `jd_install_indexeddb` (function) `src/js_dom_ext.c:1566` `jd_status jd_install_indexeddb(js_context *ctx)`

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
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `try_create_iframe_from_script` (function) `src/js_embed.c:87` `static int try_create_iframe_from_script(dom_index *idx,
                                        ...` -- Scans an inline script body for `video[N]` or `video_data` assignment and extracts the first usable iframe src.
- `jd_video_from_scripts` (function) `src/js_embed.c:204` `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts,
                   ...`
- `jd_inject_video_shim` (function) `src/js_embed.c:243` `jd_status jd_inject_video_shim(js_context *ctx)`
- `scan_video_url` (function) `src/js_embed.c:257` `static int scan_video_url(const char *body, size_t blen,
                           char *out, si...` -- Scans a body buffer for `.m3u8` (HLS) or `.mp4` (progressive) video URLs.
- `jd_process_iframes` (function) `src/js_embed.c:295` `void jd_process_iframes(js_context *ctx, dom_index *idx,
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
- `build_screen` (function) `src/js_env.c:424` `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)`
- `build_crypto` (function) `src/js_env.c:468` `static int build_crypto(JSContext *ctx, JSValueConst global)`
- `build_perf_timing` (function) `src/js_env.c:496` `static int build_perf_timing(JSContext *ctx, JSValueConst perf)`
- `build_perf_navigation` (function) `src/js_env.c:510` `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)`
- `build_performance` (function) `src/js_env.c:522` `static int build_performance(JSContext *ctx, JSValueConst global, int exact)`
- `override_date_now` (function) `src/js_env.c:554` `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)` -- Replaces the built-in Date.now with the coarsened version, non-writable and * non-configurable so a script cannot...
- `make_readback` (function) `src/js_env.c:598` `static JSValue make_readback(JSContext *ctx, uint64_t key)`
- `build_readback_obj` (function) `src/js_env.c:606` `static int build_readback_obj(JSContext *ctx, JSValueConst global,
                              ...`
- `je_install` (function) `src/js_env.c:619` `je_status je_install(js_context *ctx, int screen_w, int screen_h)`
- `je_install_identity` (function) `src/js_env.c:623` `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,
                      ...`
- `je_install_identity_trusted` (function) `src/js_env.c:628` `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,
              ...`
- `je_install_canvas` (function) `src/js_env.c:649` `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)`

## src/js_events.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `jd_click_state_new` (function) `src/js_events.c:30` `jd_click_state *jd_click_state_new(void)`
- `jd_click_state_free` (function) `src/js_events.c:35` `void jd_click_state_free(jd_click_state *s)`
- `jd_install_events` (function) `src/js_events.c:39` `jd_status jd_install_events(js_context *ctx, jd_click_state *state)`
- `jd_eval_default_action` (function) `src/js_events.c:53` `static int jd_eval_default_action(JSContext *jsctx, const char *src, size_t n,
                  ...` -- Runs one engine event-dispatch expression and maps its result to the C contract: 1 = default action proceeds, 0 = a...
- `jd_fire_click` (function) `src/js_events.c:67` `int jd_fire_click(js_context *ctx, dom_node_id node_id)`
- `jd_fire_click_at` (function) `src/js_events.c:71` `int jd_fire_click_at(js_context *ctx, dom_node_id node_id, int client_x, int client_y)`
- `jd_fire_submit` (function) `src/js_events.c:85` `int jd_fire_submit(js_context *ctx, dom_node_id form_node_id)` -- Fires the submit event for form_node_id.
- `jd_escape_js_str` (function) `src/js_events.c:98` `static size_t jd_escape_js_str(const char *src, char *dst, size_t dstsz)` -- Escapes a string for safe interpolation into JS double-quoted string literal: replaces backslash with \\ and...
- `jd_fire_event` (function) `src/js_events.c:155` `int jd_fire_event(js_context *ctx, dom_node_id node_id,
                  const char *event_type,...`
- `jd_fire_mouse_event` (function) `src/js_events.c:204` `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,
                        const char ...`

## src/js_fetch.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `jd_pack_ptr` (function) `src/js_fetch.c:29` `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)` -- Carry the host fetch fn + its ctx as a function's closure data, each split into 32-bit halves (no assumption about...
- `jd_unpack_ptr` (function) `src/js_fetch.c:34` `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)`
- `jd_reply_object` (function) `src/js_fetch.c:44` `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,
           ...` -- The object the shim sees for one reply (shared by the synchronous host call and the deferred * delivery).
- `m_host_fetch` (function) `src/js_fetch.c:74` `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,
                            in...` -- __hostFetch(method, url, body) -> { status, body, contentType }.
- `m_host_fetch_async` (function) `src/js_fetch.c:105` `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,
                        ...` -- __hostFetchAsync(method, url, body, headers) -> bool: queues the request with the host and * returns at once; the...
- `send` (function) `src/js_fetch.c:128` `* callbacks fire right after send();`
- `task` (function) `src/js_fetch.c:312` `* current task (the page never waits on it);`
- `jd_install_xhr` (function) `src/js_fetch.c:336` `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)`
- `jd_net_deliver` (function) `src/js_fetch.c:340` `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...`
- `jd_install_xhr_ex` (function) `src/js_fetch.c:363` `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,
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

## src/js_intl.c
Depends on: `include/js_intl.h`
- `ji_install` (function) `src/js_intl.c:423` `int ji_install(js_context *ctx)`

## src/js_location.c
Depends on: `include/js_dom.h`, `include/url.h`, `src/js_location_internal.h`, `src/js_native_internal.h`
- `jd_lp_set` (function) `src/js_location.c:25` `static void jd_lp_set(JSContext *ctx, JSValue obj, const char *name,
                      const ...` -- Defines a string property on the __locParts data object from a (ptr,len) span. * The span is copied into an engine...
- `jl_m_hist_target` (function) `src/js_location.c:36` `JSValue jl_m_hist_target(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- dom.histTarget(base, ref): the same-origin target of history.pushState/replaceState (url_history_target) as a...
- `jd_set_location` (function) `src/js_location.c:160` `jd_status jd_set_location(js_context *ctx, const char *href, const url_parts *parts)`
- `jd_take_nav_request` (function) `src/js_location.c:194` `int jd_take_nav_request(js_context *ctx, char *buf, size_t bufsz, int *replace)`
- `numbers` (function) `src/js_location.c:233` `* numbers (never as source);`
- `jd_take_scroll` (function) `src/js_location.c:237` `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])`
- `jd_take_history` (function) `src/js_location.c:272` `char *jd_take_history(js_context *ctx, int *go)`
- `jd_frag_push` (function) `src/js_location.c:303` `int jd_frag_push(js_context *ctx, const char *url, int replace)`
- `jd_pop_state` (function) `src/js_location.c:327` `int jd_pop_state(js_context *ctx, int index)`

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
Depends on: `include/css.h`, `include/js_native.h`, `src/js_native_internal.h`
- `jn_class_id` (function) `src/js_native.c:15` `JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)`
- `jn_host_eval` (function) `src/js_native.c:25` `JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)`
- `jn_css_ok` (function) `src/js_native.c:35` `static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv)` -- __cssOk(decl): 1 when the cascade keeps `decl` ("prop: value") whole.
- `jn_seal` (function) `src/js_native.c:175` `int jn_seal(js_context *ctx)`

## src/js_native_internal.h
Imported by: `src/js_canvas.c`, `src/js_custom_elements.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/js_media.c`, `src/js_native.c`, `src/js_trusted.c`, `src/js_wasm.c`
- `js_host_slot` (function) `src/js_native_internal.h:21` `JSValue *js_host_slot(struct js_context *ctx);`

## src/js_policy.c
Depends on: `include/js_policy.h`
- `eq_ci` (function) `src/js_policy.c:12` `static int eq_ci(const char *a, const char *b)` -- js_policy — implementation: pure per-host JavaScript policy decision.
- `jsp_enabled` (function) `src/js_policy.c:22` `bool jsp_enabled(jsp_mode mode, int host_allowlisted)`
- `jsp_trusted` (function) `src/js_policy.c:31` `bool jsp_trusted(bool js_enabled, int host_allowlisted)`
- `jsp_present_trusted` (function) `src/js_policy.c:35` `bool jsp_present_trusted(int host_allowlisted)`
- `jsp_mode_from_str` (function) `src/js_policy.c:39` `jsp_mode jsp_mode_from_str(const char *s)`
- `jsp_mode_str` (function) `src/js_policy.c:51` `const char *jsp_mode_str(jsp_mode mode)`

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
- `undefined` (function) `src/js_sandbox.c:521` `* yields undefined (or a getter throws), in which case we leave it unknown. */ JSValue st = JS_GetPropertyStr(ctx...`
- `js_stack_limit_for` (function) `src/js_sandbox.c:548` `size_t js_stack_limit_for(size_t soft_stack)`
- `process_soft_stack` (function) `src/js_sandbox.c:559` `static size_t process_soft_stack(void)`
- `js_prime_stack_limit` (function) `src/js_sandbox.c:569` `void js_prime_stack_limit(void)`
- `js_limits_default` (function) `src/js_sandbox.c:571` `js_limits js_limits_default(void)`
- `limits_resolve` (function) `src/js_sandbox.c:580` `static js_limits limits_resolve(const js_limits *lim)`
- `js_validate_source` (function) `src/js_sandbox.c:589` `js_status js_validate_source(const char *src, size_t len, const js_limits *lim)`
- `js_context_new` (function) `src/js_sandbox.c:600` `js_status js_context_new(const js_limits *lim, js_context **out)`
- `js_context_free` (function) `src/js_sandbox.c:641` `void js_context_free(js_context *ctx)`
- `deadline_in` (function) `src/js_sandbox.c:654` `static struct timespec deadline_in(uint64_t ms)`
- `arm_deadline` (function) `src/js_sandbox.c:666` `static void arm_deadline(js_context *ctx, uint64_t budget_ms)`
- `js_task_begin` (function) `src/js_sandbox.c:672` `void js_task_begin(js_context *ctx)`
- `disarm_deadline` (function) `src/js_sandbox.c:681` `static void disarm_deadline(js_context *ctx)` -- ctx->deadline = deadline_in(budget_ms); ctx->interrupted = 0; ctx->has_deadline = 1; } void js_task_begin(js_context...
- `js_set_time_budget` (function) `src/js_sandbox.c:690` `void js_set_time_budget(js_context *ctx, uint64_t budget_ms)`
- `js_eval` (function) `src/js_sandbox.c:695` `js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res)`
- `js_eval_named` (function) `src/js_sandbox.c:699` `js_status js_eval_named(js_context *ctx, const char *src, size_t len,
                        con...`
- `js_pump_jobs` (function) `src/js_sandbox.c:782` `int js_pump_jobs(js_context *ctx, int max_jobs)`
- `js_eval_once` (function) `src/js_sandbox.c:801` `js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res)`
- `js_result_free` (function) `src/js_sandbox.c:814` `void js_result_free(js_result *res)`
- `js_set_current_script` (function) `src/js_sandbox.c:842` `void js_set_current_script(js_context *ctx, const char *src, const char *type)`
- `js_context_raw` (function) `src/js_sandbox.c:878` `void *js_context_raw(js_context *ctx)`
- `mod_set_meta` (function) `src/js_sandbox.c:910` `static void mod_set_meta(JSContext *jc, JSValueConst compiled, const char *url)` -- size_t cap = nlen + JS_MODULE_URL_MAX; char *out = (char *)calloc(cap, 1); if (out == NULL) {...
- `mod_loader` (function) `src/js_sandbox.c:919` `static JSModuleDef *mod_loader(JSContext *jc, const char *name, void *opaque)` -- free(out); return r; } /* Sets import.meta.url of a compiled module to its absolute URL. static void...
- `mod_normalize` (function) `src/js_sandbox.c:955` `static char *mod_normalize(JSContext *jc, const char *base, const char *name, void *opaque);`
- `js_set_module_host` (function) `src/js_sandbox.c:958` `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,
                        js...`
- `mod_fail` (function) `src/js_sandbox.c:973` `static js_status mod_fail(js_context *ctx, js_result *res, JSValue reason, int use_reason,
      ...` -- Fills res from the pending exception (or the given rejection value, which is * thrown first so the one capture path...
- `js_eval_module` (function) `src/js_sandbox.c:988` `js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,
        ...`
- `realm_of` (function) `src/js_sandbox.c:1055` `static JSContext *realm_of(js_context *c, JSValueConst g)` -- The owning js_context rides in each native's closure data, split into 32-bit * halves (no assumption about JS number...
- `throw_named` (function) `src/js_sandbox.c:1068` `static JSValue throw_named(JSContext *ctx, const char *name, const char *msg)`
- `m_realm_new` (function) `src/js_sandbox.c:1078` `static JSValue m_realm_new(JSContext *ctx, JSValueConst this_val, int argc,
                     ...`
- `m_realm_eval` (function) `src/js_sandbox.c:1092` `static JSValue m_realm_eval(JSContext *ctx, JSValueConst this_val, int argc,
                    ...` -- __realmEval(global, code, name): a classic script in that realm.
- `m_realm_clone` (function) `src/js_sandbox.c:1128` `static JSValue m_realm_clone(JSContext *ctx, JSValueConst this_val, int argc,
                   ...` -- __realmClone(value, global): structured copy into global's realm through the * serializer WITHOUT bytecode -- a...
- `js_install_realms` (function) `src/js_sandbox.c:1150` `js_status js_install_realms(js_context *ctx)`

## src/js_trusted.c
Depends on: `include/js_trusted.h`, `include/web_storage.h`, `src/js_native_internal.h`
- `jt_enable_open` (function) `src/js_trusted.c:45` `jd_status jt_enable_open(js_context *ctx)`
- `jt_enable_observers` (function) `src/js_trusted.c:125` `jd_status jt_enable_observers(js_context *ctx)`
- `jt_geometry_changed` (function) `src/js_trusted.c:138` `jd_status jt_geometry_changed(js_context *ctx)`
- `jt_enable_windows` (function) `src/js_trusted.c:207` `jd_status jt_enable_windows(js_context *ctx, int has_opener)`
- `jt_take_opens` (function) `src/js_trusted.c:231` `char *jt_take_opens(js_context *ctx)`
- `jt_enable_ws` (function) `src/js_trusted.c:308` `jd_status jt_enable_ws(js_context *ctx)`
- `jt_ws_ops_free` (function) `src/js_trusted.c:319` `void jt_ws_ops_free(jt_ws_op *ops, size_t n)`
- `hex_nibble` (function) `src/js_trusted.c:324` `static int hex_nibble(char c)`
- `ws_payload` (function) `src/js_trusted.c:331` `static char *ws_payload(int kind, const char *s, size_t n, size_t *out_len)` -- } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for (size_t i = 0; i < n; ++i) {...
- `jt_take_ws` (function) `src/js_trusted.c:355` `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)`
- `jt_ws_event` (function) `src/js_trusted.c:406` `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)`
- `jt_enable_frames` (function) `src/js_trusted.c:552` `jd_status jt_enable_frames(js_context *ctx, int frame_id)`
- `jt_seed_pair` (function) `src/js_trusted.c:598` `static void jt_seed_pair(void *vctx, const char *k, size_t kl, const char *v, size_t vl)`
- `jt_enable_storage` (function) `src/js_trusted.c:608` `jd_status jt_enable_storage(js_context *ctx, const char *blob, size_t len)`
- `jt_take_storage` (function) `src/js_trusted.c:628` `int jt_take_storage(js_context *ctx, char **out, size_t *len)`
- `explicitly` (function) `src/js_trusted.c:676` `* explicitly (no window, no document). Delivery is always a timer task. */
static const char JT_W...`
- `jt_enable_worker` (function) `src/js_trusted.c:757` `jd_status jt_enable_worker(js_context *ctx)`


Next: [API_p12.md](API_p12.md)
