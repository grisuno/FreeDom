# API (page 11 of 25)
Previous: [API_p10.md](API_p10.md)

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
- `prefs_init` (function) `include/prefs.h:70` `void prefs_init(prefs_state *p);` -- Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `prefs_free` (function) `include/prefs.h:73` `void prefs_free(prefs_state *p);` -- Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `free` (function) `include/prefs.h:76` `* free(). */ prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len);`
- `prefs_bookmark_index` (function) `include/prefs.h:86` `int prefs_bookmark_index(const prefs_state *p, const char *url);` -- Parses text[0..len) over an out ALREADY initialised with prefs_init.
- `prefs_suggest` (function) `include/prefs.h:105` `int prefs_suggest(const prefs_state *p, const char *query, char *out, size_t row_len, int max_rows);` -- Omnibox autocomplete: up to max_rows distinct URLs matching query (case- insensitive) written to out (rows of...
- `anyway` (function) `include/prefs.h:110` `* page is rendered by the normal confined pipeline anyway (defence in depth). * *out is owned (free());`

## include/pres_hints.h
Depends on: `include/css.h`
Imported by: `fuzz/fuzz_table_layout.c`, `src/page_view_internal.h`, `src/pres_hints.c`, `tests/test_pres_hints.c`
- `ph_parse_dimension` (function) `include/pres_hints.h:24` `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);` -- #ifdef __cplusplus #error "Freedom is pure C11 by policy; C++ is not supported." #endif #include <stddef.h> #include...
- `ph_apply` (function) `include/pres_hints.h:31` `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);` -- Applies the hints of element `tag` (lower-case, NUL-terminated) to *cs; flags is a set of * PH_*.
- `ph_parse_nonneg` (function) `include/pres_hints.h:34` `int ph_parse_nonneg(const char *s, size_t len, int *out);` -- Applies the hints of element `tag` (lower-case, NUL-terminated) to *cs; flags is a set of * PH_*.
- `ph_parse_valign` (function) `include/pres_hints.h:38` `int ph_parse_valign(const char *s, size_t len);` -- The `valign` of a table element as a css_align_kw (start, center, end), CSS_AK_UNSET when absent * or unknown.
- `ph_table_cellpadding` (function) `include/pres_hints.h:41` `int ph_table_cellpadding(ph_attr_fn get, void *ctx);` -- The `valign` of a table element as a css_align_kw (start, center, end), CSS_AK_UNSET when absent * or unknown.
- `ph_cell_padding` (function) `include/pres_hints.h:45` `void ph_cell_padding(int cellpad, css_style *cs);` -- A table cell's padding: every side the cascade left unset takes cellpad px, or the UA * sheet's 1px when cellpad < 0.
- `ph_table_border` (function) `include/pres_hints.h:52` `int ph_table_border(ph_attr_fn get, void *ctx, int *color);` -- <table border>: the frame width it asks for (absent 0, no number 1), and *color, its * bordercolor or PH_FRAME_COLOR.
- `ph_frame` (function) `include/pres_hints.h:56` `void ph_frame(int width, int style, int color, css_style *cs);` -- Fills the border sides the author left alone (HTML Rendering 15.3.8): width px, style * CSS_BST_OUTSET for the table...
- `ph_row_box` (function) `include/pres_hints.h:59` `void ph_row_box(css_style *cs);` -- Fills the border sides the author left alone (HTML Rendering 15.3.8): width px, style * CSS_BST_OUTSET for the table...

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
- `default` (function) `include/render_doc.h:164` `* default (layout is structure, not author styling, and leaks nothing to the * network) so the presentation layer...`
- `to` (function) `include/render_doc.h:265` `* belongs to (-1 = none);`
- `rdp_images_warning` (function) `include/render_doc.h:328` `* rdp_images_warning() is prepended so the user is always told. Each image * becomes an RD_IMAGE block whose...`
- `rd_free` (function) `include/render_doc.h:338` `void rd_free(rd_doc *d);` -- Builds the paint-ready document from an inert display list and the page's capabilities. view == NULL is treated as...
- `rd_count` (function) `include/render_doc.h:341` `size_t rd_count(const rd_doc *d);` -- images and caps.images is false, a single RD_NOTICE block carrying rdp_images_warning() is prepended so the user is...
- `rd_at` (function) `include/render_doc.h:342` `const rd_block *rd_at(const rd_doc *d, size_t i);`
- `rd_link_of` (function) `include/render_doc.h:347` `const char *rd_link_of(const rd_doc *d, dom_node_id node);` -- Box tree accessors (Step D). rd_box_count is the number of box definitions (0 when * caps.css is off); rd_box_at...
- `rd_image_url` (function) `include/render_doc.h:351` `const char *rd_image_url(const rd_doc *d, const char *url);` -- What a box image field asks for: itself, or the long data: URL it is a reference to (NULL when the * document has...
- `rd_canvas_find` (function) `include/render_doc.h:352` `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href);`
- `rd_box_count` (function) `include/render_doc.h:353` `size_t rd_box_count(const rd_doc *d);`
- `rd_box_at` (function) `include/render_doc.h:354` `const pv_box_def *rd_box_at(const rd_doc *d, size_t i);`
- `rd_cont_count` (function) `include/render_doc.h:358` `size_t rd_cont_count(const rd_doc *d);` -- Container table accessors. rd_cont_count is the number of containers; rd_cont_at * returns conts[i] (i == a run's...
- `rd_cont_at` (function) `include/render_doc.h:359` `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i);`
- `rd_kind_name` (function) `include/render_doc.h:363` `const char *rd_kind_name(rd_kind k);` -- Stable, short English name of a block kind for structured/agent output.
- `rd_block_tag` (function) `include/render_doc.h:371` `const char *rd_block_tag(const rd_block *b);` -- Canonical HTML tag name for a block, so the presentation layer can look up its user-agent box (box_style) without...
- `rd_block_heading_level` (function) `include/render_doc.h:378` `int rd_block_heading_level(const rd_block *b);` -- Effective heading level of a block, 0 when it is not heading content.
- `decision` (function) `include/render_doc.h:381` `* decision (e.g. "image (allowed)" / "image blocked: tracking pixel"). Never * NULL. */ const char...`
- `IMG_FAIL_OK` (function) `include/render_doc.h:387` `* IMG_FAIL_OK (not a failure) or the reason is unknown. */ const char *rd_image_fail_label(img_fail_reason reason);`
- `rd_input_label` (function) `include/render_doc.h:392` `const char *rd_input_label(int input_type);` -- Stable, short English name of a form control type (a pv_input_type value), e.g. * "text" / "password" / "submit".
- `rd_input_invisible` (function) `include/render_doc.h:397` `int rd_input_invisible(int input_type);` -- Nonzero iff a control of this type has no face of its own and is therefore never laid out or painted: a hidden...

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
Imported by: `fuzz/fuzz_req_meta.c`, `include/secure_fetch.h`, `src/frame_host.c`, `src/prefetch.c`, `src/req_meta.c`, `src/tab_child_css.c`, `src/web_request.c`, `src/webext_store.c`, `src/webfont_load.c`, `tests/test_ext_host.c`, `tests/test_req_meta.c`, `tests/test_web_request.c`, `tests/test_webext.c`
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
Imported by: `fuzz/fuzz_hls.c`, `fuzz/fuzz_request_headers.c`, `gui/bui_window.h`, `src/dnr.c`, `src/freedom.c`, `src/hls.c`, `src/render_policy.c`, `src/req_meta.c`, `src/request_policy.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `src/web_request.c`, `tests/test_request_flow.c`, `tests/test_request_policy.c`
- `rp_host_of` (function) `include/request_policy.h:30` `int rp_host_of(const char *url, char *out, size_t out_size);` -- Lowercased host of an absolute URL into out.
- `rp_site_of` (function) `include/request_policy.h:34` `int rp_site_of(const char *host, char *out, size_t out_size);` -- Registrable domain ("site") of a host into out (simplified public-suffix * rule).
- `rp_same_site` (function) `include/request_policy.h:37` `int rp_same_site(const char *top_level_url, const char *request_url);` -- Registrable domain ("site") of a host into out (simplified public-suffix * rule).
- `rp_sanitize_request_headers` (function) `include/request_policy.h:57` `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap);` -- Filters the page-supplied header block `raw` ("Name: value" lines separated by '\n') into `out` (same format...
- `rp_headers_drop` (function) `include/request_policy.h:60` `void rp_headers_drop(char *lines, const char *name);` -- Filters the page-supplied header block `raw` ("Name: value" lines separated by '\n') into `out` (same format...
- `rp_method_ok` (function) `include/request_policy.h:65` `int rp_method_ok(const char *m);` -- 1 when m is a method a page may ask for: an HTTP token of at most RP_METHOD_MAX bytes that is not * CONNECT, TRACE...
- `rp_redirect_to_get` (function) `include/request_policy.h:69` `int rp_redirect_to_get(long code, const char *method);` -- 1 when a redirect with status code answers method by GET without a body (Fetch 4.4 step 12): * 303 for anything but...
- `rp_headers_have` (function) `include/request_policy.h:73` `static inline int rp_headers_have(const char *lines, const char *name)` -- 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).

## include/scroll_req.h
Imported by: `fuzz/fuzz_scroll_req.c`, `gui/bui_window.h`, `include/tab.h`, `src/js_location.c`, `src/scroll_req.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_scroll_req.c`
- `srq_encode` (function) `include/scroll_req.h:59` `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N]);` -- Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- `srq_decode` (function) `include/scroll_req.h:65` `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out);` -- Reads a record written by srq_encode, validating EVERY field: enums in range, |coords| <= SRQ_MAX_COORD, n <=...
- `srq_target` (function) `include/scroll_req.h:72` `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom, double *out);` -- The scroll offset r asks for, in [0, v->max_scroll]. el_top/el_bottom are the target's document box (SRQ_ELEMENT...
- `srq_smooth` (function) `include/scroll_req.h:77` `int srq_smooth(const srq_req *r, int root_smooth);` -- 1 when the scroll should animate: SRQ_SMOOTH, or SRQ_AUTO with the root's computed * scroll-behavior smooth...

## include/secure_fetch.h
Depends on: `include/anti_fp.h`, `include/req_meta.h`
Imported by: `gui/bui_window.h`, `include/cached_fetch.h`, `include/ws_hub.h`, `src/freedom.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `tests/itest_secure_fetch.c`, `tests/test_request_flow.c`, `tests/test_secure_fetch.c`
- `validators` (function) `include/secure_fetch.h:19` `* The security logic lives in pure validators (no I/O);`
- `rp_sanitize_request_headers` (function) `include/secure_fetch.h:127` `* rp_sanitize_request_headers ("Name: value\n" lines);`
- `sf_global_init` (function) `include/secure_fetch.h:267` `void sf_global_init(void);` -- Initialises process-global transport state (libcurl/OpenSSL) once, from the main thread, before any concurrent...
- `EXCLUDED` (function) `include/secure_fetch.h:273` `* cookies are EXCLUDED (network-only, never exposed to JS) and expired cookies skipped. * Only for a TRUSTED host...`
- `sf_cookie_sent_for` (function) `include/secure_fetch.h:278` `size_t sf_cookie_sent_for(const char *url, char *out, size_t outsz);` -- Builds the document.cookie view ("name=value; name=value") for url from the shared in-memory jar into out...
- `sf_cookie_put` (function) `include/secure_fetch.h:283` `void sf_cookie_put(const char *url, const char *namevalue);` -- Injects a JS-set cookie ("name=value") into the shared jar, scoped to url's host, as if it arrived via Set-Cookie...
- `sf_cookie_line_matches` (function) `include/secure_fetch.h:288` `int sf_cookie_line_matches(const char *line, const char *host, const char *path, long now, char *out, size_t outsz);` -- Pure: parses one CURLINFO_COOKIELIST Netscape line ("domain\\tflag\\tpath\\tsecure\\t expiry\\tname\\tvalue"); if...
- `sf_user_agent_or_default` (function) `include/secure_fetch.h:297` `const char *sf_user_agent_or_default(const char *ua);` -- Returns ua when it is a non-empty string, else SF_DEFAULT_USER_AGENT.
- `sf_accept_language_or_default` (function) `include/secure_fetch.h:301` `const char *sf_accept_language_or_default(const char *lang);` -- As sf_user_agent_or_default for Accept-Language.
- `sf_impersonate_kex_groups` (function) `include/secure_fetch.h:305` `const char *sf_impersonate_kex_groups(void);` -- The interim impersonation ClientHello strings (pure; single source of truth so the * shaping is unit-testable...
- `sf_impersonate_tls13_ciphers` (function) `include/secure_fetch.h:306` `const char *sf_impersonate_tls13_ciphers(void);`
- `skipped` (function) `include/secure_fetch.h:326` `* skipped (a classical key exchange is accepted);`
- `sf_is_redirect_code` (function) `include/secure_fetch.h:337` `int sf_is_redirect_code(long http_code);` -- Enforces the full connection policy in order: TLS version, then KE group, then certificate chain.
- `sf_document_url` (function) `include/secure_fetch.h:343` `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);` -- The URL a fetched document belongs to: where it finally came from, with the requested fragment when that URL has none.
- `sf_header_value` (function) `include/secure_fetch.h:354` `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);` -- Generic header-line reader for the cache validators: when header_line is `name:` (matched case-insensitively, name...
- `bits` (function) `include/secure_fetch.h:391` `* *flags receives CURLWS_* bits (text/binary/close/cont);`
- `sf_ws_fd` (function) `include/secure_fetch.h:398` `int sf_ws_fd(const sf_ws *ws);` -- Non-blocking: reads one frame chunk into buf. *got == 0 when nothing is pending. *flags receives CURLWS_* bits...
- `sf_ws_close` (function) `include/secure_fetch.h:401` `void sf_ws_close(sf_ws *ws);` -- Non-blocking: reads one frame chunk into buf. *got == 0 when nothing is pending. *flags receives CURLWS_* bits...
- `connection` (function) `include/secure_fetch.h:405` `* on each connection (Zero Trust). Each target is re-validated and a downgrade * to http:// is refused. Exceeding...`
- `sf_get` (function) `include/secure_fetch.h:414` `* sf_get (Zero Trust): an insecure POST is not representable. Does not follow * redirects (the caller inspects...`
- `sf_response_free` (function) `include/secure_fetch.h:425` `void sf_response_free(sf_response *resp);` -- Performs an HTTPS POST under the given policy, sending body (body_len bytes) with the given Content-Type.
- `exhausted` (function) `include/secure_fetch.h:436` `* is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */ int sf_fallback_policy(sf_status...`
- `left` (function) `include/secure_fetch.h:440` `* POST only if it never left (request_sent 0): resending one that the server may already have * acted on spends a...`
- `sf_rcache_put` (function) `include/secure_fetch.h:463` `int sf_rcache_put(const char *from, const char *to, time_t now);` -- Permanent-redirect memory: a 301/308 seen by sf_get_follow is remembered in RAM only (never on disk) for a day, so...
- `sf_rcache_get` (function) `include/secure_fetch.h:464` `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap);`
- `sf_rcache_clear` (function) `include/secure_fetch.h:465` `void sf_rcache_clear(void);` -- Permanent-redirect memory: a 301/308 seen by sf_get_follow is remembered in RAM only (never on disk) for a day, so...
- `sf_rcache_set_backing` (function) `include/secure_fetch.h:474` `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);`

## include/sel_syntax.h
Imported by: `fuzz/fuzz_sel_syntax.c`, `src/js_dom.c`, `src/sel_syntax.c`, `tests/test_sel_syntax.c`
- `sx_valid` (function) `include/sel_syntax.h:14` `int sx_valid(const char *s, size_t n);` -- sel_syntax (sx_) -- is a selectors string well formed?

## include/select_menu.h
Imported by: `fuzz/fuzz_select_menu.c`, `gui/bui_window.h`, `src/pv_media.c`, `src/select_menu.c`, `tests/test_page_view.c`, `tests/test_select_menu.c`
- `sm_append` (function) `include/select_menu.h:36` `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_t llen);` -- Appends one record; control bytes become spaces.
- `sm_parse` (function) `include/select_menu.h:40` `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap);` -- The records of opts in order, up to cap in out (NULL to count).
- `sm_current` (function) `include/select_menu.h:44` `int sm_current(const char *opts, int choice, sm_opt *out);` -- The option a select shows and submits: number `choice` when it is one (what the user picked), else * the last...
- `sm_pickable` (function) `include/select_menu.h:47` `int sm_pickable(const sm_opt *o);` -- The option a select shows and submits: number `choice` when it is one (what the user picked), else * the last...
- `sm_step` (function) `include/select_menu.h:51` `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps);` -- The next pickable row from `from` in direction dir (+-1), n steps; stays at the last one it can * reach. from -1...
- `sm_type` (function) `include/select_menu.h:54` `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len);` -- The next pickable row from `from` in direction dir (+-1), n steps; stays at the last one it can * reach. from -1...
- `sm_place` (function) `include/select_menu.h:64` `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h, double vx, double...` -- Places a list of n rows for the control at (ax, ay, aw, ah), want_w wide, inside the area * (vx, vy, vw, vh).
- `sm_scroll` (function) `include/select_menu.h:68` `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row);` -- Places a list of n rows for the control at (ax, ay, aw, ah), want_w wide, inside the area * (vx, vy, vw, vh).
- `sm_row_at` (function) `include/select_menu.h:71` `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py);` -- Places a list of n rows for the control at (ax, ay, aw, ah), want_w wide, inside the area * (vx, vy, vw, vh).

## include/settings_page.h
Imported by: `fuzz/fuzz_settings_page.c`, `gui/bui_window.h`, `src/settings_page.c`, `tests/test_settings_page.c`
- `stp_build` (function) `include/settings_page.h:172` `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout *out);` -- const char        *offer_version, *offer_perms; const char        *ext_note;     /* result of the last...
- `stp_hit` (function) `include/settings_page.h:176` `const stp_item *stp_hit(const stp_layout *l, double x, double y);` -- typedef struct stp_layout { stp_item it[STP_MAX_ITEMS]; int      n; double   side_w;                 /* width of the...
- `stp_step` (function) `include/settings_page.h:180` `int stp_step(const stp_layout *l, int from, int dir);` -- Keyboard focus: the next interactive item after index from in direction dir, wrapping. * from = -1 starts at the...
- `stp_find` (function) `include/settings_page.h:183` `int stp_find(const stp_layout *l, stp_act act, int arg);` -- Keyboard focus: the next interactive item after index from in direction dir, wrapping. * from = -1 starts at the...
- `stp_wrap` (function) `include/settings_page.h:187` `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len);` -- First line of s at width w: returns where the next line starts, *len is what this line * shows.
- `stp_line_h` (function) `include/settings_page.h:190` `double stp_line_h(stp_font f);` -- First line of s at width w: returns where the next line starts, *len is what this line * shows.
- `stp_cat_name` (function) `include/settings_page.h:196` `const char *stp_cat_name(stp_cat c);` -- First line of s at width w: returns where the next line starts, *len is what this line * shows.
- `stp_cat_title` (function) `include/settings_page.h:197` `const char *stp_cat_title(stp_cat c);`
- `stp_list_file` (function) `include/settings_page.h:200` `const char *stp_list_file(stp_list l);` -- shows.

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
- `shc_current` (function) `include/sheet_cache.h:70` `const css_sheet *shc_current(const shc_cache *c);` -- The read-only sheet behind a handle; NULL when the parse itself failed (the css * module treats a NULL sheet as...
- `shc_stats_get` (function) `include/sheet_cache.h:73` `void shc_stats_get(const shc_cache *c, shc_stats *out);` -- The read-only sheet behind a handle; NULL when the parse itself failed (the css * module treats a NULL sheet as...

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
- `svp_draw_images` (function) `include/svg_paint.h:45` `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb, int...` -- svp_draw_ex that also paints embedded images, through image.

## include/svg_raster.h
Depends on: `include/image_decode.h`
Imported by: `fuzz/fuzz_image_decode.c`, `src/js_canvas.c`, `src/svg_raster.c`, `src/tab_internal.h`, `tests/test_svg_raster.c`
- `sr_sniff` (function) `include/svg_raster.h:30` `int sr_sniff(const uint8_t *bytes, size_t len);` -- 1 when the first element of the document (after BOM, whitespace, the XML * declaration, comments and a doctype) is...

## include/svg_render.h
Imported by: `fuzz/fuzz_svg_render.c`, `gui/bui_window.h`, `include/svg_paint.h`, `src/page_view_internal.h`, `src/svg_raster.c`, `src/svg_render.c`, `tests/test_page_view.c`, `tests/test_svg_render.c`
- `against` (function) `include/svg_render.h:167` `* that box IS the viewport a percentage or a <symbol> measures against (SVG 2 8.9), and only the * layout knows it....`
- `asks` (function) `include/svg_render.h:173` `* preserveAspectRatio asks (SVG 2 8.6): meet = all of the viewBox shows, slice = it covers the box, * none = each...`

## include/tab.h
Depends on: `include/freebug.h`, `include/input_queue.h`, `include/js_geom.h`, `include/mse_wire.h`, `include/page_view.h`, `include/scroll_req.h`
Imported by: `gui/bui_window.h`, `include/frame_host.h`, `include/image_loader.h`, `include/page_load.h`, `src/ext_host.c`, `src/freedom.c`, `src/tab_internal.h`, `tests/test_ext_host.c`, `tests/test_frame_host.c`, `tests/test_js_adopt.c`, `tests/test_js_wasm.c`, `tests/test_page_load.c`, `tests/test_tab.c`, `tests/test_webext.c`
- `tab_worker_dispatch` (function) `include/tab.h:204` `* Call tab_worker_dispatch(argc, argv) as the FIRST thing in main(): if argv is the * internal "--tab-worker <rfd>...`
- `tab_open` (function) `include/tab.h:208` `* and reaches tab_open (the app and the test harness) must call this first. */ void tab_worker_dispatch(int argc...`
- `tab_parse_worker_args` (function) `include/tab.h:215` `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);` -- Pure validator of the worker handoff arguments (the security-relevant surface of the exec): returns nonzero and...
- `tab_prewarm` (function) `include/tab.h:224` `void tab_prewarm(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `tab_prewarmed` (function) `include/tab.h:227` `int tab_prewarmed(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `tab_prewarmed_pid` (function) `include/tab.h:230` `int tab_prewarmed_pid(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `tab_shutdown_spare` (function) `include/tab.h:233` `void tab_shutdown_spare(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `out_status` (function) `include/tab.h:241` `* On success return 0 and set *out_status (HTTP status), *out_body / *out_body_len * (malloc'd response bytes, tab...`
- `tab_set_media_decoder` (function) `include/tab.h:255` `void tab_set_media_decoder(tab *t, tab_media_fn fn);`
- `tab_set_mse` (function) `include/tab.h:262` `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *));`
- `tab_set_webgl` (function) `include/tab.h:268` `int tab_set_webgl(tab *t, int on, const char *exe);` -- WebGL for trusted loads (spec/webgl.md): on = 1 serves the worker's command streams through this tab's own isolated...
- `video` (function) `include/tab.h:271` `* each one a second time to look for a video (a one-time frame URL would be spent twice). */ void...`
- `tab_set_fetcher` (function) `include/tab.h:276` `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx);` -- Installs the subresource fetcher used for XHR/fetch (NULL clears it: requests are then * refused). fn/ctx must...
- `tab_inflight_request_headers` (function) `include/tab.h:281` `const char *tab_inflight_request_headers(void);` -- Inside a tab_fetch_fn call: the request headers the page attached to this XHR/fetch, already filtered by...
- `tab_report_final_url` (function) `include/tab.h:286` `void tab_report_final_url(const char *url);` -- Where the body a tab_fetch_fn just delivered finally came from (redirects followed).
- `tab_take_final_url` (function) `include/tab.h:287` `char *tab_take_final_url(void);`
- `tab_report_response_headers` (function) `include/tab.h:292` `void tab_report_response_headers(const char *lines);` -- Inside a tab_fetch_fn call: reports the response header lines ("name: value\n", no Set-Cookie) the page's XHR/fetch...
- `bytes` (function) `include/tab.h:296` `* so the parent can retain the bytes (spec/webfont.md b3b feeds them to the * @font-face loader as extern sheets)....`
- `tab_set_css_sink` (function) `include/tab.h:305` `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx);`
- `free_ctx` (function) `include/tab.h:312` `* free_ctx(ctx) (may be NULL) runs once the tab is closed AND its last abandoned request ended, * so the fetcher may...`
- `tab_set_net_allowed` (function) `include/tab.h:320` `void tab_set_net_allowed(tab *t, int allowed);` -- Grants/revokes page-JS network access (XMLHttpRequest/fetch) for the NEXT load.
- `none` (function) `include/tab.h:324` `* worker sent carries none (tab_page.unchanged) -- on a live page that is almost every tick. * The caller must then...`
- `tab_page_keep_view` (function) `include/tab.h:331` `void tab_page_keep_view(tab_page *prev, tab_page *next);` -- For a caller that replaces its page with each tick's: when `next` is unchanged, moves the * title, text and view of...
- `tab_set_op_net_budget_ms` (function) `include/tab.h:335` `void tab_set_op_net_budget_ms(tab *t, int ms);` -- Per-operation network time budget in ms for requests the worker issues AFTER the load * (default...
- `tab_async_fd` (function) `include/tab.h:340` `* the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single * channel, so EVERY...`
- `tab_async_busy` (function) `include/tab.h:346` `int tab_async_busy(const tab *t);`
- `tab_async_done` (function) `include/tab.h:347` `int tab_async_done(const tab *t);` -- -- Asynchronous jobs (spec/tab.md "ticks asíncronos")
- `jar` (function) `include/tab.h:360` `* the trusted parent read from its ephemeral network jar (sf_cookie_header_for). Only * meaningful for a trusted...`
- `tab_set_cookies` (function) `include/tab.h:364` `void tab_set_cookies(tab *t, const char *cookies);` -- Seeds the page's document.cookie jar for the NEXT load with cookies ("name=value; ...") the trusted parent read from...
- `origin` (function) `include/tab.h:367` `* page origin (web_storage snapshot, copied). Used only when the load is trusted * (net granted);`
- `tab_set_storage` (function) `include/tab.h:369` `void tab_set_storage(tab *t, const char *blob, size_t len);` -- Seeds localStorage for the next load from the parent's in-memory store for the page origin (web_storage snapshot...
- `exclusively` (function) `include/tab.h:375` `* exclusively (tab_subreq_permitted). Default 0: zero fetches, Privacy by Default. */ void tab_set_css_allowed(tab...`
- `tab_set_viewport_w` (function) `include/tab.h:382` `void tab_set_viewport_w(tab *t, int px);` -- Sets the render viewport width (px) used to evaluate @media width queries on the NEXT load, so a responsive page...
- `tab_set_viewport` (function) `include/tab.h:386` `void tab_set_viewport(tab *t, int w, int h);` -- As tab_set_viewport_w, with the window's real height too (vh, root percentages, height queries, * innerHeight while...
- `load` (function) `include/tab.h:390` `* trusted load (net granted). */ void tab_set_frame_id(tab *t, int id);`
- `tab_set_frame_names` (function) `include/tab.h:397` `void tab_set_frame_names(tab *t, const char *names);` -- The named windows an iframe document can reach (spec/frame_broker.md section 11): "<serial> <name>" of the frame...
- `tab_set_has_opener` (function) `include/tab.h:401` `void tab_set_has_opener(tab *t, int on);` -- on != 0: the NEXT loads of this worker are a script-opened window with a live opener, so a * trusted page gets...
- `tab_set_identity` (function) `include/tab.h:406` `void tab_set_identity(tab *t, const char *serialized);` -- The user's identity override (idn_serialize text, spec/identity.md) for the NEXT loads: the worker applies it to...
- `tab_set_extensions` (function) `include/tab.h:411` `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len);` -- The WebExtension bundle (webext.h, wxs_bundle_for) for the NEXT load only: copied, sent with that load and then...
- `tab_last_subreq_stats` (function) `include/tab.h:417` `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);` -- Subresources the parent served for the LAST load (the worker's TAG_SUBREQ: XHR, fetch, external scripts, ES...
- `tab_subreq_permitted` (function) `include/tab.h:422` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` -- Pure parent-side subresource gate (Zero Trust: decided from the PARENT's grants for this load, never the worker's...
- `view` (function) `include/tab.h:430` `* <noscript> handling in the built view (off => fallback shown, on => suppressed) * and is where allowlisted...`
- `string` (function) `include/tab.h:469` `* event_type is a JS event type string (e.g. "mouseover", "mouseout", "mousemove", * "mouseenter", "mouseleave"...`
- `granted` (function) `include/tab.h:511` `* granted (allow.conf AND js.conf);`
- `returned` (function) `include/tab.h:512` `* returned (the page keeps its zeros). The worker re-checks the same condition. * g must be finished (jg_finish). */...`
- `popstate` (function) `include/tab.h:518` `* popstate (+ hashchange) and re-derives the view like a click. */ tab_status tab_popstate(tab *t, int index...`
- `preorder` (function) `include/tab.h:523` `* preorder (out->nsub handles) followed by the elements after it, at most * ANC_MAX_HANDLES -- live DOM handles, the...`
- `one` (function) `include/tab.h:540` `* history entry with push_url instead of adding one (location.replace('#x'), a fragment * set while the document...`
- `tab_anchor_free` (function) `include/tab.h:545` `void tab_anchor_free(tab_anchor *a);`
- `decode` (function) `include/tab.h:563` `* could not decode (caller shows the placeholder), which is not a transport error. * TAB_ERR_* is reserved for...`
- `tab_alive` (function) `include/tab.h:576` `int tab_alive(const tab *t);` -- Same contract as tab_decode_image, for an inline data: URI image (RFC 2397 base64 variant): data_url slices the...
- `tab_child_pid` (function) `include/tab.h:579` `pid_t tab_child_pid(const tab *t);` -- Same contract as tab_decode_image, for an inline data: URI image (RFC 2397 base64 variant): data_url slices the...
- `tab_set_cancel` (function) `include/tab.h:583` `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx);` -- While a load waits for the worker, cancelled(ctx) is polled (~10 Hz, on the loading thread): * nonzero kills the...
- `tab_set_preview` (function) `include/tab.h:588` `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx);`
- `tab_dispose` (function) `include/tab.h:592` `void tab_dispose(tab *t);` -- tab_close without waiting: the worker is killed now, and whatever a background job still holds * is joined and freed...
- `tab_close` (function) `include/tab.h:596` `void tab_close(tab *t);` -- tab_close without waiting: the worker is killed now, and whatever a background job still holds * is joined and freed...
- `tab_page_free` (function) `include/tab.h:599` `void tab_page_free(tab_page *p);` -- tab_close without waiting: the worker is killed now, and whatever a background job still holds * is joined and freed...
- `tab_eval_result_free` (function) `include/tab.h:600` `void tab_eval_result_free(tab_eval_result *r);`
- `tab_image_free` (function) `include/tab.h:601` `void tab_image_free(tab_image *img);`

## include/table_layout.h
Imported by: `fuzz/fuzz_table_layout.c`, `gui/bui_window.h`, `src/table_layout.c`, `tests/test_table_layout.c`
- `px` (function) `include/table_layout.h:41` `* px (< 0 = auto: the table is as wide as its content, capped at avail). gap is the space * between adjacent...`
- `percentage` (function) `include/table_layout.h:52` `* percentage (a spanning cell shares it evenly);`
- `tl_columns_fixed` (function) `include/table_layout.h:56` `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap, double table_w, double *out);` -- `table-layout: fixed` (CSS 2.1 17.5.2.1) for a table of declared width table_w: only the cells passed -- the ones of...
- `tl_intrinsic` (function) `include/table_layout.h:62` `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap, double *min_total, double *max_total);` -- The table's min-content and max-content widths (columns plus gaps): what it contributes when it is itself a cell of...
- `tl_fill_rows` (function) `include/table_layout.h:71` `double tl_fill_rows(const double *y, const double *h, size_t n, double gap, double used_h, double fill_h, double...` -- Stretches a laid-out table of height used_h to fill_h (CSS 2.1 17.5.3): cell k covers [y[k], y[k] + h[k]] from the...

## include/text_case.h
Imported by: `fuzz/fuzz_text_case.c`, `gui/bui_window.h`, `src/text_case.c`, `tests/test_text_case.c`
- `cp` (function) `include/text_case.h:19` `* cp (identity otherwise), so a transformed text keeps its length. */ uint32_t tc_upper(uint32_t cp);`
- `tc_lower` (function) `include/text_case.h:21` `uint32_t tc_lower(uint32_t cp);`
- `tc_is_lower` (function) `include/text_case.h:24` `int tc_is_lower(uint32_t cp);` -- Simple 1:1 case mapping for ASCII, Latin-1, Latin Extended-A, basic Greek and basic Cyrillic.
- `tc_transform` (function) `include/text_case.h:29` `size_t tc_transform(const char *s, size_t n, int transform, int word_start, char *out, size_t cap);` -- Copies s[0,n) to out applying transform (CSS_TT_UPPERCASE / _LOWERCASE / _CAPITALIZE; any other value copies...
- `tc_smallcaps_runs` (function) `include/text_case.h:41` `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap);` -- Splits s[0,n) into consecutive maximal runs of lowercase letters vs the rest, covering the whole text in order.

## include/text_select.h
Imported by: `fuzz/fuzz_text_select.c`, `gui/bui_textsel.c`, `src/text_select.c`, `tests/test_text_select.c`
- `txs_cmp` (function) `include/text_select.h:39` `int txs_cmp(txs_pos a, txs_pos b);`
- `txs_order` (function) `include/text_select.h:42` `int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e);` -- One painted fragment: its rectangle, the horizontal extent of the line that holds it and the * bytes of the document...
- `txs_nearest` (function) `include/text_select.h:45` `size_t txs_nearest(const txs_piece *p, size_t n, double x, double y);` -- bytes of the document it draws. typedef struct txs_piece { double x, y, w, h; double cx0, cx1; int    layer...
- `txs_word` (function) `include/text_select.h:48` `int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);` -- double cx0, cx1; int    layer;           /* what paints later has the higher one size_t block, off, len; }...
- `txs_para` (function) `include/text_select.h:49` `int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);`
- `txs_all` (function) `include/text_select.h:50` `int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e);`
- `txs_text` (function) `include/text_select.h:53` `size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap);` -- int txs_cmp(txs_pos a, txs_pos b); /* The ends in document order.
- `txs_rebase` (function) `include/text_select.h:57` `int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node, txs_pos *s, txs_pos *e);` -- Moves [*s, *e) to where the same text (want, wlen) is in these blocks; node is the element the * selection started in.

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
- `tsh_webset_new` (function) `include/text_shape.h:131` `tsh_webset *tsh_webset_new(void);`
- `tsh_webset_use` (function) `include/text_shape.h:132` `tsh_webset *tsh_webset_use(tsh_webset *s);` -- A table of webfonts of its own, for a document painted beside the page (spec/ext_pages.md 7). * register/clear/draw...
- `tsh_webset_free` (function) `include/text_shape.h:133` `void tsh_webset_free(tsh_webset *s);` -- A table of webfonts of its own, for a document painted beside the page (spec/ext_pages.md 7). * register/clear/draw...
- `tsh_face` (function) `include/text_shape.h:140` `cairo_font_face_t *tsh_face(const tsh_font *f);` -- The cairo face tsh_draw paints f with (webfont, local family or bucket), or NULL when no face resolves.
- `form` (function) `include/text_shape.h:149` `* form (spec/text_shape.md 8b). */ #define TSH_COVER_EMOJI 0x80000000u /* Splits [text,len) into maximal runs of one...`
- `tsh_shutdown` (function) `include/text_shape.h:160` `void tsh_shutdown(void);` -- Splits [text,len) into maximal runs of one face.

## include/textfield.h
Imported by: `fuzz/fuzz_textfield.c`, `gui/bui_window.h`, `src/textfield.c`, `tests/test_textfield.c`
- `tf_init` (function) `include/textfield.h:40` `void tf_init(tf_field *f);` -- size_t             cursor;     /* byte insertion position, 0..len size_t             anchor;     /* the other end of...
- `tf_free` (function) `include/textfield.h:41` `void tf_free(tf_field *f);`
- `tf_take` (function) `include/textfield.h:42` `void tf_take(tf_field *dst, tf_field *src);`
- `tf_clear` (function) `include/textfield.h:46` `void tf_clear(tf_field *f);`
- `tf_backspace` (function) `include/textfield.h:53` `void tf_backspace(tf_field *f);` -- /* Every function is NULL-safe. tf_init is for a field that owns nothing yet. void tf_init(tf_field *f); void...
- `tf_delete` (function) `include/textfield.h:54` `void tf_delete(tf_field *f);`
- `tf_move` (function) `include/textfield.h:57` `void tf_move(tf_field *f, long delta);` -- /* Replaces the whole content: caret at the end, no history. tf_status tf_set(tf_field *f, const char *s); void...
- `tf_step` (function) `include/textfield.h:58` `void tf_step(tf_field *f, long delta, int extend);`
- `tf_word` (function) `include/textfield.h:59` `void tf_word(tf_field *f, int dir, int extend);`
- `tf_edge` (function) `include/textfield.h:60` `void tf_edge(tf_field *f, int dir, int extend);`
- `tf_to` (function) `include/textfield.h:61` `void tf_to(tf_field *f, size_t pos, int extend);` -- /* Over the selection, or at the caret: one byte as it is, or pasted text (spec 2). tf_status tf_insert(tf_field *f...
- `tf_home` (function) `include/textfield.h:62` `void tf_home(tf_field *f);` -- /* Over the selection, or at the caret: one byte as it is, or pasted text (spec 2). tf_status tf_insert(tf_field *f...
- `tf_end` (function) `include/textfield.h:63` `void tf_end(tf_field *f);` -- tf_status tf_insert(tf_field *f, char c); tf_status tf_insert_text(tf_field *f, const char *s, size_t n); /* Deletes...
- `tf_select_all` (function) `include/textfield.h:64` `void tf_select_all(tf_field *f);`
- `tf_pick_word` (function) `include/textfield.h:65` `void tf_pick_word(tf_field *f, size_t pos);`
- `tf_selection` (function) `include/textfield.h:68` `int tf_selection(const tf_field *f, size_t *a, size_t *b);` -- void tf_delete(tf_field *f); /* The caret.
- `tf_undo` (function) `include/textfield.h:71` `int tf_undo(tf_field *f);` -- void tf_move(tf_field *f, long delta); void tf_step(tf_field *f, long delta, int extend); void tf_word(tf_field *f...
- `tf_redo` (function) `include/textfield.h:72` `int tf_redo(tf_field *f);`
- `tf_text` (function) `include/textfield.h:74` `const char *tf_text(const tf_field *f);`
- `tf_len` (function) `include/textfield.h:75` `size_t tf_len(const tf_field *f);` -- void tf_to(tf_field *f, size_t pos, int extend);         /* moved back to a character's start void tf_home(tf_field...
- `tf_cursor` (function) `include/textfield.h:76` `size_t tf_cursor(const tf_field *f);`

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
Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_url.c`, `gui/bui_window.h`, `include/form.h`, `include/js_dom.h`, `include/js_location.h`, `src/browser.c`, `src/freedom.c`, `src/js_location.c`, `src/link_nav.c`, `src/page_load.c`, `src/prefetch.c`, `src/prefs.c`, `src/render_doc.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `src/url.c`, `src/url_whatwg.c`, `src/webext_store.c`, `src/webfont_load.c`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_reflect.c`, `tests/test_tab.c`, `tests/test_url.c`
- `url_is_https` (function) `include/url.h:42` `int url_is_https(const char *s);` -- Nonzero iff s begins (case-insensitively) with "https://" and the host is * neither empty nor a leading '/'.
- `url_has_scheme` (function) `include/url.h:46` `int url_has_scheme(const char *s);` -- Nonzero iff s begins with "<scheme>:" per RFC 3986 * (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." ) ":").
- `url_authority_len` (function) `include/url.h:51` `size_t url_authority_len(const char *url);` -- Length of "https://host[:port]" within a validated absolute https URL: the index of the first '/', '?' or '#' after...
- `url_search_endpoint` (function) `include/url.h:117` `const char *url_search_endpoint(url_search_engine e);` -- URL_SE_BRAVE, URL_SE_STARTPAGE, URL_SE_GOOGLE, URL_SE_COUNT } url_search_engine; /* The search of text with engine...
- `url_search_engine_name` (function) `include/url.h:118` `const char *url_search_engine_name(url_search_engine e);`
- `url_search_engine_host` (function) `include/url.h:119` `const char *url_search_engine_host(url_search_engine e);`
- `URL_ERR_NOT_HTTPS` (function) `include/url.h:131` `* URL_ERR_NOT_HTTPS (out untouched);`
- `path` (function) `include/url.h:137` `* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);`
- `url_file_path` (function) `include/url.h:143` `const char *url_file_path(const char *s);` -- Returns the absolute filesystem path inside a "file:///path" URL (i.e. the "/path" part), or NULL when s is not a...
- `url` (function) `include/url.h:148` `* Every field ALIASES the input url (not owned, valid while url is alive);`
- `url_split` (function) `include/url.h:175` `* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const...`
- `password` (function) `include/url.h:181` `* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When...`
- `url_is_extension` (function) `include/url.h:205` `int url_is_extension(const char *s);` -- moz-extension://<id>/path (spec/ext_background.md): an extension page's own package.

## include/url_whatwg.h
Imported by: `fuzz/fuzz_url_whatwg.c`, `src/js_url.c`, `src/url_whatwg.c`, `tests/test_url_whatwg.c`
- `setter` (function) `include/url_whatwg.h:32` `* UW_ORIGIN has no setter (UW_ERR_INVALID). */ uw_status uw_set(uw_url *u, uw_part part, const char *value, size_t...`
- `uw_free` (function) `include/url_whatwg.h:36` `void uw_free(uw_url *u);` -- Applies one setter to the URL in `u`, replacing its components.

## include/utf8_step.h
Imported by: `gui/bui_field.c`, `gui/bui_settings.c`, `src/browser.c`, `src/settings_page.c`, `src/textfield.c`
- `u8_prev` (function) `include/utf8_step.h:21` `static inline size_t u8_prev(const char *s, size_t pos)` -- utf8_step (u8_) -- one caret step over UTF-8 text: every editable line of the browser (page fields, omnibox...
- `u8_next` (function) `include/utf8_step.h:29` `static inline size_t u8_next(const char *s, size_t len, size_t pos)` -- #define U8_MAX 4u   /* longest UTF-8 sequence static inline int u8_cont(char c) { return ((unsigned char)c & 0xC0u)...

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

## include/web_request.h
Depends on: `include/header_ops.h`
Imported by: `fuzz/fuzz_web_request.c`, `include/ext_host.h`, `src/web_request.c`, `tests/test_web_request.c`
- `wr_new` (function) `include/web_request.h:47` `wr_state *wr_new(void);`
- `wr_free` (function) `include/web_request.h:48` `void wr_free(wr_state *s);`
- `wr_set_ext` (function) `include/web_request.h:52` `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len);` -- Declares extension ext from its manifest: webRequest, webRequestBlocking and the host * permissions.
- `wr_may_block` (function) `include/web_request.h:55` `int wr_may_block(const wr_state *s, uint16_t ext);` -- Declares extension ext from its manifest: webRequest, webRequestBlocking and the host * permissions.
- `wr_message` (function) `include/web_request.h:59` `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len);` -- A message of ext's background.
- `wr_ext_gone` (function) `include/web_request.h:62` `void wr_ext_gone(wr_state *s, uint16_t ext);` -- A message of ext's background.
- `wr_question` (function) `include/web_request.h:66` `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask, int *blocking...` -- The message that asks ext about r, "w\t<ask>\t{...}", malloc'd; NULL when none of its * listeners wants it (or OOM)....
- `wr_answer_id` (function) `include/web_request.h:70` `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen);` -- The message that asks ext about r, "w\t<ask>\t{...}", malloc'd; NULL when none of its * listeners wants it (or OOM)....
- `url` (function) `include/web_request.h:73` `* goes to url (cap bytes);`
- `wr_answer_headers` (function) `include/web_request.h:80` `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block, size_t cap);` -- What an answer's header list ({"headers":[{"name","value"}]}) changes of lines, as a header_ops block: a header it...
- `wr_type_name` (function) `include/web_request.h:83` `const char *wr_type_name(int dest);` -- What an answer's header list ({"headers":[{"name","value"}]}) changes of lines, as a header_ops block: a header it...

## include/web_storage.h
Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_web_storage.c`, `gui/bui_window.h`, `src/js_dom.c`, `src/js_trusted.c`, `src/tab_internal.h`, `src/web_storage.c`, `tests/test_js_dom.c`, `tests/test_tab.c`, `tests/test_web_storage.c`
- `wst_new` (function) `include/web_storage.h:25` `wst_db *wst_new(void);` -- web_storage — in-MEMORY localStorage for trusted hosts (owner decision: nothing persists to disk).
- `wst_free` (function) `include/web_storage.h:28` `void wst_free(wst_db *db);` -- before it may touch the database.
- `wst_encode` (function) `include/web_storage.h:33` `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);` -- Snapshot of origin's pairs ([n:u32]([klen:u32][key][vlen:u32][val])*, little-endian) into an owned *out of *len bytes.
- `wst_decode_check` (function) `include/web_storage.h:37` `int wst_decode_check(const char *blob, size_t len);` -- Pure validation of a snapshot: 0 when it is complete and well-formed (counts and * lengths fit, total <= WST_QUOTA...
- `wst_replace` (function) `include/web_storage.h:42` `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);` -- Replaces origin's contents with the snapshot after wst_decode_check.
- `full` (function) `include/web_storage.h:45` `* validating it in full (wst_decode_check). Returns 0, or -1 when invalid (fn is then * never called). The one...`
- `wst_origin_bytes` (function) `include/web_storage.h:59` `size_t wst_origin_bytes(const wst_db *db, const char *origin);` -- Builds a snapshot from n pairs into an owned *out.


Next: [API_p12.md](API_p12.md)
