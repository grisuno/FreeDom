# Subsystem: src (page 13 of 16)
Previous: [KB_src_p12.md](KB_src_p12.md)

## src/secure_fetch.c
- Doc: tls_capture: Snapshot of the negotiated TLS state. curl exposes the live SSL* only while a...
- Layer: utility
- Language: c
- Symbols:
  - `body_sink` (struct, line 509)
  - `tls_capture` (struct, line 522)
  - `fetch_ctx` (struct, line 534)
  - `sf_ws` (struct, line 1537)
  - `sf_rcache_entry` (struct, line 1369)
  - `sink` (type_alias, line 533) `typedef struct fetch_ctx { body_sink sink;`
  - `ci_starts_with` (function, line 51) `static int ci_starts_with(const char *haystack, const char *prefix)`
  - `ci_index` (function, line 63) `static long ci_index(const char *haystack, const char *needle)`
  - `sf_share_lock` (function, line 79) `static void sf_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
  - `sf_share_unlock` (function, line 85) `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
  - `sf_global_init` (function, line 92) `void sf_global_init(void)`
  - `sf_cookie_line_matches` (function, line 113) `int sf_cookie_line_matches(const char *line, const char *host, const char *path,
                ...`
  - `sf_url_host_path` (function, line 168) `static int sf_url_host_path(const char *url, char *host, size_t hostsz,
                         ...`
  - `sf_cookie_header_for` (function, line 183) `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)`
  - `sf_cookie_put` (function, line 212) `void sf_cookie_put(const char *url, const char *namevalue)`
  - `sf_config_default` (function, line 233) `sf_config sf_config_default(void)`
  - `header_value_clean` (function, line 264) `static int header_value_clean(const char *s)`
  - `sf_user_agent_or_default` (function, line 270) `const char *sf_user_agent_or_default(const char *ua)`
  - `sf_accept_language_or_default` (function, line 274) `const char *sf_accept_language_or_default(const char *lang)`
  - `sf_impersonate_kex_groups` (function, line 278) `const char *sf_impersonate_kex_groups(void)`
  - `sf_impersonate_tls13_ciphers` (function, line 279) `const char *sf_impersonate_tls13_ciphers(void)`
  - `sf_validate_url` (function, line 283) `sf_status sf_validate_url(const char *url)`
  - `sf_url_is_http` (function, line 291) `static int sf_url_is_http(const char *url)`
  - `sf_check_tls_version` (function, line 303) `sf_status sf_check_tls_version(const char *negotiated_version)`
  - `sf_check_group_is_pq` (function, line 308) `sf_status sf_check_group_is_pq(const char *negotiated_group)`
  - `sf_check_chain_policy` (function, line 317) `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
  - `sf_enforce_policy` (function, line 327) `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
  - `copy_checked` (function, line 358) `static int copy_checked(char *dst, size_t dstsz, const char *src)`
  - `sf_is_redirect_code` (function, line 367) `int sf_is_redirect_code(long http_code)`
  - `sf_document_url` (function, line 374) `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
  - `sf_header_value` (function, line 387) `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
  - `sf_parse_location_header` (function, line 409) `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
  - `sf_resolve_redirect` (function, line 427) `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
  - `sf_ci_prefix` (function, line 439) `static int sf_ci_prefix(const char *s, const char *p)`
  - `sf_response_free` (function, line 479) `void sf_response_free(sf_response *resp)`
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
  - `sf_trace_headers` (function, line 981) `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)`
  - `sf_ssl_ctx_cb` (function, line 993) `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)`
  - `sf_setup_handle` (function, line 1011) `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...`
  - `redirect` (function, line 1096) `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
  - `sf_perform_once` (function, line 1153) `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `sf_perform` (function, line 1337) `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...`
  - `sf_get` (function, line 1346) `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
  - `sf_post` (function, line 1350) `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
  - `sf_rcache_clear` (function, line 1380) `void sf_rcache_clear(void)`
  - `sf_rcache_set_backing` (function, line 1391) `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
  - `rcache_put_ram` (function, line 1399) `static int rcache_put_ram(const char *from, const char *to, time_t now)`
  - `sf_rcache_put` (function, line 1418) `int sf_rcache_put(const char *from, const char *to, time_t now)`
  - `sf_rcache_get` (function, line 1428) `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
  - `sf_get_follow` (function, line 1457) `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
  - `ws_ssl_info_cb` (function, line 1529) `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)`
  - `sf_ws_url_check` (function, line 1544) `sf_status sf_ws_url_check(const char *url)`
  - `ws_free` (function, line 1556) `static void ws_free(sf_ws *ws)`
  - `sf_ws_open` (function, line 1565) `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
  - `sf_ws_send` (function, line 1624) `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
  - `sf_ws_recv` (function, line 1647) `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
  - `sf_ws_fd` (function, line 1669) `int sf_ws_fd(const sf_ws *ws)`
  - `sf_ws_close` (function, line 1676) `void sf_ws_close(sf_ws *ws)`
  - `sf_may_resend` (function, line 1687) `int sf_may_resend(int idempotent, int request_sent)`
  - `sf_fallback_policy` (function, line 1691) `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
  - `sf_downgrade_of` (function, line 1712) `static int sf_downgrade_of(sf_policy p)`
  - `sf_attempt_get` (function, line 1721) `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
  - `sf_attempt_post` (function, line 1727) `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `sf_navigable` (function, line 1732) `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
           ...`
  - `sf_get_follow_navigable` (function, line 1754) `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
  - `sf_post_navigable` (function, line 1759) `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`
  - `module` (function, line 432) `* pure url module (DRY);`
  - `progress` (function, line 518) `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
  - `database` (function, line 584) `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
  - `group` (function, line 598) `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
  - `this` (function, line 630) `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
  - `list` (function, line 1047) `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...`
  - `configuration` (function, line 1242) `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `SF_GUARD_HOST_MAX` (macro, line 532) `#define SF_GUARD_HOST_MAX`
  - `SF_RCACHE_SLOTS` (macro, line 1366) `#define SF_RCACHE_SLOTS`
  - `SF_RCACHE_TTL_S` (macro, line 1367) `#define SF_RCACHE_TTL_S`
- Depends on: `include/anti_fp.h`, `include/net_guard.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`, `include/wire_tls.h`, `include/xfer_loop.h`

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

## src/settings_page.c
- Doc: flow: match(b, text); b->y += h; } static void shortcut(builder *b, const char *keys, const char...
- Layer: presentation
- Language: c
- Symbols:
  - `cat_info` (struct, line 30)
  - `builder` (struct, line 97)
  - `flow` (struct, line 227)
  - `x` (type_alias, line 227) `typedef struct flow { double x;`
  - `stp_cat_name` (function, line 44) `const char *stp_cat_name(stp_cat c)`
  - `stp_cat_title` (function, line 48) `const char *stp_cat_title(stp_cat c)`
  - `stp_list_file` (function, line 52) `const char *stp_list_file(stp_list l)`
  - `stp_cat_from_query` (function, line 56) `stp_cat stp_cat_from_query(const char *query)`
  - `stp_line_h` (function, line 68) `double stp_line_h(stp_font f)`
  - `stp_wrap` (function, line 77) `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len)`
  - `add` (function, line 113) `static stp_item *add(builder *b, stp_kind k, stp_act act, int arg, stp_rect r)`
  - `fold` (function, line 127) `static char fold(char c)`
  - `match` (function, line 129) `static void match(builder *b, const char *text)`
  - `height_of` (function, line 138) `static double height_of(const builder *b, const char *s, double w, stp_font f)`
  - `text_row` (function, line 148) `static void text_row(builder *b, stp_kind k, stp_font f, const char *text)`
  - `open_group` (function, line 158) `static void open_group(builder *b, const char *title, const char *hint)`
  - `close_group` (function, line 177) `static void close_group(builder *b)`
  - `choice` (function, line 193) `static void choice(builder *b, stp_kind k, stp_act act, int arg, int on, const char *label, const...`
  - `opt` (function, line 204) `static void opt(builder *b, stp_opt o, const char *label, const char *sub)`
  - `fact` (function, line 208) `static void fact(builder *b, const char *text)`
  - `shortcut` (function, line 217) `static void shortcut(builder *b, const char *keys, const char *what)`
  - `flow_open` (function, line 229) `static flow flow_open(builder *b)`
  - `flow_put` (function, line 234) `static stp_item *flow_put(builder *b, flow *f, stp_kind k, stp_act act, int arg, double w, const ...`
  - `flow_close` (function, line 245) `static void flow_close(builder *b)`
  - `button` (function, line 247) `static stp_item *button(builder *b, flow *f, stp_act act, int arg, const char *label)`
  - `field` (function, line 252) `static void field(builder *b, stp_field id, const char *label, const char *placeholder)`
  - `cat_general` (function, line 263) `static void cat_general(builder *b)`
  - `cat_sites` (function, line 298) `static void cat_sites(builder *b)`
  - `cat_privacy` (function, line 348) `static void cat_privacy(builder *b)`
  - `cat_network` (function, line 377) `static void cat_network(builder *b)`
  - `cat_identity` (function, line 391) `static void cat_identity(builder *b)`
  - `cat_extensions` (function, line 414) `static void cat_extensions(builder *b)`
  - `cat_about` (function, line 434) `static void cat_about(builder *b)`
  - `build_cat` (function, line 459) `static void build_cat(builder *b, stp_cat c)`
  - `sane` (function, line 473) `static double sane(double v)`
  - `stp_build` (function, line 475) `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout ...`
  - `stp_hit` (function, line 522) `const stp_item *stp_hit(const stp_layout *l, double x, double y)`
  - `stp_step` (function, line 533) `int stp_step(const stp_layout *l, int from, int dir)`
  - `stp_find` (function, line 544) `int stp_find(const stp_layout *l, stp_act act, int arg)`
  - `PAD_PAGE` (macro, line 14) `#define PAD_PAGE`
  - `PAD_CARD` (macro, line 15) `#define PAD_CARD`
  - `PAD_CARD_Y` (macro, line 16) `#define PAD_CARD_Y`
  - `GAP_CARD` (macro, line 17) `#define GAP_CARD`
  - `ROW_PAD` (macro, line 18) `#define ROW_PAD`
  - `SWITCH_W` (macro, line 19) `#define SWITCH_W`
  - `RADIO_IND` (macro, line 20) `#define RADIO_IND`
  - `CTL_H` (macro, line 21) `#define CTL_H`
  - `CTL_GAP` (macro, line 22) `#define CTL_GAP`
  - `CTL_PAD` (macro, line 23) `#define CTL_PAD`
  - `HOST_H` (macro, line 24) `#define HOST_H`
  - `NAV_H` (macro, line 25) `#define NAV_H`
  - `NAV_PAD` (macro, line 26) `#define NAV_PAD`
  - `SEARCH_TOP` (macro, line 27) `#define SEARCH_TOP`
  - `MAX_SIZE` (macro, line 28) `#define MAX_SIZE`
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
  - `shc_probe` (struct, line 40)
  - `shc_probe_match` (function, line 48) `static int shc_probe_match(void *ctx, const struct css_sel *sel)`
  - `shc_queries_free` (function, line 68) `static void shc_queries_free(shc_query *q, size_t n)`
  - `shc_dup` (function, line 73) `static char *shc_dup(const char *src, size_t len)`
  - `shc_sheet_destroy` (function, line 82) `static void shc_sheet_destroy(shc_sheet *s)`
  - `shc_new` (function, line 91) `shc_cache *shc_new(size_t max_text_bytes)`
  - `shc_release` (function, line 98) `void shc_release(shc_sheet *s)`
  - `shc_free` (function, line 103) `void shc_free(shc_cache *c)`
  - `shc_css` (function, line 109) `const css_sheet *shc_css(const shc_sheet *s)`
  - `shc_current` (function, line 113) `const css_sheet *shc_current(const shc_cache *c)`
  - `shc_stats_get` (function, line 117) `void shc_stats_get(const shc_cache *c, shc_stats *out)`
  - `shc_key_matches` (function, line 123) `static int shc_key_matches(const shc_sheet *s, const shc_key *k)`
  - `shc_key_store` (function, line 145) `static int shc_key_store(shc_sheet *s, const shc_key *k)`
  - `shc_acquire` (function, line 169) `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)`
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
  - `sqb_count` (function, line 160) `size_t sqb_count(const sqb *b)`
  - `sqb_wait_all` (function, line 162) `void sqb_wait_all(sqb *b)`
  - `all_done_locked` (function, line 170) `static int all_done_locked(const sqb *b)`
  - `sqb_wait_ready` (function, line 175) `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)`
  - `sqb_remove` (function, line 197) `void sqb_remove(sqb *b, const size_t *idx, size_t k)`
  - `sqb_result` (function, line 219) `const sqb_res *sqb_result(const sqb *b, size_t i)`
  - `sqb_reset` (function, line 223) `void sqb_reset(sqb *b)`
  - `sqb_abandon` (function, line 230) `void sqb_abandon(sqb *b)`
  - `sqb_free` (function, line 253) `void sqb_free(sqb *b)`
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
  - `svp_clip` (function, line 151) `static void svp_clip(cairo_t *cr, const sv_image *img, int k)`
  - `svp_set_gradient` (function, line 174) `static int svp_set_gradient(cairo_t *cr, const sv_grad *g, int current_rgb, double alpha)`
  - `svp_set_paint` (function, line 203) `static int svp_set_paint(cairo_t *cr, const sv_image *img, int grad, int packed, int current_rgb,...`
  - `svp_draw_image` (function, line 214) `static void svp_draw_image(cairo_t *cr, const sv_shape *sh, svp_image_fn image, void *ctx)`
  - `svp_draw_images` (function, line 229) `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h,
  ...`
- Depends on: `include/css_color.h`, `include/freedom_config.h`, `include/svg_paint.h`

## src/svg_raster.c
- Doc: svg_raster -- SVG served as an image, rasterized inside the confined worker. spec/svg_raster.md.
- Layer: utility
- Language: c
- Symbols:
  - `sr_images` (struct, line 53)
  - `sr_ws` (function, line 15) `static int sr_ws(uint8_t c)`
  - `sr_skip_past` (function, line 19) `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)`
  - `sr_sniff` (function, line 26) `int sr_sniff(const uint8_t *bytes, size_t len)`
  - `sr_image_drop` (function, line 61) `static void sr_image_drop(sr_images *c)`
  - `sr_image` (function, line 67) `static cairo_surface_t *sr_image(void *vctx, const sv_shape *sh)`
  - `sr_rasterize` (function, line 93) `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)`
- Depends on: `include/data_url.h`, `include/svg_paint.h`, `include/svg_raster.h`, `include/svg_render.h`

## src/svg_render.c
- Doc: svg_render — inline <svg> markup -> a bounded list of geometric shapes.
- Layer: presentation
- Language: c
- Symbols:
  - `sv_attr` (struct, line 95)
  - `sv_span` (struct, line 158)
  - `sv_ctx` (struct, line 184)
  - `sv_rule` (struct, line 358)
  - `sv_sheet` (struct, line 366)
  - `sv_id` (struct, line 547)
  - `sv_parser` (struct, line 551)
  - `sv_tag` (struct, line 1064)
  - `stroke` (type_alias, line 184) `typedef struct sv_ctx { int fill, stroke;`
  - `r` (type_alias, line 365) `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];`
  - `sv_is_space` (function, line 25) `static int sv_is_space(char c)`
  - `sv_is_digit` (function, line 29) `static int sv_is_digit(char c)`
  - `sv_lower` (function, line 31) `static char sv_lower(char c)`
  - `sv_span_eq` (function, line 36) `static int sv_span_eq(const char *s, size_t n, const char *lit)`
  - `sv_sep` (function, line 86) `static void sv_sep(const char *s, size_t n, size_t *i)`
  - `sv_attr_get` (function, line 103) `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)`
  - `sv_attr_num` (function, line 112) `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)`
  - `sv_paint` (function, line 137) `static int sv_paint(const char *v, size_t vlen, int dflt)`
  - `sv_url_ref` (function, line 161) `static sv_span sv_url_ref(const char *v, size_t n)`
  - `sv_mat_identity` (function, line 197) `static void sv_mat_identity(double *m)`
  - `sv_mat_mul` (function, line 202) `static void sv_mat_mul(const double *a, const double *b, double *out)`
  - `sv_parse_transform` (function, line 215) `static void sv_parse_transform(const char *s, size_t n, double *m)`
  - `sv_style_next` (function, line 274) `static int sv_style_next(const char *s, size_t n, size_t *i,
                         const char ...`
  - `sv_apply_prop` (function, line 300) `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,
                          const...`
  - `sv_ident_ch` (function, line 371) `static int sv_ident_ch(char c)`
  - `sv_rule_selector` (function, line 377) `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)`
  - `sv_sheet_parse` (function, line 401) `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)`
  - `sv_sheet_collect` (function, line 444) `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)`
  - `sv_has_token` (function, line 461) `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)`
  - `sv_rule_matches` (function, line 472) `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,
                       ...`
  - `sv_apply_decls` (function, line 492) `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)`
  - `sv_ctx_from_attrs` (function, line 504) `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,
                       ...`
  - `sv_ctx_from_inline_root` (function, line 533) `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)`
  - `sv_new_shape` (function, line 566) `static sv_shape *sv_new_shape(sv_parser *P, int kind, const sv_ctx *ctx)`
  - `sv_parse_points` (function, line 592) `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_new_seg` (function, line 612) `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)`
  - `sv_seg_move` (function, line 620) `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_line` (function, line 627) `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_cubic` (function, line 634) `static int sv_seg_cubic(sv_image *im, sv_shape *sh,
                        double x1, double y1,...`
  - `sv_arc_to_cubics` (function, line 648) `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,
                            double x0, do...`
  - `sv_flag` (function, line 726) `static int sv_flag(const char *s, size_t n, size_t *i, double *out)`
  - `sv_parse_path` (function, line 737) `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_scan_attrs` (function, line 905) `static void sv_scan_attrs(const char *s, size_t n, size_t *i,
                          sv_attr *...`
  - `sv_skip_subtree` (function, line 951) `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)`
  - `sv_collect_text` (function, line 983) `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)`
  - `sv_fit` (function, line 1001) `void sv_fit(const sv_image *img, double dw, double dh,
            double *scale, double *off_x, ...`
  - `sv_parse` (function, line 1025) `sv_status sv_parse(const char *markup, size_t len, sv_image *out)`
  - `sv_parse_ex` (function, line 1029) `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)`
  - `sv_viewbox` (function, line 1033) `static int sv_viewbox(const sv_attr *at, size_t nat, double v[4])`
  - `sv_index_ids` (function, line 1046) `static void sv_index_ids(sv_parser *P)`
  - `sv_read_tag` (function, line 1071) `static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t)`
  - `sv_find` (function, line 1082) `static int sv_find(sv_parser *P, sv_span ref, size_t *at, sv_tag *t)`
  - `sv_href` (function, line 1094) `static sv_span sv_href(const sv_tag *t)`
  - `sv_attr_len` (function, line 1102) `static double sv_attr_len(const sv_attr *at, size_t nat, const char *name, double dflt, double ref)`
  - `sv_vw` (function, line 1110) `static double sv_vw(const sv_image *im)`
  - `sv_vh` (function, line 1111) `static double sv_vh(const sv_image *im)`
  - `sv_stop_prop` (function, line 1113) `static void sv_stop_prop(sv_stop *st, const char *n, size_t nl, const char *v, size_t vl)`
  - `sv_stop_decls` (function, line 1126) `static void sv_stop_decls(sv_stop *st, const char *d, size_t dl)`
  - `sv_grad_stops` (function, line 1133) `static void sv_grad_stops(const sv_parser *P, const sv_tag *t, sv_grad *g)`
  - `sv_grad_read` (function, line 1162) `static void sv_grad_read(sv_parser *P, const sv_tag *t, sv_grad *g, int depth)`
  - `sv_grad_of` (function, line 1187) `static int sv_grad_of(sv_parser *P, sv_span ref)`
  - `sv_take_clip` (function, line 1220) `static void sv_take_clip(sv_parser *P, sv_ctx *ctx, int use_depth)`
  - `sv_use` (function, line 1251) `static void sv_use(sv_parser *P, const sv_tag *u, const sv_ctx *ctx, int use_depth)`
  - `sv_walk` (function, line 1263) `sv_walk(P, at, SV_WALK_ONE, (sv_span)`
  - `sv_walk` (function, line 1279) `static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,
         ...`
  - `sv_parse_root` (function, line 1480) `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,
    ...`
  - `sv_walk` (function, line 1516) `sv_walk(&P, 0, SV_WALK_ALL, (sv_span)`
  - `id` (function, line 352) `* one optional class and one optional id (comma lists split);`
  - `point` (function, line 816) `* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');`
  - `stack` (function, line 1286) `* be able to drive the C stack (spec 2, SV_MAX_DEPTH);`
  - `SV_MAX_ATTRS` (macro, line 100) `#define SV_MAX_ATTRS`
  - `SV_MAX_RULES` (macro, line 356) `#define SV_MAX_RULES`
- Depends on: `include/css_color.h`, `include/svg_render.h`


Next: [KB_src_p14.md](KB_src_p14.md)
