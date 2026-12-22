# Subsystem: src (page 8 of 18)
Previous: [KB_src_p7.md](KB_src_p7.md)

## src/gpu_proc.c
- Doc: confine: Confinement before the driver loads.
- Layer: utility
- Language: c
- Symbols:
  - `gpu_client` (struct, line 108)
  - `wr_all` (function, line 24) `static int wr_all(int fd, const void *b, size_t n)`
  - `rd_all` (function, line 35) `static int rd_all(int fd, void *b, size_t n)`
  - `confine` (function, line 52) `static int confine(void)`
  - `gpu_proc_main` (function, line 75) `void gpu_proc_main(int in_fd, int out_fd)`
  - `gpu_client_new` (function, line 115) `gpu_client *gpu_client_new(const char *exe)`
  - `gpu_client_reset` (function, line 128) `void gpu_client_reset(gpu_client *g)`
  - `gpu_client_free` (function, line 140) `void gpu_client_free(gpu_client *g)`
  - `spawn` (function, line 147) `static int spawn(gpu_client *g)`
  - `now_ms` (function, line 173) `static int64_t now_ms(void)`
  - `rd_deadline` (function, line 180) `static int rd_deadline(int fd, void *b, size_t n, int64_t deadline)`
  - `gpu_client_exec` (function, line 198) `gpu_status gpu_client_exec(gpu_client *g, const uint8_t *stream, size_t len,
                    ...`
  - `denylist` (function, line 55) `* seccomp denylist (no connect, bind, listen, accept, no non-AF_UNIX socket). */ (void)os_no_dump();`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`, `include/os_sandbox.h`

## src/grid_tracks.c
- Doc: track_reads: } else if (t == CSS_TRACK_MAX_CONTENT) { r.lo = r.hi = SK_MAX; } else if (t > 0 &&...
- Layer: utility
- Language: c
- Symbols:
  - `gtk_track` (struct, line 10)
  - `size_kind` (enum, line 8)
  - `hi` (type_alias, line 9) `typedef struct gtk_track { size_kind lo, hi;`
  - `track_of` (function, line 15) `static gtk_track track_of(gtk_mode mode, double avail, const int *track, const int *minv,
       ...`
  - `track_reads` (function, line 47) `static unsigned track_reads(gtk_mode mode, gtk_track t)`
  - `gtk_needs` (function, line 55) `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols,...`
  - `min_ask` (function, line 64) `static double min_ask(const gtk_item *it, size_kind lo)`
  - `span_of` (function, line 70) `static size_t span_of(const gtk_item *it, size_t ncols)`
  - `spanning_item` (function, line 77) `static void spanning_item(const gtk_track *t, const gtk_item *it, size_t sp, double gap,
        ...`
  - `fr_size` (function, line 109) `static double fr_size(const gtk_track *t, const double *base, size_t n, double space)`
  - `grow_to_limits` (function, line 127) `static void grow_to_limits(double *base, const double *limit, size_t n, double free_px)`
  - `gtk_columns` (function, line 143) `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap,
                   cons...`
  - `GTK_INF` (macro, line 5) `#define GTK_INF`
  - `GTK_EPS` (macro, line 6) `#define GTK_EPS`
- Depends on: `include/css.h`, `include/grid_tracks.h`

## src/group_index.c
- Doc: group_index (gi_) -- spec/group_index.md.
- Layer: utility
- Language: c
- Symbols:
  - `key_ok` (function, line 6) `static int key_ok(int k, size_t nkeys)`
  - `gi_build` (function, line 10) `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items)`
- Depends on: `include/group_index.h`

## src/header_ops.c
- Doc: line_at: while ((same_ext || q < before) && ho_next(&q, &d)) { if (!same(d.name, d.name_len...
- Layer: utility
- Language: c
- Symbols:
  - `low` (function, line 7) `static char low(char c)`
  - `same` (function, line 9) `static int same(const char *a, size_t n, const char *b, size_t m)`
  - `in_list` (function, line 15) `static int in_list(const char *const *l, size_t n, const char *name, size_t len)`
  - `name_ok` (function, line 22) `static int name_ok(const char *s, size_t n)`
  - `ho_allowed` (function, line 32) `int ho_allowed(ho_side side, char op, const char *name, size_t len)`
  - `ho_add` (function, line 44) `int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t nl,
         ...`
  - `ho_next` (function, line 67) `int ho_next(const char **p, ho_op *out)`
  - `ho_removes` (function, line 83) `int ho_removes(const char *block, const char *name)`
  - `ho_merge` (function, line 89) `void ho_merge(char *dst, size_t cap, const char *src, int same_ext)`
  - `line_at` (function, line 110) `static const char *line_at(const char *s, size_t *name_len)`
  - `ho_apply` (function, line 118) `char *ho_apply(const char *lines, const char *block)`
  - `ho_value` (function, line 158) `long ho_value(const char *lines, const char *name, char *out, size_t cap)`
  - `IN` (macro, line 20) `#define IN(l, name, len)`
- Depends on: `include/header_ops.h`

## src/hit_stack.c
- Doc: hs_key: hit_stack -- see include/hit_stack.h and spec/hit_stack.md.  #include "hit_stack.h"...
- Layer: utility
- Language: c
- Symbols:
  - `hs_key` (struct, line 9)
  - `hs_chain` (struct, line 12)
  - `rank` (type_alias, line 9) `typedef struct hs_key { int rank;`
  - `k` (type_alias, line 11) `typedef struct hs_chain { hs_key k[HS_MAX_CHAIN + 1];`
  - `is_layer` (function, line 14) `static int is_layer(const hs_elem *e)`
  - `chain_of` (function, line 18) `static void chain_of(const hs_elem *e, size_t i, hs_chain *c)`
  - `key_cmp` (function, line 42) `static int key_cmp(const hs_key *a, const hs_key *b)`
  - `over` (function, line 49) `static int over(const hs_chain *a, const hs_chain *b)`
  - `inside` (function, line 57) `static int inside(const hs_elem *e, double px, double py)`
  - `targetable` (function, line 62) `static int targetable(const hs_elem *e, size_t i, double px, double py)`
  - `hs_pick` (function, line 75) `size_t hs_pick(const hs_elem *e, size_t n, double px, double py, dom_node_id *out, size_t cap)`
- Depends on: `include/hit_stack.h`

## src/hls.c
- Doc: last_char: Finds the last occurrence of character `c` in `s` (length `n`). * Returns NULL if not...
- Layer: utility
- Language: c
- Symbols:
  - `last_char` (function, line 43) `static const char *last_char(const char *s, size_t n, int c)`
  - `parse_attr_long` (function, line 53) `static int parse_attr_long(const char *attrs, const char *end,
                           const c...`
  - `parse_attr_resolution` (function, line 67) `static void parse_attr_resolution(const char *attrs, const char *end,
                           ...`
  - `hls_parse` (function, line 85) `hls_status hls_parse(const char *text, size_t len, hls_playlist **out)`
  - `hls_select_variant` (function, line 215) `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h)`
  - `hls_resolve_url` (function, line 236) `size_t hls_resolve_url(const char *base_url, const char *segment_url,
                       char...`
  - `hls_playlist_free` (function, line 266) `void hls_playlist_free(hls_playlist *pl)`
  - `ts_sync_at` (function, line 281) `static int ts_sync_at(const unsigned char *b, size_t len, size_t off)`
  - `hls_segment_payload` (function, line 290) `long hls_segment_payload(long http_code, const unsigned char *body, size_t len)`
  - `https_authority` (function, line 309) `static int https_authority(const char *url, const char **a, size_t *alen)`
  - `host_parts` (function, line 321) `static int host_parts(const char *a, size_t alen, char host[HLS_HOST_MAX], char site[HLS_HOST_MAX...`
  - `authority_seen_before` (function, line 338) `static int authority_seen_before(const hls_playlist *pl, size_t i, const char *a, size_t alen)`
  - `hls_mirror_url` (function, line 348) `size_t hls_mirror_url(const hls_playlist *pl, const char *seg_abs, size_t k,
                    ...`
  - `name` (function, line 51) `* attr is the attribute name (e.g. "BANDWIDTH=");`
  - `_GNU_SOURCE` (macro, line 21) `#define _GNU_SOURCE`
  - `_POSIX_C_SOURCE` (macro, line 22) `#define _POSIX_C_SOURCE`
  - `HLS_TAG_MAX` (macro, line 32) `#define HLS_TAG_MAX`
  - `HLS_TS_PACKET` (macro, line 277) `#define HLS_TS_PACKET`
  - `HLS_TS_PROBE` (macro, line 278) `#define HLS_TS_PROBE`
  - `HLS_HOST_MAX` (macro, line 305) `#define HLS_HOST_MAX`
- Depends on: `include/hls.h`, `include/request_policy.h`

## src/host_conf.c
- Doc: read_conf: } char shipped[HCF_PATH_MAX]; if (hcf_shipped_dir(exe, shipped, sizeof shipped) == 0)...
- Layer: utility
- Language: c
- Symbols:
  - `add_dir` (function, line 15) `static void add_dir(hcf_dirs *out, const char *path)`
  - `hcf_shipped_dir` (function, line 25) `int hcf_shipped_dir(const char *exe, char *out, size_t cap)`
  - `hcf_search_dirs` (function, line 41) `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out)`
  - `hcf_search_dirs_from_env` (function, line 54) `void hcf_search_dirs_from_env(hcf_dirs *out)`
  - `read_conf` (function, line 63) `static char *read_conf(const char *dir, const char *name)`
  - `load_into` (function, line 84) `static void load_into(hb_set *s, const char *dir, const char *name, hb_list list)`
  - `hcf_load_filter` (function, line 91) `hb_set *hcf_load_filter(const hcf_dirs *dirs)`
  - `hcf_load_allowlist` (function, line 102) `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname)`
  - `_DEFAULT_SOURCE` (macro, line 1) `#define _DEFAULT_SOURCE`
  - `HCF_USER_SUBDIR` (macro, line 9) `#define HCF_USER_SUBDIR`
  - `HCF_BIN_DIR` (macro, line 10) `#define HCF_BIN_DIR`
  - `HCF_DATA_SUBDIR` (macro, line 11) `#define HCF_DATA_SUBDIR`
  - `HCF_REPO_SUBDIR` (macro, line 12) `#define HCF_REPO_SUBDIR`
  - `HCF_SELF_EXE` (macro, line 13) `#define HCF_SELF_EXE`
- Depends on: `include/host_conf.h`

## src/hostblock.c
- Doc: table_probe: Finds the slot for key (length klen) in t, which must have a free slot.
- Layer: utility
- Language: c
- Symbols:
  - `hb_table` (struct, line 24)
  - `hb_set` (struct, line 30)
  - `table_probe` (function, line 39) `static size_t table_probe(const hb_table *t, const char *key, size_t klen)`
  - `table_grow` (function, line 50) `static int table_grow(hb_table *t, size_t newcap)`
  - `table_insert` (function, line 72) `static int table_insert(hb_table *t, const char *key, size_t klen)`
  - `table_contains` (function, line 93) `static int table_contains(const hb_table *t, const char *key)`
  - `listed` (function, line 100) `static int listed(const hb_set *s, hb_list list, const char *key)`
  - `table_free` (function, line 104) `static void table_free(hb_table *t)`
  - `lower` (function, line 113) `static char lower(char c)`
  - `is_ip_token` (function, line 119) `static int is_ip_token(const char *s, size_t n)`
  - `is_domain_char` (function, line 128) `static int is_domain_char(char c)`
  - `hb_new` (function, line 150) `hb_set *hb_new(void)`
  - `hb_free` (function, line 155) `void hb_free(hb_set *s)`
  - `hb_load` (function, line 164) `hb_status hb_load(hb_set *s, const char *text, hb_list list)`
  - `hb_check` (function, line 203) `hb_decision hb_check(const hb_set *s, const char *host)`
  - `hb_check_subresource` (function, line 228) `hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)`
  - `hb_is_allowlisted` (function, line 233) `int hb_is_allowlisted(const hb_set *s, const char *host)`
  - `hb_each` (function, line 253) `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx)`
  - `hb_lists` (function, line 261) `int hb_lists(const hb_set *s, hb_list list, const char *host)`
  - `count_one` (function, line 268) `static int count_one(void *ctx, const char *domain)`
  - `hb_count` (function, line 274) `size_t hb_count(const hb_set *s, hb_list list)`
  - `HB_MAX_HOST` (macro, line 19) `#define HB_MAX_HOST`
  - `HB_INIT_CAP` (macro, line 20) `#define HB_INIT_CAP`
- Depends on: `include/hostblock.h`, `include/util.h`

## src/hostedit.c
- Doc: valid_host: #include "hostedit.h" #include <string.h> static char he_lower(char c) { return (c...
- Layer: utility
- Language: c
- Symbols:
  - `suggest_ctx` (struct, line 191)
  - `he_lower` (function, line 12) `static char he_lower(char c)`
  - `is_label_char` (function, line 16) `static int is_label_char(char c)`
  - `valid_host` (function, line 22) `static int valid_host(const char *host, size_t n)`
  - `he_make_line` (function, line 41) `he_status he_make_line(const char *host, char *out, size_t cap)`
  - `is_ip_token` (function, line 67) `static int is_ip_token(const char *ts, const char *te)`
  - `he_scan` (function, line 80) `static int he_scan(const char *text, int (*fn)(const char *, size_t, void *), void *ctx)`
  - `has_host_cb` (function, line 106) `static int has_host_cb(const char *ts, size_t tl, void *ctx)`
  - `he_text_has_host` (function, line 110) `int he_text_has_host(const char *text, const char *host)`
  - `emit` (function, line 116) `static int emit(char *out, size_t cap, size_t *n, const char *s, size_t l)`
  - `is_blank` (function, line 124) `static int is_blank(char c)`
  - `he_rewrite` (function, line 126) `he_status he_rewrite(const char *text, const char *host, he_edit op, char *out, size_t cap)`
  - `contains_ci` (function, line 170) `static int contains_ci(const char *hs, size_t hl, const char *needle)`
  - `starts_with_ci` (function, line 183) `static int starts_with_ci(const char *hs, size_t hl, const char *pfx)`
  - `suggest_cb` (function, line 199) `static int suggest_cb(const char *ts, size_t tl, void *vctx)`
  - `he_suggest` (function, line 219) `int he_suggest(const char *text, const char *query,
               char results[][HE_MAX_HOST + 1...`
  - `he_cdn_kind` (function, line 228) `he_cdn_kind_t he_cdn_kind(const char *url)`
- Depends on: `include/hostedit.h`

## src/html_parse.c
- Doc: node_next: }; /* --- helpers --- static char *dup_bytes(const lxb_char_t *src, size_t len) { if...
- Layer: utility
- Language: c
- Symbols:
  - `hp_document` (struct, line 21)
  - `dup_bytes` (function, line 27) `static char *dup_bytes(const lxb_char_t *src, size_t len)`
  - `node_next` (function, line 37) `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)`
  - `attr_is_event_handler` (function, line 47) `static int attr_is_event_handler(const lxb_dom_attr_t *attr)`
  - `node_is_script` (function, line 54) `static int node_is_script(const lxb_dom_node_t *node)`
  - `strip_scripts` (function, line 60) `static void strip_scripts(lxb_html_document_t *document)`
  - `type_is` (function, line 100) `static int type_is(const lxb_char_t *t, size_t len, const char *word)`
  - `type_is_module` (function, line 117) `static int type_is_module(const lxb_char_t *t, size_t len)`
  - `type_is_javascript` (function, line 124) `static int type_is_javascript(const lxb_char_t *t, size_t len)`
  - `script_classify` (function, line 139) `static int script_classify(const lxb_dom_node_t *n,
                           const lxb_char_t *...`
  - `hp_extract_script_list` (function, line 180) `hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)`
  - `hp_free_scripts` (function, line 259) `void hp_free_scripts(hp_script *scripts, size_t count)`
  - `attr_has_token_ci` (function, line 272) `static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle)`
  - `link_is_stylesheet` (function, line 293) `static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,
     ...`
  - `hp_extract_stylesheets` (function, line 312) `hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)`
  - `hp_free_stylesheets` (function, line 341) `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)`
  - `strip_event_handlers` (function, line 347) `static void strip_event_handlers(lxb_html_document_t *document)`
  - `hp_config_default` (function, line 370) `hp_config hp_config_default(void)`
  - `hp_validate_input` (function, line 379) `hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)`
  - `hp_parse` (function, line 389) `hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)`
  - `hp_element_count` (function, line 425) `size_t hp_element_count(const hp_document *doc)`
  - `hp_script_count` (function, line 435) `size_t hp_script_count(const hp_document *doc)`
  - `hp_event_handler_count` (function, line 445) `size_t hp_event_handler_count(const hp_document *doc)`
  - `hp_extract_text` (function, line 461) `char *hp_extract_text(const hp_document *doc, size_t *out_len)`
  - `hp_get_title` (function, line 480) `char *hp_get_title(const hp_document *doc, size_t *out_len)`
  - `hp_free` (function, line 495) `void hp_free(char *buf)`
  - `hp_document_free` (function, line 499) `void hp_document_free(hp_document *doc)`
  - `hp_document_root` (function, line 505) `const void *hp_document_root(const hp_document *doc)`
  - `hp_line_of` (function, line 510) `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from)`
  - `lxb_dom_element_has_attribute` (function, line 251) `&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);`
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
- Depends on: `include/dom.h`, `include/html_parse.h`, `include/util.h`

## src/http_cache.c
- Doc: days_from_civil: #define HC_MAGIC      "FHC1\n" #define HC_NAME_HEX   64u #define HC_EVICT_EVERY...
- Layer: presentation
- Language: c
- Symbols:
  - `hc_store` (struct, line 146)
  - `ent` (struct, line 397)
  - `days_in_month` (function, line 39) `static int days_in_month(int y, int m)`
  - `days_from_civil` (function, line 46) `static long days_from_civil(int y, int m, int d)`
  - `hc_parse_http_date` (function, line 55) `time_t hc_parse_http_date(const char *s)`
  - `cc_find` (function, line 74) `static int cc_find(const char *cc, const char *name, const char **val)`
  - `cc_max_age` (function, line 92) `static int cc_max_age(const char *cc, long *out)`
  - `hc_storable` (function, line 107) `int hc_storable(long http_code, const hc_meta *m, size_t body_len)`
  - `hc_lifetime` (function, line 115) `long hc_lifetime(const hc_meta *m)`
  - `hc_classify` (function, line 136) `hc_class hc_classify(const hc_meta *m, time_t now)`
  - `hex_of` (function, line 155) `static void hex_of(const uint8_t *b, size_t n, char *out)`
  - `entry_path` (function, line 162) `static int entry_path(const hc_store *s, char kind, const char *partition, const char *url,
     ...`
  - `remove_entries` (function, line 180) `static void remove_entries(const char *dir)`
  - `write_atomic` (function, line 192) `static int write_atomic(const char *path, const uint8_t *data, size_t len)`
  - `read_file` (function, line 208) `static uint8_t *read_file(const char *path, size_t max, size_t *len)`
  - `hc_open` (function, line 230) `hc_status hc_open(hc_store **out, const char *dir, const uint8_t wrap[LS_KEY_LEN])`
  - `hc_close` (function, line 279) `void hc_close(hc_store *s)`
  - `hc_body_free` (function, line 287) `void hc_body_free(uint8_t *body, size_t len)`
  - `has_nl` (function, line 293) `static int has_nl(const char *s)`
  - `meta_ok` (function, line 295) `static int meta_ok(const hc_meta *m)`
  - `store_entry` (function, line 302) `static hc_status store_entry(hc_store *s, const char *path, const hc_meta *m,
                   ...`
  - `load_entry` (function, line 327) `static hc_status load_entry(hc_store *s, const char *path, hc_meta *m, uint8_t **body,
          ...`
  - `get_locked` (function, line 385) `static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta,
 ...`
  - `evict` (function, line 396) `static void evict(hc_store *s)`
  - `put_locked` (function, line 434) `static hc_status put_locked(hc_store *s, const char *partition, const char *url, const hc_meta *m...`
  - `redirect_put_locked` (function, line 446) `static hc_status redirect_put_locked(hc_store *s, const char *from, const char *to, time_t now)`
  - `redirect_get_locked` (function, line 459) `static hc_status redirect_get_locked(hc_store *s, const char *from, time_t now, char *out, size_t...`
  - `hc_clear` (function, line 473) `void hc_clear(hc_store *s)`
  - `hc_get` (function, line 480) `hc_status hc_get(hc_store *s, const char *partition, const char *url, hc_meta *meta,
            ...`
  - `hc_put` (function, line 489) `hc_status hc_put(hc_store *s, const char *partition, const char *url, const hc_meta *meta,
      ...`
  - `hc_redirect_put` (function, line 498) `hc_status hc_redirect_put(hc_store *s, const char *from, const char *to, time_t now)`
  - `hc_redirect_get` (function, line 506) `hc_status hc_redirect_get(hc_store *s, const char *from, time_t now, char *out, size_t cap)`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
  - `HC_KEY_FILE` (macro, line 31) `#define HC_KEY_FILE`
  - `HC_MAGIC` (macro, line 32) `#define HC_MAGIC`
  - `HC_NAME_HEX` (macro, line 33) `#define HC_NAME_HEX`
  - `HC_EVICT_EVERY` (macro, line 34) `#define HC_EVICT_EVERY`
  - `HC_MAX_AGE_CAP` (macro, line 35) `#define HC_MAX_AGE_CAP`
- Depends on: `include/disk_store.h`, `include/http_cache.h`, `include/pq_seal.h`

## src/identity.c
- Doc: tag_valid: size_t n = strlen(ua); if (n >= IDN_UA_MAX) return -1; int printable = 0; for (size_t...
- Layer: utility
- Language: c
- Symbols:
  - `is_alpha` (function, line 20) `static int is_alpha(char c)`
  - `is_alnum` (function, line 21) `static int is_alnum(char c)`
  - `idn_defaults` (function, line 23) `void idn_defaults(idn_config *c)`
  - `idn_is_default` (function, line 29) `int idn_is_default(const idn_config *c)`
  - `idn_set_user_agent` (function, line 35) `int idn_set_user_agent(idn_config *c, const char *ua)`
  - `tag_valid` (function, line 51) `static int tag_valid(const char *s, size_t n)`
  - `idn_set_languages` (function, line 64) `int idn_set_languages(idn_config *c, const char *list)`
  - `idn_set_geo` (function, line 92) `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m)`
  - `idn_clear_geo` (function, line 104) `void idn_clear_geo(idn_config *c)`
  - `idn_user_agent` (function, line 110) `const char *idn_user_agent(const idn_config *c)`
  - `idn_accept_language` (function, line 114) `size_t idn_accept_language(const idn_config *c, char *out, size_t cap)`
  - `idn_primary_language` (function, line 144) `size_t idn_primary_language(const idn_config *c, char *out, size_t cap)`
  - `hexval` (function, line 158) `static int hexval(int ch)`
  - `pct_decode` (function, line 167) `static long pct_decode(const char *s, size_t n, char *out, size_t cap, int plus)`
  - `append` (function, line 187) `static int append(char *buf, size_t *n, size_t cap, const char *fmt, ...)`
  - `append_pct` (function, line 198) `static int append_pct(char *buf, size_t *n, size_t cap, const char *s)`
  - `idn_serialize` (function, line 207) `size_t idn_serialize(const idn_config *c, char *out, size_t cap)`
  - `parse_geo` (function, line 228) `static int parse_geo(const char *s, double *lat, double *lon, double *acc)`
  - `idn_parse` (function, line 241) `void idn_parse(idn_config *c, const char *text)`
  - `parse_number` (function, line 275) `static int parse_number(const char *s, double *out)`
  - `idn_apply_query` (function, line 282) `unsigned idn_apply_query(idn_config *c, const char *query)`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
  - `IDN_QUERY_FIELD_MAX` (macro, line 18) `#define IDN_QUERY_FIELD_MAX`
- Depends on: `include/anti_fp.h`, `include/identity.h`

## src/image_decode.c
- Doc: jpeg_err_ctx: libjpeg error manager that longjmps instead of calling exit(), so a hostile JPEG *...
- Layer: utility
- Language: c
- Symbols:
  - `jpeg_err_ctx` (struct, line 154)
  - `gif_reader` (struct, line 256)
  - `gif_bits` (struct, line 291)
  - `read_be32` (function, line 52) `static uint32_t read_be32(const uint8_t *p)`
  - `img_png_dimensions` (function, line 57) `img_status img_png_dimensions(const uint8_t *bytes, size_t len,
                              uin...`
  - `img_dimensions_ok` (function, line 68) `int img_dimensions_ok(uint32_t w, uint32_t h)`
  - `img_fit` (function, line 76) `void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h,
             double *out_w, do...`
  - `premultiply` (function, line 90) `static void premultiply(uint8_t *data, size_t pixels)`
  - `img_decode_png` (function, line 102) `img_status img_decode_png(const uint8_t *bytes, size_t len, img_pixels *out)`
  - `jpeg_error_longjmp` (function, line 159) `static void jpeg_error_longjmp(j_common_ptr cinfo)`
  - `jpeg_silence` (function, line 165) `static void jpeg_silence(j_common_ptr cinfo)`
  - `img_decode_jpeg` (function, line 167) `img_status img_decode_jpeg(const uint8_t *bytes, size_t len, img_pixels *out)`
  - `gr_u8` (function, line 261) `static int gr_u8(gif_reader *r, uint8_t *out)`
  - `gr_u16le` (function, line 267) `static int gr_u16le(gif_reader *r, uint16_t *out)`
  - `gr_skip` (function, line 274) `static int gr_skip(gif_reader *r, size_t n)`
  - `gr_skip_subblocks` (function, line 281) `static int gr_skip_subblocks(gif_reader *r)`
  - `gb_next_code` (function, line 299) `static int gb_next_code(gif_bits *b, unsigned width, unsigned *out)`
  - `gif_deinterlace_row` (function, line 320) `static uint32_t gif_deinterlace_row(uint32_t r, uint32_t fh)`
  - `gif_put_pixel` (function, line 335) `static void gif_put_pixel(uint32_t *canvas, uint32_t cw, uint32_t ch,
                          u...`
  - `img_decode_gif` (function, line 355) `img_status img_decode_gif(const uint8_t *bytes, size_t len, img_pixels *out)`
  - `img_decode_webp` (function, line 521) `img_status img_decode_webp(const uint8_t *bytes, size_t len, img_pixels *out)`
  - `img_decode` (function, line 554) `img_status img_decode(const uint8_t *bytes, size_t len, img_pixels *out)`
  - `img_pixels_free` (function, line 567) `void img_pixels_free(img_pixels *p)`
  - `img_format_name` (function, line 576) `const char *img_format_name(img_format f)`
  - `exit` (function, line 6) `* malformed stream fails closed instead of calling exit(). GIF uses an own pure-C * bounded LZW decoder (no giflib)....`
  - `PNG_IHDR_MIN` (macro, line 34) `#define PNG_IHDR_MIN`
  - `GIF_LZW_MAX_CODES` (macro, line 254) `#define GIF_LZW_MAX_CODES`
- Depends on: `include/image_decode.h`

## src/image_loader.c
- Doc: destroy: if (free_ctx != NULL) free_ctx(fetch_ctx); return NULL; }...
- Layer: utility
- Language: c
- Symbols:
  - `il_req` (struct, line 17)
  - `il_loader` (struct, line 23)
  - `il_result_free` (function, line 39) `void il_result_free(il_result *r)`
  - `il_uid` (function, line 46) `uint64_t il_uid(const il_loader *l)`
  - `il_new` (function, line 48) `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd)`
  - `destroy` (function, line 65) `static void destroy(il_loader *l)`
  - `decode` (function, line 73) `static void decode(il_loader *l, const char *href, const char *body, size_t len, tab_image *out)`
  - `serve` (function, line 88) `static void serve(il_loader *l, char *href, char *data)`
  - `thread_main` (function, line 108) `static void *thread_main(void *arg)`
  - `il_request` (function, line 128) `int il_request(il_loader *l, const char *href, const char *data)`
  - `il_close` (function, line 157) `void il_close(il_loader *l)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
- Depends on: `include/data_url.h`, `include/freedom_config.h`, `include/image_loader.h`

## src/img_memo.c
- Layer: utility
- Language: c
- Symbols:
  - `imc_entry` (struct, line 11)
  - `imc_cache` (struct, line 19)
  - `imc_new` (function, line 26) `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn)`
  - `drop` (function, line 38) `static void drop(imc_cache *c, size_t i)`
  - `imc_clear` (function, line 46) `void imc_clear(imc_cache *c)`
  - `imc_free` (function, line 51) `void imc_free(imc_cache *c)`
  - `find` (function, line 58) `static long find(const imc_cache *c, const char *key)`
  - `imc_get` (function, line 64) `void *imc_get(imc_cache *c, const char *key, int *w, int *h)`
  - `evict_lru` (function, line 74) `static void evict_lru(imc_cache *c)`
  - `imc_put` (function, line 81) `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes)`
  - `imc_count` (function, line 102) `size_t imc_count(const imc_cache *c)`
  - `imc_bytes` (function, line 103) `size_t imc_bytes(const imc_cache *c)`
  - `_POSIX_C_SOURCE` (macro, line 4) `#define _POSIX_C_SOURCE`
- Depends on: `include/img_memo.h`

## src/import_map.c
- Doc: str: A JSON string into an owned UTF-8 buffer (escapes decoded; a lone surrogate or a * raw...
- Layer: utility
- Language: c
- Symbols:
  - `im_entry` (struct, line 19)
  - `im_map` (struct, line 25)
  - `jr` (struct, line 34)
  - `scope` (type_alias, line 18) `typedef struct im_entry { int scope;`
  - `ws` (function, line 39) `static void ws(jr *r)`
  - `eat` (function, line 44) `static int eat(jr *r, char c)`
  - `hex4` (function, line 50) `static int hex4(const char *s, uint32_t *out)`
  - `put_utf8` (function, line 64) `static size_t put_utf8(char *o, uint32_t cp)`
  - `str` (function, line 78) `static char *str(jr *r)`
  - `skip` (function, line 128) `static void skip(jr *r, int depth)`
  - `url_like` (function, line 156) `static int url_like(const char *s)`
  - `dup_s` (function, line 168) `static char *dup_s(const char *s)`
  - `clear` (function, line 175) `static void clear(im_map *m)`
  - `add` (function, line 185) `static int add(im_map *m, int scope, const char *key, const char *addr, const char *doc_url,
    ...`
  - `specifier_map` (function, line 209) `static void specifier_map(jr *r, im_map *m, int scope, const char *doc_url,
                     ...`
  - `im_parse` (function, line 225) `im_map *im_parse(const char *json, size_t len, const char *doc_url, im_url_fn resolve, void *ctx)`
  - `match` (function, line 272) `static int match(const im_map *m, int scope, const char *key, char *out, size_t outsz)`
  - `im_resolve` (function, line 301) `int im_resolve(const im_map *m, const char *base, const char *specifier,
               im_url_fn...`
  - `im_count` (function, line 339) `size_t im_count(const im_map *m)`
  - `im_free` (function, line 343) `void im_free(im_map *m)`
  - `IM_MAX_DEPTH` (macro, line 16) `#define IM_MAX_DEPTH`
  - `IM_URL_MAX` (macro, line 17) `#define IM_URL_MAX`
- Depends on: `include/import_map.h`

## src/inner_scroll.c
- Doc: inner_scroll — offsets of the scroll containers inside a page (spec/inner_scroll.md).
- Layer: utility
- Language: c
- Symbols:
  - `finite_or_zero` (function, line 7) `static double finite_or_zero(double v)`
  - `isc_clear` (function, line 9) `void isc_clear(isc_table *t)`
  - `isc_get` (function, line 13) `double isc_get(const isc_table *t, uint32_t node)`
  - `isc_set` (function, line 20) `void isc_set(isc_table *t, uint32_t node, double top)`
  - `isc_clamp` (function, line 34) `double isc_clamp(double top, double max)`
  - `isc_can_move` (function, line 39) `int isc_can_move(double top, double max, double delta)`
  - `isc_thumb` (function, line 44) `int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h)`
  - `isc_from_thumb` (function, line 55) `double isc_from_thumb(double track_h, double thumb_h, double max, double y)`
  - `isc_stick` (function, line 61) `double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top,
   ...`
- Depends on: `include/inner_scroll.h`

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


Next: [KB_src_p9.md](KB_src_p9.md)
