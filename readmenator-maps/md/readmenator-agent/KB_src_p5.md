# Subsystem: src (page 5 of 11)
Previous: [KB_src_p4.md](KB_src_p4.md)

## src/freedom.c
- Doc: hl_frames: Frames of a trusted page, headless: the same frame_host the window drives, so the...
- Layer: utility
- Language: c
- Symbols:
  - `hl_frames` (struct, line 210)
  - `hl_font_stash` (struct, line 636)
  - `print_usage` (function, line 55) `static void print_usage(FILE *fp, const char *prog)`
  - `is_https_url` (function, line 84) `static int is_https_url(const char *s)`
  - `is_http_url` (function, line 88) `static int is_http_url(const char *s)`
  - `is_overlay_http` (function, line 93) `static int is_overlay_http(const char *s)`
  - `now_us` (function, line 149) `static uint64_t now_us(void)`
  - `timings_ensure_init` (function, line 155) `static void timings_ensure_init(void)`
  - `timings_enabled` (function, line 159) `static int timings_enabled(void)`
  - `timings_dump` (function, line 163) `static void timings_dump(void)`
  - `hl_frame_top_msg` (function, line 215) `static void hl_frame_top_msg(void *ctx, const char *data, size_t len)`
  - `user_impersonate_enabled` (function, line 236) `static int user_impersonate_enabled(void)`
  - `read_file` (function, line 243) `static char *read_file(const char *path, size_t *out_len)`
  - `headless_load_hosts` (function, line 261) `static void headless_load_hosts(void)`
  - `apply_identity` (function, line 281) `static void apply_identity(sf_config *cfg)`
  - `apply_as_gui` (function, line 286) `static void apply_as_gui(const char *top_url, int flag_js, int flag_css, int flag_images)`
  - `is_blank_text` (function, line 324) `static int is_blank_text(const char *s)`
  - `print_doc` (function, line 337) `static void print_doc(const rd_doc *doc)`
  - `print_console` (function, line 430) `static void print_console(const fb_buffer *log)`
  - `print_dom` (function, line 447) `static void print_dom(const rd_doc *doc)`
  - `print_dom_css` (function, line 462) `static void print_dom_css(const rd_doc *doc)`
  - `headless_fetch` (function, line 486) `static int headless_fetch(void *ctx, const char *method, const char *url,
                       ...`
  - `foldback_cookies` (function, line 575) `static void foldback_cookies(const char *url, const char *jar)`
  - `print_css_drops` (function, line 599) `static void print_css_drops(const char *html, size_t len)`
  - `hl_font_stash_free` (function, line 644) `static void hl_font_stash_free(hl_font_stash *s)`
  - `hl_css_sink` (function, line 657) `static void hl_css_sink(void *vctx, const char *url,
                        const char *body, si...`
  - `hl_font_fetch` (function, line 694) `static int hl_font_fetch(void *vctx, const char *url,
                         int *out_status, c...`
  - `render_page` (function, line 722) `static int render_page(const char *html, size_t len, const char *top_url,
                       ...`
  - `first` (function, line 803) `* always cleared first (fetch_and_render may paint several pages per
     * process). A NULL top_...`
  - `sf_reason` (function, line 1001) `static const char *sf_reason(sf_status ss)`
  - `fetch_and_render_one` (function, line 1023) `static int fetch_and_render_one(const char *url, char **out_nav)`
  - `elsewhere` (function, line 1086) `* page whose script immediately forwards elsewhere (e.g. a search engine's
 * JS-capability inter...`
  - `parent` (function, line 1112) `* gated by the parent (ln_resolve: a local target stays under the document's
 * directory, a remo...`
  - `run_headless` (function, line 1149) `static int run_headless(const char *target)`
  - `video_fetch_with_fallback` (function, line 1186) `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,
                     ...`
  - `run_dump_video` (function, line 1297) `static int run_dump_video(const char *url)`
  - `main` (function, line 1316) `int main(int argc, char **argv)`
  - `gets` (function, line 482) `* gate a click gets (https-only, no downgrade, no foreign scheme), so relative * subresources work. Realm-routed...`
  - `pool` (function, line 789) `* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void...`
  - `only` (function, line 875) `* styling for the local render only (no network). --images enables image loading * AND rendering, including remote...`
  - `BLOCKED` (function, line 1051) `* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);`
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
  - `_DEFAULT_SOURCE` (macro, line 10) `#define _DEFAULT_SOURCE`
  - `EXIT_OK` (macro, line 51) `#define EXIT_OK`
  - `EXIT_ERROR` (macro, line 52) `#define EXIT_ERROR`
  - `EXIT_USAGE` (macro, line 53) `#define EXIT_USAGE`
  - `CSS_DROPS_REPORT_MAX` (macro, line 174) `#define CSS_DROPS_REPORT_MAX`
  - `HL_FONT_MAX_SHEETS` (macro, line 633) `#define HL_FONT_MAX_SHEETS`
  - `HL_FONT_MAX_BYTES` (macro, line 634) `#define HL_FONT_MAX_BYTES`
  - `HL_JS_NAV_MAX` (macro, line 1019) `#define HL_JS_NAV_MAX`
- Depends on: `include/dom_debug.h`, `include/fb_panes.h`, `include/frame_host.h`, `include/freebug.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/html_parse.h`, `include/identity.h`, `include/js_policy.h`, `include/link_nav.h`, `include/media_decoder.h`, `include/net_realm.h`, `include/page_view.h`, `include/perf_trace.h`, `include/prefetch.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/tab.h`, `include/text_shape.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/webcaps.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_display.h`

## src/group_index.c
- Doc: group_index (gi_) -- spec/group_index.md.
- Layer: utility
- Language: c
- Symbols:
  - `key_ok` (function, line 6) `static int key_ok(int k, size_t nkeys)`
  - `gi_build` (function, line 10) `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items)`
- Depends on: `include/group_index.h`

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
- Doc: read_conf: add_dir(out, env); if (home != NULL && home[0] != '\0') { char user[HCF_PATH_MAX]...
- Layer: utility
- Language: c
- Symbols:
  - `add_dir` (function, line 10) `static void add_dir(hcf_dirs *out, const char *path)`
  - `hcf_search_dirs` (function, line 20) `void hcf_search_dirs(const char *env, const char *home, hcf_dirs *out)`
  - `hcf_search_dirs_from_env` (function, line 32) `void hcf_search_dirs_from_env(hcf_dirs *out)`
  - `read_conf` (function, line 37) `static char *read_conf(const char *dir, const char *name)`
  - `load_into` (function, line 58) `static void load_into(hb_set *s, const char *dir, const char *name, hb_list list)`
  - `hcf_load_filter` (function, line 65) `hb_set *hcf_load_filter(const hcf_dirs *dirs)`
  - `hcf_load_allowlist` (function, line 76) `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname)`
  - `HCF_USER_SUBDIR` (macro, line 7) `#define HCF_USER_SUBDIR`
  - `HCF_REPO_DIR` (macro, line 8) `#define HCF_REPO_DIR`
- Depends on: `include/host_conf.h`

## src/hostblock.c
- Doc: table_probe: Finds the slot for key (length klen) in t, which must have a free slot.
- Layer: utility
- Language: c
- Symbols:
  - `hb_table` (struct, line 24)
  - `hb_set` (struct, line 30)
  - `table_probe` (function, line 38) `static size_t table_probe(const hb_table *t, const char *key, size_t klen)`
  - `table_grow` (function, line 49) `static int table_grow(hb_table *t, size_t newcap)`
  - `table_insert` (function, line 71) `static int table_insert(hb_table *t, const char *key, size_t klen)`
  - `table_contains` (function, line 92) `static int table_contains(const hb_table *t, const char *key)`
  - `table_free` (function, line 98) `static void table_free(hb_table *t)`
  - `lower` (function, line 107) `static char lower(char c)`
  - `is_ip_token` (function, line 113) `static int is_ip_token(const char *s, size_t n)`
  - `is_domain_char` (function, line 122) `static int is_domain_char(char c)`
  - `hb_new` (function, line 144) `hb_set *hb_new(void)`
  - `hb_free` (function, line 149) `void hb_free(hb_set *s)`
  - `hb_load` (function, line 156) `hb_status hb_load(hb_set *s, const char *text, hb_list list)`
  - `hb_check` (function, line 193) `hb_decision hb_check(const hb_set *s, const char *host)`
  - `hb_check_subresource` (function, line 218) `hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)`
  - `hb_is_allowlisted` (function, line 223) `int hb_is_allowlisted(const hb_set *s, const char *host)`
  - `hb_count` (function, line 243) `size_t hb_count(const hb_set *s, hb_list list)`
  - `HB_MAX_HOST` (macro, line 19) `#define HB_MAX_HOST`
  - `HB_INIT_CAP` (macro, line 20) `#define HB_INIT_CAP`
- Depends on: `include/hostblock.h`, `include/util.h`

## src/hostedit.c
- Doc: valid_host: #include "hostedit.h" #include <string.h> static char he_lower(char c) { return (c...
- Layer: utility
- Language: c
- Symbols:
  - `suggest_ctx` (struct, line 136)
  - `he_lower` (function, line 12) `static char he_lower(char c)`
  - `is_label_char` (function, line 16) `static int is_label_char(char c)`
  - `valid_host` (function, line 22) `static int valid_host(const char *host, size_t n)`
  - `he_make_line` (function, line 41) `he_status he_make_line(const char *host, char *out, size_t cap)`
  - `is_ip_token` (function, line 67) `static int is_ip_token(const char *ts, const char *te)`
  - `he_scan` (function, line 80) `static int he_scan(const char *text, int (*fn)(const char *, size_t, void *), void *ctx)`
  - `has_host_cb` (function, line 105) `static int has_host_cb(const char *ts, size_t tl, void *ctx)`
  - `he_text_has_host` (function, line 109) `int he_text_has_host(const char *text, const char *host)`
  - `contains_ci` (function, line 115) `static int contains_ci(const char *hs, size_t hl, const char *needle)`
  - `starts_with_ci` (function, line 128) `static int starts_with_ci(const char *hs, size_t hl, const char *pfx)`
  - `suggest_cb` (function, line 144) `static int suggest_cb(const char *ts, size_t tl, void *vctx)`
  - `he_suggest` (function, line 164) `int he_suggest(const char *text, const char *query,
               char results[][HE_MAX_HOST + 1...`
  - `he_cdn_kind` (function, line 173) `he_cdn_kind_t he_cdn_kind(const char *url)`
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
  - `script_classify` (function, line 121) `static int script_classify(const lxb_dom_node_t *n,
                           const lxb_char_t *...`
  - `hp_extract_script_list` (function, line 164) `hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)`
  - `hp_free_scripts` (function, line 238) `void hp_free_scripts(hp_script *scripts, size_t count)`
  - `attr_has_token_ci` (function, line 251) `static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle)`
  - `link_is_stylesheet` (function, line 272) `static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,
     ...`
  - `hp_extract_stylesheets` (function, line 291) `hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)`
  - `hp_free_stylesheets` (function, line 320) `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)`
  - `strip_event_handlers` (function, line 326) `static void strip_event_handlers(lxb_html_document_t *document)`
  - `hp_config_default` (function, line 349) `hp_config hp_config_default(void)`
  - `hp_validate_input` (function, line 358) `hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)`
  - `hp_parse` (function, line 368) `hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)`
  - `hp_element_count` (function, line 404) `size_t hp_element_count(const hp_document *doc)`
  - `hp_script_count` (function, line 414) `size_t hp_script_count(const hp_document *doc)`
  - `hp_event_handler_count` (function, line 424) `size_t hp_event_handler_count(const hp_document *doc)`
  - `hp_extract_text` (function, line 440) `char *hp_extract_text(const hp_document *doc, size_t *out_len)`
  - `hp_get_title` (function, line 459) `char *hp_get_title(const hp_document *doc, size_t *out_len)`
  - `hp_free` (function, line 474) `void hp_free(char *buf)`
  - `hp_document_free` (function, line 478) `void hp_document_free(hp_document *doc)`
  - `hp_document_root` (function, line 484) `const void *hp_document_root(const hp_document *doc)`
  - `lxb_dom_element_has_attribute` (function, line 230) `&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);`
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
  - `jpeg_err_ctx` (struct, line 153)
  - `gif_reader` (struct, line 255)
  - `gif_bits` (struct, line 290)
  - `read_be32` (function, line 52) `static uint32_t read_be32(const uint8_t *p)`
  - `img_png_dimensions` (function, line 57) `img_status img_png_dimensions(const uint8_t *bytes, size_t len,
                              uin...`
  - `img_dimensions_ok` (function, line 68) `int img_dimensions_ok(uint32_t w, uint32_t h)`
  - `img_fit` (function, line 76) `void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h,
             double *out_w, do...`
  - `premultiply` (function, line 90) `static void premultiply(uint8_t *data, size_t pixels)`
  - `img_decode_png` (function, line 102) `img_status img_decode_png(const uint8_t *bytes, size_t len, img_pixels *out)`
  - `jpeg_error_longjmp` (function, line 158) `static void jpeg_error_longjmp(j_common_ptr cinfo)`
  - `jpeg_silence` (function, line 164) `static void jpeg_silence(j_common_ptr cinfo)`
  - `img_decode_jpeg` (function, line 166) `img_status img_decode_jpeg(const uint8_t *bytes, size_t len, img_pixels *out)`
  - `gr_u8` (function, line 260) `static int gr_u8(gif_reader *r, uint8_t *out)`
  - `gr_u16le` (function, line 266) `static int gr_u16le(gif_reader *r, uint16_t *out)`
  - `gr_skip` (function, line 273) `static int gr_skip(gif_reader *r, size_t n)`
  - `gr_skip_subblocks` (function, line 280) `static int gr_skip_subblocks(gif_reader *r)`
  - `gb_next_code` (function, line 298) `static int gb_next_code(gif_bits *b, unsigned width, unsigned *out)`
  - `gif_deinterlace_row` (function, line 319) `static uint32_t gif_deinterlace_row(uint32_t r, uint32_t fh)`
  - `gif_put_pixel` (function, line 334) `static void gif_put_pixel(uint32_t *canvas, uint32_t cw, uint32_t ch,
                          u...`
  - `img_decode_gif` (function, line 354) `img_status img_decode_gif(const uint8_t *bytes, size_t len, img_pixels *out)`
  - `img_decode_webp` (function, line 520) `img_status img_decode_webp(const uint8_t *bytes, size_t len, img_pixels *out)`
  - `img_decode` (function, line 553) `img_status img_decode(const uint8_t *bytes, size_t len, img_pixels *out)`
  - `img_pixels_free` (function, line 566) `void img_pixels_free(img_pixels *p)`
  - `img_format_name` (function, line 575) `const char *img_format_name(img_format f)`
  - `exit` (function, line 6) `* malformed stream fails closed instead of calling exit(). GIF uses an own pure-C * bounded LZW decoder (no giflib)....`
  - `PNG_IHDR_MIN` (macro, line 34) `#define PNG_IHDR_MIN`
  - `GIF_LZW_MAX_CODES` (macro, line 253) `#define GIF_LZW_MAX_CODES`
- Depends on: `include/image_decode.h`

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
  - `jc_install` (function, line 823) `jd_status jc_install(js_context *ctx, int load_images)`
  - `state_from` (function, line 863) `static jc_state *state_from(js_context *ctx)`
  - `jc_take_dirty` (function, line 874) `int jc_take_dirty(js_context *ctx)`
  - `jc_canvas_pixels` (function, line 882) `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
- Depends on: `include/canvas2d.h`, `include/data_url.h`, `include/freedom_config.h`, `include/image_decode.h`, `include/js_canvas.h`, `include/js_sandbox.h`, `include/svg_raster.h`, `src/js_native_internal.h`

## src/js_custom_elements.c
- Layer: utility
- Language: c
- Symbols:
  - `jdce_install` (function, line 200) `int jdce_install(JSContext *ctx)`
- Depends on: `src/js_custom_elements.h`, `src/js_native_internal.h`

## src/js_custom_elements.h
- Doc: Private to js_dom.c: installs Custom Elements v1 (spec/js_custom_elements.md) on top of the...
- Layer: utility
- Language: h
- Symbols:
  - `jdce_install` (function, line 9) `int jdce_install(JSContext *ctx);`
  - `FREEDOM_JS_CUSTOM_ELEMENTS_H` (macro, line 2) `#define FREEDOM_JS_CUSTOM_ELEMENTS_H`
- Imported by: `src/js_custom_elements.c`, `src/js_dom.c`


Next: [KB_src_p6.md](KB_src_p6.md)
