# Symbols (page 22 of 42)
Previous: [SYMBOLS_p21.md](SYMBOLS_p21.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `in_list` | function | `src/header_ops.c:15` | `static int in_list(const char *const *l, size_t n, const char *name, size_t len)` |
| `line_at` | function | `src/header_ops.c:110` | `static const char *line_at(const char *s, size_t *name_len)` |
| `low` | function | `src/header_ops.c:7` | `static char low(char c)` |
| `name_ok` | function | `src/header_ops.c:22` | `static int name_ok(const char *s, size_t n)` |
| `same` | function | `src/header_ops.c:9` | `static int same(const char *a, size_t n, const char *b, size_t m)` |
| `chain_of` | function | `src/hit_stack.c:18` | `static void chain_of(const hs_elem *e, size_t i, hs_chain *c)` |
| `hs_chain` | struct | `src/hit_stack.c:12` | `` |
| `hs_holds` | function | `src/hit_stack.c:57` | `int hs_holds(double w, double h, const double radius[4], double x, double y)` |
| `hs_key` | struct | `src/hit_stack.c:9` | `` |
| `hs_pick` | function | `src/hit_stack.c:88` | `size_t hs_pick(const hs_elem *e, size_t n, dom_node_id *out, size_t cap)` |
| `inside` | function | `src/hit_stack.c:72` | `static int inside(const hs_elem *e)` |
| `is_layer` | function | `src/hit_stack.c:14` | `static int is_layer(const hs_elem *e)` |
| `k` | type_alias | `src/hit_stack.c:11` | `typedef struct hs_chain { hs_key k[HS_MAX_CHAIN + 1];` |
| `key_cmp` | function | `src/hit_stack.c:42` | `static int key_cmp(const hs_key *a, const hs_key *b)` |
| `over` | function | `src/hit_stack.c:49` | `static int over(const hs_chain *a, const hs_chain *b)` |
| `rank` | type_alias | `src/hit_stack.c:9` | `typedef struct hs_key { int rank;` |
| `targetable` | function | `src/hit_stack.c:74` | `static int targetable(const hs_elem *e, size_t i)` |
| `HLS_HOST_MAX` | macro | `src/hls.c:305` | `#define HLS_HOST_MAX` |
| `HLS_TAG_MAX` | macro | `src/hls.c:32` | `#define HLS_TAG_MAX` |
| `HLS_TS_PACKET` | macro | `src/hls.c:277` | `#define HLS_TS_PACKET` |
| `HLS_TS_PROBE` | macro | `src/hls.c:278` | `#define HLS_TS_PROBE` |
| `_GNU_SOURCE` | macro | `src/hls.c:21` | `#define _GNU_SOURCE` |
| `_POSIX_C_SOURCE` | macro | `src/hls.c:22` | `#define _POSIX_C_SOURCE` |
| `authority_seen_before` | function | `src/hls.c:338` | `static int authority_seen_before(const hls_playlist *pl, size_t i, const char *a, size_t alen)` |
| `hls_mirror_url` | function | `src/hls.c:348` | `size_t hls_mirror_url(const hls_playlist *pl, const char *seg_abs, size_t k,                     ...` |
| `hls_parse` | function | `src/hls.c:85` | `hls_status hls_parse(const char *text, size_t len, hls_playlist **out)` |
| `hls_playlist_free` | function | `src/hls.c:266` | `void hls_playlist_free(hls_playlist *pl)` |
| `hls_resolve_url` | function | `src/hls.c:236` | `size_t hls_resolve_url(const char *base_url, const char *segment_url,                        char...` |
| `hls_segment_payload` | function | `src/hls.c:290` | `long hls_segment_payload(long http_code, const unsigned char *body, size_t len)` |
| `hls_select_variant` | function | `src/hls.c:215` | `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h)` |
| `host_parts` | function | `src/hls.c:321` | `static int host_parts(const char *a, size_t alen, char host[HLS_HOST_MAX], char site[HLS_HOST_MAX...` |
| `https_authority` | function | `src/hls.c:309` | `static int https_authority(const char *url, const char **a, size_t *alen)` |
| `last_char` | function | `src/hls.c:43` | `static const char *last_char(const char *s, size_t n, int c)` |
| `name` | function | `src/hls.c:51` | `* attr is the attribute name (e.g. "BANDWIDTH=");` |
| `parse_attr_long` | function | `src/hls.c:53` | `static int parse_attr_long(const char *attrs, const char *end,                            const c...` |
| `parse_attr_resolution` | function | `src/hls.c:67` | `static void parse_attr_resolution(const char *attrs, const char *end,                            ...` |
| `ts_sync_at` | function | `src/hls.c:281` | `static int ts_sync_at(const unsigned char *b, size_t len, size_t off)` |
| `HCF_BIN_DIR` | macro | `src/host_conf.c:10` | `#define HCF_BIN_DIR` |
| `HCF_DATA_SUBDIR` | macro | `src/host_conf.c:11` | `#define HCF_DATA_SUBDIR` |
| `HCF_REPO_SUBDIR` | macro | `src/host_conf.c:12` | `#define HCF_REPO_SUBDIR` |
| `HCF_SELF_EXE` | macro | `src/host_conf.c:13` | `#define HCF_SELF_EXE` |
| `HCF_USER_SUBDIR` | macro | `src/host_conf.c:9` | `#define HCF_USER_SUBDIR` |
| `_DEFAULT_SOURCE` | macro | `src/host_conf.c:1` | `#define _DEFAULT_SOURCE` |
| `add_dir` | function | `src/host_conf.c:15` | `static void add_dir(hcf_dirs *out, const char *path)` |
| `hcf_load_allowlist` | function | `src/host_conf.c:102` | `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname)` |
| `hcf_load_filter` | function | `src/host_conf.c:91` | `hb_set *hcf_load_filter(const hcf_dirs *dirs)` |
| `hcf_search_dirs` | function | `src/host_conf.c:41` | `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out)` |
| `hcf_search_dirs_from_env` | function | `src/host_conf.c:54` | `void hcf_search_dirs_from_env(hcf_dirs *out)` |
| `hcf_shipped_dir` | function | `src/host_conf.c:25` | `int hcf_shipped_dir(const char *exe, char *out, size_t cap)` |
| `load_into` | function | `src/host_conf.c:84` | `static void load_into(hb_set *s, const char *dir, const char *name, hb_list list)` |
| `read_conf` | function | `src/host_conf.c:63` | `static char *read_conf(const char *dir, const char *name)` |
| `HB_INIT_CAP` | macro | `src/hostblock.c:20` | `#define HB_INIT_CAP` |
| `HB_MAX_HOST` | macro | `src/hostblock.c:19` | `#define HB_MAX_HOST` |
| `count_one` | function | `src/hostblock.c:316` | `static int count_one(void *ctx, const char *domain)` |
| `google_cmp` | function | `src/hostblock.c:216` | `static int google_cmp(const void *k, const void *e)` |
| `google_country` | function | `src/hostblock.c:221` | `static int google_country(const char *s)` |
| `hb_check` | function | `src/hostblock.c:250` | `hb_decision hb_check(const hb_set *s, const char *host)` |
| `hb_check_subresource` | function | `src/hostblock.c:276` | `hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)` |
| `hb_count` | function | `src/hostblock.c:322` | `size_t hb_count(const hb_set *s, hb_list list)` |
| `hb_each` | function | `src/hostblock.c:301` | `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx)` |
| `hb_free` | function | `src/hostblock.c:156` | `void hb_free(hb_set *s)` |
| `hb_is_allowlisted` | function | `src/hostblock.c:281` | `int hb_is_allowlisted(const hb_set *s, const char *host)` |
| `hb_is_google` | function | `src/hostblock.c:230` | `int hb_is_google(const char *host)` |
| `hb_lists` | function | `src/hostblock.c:309` | `int hb_lists(const hb_set *s, hb_list list, const char *host)` |
| `hb_load` | function | `src/hostblock.c:165` | `hb_status hb_load(hb_set *s, const char *text, hb_list list)` |
| `hb_new` | function | `src/hostblock.c:151` | `hb_set *hb_new(void)` |
| `hb_refuse_google` | function | `src/hostblock.c:242` | `void hb_refuse_google(hb_set *s, int on)` |
| `hb_set` | struct | `src/hostblock.c:30` | `` |
| `hb_table` | struct | `src/hostblock.c:24` | `` |
| `is_domain_char` | function | `src/hostblock.c:129` | `static int is_domain_char(char c)` |
| `is_ip_token` | function | `src/hostblock.c:120` | `static int is_ip_token(const char *s, size_t n)` |
| `listed` | function | `src/hostblock.c:101` | `static int listed(const hb_set *s, hb_list list, const char *key)` |
| `lower` | function | `src/hostblock.c:114` | `static char lower(char c)` |
| `table_contains` | function | `src/hostblock.c:94` | `static int table_contains(const hb_table *t, const char *key)` |
| `table_free` | function | `src/hostblock.c:105` | `static void table_free(hb_table *t)` |
| `table_grow` | function | `src/hostblock.c:51` | `static int table_grow(hb_table *t, size_t newcap)` |
| `table_insert` | function | `src/hostblock.c:73` | `static int table_insert(hb_table *t, const char *key, size_t klen)` |
| `table_probe` | function | `src/hostblock.c:40` | `static size_t table_probe(const hb_table *t, const char *key, size_t klen)` |
| `vetoed` | function | `src/hostblock.c:246` | `static int vetoed(const hb_set *s, const char *host)` |
| `contains_ci` | function | `src/hostedit.c:170` | `static int contains_ci(const char *hs, size_t hl, const char *needle)` |
| `emit` | function | `src/hostedit.c:116` | `static int emit(char *out, size_t cap, size_t *n, const char *s, size_t l)` |
| `has_host_cb` | function | `src/hostedit.c:106` | `static int has_host_cb(const char *ts, size_t tl, void *ctx)` |
| `he_cdn_kind` | function | `src/hostedit.c:228` | `he_cdn_kind_t he_cdn_kind(const char *url)` |
| `he_lower` | function | `src/hostedit.c:12` | `static char he_lower(char c)` |
| `he_make_line` | function | `src/hostedit.c:41` | `he_status he_make_line(const char *host, char *out, size_t cap)` |
| `he_rewrite` | function | `src/hostedit.c:126` | `he_status he_rewrite(const char *text, const char *host, he_edit op, char *out, size_t cap)` |
| `he_scan` | function | `src/hostedit.c:80` | `static int he_scan(const char *text, int (*fn)(const char *, size_t, void *), void *ctx)` |
| `he_suggest` | function | `src/hostedit.c:219` | `int he_suggest(const char *text, const char *query,                char results[][HE_MAX_HOST + 1...` |
| `he_text_has_host` | function | `src/hostedit.c:110` | `int he_text_has_host(const char *text, const char *host)` |
| `is_blank` | function | `src/hostedit.c:124` | `static int is_blank(char c)` |
| `is_ip_token` | function | `src/hostedit.c:67` | `static int is_ip_token(const char *ts, const char *te)` |
| `is_label_char` | function | `src/hostedit.c:16` | `static int is_label_char(char c)` |
| `starts_with_ci` | function | `src/hostedit.c:183` | `static int starts_with_ci(const char *hs, size_t hl, const char *pfx)` |
| `suggest_cb` | function | `src/hostedit.c:199` | `static int suggest_cb(const char *ts, size_t tl, void *vctx)` |
| `suggest_ctx` | struct | `src/hostedit.c:191` | `` |
| `valid_host` | function | `src/hostedit.c:22` | `static int valid_host(const char *host, size_t n)` |
| `_POSIX_C_SOURCE` | macro | `src/html_parse.c:9` | `#define _POSIX_C_SOURCE` |
| `attr_has_token_ci` | function | `src/html_parse.c:288` | `static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle)` |
| `attr_is_event_handler` | function | `src/html_parse.c:49` | `static int attr_is_event_handler(const lxb_dom_attr_t *attr)` |
| `dup_bytes` | function | `src/html_parse.c:29` | `static char *dup_bytes(const lxb_char_t *src, size_t len)` |
| `hp_config_default` | function | `src/html_parse.c:430` | `hp_config hp_config_default(void)` |
| `hp_document` | struct | `src/html_parse.c:23` | `` |
| `hp_document_free` | function | `src/html_parse.c:559` | `void hp_document_free(hp_document *doc)` |
| `hp_document_root` | function | `src/html_parse.c:565` | `const void *hp_document_root(const hp_document *doc)` |
| `hp_element_count` | function | `src/html_parse.c:485` | `size_t hp_element_count(const hp_document *doc)` |
| `hp_event_handler_count` | function | `src/html_parse.c:505` | `size_t hp_event_handler_count(const hp_document *doc)` |
| `hp_extract_script_list` | function | `src/html_parse.c:182` | `hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)` |
| `hp_extract_stylesheets` | function | `src/html_parse.c:328` | `hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)` |
| `hp_extract_text` | function | `src/html_parse.c:521` | `char *hp_extract_text(const hp_document *doc, size_t *out_len)` |
| `hp_free` | function | `src/html_parse.c:555` | `void hp_free(char *buf)` |
| `hp_free_scripts` | function | `src/html_parse.c:272` | `void hp_free_scripts(hp_script *scripts, size_t count)` |
| `hp_free_stylesheets` | function | `src/html_parse.c:357` | `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)` |
| `hp_get_title` | function | `src/html_parse.c:540` | `char *hp_get_title(const hp_document *doc, size_t *out_len)` |
| `hp_line_of` | function | `src/html_parse.c:570` | `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from)` |
| `hp_meta_csp` | function | `src/html_parse.c:389` | `char *hp_meta_csp(const hp_document *doc, int *bad)` |
| `hp_parse` | function | `src/html_parse.c:449` | `hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)` |
| `hp_script_count` | function | `src/html_parse.c:495` | `size_t hp_script_count(const hp_document *doc)` |
| `hp_validate_input` | function | `src/html_parse.c:439` | `hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)` |
| `link_is_stylesheet` | function | `src/html_parse.c:309` | `static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,      ...` |
| `lxb_dom_element_has_attribute` | function | `src/html_parse.c:264` | `&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);` |
| `metas_admit_handlers` | function | `src/html_parse.c:381` | `static int metas_admit_handlers(lxb_html_document_t *document)` |
| `next_meta_csp` | function | `src/html_parse.c:364` | `static const lxb_char_t *next_meta_csp(lxb_html_document_t *document, lxb_dom_node_t **at, size_t...` |
| `node_is_script` | function | `src/html_parse.c:56` | `static int node_is_script(const lxb_dom_node_t *node)` |
| `node_next` | function | `src/html_parse.c:39` | `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `script_classify` | function | `src/html_parse.c:141` | `static int script_classify(const lxb_dom_node_t *n,                            const lxb_char_t *...` |
| `strip_event_handlers` | function | `src/html_parse.c:407` | `static void strip_event_handlers(lxb_html_document_t *document)` |
| `strip_scripts` | function | `src/html_parse.c:62` | `static void strip_scripts(lxb_html_document_t *document)` |
| `type_is` | function | `src/html_parse.c:102` | `static int type_is(const lxb_char_t *t, size_t len, const char *word)` |
| `type_is_javascript` | function | `src/html_parse.c:126` | `static int type_is_javascript(const lxb_char_t *t, size_t len)` |
| `type_is_module` | function | `src/html_parse.c:119` | `static int type_is_module(const lxb_char_t *t, size_t len)` |
| `HC_EVICT_EVERY` | macro | `src/http_cache.c:34` | `#define HC_EVICT_EVERY` |
| `HC_KEY_FILE` | macro | `src/http_cache.c:31` | `#define HC_KEY_FILE` |
| `HC_MAGIC` | macro | `src/http_cache.c:32` | `#define HC_MAGIC` |
| `HC_MAX_AGE_CAP` | macro | `src/http_cache.c:35` | `#define HC_MAX_AGE_CAP` |
| `HC_NAME_HEX` | macro | `src/http_cache.c:33` | `#define HC_NAME_HEX` |
| `_POSIX_C_SOURCE` | macro | `src/http_cache.c:7` | `#define _POSIX_C_SOURCE` |
| `cc_find` | function | `src/http_cache.c:74` | `static int cc_find(const char *cc, const char *name, const char **val)` |
| `cc_max_age` | function | `src/http_cache.c:92` | `static int cc_max_age(const char *cc, long *out)` |
| `days_from_civil` | function | `src/http_cache.c:46` | `static long days_from_civil(int y, int m, int d)` |
| `days_in_month` | function | `src/http_cache.c:39` | `static int days_in_month(int y, int m)` |
| `ent` | struct | `src/http_cache.c:423` | `` |
| `entry_path` | function | `src/http_cache.c:162` | `static int entry_path(const hc_store *s, char kind, const char *partition, const char *url,      ...` |
| `evict` | function | `src/http_cache.c:422` | `static void evict(hc_store *s)` |
| `get_locked` | function | `src/http_cache.c:411` | `static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta,  ...` |
| `has_nl` | function | `src/http_cache.c:317` | `static int has_nl(const char *s)` |
| `hc_body_free` | function | `src/http_cache.c:311` | `void hc_body_free(uint8_t *body, size_t len)` |
| `hc_classify` | function | `src/http_cache.c:136` | `hc_class hc_classify(const hc_meta *m, time_t now)` |
| `hc_clear` | function | `src/http_cache.c:499` | `void hc_clear(hc_store *s)` |
| `hc_close` | function | `src/http_cache.c:303` | `void hc_close(hc_store *s)` |
| `hc_get` | function | `src/http_cache.c:506` | `hc_status hc_get(hc_store *s, const char *partition, const char *url, hc_meta *meta,             ...` |
| `hc_lifetime` | function | `src/http_cache.c:115` | `long hc_lifetime(const hc_meta *m)` |
| `hc_open` | function | `src/http_cache.c:272` | `hc_status hc_open(hc_store **out, const char *dir, const uint8_t wrap[LS_KEY_LEN])` |
| `hc_parse_http_date` | function | `src/http_cache.c:55` | `time_t hc_parse_http_date(const char *s)` |
| `hc_put` | function | `src/http_cache.c:515` | `hc_status hc_put(hc_store *s, const char *partition, const char *url, const hc_meta *meta,       ...` |
| `hc_redirect_get` | function | `src/http_cache.c:532` | `hc_status hc_redirect_get(hc_store *s, const char *from, time_t now, char *out, size_t cap)` |
| `hc_redirect_put` | function | `src/http_cache.c:524` | `hc_status hc_redirect_put(hc_store *s, const char *from, const char *to, time_t now)` |
| `hc_resume` | function | `src/http_cache.c:294` | `hc_status hc_resume(hc_store *s, const uint8_t wrap[LS_KEY_LEN])` |
| `hc_storable` | function | `src/http_cache.c:107` | `int hc_storable(long http_code, const hc_meta *m, size_t body_len)` |
| `hc_store` | struct | `src/http_cache.c:146` | `` |
| `hc_suspend` | function | `src/http_cache.c:287` | `void hc_suspend(hc_store *s)` |
| `hex_of` | function | `src/http_cache.c:155` | `static void hex_of(const uint8_t *b, size_t n, char *out)` |
| `keys_load` | function | `src/http_cache.c:232` | `static hc_status keys_load(hc_store *s, const uint8_t wrap[LS_KEY_LEN], int fresh)` |
| `keys_wipe` | function | `src/http_cache.c:265` | `static void keys_wipe(hc_store *s)` |
| `load_entry` | function | `src/http_cache.c:352` | `static hc_status load_entry(hc_store *s, const char *path, hc_meta *m, uint8_t **body,           ...` |
| `meta_ok` | function | `src/http_cache.c:319` | `static int meta_ok(const hc_meta *m)` |
| `put_locked` | function | `src/http_cache.c:460` | `static hc_status put_locked(hc_store *s, const char *partition, const char *url, const hc_meta *m...` |
| `read_file` | function | `src/http_cache.c:208` | `static uint8_t *read_file(const char *path, size_t max, size_t *len)` |
| `redirect_get_locked` | function | `src/http_cache.c:485` | `static hc_status redirect_get_locked(hc_store *s, const char *from, time_t now, char *out, size_t...` |
| `redirect_put_locked` | function | `src/http_cache.c:472` | `static hc_status redirect_put_locked(hc_store *s, const char *from, const char *to, time_t now)` |
| `remove_entries` | function | `src/http_cache.c:180` | `static void remove_entries(const char *dir)` |
| `store_entry` | function | `src/http_cache.c:326` | `static hc_status store_entry(hc_store *s, const char *path, const hc_meta *m,                    ...` |
| `write_atomic` | function | `src/http_cache.c:192` | `static int write_atomic(const char *path, const uint8_t *data, size_t len)` |
| `IDN_QUERY_FIELD_MAX` | macro | `src/identity.c:18` | `#define IDN_QUERY_FIELD_MAX` |
| `_GNU_SOURCE` | macro | `src/identity.c:7` | `#define _GNU_SOURCE` |
| `append` | function | `src/identity.c:187` | `static int append(char *buf, size_t *n, size_t cap, const char *fmt, ...)` |
| `append_pct` | function | `src/identity.c:198` | `static int append_pct(char *buf, size_t *n, size_t cap, const char *s)` |
| `hexval` | function | `src/identity.c:158` | `static int hexval(int ch)` |
| `idn_accept_language` | function | `src/identity.c:114` | `size_t idn_accept_language(const idn_config *c, char *out, size_t cap)` |
| `idn_apply_query` | function | `src/identity.c:282` | `unsigned idn_apply_query(idn_config *c, const char *query)` |
| `idn_clear_geo` | function | `src/identity.c:104` | `void idn_clear_geo(idn_config *c)` |
| `idn_defaults` | function | `src/identity.c:23` | `void idn_defaults(idn_config *c)` |
| `idn_is_default` | function | `src/identity.c:29` | `int idn_is_default(const idn_config *c)` |
| `idn_parse` | function | `src/identity.c:241` | `void idn_parse(idn_config *c, const char *text)` |
| `idn_primary_language` | function | `src/identity.c:144` | `size_t idn_primary_language(const idn_config *c, char *out, size_t cap)` |
| `idn_serialize` | function | `src/identity.c:207` | `size_t idn_serialize(const idn_config *c, char *out, size_t cap)` |
| `idn_set_geo` | function | `src/identity.c:92` | `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m)` |
| `idn_set_languages` | function | `src/identity.c:64` | `int idn_set_languages(idn_config *c, const char *list)` |
| `idn_set_user_agent` | function | `src/identity.c:35` | `int idn_set_user_agent(idn_config *c, const char *ua)` |
| `idn_user_agent` | function | `src/identity.c:110` | `const char *idn_user_agent(const idn_config *c)` |
| `is_alnum` | function | `src/identity.c:21` | `static int is_alnum(char c)` |
| `is_alpha` | function | `src/identity.c:20` | `static int is_alpha(char c)` |
| `parse_geo` | function | `src/identity.c:228` | `static int parse_geo(const char *s, double *lat, double *lon, double *acc)` |
| `parse_number` | function | `src/identity.c:275` | `static int parse_number(const char *s, double *out)` |
| `pct_decode` | function | `src/identity.c:167` | `static long pct_decode(const char *s, size_t n, char *out, size_t cap, int plus)` |
| `tag_valid` | function | `src/identity.c:51` | `static int tag_valid(const char *s, size_t n)` |
| `MS_PER_MIN` | macro | `src/idle_lock.c:6` | `#define MS_PER_MIN` |
| `ilk_minutes` | function | `src/idle_lock.c:8` | `int ilk_minutes(long asked)` |
| `ilk_wait_ms` | function | `src/idle_lock.c:15` | `int ilk_wait_ms(uint64_t now, uint64_t used, int minutes)` |
| `GIF_LZW_MAX_CODES` | macro | `src/image_decode.c:254` | `#define GIF_LZW_MAX_CODES` |
| `PNG_IHDR_MIN` | macro | `src/image_decode.c:34` | `#define PNG_IHDR_MIN` |
| `exit` | function | `src/image_decode.c:6` | `* malformed stream fails closed instead of calling exit(). GIF uses an own pure-C * bounded LZW decoder (no giflib)....` |
| `gb_next_code` | function | `src/image_decode.c:299` | `static int gb_next_code(gif_bits *b, unsigned width, unsigned *out)` |
| `gif_bits` | struct | `src/image_decode.c:291` | `` |
| `gif_deinterlace_row` | function | `src/image_decode.c:320` | `static uint32_t gif_deinterlace_row(uint32_t r, uint32_t fh)` |
| `gif_put_pixel` | function | `src/image_decode.c:335` | `static void gif_put_pixel(uint32_t *canvas, uint32_t cw, uint32_t ch,                           u...` |
| `gif_reader` | struct | `src/image_decode.c:256` | `` |
| `gr_skip` | function | `src/image_decode.c:274` | `static int gr_skip(gif_reader *r, size_t n)` |
| `gr_skip_subblocks` | function | `src/image_decode.c:281` | `static int gr_skip_subblocks(gif_reader *r)` |
| `gr_u16le` | function | `src/image_decode.c:267` | `static int gr_u16le(gif_reader *r, uint16_t *out)` |
| `gr_u8` | function | `src/image_decode.c:261` | `static int gr_u8(gif_reader *r, uint8_t *out)` |
| `img_decode` | function | `src/image_decode.c:554` | `img_status img_decode(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_gif` | function | `src/image_decode.c:355` | `img_status img_decode_gif(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_jpeg` | function | `src/image_decode.c:167` | `img_status img_decode_jpeg(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_png` | function | `src/image_decode.c:102` | `img_status img_decode_png(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_webp` | function | `src/image_decode.c:521` | `img_status img_decode_webp(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_dimensions_ok` | function | `src/image_decode.c:68` | `int img_dimensions_ok(uint32_t w, uint32_t h)` |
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
| `decode` | function | `src/image_loader.c:83` | `static void decode(il_loader *l, const char *href, const char *body, size_t len, tab_image *out)` |
| `destroy` | function | `src/image_loader.c:75` | `static void destroy(il_loader *l)` |
| `il_close` | function | `src/image_loader.c:173` | `void il_close(il_loader *l)` |
| `il_loader` | struct | `src/image_loader.c:33` | `` |
| `il_new` | function | `src/image_loader.c:58` | `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd)` |
| `il_req` | struct | `src/image_loader.c:18` | `` |
| `il_request` | function | `src/image_loader.c:141` | `int il_request(il_loader *l, const char *href, const char *data)` |
| `il_result_free` | function | `src/image_loader.c:49` | `void il_result_free(il_result *r)` |
| `il_uid` | function | `src/image_loader.c:56` | `uint64_t il_uid(const il_loader *l)` |
| `req_free` | function | `src/image_loader.c:25` | `static void req_free(il_req *q)` |
| `serve` | function | `src/image_loader.c:98` | `static void serve(il_loader *l, char *href, char *data)` |
| `thread_main` | function | `src/image_loader.c:118` | `static void *thread_main(void *arg)` |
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
| `JD_COMPUTED_VALUE_MAX` | macro | `src/js_dom.c:492` | `#define JD_COMPUTED_VALUE_MAX` |
| `JD_POINT_MAX` | macro | `src/js_dom.c:517` | `#define JD_POINT_MAX` |
| `JD_QSA_INLINE` | macro | `src/js_dom.c:651` | `#define JD_QSA_INLINE` |
| `_GNU_SOURCE` | macro | `src/js_dom.c:10` | `#define _GNU_SOURCE` |
| `access` | function | `src/js_dom.c:945` | `* Named access (attrs['onsubmit']) and indexed access (attrs[0]) both return * the element's Attr (getAttributeNode);` |
| `attrNames` | function | `src/js_dom.c:947` | `* native attrNames(). jQuery's feature detection reads attrs[name].expando, so      * a missing '...` |
| `cancels` | function | `src/js_dom.c:1720` | `* cancels (HTML 4.10.5.4 legacy pre-activation);` |
| `context` | function | `src/js_dom.c:1201` | `* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area...` |
| `empty` | function | `src/js_dom.c:1741` | `* inert: DOM interface constructors are empty (instanceof yields false, harmless);` |
| `enough` | function | `src/js_dom.c:1328` | `* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery...` |
| `geometry` | function | `src/js_dom.c:1743` | `* constant geometry (zero real leak);` |
| `jd_flush_custom_elements` | function | `src/js_dom.c:2260` | `void jd_flush_custom_elements(js_context *ctx)` |
| `jd_freeze_mutators` | function | `src/js_dom.c:813` | `static int jd_freeze_mutators(JSContext *jsctx)` |
| `jd_handle` | function | `src/js_dom.c:43` | `int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)` |
| `jd_handle_or_null` | function | `src/js_dom.c:50` | `JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)` |
| `jd_idx` | function | `src/js_dom.c:34` | `dom_index *jd_idx(JSContext *ctx)` |
| `jd_install` | function | `src/js_dom.c:2157` | `jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)` |
| `jd_install_console` | function | `src/js_dom.c:2278` | `jd_status jd_install_console(js_context *ctx, fb_buffer *log)` |
| `jd_is_mutator` | function | `src/js_dom.c:807` | `static int jd_is_mutator(const char *name)` |
| `jd_method` | struct | `src/js_dom.c:618` | `` |
| `jd_opaque_get` | function | `src/js_dom.c:30` | `jd_opaque *jd_opaque_get(JSContext *ctx)` |
| `jd_query_list` | function | `src/js_dom.c:73` | `static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class)` |
| `jd_rebind` | function | `src/js_dom.c:2250` | `jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)` |
| `jd_set_computed` | function | `src/js_dom.c:2287` | `jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)` |
| `jd_set_geometry` | function | `src/js_dom.c:2338` | `jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)` |
| `jd_set_layout` | function | `src/js_dom.c:2308` | `jd_status jd_set_layout(js_context *ctx, jd_layout_fn fn, void *fn_ctx)` |
| `jd_set_link_sheet` | function | `src/js_dom.c:2318` | `jd_status jd_set_link_sheet(js_context *ctx, jd_link_sheet_fn fn, void *fn_ctx)` |
| `jd_set_point` | function | `src/js_dom.c:2328` | `jd_status jd_set_point(js_context *ctx, jd_point_fn fn, void *fn_ctx)` |
| `jd_set_rect` | function | `src/js_dom.c:2298` | `jd_status jd_set_rect(js_context *ctx, jd_rect_fn fn, void *fn_ctx)` |
| `js_env` | function | `src/js_dom.c:1749` | `* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the  * document shim (uses...` |
| `line` | function | `src/js_dom.c:1237` | `* Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */ " var NLN=new WeakMap(), NC=new...` |
| `m_append_child` | function | `src/js_dom.c:287` | `static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,                             ...` |
| `m_at` | function | `src/js_dom.c:520` | `static JSValue m_at(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_attr_names` | function | `src/js_dom.c:726` | `static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,                             in...` |
| `m_child_count` | function | `src/js_dom.c:179` | `static JSValue m_child_count(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_child_node` | function | `src/js_dom.c:171` | `static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_clone_node` | function | `src/js_dom.c:329` | `static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_closest` | function | `src/js_dom.c:714` | `static JSValue m_closest(JSContext *ctx, JSValueConst this_val,                          int argc...` |
| `m_computed` | function | `src/js_dom.c:498` | `static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_char` | function | `src/js_dom.c:194` | `static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv)` |
| `m_create_element` | function | `src/js_dom.c:272` | `static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,                           ...` |
| `m_first_child` | function | `src/js_dom.c:155` | `static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,                              ...` |

Next: [SYMBOLS_p23.md](SYMBOLS_p23.md)
