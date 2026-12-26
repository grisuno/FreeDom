# API (page 19 of 32)
Previous: [API_p18.md](API_p18.md)

## src/css_values.c
Depends on: `include/css.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`
- `cv_parse_num` (function) `src/css_values.c:11` `static int cv_parse_num(const char *s, double *out, const char **endp)`
- `light_dark_arg` (function) `src/css_values.c:24` `static int light_dark_arg(const char *v, char *buf, size_t cap, const char **end)` -- light-dark(<light>, <dark>) (CSS Color 5 section 6) at v: copies the LIGHT argument, trimmed, into buf.
- `is_light_dark` (function) `src/css_values.c:47` `static int is_light_dark(const char *v)`
- `parse_color_depth` (function) `src/css_values.c:55` `static int parse_color_depth(const char *v, int depth)`
- `cv_parse_color` (function) `src/css_values.c:87` `int cv_parse_color(const char *v)`
- `cv_interp_color` (function) `src/css_values.c:92` `int cv_interp_color(const char *v)`
- `cv_color_ok` (function) `src/css_values.c:97` `int cv_color_ok(int c)`
- `mix_arg` (function) `src/css_values.c:106` `static int mix_arg(const char *s, size_t n, double *pct, double *alpha, int *rgb, int depth)` -- One color-mix() argument `[<pct>] <color> [<pct>]` in s[0,n): its percentage (-1 when * absent) and its alpha in...
- `mix_solve` (function) `src/css_values.c:155` `static int mix_solve(const char *v, int depth, int *rgb_out, double *alpha_out)` -- color-mix(in <space>, c1 [p1], c2 [p2]) (CSS Color 5 §2): percentages normalised to 100, a sum under 100 scales the...
- `mix_color` (function) `src/css_values.c:216` `static int mix_color(const char *v, int depth)`
- `mix_alpha` (function) `src/css_values.c:224` `static int mix_alpha(const char *v, int depth)`
- `cv_bg_alpha_of` (function) `src/css_values.c:244` `int cv_bg_alpha_of(const char *v)`
- `fn_close` (function) `src/css_values.c:250` `static const char *fn_close(const char *open)` -- { if (p > v && (csel_ident_ch(p[-1]))) return 0; size_t n = strlen(name); for (size_t k = 0; k < n; ++k) if...
- `alpha_of_depth` (function) `src/css_values.c:260` `static int alpha_of_depth(const char *v, int depth)`
- `cv_interp_bg` (function) `src/css_values.c:387` `int cv_interp_bg(const char *v)`
- `cv_parse_color_t7` (function) `src/css_values.c:432` `int cv_parse_color_t7(const char *v)`
- `cv_text_color` (function) `src/css_values.c:449` `int cv_text_color(const char *v)`
- `cv_filter_scale` (function) `src/css_values.c:458` `double cv_filter_scale(int pct)`

## src/css_vars.c
Depends on: `include/css_select.h`, `include/css_vars.h`
- `name_hash` (function) `src/css_vars.c:12` `static size_t name_hash(const char *s, size_t n)`
- `dup_n` (function) `src/css_vars.c:21` `static char *dup_n(const char *s, size_t n)`
- `find_slot` (function) `src/css_vars.c:32` `static size_t find_slot(const cvr_table *t, const char *name, size_t nlen)` -- Index into t->slot where name lives, or the empty slot where it would go. * Requires t->nslot > t->n (the index is...
- `grow` (function) `src/css_vars.c:45` `static int grow(cvr_table *t)` -- Requires t->nslot > t->n (the index is never full). static size_t find_slot(const cvr_table *t, const char *name...
- `cvr_set` (function) `src/css_vars.c:67` `int cvr_set(cvr_table *t, const char *name, size_t nlen, const char *value, size_t vlen)`
- `cvr_get` (function) `src/css_vars.c:94` `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen)`
- `cvr_count` (function) `src/css_vars.c:100` `size_t cvr_count(const cvr_table *t)`
- `cvr_reset` (function) `src/css_vars.c:102` `void cvr_reset(cvr_table *t)`
- `cvr_free` (function) `src/css_vars.c:112` `void cvr_free(cvr_table *t)`
- `is_ws` (function) `src/css_vars.c:120` `static int is_ws(char c)`
- `without_important` (function) `src/css_vars.c:124` `static size_t without_important(const char *val, size_t n)` -- Length of val[0,n) once a trailing !important (optional blanks around the '!') * is removed, trailing blanks included.
- `cvr_collect_decls` (function) `src/css_vars.c:139` `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b)`
- `wide_keyword` (function) `src/css_vars.c:168` `static int wide_keyword(const char *v)` -- A stored value that is a CSS-wide keyword (Cascade 5 §7.3), compared whole and case-insensitively: 1 = initial /...
- `scope_get` (function) `src/css_vars.c:179` `static const char *scope_get(const cvr_scope *sc, const char *name, size_t nlen)`
- `env_value` (function) `src/css_vars.c:204` `static const char *env_value(const char *name, size_t n)` -- The value an env() name resolves to on this device class (CSS Environment Variables 1): a desktop window has no...
- `keep_apart` (function) `src/css_vars.c:216` `static int keep_apart(char *out, size_t outcap, size_t *o, size_t at)` -- Where a substitution meets other text the tokens stay apart (CSS Variables 1 section 3): 12 next to px * is a number...
- `resolve_rec` (function) `src/css_vars.c:225` `static int resolve_rec(const char *val, size_t vlen, char *out, size_t outcap,
                  ...`
- `cvr_resolve` (function) `src/css_vars.c:317` `int cvr_resolve(const char *val, char *out, size_t outcap, const cvr_scope *sc)`
- `cvr_lookup` (function) `src/css_vars.c:326` `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen)`

## src/data_refs.c
Depends on: `include/data_refs.h`
- `is_ws` (function) `src/data_refs.c:12` `static int is_ws(char c)`
- `lower` (function) `src/data_refs.c:13` `static int lower(char c)`
- `is_image_url` (function) `src/data_refs.c:15` `static int is_image_url(const char *s, size_t n)`
- `fnv` (function) `src/data_refs.c:21` `static uint64_t fnv(const char *s, size_t n, uint64_t h)`
- `dr_is_ref` (function) `src/data_refs.c:26` `int dr_is_ref(const char *s)`
- `dr_find` (function) `src/data_refs.c:28` `const char *dr_find(const dr_table *t, const char *ref)`
- `dr_add` (function) `src/data_refs.c:34` `const char *dr_add(dr_table *t, const char *url, size_t len)`
- `dr_clear` (function) `src/data_refs.c:62` `void dr_clear(dr_table *t)`
- `hex` (function) `src/data_refs.c:69` `static int hex(char c)`
- `escape` (function) `src/data_refs.c:76` `static size_t escape(const char *s, size_t i, size_t e, char *out, size_t *n)` -- Decodes the escape whose backslash is s[i] into out, never more bytes than it reads. * Index past it.
- `argument` (function) `src/data_refs.c:93` `static int argument(const char *s, size_t a, size_t e, char *buf, size_t *n, size_t *end)` -- Reads the url() argument that starts at s[a]: its unescaped content into buf (room for e - a) and * the index past...
- `ident_ch` (function) `src/data_refs.c:114` `static int ident_ch(char c)`
- `skip_token` (function) `src/data_refs.c:120` `static size_t skip_token(const char *s, size_t i, size_t e)` -- } if (q != '\0') ++j; while (j < e && is_ws(s[j])) ++j; if (j >= e || s[j] != ')') return -1; end = j + 1; return 0...
- `url_open` (function) `src/data_refs.c:134` `static size_t url_open(const char *s, size_t i, size_t e)` -- static size_t skip_token(const char *s, size_t i, size_t e) { if (s[i] == '/' && i + 1 < e && s[i + 1] == '*') { for...
- `may_hold` (function) `src/data_refs.c:141` `static int may_hold(const char *s, size_t n)` -- if (s[j] == '\\') { ++j; continue; } if (s[j] == s[i] || s[j] == '\n' || s[j] == '\r' || s[j] == '\f') return j + 1...
- `dr_lift` (function) `src/data_refs.c:147` `char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen)`
- `dr_expand` (function) `src/data_refs.c:181` `int dr_expand(const dr_table *t, const char *text, char *out, size_t cap)`

## src/data_url.c
Depends on: `include/data_url.h`
- `lower` (function) `src/data_url.c:16` `static int lower(char c)`
- `ci_starts_with` (function) `src/data_url.c:20` `static int ci_starts_with(const char *s, const char *prefix)`
- `du_is_data_url` (function) `src/data_url.c:28` `int du_is_data_url(const char *url)`
- `du_base64_payload` (function) `src/data_url.c:32` `du_status du_base64_payload(const char *url, const char **payload, size_t *payload_len)`
- `du_shape_ok` (function) `src/data_url.c:59` `du_status du_shape_ok(const char *url)`
- `b64_val` (function) `src/data_url.c:70` `static int b64_val(unsigned char c)` -- 0-63 for a base64 alphabet character, -1 otherwise.
- `du_base64_decode` (function) `src/data_url.c:79` `du_status du_base64_decode(const char *b64, size_t b64_len, uint8_t **out, size_t *out_len)`
- `hexval` (function) `src/data_url.c:117` `static int hexval(char c)`
- `ascii_ws` (function) `src/data_url.c:124` `static int ascii_ws(char c)`
- `ends_ci` (function) `src/data_url.c:129` `static int ends_ci(const char *s, size_t n, const char *suf)` -- } static int hexval(char c) { if (c >= '0' && c <= '9') return c - '0'; if (c >= 'a' && c <= 'f') return c - 'a' +...
- `du_decode` (function) `src/data_url.c:140` `du_status du_decode(const char *url, char *mime, size_t mime_cap, uint8_t **out, size_t *out_len)`

## src/dbg_core.c
Depends on: `include/dbg_core.h`
- `dbg_breaks_free` (function) `src/dbg_core.c:9` `void dbg_breaks_free(dbg_breaks *b)`
- `name_ok` (function) `src/dbg_core.c:15` `static int name_ok(const char *file, size_t n)`
- `find` (function) `src/dbg_core.c:21` `static size_t find(const dbg_breaks *b, const char *file, size_t n, int line)`
- `dbg_breaks_has` (function) `src/dbg_core.c:27` `int dbg_breaks_has(const dbg_breaks *b, const char *file, size_t flen, int line)`
- `dbg_breaks_toggle` (function) `src/dbg_core.c:31` `int dbg_breaks_toggle(dbg_breaks *b, const char *file, size_t flen, int line)`
- `dbg_breaks_write` (function) `src/dbg_core.c:47` `size_t dbg_breaks_write(const dbg_breaks *b, char *out, size_t cap)`
- `dbg_breaks_read` (function) `src/dbg_core.c:59` `int dbg_breaks_read(dbg_breaks *b, const char *text, size_t n)`
- `dbg_needs_depth` (function) `src/dbg_core.c:80` `int dbg_needs_depth(const dbg_stepper *s)`
- `step_done` (function) `src/dbg_core.c:84` `static int step_done(const dbg_stepper *s, const dbg_place *at)`
- `dbg_stmt` (function) `src/dbg_core.c:94` `dbg_why dbg_stmt(dbg_stepper *s, const dbg_place *at, int is_debugger_statement)`
- `dbg_go` (function) `src/dbg_core.c:106` `void dbg_go(dbg_stepper *s, int cmd, const dbg_place *at)`

## src/disk_store.c
Depends on: `include/disk_store.h`, `include/local_store.h`, `include/util.h`
- `fsync_dir` (function) `src/disk_store.c:32` `static void fsync_dir(const char *path)` -- Best-effort fsync of the directory holding path, for crash durability of the * rename.
- `map_ls` (function) `src/disk_store.c:50` `static ds_status map_ls(ls_status s)`
- `ds_write` (function) `src/disk_store.c:66` `ds_status ds_write(const char *path, const uint8_t key[LS_KEY_LEN], ls_aead aead,
               ...`
- `ds_read` (function) `src/disk_store.c:103` `ds_status ds_read(const char *path, const uint8_t key[LS_KEY_LEN],
                  uint8_t **ou...`
- `ds_free` (function) `src/disk_store.c:136` `void ds_free(uint8_t *buf, size_t len)`

## src/dnr.c
Depends on: `include/dnr.h`, `include/dnr_regex.h`, `include/header_ops.h`, `include/json_lite.h`, `include/request_policy.h`
- `act_rank` (function) `src/dnr.c:20` `static int act_rank(int a)`
- `dnr_type_from_name` (function) `src/dnr.c:67` `int dnr_type_from_name(const char *name)`
- `method_bit` (function) `src/dnr.c:73` `static unsigned method_bit(const char *m)`
- `grow` (function) `src/dnr.c:84` `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)`
- `arena_put` (function) `src/dnr.c:97` `static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower)`
- `dnr_new` (function) `src/dnr.c:110` `dnr_engine *dnr_new(void)`
- `dnr_rule_count` (function) `src/dnr.c:112` `size_t dnr_rule_count(const dnr_engine *e)`
- `hindex_free` (function) `src/dnr.c:114` `static void hindex_free(hindex *x)`
- `dnr_free` (function) `src/dnr.c:116` `void dnr_free(dnr_engine *e)`
- `ascii_printable` (function) `src/dnr.c:132` `static int ascii_printable(const char *s, size_t n)`
- `str_cmp` (function) `src/dnr.c:137` `static int str_cmp(const void *a, const void *b)`
- `parse_domains` (function) `src/dnr.c:140` `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...` -- free(e->rx); free(e); } /* --- parsing --- static int ascii_printable(const char *s, size_t n) { for (size_t i = 0...
- `parse_types` (function) `src/dnr.c:179` `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)`
- `parse_methods` (function) `src/dnr.c:199` `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)`
- `int_field` (function) `src/dnr.c:218` `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)`
- `parse_header_ops` (function) `src/dnr.c:230` `static int parse_header_ops(dnr_engine *e, const jsl_doc *d, int action, const char *key, ho_side...` -- The operations of one side of a modifyHeaders action.
- `parse_rule` (function) `src/dnr.c:252` `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)` -- size_t nl = 0, vl = 0; const char *op = jsl_get_str(d, c, "operation"), *name = jsl_str(d, jsl_get(d, c, "header")...
- `dnr_add_rules` (function) `src/dnr.c:347` `long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)`
- `fnv` (function) `src/dnr.c:373` `static uint64_t fnv(const char *s, size_t n)`
- `is_tok` (function) `src/dnr.c:379` `static int is_tok(char c)`
- `hput` (function) `src/dnr.c:381` `static int hput(hindex *x, uint64_t h, uint32_t rule_i)`
- `hkey_cmp` (function) `src/dnr.c:389` `static int hkey_cmp(const void *a, const void *b)`
- `hlower` (function) `src/dnr.c:395` `static size_t hlower(const hindex *x, uint64_t h)`
- `best_token` (function) `src/dnr.c:405` `static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl)` -- if (x->h != y->h) return x->h < y->h ? -1 : 1; return (x->rule > y->rule) - (x->rule < y->rule); } static size_t...
- `dnr_finish` (function) `src/dnr.c:421` `int dnr_finish(dnr_engine *e)`
- `is_sep` (function) `src/dnr.c:459` `static int is_sep(unsigned char c)`
- `fold` (function) `src/dnr.c:464` `static unsigned char fold(unsigned char c, int cs)`
- `glob_at` (function) `src/dnr.c:468` `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...` -- Wildcard match of body (`*`, `^`, literals) against u[s0..n): single-star backtracking, * O(n*m) at worst. lead: an...
- `host_range` (function) `src/dnr.c:487` `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)` -- if (trail || s == n) return 1; } else { unsigned char c = (unsigned char)body[p]; if (c == '*') { sp = ++p; ss = s...
- `filter_match` (function) `src/dnr.c:507` `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)`
- `dnr_url_filter_match` (function) `src/dnr.c:521` `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)`
- `list_has` (function) `src/dnr.c:551` `static int list_has(const dnr_engine *e, const dlist *l, const char *host)`
- `rule_matches` (function) `src/dnr.c:568` `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)`
- `consider` (function) `src/dnr.c:587` `static void consider(best *b, const rule *r)`
- `eval_rule` (function) `src/dnr.c:598` `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...` -- Ties go to the earliest rule: the indexed and the brute-force passes visit rules in * different orders and must give...
- `lookup` (function) `src/dnr.c:611` `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...`
- `host_suffixes` (function) `src/dnr.c:615` `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...`
- `collect` (function) `src/dnr.c:624` `static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow)`
- `host_of` (function) `src/dnr.c:648` `static int host_of(const char *url, char *out)`
- `ctx_init` (function) `src/dnr.c:656` `static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method)`
- `decide` (function) `src/dnr.c:672` `static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow)`
- `dnr_decide` (function) `src/dnr.c:724` `dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)`
- `dnr_decide_slow` (function) `src/dnr.c:726` `dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)`
- `dnr_redirect_paths` (function) `src/dnr.c:728` `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)`
- `mod_cmp` (function) `src/dnr.c:742` `static int mod_cmp(const void *a, const void *b)`
- `header_ops` (function) `src/dnr.c:749` `static size_t header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok...`
- `dnr_header_ops` (function) `src/dnr.c:788` `size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, v...`
- `dnr_header_ops_slow` (function) `src/dnr.c:793` `size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ...`

## src/dnr_redirect.c
Depends on: `include/dnr_redirect.h`
- `put` (function) `src/dnr_redirect.c:13` `static void put(obuf *o, const char *s, size_t n)`
- `putch` (function) `src/dnr_redirect.c:20` `static void putch(obuf *o, char c)`
- `put_pct` (function) `src/dnr_redirect.c:22` `static void put_pct(obuf *o, unsigned char c)`
- `alnum` (function) `src/dnr_redirect.c:28` `static int alnum(unsigned char c)`
- `put_param` (function) `src/dnr_redirect.c:31` `static void put_param(obuf *o, const char *s, size_t n)` -- o->p[o->n] = '\0'; } static void putch(obuf *o, char c) { put(o, &c, 1); } static void put_pct(obuf *o, unsigned...
- `put_piece` (function) `src/dnr_redirect.c:41` `static void put_piece(obuf *o, const char *s, size_t n, const char *ends)` -- static int alnum(unsigned char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <=...
- `usable` (function) `src/dnr_redirect.c:50` `static int usable(const char *u)` -- else put_pct(o, c); } } /* A piece of a URL: what is not printable ASCII, and the marks of `ends`, go...
- `str_member` (function) `src/dnr_redirect.c:61` `static int str_member(const jsl_doc *d, int obj, const char *key, const char **s, size_t *n)` -- } /* An absolute address a request may be sent to: printable, a known scheme, a host. static int usable(const char...
- `host_ok` (function) `src/dnr_redirect.c:68` `static int host_ok(const char *s, size_t n)`
- `port_ok` (function) `src/dnr_redirect.c:75` `static int port_ok(const char *s, size_t n)`
- `parse_query_transform` (function) `src/dnr_redirect.c:85` `static int parse_query_transform(const jsl_doc *d, int q, obuf *o)`
- `parse_transform` (function) `src/dnr_redirect.c:111` `static int parse_transform(const jsl_doc *d, int t, obuf *o)`
- `drd_parse` (function) `src/dnr_redirect.c:139` `int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap)`
- `span` (function) `src/dnr_redirect.c:180` `static piece span(const char *a, const char *b)`
- `next_rec` (function) `src/dnr_redirect.c:183` `static char next_rec(const char **p, piece *v)` -- +i;                                   /* s[n] is the NUL: a trailing '\' fails below if (s[i] == '\\') continue; if...
- `same` (function) `src/dnr_redirect.c:193` `static int same(piece a, piece b)`
- `param_key` (function) `src/dnr_redirect.c:195` `static piece param_key(piece v)`
- `transform_query` (function) `src/dnr_redirect.c:203` `static void transform_query(const char *plan, piece q, obuf *o)` -- p = e + 1; return k; } static int same(piece a, piece b) { return a.n == b.n && memcmp(a.s, b.s, a.n) == 0; } static...
- `apply_transform` (function) `src/dnr_redirect.c:252` `static int apply_transform(const char *plan, const char *url, obuf *o)`
- `apply_regex` (function) `src/dnr_redirect.c:307` `static int apply_regex(const char *plan, const drx *re, const char *url, obuf *o)`
- `drd_apply` (function) `src/dnr_redirect.c:324` `int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t ...`

## src/dnr_regex.c
Depends on: `include/dnr_regex.h`
- `lower` (function) `src/dnr_regex.c:52` `static int lower(int c)`
- `is_word` (function) `src/dnr_regex.c:53` `static int is_word(int c)`
- `new_node` (function) `src/dnr_regex.c:57` `static int new_node(parser *ps, uint8_t type)`
- `new_class` (function) `src/dnr_regex.c:67` `static int new_class(parser *ps)`
- `set_bit` (function) `src/dnr_regex.c:74` `static void set_bit(cls *c, int b)`
- `has_bit` (function) `src/dnr_regex.c:75` `static int has_bit(const cls *c, int b)`
- `perl_class` (function) `src/dnr_regex.c:78` `static int perl_class(cls *c, char e)` -- return (int)r->nn++; } static int new_class(parser *ps) { drx *r = ps->r; if (r->nc == r->ccap) { ps->err =...
- `hexv` (function) `src/dnr_regex.c:91` `static int hexv(char c)`
- `byte_escape` (function) `src/dnr_regex.c:98` `static int byte_escape(parser *ps)` -- else if (k == 's') { set_bit(&t, '\t'); set_bit(&t, '\n'); set_bit(&t, '\f'); set_bit(&t, '\r'); set_bit(&t, ' '); }...
- `fold_class` (function) `src/dnr_regex.c:122` `static void fold_class(cls *c)` -- Folds a set for case-insensitive matching: the text is lowered, so a letter in either case * must be present lowered.
- `parse_class` (function) `src/dnr_regex.c:127` `static int parse_class(parser *ps)`
- `leaf_class` (function) `src/dnr_regex.c:165` `static int leaf_class(parser *ps, char e)`
- `leaf_byte` (function) `src/dnr_regex.c:175` `static int leaf_byte(parser *ps, int b)`
- `leaf_assert` (function) `src/dnr_regex.c:181` `static int leaf_assert(parser *ps, int k)`
- `pair` (function) `src/dnr_regex.c:187` `static int pair(parser *ps, uint8_t type, int a, int b)`
- `parse_atom` (function) `src/dnr_regex.c:195` `static int parse_atom(parser *ps, unsigned depth)`
- `parse_count` (function) `src/dnr_regex.c:247` `static int parse_count(parser *ps, unsigned *mn, unsigned *mx)` -- {n}, {n,}, {n,m} at ps->i: 1 and the bounds, 0 when it is not a repetition (a literal '{'), * -1 on a bad count.
- `parse_rep` (function) `src/dnr_regex.c:269` `static int parse_rep(parser *ps, unsigned depth)`
- `parse_cat` (function) `src/dnr_regex.c:300` `static int parse_cat(parser *ps, unsigned depth)`
- `parse_alt` (function) `src/dnr_regex.c:311` `static int parse_alt(parser *ps, unsigned depth)`
- `top_items` (function) `src/dnr_regex.c:324` `static void top_items(const drx *r, int ni, int *out, size_t *n, size_t cap)`
- `find_literal` (function) `src/dnr_regex.c:331` `static void find_literal(drx *r)`
- `emit` (function) `src/dnr_regex.c:353` `static int emit(drx *r, uint8_t op, uint8_t arg, int x, int y)`
- `gen` (function) `src/dnr_regex.c:359` `static int gen(drx *r, int ni)`
- `drx_free` (function) `src/dnr_regex.c:412` `void drx_free(drx *r)`
- `compile` (function) `src/dnr_regex.c:420` `static drx_status compile(const char *pat, size_t len, int case_sensitive, int save, drx **out)`
- `drx_compile` (function) `src/dnr_regex.c:448` `drx_status drx_compile(const char *pat, size_t len, int case_sensitive, drx **out)`
- `drx_compile_groups` (function) `src/dnr_regex.c:452` `drx_status drx_compile_groups(const char *pat, size_t len, int case_sensitive, drx **out)`
- `drx_groups` (function) `src/dnr_regex.c:456` `int drx_groups(const drx *r)`
- `assert_holds` (function) `src/dnr_regex.c:460` `static int assert_holds(int k, const unsigned char *t, size_t len, size_t pos)`
- `add` (function) `src/dnr_regex.c:481` `static int add(vm *v, int *l, size_t *ln, int pc, size_t pos, uint32_t g)` -- Follows the epsilon closure of pc at text position pos (visit generation g) into list l. * 1 when MATCH is reached.
- `has_run` (function) `src/dnr_regex.c:502` `static int has_run(const drx *r, const char *lit, size_t ln, const unsigned char *t, size_t len)` -- const instr *in = &v->r->prog[p]; switch (in->op) { case I_MATCH: return 1; case I_JMP: v->stack[sp++] = in->x...
- `has_literal` (function) `src/dnr_regex.c:511` `static int has_literal(const drx *r, const unsigned char *t, size_t len)`
- `drx_search` (function) `src/dnr_regex.c:519` `int drx_search(const drx *r, const char *text, size_t len)`
- `push` (function) `src/dnr_regex.c:567` `static int push(walk *w, int pc, size_t pos)`
- `walk_from` (function) `src/dnr_regex.c:580` `static int walk_from(const drx *r, const unsigned char *t, size_t len, size_t start, unsigned cha...`
- `drx_match` (function) `src/dnr_regex.c:614` `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS])`
- `bt_node` (function) `src/dnr_regex.c:637` `static int bt_node(bt *b, int ni, size_t pos, const kont *k)`
- `bt_rep` (function) `src/dnr_regex.c:662` `static int bt_rep(bt *b, const node *x, int ni, int count, size_t pos, const kont *next)` -- } case N_ASSERT: return assert_holds(x->c, b->t, b->len, pos) ? bt_cont(b, pos, k) : 0; case N_CAT: { kont nk = {...
- `bt_cont` (function) `src/dnr_regex.c:671` `static int bt_cont(bt *b, size_t pos, const kont *k)`
- `drx_search_slow` (function) `src/dnr_regex.c:681` `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at)`

## src/doc_title.c
Depends on: `include/doc_title.h`, `include/utf8_step.h`
- `is_ascii_space` (function) `src/doc_title.c:21` `static int is_ascii_space(unsigned c)`
- `lower` (function) `src/doc_title.c:25` `static unsigned lower(unsigned c)`
- `utf8_next` (function) `src/doc_title.c:59` `static size_t utf8_next(const unsigned char *s, size_t n, uint32_t *cp)` -- } else { b[0] = (unsigned char)(0xF0u | (cp >> 18)); b[1] = (unsigned char)(0x80u | ((cp >> 12) & 0x3Fu)); b[2] =...
- `char_ref` (function) `src/doc_title.c:68` `static size_t char_ref(const unsigned char *s, size_t n, uint32_t *cp)` -- A character reference at s[0] == '&'.
- `at_end_tag` (function) `src/doc_title.c:101` `static int at_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` -- } if (i == d0) return 0; if (i < n && s[i] == ';') ++i; cp = v; return i; } for (size_t k = 0; k < sizeof named /...
- `find_end_tag` (function) `src/doc_title.c:110` `static size_t find_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)`
- `dt_scan` (function) `src/doc_title.c:116` `int dt_scan(const char *html, size_t len, char *out, size_t cap)`

## src/dom.c
Depends on: `include/css_chain.h`, `include/css_select.h`, `include/dom.h`, `include/flat_tree.h`, `include/html_parse.h`, `include/util.h`
- `to_lower_buf` (function) `src/dom.c:34` `static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap)` -- #include <stdint.h> #include <stdlib.h> #include <string.h> #include <lexbor/dom/dom.h> #include...
- `ptr_hash` (function) `src/dom.c:46` `static size_t ptr_hash(const void *p)`
- `sm_entry_append` (function) `src/dom.c:71` `static int sm_entry_append(sm_entry *e, dom_node_id id)`
- `sm_grow` (function) `src/dom.c:83` `static int sm_grow(strmap *m)`
- `sm_put` (function) `src/dom.c:100` `static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id)`
- `sm_find` (function) `src/dom.c:128` `static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen)`
- `sm_free` (function) `src/dom.c:140` `static void sm_free(strmap *m)`
- `pm_grow` (function) `src/dom.c:167` `static int pm_grow(ptrmap *m)`
- `pm_put` (function) `src/dom.c:184` `static int pm_put(ptrmap *m, const void *key, dom_node_id id)`
- `pm_get` (function) `src/dom.c:201` `static int pm_get(const ptrmap *m, const void *key, dom_node_id *out)`
- `pm_free` (function) `src/dom.c:212` `static void pm_free(ptrmap *m)`
- `node_next` (function) `src/dom.c:237` `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` -- size_t                count; size_t                cap;      /* capacity of nodes[] (grows when JS creates nodes)...
- `valid` (function) `src/dom.c:247` `static int valid(const dom_index *idx, dom_node_id n)`
- `index_element` (function) `src/dom.c:259` `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)` -- A handle that is an ELEMENT: every element-only operation (tag, attributes, selectors, innerHTML, being a parent)...
- `dom_build` (function) `src/dom.c:296` `dom_status dom_build(const hp_document *doc, dom_index **out)`
- `dom_free` (function) `src/dom.c:338` `void dom_free(dom_index *idx)`
- `dom_quirks` (function) `src/dom.c:350` `int dom_quirks(const dom_index *idx)`
- `dom_mutation_count` (function) `src/dom.c:354` `uint64_t dom_mutation_count(const dom_index *idx)`
- `dom_set_focus` (function) `src/dom.c:358` `void dom_set_focus(dom_index *idx, dom_node_id node, int visible)`
- `dom_is_shadow_top` (function) `src/dom.c:367` `int dom_is_shadow_top(const dom_index *idx, dom_node_id node)`
- `dom_set_shadow_top` (function) `src/dom.c:369` `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on)`
- `dom_note_repaint` (function) `src/dom.c:375` `void dom_note_repaint(dom_index *idx)`
- `dom_set_sheet_off` (function) `src/dom.c:379` `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off)`
- `dom_sheet_off` (function) `src/dom.c:388` `int dom_sheet_off(const dom_index *idx, dom_node_id node)`
- `dom_node_count` (function) `src/dom.c:392` `size_t dom_node_count(const dom_index *idx)`
- `node_in_document` (function) `src/dom.c:400` `static int node_in_document(const lxb_dom_node_t *node)` -- 1 when `node` is in the document tree (its topmost ancestor is the document node).
- `dom_get_element_by_id` (function) `src/dom.c:406` `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)`
- `dom_is_connected` (function) `src/dom.c:412` `int dom_is_connected(const dom_index *idx, dom_node_id node)`
- `dom_get_connected_by_id` (function) `src/dom.c:418` `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)`
- `dom_get_tree_by_id` (function) `src/dom.c:422` `dom_node_id dom_get_tree_by_id(const dom_index *idx, const char *id)`
- `connected_by_id` (function) `src/dom.c:426` `static dom_node_id connected_by_id(const dom_index *idx, const char *id, int tree_only)`
- `copy_ids` (function) `src/dom.c:450` `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)`
- `dom_live_by_tag` (function) `src/dom.c:457` `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)`
- `dom_get_by_tag` (function) `src/dom.c:475` `size_t dom_get_by_tag(const dom_index *idx, const char *tag,
                      dom_node_id *o...`
- `dom_get_by_class` (function) `src/dom.c:484` `size_t dom_get_by_class(const dom_index *idx, const char *cls,
                        dom_node_i...`
- `id_of` (function) `src/dom.c:498` `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)` -- Complex selectors of one list kept on the stack; a longer list goes to the heap, up to the * anti-DoS cap (a page's...
- `parse_selector_list` (function) `src/dom.c:508` `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)` -- Parses a selector list "a, b, c" into up to cap css_sel.
- `node_matches_any` (function) `src/dom.c:550` `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,
         ...` -- s.order = (int)n; s.rule = 0; out[n++] = s; } } start = i + 1; } break; default: break; } } return n; } /* Nonzero...
- `count` (function) `src/dom.c:559` `* count (may exceed cap), and returns DOM_NODE_NONE. */
/* node_next, without entering a shadow r...`
- `qs_walk` (function) `src/dom.c:579` `static dom_node_id qs_walk(const dom_index *idx, dom_node_id root,
                           con...`
- `qs_list_parse` (function) `src/dom.c:616` `static void qs_list_parse(qs_list *q, const char *selector)`
- `qs_list_done` (function) `src/dom.c:629` `static void qs_list_done(qs_list *q)`
- `dom_query_selector` (function) `src/dom.c:633` `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,
                          ...`
- `dom_tree_query_selector` (function) `src/dom.c:643` `dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root, const char *selector)`
- `dom_tree_query_selector_all` (function) `src/dom.c:652` `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root,
                      ...`
- `dom_in_shadow_tree` (function) `src/dom.c:663` `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node)`
- `dom_query_selector_all` (function) `src/dom.c:670` `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,
                           ...`
- `dom_matches` (function) `src/dom.c:681` `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)`
- `dom_closest` (function) `src/dom.c:692` `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,
                        const cha...`
- `dom_document_position` (function) `src/dom.c:706` `size_t dom_document_position(const dom_index *idx, dom_node_id node)`
- `dom_precedes` (function) `src/dom.c:711` `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)`
- `dom_node_at` (function) `src/dom.c:716` `dom_node_id dom_node_at(const dom_index *idx, size_t position)`
- `dom_parent` (function) `src/dom.c:721` `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)`
- `dom_first_child` (function) `src/dom.c:731` `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)`
- `dom_next_sibling` (function) `src/dom.c:739` `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)`
- `dom_tag_name` (function) `src/dom.c:747` `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)`
- `dom_get_attribute` (function) `src/dom.c:758` `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,
                           ...`
- `drop_host_marks` (function) `src/dom.c:785` `static size_t drop_host_marks(char *s, size_t n)` -- The engine keeps notes about shadow scopes in attributes of this prefix (spec/js_dom.md 7k.1).
- `dom_attribute_names` (function) `src/dom.c:799` `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,
                           con...`
- `tops_take` (function) `src/dom.c:824` `static int tops_take(lxb_dom_node_t *root, top_slot **out, size_t *count)`
- `tops_restore` (function) `src/dom.c:852` `static void tops_restore(top_slot *t, size_t count)`
- `dom_tree_text_content` (function) `src/dom.c:860` `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len)`
- `dom_text_content` (function) `src/dom.c:873` `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)`
- `dom_document_title` (function) `src/dom.c:899` `const char *dom_document_title(const dom_index *idx, size_t *len)`
- `dom_set_text_content` (function) `src/dom.c:912` `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,
                               ...`
- `dom_set_document_title` (function) `src/dom.c:950` `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)`
- `idx_push` (function) `src/dom.c:962` `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)` -- } dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len) { if (idx != NULL)...
- `created` (function) `src/dom.c:980` `static dom_status created(dom_index *idx, lxb_dom_element_t *el, const char *lower, size_t tlen, ...`
- `dom_create_element` (function) `src/dom.c:990` `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)`
- `dom_create_element_ns` (function) `src/dom.c:994` `dom_status dom_create_element_ns(dom_index *idx, dom_ns ns, const char *tag, dom_node_id *out_id)`
- `dom_namespace` (function) `src/dom.c:1011` `dom_ns dom_namespace(const dom_index *idx, dom_node_id node)`
- `dom_append_child` (function) `src/dom.c:1017` `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
- `dom_remove_child` (function) `src/dom.c:1032` `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
- `dom_set_attribute` (function) `src/dom.c:1041` `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,
                             const...`
- `dom_remove_attribute` (function) `src/dom.c:1071` `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)`
- `index_subtree` (function) `src/dom.c:1081` `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)` -- } return DOM_OK; } dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name) { if (idx !=...
- `dom_set_inner_html` (function) `src/dom.c:1091` `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,
                              con...`
- `ih_append` (function) `src/dom.c:1145` `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)`
- `ih_free` (function) `src/dom.c:1172` `static void ih_free(ih_acc *a)`
- `dom_get_inner_html` (function) `src/dom.c:1199` `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,
                           ...`
- `dom_insert_before` (function) `src/dom.c:1233` `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,
             ...`
- `dom_clone_node` (function) `src/dom.c:1251` `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)`
- `dom_move_children` (function) `src/dom.c:1271` `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,
               ...`
- `char_kind` (function) `src/dom.c:1305` `static int char_kind(const lxb_dom_node_t *n)`
- `handle_of` (function) `src/dom.c:1316` `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)` -- /* --- text and comment nodes (spec/dom.md 9) --- static int char_kind(const lxb_dom_node_t *n) { switch (n->type) {...
- `dom_node_kind` (function) `src/dom.c:1324` `int dom_node_kind(const dom_index *idx, dom_node_id node)`
- `dom_child_node` (function) `src/dom.c:1328` `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)`
- `dom_sibling_node` (function) `src/dom.c:1335` `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)`
- `same_tree` (function) `src/dom.c:1345` `static int same_tree(const lxb_dom_node_t *a, const lxb_dom_node_t *b)` -- Tree-local navigation (spec/js_dom.md 7k.3): a shadow root's top-level nodes are mirrored under the host to be...
- `tree_step` (function) `src/dom.c:1350` `static lxb_dom_node_t *tree_step(lxb_dom_node_t *c, int back, int elements)` -- Tree-local navigation (spec/js_dom.md 7k.3): a shadow root's top-level nodes are mirrored under the host to be...
- `dom_tree_child_node` (function) `src/dom.c:1357` `dom_node_id dom_tree_child_node(dom_index *idx, dom_node_id node, int last, int elements)`
- `dom_tree_child_count` (function) `src/dom.c:1363` `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements)`
- `dom_tree_sibling_node` (function) `src/dom.c:1370` `dom_node_id dom_tree_sibling_node(dom_index *idx, dom_node_id node, int prev, int elements)`
- `dom_create_char_node` (function) `src/dom.c:1383` `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,
         ...`
- `dom_handle_of_native` (function) `src/dom.c:1397` `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)`
- `dom_native_node` (function) `src/dom.c:1403` `const void *dom_native_node(const dom_index *idx, dom_node_id node)`
- `dom_take_template_content` (function) `src/dom.c:1407` `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)`
- `dom_set_custom_defined` (function) `src/dom.c:1425` `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)`

## src/dom_debug.c
Depends on: `include/box_style.h`, `include/css.h`, `include/dom_debug.h`, `include/flex_layout.h`, `include/page_view.h`
- `dd_putc` (function) `src/dom_debug.c:31` `static void dd_putc(dd_cursor *c, char ch)`
- `dd_emit` (function) `src/dom_debug.c:36` `static void dd_emit(dd_cursor *c, const char *s, size_t len)`
- `dd_puts` (function) `src/dom_debug.c:40` `static void dd_puts(dd_cursor *c, const char *s)`
- `dd_printf` (function) `src/dom_debug.c:48` `static void dd_printf(dd_cursor *c, const char *fmt, ...)` -- Formats short fixed fields (ints, hex colours, fixed tokens) only; the variable hostile fields go through dd_field.
- `dd_w` (function) `src/dom_debug.c:80` `static int dd_w(int v)` -- A border/outline width or radius that is unset (PV_LEN_UNSET) or negative reads as * 0 ("no border"); otherwise the...
- `dd_color` (function) `src/dom_debug.c:83` `static void dd_color(dd_cursor *c, int rgb)` -- A border/outline width or radius that is unset (PV_LEN_UNSET) or negative reads as * 0 ("no border"); otherwise the...
- `dd_display_name` (function) `src/dom_debug.c:88` `static const char *dd_display_name(int d)`
- `dd_justify_name` (function) `src/dom_debug.c:96` `static const char *dd_justify_name(int j)`
- `dd_align_name` (function) `src/dom_debug.c:108` `static const char *dd_align_name(int a)`
- `dd_position_name` (function) `src/dom_debug.c:118` `static const char *dd_position_name(int p)`
- `dd_visibility_name` (function) `src/dom_debug.c:129` `static const char *dd_visibility_name(int v)`
- `dd_mix_blend_name` (function) `src/dom_debug.c:137` `static const char *dd_mix_blend_name(int m)`
- `dd_overflow_name` (function) `src/dom_debug.c:157` `static const char *dd_overflow_name(int o)`
- `dd_cursor_name` (function) `src/dom_debug.c:166` `static const char *dd_cursor_name(int c)`
- `dd_text_overflow_name` (function) `src/dom_debug.c:199` `static const char *dd_text_overflow_name(int t)`
- `dd_inset` (function) `src/dom_debug.c:204` `static int dd_inset(int v)` -- case CSS_CUR_PROGRESS:    return "progress"; case CSS_CUR_NO_DROP:     return "no-drop"; case CSS_CUR_VERTICAL_TEXT...
- `dd_object_fit_name` (function) `src/dom_debug.c:208` `static const char *dd_object_fit_name(int o)`
- `dd_image_rendering_name` (function) `src/dom_debug.c:219` `static const char *dd_image_rendering_name(int r)`
- `dd_border_style_name` (function) `src/dom_debug.c:228` `static const char *dd_border_style_name(int s)`
- `dd_box_line` (function) `src/dom_debug.c:261` `static void dd_box_line(dd_cursor *c, size_t id, const pv_box_def *b)`
- `dd_block_line` (function) `src/dom_debug.c:323` `static void dd_block_line(dd_cursor *c, size_t i, const rd_block *b)`
- `dd_format` (function) `src/dom_debug.c:402` `size_t dd_format(const rd_doc *doc, char *out, size_t cap)`
- `dd_format_css` (function) `src/dom_debug.c:434` `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap)` -- } dd_puts(&c, "[blocks]\n"); for (size_t i = 0; i < nblocks; ++i) { const rd_block *b = rd_at(doc, i); if (b !=...

## src/download.c
Depends on: `include/download.h`, `include/pdf_export.h`
- `lc` (function) `src/download.c:15` `static int lc(int c)` -- download — pure helpers for "save this resource to disk".
- `ci_find` (function) `src/download.c:21` `static const char *ci_find(const char *hay, const char *needle)` -- #include "pdf_export.h"   /* pe_safe_basename: the single audited sanitizer #include <ctype.h> #include <stdint.h>...
- `media_type` (function) `src/download.c:35` `static void media_type(const char *content_type, char *buf, size_t bufsz)` -- Writes the lowercased media type of content_type (the part before ';', with * surrounding spaces trimmed) into buf.
- `ends_with` (function) `src/download.c:49` `static int ends_with(const char *s, const char *tail)`
- `dl_is_text` (function) `src/download.c:54` `int dl_is_text(const char *content_type)`
- `dl_is_text_path` (function) `src/download.c:65` `int dl_is_text_path(const char *path)`
- `escape_to` (function) `src/download.c:83` `static size_t escape_to(char *o, const char *s, size_t n)`
- `dl_text_page` (function) `src/download.c:97` `char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len)`
- `dl_image_page` (function) `src/download.c:124` `char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, siz...`
- `dl_is_image_page` (function) `src/download.c:164` `int dl_is_image_page(const char *html, size_t len)`
- `b64_value` (function) `src/download.c:170` `static int b64_value(char c)`
- `dl_original` (function) `src/download.c:177` `char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len)`
- `dl_should_download` (function) `src/download.c:226` `int dl_should_download(const char *content_type, const char *content_disposition)`
- `dl_ext_for_type` (function) `src/download.c:237` `const char *dl_ext_for_type(const char *content_type)`
- `copy_span` (function) `src/download.c:264` `static void copy_span(const char *src, const char *end, char *buf, size_t bufsz)` -- { "application/xhtml+xml",  ".html" }, { "text/plain",            ".txt"  }, { "image/png",             ".png"  }, {...
- `extract_disposition_name` (function) `src/download.c:275` `static int extract_disposition_name(const char *cd, char *buf, size_t bufsz)` -- Extracts a filename candidate from a Content-Disposition value into buf.
- `extract_url_name` (function) `src/download.c:313` `static int extract_url_name(const char *url, char *buf, size_t bufsz)` -- Extracts the last path segment of url (without ?query or #fragment) into buf. * Returns 1 if a non-empty candidate...
- `has_extension` (function) `src/download.c:327` `static int has_extension(const char *name)` -- Does name already carry an extension (a '.' past the first byte with at least * one character after it)?
- `dl_pick_name` (function) `src/download.c:332` `dl_status dl_pick_name(const char *url, const char *content_disposition,
                       c...`
- `dl_build_path` (function) `src/download.c:374` `dl_status dl_build_path(const char *dir, const char *name, char *out, size_t outsz)`
- `dl_check_size` (function) `src/download.c:392` `dl_status dl_check_size(size_t len)`

## src/exact_key.c
Depends on: `include/exact_key.h`
- `ek_init` (function) `src/exact_key.c:6` `void ek_init(ek_key *k)`
- `ek_reset` (function) `src/exact_key.c:13` `void ek_reset(ek_key *k)`
- `ek_put` (function) `src/exact_key.c:19` `void ek_put(ek_key *k, const void *p, size_t len)`
- `ek_equal` (function) `src/exact_key.c:36` `int ek_equal(const ek_key *a, const ek_key *b)`
- `ek_swap` (function) `src/exact_key.c:41` `void ek_swap(ek_key *a, ek_key *b)`
- `ek_free` (function) `src/exact_key.c:48` `void ek_free(ek_key *k)`

## src/ext_action.c
Depends on: `include/css_color.h`, `include/data_url.h`, `include/ext_action.h`, `include/ext_buf.h`, `include/webext.h`
- `dup_n` (function) `src/ext_action.c:36` `static char *dup_n(const char *s, size_t n)`
- `label` (function) `src/ext_action.c:44` `static char *label(const char *s, size_t max)` -- rec      base, all;         /* the manifest's; the calls without a tab rec     *tabs; size_t   n, cap; uint64_t...
- `package_path` (function) `src/ext_action.c:58` `static char *package_path(const char *s, int query, int *oom)` -- A file of the package as the API names it: "a.png", "/a.png", "./a.png" or its extension URL.
- `text_of` (function) `src/ext_action.c:82` `static const char *text_of(const jsl_doc *d, int node)` -- size_t pl = strcspn(s, "?#"), n = query ? strlen(s) : pl; if (n > 1024) return NULL; for (size_t i = pl; i < n; ++i)...
- `pick_icon` (function) `src/ext_action.c:89` `static const char *pick_icon(const jsl_doc *d, int node)` -- if (!ok) return NULL; p = dup_n(s, n); if (p == NULL) *oom = 1; return p; } /* A string without NUL inside. static...
- `icon_drop` (function) `src/ext_action.c:106` `static void icon_drop(rec *r)`
- `rec_clear` (function) `src/ext_action.c:115` `static void rec_clear(rec *r)`
- `manifest_rec` (function) `src/ext_action.c:123` `static int manifest_rec(rec *r, const jsl_doc *d, int root)`
- `xc_new` (function) `src/ext_action.c:140` `xc_action *xc_new(const jsl_doc *d, int root)`
- `xc_free` (function) `src/ext_action.c:146` `void xc_free(xc_action *a)`
- `tab_rec` (function) `src/ext_action.c:155` `static const rec *tab_rec(const xc_action *a, uint32_t tab)`
- `level` (function) `src/ext_action.c:161` `static const rec *level(const xc_action *a, uint32_t tab, unsigned what)` -- if (a == NULL) return; rec_clear(&a->base); rec_clear(&a->all); for (size_t i = 0; i < a->n; ++i)...
- `own_rec` (function) `src/ext_action.c:169` `static rec *own_rec(xc_action *a, uint32_t tab)` -- static const rec *tab_rec(const xc_action *a, uint32_t tab) { for (size_t i = 0; tab != 0 && i < a->n; ++i) if...
- `xc_tab_load` (function) `src/ext_action.c:187` `void xc_tab_load(xc_action *a, uint32_t tab)`
- `xc_tab_reset` (function) `src/ext_action.c:194` `int xc_tab_reset(xc_action *a, uint32_t tab, int gone)`
- `declare` (function) `src/ext_action.c:213` `static void declare(rec *r, unsigned what, int on)` -- int some = r->old != 0; r->has &= ~r->old; r->old = 0; r->loading = 0; return some; } rec_clear(&a->tabs[i])...
- `contrast` (function) `src/ext_action.c:219` `static uint32_t contrast(uint32_t bg)` -- rec_clear(&a->tabs[i]); a->tabs[i] = a->tabs[--a->n]; return 1; } return 0; } /* r declares what from now on, or no...
- `xc_view_of` (function) `src/ext_action.c:224` `void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out)`
- `takes_id` (function) `src/ext_action.c:247` `static int takes_id(const char *what)`
- `xc_call_tab` (function) `src/ext_action.c:253` `uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args)`
- `color_of` (function) `src/ext_action.c:262` `static int color_of(const jsl_doc *d, int node, uint32_t *out)` -- static const char *const v[] = { "enable", "disable", "show", "hide" }; for (size_t i = 0; i < 4; ++i) if...
- `set_text` (function) `src/ext_action.c:286` `static int set_text(xc_action *a, uint32_t tab, unsigned what, const jsl_doc *d, int v, const cha...`
- `set_color` (function) `src/ext_action.c:305` `static int set_color(xc_action *a, uint32_t tab, unsigned what, const jsl_doc *d, int v, const ch...`
- `pixels_of` (function) `src/ext_action.c:317` `static uint8_t *pixels_of(const jsl_doc *d, int node, int *w, int *h)` -- } static int set_color(xc_action *a, uint32_t tab, unsigned what, const jsl_doc *d, int v, const char **why) {...
- `set_icon` (function) `src/ext_action.c:330` `static int set_icon(xc_action *a, uint32_t tab, const jsl_doc *d, int det, const char **why)`
- `done` (function) `src/ext_action.c:354` `static int done(char **json, xb *b)`
- `say` (function) `src/ext_action.c:360` `static int say(char **json, const char *text, int quoted)`
- `say_color` (function) `src/ext_action.c:367` `static int say_color(char **json, uint32_t c)`
- `xc_call` (function) `src/ext_action.c:373` `int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed...`


Next: [API_p20.md](API_p20.md)
