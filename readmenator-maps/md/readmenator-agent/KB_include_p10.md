# Subsystem: include (page 10 of 12)
Previous: [KB_include_p9.md](KB_include_p9.md)

## include/renderer.h
- Doc: rd_result_free: Renders untrusted HTML out-of-process and returns an inert title + text. html ==...
- Layer: presentation
- Language: h
- Symbols:
  - `rd_result` (struct, line 29)
  - `rd_status` (enum, line 20)
  - `status` (type_alias, line 28) `typedef struct rd_result { rd_status status;`
  - `rd_result_free` (function, line 46) `void rd_result_free(rd_result *out);`
  - `FREEDOM_RENDERER_H` (macro, line 2) `#define FREEDOM_RENDERER_H`
  - `RD_MAX_INPUT` (macro, line 37) `#define RD_MAX_INPUT`
  - `RD_MAX_FIELD` (macro, line 38) `#define RD_MAX_FIELD`
- Imported by: `src/renderer.c`, `tests/test_renderer.c`

## include/req_meta.h
- Doc: req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
- Layer: utility
- Language: h
- Symbols:
  - `rqm_ask` (struct, line 75)
  - `rqm_accept` (function, line 22) `const char *rqm_accept(rqm_dest d);`
  - `rqm_dest_token` (function, line 23) `const char *rqm_dest_token(rqm_dest d);`
  - `rqm_mode` (function, line 24) `const char *rqm_mode(rqm_dest d);`
  - `rqm_priority` (function, line 25) `const char *rqm_priority(rqm_dest d);`
  - `rqm_is_navigation` (function, line 26) `int rqm_is_navigation(rqm_dest d);`
  - `rqm_site_token` (function, line 30) `const char *rqm_site_token(rqm_site s);`
  - `rqm_origin_of` (function, line 34) `int rqm_origin_of(const char *url, char *out, size_t cap);`
  - `is` (function, line 37) `* origin where it is (a trusted page). */ int rqm_referer(const char *initiator, const char *target, int share, char...`
  - `rqm_referer_policy` (function, line 51) `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p, char *out, size_t cap);`
  - `rqm_origin` (function, line 62) `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method, int share, char *out...`
  - `rqm_take_dest` (function, line 68) `const char *rqm_take_dest(const char *block, rqm_dest *d);`
  - `rqm_dest_line` (function, line 70) `const char *rqm_dest_line(rqm_dest d);`
  - `FREEDOM_REQ_META_H` (macro, line 4) `#define FREEDOM_REQ_META_H`
  - `RQM_REFERER_MAX` (macro, line 17) `#define RQM_REFERER_MAX`
  - `RQM_ORIGIN_MAX` (macro, line 18) `#define RQM_ORIGIN_MAX`
  - `RQM_RP_DEFAULT` (macro, line 46) `#define RQM_RP_DEFAULT`
  - `RQM_RP_SCAN_MAX` (macro, line 47) `#define RQM_RP_SCAN_MAX`
- Imported by: `fuzz/fuzz_req_meta.c`, `include/resource_gate.h`, `include/secure_fetch.h`, `src/frame_host.c`, `src/prefetch.c`, `src/req_meta.c`, `src/tab_child_css.c`, `src/web_request.c`, `src/webext_store.c`, `src/webfont_load.c`, `tests/test_ext_host.c`, `tests/test_req_meta.c`, `tests/test_web_request.c`, `tests/test_webext.c`

## include/request_policy.h
- Doc: rp_headers_have: 1 when the sanitized block `lines` carries a header called `name`...
- Layer: business_logic
- Language: h
- Symbols:
  - `rp_decision` (enum, line 21)
  - `rp_headers_have` (function, line 73) `static inline int rp_headers_have(const char *lines, const char *name)`
  - `rp_host_of` (function, line 30) `int rp_host_of(const char *url, char *out, size_t out_size);`
  - `rp_site_of` (function, line 34) `int rp_site_of(const char *host, char *out, size_t out_size);`
  - `rp_same_site` (function, line 37) `int rp_same_site(const char *top_level_url, const char *request_url);`
  - `rp_sanitize_request_headers` (function, line 57) `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap);`
  - `rp_headers_drop` (function, line 60) `void rp_headers_drop(char *lines, const char *name);`
  - `rp_method_ok` (function, line 65) `int rp_method_ok(const char *m);`
  - `rp_redirect_to_get` (function, line 69) `int rp_redirect_to_get(long code, const char *method);`
  - `FREEDOM_REQUEST_POLICY_H` (macro, line 2) `#define FREEDOM_REQUEST_POLICY_H`
  - `RP_HDR_MAX_COUNT` (macro, line 43) `#define RP_HDR_MAX_COUNT`
  - `RP_HDR_MAX_BYTES` (macro, line 44) `#define RP_HDR_MAX_BYTES`
  - `RP_HDR_NAME_MAX` (macro, line 45) `#define RP_HDR_NAME_MAX`
  - `RP_HDR_VALUE_MAX` (macro, line 46) `#define RP_HDR_VALUE_MAX`
  - `RP_METHOD_MAX` (macro, line 64) `#define RP_METHOD_MAX`
- Imported by: `fuzz/fuzz_hls.c`, `fuzz/fuzz_request_headers.c`, `gui/bui_window.h`, `src/cookie.c`, `src/cookie_jar.c`, `src/dnr.c`, `src/freedom.c`, `src/hls.c`, `src/render_policy.c`, `src/req_meta.c`, `src/request_policy.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `src/web_request.c`, `tests/test_request_flow.c`, `tests/test_request_policy.c`

## include/resource_gate.h
- Doc: resource_gate (rsg_) -- X-Content-Type-Options and the Cross-Origin-*-Policy headers...
- Layer: utility
- Language: h
- Symbols:
  - `rsg_coop_hops` (struct, line 28)
  - `headers` (function, line 13) `* ctype and headers ("Name: value" lines) may be NULL. */ int rsg_admits(rqm_dest dest, const char *initiator, const...`
  - `rsg_coop_keeps` (function, line 25) `int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next, const char...`
  - `rsg_coop_hop` (function, line 31) `void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers);`
  - `rsg_coop_keeps_via` (function, line 34) `int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_hops *h...`
  - `FREEDOM_RESOURCE_GATE_H` (macro, line 2) `#define FREEDOM_RESOURCE_GATE_H`
- Depends on: `include/req_meta.h`
- Imported by: `fuzz/fuzz_resource_gate.c`, `gui/bui_window.h`, `src/freedom.c`, `src/resource_gate.c`, `tests/test_resource_gate.c`

## include/scroll_req.h
- Doc: srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom...
- Layer: utility
- Language: h
- Symbols:
  - `srq_req` (struct, line 37)
  - `srq_view` (struct, line 48)
  - `srq_kind` (enum, line 24)
  - `srq_behavior` (enum, line 31)
  - `srq_block` (enum, line 33)
  - `kind` (type_alias, line 36) `typedef struct srq_req { int kind;`
  - `scroll` (type_alias, line 47) `typedef struct srq_view { double scroll;`
  - `srq_encode` (function, line 59) `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N]);`
  - `srq_decode` (function, line 65) `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out);`
  - `srq_target` (function, line 72) `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom, double *out);`
  - `srq_smooth` (function, line 77) `int srq_smooth(const srq_req *r, int root_smooth);`
  - `FREEDOM_SCROLL_REQ_H` (macro, line 2) `#define FREEDOM_SCROLL_REQ_H`
  - `SRQ_MAX_COORD` (macro, line 21) `#define SRQ_MAX_COORD`
  - `SRQ_WIRE_N` (macro, line 22) `#define SRQ_WIRE_N`
- Imported by: `fuzz/fuzz_scroll_req.c`, `gui/bui_window.h`, `include/tab.h`, `src/js_location.c`, `src/scroll_req.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_scroll_req.c`

## include/secure_fetch.h
- Doc: sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. *...
- Layer: utility
- Language: h
- Symbols:
  - `sf_chain_info` (struct, line 68)
  - `sf_config` (struct, line 91)
  - `sf_response` (struct, line 180)
  - `sf_status` (enum, line 25)
  - `sf_policy` (enum, line 48)
  - `sf_proxy_type` (enum, line 77)
  - `sf_xfer_phase` (enum, line 89)
  - `policy` (type_alias, line 90) `typedef struct sf_config { sf_policy policy;`
  - `status` (type_alias, line 179) `typedef struct sf_response { sf_status status;`
  - `sf_ws` (type_alias, line 382) `typedef struct sf_ws sf_ws;`
  - `validators` (function, line 19) `* The security logic lives in pure validators (no I/O);`
  - `rp_sanitize_request_headers` (function, line 129) `* rp_sanitize_request_headers ("Name: value\n" lines);`
  - `sf_global_init` (function, line 282) `void sf_global_init(void);`
  - `sf_cookie_sent_for` (function, line 289) `size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz);`
  - `page` (function, line 293) `* a trusted page (the caller gates). Safe from any thread. */ char *sf_document_cookie(const char *url, const char...`
  - `sf_cookie_store` (function, line 297) `int sf_cookie_store(const char *line);`
  - `sf_user_agent_or_default` (function, line 305) `const char *sf_user_agent_or_default(const char *ua);`
  - `sf_accept_language_or_default` (function, line 309) `const char *sf_accept_language_or_default(const char *lang);`
  - `sf_impersonate_kex_groups` (function, line 313) `const char *sf_impersonate_kex_groups(void);`
  - `sf_impersonate_tls13_ciphers` (function, line 314) `const char *sf_impersonate_tls13_ciphers(void);`
  - `skipped` (function, line 334) `* skipped (a classical key exchange is accepted);`
  - `sf_is_redirect_code` (function, line 345) `int sf_is_redirect_code(long http_code);`
  - `sf_document_url` (function, line 351) `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);`
  - `sf_header_value` (function, line 362) `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);`
  - `bits` (function, line 399) `* *flags receives CURLWS_* bits (text/binary/close/cont);`
  - `sf_ws_fd` (function, line 406) `int sf_ws_fd(const sf_ws *ws);`
  - `sf_ws_close` (function, line 409) `void sf_ws_close(sf_ws *ws);`
  - `connection` (function, line 413) `* on each connection (Zero Trust). Each target is re-validated and a downgrade * to http:// is refused. Exceeding...`
  - `sf_get` (function, line 422) `* sf_get (Zero Trust): an insecure POST is not representable. Does not follow * redirects (the caller inspects...`
  - `sf_response_free` (function, line 433) `void sf_response_free(sf_response *resp);`
  - `exhausted` (function, line 444) `* is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */ int sf_fallback_policy(sf_status...`
  - `left` (function, line 448) `* POST only if it never left (request_sent 0): resending one that the server may already have * acted on spends a...`
  - `sf_rcache_put` (function, line 472) `int sf_rcache_put(const char *from, const char *to, time_t now);`
  - `sf_rcache_get` (function, line 473) `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap);`
  - `sf_rcache_clear` (function, line 474) `void sf_rcache_clear(void);`
  - `sf_rcache_set_backing` (function, line 483) `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);`
  - `FREEDOM_SECURE_FETCH_H` (macro, line 2) `#define FREEDOM_SECURE_FETCH_H`
  - `SF_META_MAX` (macro, line 84) `#define SF_META_MAX`
  - `SF_RESPONSE_HEADERS_MAX` (macro, line 85) `#define SF_RESPONSE_HEADERS_MAX`
  - `SF_HDR_CANCEL` (macro, line 87) `#define SF_HDR_CANCEL`
  - `SF_DEFAULT_KEX_GROUPS` (macro, line 218) `#define SF_DEFAULT_KEX_GROUPS`
  - `SF_IMPERSONATE_KEX_GROUPS` (macro, line 227) `#define SF_IMPERSONATE_KEX_GROUPS`
  - `SF_IMPERSONATE_TLS13_CIPHERS` (macro, line 228) `#define SF_IMPERSONATE_TLS13_CIPHERS`
  - `SF_IMPERSONATE_TLS12_CIPHERS` (macro, line 232) `#define SF_IMPERSONATE_TLS12_CIPHERS`
  - `SF_DEFAULT_USER_AGENT` (macro, line 243) `#define SF_DEFAULT_USER_AGENT`
  - `SF_DEFAULT_MAX_BODY` (macro, line 244) `#define SF_DEFAULT_MAX_BODY`
  - `SF_DEFAULT_TIMEOUT_MS` (macro, line 245) `#define SF_DEFAULT_TIMEOUT_MS`
  - `SF_CONNECT_TIMEOUT_MS` (macro, line 268) `#define SF_CONNECT_TIMEOUT_MS`
  - `SF_SUBRESOURCE_TIMEOUT_MS` (macro, line 269) `#define SF_SUBRESOURCE_TIMEOUT_MS`
  - `SF_DEFAULT_MAX_REDIRECTS` (macro, line 270) `#define SF_DEFAULT_MAX_REDIRECTS`
  - `SF_DOH_URL` (macro, line 272) `#define SF_DOH_URL`
  - `SF_MAX_URL` (macro, line 274) `#define SF_MAX_URL`
  - `SF_WS_MAX_MESSAGE` (macro, line 381) `#define SF_WS_MAX_MESSAGE`
- Depends on: `include/anti_fp.h`, `include/req_meta.h`
- Imported by: `gui/bui_window.h`, `include/cached_fetch.h`, `include/ws_hub.h`, `src/cookie_jar.c`, `src/freedom.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `tests/itest_secure_fetch.c`, `tests/test_request_flow.c`, `tests/test_secure_fetch.c`

## include/sel_syntax.h
- Doc: sel_syntax (sx_) -- is a selectors string well formed?
- Layer: utility
- Language: h
- Symbols:
  - `sx_valid` (function, line 14) `int sx_valid(const char *s, size_t n);`
  - `FREEDOM_SEL_SYNTAX_H` (macro, line 5) `#define FREEDOM_SEL_SYNTAX_H`
  - `SX_MAX_DEPTH` (macro, line 11) `#define SX_MAX_DEPTH`
- Imported by: `fuzz/fuzz_sel_syntax.c`, `src/js_dom.c`, `src/sel_syntax.c`, `tests/test_sel_syntax.c`

## include/select_menu.h
- Doc: sm_buf: #define SM_IN_GROUP 8u #define SM_HIDDEN   16u #define SM_FLAGS    31u #define...
- Layer: utility
- Language: h
- Symbols:
  - `sm_opt` (struct, line 24)
  - `sm_buf` (struct, line 32)
  - `sm_box` (struct, line 56)
  - `h` (type_alias, line 55) `typedef struct sm_box { double x, y, w, h;`
  - `sm_append` (function, line 36) `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_t llen);`
  - `sm_parse` (function, line 40) `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap);`
  - `sm_current` (function, line 44) `int sm_current(const char *opts, int choice, sm_opt *out);`
  - `sm_pickable` (function, line 47) `int sm_pickable(const sm_opt *o);`
  - `sm_step` (function, line 51) `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps);`
  - `sm_type` (function, line 54) `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len);`
  - `sm_place` (function, line 64) `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h, double vx, double...`
  - `sm_scroll` (function, line 68) `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row);`
  - `sm_row_at` (function, line 71) `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py);`
  - `FREEDOM_SELECT_MENU_H` (macro, line 2) `#define FREEDOM_SELECT_MENU_H`
  - `SM_SELECTED` (macro, line 15) `#define SM_SELECTED`
  - `SM_DISABLED` (macro, line 16) `#define SM_DISABLED`
  - `SM_GROUP` (macro, line 17) `#define SM_GROUP`
  - `SM_IN_GROUP` (macro, line 18) `#define SM_IN_GROUP`
  - `SM_HIDDEN` (macro, line 19) `#define SM_HIDDEN`
  - `SM_FLAGS` (macro, line 20) `#define SM_FLAGS`
  - `SM_MAX_ROWS` (macro, line 22) `#define SM_MAX_ROWS`
- Imported by: `fuzz/fuzz_select_menu.c`, `gui/bui_window.h`, `src/pv_media.c`, `src/select_menu.c`, `tests/test_page_view.c`, `tests/test_select_menu.c`

## include/settings_page.h
- Doc: stp_item: /* The line icon of an item.
- Layer: presentation
- Language: h
- Symbols:
  - `stp_rect` (struct, line 129)
  - `stp_item` (struct, line 132)
  - `stp_state` (struct, line 146)
  - `stp_layout` (struct, line 176)
  - `stp_cat` (enum, line 26)
  - `stp_theme` (enum, line 37)
  - `stp_js` (enum, line 38)
  - `stp_list` (enum, line 41)
  - `stp_opt` (enum, line 44)
  - `stp_field` (enum, line 64)
  - `stp_act` (enum, line 76)
  - `stp_store` (enum, line 100)
  - `stp_kind` (enum, line 103)
  - `stp_icon` (enum, line 119)
  - `stp_font` (enum, line 124)
  - `h` (type_alias, line 128) `typedef struct stp_rect { double x, y, w, h;`
  - `kind` (type_alias, line 132) `typedef struct stp_item { stp_kind kind;`
  - `cat` (type_alias, line 146) `typedef struct stp_state { stp_cat cat;`
  - `it` (type_alias, line 175) `typedef struct stp_layout { stp_item it[STP_MAX_ITEMS];`
  - `stp_store_url` (function, line 101) `const char *stp_store_url(int store);`
  - `stp_build` (function, line 184) `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout *out);`
  - `stp_hit` (function, line 188) `const stp_item *stp_hit(const stp_layout *l, double x, double y);`
  - `stp_step` (function, line 192) `int stp_step(const stp_layout *l, int from, int dir);`
  - `stp_find` (function, line 195) `int stp_find(const stp_layout *l, int act, int arg);`
  - `stp_wrap` (function, line 199) `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len);`
  - `stp_line_h` (function, line 202) `double stp_line_h(stp_font f);`
  - `stp_cat_name` (function, line 208) `const char *stp_cat_name(stp_cat c);`
  - `stp_cat_title` (function, line 209) `const char *stp_cat_title(stp_cat c);`
  - `stp_list_file` (function, line 212) `const char *stp_list_file(stp_list l);`
  - `FREEDOM_SETTINGS_PAGE_H` (macro, line 2) `#define FREEDOM_SETTINGS_PAGE_H`
  - `STP_MAX_ITEMS` (macro, line 17) `#define STP_MAX_ITEMS`
  - `STP_MAX_HOSTS` (macro, line 18) `#define STP_MAX_HOSTS`
  - `STP_MAX_EXTS` (macro, line 19) `#define STP_MAX_EXTS`
  - `STP_MAX_ENGINES` (macro, line 20) `#define STP_MAX_ENGINES`
  - `STP_SIDE_W` (macro, line 21) `#define STP_SIDE_W`
  - `STP_SIDE_NARROW` (macro, line 22) `#define STP_SIDE_NARROW`
  - `STP_COMPACT_W` (macro, line 23) `#define STP_COMPACT_W`
  - `STP_COLUMN_W` (macro, line 24) `#define STP_COLUMN_W`
- Imported by: `fuzz/fuzz_settings_page.c`, `gui/bui_window.h`, `include/bookmark_page.h`, `src/settings_page.c`, `tests/test_settings_page.c`

## include/sha2.h
- Doc: sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and...
- Layer: utility
- Language: h
- Symbols:
  - `sha_alg` (enum, line 16)
  - `sha_digest_len` (function, line 21) `size_t sha_digest_len(sha_alg alg);`
  - `sha_alg_from_name` (function, line 24) `int sha_alg_from_name(const char *name, sha_alg *out);`
  - `sha_digest` (function, line 28) `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out);`
  - `FREEDOM_SHA2_H` (macro, line 2) `#define FREEDOM_SHA2_H`
  - `SHA_MAX_DIGEST` (macro, line 18) `#define SHA_MAX_DIGEST`
- Imported by: `src/js_env.c`, `src/sha2.c`, `src/sri.c`, `tests/test_sha2.c`, `tests/test_tab_sri.c`

## include/sheet_cache.h
- Doc: shc_key: Every input of the parse.
- Layer: infrastructure
- Language: h
- Symbols:
  - `shc_key` (struct, line 37)
  - `shc_stats` (struct, line 44)
  - `shc_cache` (type_alias, line 27) `typedef struct shc_cache shc_cache;`
  - `shc_sheet` (type_alias, line 29) `typedef struct shc_sheet shc_sheet;`
  - `hits` (type_alias, line 43) `typedef struct shc_stats { unsigned long hits;`
  - `shc_new` (function, line 54) `shc_cache *shc_new(size_t max_text_bytes);`
  - `shc_set_clock` (function, line 57) `void shc_set_clock(shc_cache *c, uint64_t (*now_us)(void));`
  - `shc_free` (function, line 60) `void shc_free(shc_cache *c);`
  - `shc_acquire` (function, line 65) `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key);`
  - `shc_css` (function, line 69) `const css_sheet *shc_css(const shc_sheet *s);`
  - `shc_release` (function, line 72) `void shc_release(shc_sheet *s);`
  - `shc_current` (function, line 75) `const css_sheet *shc_current(const shc_cache *c);`
  - `shc_current_text` (function, line 78) `const char *shc_current_text(const shc_cache *c, size_t *len);`
  - `shc_stats_get` (function, line 81) `void shc_stats_get(const shc_cache *c, shc_stats *out);`
  - `FREEDOM_SHEET_CACHE_H` (macro, line 14) `#define FREEDOM_SHEET_CACHE_H`
- Depends on: `include/css.h`
- Imported by: `fuzz/fuzz_page_view.c`, `src/page_view_internal.h`, `src/sheet_cache.c`, `src/tab_internal.h`, `tests/test_page_view.c`, `tests/test_sheet_cache.c`

## include/shm_slots.h
- Doc: ss_committed: Chooses the slot to paint into: the current one if free, else the other free one.
- Layer: utility
- Language: h
- Symbols:
  - `ss_state` (struct, line 19)
  - `busy` (type_alias, line 18) `typedef struct ss_state { int busy[SS_COUNT];`
  - `ss_init` (function, line 24) `static inline void ss_init(ss_state *s)`
  - `ss_committed` (function, line 41) `static inline void ss_committed(ss_state *s, int i)`
  - `ss_released` (function, line 49) `static inline int ss_released(ss_state *s, int i)`
  - `FREEDOM_SHM_SLOTS_H` (macro, line 2) `#define FREEDOM_SHM_SLOTS_H`
  - `SS_COUNT` (macro, line 17) `#define SS_COUNT`
- Imported by: `gui/bui_window.h`, `tests/test_shm_slots.c`

## include/smooth_scroll.h
- Doc: from: smooth_scroll (sms_) -- pure arithmetic of the page's animated scroll: a cubic ease-out...
- Layer: utility
- Language: h
- Symbols:
  - `sms_state` (struct, line 18)
  - `from` (type_alias, line 17) `typedef struct sms_state { double from;`
  - `sms_init` (function, line 27) `void sms_init(sms_state *s, double pos);`
  - `sms_jump` (function, line 28) `void sms_jump(sms_state *s, double pos);`
  - `sms_retarget` (function, line 29) `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms);`
  - `sms_sample` (function, line 30) `double sms_sample(sms_state *s, double now_ms);`
  - `sms_goal` (function, line 31) `double sms_goal(const sms_state *s);`
  - `sms_active` (function, line 32) `int sms_active(const sms_state *s);`
  - `FREEDOM_SMOOTH_SCROLL_H` (macro, line 2) `#define FREEDOM_SMOOTH_SCROLL_H`
- Imported by: `fuzz/fuzz_smooth_scroll.c`, `gui/bui_window.h`, `src/smooth_scroll.c`, `tests/test_smooth_scroll.c`

## include/sri.h
- Doc: sri_hash_ok: sri -- Subresource Integrity (spec/sri.md): whether bytes are the ones an integrity...
- Layer: utility
- Language: h
- Symbols:
  - `sri_hash_ok` (function, line 19) `int sri_hash_ok(const char *tok, size_t n, const void *data, size_t len);`
  - `sri_ok` (function, line 22) `int sri_ok(const char *integrity, const void *data, size_t len);`
  - `FREEDOM_SRI_H` (macro, line 2) `#define FREEDOM_SRI_H`
  - `SRI_REFUSED` (macro, line 16) `#define SRI_REFUSED`
- Imported by: `fuzz/fuzz_sri.c`, `src/csp_match.c`, `src/js_fetch.c`, `src/sri.c`, `src/tab_child.c`, `tests/test_sri.c`

## include/style_set.h
- Doc: Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER
- Layer: utility
- Language: h
- Symbols:
  - `sts_keep_mask` (function, line 13) `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep);`
  - `FREEDOM_STYLE_SET_H` (macro, line 2) `#define FREEDOM_STYLE_SET_H`
- Imported by: `fuzz/fuzz_style_set.c`, `src/page_view.c`, `src/style_set.c`, `tests/test_style_set.c`

## include/subreq_batch.h
- Doc: sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char...
- Layer: utility
- Language: h
- Symbols:
  - `sqb_req` (struct, line 16)
  - `sqb_res` (struct, line 26)
  - `ok` (type_alias, line 26) `typedef struct sqb_res { int ok;`
  - `sqb` (type_alias, line 37) `typedef struct sqb sqb;`
  - `sqb_new` (function, line 40) `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx);`
  - `sqb_new_owned` (function, line 43) `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *));`
  - `sqb_abandon` (function, line 46) `void sqb_abandon(sqb *b);`
  - `sqb_submit` (function, line 50) `int sqb_submit(sqb *b, int refused, const sqb_req *req);`
  - `sqb_count` (function, line 51) `size_t sqb_count(const sqb *b);`
  - `sqb_wait_all` (function, line 53) `void sqb_wait_all(sqb *b);`
  - `sqb_result` (function, line 55) `const sqb_res *sqb_result(const sqb *b, size_t i);`
  - `sqb_wait_ready` (function, line 59) `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap);`
  - `sqb_remove` (function, line 62) `void sqb_remove(sqb *b, const size_t *idx, size_t k);`
  - `sqb_reset` (function, line 64) `void sqb_reset(sqb *b);`
  - `sqb_free` (function, line 67) `void sqb_free(sqb *b);`
  - `SUBREQ_BATCH_H` (macro, line 10) `#define SUBREQ_BATCH_H`
  - `SQB_MAX_JOBS` (macro, line 14) `#define SQB_MAX_JOBS`
- Imported by: `src/subreq_batch.c`, `src/tab_internal.h`, `tests/test_subreq_batch.c`

## include/svg_paint.h
- Doc: svp_draw: Paints `img` into the rect [x, y, w, h] of `cr`, scaled uniformly and centred...
- Layer: utility
- Language: h
- Symbols:
  - `svp_draw` (function, line 31) `void svp_draw(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb);`
  - `way` (function, line 35) `* worker rasterizes SVG images this way (spec/svg_raster.md section 3): drawing text * would open fontconfig, i.e....`
  - `svp_draw_images` (function, line 45) `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb, int...`
  - `FREEDOM_SVG_PAINT_H` (macro, line 2) `#define FREEDOM_SVG_PAINT_H`
- Depends on: `include/svg_render.h`
- Imported by: `gui/bui_window.h`, `src/svg_paint.c`, `src/svg_raster.c`

## include/svg_raster.h
- Doc: sr_sniff: 1 when the first element of the document (after BOM, whitespace, the XML *...
- Layer: utility
- Language: h
- Symbols:
  - `sr_sniff` (function, line 30) `int sr_sniff(const uint8_t *bytes, size_t len);`
  - `FREEDOM_SVG_RASTER_H` (macro, line 2) `#define FREEDOM_SVG_RASTER_H`
  - `SR_MAX_IMAGES` (macro, line 23) `#define SR_MAX_IMAGES`
  - `SR_SNIFF_MAX` (macro, line 24) `#define SR_SNIFF_MAX`
  - `SR_MAX_DIM` (macro, line 25) `#define SR_MAX_DIM`
  - `SR_MIN_RASTER` (macro, line 26) `#define SR_MIN_RASTER`
- Depends on: `include/image_decode.h`
- Imported by: `fuzz/fuzz_image_decode.c`, `src/js_canvas.c`, `src/svg_raster.c`, `src/tab_internal.h`, `tests/test_svg_raster.c`

## include/svg_render.h
- Doc: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g>...
- Layer: presentation
- Language: h
- Symbols:
  - `sv_seg` (struct, line 75)
  - `sv_shape` (struct, line 86)
  - `sv_stop` (struct, line 118)
  - `sv_grad` (struct, line 122)
  - `sv_clip` (struct, line 132)
  - `sv_image` (struct, line 139)
  - `sv_status` (enum, line 26)
  - `sv_shape_kind` (enum, line 53)
  - `sv_verb` (enum, line 68)
  - `verb` (type_alias, line 74) `typedef struct sv_seg { int verb;`
  - `kind` (type_alias, line 86) `typedef struct sv_shape { int kind;`
  - `opacity` (type_alias, line 117) `typedef struct sv_stop { double offset, opacity;`
  - `user_space` (type_alias, line 122) `typedef struct sv_grad { int radial, user_space;`
  - `count` (type_alias, line 132) `typedef struct sv_clip { size_t first, count;`
  - `height` (type_alias, line 138) `typedef struct sv_image { double width, height;`
  - `against` (function, line 171) `* that box IS the viewport a percentage or a <symbol> measures against (SVG 2 8.9), and only the * layout knows it....`
  - `asks` (function, line 177) `* preserveAspectRatio asks (SVG 2 8.6): meet = all of the viewBox shows, slice = it covers the box, * none = each...`
  - `FREEDOM_SVG_RENDER_H` (macro, line 2) `#define FREEDOM_SVG_RENDER_H`
  - `SV_MAX_SHAPES` (macro, line 33) `#define SV_MAX_SHAPES`
  - `SV_MAX_POINTS` (macro, line 34) `#define SV_MAX_POINTS`
  - `SV_MAX_SEGS` (macro, line 35) `#define SV_MAX_SEGS`
  - `SV_MAX_DEPTH` (macro, line 36) `#define SV_MAX_DEPTH`
  - `SV_TEXT_MAX` (macro, line 37) `#define SV_TEXT_MAX`
  - `SV_MAX_IDS` (macro, line 38) `#define SV_MAX_IDS`
  - `SV_MAX_GRADS` (macro, line 39) `#define SV_MAX_GRADS`
  - `SV_MAX_STOPS` (macro, line 40) `#define SV_MAX_STOPS`
  - `SV_MAX_CLIPS` (macro, line 41) `#define SV_MAX_CLIPS`
  - `SV_MAX_HREF` (macro, line 42) `#define SV_MAX_HREF`
  - `SV_MAX_USE` (macro, line 43) `#define SV_MAX_USE`
  - `SV_MAX_VISITS` (macro, line 44) `#define SV_MAX_VISITS`
  - `SV_MAX_INPUT` (macro, line 45) `#define SV_MAX_INPUT`
  - `SV_MAX_BOX` (macro, line 49) `#define SV_MAX_BOX`
  - `SV_DEFAULT_W` (macro, line 50) `#define SV_DEFAULT_W`
  - `SV_DEFAULT_H` (macro, line 51) `#define SV_DEFAULT_H`
  - `SV_MAX_DASHES` (macro, line 85) `#define SV_MAX_DASHES`
- Imported by: `fuzz/fuzz_svg_render.c`, `gui/bui_window.h`, `include/svg_paint.h`, `src/page_view_internal.h`, `src/svg_raster.c`, `src/svg_render.c`, `tests/test_page_view.c`, `tests/test_svg_render.c`


Next: [KB_include_p11.md](KB_include_p11.md)
