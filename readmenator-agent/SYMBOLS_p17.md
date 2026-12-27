# Symbols (page 17 of 42)
Previous: [SYMBOLS_p16.md](SYMBOLS_p16.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `url_host` | function | `src/chrome_layout.c:257` | `static size_t url_host(const char *rest, const char **out)` |
| `COORD_MAX` | macro | `src/clip_shape.c:10` | `#define COORD_MAX` |
| `blank` | function | `src/clip_shape.c:12` | `static int blank(char c)` |
| `csh_holds` | function | `src/clip_shape.c:279` | `int csh_holds(const csh_path *p, double x, double y)` |
| `csh_parse` | function | `src/clip_shape.c:201` | `int csh_parse(const char *text, csh_shape *out)` |
| `csh_resolve` | function | `src/clip_shape.c:236` | `void csh_resolve(const csh_shape *s, double w, double h, csh_path *out)` |
| `csh_text_holds` | function | `src/clip_shape.c:306` | `int csh_text_holds(const char *text, double w, double h, double x, double y)` |
| `four` | function | `src/clip_shape.c:134` | `static int four(const char *p, const char *e, int positive, csh_len out[4])` |
| `four_exact` | function | `src/clip_shape.c:152` | `static int four_exact(const char *p, const char *e, int edges, csh_len v[4])` |
| `from_far` | function | `src/clip_shape.c:149` | `static csh_len from_far(csh_len v)` |
| `length` | function | `src/clip_shape.c:32` | `static int length(const char *t, csh_len *out)` |
| `place` | function | `src/clip_shape.c:55` | `static int place(const char *t, csh_len *out)` |
| `polygon` | function | `src/clip_shape.c:112` | `static int polygon(const char *p, const char *e, csh_shape *s)` |
| `position` | function | `src/clip_shape.c:65` | `static int position(const char **p, const char *e, csh_shape *s)` |
| `radius` | function | `src/clip_shape.c:47` | `static int radius(const char *t, csh_side *side, csh_len *r)` |
| `rectangle` | function | `src/clip_shape.c:164` | `static int rectangle(const char *p, const char *e, char kind, csh_shape *s)` |
| `round_shape` | function | `src/clip_shape.c:97` | `static int round_shape(const char *p, const char *e, csh_shape *s)` |
| `side` | function | `src/clip_shape.c:231` | `static double side(csh_side s, double at, double size)` |
| `token` | function | `src/clip_shape.c:16` | `static int token(const char **p, const char *e, char *out, size_t cap)` |
| `used` | function | `src/clip_shape.c:229` | `static double used(csh_len v, double basis)` |
| `CX_BUF` | macro | `src/compositor.c:74` | `#define CX_BUF` |
| `CX_RUN` | macro | `src/compositor.c:73` | `#define CX_RUN` |
| `cx_box_layer` | function | `src/compositor.c:37` | `cx_layer cx_box_layer(const cx_style *s)` |
| `cx_forms_stacking_context` | function | `src/compositor.c:19` | `int cx_forms_stacking_context(const cx_style *s)` |
| `cx_ink_reach` | function | `src/compositor.c:106` | `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset)` |
| `cx_item_compare` | function | `src/compositor.c:57` | `int cx_item_compare(const cx_item *a, const cx_item *b)` |
| `cx_sort` | function | `src/compositor.c:88` | `void cx_sort(cx_item *items, size_t n)` |
| `cx_span_visible` | function | `src/compositor.c:123` | `int cx_span_visible(double top, double h, double reach, double view_top, double view_h)` |
| `eff_z` | function | `src/compositor.c:53` | `static int eff_z(const cx_item *it)` |
| `insertion` | function | `src/compositor.c:72` | `* falls back to insertion (correct, only slower). */ #define CX_RUN 16u #define CX_BUF 1024u  sta...` |
| `IS` | macro | `src/cookie.c:18` | `#define IS(a, lit)` |
| `ck_applies` | function | `src/cookie.c:196` | `int ck_applies(const ck_cookie *c, const char *host, const char *path)` |
| `ck_clears` | function | `src/cookie.c:312` | `unsigned ck_clears(const char *headers)` |
| `ck_date` | function | `src/cookie.c:255` | `long long ck_date(const char *s, size_t n)` |
| `ck_document` | function | `src/cookie.c:283` | `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long lo...` |
| `ck_expired` | function | `src/cookie.c:206` | `int ck_expired(const ck_cookie *c, long long now)` |
| `ck_from_response` | function | `src/cookie.c:149` | `int ck_from_response(const char *set, const char *host, const char *path, long long now, ck_cooki...` |
| `ck_from_script` | function | `src/cookie.c:145` | `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie ...` |
| `ck_line` | function | `src/cookie.c:184` | `size_t ck_line(const ck_cookie *c, char *out, size_t cap)` |
| `ck_make` | function | `src/cookie.c:68` | `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int htt...` |
| `ck_parse_line` | function | `src/cookie.c:153` | `int ck_parse_line(const char *line, ck_cookie *out)` |
| `ck_same` | function | `src/cookie.c:208` | `int ck_same(const ck_cookie *a, const ck_cookie *b)` |
| `ck_shadowed` | function | `src/cookie.c:212` | `int ck_shadowed(const ck_cookie *c, const ck_cookie *old)` |
| `clean` | function | `src/cookie.c:30` | `static int clean(ck_str s)` |
| `days_from_civil` | function | `src/cookie.c:248` | `static long long days_from_civil(long long y, int m, int d)` |
| `default_path` | function | `src/cookie.c:59` | `static ck_str default_path(const char *path)` |
| `delimiter` | function | `src/cookie.c:216` | `static int delimiter(char c)` |
| `digits` | function | `src/cookie.c:222` | `static int digits(ck_str t, size_t lo, size_t hi, size_t *used)` |
| `domain_match` | function | `src/cookie.c:39` | `static int domain_match(const char *host, ck_str domain)` |
| `from_set` | function | `src/cookie.c:93` | `static int from_set(const char *set, const char *host, const char *path, long long now, int respo...` |
| `hms` | function | `src/cookie.c:231` | `static int hms(ck_str t, int *h, int *m, int *s)` |
| `ieq` | function | `src/cookie.c:13` | `static int ieq(ck_str a, const char *b, size_t n)` |
| `is_ip` | function | `src/cookie.c:45` | `static int is_ip(const char *host)` |
| `lower` | function | `src/cookie.c:11` | `static char lower(char c)` |
| `public_suffix` | function | `src/cookie.c:51` | `static int public_suffix(ck_str d)` |
| `seq` | function | `src/cookie.c:22` | `static int seq(ck_str a, ck_str b)` |
| `starts` | function | `src/cookie.c:20` | `static int starts(ck_str a, const char *lit, size_t n)` |
| `trim` | function | `src/cookie.c:24` | `static ck_str trim(ck_str s)` |
| `CJ_JARS_MAX` | macro | `src/cookie_jar.c:20` | `#define CJ_JARS_MAX` |
| `CJ_MARKS_MAX` | macro | `src/cookie_jar.c:21` | `#define CJ_MARKS_MAX` |
| `_POSIX_C_SOURCE` | macro | `src/cookie_jar.c:1` | `#define _POSIX_C_SOURCE` |
| `cj_attach` | function | `src/cookie_jar.c:267` | `int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may)` |
| `cj_cookies` | function | `src/cookie_jar.c:310` | `char *cj_cookies(const char *site, const char *url, int http_only, ck_samesite may)` |
| `cj_foreign` | function | `src/cookie_jar.c:256` | `int cj_foreign(const char *url, const char *top, const char *asker, int alone)` |
| `cj_forget` | function | `src/cookie_jar.c:293` | `void cj_forget(const char *jar, const char *url)` |
| `cj_jar` | struct | `src/cookie_jar.c:23` | `` |
| `cj_may_send` | function | `src/cookie_jar.c:242` | `ck_samesite cj_may_send(const char *url, const char *top, const char *asker, const char *nav_from...` |
| `cj_share_lock` | function | `src/cookie_jar.c:40` | `static void cj_share_lock(CURL *handle, curl_lock_data data,                           curl_lock_...` |
| `cj_share_unlock` | function | `src/cookie_jar.c:46` | `static void cj_share_unlock(CURL *handle, curl_lock_data data, void *userptr)` |
| `cj_site` | function | `src/cookie_jar.c:69` | `void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX])` |
| `cj_take` | function | `src/cookie_jar.c:280` | `void cj_take(const char *jar, const char *url, const char *set_cookies, int how)` |
| `cj_url_parts` | function | `src/cookie_jar.c:53` | `int cj_url_parts(const char *url, char *host, size_t hostsz,                             char *pa...` |
| `jar_attach` | function | `src/cookie_jar.c:127` | `static int jar_attach(CURL *h, const char *site)` |
| `jar_lines` | function | `src/cookie_jar.c:188` | `static char **jar_lines(const char *site, size_t *n)` |
| `jar_lines_for` | function | `src/cookie_jar.c:227` | `static char **jar_lines_for(const char *site, ck_samesite may, size_t *n, int *held)` |
| `jar_mark` | struct | `src/cookie_jar.c:22` | `` |
| `jar_of` | function | `src/cookie_jar.c:113` | `static cj_jar *jar_of(const char *site)` |
| `jar_open` | function | `src/cookie_jar.c:180` | `static CURL *jar_open(const char *site)` |
| `jar_put` | function | `src/cookie_jar.c:209` | `static int jar_put(const char *site, const char *line)` |
| `jar_slot` | function | `src/cookie_jar.c:98` | `static cj_jar *jar_slot(void)` |
| `lines_free` | function | `src/cookie_jar.c:204` | `static void lines_free(char **v, size_t n)` |
| `mark_find` | function | `src/cookie_jar.c:145` | `static jar_mark *mark_find(cj_jar *j, const char *key)` |
| `mark_key` | function | `src/cookie_jar.c:136` | `static int mark_key(const ck_cookie *c, char *out, size_t cap)` |
| `mark_of` | function | `src/cookie_jar.c:150` | `static ck_samesite mark_of(const char *site, const ck_cookie *c)` |
| `mark_set` | function | `src/cookie_jar.c:161` | `static void mark_set(const char *site, const ck_cookie *c)` |
| `marks_drop` | function | `src/cookie_jar.c:90` | `static void marks_drop(cj_jar *j)` |
| `sf_cookie_sent_for` | function | `src/cookie_jar.c:320` | `size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz)` |
| `sf_cookie_store` | function | `src/cookie_jar.c:217` | `int sf_cookie_store(const char *line)` |
| `sf_document_cookie` | function | `src/cookie_jar.c:334` | `char *sf_document_cookie(const char *url, const char *top, const char *set)` |
| `share_new` | function | `src/cookie_jar.c:78` | `static CURLSH *share_new(void)` |
| `site` | type_alias | `src/cookie_jar.c:23` | `typedef struct cj_jar { char site[CJ_SITE_MAX];` |
| `csp_headers_inline_attr_ok` | function | `src/csp.c:33` | `int csp_headers_inline_attr_ok(const char *lines)` |
| `csp_inline_attr_ok` | function | `src/csp.c:25` | `int csp_inline_attr_ok(const char *list, size_t n)` |
| `policy_ok` | function | `src/csp.c:19` | `static int policy_ok(span policy)` |
| `sources_ok` | function | `src/csp.c:8` | `static int sources_ok(span list)` |
| `FREEDOM_CSP_INTERNAL_H` | macro | `src/csp_internal.h:2` | `#define FREEDOM_CSP_INTERNAL_H` |
| `find_directive` | function | `src/csp_internal.h:44` | `static inline int find_directive(span policy, const char *const *names, span *out)` |
| `is` | function | `src/csp_internal.h:22` | `static inline int is(span s, const char *lit)` |
| `is_ws` | function | `src/csp_internal.h:10` | `static inline int is_ws(char c)` |
| `lower` | function | `src/csp_internal.h:12` | `static inline char lower(char c)` |
| `next_part` | function | `src/csp_internal.h:25` | `static inline int next_part(span *rest, char sep, span *out)` |
| `next_token` | function | `src/csp_internal.h:35` | `static inline int next_token(span *rest, span *out)` |
| `span` | struct | `src/csp_internal.h:8` | `` |
| `starts` | function | `src/csp_internal.h:14` | `static inline int starts(span s, const char *lit)` |
| `cspm_ancestor_ok` | function | `src/csp_match.c:253` | `int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self)` |
| `cspm_directive` | function | `src/csp_match.c:260` | `const char *cspm_directive(cspm_kind k)` |
| `cspm_eval_ok` | function | `src/csp_match.c:244` | `int cspm_eval_ok(const char *list)` |
| `cspm_from_headers` | function | `src/csp_match.c:262` | `char *cspm_from_headers(const char *lines, int *bad)` |
| `cspm_has_ancestors` | function | `src/csp_match.c:251` | `int cspm_has_ancestors(const char *list)` |
| `cspm_inline_ok` | function | `src/csp_match.c:214` | `int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who)` |
| `cspm_style_attr_ok` | function | `src/csp_match.c:235` | `int cspm_style_attr_ok(const char *list, const char *s, size_t n)` |
| `cspm_url_ok` | function | `src/csp_match.c:187` | `int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_aske...` |
| `cspm_wasm_ok` | function | `src/csp_match.c:245` | `int cspm_wasm_ok(const char *list)` |
| `cut` | function | `src/csp_match.c:36` | `static span cut(span s, size_t from, size_t to)` |
| `default_port` | function | `src/csp_match.c:76` | `static const char *default_port(span scheme)` |
| `every_policy` | function | `src/csp_match.c:154` | `static int every_policy(const char *list, const char *const *chain, judge_fn judge, const void *ctx)` |
| `find_char` | function | `src/csp_match.c:30` | `static size_t find_char(span s, char c)` |
| `has_token` | function | `src/csp_match.c:163` | `static int has_token(span sources, const char *want)` |
| `hash_ok` | function | `src/csp_match.c:147` | `static int hash_ok(span t, const char *s, size_t n)` |
| `hex` | function | `src/csp_match.c:96` | `static int hex(char c)` |
| `host_ok` | function | `src/csp_match.c:87` | `static int host_ok(span want, span have)` |
| `inline_ask` | struct | `src/csp_match.c:196` | `` |
| `is_hash` | function | `src/csp_match.c:145` | `static int is_hash(span t)` |
| `judge_eval` | function | `src/csp_match.c:240` | `static int judge_eval(span sources, const void *wasm)` |
| `judge_inline` | function | `src/csp_match.c:198` | `static int judge_inline(span sources, const void *vask)` |
| `judge_never` | function | `src/csp_match.c:249` | `static int judge_never(span sources, const void *ctx)` |
| `judge_style_attr` | function | `src/csp_match.c:222` | `static int judge_style_attr(span sources, const void *vask)` |
| `judge_url` | function | `src/csp_match.c:172` | `static int judge_url(span sources, const void *vask)` |
| `k` | type_alias | `src/csp_match.c:169` | `typedef struct url_ask { cspm_kind k;` |
| `k` | type_alias | `src/csp_match.c:195` | `typedef struct inline_ask { cspm_kind k;` |
| `nonce_ok` | function | `src/csp_match.c:139` | `static int nonce_ok(span t, const cspm_asker *who)` |
| `path` | type_alias | `src/csp_match.c:10` | `typedef struct url_parts { span scheme, host, port, path;` |
| `path_byte` | function | `src/csp_match.c:99` | `static int path_byte(span s, size_t *i)` |
| `path_ok` | function | `src/csp_match.c:108` | `static int path_ok(span want, span have)` |
| `port_ok` | function | `src/csp_match.c:80` | `static int port_ok(span want, const url_parts *u)` |
| `same_ci` | function | `src/csp_match.c:23` | `static int same_ci(span a, span b)` |
| `scheme_ok` | function | `src/csp_match.c:69` | `static int scheme_ok(span want, span have)` |
| `self_ok` | function | `src/csp_match.c:116` | `static int self_ok(const url_parts *self, const url_parts *u)` |
| `source_ok` | function | `src/csp_match.c:123` | `static int source_ok(span t, const url_parts *u, const url_parts *self, int redirected)` |
| `split_host` | function | `src/csp_match.c:39` | `static void split_host(span a, span *host, span *port)` |
| `split_url` | function | `src/csp_match.c:46` | `static int split_url(const char *u, url_parts *o)` |
| `url_ask` | struct | `src/csp_match.c:170` | `` |
| `url_parts` | struct | `src/csp_match.c:11` | `` |
| `cspr_admits` | function | `src/csp_request.c:19` | `int cspr_admits(const rqm_ask *a, const char *url, int redirected)` |
| `cspr_kind` | function | `src/csp_request.c:4` | `int cspr_kind(rqm_dest d)` |
| `add_rule` | function | `src/css.c:1127` | `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,                      siz...` |
| `add_rule_block` | function | `src/css.c:1137` | `static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log)` |
| `at_is_media` | function | `src/css.c:1261` | `static int at_is_media(const char *s, size_t i, size_t n)` |
| `at_keyword` | function | `src/css.c:1272` | `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)` |
| `bg_alpha_of` | function | `src/css.c:58` | `int bg_alpha_of(const char *v)` |
| `block_end` | function | `src/css.c:1239` | `static size_t block_end(const char *s, size_t open, size_t n)` |
| `collect_custom_props_scoped` | function | `src/css.c:1452` | `void collect_custom_props_scoped(const char *s, size_t start, size_t end,                        ...` |
| `cq_holds` | function | `src/css.c:1399` | `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)` |
| `cq_register` | function | `src/css.c:1377` | `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)` |
| `csel_substr` | function | `src/css.c:1312` | `return known && csel_substr(val, "var(", 1);` |
| `css_wide_keyword` | function | `src/css.c:46` | `int css_wide_keyword(const char *v)` |
| `emit_len` | function | `src/css.c:80` | `int emit_len(css_decl *dst, int cap, int slot, const char *val,                     int allow_aut...` |
| `emit_mask_image` | function | `src/css.c:568` | `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,                   ...` |
| `emit_spacing` | function | `src/css.c:164` | `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)` |
| `expand_background` | function | `src/css.c:75` | `int expand_background(const char *val, css_decl *dst, int cap,                              char ...` |
| `expand_background_layer` | function | `src/css.c:479` | `int expand_background_layer(const char *val, css_decl *dst, int cap)` |
| `expand_bg_image` | function | `src/css.c:70` | `int expand_bg_image(const char *val, css_decl *dst, int cap,                            char (*ur...` |
| `expand_box2` | function | `src/css.c:90` | `int expand_box2(const char *val, int slot_start, int slot_end,                        int allow_a...` |
| `expand_box4` | function | `src/css.c:85` | `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,                    ...` |
| `expand_grid_template_cols` | function | `src/css.c:147` | `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)` |
| `expand_mask_geometry` | function | `src/css.c:549` | `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)` |
| `expand_shadow` | function | `src/css.c:165` | `int expand_shadow(const char *val, css_decl *dst, int cap)` |
| `expand_valign` | function | `src/css.c:156` | `int expand_valign(const char *val, css_decl *dst, int cap)` |
| `interp_accent_color` | function | `src/css.c:671` | `int interp_accent_color(const char *v)` |
| `interp_align` | function | `src/css.c:112` | `int interp_align(const char *v)` |
| `interp_appearance` | function | `src/css.c:408` | `int interp_appearance(const char *v)` |
| `interp_aspect_ratio` | function | `src/css.c:161` | `int interp_aspect_ratio(const char *v, int *num, int *den)` |
| `interp_backface_visibility` | function | `src/css.c:834` | `int interp_backface_visibility(const char *v)` |
| `interp_bg` | function | `src/css.c:62` | `int interp_bg(const char *v)` |
| `interp_bg_attachment` | function | `src/css.c:609` | `int interp_bg_attachment(const char *v)` |
| `interp_bg_clip` | function | `src/css.c:594` | `int interp_bg_clip(const char *v)` |
| `interp_bg_origin` | function | `src/css.c:602` | `int interp_bg_origin(const char *v)` |
| `interp_bg_repeat` | function | `src/css.c:438` | `static int interp_bg_repeat(const char *v)` |
| `interp_bg_repeat2` | function | `src/css.c:449` | `int interp_bg_repeat2(const char *v)` |
| `interp_bg_size` | function | `src/css.c:587` | `int interp_bg_size(const char *v)` |
| `interp_border_collapse` | function | `src/css.c:294` | `int interp_border_collapse(const char *v)` |
| `interp_border_style` | function | `src/css.c:857` | `int interp_border_style(const char *v)` |
| `interp_boxsizing` | function | `src/css.c:178` | `int interp_boxsizing(const char *v)` |
| `interp_caption_side` | function | `src/css.c:335` | `int interp_caption_side(const char *v)` |
| `interp_caret_color` | function | `src/css.c:396` | `int interp_caret_color(const char *v)` |
| `interp_clear` | function | `src/css.c:191` | `int interp_clear(const char *v)` |
| `interp_color` | function | `src/css.c:33` | `int interp_color(const char *v)` |
| `interp_color_scheme` | function | `src/css.c:658` | `int interp_color_scheme(const char *v)` |
| `interp_contain` | function | `src/css.c:622` | `int interp_contain(const char *v)` |
| `interp_content_visibility` | function | `src/css.c:643` | `int interp_content_visibility(const char *v)` |
| `interp_cursor` | function | `src/css.c:240` | `int interp_cursor(const char *v)` |
| `interp_direction` | function | `src/css.c:162` | `int interp_direction(const char *v)` |
| `interp_display` | function | `src/css.c:135` | `int interp_display(const char *v)` |
| `interp_empty_cells` | function | `src/css.c:328` | `int interp_empty_cells(const char *v)` |
| `interp_float` | function | `src/css.c:184` | `int interp_float(const char *v)` |
| `interp_font_kerning` | function | `src/css.c:769` | `int interp_font_kerning(const char *v)` |
| `interp_font_stretch` | function | `src/css.c:784` | `int interp_font_stretch(const char *v)` |
| `interp_font_variant` | function | `src/css.c:351` | `int interp_font_variant(const char *v)` |
| `interp_fontfamily` | function | `src/css.c:153` | `int interp_fontfamily(const char *v)` |
| `interp_fontsize_ex` | function | `src/css.c:116` | `int interp_fontsize_ex(const char *v, int *abs_out)` |
| `interp_forced_color_adjust` | function | `src/css.c:682` | `int interp_forced_color_adjust(const char *v)` |
| `interp_gap` | function | `src/css.c:139` | `int interp_gap(const char *v)` |
| `interp_hyphens` | function | `src/css.c:379` | `int interp_hyphens(const char *v)` |
| `interp_image_rendering` | function | `src/css.c:650` | `int interp_image_rendering(const char *v)` |
| `interp_isolation` | function | `src/css.c:616` | `int interp_isolation(const char *v)` |
| `interp_justify` | function | `src/css.c:143` | `int interp_justify(const char *v)` |
| `interp_len` | function | `src/css.c:95` | `int interp_len(const char *v, int allow_auto, int *out)` |
| `interp_lineheight` | function | `src/css.c:119` | `int interp_lineheight(const char *v)` |
| `interp_list_style_pos` | function | `src/css.c:763` | `int interp_list_style_pos(const char *v)` |
| `interp_liststyle` | function | `src/css.c:163` | `int interp_liststyle(const char *v)` |
| `interp_lp` | function | `src/css.c:99` | `int interp_lp(const char *v, int allow_auto, int allow_pct,                      int *out_px, int...` |
| `interp_mix_blend_mode` | function | `src/css.c:689` | `int interp_mix_blend_mode(const char *v)` |
| `interp_object_fit` | function | `src/css.c:754` | `int interp_object_fit(const char *v)` |
| `interp_object_pos` | function | `src/css.c:712` | `int interp_object_pos(const char *v)` |
| `interp_opacity` | function | `src/css.c:155` | `int interp_opacity(const char *v)` |
| `interp_overflow` | function | `src/css.c:208` | `int interp_overflow(const char *v)` |
| `interp_overflow_wrap` | function | `src/css.c:286` | `int interp_overflow_wrap(const char *v)` |
| `interp_overscroll_behavior` | function | `src/css.c:827` | `int interp_overscroll_behavior(const char *v)` |
| `interp_pointer_events` | function | `src/css.c:426` | `int interp_pointer_events(const char *v)` |
| `interp_position` | function | `src/css.c:169` | `int interp_position(const char *v)` |
| `interp_print_color_adjust` | function | `src/css.c:676` | `int interp_print_color_adjust(const char *v)` |
| `interp_resize` | function | `src/css.c:797` | `int interp_resize(const char *v)` |
| `interp_scroll_behavior` | function | `src/css.c:805` | `int interp_scroll_behavior(const char *v)` |
| `interp_style` | function | `src/css.c:127` | `int interp_style(const char *v)` |
| `interp_table_layout` | function | `src/css.c:342` | `int interp_table_layout(const char *v)` |
| `interp_tabsize` | function | `src/css.c:158` | `int interp_tabsize(const char *v)` |
| `interp_text_overflow` | function | `src/css.c:272` | `int interp_text_overflow(const char *v)` |
| `interp_text_rendering` | function | `src/css.c:776` | `int interp_text_rendering(const char *v)` |
| `interp_textdeco` | function | `src/css.c:131` | `int interp_textdeco(const char *v)` |
| `interp_textdeco_style` | function | `src/css.c:159` | `int interp_textdeco_style(const char *v)` |
| `interp_textdeco_thickness` | function | `src/css.c:160` | `int interp_textdeco_thickness(const char *v)` |
| `interp_texttransform` | function | `src/css.c:154` | `int interp_texttransform(const char *v)` |
| `interp_user_select` | function | `src/css.c:387` | `int interp_user_select(const char *v)` |
| `interp_visibility` | function | `src/css.c:201` | `int interp_visibility(const char *v)` |
| `interp_weight` | function | `src/css.c:123` | `int interp_weight(const char *v)` |
| `interp_whitespace` | function | `src/css.c:157` | `int interp_whitespace(const char *v)` |
| `interp_word_break` | function | `src/css.c:278` | `int interp_word_break(const char *v)` |
| `interpret_decls` | function | `src/css.c:1017` | `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,                       ...` |
| `layer` | function | `src/css.c:470` | `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling  * and a later ...` |
| `layer_register` | function | `src/css.c:1413` | `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,                      ...` |
| `lp_can_be_nonneg` | function | `src/css.c:104` | `int lp_can_be_nonneg(int px_val, int pct_pm)` |
| `next_ws_token` | function | `src/css.c:108` | `int next_ws_token(const char **p, char *tok, size_t cap)` |
| `number` | function | `src/css.c:303` | `* number (no unit) as px (common in shorthand context like "10 5"). */ int interp_border_spacing(...` |
| `parse_block` | function | `src/css.c:1534` | `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,                         ...` |
| `parse_color` | function | `src/css.c:29` | `static int parse_color(const char *v)` |
| `parse_num` | function | `src/css.c:18` | `int parse_num(const char *s, double *out, const char **endp)` |
| `push_sel` | function | `src/css.c:1081` | `static int push_sel(css_sheet *sh, css_sel *sel)` |
| `push_selectors` | function | `src/css.c:1104` | `static void push_selectors(css_sheet *sh, const char *s, size_t ss, size_t se)` |
| `sheet_pools_reserve` | function | `src/css.c:1075` | `static void sheet_pools_reserve(css_sheet *sh)` |
| `sheet_viewport` | function | `src/css.c:1006` | `void sheet_viewport(const css_sheet *sheet, double *w, double *h)` |
| `skip_at_rule` | function | `src/css.c:1223` | `static size_t skip_at_rule(const char *s, size_t i, size_t n)` |
| `supports_decl_ok` | function | `src/css.c:1302` | `static int supports_decl_ok(void *ctx, const char *prop, const char *val)` |
| `supports_matches` | function | `src/css.c:1324` | `static int supports_matches(const char *s, size_t a, size_t b)` |
| `supports_selector_ok` | function | `src/css.c:1315` | `static int supports_selector_ok(void *ctx, const char *sel)` |
| `CAR_TEXT_MAX` | macro | `src/css_atrule.c:14` | `#define CAR_TEXT_MAX` |
| `car_effective_spec` | function | `src/css_atrule.c:183` | `int car_effective_spec(int spec, int layer, int important)` |
| `car_layer_rank` | function | `src/css_atrule.c:149` | `int car_layer_rank(car_layers *L, const char *name, size_t len)` |
| `car_supports` | function | `src/css_atrule.c:142` | `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)` |
| `close_paren` | function | `src/css_atrule.c:34` | `static size_t close_paren(const char *s, size_t open, size_t b)` |
| `copy_trimmed` | function | `src/css_atrule.c:55` | `static int copy_trimmed(const char *s, size_t a, size_t b, char *dst, size_t cap, int lower)` |
| `css_defang_origin` | function | `src/css_atrule.c:172` | `size_t css_defang_origin(char *s, size_t n)` |
| `eval_condition` | function | `src/css_atrule.c:115` | `static int eval_condition(const char *s, size_t a, size_t b, const car_ops *ops,                 ...` |
| `eval_declaration` | function | `src/css_atrule.c:69` | `static int eval_declaration(const char *s, size_t a, size_t b, const car_ops *ops, int *ok)` |
| `eval_in_parens` | function | `src/css_atrule.c:86` | `static int eval_in_parens(const char *s, size_t *i, size_t b, const car_ops *ops,                ...` |
| `keyword_at` | function | `src/css_atrule.c:24` | `static int keyword_at(const char *s, size_t i, size_t b, const char *kw)` |
| `skip_ws` | function | `src/css_atrule.c:18` | `static size_t skip_ws(const char *s, size_t i, size_t b)` |
| `add_second` | function | `src/css_bg_layers.c:81` | `static int add_second(const char *rest, int kind, int shorthand, css_decl *dst, int n, int cap,  ...` |
| `cbl_geometry` | function | `src/css_bg_layers.c:46` | `int cbl_geometry(const char *prop, const char *val, css_decl *dst, int cap)` |
| `cbl_image` | function | `src/css_bg_layers.c:122` | `int cbl_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl,...` |
| `cbl_resolve` | function | `src/css_bg_layers.c:157` | `void cbl_resolve(const css_style *cs, int geo[CSS_MASK_GEO_N])` |
| `cbl_second_of_shorthand` | function | `src/css_bg_layers.c:152` | `int cbl_second_of_shorthand(const char *val, css_decl *dst, int n, int cap,                      ...` |
| `css_layer_slot` | function | `src/css_bg_layers.c:8` | `int css_layer_slot(int prop, int base)` |
| `css_remap_layer` | function | `src/css_bg_layers.c:24` | `int css_remap_layer(css_decl *dst, int n, int base)` |
| `image_kind` | function | `src/css_bg_layers.c:70` | `static int image_kind(const css_decl *d, int n)` |
| `next_item` | function | `src/css_bg_layers.c:41` | `static const char *next_item(const char *v)` |
| `one` | function | `src/css_bg_layers.c:33` | `static int one(css_decl *dst, int cap, int prop, int ival)` |
| `AUTO_REJECT` | macro | `src/css_box.c:1527` | `#define AUTO_REJECT` |
| `AUTO_RESET` | macro | `src/css_box.c:1529` | `#define AUTO_RESET` |
| `AUTO_RESET_NONE` | macro | `src/css_box.c:1533` | `#define AUTO_RESET_NONE` |
| `AUTO_VALUE` | macro | `src/css_box.c:1528` | `#define AUTO_VALUE` |
| `CSS_CALC_MAX_DEPTH` | macro | `src/css_box.c:829` | `#define CSS_CALC_MAX_DEPTH` |
| `CSS_MATHFN_MAX_ARGS` | macro | `src/css_box.c:833` | `#define CSS_MATHFN_MAX_ARGS` |
| `RELATIVE` | function | `src/css_box.c:64` | `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...` |
| `accepts` | function | `src/css_box.c:821` | `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...` |
| `calc_eval_em` | function | `src/css_box.c:1116` | `static int calc_eval_em(const char *v, size_t vlen, double *out_em)` |
| `calc_eval_full` | function | `src/css_box.c:1105` | `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,            ...` |
| `calc_eval_val` | function | `src/css_box.c:1098` | `static int calc_eval_val(const char *v, size_t vlen, calc_val *r)` |
| `calc_expr` | function | `src/css_box.c:1075` | `static int calc_expr(calc_parser *p, calc_val *out, int depth)` |
| `calc_fn_kind` | function | `src/css_box.c:1176` | `static int calc_fn_kind(calc_parser *p)` |
| `calc_match_fn` | function | `src/css_box.c:863` | `static int calc_match_fn(calc_parser *p, const char *name)` |
| `calc_mathfn` | function | `src/css_box.c:921` | `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)` |
| `calc_parser` | struct | `src/css_box.c:854` | `` |
| `calc_piecewise` | function | `src/css_box.c:890` | `static void calc_piecewise(const calc_val *args, int nargs, calc_val *out)` |
| `calc_skip_ws` | function | `src/css_box.c:856` | `static void calc_skip_ws(calc_parser *p)` |
| `calc_term` | function | `src/css_box.c:1046` | `static int calc_term(calc_parser *p, calc_val *out, int depth)` |
| `calc_unwrap` | function | `src/css_box.c:1124` | `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)` |
| `calc_val` | struct | `src/css_box.c:851` | `` |
| `calc_winner` | function | `src/css_box.c:903` | `static int calc_winner(const calc_val *args, int nargs, int kind, double basis)` |
| `cb_clip_inset` | function | `src/css_box.c:1420` | `int cb_clip_inset(const char *val, int px[4], int pm[4])` |
| `cb_copy_trim` | function | `src/css_box.c:26` | `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `cb_emit_len` | function | `src/css_box.c:1558` | `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val,                     int allow_...` |
| `cb_expand_box2` | function | `src/css_box.c:1732` | `int cb_expand_box2(const char *val, int slot_start, int slot_end,                        int allo...` |
| `cb_expand_grid_auto_cols` | function | `src/css_box.c:592` | `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap)` |
| `cb_expand_grid_template_cols` | function | `src/css_box.c:735` | `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)` |
| `cb_expand_grid_template_rows` | function | `src/css_box.c:761` | `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)` |
| `cb_fontsize_px_milli` | function | `src/css_box.c:142` | `int cb_fontsize_px_milli(const char *v)` |
| `cb_interp_align` | function | `src/css_box.c:55` | `int cb_interp_align(const char *v)` |
| `cb_interp_display` | function | `src/css_box.c:258` | `int cb_interp_display(const char *v)` |
| `cb_interp_fontsize_ex` | function | `src/css_box.c:77` | `int cb_interp_fontsize_ex(const char *v, int *abs_out)` |
| `cb_interp_gap` | function | `src/css_box.c:342` | `int cb_interp_gap(const char *v)` |
| `cb_interp_justify` | function | `src/css_box.c:349` | `int cb_interp_justify(const char *v)` |
| `cb_interp_len` | function | `src/css_box.c:1301` | `int cb_interp_len(const char *v, int allow_auto, int *out)` |
| `cb_interp_len_px` | function | `src/css_box.c:1294` | `int cb_interp_len_px(const char *v, double *px)` |
| `cb_interp_lineheight` | function | `src/css_box.c:154` | `int cb_interp_lineheight(const char *v)` |
| `cb_interp_lp` | function | `src/css_box.c:1454` | `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,                      int *out_px, ...` |
| `cb_interp_style` | function | `src/css_box.c:228` | `int cb_interp_style(const char *v)` |
| `cb_interp_textdeco` | function | `src/css_box.c:238` | `int cb_interp_textdeco(const char *v)` |
| `cb_interp_weight` | function | `src/css_box.c:218` | `int cb_interp_weight(const char *v)` |
| `cb_length_px` | function | `src/css_box.c:50` | `int cb_length_px(const char *v, double *px)` |
| `cb_lineheight_em_milli` | function | `src/css_box.c:204` | `int cb_lineheight_em_milli(const char *v, int line)` |
| `cb_math_bounds` | function | `src/css_box.c:1192` | `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi)` |
| `cb_math_length_px` | function | `src/css_box.c:1285` | `int cb_math_length_px(const char *v, double *px)` |
| `cb_math_pick` | function | `src/css_box.c:1246` | `int cb_math_pick(const char *prop, const char *v, double vw, double vh, char *out, size_t cap)` |
| `cb_parse_num` | function | `src/css_box.c:14` | `static int cb_parse_num(const char *s, double *out, const char **endp)` |
| `cb_starts_with_ci` | function | `src/css_box.c:381` | `static int cb_starts_with_ci(const char *s, const char *pre)` |
| `cb_value_em_milli` | function | `src/css_box.c:1380` | `int cb_value_em_milli(const char *v)` |
| `cb_value_lh_milli` | function | `src/css_box.c:1402` | `int cb_value_lh_milli(const char *v)` |
| `cb_wide_keyword` | function | `src/css_box.c:19` | `static int cb_wide_keyword(const char *v)` |
| `col_size_of` | function | `src/css_box.c:428` | `static int col_size_of(const char *tok)` |
| `count_one_repeat` | function | `src/css_box.c:490` | `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,                       ...` |
| `count_tracks` | function | `src/css_box.c:387` | `static int count_tracks(const char *s, size_t n)` |
| `expand_auto_fill` | function | `src/css_box.c:657` | `static int expand_auto_fill(const char *val, css_decl *dst, int cap)` |
| `font_units` | function | `src/css_box.c:73` | `static int font_units(double ratio)` |
| `interp_len` | function | `src/css_box.c:1659` | `* this file that might hand a token to interp_len (transitively: margin/padding/  * inset, flex-b...` |
| `lp3_of` | function | `src/css_box.c:1183` | `static cb_lp3 lp3_of(const calc_val *c)` |
| `pct_slot_of` | function | `src/css_box.c:1330` | `static int pct_slot_of(int slot)` |
| `pick_basis` | function | `src/css_box.c:1230` | `static double pick_basis(const char *prop, double vw, double vh)` |
| `px` | type_alias | `src/css_box.c:851` | `typedef struct calc_val { double px;` |
| `repeat` | function | `src/css_box.c:370` | `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill\|...) /...` |
| `resolve` | function | `src/css_box.c:426` | `* only columns resolve (spec/grid_tracks.md). */ static int track_size_of(const char *tok);` |
| `term` | function | `src/css_box.c:1461` | `* the same expression and failed closed on the percentage term (its property * may not accept one);` |
| `track_min_of` | function | `src/css_box.c:619` | `static int track_min_of(const char *tok)` |
| `track_minmax_min` | function | `src/css_box.c:395` | `static int track_minmax_min(const char *tok)` |
| `track_size_of` | function | `src/css_box.c:460` | `static int track_size_of(const char *tok)` |
| `walk_tracks` | function | `src/css_box.c:537` | `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)` |
| `apply_rule` | function | `src/css_cascade.c:145` | `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,               ...` |
| `apply_var_source` | function | `src/css_cascade.c:106` | `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,         ...` |
| `cand_cmp` | function | `src/css_cascade.c:16` | `static int cand_cmp(const void *pa, const void *pb)` |
| `cq_container_box` | function | `src/css_cascade.c:80` | `static void cq_container_box(const css_element *el, double *w, double *h)` |
| `cq_resolve_text` | function | `src/css_cascade.c:93` | `static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet)` |
| `css_custom_value` | function | `src/css_cascade.c:705` | `int css_custom_value(const css_sheet *sheet, const cvr_chain *vars, const char *name, char *out, ...` |
| `css_font_face_at` | function | `src/css_cascade.c:667` | `int css_font_face_at(const css_sheet *sheet, size_t i,                      char *family, size_t ...` |
| `css_font_face_count` | function | `src/css_cascade.c:663` | `size_t css_font_face_count(const css_sheet *sheet)` |
| `css_parse_inline` | function | `src/css_cascade.c:677` | `css_style css_parse_inline(const char *style, size_t len)` |
| `css_resolve` | function | `src/css_cascade.c:631` | `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,                   ...` |
| `css_resolve_el` | function | `src/css_cascade.c:292` | `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,                          ...` |
| `css_resolve_el_ex` | function | `src/css_cascade.c:297` | `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,                       ...` |
| `css_resolve_pseudo` | function | `src/css_cascade.c:314` | `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)` |
| `css_sheet_state_hit` | function | `src/css_cascade.c:699` | `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el)` |
| `css_sheet_uses_containers` | function | `src/css_cascade.c:681` | `int css_sheet_uses_containers(const css_sheet *sheet)` |
| `css_sheet_uses_counters` | function | `src/css_cascade.c:689` | `int css_sheet_uses_counters(const css_sheet *sheet)` |
| `css_style_of_decls` | function | `src/css_cascade.c:652` | `css_style css_style_of_decls(const css_decl *d, int n, const char (*urls)[CSS_URL_MAX], const cha...` |
| `fold_font_relative` | function | `src/css_cascade.c:193` | `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,                          ...` |
| `fold_size_bounds` | function | `src/css_cascade.c:272` | `static void fold_size_bounds(css_style *o, const int *wi, const int *ws, const int *wo,          ...` |
| `lp_at` | function | `src/css_cascade.c:256` | `static double lp_at(int px, int pm, double basis)` |
| `meet_bound` | function | `src/css_cascade.c:263` | `static void meet_bound(int *px, int *pm, const int bound[2], int is_max, double basis)` |
| `pseudo_of` | function | `src/css_cascade.c:304` | `static int pseudo_of(int which)` |
| `resolve_core` | function | `src/css_cascade.c:325` | `static css_style resolve_core(const css_sheet *sheet, const css_element *el,                     ...` |
| `CCH_ATTR_BUF` | macro | `src/css_chain.c:26` | `#define CCH_ATTR_BUF` |
| `CCH_ATTR_SPILL_MAX` | macro | `src/css_chain.c:27` | `#define CCH_ATTR_SPILL_MAX` |
| `CCH_CLASS_BUF` | macro | `src/css_chain.c:20` | `#define CCH_CLASS_BUF` |
| `CCH_CLASS_SPILL_MAX` | macro | `src/css_chain.c:24` | `#define CCH_CLASS_SPILL_MAX` |
| `CCH_ID_MAX` | macro | `src/css_chain.c:19` | `#define CCH_ID_MAX` |
| `CCH_MAX_ATTRS` | macro | `src/css_chain.c:25` | `#define CCH_MAX_ATTRS` |
| `CCH_MAX_CLASSES` | macro | `src/css_chain.c:21` | `#define CCH_MAX_CLASSES` |
| `CCH_TAG_MAX` | macro | `src/css_chain.c:18` | `#define CCH_TAG_MAX` |
| `capture_attrs` | function | `src/css_chain.c:122` | `static void capture_attrs(cch_node *node, lxb_dom_element_t *e)` |
| `cch_element_matches` | function | `src/css_chain.c:567` | `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)` |
| `cch_element_matches_any` | function | `src/css_chain.c:571` | `int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)` |
| `cch_element_matches_any_in` | function | `src/css_chain.c:575` | `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,             ...` |
| `cch_element_style` | function | `src/css_chain.c:547` | `css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)` |
| `cch_element_style_path` | function | `src/css_chain.c:474` | `css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,    ...` |
| `cch_element_style_vars` | function | `src/css_chain.c:401` | `css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,                  ...` |
| `cch_node` | struct | `src/css_chain.c:31` | `` |
| `cch_path` | struct | `src/css_chain.c:442` | `` |
| `cch_path_free` | function | `src/css_chain.c:467` | `void cch_path_free(cch_path *pa)` |
| `cch_path_new` | function | `src/css_chain.c:456` | `cch_path *cch_path_new(void)` |
| `cch_path_on_style` | function | `src/css_chain.c:450` | `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx)` |
| `cch_pseudo_style` | function | `src/css_chain.c:530` | `css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,             ...` |
| `cch_set_target` | function | `src/css_chain.c:589` | `int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)` |
| `cch_state_matters` | function | `src/css_chain.c:607` | `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now)` |
| `cch_state_of` | function | `src/css_chain.c:598` | `cch_state *cch_state_of(lxb_dom_node_t *doc_node)` |
| `chain` | function | `src/css_chain.c:350` | `* the ancestor chain (for descendant/child combinators), nth/nsib on every node * (so a zebra `tr:nth-child(even)...` |
| `cls_space` | function | `src/css_chain.c:53` | `static int cls_space(char c)` |
| `count_children` | function | `src/css_chain.c:301` | `static int count_children(lxb_dom_node_t *n)` |
| `demand` | function | `src/css_chain.c:352` | `* siblings of any of them load on demand (load_prev). Returns the subject css_element (&chain[0]....` |
| `element_style_ls` | function | `src/css_chain.c:408` | `static css_style element_style_ls(lxb_dom_element_t *el, const css_sheet *sheet,                 ...` |
| `fill_css_node` | function | `src/css_chain.c:187` | `static void fill_css_node(lxb_dom_element_t *e, cch_node *node)` |
| `fill_structure` | function | `src/css_chain.c:309` | `static void fill_structure(lxb_dom_node_t *n, css_element *e)` |
| `load_prev` | function | `src/css_chain.c:318` | `static const css_element *load_prev(const css_element *e)` |
| `matches_in` | function | `src/css_chain.c:552` | `static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope)` |
| `path_truncate` | function | `src/css_chain.c:460` | `static void path_truncate(cch_path *pa, int keep)` |
| `release_node` | function | `src/css_chain.c:101` | `static void release_node(cch_node *node)` |
| `release_nodes` | function | `src/css_chain.c:115` | `static void release_nodes(cch_node *nodes, int n)` |
| `shadow_top_encapsulated` | function | `src/css_chain.c:177` | `static int shadow_top_encapsulated(const lxb_dom_node_t *n)` |
| `sibling_position` | function | `src/css_chain.c:255` | `static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib)` |
| `sibling_type_position` | function | `src/css_chain.c:273` | `static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib)` |
| `tag` | type_alias | `src/css_chain.c:31` | `typedef struct cch_node { char tag[CCH_TAG_MAX];` |
| `CC_CALC_DEPTH` | macro | `src/css_color.c:221` | `#define CC_CALC_DEPTH` |
| `CC_CHANNEL_MAX` | macro | `src/css_color.c:23` | `#define CC_CHANNEL_MAX` |
| `CC_HSL_SCALE` | macro | `src/css_color.c:32` | `#define CC_HSL_SCALE` |
| `CC_NUMBER_MAX_DIGITS` | macro | `src/css_color.c:29` | `#define CC_NUMBER_MAX_DIGITS` |
| `CC_PERCENT_MAX` | macro | `src/css_color.c:24` | `#define CC_PERCENT_MAX` |
| `CC_PI` | macro | `src/css_color.c:577` | `#define CC_PI` |
| `CC_TOKEN_MAX` | macro | `src/css_color.c:20` | `#define CC_TOKEN_MAX` |
| `ascii_lower` | function | `src/css_color.c:119` | `static int ascii_lower(int c)` |
| `cc_cexpr` | function | `src/css_color.c:269` | `static int cc_cexpr(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cfactor` | function | `src/css_color.c:229` | `static int cc_cfactor(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cp` | struct | `src/css_color.c:224` | `` |
| `cc_cterm` | function | `src/css_color.c:250` | `static int cc_cterm(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cv` | struct | `src/css_color.c:223` | `` |
| `cc_cws` | function | `src/css_color.c:226` | `static void cc_cws(cc_cp *c)` |
| `cc_fold_calc` | function | `src/css_color.c:285` | `static int cc_fold_calc(const char **b, const char **e, char *buf, size_t cap)` |
| `cc_named` | struct | `src/css_color.c:34` | `` |
| `cc_pack` | function | `src/css_color.c:768` | `int cc_pack(cc_rgb c)` |
| `cc_parse` | function | `src/css_color.c:728` | `cc_status cc_parse(const char *token, cc_rgb *out)` |
| `cc_round` | function | `src/css_color.c:305` | `static long cc_round(double v)` |
| `cc_unpack` | function | `src/css_color.c:772` | `cc_rgb cc_unpack(int packed)` |
| `hex_val` | function | `src/css_color.c:123` | `static int hex_val(int c)` |
| `lab_comp` | function | `src/css_color.c:581` | `static int lab_comp(const char *b, const char *e, double pct_ref, int is_hue, double *out)` |
| `lab_to_rgb` | function | `src/css_color.c:627` | `static void lab_to_rgb(double L, double a, double b, cc_rgb *out)` |
| `named_cmp` | function | `src/css_color.c:681` | `static int named_cmp(const void *key, const void *element)` |
| `normalize` | function | `src/css_color.c:132` | `static int normalize(const char *token, char *out)` |
| `oklab_to_rgb` | function | `src/css_color.c:616` | `static void oklab_to_rgb(double L, double a, double b, cc_rgb *out)` |
| `parse_component` | function | `src/css_color.c:310` | `static int parse_component(const char *b, const char *e, int is_alpha, int *out)` |
| `parse_func` | function | `src/css_color.c:508` | `static int parse_func(const char *s, cc_rgb *out)` |
| `parse_hex` | function | `src/css_color.c:146` | `static int parse_hex(const char *s, cc_rgb *out)` |
| `parse_hsl_comp` | function | `src/css_color.c:343` | `static int parse_hsl_comp(const char *b, const char *e, int is_hue, int *out)` |
| `parse_lab_family` | function | `src/css_color.c:643` | `static int parse_lab_family(const char *s, cc_rgb *out)` |
| `parse_named` | function | `src/css_color.c:715` | `static int parse_named(const char *s, cc_rgb *out)` |
| `span` | function | `src/css_color.c:431` | `* span (when a slash is present) into ab/ae, and returns the component count,  * or -1. Bounded: ...` |
| `srgb_encode` | function | `src/css_color.c:609` | `static unsigned char srgb_encode(double lin)` |
| `strncmp` | function | `src/css_color.c:743` | `strncmp(buf, "oklab(", 6) == 0 \|\| strncmp(buf, "oklch(", 6) == 0)` |
| `v` | type_alias | `src/css_color.c:222` | `typedef struct cc_cv { double v;` |
| `CCM_NPROPS` | macro | `src/css_computed.c:383` | `#define CCM_NPROPS` |
| `LEN_FIELD` | macro | `src/css_computed.c:278` | `#define LEN_FIELD(NAME, FIELD, UNSET)` |
| `LP_FIELD` | macro | `src/css_computed.c:302` | `#define LP_FIELD(NAME, FIELD, SLOT, UNSET)` |
| `NAME` | function | `src/css_computed.c:279` | `static size_t NAME(const ccm_input *in, char *out, size_t cap)` |
| `NAME` | function | `src/css_computed.c:303` | `static size_t NAME(const ccm_input *in, char *out, size_t cap)` |
| `ccm_get` | function | `src/css_computed.c:385` | `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)` |
| `ccm_prop` | struct | `src/css_computed.c:351` | `` |
| `ccm_property_count` | function | `src/css_computed.c:400` | `size_t ccm_property_count(void)` |
| `ccm_property_name` | function | `src/css_computed.c:402` | `const char *ccm_property_name(size_t i)` |
| `ccm_ua_display` | function | `src/css_computed.c:57` | `const char *ccm_ua_display(const char *tag)` |
| `f_align_items` | function | `src/css_computed.c:177` | `static size_t f_align_items(const ccm_input *in, char *out, size_t cap)` |
| `f_background_color` | function | `src/css_computed.c:251` | `static size_t f_background_color(const ccm_input *in, char *out, size_t cap)` |
| `f_border_bottom_style` | function | `src/css_computed.c:331` | `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_left_style` | function | `src/css_computed.c:334` | `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_right_style` | function | `src/css_computed.c:328` | `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_style` | function | `src/css_computed.c:272` | `static size_t f_border_style(int v, char *out, size_t cap)` |
| `f_border_top_style` | function | `src/css_computed.c:325` | `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)` |
| `f_box_sizing` | function | `src/css_computed.c:156` | `static size_t f_box_sizing(const ccm_input *in, char *out, size_t cap)` |
| `f_clear` | function | `src/css_computed.c:136` | `static size_t f_clear(const ccm_input *in, char *out, size_t cap)` |
| `f_color` | function | `src/css_computed.c:246` | `static size_t f_color(const ccm_input *in, char *out, size_t cap)` |
| `f_cursor` | function | `src/css_computed.c:183` | `static size_t f_cursor(const ccm_input *in, char *out, size_t cap)` |
| `f_display` | function | `src/css_computed.c:110` | `static size_t f_display(const ccm_input *in, char *out, size_t cap)` |
| `f_display_own` | function | `src/css_computed.c:85` | `static size_t f_display_own(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_basis` | function | `src/css_computed.c:344` | `static size_t f_flex_basis(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_direction` | function | `src/css_computed.c:161` | `static size_t f_flex_direction(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_grow` | function | `src/css_computed.c:338` | `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_shrink` | function | `src/css_computed.c:341` | `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_wrap` | function | `src/css_computed.c:166` | `static size_t f_flex_wrap(const ccm_input *in, char *out, size_t cap)` |
| `f_float` | function | `src/css_computed.c:131` | `static size_t f_float(const ccm_input *in, char *out, size_t cap)` |
| `f_font_family` | function | `src/css_computed.c:210` | `static size_t f_font_family(const ccm_input *in, char *out, size_t cap)` |
| `f_font_size` | function | `src/css_computed.c:234` | `static size_t f_font_size(const ccm_input *in, char *out, size_t cap)` |
| `f_font_style` | function | `src/css_computed.c:199` | `static size_t f_font_style(const ccm_input *in, char *out, size_t cap)` |
| `f_font_weight` | function | `src/css_computed.c:203` | `static size_t f_font_weight(const ccm_input *in, char *out, size_t cap)` |
| `f_gap` | function | `src/css_computed.c:313` | `static size_t f_gap(const ccm_input *in, char *out, size_t cap)` |
| `f_height` | function | `src/css_computed.c:298` | `static size_t f_height(const ccm_input *in, char *out, size_t cap)` |
| `f_justify` | function | `src/css_computed.c:171` | `static size_t f_justify(const ccm_input *in, char *out, size_t cap)` |
| `f_line_height` | function | `src/css_computed.c:240` | `static size_t f_line_height(const ccm_input *in, char *out, size_t cap)` |
| `f_opacity` | function | `src/css_computed.c:259` | `static size_t f_opacity(const ccm_input *in, char *out, size_t cap)` |
| `f_overflow_x` | function | `src/css_computed.c:141` | `static size_t f_overflow_x(const ccm_input *in, char *out, size_t cap)` |
| `f_overflow_y` | function | `src/css_computed.c:146` | `static size_t f_overflow_y(const ccm_input *in, char *out, size_t cap)` |
| `f_position` | function | `src/css_computed.c:121` | `static size_t f_position(const ccm_input *in, char *out, size_t cap)` |
| `f_text_align` | function | `src/css_computed.c:151` | `static size_t f_text_align(const ccm_input *in, char *out, size_t cap)` |
| `f_text_transform` | function | `src/css_computed.c:194` | `static size_t f_text_transform(const ccm_input *in, char *out, size_t cap)` |
| `f_visibility` | function | `src/css_computed.c:126` | `static size_t f_visibility(const ccm_input *in, char *out, size_t cap)` |
| `f_white_space` | function | `src/css_computed.c:189` | `static size_t f_white_space(const ccm_input *in, char *out, size_t cap)` |
| `f_width` | function | `src/css_computed.c:295` | `static size_t f_width(const ccm_input *in, char *out, size_t cap)` |
| `f_z_index` | function | `src/css_computed.c:267` | `static size_t f_z_index(const ccm_input *in, char *out, size_t cap)` |
| `put` | function | `src/css_computed.c:9` | `static size_t put(char *out, size_t cap, const char *s)` |
| `put_enum` | function | `src/css_computed.c:50` | `static size_t put_enum(char *out, size_t cap, int v, const char *const *names, size_t n,         ...` |

Next: [SYMBOLS_p18.md](SYMBOLS_p18.md)
