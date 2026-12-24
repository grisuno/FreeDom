# Subsystem: include (page 9 of 11)
Previous: [KB_include_p8.md](KB_include_p8.md)

## include/pres_hints.h
- Doc: pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
- Layer: utility
- Language: h
- Symbols:
  - `ph_top` (enum, line 32)
  - `ph_parse_dimension` (function, line 24) `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);`
  - `ph_top_layer` (function, line 35) `void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop);`
  - `ph_apply` (function, line 37) `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);`
  - `ph_parse_nonneg` (function, line 40) `int ph_parse_nonneg(const char *s, size_t len, int *out);`
  - `ph_parse_valign` (function, line 44) `int ph_parse_valign(const char *s, size_t len);`
  - `ph_table_cellpadding` (function, line 47) `int ph_table_cellpadding(ph_attr_fn get, void *ctx);`
  - `ph_cell_padding` (function, line 51) `void ph_cell_padding(int cellpad, css_style *cs);`
  - `ph_table_border` (function, line 58) `int ph_table_border(ph_attr_fn get, void *ctx, int *color);`
  - `ph_frame` (function, line 62) `void ph_frame(int width, int style, int color, css_style *cs);`
  - `ph_row_box` (function, line 65) `void ph_row_box(css_style *cs);`
  - `FREEDOM_PRES_HINTS_H` (macro, line 8) `#define FREEDOM_PRES_HINTS_H`
  - `PH_ATTR_MAX` (macro, line 17) `#define PH_ATTR_MAX`
  - `PH_DIM_MAX_PX` (macro, line 18) `#define PH_DIM_MAX_PX`
  - `PH_CENTERED` (macro, line 26) `#define PH_CENTERED`
  - `PH_QUIRKS` (macro, line 27) `#define PH_QUIRKS`
  - `PH_FRAME_COLOR` (macro, line 54) `#define PH_FRAME_COLOR`
- Depends on: `include/css.h`
- Imported by: `fuzz/fuzz_table_layout.c`, `src/page_view_internal.h`, `src/pres_hints.c`, `tests/test_pres_hints.c`

## include/profile.h
- Doc: profile_close: Loads and decrypts prefs.bin over an out ALREADY initialised (prefs_init).
- Layer: utility
- Language: h
- Symbols:
  - `profile_ctx` (struct, line 46)
  - `profile_status` (enum, line 35)
  - `dir` (type_alias, line 45) `typedef struct profile_ctx { char dir[1024];`
  - `absent` (function, line 53) `* the keyfile when absent (0600, atomic write);`
  - `closed` (function, line 54) `* wrong size fails closed (PROFILE_ERR_KEY, never overwritten). Derives the * AEAD key (Argon2id, per-device salt)...`
  - `profile_close` (function, line 67) `void profile_close(profile_ctx *ctx);`
  - `FREEDOM_PROFILE_H` (macro, line 2) `#define FREEDOM_PROFILE_H`
  - `PROFILE_KEY_FILE` (macro, line 32) `#define PROFILE_KEY_FILE`
  - `PROFILE_PREFS_FILE` (macro, line 33) `#define PROFILE_PREFS_FILE`
- Depends on: `include/local_store.h`, `include/prefs.h`
- Imported by: `gui/bui_window.h`, `src/profile.c`, `tests/test_profile.c`

## include/psl_data.h
- Layer: data_access
- Language: h
- Symbols:
  - `psl_rules` (variable, line 21) `extern const char *const psl_rules[];`
  - `psl_rules_n` (variable, line 22) `extern const size_t psl_rules_n;`
  - `psl_wildcards` (variable, line 23) `extern const char *const psl_wildcards[];`
  - `psl_wildcards_n` (variable, line 24) `extern const size_t psl_wildcards_n;`
  - `psl_exceptions` (variable, line 25) `extern const char *const psl_exceptions[];`
  - `psl_exceptions_n` (variable, line 26) `extern const size_t psl_exceptions_n;`
  - `FREEDOM_PSL_DATA_H` (macro, line 2) `#define FREEDOM_PSL_DATA_H`
- Imported by: `src/request_policy.c`

## include/render_doc.h
- Doc: img_fail_reason: Reason an ALLOWed image could not be loaded (post-decision failure).
- Layer: presentation
- Language: h
- Symbols:
  - `rd_block` (struct, line 69)
  - `rd_doc` (struct, line 283)
  - `img_fail_reason` (enum, line 35)
  - `rd_kind` (enum, line 43)
  - `rd_status` (enum, line 323)
  - `kind` (type_alias, line 68) `typedef struct rd_block { rd_kind kind;`
  - `list` (function, line 19) `* inert display list (page_view) and the presentation orchestrator (the GUI and * the --headless writer). It decides...`
  - `RD_IMAGE` (function, line 60) `* RD_IMAGE (image src) and RD_INPUT (the owning form's action);`
  - `form` (function, line 64) `* form (-1 = none);`
  - `default` (function, line 165) `* default (layout is structure, not author styling, and leaks nothing to the * network) so the presentation layer...`
  - `to` (function, line 269) `* belongs to (-1 = none);`
  - `rdp_images_warning` (function, line 332) `* rdp_images_warning() is prepended so the user is always told. Each image * becomes an RD_IMAGE block whose...`
  - `rd_free` (function, line 342) `void rd_free(rd_doc *d);`
  - `rd_count` (function, line 345) `size_t rd_count(const rd_doc *d);`
  - `rd_at` (function, line 346) `const rd_block *rd_at(const rd_doc *d, size_t i);`
  - `rd_link_of` (function, line 351) `const char *rd_link_of(const rd_doc *d, dom_node_id node);`
  - `rd_link_blank` (function, line 353) `int rd_link_blank(const rd_doc *d, const char *href);`
  - `rd_image_url` (function, line 357) `const char *rd_image_url(const rd_doc *d, const char *url);`
  - `rd_canvas_find` (function, line 358) `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href);`
  - `rd_box_count` (function, line 359) `size_t rd_box_count(const rd_doc *d);`
  - `rd_box_at` (function, line 360) `const pv_box_def *rd_box_at(const rd_doc *d, size_t i);`
  - `rd_motion` (function, line 362) `const cmo_table *rd_motion(const rd_doc *d);`
  - `rd_motion_show` (function, line 365) `void rd_motion_show(rd_doc *d, const mo_state *s);`
  - `rd_cont_count` (function, line 369) `size_t rd_cont_count(const rd_doc *d);`
  - `rd_cont_at` (function, line 370) `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i);`
  - `rd_kind_name` (function, line 374) `const char *rd_kind_name(rd_kind k);`
  - `rd_block_tag` (function, line 382) `const char *rd_block_tag(const rd_block *b);`
  - `rd_block_heading_level` (function, line 389) `int rd_block_heading_level(const rd_block *b);`
  - `decision` (function, line 392) `* decision (e.g. "image (allowed)" / "image blocked: tracking pixel"). Never * NULL. */ const char...`
  - `IMG_FAIL_OK` (function, line 398) `* IMG_FAIL_OK (not a failure) or the reason is unknown. */ const char *rd_image_fail_label(img_fail_reason reason);`
  - `rd_input_label` (function, line 403) `const char *rd_input_label(int input_type);`
  - `rd_input_invisible` (function, line 408) `int rd_input_invisible(int input_type);`
  - `FREEDOM_RENDER_DOC_H` (macro, line 2) `#define FREEDOM_RENDER_DOC_H`
  - `RD_UA_CONTROL_FONT` (macro, line 66) `#define RD_UA_CONTROL_FONT`
  - `RD_UA_CONTROL_INK` (macro, line 67) `#define RD_UA_CONTROL_INK`
- Depends on: `include/motion.h`, `include/page_view.h`, `include/render_policy.h`
- Imported by: `fuzz/fuzz_dom_debug.c`, `gui/bui_window.h`, `include/dom_debug.h`, `src/freedom.c`, `src/render_doc.c`, `tests/test_dom_debug.c`, `tests/test_render_doc.c`

## include/render_policy.h
- Doc: rdp_caps: Render capabilities for a page.
- Layer: presentation
- Language: h
- Symbols:
  - `rdp_caps` (struct, line 32)
  - `rdp_img_decision` (enum, line 39)
  - `images` (type_alias, line 32) `typedef struct rdp_caps { bool images;`
  - `rdp_is_tracking_pixel` (function, line 53) `int rdp_is_tracking_pixel(int w, int h);`
  - `size` (function, line 56) `* announced size (e.g. <img width height>);`
  - `rdp_img_reason` (function, line 66) `const char *rdp_img_reason(rdp_img_decision d);`
  - `rdp_images_warning` (function, line 69) `const char *rdp_images_warning(void);`
  - `FREEDOM_RENDER_POLICY_H` (macro, line 2) `#define FREEDOM_RENDER_POLICY_H`
  - `RDP_TRACKER_MAX_DIM` (macro, line 27) `#define RDP_TRACKER_MAX_DIM`
- Imported by: `fuzz/fuzz_dom_debug.c`, `gui/bui_window.h`, `include/render_doc.h`, `include/webcaps.h`, `src/freedom.c`, `src/render_policy.c`, `tests/test_dom_debug.c`, `tests/test_render_doc.c`, `tests/test_render_policy.c`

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
- Imported by: `fuzz/fuzz_req_meta.c`, `include/secure_fetch.h`, `src/frame_host.c`, `src/prefetch.c`, `src/req_meta.c`, `src/tab_child_css.c`, `src/web_request.c`, `src/webext_store.c`, `src/webfont_load.c`, `tests/test_ext_host.c`, `tests/test_req_meta.c`, `tests/test_web_request.c`, `tests/test_webext.c`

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
- Imported by: `fuzz/fuzz_hls.c`, `fuzz/fuzz_request_headers.c`, `gui/bui_window.h`, `src/cookie.c`, `src/dnr.c`, `src/freedom.c`, `src/hls.c`, `src/render_policy.c`, `src/req_meta.c`, `src/request_policy.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `src/web_request.c`, `tests/test_request_flow.c`, `tests/test_request_policy.c`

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
  - `sf_response` (struct, line 176)
  - `sf_status` (enum, line 25)
  - `sf_policy` (enum, line 48)
  - `sf_proxy_type` (enum, line 77)
  - `sf_xfer_phase` (enum, line 89)
  - `policy` (type_alias, line 90) `typedef struct sf_config { sf_policy policy;`
  - `status` (type_alias, line 175) `typedef struct sf_response { sf_status status;`
  - `sf_ws` (type_alias, line 375) `typedef struct sf_ws sf_ws;`
  - `validators` (function, line 19) `* The security logic lives in pure validators (no I/O);`
  - `rp_sanitize_request_headers` (function, line 129) `* rp_sanitize_request_headers ("Name: value\n" lines);`
  - `sf_global_init` (function, line 275) `void sf_global_init(void);`
  - `sf_cookie_sent_for` (function, line 280) `size_t sf_cookie_sent_for(const char *url, char *out, size_t outsz);`
  - `page` (function, line 284) `* a trusted page (the caller gates). Safe from any thread. */ char *sf_document_cookie(const char *url, const char...`
  - `sf_cookie_lines` (function, line 288) `char **sf_cookie_lines(size_t *n);`
  - `sf_cookie_lines_free` (function, line 289) `void sf_cookie_lines_free(char **v, size_t n);`
  - `sf_cookie_store` (function, line 290) `int sf_cookie_store(const char *line);`
  - `sf_user_agent_or_default` (function, line 298) `const char *sf_user_agent_or_default(const char *ua);`
  - `sf_accept_language_or_default` (function, line 302) `const char *sf_accept_language_or_default(const char *lang);`
  - `sf_impersonate_kex_groups` (function, line 306) `const char *sf_impersonate_kex_groups(void);`
  - `sf_impersonate_tls13_ciphers` (function, line 307) `const char *sf_impersonate_tls13_ciphers(void);`
  - `skipped` (function, line 327) `* skipped (a classical key exchange is accepted);`
  - `sf_is_redirect_code` (function, line 338) `int sf_is_redirect_code(long http_code);`
  - `sf_document_url` (function, line 344) `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);`
  - `sf_header_value` (function, line 355) `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);`
  - `bits` (function, line 392) `* *flags receives CURLWS_* bits (text/binary/close/cont);`
  - `sf_ws_fd` (function, line 399) `int sf_ws_fd(const sf_ws *ws);`
  - `sf_ws_close` (function, line 402) `void sf_ws_close(sf_ws *ws);`
  - `connection` (function, line 406) `* on each connection (Zero Trust). Each target is re-validated and a downgrade * to http:// is refused. Exceeding...`
  - `sf_get` (function, line 415) `* sf_get (Zero Trust): an insecure POST is not representable. Does not follow * redirects (the caller inspects...`
  - `sf_response_free` (function, line 426) `void sf_response_free(sf_response *resp);`
  - `exhausted` (function, line 437) `* is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */ int sf_fallback_policy(sf_status...`
  - `left` (function, line 441) `* POST only if it never left (request_sent 0): resending one that the server may already have * acted on spends a...`
  - `sf_rcache_put` (function, line 464) `int sf_rcache_put(const char *from, const char *to, time_t now);`
  - `sf_rcache_get` (function, line 465) `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap);`
  - `sf_rcache_clear` (function, line 466) `void sf_rcache_clear(void);`
  - `sf_rcache_set_backing` (function, line 475) `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);`
  - `FREEDOM_SECURE_FETCH_H` (macro, line 2) `#define FREEDOM_SECURE_FETCH_H`
  - `SF_META_MAX` (macro, line 84) `#define SF_META_MAX`
  - `SF_RESPONSE_HEADERS_MAX` (macro, line 85) `#define SF_RESPONSE_HEADERS_MAX`
  - `SF_HDR_CANCEL` (macro, line 87) `#define SF_HDR_CANCEL`
  - `SF_DEFAULT_KEX_GROUPS` (macro, line 214) `#define SF_DEFAULT_KEX_GROUPS`
  - `SF_IMPERSONATE_KEX_GROUPS` (macro, line 223) `#define SF_IMPERSONATE_KEX_GROUPS`
  - `SF_IMPERSONATE_TLS13_CIPHERS` (macro, line 224) `#define SF_IMPERSONATE_TLS13_CIPHERS`
  - `SF_IMPERSONATE_TLS12_CIPHERS` (macro, line 228) `#define SF_IMPERSONATE_TLS12_CIPHERS`
  - `SF_DEFAULT_USER_AGENT` (macro, line 239) `#define SF_DEFAULT_USER_AGENT`
  - `SF_DEFAULT_MAX_BODY` (macro, line 240) `#define SF_DEFAULT_MAX_BODY`
  - `SF_DEFAULT_TIMEOUT_MS` (macro, line 241) `#define SF_DEFAULT_TIMEOUT_MS`
  - `SF_CONNECT_TIMEOUT_MS` (macro, line 264) `#define SF_CONNECT_TIMEOUT_MS`
  - `SF_SUBRESOURCE_TIMEOUT_MS` (macro, line 265) `#define SF_SUBRESOURCE_TIMEOUT_MS`
  - `SF_DEFAULT_MAX_REDIRECTS` (macro, line 266) `#define SF_DEFAULT_MAX_REDIRECTS`
  - `SF_MAX_URL` (macro, line 267) `#define SF_MAX_URL`
  - `SF_WS_MAX_MESSAGE` (macro, line 374) `#define SF_WS_MAX_MESSAGE`
- Depends on: `include/anti_fp.h`, `include/req_meta.h`
- Imported by: `gui/bui_window.h`, `include/cached_fetch.h`, `include/ws_hub.h`, `src/freedom.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `tests/itest_secure_fetch.c`, `tests/test_request_flow.c`, `tests/test_secure_fetch.c`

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
- Doc: stp_item: STP_K_HOST,             /* a host row (text only) STP_K_REMOVE,           /* the cross...
- Layer: presentation
- Language: h
- Symbols:
  - `stp_rect` (struct, line 119)
  - `stp_item` (struct, line 122)
  - `stp_state` (struct, line 135)
  - `stp_layout` (struct, line 164)
  - `stp_cat` (enum, line 26)
  - `stp_theme` (enum, line 37)
  - `stp_js` (enum, line 38)
  - `stp_list` (enum, line 41)
  - `stp_opt` (enum, line 44)
  - `stp_field` (enum, line 62)
  - `stp_act` (enum, line 74)
  - `stp_store` (enum, line 98)
  - `stp_kind` (enum, line 101)
  - `stp_font` (enum, line 114)
  - `h` (type_alias, line 118) `typedef struct stp_rect { double x, y, w, h;`
  - `kind` (type_alias, line 122) `typedef struct stp_item { stp_kind kind;`
  - `cat` (type_alias, line 135) `typedef struct stp_state { stp_cat cat;`
  - `it` (type_alias, line 163) `typedef struct stp_layout { stp_item it[STP_MAX_ITEMS];`
  - `stp_store_url` (function, line 99) `const char *stp_store_url(int store);`
  - `stp_build` (function, line 172) `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout *out);`
  - `stp_hit` (function, line 176) `const stp_item *stp_hit(const stp_layout *l, double x, double y);`
  - `stp_step` (function, line 180) `int stp_step(const stp_layout *l, int from, int dir);`
  - `stp_find` (function, line 183) `int stp_find(const stp_layout *l, stp_act act, int arg);`
  - `stp_wrap` (function, line 187) `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len);`
  - `stp_line_h` (function, line 190) `double stp_line_h(stp_font f);`
  - `stp_cat_name` (function, line 196) `const char *stp_cat_name(stp_cat c);`
  - `stp_cat_title` (function, line 197) `const char *stp_cat_title(stp_cat c);`
  - `stp_list_file` (function, line 200) `const char *stp_list_file(stp_list l);`
  - `FREEDOM_SETTINGS_PAGE_H` (macro, line 2) `#define FREEDOM_SETTINGS_PAGE_H`
  - `STP_MAX_ITEMS` (macro, line 17) `#define STP_MAX_ITEMS`
  - `STP_MAX_HOSTS` (macro, line 18) `#define STP_MAX_HOSTS`
  - `STP_MAX_EXTS` (macro, line 19) `#define STP_MAX_EXTS`
  - `STP_MAX_ENGINES` (macro, line 20) `#define STP_MAX_ENGINES`
  - `STP_SIDE_W` (macro, line 21) `#define STP_SIDE_W`
  - `STP_SIDE_NARROW` (macro, line 22) `#define STP_SIDE_NARROW`
  - `STP_COMPACT_W` (macro, line 23) `#define STP_COMPACT_W`
  - `STP_COLUMN_W` (macro, line 24) `#define STP_COLUMN_W`
- Imported by: `fuzz/fuzz_settings_page.c`, `gui/bui_window.h`, `src/settings_page.c`, `tests/test_settings_page.c`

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
- Imported by: `src/js_env.c`, `src/sha2.c`, `tests/test_sha2.c`

## include/sheet_cache.h
- Doc: shc_key: Every input of the parse.
- Layer: infrastructure
- Language: h
- Symbols:
  - `shc_key` (struct, line 36)
  - `shc_stats` (struct, line 43)
  - `shc_cache` (type_alias, line 26) `typedef struct shc_cache shc_cache;`
  - `shc_sheet` (type_alias, line 28) `typedef struct shc_sheet shc_sheet;`
  - `hits` (type_alias, line 42) `typedef struct shc_stats { unsigned long hits;`
  - `shc_new` (function, line 52) `shc_cache *shc_new(size_t max_text_bytes);`
  - `shc_free` (function, line 55) `void shc_free(shc_cache *c);`
  - `shc_acquire` (function, line 60) `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key);`
  - `shc_css` (function, line 64) `const css_sheet *shc_css(const shc_sheet *s);`
  - `shc_release` (function, line 67) `void shc_release(shc_sheet *s);`
  - `shc_current` (function, line 70) `const css_sheet *shc_current(const shc_cache *c);`
  - `shc_stats_get` (function, line 73) `void shc_stats_get(const shc_cache *c, shc_stats *out);`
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


Next: [KB_include_p10.md](KB_include_p10.md)
