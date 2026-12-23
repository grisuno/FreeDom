# Subsystem: src (page 18 of 19)
Previous: [KB_src_p17.md](KB_src_p17.md)

## src/video_pick.c
- Doc: Only an absolute http(s) URL names a stream the decoder can fetch; anything else a script stored...
- Layer: utility
- Language: c
- Symbols:
  - `vpk_first_video` (function, line 15) `const char *vpk_first_video(const pv_view *v)`
  - `vpk_own_player` (function, line 26) `int vpk_own_player(const pv_view *v)`
  - `vpk_for_frame` (function, line 35) `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)`
- Depends on: `include/video_pick.h`

## src/video_scan.c
- Doc: vsc_document: Scans a body buffer for `.m3u8` (HLS) or `.mp4` (progressive) video URLs.
- Layer: utility
- Language: c
- Symbols:
  - `vsc_document` (function, line 11) `int vsc_document(const char *body, size_t blen, char *out, size_t outsz)`
- Depends on: `include/video_scan.h`

## src/wamr_glue.c
- Layer: utility
- Language: c
- Symbols:
  - `rt_of` (function, line 16) `static wasm_module_inst_t rt_of(struct wasm_instance_t *inst)`
  - `wg_set_budget` (function, line 20) `int wg_set_budget(struct wasm_instance_t *inst, int instructions)`
  - `wg_memory` (function, line 29) `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)`
  - `wg_memory_grow` (function, line 42) `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)`
  - `wg_quiet` (function, line 53) `void wg_quiet(void)`
  - `wg_prime_stack` (function, line 57) `void wg_prime_stack(void)`
  - `wg_malloc` (function, line 67) `static void *wg_malloc(unsigned int size)`
  - `memcpy` (function, line 71) `memcpy(p, &(size_t)`
  - `wg_free` (function, line 76) `static void wg_free(void *ptr)`
  - `wg_realloc` (function, line 85) `static void *wg_realloc(void *ptr, unsigned int size)`
  - `memcpy` (function, line 94) `memcpy(q, &(size_t)`
  - `wg_engine_new` (function, line 99) `struct wasm_engine_t *wg_engine_new(size_t budget)`
  - `wg_heap_used` (function, line 109) `size_t wg_heap_used(void)`
  - `configuration` (function, line 3) `* configuration (WAMR_CFLAGS);`
  - `WG_HDR` (macro, line 65) `#define WG_HDR`
- Depends on: `include/wamr_glue.h`

## src/web_request.c
- Doc: can_block: #include <stdio.h> #include <stdlib.h> #include <string.h> #include "json_lite.h"...
- Layer: utility
- Language: c
- Symbols:
  - `wr_list` (struct, line 22)
  - `wr_listener` (struct, line 24)
  - `wr_ext` (struct, line 33)
  - `wr_filter` (struct, line 40)
  - `wr_state` (struct, line 42)
  - `out` (struct, line 277)
  - `hdr` (struct, line 453)
  - `id` (type_alias, line 23) `typedef struct wr_listener { uint64_t id;`
  - `perm_block` (type_alias, line 32) `typedef struct wr_ext { int perm, perm_block;`
  - `id` (type_alias, line 39) `typedef struct wr_filter { uint64_t id;`
  - `can_block` (function, line 20) `static int can_block(wr_event ev)`
  - `wr_type_name` (function, line 48) `const char *wr_type_name(int dest)`
  - `list_free` (function, line 64) `static void list_free(wr_list *l)`
  - `list_add` (function, line 71) `static int list_add(wr_list *l, const char *s)`
  - `list_read` (function, line 81) `static int list_read(const jsl_doc *d, int node, wr_list *l, size_t cap)`
  - `listener_free` (function, line 91) `static void listener_free(wr_listener *l)`
  - `listeners_clear` (function, line 96) `static void listeners_clear(wr_ext *x)`
  - `wr_new` (function, line 103) `wr_state *wr_new(void)`
  - `wr_ext_gone` (function, line 105) `void wr_ext_gone(wr_state *s, uint16_t ext)`
  - `ext_clear` (function, line 113) `static void ext_clear(wr_ext *x)`
  - `wr_free` (function, line 119) `void wr_free(wr_state *s)`
  - `wr_set_ext` (function, line 125) `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len)`
  - `wr_may_block` (function, line 150) `int wr_may_block(const wr_state *s, uint16_t ext)`
  - `split` (function, line 155) `static int split(const char *d, size_t len, char k, uint64_t *id, size_t *rest)`
  - `unlisten` (function, line 169) `static void unlisten(wr_ext *x, uint64_t id)`
  - `listen_to` (function, line 179) `static void listen_to(wr_ext *x, uint64_t id, const char *json, size_t len)`
  - `filter_drop` (function, line 208) `static int filter_drop(wr_state *s, uint16_t ext, uint64_t id)`
  - `filter_add` (function, line 218) `static void filter_add(wr_state *s, uint16_t ext, uint64_t id)`
  - `wr_message` (function, line 225) `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len)`
  - `matchable` (function, line 238) `static const char *matchable(const char *url, char buf[WX_URL_MAX + 1])`
  - `any_match` (function, line 246) `static int any_match(const wr_list *l, const char *url)`
  - `has` (function, line 251) `static int has(const wr_list *l, const char *s)`
  - `covered` (function, line 257) `static int covered(const wr_ext *x, const wr_request *r)`
  - `wr_filter_take` (function, line 263) `int wr_filter_take(wr_state *s, uint16_t ext, const wr_request *r)`
  - `wr_filter_piece` (function, line 268) `int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, siz...`
  - `put` (function, line 279) `static void put(out *o, const char *s, size_t l)`
  - `puts_` (function, line 294) `static void puts_(out *o, const char *s)`
  - `put_field` (function, line 297) `static void put_field(out *o, const char *key, const char *v, size_t max)`
  - `next_line` (function, line 309) `static int next_line(const char **p, const char **name, size_t *nl, const char **value, size_t *vl)`
  - `put_headers` (function, line 326) `static void put_headers(out *o, const char *key, const char *lines)`
  - `wr_question` (function, line 351) `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask...`
  - `wr_answer_id` (function, line 413) `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen)`
  - `wr_answer` (function, line 423) `wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap)`
  - `ieq` (function, line 442) `static int ieq(const char *a, size_t n, const char *b, size_t m)`
  - `nth_answer` (function, line 456) `static int nth_answer(const jsl_doc *d, int list, const char *name, size_t nl, size_t k, hdr *h)`
  - `nth_line` (function, line 466) `static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h)`
  - `add_op` (function, line 473) `static int add_op(char *block, size_t cap, ho_side side, char op, const hdr *h)`
  - `diff_name` (function, line 480) `static int diff_name(const jsl_doc *d, int list, ho_side side, const char *lines, const hdr *h, c...`
  - `wr_answer_headers` (function, line 501) `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block,...`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
- Depends on: `include/json_lite.h`, `include/req_meta.h`, `include/request_policy.h`, `include/web_request.h`, `include/webext.h`

## src/web_storage.c
- Doc: utf8_ok: Well-formed UTF-8, allowing encoded surrogates (WTF-8): a JS string may hold a lone...
- Layer: data_access
- Language: c
- Symbols:
  - `wst_origin` (struct, line 12)
  - `wst_db` (struct, line 20)
  - `key_ref` (struct, line 54)
  - `get_u32` (function, line 25) `static uint32_t get_u32(const unsigned char *p)`
  - `utf8_ok` (function, line 32) `static int utf8_ok(const unsigned char *s, size_t n)`
  - `key_cmp` (function, line 56) `static int key_cmp(const void *a, const void *b)`
  - `check` (function, line 65) `static int check(const char *blob, size_t len, size_t *bytes_out)`
  - `wst_decode_check` (function, line 101) `int wst_decode_check(const char *blob, size_t len)`
  - `wst_new` (function, line 105) `wst_db *wst_new(void)`
  - `wst_free` (function, line 109) `void wst_free(wst_db *db)`
  - `find` (function, line 118) `static wst_origin *find(const wst_db *db, const char *origin)`
  - `wst_encode` (function, line 125) `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)`
  - `wst_replace` (function, line 140) `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)`
  - `wst_origin_bytes` (function, line 175) `size_t wst_origin_bytes(const wst_db *db, const char *origin)`
  - `wst_foreach` (function, line 181) `int wst_foreach(const char *blob, size_t len,
                void (*fn)(void *ctx, const char *k...`
  - `put_u32` (function, line 201) `static void put_u32(char *b, uint32_t v)`
  - `wst_pack` (function, line 206) `int wst_pack(const char *const *keys, const size_t *klens,
             const char *const *vals, ...`
- Depends on: `include/web_storage.h`

## src/web_store.c
- Doc: field: The next field of a protobuf message.
- Layer: data_access
- Language: c
- Symbols:
  - `span` (struct, line 23)
  - `crx3` (struct, line 25)
  - `signed_data` (type_alias, line 24) `typedef struct crx3 { span signed_data;`
  - `id_ok` (function, line 33) `static int id_ok(const char *s, size_t n)`
  - `cws_item_id` (function, line 40) `int cws_item_id(const char *url, char out[CWS_ID_LEN + 1])`
  - `cws_crx_url` (function, line 63) `int cws_crx_url(const char *id, char *out, size_t cap)`
  - `varint` (function, line 73) `static int varint(span *s, uint64_t *v)`
  - `field` (function, line 86) `static int field(span *s, uint64_t *no, span *body)`
  - `parse` (function, line 110) `static int parse(const uint8_t *d, size_t len, crx3 *c)`
  - `id_text` (function, line 138) `static void id_text(const uint8_t *b, char out[CWS_ID_LEN + 1])`
  - `cws_crx_id` (function, line 146) `int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])`
  - `signs` (function, line 155) `static int signs(const crx3 *c, size_t i)`
  - `cws_crx_verify` (function, line 179) `cws_status cws_crx_verify(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])`
  - `CRX_HEAD` (macro, line 17) `#define CRX_HEAD`
  - `CRX_ID_BYTES` (macro, line 18) `#define CRX_ID_BYTES`
  - `PB_RSA` (macro, line 19) `#define PB_RSA`
  - `PB_ECDSA` (macro, line 20) `#define PB_ECDSA`
  - `PB_SIGNED` (macro, line 21) `#define PB_SIGNED`
- Depends on: `include/web_store.h`

## src/webcaps.c
- Layer: utility
- Language: c
- Symbols:
  - `wc_safe` (function, line 12) `wc_caps wc_safe(void)`
  - `wc_derive` (function, line 17) `wc_caps wc_derive(wc_input in)`
  - `wc_from_flags` (function, line 45) `wc_caps wc_from_flags(bool js, bool css, bool images)`
  - `wc_render_caps` (function, line 56) `rdp_caps wc_render_caps(wc_caps c)`
  - `wc_tick_quota` (function, line 63) `int wc_tick_quota(const wc_caps *c)`
- Depends on: `include/webcaps.h`

## src/webcrypto.c
- Doc: webcrypto -- the primitives behind crypto.subtle (spec/webcrypto.md).
- Layer: utility
- Language: c
- Symbols:
  - `wcr_scalar_len` (function, line 22) `size_t wcr_scalar_len(wcr_curve c)`
  - `wcr_point_len` (function, line 23) `size_t wcr_point_len(wcr_curve c)`
  - `wcr_hash_len` (function, line 24) `size_t wcr_hash_len(wcr_hash h)`
  - `wcr_random` (function, line 26) `int wcr_random(uint8_t *out, size_t n)`
  - `ec_key` (function, line 32) `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)`
  - `ec_parts` (function, line 61) `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)`
  - `curve_of` (function, line 77) `static wcr_curve curve_of(EVP_PKEY *pkey)`
  - `wcr_ec_generate` (function, line 89) `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)`
  - `wcr_ec_check` (function, line 97) `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)`
  - `wcr_ec_pair_check` (function, line 104) `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)`
  - `wcr_ecdh` (function, line 111) `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)`
  - `p1363_from_der` (function, line 143) `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)`
  - `wcr_ecdsa_sign` (function, line 154) `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,
                 ...`
  - `wcr_ecdsa_verify` (function, line 171) `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,
   ...`
  - `wcr_hmac` (function, line 201) `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...`
  - `aes` (function, line 210) `static const EVP_CIPHER *aes(size_t klen, const char *mode)`
  - `wcr_aes_gcm` (function, line 219) `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
      ...`
  - `wcr_aes_cbc` (function, line 260) `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...`
  - `wcr_aes_ctr` (function, line 278) `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,
     ...`
  - `wcr_hkdf` (function, line 304) `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,
          ...`
  - `wcr_pbkdf2` (function, line 324) `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,
        ...`
  - `wcr_spki_encode` (function, line 336) `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)`
  - `wcr_spki_decode` (function, line 349) `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)`
  - `wcr_pkcs8_encode` (function, line 364) `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...`
  - `wcr_pkcs8_decode` (function, line 378) `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)`
  - `wcr_prime` (function, line 396) `void wcr_prime(void)`
- Depends on: `include/webcrypto.h`, `include/webcrypto_rsa.h`

## src/webcrypto_rsa.c
- Doc: webcrypto_rsa -- see include/webcrypto_rsa.h and spec/webcrypto.md ("RSA").
- Layer: utility
- Language: c
- Symbols:
  - `encode` (function, line 20) `static int encode(EVP_PKEY *k, int priv, wrs_key *out)`
  - `decode` (function, line 41) `static EVP_PKEY *decode(const uint8_t *der, size_t n, int priv)`
  - `key_of` (function, line 59) `static EVP_PKEY *key_of(const wrs_key *k, int priv)`
  - `sound` (function, line 64) `static int sound(EVP_PKEY *k, int priv)`
  - `generate` (function, line 81) `static EVP_PKEY *generate(unsigned bits, unsigned e)`
  - `wrs_generate` (function, line 94) `int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub)`
  - `wrs_import` (function, line 103) `int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out)`
  - `wrs_parts` (function, line 112) `int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count)`
  - `wrs_from_parts` (function, line 128) `int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out)`
  - `oaep` (function, line 152) `static int oaep(int enc, const wrs_key *key, wcr_hash h, const uint8_t *label, size_t ln, const u...`
  - `wrs_encrypt` (function, line 176) `int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *i...`
  - `wrs_decrypt` (function, line 181) `int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *...`
  - `signature` (function, line 187) `static int signature(int make, const wrs_key *key, wrs_scheme s, wcr_hash h, int salt, const uint...`
  - `wrs_sign` (function, line 215) `int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t ...`
  - `wrs_verify` (function, line 224) `int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t...`
  - `wrs_prime` (function, line 229) `void wrs_prime(void)`
- Depends on: `include/webcrypto_rsa.h`

## src/webext.c
- Doc: --- small helpers ---
- Layer: utility
- Language: c
- Symbols:
  - `url_parts` (struct, line 75)
  - `sbuf` (struct, line 999)
  - `dup_n` (function, line 17) `static char *dup_n(const char *s, size_t n)`
  - `lower` (function, line 26) `static char lower(char c)`
  - `eq_ci` (function, line 28) `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)`
  - `list_free` (function, line 34) `static void list_free(wx_list *l)`
  - `star_match` (function, line 42) `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)`
  - `wx_path_ok` (function, line 56) `int wx_path_ok(const char *rel)`
  - `split_url` (function, line 81) `static int split_url(const char *url, url_parts *u)`
  - `scheme_is` (function, line 109) `static int scheme_is(const url_parts *u, const char *s)`
  - `web_scheme` (function, line 111) `static int web_scheme(const url_parts *u)`
  - `wx_match_pattern` (function, line 115) `int wx_match_pattern(const char *pattern, const char *url)`
  - `wx_glob` (function, line 162) `int wx_glob(const char *glob, const char *url)`
  - `url_no_fragment` (function, line 167) `static size_t url_no_fragment(const char *url)`
  - `any_pattern` (function, line 169) `static int any_pattern(const wx_list *l, const char *url)`
  - `any_glob` (function, line 174) `static int any_glob(const wx_list *l, const char *url)`
  - `wx_cscript_applies` (function, line 183) `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)`
  - `read_list` (function, line 199) `static int read_list(const jsl_doc *d, int obj, const char *key, int path_mode, wx_list *l, uint3...`
  - `cscript_free` (function, line 230) `static void cscript_free(wx_cscript *c)`
  - `read_cscript` (function, line 238) `static int read_cscript(const jsl_doc *d, int o, int registered, wx_cscript *c)`
  - `read_cscripts` (function, line 266) `static int read_cscripts(const jsl_doc *d, int cs, size_t cap, int registered, wx_manifest *out)`
  - `wx_cscripts_parse` (function, line 277) `wx_status wx_cscripts_parse(const char *arr, size_t len, wx_manifest *out)`
  - `sanitized_id` (function, line 290) `static char *sanitized_id(const char *s, int braces)`
  - `text_field` (function, line 304) `static char *text_field(const jsl_doc *d, int root, const char *key)`
  - `gecko_id` (function, line 311) `static const char *gecko_id(const jsl_doc *d, int root)`
  - `wx_manifest_free` (function, line 321) `void wx_manifest_free(wx_manifest *m)`
  - `has_permission` (function, line 338) `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)`
  - `read_dnr` (function, line 350) `static int read_dnr(const jsl_doc *d, int root, wx_manifest *m)`
  - `read_bg` (function, line 399) `static int read_bg(const jsl_doc *d, int root, wx_manifest *m)`
  - `read_pages` (function, line 429) `static int read_pages(const jsl_doc *d, int root, wx_manifest *m)`
  - `wx_ext_url` (function, line 444) `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)`
  - `wx_ext_canonical` (function, line 471) `int wx_ext_canonical(const char *url, char *out, size_t cap)`
  - `wx_manifest_parse` (function, line 485) `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)`
  - `name_char` (function, line 524) `static int name_char(char c)`
  - `message_of` (function, line 528) `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)`
  - `wx_i18n_expand` (function, line 538) `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)`
  - `le32` (function, line 569) `static void le32(uint8_t *p, uint32_t v)`
  - `rd32` (function, line 570) `static uint32_t rd32(const uint8_t *p)`
  - `wx_buf_init` (function, line 572) `void wx_buf_init(wx_buf *b)`
  - `wx_buf_free` (function, line 574) `void wx_buf_free(wx_buf *b)`
  - `wx_buf_add` (function, line 576) `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...`
  - `wx_buf_mark` (function, line 604) `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)`
  - `wx_buf_rollback` (function, line 609) `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)`
  - `wx_buf_take` (function, line 615) `uint8_t *wx_buf_take(wx_buf *b, size_t *len)`
  - `wx_empty_bundle` (function, line 626) `uint8_t *wx_empty_bundle(size_t *len)`
  - `wx_bundle_ext_mask` (function, line 635) `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)`
  - `wx_bundle_decode` (function, line 652) `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)`
  - `sput` (function, line 1001) `static void sput(sbuf *s, const char *t, size_t l)`
  - `ident_ok` (function, line 1019) `static int ident_ok(const char *c)`
  - `leads` (function, line 1031) `* page code leads (through .constructor) to the PAGE's Function, never to this global. */
static ...`
  - `wx_js_world` (function, line 1070) `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len)`
  - `SLIT` (function, line 1074) `SLIT(&s, "(function()`
  - `wx_js_user_world` (function, line 1095) `char *wx_js_user_world(size_t *len)`
  - `SLIT` (function, line 1098) `SLIT(&s, "(function()`
  - `wx_js_user_begin` (function, line 1106) `char *wx_js_user_begin(const char *metadata, size_t mlen, size_t *len)`
  - `SLIT` (function, line 1110) `SLIT(&s, "(function()`
  - `wx_js_inject_main` (function, line 1119) `char *wx_js_inject_main(const char *chan, uint64_t id, const char *json, size_t jlen, size_t *len)`
  - `SLIT` (function, line 1126) `SLIT(&s, "(function()`
  - `wx_js_program_ch` (function, line 1139) `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,
          ...`
  - `SLIT` (function, line 1153) `SLIT(&s, "(function()`
  - `ok` (function, line 197) `* 0 ok (absent key = empty list), -1 the entry must be dropped. */ _Static_assert(WX_MAX_FILES <= 32u, "one bit per...`
  - `WX_MAX_PATTERN_LEN` (macro, line 9) `#define WX_MAX_PATTERN_LEN`
  - `WX_MAX_PATH_LEN` (macro, line 10) `#define WX_MAX_PATH_LEN`
  - `WX_ID_MAX` (macro, line 11) `#define WX_ID_MAX`
  - `WX_HDR` (macro, line 12) `#define WX_HDR`
  - `WX_ITEM_HDR` (macro, line 13) `#define WX_ITEM_HDR`
  - `WX_RUN_INJECTION` (macro, line 691) `#define WX_RUN_INJECTION`
  - `SLIT` (macro, line 1017) `#define SLIT(s, lit)`
- Depends on: `include/json_lite.h`, `include/webext.h`

## src/webext_store.c
- Doc: wxs_src: Where an extension's files come from: its directory, or the ZIP of a .xpi/.crx/.zip *...
- Layer: data_access
- Language: c
- Symbols:
  - `wxs_file` (struct, line 22)
  - `wxs_entry` (struct, line 27)
  - `wxs_src` (struct, line 33)
  - `wxs_ext` (struct, line 38)
  - `wxs_dyn` (struct, line 62)
  - `wxs_store` (struct, line 69)
  - `ext_perm` (struct, line 582)
  - `dfd` (type_alias, line 33) `typedef struct wxs_src { int dfd;`
  - `m` (type_alias, line 37) `typedef struct wxs_ext { wx_manifest m;`
  - `m` (type_alias, line 62) `typedef struct wxs_dyn { wx_manifest m;`
  - `read_beneath` (function, line 80) `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)`
  - `src_read` (function, line 125) `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)`
  - `files_free` (function, line 134) `static void files_free(wxs_file *f, size_t n)`
  - `entries_free` (function, line 142) `static void entries_free(wxs_entry *en, const wx_manifest *m)`
  - `dyn_free` (function, line 150) `static void dyn_free(wxs_dyn *d)`
  - `ext_free` (function, line 158) `static void ext_free(wxs_ext *x)`
  - `read_list` (function, line 175) `static wxs_file *read_list(const wxs_src *src, const wx_list *l, uint32_t code)`
  - `messages_of` (function, line 188) `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)`
  - `package_suffix` (function, line 205) `static const char *package_suffix(const char *name)`
  - `src_close` (function, line 242) `static void src_close(wxs_src *src, char *pkg)`
  - `net_build` (function, line 250) `static dnr_engine *net_build(const wxs_store *s, int verbose)`
  - `war_extend` (function, line 274) `static void war_extend(wxs_store *s, const dnr_engine *e)`
  - `net_start` (function, line 299) `static void net_start(wxs_store *s)`
  - `load_one` (function, line 304) `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)`
  - `name_cmp` (function, line 383) `static int name_cmp(const void *a, const void *b)`
  - `load_into` (function, line 385) `static void load_into(wxs_store *s, const char *root)`
  - `wxs_is_disabled` (function, line 407) `int wxs_is_disabled(const char *name)`
  - `store_new` (function, line 412) `static wxs_store *store_new(void)`
  - `wxs_load_root` (function, line 426) `wxs_store *wxs_load_root(const char *root)`
  - `wxs_load_dirs` (function, line 434) `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)`
  - `wxs_count` (function, line 447) `size_t wxs_count(const wxs_store *s)`
  - `wxs_id` (function, line 448) `const char *wxs_id(const wxs_store *s, size_t i)`
  - `wxs_name` (function, line 449) `const char *wxs_name(const wxs_store *s, size_t i)`
  - `wxs_bundle_for` (function, line 478) `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)`
  - `wxs_styles` (function, line 502) `int wxs_styles(const wxs_store *s, const char *url, int is_frame)`
  - `wxs_ext_applies` (function, line 513) `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)`
  - `wxs_manifest_json` (function, line 525) `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_meta` (function, line 532) `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_set_dynamic` (function, line 539) `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)`
  - `dnr_type_of` (function, line 566) `static dnr_type dnr_type_of(int dest)`
  - `ext_may` (function, line 585) `static int ext_may(void *ctx, int ext)`
  - `wxs_net_route` (function, line 591) `dnr_result wxs_net_route(const wxs_store *s, const char *url, const char *initiator, int dest, co...`
  - `wxs_net_decide` (function, line 604) `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...`
  - `header_block` (function, line 608) `static size_t header_block(const wxs_hdr_ask *a, const char *url, const char *method, int respons...`
  - `wxs_request_headers` (function, line 620) `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...`
  - `wxs_response_headers` (function, line 625) `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char ...`
  - `wxs_redirect_body` (function, line 632) `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)`
  - `wxs_mime_of` (function, line 645) `const char *wxs_mime_of(const char *path)`
  - `wxs_net_rule_count` (function, line 661) `size_t wxs_net_rule_count(const wxs_store *s)`
  - `wxs_set_net` (function, line 670) `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,
              ...`
  - `wxs_free` (function, line 716) `void wxs_free(wxs_store *s)`
  - `wxs_ext_id` (function, line 728) `const char *wxs_ext_id(const wxs_store *s, size_t ext)`
  - `wxs_read` (function, line 732) `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)`
  - `wxs_bg_bundle` (function, line 741) `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_ext_index` (function, line 758) `size_t wxs_ext_index(const wxs_store *s, const char *id)`
  - `wxs_has_action` (function, line 765) `int wxs_has_action(const wxs_store *s, size_t ext)`
  - `wxs_popup` (function, line 769) `const char *wxs_popup(const wxs_store *s, size_t ext)`
  - `wxs_options` (function, line 773) `const char *wxs_options(const wxs_store *s, size_t ext)`
  - `wxs_page_bundle` (function, line 777) `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len)`
  - `wxs_page_read` (function, line 795) `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const...`
  - `wxs_bg_path` (function, line 813) `const char *wxs_bg_path(const wxs_store *s, size_t ext)`
  - `wxs_bg_doc` (function, line 818) `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_apply_api` (function, line 852) `int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)`
  - `wxs_host_allowed` (function, line 872) `int wxs_host_allowed(const wxs_store *s, size_t ext, const char *url)`
  - `_GNU_SOURCE` (macro, line 1) `#define _GNU_SOURCE`
  - `WXS_MAX_RULES_FILE` (macro, line 55) `#define WXS_MAX_RULES_FILE`
  - `WXS_MAX_REDIRECTS` (macro, line 56) `#define WXS_MAX_REDIRECTS`
  - `WXS_MAX_ASSET` (macro, line 57) `#define WXS_MAX_ASSET`
  - `WXS_ID_CAP` (macro, line 58) `#define WXS_ID_CAP`
- Depends on: `include/ext_api.h`, `include/header_ops.h`, `include/json_lite.h`, `include/req_meta.h`, `include/url.h`, `include/webext.h`, `include/webext_store.h`, `include/zip_read.h`

## src/webfont.c
- Doc: ci_eq_span: #include <stdint.h> #include <stdlib.h> #include <string.h> static int is_ws(char c)...
- Layer: utility
- Language: c
- Symbols:
  - `is_ws` (function, line 19) `static int is_ws(char c)`
  - `lower_ch` (function, line 23) `static int lower_ch(char c)`
  - `ci_eq_span` (function, line 28) `static int ci_eq_span(const char *s, size_t n, const char *kw)`
  - `wf_list_free` (function, line 49) `void wf_list_free(wf_list *l)`
  - `wf_ref_move` (function, line 64) `void wf_ref_move(wf_ref *dst, wf_ref *src)`
  - `wf_supported_format` (function, line 74) `int wf_supported_format(const char *fmt)`
  - `emit_slot` (function, line 86) `static wf_ref *emit_slot(wf_list *out)`
  - `emit_family_format` (function, line 101) `static void emit_family_format(wf_ref *r, const char *family, const char *format)`
  - `span_is_data` (function, line 117) `static int span_is_data(const char *span, size_t slen)`
  - `emit` (function, line 129) `static void emit(wf_list *out, const char *family,
                 const char *url, size_t ulen,...`
  - `emit_data` (function, line 146) `static void emit_data(wf_list *out, const char *family,
                      const char *span, s...`
  - `range_hex` (function, line 181) `static size_t range_hex(const char *s, size_t n, unsigned long *lo, unsigned long *hi)`
  - `range_covers` (function, line 199) `static int range_covers(const char *s, size_t n, unsigned long cp)`
  - `has_face` (function, line 219) `static int has_face(const wf_list *l, const char *family, int bold, int italic)`
  - `scan_face_block` (function, line 230) `static void scan_face_block(const char *s, size_t bstart, size_t bend,
                          ...`
  - `lower_ch` (function, line 368) `&& lower_ch(s[k]) == 's' && k + 3 < bend
                && lower_ch(s[k + 1]) == 'r' && lower_ch...`
  - `wf_declares_face` (function, line 484) `int wf_declares_face(const char *css, size_t len)`
  - `wf_scan` (function, line 496) `int wf_scan(const char *css, size_t len, wf_list *out)`
  - `candidates` (function, line 7) `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);`
- Depends on: `include/data_url.h`, `include/webfont.h`

## src/webfont_load.c
- Doc: wf_key: size_t k = 0; while (PREF[i][k] != '\0') ++k; size_t j = 0; for (; j < k; ++j) { char a...
- Layer: utility
- Language: c
- Symbols:
  - `wf_key` (struct, line 47)
  - `wf_cursor` (struct, line 57)
  - `hash` (type_alias, line 47) `typedef struct wf_key { unsigned hash;`
  - `fetch` (type_alias, line 57) `typedef struct wf_cursor { wf_fetch_fn fetch;`
  - `ctype_ok` (function, line 25) `static int ctype_ok(const char *ct)`
  - `key_find` (function, line 68) `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)`
  - `process_refs` (function, line 182) `static void process_refs(wf_cursor *cur, const wf_ref *refs, size_t nrefs, const char *base_url)`
  - `scan_inline` (function, line 195) `static void scan_inline(const char *html, size_t len, const char *page_url,
                     ...`
  - `document_pass` (function, line 246) `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
  - `wf_load_document` (function, line 281) `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                     co...`
  - `wf_prefetch_document` (function, line 287) `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
  - `here` (function, line 23) `* filtered here (a "" hint may still name one);`
  - `ref` (function, line 174) `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);`
  - `WF_DATA_URL_MAX` (macro, line 94) `#define WF_DATA_URL_MAX`
- Depends on: `include/data_url.h`, `include/req_meta.h`, `include/text_shape.h`, `include/url.h`, `include/webfont.h`, `include/webfont_load.h`

## src/wire_h2.c
- Doc: Firefox 153's HTTP/2 shape under libcurl (spec/wire_identity.md section 2.2).
- Layer: utility
- Language: c
- Symbols:
  - `real_of` (function, line 30) `static void *real_of(const char *name)`
  - `nghttp2_submit_settings` (function, line 32) `WH2_EXPORT int nghttp2_submit_settings(nghttp2_session *session, uint8_t flags,
                 ...`
  - `nghttp2_session_set_local_window_size` (function, line 42) `WH2_EXPORT int nghttp2_session_set_local_window_size(nghttp2_session *session, uint8_t flags,
   ...`
  - `nghttp2_submit_request` (function, line 50) `WH2_EXPORT int32_t nghttp2_submit_request(nghttp2_session *session,
                             ...`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
  - `WH2_EXPORT` (macro, line 15) `#define WH2_EXPORT`
- Depends on: `include/wire_identity.h`

## src/wire_identity.c
- Doc: The connection says what the User-Agent says (spec/wire_identity.md).
- Layer: utility
- Language: c
- Symbols:
  - `wid_h2_settings` (function, line 8) `size_t wid_h2_settings(wid_h2_setting *out, size_t cap)`
  - `wid_h2_rank` (function, line 20) `int wid_h2_rank(const uint8_t *name, size_t len)`
  - `wid_h2_order` (function, line 40) `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap)`
  - `wid_rsl_parse` (function, line 57) `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment)`
  - `wid_ech_grease` (function, line 65) `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap)`
- Depends on: `include/wire_identity.h`

## src/wire_tls.c
- Doc: Firefox 153's ClientHello on an OpenSSL SSL_CTX (spec/wire_identity.md section 2.1).
- Layer: utility
- Language: c
- Symbols:
  - `add_ext` (function, line 10) `static int add_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char **out,
  ...`
  - `free_ext` (function, line 40) `static void free_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *out,
 ...`
  - `parse_ext` (function, line 46) `static int parse_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *in,
  ...`
  - `wtl_apply` (function, line 68) `int wtl_apply(void *ssl_ctx, const wtl_opts *opts)`
- Depends on: `include/wire_identity.h`, `include/wire_tls.h`

## src/wl_display.c
- Layer: utility
- Language: c
- Symbols:
  - `wd_index` (function, line 13) `static int wd_index(const char *name, unsigned long *idx)`
  - `wd_pick` (function, line 27) `int wd_pick(const char *const *names, size_t n, char *out, size_t cap)`
  - `wd_resolve_env` (function, line 42) `int wd_resolve_env(void)`
  - `_POSIX_C_SOURCE` (macro, line 1) `#define _POSIX_C_SOURCE`
  - `WD_PREFIX` (macro, line 8) `#define WD_PREFIX`
  - `WD_PREFIX_LEN` (macro, line 9) `#define WD_PREFIX_LEN`
  - `WD_MAX_NAMES` (macro, line 10) `#define WD_MAX_NAMES`
  - `WD_NAME_MAX` (macro, line 11) `#define WD_NAME_MAX`
- Depends on: `include/wl_display.h`


Next: [KB_src_p19.md](KB_src_p19.md)
