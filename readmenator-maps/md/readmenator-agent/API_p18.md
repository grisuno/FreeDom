# API (page 18 of 20)
Previous: [API_p17.md](API_p17.md)

## src/secure_fetch.c
Depends on: `include/anti_fp.h`, `include/net_guard.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`, `include/wire_tls.h`, `include/xfer_loop.h`
- `ci_starts_with` (function) `src/secure_fetch.c:51` `static int ci_starts_with(const char *haystack, const char *prefix)` -- /* --- small helpers (no libc locale dependence) --- static int ci_equal(const char *a, const char *b) { while (*a...
- `ci_index` (function) `src/secure_fetch.c:63` `static long ci_index(const char *haystack, const char *needle)` -- /* Case-insensitive: does haystack start with prefix? static int ci_starts_with(const char *haystack, const char...
- `sf_share_lock` (function) `src/secure_fetch.c:79` `static void sf_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
- `sf_share_unlock` (function) `src/secure_fetch.c:85` `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
- `sf_global_init` (function) `src/secure_fetch.c:92` `void sf_global_init(void)`
- `sf_cookie_line_matches` (function) `src/secure_fetch.c:113` `int sf_cookie_line_matches(const char *line, const char *host, const char *path,
                ...`
- `sf_url_host_path` (function) `src/secure_fetch.c:168` `static int sf_url_host_path(const char *url, char *host, size_t hostsz,
                         ...` -- Extracts host + path from a validated https url into caller buffers (path defaults * to "/").
- `sf_cookie_header_for` (function) `src/secure_fetch.c:183` `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)`
- `sf_cookie_put` (function) `src/secure_fetch.c:212` `void sf_cookie_put(const char *url, const char *namevalue)`
- `sf_config_default` (function) `src/secure_fetch.c:233` `sf_config sf_config_default(void)`
- `header_value_clean` (function) `src/secure_fetch.c:264` `static int header_value_clean(const char *s)` -- c.dest = RQM_DOCUMENT; c.nav_from = NULL; c.nav_scripted = 0; c.share_referrer = 0; c.progress_ctx = NULL...
- `sf_user_agent_or_default` (function) `src/secure_fetch.c:270` `const char *sf_user_agent_or_default(const char *ua)`
- `sf_accept_language_or_default` (function) `src/secure_fetch.c:274` `const char *sf_accept_language_or_default(const char *lang)`
- `sf_impersonate_kex_groups` (function) `src/secure_fetch.c:278` `const char *sf_impersonate_kex_groups(void)`
- `sf_impersonate_tls13_ciphers` (function) `src/secure_fetch.c:279` `const char *sf_impersonate_tls13_ciphers(void)`
- `sf_validate_url` (function) `src/secure_fetch.c:283` `sf_status sf_validate_url(const char *url)`
- `sf_url_is_http` (function) `src/secure_fetch.c:291` `static int sf_url_is_http(const char *url)` -- Nonzero iff url is "http://host..." (case-insensitive) with a non-empty host.
- `sf_check_tls_version` (function) `src/secure_fetch.c:303` `sf_status sf_check_tls_version(const char *negotiated_version)`
- `sf_check_group_is_pq` (function) `src/secure_fetch.c:308` `sf_status sf_check_group_is_pq(const char *negotiated_group)`
- `sf_check_chain_policy` (function) `src/secure_fetch.c:317` `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
- `sf_enforce_policy` (function) `src/secure_fetch.c:327` `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
- `copy_checked` (function) `src/secure_fetch.c:358` `static int copy_checked(char *dst, size_t dstsz, const char *src)`
- `sf_is_redirect_code` (function) `src/secure_fetch.c:367` `int sf_is_redirect_code(long http_code)`
- `sf_document_url` (function) `src/secure_fetch.c:374` `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
- `sf_header_value` (function) `src/secure_fetch.c:387` `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
- `sf_parse_location_header` (function) `src/secure_fetch.c:409` `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
- `sf_resolve_redirect` (function) `src/secure_fetch.c:427` `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
- `module` (function) `src/secure_fetch.c:432` `* pure url module (DRY);`
- `sf_ci_prefix` (function) `src/secure_fetch.c:439` `static int sf_ci_prefix(const char *s, const char *p)` -- Reference resolution + the https-only / no-downgrade policy live in the pure url module (DRY); a redirect is just a...
- `sf_response_free` (function) `src/secure_fetch.c:479` `void sf_response_free(sf_response *resp)`
- `progress` (function) `src/secure_fetch.c:518` `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
- `copy_bounded` (function) `src/secure_fetch.c:569` `static void copy_bounded(char *dst, size_t dstsz, const char *src)`
- `get_negotiated_group_name` (function) `src/secure_fetch.c:580` `static const char *get_negotiated_group_name(SSL *ssl)` -- static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len); static void...
- `database` (function) `src/secure_fetch.c:584` `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
- `group` (function) `src/secure_fetch.c:598` `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
- `tls_capture_try` (function) `src/secure_fetch.c:613` `static void tls_capture_try(tls_capture *cap)` -- nid = SSL_get_shared_group(ssl, 0); #endif if (nid == 0) { return NULL; /* There is no negotiated group (e.g., TLS...
- `tls_capture_from_ssl` (function) `src/secure_fetch.c:623` `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)` -- static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl); /* Idempotent: takes the TLS snapshot the first time...
- `this` (function) `src/secure_fetch.c:630` `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
- `header_cb` (function) `src/secure_fetch.c:649` `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` -- Fires for every HTTP response (status line + headers) even when there is no * body, so it is the reliable point to...
- `write_cb` (function) `src/secure_fetch.c:706` `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)`
- `name_is_pq_sig` (function) `src/secure_fetch.c:738` `static int name_is_pq_sig(int pknid)` -- if (grown == NULL) { sink->overflow = 2; /* OOM marker return 0; } sink->data = grown; sink->cap = newcap; }...
- `inspect_chain` (function) `src/secure_fetch.c:748` `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` -- Walks the verified chain into *info. sigbuf receives the leaf signature alg name. * Returns 0 on success, nonzero if...
- `refused` (function) `src/secure_fetch.c:806` `* a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, cons...`
- `sf_guard_opensocket` (function) `src/secure_fetch.c:833` `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                   ...` -- CURLOPT_OPENSOCKETFUNCTION: judged on the RESOLVED address before a socket exists, so a refused request sends...
- `sf_guard_prereq` (function) `src/secure_fetch.c:860` `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
           ...` -- CURLOPT_PREREQFUNCTION: the same decision on the peer of the connection actually used, which covers one REUSED from...
- `add_header` (function) `src/secure_fetch.c:933` `static int add_header(struct curl_slist **h, const char *line)` -- Appends one header line without losing the list on OOM (the plain "h = curl_slist_append(h, ...)" idiom dropped the...
- `sf_accept_encoding` (function) `src/secure_fetch.c:941` `static const char *sf_accept_encoding(void)` -- Appends one header line without losing the list on OOM (the plain "h = curl_slist_append(h, ...)" idiom dropped the...
- `add_header_kv` (function) `src/secure_fetch.c:947` `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)`
- `sf_add_request_meta` (function) `src/secure_fetch.c:956` `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...` -- What the request is for and who asks (spec/req_meta.md): Referer, Origin, Sec-Fetch-*, Priority. * A redirect hop...
- `sf_trace_headers` (function) `src/secure_fetch.c:981` `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)` -- if (rqm_origin(from, url, local->dest, method, local->share_referrer, val, sizeof val) && add_header_kv(hdrs...
- `sf_ssl_ctx_cb` (function) `src/secure_fetch.c:993` `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)` -- Every connection's SSL_CTX: Firefox's ClientHello, and for a WebSocket the TLS snapshot hook. * A profile OpenSSL...
- `sf_setup_handle` (function) `src/secure_fetch.c:1011` `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...` -- The ONE place a curl handle is configured for a request (spec/secure_fetch.md): URL, realm proxy, TLS floor + KE...
- `list` (function) `src/secure_fetch.c:1047` `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...`
- `redirect` (function) `src/secure_fetch.c:1096` `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
- `sf_perform_once` (function) `src/secure_fetch.c:1153` `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,
       ...` -- The shared request engine for sf_get and sf_post.
- `configuration` (function) `src/secure_fetch.c:1242` `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...`
- `sf_perform` (function) `src/secure_fetch.c:1337` `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...` -- A served delegated credential aborts the handshake (OpenSSL cannot verify one): try once more * without announcing it.
- `sf_get` (function) `src/secure_fetch.c:1346` `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
- `sf_post` (function) `src/secure_fetch.c:1350` `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
- `sf_rcache_clear` (function) `src/secure_fetch.c:1380` `void sf_rcache_clear(void)`
- `sf_rcache_set_backing` (function) `src/secure_fetch.c:1391` `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
- `rcache_put_ram` (function) `src/secure_fetch.c:1399` `static int rcache_put_ram(const char *from, const char *to, time_t now)`
- `sf_rcache_put` (function) `src/secure_fetch.c:1418` `int sf_rcache_put(const char *from, const char *to, time_t now)`
- `sf_rcache_get` (function) `src/secure_fetch.c:1428` `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
- `sf_get_follow` (function) `src/secure_fetch.c:1457` `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
- `ws_ssl_info_cb` (function) `src/secure_fetch.c:1529` `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)` -- An upgraded (CONNECT_ONLY) connection never runs the header callback that snapshots TLS for a fetch, and curl no...
- `sf_ws_url_check` (function) `src/secure_fetch.c:1544` `sf_status sf_ws_url_check(const char *url)`
- `ws_free` (function) `src/secure_fetch.c:1556` `static void ws_free(sf_ws *ws)`
- `sf_ws_open` (function) `src/secure_fetch.c:1565` `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
- `sf_ws_send` (function) `src/secure_fetch.c:1624` `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
- `sf_ws_recv` (function) `src/secure_fetch.c:1647` `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
- `sf_ws_fd` (function) `src/secure_fetch.c:1669` `int sf_ws_fd(const sf_ws *ws)`
- `sf_ws_close` (function) `src/secure_fetch.c:1676` `void sf_ws_close(sf_ws *ws)`
- `sf_may_resend` (function) `src/secure_fetch.c:1687` `int sf_may_resend(int idempotent, int request_sent)`
- `sf_fallback_policy` (function) `src/secure_fetch.c:1691` `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
- `sf_downgrade_of` (function) `src/secure_fetch.c:1712` `static int sf_downgrade_of(sf_policy p)`
- `sf_attempt_get` (function) `src/secure_fetch.c:1721` `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
- `sf_attempt_post` (function) `src/secure_fetch.c:1727` `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
- `sf_navigable` (function) `src/secure_fetch.c:1732` `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
           ...`
- `sf_get_follow_navigable` (function) `src/secure_fetch.c:1754` `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
- `sf_post_navigable` (function) `src/secure_fetch.c:1759` `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`

## src/sel_syntax.c
Depends on: `include/sel_syntax.h`
- `is_ws` (function) `src/sel_syntax.c:13` `static bool is_ws(unsigned char c)`
- `is_hex` (function) `src/sel_syntax.c:14` `static bool is_hex(unsigned char c)`
- `name_start` (function) `src/sel_syntax.c:17` `static bool name_start(unsigned char c)`
- `name_ch` (function) `src/sel_syntax.c:20` `static bool name_ch(unsigned char c)`
- `skip_ws` (function) `src/sel_syntax.c:23` `static size_t skip_ws(const sx_in *in, size_t p)` -- #define FAIL ((size_t)-1) typedef struct { const unsigned char *s; size_t n; int depth; } sx_in; static bool...
- `escape` (function) `src/sel_syntax.c:37` `static size_t escape(const sx_in *in, size_t p)` -- static size_t skip_ws(const sx_in *in, size_t p) { for (;;) { while (p < in->n && is_ws(in->s[p])) p++; if (p + 1 <...
- `starts_escape` (function) `src/sel_syntax.c:51` `static bool starts_escape(const sx_in *in, size_t p)`
- `ident` (function) `src/sel_syntax.c:56` `static size_t ident(const sx_in *in, size_t p)`
- `string` (function) `src/sel_syntax.c:73` `static size_t string(const sx_in *in, size_t p)` -- q++; if (!(q < in->n && (in->s[q] == '-' || name_start(in->s[q]) || starts_escape(in, q)))) return FAIL; } else if...
- `balanced` (function) `src/sel_syntax.c:86` `static size_t balanced(sx_in *in, size_t p, bool *nonempty)` -- /* A quoted string; a raw newline is a bad string, EOF closes it. static size_t string(const sx_in *in, size_t p) {...
- `name_is` (function) `src/sel_syntax.c:106` `static bool name_is(const sx_in *in, size_t a, size_t b, const char *w)`
- `pseudo` (function) `src/sel_syntax.c:116` `static size_t pseudo(sx_in *in, size_t p)`
- `attribute` (function) `src/sel_syntax.c:139` `static size_t attribute(const sx_in *in, size_t p)`
- `ends_compound` (function) `src/sel_syntax.c:175` `static bool ends_compound(const sx_in *in, size_t p)`
- `compound` (function) `src/sel_syntax.c:182` `static size_t compound(sx_in *in, size_t p)`
- `complex_sel` (function) `src/sel_syntax.c:207` `static size_t complex_sel(sx_in *in, size_t p, bool relative)` -- } } while (!ends_compound(in, p)) { unsigned char c = in->s[p]; if (c == '#' || c == '.') p = ident(in, p + 1); else...
- `list` (function) `src/sel_syntax.c:227` `static size_t list(sx_in *in, size_t p, bool nested, bool relative)`
- `sx_valid` (function) `src/sel_syntax.c:237` `int sx_valid(const char *s, size_t n)`

## src/settings_page.c
Depends on: `include/settings_page.h`
- `put` (function) `src/settings_page.c:24` `static void put(stp_buf *o, const char *s)`
- `putf` (function) `src/settings_page.c:33` `static void putf(stp_buf *o, const char *fmt, ...)`
- `put_esc` (function) `src/settings_page.c:44` `static void put_esc(stp_buf *o, const char *s)`
- `stp_cat_from_name` (function) `src/settings_page.c:85` `stp_cat stp_cat_from_name(const char *name, size_t n)`
- `stp_cat_name` (function) `src/settings_page.c:92` `const char *stp_cat_name(stp_cat c)`
- `is_lower_hex` (function) `src/settings_page.c:98` `static int is_lower_hex(char c)`
- `token_shape` (function) `src/settings_page.c:100` `static int token_shape(const char *t)`
- `stp_token_ok` (function) `src/settings_page.c:107` `int stp_token_ok(const char *a, const char *b)`
- `stp_token_from_bytes` (function) `src/settings_page.c:114` `void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1])`
- `open_form` (function) `src/settings_page.c:202` `static void open_form(stp_buf *o, const stp_state *s, const char *marker)`
- `checkbox` (function) `src/settings_page.c:209` `static void checkbox(stp_buf *o, const char *name, int on, const char *label, const char *sub)`
- `radio` (function) `src/settings_page.c:216` `static void radio(stp_buf *o, const char *name, const char *value, int on, const char *label,
   ...`
- `open_section` (function) `src/settings_page.c:224` `static void open_section(stp_buf *o, const stp_state *s, stp_cat c)`
- `section_general` (function) `src/settings_page.c:230` `static void section_general(stp_buf *o, const stp_state *s)`
- `section_privacy` (function) `src/settings_page.c:255` `static void section_privacy(stp_buf *o, const stp_state *s, const idn_config *id)`
- `section_network` (function) `src/settings_page.c:306` `static void section_network(stp_buf *o, const stp_state *s)`
- `text_field` (function) `src/settings_page.c:319` `static void text_field(stp_buf *o, const char *label, const char *name, const char *value)`
- `section_identity` (function) `src/settings_page.c:325` `static void section_identity(stp_buf *o, const stp_state *s, const idn_config *id)`
- `section_about` (function) `src/settings_page.c:362` `static void section_about(stp_buf *o, const stp_state *s)`
- `stp_render` (function) `src/settings_page.c:389` `size_t stp_render(const stp_state *s, char *out, size_t cap)`
- `hexval` (function) `src/settings_page.c:430` `static int hexval(char c)`
- `decode` (function) `src/settings_page.c:439` `static int decode(const char *s, size_t n, char *out, size_t cap)` -- Percent-decodes s[0..n) into out (cap bytes, terminated); '+' is a space.
- `box_field` (function) `src/settings_page.c:475` `static int *box_field(stp_changes *c, unsigned bit)`
- `is_identity_key` (function) `src/settings_page.c:487` `static int is_identity_key(const char *k)`
- `stp_parse` (function) `src/settings_page.c:498` `void stp_parse(const char *query, const char *token, stp_changes *out)`

## src/sha2.c
Depends on: `include/sha2.h`
- `sha_digest_len` (function) `src/sha2.c:12` `size_t sha_digest_len(sha_alg alg)`
- `ieq` (function) `src/sha2.c:22` `static int ieq(const char *a, const char *b)`
- `sha_alg_from_name` (function) `src/sha2.c:31` `int sha_alg_from_name(const char *name, sha_alg *out)`
- `be32` (function) `src/sha2.c:40` `static uint32_t be32(const uint8_t *p)`
- `be64` (function) `src/sha2.c:43` `static uint64_t be64(const uint8_t *p)`
- `put32` (function) `src/sha2.c:44` `static void put32(uint8_t *p, uint32_t v)`
- `put64` (function) `src/sha2.c:45` `static void put64(uint8_t *p, uint64_t v)`
- `pad_tail` (function) `src/sha2.c:49` `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl,
...` -- Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `sha1_block` (function) `src/sha2.c:61` `static void sha1_block(uint32_t h[5], const uint8_t *p)`
- `sha256_block` (function) `src/sha2.c:88` `static void sha256_block(uint32_t h[8], const uint8_t *p)`
- `sha512_block` (function) `src/sha2.c:131` `static void sha512_block(uint64_t h[8], const uint8_t *p)`
- `sha_digest` (function) `src/sha2.c:152` `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)`

## src/sheet_cache.c
Depends on: `include/css_select.h`, `include/freedom_config.h`, `include/sheet_cache.h`
- `shc_probe_match` (function) `src/sheet_cache.c:48` `static int shc_probe_match(void *ctx, const struct css_sel *sel)`
- `shc_queries_free` (function) `src/sheet_cache.c:68` `static void shc_queries_free(shc_query *q, size_t n)`
- `shc_dup` (function) `src/sheet_cache.c:73` `static char *shc_dup(const char *src, size_t len)`
- `shc_sheet_destroy` (function) `src/sheet_cache.c:82` `static void shc_sheet_destroy(shc_sheet *s)`
- `shc_new` (function) `src/sheet_cache.c:91` `shc_cache *shc_new(size_t max_text_bytes)`
- `shc_release` (function) `src/sheet_cache.c:98` `void shc_release(shc_sheet *s)`
- `shc_free` (function) `src/sheet_cache.c:103` `void shc_free(shc_cache *c)`
- `shc_css` (function) `src/sheet_cache.c:109` `const css_sheet *shc_css(const shc_sheet *s)`
- `shc_stats_get` (function) `src/sheet_cache.c:113` `void shc_stats_get(const shc_cache *c, shc_stats *out)`
- `shc_key_matches` (function) `src/sheet_cache.c:119` `static int shc_key_matches(const shc_sheet *s, const shc_key *k)`
- `shc_key_store` (function) `src/sheet_cache.c:141` `static int shc_key_store(shc_sheet *s, const shc_key *k)` -- Copies the static key into *s.
- `shc_acquire` (function) `src/sheet_cache.c:165` `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)`

## src/smooth_scroll.c
Depends on: `include/smooth_scroll.h`
- `sms_init` (function) `src/smooth_scroll.c:7` `void sms_init(sms_state *s, double pos)`
- `sms_jump` (function) `src/smooth_scroll.c:15` `void sms_jump(sms_state *s, double pos)`
- `sms_retarget` (function) `src/smooth_scroll.c:21` `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms)`
- `sms_sample` (function) `src/smooth_scroll.c:35` `double sms_sample(sms_state *s, double now_ms)`
- `sms_goal` (function) `src/smooth_scroll.c:59` `double sms_goal(const sms_state *s)`
- `sms_active` (function) `src/smooth_scroll.c:64` `int sms_active(const sms_state *s)`

## src/style_set.c
Depends on: `include/style_set.h`
- `fnv1a` (function) `src/style_set.c:7` `static uint64_t fnv1a(const char *s, size_t n)`
- `lower_ascii` (function) `src/style_set.c:13` `static int lower_ascii(int c)`
- `has_layer` (function) `src/style_set.c:18` `static int has_layer(const char *s, size_t n)` -- #include <stdlib.h> #include <string.h> static uint64_t fnv1a(const char *s, size_t n) { uint64_t h =...
- `sts_keep_mask` (function) `src/style_set.c:30` `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)`

## src/subreq_batch.c
Depends on: `include/subreq_batch.h`
- `dup_n` (function) `src/subreq_batch.c:38` `static char *dup_n(const char *s, size_t n)`
- `res_clear` (function) `src/subreq_batch.c:47` `static void res_clear(sqb_res *r)`
- `job_free` (function) `src/subreq_batch.c:52` `static void job_free(sqb_job *j)`
- `batch_destroy` (function) `src/subreq_batch.c:59` `static void batch_destroy(sqb *b)`
- `job_main` (function) `src/subreq_batch.c:66` `static void *job_main(void *arg)`
- `sqb_new` (function) `src/subreq_batch.c:99` `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)`
- `sqb_new_owned` (function) `src/subreq_batch.c:103` `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))`
- `sqb_submit` (function) `src/subreq_batch.c:129` `int sqb_submit(sqb *b, int refused, const sqb_req *req)`
- `sqb_count` (function) `src/subreq_batch.c:160` `size_t sqb_count(const sqb *b)`
- `sqb_wait_all` (function) `src/subreq_batch.c:162` `void sqb_wait_all(sqb *b)`
- `all_done_locked` (function) `src/subreq_batch.c:170` `static int all_done_locked(const sqb *b)`
- `sqb_wait_ready` (function) `src/subreq_batch.c:175` `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)`
- `sqb_remove` (function) `src/subreq_batch.c:197` `void sqb_remove(sqb *b, const size_t *idx, size_t k)`
- `sqb_result` (function) `src/subreq_batch.c:219` `const sqb_res *sqb_result(const sqb *b, size_t i)`
- `sqb_reset` (function) `src/subreq_batch.c:223` `void sqb_reset(sqb *b)`
- `sqb_abandon` (function) `src/subreq_batch.c:230` `void sqb_abandon(sqb *b)`
- `sqb_free` (function) `src/subreq_batch.c:253` `void sqb_free(sqb *b)`

## src/svg_paint.c
Depends on: `include/css_color.h`, `include/freedom_config.h`, `include/svg_paint.h`
- `svp_alpha` (function) `src/svg_paint.c:31` `static double svp_alpha(int opacity, int paint_opacity)` -- Resolves a shape's packed paint into an RGB triple.
- `svp_rect_path` (function) `src/svg_paint.c:38` `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)` -- r = (double)((c >> 16) & 0xFF) / 255.0; g = (double)((c >> 8) & 0xFF) / 255.0; b = (double)(c & 0xFF) / 255.0...
- `svp_shape_path` (function) `src/svg_paint.c:73` `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)`
- `svp_draw_text` (function) `src/svg_paint.c:126` `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)`
- `svp_draw` (function) `src/svg_paint.c:139` `void svp_draw(cairo_t *cr, const sv_image *img,
              double x, double y, double w, doubl...`
- `svp_draw_ex` (function) `src/svg_paint.c:144` `void svp_draw_ex(cairo_t *cr, const sv_image *img,
                 double x, double y, double w,...`

## src/svg_raster.c
Depends on: `include/svg_paint.h`, `include/svg_raster.h`, `include/svg_render.h`
- `sr_ws` (function) `src/svg_raster.c:14` `static int sr_ws(uint8_t c)`
- `sr_skip_past` (function) `src/svg_raster.c:18` `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)` -- Skips past the first occurrence of the NUL-terminated `end` in b[i, n); returns * the index just after it, or n when...
- `sr_sniff` (function) `src/svg_raster.c:25` `int sr_sniff(const uint8_t *bytes, size_t len)`
- `sr_rasterize` (function) `src/svg_raster.c:50` `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)`

## src/svg_render.c
Depends on: `include/css_color.h`, `include/svg_render.h`
- `sv_is_space` (function) `src/svg_render.c:23` `static int sv_is_space(char c)`
- `sv_is_digit` (function) `src/svg_render.c:27` `static int sv_is_digit(char c)`
- `sv_lower` (function) `src/svg_render.c:29` `static char sv_lower(char c)`
- `sv_span_eq` (function) `src/svg_render.c:34` `static int sv_span_eq(const char *s, size_t n, const char *lit)` -- /* --- small scanning helpers (no locale, no allocation) --- static int sv_is_space(char c) { return c == ' ' || c...
- `sv_sep` (function) `src/svg_render.c:84` `static void sv_sep(const char *s, size_t n, size_t *i)` -- if (ev > 300) ev = 300; double m = pow(10.0, eneg ? -(double)ev : (double)ev); v *= m; p = q; } } if (neg) v = -v...
- `sv_attr_get` (function) `src/svg_render.c:101` `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)` -- while (*i < n && sv_is_space(s[*i])) ++*i; } /* --- attribute lookup
- `sv_attr_num` (function) `src/svg_render.c:110` `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)` -- Numeric attribute, or `dflt` when absent/malformed.
- `sv_mat_identity` (function) `src/svg_render.c:163` `static void sv_mat_identity(double *m)`
- `sv_mat_mul` (function) `src/svg_render.c:168` `static void sv_mat_mul(const double *a, const double *b, double *out)` -- int    fill, stroke; double stroke_w; int    opacity, fill_opacity, stroke_opacity; int    fill_even_odd; int...
- `sv_parse_transform` (function) `src/svg_render.c:181` `static void sv_parse_transform(const char *s, size_t n, double *m)` -- Parses a `transform` list and composes it onto ctx->m.
- `sv_style_next` (function) `src/svg_render.c:240` `static int sv_style_next(const char *s, size_t n, size_t *i,
                         const char ...` -- Reads one `name:value` declaration out of a style="" attribute.
- `sv_apply_prop` (function) `src/svg_render.c:266` `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,
                          const...` -- } ++*i; size_t vs = *i; while (*i < n && s[*i] != ';') ++*i; size_t ve = *i; while (ne > ns && sv_is_space(s[ne...
- `id` (function) `src/svg_render.c:312` `* one optional class and one optional id (comma lists split);`
- `sv_ident_ch` (function) `src/svg_render.c:331` `static int sv_ident_ch(char c)`
- `sv_rule_selector` (function) `src/svg_render.c:337` `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)` -- int         spec;               /* id 100, class 10, type 1 } sv_rule; typedef struct sv_sheet { sv_rule...
- `sv_sheet_parse` (function) `src/svg_render.c:361` `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)` -- } while (i < n) { char k = s[i++]; size_t st = i; while (i < n && sv_ident_ch(s[i])) ++i; if (i == st) return 0; if...
- `sv_sheet_collect` (function) `src/svg_render.c:404` `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)` -- for (size_t k = ps; k <= pe && sh->n < SV_MAX_RULES; ++k) { if (k == pe || s[k] == ',') { sv_rule r; if...
- `sv_has_token` (function) `src/svg_render.c:421` `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)` -- if (m[i] != '<' || !sv_span_eq(m + i + 1, 5, "style")) continue; if (sv_ident_ch(m[i + 6])) continue;           /*...
- `sv_rule_matches` (function) `src/svg_render.c:432` `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,
                       ...`
- `sv_apply_decls` (function) `src/svg_render.c:452` `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)`
- `sv_ctx_from_attrs` (function) `src/svg_render.c:464` `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,
                       ...` -- Folds every presentation attribute of the current tag, then the matching rules of the SVG's own <style> (ascending...
- `sv_ctx_from_inline_root` (function) `src/svg_render.c:489` `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)` -- The outer <svg> of inline markup: opacity and transform declared in its `style` belong to its CSS * box, which the...
- `sv_new_shape` (function) `src/svg_render.c:503` `static sv_shape *sv_new_shape(sv_image *im, int kind, const sv_ctx *ctx)`
- `sv_parse_points` (function) `src/svg_render.c:522` `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)` -- sh->fill = ctx->fill; sh->stroke = ctx->stroke; sh->stroke_w = ctx->stroke_w; sh->opacity = ctx->opacity...
- `sv_new_seg` (function) `src/svg_render.c:542` `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)`
- `sv_seg_move` (function) `src/svg_render.c:550` `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)`
- `sv_seg_line` (function) `src/svg_render.c:557` `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)`
- `sv_seg_cubic` (function) `src/svg_render.c:564` `static int sv_seg_cubic(sv_image *im, sv_shape *sh,
                        double x1, double y1,...`
- `sv_arc_to_cubics` (function) `src/svg_render.c:578` `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,
                            double x0, do...` -- Endpoint-parameterised elliptical arc -> up to 4 cubic segments (F.6.5 of the SVG spec).
- `sv_flag` (function) `src/svg_render.c:656` `static int sv_flag(const char *s, size_t n, size_t *i, double *out)` -- An arc flag (SVG 1.1 path grammar): exactly one '0' or '1' character, with no separator required after it -- `a5 5 0...
- `sv_parse_path` (function) `src/svg_render.c:667` `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)` -- Parses path data.
- `point` (function) `src/svg_render.c:746` `* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');`
- `sv_is_dropped_element` (function) `src/svg_render.c:825` `static int sv_is_dropped_element(const char *name, size_t n)` -- True for elements whose whole subtree is dropped. <image>/<use>/<foreignObject> can name external resources...
- `sv_scan_attrs` (function) `src/svg_render.c:837` `static void sv_scan_attrs(const char *s, size_t n, size_t *i,
                          sv_attr *...` -- Scans the attributes of a tag whose body starts at s[*i] (just past the name). * Stops at '>' and reports whether...
- `sv_skip_subtree` (function) `src/svg_render.c:883` `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)` -- Skips to just past the matching close tag of `name`, honouring nesting.
- `sv_collect_text` (function) `src/svg_render.c:915` `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)` -- Collects the literal text of the element that just opened, up to its close tag, * into a bounded buffer.
- `sv_fit` (function) `src/svg_render.c:933` `void sv_fit(const sv_image *img, double dw, double dh,
            double *scale, double *off_x, ...`
- `sv_parse` (function) `src/svg_render.c:957` `sv_status sv_parse(const char *markup, size_t len, sv_image *out)`
- `sv_parse_ex` (function) `src/svg_render.c:961` `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)`
- `sv_parse_root` (function) `src/svg_render.c:965` `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,
    ...`

## src/tab.c
Depends on: `include/gpu_proc.h`, `src/tab_internal.h`
- `tab_wflush` (function) `src/tab.c:18` `int tab_wflush(void)`
- `tab_write_full` (function) `src/tab.c:29` `int tab_write_full(int fd, const void *buf, size_t n)` -- The buffered pipe I/O of the tab protocol.
- `tab_read_full` (function) `src/tab.c:41` `int tab_read_full(int fd, void *buf, size_t n)`
- `clip_pm_ok` (function) `src/tab.c:69` `static int clip_pm_ok(int32_t v)` -- A clip-edge percentage off the wire: per-mille, bounded like CSS_PCT_MAX (a hostile * worker cannot hand the painter...
- `rad_len_ok` (function) `src/tab.c:75` `static int rad_len_ok(int32_t v, int dflt)` -- A radial-gradient length off the wire (cg_radial encoding): per-mille 0..1e6, or * -(px)-1 with px <= 100000, or...
- `parse_worker_fd` (function) `src/tab.c:85` `static int parse_worker_fd(const char *s, int *out)` -- A radial-gradient length off the wire (cg_radial encoding): per-mille 0..1e6, or * -(px)-1 with px <= 100000, or...
- `tab_parse_worker_args` (function) `src/tab.c:97` `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
- `tab_worker_dispatch` (function) `src/tab.c:107` `void tab_worker_dispatch(int argc, char **argv)`
- `ignore_sigpipe` (function) `src/tab.c:117` `void ignore_sigpipe(void)` -- A write to a dead child must not kill the parent with SIGPIPE.
- `tab_refresh_alive` (function) `src/tab.c:124` `void tab_refresh_alive(tab *t)`
- `read_field` (function) `src/tab.c:143` `int read_field(int fd, char **out, size_t *out_len)` -- Read one length-prefixed owned field from the child, capped against * amplification. *out is NUL-terminated.
- `read_view` (function) `src/tab.c:156` `int read_view(int fd, pv_view **out)`
- `read_view_raw` (function) `src/tab.c:164` `static int read_view_raw(int fd, pv_view **out)`
- `tests` (function) `src/tab.c:239` `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
- `layout` (function) `src/tab.c:357` `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
- `column` (function) `src/tab.c:368` `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
- `read_console` (function) `src/tab.c:752` `int read_console(int fd, fb_buffer *out)` -- Reads the console section written by write_console into out (a zero-initialised fb_buffer).
- `write_op` (function) `src/tab.c:790` `int write_op(tab *t, uint8_t op)` -- Writes the opcode of an operation answered with a view, after OP_LAZY while the last * view-carrying reply reached...
- `send_request` (function) `src/tab.c:797` `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` -- Writes the opcode of an operation answered with a view, after OP_LAZY while the last * view-carrying reply reached...
- `io_failure` (function) `src/tab.c:807` `tab_status io_failure(tab *t)`
- `lifeline_forked` (function) `src/tab.c:817` `static void lifeline_forked(void)` -- The lifeline (spec/tab.md, tanda 117): a pipe whose only write end is this process's, so the * kernel closes it when...
- `lifeline_open` (function) `src/tab.c:821` `static void lifeline_open(void)`
- `lifeline_hold` (function) `src/tab.c:835` `static void lifeline_hold(void)` -- Child, before exec: SIGKILL me when the lifeline's writer is gone.
- `exec_worker_child` (function) `src/tab.c:850` `static void exec_worker_child(int rfd, int wfd)` -- Child half of the fork: re-exec a fresh worker image so it inherits NONE of the parent's address space (no other...
- `spawn_worker` (function) `src/tab.c:877` `static tab_status spawn_worker(tab_spawned *sp)` -- Forks and execs one confined worker WITHOUT waiting for its handshake.
- `reap_spawned` (function) `src/tab.c:908` `static void reap_spawned(const tab_spawned *sp, int kill_it)`
- `adopt_worker` (function) `src/tab.c:917` `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` -- sp->resp_r = resp[0]; sp->pid = pid; return TAB_OK; } static void reap_spawned(const tab_spawned *sp, int kill_it) {...
- `tab_prewarm` (function) `src/tab.c:939` `void tab_prewarm(void)`
- `tab_prewarmed` (function) `src/tab.c:945` `int tab_prewarmed(void)`
- `tab_prewarmed_pid` (function) `src/tab.c:952` `int tab_prewarmed_pid(void)`
- `tab_shutdown_spare` (function) `src/tab.c:959` `void tab_shutdown_spare(void)`
- `tab_open` (function) `src/tab.c:968` `tab_status tab_open(tab **out)`
- `tab_set_live_frames` (function) `src/tab.c:991` `void tab_set_live_frames(tab *t, int on)`
- `tab_set_webgl` (function) `src/tab.c:993` `int tab_set_webgl(tab *t, int on, const char *exe)`
- `tab_set_media_decoder` (function) `src/tab.c:1012` `void tab_set_media_decoder(tab *t, tab_media_fn fn)`
- `tab_set_mse` (function) `src/tab.c:1016` `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))`
- `tab_set_fetcher` (function) `src/tab.c:1024` `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
- `tab_retire_batch` (function) `src/tab.c:1030` `void tab_retire_batch(tab *t)`
- `tab_set_async_fetcher` (function) `src/tab.c:1041` `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
- `tab_set_css_sink` (function) `src/tab.c:1049` `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
- `tab_set_op_net_budget_ms` (function) `src/tab.c:1055` `void tab_set_op_net_budget_ms(tab *t, int ms)`
- `tab_set_net_allowed` (function) `src/tab.c:1059` `void tab_set_net_allowed(tab *t, int allowed)`
- `tab_set_lazy_ticks` (function) `src/tab.c:1064` `void tab_set_lazy_ticks(tab *t, int on)`
- `tab_page_keep_view` (function) `src/tab.c:1069` `void tab_page_keep_view(tab_page *prev, tab_page *next)`
- `tab_set_css_allowed` (function) `src/tab.c:1080` `void tab_set_css_allowed(tab *t, int allowed)`
- `tab_last_subreq_stats` (function) `src/tab.c:1085` `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
- `tab_set_identity` (function) `src/tab.c:1090` `void tab_set_identity(tab *t, const char *serialized)`
- `tab_set_has_opener` (function) `src/tab.c:1098` `void tab_set_has_opener(tab *t, int on)`
- `tab_set_frame_id` (function) `src/tab.c:1102` `void tab_set_frame_id(tab *t, int id)`
- `tab_set_frame_names` (function) `src/tab.c:1107` `void tab_set_frame_names(tab *t, const char *names)`
- `tab_set_viewport_w` (function) `src/tab.c:1113` `void tab_set_viewport_w(tab *t, int px)`
- `tab_set_viewport` (function) `src/tab.c:1118` `void tab_set_viewport(tab *t, int w, int h)`
- `tab_set_extensions` (function) `src/tab.c:1122` `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)`
- `tab_set_cookies` (function) `src/tab.c:1133` `void tab_set_cookies(tab *t, const char *cookies)`
- `tab_subreq_permitted` (function) `src/tab.c:1139` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
- `tab_report_response_headers` (function) `src/tab.c:1153` `void tab_report_response_headers(const char *lines)`
- `tab_report_final_url` (function) `src/tab.c:1167` `void tab_report_final_url(const char *url)`
- `tab_take_final_url` (function) `src/tab.c:1172` `char *tab_take_final_url(void)`
- `tab_inflight_request_headers` (function) `src/tab.c:1178` `const char *tab_inflight_request_headers(void)`
- `tab_write_reply` (function) `src/tab.c:1184` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...` -- Writes one reply [status:int32][body_len][body][ctype_len][ctype][hdr_len][hdrs][ms:int32] on req_fd * (the worker...
- `fn` (function) `src/tab.c:1221` `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
- `tab_fetch_one` (function) `src/tab.c:1230` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...`
- `tab_read_subreq_fields` (function) `src/tab.c:1238` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...` -- g_inflight_active = 0; *out_hdrs = g_inflight_resp;      /* ownership moves to the caller g_inflight_resp = NULL...
- `tab_op_budget_us` (function) `src/tab.c:1249` `int64_t tab_op_budget_us(const tab *t)`
- `tab_note_css_served` (function) `src/tab.c:1253` `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
- `tab_serve_subreq` (function) `src/tab.c:1269` `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` -- Handles one TAG_SUBREQ frame on the response pipe: reads the worker's subresource request, gates it on the grants...
- `tab_net_fn_free` (function) `src/tab.c:1298` `void tab_net_fn_free(void *p)`
- `tab_batch_fill` (function) `src/tab.c:1305` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`

## src/tab_child.c
Depends on: `include/gl_wire.h`, `include/js_webauthn.h`, `src/tab_internal.h`
- `child_cq_width` (function) `src/tab_child.c:17` `static int child_cq_width(void *ctx, dom_node_id node)` -- pv_cq_src.width: the element's laid-out border-box width from the last geometry * table the parent sent, or -1 (no...
- `child_cq` (function) `src/tab_child.c:31` `pv_cq_src *child_cq(child_state *cs)`
- `child_sheets` (function) `src/tab_child.c:57` `shc_cache *child_sheets(child_state *cs)`
- `child_reset_page` (function) `src/tab_child.c:62` `void child_reset_page(child_state *cs)`
- `sig_mix` (function) `src/tab_child.c:97` `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
- `computed_signature` (function) `src/tab_child.c:105` `static uint64_t computed_signature(dom_index *idx)` -- What the retained cascade depends on: every <style> text plus the attributes of <html>/<body> (class/data-* theme...
- `child_computed_style` (function) `src/tab_child.c:148` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...` -- Element h's style from the page's CURRENT cascade (spec/js_computed_style.md).
- `net_reply_free` (function) `src/tab_child.c:209` `static void net_reply_free(net_reply *r)`
- `child_write_subreq` (function) `src/tab_child.c:212` `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...` -- st.display = CSS_DISP_NONE; size_t tl = 0; const char *tag = dom_tag_name(cs->idx, h, &tl); char tagbuf[32]; if (tag...
- `child_read_reply` (function) `src/tab_child.c:237` `static int child_read_reply(child_state *cs, net_reply *out)` -- if (tab_write_full(cs->wfd, &tag, 1) != 0 || tab_write_full(cs->wfd, &mlen, sizeof mlen) != 0 || (mlen != 0 &&...
- `child_fetch` (function) `src/tab_child.c:265` `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
- `fd_read_io` (function) `src/tab_child.c:280` `static int fd_read_io(void *c, void *buf, size_t n)`
- `fd_write_io` (function) `src/tab_child.c:281` `int fd_write_io(void *c, void *buf, size_t n)`
- `child_media_frames` (function) `src/tab_child.c:286` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` -- jm_frames_fn: the media bytes go to the trusted parent, which decodes them in the isolated decoder process; the...
- `child_mse` (function) `src/tab_child.c:300` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)` -- int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out) { child_state *cs = (child_state...
- `child_fetch_async` (function) `src/tab_child.c:334` `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...` -- uint32_t st = 0; size_t rl = 0; if (tab_read_full(cs->rfd, &st, sizeof st) != 0 || tab_read_full(cs->rfd, &rl...
- `child_net_drain` (function) `src/tab_child.c:350` `void child_net_drain(child_state *cs, int settle_ms)` -- Delivers the deferred replies that arrive within settle_ms (all rounds share it; 0 = only * what is already finished).
- `child_start_parser_async` (function) `src/tab_child.c:396` `int child_start_parser_async(child_state *cs, const char *src)` -- Hands a parser-inserted <script async src> to the page's dynamic-script loader (js_dom_ext __startParserAsync).
- `prof_now_ms` (function) `src/tab_child.c:431` `double prof_now_ms(void)` -- } } memcpy(code + w, post, sizeof post - 1); w += sizeof post - 1; js_result r; memset(&r, 0, sizeof r); int ok =...
- `prof_on` (function) `src/tab_child.c:436` `int prof_on(void)`
- `prof_lap` (function) `src/tab_child.c:441` `void prof_lap(const char *what, double *t0)`
- `run_js` (function) `src/tab_child.c:452` `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
- `child_load` (function) `src/tab_child.c:479` `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
- `buffer` (function) `src/tab_child.c:548` `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
- `write_field` (function) `src/tab_child.c:587` `static int write_field(int fd, const char *s)` -- Writes one length-prefixed string field (the write mirror of read_field): a size_t * length then the bytes, with...
- `write_view` (function) `src/tab_child.c:593` `int write_view(int wfd, const pv_view *v)`
- `write_view_raw` (function) `src/tab_child.c:604` `static int write_view_raw(int wfd, const pv_view *v)`
- `FB_MAX_FILE_BYTES` (function) `src/tab_child.c:1062` `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
- `budget_remaining_ms` (function) `src/tab_child.c:1092` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` -- Milliseconds of `budget_ms` still left since `start` (CLOCK_MONOTONIC), 0 if spent. * Used to share one page-wide JS...
- `ctype_is_javascript` (function) `src/tab_child.c:1106` `int ctype_is_javascript(const char *ctype)` -- Content-Type gate for an external script's response (anti type-confusion, fail closed for real content types)...
- `ctype_is_css` (function) `src/tab_child.c:1115` `int ctype_is_css(const char *ctype)` -- Content-Type gate for an external stylesheet (Hito 27), same shape as the script gate: a missing/empty type is...
- `log_external_skip` (function) `src/tab_child.c:1123` `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...` -- Freebug note about an external subresource (script/stylesheet) that was not used (skipped or refused).
- `run` (function) `src/tab_child.c:1136` `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`

## src/tab_child_css.c
Depends on: `include/data_url.h`, `include/js_adopt.h`, `include/js_link.h`, `include/json_lite.h`, `include/link_sheets.h`, `include/req_meta.h`, `src/tab_internal.h`
- `css_text_put` (function) `src/tab_child_css.c:16` `static int css_text_put(css_text *t, const char *s, size_t n)`
- `css_text_emit` (function) `src/tab_child_css.c:33` `static int css_text_emit(void *ctx, const char *s, size_t n)`
- `css_text_wrap` (function) `src/tab_child_css.c:79` `static int css_text_wrap(css_text *t, const ci_import *cond)` -- Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper.
- `sheet_expand` (function) `src/tab_child_css.c:108` `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...` -- Writes into out the sheet's @import tree (spec/css_import.md) -- each imported sheet fetched like a <link>, expanded...
- `extern_append` (function) `src/tab_child_css.c:158` `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)` -- Appends t to the external CSS.
- `extern_css_append` (function) `src/tab_child_css.c:174` `static void extern_css_append(child_state *cs, const css_text *t, const char *src)`
- `sheet_text` (function) `src/tab_child_css.c:179` `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...` -- if (grown == NULL) return; cs->extern_css = grown; memcpy(cs->extern_css + cs->extern_css_len, t->p, t->n); if...
- `ext_css_first` (function) `src/tab_child_css.c:191` `static void ext_css_first(child_state *cs)` -- cs->extern_css = the applied <link> sheets in tree order, each under its media condition, then * the @import trees...
- `adopted_last` (function) `src/tab_child_css.c:201` `static void adopted_last(child_state *cs)` -- cs->extern_css = the applied <link> sheets in tree order, each under its media condition, then * the @import trees...
- `child_ext_css_compose` (function) `src/tab_child_css.c:223` `void child_ext_css_compose(child_state *cs)`
- `links_compose` (function) `src/tab_child_css.c:231` `static void links_compose(child_state *cs)`
- `links_scan` (function) `src/tab_child_css.c:262` `static int links_scan(child_state *cs)` -- extern_css_append(cs, &t, e->url); else log_external_skip(&cs->log, "stylesheet", "dropped (over budget or...
- `inline_imports_fetch` (function) `src/tab_child_css.c:295` `static void inline_imports_fetch(child_state *cs)` -- The @import trees of the document's inline <style> sheets (their own text is read from the DOM * by page_view).
- `window` (function) `src/tab_child_css.c:317` `* the net window (cs->net_active). */
void child_fetch_stylesheets(child_state *cs)`
- `child_links_free` (function) `src/tab_child_css.c:337` `void child_links_free(child_state *cs)`
- `link_accept` (function) `src/tab_child_css.c:345` `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)` -- } inline_imports_fetch(cs); links_compose(cs); cs->links_gen = dom_mutation_count(cs->idx); } void...
- `link_reply` (function) `src/tab_child_css.c:360` `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,
                   ...` -- const lks_entry *e = NULL; for (size_t i = 0; i < lks_count(cs->links) && e == NULL; ++i) if (lks_at(cs->links...
- `child_links_install` (function) `src/tab_child_css.c:372` `int child_links_install(child_state *cs)`
- `child_links_sync` (function) `src/tab_child_css.c:378` `void child_links_sync(child_state *cs)` -- Follows what scripts did to the page's <link> elements: new sheets are requested, removed, * disabled or re-targeted...
- `child_user_css` (function) `src/tab_child_css.c:400` `int child_user_css(child_state *cs, const char *data, size_t len)`
- `child_js_flush` (function) `src/tab_child_css.c:423` `void child_js_flush(child_state *cs)`

## src/tab_child_ev.c
Depends on: `include/webcrypto.h`, `src/tab_internal.h`
- `write_ws` (function) `src/tab_child_ev.c:18` `int write_ws(int wfd, child_state *cs)` -- Writes the WebSocket block of a response: [n:int32] then per op * [kind:int32][id:int32][len][bytes] (spec/js_dom.md...
- `write_storage` (function) `src/tab_child_ev.c:45` `int write_storage(int wfd, child_state *cs)` -- } for (size_t i = 0; i < nx && rc == 0; ++i) { int32_t k = TAB_WS_EXT_MSG, id = (int32_t)xm[i].ext; size_t len =...
- `write_opens` (function) `src/tab_child_ev.c:59` `int write_opens(int wfd, child_state *cs)` -- int write_storage(int wfd, child_state *cs) { char *blob = NULL; size_t len = 0; int32_t dirty = (cs->js != NULL &&...
- `child_next_timer_ms` (function) `src/tab_child_ev.c:71` `int32_t child_next_timer_ms(child_state *cs)` -- Smallest pending JS timer delay (__nextTimerMs), or -1 when JS is absent, the * eval fails, or nothing is pending.
- `child_handle_mutation` (function) `src/tab_child_ev.c:82` `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                        ...`
- `child_reply_after_event` (function) `src/tab_child_ev.c:92` `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` -- default_action: 0 cancelled, nonzero proceeds; 2 (a host key) = taken by a focused text control, * reported as...
- `child_handle_mutation_ex` (function) `src/tab_child_ev.c:99` `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                     ...` -- cs->op_lazy (the parent said OP_LAZY): when the tree still has the mutation count the last derived * view was built...
- `here` (function) `src/tab_child_ev.c:140` `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
- `tab_write_full` (function) `src/tab_child_ev.c:199` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
- `child_handle_click` (function) `src/tab_child_ev.c:219` `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
- `navigation` (function) `src/tab_child_ev.c:225` `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
- `child_handle_event` (function) `src/tab_child_ev.c:267` `static void child_handle_event(int wfd, child_state *cs)`
- `child_handle_mouse` (function) `src/tab_child_ev.c:313` `static void child_handle_mouse(int wfd, child_state *cs)` -- Handles a mouse DOM event (OP_MOUSE).
- `geom_parent` (function) `src/tab_child_ev.c:344` `static dom_node_id geom_parent(void *ctx, dom_node_id n)`
- `child_handle_geom` (function) `src/tab_child_ev.c:352` `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` -- OP_GEOM (spec/js_geom.md): installs the parent's laid-out geometry into the page's JS, aggregated into ancestors...
- `child_handle_submit` (function) `src/tab_child_ev.c:379` `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` -- Fires a submit event on the form enclosing node_id.
- `child_handle_eval` (function) `src/tab_child_ev.c:412` `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` -- Response: [ok:int32][is_exception:int32][value_len][value]. ok==0 means a worker-level failure (no page loaded); a...
- `child_attach_canvases` (function) `src/tab_child_ev.c:454` `void child_attach_canvases(js_context *js, pv_view *v)` -- Response: [ok:int32] then, when ok, [w:u32][h:u32][stride:u32][len:size_t][data].
- `child_handle_decode_image` (function) `src/tab_child_ev.c:467` `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
- `child_handle_decode_image_data` (function) `src/tab_child_ev.c:494` `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` -- data: URI images: the parent only checked the URI's shape (du_shape_ok, no interpretation); decoding the hostile...
- `gen_session_key` (function) `src/tab_child_ev.c:514` `static uint64_t gen_session_key(void)`
- `tab_worker_run` (function) `src/tab_child_ev.c:534` `void tab_worker_run(int rfd, int wfd)` -- The confined request loop.
- `EPIPE` (function) `src/tab_child_ev.c:536` `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
- `tzset` (function) `src/tab_child_ev.c:552` `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
- `depth` (function) `src/tab_child_ev.c:568` `* defense in depth (seccomp already excludes open/socket/exec);`
- `jx_port_deliver` (function) `src/tab_child_ev.c:636` `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0
                    && wlen > 2 && ...`


Next: [API_p19.md](API_p19.md)
