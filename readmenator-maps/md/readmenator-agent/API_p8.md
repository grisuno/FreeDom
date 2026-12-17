# API (page 8 of 20)
Previous: [API_p7.md](API_p7.md)

## include/prefetch.h
Imported by: `fuzz/fuzz_prefetch.c`, `gui/bui_window.h`, `src/freedom.c`, `src/page_load.c`, `src/prefetch.c`, `tests/test_prefetch.c`
- `pf_scan` (function) `include/prefetch.h:63` `int pf_scan(const char *html, size_t len, pf_list *out);` -- Lookahead scan of hostile HTML.
- `pf_list_free` (function) `include/prefetch.h:64` `void pf_list_free(pf_list *l);`
- `specifiers` (function) `include/prefetch.h:112` `* specifiers (each < PF_SPEC_MAX) into out[k] and returns how many. Pure. */ size_t pf_scan_imports(const char *js...`
- `pf_find_importmap` (function) `include/prefetch.h:117` `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n);` -- Span of the first <script type=importmap> body in html (pure, bounded): 1 with * [*start, *start + *n) set, or 0...
- `started` (function) `include/prefetch.h:123` `* to fetch or no thread started (the caller fetches serially). */ int pf_pool_start_page(pf_pool *p, const char...`
- `pf_pool_add` (function) `include/prefetch.h:129` `int pf_pool_add(pf_pool *p, const char *url);` -- Queues one more URL on a started pool (deduplicated, bounded by PF_MAX_JOBS). * Returns 1 when added, 0 when already...
- `fetch` (function) `include/prefetch.h:134` `* claiming jobs and running fetch(ctx, "GET", url, ...). Returns 0 on success or * -1 when no thread could start...`
- `pf_pool_take` (function) `include/prefetch.h:147` `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status, char **body, size_t *len, char **ctype);` -- Cache-first take.
- `pf_pool_finish` (function) `include/prefetch.h:153` `void pf_pool_finish(pf_pool *p);` -- Joins the worker threads and frees every unconsumed result.
- `pool` (function) `include/prefetch.h:157` `* whose URL is pooled is served from the pool (a failed prefetch propagates the * failure -- never refetched);`
- `pf_pooled_fetch` (function) `include/prefetch.h:167` `int pf_pooled_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...`

## include/prefs.h
Imported by: `fuzz/fuzz_prefs.c`, `gui/bui_window.h`, `include/profile.h`, `include/ui.h`, `src/prefs.c`, `tests/test_prefs.c`, `tests/test_profile.c`
- `prefs_init` (function) `include/prefs.h:66` `void prefs_init(prefs_state *p);` -- Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `prefs_free` (function) `include/prefs.h:69` `void prefs_free(prefs_state *p);` -- Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `free` (function) `include/prefs.h:72` `* free(). */ prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len);`
- `prefs_bookmark_index` (function) `include/prefs.h:82` `int prefs_bookmark_index(const prefs_state *p, const char *url);` -- Parses text[0..len) over an out ALREADY initialised with prefs_init.
- `prefs_suggest` (function) `include/prefs.h:101` `int prefs_suggest(const prefs_state *p, const char *query, char *out, size_t row_len, int max_rows);` -- Omnibox autocomplete: up to max_rows distinct URLs matching query (case- insensitive) written to out (rows of...
- `anyway` (function) `include/prefs.h:106` `* page is rendered by the normal confined pipeline anyway (defence in depth). * *out is owned (free());`

## include/pres_hints.h
Depends on: `include/css.h`
Imported by: `fuzz/fuzz_table_layout.c`, `src/page_view_internal.h`, `src/pres_hints.c`, `tests/test_pres_hints.c`
- `ph_parse_dimension` (function) `include/pres_hints.h:24` `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);` -- #ifdef __cplusplus #error "Freedom is pure C11 by policy; C++ is not supported." #endif #include <stddef.h> #include...
- `ph_apply` (function) `include/pres_hints.h:31` `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);` -- Applies the hints of element `tag` (lower-case, NUL-terminated) to *cs; flags is a set of * PH_*.
- `ph_parse_nonneg` (function) `include/pres_hints.h:34` `int ph_parse_nonneg(const char *s, size_t len, int *out);` -- Applies the hints of element `tag` (lower-case, NUL-terminated) to *cs; flags is a set of * PH_*.
- `ph_table_cellpadding` (function) `include/pres_hints.h:37` `int ph_table_cellpadding(ph_attr_fn get, void *ctx);` -- Applies the hints of element `tag` (lower-case, NUL-terminated) to *cs; flags is a set of * PH_*.
- `ph_cell_padding` (function) `include/pres_hints.h:41` `void ph_cell_padding(int cellpad, css_style *cs);` -- A table cell's padding: every side the cascade left unset takes cellpad px, or the UA * sheet's 1px when cellpad < 0.

## include/profile.h
Depends on: `include/local_store.h`, `include/prefs.h`
Imported by: `gui/bui_window.h`, `src/profile.c`, `tests/test_profile.c`
- `absent` (function) `include/profile.h:53` `* the keyfile when absent (0600, atomic write);`
- `closed` (function) `include/profile.h:54` `* wrong size fails closed (PROFILE_ERR_KEY, never overwritten). Derives the * AEAD key (Argon2id, per-device salt)...`
- `profile_close` (function) `include/profile.h:67` `void profile_close(profile_ctx *ctx);` -- Loads and decrypts prefs.bin over an out ALREADY initialised (prefs_init).

## include/render_doc.h
Depends on: `include/page_view.h`, `include/render_policy.h`
Imported by: `fuzz/fuzz_dom_debug.c`, `gui/bui_window.h`, `include/dom_debug.h`, `src/freedom.c`, `src/render_doc.c`, `tests/test_dom_debug.c`, `tests/test_render_doc.c`
- `list` (function) `include/render_doc.h:18` `* inert display list (page_view) and the presentation orchestrator (the GUI and * the --headless writer). It decides...`
- `RD_IMAGE` (function) `include/render_doc.h:59` `* RD_IMAGE (image src) and RD_INPUT (the owning form's action);`
- `form` (function) `include/render_doc.h:63` `* form (-1 = none);`
- `default` (function) `include/render_doc.h:156` `* default (layout is structure, not author styling, and leaks nothing to the * network) so the presentation layer...`
- `to` (function) `include/render_doc.h:256` `* belongs to (-1 = none);`
- `rdp_images_warning` (function) `include/render_doc.h:317` `* rdp_images_warning() is prepended so the user is always told. Each image * becomes an RD_IMAGE block whose...`
- `rd_free` (function) `include/render_doc.h:327` `void rd_free(rd_doc *d);` -- Builds the paint-ready document from an inert display list and the page's capabilities. view == NULL is treated as...
- `rd_count` (function) `include/render_doc.h:330` `size_t rd_count(const rd_doc *d);` -- images and caps.images is false, a single RD_NOTICE block carrying rdp_images_warning() is prepended so the user is...
- `rd_at` (function) `include/render_doc.h:331` `const rd_block *rd_at(const rd_doc *d, size_t i);`
- `rd_canvas_find` (function) `include/render_doc.h:336` `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href);` -- Box tree accessors (Step D). rd_box_count is the number of box definitions (0 when * caps.css is off); rd_box_at...
- `rd_box_count` (function) `include/render_doc.h:337` `size_t rd_box_count(const rd_doc *d);`
- `rd_box_at` (function) `include/render_doc.h:338` `const pv_box_def *rd_box_at(const rd_doc *d, size_t i);`
- `rd_cont_count` (function) `include/render_doc.h:342` `size_t rd_cont_count(const rd_doc *d);` -- Container table accessors. rd_cont_count is the number of containers; rd_cont_at * returns conts[i] (i == a run's...
- `rd_cont_at` (function) `include/render_doc.h:343` `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i);`
- `rd_kind_name` (function) `include/render_doc.h:347` `const char *rd_kind_name(rd_kind k);` -- Stable, short English name of a block kind for structured/agent output.
- `rd_block_tag` (function) `include/render_doc.h:355` `const char *rd_block_tag(const rd_block *b);` -- Canonical HTML tag name for a block, so the presentation layer can look up its user-agent box (box_style) without...
- `rd_block_heading_level` (function) `include/render_doc.h:362` `int rd_block_heading_level(const rd_block *b);` -- Effective heading level of a block, 0 when it is not heading content.
- `decision` (function) `include/render_doc.h:365` `* decision (e.g. "image (allowed)" / "image blocked: tracking pixel"). Never * NULL. */ const char...`
- `IMG_FAIL_OK` (function) `include/render_doc.h:371` `* IMG_FAIL_OK (not a failure) or the reason is unknown. */ const char *rd_image_fail_label(img_fail_reason reason);`
- `rd_input_label` (function) `include/render_doc.h:376` `const char *rd_input_label(int input_type);` -- Stable, short English name of a form control type (a pv_input_type value), e.g. * "text" / "password" / "submit".
- `rd_input_invisible` (function) `include/render_doc.h:381` `int rd_input_invisible(int input_type);` -- Nonzero iff a control of this type has no face of its own and is therefore never laid out or painted: a hidden...

## include/render_policy.h
Imported by: `fuzz/fuzz_dom_debug.c`, `gui/bui_window.h`, `include/render_doc.h`, `include/webcaps.h`, `src/freedom.c`, `src/render_policy.c`, `tests/test_dom_debug.c`, `tests/test_render_doc.c`, `tests/test_render_policy.c`
- `rdp_is_tracking_pixel` (function) `include/render_policy.h:53` `int rdp_is_tracking_pixel(int w, int h);` -- Tracking-pixel heuristic over an image's declared dimensions. w/h negative means "unknown".
- `size` (function) `include/render_policy.h:56` `* announced size (e.g. <img width height>);`
- `rdp_img_reason` (function) `include/render_policy.h:66` `const char *rdp_img_reason(rdp_img_decision d);` -- Stable, short, English reason string for structured/agent-friendly output. * Never NULL; an unknown enum value...
- `rdp_images_warning` (function) `include/render_policy.h:69` `const char *rdp_images_warning(void);` -- Stable, short, English reason string for structured/agent-friendly output. * Never NULL; an unknown enum value...

## include/renderer.h
Imported by: `src/renderer.c`, `tests/test_renderer.c`
- `rd_result_free` (function) `include/renderer.h:46` `void rd_result_free(rd_result *out);` -- Renders untrusted HTML out-of-process and returns an inert title + text. html == NULL or out == NULL => RD_ERR_NULL_ARG.

## include/req_meta.h
Imported by: `fuzz/fuzz_req_meta.c`, `include/secure_fetch.h`, `src/frame_host.c`, `src/prefetch.c`, `src/req_meta.c`, `src/tab_child_css.c`, `src/webext_store.c`, `src/webfont_load.c`, `tests/test_req_meta.c`, `tests/test_webext.c`
- `rqm_accept` (function) `include/req_meta.h:22` `const char *rqm_accept(rqm_dest d);` -- Header values for a destination; never NULL except rqm_priority (NULL = header not sent).
- `rqm_dest_token` (function) `include/req_meta.h:23` `const char *rqm_dest_token(rqm_dest d);`
- `rqm_mode` (function) `include/req_meta.h:24` `const char *rqm_mode(rqm_dest d);`
- `rqm_priority` (function) `include/req_meta.h:25` `const char *rqm_priority(rqm_dest d);`
- `rqm_is_navigation` (function) `include/req_meta.h:26` `int rqm_is_navigation(rqm_dest d);`
- `rqm_site_token` (function) `include/req_meta.h:30` `const char *rqm_site_token(rqm_site s);`
- `rqm_origin_of` (function) `include/req_meta.h:34` `int rqm_origin_of(const char *url, char *out, size_t cap);` -- "scheme://host[:port]" of url, lower case, default port dropped; wss reads as https.
- `is` (function) `include/req_meta.h:37` `* origin where it is (a trusted page). */ int rqm_referer(const char *initiator, const char *target, int share, char...`
- `rqm_referer_policy` (function) `include/req_meta.h:51` `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p, char *out, size_t cap);` -- rqm_referer under the initiator's policy (8.3), capped by the doctrine: across origins only when * share, never from...
- `rqm_origin` (function) `include/req_meta.h:62` `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method, int share, char *out...` -- Origin header for a request: 1 = written ("null" when it must be sent but may not be told), * 0 = none is sent.
- `rqm_take_dest` (function) `include/req_meta.h:68` `const char *rqm_take_dest(const char *block, rqm_dest *d);` -- The worker's header block may start with one line ":token" naming the destination.
- `rqm_dest_line` (function) `include/req_meta.h:70` `const char *rqm_dest_line(rqm_dest d);` -- The worker's header block may start with one line ":token" naming the destination.

## include/request_policy.h
Imported by: `fuzz/fuzz_hls.c`, `fuzz/fuzz_request_headers.c`, `gui/bui_window.h`, `src/dnr.c`, `src/freedom.c`, `src/hls.c`, `src/render_policy.c`, `src/req_meta.c`, `src/request_policy.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `tests/test_request_policy.c`
- `rp_host_of` (function) `include/request_policy.h:30` `int rp_host_of(const char *url, char *out, size_t out_size);` -- Lowercased host of an absolute URL into out.
- `rp_site_of` (function) `include/request_policy.h:34` `int rp_site_of(const char *host, char *out, size_t out_size);` -- Registrable domain ("site") of a host into out (simplified public-suffix * rule).
- `rp_same_site` (function) `include/request_policy.h:37` `int rp_same_site(const char *top_level_url, const char *request_url);` -- Registrable domain ("site") of a host into out (simplified public-suffix * rule).
- `rp_sanitize_request_headers` (function) `include/request_policy.h:57` `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap);` -- Filters the page-supplied header block `raw` ("Name: value" lines separated by '\n') into `out` (same format...
- `rp_headers_have` (function) `include/request_policy.h:61` `static inline int rp_headers_have(const char *lines, const char *name)` -- 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).

## include/scroll_req.h
Imported by: `fuzz/fuzz_scroll_req.c`, `gui/bui_window.h`, `include/tab.h`, `src/scroll_req.c`, `src/tab_internal.h`, `tests/test_scroll_req.c`
- `srq_encode` (function) `include/scroll_req.h:58` `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N]);` -- Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- `srq_decode` (function) `include/scroll_req.h:64` `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out);` -- Reads a record written by srq_encode, validating EVERY field: enums in range, |coords| <= SRQ_MAX_COORD, n <=...
- `srq_target` (function) `include/scroll_req.h:71` `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom, double *out);` -- The scroll offset r asks for, in [0, v->max_scroll]. el_top/el_bottom are the target's document box (SRQ_ELEMENT...
- `srq_smooth` (function) `include/scroll_req.h:76` `int srq_smooth(const srq_req *r, int root_smooth);` -- 1 when the scroll should animate: SRQ_SMOOTH, or SRQ_AUTO with the root's computed * scroll-behavior smooth...

## include/secure_fetch.h
Depends on: `include/anti_fp.h`, `include/req_meta.h`
Imported by: `gui/bui_window.h`, `include/cached_fetch.h`, `include/ws_hub.h`, `src/freedom.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `tests/itest_secure_fetch.c`, `tests/test_secure_fetch.c`
- `validators` (function) `include/secure_fetch.h:19` `* The security logic lives in pure validators (no I/O);`
- `rp_sanitize_request_headers` (function) `include/secure_fetch.h:122` `* rp_sanitize_request_headers ("Name: value\n" lines);`
- `sf_global_init` (function) `include/secure_fetch.h:250` `void sf_global_init(void);` -- Initialises process-global transport state (libcurl/OpenSSL) once, from the main thread, before any concurrent...
- `EXCLUDED` (function) `include/secure_fetch.h:256` `* cookies are EXCLUDED (network-only, never exposed to JS) and expired cookies skipped. * Only for a TRUSTED host...`
- `sf_cookie_put` (function) `include/secure_fetch.h:263` `void sf_cookie_put(const char *url, const char *namevalue);` -- Injects a JS-set cookie ("name=value") into the shared jar, scoped to url's host, as if it arrived via Set-Cookie...
- `sf_cookie_line_matches` (function) `include/secure_fetch.h:268` `int sf_cookie_line_matches(const char *line, const char *host, const char *path, long now, char *out, size_t outsz);` -- Pure: parses one CURLINFO_COOKIELIST Netscape line ("domain\\tflag\\tpath\\tsecure\\t expiry\\tname\\tvalue"); if...
- `sf_user_agent_or_default` (function) `include/secure_fetch.h:277` `const char *sf_user_agent_or_default(const char *ua);` -- Returns ua when it is a non-empty string, else SF_DEFAULT_USER_AGENT.
- `sf_accept_language_or_default` (function) `include/secure_fetch.h:281` `const char *sf_accept_language_or_default(const char *lang);` -- As sf_user_agent_or_default for Accept-Language.
- `sf_impersonate_kex_groups` (function) `include/secure_fetch.h:285` `const char *sf_impersonate_kex_groups(void);` -- The interim impersonation ClientHello strings (pure; single source of truth so the * shaping is unit-testable...
- `sf_impersonate_tls13_ciphers` (function) `include/secure_fetch.h:286` `const char *sf_impersonate_tls13_ciphers(void);`
- `skipped` (function) `include/secure_fetch.h:306` `* skipped (a classical key exchange is accepted);`
- `sf_is_redirect_code` (function) `include/secure_fetch.h:317` `int sf_is_redirect_code(long http_code);` -- Enforces the full connection policy in order: TLS version, then KE group, then certificate chain.
- `sf_document_url` (function) `include/secure_fetch.h:323` `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);` -- The URL a fetched document belongs to: where it finally came from, with the requested fragment when that URL has none.
- `sf_header_value` (function) `include/secure_fetch.h:334` `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);` -- Generic header-line reader for the cache validators: when header_line is `name:` (matched case-insensitively, name...
- `bits` (function) `include/secure_fetch.h:371` `* *flags receives CURLWS_* bits (text/binary/close/cont);`
- `sf_ws_fd` (function) `include/secure_fetch.h:378` `int sf_ws_fd(const sf_ws *ws);` -- Non-blocking: reads one frame chunk into buf. *got == 0 when nothing is pending. *flags receives CURLWS_* bits...
- `sf_ws_close` (function) `include/secure_fetch.h:381` `void sf_ws_close(sf_ws *ws);` -- Non-blocking: reads one frame chunk into buf. *got == 0 when nothing is pending. *flags receives CURLWS_* bits...
- `connection` (function) `include/secure_fetch.h:385` `* on each connection (Zero Trust). Each target is re-validated and a downgrade * to http:// is refused. Exceeding...`
- `sf_get` (function) `include/secure_fetch.h:394` `* sf_get (Zero Trust): an insecure POST is not representable. Does not follow * redirects (the caller inspects...`
- `sf_response_free` (function) `include/secure_fetch.h:405` `void sf_response_free(sf_response *resp);` -- Performs an HTTPS POST under the given policy, sending body (body_len bytes) with the given Content-Type.
- `exhausted` (function) `include/secure_fetch.h:416` `* is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */ int sf_fallback_policy(sf_status...`
- `left` (function) `include/secure_fetch.h:420` `* POST only if it never left (request_sent 0): resending one that the server may already have * acted on spends a...`
- `sf_rcache_put` (function) `include/secure_fetch.h:434` `int sf_rcache_put(const char *from, const char *to, time_t now);` -- Permanent-redirect memory: a 301/308 seen by sf_get_follow is remembered in RAM only (never on disk) for a day, so...
- `sf_rcache_get` (function) `include/secure_fetch.h:435` `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap);`
- `sf_rcache_clear` (function) `include/secure_fetch.h:436` `void sf_rcache_clear(void);` -- Permanent-redirect memory: a 301/308 seen by sf_get_follow is remembered in RAM only (never on disk) for a day, so...
- `sf_rcache_set_backing` (function) `include/secure_fetch.h:445` `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);`

## include/sel_syntax.h
Imported by: `fuzz/fuzz_sel_syntax.c`, `src/js_dom.c`, `src/sel_syntax.c`, `tests/test_sel_syntax.c`
- `sx_valid` (function) `include/sel_syntax.h:14` `int sx_valid(const char *s, size_t n);` -- sel_syntax (sx_) -- is a selectors string well formed?

## include/settings_page.h
Depends on: `include/identity.h`
Imported by: `fuzz/fuzz_settings_page.c`, `gui/bui_window.h`, `src/settings_page.c`, `tests/test_settings_page.c`
- `stp_render` (function) `include/settings_page.h:81` `size_t stp_render(const stp_state *s, char *out, size_t cap);` -- Builds the page into out (cap bytes).
- `stp_parse` (function) `include/settings_page.h:85` `void stp_parse(const char *query, const char *token, stp_changes *out);` -- Decodes a submitted query (the text after '?', may be NULL). token is the expected * form token; without an exact...
- `stp_cat_name` (function) `include/settings_page.h:91` `const char *stp_cat_name(stp_cat c);` -- Decodes a submitted query (the text after '?', may be NULL). token is the expected * form token; without an exact...
- `stp_token_ok` (function) `include/settings_page.h:95` `int stp_token_ok(const char *a, const char *b);` -- 1 when a and b are equal tokens of exactly STP_TOKEN_LEN lowercase hex characters, * compared in constant time; 0...
- `stp_token_from_bytes` (function) `include/settings_page.h:99` `void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1]);` -- Writes the hex form of 16 random bytes (caller supplies them) into out * (STP_TOKEN_LEN + 1 bytes).

## include/sha2.h
Imported by: `src/js_env.c`, `src/sha2.c`, `tests/test_sha2.c`
- `sha_digest_len` (function) `include/sha2.h:21` `size_t sha_digest_len(sha_alg alg);` -- sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `sha_alg_from_name` (function) `include/sha2.h:24` `int sha_alg_from_name(const char *name, sha_alg *out);` -- sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `sha_digest` (function) `include/sha2.h:28` `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out);` -- Hashes data[0..len) into out (>= sha_digest_len(alg) bytes).

## include/sheet_cache.h
Depends on: `include/css.h`
Imported by: `fuzz/fuzz_page_view.c`, `src/page_view_internal.h`, `src/sheet_cache.c`, `src/tab_internal.h`, `tests/test_page_view.c`, `tests/test_sheet_cache.c`
- `shc_new` (function) `include/sheet_cache.h:52` `shc_cache *shc_new(size_t max_text_bytes);` -- max_text_bytes: texts longer than this are parsed but never retained; 0 selects * FC_SHC_MAX_TEXT_BYTES.
- `shc_free` (function) `include/sheet_cache.h:55` `void shc_free(shc_cache *c);` -- max_text_bytes: texts longer than this are parsed but never retained; 0 selects * FC_SHC_MAX_TEXT_BYTES.
- `shc_acquire` (function) `include/sheet_cache.h:60` `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key);` -- The parsed sheet for *key: the retained one when every input matches, a fresh parse otherwise. cache == NULL parses...
- `shc_css` (function) `include/sheet_cache.h:64` `const css_sheet *shc_css(const shc_sheet *s);` -- The read-only sheet behind a handle; NULL when the parse itself failed (the css * module treats a NULL sheet as...
- `shc_release` (function) `include/sheet_cache.h:67` `void shc_release(shc_sheet *s);` -- The read-only sheet behind a handle; NULL when the parse itself failed (the css * module treats a NULL sheet as...
- `shc_stats_get` (function) `include/sheet_cache.h:70` `void shc_stats_get(const shc_cache *c, shc_stats *out);` -- The read-only sheet behind a handle; NULL when the parse itself failed (the css * module treats a NULL sheet as...

## include/shm_slots.h
Imported by: `gui/bui_window.h`, `tests/test_shm_slots.c`
- `ss_init` (function) `include/shm_slots.h:24` `static inline void ss_init(ss_state *s)`
- `ss_committed` (function) `include/shm_slots.h:41` `static inline void ss_committed(ss_state *s, int i)` -- Chooses the slot to paint into: the current one if free, else the other free one.
- `ss_released` (function) `include/shm_slots.h:49` `static inline int ss_released(ss_state *s, int i)` -- if (!s->busy[i]) { s->back = i; return i; } } return -1; } /* The painted slot was attached and committed. static...

## include/smooth_scroll.h
Imported by: `fuzz/fuzz_smooth_scroll.c`, `gui/bui_window.h`, `src/smooth_scroll.c`, `tests/test_smooth_scroll.c`
- `sms_init` (function) `include/smooth_scroll.h:27` `void sms_init(sms_state *s, double pos);`
- `sms_jump` (function) `include/smooth_scroll.h:28` `void sms_jump(sms_state *s, double pos);`
- `sms_retarget` (function) `include/smooth_scroll.h:29` `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms);`
- `sms_sample` (function) `include/smooth_scroll.h:30` `double sms_sample(sms_state *s, double now_ms);`
- `sms_goal` (function) `include/smooth_scroll.h:31` `double sms_goal(const sms_state *s);`
- `sms_active` (function) `include/smooth_scroll.h:32` `int sms_active(const sms_state *s);`

## include/style_set.h
Imported by: `fuzz/fuzz_style_set.c`, `src/page_view.c`, `src/style_set.c`, `tests/test_style_set.c`
- `sts_keep_mask` (function) `include/style_set.h:13` `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep);` -- Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER text is byte-identical...

## include/subreq_batch.h
Imported by: `src/subreq_batch.c`, `src/tab_internal.h`, `tests/test_subreq_batch.c`
- `sqb_new` (function) `include/subreq_batch.h:40` `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx);`
- `sqb_new_owned` (function) `include/subreq_batch.h:43` `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *));` -- sqb_new whose ctx the batch OWNS: free_ctx(ctx) runs once the batch is freed AND every * abandoned request has...
- `sqb_abandon` (function) `include/subreq_batch.h:46` `void sqb_abandon(sqb *b);` -- Frees every finished job and ABANDONS every running one: its thread is detached, its result * is discarded when it...
- `sqb_submit` (function) `include/subreq_batch.h:50` `int sqb_submit(sqb *b, int refused, const sqb_req *req);` -- Queues one request. refused != 0 queues a ready-made failure (no thread, no fetch) so the result count always equals...
- `sqb_count` (function) `include/subreq_batch.h:51` `size_t sqb_count(const sqb *b);`
- `sqb_wait_all` (function) `include/subreq_batch.h:53` `void sqb_wait_all(sqb *b);` -- Queues one request. refused != 0 queues a ready-made failure (no thread, no fetch) so the result count always equals...
- `sqb_result` (function) `include/subreq_batch.h:55` `const sqb_res *sqb_result(const sqb *b, size_t i);` -- Queues one request. refused != 0 queues a ready-made failure (no thread, no fetch) so the result count always equals...
- `sqb_wait_ready` (function) `include/subreq_batch.h:59` `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap);` -- Waits until every request finished or `wait_ms` elapsed (0 = do not wait), then writes the indices of EVERY finished...
- `sqb_remove` (function) `include/subreq_batch.h:62` `void sqb_remove(sqb *b, const size_t *idx, size_t k);` -- Joins and frees the jobs at the k ascending indices (unfinished or out-of-range ones are * skipped); the others keep...
- `sqb_reset` (function) `include/subreq_batch.h:64` `void sqb_reset(sqb *b);` -- Joins and frees the jobs at the k ascending indices (unfinished or out-of-range ones are * skipped); the others keep...
- `sqb_free` (function) `include/subreq_batch.h:67` `void sqb_free(sqb *b);` -- Abandons what is still running (sqb_abandon) and releases the batch; the memory goes when the * last abandoned...

## include/svg_paint.h
Depends on: `include/svg_render.h`
Imported by: `gui/bui_window.h`, `src/svg_paint.c`, `src/svg_raster.c`
- `svp_draw` (function) `include/svg_paint.h:31` `void svp_draw(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb);` -- Paints `img` into the rect [x, y, w, h] of `cr`, scaled uniformly and centred ("xMidYMid meet"). current_rgb is the...
- `way` (function) `include/svg_paint.h:35` `* worker rasterizes SVG images this way (spec/svg_raster.md section 3): drawing text * would open fontconfig, i.e....`

## include/svg_raster.h
Depends on: `include/image_decode.h`
Imported by: `fuzz/fuzz_image_decode.c`, `src/js_canvas.c`, `src/svg_raster.c`, `src/tab_internal.h`, `tests/test_svg_raster.c`
- `sr_sniff` (function) `include/svg_raster.h:29` `int sr_sniff(const uint8_t *bytes, size_t len);` -- 1 when the first element of the document (after BOM, whitespace, the XML * declaration, comments and a doctype) is...

## include/svg_render.h
Imported by: `fuzz/fuzz_svg_render.c`, `gui/bui_window.h`, `include/svg_paint.h`, `src/page_view_internal.h`, `src/svg_raster.c`, `src/svg_render.c`, `tests/test_svg_render.c`
- `sv_fit` (function) `include/svg_render.h:132` `void sv_fit(const sv_image *img, double dw, double dh, double *scale, double *off_x, double *off_y);` -- Maps the image's user space onto the destination rect [dx, dy, dw, dh] the way a `preserveAspectRatio="xMidYMid...

## include/tab.h
Depends on: `include/freebug.h`, `include/input_queue.h`, `include/js_geom.h`, `include/mse_wire.h`, `include/page_view.h`, `include/scroll_req.h`
Imported by: `gui/bui_window.h`, `include/frame_host.h`, `include/image_loader.h`, `include/page_load.h`, `src/ext_host.c`, `src/freedom.c`, `src/tab_internal.h`, `tests/test_frame_host.c`, `tests/test_js_adopt.c`, `tests/test_js_wasm.c`, `tests/test_page_load.c`, `tests/test_tab.c`, `tests/test_webext.c`
- `tab_worker_dispatch` (function) `include/tab.h:202` `* Call tab_worker_dispatch(argc, argv) as the FIRST thing in main(): if argv is the * internal "--tab-worker <rfd>...`
- `tab_open` (function) `include/tab.h:206` `* and reaches tab_open (the app and the test harness) must call this first. */ void tab_worker_dispatch(int argc...`
- `tab_parse_worker_args` (function) `include/tab.h:213` `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);` -- Pure validator of the worker handoff arguments (the security-relevant surface of the exec): returns nonzero and...
- `tab_prewarm` (function) `include/tab.h:222` `void tab_prewarm(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `tab_prewarmed` (function) `include/tab.h:225` `int tab_prewarmed(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `tab_prewarmed_pid` (function) `include/tab.h:228` `int tab_prewarmed_pid(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `tab_shutdown_spare` (function) `include/tab.h:231` `void tab_shutdown_spare(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `out_status` (function) `include/tab.h:239` `* On success return 0 and set *out_status (HTTP status), *out_body / *out_body_len * (malloc'd response bytes, tab...`
- `tab_set_media_decoder` (function) `include/tab.h:253` `void tab_set_media_decoder(tab *t, tab_media_fn fn);`
- `tab_set_mse` (function) `include/tab.h:260` `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *));`
- `tab_set_webgl` (function) `include/tab.h:266` `int tab_set_webgl(tab *t, int on, const char *exe);` -- WebGL for trusted loads (spec/webgl.md): on = 1 serves the worker's command streams through this tab's own isolated...
- `video` (function) `include/tab.h:269` `* each one a second time to look for a video (a one-time frame URL would be spent twice). */ void...`
- `tab_set_fetcher` (function) `include/tab.h:274` `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx);` -- Installs the subresource fetcher used for XHR/fetch (NULL clears it: requests are then * refused). fn/ctx must...
- `tab_inflight_request_headers` (function) `include/tab.h:279` `const char *tab_inflight_request_headers(void);` -- Inside a tab_fetch_fn call: the request headers the page attached to this XHR/fetch, already filtered by...
- `tab_report_final_url` (function) `include/tab.h:284` `void tab_report_final_url(const char *url);` -- Where the body a tab_fetch_fn just delivered finally came from (redirects followed).
- `tab_take_final_url` (function) `include/tab.h:285` `char *tab_take_final_url(void);`
- `tab_report_response_headers` (function) `include/tab.h:290` `void tab_report_response_headers(const char *lines);` -- Inside a tab_fetch_fn call: reports the response header lines ("name: value\n", no Set-Cookie) the page's XHR/fetch...
- `bytes` (function) `include/tab.h:294` `* so the parent can retain the bytes (spec/webfont.md b3b feeds them to the * @font-face loader as extern sheets)....`
- `tab_set_css_sink` (function) `include/tab.h:303` `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx);`
- `free_ctx` (function) `include/tab.h:310` `* free_ctx(ctx) (may be NULL) runs once the tab is closed AND its last abandoned request ended, * so the fetcher may...`
- `tab_set_net_allowed` (function) `include/tab.h:318` `void tab_set_net_allowed(tab *t, int allowed);` -- Grants/revokes page-JS network access (XMLHttpRequest/fetch) for the NEXT load.
- `none` (function) `include/tab.h:322` `* worker sent carries none (tab_page.unchanged) -- on a live page that is almost every tick. * The caller must then...`
- `tab_page_keep_view` (function) `include/tab.h:329` `void tab_page_keep_view(tab_page *prev, tab_page *next);` -- For a caller that replaces its page with each tick's: when `next` is unchanged, moves the * title, text and view of...
- `tab_set_op_net_budget_ms` (function) `include/tab.h:333` `void tab_set_op_net_budget_ms(tab *t, int ms);` -- Per-operation network time budget in ms for requests the worker issues AFTER the load * (default...
- `tab_async_fd` (function) `include/tab.h:338` `* the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single * channel, so EVERY...`
- `tab_async_busy` (function) `include/tab.h:344` `int tab_async_busy(const tab *t);`
- `tab_async_done` (function) `include/tab.h:345` `int tab_async_done(const tab *t);` -- -- Asynchronous jobs (spec/tab.md "ticks asíncronos")
- `jar` (function) `include/tab.h:358` `* the trusted parent read from its ephemeral network jar (sf_cookie_header_for). Only * meaningful for a trusted...`
- `tab_set_cookies` (function) `include/tab.h:362` `void tab_set_cookies(tab *t, const char *cookies);` -- Seeds the page's document.cookie jar for the NEXT load with cookies ("name=value; ...") the trusted parent read from...
- `origin` (function) `include/tab.h:365` `* page origin (web_storage snapshot, copied). Used only when the load is trusted * (net granted);`
- `tab_set_storage` (function) `include/tab.h:367` `void tab_set_storage(tab *t, const char *blob, size_t len);` -- Seeds localStorage for the next load from the parent's in-memory store for the page origin (web_storage snapshot...
- `exclusively` (function) `include/tab.h:373` `* exclusively (tab_subreq_permitted). Default 0: zero fetches, Privacy by Default. */ void tab_set_css_allowed(tab...`
- `tab_set_viewport_w` (function) `include/tab.h:380` `void tab_set_viewport_w(tab *t, int px);` -- Sets the render viewport width (px) used to evaluate @media width queries on the NEXT load, so a responsive page...
- `tab_set_viewport` (function) `include/tab.h:384` `void tab_set_viewport(tab *t, int w, int h);` -- As tab_set_viewport_w, with the window's real height too (vh, root percentages, height queries, * innerHeight while...
- `load` (function) `include/tab.h:388` `* trusted load (net granted). */ void tab_set_frame_id(tab *t, int id);`
- `tab_set_frame_names` (function) `include/tab.h:395` `void tab_set_frame_names(tab *t, const char *names);` -- The named windows an iframe document can reach (spec/frame_broker.md section 11): "<serial> <name>" of the frame...
- `tab_set_has_opener` (function) `include/tab.h:399` `void tab_set_has_opener(tab *t, int on);` -- on != 0: the NEXT loads of this worker are a script-opened window with a live opener, so a * trusted page gets...
- `tab_set_identity` (function) `include/tab.h:404` `void tab_set_identity(tab *t, const char *serialized);` -- The user's identity override (idn_serialize text, spec/identity.md) for the NEXT loads: the worker applies it to...
- `tab_set_extensions` (function) `include/tab.h:409` `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len);` -- The WebExtension bundle (webext.h, wxs_bundle_for) for the NEXT load only: copied, sent with that load and then...
- `tab_last_subreq_stats` (function) `include/tab.h:415` `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);` -- Subresources the parent served for the LAST load (the worker's TAG_SUBREQ: XHR, fetch, external scripts, ES...
- `tab_subreq_permitted` (function) `include/tab.h:420` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` -- Pure parent-side subresource gate (Zero Trust: decided from the PARENT's grants for this load, never the worker's...
- `view` (function) `include/tab.h:428` `* <noscript> handling in the built view (off => fallback shown, on => suppressed) * and is where allowlisted...`
- `string` (function) `include/tab.h:463` `* event_type is a JS event type string (e.g. "mouseover", "mouseout", "mousemove", * "mouseenter", "mouseleave"...`
- `granted` (function) `include/tab.h:505` `* granted (allow.conf AND js.conf);`
- `returned` (function) `include/tab.h:506` `* returned (the page keeps its zeros). The worker re-checks the same condition. * g must be finished (jg_finish). */...`
- `popstate` (function) `include/tab.h:512` `* popstate (+ hashchange) and re-derives the view like a click. */ tab_status tab_popstate(tab *t, int index...`
- `preorder` (function) `include/tab.h:517` `* preorder (out->nsub handles) followed by the elements after it, at most * ANC_MAX_HANDLES -- live DOM handles, the...`
- `one` (function) `include/tab.h:534` `* history entry with push_url instead of adding one (location.replace('#x'), a fragment * set while the document...`
- `tab_anchor_free` (function) `include/tab.h:539` `void tab_anchor_free(tab_anchor *a);`
- `decode` (function) `include/tab.h:557` `* could not decode (caller shows the placeholder), which is not a transport error. * TAB_ERR_* is reserved for...`
- `tab_alive` (function) `include/tab.h:570` `int tab_alive(const tab *t);` -- Same contract as tab_decode_image, for an inline data: URI image (RFC 2397 base64 variant): data_url slices the...
- `tab_child_pid` (function) `include/tab.h:573` `pid_t tab_child_pid(const tab *t);` -- Same contract as tab_decode_image, for an inline data: URI image (RFC 2397 base64 variant): data_url slices the...
- `tab_set_cancel` (function) `include/tab.h:577` `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx);` -- While a load waits for the worker, cancelled(ctx) is polled (~10 Hz, on the loading thread): * nonzero kills the...
- `tab_set_preview` (function) `include/tab.h:582` `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx);`
- `tab_dispose` (function) `include/tab.h:586` `void tab_dispose(tab *t);` -- tab_close without waiting: the worker is killed now, and whatever a background job still holds * is joined and freed...
- `tab_close` (function) `include/tab.h:590` `void tab_close(tab *t);` -- tab_close without waiting: the worker is killed now, and whatever a background job still holds * is joined and freed...
- `tab_page_free` (function) `include/tab.h:593` `void tab_page_free(tab_page *p);` -- tab_close without waiting: the worker is killed now, and whatever a background job still holds * is joined and freed...
- `tab_eval_result_free` (function) `include/tab.h:594` `void tab_eval_result_free(tab_eval_result *r);`
- `tab_image_free` (function) `include/tab.h:595` `void tab_image_free(tab_image *img);`

## include/table_layout.h
Imported by: `fuzz/fuzz_table_layout.c`, `gui/bui_window.h`, `src/table_layout.c`, `tests/test_table_layout.c`
- `px` (function) `include/table_layout.h:41` `* px (< 0 = auto: the table is as wide as its content, capped at avail). gap is the space * between adjacent...`
- `tl_intrinsic` (function) `include/table_layout.h:53` `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap, double *min_total, double *max_total);` -- The table's min-content and max-content widths (columns plus gaps): what it contributes when it is itself a cell of...

## include/text_case.h
Imported by: `fuzz/fuzz_text_case.c`, `gui/bui_window.h`, `src/text_case.c`, `tests/test_text_case.c`
- `cp` (function) `include/text_case.h:19` `* cp (identity otherwise), so a transformed text keeps its length. */ uint32_t tc_upper(uint32_t cp);`
- `tc_lower` (function) `include/text_case.h:21` `uint32_t tc_lower(uint32_t cp);`
- `tc_is_lower` (function) `include/text_case.h:24` `int tc_is_lower(uint32_t cp);` -- Simple 1:1 case mapping for ASCII, Latin-1, Latin Extended-A, basic Greek and basic Cyrillic.
- `tc_transform` (function) `include/text_case.h:29` `size_t tc_transform(const char *s, size_t n, int transform, int word_start, char *out, size_t cap);` -- Copies s[0,n) to out applying transform (CSS_TT_UPPERCASE / _LOWERCASE / _CAPITALIZE; any other value copies...
- `tc_smallcaps_runs` (function) `include/text_case.h:41` `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap);` -- Splits s[0,n) into consecutive maximal runs of lowercase letters vs the rest, covering the whole text in order.

## include/text_shape.h
Imported by: `fuzz/fuzz_text_shape.c`, `fuzz/fuzz_webfont_register.c`, `gui/bui_window.h`, `src/freedom.c`, `src/text_shape.c`, `src/webfont_load.c`, `tests/test_text_shape.c`, `tests/test_webfont_load.c`
- `content` (function) `include/text_shape.h:11` `* TEXT is hostile remote content (sanitised UTF-8) and is fuzzed (make fuzz-tsh);`
- `tsh_family_is_generic` (function) `include/text_shape.h:52` `int tsh_family_is_generic(const char *name);` -- 1 for a CSS generic family keyword (serif, sans-serif, monospace, cursive, * fantasy, system-ui, ui-*, emoji, math...
- `wins` (function) `include/text_shape.h:58` `* the first name the resolver accepts wins (returns 1, family in out). Pure: the * resolver is injected (fontconfig...`
- `tsh_pick_family` (function) `include/text_shape.h:68` `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...` -- The acceptance rule for one requested name given fontconfig's substituted family list subs[0..n) and their bindings...
- `tsh_local_handle` (function) `include/text_shape.h:75` `int tsh_local_handle(const char *list);` -- Handle (>0) for an author family list that resolves to a local family, cached per list; 0 when nothing resolves, the...
- `tsh_ready` (function) `include/text_shape.h:89` `int tsh_ready(void);` -- 1 once a fallback (sans) font resolves; lazily initialises on first call. * 0 means no font backend: the caller must...
- `origin` (function) `include/text_shape.h:92` `* glyphs are written with positions relative to origin (0,0) on the baseline, * and *out_adv holds the total pen...`
- `tsh_measure` (function) `include/text_shape.h:101` `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len);` -- Total advance (px) of [text,len).
- `tsh_webfont_register` (function) `include/text_shape.h:114` `int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic);` -- Registers one fetched @font-face for this document (spec/webfont.md): name is the author family (hashed with...
- `tsh_face_generation` (function) `include/text_shape.h:122` `unsigned tsh_face_generation(void);` -- Advances whenever a face text is measured with may have been added, freed or replaced (a webfont registered or...
- `tsh_webfont_clear` (function) `include/text_shape.h:126` `void tsh_webfont_clear(void);` -- Drops every registered webfont (document teardown / navigation).
- `tsh_face` (function) `include/text_shape.h:133` `cairo_font_face_t *tsh_face(const tsh_font *f);` -- The cairo face tsh_draw paints f with (webfont, local family or bucket), or NULL when no face resolves.
- `own` (function) `include/text_shape.h:142` `* face of their own (controls, combining marks, variation selectors, ZWJ/ZWNJ) * stay in the run before them....`
- `tsh_shutdown` (function) `include/text_shape.h:149` `void tsh_shutdown(void);` -- Splits [text,len) into maximal runs of one face.

## include/textfield.h
Imported by: `gui/bui_window.h`, `src/textfield.c`, `tests/test_textfield.c`
- `tf_init` (function) `include/textfield.h:38` `void tf_init(tf_field *f);` -- typedef struct tf_field { char   buf[TF_CAP]; /* content, always NUL-terminated at [len] size_t len;         /*...
- `tf_clear` (function) `include/textfield.h:45` `void tf_clear(tf_field *f);` -- Replaces the whole content and places the cursor at the end. s == NULL => * TF_ERR_NULL_ARG. strlen(s) >= TF_CAP =>...
- `tf_backspace` (function) `include/textfield.h:53` `void tf_backspace(tf_field *f);` -- Inserts one byte at the cursor, shifting the tail right; the cursor advances by one.
- `tf_delete` (function) `include/textfield.h:56` `void tf_delete(tf_field *f);` -- Inserts one byte at the cursor, shifting the tail right; the cursor advances by one.
- `tf_move` (function) `include/textfield.h:59` `void tf_move(tf_field *f, long delta);` -- Inserts one byte at the cursor, shifting the tail right; the cursor advances by one.
- `tf_home` (function) `include/textfield.h:62` `void tf_home(tf_field *f);` -- one.
- `tf_end` (function) `include/textfield.h:63` `void tf_end(tf_field *f);`
- `tf_text` (function) `include/textfield.h:66` `const char *tf_text(const tf_field *f);` -- /* Deletes the byte before the cursor (no-op at the start).
- `tf_len` (function) `include/textfield.h:67` `size_t tf_len(const tf_field *f);`
- `tf_cursor` (function) `include/textfield.h:68` `size_t tf_cursor(const tf_field *f);`

## include/tls_impersonate.h
Imported by: `fuzz/fuzz_tls_impersonate.c`, `gui/bui_window.h`, `src/freedom.c`, `src/tls_impersonate.c`, `tests/test_tls_impersonate.c`
- `path` (function) `include/tls_impersonate.h:26` `* Zero Knowledge path (PQ-hybrid, VERIFYPEER). * * 2. ti_encode_x / ti_decode_x — the length-prefixed, fail-closed...`
- `chain` (function) `include/tls_impersonate.h:32` `* * The response carries the peer certificate chain (DER) and the negotiated group so * the TRUSTED PARENT...`
- `ti_should_impersonate` (function) `include/tls_impersonate.h:56` `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled, int user_opt_in);` -- The double opt-in + user-flag gate (pure).
- `success` (function) `include/tls_impersonate.h:97` `* ti_decode_* returns 0 on success (out fully populated), <0 on any malformed, * truncated or over-cap input (out...`
- `ti_decode_req` (function) `include/tls_impersonate.h:101` `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out);`
- `ti_req_free` (function) `include/tls_impersonate.h:102` `void ti_req_free(ti_req *r);`
- `ti_encode_resp` (function) `include/tls_impersonate.h:104` `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap);`
- `ti_decode_resp` (function) `include/tls_impersonate.h:105` `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out);`
- `ti_resp_free` (function) `include/tls_impersonate.h:106` `void ti_resp_free(ti_resp *r);`

## include/ui.h
Depends on: `include/prefs.h`
Imported by: `gui/bui_window.h`, `gui/freedom_view.c`, `gui/ui_render.c`, `src/freedom.c`, `src/ui_layout.c`, `tests/test_ui.c`
- `space` (function) `include/ui.h:44` `* Breaks at the last fitting space (the break space is consumed), hard-breaks * words longer than max_cols, and...`
- `ui_layout_free` (function) `include/ui.h:52` `void ui_layout_free(ui_layout *lay);` -- Word-wraps text into lines of at most max_cols columns (monospace model).
- `ui_clamp_scroll` (function) `include/ui.h:55` `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines);` -- Word-wraps text into lines of at most max_cols columns (monospace model).
- `shortcut` (function) `include/ui.h:71` `* from a keyboard shortcut (Ctrl+Shift+E only relaxes a weak-but-valid certificate). */ void...`
- `available` (function) `include/ui.h:91` `* cheapest artifact to inspect a render where no display is available (CI, an AI * agent): export, then read the PNG...`
- `out` (function) `include/ui.h:103` `* ui_render_png does and fills *out (jg_init'ed by the caller) with one rect per * element in document coordinates...`
- `placeholders` (function) `include/ui.h:113` `* above always draw image placeholders (no worker to decode hostile bytes);`
- `disk` (function) `include/ui.h:118` `* images are read from disk (confined to the document directory by render_doc). * top_url is the page origin (https...`
- `images` (function) `include/ui.h:120` `* fetcher loads no images (placeholders, as before). Any image that fails falls back * to its placeholder...`
- `ui_render_viewport_w` (function) `include/ui.h:156` `int ui_render_viewport_w(void);` -- The fixed canvas width (px) every headless render (ui_render_png/pdf, ui_dump_layout) lays out at.
- `ui_persisted_prefs` (function) `include/ui.h:161` `int ui_persisted_prefs(prefs_state *out);` -- The GUI's persisted choices (JS mode, images/CSS toggles, reader) from the encrypted profile, so `--as-gui` shows...

## include/url.h
Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_url.c`, `gui/bui_window.h`, `include/form.h`, `include/js_dom.h`, `include/js_location.h`, `src/browser.c`, `src/freedom.c`, `src/js_location.c`, `src/link_nav.c`, `src/page_load.c`, `src/prefetch.c`, `src/render_doc.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `src/url.c`, `src/url_whatwg.c`, `src/webext_store.c`, `src/webfont_load.c`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_reflect.c`, `tests/test_tab.c`, `tests/test_url.c`
- `url_is_https` (function) `include/url.h:42` `int url_is_https(const char *s);` -- Nonzero iff s begins (case-insensitively) with "https://" and the host is * neither empty nor a leading '/'.
- `url_has_scheme` (function) `include/url.h:46` `int url_has_scheme(const char *s);` -- Nonzero iff s begins with "<scheme>:" per RFC 3986 * (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." ) ":").
- `url_authority_len` (function) `include/url.h:51` `size_t url_authority_len(const char *url);` -- Length of "https://host[:port]" within a validated absolute https URL: the index of the first '/', '?' or '#' after...
- `URL_ERR_NOT_HTTPS` (function) `include/url.h:109` `* URL_ERR_NOT_HTTPS (out untouched);`
- `path` (function) `include/url.h:115` `* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);`
- `url_file_path` (function) `include/url.h:121` `const char *url_file_path(const char *s);` -- Returns the absolute filesystem path inside a "file:///path" URL (i.e. the "/path" part), or NULL when s is not a...
- `url` (function) `include/url.h:126` `* Every field ALIASES the input url (not owned, valid while url is alive);`
- `url_split` (function) `include/url.h:153` `* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const...`
- `password` (function) `include/url.h:159` `* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When...`
- `url_is_extension` (function) `include/url.h:183` `int url_is_extension(const char *s);` -- moz-extension://<id>/path (spec/ext_background.md): an extension page's own package.

## include/url_whatwg.h
Imported by: `fuzz/fuzz_url_whatwg.c`, `src/js_url.c`, `src/url_whatwg.c`, `tests/test_url_whatwg.c`
- `setter` (function) `include/url_whatwg.h:32` `* UW_ORIGIN has no setter (UW_ERR_INVALID). */ uw_status uw_set(uw_url *u, uw_part part, const char *value, size_t...`
- `uw_free` (function) `include/url_whatwg.h:36` `void uw_free(uw_url *u);` -- Applies one setter to the URL in `u`, replacing its components.

## include/util.h
Imported by: `src/browser.c`, `src/disk_store.c`, `src/dom.c`, `src/hostblock.c`, `src/html_parse.c`, `src/media_decoder.c`, `src/mse_player.c`, `src/page_view_internal.h`, `src/render_doc.c`, `src/renderer.c`, `src/tab_internal.h`
- `write_full` (function) `include/util.h:15` `static inline int write_full(int fd, const void *buf, size_t n)`
- `read_full` (function) `include/util.h:26` `static inline int read_full(int fd, void *buf, size_t n)`
- `mem_contains_ci` (function) `include/util.h:43` `static inline int mem_contains_ci(const void *hay, size_t hlen, const char *needle)` -- Returns 1 when the trusted lowercase-ASCII needle (letters/digits) occurs in the hostile, length-delimited haystack...
- `utf8_seq_len` (function) `include/util.h:57` `static inline size_t utf8_seq_len(unsigned char c)`
- `fnv1a` (function) `include/util.h:67` `static inline uint64_t fnv1a(const char *s, size_t n)`

## include/video_controls.h
Depends on: `include/hls.h`
Imported by: `fuzz/fuzz_video_controls.c`, `gui/browser_ui_internal.h`, `gui/bui_window.h`, `src/video_controls.c`, `tests/test_video_controls.c`
- `vcl_layout` (function) `include/video_controls.h:47` `int vcl_layout(double x, double y, double w, double h, vcl_geom *g);` -- Lays out the bar inside the video rect (x,y,w,h).
- `frac` (function) `include/video_controls.h:50` `* *frac (may be NULL) receives the track position for VCL_HIT_SEEK, else 0. */ vcl_hit_kind vcl_hit(const vcl_geom...`
- `vcl_seg_duration` (function) `include/video_controls.h:55` `double vcl_seg_duration(double d);` -- Classifies a pointer at (px,py). g may be NULL (no bar: the surface toggles). * *frac (may be NULL) receives the...
- `vcl_total` (function) `include/video_controls.h:58` `double vcl_total(const hls_playlist *pl);` -- Classifies a pointer at (px,py). g may be NULL (no bar: the surface toggles). * *frac (may be NULL) receives the...
- `start` (function) `include/video_controls.h:61` `* in *start (may be NULL). NULL/empty playlist => 0 and *start = 0. */ size_t vcl_segment_at(const hls_playlist *pl...`
- `vcl_segment_start` (function) `include/video_controls.h:65` `double vcl_segment_start(const hls_playlist *pl, size_t idx);` -- Index of the segment containing t (clamped to the playlist) and its start time * in *start (may be NULL).
- `vcl_position` (function) `include/video_controls.h:68` `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total);` -- Index of the segment containing t (clamped to the playlist) and its start time * in *start (may be NULL).
- `vcl_clamp_frac` (function) `include/video_controls.h:71` `double vcl_clamp_frac(double f);` -- Index of the segment containing t (clamped to the playlist) and its start time * in *start (may be NULL).
- `vcl_format_time` (function) `include/video_controls.h:75` `size_t vcl_format_time(double seconds, char *buf, size_t cap);` -- Writes "m:ss" (or "h:mm:ss" from one hour) into buf; returns the length, or 0 * when buf is NULL/too small (buf then...

## include/video_pick.h
Depends on: `include/page_view.h`
Imported by: `gui/bui_window.h`, `src/video_pick.c`, `tests/test_video_pick.c`
- `vpk_playable` (function) `include/video_pick.h:15` `int vpk_playable(const char *src);` -- 1 when src is an absolute http(s) URL with something after the scheme (the only * kind the decoder can fetch); 0 for...
- `vpk_first_video` (function) `include/video_pick.h:18` `const char *vpk_first_video(const pv_view *v);` -- 1 when src is an absolute http(s) URL with something after the scheme (the only * kind the decoder can fetch); 0 for...
- `page` (function) `include/video_pick.h:21` `* click belongs to the page (spec/mse.md). */ int vpk_own_player(const pv_view *v);`
- `vpk_for_frame` (function) `include/video_pick.h:27` `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video);` -- Video for a click on a live frame's box: NULL when vpk_own_player(frame_view); else the frame's own first video...

## include/video_scan.h
Imported by: `src/frame_host.c`, `src/js_embed.c`, `src/video_scan.c`, `tests/test_video_pick.c`
- `vsc_document` (function) `include/video_scan.h:15` `int vsc_document(const char *body, size_t blen, char *out, size_t outsz);` -- First `.m3u8` (else `.mp4`) URL written in a document's bytes, scripts included: a player page names its stream long...

## include/wamr_glue.h
Imported by: `fuzz/fuzz_wasm.c`, `src/js_wasm.c`, `src/tab_internal.h`, `src/wamr_glue.c`
- `wg_engine_new` (function) `include/wamr_glue.h:24` `struct wasm_engine_t *wg_engine_new(size_t budget);` -- WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a 40-byte module can declare counts...
- `wg_heap_used` (function) `include/wamr_glue.h:27` `size_t wg_heap_used(void);` -- WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a 40-byte module can declare counts...
- `wg_set_budget` (function) `include/wamr_glue.h:30` `int wg_set_budget(struct wasm_instance_t *inst, int instructions);` -- WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a 40-byte module can declare counts...
- `wg_memory` (function) `include/wamr_glue.h:34` `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size);` -- Base address and byte size of the instance's default memory; 0 when it has one, -1 otherwise. * The base may move...
- `wg_memory_grow` (function) `include/wamr_glue.h:38` `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta);` -- Grows the default memory by delta pages.
- `wg_prime_stack` (function) `include/wamr_glue.h:42` `void wg_prime_stack(void);` -- Computes and caches this thread's stack boundary for WAMR's stack-overflow check.
- `wg_quiet` (function) `include/wamr_glue.h:45` `void wg_quiet(void);` -- Computes and caches this thread's stack boundary for WAMR's stack-overflow check.

## include/web_storage.h
Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_web_storage.c`, `gui/bui_window.h`, `src/js_dom.c`, `src/js_trusted.c`, `src/tab_internal.h`, `src/web_storage.c`, `tests/test_js_dom.c`, `tests/test_tab.c`, `tests/test_web_storage.c`
- `wst_new` (function) `include/web_storage.h:25` `wst_db *wst_new(void);` -- web_storage — in-MEMORY localStorage for trusted hosts (owner decision: nothing persists to disk).
- `wst_free` (function) `include/web_storage.h:28` `void wst_free(wst_db *db);` -- before it may touch the database.
- `wst_encode` (function) `include/web_storage.h:33` `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);` -- Snapshot of origin's pairs ([n:u32]([klen:u32][key][vlen:u32][val])*, little-endian) into an owned *out of *len bytes.
- `wst_decode_check` (function) `include/web_storage.h:37` `int wst_decode_check(const char *blob, size_t len);` -- Pure validation of a snapshot: 0 when it is complete and well-formed (counts and * lengths fit, total <= WST_QUOTA...
- `wst_replace` (function) `include/web_storage.h:42` `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);` -- Replaces origin's contents with the snapshot after wst_decode_check.
- `full` (function) `include/web_storage.h:45` `* validating it in full (wst_decode_check). Returns 0, or -1 when invalid (fn is then * never called). The one...`
- `wst_origin_bytes` (function) `include/web_storage.h:59` `size_t wst_origin_bytes(const wst_db *db, const char *origin);` -- Builds a snapshot from n pairs into an owned *out.

## include/webcaps.h
Depends on: `include/js_policy.h`, `include/render_policy.h`
Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/webcaps.c`, `tests/test_webcaps.c`
- `wc_tick_quota` (function) `include/webcaps.h:94` `int wc_tick_quota(const wc_caps *c);` -- JS timer ticks a page load may run (the window's OP_TICK budget).

## include/webcrypto.h
Imported by: `fuzz/fuzz_webcrypto.c`, `src/js_crypto.c`, `src/tab_child_ev.c`, `src/webcrypto.c`, `tests/test_webcrypto.c`
- `wcr_scalar_len` (function) `include/webcrypto.h:19` `size_t wcr_scalar_len(wcr_curve c);`
- `wcr_point_len` (function) `include/webcrypto.h:20` `size_t wcr_point_len(wcr_curve c);` -- #error "Freedom is C-only" #endif #include <stddef.h> #include <stdint.h> typedef enum { WCR_P256 = 0, WCR_P384...
- `wcr_hash_len` (function) `include/webcrypto.h:21` `size_t wcr_hash_len(wcr_hash h);` -- #endif #include <stddef.h> #include <stdint.h> typedef enum { WCR_P256 = 0, WCR_P384, WCR_P521, WCR_CURVE_COUNT }...
- `wcr_random` (function) `include/webcrypto.h:23` `int wcr_random(uint8_t *out, size_t n);`
- `wcr_ec_generate` (function) `include/webcrypto.h:25` `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q);` -- typedef enum { WCR_P256 = 0, WCR_P384, WCR_P521, WCR_CURVE_COUNT } wcr_curve; typedef enum { WCR_SHA1 = 0...
- `wcr_ec_check` (function) `include/webcrypto.h:27` `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen);` -- #define WCR_MAX_SCALAR 66u #define WCR_MAX_POINT  133u #define WCR_MAX_DER    512u     /* SPKI / PKCS#8 of the...
- `wcr_ec_pair_check` (function) `include/webcrypto.h:29` `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q);` -- #define WCR_MAX_POINT  133u #define WCR_MAX_DER    512u     /* SPKI / PKCS#8 of the largest curve fits #define...
- `wcr_ecdh` (function) `include/webcrypto.h:31` `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z);` -- #define WCR_MAX_DIGEST 64u size_t wcr_scalar_len(wcr_curve c);   /* 32 / 48 / 66; 0 for an unknown curve size_t...
- `wcr_ecdsa_sign` (function) `include/webcrypto.h:33` `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q, const uint8_t *msg, size_t n...` -- size_t wcr_scalar_len(wcr_curve c);   /* 32 / 48 / 66; 0 for an unknown curve size_t wcr_point_len(wcr_curve c)...
- `wcr_ecdsa_verify` (function) `include/webcrypto.h:36` `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n, const uint8_t *sig...` -- int wcr_random(uint8_t *out, size_t n); /* A fresh key pair: d (scalar_len bytes) and its uncompressed point q...
- `wcr_hmac` (function) `include/webcrypto.h:39` `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *out);` -- int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q); /* q is a valid point of c (0) or not (-1). int...
- `wcr_aes_gcm` (function) `include/webcrypto.h:42` `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen, const uint8_t *aad...` -- AES-GCM. enc: out = ciphertext || tag (n + tag_len bytes); dec: in = ciphertext || tag, out = n - tag_len * bytes...
- `wcr_aes_cbc` (function) `include/webcrypto.h:46` `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, size_t n, uint8_t...` -- AES-GCM. enc: out = ciphertext || tag (n + tag_len bytes); dec: in = ciphertext || tag, out = n - tag_len * bytes...
- `wcr_aes_ctr` (function) `include/webcrypto.h:49` `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits, const uint8_t *in...` -- AES-GCM. enc: out = ciphertext || tag (n + tag_len bytes); dec: in = ciphertext || tag, out = n - tag_len * bytes...
- `wcr_hkdf` (function) `include/webcrypto.h:51` `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn, const uint8_t *info, size_t...`
- `wcr_pbkdf2` (function) `include/webcrypto.h:53` `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn, unsigned iterations...`
- `wcr_spki_encode` (function) `include/webcrypto.h:56` `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);` -- int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen, const uint8_t *aad...
- `wcr_spki_decode` (function) `include/webcrypto.h:57` `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q);`
- `wcr_pkcs8_encode` (function) `include/webcrypto.h:58` `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);`
- `wcr_pkcs8_decode` (function) `include/webcrypto.h:59` `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q);`
- `wcr_prime` (function) `include/webcrypto.h:61` `void wcr_prime(void);` -- uint8_t *out, size_t cap, size_t *outlen); /* AES-CTR; the low ctr_bits (1..128) of the 16-byte counter count...

## include/webext.h
Imported by: `fuzz/fuzz_webext.c`, `fuzz/fuzz_zip_read.c`, `gui/bui_window.h`, `src/ext_api.c`, `src/ext_host.c`, `src/tab_internal.h`, `src/webext.c`, `src/webext_store.c`, `src/zip_read.c`, `tests/test_webext.c`
- `wx_manifest_free` (function) `include/webext.h:79` `void wx_manifest_free(wx_manifest *m);` -- Parses manifest.json (comments allowed). fallback_id (the directory name) is sanitized to [A-Za-z0-9._@-] and used...
- `wx_ext_url` (function) `include/webext.h:84` `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);` -- Splits moz-extension://<id>/<path>[?q][#f] (or chrome-extension://) into id and path; the id uses only the...
- `wx_path_ok` (function) `include/webext.h:88` `int wx_path_ok(const char *rel);` -- 1 when rel is a safe relative path inside the extension: non-empty, <= 255 bytes, no NUL, * no leading '/', no '\\'...
- `wx_match_pattern` (function) `include/webext.h:92` `int wx_match_pattern(const char *pattern, const char *url);` -- 1 when url matches the match pattern (spec/webext.md section 4); a malformed pattern * matches nothing.
- `wx_glob` (function) `include/webext.h:95` `int wx_glob(const char *glob, const char *url);` -- 1 when url matches the match pattern (spec/webext.md section 4); a malformed pattern * matches nothing.
- `wx_cscript_applies` (function) `include/webext.h:99` `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);` -- 1 when entry cs injects into url (matches AND include_globs AND NOT excludes), and * is_frame is 0 or the entry has...
- `wx_i18n_expand` (function) `include/webext.h:104` `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);` -- Replaces every __MSG_name__ in text with the message of that name from a messages.json document (name compared ASCII...
- `wx_buf_init` (function) `include/webext.h:115` `void wx_buf_init(wx_buf *b);` -- Replaces every __MSG_name__ in text with the message of that name from a messages.json document (name compared ASCII...
- `wx_buf_add` (function) `include/webext.h:119` `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len);` -- Appends one item. -1 (bundle unchanged) when it would exceed WX_MAX_BUNDLE/WX_MAX_ITEMS, * kind/run_at are invalid...
- `wx_buf_mark` (function) `include/webext.h:123` `size_t wx_buf_mark(const wx_buf *b, uint32_t *count);` -- Appends one item. -1 (bundle unchanged) when it would exceed WX_MAX_BUNDLE/WX_MAX_ITEMS, * kind/run_at are invalid...
- `wx_buf_rollback` (function) `include/webext.h:124` `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);`
- `wx_buf_take` (function) `include/webext.h:128` `uint8_t *wx_buf_take(wx_buf *b, size_t *len);` -- Finalizes the header and hands out the bytes (malloc'd; *len their size).
- `wx_buf_free` (function) `include/webext.h:130` `void wx_buf_free(wx_buf *b);`
- `wx_bundle_ext_mask` (function) `include/webext.h:141` `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);` -- empty bundle or OOM.
- `inconsistency` (function) `include/webext.h:144` `* inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a * META item with the same...`
- `global` (function) `include/webext.h:150` `* defines no global (spec/webext.md section 6). NULL when there is nothing to run, no META, * or on OOM. */ char...`
- `wx_js_program_ch` (function) `include/webext.h:157` `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);` -- wx_js_program whose code receives the messaging channel offered under the global `chan` (js_ext.h: an identifier...

## include/webext_store.h
Depends on: `include/dnr.h`, `include/host_conf.h`
Imported by: `gui/bui_window.h`, `include/ext_host.h`, `src/ext_host.c`, `src/frame_host.c`, `src/freedom.c`, `src/webext_store.c`, `tests/test_webext.c`
- `wxs_load_root` (function) `include/webext_store.h:26` `wxs_store *wxs_load_root(const char *root);` -- Loads every extension under root (a directory whose subdirectories are extensions), in name order.
- `wxs_load_dirs` (function) `include/webext_store.h:29` `wxs_store *wxs_load_dirs(const hcf_dirs *dirs);` -- Loads every extension under root (a directory whose subdirectories are extensions), in name order.
- `wxs_count` (function) `include/webext_store.h:31` `size_t wxs_count(const wxs_store *s);`
- `wxs_id` (function) `include/webext_store.h:32` `const char *wxs_id(const wxs_store *s, size_t i);`
- `wxs_name` (function) `include/webext_store.h:33` `const char *wxs_name(const wxs_store *s, size_t i);`
- `wxs_bundle_for` (function) `include/webext_store.h:37` `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);` -- The bundle for a load of url (is_frame: an iframe document).
- `wxs_styles` (function) `include/webext_store.h:41` `int wxs_styles(const wxs_store *s, const char *url, int is_frame);` -- 1 when some extension has CSS for a load of url (wc_input.ext_styles): the user's own styles open * the page's...
- `make` (function) `include/webext_store.h:44` `* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user)...`
- `wxs_redirect_body` (function) `include/webext_store.h:50` `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);` -- The bytes of a DNR redirect target (r->ext, r->path), preloaded at startup: borrowed, NULL * when the extension does...
- `wxs_mime_of` (function) `include/webext_store.h:53` `const char *wxs_mime_of(const char *path);` -- The bytes of a DNR redirect target (r->ext, r->path), preloaded at startup: borrowed, NULL * when the extension does...
- `wxs_set_net` (function) `include/webext_store.h:60` `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len);` -- Replaces extension ext's network rules at run time (spec/dnr.md 1b): the declared rulesets whose ids are in...
- `wxs_apply_api` (function) `include/webext_store.h:67` `int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);` -- Applies what an ext_api call changed to the store: registered content scripts (later loads * carry them) and network...
- `wxs_net_rule_count` (function) `include/webext_store.h:70` `size_t wxs_net_rule_count(const wxs_store *s);` -- Applies what an ext_api call changed to the store: registered content scripts (later loads * carry them) and network...
- `wxs_free` (function) `include/webext_store.h:73` `void wxs_free(wxs_store *s);` -- Applies what an ext_api call changed to the store: registered content scripts (later loads * carry them) and network...
- `wxs_set_dynamic` (function) `include/webext_store.h:83` `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);` -- Replaces extension ext's run-time content scripts (scripting.registerContentScripts) with scripts, a JSON array in...
- `wxs_ext_applies` (function) `include/webext_store.h:87` `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);` -- 1 when extension ext injects at least one content script (manifest or registered) into a * document at url: the...
- `wxs_manifest_json` (function) `include/webext_store.h:90` `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);` -- 1 when extension ext injects at least one content script (manifest or registered) into a * document at url: the...
- `wxs_read` (function) `include/webext_store.h:92` `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);`
- `wxs_bg_doc` (function) `include/webext_store.h:97` `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);` -- The generated background page of extension ext: a blank document, plus one module script per background file when...
- `wxs_ext_id` (function) `include/webext_store.h:100` `const char *wxs_ext_id(const wxs_store *s, size_t ext);` -- The generated background page of extension ext: a blank document, plus one module script per background file when...
- `none` (function) `include/webext_store.h:103` `* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t...`
- `wxs_ext_index` (function) `include/webext_store.h:107` `size_t wxs_ext_index(const wxs_store *s, const char *id);` -- The bundle that runs extension ext's background (META + its scripts at WX_RUN_BG), or NULL * when it has none...
- `wxs_popup` (function) `include/webext_store.h:110` `const char *wxs_popup(const wxs_store *s, size_t ext);` -- The bundle that runs extension ext's background (META + its scripts at WX_RUN_BG), or NULL * when it has none...
- `wxs_options` (function) `include/webext_store.h:111` `const char *wxs_options(const wxs_store *s, size_t ext);`
- `wxs_page_bundle` (function) `include/webext_store.h:114` `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, size_t *len);` -- The bundle that runs extension ext's background (META + its scripts at WX_RUN_BG), or NULL * when it has none...
- `wxs_page_read` (function) `include/webext_store.h:119` `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);` -- What the parent serves to the page at page_url when it asks for url: a file of the page's OWN extension package, and...


Next: [API_p9.md](API_p9.md)
