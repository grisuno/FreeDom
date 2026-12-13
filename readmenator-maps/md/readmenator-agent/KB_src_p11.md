# Subsystem: src (page 11 of 13)
Previous: [KB_src_p10.md](KB_src_p10.md)

## src/secure_fetch.c
- Doc: tls_capture: Snapshot of the negotiated TLS state. curl exposes the live SSL* only while a...
- Layer: utility
- Language: c
- Symbols:
  - `body_sink` (struct, line 514)
  - `tls_capture` (struct, line 527)
  - `fetch_ctx` (struct, line 539)
  - `sf_ws` (struct, line 1495)
  - `sf_rcache_entry` (struct, line 1321)
  - `sink` (type_alias, line 538) `typedef struct fetch_ctx { body_sink sink;`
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
  - `header_value_clean` (function, line 269) `static int header_value_clean(const char *s)`
  - `sf_user_agent_or_default` (function, line 275) `const char *sf_user_agent_or_default(const char *ua)`
  - `sf_accept_language_or_default` (function, line 279) `const char *sf_accept_language_or_default(const char *lang)`
  - `sf_impersonate_kex_groups` (function, line 283) `const char *sf_impersonate_kex_groups(void)`
  - `sf_impersonate_tls13_ciphers` (function, line 284) `const char *sf_impersonate_tls13_ciphers(void)`
  - `sf_validate_url` (function, line 288) `sf_status sf_validate_url(const char *url)`
  - `sf_url_is_http` (function, line 296) `static int sf_url_is_http(const char *url)`
  - `sf_check_tls_version` (function, line 308) `sf_status sf_check_tls_version(const char *negotiated_version)`
  - `sf_check_group_is_pq` (function, line 313) `sf_status sf_check_group_is_pq(const char *negotiated_group)`
  - `sf_check_chain_policy` (function, line 322) `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
  - `sf_enforce_policy` (function, line 332) `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
  - `copy_checked` (function, line 363) `static int copy_checked(char *dst, size_t dstsz, const char *src)`
  - `sf_is_redirect_code` (function, line 372) `int sf_is_redirect_code(long http_code)`
  - `sf_document_url` (function, line 379) `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
  - `sf_header_value` (function, line 392) `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
  - `sf_parse_location_header` (function, line 414) `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
  - `sf_resolve_redirect` (function, line 432) `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
  - `sf_ci_prefix` (function, line 444) `static int sf_ci_prefix(const char *s, const char *p)`
  - `sf_response_free` (function, line 484) `void sf_response_free(sf_response *resp)`
  - `copy_bounded` (function, line 569) `static void copy_bounded(char *dst, size_t dstsz, const char *src)`
  - `get_negotiated_group_name` (function, line 580) `static const char *get_negotiated_group_name(SSL *ssl)`
  - `tls_capture_try` (function, line 613) `static void tls_capture_try(tls_capture *cap)`
  - `tls_capture_from_ssl` (function, line 623) `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)`
  - `header_cb` (function, line 649) `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)`
  - `write_cb` (function, line 706) `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)`
  - `name_is_pq_sig` (function, line 738) `static int name_is_pq_sig(int pknid)`
  - `inspect_chain` (function, line 748) `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)`
  - `refused` (function, line 806) `* a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, cons...`
  - `sf_guard_opensocket` (function, line 833) `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                   ...`
  - `sf_guard_prereq` (function, line 860) `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
           ...`
  - `add_header` (function, line 933) `static int add_header(struct curl_slist **h, const char *line)`
  - `sf_accept_encoding` (function, line 941) `static const char *sf_accept_encoding(void)`
  - `add_header_kv` (function, line 947) `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)`
  - `sf_add_request_meta` (function, line 956) `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...`
  - `sf_setup_handle` (function, line 987) `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...`
  - `redirect` (function, line 1069) `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
  - `sf_perform` (function, line 1126) `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...`
  - `sf_get` (function, line 1298) `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
  - `sf_post` (function, line 1302) `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
  - `sf_rcache_clear` (function, line 1332) `void sf_rcache_clear(void)`
  - `sf_rcache_set_backing` (function, line 1343) `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
  - `rcache_put_ram` (function, line 1351) `static int rcache_put_ram(const char *from, const char *to, time_t now)`
  - `sf_rcache_put` (function, line 1370) `int sf_rcache_put(const char *from, const char *to, time_t now)`
  - `sf_rcache_get` (function, line 1380) `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
  - `sf_get_follow` (function, line 1409) `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
  - `ws_ssl_info_cb` (function, line 1481) `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)`
  - `ws_ssl_ctx_cb` (function, line 1488) `static CURLcode ws_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)`
  - `sf_ws_url_check` (function, line 1502) `sf_status sf_ws_url_check(const char *url)`
  - `ws_free` (function, line 1514) `static void ws_free(sf_ws *ws)`
  - `sf_ws_open` (function, line 1523) `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
  - `sf_ws_send` (function, line 1578) `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
  - `sf_ws_recv` (function, line 1601) `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
  - `sf_ws_fd` (function, line 1623) `int sf_ws_fd(const sf_ws *ws)`
  - `sf_ws_close` (function, line 1630) `void sf_ws_close(sf_ws *ws)`
  - `sf_may_resend` (function, line 1641) `int sf_may_resend(int idempotent, int request_sent)`
  - `sf_fallback_policy` (function, line 1645) `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
  - `sf_downgrade_of` (function, line 1666) `static int sf_downgrade_of(sf_policy p)`
  - `sf_attempt_get` (function, line 1675) `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
  - `sf_attempt_post` (function, line 1681) `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `sf_navigable` (function, line 1686) `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
           ...`
  - `sf_get_follow_navigable` (function, line 1708) `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
  - `sf_post_navigable` (function, line 1713) `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`
  - `module` (function, line 437) `* pure url module (DRY);`
  - `progress` (function, line 523) `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
  - `database` (function, line 584) `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
  - `group` (function, line 598) `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
  - `this` (function, line 630) `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `SF_GUARD_HOST_MAX` (macro, line 537) `#define SF_GUARD_HOST_MAX`
  - `SF_RCACHE_SLOTS` (macro, line 1318) `#define SF_RCACHE_SLOTS`
  - `SF_RCACHE_TTL_S` (macro, line 1319) `#define SF_RCACHE_TTL_S`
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
  - `shc_cache` (struct, line 31)
  - `shc_probe` (struct, line 40)
  - `shc_probe_match` (function, line 48) `static int shc_probe_match(void *ctx, const struct css_sel *sel)`
  - `shc_queries_free` (function, line 68) `static void shc_queries_free(shc_query *q, size_t n)`
  - `shc_dup` (function, line 73) `static char *shc_dup(const char *src, size_t len)`
  - `shc_sheet_destroy` (function, line 82) `static void shc_sheet_destroy(shc_sheet *s)`
  - `shc_new` (function, line 91) `shc_cache *shc_new(size_t max_text_bytes)`
  - `shc_release` (function, line 98) `void shc_release(shc_sheet *s)`
  - `shc_free` (function, line 103) `void shc_free(shc_cache *c)`
  - `shc_css` (function, line 109) `const css_sheet *shc_css(const shc_sheet *s)`
  - `shc_stats_get` (function, line 113) `void shc_stats_get(const shc_cache *c, shc_stats *out)`
  - `shc_key_matches` (function, line 119) `static int shc_key_matches(const shc_sheet *s, const shc_key *k)`
  - `shc_key_store` (function, line 141) `static int shc_key_store(shc_sheet *s, const shc_key *k)`
  - `shc_acquire` (function, line 165) `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)`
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

## src/style_set.c
- Doc: has_layer: #include <stdlib.h> #include <string.h> static uint64_t fnv1a(const char *s, size_t...
- Layer: utility
- Language: c
- Symbols:
  - `fnv1a` (function, line 7) `static uint64_t fnv1a(const char *s, size_t n)`
  - `lower_ascii` (function, line 13) `static int lower_ascii(int c)`
  - `has_layer` (function, line 18) `static int has_layer(const char *s, size_t n)`
  - `sts_keep_mask` (function, line 30) `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)`
- Depends on: `include/style_set.h`

## src/subreq_batch.c
- Doc: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- Layer: utility
- Language: c
- Symbols:
  - `sqb_job` (struct, line 11)
  - `sqb` (struct, line 24)
  - `dup_n` (function, line 38) `static char *dup_n(const char *s, size_t n)`
  - `res_clear` (function, line 47) `static void res_clear(sqb_res *r)`
  - `job_free` (function, line 52) `static void job_free(sqb_job *j)`
  - `batch_destroy` (function, line 59) `static void batch_destroy(sqb *b)`
  - `job_main` (function, line 66) `static void *job_main(void *arg)`
  - `sqb_new` (function, line 99) `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)`
  - `sqb_new_owned` (function, line 103) `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))`
  - `sqb_submit` (function, line 129) `int sqb_submit(sqb *b, int refused, const sqb_req *req)`
  - `sqb_count` (function, line 159) `size_t sqb_count(const sqb *b)`
  - `sqb_wait_all` (function, line 161) `void sqb_wait_all(sqb *b)`
  - `all_done_locked` (function, line 169) `static int all_done_locked(const sqb *b)`
  - `sqb_wait_ready` (function, line 174) `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)`
  - `sqb_remove` (function, line 196) `void sqb_remove(sqb *b, const size_t *idx, size_t k)`
  - `sqb_result` (function, line 218) `const sqb_res *sqb_result(const sqb *b, size_t i)`
  - `sqb_reset` (function, line 222) `void sqb_reset(sqb *b)`
  - `sqb_abandon` (function, line 229) `void sqb_abandon(sqb *b)`
  - `sqb_free` (function, line 252) `void sqb_free(sqb *b)`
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

## src/svg_render.c
- Doc: svg_render — inline <svg> markup -> a bounded list of geometric shapes.
- Layer: presentation
- Language: c
- Symbols:
  - `sv_attr` (struct, line 93)
  - `sv_ctx` (struct, line 153)
  - `sv_rule` (struct, line 318)
  - `sv_sheet` (struct, line 326)
  - `stroke` (type_alias, line 153) `typedef struct sv_ctx { int fill, stroke;`
  - `r` (type_alias, line 325) `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];`
  - `sv_is_space` (function, line 23) `static int sv_is_space(char c)`
  - `sv_is_digit` (function, line 27) `static int sv_is_digit(char c)`
  - `sv_lower` (function, line 29) `static char sv_lower(char c)`
  - `sv_span_eq` (function, line 34) `static int sv_span_eq(const char *s, size_t n, const char *lit)`
  - `sv_sep` (function, line 84) `static void sv_sep(const char *s, size_t n, size_t *i)`
  - `sv_attr_get` (function, line 101) `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)`
  - `sv_attr_num` (function, line 110) `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)`
  - `sv_mat_identity` (function, line 163) `static void sv_mat_identity(double *m)`
  - `sv_mat_mul` (function, line 168) `static void sv_mat_mul(const double *a, const double *b, double *out)`
  - `sv_parse_transform` (function, line 181) `static void sv_parse_transform(const char *s, size_t n, double *m)`
  - `sv_style_next` (function, line 240) `static int sv_style_next(const char *s, size_t n, size_t *i,
                         const char ...`
  - `sv_apply_prop` (function, line 266) `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,
                          const...`
  - `sv_ident_ch` (function, line 331) `static int sv_ident_ch(char c)`
  - `sv_rule_selector` (function, line 337) `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)`
  - `sv_sheet_parse` (function, line 361) `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)`
  - `sv_sheet_collect` (function, line 404) `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)`
  - `sv_has_token` (function, line 421) `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)`
  - `sv_rule_matches` (function, line 432) `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,
                       ...`
  - `sv_apply_decls` (function, line 452) `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)`
  - `sv_ctx_from_attrs` (function, line 464) `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,
                       ...`
  - `sv_new_shape` (function, line 489) `static sv_shape *sv_new_shape(sv_image *im, int kind, const sv_ctx *ctx)`
  - `sv_parse_points` (function, line 508) `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_new_seg` (function, line 528) `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)`
  - `sv_seg_move` (function, line 536) `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_line` (function, line 543) `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_cubic` (function, line 550) `static int sv_seg_cubic(sv_image *im, sv_shape *sh,
                        double x1, double y1,...`
  - `sv_arc_to_cubics` (function, line 564) `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,
                            double x0, do...`
  - `sv_flag` (function, line 642) `static int sv_flag(const char *s, size_t n, size_t *i, double *out)`
  - `sv_parse_path` (function, line 653) `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_is_dropped_element` (function, line 811) `static int sv_is_dropped_element(const char *name, size_t n)`
  - `sv_scan_attrs` (function, line 823) `static void sv_scan_attrs(const char *s, size_t n, size_t *i,
                          sv_attr *...`
  - `sv_skip_subtree` (function, line 869) `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)`
  - `sv_collect_text` (function, line 901) `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)`
  - `sv_fit` (function, line 919) `void sv_fit(const sv_image *img, double dw, double dh,
            double *scale, double *off_x, ...`
  - `sv_parse` (function, line 939) `sv_status sv_parse(const char *markup, size_t len, sv_image *out)`
  - `sv_parse_ex` (function, line 943) `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)`
  - `id` (function, line 312) `* one optional class and one optional id (comma lists split);`
  - `point` (function, line 732) `* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');`
  - `SV_MAX_ATTRS` (macro, line 98) `#define SV_MAX_ATTRS`
  - `SV_MAX_RULES` (macro, line 316) `#define SV_MAX_RULES`
- Depends on: `include/css_color.h`, `include/svg_render.h`

## src/tab.c
- Doc: tab_write_full: The buffered pipe I/O of the tab protocol.
- Layer: utility
- Language: c
- Symbols:
  - `tab_wflush` (function, line 18) `int tab_wflush(void)`
  - `tab_write_full` (function, line 29) `int tab_write_full(int fd, const void *buf, size_t n)`
  - `tab_read_full` (function, line 41) `int tab_read_full(int fd, void *buf, size_t n)`
  - `clip_pm_ok` (function, line 69) `static int clip_pm_ok(int32_t v)`
  - `rad_len_ok` (function, line 75) `static int rad_len_ok(int32_t v, int dflt)`
  - `parse_worker_fd` (function, line 85) `static int parse_worker_fd(const char *s, int *out)`
  - `tab_parse_worker_args` (function, line 97) `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
  - `tab_worker_dispatch` (function, line 107) `void tab_worker_dispatch(int argc, char **argv)`
  - `ignore_sigpipe` (function, line 117) `void ignore_sigpipe(void)`
  - `tab_refresh_alive` (function, line 124) `void tab_refresh_alive(tab *t)`
  - `read_field` (function, line 143) `int read_field(int fd, char **out, size_t *out_len)`
  - `read_view` (function, line 156) `int read_view(int fd, pv_view **out)`
  - `read_view_raw` (function, line 164) `static int read_view_raw(int fd, pv_view **out)`
  - `read_console` (function, line 747) `int read_console(int fd, fb_buffer *out)`
  - `write_op` (function, line 785) `int write_op(tab *t, uint8_t op)`
  - `send_request` (function, line 792) `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)`
  - `io_failure` (function, line 802) `tab_status io_failure(tab *t)`
  - `lifeline_forked` (function, line 812) `static void lifeline_forked(void)`
  - `lifeline_open` (function, line 816) `static void lifeline_open(void)`
  - `lifeline_hold` (function, line 830) `static void lifeline_hold(void)`
  - `exec_worker_child` (function, line 845) `static void exec_worker_child(int rfd, int wfd)`
  - `spawn_worker` (function, line 872) `static tab_status spawn_worker(tab_spawned *sp)`
  - `reap_spawned` (function, line 903) `static void reap_spawned(const tab_spawned *sp, int kill_it)`
  - `adopt_worker` (function, line 912) `static tab_status adopt_worker(const tab_spawned *sp, tab **out)`
  - `tab_prewarm` (function, line 934) `void tab_prewarm(void)`
  - `tab_prewarmed` (function, line 940) `int tab_prewarmed(void)`
  - `tab_prewarmed_pid` (function, line 947) `int tab_prewarmed_pid(void)`
  - `tab_shutdown_spare` (function, line 954) `void tab_shutdown_spare(void)`
  - `tab_open` (function, line 963) `tab_status tab_open(tab **out)`
  - `tab_set_live_frames` (function, line 986) `void tab_set_live_frames(tab *t, int on)`
  - `tab_set_webgl` (function, line 988) `int tab_set_webgl(tab *t, int on, const char *exe)`
  - `tab_set_media_decoder` (function, line 1007) `void tab_set_media_decoder(tab *t, tab_media_fn fn)`
  - `tab_set_fetcher` (function, line 1011) `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
  - `tab_retire_batch` (function, line 1017) `void tab_retire_batch(tab *t)`
  - `tab_set_async_fetcher` (function, line 1028) `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_css_sink` (function, line 1036) `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
  - `tab_set_op_net_budget_ms` (function, line 1042) `void tab_set_op_net_budget_ms(tab *t, int ms)`
  - `tab_set_net_allowed` (function, line 1046) `void tab_set_net_allowed(tab *t, int allowed)`
  - `tab_set_lazy_ticks` (function, line 1051) `void tab_set_lazy_ticks(tab *t, int on)`
  - `tab_page_keep_view` (function, line 1056) `void tab_page_keep_view(tab_page *prev, tab_page *next)`
  - `tab_set_css_allowed` (function, line 1067) `void tab_set_css_allowed(tab *t, int allowed)`
  - `tab_last_subreq_stats` (function, line 1072) `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
  - `tab_set_identity` (function, line 1077) `void tab_set_identity(tab *t, const char *serialized)`
  - `tab_set_has_opener` (function, line 1085) `void tab_set_has_opener(tab *t, int on)`
  - `tab_set_frame_id` (function, line 1089) `void tab_set_frame_id(tab *t, int id)`
  - `tab_set_frame_names` (function, line 1094) `void tab_set_frame_names(tab *t, const char *names)`
  - `tab_set_viewport_w` (function, line 1100) `void tab_set_viewport_w(tab *t, int px)`
  - `tab_set_viewport` (function, line 1105) `void tab_set_viewport(tab *t, int w, int h)`
  - `tab_set_cookies` (function, line 1109) `void tab_set_cookies(tab *t, const char *cookies)`
  - `tab_subreq_permitted` (function, line 1115) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
  - `tab_report_response_headers` (function, line 1129) `void tab_report_response_headers(const char *lines)`
  - `tab_report_final_url` (function, line 1143) `void tab_report_final_url(const char *url)`
  - `tab_take_final_url` (function, line 1148) `char *tab_take_final_url(void)`
  - `tab_inflight_request_headers` (function, line 1154) `const char *tab_inflight_request_headers(void)`
  - `tab_write_reply` (function, line 1160) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...`
  - `tab_fetch_one` (function, line 1206) `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...`
  - `tab_read_subreq_fields` (function, line 1214) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...`
  - `tab_op_budget_us` (function, line 1225) `int64_t tab_op_budget_us(const tab *t)`
  - `tab_note_css_served` (function, line 1229) `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
  - `tab_serve_subreq` (function, line 1245) `int tab_serve_subreq(tab *t, int net_granted, int css_granted)`
  - `tab_net_fn_free` (function, line 1274) `void tab_net_fn_free(void *p)`
  - `tab_batch_fill` (function, line 1281) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`
  - `tests` (function, line 239) `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
  - `layout` (function, line 353) `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
  - `column` (function, line 364) `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
  - `fn` (function, line 1197) `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
- Depends on: `include/gpu_proc.h`, `src/tab_internal.h`

## src/tab_child.c
- Doc: child_cq_width: pv_cq_src.width: the element's laid-out border-box width from the last geometry...
- Layer: utility
- Language: c
- Symbols:
  - `child_cq_width` (function, line 16) `static int child_cq_width(void *ctx, dom_node_id node)`
  - `child_cq` (function, line 30) `pv_cq_src *child_cq(child_state *cs)`
  - `child_sheets` (function, line 56) `shc_cache *child_sheets(child_state *cs)`
  - `child_reset_page` (function, line 61) `void child_reset_page(child_state *cs)`
  - `sig_mix` (function, line 83) `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
  - `computed_signature` (function, line 91) `static uint64_t computed_signature(dom_index *idx)`
  - `child_computed_style` (function, line 134) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...`
  - `net_reply_free` (function, line 195) `static void net_reply_free(net_reply *r)`
  - `child_write_subreq` (function, line 198) `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...`
  - `child_read_reply` (function, line 223) `static int child_read_reply(child_state *cs, net_reply *out)`
  - `child_fetch` (function, line 251) `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
  - `fd_read_io` (function, line 266) `static int fd_read_io(void *c, void *buf, size_t n)`
  - `fd_write_io` (function, line 267) `int fd_write_io(void *c, void *buf, size_t n)`
  - `child_media_frames` (function, line 272) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)`
  - `child_fetch_async` (function, line 311) `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...`
  - `child_net_drain` (function, line 327) `void child_net_drain(child_state *cs, int settle_ms)`
  - `child_start_parser_async` (function, line 371) `int child_start_parser_async(child_state *cs, const char *src)`
  - `prof_now_ms` (function, line 406) `double prof_now_ms(void)`
  - `prof_on` (function, line 411) `int prof_on(void)`
  - `prof_lap` (function, line 416) `void prof_lap(const char *what, double *t0)`
  - `run_js` (function, line 427) `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
  - `child_load` (function, line 454) `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
  - `write_field` (function, line 561) `static int write_field(int fd, const char *s)`
  - `write_view` (function, line 567) `int write_view(int wfd, const pv_view *v)`
  - `write_view_raw` (function, line 578) `static int write_view_raw(int wfd, const pv_view *v)`
  - `FB_MAX_FILE_BYTES` (function, line 1030) `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
  - `budget_remaining_ms` (function, line 1060) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)`
  - `ctype_is_javascript` (function, line 1074) `int ctype_is_javascript(const char *ctype)`
  - `ctype_is_css` (function, line 1083) `int ctype_is_css(const char *ctype)`
  - `log_external_skip` (function, line 1091) `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...`
  - `run` (function, line 1104) `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`
  - `buffer` (function, line 523) `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `src/tab_internal.h`


Next: [KB_src_p12.md](KB_src_p12.md)
