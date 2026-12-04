# Subsystem: src (page 9 of 11)
Previous: [KB_src_p8.md](KB_src_p8.md)

## src/prefetch.c
- Doc: ci_starts: static int is_ws(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' ||...
- Layer: utility
- Language: c
- Symbols:
  - `attr_span` (struct, line 65)
  - `is_ws` (function, line 26) `static int is_ws(char c)`
  - `is_name_char` (function, line 30) `static int is_name_char(char c)`
  - `lower` (function, line 35) `static int lower(int c)`
  - `ci_starts` (function, line 40) `static int ci_starts(const char *p, const char *end, const char *kw)`
  - `ci_find` (function, line 49) `static const char *ci_find(const char *p, const char *end, const char *kw)`
  - `ci_eq_span` (function, line 58) `static int ci_eq_span(const char *s, size_t n, const char *kw)`
  - `emit` (function, line 120) `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen)`
  - `pf_scan` (function, line 133) `int pf_scan(const char *html, size_t len, pf_list *out)`
  - `pf_list_free` (function, line 202) `void pf_list_free(pf_list *l)`
  - `js_ident_ch` (function, line 213) `static int js_ident_ch(char c)`
  - `js_skip_ws` (function, line 218) `static size_t js_skip_ws(const char *s, size_t i, size_t n)`
  - `js_skip_string` (function, line 225) `static size_t js_skip_string(const char *s, size_t i, size_t n)`
  - `js_take_spec` (function, line 232) `static void js_take_spec(const char *s, size_t i, size_t n,
                         char (*out)[...`
  - `pf_scan_imports` (function, line 247) `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)`
  - `pf_pool_add` (function, line 294) `int pf_pool_add(pf_pool *p, const char *url)`
  - `pf_is_js` (function, line 317) `static int pf_is_js(const char *url, const char *ctype)`
  - `pf_url_cb` (function, line 325) `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)`
  - `pf_url_shaped` (function, line 330) `static int pf_url_shaped(const char *sp)`
  - `pf_follow_imports` (function, line 339) `static void pf_follow_imports(pf_pool *p, const char *base, const char *body, size_t len)`
  - `pf_worker` (function, line 355) `static void *pf_worker(void *arg)`
  - `pf_pool_start` (function, line 393) `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,
                  pf_fetch_f...`
  - `pool_start` (function, line 400) `static int pool_start(pf_pool *p, const char *const *urls, size_t nurls,
                      pf...`
  - `pf_pool_take` (function, line 450) `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,
                 char **body,...`
  - `pf_find_importmap` (function, line 489) `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)`
  - `pf_pool_start_page` (function, line 510) `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,
          ...`
  - `pf_pool_finish` (function, line 546) `void pf_pool_finish(pf_pool *p)`
  - `pf_pooled_fetch` (function, line 567) `int pf_pooled_fetch(void *vctx, const char *method, const char *url,
                    const ch...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `PF_MAX_URL` (macro, line 24) `#define PF_MAX_URL`
- Depends on: `include/import_map.h`, `include/prefetch.h`, `include/url.h`

## src/prefs.c
- Doc: url_valid: A representable URL: 1..PREFS_MAX_URL-1 bytes, no control bytes, no DEL. * Space is...
- Layer: utility
- Language: c
- Symbols:
  - `sbuf` (struct, line 380)
  - `url_valid` (function, line 26) `static int url_valid(const char *url)`
  - `title_clean` (function, line 39) `static char *title_clean(const char *src)`
  - `prefs_init` (function, line 66) `void prefs_init(prefs_state *p)`
  - `prefs_free` (function, line 74) `void prefs_free(prefs_state *p)`
  - `bookmark_push` (function, line 91) `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)`
  - `history_push_back` (function, line 109) `static prefs_status history_push_back(prefs_state *p, const char *url)`
  - `prefs_bookmark_index` (function, line 125) `int prefs_bookmark_index(const prefs_state *p, const char *url)`
  - `prefs_bookmark_toggle` (function, line 132) `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,
                             ...`
  - `prefs_history_add` (function, line 152) `prefs_status prefs_history_add(prefs_state *p, const char *url)`
  - `prefs_format` (function, line 183) `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)`
  - `apply_kv` (function, line 231) `static void apply_kv(prefs_state *out, const char *key, long val)`
  - `prefs_parse` (function, line 247) `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)`
  - `ci_eq` (function, line 313) `static int ci_eq(char a, char b)`
  - `ci_starts` (function, line 319) `static int ci_starts(const char *s, const char *q)`
  - `ci_contains` (function, line 327) `static int ci_contains(const char *s, const char *q)`
  - `url_prefix_match` (function, line 336) `static int url_prefix_match(const char *url, const char *q)`
  - `sugg_push` (function, line 348) `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,
                      cons...`
  - `prefs_suggest` (function, line 357) `int prefs_suggest(const prefs_state *p, const char *query,
                  char *out, size_t ro...`
  - `sb_put` (function, line 382) `static void sb_put(sbuf *b, const char *s, size_t n)`
  - `sb_str` (function, line 397) `static void sb_str(sbuf *b, const char *s)`
  - `sb_esc` (function, line 400) `static void sb_esc(sbuf *b, const char *s)`
  - `sb_link_item` (function, line 413) `static void sb_link_item(sbuf *b, const char *url, const char *label)`
  - `prefs_bookmarks_page` (function, line 421) `prefs_status prefs_bookmarks_page(const prefs_state *p, char **out, size_t *out_len)`
  - `_POSIX_C_SOURCE` (macro, line 11) `#define _POSIX_C_SOURCE`
  - `PREFS_MAGIC` (macro, line 20) `#define PREFS_MAGIC`
- Depends on: `include/prefs.h`, `include/zoom.h`

## src/pres_hints.c
- Doc: pres_hints (ph_) -- see include/pres_hints.h and spec/pres_hints.md.
- Layer: utility
- Language: c
- Symbols:
  - `ph_is_space` (function, line 10) `static int ph_is_space(char c)`
  - `ph_parse_dimension` (function, line 14) `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)`
  - `ph_ci_eq` (function, line 42) `static int ph_ci_eq(const char *s, size_t len, const char *word)`
  - `ph_align` (function, line 53) `static css_align ph_align(ph_attr_fn get, void *ctx)`
  - `ph_width` (function, line 64) `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_is_heading` (function, line 76) `static int ph_is_heading(const char *tag)`
  - `ph_bgcolor` (function, line 81) `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_apply` (function, line 93) `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)`
  - `ph_parse_nonneg` (function, line 140) `int ph_parse_nonneg(const char *s, size_t len, int *out)`
  - `ph_table_cellpadding` (function, line 156) `int ph_table_cellpadding(ph_attr_fn get, void *ctx)`
  - `ph_cell_padding` (function, line 164) `void ph_cell_padding(int cellpad, css_style *cs)`
  - `PH_PER_MILLE_MAX` (macro, line 8) `#define PH_PER_MILLE_MAX`
- Depends on: `include/css_color.h`, `include/pres_hints.h`

## src/profile.c
- Doc: keyfile_create: #include <unistd.h> #include <openssl/crypto.h> #include <openssl/rand.h>...
- Layer: utility
- Language: c
- Symbols:
  - `join_path` (function, line 29) `static int join_path(const profile_ctx *ctx, const char *name,
                     char *out, si...`
  - `keyfile_create` (function, line 36) `static profile_status keyfile_create(const char *dir, const char *path,
                         ...`
  - `profile_open` (function, line 59) `profile_status profile_open(profile_ctx *ctx, const char *dir)`
  - `map_ds` (function, line 98) `static profile_status map_ds(ds_status ds)`
  - `profile_load` (function, line 112) `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)`
  - `profile_save` (function, line 133) `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)`
  - `profile_close` (function, line 149) `void profile_close(profile_ctx *ctx)`
  - `_POSIX_C_SOURCE` (macro, line 11) `#define _POSIX_C_SOURCE`
  - `PROFILE_KEYFILE_LEN` (macro, line 27) `#define PROFILE_KEYFILE_LEN`
- Depends on: `include/disk_store.h`, `include/profile.h`

## src/pv_canvas.c
- Layer: utility
- Language: c
- Symbols:
  - `pv_canvas_add` (function, line 12) `pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)`
  - `pv_canvas_find` (function, line 37) `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)`
  - `pv_canvas_count` (function, line 43) `size_t pv_canvas_count(const pv_view *v)`
  - `pv_canvas_at` (function, line 45) `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)`
  - `pv_canvas_clear` (function, line 49) `void pv_canvas_clear(pv_view *v)`
  - `pv_canvas_src_node` (function, line 58) `int32_t pv_canvas_src_node(const char *src)`
- Depends on: `include/freedom_config.h`, `include/page_view.h`

## src/render_doc.c
- Doc: rd_push: Appends one block, taking owned copies of text (required) and href (optional). *...
- Layer: presentation
- Language: c
- Symbols:
  - `utf8_sanitized_dup` (function, line 28) `static char *utf8_sanitized_dup(const char *s)`
  - `rd_push` (function, line 60) `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,
                 ...`
  - `rd_push_input` (function, line 215) `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)`
  - `resolve_image_decision` (function, line 253) `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
        ...`
  - `too` (function, line 287) `* that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_...`
  - `rd_build` (function, line 299) `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
  - `rd_free` (function, line 761) `void rd_free(rd_doc *d)`
  - `rd_canvas_find` (function, line 779) `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
  - `rd_count` (function, line 784) `size_t rd_count(const rd_doc *d)`
  - `rd_at` (function, line 788) `const rd_block *rd_at(const rd_doc *d, size_t i)`
  - `rd_box_count` (function, line 793) `size_t rd_box_count(const rd_doc *d)`
  - `rd_box_at` (function, line 797) `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
  - `rd_cont_count` (function, line 802) `size_t rd_cont_count(const rd_doc *d)`
  - `rd_cont_at` (function, line 806) `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
  - `rd_kind_name` (function, line 811) `const char *rd_kind_name(rd_kind k)`
  - `rd_block_heading_level` (function, line 825) `int rd_block_heading_level(const rd_block *b)`
  - `rd_block_tag` (function, line 836) `const char *rd_block_tag(const rd_block *b)`
  - `rd_input_label` (function, line 867) `const char *rd_input_label(int input_type)`
  - `rd_input_invisible` (function, line 887) `int rd_input_invisible(int input_type)`
  - `rd_image_label` (function, line 891) `const char *rd_image_label(rdp_img_decision d)`
  - `rd_image_fail_label` (function, line 902) `const char *rd_image_fail_label(img_fail_reason reason)`
  - `place` (function, line 243) `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
  - `unset` (function, line 723) `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
- Depends on: `include/box_style.h`, `include/css.h`, `include/data_url.h`, `include/render_doc.h`, `include/url.h`, `include/util.h`

## src/render_policy.c
- Layer: presentation
- Language: c
- Symbols:
  - `rdp_caps_safe` (function, line 17) `rdp_caps rdp_caps_safe(void)`
  - `rdp_is_tracking_pixel` (function, line 22) `int rdp_is_tracking_pixel(int w, int h)`
  - `rdp_image_decision` (function, line 28) `rdp_img_decision rdp_image_decision(rdp_caps caps,
                                    const char...`
  - `rdp_img_reason` (function, line 60) `const char *rdp_img_reason(rdp_img_decision d)`
  - `rdp_images_warning` (function, line 71) `const char *rdp_images_warning(void)`
- Depends on: `include/data_url.h`, `include/render_policy.h`, `include/request_policy.h`

## src/renderer.c
- Layer: presentation
- Language: c
- Symbols:
  - `child_render` (function, line 25) `static void child_render(int wfd, const char *html, size_t len)`
  - `read_field` (function, line 53) `static int read_field(int fd, char **out, size_t *out_len)`
  - `rd_render_html` (function, line 70) `rd_status rd_render_html(const char *html, size_t len, rd_result *out)`
  - `rd_result_free` (function, line 120) `void rd_result_free(rd_result *out)`
  - `write_full` (function, line 40) `&& write_full(wfd, &tl, sizeof tl) == 0 && (tl == 0 || write_full(wfd, title, tl) == 0) && write_full(wfd, &xl...`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
- Depends on: `include/html_parse.h`, `include/os_sandbox.h`, `include/renderer.h`, `include/util.h`

## src/request_policy.c
- Doc: public_suffix_labels: Number of labels of the public suffix (eTLD) of a lowercased host...
- Layer: business_logic
- Language: c
- Symbols:
  - `lower` (function, line 22) `static char lower(char c)`
  - `ci_starts_with` (function, line 26) `static int ci_starts_with(const char *s, const char *prefix)`
  - `psl_cmp` (function, line 36) `static int psl_cmp(const void *key, const void *elem)`
  - `psl_in` (function, line 40) `static int psl_in(const char *const *arr, size_t n, const char *key)`
  - `public_suffix_labels` (function, line 48) `static size_t public_suffix_labels(const char *host, const size_t *off, size_t n)`
  - `rp_host_of` (function, line 76) `int rp_host_of(const char *url, char *out, size_t out_size)`
  - `rp_site_of` (function, line 102) `int rp_site_of(const char *host, char *out, size_t out_size)`
  - `rp_same_site` (function, line 134) `int rp_same_site(const char *top_level_url, const char *request_url)`
  - `rp_evaluate` (function, line 143) `rp_decision rp_evaluate(const char *top_level_url, const char *request_url)`
  - `hdr_lower` (function, line 162) `static int hdr_lower(int c)`
  - `hdr_name_ieq` (function, line 164) `static int hdr_name_ieq(const char *a, size_t alen, const char *lit)`
  - `hdr_name_has_prefix` (function, line 171) `static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit)`
  - `hdr_token_char` (function, line 178) `static int hdr_token_char(unsigned char c)`
  - `hdr_forbidden` (function, line 184) `static int hdr_forbidden(const char *n, size_t len)`
  - `rp_sanitize_request_headers` (function, line 197) `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap)`
  - `RP_MAX_HOST` (macro, line 17) `#define RP_MAX_HOST`
  - `RP_MAX_LABELS` (macro, line 18) `#define RP_MAX_LABELS`
- Depends on: `include/psl_data.h`, `include/request_policy.h`

## src/scroll_req.c
- Doc: element_scroll: The element's scroll for one block alignment inside the optimal viewing region *...
- Layer: utility
- Language: c
- Symbols:
  - `clamp_coord` (function, line 10) `static int32_t clamp_coord(double v)`
  - `clamp_count` (function, line 17) `static int32_t clamp_count(size_t n)`
  - `srq_encode` (function, line 21) `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])`
  - `coord_ok` (function, line 33) `static int coord_ok(int32_t v)`
  - `srq_decode` (function, line 37) `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)`
  - `element_scroll` (function, line 60) `static double element_scroll(int block, double cur, double h, double pt, double pb,
             ...`
  - `srq_target` (function, line 80) `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom,
            ...`
  - `srq_smooth` (function, line 110) `int srq_smooth(const srq_req *r, int root_smooth)`
- Depends on: `include/scroll_req.h`

## src/secure_fetch.c
- Doc: tls_capture: Snapshot of the negotiated TLS state. curl exposes the live SSL* only while a...
- Layer: utility
- Language: c
- Symbols:
  - `body_sink` (struct, line 512)
  - `tls_capture` (struct, line 525)
  - `fetch_ctx` (struct, line 537)
  - `sf_ws` (struct, line 1466)
  - `sf_rcache_entry` (struct, line 1292)
  - `sink` (type_alias, line 536) `typedef struct fetch_ctx { body_sink sink;`
  - `ci_starts_with` (function, line 49) `static int ci_starts_with(const char *haystack, const char *prefix)`
  - `ci_index` (function, line 61) `static long ci_index(const char *haystack, const char *needle)`
  - `sf_share_lock` (function, line 77) `static void sf_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
  - `sf_share_unlock` (function, line 83) `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
  - `sf_global_init` (function, line 90) `void sf_global_init(void)`
  - `sf_cookie_line_matches` (function, line 118) `int sf_cookie_line_matches(const char *line, const char *host, const char *path,
                ...`
  - `sf_url_host_path` (function, line 173) `static int sf_url_host_path(const char *url, char *host, size_t hostsz,
                         ...`
  - `sf_cookie_header_for` (function, line 188) `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)`
  - `sf_cookie_put` (function, line 217) `void sf_cookie_put(const char *url, const char *namevalue)`
  - `sf_config_default` (function, line 238) `sf_config sf_config_default(void)`
  - `header_value_clean` (function, line 267) `static int header_value_clean(const char *s)`
  - `sf_user_agent_or_default` (function, line 273) `const char *sf_user_agent_or_default(const char *ua)`
  - `sf_accept_language_or_default` (function, line 277) `const char *sf_accept_language_or_default(const char *lang)`
  - `sf_impersonate_kex_groups` (function, line 281) `const char *sf_impersonate_kex_groups(void)`
  - `sf_impersonate_tls13_ciphers` (function, line 282) `const char *sf_impersonate_tls13_ciphers(void)`
  - `sf_validate_url` (function, line 286) `sf_status sf_validate_url(const char *url)`
  - `sf_url_is_http` (function, line 294) `static int sf_url_is_http(const char *url)`
  - `sf_check_tls_version` (function, line 306) `sf_status sf_check_tls_version(const char *negotiated_version)`
  - `sf_check_group_is_pq` (function, line 311) `sf_status sf_check_group_is_pq(const char *negotiated_group)`
  - `sf_check_chain_policy` (function, line 320) `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
  - `sf_enforce_policy` (function, line 330) `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
  - `copy_checked` (function, line 361) `static int copy_checked(char *dst, size_t dstsz, const char *src)`
  - `sf_is_redirect_code` (function, line 370) `int sf_is_redirect_code(long http_code)`
  - `sf_document_url` (function, line 377) `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
  - `sf_header_value` (function, line 390) `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
  - `sf_parse_location_header` (function, line 412) `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
  - `sf_resolve_redirect` (function, line 430) `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
  - `sf_ci_prefix` (function, line 442) `static int sf_ci_prefix(const char *s, const char *p)`
  - `sf_response_free` (function, line 482) `void sf_response_free(sf_response *resp)`
  - `copy_bounded` (function, line 561) `static void copy_bounded(char *dst, size_t dstsz, const char *src)`
  - `get_negotiated_group_name` (function, line 572) `static const char *get_negotiated_group_name(SSL *ssl)`
  - `tls_capture_try` (function, line 605) `static void tls_capture_try(tls_capture *cap)`
  - `tls_capture_from_ssl` (function, line 615) `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)`
  - `header_cb` (function, line 641) `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)`
  - `write_cb` (function, line 698) `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)`
  - `name_is_pq_sig` (function, line 730) `static int name_is_pq_sig(int pknid)`
  - `inspect_chain` (function, line 740) `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)`
  - `refused` (function, line 798) `* a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, cons...`
  - `sf_guard_opensocket` (function, line 825) `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                   ...`
  - `sf_guard_prereq` (function, line 852) `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
           ...`
  - `add_header` (function, line 916) `static int add_header(struct curl_slist **h, const char *line)`
  - `sf_setup_handle` (function, line 930) `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...`
  - `redirect` (function, line 1012) `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
  - `sf_perform` (function, line 1104) `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...`
  - `sf_get` (function, line 1269) `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
  - `sf_post` (function, line 1273) `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
  - `sf_rcache_clear` (function, line 1303) `void sf_rcache_clear(void)`
  - `sf_rcache_set_backing` (function, line 1314) `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
  - `rcache_put_ram` (function, line 1322) `static int rcache_put_ram(const char *from, const char *to, time_t now)`
  - `sf_rcache_put` (function, line 1341) `int sf_rcache_put(const char *from, const char *to, time_t now)`
  - `sf_rcache_get` (function, line 1351) `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
  - `sf_get_follow` (function, line 1380) `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
  - `ws_ssl_info_cb` (function, line 1452) `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)`
  - `ws_ssl_ctx_cb` (function, line 1459) `static CURLcode ws_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)`
  - `sf_ws_url_check` (function, line 1473) `sf_status sf_ws_url_check(const char *url)`
  - `ws_free` (function, line 1485) `static void ws_free(sf_ws *ws)`
  - `sf_ws_open` (function, line 1494) `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
  - `sf_ws_send` (function, line 1550) `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
  - `sf_ws_recv` (function, line 1573) `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
  - `sf_ws_fd` (function, line 1595) `int sf_ws_fd(const sf_ws *ws)`
  - `sf_ws_close` (function, line 1602) `void sf_ws_close(sf_ws *ws)`
  - `sf_fallback_policy` (function, line 1613) `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
  - `sf_downgrade_of` (function, line 1634) `static int sf_downgrade_of(sf_policy p)`
  - `sf_attempt_get` (function, line 1643) `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
  - `sf_attempt_post` (function, line 1649) `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `sf_navigable` (function, line 1654) `static sf_status sf_navigable(sf_attempt_fn attempt, const char *url, sf_config *cfg,
           ...`
  - `sf_get_follow_navigable` (function, line 1674) `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
  - `sf_post_navigable` (function, line 1679) `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`
  - `module` (function, line 435) `* pure url module (DRY);`
  - `progress` (function, line 521) `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
  - `database` (function, line 576) `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
  - `group` (function, line 590) `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
  - `this` (function, line 622) `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `SF_GUARD_HOST_MAX` (macro, line 535) `#define SF_GUARD_HOST_MAX`
  - `SF_RCACHE_SLOTS` (macro, line 1289) `#define SF_RCACHE_SLOTS`
  - `SF_RCACHE_TTL_S` (macro, line 1290) `#define SF_RCACHE_TTL_S`
- Depends on: `include/anti_fp.h`, `include/net_guard.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`

## src/settings_page.c
- Doc: decode: Percent-decodes s[0..n) into out (cap bytes, terminated); '+' is a space.
- Layer: presentation
- Language: c
- Symbols:
  - `stp_buf` (struct, line 18)
  - `stp_cat_info` (struct, line 60)
  - `stp_box` (struct, line 458)
  - `put` (function, line 24) `static void put(stp_buf *o, const char *s)`
  - `putf` (function, line 33) `static void putf(stp_buf *o, const char *fmt, ...)`
  - `put_esc` (function, line 44) `static void put_esc(stp_buf *o, const char *s)`
  - `stp_cat_from_name` (function, line 85) `stp_cat stp_cat_from_name(const char *name, size_t n)`
  - `stp_cat_name` (function, line 92) `const char *stp_cat_name(stp_cat c)`
  - `is_lower_hex` (function, line 98) `static int is_lower_hex(char c)`
  - `token_shape` (function, line 100) `static int token_shape(const char *t)`
  - `stp_token_ok` (function, line 107) `int stp_token_ok(const char *a, const char *b)`
  - `stp_token_from_bytes` (function, line 114) `void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1])`
  - `open_form` (function, line 202) `static void open_form(stp_buf *o, const stp_state *s, const char *marker)`
  - `checkbox` (function, line 209) `static void checkbox(stp_buf *o, const char *name, int on, const char *label, const char *sub)`
  - `radio` (function, line 216) `static void radio(stp_buf *o, const char *name, const char *value, int on, const char *label,
   ...`
  - `open_section` (function, line 224) `static void open_section(stp_buf *o, const stp_state *s, stp_cat c)`
  - `section_general` (function, line 230) `static void section_general(stp_buf *o, const stp_state *s)`
  - `section_privacy` (function, line 255) `static void section_privacy(stp_buf *o, const stp_state *s, const idn_config *id)`
  - `section_network` (function, line 306) `static void section_network(stp_buf *o, const stp_state *s)`
  - `text_field` (function, line 319) `static void text_field(stp_buf *o, const char *label, const char *name, const char *value)`
  - `section_identity` (function, line 325) `static void section_identity(stp_buf *o, const stp_state *s, const idn_config *id)`
  - `section_about` (function, line 362) `static void section_about(stp_buf *o, const stp_state *s)`
  - `stp_render` (function, line 389) `size_t stp_render(const stp_state *s, char *out, size_t cap)`
  - `hexval` (function, line 430) `static int hexval(char c)`
  - `decode` (function, line 439) `static int decode(const char *s, size_t n, char *out, size_t cap)`
  - `box_field` (function, line 475) `static int *box_field(stp_changes *c, unsigned bit)`
  - `is_identity_key` (function, line 487) `static int is_identity_key(const char *k)`
  - `stp_parse` (function, line 498) `void stp_parse(const char *query, const char *token, stp_changes *out)`
  - `STP_OK` (macro, line 199) `#define STP_OK`
  - `STP_NBOX` (macro, line 473) `#define STP_NBOX`
  - `STP_KEY_MAX` (macro, line 495) `#define STP_KEY_MAX`
  - `STP_VAL_MAX` (macro, line 496) `#define STP_VAL_MAX`
- Depends on: `include/settings_page.h`

## src/sha2.c
- Doc: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a...
- Layer: utility
- Language: c
- Symbols:
  - `sha_digest_len` (function, line 12) `size_t sha_digest_len(sha_alg alg)`
  - `ieq` (function, line 22) `static int ieq(const char *a, const char *b)`
  - `sha_alg_from_name` (function, line 31) `int sha_alg_from_name(const char *name, sha_alg *out)`
  - `be32` (function, line 40) `static uint32_t be32(const uint8_t *p)`
  - `be64` (function, line 43) `static uint64_t be64(const uint8_t *p)`
  - `put32` (function, line 44) `static void put32(uint8_t *p, uint32_t v)`
  - `put64` (function, line 45) `static void put64(uint8_t *p, uint64_t v)`
  - `pad_tail` (function, line 49) `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl,
...`
  - `sha1_block` (function, line 61) `static void sha1_block(uint32_t h[5], const uint8_t *p)`
  - `sha256_block` (function, line 88) `static void sha256_block(uint32_t h[8], const uint8_t *p)`
  - `sha512_block` (function, line 131) `static void sha512_block(uint64_t h[8], const uint8_t *p)`
  - `sha_digest` (function, line 152) `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)`
  - `ROR32` (macro, line 8) `#define ROR32(x, n)`
  - `ROL32` (macro, line 9) `#define ROL32(x, n)`
  - `ROR64` (macro, line 10) `#define ROR64(x, n)`
- Depends on: `include/sha2.h`

## src/sheet_cache.c
- Doc: sheet_cache -- see include/sheet_cache.h and spec/sheet_cache.md.
- Layer: infrastructure
- Language: c
- Symbols:
  - `shc_query` (struct, line 12)
  - `shc_sheet` (struct, line 17)
  - `shc_cache` (struct, line 30)
  - `shc_probe` (struct, line 39)
  - `shc_probe_match` (function, line 47) `static int shc_probe_match(void *ctx, const struct css_sel *sel)`
  - `shc_queries_free` (function, line 67) `static void shc_queries_free(shc_query *q, size_t n)`
  - `shc_dup` (function, line 72) `static char *shc_dup(const char *src, size_t len)`
  - `shc_sheet_destroy` (function, line 81) `static void shc_sheet_destroy(shc_sheet *s)`
  - `shc_new` (function, line 89) `shc_cache *shc_new(size_t max_text_bytes)`
  - `shc_release` (function, line 96) `void shc_release(shc_sheet *s)`
  - `shc_free` (function, line 101) `void shc_free(shc_cache *c)`
  - `shc_css` (function, line 107) `const css_sheet *shc_css(const shc_sheet *s)`
  - `shc_stats_get` (function, line 111) `void shc_stats_get(const shc_cache *c, shc_stats *out)`
  - `shc_key_matches` (function, line 117) `static int shc_key_matches(const shc_sheet *s, const shc_key *k)`
  - `shc_key_store` (function, line 136) `static int shc_key_store(shc_sheet *s, const shc_key *k)`
  - `shc_acquire` (function, line 155) `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)`
- Depends on: `include/css_select.h`, `include/freedom_config.h`, `include/sheet_cache.h`

## src/smooth_scroll.c
- Doc: smooth_scroll (sms_) -- spec/smooth_scroll.md.
- Layer: utility
- Language: c
- Symbols:
  - `sms_init` (function, line 7) `void sms_init(sms_state *s, double pos)`
  - `sms_jump` (function, line 15) `void sms_jump(sms_state *s, double pos)`
  - `sms_retarget` (function, line 21) `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms)`
  - `sms_sample` (function, line 35) `double sms_sample(sms_state *s, double now_ms)`
  - `sms_goal` (function, line 59) `double sms_goal(const sms_state *s)`
  - `sms_active` (function, line 64) `int sms_active(const sms_state *s)`
- Depends on: `include/smooth_scroll.h`

## src/subreq_batch.c
- Doc: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- Layer: utility
- Language: c
- Symbols:
  - `sqb_job` (struct, line 11)
  - `sqb` (struct, line 23)
  - `dup_n` (function, line 37) `static char *dup_n(const char *s, size_t n)`
  - `res_clear` (function, line 46) `static void res_clear(sqb_res *r)`
  - `job_free` (function, line 51) `static void job_free(sqb_job *j)`
  - `batch_destroy` (function, line 58) `static void batch_destroy(sqb *b)`
  - `job_main` (function, line 65) `static void *job_main(void *arg)`
  - `sqb_new` (function, line 97) `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)`
  - `sqb_new_owned` (function, line 101) `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))`
  - `sqb_submit` (function, line 127) `int sqb_submit(sqb *b, int refused, const sqb_req *req)`
  - `sqb_count` (function, line 154) `size_t sqb_count(const sqb *b)`
  - `sqb_wait_all` (function, line 156) `void sqb_wait_all(sqb *b)`
  - `all_done_locked` (function, line 164) `static int all_done_locked(const sqb *b)`
  - `sqb_wait_ready` (function, line 169) `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)`
  - `sqb_remove` (function, line 191) `void sqb_remove(sqb *b, const size_t *idx, size_t k)`
  - `sqb_result` (function, line 213) `const sqb_res *sqb_result(const sqb *b, size_t i)`
  - `sqb_reset` (function, line 217) `void sqb_reset(sqb *b)`
  - `sqb_abandon` (function, line 224) `void sqb_abandon(sqb *b)`
  - `sqb_free` (function, line 247) `void sqb_free(sqb *b)`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
- Depends on: `include/subreq_batch.h`

## src/svg_paint.c
- Doc: svg_paint — Cairo back end for the shapes svg_render extracted.
- Layer: utility
- Language: c
- Symbols:
  - `svp_alpha` (function, line 31) `static double svp_alpha(int opacity, int paint_opacity)`
  - `svp_rect_path` (function, line 38) `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)`
  - `svp_shape_path` (function, line 73) `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)`
  - `svp_draw_text` (function, line 126) `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)`
  - `svp_draw` (function, line 139) `void svp_draw(cairo_t *cr, const sv_image *img,
              double x, double y, double w, doubl...`
  - `svp_draw_ex` (function, line 144) `void svp_draw_ex(cairo_t *cr, const sv_image *img,
                 double x, double y, double w,...`
- Depends on: `include/css_color.h`, `include/freedom_config.h`, `include/svg_paint.h`

## src/svg_raster.c
- Doc: svg_raster -- SVG served as an image, rasterized inside the confined worker. spec/svg_raster.md.
- Layer: utility
- Language: c
- Symbols:
  - `sr_ws` (function, line 14) `static int sr_ws(uint8_t c)`
  - `sr_skip_past` (function, line 18) `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)`
  - `sr_sniff` (function, line 25) `int sr_sniff(const uint8_t *bytes, size_t len)`
  - `sr_rasterize` (function, line 50) `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)`
- Depends on: `include/svg_paint.h`, `include/svg_raster.h`, `include/svg_render.h`


Next: [KB_src_p10.md](KB_src_p10.md)
