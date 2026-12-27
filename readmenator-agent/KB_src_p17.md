# Subsystem: src (page 17 of 22)
Previous: [KB_src_p16.md](KB_src_p16.md)

## src/render_doc.c
- Doc: rd_push: Appends one block, taking owned copies of text (required) and href (optional). *...
- Layer: presentation
- Language: c
- Symbols:
  - `utf8_sanitized_dup` (function, line 29) `static char *utf8_sanitized_dup(const char *s)`
  - `rd_push` (function, line 61) `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,
                 ...`
  - `rd_copy_font` (function, line 228) `static int rd_copy_font(rd_block *lb, const pv_run *r)`
  - `copy_structure` (function, line 244) `static void copy_structure(rd_block *lb, const pv_run *r)`
  - `rd_push_input` (function, line 299) `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)`
  - `resolve_image_decision` (function, line 337) `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
        ...`
  - `too` (function, line 375) `* that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_...`
  - `ua_box_keep` (function, line 393) `static void ua_box_keep(pv_input_type type, const pv_view *view, size_t i, int *map, pv_box_def *...`
  - `ua_controls` (function, line 402) `static int ua_controls(rd_doc *d, const pv_view *view)`
  - `rd_build` (function, line 501) `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
  - `rd_free` (function, line 915) `void rd_free(rd_doc *d)`
  - `rd_image_url` (function, line 933) `const char *rd_image_url(const rd_doc *d, const char *url)`
  - `rd_image_rpolicy` (function, line 937) `int rd_image_rpolicy(const rd_doc *d, const char *url)`
  - `rd_canvas_find` (function, line 947) `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
  - `rd_link_of` (function, line 952) `const char *rd_link_of(const rd_doc *d, dom_node_id node)`
  - `rd_link_blank` (function, line 956) `int rd_link_blank(const rd_doc *d, const char *href)`
  - `rd_link_rpolicy` (function, line 960) `int rd_link_rpolicy(const rd_doc *d, const char *href)`
  - `rd_count` (function, line 964) `size_t rd_count(const rd_doc *d)`
  - `rd_at` (function, line 968) `const rd_block *rd_at(const rd_doc *d, size_t i)`
  - `rd_box_count` (function, line 973) `size_t rd_box_count(const rd_doc *d)`
  - `rd_box_at` (function, line 977) `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
  - `rd_motion` (function, line 982) `const cmo_table *rd_motion(const rd_doc *d)`
  - `rd_motion_show` (function, line 986) `void rd_motion_show(rd_doc *d, const mo_state *s)`
  - `rd_cont_count` (function, line 992) `size_t rd_cont_count(const rd_doc *d)`
  - `rd_cont_at` (function, line 996) `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
  - `rd_kind_name` (function, line 1001) `const char *rd_kind_name(rd_kind k)`
  - `rd_block_heading_level` (function, line 1015) `int rd_block_heading_level(const rd_block *b)`
  - `rd_block_tag` (function, line 1026) `const char *rd_block_tag(const rd_block *b)`
  - `rd_input_label` (function, line 1056) `const char *rd_input_label(int input_type)`
  - `rd_input_invisible` (function, line 1077) `int rd_input_invisible(int input_type)`
  - `rd_image_label` (function, line 1081) `const char *rd_image_label(rdp_img_decision d)`
  - `rd_image_fail_label` (function, line 1092) `const char *rd_image_fail_label(img_fail_reason reason)`
  - `place` (function, line 327) `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
  - `unset` (function, line 875) `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
  - `UA_BOX` (macro, line 460) `#define UA_BOX(id)`
- Depends on: `include/box_style.h`, `include/css.h`, `include/data_url.h`, `include/render_doc.h`, `include/req_meta.h`, `include/url.h`, `include/util.h`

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

## src/req_meta.c
- Doc: req_meta -- see include/req_meta.h and spec/req_meta.md.
- Layer: utility
- Language: c
- Symbols:
  - `dest_row` (struct, line 17)
  - `rqm_accept` (function, line 39) `const char *rqm_accept(rqm_dest d)`
  - `rqm_dest_token` (function, line 40) `const char *rqm_dest_token(rqm_dest d)`
  - `rqm_mode` (function, line 41) `const char *rqm_mode(rqm_dest d)`
  - `rqm_priority` (function, line 42) `const char *rqm_priority(rqm_dest d)`
  - `rqm_dest_line` (function, line 43) `const char *rqm_dest_line(rqm_dest d)`
  - `rqm_is_navigation` (function, line 44) `int rqm_is_navigation(rqm_dest d)`
  - `authority_of` (function, line 47) `static int authority_of(const char *url, const char **scheme, const char **a, const char **b)`
  - `rqm_origin_of` (function, line 64) `int rqm_origin_of(const char *url, char *out, size_t cap)`
  - `rqm_site_of` (function, line 89) `rqm_site rqm_site_of(const char *initiator, const char *target)`
  - `rqm_site_token` (function, line 100) `const char *rqm_site_token(rqm_site s)`
  - `origin_is_overlay` (function, line 111) `static int origin_is_overlay(const char *origin)`
  - `origin_only` (function, line 120) `static int origin_only(const char *oi, char *out, size_t cap)`
  - `full_url` (function, line 130) `static int full_url(const char *initiator, const char *oi, char *out, size_t cap)`
  - `rqm_referer_policy` (function, line 146) `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,
     ...`
  - `rqm_referer` (function, line 173) `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)`
  - `ws_char` (function, line 182) `static int ws_char(char c)`
  - `rp_token` (function, line 185) `static rqm_rpolicy rp_token(const char *s, size_t n)`
  - `rqm_rp_parse` (function, line 193) `rqm_rpolicy rqm_rp_parse(const char *s, size_t n)`
  - `rqm_rp_meta` (function, line 207) `rqm_rpolicy rqm_rp_meta(const char *s, size_t n)`
  - `attr_of` (function, line 223) `static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn)`
  - `rqm_rp_from_html` (function, line 254) `rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)`
  - `rqm_rp_from_headers` (function, line 285) `rqm_rpolicy rqm_rp_from_headers(const char *lines)`
  - `rqm_rp_document` (function, line 299) `rqm_rpolicy rqm_rp_document(rqm_rpolicy header, const char *html, size_t n)`
  - `rqm_origin` (function, line 304) `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,
       ...`
  - `nonce_ch` (function, line 324) `static int nonce_ch(char c)`
  - `rqm_take_ask` (function, line 326) `const char *rqm_take_ask(const char *block, rqm_ask *a)`
  - `rqm_take_dest` (function, line 352) `const char *rqm_take_dest(const char *block, rqm_dest *d)`
  - `rqm_ask_line` (function, line 359) `const char *rqm_ask_line(rqm_dest d, const char *nonce, int inserted, int own_rp, char out[RQM_NO...`
  - `rqm_after_redirect` (function, line 377) `int rqm_after_redirect(const char *initiator, const char *asked, int share, const char *headers, ...`
  - `rqm_ask_rpolicy` (function, line 388) `int rqm_ask_rpolicy(const rqm_ask *a, int document)`
  - `rqm_rp_attr` (function, line 390) `rqm_rpolicy rqm_rp_attr(const char *s, size_t n)`
  - `rqm_ask_own` (function, line 392) `int rqm_ask_own(rqm_ask *out, const rqm_ask *a)`
  - `rqm_ask_free` (function, line 403) `void rqm_ask_free(rqm_ask *a)`
  - `rqm_set_ask` (function, line 412) `rqm_ask rqm_set_ask(rqm_ask a)`
  - `rqm_get_ask` (function, line 413) `rqm_ask rqm_get_ask(void)`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
  - `ACCEPT_DOC` (macro, line 12) `#define ACCEPT_DOC`
  - `ACCEPT_IMAGE` (macro, line 13) `#define ACCEPT_IMAGE`
  - `ACCEPT_FONT` (macro, line 14) `#define ACCEPT_FONT`
  - `ACCEPT_MEDIA` (macro, line 15) `#define ACCEPT_MEDIA`
- Depends on: `include/req_meta.h`, `include/request_policy.h`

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
  - `rp_headers_drop` (function, line 247) `void rp_headers_drop(char *lines, const char *name)`
  - `rp_method_ok` (function, line 263) `int rp_method_ok(const char *m)`
  - `rp_redirect_to_get` (function, line 274) `int rp_redirect_to_get(long code, const char *method)`
  - `RP_MAX_HOST` (macro, line 17) `#define RP_MAX_HOST`
  - `RP_MAX_LABELS` (macro, line 18) `#define RP_MAX_LABELS`
- Depends on: `include/psl_data.h`, `include/request_policy.h`

## src/resource_gate.c
- Doc: header: typedef struct { const char *p; size_t n; } span; static span trim(const char *p, size_t...
- Layer: utility
- Language: c
- Symbols:
  - `span` (struct, line 9)
  - `trim` (function, line 11) `static span trim(const char *p, size_t n)`
  - `is` (function, line 17) `static int is(span s, const char *word)`
  - `header` (function, line 22) `static span header(const char *lines, const char *name, int *count)`
  - `is_js` (function, line 35) `static int is_js(span t)`
  - `type_ok` (function, line 47) `static int type_ok(rqm_dest dest, const char *ctype, const char *headers)`
  - `policy_ok` (function, line 60) `static int policy_ok(rqm_dest dest, const char *initiator, const char *url, const char *headers)`
  - `rsg_admits` (function, line 71) `int rsg_admits(rqm_dest dest, const char *initiator, const char *url, const char *ctype, const ch...`
  - `rsg_coop` (function, line 75) `rsg_coop_policy rsg_coop(const char *headers)`
  - `rsg_coop_keeps` (function, line 88) `int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next...`
  - `rsg_coop_hop` (function, line 96) `void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers)`
  - `rsg_coop_keeps_via` (function, line 102) `int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_h...`
- Depends on: `include/resource_gate.h`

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
  - `body_sink` (struct, line 389)
  - `tls_capture` (struct, line 402)
  - `fetch_ctx` (struct, line 414)
  - `sf_hop` (struct, line 1487)
  - `sf_ws` (struct, line 1633)
  - `sf_rcache_entry` (struct, line 1398)
  - `sink` (type_alias, line 413) `typedef struct fetch_ctx { body_sink sink;`
  - `cfg` (type_alias, line 1487) `typedef struct sf_hop { sf_config cfg;`
  - `ci_starts_with` (function, line 57) `static int ci_starts_with(const char *haystack, const char *prefix)`
  - `wiped_free` (function, line 70) `static void wiped_free(void *p)`
  - `wiped_realloc` (function, line 75) `static void *wiped_realloc(void *p, size_t n)`
  - `ci_index` (function, line 86) `static long ci_index(const char *haystack, const char *needle)`
  - `sf_global_init` (function, line 95) `void sf_global_init(void)`
  - `top_of` (function, line 103) `static const char *top_of(const sf_config *c)`
  - `circuit_make` (function, line 108) `static void circuit_make(void)`
  - `circuit_secret` (function, line 113) `static const char *circuit_secret(void)`
  - `sf_config_default` (function, line 118) `sf_config sf_config_default(void)`
  - `header_value_clean` (function, line 153) `static int header_value_clean(const char *s)`
  - `sf_user_agent_or_default` (function, line 159) `const char *sf_user_agent_or_default(const char *ua)`
  - `sf_accept_language_or_default` (function, line 163) `const char *sf_accept_language_or_default(const char *lang)`
  - `sf_impersonate_kex_groups` (function, line 167) `const char *sf_impersonate_kex_groups(void)`
  - `sf_impersonate_tls13_ciphers` (function, line 168) `const char *sf_impersonate_tls13_ciphers(void)`
  - `sf_validate_url` (function, line 172) `sf_status sf_validate_url(const char *url)`
  - `sf_url_is_http` (function, line 180) `static int sf_url_is_http(const char *url)`
  - `sf_check_tls_version` (function, line 192) `sf_status sf_check_tls_version(const char *negotiated_version)`
  - `sf_check_group_is_pq` (function, line 197) `sf_status sf_check_group_is_pq(const char *negotiated_group)`
  - `sf_check_chain_policy` (function, line 206) `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
  - `sf_enforce_policy` (function, line 216) `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
  - `copy_checked` (function, line 247) `static int copy_checked(char *dst, size_t dstsz, const char *src)`
  - `sf_is_redirect_code` (function, line 256) `int sf_is_redirect_code(long http_code)`
  - `sf_document_url` (function, line 263) `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
  - `sf_header_value` (function, line 267) `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
  - `sf_parse_location_header` (function, line 289) `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
  - `sf_resolve_redirect` (function, line 307) `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
  - `sf_ci_prefix` (function, line 319) `static int sf_ci_prefix(const char *s, const char *p)`
  - `sf_response_free` (function, line 359) `void sf_response_free(sf_response *resp)`
  - `copy_bounded` (function, line 454) `static void copy_bounded(char *dst, size_t dstsz, const char *src)`
  - `get_negotiated_group_name` (function, line 465) `static const char *get_negotiated_group_name(SSL *ssl)`
  - `tls_capture_try` (function, line 498) `static void tls_capture_try(tls_capture *cap)`
  - `tls_capture_from_ssl` (function, line 508) `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)`
  - `keep_set_cookie` (function, line 534) `static void keep_set_cookie(fetch_ctx *ctx, const char *line, size_t n)`
  - `header_cb` (function, line 548) `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)`
  - `write_cb` (function, line 607) `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)`
  - `name_is_pq_sig` (function, line 639) `static int name_is_pq_sig(int pknid)`
  - `inspect_chain` (function, line 649) `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)`
  - `refused` (function, line 707) `* a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, cons...`
  - `sf_guard_opensocket` (function, line 734) `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                   ...`
  - `sf_guard_prereq` (function, line 761) `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
           ...`
  - `add_header` (function, line 838) `static int add_header(struct curl_slist **h, const char *line)`
  - `sf_accept_encoding` (function, line 846) `static const char *sf_accept_encoding(void)`
  - `add_header_kv` (function, line 852) `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)`
  - `sf_cookies_for` (function, line 862) `static ck_samesite sf_cookies_for(const char *url, const sf_config *local, const char *method)`
  - `sf_add_request_meta` (function, line 869) `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...`
  - `sf_trace_headers` (function, line 897) `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)`
  - `cert_refusal_status` (function, line 907) `static sf_status cert_refusal_status(cst_refusal why)`
  - `sf_ssl_ctx_cb` (function, line 914) `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)`
  - `sf_setup_handle` (function, line 934) `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...`
  - `redirect` (function, line 1029) `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
  - `lines_put` (function, line 1082) `static void lines_put(char *out, size_t cap, size_t *n, const char *name, const char *value)`
  - `sf_header_lines` (function, line 1089) `static char *sf_header_lines(const struct curl_slist *h, const char *url, const sf_config *local,...`
  - `sf_perform_once` (function, line 1142) `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `strcmp` (function, line 1209) `&& strcmp(method, "PATCH") != 0)`
  - `sf_perform` (function, line 1366) `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...`
  - `sf_get` (function, line 1375) `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
  - `sf_post` (function, line 1379) `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
  - `sf_rcache_clear` (function, line 1409) `void sf_rcache_clear(void)`
  - `sf_rcache_set_backing` (function, line 1420) `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
  - `rcache_put_ram` (function, line 1428) `static int rcache_put_ram(const char *from, const char *to, time_t now)`
  - `sf_rcache_put` (function, line 1447) `int sf_rcache_put(const char *from, const char *to, time_t now)`
  - `sf_rcache_get` (function, line 1457) `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
  - `hop_drop_header` (function, line 1494) `static int hop_drop_header(sf_hop *h, const char *name)`
  - `hop_referrer` (function, line 1506) `static void hop_referrer(sf_hop *h, const char *from, const sf_response *r)`
  - `hop_to` (function, line 1517) `static sf_status hop_to(sf_hop *h, const char *from, const char *to, const char *method, const sf...`
  - `sf_get_follow` (function, line 1533) `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
  - `redirect_key` (function, line 1545) `static void redirect_key(const char *url, const sf_config *cfg, char out[SF_MAX_URL])`
  - `get_follow` (function, line 1552) `static sf_status get_follow(sf_hop *hop, const char *url, sf_response *out, int max_redirects)`
  - `ws_ssl_info_cb` (function, line 1625) `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)`
  - `sf_ws_url_check` (function, line 1640) `sf_status sf_ws_url_check(const char *url)`
  - `ws_free` (function, line 1652) `static void ws_free(sf_ws *ws)`
  - `sf_ws_open` (function, line 1661) `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
  - `sf_ws_send` (function, line 1726) `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
  - `sf_ws_recv` (function, line 1749) `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
  - `sf_ws_fd` (function, line 1771) `int sf_ws_fd(const sf_ws *ws)`
  - `sf_ws_close` (function, line 1778) `void sf_ws_close(sf_ws *ws)`
  - `sf_may_resend` (function, line 1789) `int sf_may_resend(int idempotent, int request_sent)`
  - `sf_fallback_policy` (function, line 1793) `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
  - `sf_downgrade_of` (function, line 1816) `static int sf_downgrade_of(sf_policy p)`
  - `sf_attempt_get` (function, line 1825) `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
  - `sf_attempt_post` (function, line 1831) `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `sf_navigable` (function, line 1836) `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
           ...`
  - `sf_get_follow_navigable` (function, line 1858) `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
  - `sf_post_navigable` (function, line 1863) `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`
  - `hop_becomes_get` (function, line 1871) `static int hop_becomes_get(sf_hop *h)`
  - `request_follow` (function, line 1882) `static sf_status request_follow(sf_hop *h, const char *url, const char *method, const void *body,...`
  - `sf_request_navigable` (function, line 1912) `sf_status sf_request_navigable(const char *url, sf_config *cfg, const char *method,
             ...`
  - `module` (function, line 312) `* pure url module (DRY);`
  - `progress` (function, line 398) `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
  - `database` (function, line 469) `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
  - `group` (function, line 483) `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
  - `this` (function, line 515) `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
  - `list` (function, line 980) `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...`
  - `configuration` (function, line 1263) `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `SF_COOKIE_HEADER_MAX` (macro, line 101) `#define SF_COOKIE_HEADER_MAX`
  - `SF_GUARD_HOST_MAX` (macro, line 412) `#define SF_GUARD_HOST_MAX`
  - `SF_SET_COOKIES_MAX` (macro, line 532) `#define SF_SET_COOKIES_MAX`
  - `OPAQUE_ASKER` (macro, line 860) `#define OPAQUE_ASKER`
  - `SF_RCACHE_SLOTS` (macro, line 1395) `#define SF_RCACHE_SLOTS`
  - `SF_RCACHE_TTL_S` (macro, line 1396) `#define SF_RCACHE_TTL_S`
- Depends on: `include/anti_fp.h`, `include/cert_status.h`, `include/cookie_jar.h`, `include/header_ops.h`, `include/net_guard.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`, `include/url_clean.h`, `include/wire_tls.h`, `include/xfer_loop.h`

## src/sel_syntax.c
- Doc: sel_syntax (sx_) -- is a selectors string well formed?
- Layer: utility
- Language: c
- Symbols:
  - `sx_in` (struct, line 11)
  - `is_ws` (function, line 13) `static bool is_ws(unsigned char c)`
  - `is_hex` (function, line 14) `static bool is_hex(unsigned char c)`
  - `name_start` (function, line 17) `static bool name_start(unsigned char c)`
  - `name_ch` (function, line 20) `static bool name_ch(unsigned char c)`
  - `skip_ws` (function, line 23) `static size_t skip_ws(const sx_in *in, size_t p)`
  - `escape` (function, line 37) `static size_t escape(const sx_in *in, size_t p)`
  - `starts_escape` (function, line 51) `static bool starts_escape(const sx_in *in, size_t p)`
  - `ident` (function, line 56) `static size_t ident(const sx_in *in, size_t p)`
  - `string` (function, line 73) `static size_t string(const sx_in *in, size_t p)`
  - `balanced` (function, line 86) `static size_t balanced(sx_in *in, size_t p, bool *nonempty)`
  - `name_is` (function, line 106) `static bool name_is(const sx_in *in, size_t a, size_t b, const char *w)`
  - `pseudo` (function, line 116) `static size_t pseudo(sx_in *in, size_t p)`
  - `attribute` (function, line 139) `static size_t attribute(const sx_in *in, size_t p)`
  - `ends_compound` (function, line 175) `static bool ends_compound(const sx_in *in, size_t p)`
  - `compound` (function, line 182) `static size_t compound(sx_in *in, size_t p)`
  - `complex_sel` (function, line 207) `static size_t complex_sel(sx_in *in, size_t p, bool relative)`
  - `list` (function, line 227) `static size_t list(sx_in *in, size_t p, bool nested, bool relative)`
  - `sx_valid` (function, line 237) `int sx_valid(const char *s, size_t n)`
  - `FAIL` (macro, line 9) `#define FAIL`
- Depends on: `include/sel_syntax.h`

## src/select_menu.c
- Doc: next_record: char *o = b->s + b->n; o++ = (char)('0' + (flags & SM_FLAGS)); put_clean(o, value...
- Layer: utility
- Language: c
- Symbols:
  - `put_clean` (function, line 11) `static void put_clean(char *o, const char *s, size_t n)`
  - `sm_append` (function, line 15) `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_...`
  - `next_record` (function, line 40) `static int next_record(const char **p, sm_opt *o)`
  - `sm_parse` (function, line 57) `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap)`
  - `sm_current` (function, line 70) `int sm_current(const char *opts, int choice, sm_opt *out)`
  - `sm_pickable` (function, line 85) `int sm_pickable(const sm_opt *o)`
  - `sm_step` (function, line 87) `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps)`
  - `low` (function, line 100) `static char low(char c)`
  - `sm_type` (function, line 102) `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len)`
  - `sm_place` (function, line 117) `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h,
 ...`
  - `sm_scroll` (function, line 139) `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row)`
  - `sm_row_at` (function, line 146) `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py)`
  - `SEP_VALUE` (macro, line 7) `#define SEP_VALUE`
  - `SEP_LABEL` (macro, line 8) `#define SEP_LABEL`
  - `SM_MAX_BYTES` (macro, line 9) `#define SM_MAX_BYTES`
- Depends on: `include/select_menu.h`

## src/settings_page.c
- Doc: flow: match(b, text); b->y += h; } static void shortcut(builder *b, const char *keys, const char...
- Layer: presentation
- Language: c
- Symbols:
  - `cat_info` (struct, line 32)
  - `builder` (struct, line 99)
  - `flow` (struct, line 229)
  - `x` (type_alias, line 229) `typedef struct flow { double x;`
  - `stp_cat_name` (function, line 46) `const char *stp_cat_name(stp_cat c)`
  - `stp_cat_title` (function, line 50) `const char *stp_cat_title(stp_cat c)`
  - `stp_list_file` (function, line 54) `const char *stp_list_file(stp_list l)`
  - `stp_cat_from_query` (function, line 58) `stp_cat stp_cat_from_query(const char *query)`
  - `stp_line_h` (function, line 70) `double stp_line_h(stp_font f)`
  - `stp_wrap` (function, line 79) `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len)`
  - `add` (function, line 115) `static stp_item *add(builder *b, stp_kind k, stp_act act, int arg, stp_rect r)`
  - `fold` (function, line 129) `static char fold(char c)`
  - `match` (function, line 131) `static void match(builder *b, const char *text)`
  - `height_of` (function, line 140) `static double height_of(const builder *b, const char *s, double w, stp_font f)`
  - `text_row` (function, line 150) `static void text_row(builder *b, stp_kind k, stp_font f, const char *text)`
  - `open_group` (function, line 160) `static void open_group(builder *b, const char *title, const char *hint)`
  - `close_group` (function, line 179) `static void close_group(builder *b)`
  - `choice` (function, line 195) `static void choice(builder *b, stp_kind k, stp_act act, int arg, int on, const char *label, const...`
  - `opt` (function, line 206) `static void opt(builder *b, stp_opt o, const char *label, const char *sub)`
  - `fact` (function, line 210) `static void fact(builder *b, const char *text)`
  - `shortcut` (function, line 219) `static void shortcut(builder *b, const char *keys, const char *what)`
  - `flow_open` (function, line 231) `static flow flow_open(builder *b)`
  - `flow_put` (function, line 236) `static stp_item *flow_put(builder *b, flow *f, stp_kind k, stp_act act, int arg, double w, const ...`
  - `flow_close` (function, line 247) `static void flow_close(builder *b)`
  - `button` (function, line 249) `static stp_item *button(builder *b, flow *f, stp_act act, int arg, const char *label)`
  - `field` (function, line 254) `static void field(builder *b, stp_field id, const char *label, const char *placeholder)`
  - `cat_general` (function, line 265) `static void cat_general(builder *b)`
  - `group_lists_home` (function, line 301) `static void group_lists_home(builder *b)`
  - `cat_sites` (function, line 324) `static void cat_sites(builder *b)`
  - `group_password` (function, line 375) `static void group_password(builder *b)`
  - `cat_privacy` (function, line 418) `static void cat_privacy(builder *b)`
  - `cat_network` (function, line 456) `static void cat_network(builder *b)`
  - `cat_identity` (function, line 475) `static void cat_identity(builder *b)`
  - `stp_store_url` (function, line 498) `const char *stp_store_url(int store)`
  - `cat_extensions` (function, line 506) `static void cat_extensions(builder *b)`
  - `cat_about` (function, line 544) `static void cat_about(builder *b)`
  - `build_cat` (function, line 577) `static void build_cat(builder *b, stp_cat c)`
  - `sane` (function, line 591) `static double sane(double v)`
  - `stp_build` (function, line 593) `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout ...`
  - `stp_build_unlock` (function, line 641) `void stp_build_unlock(const char *note, int midway, double w, double h, stp_measure m, void *ctx,...`
  - `stp_hit` (function, line 672) `const stp_item *stp_hit(const stp_layout *l, double x, double y)`
  - `stp_step` (function, line 683) `int stp_step(const stp_layout *l, int from, int dir)`
  - `stp_find` (function, line 694) `int stp_find(const stp_layout *l, int act, int arg)`
  - `PAD_PAGE` (macro, line 15) `#define PAD_PAGE`
  - `PAD_CARD` (macro, line 16) `#define PAD_CARD`
  - `PAD_CARD_Y` (macro, line 17) `#define PAD_CARD_Y`
  - `GAP_CARD` (macro, line 18) `#define GAP_CARD`
  - `ROW_PAD` (macro, line 19) `#define ROW_PAD`
  - `SWITCH_W` (macro, line 20) `#define SWITCH_W`
  - `RADIO_IND` (macro, line 21) `#define RADIO_IND`
  - `CTL_H` (macro, line 22) `#define CTL_H`
  - `CTL_GAP` (macro, line 23) `#define CTL_GAP`
  - `CTL_PAD` (macro, line 24) `#define CTL_PAD`
  - `HOST_H` (macro, line 25) `#define HOST_H`
  - `NAV_H` (macro, line 26) `#define NAV_H`
  - `NAV_PAD` (macro, line 27) `#define NAV_PAD`
  - `SEARCH_TOP` (macro, line 28) `#define SEARCH_TOP`
  - `UNLOCK_W` (macro, line 29) `#define UNLOCK_W`
  - `MAX_SIZE` (macro, line 30) `#define MAX_SIZE`
- Depends on: `include/settings_page.h`, `include/utf8_step.h`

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
  - `shc_cache` (struct, line 31)
  - `shc_probe` (struct, line 41)
  - `shc_probe_match` (function, line 49) `static int shc_probe_match(void *ctx, const struct css_sel *sel)`
  - `shc_queries_free` (function, line 69) `static void shc_queries_free(shc_query *q, size_t n)`
  - `shc_dup` (function, line 74) `static char *shc_dup(const char *src, size_t len)`
  - `shc_sheet_destroy` (function, line 83) `static void shc_sheet_destroy(shc_sheet *s)`
  - `shc_new` (function, line 92) `shc_cache *shc_new(size_t max_text_bytes)`
  - `shc_release` (function, line 99) `void shc_release(shc_sheet *s)`
  - `shc_free` (function, line 104) `void shc_free(shc_cache *c)`
  - `shc_css` (function, line 110) `const css_sheet *shc_css(const shc_sheet *s)`
  - `shc_current` (function, line 114) `const css_sheet *shc_current(const shc_cache *c)`
  - `shc_current_text` (function, line 118) `const char *shc_current_text(const shc_cache *c, size_t *len)`
  - `shc_stats_get` (function, line 124) `void shc_stats_get(const shc_cache *c, shc_stats *out)`
  - `shc_key_matches` (function, line 130) `static int shc_key_matches(const shc_sheet *s, const shc_key *k)`
  - `shc_key_store` (function, line 152) `static int shc_key_store(shc_sheet *s, const shc_key *k)`
  - `shc_set_clock` (function, line 176) `void shc_set_clock(shc_cache *c, uint64_t (*now_us)(void))`
  - `shc_acquire` (function, line 180) `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)`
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


Next: [KB_src_p18.md](KB_src_p18.md)
