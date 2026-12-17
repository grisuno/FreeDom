# Symbols (page 19 of 27)
Previous: [SYMBOLS_p18.md](SYMBOLS_p18.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `tsh_local_handle` | function | `src/text_shape.c:657` | `int tsh_local_handle(const char *list)` |
| `tsh_measure` | function | `src/text_shape.c:1109` | `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)` |
| `tsh_measure_slot` | struct | `src/text_shape.c:1099` | `` |
| `tsh_pick_family` | function | `src/text_shape.c:537` | `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,         ...` |
| `tsh_pick_from_list` | function | `src/text_shape.c:516` | `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,                   ...` |
| `tsh_ready` | function | `src/text_shape.c:708` | `int tsh_ready(void)` |
| `tsh_segment` | function | `src/text_shape.c:795` | `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,                 tsh_...` |
| `tsh_shape` | function | `src/text_shape.c:713` | `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,                 ...` |
| `tsh_shutdown` | function | `src/text_shape.c:1157` | `void tsh_shutdown(void)` |
| `tsh_web` | struct | `src/text_shape.c:274` | `` |
| `tsh_webfont_clear` | function | `src/text_shape.c:466` | `void tsh_webfont_clear(void)` |
| `tsh_webfont_register` | function | `src/text_shape.c:409` | `int tsh_webfont_register(const char *name,                          const unsigned char *bytes, s...` |
| `used` | type_alias | `src/text_shape.c:273` | `typedef struct tsh_web { int used;` |
| `utf8_next` | function | `src/text_shape.c:763` | `static unsigned utf8_next(const char *s, size_t n, size_t *len)` |
| `web_entry_free` | function | `src/text_shape.c:284` | `static void web_entry_free(tsh_web *w)` |
| `web_find` | function | `src/text_shape.c:472` | `static tsh_entry *web_find(unsigned h, int bold, int italic)` |
| `web_magic_ok` | function | `src/text_shape.c:295` | `static int web_magic_ok(const unsigned char *b, size_t n)` |
| `web_make_entry` | function | `src/text_shape.c:352` | `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, int bold,     ...` |
| `tf_backspace` | function | `src/textfield.c:47` | `void tf_backspace(tf_field *f)` |
| `tf_clear` | function | `src/textfield.c:20` | `void tf_clear(tf_field *f)` |
| `tf_cursor` | function | `src/textfield.c:91` | `size_t tf_cursor(const tf_field *f)` |
| `tf_delete` | function | `src/textfield.c:55` | `void tf_delete(tf_field *f)` |
| `tf_end` | function | `src/textfield.c:78` | `void tf_end(tf_field *f)` |
| `tf_home` | function | `src/textfield.c:73` | `void tf_home(tf_field *f)` |
| `tf_insert` | function | `src/textfield.c:35` | `tf_status tf_insert(tf_field *f, char c)` |
| `tf_len` | function | `src/textfield.c:87` | `size_t tf_len(const tf_field *f)` |
| `tf_move` | function | `src/textfield.c:62` | `void tf_move(tf_field *f, long delta)` |
| `tf_set` | function | `src/textfield.c:24` | `tf_status tf_set(tf_field *f, const char *s)` |
| `tf_text` | function | `src/textfield.c:83` | `const char *tf_text(const tf_field *f)` |
| `whole` | function | `src/textfield.c:6` | `* the buffer is rejected whole (fail closed), never applied partially.  */  #include "textfield.h...` |
| `bounded_len` | function | `src/tls_impersonate.c:25` | `static size_t bounded_len(const char *s, size_t max)` |
| `get_bytes` | function | `src/tls_impersonate.c:89` | `static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len)` |
| `get_str` | function | `src/tls_impersonate.c:103` | `static char *get_str(ti_rd *r, size_t cap)` |
| `get_u32` | function | `src/tls_impersonate.c:70` | `static uint32_t get_u32(ti_rd *r)` |
| `get_u64` | function | `src/tls_impersonate.c:80` | `static uint64_t get_u64(ti_rd *r)` |
| `get_u8` | function | `src/tls_impersonate.c:65` | `static uint8_t get_u8(ti_rd *r)` |
| `put_blob` | function | `src/tls_impersonate.c:53` | `static void put_blob(ti_wr *w, const uint8_t *b, size_t n)` |
| `put_u32` | function | `src/tls_impersonate.c:40` | `static void put_u32(ti_wr *w, uint32_t v)` |
| `put_u64` | function | `src/tls_impersonate.c:48` | `static void put_u64(ti_wr *w, uint64_t v)` |
| `put_u8` | function | `src/tls_impersonate.c:35` | `static void put_u8(ti_wr *w, uint8_t v)` |
| `ti_decode_req` | function | `src/tls_impersonate.c:140` | `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out)` |
| `ti_decode_resp` | function | `src/tls_impersonate.c:196` | `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out)` |
| `ti_encode_req` | function | `src/tls_impersonate.c:122` | `size_t ti_encode_req(const ti_req *r, uint8_t *out, size_t out_cap)` |
| `ti_encode_resp` | function | `src/tls_impersonate.c:177` | `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap)` |
| `ti_rd` | struct | `src/tls_impersonate.c:63` | `` |
| `ti_req_free` | function | `src/tls_impersonate.c:166` | `void ti_req_free(ti_req *r)` |
| `ti_resp_free` | function | `src/tls_impersonate.c:230` | `void ti_resp_free(ti_resp *r)` |
| `ti_should_impersonate` | function | `src/tls_impersonate.c:18` | `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled,                           i...` |
| `ti_wr` | struct | `src/tls_impersonate.c:33` | `` |
| `valid_profile` | function | `src/tls_impersonate.c:116` | `static int valid_profile(int p)` |
| `layout_push` | function | `src/ui_layout.c:13` | `static int layout_push(ui_layout *lay, size_t offset, size_t len)` |
| `ui_clamp_scroll` | function | `src/ui_layout.c:99` | `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines)` |
| `ui_layout_free` | function | `src/ui_layout.c:91` | `void ui_layout_free(ui_layout *lay)` |
| `ui_wrap_text` | function | `src/ui_layout.c:27` | `ui_status ui_wrap_text(const char *text, size_t len, size_t max_cols, ui_layout *out)` |
| `_POSIX_C_SOURCE` | macro | `src/url.c:9` | `#define _POSIX_C_SOURCE` |
| `append_query_encoded` | function | `src/url.c:229` | `static int append_query_encoded(char *out, size_t outsz, const char *src)` |
| `assumed` | function | `src/url.c:254` | `* assumed (the caller already routed whitespace to search). */ static int looks_like_host(const c...` |
| `build_search` | function | `src/url.c:303` | `static url_status build_search(const char *query, char *out, size_t outsz)` |
| `cat_checked` | function | `src/url.c:40` | `static int cat_checked(char *out, size_t outsz, const char *src)` |
| `ci_prefix` | function | `src/url.c:20` | `static int ci_prefix(const char *haystack, const char *prefix)` |
| `copy_bounded` | function | `src/url.c:645` | `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,              ...` |
| `copy_checked` | function | `src/url.c:32` | `static int copy_checked(char *out, size_t outsz, const char *src)` |
| `dir_len` | function | `src/url.c:159` | `static size_t dir_len(const char *base)` |
| `host_equals` | function | `src/url.c:378` | `static int host_equals(const url_parts *p, const char *want)` |
| `is_space` | function | `src/url.c:218` | `static int is_space(int c)` |
| `is_unreserved` | function | `src/url.c:222` | `static int is_unreserved(int c)` |
| `ncat_checked` | function | `src/url.c:49` | `static int ncat_checked(char *out, size_t outsz, const char *src, size_t n)` |
| `out_pop_segment` | function | `src/url.c:102` | `static void out_pop_segment(char *out, size_t *olen)` |
| `query_find_q` | function | `src/url.c:393` | `static const char *query_find_q(const char *search, size_t len, size_t *vlen)` |
| `url_authority_len` | function | `src/url.c:91` | `size_t url_authority_len(const char *url)` |
| `url_extract_userinfo` | function | `src/url.c:431` | `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,                        ...` |
| `url_file_path` | function | `src/url.c:531` | `const char *url_file_path(const char *s)` |
| `url_has_scheme` | function | `src/url.c:59` | `int url_has_scheme(const char *s)` |
| `url_history_target` | function | `src/url.c:654` | `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_is_extension` | function | `src/url.c:718` | `int url_is_extension(const char *s)` |
| `url_is_file` | function | `src/url.c:525` | `int url_is_file(const char *s)` |
| `url_is_https` | function | `src/url.c:73` | `int url_is_https(const char *s)` |
| `url_omnibox` | function | `src/url.c:309` | `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)` |
| `url_remove_dot_segments` | function | `src/url.c:109` | `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)` |
| `url_resolve_extension` | function | `src/url.c:725` | `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_resolve_file` | function | `src/url.c:535` | `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_resolve_https` | function | `src/url.c:170` | `url_status url_resolve_https(const char *base, const char *ref,                              char...` |
| `url_search_rewrite` | function | `src/url.c:411` | `url_status url_search_rewrite(const char *url, char *out, size_t outsz)` |
| `url_split` | function | `src/url.c:584` | `url_status url_split(const char *url, url_parts *out)` |
| `url_split_location` | function | `src/url.c:688` | `url_status url_split_location(const char *url, url_parts *out)` |
| `url_validate_https` | function | `src/url.c:80` | `url_status url_validate_https(const char *url)` |
| `LX` | macro | `src/url_whatwg.c:11` | `#define LX(s)` |
| `MARK_N` | macro | `src/url_whatwg.c:43` | `#define MARK_N` |
| `contains` | function | `src/url_whatwg.c:60` | `static int contains(const char *s, size_t n, const char *pat, size_t pn)` |
| `emit` | function | `src/url_whatwg.c:128` | `static int emit(sink *k, const mark *m, uw_span *out)` |
| `enc` | type_alias | `src/url_whatwg.c:44` | `typedef struct mark { char raw[4], enc[10];` |
| `fill` | function | `src/url_whatwg.c:164` | `static uw_status fill(const lxb_url_t *url, const mark *m, uw_url *out)` |
| `has_lone` | function | `src/url_whatwg.c:54` | `static int has_lone(const char *s, size_t n)` |
| `has_tuple_origin` | function | `src/url_whatwg.c:136` | `static int has_tuple_origin(const uw_span *proto)` |
| `is_hex` | function | `src/url_whatwg.c:46` | `static int is_hex(char c)` |
| `lone_percent` | function | `src/url_whatwg.c:50` | `static int lone_percent(const char *s, size_t n, size_t i)` |
| `mark` | struct | `src/url_whatwg.c:44` | `` |
| `mark_pick` | function | `src/url_whatwg.c:67` | `static int mark_pick(mark *m, const char *a, size_t an, const char *b, size_t bn)` |
| `marked` | function | `src/url_whatwg.c:86` | `static char *marked(const mark *m, const char *s, size_t n, size_t *out_n)` |
| `origin_of` | function | `src/url_whatwg.c:143` | `static int origin_of(uw_url *u, int nested)` |
| `parser_close` | function | `src/url_whatwg.c:206` | `static void parser_close(lxb_url_parser_t *p)` |
| `parser_open` | function | `src/url_whatwg.c:200` | `static lxb_url_parser_t *parser_open(void)` |
| `put` | function | `src/url_whatwg.c:16` | `static void put(sink *k, const char *d, size_t n)` |
| `sink` | struct | `src/url_whatwg.c:14` | `` |
| `sink_cb` | function | `src/url_whatwg.c:31` | `static lxb_status_t sink_cb(const lxb_char_t *data, size_t len, void *ctx)` |
| `unmark` | function | `src/url_whatwg.c:100` | `static void unmark(const mark *m, sink *k)` |
| `uw_free` | function | `src/url_whatwg.c:292` | `void uw_free(uw_url *u)` |
| `uw_parse` | function | `src/url_whatwg.c:212` | `uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out)` |
| `uw_set` | function | `src/url_whatwg.c:241` | `uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n)` |
| `valid_utf8` | function | `src/url_whatwg.c:113` | `static int valid_utf8(const char *s, size_t n)` |
| `finite4` | function | `src/video_controls.c:7` | `static int finite4(double a, double b, double c, double d)` |
| `in_rect` | function | `src/video_controls.c:11` | `static int in_rect(const vcl_rect *r, double px, double py)` |
| `vcl_clamp_frac` | function | `src/video_controls.c:34` | `double vcl_clamp_frac(double f)` |
| `vcl_format_time` | function | `src/video_controls.c:99` | `size_t vcl_format_time(double seconds, char *buf, size_t cap)` |
| `vcl_hit` | function | `src/video_controls.c:39` | `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,             ...` |
| `vcl_layout` | function | `src/video_controls.c:15` | `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)` |
| `vcl_position` | function | `src/video_controls.c:90` | `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)` |
| `vcl_seg_duration` | function | `src/video_controls.c:54` | `double vcl_seg_duration(double d)` |
| `vcl_segment_at` | function | `src/video_controls.c:66` | `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)` |
| `vcl_segment_start` | function | `src/video_controls.c:82` | `double vcl_segment_start(const hls_playlist *pl, size_t idx)` |
| `vcl_total` | function | `src/video_controls.c:59` | `double vcl_total(const hls_playlist *pl)` |
| `vpk_first_video` | function | `src/video_pick.c:15` | `const char *vpk_first_video(const pv_view *v)` |
| `vpk_for_frame` | function | `src/video_pick.c:35` | `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)` |
| `vpk_own_player` | function | `src/video_pick.c:26` | `int vpk_own_player(const pv_view *v)` |
| `vsc_document` | function | `src/video_scan.c:11` | `int vsc_document(const char *body, size_t blen, char *out, size_t outsz)` |
| `WG_HDR` | macro | `src/wamr_glue.c:65` | `#define WG_HDR` |
| `configuration` | function | `src/wamr_glue.c:3` | `* configuration (WAMR_CFLAGS);` |
| `memcpy` | function | `src/wamr_glue.c:71` | `memcpy(p, &(size_t)` |
| `memcpy` | function | `src/wamr_glue.c:94` | `memcpy(q, &(size_t)` |
| `rt_of` | function | `src/wamr_glue.c:16` | `static wasm_module_inst_t rt_of(struct wasm_instance_t *inst)` |
| `wg_engine_new` | function | `src/wamr_glue.c:99` | `struct wasm_engine_t *wg_engine_new(size_t budget)` |
| `wg_free` | function | `src/wamr_glue.c:76` | `static void wg_free(void *ptr)` |
| `wg_heap_used` | function | `src/wamr_glue.c:109` | `size_t wg_heap_used(void)` |
| `wg_malloc` | function | `src/wamr_glue.c:67` | `static void *wg_malloc(unsigned int size)` |
| `wg_memory` | function | `src/wamr_glue.c:29` | `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)` |
| `wg_memory_grow` | function | `src/wamr_glue.c:42` | `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)` |
| `wg_prime_stack` | function | `src/wamr_glue.c:57` | `void wg_prime_stack(void)` |
| `wg_quiet` | function | `src/wamr_glue.c:53` | `void wg_quiet(void)` |
| `wg_realloc` | function | `src/wamr_glue.c:85` | `static void *wg_realloc(void *ptr, unsigned int size)` |
| `wg_set_budget` | function | `src/wamr_glue.c:20` | `int wg_set_budget(struct wasm_instance_t *inst, int instructions)` |
| `check` | function | `src/web_storage.c:65` | `static int check(const char *blob, size_t len, size_t *bytes_out)` |
| `find` | function | `src/web_storage.c:118` | `static wst_origin *find(const wst_db *db, const char *origin)` |
| `get_u32` | function | `src/web_storage.c:25` | `static uint32_t get_u32(const unsigned char *p)` |
| `key_cmp` | function | `src/web_storage.c:56` | `static int key_cmp(const void *a, const void *b)` |
| `key_ref` | struct | `src/web_storage.c:54` | `` |
| `put_u32` | function | `src/web_storage.c:201` | `static void put_u32(char *b, uint32_t v)` |
| `utf8_ok` | function | `src/web_storage.c:32` | `static int utf8_ok(const unsigned char *s, size_t n)` |
| `wst_db` | struct | `src/web_storage.c:20` | `` |
| `wst_decode_check` | function | `src/web_storage.c:101` | `int wst_decode_check(const char *blob, size_t len)` |
| `wst_encode` | function | `src/web_storage.c:125` | `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)` |
| `wst_foreach` | function | `src/web_storage.c:181` | `int wst_foreach(const char *blob, size_t len,                 void (*fn)(void *ctx, const char *k...` |
| `wst_free` | function | `src/web_storage.c:109` | `void wst_free(wst_db *db)` |
| `wst_new` | function | `src/web_storage.c:105` | `wst_db *wst_new(void)` |
| `wst_origin` | struct | `src/web_storage.c:12` | `` |
| `wst_origin_bytes` | function | `src/web_storage.c:175` | `size_t wst_origin_bytes(const wst_db *db, const char *origin)` |
| `wst_pack` | function | `src/web_storage.c:206` | `int wst_pack(const char *const *keys, const size_t *klens,              const char *const *vals, ...` |
| `wst_replace` | function | `src/web_storage.c:140` | `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)` |
| `wc_derive` | function | `src/webcaps.c:17` | `wc_caps wc_derive(wc_input in)` |
| `wc_from_flags` | function | `src/webcaps.c:46` | `wc_caps wc_from_flags(bool js, bool css, bool images)` |
| `wc_render_caps` | function | `src/webcaps.c:57` | `rdp_caps wc_render_caps(wc_caps c)` |
| `wc_safe` | function | `src/webcaps.c:12` | `wc_caps wc_safe(void)` |
| `wc_tick_quota` | function | `src/webcaps.c:64` | `int wc_tick_quota(const wc_caps *c)` |
| `aes` | function | `src/webcrypto.c:209` | `static const EVP_CIPHER *aes(size_t klen, const char *mode)` |
| `curve_of` | function | `src/webcrypto.c:76` | `static wcr_curve curve_of(EVP_PKEY *pkey)` |
| `ec_key` | function | `src/webcrypto.c:31` | `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)` |
| `ec_parts` | function | `src/webcrypto.c:60` | `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)` |
| `p1363_from_der` | function | `src/webcrypto.c:142` | `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)` |
| `wcr_aes_cbc` | function | `src/webcrypto.c:259` | `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...` |
| `wcr_aes_ctr` | function | `src/webcrypto.c:277` | `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,      ...` |
| `wcr_aes_gcm` | function | `src/webcrypto.c:218` | `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,       ...` |
| `wcr_ec_check` | function | `src/webcrypto.c:96` | `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)` |
| `wcr_ec_generate` | function | `src/webcrypto.c:88` | `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)` |
| `wcr_ec_pair_check` | function | `src/webcrypto.c:103` | `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)` |
| `wcr_ecdh` | function | `src/webcrypto.c:110` | `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)` |
| `wcr_ecdsa_sign` | function | `src/webcrypto.c:153` | `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,                  ...` |
| `wcr_ecdsa_verify` | function | `src/webcrypto.c:170` | `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,    ...` |
| `wcr_hash_len` | function | `src/webcrypto.c:23` | `size_t wcr_hash_len(wcr_hash h)` |
| `wcr_hkdf` | function | `src/webcrypto.c:303` | `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,           ...` |
| `wcr_hmac` | function | `src/webcrypto.c:200` | `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...` |
| `wcr_pbkdf2` | function | `src/webcrypto.c:323` | `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,         ...` |
| `wcr_pkcs8_decode` | function | `src/webcrypto.c:377` | `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)` |
| `wcr_pkcs8_encode` | function | `src/webcrypto.c:363` | `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...` |
| `wcr_point_len` | function | `src/webcrypto.c:22` | `size_t wcr_point_len(wcr_curve c)` |
| `wcr_prime` | function | `src/webcrypto.c:395` | `void wcr_prime(void)` |
| `wcr_random` | function | `src/webcrypto.c:25` | `int wcr_random(uint8_t *out, size_t n)` |
| `wcr_scalar_len` | function | `src/webcrypto.c:21` | `size_t wcr_scalar_len(wcr_curve c)` |
| `wcr_spki_decode` | function | `src/webcrypto.c:348` | `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)` |
| `wcr_spki_encode` | function | `src/webcrypto.c:335` | `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)` |
| `SLIT` | macro | `src/webext.c:677` | `#define SLIT(s, lit)` |
| `SLIT` | function | `src/webext.c:701` | `SLIT(&s, "(function()` |
| `WX_HDR` | macro | `src/webext.c:11` | `#define WX_HDR` |
| `WX_ID_MAX` | macro | `src/webext.c:10` | `#define WX_ID_MAX` |
| `WX_ITEM_HDR` | macro | `src/webext.c:12` | `#define WX_ITEM_HDR` |
| `WX_MAX_PATH_LEN` | macro | `src/webext.c:9` | `#define WX_MAX_PATH_LEN` |
| `WX_MAX_PATTERN_LEN` | macro | `src/webext.c:8` | `#define WX_MAX_PATTERN_LEN` |
| `any_glob` | function | `src/webext.c:173` | `static int any_glob(const wx_list *l, const char *url)` |
| `any_pattern` | function | `src/webext.c:168` | `static int any_pattern(const wx_list *l, const char *url)` |
| `cscript_free` | function | `src/webext.c:220` | `static void cscript_free(wx_cscript *c)` |
| `dup_n` | function | `src/webext.c:16` | `static char *dup_n(const char *s, size_t n)` |
| `eq_ci` | function | `src/webext.c:27` | `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)` |
| `gecko_id` | function | `src/webext.c:269` | `static const char *gecko_id(const jsl_doc *d, int root)` |
| `has_permission` | function | `src/webext.c:290` | `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)` |
| `ident_ok` | function | `src/webext.c:679` | `static int ident_ok(const char *c)` |
| `le32` | function | `src/webext.c:432` | `static void le32(uint8_t *p, uint32_t v)` |
| `list_free` | function | `src/webext.c:33` | `static void list_free(wx_list *l)` |
| `lower` | function | `src/webext.c:25` | `static char lower(char c)` |
| `message_of` | function | `src/webext.c:391` | `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)` |
| `name_char` | function | `src/webext.c:387` | `static int name_char(char c)` |
| `rd32` | function | `src/webext.c:433` | `static uint32_t rd32(const uint8_t *p)` |
| `read_cscript` | function | `src/webext.c:226` | `static int read_cscript(const jsl_doc *d, int o, wx_cscript *c)` |
| `read_dnr` | function | `src/webext.c:301` | `static int read_dnr(const jsl_doc *d, int root, wx_list *l)` |
| `sanitized_id` | function | `src/webext.c:248` | `static char *sanitized_id(const char *s, int braces)` |
| `sbuf` | struct | `src/webext.c:659` | `` |
| `scheme_is` | function | `src/webext.c:108` | `static int scheme_is(const url_parts *u, const char *s)` |
| `split_url` | function | `src/webext.c:80` | `static int split_url(const char *url, url_parts *u)` |
| `sput` | function | `src/webext.c:661` | `static void sput(sbuf *s, const char *t, size_t l)` |
| `star_match` | function | `src/webext.c:41` | `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)` |
| `text_field` | function | `src/webext.c:262` | `static char *text_field(const jsl_doc *d, int root, const char *key)` |
| `url_no_fragment` | function | `src/webext.c:166` | `static size_t url_no_fragment(const char *url)` |
| `url_parts` | struct | `src/webext.c:74` | `` |
| `web_scheme` | function | `src/webext.c:110` | `static int web_scheme(const url_parts *u)` |
| `wx_buf_add` | function | `src/webext.c:439` | `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...` |
| `wx_buf_free` | function | `src/webext.c:437` | `void wx_buf_free(wx_buf *b)` |
| `wx_buf_init` | function | `src/webext.c:435` | `void wx_buf_init(wx_buf *b)` |
| `wx_buf_mark` | function | `src/webext.c:467` | `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)` |
| `wx_buf_rollback` | function | `src/webext.c:472` | `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)` |
| `wx_buf_take` | function | `src/webext.c:478` | `uint8_t *wx_buf_take(wx_buf *b, size_t *len)` |
| `wx_bundle_decode` | function | `src/webext.c:506` | `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)` |
| `wx_bundle_ext_mask` | function | `src/webext.c:489` | `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)` |
| `wx_cscript_applies` | function | `src/webext.c:182` | `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)` |
| `wx_glob` | function | `src/webext.c:161` | `int wx_glob(const char *glob, const char *url)` |
| `wx_i18n_expand` | function | `src/webext.c:401` | `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)` |
| `wx_js_program` | function | `src/webext.c:729` | `char *wx_js_program(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, size_t *len)` |
| `wx_js_program_ch` | function | `src/webext.c:688` | `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,           ...` |
| `wx_manifest_free` | function | `src/webext.c:279` | `void wx_manifest_free(wx_manifest *m)` |
| `wx_manifest_parse` | function | `src/webext.c:345` | `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)` |
| `wx_match_pattern` | function | `src/webext.c:114` | `int wx_match_pattern(const char *pattern, const char *url)` |
| `wx_path_ok` | function | `src/webext.c:55` | `int wx_path_ok(const char *rel)` |
| `WXS_MAX_REDIRECTS` | macro | `src/webext_store.c:50` | `#define WXS_MAX_REDIRECTS` |
| `WXS_MAX_RULES_FILE` | macro | `src/webext_store.c:49` | `#define WXS_MAX_RULES_FILE` |
| `_GNU_SOURCE` | macro | `src/webext_store.c:1` | `#define _GNU_SOURCE` |
| `dfd` | type_alias | `src/webext_store.c:30` | `typedef struct wxs_src { int dfd;` |
| `dnr_type_of` | function | `src/webext_store.c:491` | `static dnr_type dnr_type_of(int dest)` |
| `dyn_free` | function | `src/webext_store.c:140` | `static void dyn_free(wxs_dyn *d)` |
| `entries_free` | function | `src/webext_store.c:132` | `static void entries_free(wxs_entry *en, const wx_manifest *m)` |
| `ext_free` | function | `src/webext_store.c:147` | `static void ext_free(wxs_ext *x)` |
| `files_free` | function | `src/webext_store.c:124` | `static void files_free(wxs_file *f, size_t n)` |
| `load_dnr` | function | `src/webext_store.c:236` | `static void load_dnr(wxs_store *s, const wxs_src *src, const char *name, int ext, wxs_ext *x)` |
| `load_into` | function | `src/webext_store.c:330` | `static void load_into(wxs_store *s, const char *root)` |
| `load_one` | function | `src/webext_store.c:264` | `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)` |
| `m` | type_alias | `src/webext_store.c:34` | `typedef struct wxs_ext { wx_manifest m;` |
| `m` | type_alias | `src/webext_store.c:54` | `typedef struct wxs_dyn { wx_manifest m;` |
| `messages_of` | function | `src/webext_store.c:174` | `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)` |
| `name_cmp` | function | `src/webext_store.c:328` | `static int name_cmp(const void *a, const void *b)` |
| `package_suffix` | function | `src/webext_store.c:191` | `static const char *package_suffix(const char *name)` |
| `read_beneath` | function | `src/webext_store.c:70` | `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)` |
| `read_list` | function | `src/webext_store.c:161` | `static wxs_file *read_list(const wxs_src *src, const wx_list *l)` |
| `src_close` | function | `src/webext_store.c:228` | `static void src_close(wxs_src *src, char *pkg)` |
| `src_read` | function | `src/webext_store.c:115` | `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)` |
| `store_new` | function | `src/webext_store.c:352` | `static wxs_store *store_new(void)` |
| `wxs_bg_bundle` | function | `src/webext_store.c:563` | `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_bg_doc` | function | `src/webext_store.c:580` | `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_bundle_for` | function | `src/webext_store.c:407` | `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)` |
| `wxs_count` | function | `src/webext_store.c:385` | `size_t wxs_count(const wxs_store *s)` |
| `wxs_dyn` | struct | `src/webext_store.c:54` | `` |
| `wxs_entry` | struct | `src/webext_store.c:24` | `` |
| `wxs_ext` | struct | `src/webext_store.c:35` | `` |
| `wxs_ext_applies` | function | `src/webext_store.c:439` | `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)` |
| `wxs_ext_id` | function | `src/webext_store.c:550` | `const char *wxs_ext_id(const wxs_store *s, size_t ext)` |
| `wxs_file` | struct | `src/webext_store.c:19` | `` |
| `wxs_free` | function | `src/webext_store.c:539` | `void wxs_free(wxs_store *s)` |
| `wxs_id` | function | `src/webext_store.c:386` | `const char *wxs_id(const wxs_store *s, size_t i)` |
| `wxs_load_dirs` | function | `src/webext_store.c:372` | `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)` |
| `wxs_load_root` | function | `src/webext_store.c:364` | `wxs_store *wxs_load_root(const char *root)` |
| `wxs_manifest_json` | function | `src/webext_store.c:448` | `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_mime_of` | function | `src/webext_store.c:521` | `const char *wxs_mime_of(const char *path)` |
| `wxs_name` | function | `src/webext_store.c:387` | `const char *wxs_name(const wxs_store *s, size_t i)` |
| `wxs_net_decide` | function | `src/webext_store.c:507` | `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...` |
| `wxs_net_rule_count` | function | `src/webext_store.c:537` | `size_t wxs_net_rule_count(const wxs_store *s)` |
| `wxs_read` | function | `src/webext_store.c:554` | `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)` |
| `wxs_redirect_body` | function | `src/webext_store.c:512` | `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)` |
| `wxs_set_dynamic` | function | `src/webext_store.c:455` | `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)` |
| `wxs_src` | struct | `src/webext_store.c:30` | `` |
| `wxs_store` | struct | `src/webext_store.c:60` | `` |
| `wxs_styles` | function | `src/webext_store.c:428` | `int wxs_styles(const wxs_store *s, const char *url, int is_frame)` |
| `candidates` | function | `src/webfont.c:7` | `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);` |
| `ci_eq_span` | function | `src/webfont.c:28` | `static int ci_eq_span(const char *s, size_t n, const char *kw)` |
| `emit` | function | `src/webfont.c:129` | `static void emit(wf_list *out, const char *family,                  const char *url, size_t ulen,...` |
| `emit_data` | function | `src/webfont.c:145` | `static void emit_data(wf_list *out, const char *family,                       const char *span, s...` |
| `emit_family_format` | function | `src/webfont.c:101` | `static void emit_family_format(wf_ref *r, const char *family, const char *format)` |
| `emit_slot` | function | `src/webfont.c:86` | `static wf_ref *emit_slot(wf_list *out)` |
| `is_ws` | function | `src/webfont.c:19` | `static int is_ws(char c)` |
| `lower_ch` | function | `src/webfont.c:23` | `static int lower_ch(char c)` |
| `lower_ch` | function | `src/webfont.c:313` | `&& lower_ch(s[k]) == 's' && k + 3 < bend                 && lower_ch(s[k + 1]) == 'r' && lower_ch...` |
| `scan_face_block` | function | `src/webfont.c:182` | `static void scan_face_block(const char *s, size_t bstart, size_t bend,                           ...` |
| `span_is_data` | function | `src/webfont.c:117` | `static int span_is_data(const char *span, size_t slen)` |
| `wf_list_free` | function | `src/webfont.c:49` | `void wf_list_free(wf_list *l)` |
| `wf_ref_move` | function | `src/webfont.c:64` | `void wf_ref_move(wf_ref *dst, wf_ref *src)` |
| `wf_scan` | function | `src/webfont.c:429` | `int wf_scan(const char *css, size_t len, wf_list *out)` |
| `wf_supported_format` | function | `src/webfont.c:74` | `int wf_supported_format(const char *fmt)` |
| `WF_DATA_URL_MAX` | macro | `src/webfont_load.c:93` | `#define WF_DATA_URL_MAX` |
| `ctype_ok` | function | `src/webfont_load.c:25` | `static int ctype_ok(const char *ct)` |
| `document_pass` | function | `src/webfont_load.c:234` | `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `fetch` | type_alias | `src/webfont_load.c:57` | `typedef struct wf_cursor { wf_fetch_fn fetch;` |
| `hash` | type_alias | `src/webfont_load.c:47` | `typedef struct wf_key { unsigned hash;` |
| `here` | function | `src/webfont_load.c:23` | `* filtered here (a "" hint may still name one);` |
| `key_find` | function | `src/webfont_load.c:68` | `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)` |
| `ref` | function | `src/webfont_load.c:172` | `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);` |
| `scan_inline` | function | `src/webfont_load.c:183` | `static void scan_inline(const char *html, size_t len, const char *page_url,                      ...` |
| `wf_cursor` | struct | `src/webfont_load.c:57` | `` |
| `wf_key` | struct | `src/webfont_load.c:47` | `` |
| `wf_load_document` | function | `src/webfont_load.c:269` | `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                      co...` |
| `wf_prefetch_document` | function | `src/webfont_load.c:275` | `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `WH2_EXPORT` | macro | `src/wire_h2.c:15` | `#define WH2_EXPORT` |
| `_GNU_SOURCE` | macro | `src/wire_h2.c:8` | `#define _GNU_SOURCE` |
| `nghttp2_session_set_local_window_size` | function | `src/wire_h2.c:42` | `WH2_EXPORT int nghttp2_session_set_local_window_size(nghttp2_session *session, uint8_t flags,    ...` |
| `nghttp2_submit_request` | function | `src/wire_h2.c:50` | `WH2_EXPORT int32_t nghttp2_submit_request(nghttp2_session *session,                              ...` |
| `nghttp2_submit_settings` | function | `src/wire_h2.c:32` | `WH2_EXPORT int nghttp2_submit_settings(nghttp2_session *session, uint8_t flags,                  ...` |
| `real_of` | function | `src/wire_h2.c:30` | `static void *real_of(const char *name)` |
| `wid_ech_grease` | function | `src/wire_identity.c:65` | `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap)` |
| `wid_h2_order` | function | `src/wire_identity.c:40` | `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap)` |
| `wid_h2_rank` | function | `src/wire_identity.c:20` | `int wid_h2_rank(const uint8_t *name, size_t len)` |
| `wid_h2_settings` | function | `src/wire_identity.c:8` | `size_t wid_h2_settings(wid_h2_setting *out, size_t cap)` |
| `wid_rsl_parse` | function | `src/wire_identity.c:57` | `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment)` |
| `add_ext` | function | `src/wire_tls.c:10` | `static int add_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char **out,   ...` |
| `free_ext` | function | `src/wire_tls.c:40` | `static void free_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *out,  ...` |
| `parse_ext` | function | `src/wire_tls.c:46` | `static int parse_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *in,   ...` |
| `wtl_apply` | function | `src/wire_tls.c:68` | `int wtl_apply(void *ssl_ctx, const wtl_opts *opts)` |
| `WD_MAX_NAMES` | macro | `src/wl_display.c:10` | `#define WD_MAX_NAMES` |
| `WD_NAME_MAX` | macro | `src/wl_display.c:11` | `#define WD_NAME_MAX` |
| `WD_PREFIX` | macro | `src/wl_display.c:8` | `#define WD_PREFIX` |
| `WD_PREFIX_LEN` | macro | `src/wl_display.c:9` | `#define WD_PREFIX_LEN` |
| `_POSIX_C_SOURCE` | macro | `src/wl_display.c:1` | `#define _POSIX_C_SOURCE` |
| `wd_index` | function | `src/wl_display.c:13` | `static int wd_index(const char *name, unsigned long *idx)` |
| `wd_pick` | function | `src/wl_display.c:27` | `int wd_pick(const char *const *names, size_t n, char *out, size_t cap)` |
| `wd_resolve_env` | function | `src/wl_display.c:42` | `int wd_resolve_env(void)` |
| `WLG_POLL_MS` | macro | `src/wl_guard.c:17` | `#define WLG_POLL_MS` |
| `_DEFAULT_SOURCE` | macro | `src/wl_guard.c:5` | `#define _DEFAULT_SOURCE` |
| `guard_main` | function | `src/wl_guard.c:26` | `static void *guard_main(void *arg)` |
| `wl_guard` | struct | `src/wl_guard.c:19` | `` |
| `wlg_start` | function | `src/wl_guard.c:45` | `wl_guard *wlg_start(struct wl_display *display)` |
| `wlg_stop` | function | `src/wl_guard.c:61` | `void wlg_stop(wl_guard *g)` |
| `WH_READS_PER_PUMP` | macro | `src/ws_hub.c:21` | `#define WH_READS_PER_PUMP` |
| `WH_RECV_CHUNK` | macro | `src/ws_hub.c:22` | `#define WH_RECV_CHUNK` |
| `_POSIX_C_SOURCE` | macro | `src/ws_hub.c:6` | `#define _POSIX_C_SOURCE` |
| `conn_clear` | function | `src/ws_hub.c:98` | `static void conn_clear(wh_conn *c)` |
| `dup_str` | function | `src/ws_hub.c:54` | `static char *dup_str(const char *s)` |
| `fail_conn` | function | `src/ws_hub.c:257` | `static void fail_conn(wh_conn *c, int id, wh_emit_fn emit, void *ctx)` |
| `find_id` | function | `src/ws_hub.c:104` | `static wh_conn *find_id(wh_hub *h, int id)` |
| `find_token` | function | `src/ws_hub.c:110` | `static wh_conn *find_token(wh_hub *h, uint64_t token)` |
| `job_free` | function | `src/ws_hub.c:63` | `static void job_free(wh_job *j)` |
| `job_str` | function | `src/ws_hub.c:71` | `static int job_str(wh_job *j, size_t slot, const char **field)` |
| `open_thread` | function | `src/ws_hub.c:79` | `static void *open_thread(void *arg)` |
| `used` | type_alias | `src/ws_hub.c:23` | `typedef struct wh_conn { int used;` |
| `wfd` | type_alias | `src/ws_hub.c:43` | `typedef struct wh_job { int wfd;` |
| `wh_close` | function | `src/ws_hub.c:227` | `void wh_close(wh_hub *h, int id)` |
| `wh_close_all` | function | `src/ws_hub.c:233` | `void wh_close_all(wh_hub *h)` |
| `wh_conn` | struct | `src/ws_hub.c:24` | `` |
| `wh_count` | function | `src/ws_hub.c:313` | `size_t wh_count(const wh_hub *h)` |
| `wh_free` | function | `src/ws_hub.c:129` | `void wh_free(wh_hub *h)` |
| `wh_hub` | struct | `src/ws_hub.c:35` | `` |
| `wh_job` | struct | `src/ws_hub.c:43` | `` |
| `wh_new` | function | `src/ws_hub.c:116` | `wh_hub *wh_new(void)` |
| `wh_notify_fd` | function | `src/ws_hub.c:144` | `int wh_notify_fd(const wh_hub *h)` |
| `wh_on_notify` | function | `src/ws_hub.c:191` | `void wh_on_notify(wh_hub *h, wh_emit_fn emit, void *ctx)` |
| `wh_on_readable` | function | `src/ws_hub.c:265` | `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx)` |
| `wh_open_async` | function | `src/ws_hub.c:148` | `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg)` |
| `wh_poll_fds` | function | `src/ws_hub.c:239` | `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap)` |
| `wh_send` | function | `src/ws_hub.c:220` | `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary)` |
| `XL_IDLE_POLL_MS` | macro | `src/xfer_loop.c:14` | `#define XL_IDLE_POLL_MS` |
| `XL_MAX_IDLE_CONNS` | macro | `src/xfer_loop.c:12` | `#define XL_MAX_IDLE_CONNS` |
| `XL_POLL_MS` | macro | `src/xfer_loop.c:13` | `#define XL_POLL_MS` |
| `_GNU_SOURCE` | macro | `src/xfer_loop.c:4` | `#define _GNU_SOURCE` |
| `admit_queued` | function | `src/xfer_loop.c:38` | `static void admit_queued(void)` |
| `collect_finished` | function | `src/xfer_loop.c:51` | `static void collect_finished(void)` |
| `finish` | function | `src/xfer_loop.c:30` | `static void finish(xl_job *j, CURLcode rc)` |
| `loop_main` | function | `src/xfer_loop.c:64` | `static void *loop_main(void *arg)` |
| `start_loop` | function | `src/xfer_loop.c:76` | `static void start_loop(void)` |
| `xl_job` | struct | `src/xfer_loop.c:17` | `` |
| `xl_run` | function | `src/xfer_loop.c:96` | `CURLcode xl_run(CURL *h)` |
| `ZR_CEN_LEN` | macro | `src/zip_read.c:13` | `#define ZR_CEN_LEN` |
| `ZR_CEN_SIG` | macro | `src/zip_read.c:10` | `#define ZR_CEN_SIG` |
| `ZR_EOCD_LEN` | macro | `src/zip_read.c:12` | `#define ZR_EOCD_LEN` |
| `ZR_EOCD_SIG` | macro | `src/zip_read.c:9` | `#define ZR_EOCD_SIG` |
| `ZR_FLAG_ENCRYPTED` | macro | `src/zip_read.c:16` | `#define ZR_FLAG_ENCRYPTED` |
| `ZR_LOC_LEN` | macro | `src/zip_read.c:14` | `#define ZR_LOC_LEN` |
| `ZR_LOC_SIG` | macro | `src/zip_read.c:11` | `#define ZR_LOC_SIG` |
| `ZR_MAX_COMMENT` | macro | `src/zip_read.c:15` | `#define ZR_MAX_COMMENT` |
| `find_eocd` | function | `src/zip_read.c:61` | `static long find_eocd(const uint8_t *d, size_t n)` |
| `name` | type_alias | `src/zip_read.c:17` | `typedef struct zr_entry { char name[ZR_MAX_NAME + 1];` |
| `rd16` | function | `src/zip_read.c:31` | `static uint16_t rd16(const uint8_t *p)` |
| `rd32` | function | `src/zip_read.c:32` | `static uint32_t rd32(const uint8_t *p)` |
| `zr_archive` | struct | `src/zip_read.c:24` | `` |
| `zr_count` | function | `src/zip_read.c:111` | `size_t zr_count(const zr_archive *a)` |
| `zr_crx_payload` | function | `src/zip_read.c:34` | `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len)` |
| `zr_entry` | struct | `src/zip_read.c:18` | `` |
| `zr_extract` | function | `src/zip_read.c:121` | `uint8_t *zr_extract(const zr_archive *a, size_t i, size_t cap, size_t *len)` |
| `zr_find` | function | `src/zip_read.c:115` | `long zr_find(const zr_archive *a, const char *name)` |
| `zr_free` | function | `src/zip_read.c:156` | `void zr_free(zr_archive *a)` |
| `zr_name` | function | `src/zip_read.c:113` | `const char *zr_name(const zr_archive *a, size_t i)` |
| `zr_open` | function | `src/zip_read.c:70` | `zr_archive *zr_open(const uint8_t *data, size_t len)` |
| `ZM_LADDER_N` | macro | `src/zoom.c:12` | `#define ZM_LADDER_N` |
| `zm_apply` | function | `src/zoom.c:44` | `double zm_apply(double base_px, int pct)` |
| `zm_clamp` | function | `src/zoom.c:14` | `int zm_clamp(int pct)` |
| `zm_reset` | function | `src/zoom.c:36` | `int zm_reset(void)` |
| `zm_scale` | function | `src/zoom.c:40` | `double zm_scale(int pct)` |
| `zm_zoom_in` | function | `src/zoom.c:20` | `int zm_zoom_in(int pct)` |
| `zm_zoom_out` | function | `src/zoom.c:28` | `int zm_zoom_out(int pct)` |
| `CHECK` | macro | `tests/itest_secure_fetch.c:18` | `#define CHECK(cond, msg)` |
| `always_cancel` | function | `tests/itest_secure_fetch.c:16` | `static int always_cancel(void *ctx)` |
| `main` | function | `tests/itest_secure_fetch.c:28` | `int main(void)` |
| `main` | function | `tests/test_about_page.c:61` | `int main(void)` |
| `test_canonical` | function | `tests/test_about_page.c:52` | `static void test_canonical(void **state)` |
| `test_names_and_aliases` | function | `tests/test_about_page.c:10` | `static void test_names_and_aliases(void **state)` |
| `test_query_and_fragment` | function | `tests/test_about_page.c:35` | `static void test_query_and_fragment(void **state)` |
| `test_rejects_loose_names` | function | `tests/test_about_page.c:21` | `static void test_rejects_loose_names(void **state)` |
| `attr` | function | `tests/test_anchor.c:33` | `static const char *attr(const fixture *f, dom_node_id n, const char *name)` |
| `fixture` | struct | `tests/test_anchor.c:15` | `` |
| `load` | function | `tests/test_anchor.c:17` | `static int load(fixture *f, const char *html)` |
| `main` | function | `tests/test_anchor.c:222` | `int main(void)` |
| `tag` | function | `tests/test_anchor.c:29` | `static const char *tag(const fixture *f, dom_node_id n)` |
| `test_collect_subtree_then_following` | function | `tests/test_anchor.c:134` | `static void test_collect_subtree_then_following(void **state)` |
| `test_percent_decode` | function | `tests/test_anchor.c:37` | `static void test_percent_decode(void **state)` |
| `test_resolve_decoded` | function | `tests/test_anchor.c:97` | `static void test_resolve_decoded(void **state)` |
| `test_resolve_id_then_name` | function | `tests/test_anchor.c:54` | `static void test_resolve_id_then_name(void **state)` |
| `test_resolve_name_only_on_a` | function | `tests/test_anchor.c:71` | `static void test_resolve_name_only_on_a(void **state)` |
| `test_resolve_rejects_detached_and_bad_args` | function | `tests/test_anchor.c:112` | `static void test_resolve_rejects_detached_and_bad_args(void **state)` |
| `test_resolve_top_and_empty` | function | `tests/test_anchor.c:80` | `static void test_resolve_top_and_empty(void **state)` |
| `test_scroll_for` | function | `tests/test_anchor.c:212` | `static void test_scroll_for(void **state)` |
| `test_target_box` | function | `tests/test_anchor.c:163` | `static void test_target_box(void **state)` |
| `test_target_top` | function | `tests/test_anchor.c:186` | `static void test_target_top(void **state)` |
| `unload` | function | `tests/test_anchor.c:24` | `static void unload(fixture *f)` |
| `main` | function | `tests/test_anti_fp.c:197` | `int main(void)` |
| `test_boolean_props` | function | `tests/test_anti_fp.c:74` | `static void test_boolean_props(void **state)` |
| `test_bucket_screen` | function | `tests/test_anti_fp.c:83` | `static void test_bucket_screen(void **state)` |
| `test_coarsen_time` | function | `tests/test_anti_fp.c:18` | `static void test_coarsen_time(void **state)` |
| `test_identity_is_fixed` | function | `tests/test_anti_fp.c:34` | `static void test_identity_is_fixed(void **state)` |
| `test_legacy_identity_fixed` | function | `tests/test_anti_fp.c:61` | `static void test_legacy_identity_fixed(void **state)` |
| `test_origin_key_deterministic` | function | `tests/test_anti_fp.c:146` | `static void test_origin_key_deterministic(void **state)` |
| `test_origin_key_empty_namespace` | function | `tests/test_anti_fp.c:171` | `static void test_origin_key_empty_namespace(void **state)` |
| `test_origin_key_per_session` | function | `tests/test_anti_fp.c:165` | `static void test_origin_key_per_session(void **state)` |
| `test_origin_key_per_site` | function | `tests/test_anti_fp.c:153` | `static void test_origin_key_per_site(void **state)` |
| `test_origin_key_unlinks_readback` | function | `tests/test_anti_fp.c:183` | `static void test_origin_key_unlinks_readback(void **state)` |
| `test_perturb_bounded_lsb` | function | `tests/test_anti_fp.c:111` | `static void test_perturb_bounded_lsb(void **state)` |
| `test_perturb_deterministic` | function | `tests/test_anti_fp.c:101` | `static void test_perturb_deterministic(void **state)` |
| `test_perturb_key_sensitive` | function | `tests/test_anti_fp.c:126` | `static void test_perturb_key_sensitive(void **state)` |
| `test_perturb_safe_edges` | function | `tests/test_anti_fp.c:136` | `static void test_perturb_safe_edges(void **state)` |
| `cx` | function | `tests/test_app_menu.c:11` | `static double cx(am_rect r)` |
| `cy` | function | `tests/test_app_menu.c:12` | `static double cy(am_rect r)` |
| `main` | function | `tests/test_app_menu.c:122` | `int main(void)` |
| `test_hit_matches_geometry` | function | `tests/test_app_menu.c:62` | `static void test_hit_matches_geometry(void **state)` |
| `test_keyboard_step_skips_separators` | function | `tests/test_app_menu.c:105` | `static void test_keyboard_step_skips_separators(void **state)` |
| `test_layout_right_aligned_and_stacked` | function | `tests/test_app_menu.c:37` | `static void test_layout_right_aligned_and_stacked(void **state)` |
| `test_model_is_firefox_like` | function | `tests/test_app_menu.c:14` | `static void test_model_is_firefox_like(void **state)` |
| `test_short_window_compresses_inside_panel` | function | `tests/test_app_menu.c:90` | `static void test_short_window_compresses_inside_panel(void **state)` |
| `dbl_eq` | function | `tests/test_block_flow.c:21` | `static int dbl_eq(double a, double b)` |
| `main` | function | `tests/test_block_flow.c:105` | `int main(void)` |
| `test_collapse_n_edges` | function | `tests/test_block_flow.c:84` | `static void test_collapse_n_edges(void **state)` |
| `test_collapse_n_matches_binary` | function | `tests/test_block_flow.c:70` | `static void test_collapse_n_matches_binary(void **state)` |
| `test_margins_adjoin` | function | `tests/test_block_flow.c:95` | `static void test_margins_adjoin(void **state)` |
| `test_non_finite_is_absent` | function | `tests/test_block_flow.c:59` | `static void test_non_finite_is_absent(void **state)` |
| `test_two_negative_take_the_most_negative` | function | `tests/test_block_flow.c:50` | `static void test_two_negative_take_the_most_negative(void **state)` |
| `test_two_positive_collapse_to_max` | function | `tests/test_block_flow.c:29` | `static void test_two_positive_collapse_to_max(void **state)` |
| `main` | function | `tests/test_box_blur.c:181` | `int main(void)` |
| `mass` | function | `tests/test_box_blur.c:11` | `static long mass(const unsigned char *b, int n)` |
| `put_px` | function | `tests/test_box_blur.c:80` | `static void put_px(unsigned char *d, int stride, int x, int y, unsigned char a)` |
| `ref_blur` | function | `tests/test_box_blur.c:147` | `static void ref_blur(unsigned char *buf, int w, int h, int stride, double sigma)` |
| `ref_line` | function | `tests/test_box_blur.c:134` | `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `rng_next` | function | `tests/test_box_blur.c:159` | `static unsigned rng_next(unsigned *s)` |
| `test_blur_matches_reference_byte_for_byte` | function | `tests/test_box_blur.c:161` | `static void test_blur_matches_reference_byte_for_byte(void **state)` |
| `test_box_sizes` | function | `tests/test_box_blur.c:17` | `static void test_box_sizes(void **state)` |
| `test_impulse_conserves_mass_and_is_symmetric` | function | `tests/test_box_blur.c:34` | `static void test_impulse_conserves_mass_and_is_symmetric(void **state)` |
| `test_ink_rect_covers_every_pixel_the_blur_can_touch` | function | `tests/test_box_blur.c:112` | `static void test_ink_rect_covers_every_pixel_the_blur_can_touch(void **state)` |
| `test_ink_rect_empty_surface_has_no_ink` | function | `tests/test_box_blur.c:85` | `static void test_ink_rect_empty_surface_has_no_ink(void **state)` |
| `test_ink_rect_grows_by_the_blur_reach_and_clamps` | function | `tests/test_box_blur.c:93` | `static void test_ink_rect_grows_by_the_blur_reach_and_clamps(void **state)` |
| `test_invalid_arguments` | function | `tests/test_box_blur.c:69` | `static void test_invalid_arguments(void **state)` |
| `test_uniform_interior_unchanged` | function | `tests/test_box_blur.c:58` | `static void test_uniform_interior_unchanged(void **state)` |
| `test_zero_sigma_is_identity` | function | `tests/test_box_blur.c:50` | `static void test_zero_sigma_is_identity(void **state)` |
| `main` | function | `tests/test_box_hit.c:84` | `int main(void)` |
| `test_degenerate_skipped` | function | `tests/test_box_hit.c:50` | `static void test_degenerate_skipped(void **state)` |
| `test_descendant_beats_smaller_ancestor` | function | `tests/test_box_hit.c:68` | `static void test_descendant_beats_smaller_ancestor(void **state)` |
| `test_half_open_edges` | function | `tests/test_box_hit.c:28` | `static void test_half_open_edges(void **state)` |
| `test_innermost_wins` | function | `tests/test_box_hit.c:14` | `static void test_innermost_wins(void **state)` |
| `test_ties_layer_then_order` | function | `tests/test_box_hit.c:37` | `static void test_ties_layer_then_order(void **state)` |
| `assert_edges` | function | `tests/test_box_style.c:28` | `static void assert_edges(bx_edges e, double t, double r, double b, double l)` |
| `dbl_eq` | function | `tests/test_box_style.c:23` | `static int dbl_eq(double a, double b)` |
| `main` | function | `tests/test_box_style.c:732` | `int main(void)` |
| `percentage` | function | `tests/test_box_style.c:549` | `* percentage (a plain `width:50%` leaves the px half UNSET, a plain `width:300px`  * leaves the p...` |
| `test_block_ua_box_heading_level_wins` | function | `tests/test_box_style.c:206` | `static void test_block_ua_box_heading_level_wins(void **state)` |
| `test_block_ua_box_is_content_independent` | function | `tests/test_box_style.c:195` | `static void test_block_ua_box_is_content_independent(void **state)` |
| `test_block_ua_box_is_total` | function | `tests/test_box_style.c:228` | `static void test_block_ua_box_is_total(void **state)` |
| `test_block_ua_box_list_item_wins_over_ancestor` | function | `tests/test_box_style.c:219` | `static void test_block_ua_box_list_item_wins_over_ancestor(void **state)` |
| `test_blockquote` | function | `tests/test_box_style.c:77` | `static void test_blockquote(void **state)` |

Next: [SYMBOLS_p20.md](SYMBOLS_p20.md)
