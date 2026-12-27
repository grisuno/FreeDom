# API (page 22 of 33)
Previous: [API_p21.md](API_p21.md)

## src/hostedit.c
Depends on: `include/hostedit.h`
- `he_lower` (function) `src/hostedit.c:12` `static char he_lower(char c)`
- `is_label_char` (function) `src/hostedit.c:16` `static int is_label_char(char c)`
- `valid_host` (function) `src/hostedit.c:22` `static int valid_host(const char *host, size_t n)` -- #include "hostedit.h" #include <string.h> static char he_lower(char c) { return (c >= 'A' && c <= 'Z') ?
- `he_make_line` (function) `src/hostedit.c:41` `he_status he_make_line(const char *host, char *out, size_t cap)`
- `is_ip_token` (function) `src/hostedit.c:67` `static int is_ip_token(const char *ts, const char *te)` -- True if the token looks like an IPv4 dotted-quad / contains only digits and dots * (matches hostblock's is_ip_token...
- `he_scan` (function) `src/hostedit.c:80` `static int he_scan(const char *text, int (*fn)(const char *, size_t, void *), void *ctx)` -- Visits each domain token (non-comment, non-IP) of a hosts-format text in document order, calling fn(ts, tl, ctx).
- `has_host_cb` (function) `src/hostedit.c:106` `static int has_host_cb(const char *ts, size_t tl, void *ctx)`
- `he_text_has_host` (function) `src/hostedit.c:110` `int he_text_has_host(const char *text, const char *host)`
- `emit` (function) `src/hostedit.c:116` `static int emit(char *out, size_t cap, size_t *n, const char *s, size_t l)` -- } return 0; } static int has_host_cb(const char *ts, size_t tl, void *ctx) { return token_eq_host(ts, ts + tl...
- `is_blank` (function) `src/hostedit.c:124` `static int is_blank(char c)`
- `he_rewrite` (function) `src/hostedit.c:126` `he_status he_rewrite(const char *text, const char *host, he_edit op, char *out, size_t cap)`
- `contains_ci` (function) `src/hostedit.c:170` `static int contains_ci(const char *hs, size_t hl, const char *needle)` -- n = start; out[n] = '\0'; } else if (emit(out, cap, &n, p + from, end - from) != 0) { return HE_ERR_RANGE; } p +=...
- `starts_with_ci` (function) `src/hostedit.c:183` `static int starts_with_ci(const char *hs, size_t hl, const char *pfx)`
- `suggest_cb` (function) `src/hostedit.c:199` `static int suggest_cb(const char *ts, size_t tl, void *vctx)`
- `he_suggest` (function) `src/hostedit.c:219` `int he_suggest(const char *text, const char *query,
               char results[][HE_MAX_HOST + 1...`
- `he_cdn_kind` (function) `src/hostedit.c:228` `he_cdn_kind_t he_cdn_kind(const char *url)`

## src/html_parse.c
Depends on: `include/csp.h`, `include/dom.h`, `include/html_parse.h`, `include/util.h`
- `dup_bytes` (function) `src/html_parse.c:29` `static char *dup_bytes(const lxb_char_t *src, size_t len)`
- `node_next` (function) `src/html_parse.c:39` `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` -- }; /* --- helpers --- static char *dup_bytes(const lxb_char_t *src, size_t len) { if (len == (size_t)-1) return...
- `attr_is_event_handler` (function) `src/html_parse.c:49` `static int attr_is_event_handler(const lxb_dom_attr_t *attr)`
- `node_is_script` (function) `src/html_parse.c:56` `static int node_is_script(const lxb_dom_node_t *node)`
- `strip_scripts` (function) `src/html_parse.c:62` `static void strip_scripts(lxb_html_document_t *document)`
- `type_is` (function) `src/html_parse.c:102` `static int type_is(const lxb_char_t *t, size_t len, const char *word)` -- HTML "the script element": type="module" (ASCII case-insensitive, whitespace * stripped) is an ES module; nothing...
- `type_is_module` (function) `src/html_parse.c:119` `static int type_is_module(const lxb_char_t *t, size_t len)`
- `type_is_javascript` (function) `src/html_parse.c:126` `static int type_is_javascript(const lxb_char_t *t, size_t len)` -- HTML "JavaScript MIME type essence match": the type's essence (parameters dropped, as Gecko does) is one of the...
- `script_classify` (function) `src/html_parse.c:141` `static int script_classify(const lxb_dom_node_t *n,
                           const lxb_char_t *...`
- `hp_extract_script_list` (function) `src/html_parse.c:182` `hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)` -- Collects each executable <script> as its own entry, in document order: inline source for classic inline scripts, the...
- `lxb_dom_element_has_attribute` (function) `src/html_parse.c:264` `&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);`
- `hp_free_scripts` (function) `src/html_parse.c:272` `void hp_free_scripts(hp_script *scripts, size_t count)`
- `attr_has_token_ci` (function) `src/html_parse.c:288` `static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle)` -- Whitespace-separated token test over a length-delimited attribute value, ASCII case-insensitive: rel="preload...
- `link_is_stylesheet` (function) `src/html_parse.c:309` `static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,
     ...` -- A stylesheet <link>: rel token "stylesheet" and not "alternate"; a non-empty href.
- `hp_extract_stylesheets` (function) `src/html_parse.c:328` `hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)`
- `hp_free_stylesheets` (function) `src/html_parse.c:357` `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)`
- `next_meta_csp` (function) `src/html_parse.c:364` `static const lxb_char_t *next_meta_csp(lxb_html_document_t *document, lxb_dom_node_t **at, size_t...` -- +count; } if (count == 0) { free(list); return NULL; } if (out_count != NULL) *out_count = count; return list; }...
- `metas_admit_handlers` (function) `src/html_parse.c:381` `static int metas_admit_handlers(lxb_html_document_t *document)` -- for (lxb_dom_node_t *n = *at != NULL ? node_next(*at, root) : root; n != NULL; n = node_next(n, root)) { if (n->type...
- `hp_meta_csp` (function) `src/html_parse.c:389` `char *hp_meta_csp(const hp_document *doc, int *bad)`
- `strip_event_handlers` (function) `src/html_parse.c:407` `static void strip_event_handlers(lxb_html_document_t *document)`
- `hp_config_default` (function) `src/html_parse.c:430` `hp_config hp_config_default(void)`
- `hp_validate_input` (function) `src/html_parse.c:439` `hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)`
- `hp_parse` (function) `src/html_parse.c:449` `hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)`
- `hp_element_count` (function) `src/html_parse.c:485` `size_t hp_element_count(const hp_document *doc)`
- `hp_script_count` (function) `src/html_parse.c:495` `size_t hp_script_count(const hp_document *doc)`
- `hp_event_handler_count` (function) `src/html_parse.c:505` `size_t hp_event_handler_count(const hp_document *doc)`
- `hp_extract_text` (function) `src/html_parse.c:521` `char *hp_extract_text(const hp_document *doc, size_t *out_len)`
- `hp_get_title` (function) `src/html_parse.c:540` `char *hp_get_title(const hp_document *doc, size_t *out_len)`
- `hp_free` (function) `src/html_parse.c:555` `void hp_free(char *buf)`
- `hp_document_free` (function) `src/html_parse.c:559` `void hp_document_free(hp_document *doc)`
- `hp_document_root` (function) `src/html_parse.c:565` `const void *hp_document_root(const hp_document *doc)`
- `hp_line_of` (function) `src/html_parse.c:570` `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from)`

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
- `keys_load` (function) `src/http_cache.c:232` `static hc_status keys_load(hc_store *s, const uint8_t wrap[LS_KEY_LEN], int fresh)` -- The keys of a store from the profile's. fresh: a key file that does not open is made anew, over an * emptied...
- `keys_wipe` (function) `src/http_cache.c:265` `static void keys_wipe(hc_store *s)`
- `hc_open` (function) `src/http_cache.c:272` `hc_status hc_open(hc_store **out, const char *dir, const uint8_t wrap[LS_KEY_LEN])`
- `hc_suspend` (function) `src/http_cache.c:287` `void hc_suspend(hc_store *s)`
- `hc_resume` (function) `src/http_cache.c:294` `hc_status hc_resume(hc_store *s, const uint8_t wrap[LS_KEY_LEN])`
- `hc_close` (function) `src/http_cache.c:303` `void hc_close(hc_store *s)`
- `hc_body_free` (function) `src/http_cache.c:311` `void hc_body_free(uint8_t *body, size_t len)`
- `has_nl` (function) `src/http_cache.c:317` `static int has_nl(const char *s)`
- `meta_ok` (function) `src/http_cache.c:319` `static int meta_ok(const hc_meta *m)`
- `store_entry` (function) `src/http_cache.c:326` `static hc_status store_entry(hc_store *s, const char *path, const hc_meta *m,
                   ...` -- if (body == NULL) return; OPENSSL_cleanse(body, len); free(body); } static int has_nl(const char *s) { return...
- `load_entry` (function) `src/http_cache.c:352` `static hc_status load_entry(hc_store *s, const char *path, hc_meta *m, uint8_t **body,
          ...` -- memcpy(pt, head, (size_t)hn); if (body_len != 0) memcpy(pt + hn, body, body_len); uint8_t *blob = NULL; size_t bl =...
- `get_locked` (function) `src/http_cache.c:411` `static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta,
 ...`
- `evict` (function) `src/http_cache.c:422` `static void evict(hc_store *s)` -- return rc; } static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta, uint8_t...
- `put_locked` (function) `src/http_cache.c:460` `static hc_status put_locked(hc_store *s, const char *partition, const char *url, const hc_meta *m...`
- `redirect_put_locked` (function) `src/http_cache.c:472` `static hc_status redirect_put_locked(hc_store *s, const char *from, const char *to, time_t now)`
- `redirect_get_locked` (function) `src/http_cache.c:485` `static hc_status redirect_get_locked(hc_store *s, const char *from, time_t now, char *out, size_t...`
- `hc_clear` (function) `src/http_cache.c:499` `void hc_clear(hc_store *s)`
- `hc_get` (function) `src/http_cache.c:506` `hc_status hc_get(hc_store *s, const char *partition, const char *url, hc_meta *meta,
            ...`
- `hc_put` (function) `src/http_cache.c:515` `hc_status hc_put(hc_store *s, const char *partition, const char *url, const hc_meta *meta,
      ...`
- `hc_redirect_put` (function) `src/http_cache.c:524` `hc_status hc_redirect_put(hc_store *s, const char *from, const char *to, time_t now)`
- `hc_redirect_get` (function) `src/http_cache.c:532` `hc_status hc_redirect_get(hc_store *s, const char *from, time_t now, char *out, size_t cap)`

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

## src/idle_lock.c
Depends on: `include/idle_lock.h`
- `ilk_minutes` (function) `src/idle_lock.c:8` `int ilk_minutes(long asked)`
- `ilk_wait_ms` (function) `src/idle_lock.c:15` `int ilk_wait_ms(uint64_t now, uint64_t used, int minutes)`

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
Depends on: `include/data_url.h`, `include/freedom_config.h`, `include/image_loader.h`, `include/req_meta.h`
- `req_free` (function) `src/image_loader.c:25` `static void req_free(il_req *q)`
- `il_result_free` (function) `src/image_loader.c:49` `void il_result_free(il_result *r)`
- `il_uid` (function) `src/image_loader.c:56` `uint64_t il_uid(const il_loader *l)`
- `il_new` (function) `src/image_loader.c:58` `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd)`
- `destroy` (function) `src/image_loader.c:75` `static void destroy(il_loader *l)` -- if (free_ctx != NULL) free_ctx(fetch_ctx); return NULL; } (void)pthread_mutex_init(&l->mu, NULL)...
- `decode` (function) `src/image_loader.c:83` `static void decode(il_loader *l, const char *href, const char *body, size_t len, tab_image *out)`
- `serve` (function) `src/image_loader.c:98` `static void serve(il_loader *l, char *href, char *data)`
- `thread_main` (function) `src/image_loader.c:118` `static void *thread_main(void *arg)`
- `il_request` (function) `src/image_loader.c:141` `int il_request(il_loader *l, const char *href, const char *data)`
- `il_close` (function) `src/image_loader.c:173` `void il_close(il_loader *l)`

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

## src/js_csp.c
Depends on: `include/csp_match.h`, `include/js_csp.h`
- `m_ask` (function) `src/js_csp.c:14` `static JSValue m_ask(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv, int magic, ...` -- js_csp -- see include/js_csp.h and spec/csp.md.  #include "js_csp.h" #include <string.h> #include "csp_match.h"...
- `jcsp_install` (function) `src/js_csp.c:33` `int jcsp_install(js_context *jc, const char *list, const char *self)`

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

## src/js_debug.c
Depends on: `include/dbg_core.h`, `include/js_debug.h`, `src/js_native_internal.h`
- `put` (function) `src/js_debug.c:46` `static void put(text *t, const char *s, size_t n)`
- `puts_` (function) `src/js_debug.c:60` `static void puts_(text *t, const char *s)`
- `put_line` (function) `src/js_debug.c:63` `static void put_line(text *t, const char *s, size_t n, size_t max)` -- size_t cap = t->cap != 0 ? t->cap : 4096; while (cap < t->n + n + 1) cap *= 2; char *p = (char *)realloc(t->p, cap)...
- `put_value` (function) `src/js_debug.c:96` `static void put_value(js_debug *d, text *t, JSValueConst v)`
- `is_name` (function) `src/js_debug.c:109` `static int is_name(const char *s)`
- `take_var` (function) `src/js_debug.c:120` `static void take_var(void *opaque, JSContext *ctx, JSAtom name, JSValueConst v, bool outer)` -- typedef struct var { char *name; JSValue v; int outer; } var; typedef struct vars { var at[MAX_VARS]; size_t n; }...
- `vars_free` (function) `src/js_debug.c:140` `static void vars_free(JSContext *ctx, vars *V)`
- `put_watch` (function) `src/js_debug.c:146` `static void put_watch(js_debug *d, text *t, const vars *V, const char *expr, size_t n)` -- } else if (V->n < MAX_VARS && (V->at[V->n].name = strdup(s)) != NULL) { V->at[V->n].v = JS_DupValue(ctx, v)...
- `puts_` (function) `src/js_debug.c:155` `puts_(&code, ")`
- `line_at` (function) `src/js_debug.c:177` `static const char *line_at(const source *s, int line, size_t *n)` -- if (JS_IsException(r)) { r = JS_GetException(d->ctx); puts_(t, "threw "); } put_value(d, t, r); puts_(t, "\n")...
- `put_source` (function) `src/js_debug.c:189` `static void put_source(js_debug *d, text *t, const char *file, int line)`
- `keep_source` (function) `src/js_debug.c:211` `static void keep_source(void *opaque, const char *name, int line, const char *src, size_t len)`
- `on_line` (function) `src/js_debug.c:233` `static void on_line(void *opaque, const char *file, int line)` -- s->text = len <= JDBG_MAX_BYTES - d->bytes ?
- `put_atom` (function) `src/js_debug.c:243` `static void put_atom(js_debug *d, text *t, JSAtom a, const char *none, size_t max)`
- `write_state` (function) `src/js_debug.c:249` `static void write_state(js_debug *d, text *t, dbg_why why, const dbg_place *at, const char *file,...`
- `ms_since` (function) `src/js_debug.c:282` `static unsigned long ms_since(const struct timespec *a)`
- `stop_here` (function) `src/js_debug.c:288` `static void stop_here(js_debug *d, dbg_why why, const dbg_place *at, JSAtom file_atom)`
- `on_statement` (function) `src/js_debug.c:321` `static int on_statement(JSContext *ctx, void *opaque, JSAtom file, int line, bool debugger_statem...`
- `jdbg_new` (function) `src/js_debug.c:334` `js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx)`
- `drop_ids` (function) `src/js_debug.c:353` `static void drop_ids(js_debug *d)`
- `jdbg_free` (function) `src/js_debug.c:358` `void jdbg_free(js_debug *d)`
- `jdbg_set_breaks` (function) `src/js_debug.c:369` `int jdbg_set_breaks(js_debug *d, const char *text_, size_t n)`
- `jdbg_paused_ms` (function) `src/js_debug.c:381` `unsigned long jdbg_paused_ms(const js_debug *d)`
- `m_sources` (function) `src/js_debug.c:383` `static JSValue m_sources(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv, int...`
- `jdbg_expose` (function) `src/js_debug.c:410` `int jdbg_expose(js_debug *d)`

## src/js_doc_all.c
Depends on: `include/js_doc_all.h`, `src/js_native_internal.h`
- `jda_flag` (function) `src/js_doc_all.c:47` `static JSValue jda_flag(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)`
- `jda_install` (function) `src/js_doc_all.c:53` `int jda_install(js_context *jc)`

## src/js_doc_write.c
Depends on: `include/js_doc_write.h`, `src/js_native_internal.h`
- `jdw_install` (function) `src/js_doc_write.c:71` `int jdw_install(js_context *jc)`


Next: [API_p23.md](API_p23.md)
