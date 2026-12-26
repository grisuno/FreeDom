# API (page 16 of 32)
Previous: [API_p15.md](API_p15.md)

## src/clip_shape.c
Depends on: `include/clip_shape.h`, `include/css_box.h`, `include/css_length.h`
- `blank` (function) `src/clip_shape.c:12` `static int blank(char c)`
- `token` (function) `src/clip_shape.c:16` `static int token(const char **p, const char *e, char *out, size_t cap)` -- The next token of [*p, e): up to a blank or comma outside parentheses, lowercased.
- `length` (function) `src/clip_shape.c:32` `static int length(const char *t, csh_len *out)`
- `radius` (function) `src/clip_shape.c:47` `static int radius(const char *t, csh_side *side, csh_len *r)`
- `place` (function) `src/clip_shape.c:55` `static int place(const char *t, csh_len *out)` -- if (cl_resolve_lp(t, &c, &v) != CL_OK || !isfinite(v.px) || !isfinite(v.pct)) return 0; out->px = fmax(-COORD_MAX...
- `position` (function) `src/clip_shape.c:65` `static int position(const char **p, const char *e, csh_shape *s)` -- return length(t, r) && r->px >= 0.0 && r->frac >= 0.0; } /* One word of a <position>. axis: 0 x, 1 y, 2 either; -1...
- `round_shape` (function) `src/clip_shape.c:97` `static int round_shape(const char *p, const char *e, csh_shape *s)`
- `polygon` (function) `src/clip_shape.c:112` `static int polygon(const char *p, const char *e, csh_shape *s)`
- `four` (function) `src/clip_shape.c:134` `static int four(const char *p, const char *e, int positive, csh_len out[4])` -- p = q + 1; } for (;;) { if (s->n == CSH_MAX_PTS) return 0; if (!token(&p, e, t, sizeof t) || !length(t...
- `from_far` (function) `src/clip_shape.c:149` `static csh_len from_far(csh_len v)`
- `four_exact` (function) `src/clip_shape.c:152` `static int four_exact(const char *p, const char *e, int edges, csh_len v[4])` -- int n = 0; while (token(&p, e, t, sizeof t)) { if (n == 4 || !length(t, &v[n]) || (positive && (v[n].px < 0.0 ||...
- `rectangle` (function) `src/clip_shape.c:164` `static int rectangle(const char *p, const char *e, char kind, csh_shape *s)` -- /* The four values of rect() (`auto` is the box's own edge) or xywh(). static int four_exact(const char *p, const...
- `csh_parse` (function) `src/clip_shape.c:201` `int csh_parse(const char *text, csh_shape *out)`
- `used` (function) `src/clip_shape.c:229` `static double used(csh_len v, double basis)`
- `side` (function) `src/clip_shape.c:231` `static double side(csh_side s, double at, double size)`
- `csh_resolve` (function) `src/clip_shape.c:236` `void csh_resolve(const csh_shape *s, double w, double h, csh_path *out)`
- `csh_holds` (function) `src/clip_shape.c:279` `int csh_holds(const csh_path *p, double x, double y)`
- `csh_text_holds` (function) `src/clip_shape.c:306` `int csh_text_holds(const char *text, double w, double h, double x, double y)`

## src/compositor.c
Depends on: `include/compositor.h`, `include/css.h`
- `cx_forms_stacking_context` (function) `src/compositor.c:19` `int cx_forms_stacking_context(const cx_style *s)`
- `cx_box_layer` (function) `src/compositor.c:37` `cx_layer cx_box_layer(const cx_style *s)`
- `eff_z` (function) `src/compositor.c:53` `static int eff_z(const cx_item *it)` -- Not a stacking context: a positioned box with z:auto still paints in the * positioned/zero layer (CSS 2.1 App E...
- `cx_item_compare` (function) `src/compositor.c:57` `int cx_item_compare(const cx_item *a, const cx_item *b)`
- `insertion` (function) `src/compositor.c:72` `* falls back to insertion (correct, only slower). */
#define CX_RUN 16u
#define CX_BUF 1024u

sta...`
- `cx_sort` (function) `src/compositor.c:88` `void cx_sort(cx_item *items, size_t n)`
- `cx_ink_reach` (function) `src/compositor.c:106` `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset)`
- `cx_span_visible` (function) `src/compositor.c:123` `int cx_span_visible(double top, double h, double reach, double view_top, double view_h)`

## src/cookie.c
Depends on: `include/cookie.h`, `include/request_policy.h`
- `lower` (function) `src/cookie.c:11` `static char lower(char c)`
- `ieq` (function) `src/cookie.c:13` `static int ieq(ck_str a, const char *b, size_t n)`
- `starts` (function) `src/cookie.c:20` `static int starts(ck_str a, const char *lit, size_t n)`
- `seq` (function) `src/cookie.c:22` `static int seq(ck_str a, ck_str b)`
- `trim` (function) `src/cookie.c:24` `static ck_str trim(ck_str s)`
- `clean` (function) `src/cookie.c:30` `static int clean(ck_str s)`
- `domain_match` (function) `src/cookie.c:39` `static int domain_match(const char *host, ck_str domain)` -- while (s.n > 0 && (s.p[0] == ' ' || s.p[0] == '\t')) { ++s.p; --s.n; } while (s.n > 0 && (s.p[s.n - 1] == ' ' ||...
- `is_ip` (function) `src/cookie.c:45` `static int is_ip(const char *host)`
- `public_suffix` (function) `src/cookie.c:51` `static int public_suffix(ck_str d)` -- /* host is domain, or below it on a label boundary. static int domain_match(const char *host, ck_str domain) {...
- `default_path` (function) `src/cookie.c:59` `static ck_str default_path(const char *path)`
- `ck_make` (function) `src/cookie.c:68` `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int htt...`
- `from_set` (function) `src/cookie.c:93` `static int from_set(const char *set, const char *host, const char *path, long long now, int respo...`
- `ck_from_script` (function) `src/cookie.c:145` `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie ...`
- `ck_from_response` (function) `src/cookie.c:149` `int ck_from_response(const char *set, const char *host, const char *path, long long now, ck_cooki...`
- `ck_parse_line` (function) `src/cookie.c:153` `int ck_parse_line(const char *line, ck_cookie *out)`
- `ck_line` (function) `src/cookie.c:184` `size_t ck_line(const ck_cookie *c, char *out, size_t cap)`
- `ck_applies` (function) `src/cookie.c:196` `int ck_applies(const ck_cookie *c, const char *host, const char *path)`
- `ck_expired` (function) `src/cookie.c:206` `int ck_expired(const ck_cookie *c, long long now)`
- `ck_same` (function) `src/cookie.c:208` `int ck_same(const ck_cookie *a, const ck_cookie *b)`
- `ck_shadowed` (function) `src/cookie.c:212` `int ck_shadowed(const ck_cookie *c, const ck_cookie *old)`
- `delimiter` (function) `src/cookie.c:216` `static int delimiter(char c)`
- `digits` (function) `src/cookie.c:222` `static int digits(ck_str t, size_t lo, size_t hi, size_t *used)` -- int ck_same(const ck_cookie *a, const ck_cookie *b) { return seq(a->name, b->name) && ieq(a->domain, b->domain.p...
- `hms` (function) `src/cookie.c:231` `static int hms(ck_str t, int *h, int *m, int *s)`
- `days_from_civil` (function) `src/cookie.c:248` `static long long days_from_civil(long long y, int m, int d)`
- `ck_date` (function) `src/cookie.c:255` `long long ck_date(const char *s, size_t n)`
- `ck_document` (function) `src/cookie.c:283` `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long lo...`
- `ck_clears` (function) `src/cookie.c:312` `unsigned ck_clears(const char *headers)`

## src/cookie_jar.c
Depends on: `include/cookie_jar.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`
- `cj_share_lock` (function) `src/cookie_jar.c:40` `static void cj_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
- `cj_share_unlock` (function) `src/cookie_jar.c:46` `static void cj_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
- `cj_url_parts` (function) `src/cookie_jar.c:53` `int cj_url_parts(const char *url, char *host, size_t hostsz,
                            char *pa...` -- Extracts host + path from a validated https url into caller buffers (path defaults * to "/").
- `cj_site` (function) `src/cookie_jar.c:69` `void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX])` -- url_parts p; if (url_split(url, &p) != URL_OK || p.hostname_len == 0 || p.hostname_len >= hostsz) return -1...
- `share_new` (function) `src/cookie_jar.c:78` `static CURLSH *share_new(void)`
- `marks_drop` (function) `src/cookie_jar.c:90` `static void marks_drop(cj_jar *j)`
- `jar_slot` (function) `src/cookie_jar.c:98` `static cj_jar *jar_slot(void)` -- curl_share_setopt(sh, CURLSHOPT_SHARE, CURL_LOCK_DATA_DNS); curl_share_setopt(sh, CURLSHOPT_LOCKFUNC...
- `jar_of` (function) `src/cookie_jar.c:113` `static cj_jar *jar_of(const char *site)` -- if (cj_jars_n < CJ_JARS_MAX) return &cj_jars[cj_jars_n]; cj_jar *old = NULL; for (size_t tries = 0; tries < 8...
- `jar_attach` (function) `src/cookie_jar.c:127` `static int jar_attach(CURL *h, const char *site)` -- static cj_jar *jar_of(const char *site) { for (size_t i = 0; i < cj_jars_n; ++i) if (strcmp(cj_jars[i].site, site)...
- `mark_key` (function) `src/cookie_jar.c:136` `static int mark_key(const ck_cookie *c, char *out, size_t cap)` -- memcpy(j->site, site, strlen(site) + 1); return j; } /* Attached under the lock: a jar in use is never dropped....
- `mark_find` (function) `src/cookie_jar.c:145` `static jar_mark *mark_find(cj_jar *j, const char *key)`
- `mark_of` (function) `src/cookie_jar.c:150` `static ck_samesite mark_of(const char *site, const ck_cookie *c)`
- `mark_set` (function) `src/cookie_jar.c:161` `static void mark_set(const char *site, const ck_cookie *c)`
- `jar_open` (function) `src/cookie_jar.c:180` `static CURL *jar_open(const char *site)`
- `jar_lines` (function) `src/cookie_jar.c:188` `static char **jar_lines(const char *site, size_t *n)`
- `lines_free` (function) `src/cookie_jar.c:204` `static void lines_free(char **v, size_t n)`
- `jar_put` (function) `src/cookie_jar.c:209` `static int jar_put(const char *site, const char *line)`
- `sf_cookie_store` (function) `src/cookie_jar.c:217` `int sf_cookie_store(const char *line)`
- `jar_lines_for` (function) `src/cookie_jar.c:227` `static char **jar_lines_for(const char *site, ck_samesite may, size_t *n, int *held)` -- curl_easy_cleanup(h); return rc == CURLE_OK ?
- `cj_may_send` (function) `src/cookie_jar.c:242` `ck_samesite cj_may_send(const char *url, const char *top, const char *asker, const char *nav_from...`
- `cj_attach` (function) `src/cookie_jar.c:256` `int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may)`
- `cj_take` (function) `src/cookie_jar.c:269` `void cj_take(const char *jar, const char *url, const char *set_cookies, int how)`
- `cj_forget` (function) `src/cookie_jar.c:282` `void cj_forget(const char *jar, const char *url)` -- void cj_take(const char *jar, const char *url, const char *set_cookies, int how) { char host[256], path[2048]...
- `cj_cookies` (function) `src/cookie_jar.c:299` `char *cj_cookies(const char *site, const char *url, int http_only, ck_samesite may)`
- `sf_cookie_sent_for` (function) `src/cookie_jar.c:309` `size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz)`
- `sf_document_cookie` (function) `src/cookie_jar.c:323` `char *sf_document_cookie(const char *url, const char *top, const char *set)`

## src/csp.c
Depends on: `include/csp.h`, `src/csp_internal.h`
- `sources_ok` (function) `src/csp.c:8` `static int sources_ok(span list)`
- `policy_ok` (function) `src/csp.c:19` `static int policy_ok(span policy)`
- `csp_inline_attr_ok` (function) `src/csp.c:25` `int csp_inline_attr_ok(const char *list, size_t n)`
- `csp_headers_inline_attr_ok` (function) `src/csp.c:33` `int csp_headers_inline_attr_ok(const char *lines)`

## src/csp_internal.h
Imported by: `src/csp.c`, `src/csp_match.c`, `src/frame_policy.c`, `src/sri.c`
- `is_ws` (function) `src/csp_internal.h:10` `static inline int is_ws(char c)`
- `lower` (function) `src/csp_internal.h:12` `static inline char lower(char c)`
- `starts` (function) `src/csp_internal.h:14` `static inline int starts(span s, const char *lit)`
- `is` (function) `src/csp_internal.h:22` `static inline int is(span s, const char *lit)`
- `next_part` (function) `src/csp_internal.h:25` `static inline int next_part(span *rest, char sep, span *out)` -- static inline char lower(char c) { return (c >= 'A' && c <= 'Z') ?
- `next_token` (function) `src/csp_internal.h:35` `static inline int next_token(span *rest, span *out)`
- `find_directive` (function) `src/csp_internal.h:44` `static inline int find_directive(span policy, const char *const *names, span *out)` -- if (e == NULL) { rest->p = NULL; rest->n = 0; } else { rest->n -= out->n + 1; rest->p = e + 1; } return 1; } static...

## src/csp_match.c
Depends on: `include/csp_match.h`, `include/sri.h`, `src/csp_internal.h`
- `same_ci` (function) `src/csp_match.c:23` `static int same_ci(span a, span b)`
- `find_char` (function) `src/csp_match.c:30` `static size_t find_char(span s, char c)`
- `cut` (function) `src/csp_match.c:36` `static span cut(span s, size_t from, size_t to)`
- `split_host` (function) `src/csp_match.c:39` `static void split_host(span a, span *host, span *port)` -- for (size_t i = 0; i < a.n; ++i) if (lower(a.p[i]) != lower(b.p[i])) return 0; return 1; } static size_t...
- `split_url` (function) `src/csp_match.c:46` `static int split_url(const char *u, url_parts *o)`
- `scheme_ok` (function) `src/csp_match.c:69` `static int scheme_ok(span want, span have)` -- s = cut(s, 2, s.n); size_t end = 0; while (end < s.n && s.p[end] != '/' && s.p[end] != '?' && s.p[end] != '#')...
- `default_port` (function) `src/csp_match.c:76` `static const char *default_port(span scheme)`
- `port_ok` (function) `src/csp_match.c:80` `static int port_ok(span want, const url_parts *u)`
- `host_ok` (function) `src/csp_match.c:87` `static int host_ok(span want, span have)`
- `hex` (function) `src/csp_match.c:96` `static int hex(char c)`
- `path_byte` (function) `src/csp_match.c:99` `static int path_byte(span s, size_t *i)` -- } static int host_ok(span want, span have) { if (have.n == 0) return 0; if (want.n > 1 && want.p[0] == '*' &&...
- `path_ok` (function) `src/csp_match.c:108` `static int path_ok(span want, span have)`
- `self_ok` (function) `src/csp_match.c:116` `static int self_ok(const url_parts *self, const url_parts *u)`
- `source_ok` (function) `src/csp_match.c:123` `static int source_ok(span t, const url_parts *u, const url_parts *self, int redirected)`
- `nonce_ok` (function) `src/csp_match.c:139` `static int nonce_ok(span t, const cspm_asker *who)` -- if (is(t, "*")) return u->host.n > 0 ? is(u->scheme, "http") || is(u->scheme, "https") || is(u->scheme, "ws") ||...
- `is_hash` (function) `src/csp_match.c:145` `static int is_hash(span t)`
- `hash_ok` (function) `src/csp_match.c:147` `static int hash_ok(span t, const char *s, size_t n)`
- `every_policy` (function) `src/csp_match.c:154` `static int every_policy(const char *list, const char *const *chain, judge_fn judge, const void *ctx)` -- static const size_t H = sizeof "'nonce-" - 1; size_t n = who != NULL && who->nonce != NULL ? strlen(who->nonce) : 0...
- `has_token` (function) `src/csp_match.c:163` `static int has_token(span sources, const char *want)`
- `judge_url` (function) `src/csp_match.c:172` `static int judge_url(span sources, const void *vask)`
- `cspm_url_ok` (function) `src/csp_match.c:187` `int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_aske...`
- `judge_inline` (function) `src/csp_match.c:198` `static int judge_inline(span sources, const void *vask)`
- `cspm_inline_ok` (function) `src/csp_match.c:214` `int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who)`
- `judge_eval` (function) `src/csp_match.c:220` `static int judge_eval(span sources, const void *wasm)`
- `cspm_eval_ok` (function) `src/csp_match.c:224` `int cspm_eval_ok(const char *list)`
- `cspm_wasm_ok` (function) `src/csp_match.c:225` `int cspm_wasm_ok(const char *list)`
- `judge_never` (function) `src/csp_match.c:229` `static int judge_never(span sources, const void *ctx)`
- `cspm_has_ancestors` (function) `src/csp_match.c:231` `int cspm_has_ancestors(const char *list)`
- `cspm_ancestor_ok` (function) `src/csp_match.c:233` `int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self)`
- `cspm_directive` (function) `src/csp_match.c:240` `const char *cspm_directive(cspm_kind k)`
- `cspm_from_headers` (function) `src/csp_match.c:242` `char *cspm_from_headers(const char *lines, int *bad)`

## src/css.c
Depends on: `src/css_internal.h`
- `parse_num` (function) `src/css.c:18` `int parse_num(const char *s, double *out, const char **endp)` -- Parses a leading non-negative number (digits + optional fraction).
- `parse_color` (function) `src/css.c:29` `static int parse_color(const char *v)` -- Delegates to the canonical CSS <number> grammar so a number means the same thing here as in a length, a colour...
- `interp_color` (function) `src/css.c:33` `int interp_color(const char *v)`
- `css_wide_keyword` (function) `src/css.c:46` `int css_wide_keyword(const char *v)`
- `bg_alpha_of` (function) `src/css.c:58` `int bg_alpha_of(const char *v)` -- Alpha (4th) component of the first rgba()/hsla() call inside v, as a percent 0..100; CSS_LEN_UNSET when there is none.
- `interp_bg` (function) `src/css.c:62` `int interp_bg(const char *v)`
- `expand_bg_image` (function) `src/css.c:70` `int expand_bg_image(const char *val, css_decl *dst, int cap,
                           char (*ur...`
- `expand_background` (function) `src/css.c:75` `int expand_background(const char *val, css_decl *dst, int cap,
                             char ...`
- `emit_len` (function) `src/css.c:80` `int emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_aut...`
- `expand_box4` (function) `src/css.c:85` `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,
                   ...`
- `expand_box2` (function) `src/css.c:90` `int expand_box2(const char *val, int slot_start, int slot_end,
                       int allow_a...`
- `interp_len` (function) `src/css.c:95` `int interp_len(const char *v, int allow_auto, int *out)`
- `interp_lp` (function) `src/css.c:99` `int interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, int...`
- `lp_can_be_nonneg` (function) `src/css.c:104` `int lp_can_be_nonneg(int px_val, int pct_pm)`
- `next_ws_token` (function) `src/css.c:108` `int next_ws_token(const char **p, char *tok, size_t cap)`
- `interp_align` (function) `src/css.c:112` `int interp_align(const char *v)`
- `interp_fontsize_ex` (function) `src/css.c:116` `int interp_fontsize_ex(const char *v, int *abs_out)`
- `interp_lineheight` (function) `src/css.c:119` `int interp_lineheight(const char *v)`
- `interp_weight` (function) `src/css.c:123` `int interp_weight(const char *v)`
- `interp_style` (function) `src/css.c:127` `int interp_style(const char *v)`
- `interp_textdeco` (function) `src/css.c:131` `int interp_textdeco(const char *v)`
- `interp_display` (function) `src/css.c:135` `int interp_display(const char *v)`
- `interp_gap` (function) `src/css.c:139` `int interp_gap(const char *v)`
- `interp_justify` (function) `src/css.c:143` `int interp_justify(const char *v)`
- `expand_grid_template_cols` (function) `src/css.c:147` `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
- `interp_fontfamily` (function) `src/css.c:153` `int interp_fontfamily(const char *v)` -- Text-presentation family lives in css_text.c (single owner).
- `interp_texttransform` (function) `src/css.c:154` `int interp_texttransform(const char *v)`
- `interp_opacity` (function) `src/css.c:155` `int interp_opacity(const char *v)`
- `expand_valign` (function) `src/css.c:156` `int expand_valign(const char *val, css_decl *dst, int cap)`
- `interp_whitespace` (function) `src/css.c:157` `int interp_whitespace(const char *v)`
- `interp_tabsize` (function) `src/css.c:158` `int interp_tabsize(const char *v)`
- `interp_textdeco_style` (function) `src/css.c:159` `int interp_textdeco_style(const char *v)`
- `interp_textdeco_thickness` (function) `src/css.c:160` `int interp_textdeco_thickness(const char *v)`
- `interp_aspect_ratio` (function) `src/css.c:161` `int interp_aspect_ratio(const char *v, int *num, int *den)`
- `interp_direction` (function) `src/css.c:162` `int interp_direction(const char *v)`
- `interp_liststyle` (function) `src/css.c:163` `int interp_liststyle(const char *v)`
- `emit_spacing` (function) `src/css.c:164` `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
- `expand_shadow` (function) `src/css.c:165` `int expand_shadow(const char *val, css_decl *dst, int cap)`
- `interp_position` (function) `src/css.c:169` `int interp_position(const char *v)`
- `interp_boxsizing` (function) `src/css.c:178` `int interp_boxsizing(const char *v)`
- `interp_float` (function) `src/css.c:184` `int interp_float(const char *v)`
- `interp_clear` (function) `src/css.c:191` `int interp_clear(const char *v)`
- `interp_visibility` (function) `src/css.c:201` `int interp_visibility(const char *v)`
- `interp_overflow` (function) `src/css.c:208` `int interp_overflow(const char *v)`
- `interp_cursor` (function) `src/css.c:240` `int interp_cursor(const char *v)`
- `interp_text_overflow` (function) `src/css.c:272` `int interp_text_overflow(const char *v)`
- `interp_word_break` (function) `src/css.c:278` `int interp_word_break(const char *v)`
- `interp_overflow_wrap` (function) `src/css.c:286` `int interp_overflow_wrap(const char *v)`
- `interp_border_collapse` (function) `src/css.c:294` `int interp_border_collapse(const char *v)` -- if (csel_ci_eq(v, "break-all"))  return CSS_WB_BREAK;       /* greedy mid-line break if (csel_ci_eq(v...
- `number` (function) `src/css.c:303` `* number (no unit) as px (common in shorthand context like "10 5"). */
int interp_border_spacing(...`
- `interp_empty_cells` (function) `src/css.c:328` `int interp_empty_cells(const char *v)` -- if (interp_len(tok, 0, &px) && px >= 0) { if (px > CSS_BORDER_SPACING_MAX) px = CSS_BORDER_SPACING_MAX; return px; }...
- `interp_caption_side` (function) `src/css.c:335` `int interp_caption_side(const char *v)` -- px = css_round_clamp(num, 0, CSS_BORDER_SPACING_MAX); return px; } return -1; } /* empty-cells: show/hide. -1...
- `interp_table_layout` (function) `src/css.c:342` `int interp_table_layout(const char *v)` -- int interp_empty_cells(const char *v) { if (csel_ci_eq(v, "show")) return CSS_EC_SHOW; if (csel_ci_eq(v, "hide"))...
- `interp_font_variant` (function) `src/css.c:351` `int interp_font_variant(const char *v)` -- font-variant / font-variant-caps: only the capitals are drawn.
- `interp_hyphens` (function) `src/css.c:379` `int interp_hyphens(const char *v)` -- if (csel_ci_eq(tok, "small-caps") || csel_ci_eq(tok, "petite-caps")) { out = CSS_FV_SMALL_CAPS; continue; } if...
- `interp_user_select` (function) `src/css.c:387` `int interp_user_select(const char *v)` -- if (out < 0) out = CSS_FV_NORMAL; } return out; } /* hyphens: none/manual/auto. -1 unknown. int interp_hyphens(const...
- `interp_caret_color` (function) `src/css.c:396` `int interp_caret_color(const char *v)` -- if (csel_ci_eq(v, "auto"))   return CSS_HY_AUTO; return -1; } /* user-select: none/text/all/auto. -1 unknown. int...
- `interp_appearance` (function) `src/css.c:408` `int interp_appearance(const char *v)` -- appearance (CSS Basic UI 4 section 6.1).
- `interp_pointer_events` (function) `src/css.c:426` `int interp_pointer_events(const char *v)` -- pointer-events.
- `interp_bg_repeat` (function) `src/css.c:438` `static int interp_bg_repeat(const char *v)` -- of them means "this element is a target" -- the same answer as `auto`.
- `interp_bg_repeat2` (function) `src/css.c:449` `int interp_bg_repeat2(const char *v)` -- Two-value background-repeat (CSS Backgrounds 3 3.4): `repeat no-repeat` is * repeat-x, `no-repeat repeat` is...
- `layer` (function) `src/css.c:470` `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling
 * and a later ...`
- `expand_background_layer` (function) `src/css.c:479` `int expand_background_layer(const char *val, css_decl *dst, int cap)`
- `expand_mask_geometry` (function) `src/css.c:549` `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)`
- `emit_mask_image` (function) `src/css.c:568` `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,
                  ...` -- mask / mask-image with a url(): the URL into the image pool (gated downstream like a background-image; a data: SVG...
- `interp_bg_size` (function) `src/css.c:587` `int interp_bg_size(const char *v)` -- dst[n].prop = P_MASK_URL; dst[n].ival = -1; if (has && urltab != NULL && *nurl < urlcap) { memcpy(urltab[*nurl], u...
- `interp_bg_clip` (function) `src/css.c:594` `int interp_bg_clip(const char *v)` -- +n; if (strcmp(prop, "mask") == 0 && !css_wide_keyword(val)) n += css_remap_layer(dst + n...
- `interp_bg_origin` (function) `src/css.c:602` `int interp_bg_origin(const char *v)` -- if (csel_ci_eq(v, "auto"))    return CSS_BGS_AUTO; if (csel_ci_eq(v, "cover"))   return CSS_BGS_COVER; if...
- `interp_bg_attachment` (function) `src/css.c:609` `int interp_bg_attachment(const char *v)` -- if (csel_ci_eq(v, "border-box"))   return CSS_BGC_BORDER_BOX; if (csel_ci_eq(v, "padding-box"))  return...
- `interp_isolation` (function) `src/css.c:616` `int interp_isolation(const char *v)` -- int interp_bg_origin(const char *v) { if (csel_ci_eq(v, "padding-box"))  return CSS_BGO_PADDING_BOX; if...
- `interp_contain` (function) `src/css.c:622` `int interp_contain(const char *v)` -- /* background-attachment: scroll/fixed/local. -1 unknown. int interp_bg_attachment(const char *v) { if...
- `interp_content_visibility` (function) `src/css.c:643` `int interp_content_visibility(const char *v)` -- while (*p == ' ' || *p == '\t') ++p; if (*p == '\0') break; char tok[CSS_VAL_TOK_MAX]; size_t k = 0; while (*p !=...
- `interp_image_rendering` (function) `src/css.c:650` `int interp_image_rendering(const char *v)` -- else if (csel_ci_eq(tok, "layout")) mask |= CSS_CONTAIN_LAYOUT; else if (csel_ci_eq(tok, "style"))  mask |=...
- `interp_color_scheme` (function) `src/css.c:658` `int interp_color_scheme(const char *v)` -- color-scheme: normal, or a list naming light, dark or both (Color Adjust 1 2.2); `only` and * unknown schemes add...
- `interp_accent_color` (function) `src/css.c:671` `int interp_accent_color(const char *v)` -- unknown schemes add nothing. -1 when the list names neither. int interp_color_scheme(const char *v) { if...
- `interp_print_color_adjust` (function) `src/css.c:676` `int interp_print_color_adjust(const char *v)` -- while (*p == ' ' || *p == '\t') ++p; size_t n = strcspn(p, " \t"); if (n == 5 && csel_span_eq(p, "light", 5, 1))...
- `interp_forced_color_adjust` (function) `src/css.c:682` `int interp_forced_color_adjust(const char *v)` -- return light && dark ?
- `interp_mix_blend_mode` (function) `src/css.c:689` `int interp_mix_blend_mode(const char *v)` -- /* print-color-adjust: economy/exact. -1 unknown. int interp_print_color_adjust(const char *v) { if (csel_ci_eq(v...
- `interp_object_pos` (function) `src/css.c:712` `int interp_object_pos(const char *v)` -- object-position: <position> restricted to keywords and percentages (a length would need the free space at paint...
- `interp_object_fit` (function) `src/css.c:754` `int interp_object_fit(const char *v)`
- `interp_list_style_pos` (function) `src/css.c:763` `int interp_list_style_pos(const char *v)` -- y = swap ? pm[0] : pm[1]; } return CSS_OBJPOS_PACK(x, y); } int interp_object_fit(const char *v) { if (csel_ci_eq(v...
- `interp_font_kerning` (function) `src/css.c:769` `int interp_font_kerning(const char *v)` -- if (csel_ci_eq(v, "fill"))        return CSS_OFI_FILL; if (csel_ci_eq(v, "contain"))     return CSS_OFI_CONTAIN; if...
- `interp_text_rendering` (function) `src/css.c:776` `int interp_text_rendering(const char *v)` -- /* list-style-position: inside/outside. -1 unknown. int interp_list_style_pos(const char *v) { if (csel_ci_eq(v...
- `interp_font_stretch` (function) `src/css.c:784` `int interp_font_stretch(const char *v)` -- if (csel_ci_eq(v, "auto"))   return CSS_FK_AUTO; if (csel_ci_eq(v, "normal")) return CSS_FK_NORMAL; if...
- `interp_resize` (function) `src/css.c:797` `int interp_resize(const char *v)` -- /* font-stretch: normal/condensed/expanded/etc. -1 unknown. int interp_font_stretch(const char *v) { if...
- `interp_scroll_behavior` (function) `src/css.c:805` `int interp_scroll_behavior(const char *v)` -- if (csel_ci_eq(v, "semi-expanded"))      return CSS_FS_SEMI_EXPANDED; if (csel_ci_eq(v, "extra-expanded"))...
- `interp_overscroll_behavior` (function) `src/css.c:827` `int interp_overscroll_behavior(const char *v)` -- all, so every one of them behaves exactly like the default -- the same answer as `auto`.
- `interp_backface_visibility` (function) `src/css.c:834` `int interp_backface_visibility(const char *v)` -- if (csel_ci_eq(v, "pan-x") || csel_ci_eq(v, "pan-y") || csel_ci_eq(v, "pan-left") || csel_ci_eq(v, "pan-right") ||...
- `interp_border_style` (function) `src/css.c:857` `int interp_border_style(const char *v)`
- `sheet_viewport` (function) `src/css.c:1006` `void sheet_viewport(const css_sheet *sheet, double *w, double *h)`
- `interpret_decls` (function) `src/css.c:1017` `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                      ...` -- Splits a ';'-separated declaration block into dst (up to cap).
- `sheet_pools_reserve` (function) `src/css.c:1075` `static void sheet_pools_reserve(css_sheet *sh)`
- `push_sel` (function) `src/css.c:1081` `static int push_sel(css_sheet *sh, css_sel *sel)` -- while (nc - n < CSS_POOL_HEADROOM && nc < hard_cap) nc *= 2; if (nc > hard_cap) nc = hard_cap; char...
- `push_selectors` (function) `src/css.c:1104` `static void push_selectors(css_sheet *sh, const char *s, size_t ss, size_t se)` -- Appends every supported selector of the list s[ss,se), however long: a reset names some seventy * types and the last...
- `add_rule` (function) `src/css.c:1127` `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     siz...` -- if (!csel_parse(alts[k].text, 0, strlen(alts[k].text), &sel)) continue; sel.spec = alts[k].spec; if (!push_sel(sh...
- `add_rule_block` (function) `src/css.c:1137` `static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log)` -- static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log); /* Adds a rule...
- `skip_at_rule` (function) `src/css.c:1223` `static size_t skip_at_rule(const char *s, size_t i, size_t n)` -- Skips an @-rule starting at s[i] ('@'): to the terminating ';' or past a * brace-balanced block.
- `block_end` (function) `src/css.c:1239` `static size_t block_end(const char *s, size_t open, size_t n)` -- Index just past the '}' that closes the block whose '{' is at s[open]. n if * unbalanced.
- `at_is_media` (function) `src/css.c:1261` `static int at_is_media(const char *s, size_t i, size_t n)` -- A media query list s[a,b), evaluated by the Media Queries 4 module against the render width (the only real datum...
- `at_keyword` (function) `src/css.c:1272` `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)` -- True when s[i] ('@') begins the at-keyword kw (lowercase, without '@') followed * by a delimiter.
- `supports_decl_ok` (function) `src/css.c:1302` `static int supports_decl_ok(void *ctx, const char *prop, const char *val)`
- `csel_substr` (function) `src/css.c:1312` `return known && csel_substr(val, "var(", 1);`
- `supports_selector_ok` (function) `src/css.c:1315` `static int supports_selector_ok(void *ctx, const char *sel)`
- `supports_matches` (function) `src/css.c:1324` `static int supports_matches(const char *s, size_t a, size_t b)`
- `cq_register` (function) `src/css.c:1377` `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)` -- Records an @container prelude under the condition the parser is inside and returns * its 1-based id, or 0 when it...
- `cq_holds` (function) `src/css.c:1399` `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)` -- Every @container condition from id outward holds for an element whose ancestor containers are `scope`.
- `layer_register` (function) `src/css.c:1413` `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,
                     ...` -- Registers the layer name s[a,b) (trimmed; empty = anonymous) nested under the sheet's current layer, and returns its...
- `collect_custom_props_scoped` (function) `src/css.c:1452` `void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                       ...` -- Structure-aware custom-property collection (see the block comment above cvr_collect_decls): walks s[start,end) with...
- `parse_block` (function) `src/css.c:1534` `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        ...` -- Parses rules in s[start,end).

## src/css_atrule.c
Depends on: `include/css.h`, `include/css_atrule.h`, `include/css_select.h`
- `skip_ws` (function) `src/css_atrule.c:18` `static size_t skip_ws(const char *s, size_t i, size_t b)`
- `keyword_at` (function) `src/css_atrule.c:24` `static int keyword_at(const char *s, size_t i, size_t b, const char *kw)` -- Scratch size for one declaration or selector handed to the caller.
- `close_paren` (function) `src/css_atrule.c:34` `static size_t close_paren(const char *s, size_t open, size_t b)` -- Index of the ')' matching the '(' at s[open], or b when unbalanced.
- `copy_trimmed` (function) `src/css_atrule.c:55` `static int copy_trimmed(const char *s, size_t a, size_t b, char *dst, size_t cap, int lower)` -- Copies s[a,b) trimmed into dst (cap bytes, NUL-terminated); 0 if it does not fit * or is empty. lower != 0...
- `eval_declaration` (function) `src/css_atrule.c:69` `static int eval_declaration(const char *s, size_t a, size_t b, const car_ops *ops, int *ok)` -- True when s[a,b) (inside a pair of parens) is a declaration `prop: value` * rather than a nested condition.
- `eval_in_parens` (function) `src/css_atrule.c:86` `static int eval_in_parens(const char *s, size_t *i, size_t b, const car_ops *ops,
               ...` -- while (i < b && (csel_ident_ch(s[i]) || s[i] == '-')) ++i; if (i == n0) { *ok = 0; return 0; } size_t n1 = i; i =...
- `eval_condition` (function) `src/css_atrule.c:115` `static int eval_condition(const char *s, size_t a, size_t b, const car_ops *ops,
                ...`
- `car_supports` (function) `src/css_atrule.c:142` `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)`
- `car_layer_rank` (function) `src/css_atrule.c:149` `int car_layer_rank(car_layers *L, const char *name, size_t len)`
- `css_defang_origin` (function) `src/css_atrule.c:172` `size_t css_defang_origin(char *s, size_t n)`
- `car_effective_spec` (function) `src/css_atrule.c:183` `int car_effective_spec(int spec, int layer, int important)`

## src/css_bg_layers.c
Depends on: `src/css_internal.h`
- `css_layer_slot` (function) `src/css_bg_layers.c:8` `int css_layer_slot(int prop, int base)`
- `css_remap_layer` (function) `src/css_bg_layers.c:24` `int css_remap_layer(css_decl *dst, int n, int base)`
- `one` (function) `src/css_bg_layers.c:33` `static int one(css_decl *dst, int cap, int prop, int ival)`
- `next_item` (function) `src/css_bg_layers.c:41` `static const char *next_item(const char *v)` -- if (m < 0) return 0;               /* an unexpected slot: drop rather than leak dst[k].prop = m; } return n; }...
- `cbl_geometry` (function) `src/css_bg_layers.c:46` `int cbl_geometry(const char *prop, const char *val, css_decl *dst, int cap)`
- `image_kind` (function) `src/css_bg_layers.c:70` `static int image_kind(const css_decl *d, int n)` -- } int size = strcmp(prop, "background-size") == 0; int (*expand)(const char *, css_decl *, int) = size ?...
- `add_second` (function) `src/css_bg_layers.c:81` `static int add_second(const char *rest, int kind, int shorthand, css_decl *dst, int n, int cap,
 ...` -- Adds to the n declarations of the first painted layer (`kind`) those of the first later one it can be * painted...
- `cbl_image` (function) `src/css_bg_layers.c:122` `int cbl_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl,...`
- `cbl_second_of_shorthand` (function) `src/css_bg_layers.c:152` `int cbl_second_of_shorthand(const char *val, css_decl *dst, int n, int cap,
                     ...`
- `cbl_resolve` (function) `src/css_bg_layers.c:157` `void cbl_resolve(const css_style *cs, int geo[CSS_MASK_GEO_N])`

## src/css_box.c
Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`
- `cb_parse_num` (function) `src/css_box.c:14` `static int cb_parse_num(const char *s, double *out, const char **endp)`
- `cb_wide_keyword` (function) `src/css_box.c:19` `static int cb_wide_keyword(const char *v)`
- `cb_copy_trim` (function) `src/css_box.c:26` `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
- `cb_length_px` (function) `src/css_box.c:50` `int cb_length_px(const char *v, double *px)` -- Resolves a NUL-terminated <length> token to px through the canonical resolver.
- `cb_interp_align` (function) `src/css_box.c:55` `int cb_interp_align(const char *v)`
- `RELATIVE` (function) `src/css_box.c:64` `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...`
- `font_units` (function) `src/css_box.c:73` `static int font_units(double ratio)`
- `cb_interp_fontsize_ex` (function) `src/css_box.c:77` `int cb_interp_fontsize_ex(const char *v, int *abs_out)`
- `cb_fontsize_px_milli` (function) `src/css_box.c:142` `int cb_fontsize_px_milli(const char *v)`
- `cb_interp_lineheight` (function) `src/css_box.c:154` `int cb_interp_lineheight(const char *v)` -- line-height as a percent of the natural line box.
- `cb_lineheight_em_milli` (function) `src/css_box.c:204` `int cb_lineheight_em_milli(const char *v, int line)`
- `cb_interp_weight` (function) `src/css_box.c:218` `int cb_interp_weight(const char *v)`
- `cb_interp_style` (function) `src/css_box.c:228` `int cb_interp_style(const char *v)`
- `cb_interp_textdeco` (function) `src/css_box.c:238` `int cb_interp_textdeco(const char *v)` -- text-decoration / text-decoration-line: OR of the line keywords underline / overline / line-through found in the...
- `cb_interp_display` (function) `src/css_box.c:258` `int cb_interp_display(const char *v)`
- `cb_interp_gap` (function) `src/css_box.c:342` `int cb_interp_gap(const char *v)` -- One gap length.
- `cb_interp_justify` (function) `src/css_box.c:349` `int cb_interp_justify(const char *v)`
- `repeat` (function) `src/css_box.c:370` `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill|...) /...`
- `cb_starts_with_ci` (function) `src/css_box.c:381` `static int cb_starts_with_ci(const char *s, const char *pre)`
- `count_tracks` (function) `src/css_box.c:387` `static int count_tracks(const char *s, size_t n)`
- `track_minmax_min` (function) `src/css_box.c:395` `static int track_minmax_min(const char *tok)` -- The encoded `minmax()` minimum of ONE track token (spec/grid_minmax.md): 0 when the token is not a minmax, a...
- `resolve` (function) `src/css_box.c:426` `* only columns resolve (spec/grid_tracks.md). */ static int track_size_of(const char *tok);`
- `col_size_of` (function) `src/css_box.c:428` `static int col_size_of(const char *tok)`
- `track_size_of` (function) `src/css_box.c:460` `static int track_size_of(const char *tok)` -- Size of ONE track token: `<N>fr` -> -(N*100); a px/em/rem length -> px (> 0); minmax(a,b) -> the size of its max...
- `count_one_repeat` (function) `src/css_box.c:490` `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,
                      ...`
- `walk_tracks` (function) `src/css_box.c:537` `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)`
- `cb_expand_grid_auto_cols` (function) `src/css_box.c:592` `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap)` -- grid-auto-columns: one track, the size of every implicit column.
- `track_min_of` (function) `src/css_box.c:619` `static int track_min_of(const char *tok)` -- Minimum width of ONE track token for repeat(auto-fill): minmax(a,b) takes a's length; a plain track takes itself....
- `expand_auto_fill` (function) `src/css_box.c:657` `static int expand_auto_fill(const char *val, css_decl *dst, int cap)` -- repeat(auto-fill|auto-fit, <single-track pattern>) tried as a whole value: returns 1 and emits grid_cols = -min_px...
- `cb_expand_grid_template_cols` (function) `src/css_box.c:735` `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)` -- grid-template-columns: track count PLUS the first CSS_GRID_TRACKS_MAX track sizes, emitted in lock-step (P_GRIDCOLS...
- `cb_expand_grid_template_rows` (function) `src/css_box.c:761` `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)`
- `accepts` (function) `src/css_box.c:821` `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...`
- `calc_skip_ws` (function) `src/css_box.c:856` `static void calc_skip_ws(calc_parser *p)`
- `calc_match_fn` (function) `src/css_box.c:863` `static int calc_match_fn(calc_parser *p, const char *name)` -- basis > 0: what a percentage is compared against inside min()/max()/clamp(); 0 = unknown, and * then a percentage...
- `calc_piecewise` (function) `src/css_box.c:890` `static void calc_piecewise(const calc_val *args, int nargs, calc_val *out)` -- Shared by BOTH symbolic components: the percentage is piecewise for exactly the same reason the em derivative is...
- `calc_winner` (function) `src/css_box.c:903` `static int calc_winner(const calc_val *args, int nargs, int kind, double basis)` -- rule instead of a second copy of it.
- `calc_mathfn` (function) `src/css_box.c:921` `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)` -- min()/max()/clamp() (2026-07-10): comma-separated full expressions, every argument the same shape (all lengths or...
- `calc_term` (function) `src/css_box.c:1046` `static int calc_term(calc_parser *p, calc_val *out, int depth)` -- out->pct = num; out->is_length = 1;   /* a <percentage> is dimensional, like a length ++p->i; return 1; } out->px =...
- `calc_expr` (function) `src/css_box.c:1075` `static int calc_expr(calc_parser *p, calc_val *out, int depth)`
- `calc_eval_val` (function) `src/css_box.c:1098` `static int calc_eval_val(const char *v, size_t vlen, calc_val *r)` -- Evaluates the inside of a calc(...) (v[0,vlen), the "calc(" prefix and matching ")" already stripped by the caller).
- `calc_eval_full` (function) `src/css_box.c:1105` `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,
           ...`
- `calc_eval_em` (function) `src/css_box.c:1116` `static int calc_eval_em(const char *v, size_t vlen, double *out_em)` -- return p.i == vlen && r->is_length; } static int calc_eval_full(const char *v, size_t vlen, double *out_px, double...
- `calc_unwrap` (function) `src/css_box.c:1124` `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)` -- True if s (already trimmed) is a "calc(...)" call spanning the whole string (case-insensitive keyword, balanced...
- `calc_fn_kind` (function) `src/css_box.c:1176` `static int calc_fn_kind(calc_parser *p)` -- calc_val r; if (!calc_mathfn(&p, &r, 0, kind)) return 0; calc_skip_ws(&p); if (p.i != n || !r.is_length) return 0...
- `lp3_of` (function) `src/css_box.c:1183` `static cb_lp3 lp3_of(const calc_val *c)`
- `cb_math_bounds` (function) `src/css_box.c:1192` `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi)`
- `pick_basis` (function) `src/css_box.c:1230` `static double pick_basis(const char *prop, double vw, double vh)` -- What a percentage of prop is compared against when the containing block is not known yet: the viewport, on the axis...
- `cb_math_pick` (function) `src/css_box.c:1246` `int cb_math_pick(const char *prop, const char *v, double vw, double vh, char *out, size_t cap)`
- `cb_math_length_px` (function) `src/css_box.c:1285` `int cb_math_length_px(const char *v, double *px)`
- `cb_interp_len_px` (function) `src/css_box.c:1294` `int cb_interp_len_px(const char *v, double *px)`
- `cb_interp_len` (function) `src/css_box.c:1301` `int cb_interp_len(const char *v, int allow_auto, int *out)`
- `pct_slot_of` (function) `src/css_box.c:1330` `static int pct_slot_of(int slot)` -- The css_pct_slot mirroring a px length slot, or -1 when the property does not accept the <length-percentage> type.
- `cb_value_em_milli` (function) `src/css_box.c:1380` `int cb_value_em_milli(const char *v)` -- The font-relative derivative of `v`, in thousandths of an em, saturating at CSS_EM_MILLI_MAX.
- `cb_value_lh_milli` (function) `src/css_box.c:1402` `int cb_value_lh_milli(const char *v)` -- The `lh` count of `v` in thousandths, for the cascade to re-resolve against the * element's computed line-height...
- `cb_clip_inset` (function) `src/css_box.c:1420` `int cb_clip_inset(const char *val, int px[4], int pm[4])`
- `cb_interp_lp` (function) `src/css_box.c:1454` `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, ...`
- `term` (function) `src/css_box.c:1461` `* the same expression and failed closed on the percentage term (its property * may not accept one);`
- `cb_emit_len` (function) `src/css_box.c:1558` `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_...`
- `interp_len` (function) `src/css_box.c:1659` `* this file that might hand a token to interp_len (transitively: margin/padding/
 * inset, flex-b...`
- `cb_expand_box2` (function) `src/css_box.c:1732` `int cb_expand_box2(const char *val, int slot_start, int slot_end,
                       int allo...` -- Expands a two-slot logical shorthand (margin-inline / padding-block / inset-inline: one value sets both sides, two...

## src/css_cascade.c
Depends on: `src/css_internal.h`
- `cand_cmp` (function) `src/css_cascade.c:16` `static int cand_cmp(const void *pa, const void *pb)`
- `cq_container_box` (function) `src/css_cascade.c:80` `static void cq_container_box(const css_element *el, double *w, double *h)` -- The element's nearest query container's content box for container query units: cqw/cqi from the nearest inline-size...
- `cq_resolve_text` (function) `src/css_cascade.c:93` `static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet)` -- Rewrites container query units of v in place against el's container (spec/css_length.md * section 12).
- `apply_var_source` (function) `src/css_cascade.c:106` `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
        ...`
- `apply_rule` (function) `src/css_cascade.c:145` `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
              ...` -- Applies one matched rule. es == NULL: the page-global meaning of every var() (markers skipped, their spans applied).
- `fold_font_relative` (function) `src/css_cascade.c:193` `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,
                         ...` -- computed font-size.
- `lp_at` (function) `src/css_cascade.c:256` `static double lp_at(int px, int pm, double basis)` -- css_decl folded = { .prop = slot, .ival = css_round_clamp(px, -CSS_LEN_MAX, CSS_LEN_MAX), .important = wi[slot]...
- `meet_bound` (function) `src/css_cascade.c:263` `static void meet_bound(int *px, int *pm, const int bound[2], int is_max, double basis)` -- min-/max- (px, pm) meets one bound of the size itself: the tighter one stays, compared at a * containing block as...
- `fold_size_bounds` (function) `src/css_cascade.c:272` `static void fold_size_bounds(css_style *o, const int *wi, const int *ws, const int *wo,
         ...`
- `css_resolve_el` (function) `src/css_cascade.c:292` `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,
                         ...`
- `css_resolve_el_ex` (function) `src/css_cascade.c:297` `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,
                      ...`
- `pseudo_of` (function) `src/css_cascade.c:304` `static int pseudo_of(int which)` -- } css_style css_resolve_el(const css_sheet *sheet, const css_element *el, const char *inline_style, size_t...
- `css_resolve_pseudo` (function) `src/css_cascade.c:314` `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)`
- `resolve_core` (function) `src/css_cascade.c:325` `static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                    ...` -- The cascade. want_pseudo 0 resolves the ELEMENT (a ::before/::after rule only hands it `content`)...
- `css_resolve` (function) `src/css_cascade.c:631` `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,
                  ...`
- `css_style_of_decls` (function) `src/css_cascade.c:652` `css_style css_style_of_decls(const css_decl *d, int n, const char (*urls)[CSS_URL_MAX], const cha...`
- `css_font_face_count` (function) `src/css_cascade.c:663` `size_t css_font_face_count(const css_sheet *sheet)`
- `css_font_face_at` (function) `src/css_cascade.c:667` `int css_font_face_at(const css_sheet *sheet, size_t i,
                     char *family, size_t ...`
- `css_parse_inline` (function) `src/css_cascade.c:677` `css_style css_parse_inline(const char *style, size_t len)`
- `css_sheet_uses_containers` (function) `src/css_cascade.c:681` `int css_sheet_uses_containers(const css_sheet *sheet)`
- `css_sheet_uses_counters` (function) `src/css_cascade.c:689` `int css_sheet_uses_counters(const css_sheet *sheet)`
- `css_sheet_state_hit` (function) `src/css_cascade.c:699` `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el)`
- `css_custom_value` (function) `src/css_cascade.c:705` `int css_custom_value(const css_sheet *sheet, const cvr_chain *vars, const char *name, char *out, ...`

## src/css_chain.c
Depends on: `include/css_chain.h`, `include/css_select.h`, `include/flat_tree.h`
- `cls_space` (function) `src/css_chain.c:53` `static int cls_space(char c)`
- `release_node` (function) `src/css_chain.c:101` `static void release_node(cch_node *node)`
- `release_nodes` (function) `src/css_chain.c:115` `static void release_nodes(cch_node *nodes, int n)` -- static void release_node(cch_node *node) { while (node != NULL) {   /* the node itself belongs to the caller, its...
- `capture_attrs` (function) `src/css_chain.c:122` `static void capture_attrs(cch_node *node, lxb_dom_element_t *e)` -- Captures every attribute (name lowercased) for [attr] selectors. id/class/style are attributes too, so [id=...]...
- `shadow_top_encapsulated` (function) `src/css_chain.c:177` `static int shadow_top_encapsulated(const lxb_dom_node_t *n)` -- n is a direct child of a shadow root that document rules must not reach.
- `fill_css_node` (function) `src/css_chain.c:187` `static void fill_css_node(lxb_dom_element_t *e, cch_node *node)` -- Fills *node with element e's tag/id/class tokens (no style=, no parent link yet). * Over-long tokens are simply...
- `sibling_position` (function) `src/css_chain.c:255` `static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib)` -- Computes the 1-based index of n among its ELEMENT siblings and the total element-sibling count (both walks bounded...
- `sibling_type_position` (function) `src/css_chain.c:273` `static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib)` -- Like sibling_position but only counts siblings with the SAME local name as n. * R2: for :nth-of-type() /...
- `count_children` (function) `src/css_chain.c:301` `static int count_children(lxb_dom_node_t *n)` -- Counts ALL child nodes (elements, text, comments) of the DOM element n. * R2: for :empty matching.
- `fill_structure` (function) `src/css_chain.c:309` `static void fill_structure(lxb_dom_node_t *n, css_element *e)` -- Counts ALL child nodes (elements, text, comments) of the DOM element n. * R2: for :empty matching. static int...
- `load_prev` (function) `src/css_chain.c:318` `static const css_element *load_prev(const css_element *e)` -- The view of the element before e, built when a `+` or `~` first reaches it: most selectors never do.
- `chain` (function) `src/css_chain.c:350` `* the ancestor chain (for descendant/child combinators), nth/nsib on every node * (so a zebra `tr:nth-child(even)...`
- `demand` (function) `src/css_chain.c:352` `* siblings of any of them load on demand (load_prev). Returns the subject css_element (&chain[0]....`
- `cch_element_style_vars` (function) `src/css_chain.c:401` `css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,
                 ...`
- `element_style_ls` (function) `src/css_chain.c:408` `static css_style element_style_ls(lxb_dom_element_t *el, const css_sheet *sheet,
                ...`
- `cch_path_on_style` (function) `src/css_chain.c:450` `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx)`
- `cch_path_new` (function) `src/css_chain.c:456` `cch_path *cch_path_new(void)`
- `path_truncate` (function) `src/css_chain.c:460` `static void path_truncate(cch_path *pa, int keep)`
- `cch_path_free` (function) `src/css_chain.c:467` `void cch_path_free(cch_path *pa)`
- `cch_element_style_path` (function) `src/css_chain.c:474` `css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,
   ...`
- `cch_pseudo_style` (function) `src/css_chain.c:530` `css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,
            ...`
- `cch_element_style` (function) `src/css_chain.c:547` `css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)`
- `matches_in` (function) `src/css_chain.c:552` `static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope)` -- chain[0].el.font_size = font_size; chain[0].el.vars = inherited; chain[0].el.line_scale = line_scale; } css_style...
- `cch_element_matches` (function) `src/css_chain.c:567` `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)`
- `cch_element_matches_any` (function) `src/css_chain.c:571` `int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)`
- `cch_element_matches_any_in` (function) `src/css_chain.c:575` `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,
            ...`
- `cch_set_target` (function) `src/css_chain.c:589` `int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)`
- `cch_state_of` (function) `src/css_chain.c:598` `cch_state *cch_state_of(lxb_dom_node_t *doc_node)`
- `cch_state_matters` (function) `src/css_chain.c:607` `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now)`

## src/css_color.c
Depends on: `include/css_color.h`
- `ascii_lower` (function) `src/css_color.c:119` `static int ascii_lower(int c)`
- `hex_val` (function) `src/css_color.c:123` `static int hex_val(int c)`
- `normalize` (function) `src/css_color.c:132` `static int normalize(const char *token, char *out)` -- Trims surrounding ASCII spaces and lowercases into out (CC_TOKEN_MAX bytes). * Returns 0, or -1 if the trimmed token...
- `parse_hex` (function) `src/css_color.c:146` `static int parse_hex(const char *s, cc_rgb *out)` -- static int normalize(const char *token, char *out) { size_t start = 0; while (token[start] == ' ' || token[start] ==...
- `cc_cws` (function) `src/css_color.c:226` `static void cc_cws(cc_cp *c)`
- `cc_cfactor` (function) `src/css_color.c:229` `static int cc_cfactor(cc_cp *c, cc_cv *out, int depth)`
- `cc_cterm` (function) `src/css_color.c:250` `static int cc_cterm(cc_cp *c, cc_cv *out, int depth)`
- `cc_cexpr` (function) `src/css_color.c:269` `static int cc_cexpr(cc_cp *c, cc_cv *out, int depth)`
- `cc_fold_calc` (function) `src/css_color.c:285` `static int cc_fold_calc(const char **b, const char **e, char *buf, size_t cap)` -- When [*b, *e) is exactly one calc(...), folds it into buf (cap bytes) and repoints the span there.
- `cc_round` (function) `src/css_color.c:305` `static long cc_round(double v)` -- cc_cv r; if (cc_cfactor(&c, &r, 0) != 0) return -1; cc_cws(&c); if (c.p != y || r.v != r.v) return -1; if (r.v >...
- `parse_component` (function) `src/css_color.c:310` `static int parse_component(const char *b, const char *e, int is_alpha, int *out)` -- Parses one rgb() component in [b, e).
- `parse_hsl_comp` (function) `src/css_color.c:343` `static int parse_hsl_comp(const char *b, const char *e, int is_hue, int *out)` -- Parses one hsl() component: H is integer 0..360, S/L are 0%..100%. * Returns 0 / -1.
- `span` (function) `src/css_color.c:431` `* span (when a slash is present) into ab/ae, and returns the component count,
 * or -1. Bounded: ...`
- `parse_func` (function) `src/css_color.c:508` `static int parse_func(const char *s, cc_rgb *out)` -- Parses the functional rgb()/rgba()/hsl()/hsla() form (lowercased token).
- `lab_comp` (function) `src/css_color.c:581` `static int lab_comp(const char *b, const char *e, double pct_ref, int is_hue, double *out)` -- One component: a <number>, a <percentage> (scaled so 100% == pct_ref), `none` * (0), or -- when is_hue -- an <angle>...
- `srgb_encode` (function) `src/css_color.c:609` `static unsigned char srgb_encode(double lin)`
- `oklab_to_rgb` (function) `src/css_color.c:616` `static void oklab_to_rgb(double L, double a, double b, cc_rgb *out)`
- `lab_to_rgb` (function) `src/css_color.c:627` `static void lab_to_rgb(double L, double a, double b, cc_rgb *out)` -- return (unsigned char)cc_round(v * 255.0); } static void oklab_to_rgb(double L, double a, double b, cc_rgb *out) {...
- `parse_lab_family` (function) `src/css_color.c:643` `static int parse_lab_family(const char *s, cc_rgb *out)` -- double fy = (L + 16.0) / 116.0, fx = a / 500.0 + fy, fz = fy - b / 200.0; double xr = (fx * fx * fx > e) ? fx * fx *...
- `named_cmp` (function) `src/css_color.c:681` `static int named_cmp(const void *key, const void *element)`
- `parse_named` (function) `src/css_color.c:715` `static int parse_named(const char *s, cc_rgb *out)`
- `cc_parse` (function) `src/css_color.c:728` `cc_status cc_parse(const char *token, cc_rgb *out)`
- `strncmp` (function) `src/css_color.c:743` `strncmp(buf, "oklab(", 6) == 0 || strncmp(buf, "oklch(", 6) == 0)`
- `cc_pack` (function) `src/css_color.c:768` `int cc_pack(cc_rgb c)`
- `cc_unpack` (function) `src/css_color.c:772` `cc_rgb cc_unpack(int packed)`


Next: [API_p17.md](API_p17.md)
