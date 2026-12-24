# API (page 19 of 28)
Previous: [API_p18.md](API_p18.md)

## src/http_cache.c
Depends on: `include/disk_store.h`, `include/http_cache.h`, `include/pq_seal.h`
- `days_in_month` (function) `src/http_cache.c:39` `static int days_in_month(int y, int m)`
- `days_from_civil` (function) `src/http_cache.c:46` `static long days_from_civil(int y, int m, int d)` -- #define HC_MAGIC      "FHC1\n" #define HC_NAME_HEX   64u #define HC_EVICT_EVERY 16u #define HC_MAX_AGE_CAP 31536000L...
- `hc_parse_http_date` (function) `src/http_cache.c:55` `time_t hc_parse_http_date(const char *s)`
- `cc_find` (function) `src/http_cache.c:74` `static int cc_find(const char *cc, const char *name, const char **val)` -- char mon[4] = ""; if (sscanf(c + 1, " %d %3s %d %d:%d:%d GMT", &d, mon, &y, &hh, &mm, &ss) != 6) return (time_t)-1...
- `cc_max_age` (function) `src/http_cache.c:92` `static int cc_max_age(const char *cc, long *out)` -- while (*p == ',' || *p == ' ' || *p == '\t') ++p; const char *e = p; while (*e != '\0' && *e != ',' && *e != '=' &&...
- `hc_storable` (function) `src/http_cache.c:107` `int hc_storable(long http_code, const hc_meta *m, size_t body_len)`
- `hc_lifetime` (function) `src/http_cache.c:115` `long hc_lifetime(const hc_meta *m)`
- `hc_classify` (function) `src/http_cache.c:136` `hc_class hc_classify(const hc_meta *m, time_t now)`
- `hex_of` (function) `src/http_cache.c:155` `static void hex_of(const uint8_t *b, size_t n, char *out)`
- `entry_path` (function) `src/http_cache.c:162` `static int entry_path(const hc_store *s, char kind, const char *partition, const char *url,
     ...` -- uint8_t    wrap[LS_KEY_LEN]; uint8_t    name_key[LS_KEY_LEN]; pqs_keys  *keys; unsigned   puts; pthread_mutex_t...
- `remove_entries` (function) `src/http_cache.c:180` `static void remove_entries(const char *dir)`
- `write_atomic` (function) `src/http_cache.c:192` `static int write_atomic(const char *path, const uint8_t *data, size_t len)`
- `read_file` (function) `src/http_cache.c:208` `static uint8_t *read_file(const char *path, size_t max, size_t *len)`
- `hc_open` (function) `src/http_cache.c:230` `hc_status hc_open(hc_store **out, const char *dir, const uint8_t wrap[LS_KEY_LEN])`
- `hc_close` (function) `src/http_cache.c:279` `void hc_close(hc_store *s)`
- `hc_body_free` (function) `src/http_cache.c:287` `void hc_body_free(uint8_t *body, size_t len)`
- `has_nl` (function) `src/http_cache.c:293` `static int has_nl(const char *s)`
- `meta_ok` (function) `src/http_cache.c:295` `static int meta_ok(const hc_meta *m)`
- `store_entry` (function) `src/http_cache.c:302` `static hc_status store_entry(hc_store *s, const char *path, const hc_meta *m,
                   ...` -- if (body == NULL) return; OPENSSL_cleanse(body, len); free(body); } static int has_nl(const char *s) { return...
- `load_entry` (function) `src/http_cache.c:327` `static hc_status load_entry(hc_store *s, const char *path, hc_meta *m, uint8_t **body,
          ...` -- memcpy(pt, head, (size_t)hn); if (body_len != 0) memcpy(pt + hn, body, body_len); uint8_t *blob = NULL; size_t bl =...
- `get_locked` (function) `src/http_cache.c:385` `static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta,
 ...`
- `evict` (function) `src/http_cache.c:396` `static void evict(hc_store *s)` -- return rc; } static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta, uint8_t...
- `put_locked` (function) `src/http_cache.c:434` `static hc_status put_locked(hc_store *s, const char *partition, const char *url, const hc_meta *m...`
- `redirect_put_locked` (function) `src/http_cache.c:446` `static hc_status redirect_put_locked(hc_store *s, const char *from, const char *to, time_t now)`
- `redirect_get_locked` (function) `src/http_cache.c:459` `static hc_status redirect_get_locked(hc_store *s, const char *from, time_t now, char *out, size_t...`
- `hc_clear` (function) `src/http_cache.c:473` `void hc_clear(hc_store *s)`
- `hc_get` (function) `src/http_cache.c:480` `hc_status hc_get(hc_store *s, const char *partition, const char *url, hc_meta *meta,
            ...`
- `hc_put` (function) `src/http_cache.c:489` `hc_status hc_put(hc_store *s, const char *partition, const char *url, const hc_meta *meta,
      ...`
- `hc_redirect_put` (function) `src/http_cache.c:498` `hc_status hc_redirect_put(hc_store *s, const char *from, const char *to, time_t now)`
- `hc_redirect_get` (function) `src/http_cache.c:506` `hc_status hc_redirect_get(hc_store *s, const char *from, time_t now, char *out, size_t cap)`

## src/identity.c
Depends on: `include/anti_fp.h`, `include/identity.h`
- `is_alpha` (function) `src/identity.c:20` `static int is_alpha(char c)`
- `is_alnum` (function) `src/identity.c:21` `static int is_alnum(char c)`
- `idn_defaults` (function) `src/identity.c:23` `void idn_defaults(idn_config *c)`
- `idn_is_default` (function) `src/identity.c:29` `int idn_is_default(const idn_config *c)`
- `idn_set_user_agent` (function) `src/identity.c:35` `int idn_set_user_agent(idn_config *c, const char *ua)`
- `tag_valid` (function) `src/identity.c:51` `static int tag_valid(const char *s, size_t n)` -- size_t n = strlen(ua); if (n >= IDN_UA_MAX) return -1; int printable = 0; for (size_t i = 0; i < n; ++i) { unsigned...
- `idn_set_languages` (function) `src/identity.c:64` `int idn_set_languages(idn_config *c, const char *list)`
- `idn_set_geo` (function) `src/identity.c:92` `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m)`
- `idn_clear_geo` (function) `src/identity.c:104` `void idn_clear_geo(idn_config *c)`
- `idn_user_agent` (function) `src/identity.c:110` `const char *idn_user_agent(const idn_config *c)`
- `idn_accept_language` (function) `src/identity.c:114` `size_t idn_accept_language(const idn_config *c, char *out, size_t cap)`
- `idn_primary_language` (function) `src/identity.c:144` `size_t idn_primary_language(const idn_config *c, char *out, size_t cap)`
- `hexval` (function) `src/identity.c:158` `static int hexval(int ch)`
- `pct_decode` (function) `src/identity.c:167` `static long pct_decode(const char *s, size_t n, char *out, size_t cap, int plus)` -- Decodes %XX (and '+' when plus) from [s, s+n) into out.
- `append` (function) `src/identity.c:187` `static int append(char *buf, size_t *n, size_t cap, const char *fmt, ...)`
- `append_pct` (function) `src/identity.c:198` `static int append_pct(char *buf, size_t *n, size_t cap, const char *s)`
- `idn_serialize` (function) `src/identity.c:207` `size_t idn_serialize(const idn_config *c, char *out, size_t cap)`
- `parse_geo` (function) `src/identity.c:228` `static int parse_geo(const char *s, double *lat, double *lon, double *acc)` -- || append(out, &n, cap, "|geo=") != 0) { out[0] = '\0'; return 0; } if (c->geo_mode == IDN_GEO_FIXED && append(out...
- `idn_parse` (function) `src/identity.c:241` `void idn_parse(idn_config *c, const char *text)`
- `parse_number` (function) `src/identity.c:275` `static int parse_number(const char *s, double *out)`
- `idn_apply_query` (function) `src/identity.c:282` `unsigned idn_apply_query(idn_config *c, const char *query)`

## src/image_decode.c
Depends on: `include/image_decode.h`
- `exit` (function) `src/image_decode.c:6` `* malformed stream fails closed instead of calling exit(). GIF uses an own pure-C * bounded LZW decoder (no giflib)....`
- `read_be32` (function) `src/image_decode.c:52` `static uint32_t read_be32(const uint8_t *p)`
- `img_png_dimensions` (function) `src/image_decode.c:57` `img_status img_png_dimensions(const uint8_t *bytes, size_t len,
                              uin...`
- `img_dimensions_ok` (function) `src/image_decode.c:68` `int img_dimensions_ok(uint32_t w, uint32_t h)`
- `img_fit` (function) `src/image_decode.c:76` `void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h,
             double *out_w, do...`
- `premultiply` (function) `src/image_decode.c:90` `static void premultiply(uint8_t *data, size_t pixels)` -- void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h, double *out_w, double *out_h) { if (out_w == NULL...
- `img_decode_png` (function) `src/image_decode.c:102` `img_status img_decode_png(const uint8_t *bytes, size_t len, img_pixels *out)`
- `jpeg_error_longjmp` (function) `src/image_decode.c:159` `static void jpeg_error_longjmp(j_common_ptr cinfo)`
- `jpeg_silence` (function) `src/image_decode.c:165` `static void jpeg_silence(j_common_ptr cinfo)` -- libjpeg error manager that longjmps instead of calling exit(), so a hostile JPEG * fails closed (IMG_ERR_DECODE)...
- `img_decode_jpeg` (function) `src/image_decode.c:167` `img_status img_decode_jpeg(const uint8_t *bytes, size_t len, img_pixels *out)`
- `gr_u8` (function) `src/image_decode.c:261` `static int gr_u8(gif_reader *r, uint8_t *out)`
- `gr_u16le` (function) `src/image_decode.c:267` `static int gr_u16le(gif_reader *r, uint16_t *out)`
- `gr_skip` (function) `src/image_decode.c:274` `static int gr_skip(gif_reader *r, size_t n)`
- `gr_skip_subblocks` (function) `src/image_decode.c:281` `static int gr_skip_subblocks(gif_reader *r)` -- static int gr_u16le(gif_reader *r, uint16_t *out) { if (r->pos + 2u > r->len) return 0; out =...
- `gb_next_code` (function) `src/image_decode.c:299` `static int gb_next_code(gif_bits *b, unsigned width, unsigned *out)`
- `gif_deinterlace_row` (function) `src/image_decode.c:320` `static uint32_t gif_deinterlace_row(uint32_t r, uint32_t fh)` -- } uint8_t byte; if (!gr_u8(b->r, &byte)) return 0; b->block_left--; b->acc |= (uint32_t)byte << b->nbits; b->nbits...
- `gif_put_pixel` (function) `src/image_decode.c:335` `static void gif_put_pixel(uint32_t *canvas, uint32_t cw, uint32_t ch,
                          u...` -- Writes one palette pixel into the canvas at frame-relative index i (clipped to * the canvas; transparent index ->...
- `img_decode_gif` (function) `src/image_decode.c:355` `img_status img_decode_gif(const uint8_t *bytes, size_t len, img_pixels *out)`
- `img_decode_webp` (function) `src/image_decode.c:521` `img_status img_decode_webp(const uint8_t *bytes, size_t len, img_pixels *out)`
- `img_decode` (function) `src/image_decode.c:554` `img_status img_decode(const uint8_t *bytes, size_t len, img_pixels *out)`
- `img_pixels_free` (function) `src/image_decode.c:567` `void img_pixels_free(img_pixels *p)`
- `img_format_name` (function) `src/image_decode.c:576` `const char *img_format_name(img_format f)`

## src/image_loader.c
Depends on: `include/data_url.h`, `include/freedom_config.h`, `include/image_loader.h`
- `il_result_free` (function) `src/image_loader.c:39` `void il_result_free(il_result *r)`
- `il_uid` (function) `src/image_loader.c:46` `uint64_t il_uid(const il_loader *l)`
- `il_new` (function) `src/image_loader.c:48` `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd)`
- `destroy` (function) `src/image_loader.c:65` `static void destroy(il_loader *l)` -- if (free_ctx != NULL) free_ctx(fetch_ctx); return NULL; } (void)pthread_mutex_init(&l->mu, NULL)...
- `decode` (function) `src/image_loader.c:73` `static void decode(il_loader *l, const char *href, const char *body, size_t len, tab_image *out)`
- `serve` (function) `src/image_loader.c:88` `static void serve(il_loader *l, char *href, char *data)`
- `thread_main` (function) `src/image_loader.c:108` `static void *thread_main(void *arg)`
- `il_request` (function) `src/image_loader.c:128` `int il_request(il_loader *l, const char *href, const char *data)`
- `il_close` (function) `src/image_loader.c:157` `void il_close(il_loader *l)`

## src/img_memo.c
Depends on: `include/img_memo.h`
- `imc_new` (function) `src/img_memo.c:26` `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn)`
- `drop` (function) `src/img_memo.c:38` `static void drop(imc_cache *c, size_t i)`
- `imc_clear` (function) `src/img_memo.c:46` `void imc_clear(imc_cache *c)`
- `imc_free` (function) `src/img_memo.c:51` `void imc_free(imc_cache *c)`
- `find` (function) `src/img_memo.c:58` `static long find(const imc_cache *c, const char *key)`
- `imc_get` (function) `src/img_memo.c:64` `void *imc_get(imc_cache *c, const char *key, int *w, int *h)`
- `evict_lru` (function) `src/img_memo.c:74` `static void evict_lru(imc_cache *c)`
- `imc_put` (function) `src/img_memo.c:81` `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes)`
- `imc_count` (function) `src/img_memo.c:102` `size_t imc_count(const imc_cache *c)`
- `imc_bytes` (function) `src/img_memo.c:103` `size_t imc_bytes(const imc_cache *c)`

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

## src/inner_scroll.c
Depends on: `include/inner_scroll.h`
- `finite_or_zero` (function) `src/inner_scroll.c:7` `static double finite_or_zero(double v)`
- `isc_clear` (function) `src/inner_scroll.c:9` `void isc_clear(isc_table *t)`
- `isc_get` (function) `src/inner_scroll.c:13` `double isc_get(const isc_table *t, uint32_t node)`
- `isc_set` (function) `src/inner_scroll.c:20` `void isc_set(isc_table *t, uint32_t node, double top)`
- `isc_clamp` (function) `src/inner_scroll.c:34` `double isc_clamp(double top, double max)`
- `isc_can_move` (function) `src/inner_scroll.c:39` `int isc_can_move(double top, double max, double delta)`
- `isc_thumb` (function) `src/inner_scroll.c:44` `int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h)`
- `isc_from_thumb` (function) `src/inner_scroll.c:55` `double isc_from_thumb(double track_h, double thumb_h, double max, double y)`
- `isc_stick` (function) `src/inner_scroll.c:61` `double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top,
   ...`

## src/input_queue.c
Depends on: `include/input_queue.h`
- `iq_item_init` (function) `src/input_queue.c:9` `void iq_item_init(iq_item *it, iq_kind kind, int node)`
- `iq_item_free` (function) `src/input_queue.c:16` `void iq_item_free(iq_item *it)`
- `at` (function) `src/input_queue.c:24` `static iq_item *at(const iq_queue *q, size_t i)`
- `is_motion` (function) `src/input_queue.c:27` `static int is_motion(const iq_item *it)` -- it->submit_node = -1; } void iq_item_free(iq_item *it) { if (it == NULL) return; free(it->value); free(it->href)...
- `is_type` (function) `src/input_queue.c:33` `static int is_type(const iq_item *it, const char *type)`
- `drop_tail` (function) `src/input_queue.c:37` `static void drop_tail(iq_queue *q)`
- `coalesce` (function) `src/input_queue.c:45` `static int coalesce(iq_queue *q, const iq_item *it)` -- } static int is_type(const iq_item *it, const char *type) { return it->kind == IQ_MOUSE && strcmp(it->type, type) ==...
- `iq_push` (function) `src/input_queue.c:64` `int iq_push(iq_queue *q, iq_item *it)`
- `iq_pop` (function) `src/input_queue.c:92` `int iq_pop(iq_queue *q, iq_item *out)`
- `iq_has_text` (function) `src/input_queue.c:102` `int iq_has_text(const iq_queue *q, int node)`
- `iq_take_key` (function) `src/input_queue.c:108` `unsigned iq_take_key(iq_queue *q)`
- `iq_hold` (function) `src/input_queue.c:118` `void iq_hold(iq_queue *q)`
- `iq_release` (function) `src/input_queue.c:122` `int iq_release(iq_queue *q, iq_item *up)`
- `iq_clear` (function) `src/input_queue.c:132` `void iq_clear(iq_queue *q)`

## src/js_addons.c
Depends on: `include/addon_api.h`, `include/js_addons.h`, `src/js_native_internal.h`
- `jam_install` (function) `src/js_addons.c:61` `int jam_install(js_context *jc, const char *page_url)`

## src/js_adopt.c
Depends on: `include/js_adopt.h`, `src/js_native_internal.h`
- `jad_install` (function) `src/js_adopt.c:90` `int jad_install(js_context *jc)`
- `jad_take` (function) `src/js_adopt.c:100` `int jad_take(js_context *jc, char **out, size_t *len)`

## src/js_blob.c
Depends on: `include/js_blob.h`, `src/js_native_internal.h`
- `run` (function) `src/js_blob.c:150` `static int run(js_context *jc, const char *src, size_t len, const char *name)`
- `jbl_install` (function) `src/js_blob.c:160` `int jbl_install(js_context *ctx)`
- `jbl_install_input` (function) `src/js_blob.c:162` `int jbl_install_input(js_context *ctx)`

## src/js_canvas.c
Depends on: `include/canvas2d.h`, `include/data_url.h`, `include/freedom_config.h`, `include/image_decode.h`, `include/js_canvas.h`, `include/js_sandbox.h`, `include/svg_raster.h`, `src/js_native_internal.h`
- `state_unref` (function) `src/js_canvas.c:52` `static void state_unref(jc_state *s)`
- `unbind` (function) `src/js_canvas.c:56` `static void unbind(jc_canvas *cv)`
- `canvas_release` (function) `src/js_canvas.c:63` `static void canvas_release(jc_canvas *cv)`
- `state_finalizer` (function) `src/js_canvas.c:73` `static void state_finalizer(JSRuntime *rt, JSValue val)`
- `canvas_finalizer` (function) `src/js_canvas.c:77` `static void canvas_finalizer(JSRuntime *rt, JSValue val)`
- `image_finalizer` (function) `src/js_canvas.c:86` `static void image_finalizer(JSRuntime *rt, JSValue val)`
- `state_of` (function) `src/js_canvas.c:100` `static jc_state *state_of(JSValueConst this_val)`
- `canvas_of` (function) `src/js_canvas.c:103` `static jc_canvas *canvas_of(JSValueConst v)`
- `arg_num` (function) `src/js_canvas.c:107` `static double arg_num(JSContext *ctx, int argc, JSValueConst *argv, int i)`
- `dim_of` (function) `src/js_canvas.c:112` `static uint32_t dim_of(double d)`
- `canvas_alloc` (function) `src/js_canvas.c:119` `static void canvas_alloc(jc_canvas *cv, uint32_t w, uint32_t h)` -- return cv; } static double arg_num(JSContext *ctx, int argc, JSValueConst *argv, int i) { double d = NAN; if (i <...
- `n_create` (function) `src/js_canvas.c:137` `static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_resize` (function) `src/js_canvas.c:154` `static JSValue n_resize(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_bind` (function) `src/js_canvas.c:162` `static JSValue n_bind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_op` (function) `src/js_canvas.c:178` `static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL; int32_t node = -1; if (cv == NULL || argc < 2 ||...
- `n_dims` (function) `src/js_canvas.c:224` `static JSValue n_dims(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_get_transform` (function) `src/js_canvas.c:242` `static JSValue n_get_transform(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_composite` (function) `src/js_canvas.c:252` `static JSValue n_composite(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_norm` (function) `src/js_canvas.c:264` `static JSValue n_norm(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- } static JSValue n_composite(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) { (void)this_val...
- `n_color` (function) `src/js_canvas.c:278` `static JSValue n_color(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- N.color(canvas, which, str): sets the style, returns its serialization (null = invalid, * style unchanged).
- `array_len` (function) `src/js_canvas.c:294` `static int array_len(JSContext *ctx, JSValueConst a, uint32_t *n)`
- `n_grad` (function) `src/js_canvas.c:302` `static JSValue n_grad(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- JS_FreeCString(ctx, s); if (!ok) return JS_NULL; c2d_set_color(cv->c, which == 1, rgba); return JS_NewString(ctx...
- `n_dash` (function) `src/js_canvas.c:339` `static JSValue n_dash(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_draw` (function) `src/js_canvas.c:359` `static JSValue n_draw(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (n > C2D_MAX_DASH) return JS_FALSE; double seg[C2D_MAX_DASH]; for (uint32_t i = 0; i < n; ++i) { JSValue v =...
- `n_get_data` (function) `src/js_canvas.c:388` `static JSValue n_get_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_put_data` (function) `src/js_canvas.c:407` `static JSValue n_put_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `new_image` (function) `src/js_canvas.c:427` `static JSValue new_image(JSContext *ctx, jc_state *s, img_pixels *px)` -- if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return JS_UNDEFINED; } double v[8]; for (int i = 0; i < 8...
- `decode_bytes` (function) `src/js_canvas.c:447` `static JSValue decode_bytes(JSContext *ctx, jc_state *s, const uint8_t *b, size_t n)`
- `n_decode` (function) `src/js_canvas.c:456` `static JSValue n_decode(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_decode_data` (function) `src/js_canvas.c:465` `static JSValue n_decode_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_from_rgba` (function) `src/js_canvas.c:481` `static JSValue n_from_rgba(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (s == NULL || argc < 1) return JS_NULL; const char *u = JS_ToCString(ctx, argv[0]); if (u == NULL) return...
- `n_from_argb` (function) `src/js_canvas.c:503` `static JSValue n_from_argb(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- || w > C2D_MAX_SIDE || h > C2D_MAX_SIDE || (size_t)w * (size_t)h * 4u > len) return JS_NULL; c2d_canvas *tmp = NULL...
- `n_snap` (function) `src/js_canvas.c:518` `static JSValue n_snap(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `n_layout` (function) `src/js_canvas.c:532` `static JSValue n_layout(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- (family, text, px, bold, italic, letterSpacing, outline, rtl) -> [advance, left, right, top, bottom, * ascent...
- `n_text` (function) `src/js_canvas.c:566` `static JSValue n_text(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- JSValue ab = JS_NewArrayBufferCopy(ctx, (const uint8_t *)path, (size_t)m.npath * sizeof *path); JSValueConst arg[3]...
- `jc_install` (function) `src/js_canvas.c:951` `jd_status jc_install(js_context *ctx, int load_images, jc_text_fn text, void *user)`
- `state_from` (function) `src/js_canvas.c:994` `static jc_state *state_from(js_context *ctx)`
- `jc_take_dirty` (function) `src/js_canvas.c:1005` `int jc_take_dirty(js_context *ctx)`
- `jc_canvas_pixels` (function) `src/js_canvas.c:1013` `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h)`

## src/js_clipboard.c
Depends on: `include/js_clipboard.h`, `src/js_native_internal.h`
- `jcb_install` (function) `src/js_clipboard.c:50` `int jcb_install(js_context *jc)`

## src/js_collection.c
Depends on: `include/js_collection.h`, `src/js_native_internal.h`
- `jcl_install` (function) `src/js_collection.c:58` `int jcl_install(js_context *jc)`

## src/js_console.c
Depends on: `include/freebug.h`, `include/js_console.h`, `include/js_sandbox.h`, `src/js_native_internal.h`
- `jcn_page_frame` (function) `src/js_console.c:122` `int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col)`
- `m_emit` (function) `src/js_console.c:138` `static JSValue m_emit(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (js_loc_from_stack(p, file, cap, line, col) && file[0] != '\0' && file[0] != '<') { char *ev = strstr(file, "...
- `m_is_proxy` (function) `src/js_console.c:157` `static JSValue m_is_proxy(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `jcn_install` (function) `src/js_console.c:162` `int jcn_install(JSContext *ctx)`

## src/js_cookie.c
Depends on: `include/cookie.h`, `include/js_cookie.h`, `src/js_native_internal.h`
- `jck_finalize` (function) `src/js_cookie.c:15` `static void jck_finalize(JSRuntime *rt, JSValueConst v)`
- `jck_io` (function) `src/js_cookie.c:19` `static JSValue jck_io(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- #include <stdlib.h> #include <string.h> #include "cookie.h" #include "js_native_internal.h" typedef struct jck_state...
- `jck_install` (function) `src/js_cookie.c:55` `jd_status jck_install(js_context *jc, jck_fn fn, void *user)`

## src/js_crypto.c
Depends on: `include/js_crypto.h`, `include/webcrypto.h`, `include/webcrypto_rsa.h`, `src/js_native_internal.h`
- `ab` (function) `src/js_crypto.c:21` `static const uint8_t *ab(JSContext *ctx, JSValueConst v, size_t *n)` -- #include "js_crypto.h" #include "webcrypto.h" #include "webcrypto_rsa.h" #include <string.h> #include "quickjs.h"...
- `to_int` (function) `src/js_crypto.c:32` `static int to_int(JSContext *ctx, JSValueConst v, int lo, int hi, int *out)`
- `buf` (function) `src/js_crypto.c:40` `static JSValue buf(JSContext *ctx, const uint8_t *p, size_t n)`
- `n_random` (function) `src/js_crypto.c:44` `static JSValue n_random(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
- `n_ec_gen` (function) `src/js_crypto.c:54` `static JSValue n_ec_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
- `n_ec_check` (function) `src/js_crypto.c:68` `static JSValue n_ec_check(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- static JSValue n_ec_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) { (void)t; int c = 0; uint8_t...
- `n_ecdh` (function) `src/js_crypto.c:81` `static JSValue n_ecdh(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
- `n_ecdsa_sign` (function) `src/js_crypto.c:97` `static JSValue n_ecdsa_sign(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- int c = 0; size_t dn = 0, qn = 0; uint8_t z[WCR_MAX_SCALAR]; if (argc < 3 || to_int(ctx, argv[0], 0, WCR_CURVE_COUNT...
- `n_ecdsa_verify` (function) `src/js_crypto.c:112` `static JSValue n_ecdsa_verify(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- (void)t; int c = 0, h = 0; size_t dn = 0, qn = 0, mn = 0; uint8_t sig[2 * WCR_MAX_SCALAR]; if (argc < 5 ||...
- `n_hmac` (function) `src/js_crypto.c:124` `static JSValue n_hmac(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- /* (curve, hash, q, msg, sig) -> 1 / 0 / -1 static JSValue n_ecdsa_verify(JSContext *ctx, JSValueConst t, int argc...
- `scratch` (function) `src/js_crypto.c:136` `static uint8_t *scratch(JSContext *ctx, size_t n, size_t slack)` -- /* (hash, key, msg) -> mac static JSValue n_hmac(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {...
- `n_gcm` (function) `src/js_crypto.c:142` `static JSValue n_gcm(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- uint8_t out[WCR_MAX_DIGEST]; if (argc < 3 || to_int(ctx, argv[0], 0, WCR_HASH_COUNT - 1, &h) != 0) return JS_NULL...
- `n_cbc` (function) `src/js_crypto.c:160` `static JSValue n_cbc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- if (argc < 6 || to_int(ctx, argv[0], 0, 1, &enc) != 0 || to_int(ctx, argv[4], 4, 16, &tag) != 0) return JS_NULL...
- `n_ctr` (function) `src/js_crypto.c:176` `static JSValue n_ctr(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- int enc = 0; size_t kn = 0, in = 0, dn = 0, ol = 0; if (argc < 4 || to_int(ctx, argv[0], 0, 1, &enc) != 0) return...
- `n_hkdf` (function) `src/js_crypto.c:192` `static JSValue n_hkdf(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- int bits = 0; size_t kn = 0, cn = 0, dn = 0; if (argc < 4 || to_int(ctx, argv[2], 1, 128, &bits) != 0) return...
- `n_pbkdf2` (function) `src/js_crypto.c:208` `static JSValue n_pbkdf2(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- int h = 0, len = 0; size_t kn = 0, sn = 0, in = 0; uint8_t out[255 * WCR_MAX_DIGEST]; if (argc < 5 || to_int(ctx...
- `n_spki_enc` (function) `src/js_crypto.c:225` `static JSValue n_spki_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- size_t pn = 0, sn = 0; uint8_t out[1024]; if (argc < 5 || to_int(ctx, argv[0], 0, WCR_HASH_COUNT - 1, &h) != 0 ||...
- `n_spki_dec` (function) `src/js_crypto.c:238` `static JSValue n_spki_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- /* (curve, q) -> SPKI DER static JSValue n_spki_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {...
- `n_pkcs8_enc` (function) `src/js_crypto.c:252` `static JSValue n_pkcs8_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- static JSValue n_spki_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) { (void)t; size_t n = 0...
- `n_pkcs8_dec` (function) `src/js_crypto.c:268` `static JSValue n_pkcs8_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- int c = 0; size_t dn = 0, qn = 0, len = 0; uint8_t der[WCR_MAX_DER]; if (argc < 3 || to_int(ctx, argv[0], 0...
- `rsa_key` (function) `src/js_crypto.c:285` `static wrs_key *rsa_key(JSContext *ctx, JSValueConst v, int priv)`
- `rsa_free` (function) `src/js_crypto.c:296` `static void rsa_free(JSContext *ctx, wrs_key *k)`
- `n_rsa_gen` (function) `src/js_crypto.c:303` `static JSValue n_rsa_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- if (k == NULL) return NULL; k->priv = priv; k->len = n; memcpy(k->der, d, n); return k; } static void...
- `n_rsa_import` (function) `src/js_crypto.c:320` `static JSValue n_rsa_import(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- if (argc < 2 || to_int(ctx, argv[0], 1, (int)WRS_MAX_BITS, &bits) != 0 || to_int(ctx, argv[1], 1, 65537, &e) != 0)...
- `n_rsa_parts` (function) `src/js_crypto.c:333` `static JSValue n_rsa_parts(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- /* (priv, DER) -> the checked DER static JSValue n_rsa_import(JSContext *ctx, JSValueConst t, int argc, JSValueConst...
- `n_rsa_from` (function) `src/js_crypto.c:352` `static JSValue n_rsa_from(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- wrs_key *k = rsa_key(ctx, argv[1], priv); wrs_part *p = (wrs_part *)js_mallocz(ctx, WRS_PARTS * sizeof *p); JSValue...
- `n_rsa_oaep` (function) `src/js_crypto.c:373` `static JSValue n_rsa_oaep(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- size_t n = 0; const uint8_t *b = ab(ctx, argv[i], &n); while (b != NULL && n > 0 && *b == 0) { ++b; --n; } ok = b !=...
- `n_rsa_sign` (function) `src/js_crypto.c:391` `static JSValue n_rsa_sign(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- uint8_t out[WRS_MAX_MOD]; if (argc < 5 || to_int(ctx, argv[0], 0, 1, &enc) != 0 || to_int(ctx, argv[1], 0...
- `n_rsa_verify` (function) `src/js_crypto.c:406` `static JSValue n_rsa_verify(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- (void)t; int s = 0, h = 0, salt = 0; size_t n = 0, sn = 0; uint8_t sig[WRS_MAX_MOD]; if (argc < 5 || to_int(ctx...
- `jcr_install` (function) `src/js_crypto.c:614` `int jcr_install(JSContext *ctx, JSValueConst crypto, JSValueConst digest_fn)`

## src/js_cssom.c
Depends on: `include/css_computed.h`, `include/js_cssom.h`, `src/js_css_props.inc`, `src/js_native_internal.h`
- `out` (function) `src/js_cssom.c:126` `* was taken out (gone);`
- `jcso_ua_display` (function) `src/js_cssom.c:243` `static JSValue jcso_ua_display(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- "  var gcs=function getComputedStyle(el){ var pseudo=arguments[1];\n" "    if(!arguments.length) throw new...
- `jcso_prop` (function) `src/js_cssom.c:252` `static JSValue jcso_prop(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv, int mag...` -- static const char JCSO_COMPUTED[] = JCS_COMPUTED; static const char JCSO_PROTO[] = JCS_PROTO; static const char...
- `jcso_accessors` (function) `src/js_cssom.c:261` `static int jcso_accessors(JSContext *ctx, JSValueConst sp, JSValueConst pget, JSValueConst pset)`
- `jcso_install` (function) `src/js_cssom.c:285` `int jcso_install(js_context *jc)`

## src/js_cssrule.c
Depends on: `include/js_cssrule.h`, `src/js_native_internal.h`
- `jcu_install` (function) `src/js_cssrule.c:157` `int jcu_install(js_context *jc)`

## src/js_custom_elements.c
Depends on: `src/js_custom_elements.h`, `src/js_native_internal.h`
- `jdce_install` (function) `src/js_custom_elements.c:236` `int jdce_install(JSContext *ctx)`

## src/js_custom_elements.h
Imported by: `src/js_custom_elements.c`, `src/js_dom.c`
- `jdce_install` (function) `src/js_custom_elements.h:9` `int jdce_install(JSContext *ctx);`

## src/js_doc_all.c
Depends on: `include/js_doc_all.h`, `src/js_native_internal.h`
- `jda_flag` (function) `src/js_doc_all.c:47` `static JSValue jda_flag(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
- `jda_install` (function) `src/js_doc_all.c:53` `int jda_install(js_context *jc)`

## src/js_doc_write.c
Depends on: `include/js_doc_write.h`, `src/js_native_internal.h`
- `jdw_install` (function) `src/js_doc_write.c:71` `int jdw_install(js_context *jc)`

## src/js_dom.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_adopt.h`, `include/js_blob.h`, `include/js_collection.h`, `include/js_console.h`, `include/js_cssom.h`, `include/js_cssrule.h`, `include/js_doc_all.h`, `include/js_doc_write.h`, `include/js_dom.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_range.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_text.h`, `include/js_url.h`, `include/js_web.h`, `include/sel_syntax.h`, `include/web_storage.h`, `src/js_custom_elements.h`, `src/js_dom_ext.h`, `src/js_dom_internal.h`, `src/js_location_internal.h`, `src/js_native_internal.h`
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
- `m_remove_attribute` (function) `src/js_dom.c:376` `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,
                        ...`
- `m_set_inner_html` (function) `src/js_dom.c:388` `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_get_inner_html` (function) `src/js_dom.c:404` `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...` -- innerHTML getter (2026-07-11): serializes the node's children (bounded in dom.c; * over-cap or invalid handle yields...
- `m_quirks` (function) `src/js_dom.c:455` `static JSValue m_quirks(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.rect(h): [x, y, w, h, scrollWidth, scrollHeight, scrollTop, scrollTopMax, clientWidth, clientHeight...
- `m_rect` (function) `src/js_dom.c:461` `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_computed` (function) `src/js_dom.c:494` `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.computed(h, prop): the cascade's computed value of `prop` (kebab-case) for h as a string, "" for an unknown...
- `m_at` (function) `src/js_dom.c:516` `static JSValue m_at(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- prop = JS_ToCString(ctx, argv[1]); if (prop == NULL) return JS_EXCEPTION; } char buf[JD_COMPUTED_VALUE_MAX]; buf[0]...
- `m_sheet_off` (function) `src/js_dom.c:531` `static JSValue m_sheet_off(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- (void)this_val; double x = 0, y = 0; if (argc < 2 || JS_ToFloat64(ctx, &x, argv[0]) != 0 || JS_ToFloat64(ctx, &y...
- `m_link_sheet` (function) `src/js_dom.c:541` `static JSValue m_link_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.linkSheet(h, op, text): op 0 = the state (JD_LS_*), 1 = the author's text or null, 2 = text * replaces it.
- `m_focused` (function) `src/js_dom.c:558` `static JSValue m_focused(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- int32_t op = 0; if (argc < 2 || jd_handle(ctx, argv[0], &h) < 0 || JS_ToInt32(ctx, &op, argv[1]) != 0) return...
- `m_mutations` (function) `src/js_dom.c:576` `static JSValue m_mutations(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_scrollers` (function) `src/js_dom.c:597` `static JSValue m_scrollers(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- static JSValue m_viewport(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) { (void)this_val...
- `m_query_selector` (function) `src/js_dom.c:622` `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,
                          ...` -- return a; } /* --- install --- typedef struct jd_method { const char *name; JSCFunction *fn; int          nargs; }...
- `m_sel_ok` (function) `src/js_dom.c:636` `static JSValue m_sel_ok(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.selOk(sel): sel is a well-formed selectors string (spec/sel_syntax.md); the page-facing * wrappers throw...
- `query_all` (function) `src/js_dom.c:651` `static JSValue query_all(JSContext *ctx, JSValueConst *argv, int deep)` -- __dom.querySelectorAll(root, sel) -> array of handles, in root's own tree (a page query); __dom.queryAllDeep pierces...
- `m_query_selector_all` (function) `src/js_dom.c:685` `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,
                      ...`
- `m_query_all_deep` (function) `src/js_dom.c:691` `static JSValue m_query_all_deep(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_matches` (function) `src/js_dom.c:697` `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,
                         int argc...`
- `m_closest` (function) `src/js_dom.c:709` `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,
                         int argc...`
- `m_attr_names` (function) `src/js_dom.c:721` `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,
                            in...`
- `jd_is_mutator` (function) `src/js_dom.c:802` `static int jd_is_mutator(const char *name)`
- `jd_freeze_mutators` (function) `src/js_dom.c:808` `static int jd_freeze_mutators(JSContext *jsctx)`
- `table` (function) `src/js_dom.c:847` `* a table (__dom.viewport() non-null);`
- `attrNames` (function) `src/js_dom.c:942` `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so
     * a missing '...`
- `scripts` (function) `src/js_dom.c:1154` `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...`
- `context` (function) `src/js_dom.c:1184` `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...`
- `line` (function) `src/js_dom.c:1220` `* Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */ " var NLN=new WeakMap(), NC=new...`
- `enough` (function) `src/js_dom.c:1320` `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...`
- `ms` (function) `src/js_dom.c:1481` `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);`
- `cancels` (function) `src/js_dom.c:1711` `* cancels (HTML 4.10.5.4 legacy pre-activation);`
- `empty` (function) `src/js_dom.c:1731` `* inert: DOM interface constructors are empty (instanceof yields false, harmless);`
- `geometry` (function) `src/js_dom.c:1733` `* constant geometry (zero real leak);`
- `size` (function) `src/js_dom.c:1736` `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);`
- `js_env` (function) `src/js_dom.c:1739` `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the
 * document shim (uses...`
- `jd_install` (function) `src/js_dom.c:2147` `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)`
- `jd_rebind` (function) `src/js_dom.c:2238` `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)`
- `jd_flush_custom_elements` (function) `src/js_dom.c:2248` `void jd_flush_custom_elements(js_context *ctx)`
- `jd_install_console` (function) `src/js_dom.c:2266` `jd_status jd_install_console(js_context *ctx, fb_buffer *log)`
- `jd_set_computed` (function) `src/js_dom.c:2275` `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)`
- `jd_set_rect` (function) `src/js_dom.c:2286` `jd_status jd_set_rect(js_context *ctx, jd_rect_fn fn, void *fn_ctx)`
- `jd_set_link_sheet` (function) `src/js_dom.c:2296` `jd_status jd_set_link_sheet(js_context *ctx, jd_link_sheet_fn fn, void *fn_ctx)`
- `jd_set_point` (function) `src/js_dom.c:2306` `jd_status jd_set_point(js_context *ctx, jd_point_fn fn, void *fn_ctx)`
- `jd_set_geometry` (function) `src/js_dom.c:2316` `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)`

## src/js_dom_ext.c
Depends on: `include/js_dom.h`, `include/js_dynscript.h`, `include/js_sandbox.h`, `src/js_dom_ext.h`, `src/js_native_internal.h`
- `identity` (function) `src/js_dom_ext.c:112` `* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*...`
- `one` (function) `src/js_dom_ext.c:278` `* cascade parses one (spec/js_dom.md 7k.1). A root with no <style> yet keeps its own id. */ " var...`
- `id` (function) `src/js_dom_ext.c:299` `* reddit and left hosts on a stale scope id (spec/js_dom.md 7k.1). */
    "  g.__shRoots=function()`
- `registration` (function) `src/js_dom_ext.c:548` `* registration (options, attributeFilter, subtree) and delivered in one microtask. An
 * observer...`
- `cancels` (function) `src/js_dom_ext.c:1147` `* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);`
- `run` (function) `src/js_dom_ext.c:1501` `static int run(JSContext *ctx, const char *src, size_t len, const char *name)`
- `focus` (function) `src/js_dom_ext.c:1513` `* focus() did nothing and activeElement was always <body>. */
static const char JDX_FOCUS_SHIM[] ...`
- `jdx_install` (function) `src/js_dom_ext.c:1633` `int jdx_install(JSContext *ctx)`
- `jd_install_repl_api` (function) `src/js_dom_ext.c:1643` `jd_status jd_install_repl_api(js_context *ctx)`
- `jd_set_repl_css` (function) `src/js_dom_ext.c:1651` `jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)`
- `jd_install_geolocation` (function) `src/js_dom_ext.c:1664` `jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)`
- `jd_install_indexeddb` (function) `src/js_dom_ext.c:1681` `jd_status jd_install_indexeddb(js_context *ctx)`

## src/js_dom_ext.h
Imported by: `src/js_dom.c`, `src/js_dom_ext.c`
- `jdx_install` (function) `src/js_dom_ext.h:10` `int jdx_install(JSContext *ctx);`

## src/js_dom_internal.h
Depends on: `include/dom.h`, `include/js_dom.h`
Imported by: `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`
- `jd_opaque_get` (function) `src/js_dom_internal.h:11` `jd_opaque *jd_opaque_get(JSContext *ctx);`
- `jd_idx` (function) `src/js_dom_internal.h:12` `dom_index *jd_idx(JSContext *ctx);`
- `jd_handle` (function) `src/js_dom_internal.h:14` `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out);` -- Private to the js_dom family (js_dom.c, js_fetch.c, js_events.c, js_embed.c): * the context accessors every native...

## src/js_dynscript.c
Depends on: `include/js_dynscript.h`, `src/js_native_internal.h`
- `order` (function) `src/js_dynscript.c:20` `* run in insertion order (HTML's "list of scripts that will execute in order as soon as
 * possib...`
- `eval_as` (function) `src/js_dynscript.c:96` `static JSValue eval_as(JSContext *ctx, int argc, JSValueConst *argv, int flags)`
- `m_run` (function) `src/js_dynscript.c:125` `static JSValue m_run(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- memcpy(base, name, n); base[n] = '\0'; JSValue meta = JS_GetImportMeta(ctx, (JSModuleDef *)JS_VALUE_GET_PTR(r)); if...
- `m_module` (function) `src/js_dynscript.c:134` `static JSValue m_module(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- JS_FreeCString(ctx, code); return r; } /* run(code, name): a classic script, a program of its own. static JSValue...
- `m_checkpoint` (function) `src/js_dynscript.c:139` `static JSValue m_checkpoint(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
- `jds_install` (function) `src/js_dynscript.c:156` `int jds_install(JSContext *ctx)`

## src/js_embed.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_sandbox.h`, `include/video_scan.h`, `src/js_dom_internal.h`, `src/js_native_internal.h`
- `try_create_iframe_from_script` (function) `src/js_embed.c:88` `static int try_create_iframe_from_script(dom_index *idx,
                                        ...` -- Scans an inline script body for `video[N]` or `video_data` assignment and extracts the first usable iframe src.
- `jd_video_from_scripts` (function) `src/js_embed.c:205` `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts,
                   ...`
- `jd_inject_video_shim` (function) `src/js_embed.c:244` `jd_status jd_inject_video_shim(js_context *ctx)`
- `jd_process_iframes` (function) `src/js_embed.c:255` `void jd_process_iframes(js_context *ctx, dom_index *idx,
                        jd_fetch_fn fn, ...`


Next: [API_p20.md](API_p20.md)
