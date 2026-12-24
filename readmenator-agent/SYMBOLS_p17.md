# Symbols (page 17 of 36)
Previous: [SYMBOLS_p16.md](SYMBOLS_p16.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `fn_close` | function | `src/css_values.c:250` | `static const char *fn_close(const char *open)` |
| `is_light_dark` | function | `src/css_values.c:47` | `static int is_light_dark(const char *v)` |
| `light_dark_arg` | function | `src/css_values.c:24` | `static int light_dark_arg(const char *v, char *buf, size_t cap, const char **end)` |
| `mix_alpha` | function | `src/css_values.c:224` | `static int mix_alpha(const char *v, int depth)` |
| `mix_arg` | function | `src/css_values.c:106` | `static int mix_arg(const char *s, size_t n, double *pct, double *alpha, int *rgb, int depth)` |
| `mix_color` | function | `src/css_values.c:216` | `static int mix_color(const char *v, int depth)` |
| `mix_solve` | function | `src/css_values.c:155` | `static int mix_solve(const char *v, int depth, int *rgb_out, double *alpha_out)` |
| `parse_color_depth` | function | `src/css_values.c:55` | `static int parse_color_depth(const char *v, int depth)` |
| `cvr_collect_decls` | function | `src/css_vars.c:139` | `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b)` |
| `cvr_count` | function | `src/css_vars.c:100` | `size_t cvr_count(const cvr_table *t)` |
| `cvr_free` | function | `src/css_vars.c:112` | `void cvr_free(cvr_table *t)` |
| `cvr_get` | function | `src/css_vars.c:94` | `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen)` |
| `cvr_lookup` | function | `src/css_vars.c:326` | `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen)` |
| `cvr_reset` | function | `src/css_vars.c:102` | `void cvr_reset(cvr_table *t)` |
| `cvr_resolve` | function | `src/css_vars.c:317` | `int cvr_resolve(const char *val, char *out, size_t outcap, const cvr_scope *sc)` |
| `cvr_set` | function | `src/css_vars.c:67` | `int cvr_set(cvr_table *t, const char *name, size_t nlen, const char *value, size_t vlen)` |
| `dup_n` | function | `src/css_vars.c:21` | `static char *dup_n(const char *s, size_t n)` |
| `env_value` | function | `src/css_vars.c:204` | `static const char *env_value(const char *name, size_t n)` |
| `find_slot` | function | `src/css_vars.c:32` | `static size_t find_slot(const cvr_table *t, const char *name, size_t nlen)` |
| `grow` | function | `src/css_vars.c:45` | `static int grow(cvr_table *t)` |
| `is_ws` | function | `src/css_vars.c:120` | `static int is_ws(char c)` |
| `keep_apart` | function | `src/css_vars.c:216` | `static int keep_apart(char *out, size_t outcap, size_t *o, size_t at)` |
| `name_hash` | function | `src/css_vars.c:12` | `static size_t name_hash(const char *s, size_t n)` |
| `resolve_rec` | function | `src/css_vars.c:225` | `static int resolve_rec(const char *val, size_t vlen, char *out, size_t outcap,                   ...` |
| `scope_get` | function | `src/css_vars.c:179` | `static const char *scope_get(const cvr_scope *sc, const char *name, size_t nlen)` |
| `wide_keyword` | function | `src/css_vars.c:168` | `static int wide_keyword(const char *v)` |
| `without_important` | function | `src/css_vars.c:124` | `static size_t without_important(const char *val, size_t n)` |
| `IMG_LEN` | macro | `src/data_refs.c:10` | `#define IMG_LEN` |
| `argument` | function | `src/data_refs.c:93` | `static int argument(const char *s, size_t a, size_t e, char *buf, size_t *n, size_t *end)` |
| `dr_add` | function | `src/data_refs.c:34` | `const char *dr_add(dr_table *t, const char *url, size_t len)` |
| `dr_clear` | function | `src/data_refs.c:62` | `void dr_clear(dr_table *t)` |
| `dr_expand` | function | `src/data_refs.c:181` | `int dr_expand(const dr_table *t, const char *text, char *out, size_t cap)` |
| `dr_find` | function | `src/data_refs.c:28` | `const char *dr_find(const dr_table *t, const char *ref)` |
| `dr_is_ref` | function | `src/data_refs.c:26` | `int dr_is_ref(const char *s)` |
| `dr_lift` | function | `src/data_refs.c:147` | `char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen)` |
| `escape` | function | `src/data_refs.c:76` | `static size_t escape(const char *s, size_t i, size_t e, char *out, size_t *n)` |
| `fnv` | function | `src/data_refs.c:21` | `static uint64_t fnv(const char *s, size_t n, uint64_t h)` |
| `hex` | function | `src/data_refs.c:69` | `static int hex(char c)` |
| `ident_ch` | function | `src/data_refs.c:114` | `static int ident_ch(char c)` |
| `is_image_url` | function | `src/data_refs.c:15` | `static int is_image_url(const char *s, size_t n)` |
| `is_ws` | function | `src/data_refs.c:12` | `static int is_ws(char c)` |
| `lower` | function | `src/data_refs.c:13` | `static int lower(char c)` |
| `may_hold` | function | `src/data_refs.c:141` | `static int may_hold(const char *s, size_t n)` |
| `skip_token` | function | `src/data_refs.c:120` | `static size_t skip_token(const char *s, size_t i, size_t e)` |
| `url_open` | function | `src/data_refs.c:134` | `static size_t url_open(const char *s, size_t i, size_t e)` |
| `ascii_ws` | function | `src/data_url.c:124` | `static int ascii_ws(char c)` |
| `b64_val` | function | `src/data_url.c:70` | `static int b64_val(unsigned char c)` |
| `ci_starts_with` | function | `src/data_url.c:20` | `static int ci_starts_with(const char *s, const char *prefix)` |
| `du_base64_decode` | function | `src/data_url.c:79` | `du_status du_base64_decode(const char *b64, size_t b64_len, uint8_t **out, size_t *out_len)` |
| `du_base64_payload` | function | `src/data_url.c:32` | `du_status du_base64_payload(const char *url, const char **payload, size_t *payload_len)` |
| `du_decode` | function | `src/data_url.c:140` | `du_status du_decode(const char *url, char *mime, size_t mime_cap, uint8_t **out, size_t *out_len)` |
| `du_is_data_url` | function | `src/data_url.c:28` | `int du_is_data_url(const char *url)` |
| `du_shape_ok` | function | `src/data_url.c:59` | `du_status du_shape_ok(const char *url)` |
| `ends_ci` | function | `src/data_url.c:129` | `static int ends_ci(const char *s, size_t n, const char *suf)` |
| `hexval` | function | `src/data_url.c:117` | `static int hexval(char c)` |
| `lower` | function | `src/data_url.c:16` | `static int lower(char c)` |
| `_POSIX_C_SOURCE` | macro | `src/disk_store.c:11` | `#define _POSIX_C_SOURCE` |
| `ds_free` | function | `src/disk_store.c:136` | `void ds_free(uint8_t *buf, size_t len)` |
| `ds_read` | function | `src/disk_store.c:103` | `ds_status ds_read(const char *path, const uint8_t key[LS_KEY_LEN],                   uint8_t **ou...` |
| `ds_write` | function | `src/disk_store.c:66` | `ds_status ds_write(const char *path, const uint8_t key[LS_KEY_LEN], ls_aead aead,                ...` |
| `fsync_dir` | function | `src/disk_store.c:32` | `static void fsync_dir(const char *path)` |
| `map_ls` | function | `src/disk_store.c:50` | `static ds_status map_ls(ls_status s)` |
| `DNR_HOST_MAX` | macro | `src/dnr.c:14` | `#define DNR_HOST_MAX` |
| `DNR_MAX_EXTS` | macro | `src/dnr.c:12` | `#define DNR_MAX_EXTS` |
| `DNR_MAX_HEADER_RULES` | macro | `src/dnr.c:537` | `#define DNR_MAX_HEADER_RULES` |
| `DNR_MAX_REGEX_RULES` | macro | `src/dnr.c:13` | `#define DNR_MAX_REGEX_RULES` |
| `DNR_RULES_FILE` | macro | `src/dnr.c:15` | `#define DNR_RULES_FILE` |
| `act_rank` | function | `src/dnr.c:20` | `static int act_rank(int a)` |
| `arena_put` | function | `src/dnr.c:97` | `static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower)` |
| `ascii_printable` | function | `src/dnr.c:132` | `static int ascii_printable(const char *s, size_t n)` |
| `best` | struct | `src/dnr.c:585` | `` |
| `best_token` | function | `src/dnr.c:405` | `static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl)` |
| `collect` | function | `src/dnr.c:624` | `static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow)` |
| `consider` | function | `src/dnr.c:587` | `static void consider(best *b, const rule *r)` |
| `ctx` | struct | `src/dnr.c:541` | `` |
| `ctx_init` | function | `src/dnr.c:656` | `static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method)` |
| `decide` | function | `src/dnr.c:672` | `static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow)` |
| `dlist` | struct | `src/dnr.c:26` | `` |
| `dnr_add_rules` | function | `src/dnr.c:347` | `long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)` |
| `dnr_decide` | function | `src/dnr.c:724` | `dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)` |
| `dnr_decide_slow` | function | `src/dnr.c:726` | `dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)` |
| `dnr_engine` | struct | `src/dnr.c:45` | `` |
| `dnr_finish` | function | `src/dnr.c:421` | `int dnr_finish(dnr_engine *e)` |
| `dnr_free` | function | `src/dnr.c:116` | `void dnr_free(dnr_engine *e)` |
| `dnr_header_ops` | function | `src/dnr.c:788` | `size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, v...` |
| `dnr_header_ops_slow` | function | `src/dnr.c:793` | `size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ...` |
| `dnr_new` | function | `src/dnr.c:110` | `dnr_engine *dnr_new(void)` |
| `dnr_redirect_paths` | function | `src/dnr.c:728` | `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)` |
| `dnr_rule_count` | function | `src/dnr.c:112` | `size_t dnr_rule_count(const dnr_engine *e)` |
| `dnr_type_from_name` | function | `src/dnr.c:67` | `int dnr_type_from_name(const char *name)` |
| `dnr_url_filter_match` | function | `src/dnr.c:521` | `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)` |
| `eval_rule` | function | `src/dnr.c:598` | `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...` |
| `filter_match` | function | `src/dnr.c:507` | `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)` |
| `fnv` | function | `src/dnr.c:373` | `static uint64_t fnv(const char *s, size_t n)` |
| `fold` | function | `src/dnr.c:464` | `static unsigned char fold(unsigned char c, int cs)` |
| `glob_at` | function | `src/dnr.c:468` | `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...` |
| `grow` | function | `src/dnr.c:84` | `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)` |
| `h` | type_alias | `src/dnr.c:40` | `typedef struct hkey { uint64_t h;` |
| `header_ops` | function | `src/dnr.c:749` | `static size_t header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok...` |
| `hindex` | struct | `src/dnr.c:43` | `` |
| `hindex_free` | function | `src/dnr.c:114` | `static void hindex_free(hindex *x)` |
| `hkey` | struct | `src/dnr.c:41` | `` |
| `hkey_cmp` | function | `src/dnr.c:389` | `static int hkey_cmp(const void *a, const void *b)` |
| `hlower` | function | `src/dnr.c:395` | `static size_t hlower(const hindex *x, uint64_t h)` |
| `host_of` | function | `src/dnr.c:648` | `static int host_of(const char *url, char *out)` |
| `host_range` | function | `src/dnr.c:487` | `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)` |
| `host_suffixes` | function | `src/dnr.c:615` | `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...` |
| `hput` | function | `src/dnr.c:381` | `static int hput(hindex *x, uint64_t h, uint32_t rule_i)` |
| `int_field` | function | `src/dnr.c:218` | `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)` |
| `is_sep` | function | `src/dnr.c:459` | `static int is_sep(unsigned char c)` |
| `is_tok` | function | `src/dnr.c:379` | `static int is_tok(char c)` |
| `list_has` | function | `src/dnr.c:551` | `static int list_has(const dnr_engine *e, const dlist *l, const char *host)` |
| `lookup` | function | `src/dnr.c:611` | `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...` |
| `method_bit` | function | `src/dnr.c:73` | `static unsigned method_bit(const char *m)` |
| `mod_cmp` | function | `src/dnr.c:742` | `static int mod_cmp(const void *a, const void *b)` |
| `modhits` | struct | `src/dnr.c:539` | `` |
| `n` | type_alias | `src/dnr.c:25` | `typedef struct dlist { size_t off, n;` |
| `n` | type_alias | `src/dnr.c:538` | `typedef struct modhits { size_t n;` |
| `parse_domains` | function | `src/dnr.c:140` | `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...` |
| `parse_header_ops` | function | `src/dnr.c:230` | `static int parse_header_ops(dnr_engine *e, const jsl_doc *d, int action, const char *key, ho_side...` |
| `parse_methods` | function | `src/dnr.c:199` | `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)` |
| `parse_rule` | function | `src/dnr.c:252` | `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)` |
| `parse_types` | function | `src/dnr.c:179` | `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)` |
| `priority` | type_alias | `src/dnr.c:27` | `typedef struct rule { int id, ext, priority;` |
| `rank` | type_alias | `src/dnr.c:584` | `typedef struct best { int set, prio, rank;` |
| `rule` | struct | `src/dnr.c:28` | `` |
| `rule_matches` | function | `src/dnr.c:568` | `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)` |
| `str_cmp` | function | `src/dnr.c:137` | `static int str_cmp(const void *a, const void *b)` |
| `KV` | macro | `src/dnr_redirect.c:9` | `#define KV` |
| `MAX_ADDS` | macro | `src/dnr_redirect.c:200` | `#define MAX_ADDS` |
| `REC_END` | macro | `src/dnr_redirect.c:8` | `#define REC_END` |
| `alnum` | function | `src/dnr_redirect.c:28` | `static int alnum(unsigned char c)` |
| `apply_regex` | function | `src/dnr_redirect.c:307` | `static int apply_regex(const char *plan, const drx *re, const char *url, obuf *o)` |
| `apply_transform` | function | `src/dnr_redirect.c:252` | `static int apply_transform(const char *plan, const char *url, obuf *o)` |
| `drd_apply` | function | `src/dnr_redirect.c:324` | `int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t ...` |
| `drd_parse` | function | `src/dnr_redirect.c:139` | `int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap)` |
| `host_ok` | function | `src/dnr_redirect.c:68` | `static int host_ok(const char *s, size_t n)` |
| `next_rec` | function | `src/dnr_redirect.c:183` | `static char next_rec(const char **p, piece *v)` |
| `obuf` | struct | `src/dnr_redirect.c:11` | `` |
| `param_key` | function | `src/dnr_redirect.c:195` | `static piece param_key(piece v)` |
| `parse_query_transform` | function | `src/dnr_redirect.c:85` | `static int parse_query_transform(const jsl_doc *d, int q, obuf *o)` |
| `parse_transform` | function | `src/dnr_redirect.c:111` | `static int parse_transform(const jsl_doc *d, int t, obuf *o)` |
| `piece` | struct | `src/dnr_redirect.c:178` | `` |
| `port_ok` | function | `src/dnr_redirect.c:75` | `static int port_ok(const char *s, size_t n)` |
| `put` | function | `src/dnr_redirect.c:13` | `static void put(obuf *o, const char *s, size_t n)` |
| `put_param` | function | `src/dnr_redirect.c:31` | `static void put_param(obuf *o, const char *s, size_t n)` |
| `put_pct` | function | `src/dnr_redirect.c:22` | `static void put_pct(obuf *o, unsigned char c)` |
| `put_piece` | function | `src/dnr_redirect.c:41` | `static void put_piece(obuf *o, const char *s, size_t n, const char *ends)` |
| `putch` | function | `src/dnr_redirect.c:20` | `static void putch(obuf *o, char c)` |
| `same` | function | `src/dnr_redirect.c:193` | `static int same(piece a, piece b)` |
| `span` | function | `src/dnr_redirect.c:180` | `static piece span(const char *a, const char *b)` |
| `str_member` | function | `src/dnr_redirect.c:61` | `static int str_member(const jsl_doc *d, int obj, const char *key, const char **s, size_t *n)` |
| `transform_query` | function | `src/dnr_redirect.c:203` | `static void transform_query(const char *plan, piece q, obuf *o)` |
| `usable` | function | `src/dnr_redirect.c:50` | `static int usable(const char *u)` |
| `DRX_LITS` | macro | `src/dnr_regex.c:19` | `#define DRX_LITS` |
| `DRX_MAX_JOBS` | macro | `src/dnr_regex.c:561` | `#define DRX_MAX_JOBS` |
| `DRX_MAX_VISITS` | macro | `src/dnr_regex.c:560` | `#define DRX_MAX_VISITS` |
| `DRX_STACK_PROG` | macro | `src/dnr_regex.c:517` | `#define DRX_STACK_PROG` |
| `REP_INF` | macro | `src/dnr_regex.c:18` | `#define REP_INF` |
| `add` | function | `src/dnr_regex.c:481` | `static int add(vm *v, int *l, size_t *ln, int pc, size_t pos, uint32_t g)` |
| `arg` | type_alias | `src/dnr_regex.c:26` | `typedef struct instr { uint8_t op, arg;` |
| `assert_holds` | function | `src/dnr_regex.c:460` | `static int assert_holds(int k, const unsigned char *t, size_t len, size_t pos)` |
| `bits` | type_alias | `src/dnr_regex.c:28` | `typedef struct cls { uint8_t bits[32];` |
| `bt` | struct | `src/dnr_regex.c:633` | `` |
| `bt_cont` | function | `src/dnr_regex.c:671` | `static int bt_cont(bt *b, size_t pos, const kont *k)` |
| `bt_node` | function | `src/dnr_regex.c:637` | `static int bt_node(bt *b, int ni, size_t pos, const kont *k)` |
| `bt_rep` | function | `src/dnr_regex.c:662` | `static int bt_rep(bt *b, const node *x, int ni, int count, size_t pos, const kont *next)` |
| `byte_escape` | function | `src/dnr_regex.c:98` | `static int byte_escape(parser *ps)` |
| `cls` | struct | `src/dnr_regex.c:29` | `` |
| `compile` | function | `src/dnr_regex.c:420` | `static drx_status compile(const char *pat, size_t len, int case_sensitive, int save, drx **out)` |
| `count` | type_alias | `src/dnr_regex.c:631` | `typedef struct kont { int node, count;` |
| `drx` | struct | `src/dnr_regex.c:31` | `` |
| `drx_compile` | function | `src/dnr_regex.c:448` | `drx_status drx_compile(const char *pat, size_t len, int case_sensitive, drx **out)` |
| `drx_compile_groups` | function | `src/dnr_regex.c:452` | `drx_status drx_compile_groups(const char *pat, size_t len, int case_sensitive, drx **out)` |
| `drx_free` | function | `src/dnr_regex.c:412` | `void drx_free(drx *r)` |
| `drx_groups` | function | `src/dnr_regex.c:456` | `int drx_groups(const drx *r)` |
| `drx_match` | function | `src/dnr_regex.c:614` | `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS])` |
| `drx_search` | function | `src/dnr_regex.c:519` | `int drx_search(const drx *r, const char *text, size_t len)` |
| `drx_search_slow` | function | `src/dnr_regex.c:681` | `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at)` |
| `emit` | function | `src/dnr_regex.c:353` | `static int emit(drx *r, uint8_t op, uint8_t arg, int x, int y)` |
| `find_literal` | function | `src/dnr_regex.c:331` | `static void find_literal(drx *r)` |
| `fold_class` | function | `src/dnr_regex.c:122` | `static void fold_class(cls *c)` |
| `gen` | function | `src/dnr_regex.c:359` | `static int gen(drx *r, int ni)` |
| `greedy` | type_alias | `src/dnr_regex.c:20` | `typedef struct node { uint8_t type, c, greedy;` |
| `has_bit` | function | `src/dnr_regex.c:75` | `static int has_bit(const cls *c, int b)` |
| `has_literal` | function | `src/dnr_regex.c:511` | `static int has_literal(const drx *r, const unsigned char *t, size_t len)` |
| `has_run` | function | `src/dnr_regex.c:502` | `static int has_run(const drx *r, const char *lit, size_t ln, const unsigned char *t, size_t len)` |
| `hexv` | function | `src/dnr_regex.c:91` | `static int hexv(char c)` |
| `instr` | struct | `src/dnr_regex.c:27` | `` |
| `is_word` | function | `src/dnr_regex.c:53` | `static int is_word(int c)` |
| `job` | struct | `src/dnr_regex.c:563` | `` |
| `kont` | struct | `src/dnr_regex.c:632` | `` |
| `leaf_assert` | function | `src/dnr_regex.c:181` | `static int leaf_assert(parser *ps, int k)` |
| `leaf_byte` | function | `src/dnr_regex.c:175` | `static int leaf_byte(parser *ps, int b)` |
| `leaf_class` | function | `src/dnr_regex.c:165` | `static int leaf_class(parser *ps, char e)` |
| `lower` | function | `src/dnr_regex.c:52` | `static int lower(int c)` |
| `new_class` | function | `src/dnr_regex.c:67` | `static int new_class(parser *ps)` |
| `new_node` | function | `src/dnr_regex.c:57` | `static int new_node(parser *ps, uint8_t type)` |
| `node` | struct | `src/dnr_regex.c:21` | `` |
| `pair` | function | `src/dnr_regex.c:187` | `static int pair(parser *ps, uint8_t type, int a, int b)` |
| `parse_alt` | function | `src/dnr_regex.c:311` | `static int parse_alt(parser *ps, unsigned depth)` |
| `parse_atom` | function | `src/dnr_regex.c:195` | `static int parse_atom(parser *ps, unsigned depth)` |
| `parse_cat` | function | `src/dnr_regex.c:300` | `static int parse_cat(parser *ps, unsigned depth)` |
| `parse_class` | function | `src/dnr_regex.c:127` | `static int parse_class(parser *ps)` |
| `parse_count` | function | `src/dnr_regex.c:247` | `static int parse_count(parser *ps, unsigned *mn, unsigned *mx)` |
| `parse_rep` | function | `src/dnr_regex.c:269` | `static int parse_rep(parser *ps, unsigned depth)` |
| `parser` | struct | `src/dnr_regex.c:45` | `` |
| `pc` | type_alias | `src/dnr_regex.c:562` | `typedef struct job { int pc;` |
| `perl_class` | function | `src/dnr_regex.c:78` | `static int perl_class(cls *c, char e)` |
| `push` | function | `src/dnr_regex.c:567` | `static int push(walk *w, int pc, size_t pos)` |
| `set_bit` | function | `src/dnr_regex.c:74` | `static void set_bit(cls *c, int b)` |
| `top_items` | function | `src/dnr_regex.c:324` | `static void top_items(const drx *r, int ni, int *out, size_t *n, size_t cap)` |
| `vm` | struct | `src/dnr_regex.c:471` | `` |
| `walk` | struct | `src/dnr_regex.c:565` | `` |
| `walk_from` | function | `src/dnr_regex.c:580` | `static int walk_from(const drx *r, const unsigned char *t, size_t len, size_t start, unsigned cha...` |
| `DT_MAX_CP` | macro | `src/doc_title.c:9` | `#define DT_MAX_CP` |
| `DT_REF_DIGITS` | macro | `src/doc_title.c:10` | `#define DT_REF_DIGITS` |
| `DT_REPLACEMENT` | macro | `src/doc_title.c:8` | `#define DT_REPLACEMENT` |
| `at_end_tag` | function | `src/doc_title.c:116` | `static int at_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` |
| `char_ref` | function | `src/doc_title.c:83` | `static size_t char_ref(const unsigned char *s, size_t n, uint32_t *cp)` |
| `dt_scan` | function | `src/doc_title.c:131` | `int dt_scan(const char *html, size_t len, char *out, size_t cap)` |
| `dt_writer` | struct | `src/doc_title.c:12` | `` |
| `find_end_tag` | function | `src/doc_title.c:125` | `static size_t find_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` |
| `is_ascii_space` | function | `src/doc_title.c:19` | `static int is_ascii_space(unsigned c)` |
| `is_bidi_control` | function | `src/doc_title.c:23` | `static int is_bidi_control(uint32_t cp)` |
| `lower` | function | `src/doc_title.c:28` | `static unsigned lower(unsigned c)` |
| `utf8_next` | function | `src/doc_title.c:62` | `static size_t utf8_next(const unsigned char *s, size_t n, uint32_t *cp)` |
| `DOM_QS_INLINE_SELECTORS` | macro | `src/dom.c:492` | `#define DOM_QS_INLINE_SELECTORS` |
| `DOM_QS_MAX_SELECTORS` | macro | `src/dom.c:493` | `#define DOM_QS_MAX_SELECTORS` |
| `IH_BLOCK_SIZE` | macro | `src/dom.c:1108` | `#define IH_BLOCK_SIZE` |
| `_POSIX_C_SOURCE` | macro | `src/dom.c:11` | `#define _POSIX_C_SOURCE` |
| `char_kind` | function | `src/dom.c:1283` | `static int char_kind(const lxb_dom_node_t *n)` |
| `connected_by_id` | function | `src/dom.c:424` | `static dom_node_id connected_by_id(const dom_index *idx, const char *id, int tree_only)` |
| `copy_ids` | function | `src/dom.c:448` | `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)` |
| `count` | function | `src/dom.c:557` | `* count (may exceed cap), and returns DOM_NODE_NONE. */ /* node_next, without entering a shadow r...` |
| `created` | function | `src/dom.c:958` | `static dom_status created(dom_index *idx, lxb_dom_element_t *el, const char *lower, size_t tlen, ...` |
| `dom_append_child` | function | `src/dom.c:995` | `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_attribute_names` | function | `src/dom.c:778` | `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,                            con...` |
| `dom_build` | function | `src/dom.c:296` | `dom_status dom_build(const hp_document *doc, dom_index **out)` |
| `dom_child_node` | function | `src/dom.c:1306` | `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)` |
| `dom_clone_node` | function | `src/dom.c:1229` | `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)` |
| `dom_closest` | function | `src/dom.c:690` | `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,                         const cha...` |
| `dom_create_char_node` | function | `src/dom.c:1361` | `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,          ...` |
| `dom_create_element` | function | `src/dom.c:968` | `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)` |
| `dom_create_element_ns` | function | `src/dom.c:972` | `dom_status dom_create_element_ns(dom_index *idx, dom_ns ns, const char *tag, dom_node_id *out_id)` |
| `dom_document_position` | function | `src/dom.c:704` | `size_t dom_document_position(const dom_index *idx, dom_node_id node)` |
| `dom_document_title` | function | `src/dom.c:877` | `const char *dom_document_title(const dom_index *idx, size_t *len)` |
| `dom_first_child` | function | `src/dom.c:729` | `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)` |
| `dom_free` | function | `src/dom.c:338` | `void dom_free(dom_index *idx)` |
| `dom_get_attribute` | function | `src/dom.c:756` | `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_get_by_class` | function | `src/dom.c:482` | `size_t dom_get_by_class(const dom_index *idx, const char *cls,                         dom_node_i...` |
| `dom_get_by_tag` | function | `src/dom.c:473` | `size_t dom_get_by_tag(const dom_index *idx, const char *tag,                       dom_node_id *o...` |
| `dom_get_connected_by_id` | function | `src/dom.c:416` | `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)` |
| `dom_get_element_by_id` | function | `src/dom.c:404` | `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)` |
| `dom_get_inner_html` | function | `src/dom.c:1177` | `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_get_tree_by_id` | function | `src/dom.c:420` | `dom_node_id dom_get_tree_by_id(const dom_index *idx, const char *id)` |
| `dom_handle_of_native` | function | `src/dom.c:1375` | `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)` |
| `dom_in_shadow_tree` | function | `src/dom.c:661` | `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node)` |
| `dom_index` | struct | `src/dom.c:221` | `` |
| `dom_insert_before` | function | `src/dom.c:1211` | `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,              ...` |
| `dom_is_connected` | function | `src/dom.c:410` | `int dom_is_connected(const dom_index *idx, dom_node_id node)` |
| `dom_live_by_tag` | function | `src/dom.c:455` | `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)` |
| `dom_matches` | function | `src/dom.c:679` | `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)` |
| `dom_move_children` | function | `src/dom.c:1249` | `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,                ...` |
| `dom_mutation_count` | function | `src/dom.c:354` | `uint64_t dom_mutation_count(const dom_index *idx)` |
| `dom_namespace` | function | `src/dom.c:989` | `dom_ns dom_namespace(const dom_index *idx, dom_node_id node)` |
| `dom_native_node` | function | `src/dom.c:1381` | `const void *dom_native_node(const dom_index *idx, dom_node_id node)` |
| `dom_next_sibling` | function | `src/dom.c:737` | `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)` |
| `dom_node_at` | function | `src/dom.c:714` | `dom_node_id dom_node_at(const dom_index *idx, size_t position)` |
| `dom_node_count` | function | `src/dom.c:390` | `size_t dom_node_count(const dom_index *idx)` |
| `dom_node_kind` | function | `src/dom.c:1302` | `int dom_node_kind(const dom_index *idx, dom_node_id node)` |
| `dom_note_repaint` | function | `src/dom.c:373` | `void dom_note_repaint(dom_index *idx)` |
| `dom_parent` | function | `src/dom.c:719` | `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)` |
| `dom_precedes` | function | `src/dom.c:709` | `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)` |
| `dom_query_selector` | function | `src/dom.c:631` | `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,                           ...` |
| `dom_query_selector_all` | function | `src/dom.c:668` | `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,                            ...` |
| `dom_quirks` | function | `src/dom.c:350` | `int dom_quirks(const dom_index *idx)` |
| `dom_remove_attribute` | function | `src/dom.c:1049` | `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)` |
| `dom_remove_child` | function | `src/dom.c:1010` | `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_set_attribute` | function | `src/dom.c:1019` | `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,                              const...` |
| `dom_set_custom_defined` | function | `src/dom.c:1403` | `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)` |
| `dom_set_document_title` | function | `src/dom.c:928` | `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)` |
| `dom_set_focus` | function | `src/dom.c:358` | `void dom_set_focus(dom_index *idx, dom_node_id node, int visible)` |
| `dom_set_inner_html` | function | `src/dom.c:1069` | `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,                               con...` |
| `dom_set_shadow_top` | function | `src/dom.c:367` | `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on)` |
| `dom_set_sheet_off` | function | `src/dom.c:377` | `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off)` |
| `dom_set_text_content` | function | `src/dom.c:890` | `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,                                ...` |
| `dom_sheet_off` | function | `src/dom.c:386` | `int dom_sheet_off(const dom_index *idx, dom_node_id node)` |
| `dom_sibling_node` | function | `src/dom.c:1313` | `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)` |
| `dom_tag_name` | function | `src/dom.c:745` | `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)` |
| `dom_take_template_content` | function | `src/dom.c:1385` | `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)` |
| `dom_text_content` | function | `src/dom.c:851` | `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)` |
| `dom_tree_child_count` | function | `src/dom.c:1341` | `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements)` |
| `dom_tree_child_node` | function | `src/dom.c:1335` | `dom_node_id dom_tree_child_node(dom_index *idx, dom_node_id node, int last, int elements)` |
| `dom_tree_query_selector` | function | `src/dom.c:641` | `dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root, const char *selector)` |
| `dom_tree_query_selector_all` | function | `src/dom.c:650` | `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root,                       ...` |
| `dom_tree_sibling_node` | function | `src/dom.c:1348` | `dom_node_id dom_tree_sibling_node(dom_index *idx, dom_node_id node, int prev, int elements)` |
| `dom_tree_text_content` | function | `src/dom.c:838` | `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len)` |
| `handle_of` | function | `src/dom.c:1294` | `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)` |
| `id_of` | function | `src/dom.c:496` | `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)` |
| `idx_push` | function | `src/dom.c:940` | `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)` |
| `ih_acc` | struct | `src/dom.c:1115` | `` |
| `ih_append` | function | `src/dom.c:1123` | `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)` |
| `ih_block` | struct | `src/dom.c:1110` | `` |
| `ih_free` | function | `src/dom.c:1150` | `static void ih_free(ih_acc *a)` |
| `index_element` | function | `src/dom.c:259` | `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)` |
| `index_subtree` | function | `src/dom.c:1059` | `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)` |
| `node_in_document` | function | `src/dom.c:398` | `static int node_in_document(const lxb_dom_node_t *node)` |
| `node_matches_any` | function | `src/dom.c:548` | `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,          ...` |
| `node_next` | function | `src/dom.c:237` | `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `parse_selector_list` | function | `src/dom.c:506` | `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)` |
| `pm_entry` | struct | `src/dom.c:155` | `` |
| `pm_free` | function | `src/dom.c:212` | `static void pm_free(ptrmap *m)` |
| `pm_get` | function | `src/dom.c:201` | `static int pm_get(const ptrmap *m, const void *key, dom_node_id *out)` |
| `pm_grow` | function | `src/dom.c:167` | `static int pm_grow(ptrmap *m)` |
| `pm_put` | function | `src/dom.c:184` | `static int pm_put(ptrmap *m, const void *key, dom_node_id id)` |
| `ptr_hash` | function | `src/dom.c:46` | `static size_t ptr_hash(const void *p)` |
| `ptrmap` | struct | `src/dom.c:161` | `` |
| `qs_list` | struct | `src/dom.c:608` | `` |
| `qs_list_done` | function | `src/dom.c:627` | `static void qs_list_done(qs_list *q)` |
| `qs_list_parse` | function | `src/dom.c:614` | `static void qs_list_parse(qs_list *q, const char *selector)` |
| `qs_walk` | function | `src/dom.c:577` | `static dom_node_id qs_walk(const dom_index *idx, dom_node_id root,                            con...` |
| `same_tree` | function | `src/dom.c:1323` | `static int same_tree(const lxb_dom_node_t *a, const lxb_dom_node_t *b)` |
| `sm_entry` | struct | `src/dom.c:56` | `` |
| `sm_entry_append` | function | `src/dom.c:71` | `static int sm_entry_append(sm_entry *e, dom_node_id id)` |
| `sm_find` | function | `src/dom.c:128` | `static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen)` |
| `sm_free` | function | `src/dom.c:140` | `static void sm_free(strmap *m)` |
| `sm_grow` | function | `src/dom.c:83` | `static int sm_grow(strmap *m)` |
| `sm_put` | function | `src/dom.c:100` | `static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id)` |
| `strmap` | struct | `src/dom.c:65` | `` |
| `to_lower_buf` | function | `src/dom.c:34` | `static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap)` |
| `top_slot` | struct | `src/dom.c:800` | `` |
| `tops_restore` | function | `src/dom.c:830` | `static void tops_restore(top_slot *t, size_t count)` |
| `tops_take` | function | `src/dom.c:802` | `static int tops_take(lxb_dom_node_t *root, top_slot **out, size_t *count)` |
| `tree_step` | function | `src/dom.c:1328` | `static lxb_dom_node_t *tree_step(lxb_dom_node_t *c, int back, int elements)` |
| `valid` | function | `src/dom.c:247` | `static int valid(const dom_index *idx, dom_node_id n)` |
| `dd_align_name` | function | `src/dom_debug.c:108` | `static const char *dd_align_name(int a)` |
| `dd_block_line` | function | `src/dom_debug.c:323` | `static void dd_block_line(dd_cursor *c, size_t i, const rd_block *b)` |
| `dd_border_style_name` | function | `src/dom_debug.c:228` | `static const char *dd_border_style_name(int s)` |
| `dd_box_line` | function | `src/dom_debug.c:261` | `static void dd_box_line(dd_cursor *c, size_t id, const pv_box_def *b)` |
| `dd_color` | function | `src/dom_debug.c:83` | `static void dd_color(dd_cursor *c, int rgb)` |
| `dd_cursor` | struct | `src/dom_debug.c:24` | `` |
| `dd_cursor_name` | function | `src/dom_debug.c:166` | `static const char *dd_cursor_name(int c)` |
| `dd_display_name` | function | `src/dom_debug.c:88` | `static const char *dd_display_name(int d)` |
| `dd_emit` | function | `src/dom_debug.c:36` | `static void dd_emit(dd_cursor *c, const char *s, size_t len)` |
| `dd_format` | function | `src/dom_debug.c:402` | `size_t dd_format(const rd_doc *doc, char *out, size_t cap)` |
| `dd_format_css` | function | `src/dom_debug.c:434` | `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap)` |
| `dd_image_rendering_name` | function | `src/dom_debug.c:219` | `static const char *dd_image_rendering_name(int r)` |
| `dd_inset` | function | `src/dom_debug.c:204` | `static int dd_inset(int v)` |
| `dd_justify_name` | function | `src/dom_debug.c:96` | `static const char *dd_justify_name(int j)` |
| `dd_mix_blend_name` | function | `src/dom_debug.c:137` | `static const char *dd_mix_blend_name(int m)` |
| `dd_object_fit_name` | function | `src/dom_debug.c:208` | `static const char *dd_object_fit_name(int o)` |
| `dd_overflow_name` | function | `src/dom_debug.c:157` | `static const char *dd_overflow_name(int o)` |
| `dd_position_name` | function | `src/dom_debug.c:118` | `static const char *dd_position_name(int p)` |
| `dd_printf` | function | `src/dom_debug.c:48` | `static void dd_printf(dd_cursor *c, const char *fmt, ...)` |
| `dd_putc` | function | `src/dom_debug.c:31` | `static void dd_putc(dd_cursor *c, char ch)` |
| `dd_puts` | function | `src/dom_debug.c:40` | `static void dd_puts(dd_cursor *c, const char *s)` |
| `dd_text_overflow_name` | function | `src/dom_debug.c:199` | `static const char *dd_text_overflow_name(int t)` |
| `dd_visibility_name` | function | `src/dom_debug.c:129` | `static const char *dd_visibility_name(int v)` |
| `dd_w` | function | `src/dom_debug.c:80` | `static int dd_w(int v)` |
| `DL_ESC_MAX` | macro | `src/download.c:81` | `#define DL_ESC_MAX` |
| `DL_IMAGE_MAX_BYTES` | macro | `src/download.c:122` | `#define DL_IMAGE_MAX_BYTES` |
| `b64_value` | function | `src/download.c:170` | `static int b64_value(char c)` |
| `ci_find` | function | `src/download.c:21` | `static const char *ci_find(const char *hay, const char *needle)` |
| `copy_span` | function | `src/download.c:264` | `static void copy_span(const char *src, const char *end, char *buf, size_t bufsz)` |
| `dl_build_path` | function | `src/download.c:374` | `dl_status dl_build_path(const char *dir, const char *name, char *out, size_t outsz)` |
| `dl_check_size` | function | `src/download.c:392` | `dl_status dl_check_size(size_t len)` |
| `dl_ext_for_type` | function | `src/download.c:237` | `const char *dl_ext_for_type(const char *content_type)` |
| `dl_image_page` | function | `src/download.c:124` | `char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, siz...` |
| `dl_is_image_page` | function | `src/download.c:164` | `int dl_is_image_page(const char *html, size_t len)` |
| `dl_is_text` | function | `src/download.c:54` | `int dl_is_text(const char *content_type)` |
| `dl_is_text_path` | function | `src/download.c:65` | `int dl_is_text_path(const char *path)` |
| `dl_original` | function | `src/download.c:177` | `char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len)` |
| `dl_pick_name` | function | `src/download.c:332` | `dl_status dl_pick_name(const char *url, const char *content_disposition,                        c...` |
| `dl_should_download` | function | `src/download.c:226` | `int dl_should_download(const char *content_type, const char *content_disposition)` |
| `dl_text_page` | function | `src/download.c:97` | `char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len)` |
| `ends_with` | function | `src/download.c:49` | `static int ends_with(const char *s, const char *tail)` |
| `escape_to` | function | `src/download.c:83` | `static size_t escape_to(char *o, const char *s, size_t n)` |
| `extract_disposition_name` | function | `src/download.c:275` | `static int extract_disposition_name(const char *cd, char *buf, size_t bufsz)` |
| `extract_url_name` | function | `src/download.c:313` | `static int extract_url_name(const char *url, char *buf, size_t bufsz)` |
| `has_extension` | function | `src/download.c:327` | `static int has_extension(const char *name)` |
| `lc` | function | `src/download.c:15` | `static int lc(int c)` |
| `media_type` | function | `src/download.c:35` | `static void media_type(const char *content_type, char *buf, size_t bufsz)` |
| `ek_equal` | function | `src/exact_key.c:36` | `int ek_equal(const ek_key *a, const ek_key *b)` |
| `ek_free` | function | `src/exact_key.c:48` | `void ek_free(ek_key *k)` |
| `ek_init` | function | `src/exact_key.c:6` | `void ek_init(ek_key *k)` |
| `ek_put` | function | `src/exact_key.c:19` | `void ek_put(ek_key *k, const void *p, size_t len)` |
| `ek_reset` | function | `src/exact_key.c:13` | `void ek_reset(ek_key *k)` |
| `ek_swap` | function | `src/exact_key.c:41` | `void ek_swap(ek_key *a, ek_key *b)` |
| `DEFAULT_BG` | macro | `src/ext_action.c:14` | `#define DEFAULT_BG` |
| `color_of` | function | `src/ext_action.c:262` | `static int color_of(const jsl_doc *d, int node, uint32_t *out)` |
| `contrast` | function | `src/ext_action.c:219` | `static uint32_t contrast(uint32_t bg)` |
| `declare` | function | `src/ext_action.c:213` | `static void declare(rec *r, unsigned what, int on)` |
| `done` | function | `src/ext_action.c:354` | `static int done(char **json, xb *b)` |
| `dup_n` | function | `src/ext_action.c:36` | `static char *dup_n(const char *s, size_t n)` |
| `icon_drop` | function | `src/ext_action.c:106` | `static void icon_drop(rec *r)` |
| `label` | function | `src/ext_action.c:44` | `static char *label(const char *s, size_t max)` |
| `level` | function | `src/ext_action.c:161` | `static const rec *level(const xc_action *a, uint32_t tab, unsigned what)` |
| `manifest_rec` | function | `src/ext_action.c:123` | `static int manifest_rec(rec *r, const jsl_doc *d, int root)` |
| `own_rec` | function | `src/ext_action.c:169` | `static rec *own_rec(xc_action *a, uint32_t tab)` |
| `package_path` | function | `src/ext_action.c:58` | `static char *package_path(const char *s, int query, int *oom)` |
| `pick_icon` | function | `src/ext_action.c:89` | `static const char *pick_icon(const jsl_doc *d, int node)` |
| `pixels_of` | function | `src/ext_action.c:317` | `static uint8_t *pixels_of(const jsl_doc *d, int node, int *w, int *h)` |
| `rec` | struct | `src/ext_action.c:16` | `` |
| `rec_clear` | function | `src/ext_action.c:115` | `static void rec_clear(rec *r)` |
| `say` | function | `src/ext_action.c:360` | `static int say(char **json, const char *text, int quoted)` |
| `say_color` | function | `src/ext_action.c:367` | `static int say_color(char **json, uint32_t c)` |
| `set_color` | function | `src/ext_action.c:305` | `static int set_color(xc_action *a, uint32_t tab, unsigned what, const jsl_doc *d, int v, const ch...` |
| `set_icon` | function | `src/ext_action.c:330` | `static int set_icon(xc_action *a, uint32_t tab, const jsl_doc *d, int det, const char **why)` |
| `set_text` | function | `src/ext_action.c:286` | `static int set_text(xc_action *a, uint32_t tab, unsigned what, const jsl_doc *d, int v, const cha...` |
| `tab` | type_alias | `src/ext_action.c:15` | `typedef struct rec { uint32_t tab;` |
| `tab_rec` | function | `src/ext_action.c:155` | `static const rec *tab_rec(const xc_action *a, uint32_t tab)` |
| `takes_id` | function | `src/ext_action.c:247` | `static int takes_id(const char *what)` |
| `text_of` | function | `src/ext_action.c:82` | `static const char *text_of(const jsl_doc *d, int node)` |
| `xc_action` | struct | `src/ext_action.c:29` | `` |
| `xc_call` | function | `src/ext_action.c:373` | `int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed...` |
| `xc_call_tab` | function | `src/ext_action.c:253` | `uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args)` |
| `xc_free` | function | `src/ext_action.c:146` | `void xc_free(xc_action *a)` |
| `xc_new` | function | `src/ext_action.c:140` | `xc_action *xc_new(const jsl_doc *d, int root)` |
| `xc_tab_load` | function | `src/ext_action.c:187` | `void xc_tab_load(xc_action *a, uint32_t tab)` |
| `xc_tab_reset` | function | `src/ext_action.c:194` | `int xc_tab_reset(xc_action *a, uint32_t tab, int gone)` |
| `xc_view_of` | function | `src/ext_action.c:224` | `void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out)` |
| `XA_IMG_MAGIC` | macro | `src/ext_api.c:1668` | `#define XA_IMG_MAGIC` |
| `XA_IMG_MENUS` | macro | `src/ext_api.c:1670` | `#define XA_IMG_MENUS` |
| `XA_IMG_VERSION` | macro | `src/ext_api.c:1669` | `#define XA_IMG_VERSION` |
| `XA_NO_ACCESS` | macro | `src/ext_api.c:862` | `#define XA_NO_ACCESS` |
| `action` | function | `src/ext_api.c:1453` | `static int action(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, xa_...` |
| `actions_follow` | function | `src/ext_api.c:1469` | `static void actions_follow(xa_state *s, const xa_tabrec *o, const xa_tabrec *t)` |
| `add_target` | function | `src/ext_api.c:856` | `static void add_target(xa_result *o, uint32_t uid, uint32_t frame)` |
| `answer` | function | `src/ext_api.c:263` | `static int answer(xa_result *o, const char *json)` |
| `answer_b` | function | `src/ext_api.c:271` | `static int answer_b(xa_result *o, xb *b)` |
| `area_drop` | function | `src/ext_api.c:390` | `static void area_drop(xa_area *a, long i)` |
| `area_find` | function | `src/ext_api.c:279` | `static long area_find(const xa_area *a, const char *k, size_t kl)` |
| `area_free` | function | `src/ext_api.c:138` | `static void area_free(xa_area *a)` |
| `b` | type_alias | `src/ext_api.c:1228` | `typedef struct evs { xb b;` |
| `covers` | function | `src/ext_api.c:465` | `static int covers(const xa_sl *origins, const char *want)` |
| `cs_find` | function | `src/ext_api.c:647` | `static long cs_find(const xa_ext *x, int ns, const char *id)` |
| `cs_free` | function | `src/ext_api.c:144` | `static void cs_free(xa_cs *c)` |
| `cs_list` | function | `src/ext_api.c:920` | `static int cs_list(const xa_ext *x, const jsl_doc *d, int a0, int ns, xa_result *o)` |
| `cs_register` | function | `src/ext_api.c:759` | `static int cs_register(xa_ext *x, const jsl_doc *d, int list, int update, int ns, xa_result *o)` |
| `cs_take` | function | `src/ext_api.c:672` | `static int cs_take(const jsl_doc *d, int c, xa_cs *cs, const char **why)` |
| `cs_unregister` | function | `src/ext_api.c:934` | `static int cs_unregister(xa_ext *x, const jsl_doc *d, int a0, int ns, xa_result *o)` |
| `dnr` | function | `src/ext_api.c:590` | `static int dnr(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `dupn` | function | `src/ext_api.c:73` | `static char *dupn(const char *s, size_t n)` |
| `dups` | function | `src/ext_api.c:1184` | `static char *dups(const char *t)` |
| `ev_close` | function | `src/ext_api.c:1236` | `static void ev_close(evs *e)` |
| `ev_nav` | function | `src/ext_api.c:1245` | `static void ev_nav(evs *e, const char *name, uint32_t tab, uint32_t frame, const char *url)` |
| `ev_open` | function | `src/ext_api.c:1231` | `static void ev_open(evs *e, const char *name)` |
| `ev_tab` | function | `src/ext_api.c:1270` | `static void ev_tab(evs *e, const xa_tabrec *o, const xa_tabrec *t)` |
| `ev_updated` | function | `src/ext_api.c:1255` | `static void ev_updated(evs *e, const xa_tabrec *t, const char *status, int url, int title)` |
| `evs` | struct | `src/ext_api.c:1229` | `` |
| `ext_clear` | function | `src/ext_api.c:163` | `static void ext_clear(xa_ext *x)` |
| `fail` | function | `src/ext_api.c:254` | `static int fail(xa_result *o, const char *msg)` |
| `frame_url` | function | `src/ext_api.c:841` | `static const char *frame_url(const xa_tabrec *t, const xa_framerec *f)` |
| `get_u32` | function | `src/ext_api.c:1677` | `static uint32_t get_u32(const uint8_t *p)` |
| `id` | type_alias | `src/ext_api.c:35` | `typedef struct xa_rule { long id;` |
| `id` | type_alias | `src/ext_api.c:57` | `typedef struct xa_framerec { uint32_t id;` |
| `id` | type_alias | `src/ext_api.c:59` | `typedef struct xa_tabrec { uint32_t id;` |
| `inject` | function | `src/ext_api.c:866` | `static int inject(const xa_state *s, const xa_ext *x, const jsl_doc *d, int det, int css, xa_resu...` |
| `is_origin` | function | `src/ext_api.c:191` | `static int is_origin(const char *p)` |
| `is_regex_rule` | function | `src/ext_api.c:525` | `static int is_regex_rule(const char *json)` |
| `may_run` | function | `src/ext_api.c:829` | `static int may_run(const xa_ext *x, const xa_tabrec *t, const char *url)` |
| `menus` | function | `src/ext_api.c:1437` | `static int menus(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `notify` | function | `src/ext_api.c:1359` | `static int notify(const xa_ext *x, const jsl_doc *d, int args, xa_result *o)` |
| `ok_json` | function | `src/ext_api.c:248` | `static void ok_json(xa_result *o, xb *b)` |
| `on` | type_alias | `src/ext_api.c:38` | `typedef struct xa_ext { int on;` |
| `permissions` | function | `src/ext_api.c:483` | `static int permissions(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `props_url` | function | `src/ext_api.c:1061` | `static int props_url(const jsl_doc *d, int props, char **out)` |
| `put_change` | function | `src/ext_api.c:331` | `static void put_change(xb *ch, const char *k, size_t kl, const char *ov, size_t ol, const char *n...` |
| `put_cs` | function | `src/ext_api.c:728` | `static void put_cs(xb *b, const xa_cs *c, int manifest)` |
| `put_kv` | function | `src/ext_api.c:285` | `static void put_kv(xb *b, int *first, const char *k, size_t kl, const char *v, size_t vl)` |
| `put_nav` | function | `src/ext_api.c:1238` | `static void put_nav(xb *b, uint32_t tab, uint32_t frame, const char *url)` |
| `put_new_tab` | function | `src/ext_api.c:1072` | `static void put_new_tab(xb *b, const xa_state *s, const xa_ext *x, const char *url, int front)` |
| `put_sl` | function | `src/ext_api.c:132` | `static void put_sl(xb *b, const xa_sl *l)` |
| `put_sources` | function | `src/ext_api.c:716` | `static void put_sources(xb *b, const xa_sl *l, uint32_t code, int objs)` |
| `put_tab` | function | `src/ext_api.c:984` | `static void put_tab(xb *b, const xa_ext *x, const xa_tabrec *t)` |
| `put_u32` | function | `src/ext_api.c:1672` | `static void put_u32(xb *b, size_t v)` |
| `registered` | function | `src/ext_api.c:958` | `static int registered(xa_ext *x, const char *what, int ns, const jsl_doc *d, int args, xa_result *o)` |
| `rules_free` | function | `src/ext_api.c:156` | `static void rules_free(xa_rules *r)` |
| `rules_get` | function | `src/ext_api.c:507` | `static int rules_get(const xa_rules *r, const jsl_doc *d, int filter, xa_result *o)` |
| `rules_has` | function | `src/ext_api.c:502` | `static int rules_has(const xa_rules *r, long id)` |
| `rules_update` | function | `src/ext_api.c:528` | `static int rules_update(xa_rules *r, const xa_rules *other, const jsl_doc *d, int opt, xa_result *o)` |
| `scripting` | function | `src/ext_api.c:945` | `static int scripting(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, ...` |
| `sl_add` | function | `src/ext_api.c:106` | `static int sl_add(xa_sl *l, const char *s, size_t n)` |
| `sl_free` | function | `src/ext_api.c:99` | `static void sl_free(xa_sl *l)` |
| `sl_from` | function | `src/ext_api.c:121` | `static int sl_from(const jsl_doc *d, int node, xa_sl *l)` |
| `sl_has` | function | `src/ext_api.c:115` | `static int sl_has(const xa_sl *l, const char *s)` |
| `sources_from` | function | `src/ext_api.c:654` | `static int sources_from(const jsl_doc *d, int a, xa_sl *l, uint32_t *code)` |
| `st_get` | function | `src/ext_api.c:293` | `static int st_get(xa_area *a, const jsl_doc *d, int arg, xa_result *o)` |
| `st_op` | function | `src/ext_api.c:413` | `static int st_op(xa_area *a, const char *what, const jsl_doc *d, int a0, xa_result *o, xb *ch)` |
| `st_remove` | function | `src/ext_api.c:398` | `static int st_remove(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)` |
| `st_set` | function | `src/ext_api.c:341` | `static int st_set(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)` |
| `started` | function | `src/ext_api.c:1423` | `static int started(const xa_state *s, xa_ext *x, xa_result *o)` |

Next: [SYMBOLS_p18.md](SYMBOLS_p18.md)
