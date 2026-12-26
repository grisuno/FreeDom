# Symbols (page 22 of 41)
Previous: [SYMBOLS_p21.md](SYMBOLS_p21.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `img_fit` | function | `src/image_decode.c:76` | `void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h,              double *out_w, do...` |
| `img_format_name` | function | `src/image_decode.c:576` | `const char *img_format_name(img_format f)` |
| `img_pixels_free` | function | `src/image_decode.c:567` | `void img_pixels_free(img_pixels *p)` |
| `img_png_dimensions` | function | `src/image_decode.c:57` | `img_status img_png_dimensions(const uint8_t *bytes, size_t len,                               uin...` |
| `jpeg_err_ctx` | struct | `src/image_decode.c:154` | `` |
| `jpeg_error_longjmp` | function | `src/image_decode.c:159` | `static void jpeg_error_longjmp(j_common_ptr cinfo)` |
| `jpeg_silence` | function | `src/image_decode.c:165` | `static void jpeg_silence(j_common_ptr cinfo)` |
| `premultiply` | function | `src/image_decode.c:90` | `static void premultiply(uint8_t *data, size_t pixels)` |
| `read_be32` | function | `src/image_decode.c:52` | `static uint32_t read_be32(const uint8_t *p)` |
| `_GNU_SOURCE` | macro | `src/image_loader.c:4` | `#define _GNU_SOURCE` |
| `decode` | function | `src/image_loader.c:73` | `static void decode(il_loader *l, const char *href, const char *body, size_t len, tab_image *out)` |
| `destroy` | function | `src/image_loader.c:65` | `static void destroy(il_loader *l)` |
| `il_close` | function | `src/image_loader.c:157` | `void il_close(il_loader *l)` |
| `il_loader` | struct | `src/image_loader.c:23` | `` |
| `il_new` | function | `src/image_loader.c:48` | `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd)` |
| `il_req` | struct | `src/image_loader.c:17` | `` |
| `il_request` | function | `src/image_loader.c:128` | `int il_request(il_loader *l, const char *href, const char *data)` |
| `il_result_free` | function | `src/image_loader.c:39` | `void il_result_free(il_result *r)` |
| `il_uid` | function | `src/image_loader.c:46` | `uint64_t il_uid(const il_loader *l)` |
| `serve` | function | `src/image_loader.c:88` | `static void serve(il_loader *l, char *href, char *data)` |
| `thread_main` | function | `src/image_loader.c:108` | `static void *thread_main(void *arg)` |
| `_POSIX_C_SOURCE` | macro | `src/img_memo.c:4` | `#define _POSIX_C_SOURCE` |
| `drop` | function | `src/img_memo.c:38` | `static void drop(imc_cache *c, size_t i)` |
| `evict_lru` | function | `src/img_memo.c:74` | `static void evict_lru(imc_cache *c)` |
| `find` | function | `src/img_memo.c:58` | `static long find(const imc_cache *c, const char *key)` |
| `imc_bytes` | function | `src/img_memo.c:103` | `size_t imc_bytes(const imc_cache *c)` |
| `imc_cache` | struct | `src/img_memo.c:19` | `` |
| `imc_clear` | function | `src/img_memo.c:46` | `void imc_clear(imc_cache *c)` |
| `imc_count` | function | `src/img_memo.c:102` | `size_t imc_count(const imc_cache *c)` |
| `imc_entry` | struct | `src/img_memo.c:11` | `` |
| `imc_free` | function | `src/img_memo.c:51` | `void imc_free(imc_cache *c)` |
| `imc_get` | function | `src/img_memo.c:64` | `void *imc_get(imc_cache *c, const char *key, int *w, int *h)` |
| `imc_new` | function | `src/img_memo.c:26` | `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn)` |
| `imc_put` | function | `src/img_memo.c:81` | `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes)` |
| `IM_MAX_DEPTH` | macro | `src/import_map.c:16` | `#define IM_MAX_DEPTH` |
| `IM_URL_MAX` | macro | `src/import_map.c:17` | `#define IM_URL_MAX` |
| `add` | function | `src/import_map.c:185` | `static int add(im_map *m, int scope, const char *key, const char *addr, const char *doc_url,     ...` |
| `clear` | function | `src/import_map.c:175` | `static void clear(im_map *m)` |
| `dup_s` | function | `src/import_map.c:168` | `static char *dup_s(const char *s)` |
| `eat` | function | `src/import_map.c:44` | `static int eat(jr *r, char c)` |
| `hex4` | function | `src/import_map.c:50` | `static int hex4(const char *s, uint32_t *out)` |
| `im_count` | function | `src/import_map.c:339` | `size_t im_count(const im_map *m)` |
| `im_entry` | struct | `src/import_map.c:19` | `` |
| `im_free` | function | `src/import_map.c:343` | `void im_free(im_map *m)` |
| `im_map` | struct | `src/import_map.c:25` | `` |
| `im_parse` | function | `src/import_map.c:225` | `im_map *im_parse(const char *json, size_t len, const char *doc_url, im_url_fn resolve, void *ctx)` |
| `im_resolve` | function | `src/import_map.c:301` | `int im_resolve(const im_map *m, const char *base, const char *specifier,                im_url_fn...` |
| `jr` | struct | `src/import_map.c:34` | `` |
| `match` | function | `src/import_map.c:272` | `static int match(const im_map *m, int scope, const char *key, char *out, size_t outsz)` |
| `put_utf8` | function | `src/import_map.c:64` | `static size_t put_utf8(char *o, uint32_t cp)` |
| `scope` | type_alias | `src/import_map.c:18` | `typedef struct im_entry { int scope;` |
| `skip` | function | `src/import_map.c:128` | `static void skip(jr *r, int depth)` |
| `specifier_map` | function | `src/import_map.c:209` | `static void specifier_map(jr *r, im_map *m, int scope, const char *doc_url,                      ...` |
| `str` | function | `src/import_map.c:78` | `static char *str(jr *r)` |
| `url_like` | function | `src/import_map.c:156` | `static int url_like(const char *s)` |
| `ws` | function | `src/import_map.c:39` | `static void ws(jr *r)` |
| `finite_or_zero` | function | `src/inner_scroll.c:7` | `static double finite_or_zero(double v)` |
| `isc_can_move` | function | `src/inner_scroll.c:39` | `int isc_can_move(double top, double max, double delta)` |
| `isc_clamp` | function | `src/inner_scroll.c:34` | `double isc_clamp(double top, double max)` |
| `isc_clear` | function | `src/inner_scroll.c:9` | `void isc_clear(isc_table *t)` |
| `isc_from_thumb` | function | `src/inner_scroll.c:55` | `double isc_from_thumb(double track_h, double thumb_h, double max, double y)` |
| `isc_get` | function | `src/inner_scroll.c:13` | `double isc_get(const isc_table *t, uint32_t node)` |
| `isc_set` | function | `src/inner_scroll.c:20` | `void isc_set(isc_table *t, uint32_t node, double top)` |
| `isc_stick` | function | `src/inner_scroll.c:61` | `double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top,    ...` |
| `isc_thumb` | function | `src/inner_scroll.c:44` | `int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h)` |
| `at` | function | `src/input_queue.c:24` | `static iq_item *at(const iq_queue *q, size_t i)` |
| `coalesce` | function | `src/input_queue.c:45` | `static int coalesce(iq_queue *q, const iq_item *it)` |
| `drop_tail` | function | `src/input_queue.c:37` | `static void drop_tail(iq_queue *q)` |
| `iq_clear` | function | `src/input_queue.c:132` | `void iq_clear(iq_queue *q)` |
| `iq_has_text` | function | `src/input_queue.c:102` | `int iq_has_text(const iq_queue *q, int node)` |
| `iq_hold` | function | `src/input_queue.c:118` | `void iq_hold(iq_queue *q)` |
| `iq_item_free` | function | `src/input_queue.c:16` | `void iq_item_free(iq_item *it)` |
| `iq_item_init` | function | `src/input_queue.c:9` | `void iq_item_init(iq_item *it, iq_kind kind, int node)` |
| `iq_pop` | function | `src/input_queue.c:92` | `int iq_pop(iq_queue *q, iq_item *out)` |
| `iq_push` | function | `src/input_queue.c:64` | `int iq_push(iq_queue *q, iq_item *it)` |
| `iq_release` | function | `src/input_queue.c:122` | `int iq_release(iq_queue *q, iq_item *up)` |
| `iq_take_key` | function | `src/input_queue.c:108` | `unsigned iq_take_key(iq_queue *q)` |
| `is_motion` | function | `src/input_queue.c:27` | `static int is_motion(const iq_item *it)` |
| `is_type` | function | `src/input_queue.c:33` | `static int is_type(const iq_item *it, const char *type)` |
| `jam_install` | function | `src/js_addons.c:61` | `int jam_install(js_context *jc, const char *page_url)` |
| `jad_install` | function | `src/js_adopt.c:90` | `int jad_install(js_context *jc)` |
| `jad_take` | function | `src/js_adopt.c:100` | `int jad_take(js_context *jc, char **out, size_t *len)` |
| `Blob` | class | `src/js_blob.c:31` | `` |
| `FileList` | class | `src/js_blob.c:50` | `` |
| `FormData` | class | `src/js_blob.c:88` | `` |
| `STR` | macro | `src/js_blob.c:10` | `#define STR(x)` |
| `STR_` | macro | `src/js_blob.c:9` | `#define STR_(x)` |
| `jbl_install` | function | `src/js_blob.c:160` | `int jbl_install(js_context *ctx)` |
| `jbl_install_input` | function | `src/js_blob.c:162` | `int jbl_install_input(js_context *ctx)` |
| `run` | function | `src/js_blob.c:150` | `static int run(js_context *jc, const char *src, size_t len, const char *name)` |
| `X` | macro | `src/js_canvas.c:580` | `#define X(k)` |
| `Y` | macro | `src/js_canvas.c:581` | `#define Y(k)` |
| `_GNU_SOURCE` | macro | `src/js_canvas.c:5` | `#define _GNU_SOURCE` |
| `arg_num` | function | `src/js_canvas.c:107` | `static double arg_num(JSContext *ctx, int argc, JSValueConst *argv, int i)` |
| `array_len` | function | `src/js_canvas.c:294` | `static int array_len(JSContext *ctx, JSValueConst a, uint32_t *n)` |
| `canvas_alloc` | function | `src/js_canvas.c:119` | `static void canvas_alloc(jc_canvas *cv, uint32_t w, uint32_t h)` |
| `canvas_finalizer` | function | `src/js_canvas.c:77` | `static void canvas_finalizer(JSRuntime *rt, JSValue val)` |
| `canvas_of` | function | `src/js_canvas.c:103` | `static jc_canvas *canvas_of(JSValueConst v)` |
| `canvas_release` | function | `src/js_canvas.c:63` | `static void canvas_release(jc_canvas *cv)` |
| `decode_bytes` | function | `src/js_canvas.c:447` | `static JSValue decode_bytes(JSContext *ctx, jc_state *s, const uint8_t *b, size_t n)` |
| `dim_of` | function | `src/js_canvas.c:112` | `static uint32_t dim_of(double d)` |
| `image_finalizer` | function | `src/js_canvas.c:86` | `static void image_finalizer(JSRuntime *rt, JSValue val)` |
| `jc_canvas` | type_alias | `src/js_canvas.c:25` | `typedef struct jc_canvas jc_canvas;` |
| `jc_canvas` | struct | `src/js_canvas.c:38` | `` |
| `jc_canvas_pixels` | function | `src/js_canvas.c:1013` | `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h)` |
| `jc_image` | struct | `src/js_canvas.c:45` | `` |
| `jc_install` | function | `src/js_canvas.c:951` | `jd_status jc_install(js_context *ctx, int load_images, jc_text_fn text, void *user)` |
| `jc_state` | struct | `src/js_canvas.c:26` | `` |
| `jc_take_dirty` | function | `src/js_canvas.c:1005` | `int jc_take_dirty(js_context *ctx)` |
| `n_bind` | function | `src/js_canvas.c:162` | `static JSValue n_bind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_color` | function | `src/js_canvas.c:278` | `static JSValue n_color(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_composite` | function | `src/js_canvas.c:252` | `static JSValue n_composite(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_create` | function | `src/js_canvas.c:137` | `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_dash` | function | `src/js_canvas.c:339` | `static JSValue n_dash(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_decode` | function | `src/js_canvas.c:456` | `static JSValue n_decode(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_decode_data` | function | `src/js_canvas.c:465` | `static JSValue n_decode_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_dims` | function | `src/js_canvas.c:224` | `static JSValue n_dims(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_draw` | function | `src/js_canvas.c:359` | `static JSValue n_draw(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_from_argb` | function | `src/js_canvas.c:503` | `static JSValue n_from_argb(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_from_rgba` | function | `src/js_canvas.c:481` | `static JSValue n_from_rgba(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_get_data` | function | `src/js_canvas.c:388` | `static JSValue n_get_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_get_transform` | function | `src/js_canvas.c:242` | `static JSValue n_get_transform(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_grad` | function | `src/js_canvas.c:302` | `static JSValue n_grad(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_layout` | function | `src/js_canvas.c:532` | `static JSValue n_layout(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_norm` | function | `src/js_canvas.c:264` | `static JSValue n_norm(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_op` | function | `src/js_canvas.c:178` | `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_put_data` | function | `src/js_canvas.c:407` | `static JSValue n_put_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_resize` | function | `src/js_canvas.c:154` | `static JSValue n_resize(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_snap` | function | `src/js_canvas.c:518` | `static JSValue n_snap(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `n_text` | function | `src/js_canvas.c:566` | `static JSValue n_text(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `new_image` | function | `src/js_canvas.c:427` | `static JSValue new_image(JSContext *ctx, jc_state *s, img_pixels *px)` |
| `refs` | type_alias | `src/js_canvas.c:26` | `typedef struct jc_state { int refs;` |
| `state_finalizer` | function | `src/js_canvas.c:73` | `static void state_finalizer(JSRuntime *rt, JSValue val)` |
| `state_from` | function | `src/js_canvas.c:994` | `static jc_state *state_from(js_context *ctx)` |
| `state_of` | function | `src/js_canvas.c:100` | `static jc_state *state_of(JSValueConst this_val)` |
| `state_unref` | function | `src/js_canvas.c:52` | `static void state_unref(jc_state *s)` |
| `unbind` | function | `src/js_canvas.c:56` | `static void unbind(jc_canvas *cv)` |
| `jcb_install` | function | `src/js_clipboard.c:50` | `int jcb_install(js_context *jc)` |
| `jcl_install` | function | `src/js_collection.c:58` | `int jcl_install(js_context *jc)` |
| `jcn_install` | function | `src/js_console.c:162` | `int jcn_install(JSContext *ctx)` |
| `jcn_page_frame` | function | `src/js_console.c:122` | `int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col)` |
| `m_emit` | function | `src/js_console.c:138` | `static JSValue m_emit(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_is_proxy` | function | `src/js_console.c:157` | `static JSValue m_is_proxy(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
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
| `jcsp_install` | function | `src/js_csp.c:33` | `int jcsp_install(js_context *jc, const char *list, const char *self)` |
| `m_ask` | function | `src/js_csp.c:14` | `static JSValue m_ask(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv, int magic, ...` |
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
| `AROUND` | macro | `src/js_debug.c:16` | `#define AROUND` |
| `EXPR_NAME` | macro | `src/js_debug.c:18` | `#define EXPR_NAME` |
| `LINE_SHOWN` | macro | `src/js_debug.c:17` | `#define LINE_SHOWN` |
| `MAX_FRAMES` | macro | `src/js_debug.c:14` | `#define MAX_FRAMES` |
| `MAX_VARS` | macro | `src/js_debug.c:15` | `#define MAX_VARS` |
| `_GNU_SOURCE` | macro | `src/js_debug.c:1` | `#define _GNU_SOURCE` |
| `at` | type_alias | `src/js_debug.c:107` | `typedef struct vars { var at[MAX_VARS];` |
| `drop_ids` | function | `src/js_debug.c:353` | `static void drop_ids(js_debug *d)` |
| `is_name` | function | `src/js_debug.c:109` | `static int is_name(const char *s)` |
| `jdbg_expose` | function | `src/js_debug.c:410` | `int jdbg_expose(js_debug *d)` |
| `jdbg_free` | function | `src/js_debug.c:358` | `void jdbg_free(js_debug *d)` |
| `jdbg_new` | function | `src/js_debug.c:334` | `js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx)` |
| `jdbg_paused_ms` | function | `src/js_debug.c:381` | `unsigned long jdbg_paused_ms(const js_debug *d)` |
| `jdbg_set_breaks` | function | `src/js_debug.c:369` | `int jdbg_set_breaks(js_debug *d, const char *text_, size_t n)` |
| `js_debug` | struct | `src/js_debug.c:27` | `` |
| `keep_source` | function | `src/js_debug.c:211` | `static void keep_source(void *opaque, const char *name, int line, const char *src, size_t len)` |
| `line_at` | function | `src/js_debug.c:177` | `static const char *line_at(const source *s, int line, size_t *n)` |
| `m_sources` | function | `src/js_debug.c:383` | `static JSValue m_sources(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv, int...` |
| `ms_since` | function | `src/js_debug.c:282` | `static unsigned long ms_since(const struct timespec *a)` |
| `on_line` | function | `src/js_debug.c:233` | `static void on_line(void *opaque, const char *file, int line)` |
| `on_statement` | function | `src/js_debug.c:321` | `static int on_statement(JSContext *ctx, void *opaque, JSAtom file, int line, bool debugger_statem...` |
| `put` | function | `src/js_debug.c:46` | `static void put(text *t, const char *s, size_t n)` |
| `put_atom` | function | `src/js_debug.c:243` | `static void put_atom(js_debug *d, text *t, JSAtom a, const char *none, size_t max)` |
| `put_line` | function | `src/js_debug.c:63` | `static void put_line(text *t, const char *s, size_t n, size_t max)` |
| `put_source` | function | `src/js_debug.c:189` | `static void put_source(js_debug *d, text *t, const char *file, int line)` |
| `put_value` | function | `src/js_debug.c:96` | `static void put_value(js_debug *d, text *t, JSValueConst v)` |
| `put_watch` | function | `src/js_debug.c:146` | `static void put_watch(js_debug *d, text *t, const vars *V, const char *expr, size_t n)` |
| `puts_` | function | `src/js_debug.c:60` | `static void puts_(text *t, const char *s)` |
| `puts_` | function | `src/js_debug.c:155` | `puts_(&code, ")` |
| `source` | struct | `src/js_debug.c:20` | `` |
| `stop_here` | function | `src/js_debug.c:288` | `static void stop_here(js_debug *d, dbg_why why, const dbg_place *at, JSAtom file_atom)` |
| `take_var` | function | `src/js_debug.c:120` | `static void take_var(void *opaque, JSContext *ctx, JSAtom name, JSValueConst v, bool outer)` |
| `text` | struct | `src/js_debug.c:44` | `` |
| `var` | struct | `src/js_debug.c:106` | `` |
| `vars` | struct | `src/js_debug.c:107` | `` |
| `vars_free` | function | `src/js_debug.c:140` | `static void vars_free(JSContext *ctx, vars *V)` |
| `write_state` | function | `src/js_debug.c:249` | `static void write_state(js_debug *d, text *t, dbg_why why, const dbg_place *at, const char *file,...` |
| `jda_flag` | function | `src/js_doc_all.c:47` | `static JSValue jda_flag(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `jda_install` | function | `src/js_doc_all.c:53` | `int jda_install(js_context *jc)` |
| `jdw_install` | function | `src/js_doc_write.c:71` | `int jdw_install(js_context *jc)` |
| `JD_COMPUTED_VALUE_MAX` | macro | `src/js_dom.c:490` | `#define JD_COMPUTED_VALUE_MAX` |
| `JD_POINT_MAX` | macro | `src/js_dom.c:515` | `#define JD_POINT_MAX` |
| `JD_QSA_INLINE` | macro | `src/js_dom.c:649` | `#define JD_QSA_INLINE` |
| `_GNU_SOURCE` | macro | `src/js_dom.c:10` | `#define _GNU_SOURCE` |
| `access` | function | `src/js_dom.c:943` | `* Named access (attrs['onsubmit']) and indexed access (attrs[0]) both return * the element's Attr (getAttributeNode);` |
| `attrNames` | function | `src/js_dom.c:945` | `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so      * a missing '...` |
| `cancels` | function | `src/js_dom.c:1718` | `* cancels (HTML 4.10.5.4 legacy pre-activation);` |
| `context` | function | `src/js_dom.c:1199` | `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...` |
| `empty` | function | `src/js_dom.c:1739` | `* inert: DOM interface constructors are empty (instanceof yields false, harmless);` |
| `enough` | function | `src/js_dom.c:1326` | `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...` |
| `geometry` | function | `src/js_dom.c:1741` | `* constant geometry (zero real leak);` |
| `jd_flush_custom_elements` | function | `src/js_dom.c:2258` | `void jd_flush_custom_elements(js_context *ctx)` |
| `jd_freeze_mutators` | function | `src/js_dom.c:811` | `static int jd_freeze_mutators(JSContext *jsctx)` |
| `jd_handle` | function | `src/js_dom.c:43` | `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)` |
| `jd_handle_or_null` | function | `src/js_dom.c:50` | `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)` |
| `jd_idx` | function | `src/js_dom.c:34` | `dom_index *jd_idx(JSContext *ctx)` |
| `jd_install` | function | `src/js_dom.c:2155` | `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)` |
| `jd_install_console` | function | `src/js_dom.c:2276` | `jd_status jd_install_console(js_context *ctx, fb_buffer *log)` |
| `jd_is_mutator` | function | `src/js_dom.c:805` | `static int jd_is_mutator(const char *name)` |
| `jd_method` | struct | `src/js_dom.c:616` | `` |
| `jd_opaque_get` | function | `src/js_dom.c:30` | `jd_opaque *jd_opaque_get(JSContext *ctx)` |
| `jd_query_list` | function | `src/js_dom.c:73` | `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)` |
| `jd_rebind` | function | `src/js_dom.c:2248` | `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)` |
| `jd_set_computed` | function | `src/js_dom.c:2285` | `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)` |
| `jd_set_geometry` | function | `src/js_dom.c:2336` | `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)` |
| `jd_set_layout` | function | `src/js_dom.c:2306` | `jd_status jd_set_layout(js_context *ctx, jd_layout_fn fn, void *fn_ctx)` |
| `jd_set_link_sheet` | function | `src/js_dom.c:2316` | `jd_status jd_set_link_sheet(js_context *ctx, jd_link_sheet_fn fn, void *fn_ctx)` |
| `jd_set_point` | function | `src/js_dom.c:2326` | `jd_status jd_set_point(js_context *ctx, jd_point_fn fn, void *fn_ctx)` |
| `jd_set_rect` | function | `src/js_dom.c:2296` | `jd_status jd_set_rect(js_context *ctx, jd_rect_fn fn, void *fn_ctx)` |
| `js_env` | function | `src/js_dom.c:1747` | `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the  * document shim (uses...` |
| `line` | function | `src/js_dom.c:1235` | `* Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */ " var NLN=new WeakMap(), NC=new...` |
| `m_append_child` | function | `src/js_dom.c:287` | `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_at` | function | `src/js_dom.c:518` | `static JSValue m_at(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_attr_names` | function | `src/js_dom.c:724` | `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_child_count` | function | `src/js_dom.c:179` | `static JSValue m_child_count(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_child_node` | function | `src/js_dom.c:171` | `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_clone_node` | function | `src/js_dom.c:329` | `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_closest` | function | `src/js_dom.c:712` | `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_computed` | function | `src/js_dom.c:496` | `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_char` | function | `src/js_dom.c:194` | `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_element` | function | `src/js_dom.c:272` | `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_first_child` | function | `src/js_dom.c:155` | `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_focused` | function | `src/js_dom.c:561` | `static JSValue m_focused(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_get_attribute` | function | `src/js_dom.c:134` | `static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_get_by_class` | function | `src/js_dom.c:111` | `static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_get_by_tag` | function | `src/js_dom.c:105` | `static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_get_element_by_id` | function | `src/js_dom.c:62` | `static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,                        ...` |
| `m_get_inner_html` | function | `src/js_dom.c:404` | `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_get_title` | function | `src/js_dom.c:251` | `static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,                            int ...` |
| `m_insert_before` | function | `src/js_dom.c:339` | `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_link_sheet` | function | `src/js_dom.c:544` | `static JSValue m_link_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_matches` | function | `src/js_dom.c:700` | `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_move_children` | function | `src/js_dom.c:298` | `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_mutations` | function | `src/js_dom.c:579` | `static JSValue m_mutations(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_next_sibling` | function | `src/js_dom.c:208` | `static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_node_count` | function | `src/js_dom.c:56` | `static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_node_kind` | function | `src/js_dom.c:164` | `static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_ns_of` | function | `src/js_dom.c:127` | `static JSValue m_ns_of(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_parent` | function | `src/js_dom.c:147` | `static JSValue m_parent(JSContext *ctx, JSValueConst this_val,                         int argc, ...` |
| `m_precedes` | function | `src/js_dom.c:216` | `static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_query_all_deep` | function | `src/js_dom.c:694` | `static JSValue m_query_all_deep(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_query_selector` | function | `src/js_dom.c:625` | `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_query_selector_all` | function | `src/js_dom.c:688` | `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,                       ...` |
| `m_quirks` | function | `src/js_dom.c:456` | `static JSValue m_quirks(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_rect` | function | `src/js_dom.c:462` | `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_remove_attribute` | function | `src/js_dom.c:376` | `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,                         ...` |
| `m_remove_child` | function | `src/js_dom.c:351` | `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_scrollers` | function | `src/js_dom.c:600` | `static JSValue m_scrollers(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_sel_ok` | function | `src/js_dom.c:639` | `static JSValue m_sel_ok(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_set_attribute` | function | `src/js_dom.c:360` | `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,                            ...` |
| `m_set_defined` | function | `src/js_dom.c:321` | `static JSValue m_set_defined(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_set_inner_html` | function | `src/js_dom.c:388` | `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_set_text` | function | `src/js_dom.c:237` | `static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_set_title` | function | `src/js_dom.c:259` | `static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,                            int ...` |
| `m_sheet_off` | function | `src/js_dom.c:534` | `static JSValue m_sheet_off(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_sibling_node` | function | `src/js_dom.c:186` | `static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_tag_name` | function | `src/js_dom.c:117` | `static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_take_template` | function | `src/js_dom.c:312` | `static JSValue m_take_template(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_text_content` | function | `src/js_dom.c:227` | `static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,                             ...` |
| `ms` | function | `src/js_dom.c:1479` | `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);` |
| `query_all` | function | `src/js_dom.c:654` | `static JSValue query_all(JSContext *ctx, JSValueConst *argv, int deep)` |
| `scripts` | function | `src/js_dom.c:1159` | `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...` |
| `size` | function | `src/js_dom.c:1744` | `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);` |
| `table` | function | `src/js_dom.c:850` | `* a table (__dom.viewport() non-null);` |
| `cancels` | function | `src/js_dom_ext.c:1002` | `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);` |
| `focus` | function | `src/js_dom_ext.c:1368` | `* focus() did nothing and activeElement was always <body>. */ static const char JDX_FOCUS_SHIM[] ...` |
| `id` | function | `src/js_dom_ext.c:297` | `* reddit and left hosts on a stale scope id (spec/js_dom.md 7k.1). */     "  g.__shRoots=function()` |
| `identity` | function | `src/js_dom_ext.c:110` | `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...` |
| `jd_install_geolocation` | function | `src/js_dom_ext.c:1503` | `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)` |
| `jd_install_indexeddb` | function | `src/js_dom_ext.c:1520` | `jd_status jd_install_indexeddb(js_context *ctx)` |
| `jd_parser_script` | function | `src/js_dom_ext.c:1527` | `void jd_parser_script(js_context *ctx, const char *src, int ok)` |
| `jdx_install` | function | `src/js_dom_ext.c:1493` | `int jdx_install(JSContext *ctx)` |
| `one` | function | `src/js_dom_ext.c:276` | `* cascade parses one (spec/js_dom.md 7k.1). A root with no <style> yet keeps its own id. */ " var...` |
| `registration` | function | `src/js_dom_ext.c:546` | `* registration (options, attributeFilter, subtree) and delivered in one microtask. An  * observer...` |
| `run` | function | `src/js_dom_ext.c:1356` | `static int run(JSContext *ctx, const char *src, size_t len, const char *name)` |
| `FREEDOM_JS_DOM_EXT_H` | macro | `src/js_dom_ext.h:2` | `#define FREEDOM_JS_DOM_EXT_H` |
| `jdx_install` | function | `src/js_dom_ext.h:10` | `int jdx_install(JSContext *ctx);` |
| `FREEDOM_JS_DOM_INTERNAL_H` | macro | `src/js_dom_internal.h:2` | `#define FREEDOM_JS_DOM_INTERNAL_H` |
| `jd_handle` | function | `src/js_dom_internal.h:14` | `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out);` |
| `jd_idx` | function | `src/js_dom_internal.h:12` | `dom_index *jd_idx(JSContext *ctx);` |
| `jd_install_intact` | function | `src/js_dom_internal.h:19` | `int jd_install_intact(JSContext *ctx);` |
| `jd_opaque_get` | function | `src/js_dom_internal.h:11` | `jd_opaque *jd_opaque_get(JSContext *ctx);` |
| `JDS_MAX_JOBS` | macro | `src/js_dynscript.c:12` | `#define JDS_MAX_JOBS` |
| `__async` | function | `src/js_dynscript.c:86` | `* The written value lives in __async (js_reflect);` |
| `eval_as` | function | `src/js_dynscript.c:113` | `static JSValue eval_as(JSContext *ctx, int argc, JSValueConst *argv, int flags)` |
| `jds_install` | function | `src/js_dynscript.c:186` | `int jds_install(JSContext *ctx)` |
| `jds_parser_done` | function | `src/js_dynscript.c:173` | `void jds_parser_done(JSContext *ctx, const char *src, int ok)` |
| `m_checkpoint` | function | `src/js_dynscript.c:156` | `static JSValue m_checkpoint(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `m_module` | function | `src/js_dynscript.c:151` | `static JSValue m_module(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `m_run` | function | `src/js_dynscript.c:142` | `static JSValue m_run(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `order` | function | `src/js_dynscript.c:21` | `* run in insertion order (HTML's "list of scripts that will execute in order as soon as  * possib...` |
| `_GNU_SOURCE` | macro | `src/js_embed.c:6` | `#define _GNU_SOURCE` |
| `jd_inject_video_shim` | function | `src/js_embed.c:244` | `jd_status jd_inject_video_shim(js_context *ctx)` |
| `jd_process_iframes` | function | `src/js_embed.c:255` | `void jd_process_iframes(js_context *ctx, dom_index *idx,                         jd_fetch_fn fn, ...` |
| `jd_video_from_scripts` | function | `src/js_embed.c:205` | `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts,                    ...` |
| `try_create_iframe_from_script` | function | `src/js_embed.c:88` | `static int try_create_iframe_from_script(dom_index *idx,                                         ...` |
| `PERF_ORIGIN_EPOCH` | macro | `src/js_env.c:455` | `#define PERF_ORIGIN_EPOCH` |
| `_POSIX_C_SOURCE` | macro | `src/js_env.c:17` | `#define _POSIX_C_SOURCE` |
| `build_crypto` | function | `src/js_env.c:457` | `static int build_crypto(JSContext *ctx, JSValueConst global)` |
| `build_languages` | function | `src/js_env.c:249` | `static JSValue build_languages(JSContext *ctx, const char *langs)` |
| `build_navigator` | function | `src/js_env.c:325` | `static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,         ...` |
| `build_perf_navigation` | function | `src/js_env.c:487` | `static int build_perf_navigation(JSContext *ctx, JSValueConst perf)` |
| `build_perf_timing` | function | `src/js_env.c:472` | `static int build_perf_timing(JSContext *ctx, JSValueConst perf)` |
| `build_performance` | function | `src/js_env.c:499` | `static int build_performance(JSContext *ctx, JSValueConst global, int exact)` |
| `build_readback_obj` | function | `src/js_env.c:576` | `static int build_readback_obj(JSContext *ctx, JSValueConst global,                               ...` |
| `build_screen` | function | `src/js_env.c:411` | `static int build_screen(JSContext *ctx, JSValueConst global, int w, int h)` |
| `def_fn` | function | `src/js_env.c:242` | `static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,                   JSCFuncti...` |
| `def_int` | function | `src/js_env.c:238` | `static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n)` |
| `def_str` | function | `src/js_env.c:234` | `static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s)` |
| `def_val` | function | `src/js_env.c:228` | `static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v)` |
| `iface_obj` | function | `src/js_env.c:289` | `static JSValue iface_obj(JSContext *ctx, JSValue members, const char *iface)` |
| `je_install` | function | `src/js_env.c:589` | `je_status je_install(js_context *ctx, int screen_w, int screen_h)` |
| `je_install_canvas` | function | `src/js_env.c:619` | `je_status je_install_canvas(js_context *ctx, uint64_t readback_key)` |
| `je_install_identity` | function | `src/js_env.c:593` | `je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,                       ...` |
| `je_install_identity_trusted` | function | `src/js_env.c:598` | `je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,               ...` |
| `m_branded` | function | `src/js_env.c:273` | `static JSValue m_branded(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,    ...` |
| `m_date_now` | function | `src/js_env.c:52` | `static JSValue m_date_now(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_date_now_exact` | function | `src/js_env.c:74` | `static JSValue m_date_now_exact(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_get_random_values` | function | `src/js_env.c:109` | `static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,                        ...` |
| `m_noop` | function | `src/js_env.c:91` | `static JSValue m_noop(JSContext *ctx, JSValueConst this_val,                       int argc, JSVa...` |
| `m_perf_now` | function | `src/js_env.c:60` | `static JSValue m_perf_now(JSContext *ctx, JSValueConst this_val,                           int ar...` |
| `m_perf_now_exact` | function | `src/js_env.c:80` | `static JSValue m_perf_now_exact(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_random_uuid` | function | `src/js_env.c:139` | `static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,                              ...` |
| `m_subtle_digest` | function | `src/js_env.c:175` | `static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,                            ...` |
| `make_readback` | function | `src/js_env.c:568` | `static JSValue make_readback(JSContext *ctx, uint64_t key)` |
| `monotonic_ms` | function | `src/js_env.c:44` | `static double monotonic_ms(void)` |
| `override_date_now` | function | `src/js_env.c:524` | `static int override_date_now(JSContext *ctx, JSValueConst global, int exact)` |
| `primitives` | function | `src/js_env.c:6` | `* the pure anti_fp primitives (one audited source of normalized constants);` |
| `reject_named` | function | `src/js_env.c:158` | `static JSValue reject_named(JSContext *ctx, const char *name, const char *msg)` |
| `wall_clock_ms` | function | `src/js_env.c:38` | `static uint64_t wall_clock_ms(void)` |
| `jev_install` | function | `src/js_event_model.c:168` | `int jev_install(js_context *jc)` |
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
| `jd_fire_event` | function | `src/js_events.c:170` | `int jd_fire_event(js_context *ctx, dom_node_id node_id,                   const char *event_type,...` |
| `jd_fire_host_key` | function | `src/js_events.c:158` | `static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key...` |
| `jd_fire_motion` | function | `src/js_events.c:132` | `void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what...` |
| `jd_fire_mouse_event` | function | `src/js_events.c:219` | `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,                         const char ...` |
| `jd_fire_submit` | function | `src/js_events.c:97` | `int jd_fire_submit(js_context *ctx, dom_node_id form_node_id)` |
| `jd_fire_submit_from` | function | `src/js_events.c:85` | `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from)` |
| `jd_focus_node` | function | `src/js_events.c:207` | `dom_node_id jd_focus_node(js_context *ctx)` |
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
| `jd_body_arg` | function | `src/js_fetch.c:99` | `static const char *jd_body_arg(JSContext *ctx, JSValueConst v, size_t *len, const char **owned)` |
| `jd_install_intact` | function | `src/js_fetch.c:38` | `int jd_install_intact(JSContext *ctx)` |
| `jd_install_xhr` | function | `src/js_fetch.c:446` | `jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)` |
| `jd_install_xhr_ex` | function | `src/js_fetch.c:473` | `jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,                    ...` |
| `jd_net_deliver` | function | `src/js_fetch.c:450` | `jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t l...` |
| `jd_pack_ptr` | function | `src/js_fetch.c:57` | `static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p)` |
| `jd_reply_object` | function | `src/js_fetch.c:72` | `static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,            ...` |
| `jd_unpack_ptr` | function | `src/js_fetch.c:62` | `static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi)` |
| `m_host_fetch` | function | `src/js_fetch.c:111` | `static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_host_fetch_async` | function | `src/js_fetch.c:142` | `static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,                         ...` |
| `m_sri_ok` | function | `src/js_fetch.c:25` | `static JSValue m_sri_ok(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` |
| `send` | function | `src/js_fetch.c:165` | `* callbacks fire right after send();` |
| `task` | function | `src/js_fetch.c:422` | `* current task (the page never waits on it);` |
| `JG_EMPTY` | macro | `src/js_geom.c:45` | `#define JG_EMPTY` |
| `JG_INDEX_SLOTS` | macro | `src/js_geom.c:14` | `#define JG_INDEX_SLOTS` |
| `JG_SLOT_EMPTY` | macro | `src/js_geom.c:15` | `#define JG_SLOT_EMPTY` |
| `add` | function | `src/js_geom.c:54` | `static int add(jg_table *t, dom_node_id node, double x, double y, double w, double h, int32_t flags)` |
| `clamp_coord` | function | `src/js_geom.c:27` | `static int32_t clamp_coord(double v, double lo)` |
| `cmp_node` | function | `src/js_geom.c:209` | `static int cmp_node(const void *pa, const void *pb)` |
| `coord` | function | `src/js_geom.c:95` | `static int32_t coord(double v)` |
| `fnv` | function | `src/js_geom.c:385` | `static uint64_t fnv(uint64_t h, int32_t v)` |
| `grow` | function | `src/js_geom.c:33` | `static int grow(jg_table *t)` |
| `hold_extent` | function | `src/js_geom.c:256` | `static void hold_extent(jg_rect *r)` |
| `in_range` | function | `src/js_geom.c:337` | `static int in_range(int32_t v, int32_t lo)` |
| `index_of` | function | `src/js_geom.c:240` | `static size_t index_of(jg_table *t, uint32_t *slots, dom_node_id node, const jg_rect *seed,      ...` |
| `jg_add` | function | `src/js_geom.c:63` | `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h)` |
| `jg_add_box` | function | `src/js_geom.c:67` | `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof)` |
| `jg_aggregate` | function | `src/js_geom.c:261` | `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)` |
| `jg_decode` | function | `src/js_geom.c:341` | `int jg_decode(const int32_t *in, size_t n, jg_table *out)` |
| `jg_encode` | function | `src/js_geom.c:316` | `int jg_encode(const jg_table *t, int32_t *out, size_t cap)` |
| `jg_find` | function | `src/js_geom.c:227` | `const jg_rect *jg_find(const jg_table *t, dom_node_id node)` |
| `jg_finish` | function | `src/js_geom.c:214` | `int jg_finish(jg_table *t)` |
| `jg_free` | function | `src/js_geom.c:21` | `void jg_free(jg_table *t)` |
| `jg_hash` | function | `src/js_geom.c:394` | `uint64_t jg_hash(const jg_table *t)` |
| `jg_init` | function | `src/js_geom.c:17` | `void jg_init(jg_table *t)` |
| `jg_local` | function | `src/js_geom.c:134` | `int jg_local(const jg_rect *r, double px, double py, double *lx, double *ly)` |
| `jg_move` | function | `src/js_geom.c:103` | `void jg_move(jg_table *t, size_t i, const double m[6], const double around[6])` |
| `jg_scroller` | function | `src/js_geom.c:71` | `void jg_scroller(jg_table *t, size_t i, double top, double max)` |
| `jg_span` | struct | `src/js_geom.c:79` | `` |
| `jg_wire_len` | function | `src/js_geom.c:309` | `size_t jg_wire_len(const jg_table *t)` |
| `merge_same_node` | function | `src/js_geom.c:195` | `static void merge_same_node(jg_rect *a, const jg_rect *b)` |
| `push` | function | `src/js_geom.c:47` | `static int push(jg_table *t, dom_node_id node, int32_t x, int32_t y, int32_t w, int32_t h,       ...` |
| `slot_of` | function | `src/js_geom.c:233` | `static uint32_t slot_of(dom_node_id n)` |
| `sub_coord` | function | `src/js_geom.c:97` | `static int32_t sub_coord(double v)` |
| `take_own` | function | `src/js_geom.c:167` | `static void take_own(jg_rect *a, const jg_rect *b)` |
| `through` | function | `src/js_geom.c:82` | `static jg_span through(const double m[6], double x, double y, double w, double h)` |
| `unite` | function | `src/js_geom.c:148` | `static int unite(int32_t *x, int32_t *y, int32_t *w, int32_t *h,                  int32_t bx, int...` |
| `unite_extent` | function | `src/js_geom.c:162` | `static int unite_extent(jg_rect *a, const jg_rect *b)` |
| `unite_flow` | function | `src/js_geom.c:185` | `static int unite_flow(jg_rect *a, const jg_rect *b)` |
| `unite_own` | function | `src/js_geom.c:175` | `static int unite_own(jg_rect *a, int32_t bx, int32_t by, int32_t bw, int32_t bh)` |
| `y1` | type_alias | `src/js_geom.c:78` | `typedef struct jg_span { double x0, y0, x1, y1;` |
| `jid_finish` | function | `src/js_idl.c:222` | `int jid_finish(js_context *jc)` |
| `jid_install` | function | `src/js_idl.c:212` | `int jid_install(js_context *jc)` |
| `jit_install` | function | `src/js_inner_text.c:69` | `int jit_install(js_context *jc)` |
| `ji_install` | function | `src/js_intl.c:423` | `int ji_install(js_context *ctx)` |
| `JL_SLOT` | macro | `src/js_link.c:50` | `#define JL_SLOT` |
| `call_host` | function | `src/js_link.c:71` | `static int call_host(JSContext *c, uint32_t which, int argc, JSValue *argv)` |
| `fn` | type_alias | `src/js_link.c:13` | `typedef struct jl_hook { jl_reply_fn fn;` |
| `jl_fire` | function | `src/js_link.c:96` | `int jl_fire(js_context *ctx, dom_node_id h, int ok)` |
| `jl_hook` | struct | `src/js_link.c:13` | `` |
| `jl_install` | function | `src/js_link.c:52` | `jd_status jl_install(js_context *ctx, jl_reply_fn fn, void *fn_ctx)` |
| `jl_start` | function | `src/js_link.c:89` | `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest)` |
| `n_reply` | function | `src/js_link.c:16` | `static JSValue n_reply(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,      ...` |
| `jd_frag_push` | function | `src/js_location.c:349` | `int jd_frag_push(js_context *ctx, const char *url, int replace)` |
| `jd_lp_set` | function | `src/js_location.c:27` | `static void jd_lp_set(JSContext *ctx, JSValue obj, const char *name,                       const ...` |
| `jd_pop_state` | function | `src/js_location.c:373` | `int jd_pop_state(js_context *ctx, int index)` |
| `jd_set_location` | function | `src/js_location.c:181` | `jd_status jd_set_location(js_context *ctx, const char *href, const url_parts *parts)` |
| `jd_take_history` | function | `src/js_location.c:318` | `char *jd_take_history(js_context *ctx, int *go)` |
| `jd_take_inner_scroll` | function | `src/js_location.c:287` | `size_t jd_take_inner_scroll(js_context *ctx, int32_t *out, size_t cap)` |
| `jd_take_nav_request` | function | `src/js_location.c:215` | `int jd_take_nav_request(js_context *ctx, char *buf, size_t bufsz, int *replace)` |
| `jd_take_scroll` | function | `src/js_location.c:258` | `int jd_take_scroll(js_context *ctx, double out[JD_SCROLL_N])` |
| `jl_m_hist_target` | function | `src/js_location.c:38` | `JSValue jl_m_hist_target(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `numbers` | function | `src/js_location.c:254` | `* numbers (never as source);` |

Next: [SYMBOLS_p23.md](SYMBOLS_p23.md)
