# API (page 16 of 26)
Previous: [API_p15.md](API_p15.md)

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
Depends on: `include/doc_title.h`
- `is_ascii_space` (function) `src/doc_title.c:19` `static int is_ascii_space(unsigned c)`
- `is_bidi_control` (function) `src/doc_title.c:23` `static int is_bidi_control(uint32_t cp)`
- `lower` (function) `src/doc_title.c:28` `static unsigned lower(unsigned c)`
- `utf8_next` (function) `src/doc_title.c:62` `static size_t utf8_next(const unsigned char *s, size_t n, uint32_t *cp)` -- } else { b[0] = (unsigned char)(0xF0u | (cp >> 18)); b[1] = (unsigned char)(0x80u | ((cp >> 12) & 0x3Fu)); b[2] =...
- `char_ref` (function) `src/doc_title.c:83` `static size_t char_ref(const unsigned char *s, size_t n, uint32_t *cp)` -- A character reference at s[0] == '&'.
- `at_end_tag` (function) `src/doc_title.c:116` `static int at_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` -- } if (i == d0) return 0; if (i < n && s[i] == ';') ++i; cp = v; return i; } for (size_t k = 0; k < sizeof named /...
- `find_end_tag` (function) `src/doc_title.c:125` `static size_t find_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)`
- `dt_scan` (function) `src/doc_title.c:131` `int dt_scan(const char *html, size_t len, char *out, size_t cap)`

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
- `dom_mutation_count` (function) `src/dom.c:350` `uint64_t dom_mutation_count(const dom_index *idx)`
- `dom_set_focus` (function) `src/dom.c:354` `void dom_set_focus(dom_index *idx, dom_node_id node, int visible)`
- `dom_set_shadow_top` (function) `src/dom.c:363` `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on)`
- `dom_note_repaint` (function) `src/dom.c:369` `void dom_note_repaint(dom_index *idx)`
- `dom_set_sheet_off` (function) `src/dom.c:373` `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off)`
- `dom_sheet_off` (function) `src/dom.c:382` `int dom_sheet_off(const dom_index *idx, dom_node_id node)`
- `dom_node_count` (function) `src/dom.c:386` `size_t dom_node_count(const dom_index *idx)`
- `node_in_document` (function) `src/dom.c:394` `static int node_in_document(const lxb_dom_node_t *node)` -- 1 when `node` is in the document tree (its topmost ancestor is the document node).
- `dom_get_element_by_id` (function) `src/dom.c:400` `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)`
- `dom_is_connected` (function) `src/dom.c:406` `int dom_is_connected(const dom_index *idx, dom_node_id node)`
- `dom_get_connected_by_id` (function) `src/dom.c:412` `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)`
- `dom_get_tree_by_id` (function) `src/dom.c:416` `dom_node_id dom_get_tree_by_id(const dom_index *idx, const char *id)`
- `connected_by_id` (function) `src/dom.c:420` `static dom_node_id connected_by_id(const dom_index *idx, const char *id, int tree_only)`
- `copy_ids` (function) `src/dom.c:444` `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)`
- `dom_live_by_tag` (function) `src/dom.c:451` `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)`
- `dom_get_by_tag` (function) `src/dom.c:469` `size_t dom_get_by_tag(const dom_index *idx, const char *tag,
                      dom_node_id *o...`
- `dom_get_by_class` (function) `src/dom.c:478` `size_t dom_get_by_class(const dom_index *idx, const char *cls,
                        dom_node_i...`
- `id_of` (function) `src/dom.c:492` `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)` -- Complex selectors of one list kept on the stack; a longer list goes to the heap, up to the * anti-DoS cap (a page's...
- `parse_selector_list` (function) `src/dom.c:502` `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)` -- Parses a selector list "a, b, c" into up to cap css_sel.
- `node_matches_any` (function) `src/dom.c:544` `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,
         ...` -- s.order = (int)n; s.rule = 0; out[n++] = s; } } start = i + 1; } break; default: break; } } return n; } /* Nonzero...
- `count` (function) `src/dom.c:553` `* count (may exceed cap), and returns DOM_NODE_NONE. */
/* node_next, without entering a shadow r...`
- `qs_walk` (function) `src/dom.c:573` `static dom_node_id qs_walk(const dom_index *idx, dom_node_id root,
                           con...`
- `qs_list_parse` (function) `src/dom.c:610` `static void qs_list_parse(qs_list *q, const char *selector)`
- `qs_list_done` (function) `src/dom.c:623` `static void qs_list_done(qs_list *q)`
- `dom_query_selector` (function) `src/dom.c:627` `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,
                          ...`
- `dom_tree_query_selector` (function) `src/dom.c:637` `dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root, const char *selector)`
- `dom_tree_query_selector_all` (function) `src/dom.c:646` `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root,
                      ...`
- `dom_in_shadow_tree` (function) `src/dom.c:657` `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node)`
- `dom_query_selector_all` (function) `src/dom.c:664` `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,
                           ...`
- `dom_matches` (function) `src/dom.c:675` `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)`
- `dom_closest` (function) `src/dom.c:686` `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,
                        const cha...`
- `dom_document_position` (function) `src/dom.c:700` `size_t dom_document_position(const dom_index *idx, dom_node_id node)`
- `dom_precedes` (function) `src/dom.c:705` `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)`
- `dom_node_at` (function) `src/dom.c:710` `dom_node_id dom_node_at(const dom_index *idx, size_t position)`
- `dom_parent` (function) `src/dom.c:715` `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)`
- `dom_first_child` (function) `src/dom.c:725` `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)`
- `dom_next_sibling` (function) `src/dom.c:733` `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)`
- `dom_tag_name` (function) `src/dom.c:741` `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)`
- `dom_get_attribute` (function) `src/dom.c:752` `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,
                           ...`
- `dom_attribute_names` (function) `src/dom.c:774` `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,
                           con...`
- `tops_take` (function) `src/dom.c:798` `static int tops_take(lxb_dom_node_t *root, top_slot **out, size_t *count)`
- `tops_restore` (function) `src/dom.c:826` `static void tops_restore(top_slot *t, size_t count)`
- `dom_tree_text_content` (function) `src/dom.c:834` `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len)`
- `dom_text_content` (function) `src/dom.c:847` `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)`
- `dom_document_title` (function) `src/dom.c:873` `const char *dom_document_title(const dom_index *idx, size_t *len)`
- `dom_set_text_content` (function) `src/dom.c:886` `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,
                               ...`
- `dom_set_document_title` (function) `src/dom.c:924` `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)`
- `idx_push` (function) `src/dom.c:936` `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)` -- } dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len) { if (idx != NULL)...
- `dom_create_element` (function) `src/dom.c:954` `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)`
- `dom_append_child` (function) `src/dom.c:974` `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
- `dom_remove_child` (function) `src/dom.c:989` `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
- `dom_set_attribute` (function) `src/dom.c:998` `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,
                             const...`
- `dom_remove_attribute` (function) `src/dom.c:1028` `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)`
- `index_subtree` (function) `src/dom.c:1038` `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)` -- } return DOM_OK; } dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name) { if (idx !=...
- `dom_set_inner_html` (function) `src/dom.c:1048` `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,
                              con...`
- `ih_append` (function) `src/dom.c:1102` `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)`
- `ih_free` (function) `src/dom.c:1129` `static void ih_free(ih_acc *a)`
- `dom_get_inner_html` (function) `src/dom.c:1156` `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,
                           ...`
- `dom_insert_before` (function) `src/dom.c:1190` `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,
             ...`
- `dom_clone_node` (function) `src/dom.c:1208` `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)`
- `dom_move_children` (function) `src/dom.c:1228` `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,
               ...`
- `char_kind` (function) `src/dom.c:1262` `static int char_kind(const lxb_dom_node_t *n)`
- `handle_of` (function) `src/dom.c:1273` `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)` -- /* --- text and comment nodes (spec/dom.md 9) --- static int char_kind(const lxb_dom_node_t *n) { switch (n->type) {...
- `dom_node_kind` (function) `src/dom.c:1281` `int dom_node_kind(const dom_index *idx, dom_node_id node)`
- `dom_child_node` (function) `src/dom.c:1285` `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)`
- `dom_sibling_node` (function) `src/dom.c:1292` `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)`
- `same_tree` (function) `src/dom.c:1302` `static int same_tree(const lxb_dom_node_t *a, const lxb_dom_node_t *b)` -- Tree-local navigation (spec/js_dom.md 7k.3): a shadow root's top-level nodes are mirrored under the host to be...
- `tree_step` (function) `src/dom.c:1307` `static lxb_dom_node_t *tree_step(lxb_dom_node_t *c, int back, int elements)` -- Tree-local navigation (spec/js_dom.md 7k.3): a shadow root's top-level nodes are mirrored under the host to be...
- `dom_tree_child_node` (function) `src/dom.c:1314` `dom_node_id dom_tree_child_node(dom_index *idx, dom_node_id node, int last, int elements)`
- `dom_tree_child_count` (function) `src/dom.c:1320` `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements)`
- `dom_tree_sibling_node` (function) `src/dom.c:1327` `dom_node_id dom_tree_sibling_node(dom_index *idx, dom_node_id node, int prev, int elements)`
- `dom_create_char_node` (function) `src/dom.c:1340` `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,
         ...`
- `dom_handle_of_native` (function) `src/dom.c:1354` `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)`
- `dom_native_node` (function) `src/dom.c:1360` `const void *dom_native_node(const dom_index *idx, dom_node_id node)`
- `dom_take_template_content` (function) `src/dom.c:1364` `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)`
- `dom_set_custom_defined` (function) `src/dom.c:1382` `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)`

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

## src/ext_api.c
Depends on: `include/dnr_regex.h`, `include/ext_api.h`, `include/ext_buf.h`, `include/ext_menu.h`, `include/json_lite.h`, `include/webext.h`
- `dupn` (function) `src/ext_api.c:73` `static char *dupn(const char *s, size_t n)`
- `tab_of` (function) `src/ext_api.c:82` `static const xa_tabrec *tab_of(const xa_tabrec *v, size_t n, uint32_t id)`
- `tabs_free` (function) `src/ext_api.c:87` `static void tabs_free(xa_tablist *l)`
- `sl_free` (function) `src/ext_api.c:99` `static void sl_free(xa_sl *l)`
- `sl_add` (function) `src/ext_api.c:106` `static int sl_add(xa_sl *l, const char *s, size_t n)`
- `sl_has` (function) `src/ext_api.c:115` `static int sl_has(const xa_sl *l, const char *s)`
- `sl_from` (function) `src/ext_api.c:121` `static int sl_from(const jsl_doc *d, int node, xa_sl *l)` -- char **g = (char **)realloc(l->v, (l->n + 1) * sizeof *g); if (g == NULL) return -1; l->v = g; if ((l->v[l->n] =...
- `put_sl` (function) `src/ext_api.c:132` `static void put_sl(xb *b, const xa_sl *l)`
- `area_free` (function) `src/ext_api.c:138` `static void area_free(xa_area *a)`
- `cs_free` (function) `src/ext_api.c:144` `static void cs_free(xa_cs *c)`
- `rules_free` (function) `src/ext_api.c:156` `static void rules_free(xa_rules *r)`
- `ext_clear` (function) `src/ext_api.c:163` `static void ext_clear(xa_ext *x)`
- `xa_new` (function) `src/ext_api.c:179` `xa_state *xa_new(void)`
- `xa_free` (function) `src/ext_api.c:181` `void xa_free(xa_state *s)`
- `is_origin` (function) `src/ext_api.c:191` `static int is_origin(const char *p)` -- } xa_state *xa_new(void) { return (xa_state *)calloc(1, sizeof(xa_state)); } void xa_free(xa_state *s) { if (s ==...
- `version_ok` (function) `src/ext_api.c:196` `static int version_ok(const char *v, size_t n)` -- if (s == NULL) return; for (size_t i = 0; i < XA_MAX_EXTS; ++i) ext_clear(&s->e[i]); tabs_free(&s->prev); xa_tablist...
- `xa_add_ext` (function) `src/ext_api.c:204` `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len)`
- `ok_json` (function) `src/ext_api.c:248` `static void ok_json(xa_result *o, xb *b)`
- `fail` (function) `src/ext_api.c:254` `static int fail(xa_result *o, const char *msg)`
- `answer` (function) `src/ext_api.c:263` `static int answer(xa_result *o, const char *json)`
- `answer_b` (function) `src/ext_api.c:271` `static int answer_b(xa_result *o, xb *b)`
- `area_find` (function) `src/ext_api.c:279` `static long area_find(const xa_area *a, const char *k, size_t kl)`
- `put_kv` (function) `src/ext_api.c:285` `static void put_kv(xb *b, int *first, const char *k, size_t kl, const char *v, size_t vl)`
- `st_get` (function) `src/ext_api.c:293` `static int st_get(xa_area *a, const jsl_doc *d, int arg, xa_result *o)`
- `put_change` (function) `src/ext_api.c:331` `static void put_change(xb *ch, const char *k, size_t kl, const char *ov, size_t ol, const char *n...` -- if (v == NULL) { free(b.p); return -1; } put_kv(&b, &first, k, kl, v, vl); free(v); } } } else { free(b.p); return...
- `st_set` (function) `src/ext_api.c:341` `static int st_set(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)`
- `area_drop` (function) `src/ext_api.c:390` `static void area_drop(xa_area *a, long i)`
- `st_remove` (function) `src/ext_api.c:398` `static int st_remove(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)`
- `st_op` (function) `src/ext_api.c:413` `static int st_op(xa_area *a, const char *what, const jsl_doc *d, int a0, xa_result *o, xb *ch)`
- `storage` (function) `src/ext_api.c:421` `static int storage(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
- `covers` (function) `src/ext_api.c:465` `static int covers(const xa_sl *origins, const char *want)`
- `permissions` (function) `src/ext_api.c:483` `static int permissions(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
- `rules_has` (function) `src/ext_api.c:502` `static int rules_has(const xa_rules *r, long id)`
- `rules_get` (function) `src/ext_api.c:507` `static int rules_get(const xa_rules *r, const jsl_doc *d, int filter, xa_result *o)`
- `is_regex_rule` (function) `src/ext_api.c:525` `static int is_regex_rule(const char *json)`
- `rules_update` (function) `src/ext_api.c:528` `static int rules_update(xa_rules *r, const xa_rules *other, const jsl_doc *d, int opt, xa_result *o)` -- for (int c = jsl_first(d, ids); !want && c >= 0; c = jsl_next(d, c)) want = jsl_type_of(d, c) == JSL_NUMBER &&...
- `dnr` (function) `src/ext_api.c:590` `static int dnr(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
- `cs_find` (function) `src/ext_api.c:647` `static long cs_find(const xa_ext *x, int ns, const char *id)`
- `sources_from` (function) `src/ext_api.c:654` `static int sources_from(const jsl_doc *d, int a, xa_sl *l, uint32_t *code)` -- if (strcmp(what, "getMatchedRules") == 0) return answer(o, "{\"rulesMatchedInfo\":[]}"); if (strcmp(what...
- `cs_take` (function) `src/ext_api.c:672` `static int cs_take(const jsl_doc *d, int c, xa_cs *cs, const char **why)`
- `put_sources` (function) `src/ext_api.c:716` `static void put_sources(xb *b, const xa_sl *l, uint32_t code, int objs)` -- if (w != NULL) { int main = strcmp(w, "MAIN") == 0, user = strcmp(w, "USER_SCRIPT") == 0; if (!main && (cs->ns ==...
- `put_cs` (function) `src/ext_api.c:728` `static void put_cs(xb *b, const xa_cs *c, int manifest)`
- `cs_register` (function) `src/ext_api.c:759` `static int cs_register(xa_ext *x, const jsl_doc *d, int list, int update, int ns, xa_result *o)` -- if (c->js.n) { xb_puts(b, "\"js\":"); put_sources(b, &c->js, c->js_code, c->ns == XA_NS_USER); any = 1; } if...
- `wanted` (function) `src/ext_api.c:817` `static int wanted(const jsl_doc *d, int filter, const char *id)`
- `may_run` (function) `src/ext_api.c:829` `static int may_run(const xa_ext *x, const xa_tabrec *t, const char *url)` -- May x run code in the document at url of tab t: a host permission covers it, or activeTab was * granted and it is...
- `frame_url` (function) `src/ext_api.c:841` `static const char *frame_url(const xa_tabrec *t, const xa_framerec *f)` -- May x run code in the document at url of tab t: a host permission covers it, or activeTab was * granted and it is...
- `xa_may_inject` (function) `src/ext_api.c:845` `int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid)`
- `add_target` (function) `src/ext_api.c:856` `static void add_target(xa_result *o, uint32_t uid, uint32_t frame)`
- `inject` (function) `src/ext_api.c:866` `static int inject(const xa_state *s, const xa_ext *x, const jsl_doc *d, int det, int css, xa_resu...` -- executeScript / insertCSS / removeCSS: Chrome's InjectionDetails / CSSInjection. "code" is what * the worker built...
- `cs_list` (function) `src/ext_api.c:920` `static int cs_list(const xa_ext *x, const jsl_doc *d, int a0, int ns, xa_result *o)`
- `cs_unregister` (function) `src/ext_api.c:934` `static int cs_unregister(xa_ext *x, const jsl_doc *d, int a0, int ns, xa_result *o)`
- `scripting` (function) `src/ext_api.c:945` `static int scripting(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, ...`
- `registered` (function) `src/ext_api.c:958` `static int registered(xa_ext *x, const char *what, int ns, const jsl_doc *d, int args, xa_result *o)` -- static int scripting(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o) { int...
- `tab_visible` (function) `src/ext_api.c:974` `static int tab_visible(const xa_ext *x, const xa_tabrec *t)` -- Chrome: a tab's url and title are the extension's to see with "tabs" or a host permission * covering that URL.
- `put_tab` (function) `src/ext_api.c:984` `static void put_tab(xb *b, const xa_ext *x, const xa_tabrec *t)`
- `tab_passes` (function) `src/ext_api.c:1001` `static int tab_passes(const xa_ext *x, const xa_tabrec *t, const jsl_doc *d, int q)` -- xb_puts(b, head); xb_puts(b, t->active ? "\"active\":true,\"highlighted\":true,"...
- `tab_arg` (function) `src/ext_api.c:1028` `static const xa_tabrec *tab_arg(const xa_state *s, const jsl_doc *d, int a)` -- if (u >= 0) { int one = jsl_type_of(d, u) == JSL_STRING, hit = 0; for (int c = one ? u : jsl_first(d, u); c >= 0 &&...
- `tab_url` (function) `src/ext_api.c:1040` `static int tab_url(const char *u, size_t n, char **out)` -- A URL an extension may open in a tab (Chrome's tabs.create/update): an absolute http(s) or extension URL as given...
- `props_url` (function) `src/ext_api.c:1061` `static int props_url(const jsl_doc *d, int props, char **out)` -- size_t p = 0; while (p < n && u[p] != '?' && u[p] != '#') { if (u[p] == ':') return -1;   /* a scheme of its own...
- `put_new_tab` (function) `src/ext_api.c:1072` `static void put_new_tab(xb *b, const xa_state *s, const xa_ext *x, const char *url, int front)` -- The Tab tabs.create resolves with, before the window opened it: right of the active one.
- `tabs` (function) `src/ext_api.c:1093` `static int tabs(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d, int args,...`
- `tab_same` (function) `src/ext_api.c:1175` `static int tab_same(const xa_tabrec *a, const xa_tab *b)`
- `dups` (function) `src/ext_api.c:1184` `static char *dups(const char *t)`
- `xa_set_tabs` (function) `src/ext_api.c:1186` `int xa_set_tabs(xa_state *s, const xa_tab *t, size_t n)`
- `ev_open` (function) `src/ext_api.c:1231` `static void ev_open(evs *e, const char *name)`
- `ev_close` (function) `src/ext_api.c:1236` `static void ev_close(evs *e)`
- `put_nav` (function) `src/ext_api.c:1238` `static void put_nav(xb *b, uint32_t tab, uint32_t frame, const char *url)`
- `ev_nav` (function) `src/ext_api.c:1245` `static void ev_nav(evs *e, const char *name, uint32_t tab, uint32_t frame, const char *url)`
- `ev_updated` (function) `src/ext_api.c:1255` `static void ev_updated(evs *e, const xa_tabrec *t, const char *status, int url, int title)` -- tabs.onUpdated(id, {status, url, title}, tab): an address or title ext may not see is left out, * and with it an...
- `ev_tab` (function) `src/ext_api.c:1270` `static void ev_tab(evs *e, const xa_tabrec *o, const xa_tabrec *t)`
- `xa_tab_events` (function) `src/ext_api.c:1312` `char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len)`
- `xa_action_clicked` (function) `src/ext_api.c:1345` `char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len)`
- `notify` (function) `src/ext_api.c:1359` `static int notify(const xa_ext *x, const jsl_doc *d, int args, xa_result *o)` -- char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len) { if (len != NULL) *len = 0...
- `web_navigation` (function) `src/ext_api.c:1374` `static int web_navigation(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d,...` -- if (!sl_has(&x->perms, "notifications")) return fail(o, "notifications: the permission is missing"); const char *t =...
- `xa_grant_active_tab` (function) `src/ext_api.c:1398` `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id)`
- `xa_set_next_tab` (function) `src/ext_api.c:1414` `void xa_set_next_tab(xa_state *s, uint32_t id)`
- `xa_set_caller` (function) `src/ext_api.c:1418` `void xa_set_caller(xa_state *s, uint32_t tab)`
- `started` (function) `src/ext_api.c:1423` `static int started(const xa_state *s, xa_ext *x, xa_result *o)` -- x->grant_url = u; x->grant_id = id; return 0; } void xa_set_next_tab(xa_state *s, uint32_t id) { if (s != NULL)...
- `menus` (function) `src/ext_api.c:1437` `static int menus(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` -- static int started(const xa_state *s, xa_ext *x, xa_result *o) { if (s->caller != XA_CALLER_BG) return fail(o, "only...
- `action` (function) `src/ext_api.c:1453` `static int action(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, xa_...` -- return fail(o, "contextMenus: the permission is missing"); if (x->menu == NULL && (x->menu = xu_new()) == NULL)...
- `xa_action_view` (function) `src/ext_api.c:1464` `void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out)`
- `actions_follow` (function) `src/ext_api.c:1469` `static void actions_follow(xa_state *s, const xa_tabrec *o, const xa_tabrec *t)` -- if (tab != 0 && tab != UINT32_MAX && tab_of(s->tabs, s->ntabs, tab) == NULL) return fail(o, "action: no tab with...
- `xa_menu_rows` (function) `src/ext_api.c:1478` `size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap)`
- `xa_menu_clicked` (function) `src/ext_api.c:1482` `char *xa_menu_clicked(xa_state *s, uint16_t ext, const char *id, const xu_ctx *c, uint32_t tab, i...`
- `xa_call` (function) `src/ext_api.c:1503` `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out)`
- `xa_wire` (function) `src/ext_api.c:1546` `int xa_wire(xa_state *s, uint16_t ext, const char *d, size_t len, char **reply, size_t *rlen,
   ...`
- `xa_inject_message` (function) `src/ext_api.c:1591` `char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char...`
- `xa_result_free` (function) `src/ext_api.c:1610` `void xa_result_free(xa_result *r)`
- `xa_scripts_manifest` (function) `src/ext_api.c:1621` `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len)`
- `xa_net_state` (function) `src/ext_api.c:1634` `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size...`
- `put_u32` (function) `src/ext_api.c:1672` `static void put_u32(xb *b, size_t v)`
- `get_u32` (function) `src/ext_api.c:1677` `static uint32_t get_u32(const uint8_t *p)`
- `xa_storage_dump` (function) `src/ext_api.c:1681` `uint8_t *xa_storage_dump(const xa_state *s, uint16_t ext, size_t *len)`
- `xa_storage_restore` (function) `src/ext_api.c:1721` `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len)`


Next: [API_p17.md](API_p17.md)
