# API (page 25 of 25)
Previous: [API_p24.md](API_p24.md)

## src/web_request.c
Depends on: `include/json_lite.h`, `include/req_meta.h`, `include/request_policy.h`, `include/web_request.h`, `include/webext.h`
- `can_block` (function) `src/web_request.c:20` `static int can_block(wr_event ev)` -- #include <stdio.h> #include <stdlib.h> #include <string.h> #include "json_lite.h" #include "req_meta.h" #include...
- `wr_type_name` (function) `src/web_request.c:42` `const char *wr_type_name(int dest)`
- `list_free` (function) `src/web_request.c:58` `static void list_free(wr_list *l)`
- `list_add` (function) `src/web_request.c:65` `static int list_add(wr_list *l, const char *s)`
- `list_read` (function) `src/web_request.c:75` `static int list_read(const jsl_doc *d, int node, wr_list *l, size_t cap)` -- l->v = NULL; l->n = 0; } static int list_add(wr_list *l, const char *s) { char **g = (char **)realloc(l->v, (l->n +...
- `listener_free` (function) `src/web_request.c:85` `static void listener_free(wr_listener *l)`
- `listeners_clear` (function) `src/web_request.c:90` `static void listeners_clear(wr_ext *x)`
- `wr_new` (function) `src/web_request.c:97` `wr_state *wr_new(void)`
- `wr_ext_gone` (function) `src/web_request.c:99` `void wr_ext_gone(wr_state *s, uint16_t ext)`
- `ext_clear` (function) `src/web_request.c:103` `static void ext_clear(wr_ext *x)`
- `wr_free` (function) `src/web_request.c:109` `void wr_free(wr_state *s)`
- `wr_set_ext` (function) `src/web_request.c:115` `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len)`
- `wr_may_block` (function) `src/web_request.c:140` `int wr_may_block(const wr_state *s, uint16_t ext)`
- `split` (function) `src/web_request.c:145` `static int split(const char *d, size_t len, char k, uint64_t *id, size_t *rest)` -- else if (k == 0 && strcmp(v, "webRequest") == 0) x->perm = 1; else if (k == 0 && strcmp(v, "webRequestBlocking") ==...
- `unlisten` (function) `src/web_request.c:159` `static void unlisten(wr_ext *x, uint64_t id)`
- `listen_to` (function) `src/web_request.c:169` `static void listen_to(wr_ext *x, uint64_t id, const char *json, size_t len)`
- `wr_message` (function) `src/web_request.c:198` `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len)`
- `matchable` (function) `src/web_request.c:210` `static const char *matchable(const char *url, char buf[WX_URL_MAX + 1])` -- The part of url the patterns are held against: they match its start, so the tail of an * over-long one (a tracker's...
- `any_match` (function) `src/web_request.c:218` `static int any_match(const wr_list *l, const char *url)`
- `has` (function) `src/web_request.c:223` `static int has(const wr_list *l, const char *s)`
- `put` (function) `src/web_request.c:230` `static void put(out *o, const char *s, size_t l)`
- `puts_` (function) `src/web_request.c:245` `static void puts_(out *o, const char *s)`
- `put_field` (function) `src/web_request.c:248` `static void put_field(out *o, const char *key, const char *v, size_t max)` -- size_t nc = (o->n + l + 1) * 2; char *g = (char *)realloc(o->p, nc); if (g == NULL) { o->bad = 1; return; } o->p =...
- `next_line` (function) `src/web_request.c:260` `static int next_line(const char **p, const char **name, size_t *nl, const char **value, size_t *vl)` -- /* ,"key":"value" static void put_field(out *o, const char *key, const char *v, size_t max) { size_t n = strlen(v)...
- `put_headers` (function) `src/web_request.c:277` `static void put_headers(out *o, const char *key, const char *lines)` -- const char *c = (const char *)memchr(s, ':', (size_t)(e - s)); p = *e == '\n' ? e + 1 : e; if (c == NULL || c == s)...
- `wr_question` (function) `src/web_request.c:302` `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask...`
- `wr_answer_id` (function) `src/web_request.c:364` `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen)`
- `wr_answer` (function) `src/web_request.c:374` `wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap)`
- `ieq` (function) `src/web_request.c:393` `static int ieq(const char *a, size_t n, const char *b, size_t m)`
- `nth_answer` (function) `src/web_request.c:407` `static int nth_answer(const jsl_doc *d, int list, const char *name, size_t nl, size_t k, hdr *h)` -- static int ieq(const char *a, size_t n, const char *b, size_t m) { if (n != m) return 0; for (size_t i = 0; i < n...
- `nth_line` (function) `src/web_request.c:417` `static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h)`
- `add_op` (function) `src/web_request.c:424` `static int add_op(char *block, size_t cap, ho_side side, char op, const hdr *h)` -- if (h->n == NULL || !ieq(h->n, h->nl, name, nl) || k-- > 0) continue; h->v = jsl_str(d, jsl_get(d, c, "value")...
- `diff_name` (function) `src/web_request.c:431` `static int diff_name(const jsl_doc *d, int list, ho_side side, const char *lines, const hdr *h, c...` -- static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h) { while (next_line(&lines...
- `wr_answer_headers` (function) `src/web_request.c:452` `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block,...`

## src/web_storage.c
Depends on: `include/web_storage.h`
- `get_u32` (function) `src/web_storage.c:25` `static uint32_t get_u32(const unsigned char *p)`
- `utf8_ok` (function) `src/web_storage.c:32` `static int utf8_ok(const unsigned char *s, size_t n)` -- Well-formed UTF-8, allowing encoded surrogates (WTF-8): a JS string may hold a lone surrogate and rejecting it would...
- `key_cmp` (function) `src/web_storage.c:56` `static int key_cmp(const void *a, const void *b)`
- `check` (function) `src/web_storage.c:65` `static int check(const char *blob, size_t len, size_t *bytes_out)` -- return 1; } typedef struct key_ref { const unsigned char *p; uint32_t n; } key_ref; static int key_cmp(const void...
- `wst_decode_check` (function) `src/web_storage.c:101` `int wst_decode_check(const char *blob, size_t len)`
- `wst_new` (function) `src/web_storage.c:105` `wst_db *wst_new(void)`
- `wst_free` (function) `src/web_storage.c:109` `void wst_free(wst_db *db)`
- `find` (function) `src/web_storage.c:118` `static wst_origin *find(const wst_db *db, const char *origin)`
- `wst_encode` (function) `src/web_storage.c:125` `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)`
- `wst_replace` (function) `src/web_storage.c:140` `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)`
- `wst_origin_bytes` (function) `src/web_storage.c:175` `size_t wst_origin_bytes(const wst_db *db, const char *origin)`
- `wst_foreach` (function) `src/web_storage.c:181` `int wst_foreach(const char *blob, size_t len,
                void (*fn)(void *ctx, const char *k...`
- `put_u32` (function) `src/web_storage.c:201` `static void put_u32(char *b, uint32_t v)`
- `wst_pack` (function) `src/web_storage.c:206` `int wst_pack(const char *const *keys, const size_t *klens,
             const char *const *vals, ...`

## src/webcaps.c
Depends on: `include/webcaps.h`
- `wc_safe` (function) `src/webcaps.c:12` `wc_caps wc_safe(void)`
- `wc_derive` (function) `src/webcaps.c:17` `wc_caps wc_derive(wc_input in)`
- `wc_from_flags` (function) `src/webcaps.c:45` `wc_caps wc_from_flags(bool js, bool css, bool images)`
- `wc_render_caps` (function) `src/webcaps.c:56` `rdp_caps wc_render_caps(wc_caps c)`
- `wc_tick_quota` (function) `src/webcaps.c:63` `int wc_tick_quota(const wc_caps *c)`

## src/webcrypto.c
Depends on: `include/webcrypto.h`
- `wcr_scalar_len` (function) `src/webcrypto.c:21` `size_t wcr_scalar_len(wcr_curve c)`
- `wcr_point_len` (function) `src/webcrypto.c:22` `size_t wcr_point_len(wcr_curve c)`
- `wcr_hash_len` (function) `src/webcrypto.c:23` `size_t wcr_hash_len(wcr_hash h)`
- `wcr_random` (function) `src/webcrypto.c:25` `int wcr_random(uint8_t *out, size_t n)`
- `ec_key` (function) `src/webcrypto.c:31` `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)` -- static const size_t SCALAR[WCR_CURVE_COUNT] = { 32, 48, 66 }; static const char *const HASH_NAME[WCR_HASH_COUNT] = {...
- `ec_parts` (function) `src/webcrypto.c:60` `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)` -- OSSL_PARAM_free(params); OSSL_PARAM_BLD_free(b); BN_clear_free(bn); EVP_PKEY_CTX_free(ctx); if (pkey == NULL) return...
- `curve_of` (function) `src/webcrypto.c:76` `static wcr_curve curve_of(EVP_PKEY *pkey)` -- if (q != NULL && (EVP_PKEY_get_octet_string_param(pkey, OSSL_PKEY_PARAM_PUB_KEY, q, 1 + 2 * SCALAR[c], &ql) != 1 ||...
- `wcr_ec_generate` (function) `src/webcrypto.c:88` `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)`
- `wcr_ec_check` (function) `src/webcrypto.c:96` `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)`
- `wcr_ec_pair_check` (function) `src/webcrypto.c:103` `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)`
- `wcr_ecdh` (function) `src/webcrypto.c:110` `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)`
- `p1363_from_der` (function) `src/webcrypto.c:142` `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)` -- EVP_PKEY_CTX_free(fc); int rc = -1; EVP_PKEY_CTX *ctx = (own != NULL) ?
- `wcr_ecdsa_sign` (function) `src/webcrypto.c:153` `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,
                 ...`
- `wcr_ecdsa_verify` (function) `src/webcrypto.c:170` `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,
   ...`
- `wcr_hmac` (function) `src/webcrypto.c:200` `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...`
- `aes` (function) `src/webcrypto.c:209` `static const EVP_CIPHER *aes(size_t klen, const char *mode)`
- `wcr_aes_gcm` (function) `src/webcrypto.c:218` `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
      ...`
- `wcr_aes_cbc` (function) `src/webcrypto.c:259` `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...`
- `wcr_aes_ctr` (function) `src/webcrypto.c:277` `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,
     ...`
- `wcr_hkdf` (function) `src/webcrypto.c:303` `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,
          ...`
- `wcr_pbkdf2` (function) `src/webcrypto.c:323` `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,
        ...`
- `wcr_spki_encode` (function) `src/webcrypto.c:335` `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)`
- `wcr_spki_decode` (function) `src/webcrypto.c:348` `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)`
- `wcr_pkcs8_encode` (function) `src/webcrypto.c:363` `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...`
- `wcr_pkcs8_decode` (function) `src/webcrypto.c:377` `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)`
- `wcr_prime` (function) `src/webcrypto.c:395` `void wcr_prime(void)`

## src/webext.c
Depends on: `include/json_lite.h`, `include/webext.h`
- `dup_n` (function) `src/webext.c:17` `static char *dup_n(const char *s, size_t n)`
- `lower` (function) `src/webext.c:26` `static char lower(char c)`
- `eq_ci` (function) `src/webext.c:28` `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)`
- `list_free` (function) `src/webext.c:34` `static void list_free(wx_list *l)`
- `star_match` (function) `src/webext.c:42` `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)` -- static int eq_ci(const char *a, size_t al, const char *b, size_t bl) { if (al != bl) return 0; for (size_t i = 0; i...
- `wx_path_ok` (function) `src/webext.c:56` `int wx_path_ok(const char *rel)`
- `split_url` (function) `src/webext.c:81` `static int split_url(const char *url, url_parts *u)`
- `scheme_is` (function) `src/webext.c:109` `static int scheme_is(const url_parts *u, const char *s)`
- `web_scheme` (function) `src/webext.c:111` `static int web_scheme(const url_parts *u)`
- `wx_match_pattern` (function) `src/webext.c:115` `int wx_match_pattern(const char *pattern, const char *url)`
- `wx_glob` (function) `src/webext.c:162` `int wx_glob(const char *glob, const char *url)`
- `url_no_fragment` (function) `src/webext.c:167` `static size_t url_no_fragment(const char *url)`
- `any_pattern` (function) `src/webext.c:169` `static int any_pattern(const wx_list *l, const char *url)`
- `any_glob` (function) `src/webext.c:174` `static int any_glob(const wx_list *l, const char *url)`
- `wx_cscript_applies` (function) `src/webext.c:183` `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)`
- `cscript_free` (function) `src/webext.c:221` `static void cscript_free(wx_cscript *c)`
- `read_cscript` (function) `src/webext.c:227` `static int read_cscript(const jsl_doc *d, int o, wx_cscript *c)`
- `sanitized_id` (function) `src/webext.c:249` `static char *sanitized_id(const char *s, int braces)`
- `text_field` (function) `src/webext.c:263` `static char *text_field(const jsl_doc *d, int root, const char *key)`
- `gecko_id` (function) `src/webext.c:270` `static const char *gecko_id(const jsl_doc *d, int root)`
- `wx_manifest_free` (function) `src/webext.c:280` `void wx_manifest_free(wx_manifest *m)`
- `has_permission` (function) `src/webext.c:296` `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)`
- `read_dnr` (function) `src/webext.c:308` `static int read_dnr(const jsl_doc *d, int root, wx_manifest *m)` -- The declared static rulesets of declarative_net_request, with their ids and which are enabled * (the first...
- `read_bg` (function) `src/webext.c:357` `static int read_bg(const jsl_doc *d, int root, wx_manifest *m)`
- `read_pages` (function) `src/webext.c:387` `static int read_pages(const jsl_doc *d, int root, wx_manifest *m)`
- `wx_ext_url` (function) `src/webext.c:402` `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)`
- `wx_manifest_parse` (function) `src/webext.c:429` `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)`
- `name_char` (function) `src/webext.c:473` `static int name_char(char c)`
- `message_of` (function) `src/webext.c:477` `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)`
- `wx_i18n_expand` (function) `src/webext.c:487` `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)`
- `le32` (function) `src/webext.c:518` `static void le32(uint8_t *p, uint32_t v)`
- `rd32` (function) `src/webext.c:519` `static uint32_t rd32(const uint8_t *p)`
- `wx_buf_init` (function) `src/webext.c:521` `void wx_buf_init(wx_buf *b)`
- `wx_buf_free` (function) `src/webext.c:523` `void wx_buf_free(wx_buf *b)`
- `wx_buf_add` (function) `src/webext.c:525` `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...`
- `wx_buf_mark` (function) `src/webext.c:553` `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)`
- `wx_buf_rollback` (function) `src/webext.c:558` `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)`
- `wx_buf_take` (function) `src/webext.c:564` `uint8_t *wx_buf_take(wx_buf *b, size_t *len)`
- `wx_empty_bundle` (function) `src/webext.c:575` `uint8_t *wx_empty_bundle(size_t *len)`
- `wx_bundle_ext_mask` (function) `src/webext.c:584` `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)`
- `wx_bundle_decode` (function) `src/webext.c:601` `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)`
- `sput` (function) `src/webext.c:914` `static void sput(sbuf *s, const char *t, size_t l)`
- `ident_ok` (function) `src/webext.c:932` `static int ident_ok(const char *c)`
- `leads` (function) `src/webext.c:944` `* page code leads (through .constructor) to the PAGE's Function, never to this global. */
static ...`
- `wx_js_world` (function) `src/webext.c:983` `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len)`
- `SLIT` (function) `src/webext.c:987` `SLIT(&s, "(function()`
- `wx_js_inject_main` (function) `src/webext.c:1008` `char *wx_js_inject_main(const char *chan, uint64_t id, const char *json, size_t jlen, size_t *len)`
- `SLIT` (function) `src/webext.c:1015` `SLIT(&s, "(function()`
- `wx_js_program_ch` (function) `src/webext.c:1028` `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,
          ...`
- `SLIT` (function) `src/webext.c:1042` `SLIT(&s, "(function()`

## src/webext_store.c
Depends on: `include/ext_api.h`, `include/header_ops.h`, `include/json_lite.h`, `include/req_meta.h`, `include/url.h`, `include/webext.h`, `include/webext_store.h`, `include/zip_read.h`
- `read_beneath` (function) `src/webext_store.c:79` `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)` -- Opens rel (a wx_path_ok path) beneath dirfd without following any symlink, and reads it * whole when it is a regular...
- `src_read` (function) `src/webext_store.c:124` `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)`
- `files_free` (function) `src/webext_store.c:133` `static void files_free(wxs_file *f, size_t n)`
- `entries_free` (function) `src/webext_store.c:141` `static void entries_free(wxs_entry *en, const wx_manifest *m)`
- `dyn_free` (function) `src/webext_store.c:149` `static void dyn_free(wxs_dyn *d)`
- `ext_free` (function) `src/webext_store.c:156` `static void ext_free(wxs_ext *x)`
- `read_list` (function) `src/webext_store.c:172` `static wxs_file *read_list(const wxs_src *src, const wx_list *l)`
- `messages_of` (function) `src/webext_store.c:185` `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)` -- static wxs_file *read_list(const wxs_src *src, const wx_list *l) { if (l->n == 0) return NULL; wxs_file *f =...
- `package_suffix` (function) `src/webext_store.c:202` `static const char *package_suffix(const char *name)`
- `src_close` (function) `src/webext_store.c:239` `static void src_close(wxs_src *src, char *pkg)`
- `net_build` (function) `src/webext_store.c:247` `static dnr_engine *net_build(const wxs_store *s, int verbose)` -- A new engine from every extension's enabled rulesets and run-time rules (spec/dnr.md 1b), * read again from its package.
- `war_extend` (function) `src/webext_store.c:271` `static void war_extend(wxs_store *s, const dnr_engine *e)` -- The files the engine's redirects name, read from each package and appended to its table. * Only this (the writer)...
- `net_start` (function) `src/webext_store.c:296` `static void net_start(wxs_store *s)` -- char *b = src_read(&x->src, paths[k], WX_MAX_FILE_BYTES, &n); char *p = b ? strdup(paths[k]) : NULL; if (p == NULL)...
- `load_one` (function) `src/webext_store.c:301` `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)`
- `name_cmp` (function) `src/webext_store.c:380` `static int name_cmp(const void *a, const void *b)`
- `load_into` (function) `src/webext_store.c:382` `static void load_into(wxs_store *s, const char *root)`
- `wxs_is_disabled` (function) `src/webext_store.c:404` `int wxs_is_disabled(const char *name)`
- `store_new` (function) `src/webext_store.c:409` `static wxs_store *store_new(void)`
- `wxs_load_root` (function) `src/webext_store.c:423` `wxs_store *wxs_load_root(const char *root)`
- `wxs_load_dirs` (function) `src/webext_store.c:431` `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)`
- `wxs_count` (function) `src/webext_store.c:444` `size_t wxs_count(const wxs_store *s)`
- `wxs_id` (function) `src/webext_store.c:445` `const char *wxs_id(const wxs_store *s, size_t i)`
- `wxs_name` (function) `src/webext_store.c:446` `const char *wxs_name(const wxs_store *s, size_t i)`
- `wxs_bundle_for` (function) `src/webext_store.c:466` `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)`
- `wxs_styles` (function) `src/webext_store.c:490` `int wxs_styles(const wxs_store *s, const char *url, int is_frame)`
- `wxs_ext_applies` (function) `src/webext_store.c:501` `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)`
- `wxs_manifest_json` (function) `src/webext_store.c:513` `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_meta` (function) `src/webext_store.c:520` `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_set_dynamic` (function) `src/webext_store.c:527` `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)`
- `dnr_type_of` (function) `src/webext_store.c:563` `static dnr_type dnr_type_of(int dest)`
- `ext_may` (function) `src/webext_store.c:582` `static int ext_may(void *ctx, int ext)` -- case RQM_SCRIPT: case RQM_MODULE: case RQM_WORKER: return DNR_T_SCRIPT; case RQM_IMAGE:    return DNR_T_IMAGE; case...
- `wxs_net_route` (function) `src/webext_store.c:588` `dnr_result wxs_net_route(const wxs_store *s, const char *url, const char *initiator, int dest, co...`
- `wxs_net_decide` (function) `src/webext_store.c:601` `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...`
- `header_block` (function) `src/webext_store.c:605` `static size_t header_block(const wxs_hdr_ask *a, const char *url, const char *method, int respons...`
- `wxs_request_headers` (function) `src/webext_store.c:617` `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...`
- `wxs_response_headers` (function) `src/webext_store.c:622` `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char ...`
- `wxs_redirect_body` (function) `src/webext_store.c:629` `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)`
- `wxs_mime_of` (function) `src/webext_store.c:642` `const char *wxs_mime_of(const char *path)`
- `wxs_net_rule_count` (function) `src/webext_store.c:658` `size_t wxs_net_rule_count(const wxs_store *s)`
- `wxs_set_net` (function) `src/webext_store.c:667` `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,
              ...`
- `wxs_free` (function) `src/webext_store.c:713` `void wxs_free(wxs_store *s)`
- `wxs_ext_id` (function) `src/webext_store.c:725` `const char *wxs_ext_id(const wxs_store *s, size_t ext)`
- `wxs_read` (function) `src/webext_store.c:729` `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)`
- `wxs_bg_bundle` (function) `src/webext_store.c:738` `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_ext_index` (function) `src/webext_store.c:755` `size_t wxs_ext_index(const wxs_store *s, const char *id)`
- `wxs_has_action` (function) `src/webext_store.c:762` `int wxs_has_action(const wxs_store *s, size_t ext)`
- `wxs_popup` (function) `src/webext_store.c:766` `const char *wxs_popup(const wxs_store *s, size_t ext)`
- `wxs_options` (function) `src/webext_store.c:770` `const char *wxs_options(const wxs_store *s, size_t ext)`
- `wxs_page_bundle` (function) `src/webext_store.c:774` `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len)`
- `wxs_page_read` (function) `src/webext_store.c:792` `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const...`
- `wxs_bg_path` (function) `src/webext_store.c:810` `const char *wxs_bg_path(const wxs_store *s, size_t ext)`
- `wxs_bg_doc` (function) `src/webext_store.c:815` `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_apply_api` (function) `src/webext_store.c:849` `int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)`
- `wxs_host_allowed` (function) `src/webext_store.c:869` `int wxs_host_allowed(const wxs_store *s, size_t ext, const char *url)`

## src/webfont.c
Depends on: `include/data_url.h`, `include/webfont.h`
- `candidates` (function) `src/webfont.c:7` `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);`
- `is_ws` (function) `src/webfont.c:19` `static int is_ws(char c)`
- `lower_ch` (function) `src/webfont.c:23` `static int lower_ch(char c)`
- `ci_eq_span` (function) `src/webfont.c:28` `static int ci_eq_span(const char *s, size_t n, const char *kw)` -- #include <stdint.h> #include <stdlib.h> #include <string.h> static int is_ws(char c) { return c == ' ' || c == '\t'...
- `wf_list_free` (function) `src/webfont.c:49` `void wf_list_free(wf_list *l)`
- `wf_ref_move` (function) `src/webfont.c:64` `void wf_ref_move(wf_ref *dst, wf_ref *src)`
- `wf_supported_format` (function) `src/webfont.c:74` `int wf_supported_format(const char *fmt)`
- `emit_slot` (function) `src/webfont.c:86` `static wf_ref *emit_slot(wf_list *out)` -- The base token: `woff2-variations` and `woff2 supports variations` (which the * scanner may have truncated) name the...
- `emit_family_format` (function) `src/webfont.c:101` `static void emit_family_format(wf_ref *r, const char *family, const char *format)`
- `span_is_data` (function) `src/webfont.c:117` `static int span_is_data(const char *span, size_t slen)` -- if (fl >= WF_FAMILY_MAX) fl = WF_FAMILY_MAX - 1; memcpy(r->family, family, fl); r->family[fl] = '\0'; if (format !=...
- `emit` (function) `src/webfont.c:129` `static void emit(wf_list *out, const char *family,
                 const char *url, size_t ulen,...` -- /* True when span[0,slen) is a data: URL (case-insensitive scheme). static int span_is_data(const char *span, size_t...
- `emit_data` (function) `src/webfont.c:146` `static void emit_data(wf_list *out, const char *family,
                      const char *span, s...` -- Appends one data: ref, decoding the bytes NOW (a data: URL never fits url[]; * the bytes ride the ref instead).
- `range_hex` (function) `src/webfont.c:181` `static size_t range_hex(const char *s, size_t n, unsigned long *lo, unsigned long *hi)` -- free(bytes); return; } emit_family_format(r, family, format); r->url[0] = '\0'; r->bold = bold ?
- `range_covers` (function) `src/webfont.c:199` `static int range_covers(const char *s, size_t n, unsigned long cp)` -- Whether a unicode-range value (CSS Fonts 4 4.5) holds cp.
- `has_face` (function) `src/webfont.c:219` `static int has_face(const wf_list *l, const char *family, int bold, int italic)`
- `scan_face_block` (function) `src/webfont.c:230` `static void scan_face_block(const char *s, size_t bstart, size_t bend,
                          ...` -- Parses one @font-face {...} body (bstart..bend, braces excluded) into the block's family/weight/style, then emits...
- `lower_ch` (function) `src/webfont.c:368` `&& lower_ch(s[k]) == 's' && k + 3 < bend
                && lower_ch(s[k + 1]) == 'r' && lower_ch...`
- `wf_scan` (function) `src/webfont.c:484` `int wf_scan(const char *css, size_t len, wf_list *out)`

## src/webfont_load.c
Depends on: `include/data_url.h`, `include/req_meta.h`, `include/text_shape.h`, `include/url.h`, `include/webfont.h`, `include/webfont_load.h`
- `here` (function) `src/webfont_load.c:23` `* filtered here (a "" hint may still name one);`
- `ctype_ok` (function) `src/webfont_load.c:25` `static int ctype_ok(const char *ct)` -- Content types worth downloading as fonts.
- `key_find` (function) `src/webfont_load.c:68` `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)`
- `ref` (function) `src/webfont_load.c:174` `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);`
- `process_refs` (function) `src/webfont_load.c:182` `static void process_refs(wf_cursor *cur, const wf_ref *refs, size_t nrefs, const char *base_url)` -- The registry keeps one face per family, weight and slant: the one that holds the letters wins over a script or...
- `scan_inline` (function) `src/webfont_load.c:195` `static void scan_inline(const char *html, size_t len, const char *page_url,
                     ...` -- Finds inline <style>...</style> bodies in html (case-insensitive tags) and processes each sheet's refs against the...
- `document_pass` (function) `src/webfont_load.c:246` `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
- `wf_load_document` (function) `src/webfont_load.c:281` `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                     co...`
- `wf_prefetch_document` (function) `src/webfont_load.c:287` `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`

## src/wire_h2.c
Depends on: `include/wire_identity.h`
- `real_of` (function) `src/wire_h2.c:30` `static void *real_of(const char *name)` -- _Static_assert(sizeof(wid_h2_setting) == sizeof(nghttp2_settings_entry), "settings layout")...
- `nghttp2_submit_settings` (function) `src/wire_h2.c:32` `WH2_EXPORT int nghttp2_submit_settings(nghttp2_session *session, uint8_t flags,
                 ...`
- `nghttp2_session_set_local_window_size` (function) `src/wire_h2.c:42` `WH2_EXPORT int nghttp2_session_set_local_window_size(nghttp2_session *session, uint8_t flags,
   ...`
- `nghttp2_submit_request` (function) `src/wire_h2.c:50` `WH2_EXPORT int32_t nghttp2_submit_request(nghttp2_session *session,
                             ...`

## src/wire_identity.c
Depends on: `include/wire_identity.h`
- `wid_h2_settings` (function) `src/wire_identity.c:8` `size_t wid_h2_settings(wid_h2_setting *out, size_t cap)`
- `wid_h2_rank` (function) `src/wire_identity.c:20` `int wid_h2_rank(const uint8_t *name, size_t len)`
- `wid_h2_order` (function) `src/wire_identity.c:40` `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap)`
- `wid_rsl_parse` (function) `src/wire_identity.c:57` `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment)`
- `wid_ech_grease` (function) `src/wire_identity.c:65` `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap)`

## src/wire_tls.c
Depends on: `include/wire_identity.h`, `include/wire_tls.h`
- `add_ext` (function) `src/wire_tls.c:10` `static int add_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char **out,
  ...`
- `free_ext` (function) `src/wire_tls.c:40` `static void free_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *out,
 ...`
- `parse_ext` (function) `src/wire_tls.c:46` `static int parse_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *in,
  ...`
- `wtl_apply` (function) `src/wire_tls.c:68` `int wtl_apply(void *ssl_ctx, const wtl_opts *opts)`

## src/wl_display.c
Depends on: `include/wl_display.h`
- `wd_index` (function) `src/wl_display.c:13` `static int wd_index(const char *name, unsigned long *idx)`
- `wd_pick` (function) `src/wl_display.c:27` `int wd_pick(const char *const *names, size_t n, char *out, size_t cap)`
- `wd_resolve_env` (function) `src/wl_display.c:42` `int wd_resolve_env(void)`

## src/wl_guard.c
Depends on: `include/wl_guard.h`
- `guard_main` (function) `src/wl_guard.c:26` `static void *guard_main(void *arg)`
- `wlg_start` (function) `src/wl_guard.c:45` `wl_guard *wlg_start(struct wl_display *display)`
- `wlg_stop` (function) `src/wl_guard.c:61` `void wlg_stop(wl_guard *g)`

## src/ws_hub.c
Depends on: `include/ws_hub.h`
- `dup_str` (function) `src/ws_hub.c:54` `static char *dup_str(const char *s)`
- `job_free` (function) `src/ws_hub.c:63` `static void job_free(wh_job *j)`
- `job_str` (function) `src/ws_hub.c:71` `static int job_str(wh_job *j, size_t slot, const char **field)` -- if (n == (size_t)-1) return NULL; char *d = (char *)malloc(n + 1); if (d != NULL) memcpy(d, s, n + 1); return d; }...
- `open_thread` (function) `src/ws_hub.c:79` `static void *open_thread(void *arg)`
- `conn_clear` (function) `src/ws_hub.c:98` `static void conn_clear(wh_conn *c)`
- `find_id` (function) `src/ws_hub.c:104` `static wh_conn *find_id(wh_hub *h, int id)`
- `find_token` (function) `src/ws_hub.c:110` `static wh_conn *find_token(wh_hub *h, uint64_t token)`
- `wh_new` (function) `src/ws_hub.c:116` `wh_hub *wh_new(void)`
- `wh_free` (function) `src/ws_hub.c:129` `void wh_free(wh_hub *h)`
- `wh_notify_fd` (function) `src/ws_hub.c:144` `int wh_notify_fd(const wh_hub *h)`
- `wh_open_async` (function) `src/ws_hub.c:148` `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg)`
- `wh_on_notify` (function) `src/ws_hub.c:191` `void wh_on_notify(wh_hub *h, wh_emit_fn emit, void *ctx)`
- `wh_send` (function) `src/ws_hub.c:220` `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary)`
- `wh_close` (function) `src/ws_hub.c:227` `void wh_close(wh_hub *h, int id)`
- `wh_close_all` (function) `src/ws_hub.c:233` `void wh_close_all(wh_hub *h)`
- `wh_poll_fds` (function) `src/ws_hub.c:239` `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap)`
- `fail_conn` (function) `src/ws_hub.c:257` `static void fail_conn(wh_conn *c, int id, wh_emit_fn emit, void *ctx)` -- const wh_conn *c = &h->c[i]; if (!c->used || c->pending || c->ws == NULL) continue; int fd = sf_ws_fd(c->ws); if (fd...
- `wh_on_readable` (function) `src/ws_hub.c:265` `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx)`
- `wh_count` (function) `src/ws_hub.c:313` `size_t wh_count(const wh_hub *h)`

## src/xfer_loop.c
Depends on: `include/xfer_loop.h`
- `finish` (function) `src/xfer_loop.c:30` `static void finish(xl_job *j, CURLcode rc)`
- `admit_queued` (function) `src/xfer_loop.c:38` `static void admit_queued(void)`
- `collect_finished` (function) `src/xfer_loop.c:51` `static void collect_finished(void)`
- `loop_main` (function) `src/xfer_loop.c:64` `static void *loop_main(void *arg)`
- `start_loop` (function) `src/xfer_loop.c:76` `static void start_loop(void)`
- `xl_run` (function) `src/xfer_loop.c:96` `CURLcode xl_run(CURL *h)`

## src/zip_read.c
Depends on: `include/webext.h`, `include/zip_read.h`
- `rd16` (function) `src/zip_read.c:31` `static uint16_t rd16(const uint8_t *p)`
- `rd32` (function) `src/zip_read.c:32` `static uint32_t rd32(const uint8_t *p)`
- `zr_crx_payload` (function) `src/zip_read.c:34` `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len)`
- `find_eocd` (function) `src/zip_read.c:61` `static long find_eocd(const uint8_t *d, size_t n)` -- skip = 12u + hs; } else if (ver == 2) { if (len < 16) return NULL; uint64_t ks = rd32(data + 8), ss = rd32(data +...
- `zr_open` (function) `src/zip_read.c:70` `zr_archive *zr_open(const uint8_t *data, size_t len)`
- `zr_count` (function) `src/zip_read.c:111` `size_t zr_count(const zr_archive *a)`
- `zr_name` (function) `src/zip_read.c:113` `const char *zr_name(const zr_archive *a, size_t i)`
- `zr_find` (function) `src/zip_read.c:115` `long zr_find(const zr_archive *a, const char *name)`
- `zr_extract` (function) `src/zip_read.c:121` `uint8_t *zr_extract(const zr_archive *a, size_t i, size_t cap, size_t *len)`
- `zr_free` (function) `src/zip_read.c:156` `void zr_free(zr_archive *a)`

## src/zoom.c
Depends on: `include/zoom.h`
- `zm_clamp` (function) `src/zoom.c:14` `int zm_clamp(int pct)`
- `zm_zoom_in` (function) `src/zoom.c:20` `int zm_zoom_in(int pct)`
- `zm_zoom_out` (function) `src/zoom.c:28` `int zm_zoom_out(int pct)`
- `zm_reset` (function) `src/zoom.c:36` `int zm_reset(void)`
- `zm_scale` (function) `src/zoom.c:40` `double zm_scale(int pct)`
- `zm_apply` (function) `src/zoom.c:44` `double zm_apply(double base_px, int pct)`

## tools/csplit.py
- `skip_ws_comments` (function) `tools/csplit.py:43` `def skip_ws_comments(j)`
- `strip_comments` (function) `tools/csplit.py:124` `def strip_comments(s)`
- `strip_strings` (function) `tools/csplit.py:129` `def strip_strings(s)`
- `unit_of` (function) `tools/csplit.py:167` `def unit_of(line)`
- `unstatic` (function) `tools/csplit.py:198` `def unstatic(s)`

## tools/css_props.py
- `cstr` (function) `tools/css_props.py:25` `def cstr(s)`
- `main` (function) `tools/css_props.py:29` `def main()`

## tools/fbench.py
- `load_baseline` (function) `tools/fbench.py:53` `def load_baseline()`
- `load_current` (function) `tools/fbench.py:66` `def load_current()`
- `luma` (function) `tools/fbench.py:79` `def luma(img)`
- `bands` (function) `tools/fbench.py:83` `def bands(fd, ff, band)`
- `sbs` (function) `tools/fbench.py:95` `def sbs(name, start, nrows)`
- `publish_readme` (function) `tools/fbench.py:114` `def publish_readme(name, score)` -- Rewrite the README picture of `name` and the score printed beside its label.
- `run_timer` (function) `tools/fbench.py:140` `def run_timer(tool, pages, runs)` -- Runs a timing tool over the pages; returns ({name: median ms}, exit code).
- `load_timing_baseline` (function) `tools/fbench.py:158` `def load_timing_baseline()`
- `publish_timing` (function) `tools/fbench.py:171` `def publish_timing(rows)` -- Rewrites the README timing table (between the markers) for the README pages timed.
- `timing` (function) `tools/fbench.py:193` `def timing(names, runs, readme)`
- `main` (function) `tools/fbench.py:227` `def main()`

## tools/ffbreaks.py
- `samples` (function) `tools/ffbreaks.py:55` `def samples()`
- `main` (function) `tools/ffbreaks.py:68` `def main()`

## tools/ffgeom.py
- `load_rows` (function) `tools/ffgeom.py:116` `def load_rows(path)`
- `lum` (function) `tools/ffgeom.py:169` `def lum(p)`
- `lum_at` (function) `tools/ffgeom.py:181` `def lum_at(x, y)`
- `bit` (function) `tools/ffgeom.py:206` `def bit(grid_row, cell, origin)`
- `word` (function) `tools/ffgeom.py:209` `def word(grid_row, origin)`
- `decode` (function) `tools/ffgeom.py:239` `def decode(path)`
- `probe` (function) `tools/ffgeom.py:265` `def probe(page, selector, out_html)`
- `height_probe` (function) `tools/ffgeom.py:279` `def height_probe(page, out_html)`
- `height` (function) `tools/ffgeom.py:292` `def height(path)` -- Decodes the scrollHeight carried by the #__ffh sentinel: the probe encodes one rect (its height), which decode()...
- `main` (function) `tools/ffgeom.py:301` `def main(argv)`

## tools/ffq.py
- `main` (function) `tools/ffq.py:22` `def main()`

## tools/ffshot.py
- `main` (function) `tools/ffshot.py:24` `def main()`

## tools/fftime.py
- `main` (function) `tools/fftime.py:38` `def main()`

## tools/gen_psl.c
- `vec_push` (function) `tools/gen_psl.c:27` `static void vec_push(vec *v, const char *s)`
- `cmp_str` (function) `tools/gen_psl.c:38` `static int cmp_str(const void *a, const void *b)`
- `sort_unique` (function) `tools/gen_psl.c:43` `static void sort_unique(vec *v)` -- v->cap = v->cap ? v->cap * 2 : 1024; v->items = (char **)realloc(v->items, v->cap * sizeof *v->items); if (v->items...
- `ascii_lower` (function) `tools/gen_psl.c:55` `static void ascii_lower(char *s)` -- /* Sorts then drops adjacent duplicates in place. static void sort_unique(vec *v) { qsort(v->items, v->len, sizeof...
- `emit` (function) `tools/gen_psl.c:61` `static void emit(const char *name, vec *v)`
- `main` (function) `tools/gen_psl.c:67` `int main(int argc, char **argv)`

## tools/guiscroll.py
Depends on: `tools/guitime.py`
- `phase_ms` (function) `tools/guiscroll.py:38` `def phase_ms(line, phase)`
- `one_page` (function) `tools/guiscroll.py:48` `def one_page(binary, page, env, prof, tmp, notches, hover)`
- `main` (function) `tools/guiscroll.py:95` `def main()`
- `procs_display` (function) `tools/guiscroll.py:149` `def procs_display(procs)` -- The X display guitime.start_display put Xvfb on (it is the second process's argv).

## tools/guishot.py
Depends on: `tools/guitime.py`
- `xdo` (function) `tools/guishot.py:47` `def xdo(env)`
- `drag` (function) `tools/guishot.py:52` `def drag(xenv, spec)`
- `act` (function) `tools/guishot.py:64` `def act(xenv, spec)` -- One step of --act.
- `main` (function) `tools/guishot.py:89` `def main()`

## tools/guistall.py
Depends on: `tools/guitime.py`
- `phases_of` (function) `tools/guistall.py:37` `def phases_of(lines)`
- `drive` (function) `tools/guistall.py:49` `def drive(xenv)`
- `xdo` (function) `tools/guistall.py:50` `def xdo()`
- `one_page` (function) `tools/guistall.py:66` `def one_page(a, url, env, tmp)`
- `main` (function) `tools/guistall.py:95` `def main()`

## tools/guitime.py
Imported by: `tools/guiscroll.py`, `tools/guishot.py`, `tools/guistall.py`
- `start_display` (function) `tools/guitime.py:34` `def start_display(workdir)` -- Starts Xvfb and a nested weston; returns (env, processes) or None when unavailable.
- `one_run` (function) `tools/guitime.py:67` `def one_run(binary, page, env, hosts_dir, tmp)`
- `main` (function) `tools/guitime.py:96` `def main()`

## tools/idl_dump.js
- `walk` (function) `tools/idl_dump.js:2`

## tools/idl_lengths.py
- `load` (function) `tools/idl_lengths.py:18` `def load(path)`
- `keep` (function) `tools/idl_lengths.py:28` `def keep(key)`
- `main` (function) `tools/idl_lengths.py:37` `def main()`

## tools/idl_parents.py
- `main` (function) `tools/idl_parents.py:32` `def main()`

## tools/mutate.py
- `line_sites` (function) `tools/mutate.py:41` `def line_sites(text)`
- `mutate_line` (function) `tools/mutate.py:75` `def mutate_line(line, op)`
- `find_modules` (function) `tools/mutate.py:107` `def find_modules(root)`
- `run_make` (function) `tools/mutate.py:116` `def run_make(root, target)`
- `run_bin` (function) `tools/mutate.py:125` `def run_bin(path)`
- `main` (function) `tools/mutate.py:137` `def main(argv)`

## tools/pngdiff.c
- `pd_reader_close` (function) `tools/pngdiff.c:79` `static void pd_reader_close(pd_reader *r)`
- `pd_reader_open` (function) `tools/pngdiff.c:88` `static int pd_reader_open(pd_reader *r, const char *path)` -- Opens `path` and normalises whatever colour type it carries into 8-bit RGB, so * the two passes below can assume...
- `png_set_background` (function) `tools/pngdiff.c:116` `png_set_background(r->png, &(png_color_16)` -- Compose against white rather than dropping alpha: a transparent region of a screenshot is what the viewer would see...
- `pd_lum` (function) `tools/pngdiff.c:141` `static double pd_lum(const png_byte *p)`
- `pd_background` (function) `tools/pngdiff.c:147` `static int pd_background(const char *path, double *out_bg)` -- Pass 1: the modal luminance IS the page background.
- `pd_profile_of` (function) `tools/pngdiff.c:175` `static int pd_profile_of(const char *path, pd_profile *out)` -- int b = (int)(pd_lum(&r.row[(size_t)x * 3u]) + 0.5); if (b < 0) b = 0; if (b > 255) b = 255; hist[b]++; } } int best...
- `pd_mae` (function) `tools/pngdiff.c:227` `static double pd_mae(const double *a, const double *b, size_t n)`
- `main` (function) `tools/pngdiff.c:233` `int main(int argc, char **argv)`

## tools/pngprof.py
- `load_rows` (function) `tools/pngprof.py:41` `def load_rows(path)`
- `lum` (function) `tools/pngprof.py:95` `def lum(p)`
- `render_glyph` (function) `tools/pngprof.py:99` `def render_glyph(v)`
- `main` (function) `tools/pngprof.py:109` `def main(argv)`

## tools/prune.py
- `main` (function) `tools/prune.py:21` `def main()`

## tools/snapshot.py
- `fetch` (function) `tools/snapshot.py:18` `def fetch(url)`
- `expand_imports` (function) `tools/snapshot.py:32` `def expand_imports(css, base, depth)` -- Replace each @import with the imported text (wrapped in @media when the import carries a media condition), resolved...
- `repl` (function) `tools/snapshot.py:35` `def repl(m)`
- `inline_css` (function) `tools/snapshot.py:49` `def inline_css(html, base)`
- `repl` (function) `tools/snapshot.py:50` `def repl(m)`
- `main` (function) `tools/snapshot.py:74` `def main()`

## tools/snapshot_age.py
- `main` (function) `tools/snapshot_age.py:16` `def main()`

