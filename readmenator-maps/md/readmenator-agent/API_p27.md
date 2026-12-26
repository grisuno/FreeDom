# API (page 27 of 32)
Previous: [API_p26.md](API_p26.md)

## src/req_meta.c
Depends on: `include/req_meta.h`, `include/request_policy.h`
- `rqm_accept` (function) `src/req_meta.c:36` `const char *rqm_accept(rqm_dest d)`
- `rqm_dest_token` (function) `src/req_meta.c:37` `const char *rqm_dest_token(rqm_dest d)`
- `rqm_mode` (function) `src/req_meta.c:38` `const char *rqm_mode(rqm_dest d)`
- `rqm_priority` (function) `src/req_meta.c:39` `const char *rqm_priority(rqm_dest d)`
- `rqm_dest_line` (function) `src/req_meta.c:40` `const char *rqm_dest_line(rqm_dest d)`
- `rqm_is_navigation` (function) `src/req_meta.c:41` `int rqm_is_navigation(rqm_dest d)`
- `authority_of` (function) `src/req_meta.c:44` `static int authority_of(const char *url, const char **scheme, const char **a, const char **b)` -- }; static const struct dest_row *row_of(rqm_dest d) { return &ROWS[((unsigned)d < (unsigned)RQM_DEST_COUNT) ? d...
- `rqm_origin_of` (function) `src/req_meta.c:61` `int rqm_origin_of(const char *url, char *out, size_t cap)`
- `rqm_site_of` (function) `src/req_meta.c:86` `rqm_site rqm_site_of(const char *initiator, const char *target)`
- `rqm_site_token` (function) `src/req_meta.c:97` `const char *rqm_site_token(rqm_site s)`
- `origin_is_overlay` (function) `src/req_meta.c:108` `static int origin_is_overlay(const char *origin)` -- return rp_same_site(oi, ot) ?
- `origin_only` (function) `src/req_meta.c:117` `static int origin_only(const char *oi, char *out, size_t cap)` -- } return "cross-site"; } /* An overlay service never tells another origin that the user came from it. static int...
- `full_url` (function) `src/req_meta.c:127` `static int full_url(const char *initiator, const char *oi, char *out, size_t cap)` -- The initiator's URL without credentials or fragment (Referrer Policy 8.4); a path that is not * plain ASCII or does...
- `rqm_referer_policy` (function) `src/req_meta.c:143` `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,
     ...`
- `rqm_referer` (function) `src/req_meta.c:170` `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)`
- `ws_char` (function) `src/req_meta.c:179` `static int ws_char(char c)`
- `rp_token` (function) `src/req_meta.c:182` `static rqm_rpolicy rp_token(const char *s, size_t n)` -- } int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap) { return...
- `rqm_rp_parse` (function) `src/req_meta.c:190` `rqm_rpolicy rqm_rp_parse(const char *s, size_t n)`
- `rqm_rp_meta` (function) `src/req_meta.c:204` `rqm_rpolicy rqm_rp_meta(const char *s, size_t n)`
- `attr_of` (function) `src/req_meta.c:220` `static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn)` -- for (size_t i = 0; i < n; ++i) if (s[i] == ',') return RQM_RP_UNSET; static const struct { const char *k...
- `rqm_rp_from_html` (function) `src/req_meta.c:251` `rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)`
- `rqm_origin` (function) `src/req_meta.c:282` `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,
       ...`
- `rqm_take_dest` (function) `src/req_meta.c:302` `const char *rqm_take_dest(const char *block, rqm_dest *d)`
- `rqm_set_ask` (function) `src/req_meta.c:316` `rqm_ask rqm_set_ask(rqm_ask a)`
- `rqm_get_ask` (function) `src/req_meta.c:317` `rqm_ask rqm_get_ask(void)`

## src/request_policy.c
Depends on: `include/psl_data.h`, `include/request_policy.h`
- `lower` (function) `src/request_policy.c:22` `static char lower(char c)`
- `ci_starts_with` (function) `src/request_policy.c:26` `static int ci_starts_with(const char *s, const char *prefix)`
- `psl_cmp` (function) `src/request_policy.c:36` `static int psl_cmp(const void *key, const void *elem)`
- `psl_in` (function) `src/request_policy.c:40` `static int psl_in(const char *const *arr, size_t n, const char *key)`
- `public_suffix_labels` (function) `src/request_policy.c:48` `static size_t public_suffix_labels(const char *host, const size_t *off, size_t n)` -- Number of labels of the public suffix (eTLD) of a lowercased host, applying the full PSL algorithm: exception rules...
- `rp_host_of` (function) `src/request_policy.c:76` `int rp_host_of(const char *url, char *out, size_t out_size)`
- `rp_site_of` (function) `src/request_policy.c:102` `int rp_site_of(const char *host, char *out, size_t out_size)`
- `rp_same_site` (function) `src/request_policy.c:134` `int rp_same_site(const char *top_level_url, const char *request_url)`
- `rp_evaluate` (function) `src/request_policy.c:143` `rp_decision rp_evaluate(const char *top_level_url, const char *request_url)`
- `hdr_lower` (function) `src/request_policy.c:162` `static int hdr_lower(int c)`
- `hdr_name_ieq` (function) `src/request_policy.c:164` `static int hdr_name_ieq(const char *a, size_t alen, const char *lit)`
- `hdr_name_has_prefix` (function) `src/request_policy.c:171` `static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit)`
- `hdr_token_char` (function) `src/request_policy.c:178` `static int hdr_token_char(unsigned char c)`
- `hdr_forbidden` (function) `src/request_policy.c:184` `static int hdr_forbidden(const char *n, size_t len)` -- static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit) { size_t n = strlen(lit); if (alen < n)...
- `rp_sanitize_request_headers` (function) `src/request_policy.c:197` `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap)`
- `rp_headers_drop` (function) `src/request_policy.c:247` `void rp_headers_drop(char *lines, const char *name)`
- `rp_method_ok` (function) `src/request_policy.c:263` `int rp_method_ok(const char *m)`
- `rp_redirect_to_get` (function) `src/request_policy.c:274` `int rp_redirect_to_get(long code, const char *method)`

## src/resource_gate.c
Depends on: `include/resource_gate.h`
- `trim` (function) `src/resource_gate.c:11` `static span trim(const char *p, size_t n)`
- `is` (function) `src/resource_gate.c:17` `static int is(span s, const char *word)`
- `header` (function) `src/resource_gate.c:22` `static span header(const char *lines, const char *name, int *count)` -- typedef struct { const char *p; size_t n; } span; static span trim(const char *p, size_t n) { while (n > 0 &&...
- `is_js` (function) `src/resource_gate.c:35` `static int is_js(span t)`
- `type_ok` (function) `src/resource_gate.c:47` `static int type_ok(rqm_dest dest, const char *ctype, const char *headers)`
- `policy_ok` (function) `src/resource_gate.c:60` `static int policy_ok(rqm_dest dest, const char *initiator, const char *url, const char *headers)`
- `rsg_admits` (function) `src/resource_gate.c:71` `int rsg_admits(rqm_dest dest, const char *initiator, const char *url, const char *ctype, const ch...`
- `rsg_coop` (function) `src/resource_gate.c:75` `rsg_coop_policy rsg_coop(const char *headers)`
- `rsg_coop_keeps` (function) `src/resource_gate.c:88` `int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next...`
- `rsg_coop_hop` (function) `src/resource_gate.c:96` `void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers)`
- `rsg_coop_keeps_via` (function) `src/resource_gate.c:102` `int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_h...`

## src/scroll_req.c
Depends on: `include/scroll_req.h`
- `clamp_coord` (function) `src/scroll_req.c:10` `static int32_t clamp_coord(double v)`
- `clamp_count` (function) `src/scroll_req.c:17` `static int32_t clamp_count(size_t n)`
- `srq_encode` (function) `src/scroll_req.c:21` `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])`
- `coord_ok` (function) `src/scroll_req.c:33` `static int coord_ok(int32_t v)`
- `srq_decode` (function) `src/scroll_req.c:37` `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)`
- `element_scroll` (function) `src/scroll_req.c:60` `static double element_scroll(int block, double cur, double h, double pt, double pb,
             ...` -- The element's scroll for one block alignment inside the optimal viewing region * [scroll + pt, scroll + h - pb]...
- `srq_target` (function) `src/scroll_req.c:80` `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom,
            ...`
- `srq_smooth` (function) `src/scroll_req.c:110` `int srq_smooth(const srq_req *r, int root_smooth)`

## src/secure_fetch.c
Depends on: `include/anti_fp.h`, `include/cookie_jar.h`, `include/header_ops.h`, `include/net_guard.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`, `include/url_clean.h`, `include/wire_tls.h`, `include/xfer_loop.h`
- `ci_starts_with` (function) `src/secure_fetch.c:55` `static int ci_starts_with(const char *haystack, const char *prefix)` -- /* --- small helpers (no libc locale dependence) --- static int ci_equal(const char *a, const char *b) { while (*a...
- `ci_index` (function) `src/secure_fetch.c:67` `static long ci_index(const char *haystack, const char *needle)` -- /* Case-insensitive: does haystack start with prefix? static int ci_starts_with(const char *haystack, const char...
- `sf_global_init` (function) `src/secure_fetch.c:76` `void sf_global_init(void)`
- `top_of` (function) `src/secure_fetch.c:84` `static const char *top_of(const sf_config *c)`
- `circuit_make` (function) `src/secure_fetch.c:89` `static void circuit_make(void)`
- `circuit_secret` (function) `src/secure_fetch.c:94` `static const char *circuit_secret(void)`
- `sf_config_default` (function) `src/secure_fetch.c:99` `sf_config sf_config_default(void)`
- `header_value_clean` (function) `src/secure_fetch.c:133` `static int header_value_clean(const char *s)` -- c.nav_scripted = 0; c.share_referrer = 0; c.progress_ctx = NULL; c.progress_cb = NULL; c.cancel_ctx = NULL...
- `sf_user_agent_or_default` (function) `src/secure_fetch.c:139` `const char *sf_user_agent_or_default(const char *ua)`
- `sf_accept_language_or_default` (function) `src/secure_fetch.c:143` `const char *sf_accept_language_or_default(const char *lang)`
- `sf_impersonate_kex_groups` (function) `src/secure_fetch.c:147` `const char *sf_impersonate_kex_groups(void)`
- `sf_impersonate_tls13_ciphers` (function) `src/secure_fetch.c:148` `const char *sf_impersonate_tls13_ciphers(void)`
- `sf_validate_url` (function) `src/secure_fetch.c:152` `sf_status sf_validate_url(const char *url)`
- `sf_url_is_http` (function) `src/secure_fetch.c:160` `static int sf_url_is_http(const char *url)` -- Nonzero iff url is "http://host..." (case-insensitive) with a non-empty host.
- `sf_check_tls_version` (function) `src/secure_fetch.c:172` `sf_status sf_check_tls_version(const char *negotiated_version)`
- `sf_check_group_is_pq` (function) `src/secure_fetch.c:177` `sf_status sf_check_group_is_pq(const char *negotiated_group)`
- `sf_check_chain_policy` (function) `src/secure_fetch.c:186` `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
- `sf_enforce_policy` (function) `src/secure_fetch.c:196` `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
- `copy_checked` (function) `src/secure_fetch.c:227` `static int copy_checked(char *dst, size_t dstsz, const char *src)`
- `sf_is_redirect_code` (function) `src/secure_fetch.c:236` `int sf_is_redirect_code(long http_code)`
- `sf_document_url` (function) `src/secure_fetch.c:243` `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
- `sf_header_value` (function) `src/secure_fetch.c:247` `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
- `sf_parse_location_header` (function) `src/secure_fetch.c:269` `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
- `sf_resolve_redirect` (function) `src/secure_fetch.c:287` `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
- `module` (function) `src/secure_fetch.c:292` `* pure url module (DRY);`
- `sf_ci_prefix` (function) `src/secure_fetch.c:299` `static int sf_ci_prefix(const char *s, const char *p)` -- Reference resolution + the https-only / no-downgrade policy live in the pure url module (DRY); a redirect is just a...
- `sf_response_free` (function) `src/secure_fetch.c:339` `void sf_response_free(sf_response *resp)`
- `progress` (function) `src/secure_fetch.c:378` `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
- `copy_bounded` (function) `src/secure_fetch.c:433` `static void copy_bounded(char *dst, size_t dstsz, const char *src)`
- `get_negotiated_group_name` (function) `src/secure_fetch.c:444` `static const char *get_negotiated_group_name(SSL *ssl)` -- static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len); static void...
- `database` (function) `src/secure_fetch.c:448` `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
- `group` (function) `src/secure_fetch.c:462` `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
- `tls_capture_try` (function) `src/secure_fetch.c:477` `static void tls_capture_try(tls_capture *cap)` -- nid = SSL_get_shared_group(ssl, 0); #endif if (nid == 0) { return NULL; /* There is no negotiated group (e.g., TLS...
- `tls_capture_from_ssl` (function) `src/secure_fetch.c:487` `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)` -- static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl); /* Idempotent: takes the TLS snapshot the first time...
- `this` (function) `src/secure_fetch.c:494` `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
- `keep_set_cookie` (function) `src/secure_fetch.c:513` `static void keep_set_cookie(fetch_ctx *ctx, const char *line, size_t n)`
- `header_cb` (function) `src/secure_fetch.c:527` `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` -- Fires for every HTTP response (status line + headers) even when there is no * body, so it is the reliable point to...
- `write_cb` (function) `src/secure_fetch.c:586` `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)`
- `name_is_pq_sig` (function) `src/secure_fetch.c:618` `static int name_is_pq_sig(int pknid)` -- if (grown == NULL) { sink->overflow = 2; /* OOM marker return 0; } sink->data = grown; sink->cap = newcap; }...
- `inspect_chain` (function) `src/secure_fetch.c:628` `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` -- Walks the verified chain into *info. sigbuf receives the leaf signature alg name. * Returns 0 on success, nonzero if...
- `refused` (function) `src/secure_fetch.c:686` `* a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, cons...`
- `sf_guard_opensocket` (function) `src/secure_fetch.c:713` `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                   ...` -- CURLOPT_OPENSOCKETFUNCTION: judged on the RESOLVED address before a socket exists, so a refused request sends...
- `sf_guard_prereq` (function) `src/secure_fetch.c:740` `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
           ...` -- CURLOPT_PREREQFUNCTION: the same decision on the peer of the connection actually used, which covers one REUSED from...
- `add_header` (function) `src/secure_fetch.c:816` `static int add_header(struct curl_slist **h, const char *line)` -- Appends one header line without losing the list on OOM (the plain "h = curl_slist_append(h, ...)" idiom dropped the...
- `sf_accept_encoding` (function) `src/secure_fetch.c:824` `static const char *sf_accept_encoding(void)` -- Appends one header line without losing the list on OOM (the plain "h = curl_slist_append(h, ...)" idiom dropped the...
- `add_header_kv` (function) `src/secure_fetch.c:830` `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)`
- `sf_add_request_meta` (function) `src/secure_fetch.c:839` `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...` -- What the request is for and who asks (spec/req_meta.md): Referer, Origin, Sec-Fetch-*, Priority. * A redirect hop...
- `sf_trace_headers` (function) `src/secure_fetch.c:866` `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)` -- } else if (rqm_origin(from, url, local->dest, method, local->share_referrer, val, sizeof val) && add_header_kv(hdrs...
- `sf_ssl_ctx_cb` (function) `src/secure_fetch.c:878` `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)` -- Every connection's SSL_CTX: Firefox's ClientHello, and for a WebSocket the TLS snapshot hook. * A profile OpenSSL...
- `sf_setup_handle` (function) `src/secure_fetch.c:896` `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...` -- The ONE place a curl handle is configured for a request (spec/secure_fetch.md): URL, realm proxy, TLS floor + KE...
- `list` (function) `src/secure_fetch.c:942` `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...`
- `redirect` (function) `src/secure_fetch.c:991` `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
- `lines_put` (function) `src/secure_fetch.c:1044` `static void lines_put(char *out, size_t cap, size_t *n, const char *name, const char *value)`
- `sf_header_lines` (function) `src/secure_fetch.c:1051` `static char *sf_header_lines(const struct curl_slist *h, const char *url, const sf_config *local,...` -- p = (eol != NULL) ? eol + 1 : p + n; } } return sf_add_request_meta(hdrs, url, local, method) == 0 ?
- `sf_perform_once` (function) `src/secure_fetch.c:1104` `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,
       ...` -- The shared request engine for sf_get and sf_post.
- `strcmp` (function) `src/secure_fetch.c:1169` `&& strcmp(method, "PATCH") != 0)`
- `configuration` (function) `src/secure_fetch.c:1223` `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...`
- `sf_perform` (function) `src/secure_fetch.c:1325` `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...` -- A served delegated credential aborts the handshake (OpenSSL cannot verify one): try once more * without announcing it.
- `sf_get` (function) `src/secure_fetch.c:1334` `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
- `sf_post` (function) `src/secure_fetch.c:1338` `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
- `sf_rcache_clear` (function) `src/secure_fetch.c:1368` `void sf_rcache_clear(void)`
- `sf_rcache_set_backing` (function) `src/secure_fetch.c:1379` `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
- `rcache_put_ram` (function) `src/secure_fetch.c:1387` `static int rcache_put_ram(const char *from, const char *to, time_t now)`
- `sf_rcache_put` (function) `src/secure_fetch.c:1406` `int sf_rcache_put(const char *from, const char *to, time_t now)`
- `sf_rcache_get` (function) `src/secure_fetch.c:1416` `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
- `hop_drop_header` (function) `src/secure_fetch.c:1452` `static int hop_drop_header(sf_hop *h, const char *name)`
- `hop_to` (function) `src/secure_fetch.c:1466` `static sf_status hop_to(sf_hop *h, const char *from, const char *to, const char *method, const sf...` -- The request goes on from `from` to `to`, asked with `method`: remote content caused it, not the user, and what...
- `sf_get_follow` (function) `src/secure_fetch.c:1481` `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
- `redirect_key` (function) `src/secure_fetch.c:1493` `static void redirect_key(const char *url, const sf_config *cfg, char out[SF_MAX_URL])` -- What a permanent redirect of url is remembered under: the jar's site too, or a tracker that sends each * visitor to...
- `get_follow` (function) `src/secure_fetch.c:1500` `static sf_status get_follow(sf_hop *hop, const char *url, sf_response *out, int max_redirects)`
- `ws_ssl_info_cb` (function) `src/secure_fetch.c:1573` `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)` -- An upgraded (CONNECT_ONLY) connection never runs the header callback that snapshots TLS for a fetch, and curl no...
- `sf_ws_url_check` (function) `src/secure_fetch.c:1588` `sf_status sf_ws_url_check(const char *url)`
- `ws_free` (function) `src/secure_fetch.c:1600` `static void ws_free(sf_ws *ws)`
- `sf_ws_open` (function) `src/secure_fetch.c:1609` `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
- `sf_ws_send` (function) `src/secure_fetch.c:1672` `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
- `sf_ws_recv` (function) `src/secure_fetch.c:1695` `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
- `sf_ws_fd` (function) `src/secure_fetch.c:1717` `int sf_ws_fd(const sf_ws *ws)`
- `sf_ws_close` (function) `src/secure_fetch.c:1724` `void sf_ws_close(sf_ws *ws)`
- `sf_may_resend` (function) `src/secure_fetch.c:1735` `int sf_may_resend(int idempotent, int request_sent)`
- `sf_fallback_policy` (function) `src/secure_fetch.c:1739` `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
- `sf_downgrade_of` (function) `src/secure_fetch.c:1760` `static int sf_downgrade_of(sf_policy p)`
- `sf_attempt_get` (function) `src/secure_fetch.c:1769` `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
- `sf_attempt_post` (function) `src/secure_fetch.c:1775` `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
- `sf_navigable` (function) `src/secure_fetch.c:1780` `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
           ...`
- `sf_get_follow_navigable` (function) `src/secure_fetch.c:1802` `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
- `sf_post_navigable` (function) `src/secure_fetch.c:1807` `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`
- `hop_becomes_get` (function) `src/secure_fetch.c:1815` `static int hop_becomes_get(sf_hop *h)` -- sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out, int *downgraded, int...
- `request_follow` (function) `src/secure_fetch.c:1826` `static sf_status request_follow(sf_hop *h, const char *url, const char *method, const void *body,...` -- Each hop runs its own fallback ladder: starting over from the first URL would send again a * request that the first...
- `sf_request_navigable` (function) `src/secure_fetch.c:1856` `sf_status sf_request_navigable(const char *url, sf_config *cfg, const char *method,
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

## src/select_menu.c
Depends on: `include/select_menu.h`
- `put_clean` (function) `src/select_menu.c:11` `static void put_clean(char *o, const char *s, size_t n)`
- `sm_append` (function) `src/select_menu.c:15` `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_...`
- `next_record` (function) `src/select_menu.c:40` `static int next_record(const char **p, sm_opt *o)` -- char *o = b->s + b->n; o++ = (char)('0' + (flags & SM_FLAGS)); put_clean(o, value, vlen); o += vlen; o++ =...
- `sm_parse` (function) `src/select_menu.c:57` `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap)`
- `sm_current` (function) `src/select_menu.c:70` `int sm_current(const char *opts, int choice, sm_opt *out)`
- `sm_pickable` (function) `src/select_menu.c:85` `int sm_pickable(const sm_opt *o)`
- `sm_step` (function) `src/select_menu.c:87` `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps)`
- `low` (function) `src/select_menu.c:100` `static char low(char c)`
- `sm_type` (function) `src/select_menu.c:102` `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len)`
- `sm_place` (function) `src/select_menu.c:117` `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h,
 ...`
- `sm_scroll` (function) `src/select_menu.c:139` `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row)`
- `sm_row_at` (function) `src/select_menu.c:146` `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py)`

## src/settings_page.c
Depends on: `include/settings_page.h`, `include/utf8_step.h`
- `stp_cat_name` (function) `src/settings_page.c:45` `const char *stp_cat_name(stp_cat c)`
- `stp_cat_title` (function) `src/settings_page.c:49` `const char *stp_cat_title(stp_cat c)`
- `stp_list_file` (function) `src/settings_page.c:53` `const char *stp_list_file(stp_list l)`
- `stp_cat_from_query` (function) `src/settings_page.c:57` `stp_cat stp_cat_from_query(const char *query)`
- `stp_line_h` (function) `src/settings_page.c:69` `double stp_line_h(stp_font f)`
- `stp_wrap` (function) `src/settings_page.c:78` `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len)`
- `add` (function) `src/settings_page.c:114` `static stp_item *add(builder *b, stp_kind k, stp_act act, int arg, stp_rect r)`
- `fold` (function) `src/settings_page.c:128` `static char fold(char c)`
- `match` (function) `src/settings_page.c:130` `static void match(builder *b, const char *text)`
- `height_of` (function) `src/settings_page.c:139` `static double height_of(const builder *b, const char *s, double w, stp_font f)`
- `text_row` (function) `src/settings_page.c:149` `static void text_row(builder *b, stp_kind k, stp_font f, const char *text)`
- `open_group` (function) `src/settings_page.c:159` `static void open_group(builder *b, const char *title, const char *hint)`
- `close_group` (function) `src/settings_page.c:178` `static void close_group(builder *b)`
- `choice` (function) `src/settings_page.c:194` `static void choice(builder *b, stp_kind k, stp_act act, int arg, int on, const char *label, const...` -- b->o->n = b->g_n; b->y = b->g_y; return; } b->titled = 1; b->y += PAD_CARD_Y; if (b->g_card < b->o->n) { stp_item *c...
- `opt` (function) `src/settings_page.c:205` `static void opt(builder *b, stp_opt o, const char *label, const char *sub)`
- `fact` (function) `src/settings_page.c:209` `static void fact(builder *b, const char *text)`
- `shortcut` (function) `src/settings_page.c:218` `static void shortcut(builder *b, const char *keys, const char *what)`
- `flow_open` (function) `src/settings_page.c:230` `static flow flow_open(builder *b)`
- `flow_put` (function) `src/settings_page.c:235` `static stp_item *flow_put(builder *b, flow *f, stp_kind k, stp_act act, int arg, double w, const ...`
- `flow_close` (function) `src/settings_page.c:246` `static void flow_close(builder *b)`
- `button` (function) `src/settings_page.c:248` `static stp_item *button(builder *b, flow *f, stp_act act, int arg, const char *label)`
- `field` (function) `src/settings_page.c:253` `static void field(builder *b, stp_field id, const char *label, const char *placeholder)`
- `cat_general` (function) `src/settings_page.c:264` `static void cat_general(builder *b)`
- `cat_sites` (function) `src/settings_page.c:299` `static void cat_sites(builder *b)`
- `cat_privacy` (function) `src/settings_page.c:349` `static void cat_privacy(builder *b)`
- `cat_network` (function) `src/settings_page.c:384` `static void cat_network(builder *b)`
- `cat_identity` (function) `src/settings_page.c:403` `static void cat_identity(builder *b)`
- `stp_store_url` (function) `src/settings_page.c:426` `const char *stp_store_url(int store)`
- `cat_extensions` (function) `src/settings_page.c:434` `static void cat_extensions(builder *b)`
- `cat_about` (function) `src/settings_page.c:472` `static void cat_about(builder *b)`
- `build_cat` (function) `src/settings_page.c:504` `static void build_cat(builder *b, stp_cat c)`
- `sane` (function) `src/settings_page.c:518` `static double sane(double v)`
- `stp_build` (function) `src/settings_page.c:520` `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout ...`
- `stp_hit` (function) `src/settings_page.c:568` `const stp_item *stp_hit(const stp_layout *l, double x, double y)`
- `stp_step` (function) `src/settings_page.c:579` `int stp_step(const stp_layout *l, int from, int dir)`
- `stp_find` (function) `src/settings_page.c:590` `int stp_find(const stp_layout *l, int act, int arg)`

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
- `shc_probe_match` (function) `src/sheet_cache.c:49` `static int shc_probe_match(void *ctx, const struct css_sel *sel)`
- `shc_queries_free` (function) `src/sheet_cache.c:69` `static void shc_queries_free(shc_query *q, size_t n)`
- `shc_dup` (function) `src/sheet_cache.c:74` `static char *shc_dup(const char *src, size_t len)`
- `shc_sheet_destroy` (function) `src/sheet_cache.c:83` `static void shc_sheet_destroy(shc_sheet *s)`
- `shc_new` (function) `src/sheet_cache.c:92` `shc_cache *shc_new(size_t max_text_bytes)`
- `shc_release` (function) `src/sheet_cache.c:99` `void shc_release(shc_sheet *s)`
- `shc_free` (function) `src/sheet_cache.c:104` `void shc_free(shc_cache *c)`
- `shc_css` (function) `src/sheet_cache.c:110` `const css_sheet *shc_css(const shc_sheet *s)`
- `shc_current` (function) `src/sheet_cache.c:114` `const css_sheet *shc_current(const shc_cache *c)`
- `shc_current_text` (function) `src/sheet_cache.c:118` `const char *shc_current_text(const shc_cache *c, size_t *len)`
- `shc_stats_get` (function) `src/sheet_cache.c:124` `void shc_stats_get(const shc_cache *c, shc_stats *out)`
- `shc_key_matches` (function) `src/sheet_cache.c:130` `static int shc_key_matches(const shc_sheet *s, const shc_key *k)`
- `shc_key_store` (function) `src/sheet_cache.c:152` `static int shc_key_store(shc_sheet *s, const shc_key *k)` -- Copies the static key into *s.
- `shc_set_clock` (function) `src/sheet_cache.c:176` `void shc_set_clock(shc_cache *c, uint64_t (*now_us)(void))`
- `shc_acquire` (function) `src/sheet_cache.c:180` `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)`

## src/shims/clone.js
Depends on: `src/shims/platform.js`
Imported by: `src/shims/platform.js`, `src/shims/worker.js`
- `fail` (function) `src/shims/clone.js:8`
- `plain` (function) `src/shims/clone.js:12` -- Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and * windows.
- `platform` (function) `src/shims/clone.js:24` -- const known = new WeakMap(), ERR = ['Error', 'EvalError', 'RangeError', 'ReferenceError', 'SyntaxError'...
- `kind` (function) `src/shims/clone.js:40`
- `transfers` (function) `src/shims/clone.js:49` -- return undefined; } /* The kind of a value, with the brand of the builtin behind its tag checked. const BRAND = {...
- `clone` (function) `src/shims/clone.js:63` -- function transfers(list, self) { const ports = [], bufs = [], seen = new Set(); if (list === undefined || list ===...
- `put` (function) `src/shims/clone.js:69` -- if (g.MessagePort && t instanceof g.MessagePort) ports.push(t); else if (call(OTS, t) === '[object ArrayBuffer]') {...
- `copy` (function) `src/shims/clone.js:70`
- `json` (function) `src/shims/clone.js:114`
- `set` (function) `src/shims/clone.js:160`
- `build` (function) `src/shims/clone.js:163`

## src/shims/dom_more.js
- `num` (function) `src/shims/dom_more.js:6`
- `attr` (function) `src/shims/dom_more.js:7`
- `setNum` (function) `src/shims/dom_more.js:8`
- `list` (function) `src/shims/dom_more.js:9`
- `min` (method) `src/shims/dom_more.js:13`
- `max` (method) `src/shims/dom_more.js:14`
- `value` (method) `src/shims/dom_more.js:15`
- `low` (method) `src/shims/dom_more.js:16`
- `high` (method) `src/shims/dom_more.js:17`
- `optimum` (method) `src/shims/dom_more.js:18`
- `VideoPlaybackQuality.constructor` (method) `src/shims/dom_more.js:33`
- `VideoPlaybackQuality.creationTime` (method) `src/shims/dom_more.js:34`
- `VideoPlaybackQuality.fastSeek` (method) `src/shims/dom_more.js:41`
- `VideoPlaybackQuality.defaultMuted` (method) `src/shims/dom_more.js:42`
- `VideoPlaybackQuality.preservesPitch` (method) `src/shims/dom_more.js:43`
- `VideoPlaybackQuality.mediaKeys` (method) `src/shims/dom_more.js:44`
- `VideoPlaybackQuality.caretRangeFromPoint` (method) `src/shims/dom_more.js:49`
- `VideoPlaybackQuality.replaceChildren` (method) `src/shims/dom_more.js:55`
- `VideoPlaybackQuality.moveBefore` (method) `src/shims/dom_more.js:56`
- `DOMPointReadOnly.constructor` (method) `src/shims/dom_more.js:65`
- `DOMPointReadOnly.fromPoint` (method) `src/shims/dom_more.js:66`
- `DOMPointReadOnly.matrixTransform` (method) `src/shims/dom_more.js:67`
- `DOMPointReadOnly.toJSON` (method) `src/shims/dom_more.js:68`
- `read` (function) `src/shims/dom_more.js:116`

## src/shims/event_source.js
- `EventSource.constructor` (method) `src/shims/event_source.js:8`
- `EventSource.url` (method) `src/shims/event_source.js:9`
- `EventSource.#fail` (method) `src/shims/event_source.js:10`
- `EventSource.#again` (method) `src/shims/event_source.js:11` -- fail() { V.get(this).state = 2; this.dispatchEvent(new g.Event('error')); }
- `EventSource.#open` (method) `src/shims/event_source.js:12` -- fail() { V.get(this).state = 2; this.dispatchEvent(new g.Event('error')); } again() { const s = V.get(this); if...
- `EventSource.#feed` (method) `src/shims/event_source.js:18`

## src/shims/font_face.js
- `clean` (function) `src/shims/font_face.js:17` -- downloads it through its own gate (spec/webfont.md).
- `source` (function) `src/shims/font_face.js:22`
- `urls` (function) `src/shims/font_face.js:27`
- `embedded` (function) `src/shims/font_face.js:32`
- `FontFace.constructor` (method) `src/shims/font_face.js:43`
- `FontFace.family` (method) `src/shims/font_face.js:59`
- `FontFace.family` (method) `src/shims/font_face.js:60`
- `FontFace.status` (method) `src/shims/font_face.js:61`
- `FontFace.loaded` (method) `src/shims/font_face.js:62`
- `FontFace.load` (method) `src/shims/font_face.js:63`
- `settle` (function) `src/shims/font_face.js:83`
- `rule` (function) `src/shims/font_face.js:88`
- `reset` (function) `src/shims/font_face.js:99`
- `touch` (function) `src/shims/font_face.js:100`
- `FontFaceSet.constructor` (method) `src/shims/font_face.js:103`
- `FontFaceSet.add` (method) `src/shims/font_face.js:104`
- `FontFaceSet.delete` (method) `src/shims/font_face.js:115`
- `FontFaceSet.clear` (method) `src/shims/font_face.js:116`
- `FontFaceSet.has` (method) `src/shims/font_face.js:117`
- `FontFaceSet.size` (method) `src/shims/font_face.js:118`
- `FontFaceSet.entries` (method) `src/shims/font_face.js:119`
- `FontFaceSet.keys` (method) `src/shims/font_face.js:120`
- `FontFaceSet.values` (method) `src/shims/font_face.js:121`
- `FontFaceSet.forEach` (method) `src/shims/font_face.js:122`
- `FontFaceSet.ready` (method) `src/shims/font_face.js:124`
- `FontFaceSet.status` (method) `src/shims/font_face.js:125`
- `FontFaceSet.check` (method) `src/shims/font_face.js:126`
- `FontFaceSet.load` (method) `src/shims/font_face.js:127`
- `named` (function) `src/shims/font_face.js:130` -- clear() { if (faces.size) touch(); faces.clear(); } has(f) { return faces.has(f); } get size() { return faces.size...
- `fire` (function) `src/shims/font_face.js:137`
- `FontFaceSet.loading` (method) `src/shims/font_face.js:139`
- `FontFaceSet.settled` (method) `src/shims/font_face.js:144`

## src/shims/fullscreen.js
Imported by: `src/shims/members.js`
- `allowed` (function) `src/shims/fullscreen.js:10`
- `fire` (function) `src/shims/fullscreen.js:13`
- `top` (function) `src/shims/fullscreen.js:14`
- `refuse` (function) `src/shims/fullscreen.js:17`
- `laid` (function) `src/shims/fullscreen.js:20`
- `enter` (function) `src/shims/fullscreen.js:24`
- `left` (function) `src/shims/fullscreen.js:31`
- `requestFullscreen` (method) `src/shims/fullscreen.js:45`
- `fullscreenEnabled` (method) `src/shims/fullscreen.js:53`
- `exitFullscreen` (method) `src/shims/fullscreen.js:54`

## src/shims/inline_handler.js
- `bodyOf` (function) `src/shims/inline_handler.js:9`
- `compile` (function) `src/shims/inline_handler.js:12` -- Event handler content attributes (spec/js_dom.md "Manejadores en línea"): on<type>="..." compiled when it is * first...
- `on` (function) `src/shims/inline_handler.js:16`

## src/shims/kit.js
- `mix` (function) `src/shims/kit.js:7`
- `guard` (method) `src/shims/kit.js:19`
- `err` (method) `src/shims/kit.js:20`
- `expose` (method) `src/shims/kit.js:22` -- if (!target) return; for (const k of Reflect.ownKeys(members)) { const d = gopd(members, k); d.enumerable = typeof k...
- `fill` (method) `src/shims/kit.js:37` -- name = name || C.name; for (const o of [C.prototype, C]) { for (const k of Object.getOwnPropertyNames(o)) { if (k...
- `constants` (method) `src/shims/kit.js:42`
- `handlers` (method) `src/shims/kit.js:46` -- def(g, name, { value: C, writable: true, configurable: true, enumerable: false }); return C; }, mix, /* Members only...
- `mix` (method) `src/shims/kit.js:49`
- `proto` (method) `src/shims/kit.js:63`
- `later` (method) `src/shims/kit.js:64`
- `lc` (method) `src/shims/kit.js:65`

## src/shims/members.js
Depends on: `src/shims/fullscreen.js`
- `own` (function) `src/shims/members.js:6`
- `member` (function) `src/shims/members.js:17`
- `declare` (function) `src/shims/members.js:24` -- Area: 's hreflang;b noHref', DList: 'b compact', Directory: 'b compact', Menu: 'b compact', Legend: 's align', Font...
- `word` (function) `src/shims/members.js:29`
- `willValidate` (method) `src/shims/members.js:38`
- `validity` (method) `src/shims/members.js:39`
- `contentDocument` (method) `src/shims/members.js:40`
- `mozFullScreen` (method) `src/shims/members.js:48`
- `mozCancelFullScreen` (method) `src/shims/members.js:49`
- `releaseCapture` (method) `src/shims/members.js:50`
- `activeViewTransition` (method) `src/shims/members.js:51`
- `clonable` (method) `src/shims/members.js:55`
- `pictureInPictureElement` (method) `src/shims/members.js:56`
- `styleSheets` (method) `src/shims/members.js:57`
- `elementsFromPoint` (method) `src/shims/members.js:58`
- `scrollByLines` (method) `src/shims/members.js:97`
- `dump` (method) `src/shims/members.js:98`

## src/shims/motion.js
- `nameOf` (function) `src/shims/motion.js:12`

## src/shims/perf.js
- `perf` (function) `src/shims/perf.js:6`
- `now` (function) `src/shims/perf.js:7`
- `PerformanceEntry.constructor` (method) `src/shims/perf.js:9`
- `PerformanceEntry.name` (method) `src/shims/perf.js:10`
- `PerformanceEntry.startTime` (method) `src/shims/perf.js:11`
- `PerformanceEntry.toJSON` (method) `src/shims/perf.js:12`
- `PerformanceMark.constructor` (method) `src/shims/perf.js:15`
- `PerformanceMark.detail` (method) `src/shims/perf.js:21`
- `byTime` (function) `src/shims/perf.js:32`
- `PerformanceObserverEntryList.getEntries` (method) `src/shims/perf.js:35` -- l; constructor(k, l) { K.guard(k); this.#l = l.slice().sort(byTime); }
- `PerformanceObserverEntryList.getEntriesByType` (method) `src/shims/perf.js:36`
- `PerformanceObserverEntryList.getEntriesByName` (method) `src/shims/perf.js:37`
- `flush` (function) `src/shims/perf.js:41`
- `wake` (function) `src/shims/perf.js:42`
- `PerformanceObserver.constructor` (method) `src/shims/perf.js:44`
- `PerformanceObserver.observe` (method) `src/shims/perf.js:45`
- `PerformanceObserver.disconnect` (method) `src/shims/perf.js:55`
- `PerformanceObserver.takeRecords` (method) `src/shims/perf.js:56`
- `PerformanceObserver.supportedEntryTypes` (method) `src/shims/perf.js:57`
- `push` (function) `src/shims/perf.js:60`
- `navigation` (function) `src/shims/perf.js:64`
- `at` (function) `src/shims/perf.js:72`
- `clear` (function) `src/shims/perf.js:80`
- `PerformanceObserver.getEntries` (method) `src/shims/perf.js:82`
- `PerformanceObserver.getEntriesByType` (method) `src/shims/perf.js:83`
- `PerformanceObserver.getEntriesByName` (method) `src/shims/perf.js:84`
- `PerformanceObserver.mark` (method) `src/shims/perf.js:85`
- `PerformanceObserver.measure` (method) `src/shims/perf.js:86`
- `PerformanceObserver.clearMarks` (method) `src/shims/perf.js:92`
- `PerformanceObserver.eventCounts` (method) `src/shims/perf.js:93`
- `PerformanceObserver.toJSON` (method) `src/shims/perf.js:94`


Next: [API_p28.md](API_p28.md)
