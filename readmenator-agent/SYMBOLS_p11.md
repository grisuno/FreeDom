# Symbols (page 11 of 33)
Previous: [SYMBOLS_p10.md](SYMBOLS_p10.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `prefs_init` | function | `include/prefs.h:70` | `void prefs_init(prefs_state *p);` |
| `prefs_state` | struct | `include/prefs.h:50` | `` |
| `prefs_status` | enum | `include/prefs.h:36` | `` |
| `prefs_suggest` | function | `include/prefs.h:105` | `int prefs_suggest(const prefs_state *p, const char *query, char *out, size_t row_len, int max_rows);` |
| `theme_mode` | type_alias | `include/prefs.h:49` | `typedef struct prefs_state { int theme_mode;` |
| `FREEDOM_PRES_HINTS_H` | macro | `include/pres_hints.h:8` | `#define FREEDOM_PRES_HINTS_H` |
| `PH_ATTR_MAX` | macro | `include/pres_hints.h:17` | `#define PH_ATTR_MAX` |
| `PH_CENTERED` | macro | `include/pres_hints.h:26` | `#define PH_CENTERED` |
| `PH_DIM_MAX_PX` | macro | `include/pres_hints.h:18` | `#define PH_DIM_MAX_PX` |
| `PH_FRAME_COLOR` | macro | `include/pres_hints.h:48` | `#define PH_FRAME_COLOR` |
| `PH_QUIRKS` | macro | `include/pres_hints.h:27` | `#define PH_QUIRKS` |
| `ph_apply` | function | `include/pres_hints.h:31` | `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);` |
| `ph_cell_padding` | function | `include/pres_hints.h:45` | `void ph_cell_padding(int cellpad, css_style *cs);` |
| `ph_frame` | function | `include/pres_hints.h:56` | `void ph_frame(int width, int style, int color, css_style *cs);` |
| `ph_parse_dimension` | function | `include/pres_hints.h:24` | `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);` |
| `ph_parse_nonneg` | function | `include/pres_hints.h:34` | `int ph_parse_nonneg(const char *s, size_t len, int *out);` |
| `ph_parse_valign` | function | `include/pres_hints.h:38` | `int ph_parse_valign(const char *s, size_t len);` |
| `ph_row_box` | function | `include/pres_hints.h:59` | `void ph_row_box(css_style *cs);` |
| `ph_table_border` | function | `include/pres_hints.h:52` | `int ph_table_border(ph_attr_fn get, void *ctx, int *color);` |
| `ph_table_cellpadding` | function | `include/pres_hints.h:41` | `int ph_table_cellpadding(ph_attr_fn get, void *ctx);` |
| `FREEDOM_PROFILE_H` | macro | `include/profile.h:2` | `#define FREEDOM_PROFILE_H` |
| `PROFILE_KEY_FILE` | macro | `include/profile.h:32` | `#define PROFILE_KEY_FILE` |
| `PROFILE_PREFS_FILE` | macro | `include/profile.h:33` | `#define PROFILE_PREFS_FILE` |
| `absent` | function | `include/profile.h:53` | `* the keyfile when absent (0600, atomic write);` |
| `closed` | function | `include/profile.h:54` | `* wrong size fails closed (PROFILE_ERR_KEY, never overwritten). Derives the * AEAD key (Argon2id, per-device salt)...` |
| `dir` | type_alias | `include/profile.h:45` | `typedef struct profile_ctx { char dir[1024];` |
| `profile_close` | function | `include/profile.h:67` | `void profile_close(profile_ctx *ctx);` |
| `profile_ctx` | struct | `include/profile.h:46` | `` |
| `profile_status` | enum | `include/profile.h:35` | `` |
| `FREEDOM_PSL_DATA_H` | macro | `include/psl_data.h:2` | `#define FREEDOM_PSL_DATA_H` |
| `psl_exceptions` | variable | `include/psl_data.h:25` | `extern const char *const psl_exceptions[];` |
| `psl_exceptions_n` | variable | `include/psl_data.h:26` | `extern const size_t psl_exceptions_n;` |
| `psl_rules` | variable | `include/psl_data.h:21` | `extern const char *const psl_rules[];` |
| `psl_rules_n` | variable | `include/psl_data.h:22` | `extern const size_t psl_rules_n;` |
| `psl_wildcards` | variable | `include/psl_data.h:23` | `extern const char *const psl_wildcards[];` |
| `psl_wildcards_n` | variable | `include/psl_data.h:24` | `extern const size_t psl_wildcards_n;` |
| `FREEDOM_RENDER_DOC_H` | macro | `include/render_doc.h:2` | `#define FREEDOM_RENDER_DOC_H` |
| `IMG_FAIL_OK` | function | `include/render_doc.h:387` | `* IMG_FAIL_OK (not a failure) or the reason is unknown. */ const char *rd_image_fail_label(img_fail_reason reason);` |
| `RD_IMAGE` | function | `include/render_doc.h:59` | `* RD_IMAGE (image src) and RD_INPUT (the owning form's action);` |
| `RD_UA_CONTROL_FONT` | macro | `include/render_doc.h:65` | `#define RD_UA_CONTROL_FONT` |
| `RD_UA_CONTROL_INK` | macro | `include/render_doc.h:66` | `#define RD_UA_CONTROL_INK` |
| `decision` | function | `include/render_doc.h:381` | `* decision (e.g. "image (allowed)" / "image blocked: tracking pixel"). Never * NULL. */ const char...` |
| `default` | function | `include/render_doc.h:164` | `* default (layout is structure, not author styling, and leaks nothing to the * network) so the presentation layer...` |
| `form` | function | `include/render_doc.h:63` | `* form (-1 = none);` |
| `img_fail_reason` | enum | `include/render_doc.h:34` | `` |
| `kind` | type_alias | `include/render_doc.h:67` | `typedef struct rd_block { rd_kind kind;` |
| `list` | function | `include/render_doc.h:18` | `* inert display list (page_view) and the presentation orchestrator (the GUI and * the --headless writer). It decides...` |
| `rd_at` | function | `include/render_doc.h:342` | `const rd_block *rd_at(const rd_doc *d, size_t i);` |
| `rd_block` | struct | `include/render_doc.h:68` | `` |
| `rd_block_heading_level` | function | `include/render_doc.h:378` | `int rd_block_heading_level(const rd_block *b);` |
| `rd_block_tag` | function | `include/render_doc.h:371` | `const char *rd_block_tag(const rd_block *b);` |
| `rd_box_at` | function | `include/render_doc.h:354` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i);` |
| `rd_box_count` | function | `include/render_doc.h:353` | `size_t rd_box_count(const rd_doc *d);` |
| `rd_canvas_find` | function | `include/render_doc.h:352` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href);` |
| `rd_cont_at` | function | `include/render_doc.h:359` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i);` |
| `rd_cont_count` | function | `include/render_doc.h:358` | `size_t rd_cont_count(const rd_doc *d);` |
| `rd_count` | function | `include/render_doc.h:341` | `size_t rd_count(const rd_doc *d);` |
| `rd_doc` | struct | `include/render_doc.h:279` | `` |
| `rd_free` | function | `include/render_doc.h:338` | `void rd_free(rd_doc *d);` |
| `rd_image_url` | function | `include/render_doc.h:351` | `const char *rd_image_url(const rd_doc *d, const char *url);` |
| `rd_input_invisible` | function | `include/render_doc.h:397` | `int rd_input_invisible(int input_type);` |
| `rd_input_label` | function | `include/render_doc.h:392` | `const char *rd_input_label(int input_type);` |
| `rd_kind` | enum | `include/render_doc.h:42` | `` |
| `rd_kind_name` | function | `include/render_doc.h:363` | `const char *rd_kind_name(rd_kind k);` |
| `rd_link_of` | function | `include/render_doc.h:347` | `const char *rd_link_of(const rd_doc *d, dom_node_id node);` |
| `rd_status` | enum | `include/render_doc.h:319` | `` |
| `rdp_images_warning` | function | `include/render_doc.h:328` | `* rdp_images_warning() is prepended so the user is always told. Each image * becomes an RD_IMAGE block whose...` |
| `to` | function | `include/render_doc.h:265` | `* belongs to (-1 = none);` |
| `FREEDOM_RENDER_POLICY_H` | macro | `include/render_policy.h:2` | `#define FREEDOM_RENDER_POLICY_H` |
| `RDP_TRACKER_MAX_DIM` | macro | `include/render_policy.h:27` | `#define RDP_TRACKER_MAX_DIM` |
| `images` | type_alias | `include/render_policy.h:32` | `typedef struct rdp_caps { bool images;` |
| `rdp_caps` | struct | `include/render_policy.h:32` | `` |
| `rdp_images_warning` | function | `include/render_policy.h:69` | `const char *rdp_images_warning(void);` |
| `rdp_img_decision` | enum | `include/render_policy.h:39` | `` |
| `rdp_img_reason` | function | `include/render_policy.h:66` | `const char *rdp_img_reason(rdp_img_decision d);` |
| `rdp_is_tracking_pixel` | function | `include/render_policy.h:53` | `int rdp_is_tracking_pixel(int w, int h);` |
| `size` | function | `include/render_policy.h:56` | `* announced size (e.g. <img width height>);` |
| `FREEDOM_RENDERER_H` | macro | `include/renderer.h:2` | `#define FREEDOM_RENDERER_H` |
| `RD_MAX_FIELD` | macro | `include/renderer.h:38` | `#define RD_MAX_FIELD` |
| `RD_MAX_INPUT` | macro | `include/renderer.h:37` | `#define RD_MAX_INPUT` |
| `rd_result` | struct | `include/renderer.h:29` | `` |
| `rd_result_free` | function | `include/renderer.h:46` | `void rd_result_free(rd_result *out);` |
| `rd_status` | enum | `include/renderer.h:20` | `` |
| `status` | type_alias | `include/renderer.h:28` | `typedef struct rd_result { rd_status status;` |
| `FREEDOM_REQ_META_H` | macro | `include/req_meta.h:4` | `#define FREEDOM_REQ_META_H` |
| `RQM_ORIGIN_MAX` | macro | `include/req_meta.h:18` | `#define RQM_ORIGIN_MAX` |
| `RQM_REFERER_MAX` | macro | `include/req_meta.h:17` | `#define RQM_REFERER_MAX` |
| `RQM_RP_DEFAULT` | macro | `include/req_meta.h:46` | `#define RQM_RP_DEFAULT` |
| `RQM_RP_SCAN_MAX` | macro | `include/req_meta.h:47` | `#define RQM_RP_SCAN_MAX` |
| `is` | function | `include/req_meta.h:37` | `* origin where it is (a trusted page). */ int rqm_referer(const char *initiator, const char *target, int share, char...` |
| `rqm_accept` | function | `include/req_meta.h:22` | `const char *rqm_accept(rqm_dest d);` |
| `rqm_ask` | struct | `include/req_meta.h:75` | `` |
| `rqm_dest_line` | function | `include/req_meta.h:70` | `const char *rqm_dest_line(rqm_dest d);` |
| `rqm_dest_token` | function | `include/req_meta.h:23` | `const char *rqm_dest_token(rqm_dest d);` |
| `rqm_is_navigation` | function | `include/req_meta.h:26` | `int rqm_is_navigation(rqm_dest d);` |
| `rqm_mode` | function | `include/req_meta.h:24` | `const char *rqm_mode(rqm_dest d);` |
| `rqm_origin` | function | `include/req_meta.h:62` | `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method, int share, char *out...` |
| `rqm_origin_of` | function | `include/req_meta.h:34` | `int rqm_origin_of(const char *url, char *out, size_t cap);` |
| `rqm_priority` | function | `include/req_meta.h:25` | `const char *rqm_priority(rqm_dest d);` |
| `rqm_referer_policy` | function | `include/req_meta.h:51` | `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p, char *out, size_t cap);` |
| `rqm_site_token` | function | `include/req_meta.h:30` | `const char *rqm_site_token(rqm_site s);` |
| `rqm_take_dest` | function | `include/req_meta.h:68` | `const char *rqm_take_dest(const char *block, rqm_dest *d);` |
| `FREEDOM_REQUEST_POLICY_H` | macro | `include/request_policy.h:2` | `#define FREEDOM_REQUEST_POLICY_H` |
| `RP_HDR_MAX_BYTES` | macro | `include/request_policy.h:44` | `#define RP_HDR_MAX_BYTES` |
| `RP_HDR_MAX_COUNT` | macro | `include/request_policy.h:43` | `#define RP_HDR_MAX_COUNT` |
| `RP_HDR_NAME_MAX` | macro | `include/request_policy.h:45` | `#define RP_HDR_NAME_MAX` |
| `RP_HDR_VALUE_MAX` | macro | `include/request_policy.h:46` | `#define RP_HDR_VALUE_MAX` |
| `RP_METHOD_MAX` | macro | `include/request_policy.h:64` | `#define RP_METHOD_MAX` |
| `rp_decision` | enum | `include/request_policy.h:21` | `` |
| `rp_headers_drop` | function | `include/request_policy.h:60` | `void rp_headers_drop(char *lines, const char *name);` |
| `rp_headers_have` | function | `include/request_policy.h:73` | `static inline int rp_headers_have(const char *lines, const char *name)` |
| `rp_host_of` | function | `include/request_policy.h:30` | `int rp_host_of(const char *url, char *out, size_t out_size);` |
| `rp_method_ok` | function | `include/request_policy.h:65` | `int rp_method_ok(const char *m);` |
| `rp_redirect_to_get` | function | `include/request_policy.h:69` | `int rp_redirect_to_get(long code, const char *method);` |
| `rp_same_site` | function | `include/request_policy.h:37` | `int rp_same_site(const char *top_level_url, const char *request_url);` |
| `rp_sanitize_request_headers` | function | `include/request_policy.h:57` | `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap);` |
| `rp_site_of` | function | `include/request_policy.h:34` | `int rp_site_of(const char *host, char *out, size_t out_size);` |
| `FREEDOM_SCROLL_REQ_H` | macro | `include/scroll_req.h:2` | `#define FREEDOM_SCROLL_REQ_H` |
| `SRQ_MAX_COORD` | macro | `include/scroll_req.h:21` | `#define SRQ_MAX_COORD` |
| `SRQ_WIRE_N` | macro | `include/scroll_req.h:22` | `#define SRQ_WIRE_N` |
| `kind` | type_alias | `include/scroll_req.h:36` | `typedef struct srq_req { int kind;` |
| `scroll` | type_alias | `include/scroll_req.h:47` | `typedef struct srq_view { double scroll;` |
| `srq_behavior` | enum | `include/scroll_req.h:31` | `` |
| `srq_block` | enum | `include/scroll_req.h:33` | `` |
| `srq_decode` | function | `include/scroll_req.h:65` | `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out);` |
| `srq_encode` | function | `include/scroll_req.h:59` | `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N]);` |
| `srq_kind` | enum | `include/scroll_req.h:24` | `` |
| `srq_req` | struct | `include/scroll_req.h:37` | `` |
| `srq_smooth` | function | `include/scroll_req.h:77` | `int srq_smooth(const srq_req *r, int root_smooth);` |
| `srq_target` | function | `include/scroll_req.h:72` | `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom, double *out);` |
| `srq_view` | struct | `include/scroll_req.h:48` | `` |
| `EXCLUDED` | function | `include/secure_fetch.h:273` | `* cookies are EXCLUDED (network-only, never exposed to JS) and expired cookies skipped. * Only for a TRUSTED host...` |
| `FREEDOM_SECURE_FETCH_H` | macro | `include/secure_fetch.h:2` | `#define FREEDOM_SECURE_FETCH_H` |
| `SF_CONNECT_TIMEOUT_MS` | macro | `include/secure_fetch.h:256` | `#define SF_CONNECT_TIMEOUT_MS` |
| `SF_DEFAULT_KEX_GROUPS` | macro | `include/secure_fetch.h:206` | `#define SF_DEFAULT_KEX_GROUPS` |
| `SF_DEFAULT_MAX_BODY` | macro | `include/secure_fetch.h:232` | `#define SF_DEFAULT_MAX_BODY` |
| `SF_DEFAULT_MAX_REDIRECTS` | macro | `include/secure_fetch.h:258` | `#define SF_DEFAULT_MAX_REDIRECTS` |
| `SF_DEFAULT_TIMEOUT_MS` | macro | `include/secure_fetch.h:233` | `#define SF_DEFAULT_TIMEOUT_MS` |
| `SF_DEFAULT_USER_AGENT` | macro | `include/secure_fetch.h:231` | `#define SF_DEFAULT_USER_AGENT` |
| `SF_HDR_CANCEL` | macro | `include/secure_fetch.h:87` | `#define SF_HDR_CANCEL` |
| `SF_IMPERSONATE_KEX_GROUPS` | macro | `include/secure_fetch.h:215` | `#define SF_IMPERSONATE_KEX_GROUPS` |
| `SF_IMPERSONATE_TLS12_CIPHERS` | macro | `include/secure_fetch.h:220` | `#define SF_IMPERSONATE_TLS12_CIPHERS` |
| `SF_IMPERSONATE_TLS13_CIPHERS` | macro | `include/secure_fetch.h:216` | `#define SF_IMPERSONATE_TLS13_CIPHERS` |
| `SF_MAX_URL` | macro | `include/secure_fetch.h:259` | `#define SF_MAX_URL` |
| `SF_META_MAX` | macro | `include/secure_fetch.h:84` | `#define SF_META_MAX` |
| `SF_RESPONSE_HEADERS_MAX` | macro | `include/secure_fetch.h:85` | `#define SF_RESPONSE_HEADERS_MAX` |
| `SF_SUBRESOURCE_TIMEOUT_MS` | macro | `include/secure_fetch.h:257` | `#define SF_SUBRESOURCE_TIMEOUT_MS` |
| `SF_WS_MAX_MESSAGE` | macro | `include/secure_fetch.h:373` | `#define SF_WS_MAX_MESSAGE` |
| `bits` | function | `include/secure_fetch.h:391` | `* *flags receives CURLWS_* bits (text/binary/close/cont);` |
| `connection` | function | `include/secure_fetch.h:405` | `* on each connection (Zero Trust). Each target is re-validated and a downgrade * to http:// is refused. Exceeding...` |
| `exhausted` | function | `include/secure_fetch.h:436` | `* is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */ int sf_fallback_policy(sf_status...` |
| `left` | function | `include/secure_fetch.h:440` | `* POST only if it never left (request_sent 0): resending one that the server may already have * acted on spends a...` |
| `policy` | type_alias | `include/secure_fetch.h:88` | `typedef struct sf_config { sf_policy policy;` |
| `rp_sanitize_request_headers` | function | `include/secure_fetch.h:127` | `* rp_sanitize_request_headers ("Name: value\n" lines);` |
| `sf_accept_language_or_default` | function | `include/secure_fetch.h:301` | `const char *sf_accept_language_or_default(const char *lang);` |
| `sf_chain_info` | struct | `include/secure_fetch.h:68` | `` |
| `sf_config` | struct | `include/secure_fetch.h:89` | `` |
| `sf_cookie_line_matches` | function | `include/secure_fetch.h:288` | `int sf_cookie_line_matches(const char *line, const char *host, const char *path, long now, char *out, size_t outsz);` |
| `sf_cookie_put` | function | `include/secure_fetch.h:283` | `void sf_cookie_put(const char *url, const char *namevalue);` |
| `sf_cookie_sent_for` | function | `include/secure_fetch.h:278` | `size_t sf_cookie_sent_for(const char *url, char *out, size_t outsz);` |
| `sf_document_url` | function | `include/secure_fetch.h:343` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);` |
| `sf_get` | function | `include/secure_fetch.h:414` | `* sf_get (Zero Trust): an insecure POST is not representable. Does not follow * redirects (the caller inspects...` |
| `sf_global_init` | function | `include/secure_fetch.h:267` | `void sf_global_init(void);` |
| `sf_header_value` | function | `include/secure_fetch.h:354` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);` |
| `sf_impersonate_kex_groups` | function | `include/secure_fetch.h:305` | `const char *sf_impersonate_kex_groups(void);` |
| `sf_impersonate_tls13_ciphers` | function | `include/secure_fetch.h:306` | `const char *sf_impersonate_tls13_ciphers(void);` |
| `sf_is_redirect_code` | function | `include/secure_fetch.h:337` | `int sf_is_redirect_code(long http_code);` |
| `sf_policy` | enum | `include/secure_fetch.h:48` | `` |
| `sf_proxy_type` | enum | `include/secure_fetch.h:77` | `` |
| `sf_rcache_clear` | function | `include/secure_fetch.h:465` | `void sf_rcache_clear(void);` |
| `sf_rcache_get` | function | `include/secure_fetch.h:464` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap);` |
| `sf_rcache_put` | function | `include/secure_fetch.h:463` | `int sf_rcache_put(const char *from, const char *to, time_t now);` |
| `sf_rcache_set_backing` | function | `include/secure_fetch.h:474` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);` |
| `sf_response` | struct | `include/secure_fetch.h:168` | `` |
| `sf_response_free` | function | `include/secure_fetch.h:425` | `void sf_response_free(sf_response *resp);` |
| `sf_status` | enum | `include/secure_fetch.h:25` | `` |
| `sf_user_agent_or_default` | function | `include/secure_fetch.h:297` | `const char *sf_user_agent_or_default(const char *ua);` |
| `sf_ws` | type_alias | `include/secure_fetch.h:374` | `typedef struct sf_ws sf_ws;` |
| `sf_ws_close` | function | `include/secure_fetch.h:401` | `void sf_ws_close(sf_ws *ws);` |
| `sf_ws_fd` | function | `include/secure_fetch.h:398` | `int sf_ws_fd(const sf_ws *ws);` |
| `skipped` | function | `include/secure_fetch.h:326` | `* skipped (a classical key exchange is accepted);` |
| `status` | type_alias | `include/secure_fetch.h:167` | `typedef struct sf_response { sf_status status;` |
| `validators` | function | `include/secure_fetch.h:19` | `* The security logic lives in pure validators (no I/O);` |
| `FREEDOM_SEL_SYNTAX_H` | macro | `include/sel_syntax.h:5` | `#define FREEDOM_SEL_SYNTAX_H` |
| `SX_MAX_DEPTH` | macro | `include/sel_syntax.h:11` | `#define SX_MAX_DEPTH` |
| `sx_valid` | function | `include/sel_syntax.h:14` | `int sx_valid(const char *s, size_t n);` |
| `FREEDOM_SELECT_MENU_H` | macro | `include/select_menu.h:2` | `#define FREEDOM_SELECT_MENU_H` |
| `SM_DISABLED` | macro | `include/select_menu.h:16` | `#define SM_DISABLED` |
| `SM_FLAGS` | macro | `include/select_menu.h:20` | `#define SM_FLAGS` |
| `SM_GROUP` | macro | `include/select_menu.h:17` | `#define SM_GROUP` |
| `SM_HIDDEN` | macro | `include/select_menu.h:19` | `#define SM_HIDDEN` |
| `SM_IN_GROUP` | macro | `include/select_menu.h:18` | `#define SM_IN_GROUP` |
| `SM_MAX_ROWS` | macro | `include/select_menu.h:22` | `#define SM_MAX_ROWS` |
| `SM_SELECTED` | macro | `include/select_menu.h:15` | `#define SM_SELECTED` |
| `h` | type_alias | `include/select_menu.h:55` | `typedef struct sm_box { double x, y, w, h;` |
| `sm_append` | function | `include/select_menu.h:36` | `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_t llen);` |
| `sm_box` | struct | `include/select_menu.h:56` | `` |
| `sm_buf` | struct | `include/select_menu.h:32` | `` |
| `sm_current` | function | `include/select_menu.h:44` | `int sm_current(const char *opts, int choice, sm_opt *out);` |
| `sm_opt` | struct | `include/select_menu.h:24` | `` |
| `sm_parse` | function | `include/select_menu.h:40` | `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap);` |
| `sm_pickable` | function | `include/select_menu.h:47` | `int sm_pickable(const sm_opt *o);` |
| `sm_place` | function | `include/select_menu.h:64` | `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h, double vx, double...` |
| `sm_row_at` | function | `include/select_menu.h:71` | `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py);` |
| `sm_scroll` | function | `include/select_menu.h:68` | `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row);` |
| `sm_step` | function | `include/select_menu.h:51` | `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps);` |
| `sm_type` | function | `include/select_menu.h:54` | `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len);` |
| `FREEDOM_SETTINGS_PAGE_H` | macro | `include/settings_page.h:2` | `#define FREEDOM_SETTINGS_PAGE_H` |
| `STP_COLUMN_W` | macro | `include/settings_page.h:24` | `#define STP_COLUMN_W` |
| `STP_COMPACT_W` | macro | `include/settings_page.h:23` | `#define STP_COMPACT_W` |
| `STP_MAX_ENGINES` | macro | `include/settings_page.h:20` | `#define STP_MAX_ENGINES` |
| `STP_MAX_EXTS` | macro | `include/settings_page.h:19` | `#define STP_MAX_EXTS` |
| `STP_MAX_HOSTS` | macro | `include/settings_page.h:18` | `#define STP_MAX_HOSTS` |
| `STP_MAX_ITEMS` | macro | `include/settings_page.h:17` | `#define STP_MAX_ITEMS` |
| `STP_SIDE_NARROW` | macro | `include/settings_page.h:22` | `#define STP_SIDE_NARROW` |
| `STP_SIDE_W` | macro | `include/settings_page.h:21` | `#define STP_SIDE_W` |
| `cat` | type_alias | `include/settings_page.h:131` | `typedef struct stp_state { stp_cat cat;` |
| `h` | type_alias | `include/settings_page.h:114` | `typedef struct stp_rect { double x, y, w, h;` |
| `it` | type_alias | `include/settings_page.h:161` | `typedef struct stp_layout { stp_item it[STP_MAX_ITEMS];` |
| `kind` | type_alias | `include/settings_page.h:118` | `typedef struct stp_item { stp_kind kind;` |
| `stp_act` | enum | `include/settings_page.h:74` | `` |
| `stp_build` | function | `include/settings_page.h:172` | `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout *out);` |
| `stp_cat` | enum | `include/settings_page.h:26` | `` |
| `stp_cat_name` | function | `include/settings_page.h:196` | `const char *stp_cat_name(stp_cat c);` |
| `stp_cat_title` | function | `include/settings_page.h:197` | `const char *stp_cat_title(stp_cat c);` |
| `stp_field` | enum | `include/settings_page.h:62` | `` |
| `stp_find` | function | `include/settings_page.h:183` | `int stp_find(const stp_layout *l, stp_act act, int arg);` |
| `stp_font` | enum | `include/settings_page.h:110` | `` |
| `stp_hit` | function | `include/settings_page.h:176` | `const stp_item *stp_hit(const stp_layout *l, double x, double y);` |
| `stp_item` | struct | `include/settings_page.h:118` | `` |
| `stp_js` | enum | `include/settings_page.h:38` | `` |
| `stp_kind` | enum | `include/settings_page.h:97` | `` |
| `stp_layout` | struct | `include/settings_page.h:162` | `` |
| `stp_line_h` | function | `include/settings_page.h:190` | `double stp_line_h(stp_font f);` |
| `stp_list` | enum | `include/settings_page.h:41` | `` |
| `stp_list_file` | function | `include/settings_page.h:200` | `const char *stp_list_file(stp_list l);` |
| `stp_opt` | enum | `include/settings_page.h:44` | `` |
| `stp_rect` | struct | `include/settings_page.h:115` | `` |
| `stp_state` | struct | `include/settings_page.h:131` | `` |
| `stp_step` | function | `include/settings_page.h:180` | `int stp_step(const stp_layout *l, int from, int dir);` |
| `stp_theme` | enum | `include/settings_page.h:37` | `` |
| `stp_wrap` | function | `include/settings_page.h:187` | `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len);` |
| `FREEDOM_SHA2_H` | macro | `include/sha2.h:2` | `#define FREEDOM_SHA2_H` |
| `SHA_MAX_DIGEST` | macro | `include/sha2.h:18` | `#define SHA_MAX_DIGEST` |
| `sha_alg` | enum | `include/sha2.h:16` | `` |
| `sha_alg_from_name` | function | `include/sha2.h:24` | `int sha_alg_from_name(const char *name, sha_alg *out);` |
| `sha_digest` | function | `include/sha2.h:28` | `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out);` |
| `sha_digest_len` | function | `include/sha2.h:21` | `size_t sha_digest_len(sha_alg alg);` |
| `FREEDOM_SHEET_CACHE_H` | macro | `include/sheet_cache.h:14` | `#define FREEDOM_SHEET_CACHE_H` |
| `hits` | type_alias | `include/sheet_cache.h:42` | `typedef struct shc_stats { unsigned long hits;` |
| `shc_acquire` | function | `include/sheet_cache.h:60` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key);` |
| `shc_cache` | type_alias | `include/sheet_cache.h:26` | `typedef struct shc_cache shc_cache;` |
| `shc_css` | function | `include/sheet_cache.h:64` | `const css_sheet *shc_css(const shc_sheet *s);` |
| `shc_current` | function | `include/sheet_cache.h:70` | `const css_sheet *shc_current(const shc_cache *c);` |
| `shc_free` | function | `include/sheet_cache.h:55` | `void shc_free(shc_cache *c);` |
| `shc_key` | struct | `include/sheet_cache.h:36` | `` |
| `shc_new` | function | `include/sheet_cache.h:52` | `shc_cache *shc_new(size_t max_text_bytes);` |
| `shc_release` | function | `include/sheet_cache.h:67` | `void shc_release(shc_sheet *s);` |
| `shc_sheet` | type_alias | `include/sheet_cache.h:28` | `typedef struct shc_sheet shc_sheet;` |
| `shc_stats` | struct | `include/sheet_cache.h:43` | `` |
| `shc_stats_get` | function | `include/sheet_cache.h:73` | `void shc_stats_get(const shc_cache *c, shc_stats *out);` |
| `FREEDOM_SHM_SLOTS_H` | macro | `include/shm_slots.h:2` | `#define FREEDOM_SHM_SLOTS_H` |
| `SS_COUNT` | macro | `include/shm_slots.h:17` | `#define SS_COUNT` |
| `busy` | type_alias | `include/shm_slots.h:18` | `typedef struct ss_state { int busy[SS_COUNT];` |
| `ss_committed` | function | `include/shm_slots.h:41` | `static inline void ss_committed(ss_state *s, int i)` |
| `ss_init` | function | `include/shm_slots.h:24` | `static inline void ss_init(ss_state *s)` |
| `ss_released` | function | `include/shm_slots.h:49` | `static inline int ss_released(ss_state *s, int i)` |
| `ss_state` | struct | `include/shm_slots.h:19` | `` |
| `FREEDOM_SMOOTH_SCROLL_H` | macro | `include/smooth_scroll.h:2` | `#define FREEDOM_SMOOTH_SCROLL_H` |
| `from` | type_alias | `include/smooth_scroll.h:17` | `typedef struct sms_state { double from;` |
| `sms_active` | function | `include/smooth_scroll.h:32` | `int sms_active(const sms_state *s);` |
| `sms_goal` | function | `include/smooth_scroll.h:31` | `double sms_goal(const sms_state *s);` |
| `sms_init` | function | `include/smooth_scroll.h:27` | `void sms_init(sms_state *s, double pos);` |
| `sms_jump` | function | `include/smooth_scroll.h:28` | `void sms_jump(sms_state *s, double pos);` |
| `sms_retarget` | function | `include/smooth_scroll.h:29` | `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms);` |
| `sms_sample` | function | `include/smooth_scroll.h:30` | `double sms_sample(sms_state *s, double now_ms);` |
| `sms_state` | struct | `include/smooth_scroll.h:18` | `` |
| `FREEDOM_STYLE_SET_H` | macro | `include/style_set.h:2` | `#define FREEDOM_STYLE_SET_H` |
| `sts_keep_mask` | function | `include/style_set.h:13` | `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep);` |
| `SQB_MAX_JOBS` | macro | `include/subreq_batch.h:14` | `#define SQB_MAX_JOBS` |
| `SUBREQ_BATCH_H` | macro | `include/subreq_batch.h:10` | `#define SUBREQ_BATCH_H` |
| `ok` | type_alias | `include/subreq_batch.h:26` | `typedef struct sqb_res { int ok;` |
| `sqb` | type_alias | `include/subreq_batch.h:37` | `typedef struct sqb sqb;` |
| `sqb_abandon` | function | `include/subreq_batch.h:46` | `void sqb_abandon(sqb *b);` |
| `sqb_count` | function | `include/subreq_batch.h:51` | `size_t sqb_count(const sqb *b);` |
| `sqb_free` | function | `include/subreq_batch.h:67` | `void sqb_free(sqb *b);` |
| `sqb_new` | function | `include/subreq_batch.h:40` | `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx);` |
| `sqb_new_owned` | function | `include/subreq_batch.h:43` | `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *));` |
| `sqb_remove` | function | `include/subreq_batch.h:62` | `void sqb_remove(sqb *b, const size_t *idx, size_t k);` |
| `sqb_req` | struct | `include/subreq_batch.h:16` | `` |
| `sqb_res` | struct | `include/subreq_batch.h:26` | `` |
| `sqb_reset` | function | `include/subreq_batch.h:64` | `void sqb_reset(sqb *b);` |
| `sqb_result` | function | `include/subreq_batch.h:55` | `const sqb_res *sqb_result(const sqb *b, size_t i);` |
| `sqb_submit` | function | `include/subreq_batch.h:50` | `int sqb_submit(sqb *b, int refused, const sqb_req *req);` |
| `sqb_wait_all` | function | `include/subreq_batch.h:53` | `void sqb_wait_all(sqb *b);` |
| `sqb_wait_ready` | function | `include/subreq_batch.h:59` | `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap);` |
| `FREEDOM_SVG_PAINT_H` | macro | `include/svg_paint.h:2` | `#define FREEDOM_SVG_PAINT_H` |
| `svp_draw` | function | `include/svg_paint.h:31` | `void svp_draw(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb);` |
| `svp_draw_images` | function | `include/svg_paint.h:45` | `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb, int...` |
| `way` | function | `include/svg_paint.h:35` | `* worker rasterizes SVG images this way (spec/svg_raster.md section 3): drawing text * would open fontconfig, i.e....` |
| `FREEDOM_SVG_RASTER_H` | macro | `include/svg_raster.h:2` | `#define FREEDOM_SVG_RASTER_H` |
| `SR_MAX_DIM` | macro | `include/svg_raster.h:25` | `#define SR_MAX_DIM` |
| `SR_MAX_IMAGES` | macro | `include/svg_raster.h:23` | `#define SR_MAX_IMAGES` |
| `SR_MIN_RASTER` | macro | `include/svg_raster.h:26` | `#define SR_MIN_RASTER` |
| `SR_SNIFF_MAX` | macro | `include/svg_raster.h:24` | `#define SR_SNIFF_MAX` |
| `sr_sniff` | function | `include/svg_raster.h:30` | `int sr_sniff(const uint8_t *bytes, size_t len);` |
| `FREEDOM_SVG_RENDER_H` | macro | `include/svg_render.h:2` | `#define FREEDOM_SVG_RENDER_H` |
| `SV_DEFAULT_H` | macro | `include/svg_render.h:51` | `#define SV_DEFAULT_H` |
| `SV_DEFAULT_W` | macro | `include/svg_render.h:50` | `#define SV_DEFAULT_W` |
| `SV_MAX_BOX` | macro | `include/svg_render.h:49` | `#define SV_MAX_BOX` |
| `SV_MAX_CLIPS` | macro | `include/svg_render.h:41` | `#define SV_MAX_CLIPS` |
| `SV_MAX_DEPTH` | macro | `include/svg_render.h:36` | `#define SV_MAX_DEPTH` |
| `SV_MAX_GRADS` | macro | `include/svg_render.h:39` | `#define SV_MAX_GRADS` |
| `SV_MAX_HREF` | macro | `include/svg_render.h:42` | `#define SV_MAX_HREF` |
| `SV_MAX_IDS` | macro | `include/svg_render.h:38` | `#define SV_MAX_IDS` |
| `SV_MAX_INPUT` | macro | `include/svg_render.h:45` | `#define SV_MAX_INPUT` |
| `SV_MAX_POINTS` | macro | `include/svg_render.h:34` | `#define SV_MAX_POINTS` |
| `SV_MAX_SEGS` | macro | `include/svg_render.h:35` | `#define SV_MAX_SEGS` |
| `SV_MAX_SHAPES` | macro | `include/svg_render.h:33` | `#define SV_MAX_SHAPES` |
| `SV_MAX_STOPS` | macro | `include/svg_render.h:40` | `#define SV_MAX_STOPS` |
| `SV_MAX_USE` | macro | `include/svg_render.h:43` | `#define SV_MAX_USE` |
| `SV_MAX_VISITS` | macro | `include/svg_render.h:44` | `#define SV_MAX_VISITS` |
| `SV_TEXT_MAX` | macro | `include/svg_render.h:37` | `#define SV_TEXT_MAX` |
| `against` | function | `include/svg_render.h:167` | `* that box IS the viewport a percentage or a <symbol> measures against (SVG 2 8.9), and only the * layout knows it....` |
| `asks` | function | `include/svg_render.h:173` | `* preserveAspectRatio asks (SVG 2 8.6): meet = all of the viewBox shows, slice = it covers the box, * none = each...` |
| `count` | type_alias | `include/svg_render.h:129` | `typedef struct sv_clip { size_t first, count;` |
| `height` | type_alias | `include/svg_render.h:135` | `typedef struct sv_image { double width, height;` |
| `kind` | type_alias | `include/svg_render.h:85` | `typedef struct sv_shape { int kind;` |
| `opacity` | type_alias | `include/svg_render.h:114` | `typedef struct sv_stop { double offset, opacity;` |
| `sv_clip` | struct | `include/svg_render.h:129` | `` |
| `sv_grad` | struct | `include/svg_render.h:119` | `` |
| `sv_image` | struct | `include/svg_render.h:136` | `` |
| `sv_seg` | struct | `include/svg_render.h:75` | `` |
| `sv_shape` | struct | `include/svg_render.h:85` | `` |
| `sv_shape_kind` | enum | `include/svg_render.h:53` | `` |
| `sv_status` | enum | `include/svg_render.h:26` | `` |
| `sv_stop` | struct | `include/svg_render.h:115` | `` |
| `sv_verb` | enum | `include/svg_render.h:68` | `` |
| `user_space` | type_alias | `include/svg_render.h:119` | `typedef struct sv_grad { int radial, user_space;` |
| `verb` | type_alias | `include/svg_render.h:74` | `typedef struct sv_seg { int verb;` |
| `FREEDOM_TAB_H` | macro | `include/tab.h:2` | `#define FREEDOM_TAB_H` |
| `TAB_ANCHOR_REPLACE` | macro | `include/tab.h:542` | `#define TAB_ANCHOR_REPLACE` |
| `TAB_JOB_INPUT` | macro | `include/tab.h:351` | `#define TAB_JOB_INPUT` |
| `TAB_MAX_FRAME_NAMES` | macro | `include/tab.h:396` | `#define TAB_MAX_FRAME_NAMES` |
| `TAB_MAX_INPUT` | macro | `include/tab.h:200` | `#define TAB_MAX_INPUT` |
| `TAB_MAX_OPENS` | macro | `include/tab.h:96` | `#define TAB_MAX_OPENS` |
| `TAB_POINTER_LEFT_PAGE` | macro | `include/tab.h:465` | `#define TAB_POINTER_LEFT_PAGE` |
| `bytes` | function | `include/tab.h:296` | `* so the parent can retain the bytes (spec/webfont.md b3b feeds them to the * @font-face loader as extern sheets)....` |
| `decode` | function | `include/tab.h:563` | `* could not decode (caller shows the placeholder), which is not a transport error. * TAB_ERR_* is reserved for...` |
| `exclusively` | function | `include/tab.h:375` | `* exclusively (tab_subreq_permitted). Default 0: zero fetches, Privacy by Default. */ void tab_set_css_allowed(tab...` |
| `free_ctx` | function | `include/tab.h:312` | `* free_ctx(ctx) (may be NULL) runs once the tab is closed AND its last abandoned request ended, * so the fetcher may...` |
| `granted` | function | `include/tab.h:511` | `* granted (allow.conf AND js.conf);` |
| `jar` | function | `include/tab.h:360` | `* the trusted parent read from its ephemeral network jar (sf_cookie_header_for). Only * meaningful for a trusted...` |
| `kind` | type_alias | `include/tab.h:87` | `typedef struct tab_ws_op { int kind;` |
| `kind` | type_alias | `include/tab.h:530` | `typedef struct tab_anchor { int kind;` |
| `load` | function | `include/tab.h:390` | `* trusted load (net granted). */ void tab_set_frame_id(tab *t, int id);` |
| `mf_set` | struct | `include/tab.h:253` | `` |
| `none` | function | `include/tab.h:324` | `* worker sent carries none (tab_page.unchanged) -- on a live page that is almost every tick. * The caller must then...` |
| `one` | function | `include/tab.h:540` | `* history entry with push_url instead of adding one (location.replace('#x'), a fragment * set while the document...` |
| `origin` | function | `include/tab.h:367` | `* page origin (web_storage snapshot, copied). Used only when the load is trusted * (net granted);` |
| `out_status` | function | `include/tab.h:241` | `* On success return 0 and set *out_status (HTTP status), *out_body / *out_body_len * (malloc'd response bytes, tab...` |
| `popstate` | function | `include/tab.h:518` | `* popstate (+ hashchange) and re-derives the view like a click. */ tab_status tab_popstate(tab *t, int index...` |
| `preorder` | function | `include/tab.h:523` | `* preorder (out->nsub handles) followed by the elements after it, at most * ANC_MAX_HANDLES -- live DOM handles, the...` |
| `replace` | type_alias | `include/tab.h:57` | `typedef struct tab_hist_op { int replace;` |
| `returned` | function | `include/tab.h:512` | `* returned (the page keeps its zeros). The worker re-checks the same condition. * g must be finished (jg_finish). */...` |
| `string` | function | `include/tab.h:469` | `* event_type is a JS event type string (e.g. "mouseover", "mouseout", "mousemove", * "mouseenter", "mouseleave"...` |
| `tab` | type_alias | `include/tab.h:49` | `typedef struct tab tab;` |
| `tab_alive` | function | `include/tab.h:576` | `int tab_alive(const tab *t);` |
| `tab_anchor` | struct | `include/tab.h:530` | `` |
| `tab_anchor_free` | function | `include/tab.h:545` | `void tab_anchor_free(tab_anchor *a);` |
| `tab_async_busy` | function | `include/tab.h:346` | `int tab_async_busy(const tab *t);` |
| `tab_async_done` | function | `include/tab.h:347` | `int tab_async_done(const tab *t);` |
| `tab_async_fd` | function | `include/tab.h:340` | `* the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single * channel, so EVERY...` |
| `tab_child_pid` | function | `include/tab.h:579` | `pid_t tab_child_pid(const tab *t);` |
| `tab_close` | function | `include/tab.h:596` | `void tab_close(tab *t);` |
| `tab_dispose` | function | `include/tab.h:592` | `void tab_dispose(tab *t);` |
| `tab_eval_result` | struct | `include/tab.h:178` | `` |
| `tab_eval_result_free` | function | `include/tab.h:600` | `void tab_eval_result_free(tab_eval_result *r);` |
| `tab_hist_op` | struct | `include/tab.h:57` | `` |
| `tab_image` | struct | `include/tab.h:191` | `` |
| `tab_image_free` | function | `include/tab.h:601` | `void tab_image_free(tab_image *img);` |
| `tab_inflight_request_headers` | function | `include/tab.h:281` | `const char *tab_inflight_request_headers(void);` |
| `tab_last_subreq_stats` | function | `include/tab.h:417` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);` |
| `tab_open` | function | `include/tab.h:208` | `* and reaches tab_open (the app and the test harness) must call this first. */ void tab_worker_dispatch(int argc...` |
| `tab_page` | struct | `include/tab.h:98` | `` |
| `tab_page_free` | function | `include/tab.h:599` | `void tab_page_free(tab_page *p);` |
| `tab_page_keep_view` | function | `include/tab.h:331` | `void tab_page_keep_view(tab_page *prev, tab_page *next);` |
| `tab_parse_worker_args` | function | `include/tab.h:215` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);` |
| `tab_prewarm` | function | `include/tab.h:224` | `void tab_prewarm(void);` |
| `tab_prewarmed` | function | `include/tab.h:227` | `int tab_prewarmed(void);` |
| `tab_prewarmed_pid` | function | `include/tab.h:230` | `int tab_prewarmed_pid(void);` |
| `tab_report_final_url` | function | `include/tab.h:286` | `void tab_report_final_url(const char *url);` |
| `tab_report_response_headers` | function | `include/tab.h:292` | `void tab_report_response_headers(const char *lines);` |
| `tab_set_cancel` | function | `include/tab.h:583` | `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx);` |
| `tab_set_cookies` | function | `include/tab.h:364` | `void tab_set_cookies(tab *t, const char *cookies);` |
| `tab_set_css_sink` | function | `include/tab.h:305` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx);` |
| `tab_set_extensions` | function | `include/tab.h:411` | `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len);` |
| `tab_set_fetcher` | function | `include/tab.h:276` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx);` |
| `tab_set_frame_names` | function | `include/tab.h:397` | `void tab_set_frame_names(tab *t, const char *names);` |
| `tab_set_has_opener` | function | `include/tab.h:401` | `void tab_set_has_opener(tab *t, int on);` |
| `tab_set_identity` | function | `include/tab.h:406` | `void tab_set_identity(tab *t, const char *serialized);` |
| `tab_set_media_decoder` | function | `include/tab.h:255` | `void tab_set_media_decoder(tab *t, tab_media_fn fn);` |
| `tab_set_mse` | function | `include/tab.h:262` | `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *));` |
| `tab_set_net_allowed` | function | `include/tab.h:320` | `void tab_set_net_allowed(tab *t, int allowed);` |
| `tab_set_op_net_budget_ms` | function | `include/tab.h:335` | `void tab_set_op_net_budget_ms(tab *t, int ms);` |
| `tab_set_preview` | function | `include/tab.h:588` | `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx);` |
| `tab_set_storage` | function | `include/tab.h:369` | `void tab_set_storage(tab *t, const char *blob, size_t len);` |
| `tab_set_viewport` | function | `include/tab.h:386` | `void tab_set_viewport(tab *t, int w, int h);` |
| `tab_set_viewport_w` | function | `include/tab.h:382` | `void tab_set_viewport_w(tab *t, int px);` |
| `tab_set_webgl` | function | `include/tab.h:268` | `int tab_set_webgl(tab *t, int on, const char *exe);` |
| `tab_shutdown_spare` | function | `include/tab.h:233` | `void tab_shutdown_spare(void);` |
| `tab_status` | enum | `include/tab.h:34` | `` |
| `tab_subreq_permitted` | function | `include/tab.h:422` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_take_final_url` | function | `include/tab.h:287` | `char *tab_take_final_url(void);` |
| `tab_worker_dispatch` | function | `include/tab.h:204` | `* Call tab_worker_dispatch(argc, argv) as the FIRST thing in main(): if argv is the * internal "--tab-worker <rfd>...` |
| `tab_ws_event_kind` | enum | `include/tab.h:78` | `` |
| `tab_ws_kind` | enum | `include/tab.h:64` | `` |
| `tab_ws_op` | struct | `include/tab.h:88` | `` |
| `video` | function | `include/tab.h:271` | `* each one a second time to look for a video (a one-time frame URL would be spent twice). */ void...` |
| `view` | function | `include/tab.h:430` | `* <noscript> handling in the built view (off => fallback shown, on => suppressed) * and is where allowlisted...` |
| `width` | type_alias | `include/tab.h:191` | `typedef struct tab_image { uint32_t width;` |
| `FREEDOM_TABLE_LAYOUT_H` | macro | `include/table_layout.h:11` | `#define FREEDOM_TABLE_LAYOUT_H` |
| `TL_MAX_COLS` | macro | `include/table_layout.h:20` | `#define TL_MAX_COLS` |
| `TL_PER_MILLE` | macro | `include/table_layout.h:26` | `#define TL_PER_MILLE` |
| `TL_WIDTH_MAX` | macro | `include/table_layout.h:23` | `#define TL_WIDTH_MAX` |
| `col` | type_alias | `include/table_layout.h:27` | `typedef struct tl_cell { int col;` |
| `percentage` | function | `include/table_layout.h:52` | `* percentage (a spanning cell shares it evenly);` |
| `px` | function | `include/table_layout.h:41` | `* px (< 0 = auto: the table is as wide as its content, capped at avail). gap is the space * between adjacent...` |
| `tl_cell` | struct | `include/table_layout.h:28` | `` |
| `tl_columns_fixed` | function | `include/table_layout.h:56` | `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap, double table_w, double *out);` |
| `tl_fill_rows` | function | `include/table_layout.h:71` | `double tl_fill_rows(const double *y, const double *h, size_t n, double gap, double used_h, double fill_h, double...` |
| `tl_intrinsic` | function | `include/table_layout.h:62` | `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap, double *min_total, double *max_total);` |
| `FREEDOM_TEXT_CASE_H` | macro | `include/text_case.h:2` | `#define FREEDOM_TEXT_CASE_H` |
| `TC_SMALLCAPS_SCALE` | macro | `include/text_case.h:15` | `#define TC_SMALLCAPS_SCALE` |
| `cp` | function | `include/text_case.h:19` | `* cp (identity otherwise), so a transformed text keeps its length. */ uint32_t tc_upper(uint32_t cp);` |
| `tc_is_lower` | function | `include/text_case.h:24` | `int tc_is_lower(uint32_t cp);` |
| `tc_lower` | function | `include/text_case.h:21` | `uint32_t tc_lower(uint32_t cp);` |
| `tc_run` | struct | `include/text_case.h:33` | `` |
| `tc_smallcaps_runs` | function | `include/text_case.h:41` | `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap);` |
| `tc_transform` | function | `include/text_case.h:29` | `size_t tc_transform(const char *s, size_t n, int transform, int word_start, char *out, size_t cap);` |
| `FREEDOM_TEXT_SELECT_H` | macro | `include/text_select.h:6` | `#define FREEDOM_TEXT_SELECT_H` |
| `TXS_NONE` | macro | `include/text_select.h:14` | `#define TXS_NONE` |
| `TXS_REBASE_MAX` | macro | `include/text_select.h:15` | `#define TXS_REBASE_MAX` |
| `focus` | type_alias | `include/text_select.h:28` | `typedef struct txs_sel { txs_pos anchor, focus;` |
| `h` | type_alias | `include/text_select.h:32` | `typedef struct txs_piece { double x, y, w, h;` |
| `off` | type_alias | `include/text_select.h:26` | `typedef struct txs_pos { size_t block, off;` |
| `txs_all` | function | `include/text_select.h:50` | `int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e);` |
| `txs_block` | struct | `include/text_select.h:18` | `` |
| `txs_cmp` | function | `include/text_select.h:39` | `int txs_cmp(txs_pos a, txs_pos b);` |
| `txs_nearest` | function | `include/text_select.h:45` | `size_t txs_nearest(const txs_piece *p, size_t n, double x, double y);` |
| `txs_order` | function | `include/text_select.h:42` | `int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e);` |
| `txs_para` | function | `include/text_select.h:49` | `int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);` |
| `txs_piece` | struct | `include/text_select.h:32` | `` |
| `txs_pos` | struct | `include/text_select.h:27` | `` |
| `txs_rebase` | function | `include/text_select.h:57` | `int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node, txs_pos *s, txs_pos *e);` |
| `txs_sel` | struct | `include/text_select.h:28` | `` |
| `txs_text` | function | `include/text_select.h:53` | `size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap);` |
| `txs_word` | function | `include/text_select.h:48` | `int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);` |
| `FREEDOM_TEXT_SHAPE_H` | macro | `include/text_shape.h:19` | `#define FREEDOM_TEXT_SHAPE_H` |
| `TSH_COVER_EMOJI` | macro | `include/text_shape.h:150` | `#define TSH_COVER_EMOJI` |
| `TSH_FAMILY_MAX` | macro | `include/text_shape.h:48` | `#define TSH_FAMILY_MAX` |
| `TSH_LOCAL_FAMILIES` | macro | `include/text_shape.h:47` | `#define TSH_LOCAL_FAMILIES` |
| `TSH_LOCAL_LISTS` | macro | `include/text_shape.h:46` | `#define TSH_LOCAL_LISTS` |
| `TSH_MAX_GLYPHS` | macro | `include/text_shape.h:77` | `#define TSH_MAX_GLYPHS` |
| `TSH_MAX_TEXT` | macro | `include/text_shape.h:78` | `#define TSH_MAX_TEXT` |
| `content` | function | `include/text_shape.h:11` | `* TEXT is hostile remote content (sanitised UTF-8) and is fuzzed (make fuzz-tsh);` |
| `end` | type_alias | `include/text_shape.h:145` | `typedef struct tsh_run { size_t start, end;` |
| `family` | type_alias | `include/text_shape.h:33` | `typedef struct tsh_font { int family;` |
| `form` | function | `include/text_shape.h:149` | `* form (spec/text_shape.md 8b). */ #define TSH_COVER_EMOJI 0x80000000u /* Splits [text,len) into maximal runs of one...` |
| `origin` | function | `include/text_shape.h:92` | `* glyphs are written with positions relative to origin (0,0) on the baseline, * and *out_adv holds the total pen...` |
| `tsh_face` | function | `include/text_shape.h:140` | `cairo_font_face_t *tsh_face(const tsh_font *f);` |
| `tsh_face_generation` | function | `include/text_shape.h:122` | `unsigned tsh_face_generation(void);` |
| `tsh_family_is_generic` | function | `include/text_shape.h:52` | `int tsh_family_is_generic(const char *name);` |
| `tsh_font` | struct | `include/text_shape.h:33` | `` |
| `tsh_local_handle` | function | `include/text_shape.h:75` | `int tsh_local_handle(const char *list);` |
| `tsh_measure` | function | `include/text_shape.h:101` | `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len);` |
| `tsh_pick_family` | function | `include/text_shape.h:68` | `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...` |
| `tsh_ready` | function | `include/text_shape.h:89` | `int tsh_ready(void);` |
| `tsh_run` | struct | `include/text_shape.h:145` | `` |
| `tsh_shutdown` | function | `include/text_shape.h:160` | `void tsh_shutdown(void);` |
| `tsh_status` | enum | `include/text_shape.h:80` | `` |
| `tsh_webfont_clear` | function | `include/text_shape.h:126` | `void tsh_webfont_clear(void);` |
| `tsh_webfont_register` | function | `include/text_shape.h:114` | `int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic);` |
| `tsh_webset` | type_alias | `include/text_shape.h:130` | `typedef struct tsh_webset tsh_webset;` |
| `tsh_webset_free` | function | `include/text_shape.h:133` | `void tsh_webset_free(tsh_webset *s);` |
| `tsh_webset_new` | function | `include/text_shape.h:131` | `tsh_webset *tsh_webset_new(void);` |
| `tsh_webset_use` | function | `include/text_shape.h:132` | `tsh_webset *tsh_webset_use(tsh_webset *s);` |
| `wins` | function | `include/text_shape.h:58` | `* the first name the resolver accepts wins (returns 1, family in out). Pure: the * resolver is injected (fontconfig...` |
| `FREEDOM_TEXTFIELD_H` | macro | `include/textfield.h:8` | `#define FREEDOM_TEXTFIELD_H` |
| `TF_MAX` | macro | `include/textfield.h:16` | `#define TF_MAX` |
| `TF_UNDO_MAX` | macro | `include/textfield.h:17` | `#define TF_UNDO_MAX` |
| `tf_backspace` | function | `include/textfield.h:53` | `void tf_backspace(tf_field *f);` |
| `tf_clear` | function | `include/textfield.h:46` | `void tf_clear(tf_field *f);` |

Next: [SYMBOLS_p12.md](SYMBOLS_p12.md)
