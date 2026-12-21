# API (page 15 of 22)
Previous: [API_p14.md](API_p14.md)

## src/group_index.c
Depends on: `include/group_index.h`
- `key_ok` (function) `src/group_index.c:6` `static int key_ok(int k, size_t nkeys)`
- `gi_build` (function) `src/group_index.c:10` `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items)`

## src/hls.c
Depends on: `include/hls.h`, `include/request_policy.h`
- `last_char` (function) `src/hls.c:43` `static const char *last_char(const char *s, size_t n, int c)` -- Finds the last occurrence of character `c` in `s` (length `n`). * Returns NULL if not found.
- `name` (function) `src/hls.c:51` `* attr is the attribute name (e.g. "BANDWIDTH=");`
- `parse_attr_long` (function) `src/hls.c:53` `static int parse_attr_long(const char *attrs, const char *end,
                           const c...` -- Extracts a named attribute value from an #EXT-X-STREAM-INF attribute string. attr is the attribute name (e.g....
- `parse_attr_resolution` (function) `src/hls.c:67` `static void parse_attr_resolution(const char *attrs, const char *end,
                           ...` -- static int parse_attr_long(const char *attrs, const char *end, const char *attr, long *val) { size_t alen =...
- `hls_parse` (function) `src/hls.c:85` `hls_status hls_parse(const char *text, size_t len, hls_playlist **out)`
- `hls_select_variant` (function) `src/hls.c:215` `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h)`
- `hls_resolve_url` (function) `src/hls.c:236` `size_t hls_resolve_url(const char *base_url, const char *segment_url,
                       char...`
- `hls_playlist_free` (function) `src/hls.c:266` `void hls_playlist_free(hls_playlist *pl)`
- `ts_sync_at` (function) `src/hls.c:281` `static int ts_sync_at(const unsigned char *b, size_t len, size_t off)` -- if (pl == NULL) return; for (size_t i = 0; i < pl->count; ++i) free(pl->segments[i].url); free(pl->segments); for...
- `hls_segment_payload` (function) `src/hls.c:290` `long hls_segment_payload(long http_code, const unsigned char *body, size_t len)`
- `https_authority` (function) `src/hls.c:309` `static int https_authority(const char *url, const char **a, size_t *alen)` -- The authority of an https URL ("host[:port]") as [*a, *a + *alen); 0 when the URL is not * https, has userinfo, or...
- `host_parts` (function) `src/hls.c:321` `static int host_parts(const char *a, size_t alen, char host[HLS_HOST_MAX], char site[HLS_HOST_MAX...` -- Lowercased host (no port), its parent (everything after the first label) and its * registrable domain; 0 when the...
- `authority_seen_before` (function) `src/hls.c:338` `static int authority_seen_before(const hls_playlist *pl, size_t i, const char *a, size_t alen)` -- size_t hl = colon != NULL ?
- `hls_mirror_url` (function) `src/hls.c:348` `size_t hls_mirror_url(const hls_playlist *pl, const char *seg_abs, size_t k,
                    ...`

## src/host_conf.c
Depends on: `include/host_conf.h`
- `add_dir` (function) `src/host_conf.c:15` `static void add_dir(hcf_dirs *out, const char *path)`
- `hcf_shipped_dir` (function) `src/host_conf.c:25` `int hcf_shipped_dir(const char *exe, char *out, size_t cap)`
- `hcf_search_dirs` (function) `src/host_conf.c:41` `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out)`
- `hcf_search_dirs_from_env` (function) `src/host_conf.c:54` `void hcf_search_dirs_from_env(hcf_dirs *out)`
- `read_conf` (function) `src/host_conf.c:63` `static char *read_conf(const char *dir, const char *name)` -- } char shipped[HCF_PATH_MAX]; if (hcf_shipped_dir(exe, shipped, sizeof shipped) == 0) add_dir(out, shipped); } void...
- `load_into` (function) `src/host_conf.c:84` `static void load_into(hb_set *s, const char *dir, const char *name, hb_list list)`
- `hcf_load_filter` (function) `src/host_conf.c:91` `hb_set *hcf_load_filter(const hcf_dirs *dirs)`
- `hcf_load_allowlist` (function) `src/host_conf.c:102` `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname)`

## src/hostblock.c
Depends on: `include/hostblock.h`, `include/util.h`
- `table_probe` (function) `src/hostblock.c:39` `static size_t table_probe(const hb_table *t, const char *key, size_t klen)` -- Finds the slot for key (length klen) in t, which must have a free slot.
- `table_grow` (function) `src/hostblock.c:50` `static int table_grow(hb_table *t, size_t newcap)` -- Finds the slot for key (length klen) in t, which must have a free slot.
- `table_insert` (function) `src/hostblock.c:72` `static int table_insert(hb_table *t, const char *key, size_t klen)` -- Inserts key (length klen) into t, deduping.
- `table_contains` (function) `src/hostblock.c:93` `static int table_contains(const hb_table *t, const char *key)`
- `listed` (function) `src/hostblock.c:100` `static int listed(const hb_set *s, hb_list list, const char *key)` -- memcpy(copy, key, klen); copy[klen] = '\0'; t->slots[i] = copy; t->count++; return 0; } static int...
- `table_free` (function) `src/hostblock.c:104` `static void table_free(hb_table *t)`
- `lower` (function) `src/hostblock.c:113` `static char lower(char c)`
- `is_ip_token` (function) `src/hostblock.c:119` `static int is_ip_token(const char *s, size_t n)` -- A token made only of digits, '.' and ':' is an IP literal (v4 or v6), not a * domain.
- `is_domain_char` (function) `src/hostblock.c:128` `static int is_domain_char(char c)` -- A token made only of digits, '.' and ':' is an IP literal (v4 or v6), not a * domain.
- `hb_new` (function) `src/hostblock.c:150` `hb_set *hb_new(void)`
- `hb_free` (function) `src/hostblock.c:155` `void hb_free(hb_set *s)`
- `hb_load` (function) `src/hostblock.c:164` `hb_status hb_load(hb_set *s, const char *text, hb_list list)`
- `hb_check` (function) `src/hostblock.c:203` `hb_decision hb_check(const hb_set *s, const char *host)`
- `hb_check_subresource` (function) `src/hostblock.c:228` `hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)`
- `hb_is_allowlisted` (function) `src/hostblock.c:233` `int hb_is_allowlisted(const hb_set *s, const char *host)`
- `hb_each` (function) `src/hostblock.c:253` `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx)`
- `hb_lists` (function) `src/hostblock.c:261` `int hb_lists(const hb_set *s, hb_list list, const char *host)`
- `count_one` (function) `src/hostblock.c:268` `static int count_one(void *ctx, const char *domain)`
- `hb_count` (function) `src/hostblock.c:274` `size_t hb_count(const hb_set *s, hb_list list)`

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
Depends on: `include/dom.h`, `include/html_parse.h`, `include/util.h`
- `dup_bytes` (function) `src/html_parse.c:27` `static char *dup_bytes(const lxb_char_t *src, size_t len)`
- `node_next` (function) `src/html_parse.c:37` `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` -- }; /* --- helpers --- static char *dup_bytes(const lxb_char_t *src, size_t len) { if (len == (size_t)-1) return...
- `attr_is_event_handler` (function) `src/html_parse.c:47` `static int attr_is_event_handler(const lxb_dom_attr_t *attr)`
- `node_is_script` (function) `src/html_parse.c:54` `static int node_is_script(const lxb_dom_node_t *node)`
- `strip_scripts` (function) `src/html_parse.c:60` `static void strip_scripts(lxb_html_document_t *document)`
- `type_is` (function) `src/html_parse.c:100` `static int type_is(const lxb_char_t *t, size_t len, const char *word)` -- HTML "the script element": type="module" (ASCII case-insensitive, whitespace * stripped) is an ES module; nothing...
- `type_is_module` (function) `src/html_parse.c:117` `static int type_is_module(const lxb_char_t *t, size_t len)`
- `type_is_javascript` (function) `src/html_parse.c:124` `static int type_is_javascript(const lxb_char_t *t, size_t len)` -- HTML "JavaScript MIME type essence match": the type's essence (parameters dropped, as Gecko does) is one of the...
- `script_classify` (function) `src/html_parse.c:139` `static int script_classify(const lxb_dom_node_t *n,
                           const lxb_char_t *...`
- `hp_extract_script_list` (function) `src/html_parse.c:180` `hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)` -- Collects each executable <script> as its own entry, in document order: inline source for classic inline scripts, the...
- `lxb_dom_element_has_attribute` (function) `src/html_parse.c:251` `&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);`
- `hp_free_scripts` (function) `src/html_parse.c:259` `void hp_free_scripts(hp_script *scripts, size_t count)`
- `attr_has_token_ci` (function) `src/html_parse.c:272` `static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle)` -- Whitespace-separated token test over a length-delimited attribute value, ASCII case-insensitive: rel="preload...
- `link_is_stylesheet` (function) `src/html_parse.c:293` `static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,
     ...` -- A stylesheet <link>: rel token "stylesheet" and not "alternate"; a non-empty href.
- `hp_extract_stylesheets` (function) `src/html_parse.c:312` `hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)`
- `hp_free_stylesheets` (function) `src/html_parse.c:341` `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)`
- `strip_event_handlers` (function) `src/html_parse.c:347` `static void strip_event_handlers(lxb_html_document_t *document)`
- `hp_config_default` (function) `src/html_parse.c:370` `hp_config hp_config_default(void)`
- `hp_validate_input` (function) `src/html_parse.c:379` `hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)`
- `hp_parse` (function) `src/html_parse.c:389` `hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)`
- `hp_element_count` (function) `src/html_parse.c:425` `size_t hp_element_count(const hp_document *doc)`
- `hp_script_count` (function) `src/html_parse.c:435` `size_t hp_script_count(const hp_document *doc)`
- `hp_event_handler_count` (function) `src/html_parse.c:445` `size_t hp_event_handler_count(const hp_document *doc)`
- `hp_extract_text` (function) `src/html_parse.c:461` `char *hp_extract_text(const hp_document *doc, size_t *out_len)`
- `hp_get_title` (function) `src/html_parse.c:480` `char *hp_get_title(const hp_document *doc, size_t *out_len)`
- `hp_free` (function) `src/html_parse.c:495` `void hp_free(char *buf)`
- `hp_document_free` (function) `src/html_parse.c:499` `void hp_document_free(hp_document *doc)`
- `hp_document_root` (function) `src/html_parse.c:505` `const void *hp_document_root(const hp_document *doc)`
- `hp_line_of` (function) `src/html_parse.c:510` `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from)`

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
- `il_result_free` (function) `src/image_loader.c:38` `void il_result_free(il_result *r)`
- `il_uid` (function) `src/image_loader.c:45` `uint64_t il_uid(const il_loader *l)`
- `il_new` (function) `src/image_loader.c:47` `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd)`
- `destroy` (function) `src/image_loader.c:64` `static void destroy(il_loader *l)` -- if (free_ctx != NULL) free_ctx(fetch_ctx); return NULL; } (void)pthread_mutex_init(&l->mu, NULL)...
- `decode` (function) `src/image_loader.c:72` `static void decode(il_loader *l, const char *href, const char *body, size_t len, tab_image *out)`
- `serve` (function) `src/image_loader.c:87` `static void serve(il_loader *l, char *href)`
- `thread_main` (function) `src/image_loader.c:106` `static void *thread_main(void *arg)`
- `il_request` (function) `src/image_loader.c:126` `int il_request(il_loader *l, const char *href)`
- `il_close` (function) `src/image_loader.c:151` `void il_close(il_loader *l)`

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

## src/js_adopt.c
Depends on: `include/js_adopt.h`, `src/js_native_internal.h`
- `jad_install` (function) `src/js_adopt.c:90` `int jad_install(js_context *jc)`
- `jad_take` (function) `src/js_adopt.c:100` `int jad_take(js_context *jc, char **out, size_t *len)`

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

## src/js_crypto.c
Depends on: `include/js_crypto.h`, `include/webcrypto.h`, `src/js_native_internal.h`
- `ab` (function) `src/js_crypto.c:20` `static const uint8_t *ab(JSContext *ctx, JSValueConst v, size_t *n)` -- hold a CryptoKey but never reach its bytes unless the key is extractable and it exports it. #include "js_crypto.h"...
- `to_int` (function) `src/js_crypto.c:31` `static int to_int(JSContext *ctx, JSValueConst v, int lo, int hi, int *out)`
- `buf` (function) `src/js_crypto.c:39` `static JSValue buf(JSContext *ctx, const uint8_t *p, size_t n)`
- `n_random` (function) `src/js_crypto.c:43` `static JSValue n_random(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
- `n_ec_gen` (function) `src/js_crypto.c:53` `static JSValue n_ec_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
- `n_ec_check` (function) `src/js_crypto.c:67` `static JSValue n_ec_check(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- static JSValue n_ec_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) { (void)t; int c = 0; uint8_t...
- `n_ecdh` (function) `src/js_crypto.c:80` `static JSValue n_ecdh(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)`
- `n_ecdsa_sign` (function) `src/js_crypto.c:96` `static JSValue n_ecdsa_sign(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- int c = 0; size_t dn = 0, qn = 0; uint8_t z[WCR_MAX_SCALAR]; if (argc < 3 || to_int(ctx, argv[0], 0, WCR_CURVE_COUNT...
- `n_ecdsa_verify` (function) `src/js_crypto.c:111` `static JSValue n_ecdsa_verify(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- (void)t; int c = 0, h = 0; size_t dn = 0, qn = 0, mn = 0; uint8_t sig[2 * WCR_MAX_SCALAR]; if (argc < 5 ||...
- `n_hmac` (function) `src/js_crypto.c:123` `static JSValue n_hmac(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- /* (curve, hash, q, msg, sig) -> 1 / 0 / -1 static JSValue n_ecdsa_verify(JSContext *ctx, JSValueConst t, int argc...
- `scratch` (function) `src/js_crypto.c:135` `static uint8_t *scratch(JSContext *ctx, size_t n, size_t slack)` -- /* (hash, key, msg) -> mac static JSValue n_hmac(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {...
- `n_gcm` (function) `src/js_crypto.c:141` `static JSValue n_gcm(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- uint8_t out[WCR_MAX_DIGEST]; if (argc < 3 || to_int(ctx, argv[0], 0, WCR_HASH_COUNT - 1, &h) != 0) return JS_NULL...
- `n_cbc` (function) `src/js_crypto.c:159` `static JSValue n_cbc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- if (argc < 6 || to_int(ctx, argv[0], 0, 1, &enc) != 0 || to_int(ctx, argv[4], 4, 16, &tag) != 0) return JS_NULL...
- `n_ctr` (function) `src/js_crypto.c:175` `static JSValue n_ctr(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- int enc = 0; size_t kn = 0, in = 0, dn = 0, ol = 0; if (argc < 4 || to_int(ctx, argv[0], 0, 1, &enc) != 0) return...
- `n_hkdf` (function) `src/js_crypto.c:191` `static JSValue n_hkdf(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- int bits = 0; size_t kn = 0, cn = 0, dn = 0; if (argc < 4 || to_int(ctx, argv[2], 1, 128, &bits) != 0) return...
- `n_pbkdf2` (function) `src/js_crypto.c:207` `static JSValue n_pbkdf2(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- int h = 0, len = 0; size_t kn = 0, sn = 0, in = 0; uint8_t out[255 * WCR_MAX_DIGEST]; if (argc < 5 || to_int(ctx...
- `n_spki_enc` (function) `src/js_crypto.c:224` `static JSValue n_spki_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- size_t pn = 0, sn = 0; uint8_t out[1024]; if (argc < 5 || to_int(ctx, argv[0], 0, WCR_HASH_COUNT - 1, &h) != 0 ||...
- `n_spki_dec` (function) `src/js_crypto.c:237` `static JSValue n_spki_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- /* (curve, q) -> SPKI DER static JSValue n_spki_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {...
- `n_pkcs8_enc` (function) `src/js_crypto.c:251` `static JSValue n_pkcs8_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- static JSValue n_spki_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) { (void)t; size_t n = 0...
- `n_pkcs8_dec` (function) `src/js_crypto.c:267` `static JSValue n_pkcs8_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv)` -- int c = 0; size_t dn = 0, qn = 0, len = 0; uint8_t der[WCR_MAX_DER]; if (argc < 3 || to_int(ctx, argv[0], 0...
- `jcr_install` (function) `src/js_crypto.c:437` `int jcr_install(JSContext *ctx, JSValueConst crypto, JSValueConst digest_fn)`

## src/js_cssom.c
Depends on: `include/css_computed.h`, `include/js_cssom.h`, `src/js_css_props.inc`, `src/js_native_internal.h`
- `jcso_ua_display` (function) `src/js_cssom.c:153` `static JSValue jcso_ua_display(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv)` -- "  var gcs=function getComputedStyle(el){ var pseudo=arguments[1];\n" "    if(!arguments.length) throw new...
- `jcso_prop` (function) `src/js_cssom.c:162` `static JSValue jcso_prop(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv, int mag...` -- static const char JCSO_COMPUTED[] = JCS_COMPUTED; static const char JCSO_PROTO[] = JCS_PROTO; static const char...
- `jcso_accessors` (function) `src/js_cssom.c:171` `static int jcso_accessors(JSContext *ctx, JSValueConst sp, JSValueConst pget, JSValueConst pset)`
- `jcso_install` (function) `src/js_cssom.c:195` `int jcso_install(js_context *jc)`

## src/js_cssrule.c
Depends on: `include/js_cssrule.h`, `src/js_native_internal.h`
- `jcu_install` (function) `src/js_cssrule.c:150` `int jcu_install(js_context *jc)`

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

## src/js_dom.c
Depends on: `include/dom.h`, `include/freebug.h`, `include/html_parse.h`, `include/js_adopt.h`, `include/js_cssom.h`, `include/js_cssrule.h`, `include/js_doc_all.h`, `include/js_dom.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_range.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_url.h`, `include/sel_syntax.h`, `include/web_storage.h`, `src/js_custom_elements.h`, `src/js_dom_ext.h`, `src/js_dom_internal.h`, `src/js_location_internal.h`, `src/js_native_internal.h`
- `jd_opaque_get` (function) `src/js_dom.c:29` `jd_opaque *jd_opaque_get(JSContext *ctx)`
- `jd_idx` (function) `src/js_dom.c:33` `dom_index *jd_idx(JSContext *ctx)`
- `jd_handle` (function) `src/js_dom.c:42` `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)` -- Coerces a JS argument to a node handle.
- `jd_handle_or_null` (function) `src/js_dom.c:49` `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)`
- `m_node_count` (function) `src/js_dom.c:55` `static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,
                            in...`
- `m_get_element_by_id` (function) `src/js_dom.c:61` `static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,
                       ...`
- `jd_query_list` (function) `src/js_dom.c:72` `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)` -- return JS_NewInt64(ctx, (int64_t)dom_node_count(jd_idx(ctx))); } static JSValue m_get_element_by_id(JSContext *ctx...
- `m_get_by_tag` (function) `src/js_dom.c:104` `static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,
                            in...`
- `m_get_by_class` (function) `src/js_dom.c:110` `static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_tag_name` (function) `src/js_dom.c:116` `static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_get_attribute` (function) `src/js_dom.c:126` `static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
- `m_parent` (function) `src/js_dom.c:139` `static JSValue m_parent(JSContext *ctx, JSValueConst this_val,
                        int argc, ...`
- `m_first_child` (function) `src/js_dom.c:147` `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,
                             ...`
- `m_node_kind` (function) `src/js_dom.c:156` `static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- dom_node_id h; if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION; return jd_handle_or_null(ctx...
- `m_child_node` (function) `src/js_dom.c:163` `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_sibling_node` (function) `src/js_dom.c:170` `static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_create_char` (function) `src/js_dom.c:178` `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- (void)this_val; (void)argc; dom_node_id h; if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION; return...
- `m_next_sibling` (function) `src/js_dom.c:192` `static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_precedes` (function) `src/js_dom.c:200` `static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_text_content` (function) `src/js_dom.c:211` `static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_set_text` (function) `src/js_dom.c:221` `static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,
                          int ar...`
- `m_get_title` (function) `src/js_dom.c:235` `static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,
                           int ...`
- `m_set_title` (function) `src/js_dom.c:243` `static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,
                           int ...`
- `m_create_element` (function) `src/js_dom.c:256` `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_append_child` (function) `src/js_dom.c:268` `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_move_children` (function) `src/js_dom.c:279` `static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.moveChildren(src, parent, where, ref|null): every child node of src (text * included) into parent at where (0...
- `m_take_template` (function) `src/js_dom.c:293` `static JSValue m_take_template(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {...
- `m_set_defined` (function) `src/js_dom.c:302` `static JSValue m_set_defined(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (where < DOM_AT_END || where > DOM_AFTER_REF) return JS_FALSE; return JS_NewBool(ctx...
- `m_clone_node` (function) `src/js_dom.c:310` `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- if (argc < 2 || jd_handle(ctx, argv[0], &t) < 0 || jd_handle(ctx, argv[1], &h) < 0) return JS_EXCEPTION; return...
- `m_insert_before` (function) `src/js_dom.c:320` `static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,
                           ...` -- return JS_NewBool(ctx, dom_set_custom_defined(jd_idx(ctx), h) == DOM_OK); } /* __dom.cloneNode(h, deep): a detached...
- `m_remove_child` (function) `src/js_dom.c:332` `static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,
                            ...`
- `m_set_attribute` (function) `src/js_dom.c:341` `static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,
                           ...`
- `m_remove_attribute` (function) `src/js_dom.c:357` `static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,
                        ...`
- `m_set_inner_html` (function) `src/js_dom.c:369` `static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_get_inner_html` (function) `src/js_dom.c:385` `static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,
                          ...` -- innerHTML getter (2026-07-11): serializes the node's children (bounded in dom.c; * over-cap or invalid handle yields...
- `m_rect` (function) `src/js_dom.c:430` `static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.rect(h): [x, y, w, h, scrollWidth, scrollHeight] of h in document coordinates from the * installed layout...
- `m_computed` (function) `src/js_dom.c:453` `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.computed(h, prop): the cascade's computed value of `prop` (kebab-case) for h as a string, "" for an unknown...
- `m_focused` (function) `src/js_dom.c:473` `static JSValue m_focused(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- const char *prop = NULL; if (argc > 1 && !JS_IsUndefined(argv[1]) && !JS_IsNull(argv[1])) { prop = JS_ToCString(ctx...
- `m_mutations` (function) `src/js_dom.c:491` `static JSValue m_mutations(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)`
- `m_query_selector` (function) `src/js_dom.c:522` `static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,
                          ...` -- return a; } /* --- install --- typedef struct jd_method { const char *name; JSCFunction *fn; int          nargs; }...
- `m_sel_ok` (function) `src/js_dom.c:536` `static JSValue m_sel_ok(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` -- __dom.selOk(sel): sel is a well-formed selectors string (spec/sel_syntax.md); the page-facing * wrappers throw...
- `query_all` (function) `src/js_dom.c:551` `static JSValue query_all(JSContext *ctx, JSValueConst *argv, int deep)` -- __dom.querySelectorAll(root, sel) -> array of handles, in root's own tree (a page query); __dom.queryAllDeep pierces...
- `m_query_selector_all` (function) `src/js_dom.c:585` `static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,
                      ...`
- `m_query_all_deep` (function) `src/js_dom.c:591` `static JSValue m_query_all_deep(JSContext *ctx, JSValueConst this_val,
                          ...`
- `m_matches` (function) `src/js_dom.c:597` `static JSValue m_matches(JSContext *ctx, JSValueConst this_val,
                         int argc...`
- `m_closest` (function) `src/js_dom.c:609` `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,
                         int argc...`
- `m_attr_names` (function) `src/js_dom.c:621` `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,
                            in...`
- `jd_is_mutator` (function) `src/js_dom.c:695` `static int jd_is_mutator(const char *name)`
- `jd_freeze_mutators` (function) `src/js_dom.c:701` `static int jd_freeze_mutators(JSContext *jsctx)`
- `table` (function) `src/js_dom.c:740` `* a table (__dom.viewport() non-null);`
- `attrNames` (function) `src/js_dom.c:812` `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so
     * a missing '...`
- `scripts` (function) `src/js_dom.c:1036` `* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without...`
- `context` (function) `src/js_dom.c:1068` `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...`
- `line` (function) `src/js_dom.c:1102` `* Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */ " var NLN=new WeakMap();`
- `enough` (function) `src/js_dom.c:1218` `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...`
- `ms` (function) `src/js_dom.c:1375` `* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);`
- `cancels` (function) `src/js_dom.c:1601` `* cancels (HTML 4.10.5.4 legacy pre-activation);`
- `empty` (function) `src/js_dom.c:1620` `* inert: DOM interface constructors are empty (instanceof yields false, harmless);`
- `geometry` (function) `src/js_dom.c:1622` `* constant geometry (zero real leak);`
- `size` (function) `src/js_dom.c:1625` `* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);`
- `js_env` (function) `src/js_dom.c:1628` `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the
 * document shim (uses...`
- `jd_install` (function) `src/js_dom.c:2083` `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)`
- `jd_rebind` (function) `src/js_dom.c:2171` `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)`
- `jd_flush_custom_elements` (function) `src/js_dom.c:2181` `void jd_flush_custom_elements(js_context *ctx)`
- `fails` (function) `src/js_dom.c:2202` `* cap is reached or an allocation fails (caller stops), else 0. */
static int cb_append(char **bu...`
- `jd_install_console` (function) `src/js_dom.c:2316` `jd_status jd_install_console(js_context *ctx, fb_buffer *log)`
- `jd_set_cookies` (function) `src/js_dom.c:2353` `jd_status jd_set_cookies(js_context *ctx, const char *cookies)`
- `jd_get_cookies` (function) `src/js_dom.c:2373` `int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz)`
- `jd_set_computed` (function) `src/js_dom.c:2396` `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)`
- `jd_set_geometry` (function) `src/js_dom.c:2407` `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)`


Next: [API_p16.md](API_p16.md)
