# Symbols (page 27 of 42)
Previous: [SYMBOLS_p26.md](SYMBOLS_p26.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `sf_accept_encoding` | function | `src/secure_fetch.c:846` | `static const char *sf_accept_encoding(void)` |
| `sf_accept_language_or_default` | function | `src/secure_fetch.c:163` | `const char *sf_accept_language_or_default(const char *lang)` |
| `sf_add_request_meta` | function | `src/secure_fetch.c:869` | `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...` |
| `sf_attempt_get` | function | `src/secure_fetch.c:1825` | `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,         ...` |
| `sf_attempt_post` | function | `src/secure_fetch.c:1831` | `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_check_chain_policy` | function | `src/secure_fetch.c:206` | `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)` |
| `sf_check_group_is_pq` | function | `src/secure_fetch.c:197` | `sf_status sf_check_group_is_pq(const char *negotiated_group)` |
| `sf_check_tls_version` | function | `src/secure_fetch.c:192` | `sf_status sf_check_tls_version(const char *negotiated_version)` |
| `sf_ci_prefix` | function | `src/secure_fetch.c:319` | `static int sf_ci_prefix(const char *s, const char *p)` |
| `sf_config_default` | function | `src/secure_fetch.c:118` | `sf_config sf_config_default(void)` |
| `sf_cookies_for` | function | `src/secure_fetch.c:862` | `static ck_samesite sf_cookies_for(const char *url, const sf_config *local, const char *method)` |
| `sf_document_url` | function | `src/secure_fetch.c:263` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)` |
| `sf_downgrade_of` | function | `src/secure_fetch.c:1816` | `static int sf_downgrade_of(sf_policy p)` |
| `sf_enforce_policy` | function | `src/secure_fetch.c:216` | `sf_status sf_enforce_policy(const char *tls_version, const char *group,                          ...` |
| `sf_fallback_policy` | function | `src/secure_fetch.c:1793` | `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)` |
| `sf_get` | function | `src/secure_fetch.c:1375` | `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)` |
| `sf_get_follow` | function | `src/secure_fetch.c:1533` | `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,                 ...` |
| `sf_get_follow_navigable` | function | `src/secure_fetch.c:1858` | `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,             ...` |
| `sf_global_init` | function | `src/secure_fetch.c:95` | `void sf_global_init(void)` |
| `sf_guard_opensocket` | function | `src/secure_fetch.c:734` | `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,                    ...` |
| `sf_guard_prereq` | function | `src/secure_fetch.c:761` | `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,            ...` |
| `sf_header_lines` | function | `src/secure_fetch.c:1089` | `static char *sf_header_lines(const struct curl_slist *h, const char *url, const sf_config *local,...` |
| `sf_header_value` | function | `src/secure_fetch.c:267` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)` |
| `sf_hop` | struct | `src/secure_fetch.c:1487` | `` |
| `sf_impersonate_kex_groups` | function | `src/secure_fetch.c:167` | `const char *sf_impersonate_kex_groups(void)` |
| `sf_impersonate_tls13_ciphers` | function | `src/secure_fetch.c:168` | `const char *sf_impersonate_tls13_ciphers(void)` |
| `sf_is_redirect_code` | function | `src/secure_fetch.c:256` | `int sf_is_redirect_code(long http_code)` |
| `sf_may_resend` | function | `src/secure_fetch.c:1789` | `int sf_may_resend(int idempotent, int request_sent)` |
| `sf_navigable` | function | `src/secure_fetch.c:1836` | `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,            ...` |
| `sf_parse_location_header` | function | `src/secure_fetch.c:289` | `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)` |
| `sf_perform` | function | `src/secure_fetch.c:1366` | `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,             ...` |
| `sf_perform_once` | function | `src/secure_fetch.c:1142` | `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_post` | function | `src/secure_fetch.c:1379` | `sf_status sf_post(const char *url, const sf_config *cfg,                   const void *body, size...` |
| `sf_post_navigable` | function | `src/secure_fetch.c:1863` | `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,                   ...` |
| `sf_rcache_clear` | function | `src/secure_fetch.c:1409` | `void sf_rcache_clear(void)` |
| `sf_rcache_entry` | struct | `src/secure_fetch.c:1398` | `` |
| `sf_rcache_get` | function | `src/secure_fetch.c:1457` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)` |
| `sf_rcache_put` | function | `src/secure_fetch.c:1447` | `int sf_rcache_put(const char *from, const char *to, time_t now)` |
| `sf_rcache_set_backing` | function | `src/secure_fetch.c:1420` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)` |
| `sf_request_navigable` | function | `src/secure_fetch.c:1912` | `sf_status sf_request_navigable(const char *url, sf_config *cfg, const char *method,              ...` |
| `sf_resolve_redirect` | function | `src/secure_fetch.c:307` | `sf_status sf_resolve_redirect(const char *base_url, const char *location,                        ...` |
| `sf_response_free` | function | `src/secure_fetch.c:359` | `void sf_response_free(sf_response *resp)` |
| `sf_setup_handle` | function | `src/secure_fetch.c:934` | `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,            ...` |
| `sf_ssl_ctx_cb` | function | `src/secure_fetch.c:914` | `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)` |
| `sf_trace_headers` | function | `src/secure_fetch.c:897` | `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)` |
| `sf_url_is_http` | function | `src/secure_fetch.c:180` | `static int sf_url_is_http(const char *url)` |
| `sf_user_agent_or_default` | function | `src/secure_fetch.c:159` | `const char *sf_user_agent_or_default(const char *ua)` |
| `sf_validate_url` | function | `src/secure_fetch.c:172` | `sf_status sf_validate_url(const char *url)` |
| `sf_ws` | struct | `src/secure_fetch.c:1633` | `` |
| `sf_ws_close` | function | `src/secure_fetch.c:1778` | `void sf_ws_close(sf_ws *ws)` |
| `sf_ws_fd` | function | `src/secure_fetch.c:1771` | `int sf_ws_fd(const sf_ws *ws)` |
| `sf_ws_open` | function | `src/secure_fetch.c:1661` | `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)` |
| `sf_ws_recv` | function | `src/secure_fetch.c:1749` | `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)` |
| `sf_ws_send` | function | `src/secure_fetch.c:1726` | `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)` |
| `sf_ws_url_check` | function | `src/secure_fetch.c:1640` | `sf_status sf_ws_url_check(const char *url)` |
| `sink` | type_alias | `src/secure_fetch.c:413` | `typedef struct fetch_ctx { body_sink sink;` |
| `strcmp` | function | `src/secure_fetch.c:1209` | `&& strcmp(method, "PATCH") != 0)` |
| `this` | function | `src/secure_fetch.c:515` | `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...` |
| `tls_capture` | struct | `src/secure_fetch.c:402` | `` |
| `tls_capture_from_ssl` | function | `src/secure_fetch.c:508` | `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)` |
| `tls_capture_try` | function | `src/secure_fetch.c:498` | `static void tls_capture_try(tls_capture *cap)` |
| `top_of` | function | `src/secure_fetch.c:103` | `static const char *top_of(const sf_config *c)` |
| `wiped_free` | function | `src/secure_fetch.c:70` | `static void wiped_free(void *p)` |
| `wiped_realloc` | function | `src/secure_fetch.c:75` | `static void *wiped_realloc(void *p, size_t n)` |
| `write_cb` | function | `src/secure_fetch.c:607` | `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)` |
| `ws_free` | function | `src/secure_fetch.c:1652` | `static void ws_free(sf_ws *ws)` |
| `ws_ssl_info_cb` | function | `src/secure_fetch.c:1625` | `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)` |
| `FAIL` | macro | `src/sel_syntax.c:9` | `#define FAIL` |
| `attribute` | function | `src/sel_syntax.c:139` | `static size_t attribute(const sx_in *in, size_t p)` |
| `balanced` | function | `src/sel_syntax.c:86` | `static size_t balanced(sx_in *in, size_t p, bool *nonempty)` |
| `complex_sel` | function | `src/sel_syntax.c:207` | `static size_t complex_sel(sx_in *in, size_t p, bool relative)` |
| `compound` | function | `src/sel_syntax.c:182` | `static size_t compound(sx_in *in, size_t p)` |
| `ends_compound` | function | `src/sel_syntax.c:175` | `static bool ends_compound(const sx_in *in, size_t p)` |
| `escape` | function | `src/sel_syntax.c:37` | `static size_t escape(const sx_in *in, size_t p)` |
| `ident` | function | `src/sel_syntax.c:56` | `static size_t ident(const sx_in *in, size_t p)` |
| `is_hex` | function | `src/sel_syntax.c:14` | `static bool is_hex(unsigned char c)` |
| `is_ws` | function | `src/sel_syntax.c:13` | `static bool is_ws(unsigned char c)` |
| `list` | function | `src/sel_syntax.c:227` | `static size_t list(sx_in *in, size_t p, bool nested, bool relative)` |
| `name_ch` | function | `src/sel_syntax.c:20` | `static bool name_ch(unsigned char c)` |
| `name_is` | function | `src/sel_syntax.c:106` | `static bool name_is(const sx_in *in, size_t a, size_t b, const char *w)` |
| `name_start` | function | `src/sel_syntax.c:17` | `static bool name_start(unsigned char c)` |
| `pseudo` | function | `src/sel_syntax.c:116` | `static size_t pseudo(sx_in *in, size_t p)` |
| `skip_ws` | function | `src/sel_syntax.c:23` | `static size_t skip_ws(const sx_in *in, size_t p)` |
| `starts_escape` | function | `src/sel_syntax.c:51` | `static bool starts_escape(const sx_in *in, size_t p)` |
| `string` | function | `src/sel_syntax.c:73` | `static size_t string(const sx_in *in, size_t p)` |
| `sx_in` | struct | `src/sel_syntax.c:11` | `` |
| `sx_valid` | function | `src/sel_syntax.c:237` | `int sx_valid(const char *s, size_t n)` |
| `SEP_LABEL` | macro | `src/select_menu.c:8` | `#define SEP_LABEL` |
| `SEP_VALUE` | macro | `src/select_menu.c:7` | `#define SEP_VALUE` |
| `SM_MAX_BYTES` | macro | `src/select_menu.c:9` | `#define SM_MAX_BYTES` |
| `low` | function | `src/select_menu.c:100` | `static char low(char c)` |
| `next_record` | function | `src/select_menu.c:40` | `static int next_record(const char **p, sm_opt *o)` |
| `put_clean` | function | `src/select_menu.c:11` | `static void put_clean(char *o, const char *s, size_t n)` |
| `sm_append` | function | `src/select_menu.c:15` | `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_...` |
| `sm_current` | function | `src/select_menu.c:70` | `int sm_current(const char *opts, int choice, sm_opt *out)` |
| `sm_parse` | function | `src/select_menu.c:57` | `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap)` |
| `sm_pickable` | function | `src/select_menu.c:85` | `int sm_pickable(const sm_opt *o)` |
| `sm_place` | function | `src/select_menu.c:117` | `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h,  ...` |
| `sm_row_at` | function | `src/select_menu.c:146` | `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py)` |
| `sm_scroll` | function | `src/select_menu.c:139` | `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row)` |
| `sm_step` | function | `src/select_menu.c:87` | `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps)` |
| `sm_type` | function | `src/select_menu.c:102` | `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len)` |
| `CTL_GAP` | macro | `src/settings_page.c:23` | `#define CTL_GAP` |
| `CTL_H` | macro | `src/settings_page.c:22` | `#define CTL_H` |
| `CTL_PAD` | macro | `src/settings_page.c:24` | `#define CTL_PAD` |
| `GAP_CARD` | macro | `src/settings_page.c:18` | `#define GAP_CARD` |
| `HOST_H` | macro | `src/settings_page.c:25` | `#define HOST_H` |
| `MAX_SIZE` | macro | `src/settings_page.c:30` | `#define MAX_SIZE` |
| `NAV_H` | macro | `src/settings_page.c:26` | `#define NAV_H` |
| `NAV_PAD` | macro | `src/settings_page.c:27` | `#define NAV_PAD` |
| `PAD_CARD` | macro | `src/settings_page.c:16` | `#define PAD_CARD` |
| `PAD_CARD_Y` | macro | `src/settings_page.c:17` | `#define PAD_CARD_Y` |
| `PAD_PAGE` | macro | `src/settings_page.c:15` | `#define PAD_PAGE` |
| `RADIO_IND` | macro | `src/settings_page.c:21` | `#define RADIO_IND` |
| `ROW_PAD` | macro | `src/settings_page.c:19` | `#define ROW_PAD` |
| `SEARCH_TOP` | macro | `src/settings_page.c:28` | `#define SEARCH_TOP` |
| `SWITCH_W` | macro | `src/settings_page.c:20` | `#define SWITCH_W` |
| `UNLOCK_W` | macro | `src/settings_page.c:29` | `#define UNLOCK_W` |
| `add` | function | `src/settings_page.c:115` | `static stp_item *add(builder *b, stp_kind k, stp_act act, int arg, stp_rect r)` |
| `build_cat` | function | `src/settings_page.c:577` | `static void build_cat(builder *b, stp_cat c)` |
| `builder` | struct | `src/settings_page.c:99` | `` |
| `button` | function | `src/settings_page.c:249` | `static stp_item *button(builder *b, flow *f, stp_act act, int arg, const char *label)` |
| `cat_about` | function | `src/settings_page.c:544` | `static void cat_about(builder *b)` |
| `cat_extensions` | function | `src/settings_page.c:506` | `static void cat_extensions(builder *b)` |
| `cat_general` | function | `src/settings_page.c:265` | `static void cat_general(builder *b)` |
| `cat_identity` | function | `src/settings_page.c:475` | `static void cat_identity(builder *b)` |
| `cat_info` | struct | `src/settings_page.c:32` | `` |
| `cat_network` | function | `src/settings_page.c:456` | `static void cat_network(builder *b)` |
| `cat_privacy` | function | `src/settings_page.c:418` | `static void cat_privacy(builder *b)` |
| `cat_sites` | function | `src/settings_page.c:324` | `static void cat_sites(builder *b)` |
| `choice` | function | `src/settings_page.c:195` | `static void choice(builder *b, stp_kind k, stp_act act, int arg, int on, const char *label, const...` |
| `close_group` | function | `src/settings_page.c:179` | `static void close_group(builder *b)` |
| `fact` | function | `src/settings_page.c:210` | `static void fact(builder *b, const char *text)` |
| `field` | function | `src/settings_page.c:254` | `static void field(builder *b, stp_field id, const char *label, const char *placeholder)` |
| `flow` | struct | `src/settings_page.c:229` | `` |
| `flow_close` | function | `src/settings_page.c:247` | `static void flow_close(builder *b)` |
| `flow_open` | function | `src/settings_page.c:231` | `static flow flow_open(builder *b)` |
| `flow_put` | function | `src/settings_page.c:236` | `static stp_item *flow_put(builder *b, flow *f, stp_kind k, stp_act act, int arg, double w, const ...` |
| `fold` | function | `src/settings_page.c:129` | `static char fold(char c)` |
| `group_lists_home` | function | `src/settings_page.c:301` | `static void group_lists_home(builder *b)` |
| `group_password` | function | `src/settings_page.c:375` | `static void group_password(builder *b)` |
| `height_of` | function | `src/settings_page.c:140` | `static double height_of(const builder *b, const char *s, double w, stp_font f)` |
| `match` | function | `src/settings_page.c:131` | `static void match(builder *b, const char *text)` |
| `open_group` | function | `src/settings_page.c:160` | `static void open_group(builder *b, const char *title, const char *hint)` |
| `opt` | function | `src/settings_page.c:206` | `static void opt(builder *b, stp_opt o, const char *label, const char *sub)` |
| `sane` | function | `src/settings_page.c:591` | `static double sane(double v)` |
| `shortcut` | function | `src/settings_page.c:219` | `static void shortcut(builder *b, const char *keys, const char *what)` |
| `stp_build` | function | `src/settings_page.c:593` | `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout ...` |
| `stp_build_unlock` | function | `src/settings_page.c:641` | `void stp_build_unlock(const char *note, int midway, double w, double h, stp_measure m, void *ctx,...` |
| `stp_cat_from_query` | function | `src/settings_page.c:58` | `stp_cat stp_cat_from_query(const char *query)` |
| `stp_cat_name` | function | `src/settings_page.c:46` | `const char *stp_cat_name(stp_cat c)` |
| `stp_cat_title` | function | `src/settings_page.c:50` | `const char *stp_cat_title(stp_cat c)` |
| `stp_find` | function | `src/settings_page.c:694` | `int stp_find(const stp_layout *l, int act, int arg)` |
| `stp_hit` | function | `src/settings_page.c:672` | `const stp_item *stp_hit(const stp_layout *l, double x, double y)` |
| `stp_line_h` | function | `src/settings_page.c:70` | `double stp_line_h(stp_font f)` |
| `stp_list_file` | function | `src/settings_page.c:54` | `const char *stp_list_file(stp_list l)` |
| `stp_step` | function | `src/settings_page.c:683` | `int stp_step(const stp_layout *l, int from, int dir)` |
| `stp_store_url` | function | `src/settings_page.c:498` | `const char *stp_store_url(int store)` |
| `stp_wrap` | function | `src/settings_page.c:79` | `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len)` |
| `text_row` | function | `src/settings_page.c:150` | `static void text_row(builder *b, stp_kind k, stp_font f, const char *text)` |
| `x` | type_alias | `src/settings_page.c:229` | `typedef struct flow { double x;` |
| `ROL32` | macro | `src/sha2.c:9` | `#define ROL32(x, n)` |
| `ROR32` | macro | `src/sha2.c:8` | `#define ROR32(x, n)` |
| `ROR64` | macro | `src/sha2.c:10` | `#define ROR64(x, n)` |
| `be32` | function | `src/sha2.c:40` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/sha2.c:43` | `static uint64_t be64(const uint8_t *p)` |
| `ieq` | function | `src/sha2.c:22` | `static int ieq(const char *a, const char *b)` |
| `pad_tail` | function | `src/sha2.c:49` | `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl, ...` |
| `put32` | function | `src/sha2.c:44` | `static void put32(uint8_t *p, uint32_t v)` |
| `put64` | function | `src/sha2.c:45` | `static void put64(uint8_t *p, uint64_t v)` |
| `sha1_block` | function | `src/sha2.c:61` | `static void sha1_block(uint32_t h[5], const uint8_t *p)` |
| `sha256_block` | function | `src/sha2.c:88` | `static void sha256_block(uint32_t h[8], const uint8_t *p)` |
| `sha512_block` | function | `src/sha2.c:131` | `static void sha512_block(uint64_t h[8], const uint8_t *p)` |
| `sha_alg_from_name` | function | `src/sha2.c:31` | `int sha_alg_from_name(const char *name, sha_alg *out)` |
| `sha_digest` | function | `src/sha2.c:152` | `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)` |
| `sha_digest_len` | function | `src/sha2.c:12` | `size_t sha_digest_len(sha_alg alg)` |
| `shc_acquire` | function | `src/sheet_cache.c:180` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)` |
| `shc_cache` | struct | `src/sheet_cache.c:31` | `` |
| `shc_css` | function | `src/sheet_cache.c:110` | `const css_sheet *shc_css(const shc_sheet *s)` |
| `shc_current` | function | `src/sheet_cache.c:114` | `const css_sheet *shc_current(const shc_cache *c)` |
| `shc_current_text` | function | `src/sheet_cache.c:118` | `const char *shc_current_text(const shc_cache *c, size_t *len)` |
| `shc_dup` | function | `src/sheet_cache.c:74` | `static char *shc_dup(const char *src, size_t len)` |
| `shc_free` | function | `src/sheet_cache.c:104` | `void shc_free(shc_cache *c)` |
| `shc_key_matches` | function | `src/sheet_cache.c:130` | `static int shc_key_matches(const shc_sheet *s, const shc_key *k)` |
| `shc_key_store` | function | `src/sheet_cache.c:152` | `static int shc_key_store(shc_sheet *s, const shc_key *k)` |
| `shc_new` | function | `src/sheet_cache.c:92` | `shc_cache *shc_new(size_t max_text_bytes)` |
| `shc_probe` | struct | `src/sheet_cache.c:41` | `` |
| `shc_probe_match` | function | `src/sheet_cache.c:49` | `static int shc_probe_match(void *ctx, const struct css_sel *sel)` |
| `shc_queries_free` | function | `src/sheet_cache.c:69` | `static void shc_queries_free(shc_query *q, size_t n)` |
| `shc_query` | struct | `src/sheet_cache.c:12` | `` |
| `shc_release` | function | `src/sheet_cache.c:99` | `void shc_release(shc_sheet *s)` |
| `shc_set_clock` | function | `src/sheet_cache.c:176` | `void shc_set_clock(shc_cache *c, uint64_t (*now_us)(void))` |
| `shc_sheet` | struct | `src/sheet_cache.c:17` | `` |
| `shc_sheet_destroy` | function | `src/sheet_cache.c:83` | `static void shc_sheet_destroy(shc_sheet *s)` |
| `shc_stats_get` | function | `src/sheet_cache.c:124` | `void shc_stats_get(const shc_cache *c, shc_stats *out)` |
| `build` | function | `src/shims/clone.js:163` | `` |
| `clone` | function | `src/shims/clone.js:63` | `` |
| `copy` | function | `src/shims/clone.js:70` | `` |
| `fail` | function | `src/shims/clone.js:8` | `` |
| `json` | function | `src/shims/clone.js:114` | `` |
| `kind` | function | `src/shims/clone.js:40` | `` |
| `of` | class | `src/shims/clone.js:11` | `` |
| `plain` | function | `src/shims/clone.js:12` | `` |
| `platform` | function | `src/shims/clone.js:24` | `` |
| `put` | function | `src/shims/clone.js:69` | `` |
| `set` | function | `src/shims/clone.js:160` | `` |
| `transfers` | function | `src/shims/clone.js:49` | `` |
| `DOMPoint` | class | `src/shims/dom_more.js:70` | `` |
| `DOMPointReadOnly` | class | `src/shims/dom_more.js:64` | `` |
| `VideoPlaybackQuality` | class | `src/shims/dom_more.js:32` | `` |
| `attr` | function | `src/shims/dom_more.js:7` | `` |
| `caretRangeFromPoint` | method | `src/shims/dom_more.js:49` | `` |
| `constructor` | method | `src/shims/dom_more.js:33` | `` |
| `constructor` | method | `src/shims/dom_more.js:65` | `` |
| `creationTime` | method | `src/shims/dom_more.js:34` | `` |
| `defaultMuted` | method | `src/shims/dom_more.js:42` | `` |
| `fastSeek` | method | `src/shims/dom_more.js:41` | `` |
| `fromPoint` | method | `src/shims/dom_more.js:66` | `` |
| `high` | method | `src/shims/dom_more.js:17` | `` |
| `list` | function | `src/shims/dom_more.js:9` | `` |
| `low` | method | `src/shims/dom_more.js:16` | `` |
| `matrixTransform` | method | `src/shims/dom_more.js:67` | `` |
| `max` | method | `src/shims/dom_more.js:14` | `` |
| `mediaKeys` | method | `src/shims/dom_more.js:44` | `` |
| `min` | method | `src/shims/dom_more.js:13` | `` |
| `moveBefore` | method | `src/shims/dom_more.js:56` | `` |
| `num` | function | `src/shims/dom_more.js:6` | `` |
| `optimum` | method | `src/shims/dom_more.js:18` | `` |
| `preservesPitch` | method | `src/shims/dom_more.js:43` | `` |
| `read` | function | `src/shims/dom_more.js:116` | `` |
| `replaceChildren` | method | `src/shims/dom_more.js:55` | `` |
| `setNum` | function | `src/shims/dom_more.js:8` | `` |
| `toJSON` | method | `src/shims/dom_more.js:68` | `` |
| `value` | method | `src/shims/dom_more.js:15` | `` |
| `#again` | method | `src/shims/event_source.js:11` | `` |
| `#fail` | method | `src/shims/event_source.js:10` | `` |
| `#feed` | method | `src/shims/event_source.js:18` | `` |
| `#open` | method | `src/shims/event_source.js:12` | `` |
| `EventSource` | class | `src/shims/event_source.js:7` | `` |
| `constructor` | method | `src/shims/event_source.js:8` | `` |
| `url` | method | `src/shims/event_source.js:9` | `` |
| `FontFace` | class | `src/shims/font_face.js:42` | `` |
| `FontFaceSet` | class | `src/shims/font_face.js:102` | `` |
| `add` | method | `src/shims/font_face.js:104` | `` |
| `check` | method | `src/shims/font_face.js:126` | `` |
| `clean` | function | `src/shims/font_face.js:17` | `` |
| `clear` | method | `src/shims/font_face.js:116` | `` |
| `constructor` | method | `src/shims/font_face.js:43` | `` |
| `constructor` | method | `src/shims/font_face.js:103` | `` |
| `delete` | method | `src/shims/font_face.js:115` | `` |
| `embedded` | function | `src/shims/font_face.js:32` | `` |
| `entries` | method | `src/shims/font_face.js:119` | `` |
| `family` | method | `src/shims/font_face.js:59` | `` |
| `family` | method | `src/shims/font_face.js:60` | `` |
| `fire` | function | `src/shims/font_face.js:137` | `` |
| `forEach` | method | `src/shims/font_face.js:122` | `` |
| `has` | method | `src/shims/font_face.js:117` | `` |
| `keys` | method | `src/shims/font_face.js:120` | `` |
| `load` | method | `src/shims/font_face.js:63` | `` |
| `load` | method | `src/shims/font_face.js:127` | `` |
| `loaded` | method | `src/shims/font_face.js:62` | `` |
| `loading` | method | `src/shims/font_face.js:139` | `` |
| `named` | function | `src/shims/font_face.js:130` | `` |
| `ready` | method | `src/shims/font_face.js:124` | `` |
| `reset` | function | `src/shims/font_face.js:99` | `` |
| `rule` | function | `src/shims/font_face.js:88` | `` |
| `settle` | function | `src/shims/font_face.js:83` | `` |
| `settled` | method | `src/shims/font_face.js:144` | `` |
| `size` | method | `src/shims/font_face.js:118` | `` |
| `source` | function | `src/shims/font_face.js:22` | `` |
| `status` | method | `src/shims/font_face.js:61` | `` |
| `status` | method | `src/shims/font_face.js:125` | `` |
| `touch` | function | `src/shims/font_face.js:100` | `` |
| `urls` | function | `src/shims/font_face.js:27` | `` |
| `values` | method | `src/shims/font_face.js:121` | `` |
| `allowed` | function | `src/shims/fullscreen.js:10` | `` |
| `enter` | function | `src/shims/fullscreen.js:24` | `` |
| `exitFullscreen` | method | `src/shims/fullscreen.js:54` | `` |
| `fire` | function | `src/shims/fullscreen.js:13` | `` |
| `fullscreenEnabled` | method | `src/shims/fullscreen.js:53` | `` |
| `laid` | function | `src/shims/fullscreen.js:20` | `` |
| `left` | function | `src/shims/fullscreen.js:31` | `` |
| `refuse` | function | `src/shims/fullscreen.js:17` | `` |
| `requestFullscreen` | method | `src/shims/fullscreen.js:45` | `` |
| `top` | function | `src/shims/fullscreen.js:14` | `` |
| `bodyOf` | function | `src/shims/inline_handler.js:9` | `` |
| `compile` | function | `src/shims/inline_handler.js:12` | `` |
| `on` | function | `src/shims/inline_handler.js:16` | `` |
| `constants` | method | `src/shims/kit.js:42` | `` |
| `err` | method | `src/shims/kit.js:20` | `` |
| `expose` | method | `src/shims/kit.js:22` | `` |
| `fill` | method | `src/shims/kit.js:37` | `` |
| `guard` | method | `src/shims/kit.js:19` | `` |
| `handlers` | method | `src/shims/kit.js:46` | `` |
| `later` | method | `src/shims/kit.js:64` | `` |
| `lc` | method | `src/shims/kit.js:65` | `` |
| `mix` | function | `src/shims/kit.js:7` | `` |
| `mix` | method | `src/shims/kit.js:49` | `` |
| `proto` | method | `src/shims/kit.js:63` | `` |
| `External` | class | `src/shims/members.js:102` | `` |
| `activeViewTransition` | method | `src/shims/members.js:51` | `` |
| `clonable` | method | `src/shims/members.js:55` | `` |
| `contentDocument` | method | `src/shims/members.js:40` | `` |
| `declare` | function | `src/shims/members.js:24` | `` |
| `dump` | method | `src/shims/members.js:98` | `` |
| `elementsFromPoint` | method | `src/shims/members.js:58` | `` |
| `member` | function | `src/shims/members.js:17` | `` |
| `mozCancelFullScreen` | method | `src/shims/members.js:49` | `` |
| `mozFullScreen` | method | `src/shims/members.js:48` | `` |
| `own` | function | `src/shims/members.js:6` | `` |
| `pictureInPictureElement` | method | `src/shims/members.js:56` | `` |
| `releaseCapture` | method | `src/shims/members.js:50` | `` |
| `scrollByLines` | method | `src/shims/members.js:97` | `` |
| `styleSheets` | method | `src/shims/members.js:57` | `` |
| `validity` | method | `src/shims/members.js:39` | `` |
| `willValidate` | method | `src/shims/members.js:38` | `` |
| `word` | function | `src/shims/members.js:29` | `` |
| `nameOf` | function | `src/shims/motion.js:12` | `` |
| `EventCounts` | class | `src/shims/perf.js:96` | `` |
| `PerformanceEntry` | class | `src/shims/perf.js:8` | `` |
| `PerformanceMark` | class | `src/shims/perf.js:14` | `` |
| `PerformanceMeasure` | class | `src/shims/perf.js:23` | `` |
| `PerformanceNavigationTiming` | class | `src/shims/perf.js:26` | `` |
| `PerformanceObserver` | class | `src/shims/perf.js:43` | `` |
| `PerformanceObserverEntryList` | class | `src/shims/perf.js:33` | `` |
| `PerformancePaintTiming` | class | `src/shims/perf.js:24` | `` |
| `PerformanceResourceTiming` | class | `src/shims/perf.js:25` | `` |
| `at` | function | `src/shims/perf.js:72` | `` |
| `byTime` | function | `src/shims/perf.js:32` | `` |
| `clear` | function | `src/shims/perf.js:80` | `` |
| `clearMarks` | method | `src/shims/perf.js:92` | `` |
| `constructor` | method | `src/shims/perf.js:9` | `` |
| `constructor` | method | `src/shims/perf.js:15` | `` |
| `constructor` | method | `src/shims/perf.js:44` | `` |
| `detail` | method | `src/shims/perf.js:21` | `` |
| `disconnect` | method | `src/shims/perf.js:55` | `` |
| `eventCounts` | method | `src/shims/perf.js:93` | `` |
| `flush` | function | `src/shims/perf.js:41` | `` |
| `getEntries` | method | `src/shims/perf.js:35` | `` |
| `getEntries` | method | `src/shims/perf.js:82` | `` |
| `getEntriesByName` | method | `src/shims/perf.js:37` | `` |
| `getEntriesByName` | method | `src/shims/perf.js:84` | `` |
| `getEntriesByType` | method | `src/shims/perf.js:36` | `` |
| `getEntriesByType` | method | `src/shims/perf.js:83` | `` |
| `mark` | method | `src/shims/perf.js:85` | `` |
| `measure` | method | `src/shims/perf.js:86` | `` |
| `name` | method | `src/shims/perf.js:10` | `` |
| `navigation` | function | `src/shims/perf.js:64` | `` |
| `now` | function | `src/shims/perf.js:7` | `` |
| `observe` | method | `src/shims/perf.js:45` | `` |
| `perf` | function | `src/shims/perf.js:6` | `` |
| `push` | function | `src/shims/perf.js:60` | `` |
| `startTime` | method | `src/shims/perf.js:11` | `` |
| `supportedEntryTypes` | method | `src/shims/perf.js:57` | `` |
| `takeRecords` | method | `src/shims/perf.js:56` | `` |
| `toJSON` | method | `src/shims/perf.js:12` | `` |
| `toJSON` | method | `src/shims/perf.js:94` | `` |
| `wake` | function | `src/shims/perf.js:42` | `` |
| `#find` | method | `src/shims/platform.js:78` | `` |
| `#key` | method | `src/shims/platform.js:77` | `` |
| `Cache` | class | `src/shims/platform.js:75` | `` |
| `CacheStorage` | class | `src/shims/platform.js:88` | `` |
| `DOMQuad` | class | `src/shims/platform.js:8` | `` |
| `Geolocation` | class | `src/shims/platform.js:64` | `` |
| `GeolocationCoordinates` | class | `src/shims/platform.js:49` | `` |
| `GeolocationPosition` | class | `src/shims/platform.js:53` | `` |
| `GeolocationPositionError` | class | `src/shims/platform.js:45` | `` |
| `MediaRecorder` | class | `src/shims/platform.js:105` | `` |
| `MediaStream` | class | `src/shims/platform.js:99` | `` |
| `MediaStreamTrack` | class | `src/shims/platform.js:96` | `` |
| `Notification` | class | `src/shims/platform.js:20` | `` |
| `PermissionStatus` | class | `src/shims/platform.js:28` | `` |
| `ProcessingInstruction` | class | `src/shims/platform.js:145` | `` |
| `ReportingObserver` | class | `src/shims/platform.js:116` | `` |
| `ServiceWorkerContainer` | class | `src/shims/platform.js:33` | `` |
| `SpeechSynthesis` | class | `src/shims/platform.js:109` | `` |
| `SpeechSynthesisUtterance` | class | `src/shims/platform.js:107` | `` |
| `TrustedTypePolicy` | class | `src/shims/platform.js:122` | `` |
| `TrustedTypePolicyFactory` | class | `src/shims/platform.js:125` | `` |
| `UserActivation` | class | `src/shims/platform.js:43` | `` |
| `ViewTransition` | class | `src/shims/platform.js:113` | `` |
| `WakeLock` | class | `src/shims/platform.js:39` | `` |
| `add` | method | `src/shims/platform.js:82` | `` |
| `addAll` | method | `src/shims/platform.js:83` | `` |
| `altitudeAccuracy` | method | `src/shims/platform.js:51` | `` |
| `ask` | function | `src/shims/platform.js:56` | `` |
| `cancelVideoFrameCallback` | method | `src/shims/platform.js:159` | `` |
| `clean` | function | `src/shims/platform.js:136` | `` |
| `clock` | function | `src/shims/platform.js:41` | `` |
| `close` | method | `src/shims/platform.js:22` | `` |
| `constructor` | method | `src/shims/platform.js:9` | `` |
| `constructor` | method | `src/shims/platform.js:21` | `` |
| `constructor` | method | `src/shims/platform.js:34` | `` |
| `constructor` | method | `src/shims/platform.js:100` | `` |
| `controller` | method | `src/shims/platform.js:35` | `` |
| `createPolicy` | method | `src/shims/platform.js:127` | `` |
| `delete` | method | `src/shims/platform.js:84` | `` |
| `emptyHTML` | method | `src/shims/platform.js:129` | `` |
| `fromQuad` | method | `src/shims/platform.js:11` | `` |
| `fromRect` | method | `src/shims/platform.js:10` | `` |
| `getBounds` | method | `src/shims/platform.js:13` | `` |
| `getTrackById` | method | `src/shims/platform.js:102` | `` |
| `id` | method | `src/shims/platform.js:101` | `` |
| `id` | class | `src/shims/platform.js:135` | `` |
| `isHTML` | method | `src/shims/platform.js:128` | `` |
| `keys` | method | `src/shims/platform.js:85` | `` |
| `kind` | method | `src/shims/platform.js:97` | `` |
| `latitude` | method | `src/shims/platform.js:50` | `` |
| `match` | method | `src/shims/platform.js:79` | `` |
| `match` | method | `src/shims/platform.js:91` | `` |
| `matchAll` | method | `src/shims/platform.js:80` | `` |
| `open` | method | `src/shims/platform.js:90` | `` |
| `p1` | method | `src/shims/platform.js:12` | `` |
| `permission` | method | `src/shims/platform.js:23` | `` |
| `put` | method | `src/shims/platform.js:81` | `` |
| `register` | method | `src/shims/platform.js:36` | `` |
| `reject` | function | `src/shims/platform.js:6` | `` |
| `requestPermission` | method | `src/shims/platform.js:24` | `` |
| `requestVideoFrameCallback` | method | `src/shims/platform.js:158` | `` |
| `scrollLeftMax` | method | `src/shims/platform.js:141` | `` |
| `setHTML` | method | `src/shims/platform.js:139` | `` |
| `setHTMLUnsafe` | method | `src/shims/platform.js:140` | `` |
| `srcObject` | method | `src/shims/platform.js:154` | `` |
| `srcObject` | method | `src/shims/platform.js:155` | `` |
| `toJSON` | method | `src/shims/platform.js:14` | `` |
| `toJSON` | method | `src/shims/platform.js:52` | `` |
| `toJSON` | method | `src/shims/platform.js:54` | `` |
| `watchPosition` | method | `src/shims/platform.js:65` | `` |
| `parse` | function | `src/shims/refresh.js:9` | `` |
| `Scheduler` | class | `src/shims/scheduler.js:29` | `` |
| `TaskController` | class | `src/shims/scheduler.js:51` | `` |
| `TaskPriorityChangeEvent` | class | `src/shims/scheduler.js:42` | `` |
| `arm` | function | `src/shims/scheduler.js:17` | `` |
| `constructor` | method | `src/shims/scheduler.js:30` | `` |
| `constructor` | method | `src/shims/scheduler.js:43` | `` |
| `constructor` | method | `src/shims/scheduler.js:52` | `` |
| `enter` | function | `src/shims/scheduler.js:25` | `` |
| `fixed` | function | `src/shims/scheduler.js:39` | `` |
| `post` | function | `src/shims/scheduler.js:18` | `` |
| `postTask` | method | `src/shims/scheduler.js:31` | `` |
| `previousPriority` | method | `src/shims/scheduler.js:44` | `` |
| `pump` | function | `src/shims/scheduler.js:9` | `` |
| `setPriority` | method | `src/shims/scheduler.js:53` | `` |
| `stop` | function | `src/shims/scheduler.js:23` | `` |
| `yield` | method | `src/shims/scheduler.js:36` | `` |
| `P` | function | `src/shims/storage.js:7` | `` |
| `Storage` | class | `src/shims/storage.js:15` | `` |
| `clear` | method | `src/shims/storage.js:22` | `` |
| `constructor` | method | `src/shims/storage.js:16` | `` |
| `defineProperty` | method | `src/shims/storage.js:36` | `` |
| `deleteProperty` | method | `src/shims/storage.js:33` | `` |
| `drop` | function | `src/shims/storage.js:14` | `` |
| `getItem` | method | `src/shims/storage.js:19` | `` |
| `item` | function | `src/shims/storage.js:28` | `` |
| `key` | method | `src/shims/storage.js:18` | `` |
| `length` | method | `src/shims/storage.js:17` | `` |
| `make` | function | `src/shims/storage.js:26` | `` |
| `need` | function | `src/shims/storage.js:8` | `` |
| `put` | function | `src/shims/storage.js:9` | `` |
| `removeItem` | method | `src/shims/storage.js:21` | `` |
| `seed` | method | `src/shims/storage.js:42` | `` |
| `set` | method | `src/shims/storage.js:31` | `` |
| `setItem` | method | `src/shims/storage.js:20` | `` |
| `take` | method | `src/shims/storage.js:43` | `` |
| `constructor` | method | `src/shims/streams.js:14` | `` |
| `one` | function | `src/shims/streams.js:5` | `` |
| `readable` | method | `src/shims/streams.js:19` | `` |
| `#at` | method | `src/shims/svg_attrs.js:14` | `` |
| `#read` | method | `src/shims/svg_attrs.js:12` | `` |
| `#read` | method | `src/shims/svg_attrs.js:28` | `` |
| `#write` | method | `src/shims/svg_attrs.js:13` | `` |
| `SVGAngle` | class | `src/shims/svg_attrs.js:25` | `` |
| `SVGNumber` | class | `src/shims/svg_attrs.js:8` | `` |
| `SVGNumberList` | class | `src/shims/svg_attrs.js:9` | `` |
| `SVGUnitTypes` | class | `src/shims/svg_attrs.js:110` | `` |
| `animated` | function | `src/shims/svg_attrs.js:42` | `` |
| `appendItem` | method | `src/shims/svg_attrs.js:20` | `` |
| `at` | function | `src/shims/svg_attrs.js:60` | `` |
| `at` | method | `src/shims/svg_attrs.js:81` | `` |
| `at` | method | `src/shims/svg_attrs.js:127` | `` |
| `choice` | function | `src/shims/svg_attrs.js:54` | `` |
| `clear` | method | `src/shims/svg_attrs.js:17` | `` |
| `constructor` | method | `src/shims/svg_attrs.js:11` | `` |
| `constructor` | method | `src/shims/svg_attrs.js:27` | `` |
| `consts` | function | `src/shims/svg_attrs.js:61` | `` |
| `convertToSpecifiedUnits` | method | `src/shims/svg_attrs.js:37` | `` |
| `crossOrigin` | method | `src/shims/svg_attrs.js:123` | `` |
| `fetchPriority` | method | `src/shims/svg_attrs.js:124` | `` |
| `get2` | function | `src/shims/svg_attrs.js:48` | `` |
| `getItem` | method | `src/shims/svg_attrs.js:18` | `` |
| `initialize` | method | `src/shims/svg_attrs.js:19` | `` |
| `insertItemBefore` | method | `src/shims/svg_attrs.js:21` | `` |
| `length` | method | `src/shims/svg_attrs.js:15` | `` |

Next: [SYMBOLS_p28.md](SYMBOLS_p28.md)
