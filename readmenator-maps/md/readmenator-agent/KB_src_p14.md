# Subsystem: src (page 14 of 14)
Previous: [KB_src_p13.md](KB_src_p13.md)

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

## src/webcaps.c
- Layer: utility
- Language: c
- Symbols:
  - `wc_safe` (function, line 12) `wc_caps wc_safe(void)`
  - `wc_derive` (function, line 17) `wc_caps wc_derive(wc_input in)`
  - `wc_from_flags` (function, line 46) `wc_caps wc_from_flags(bool js, bool css, bool images)`
  - `wc_render_caps` (function, line 57) `rdp_caps wc_render_caps(wc_caps c)`
  - `wc_tick_quota` (function, line 64) `int wc_tick_quota(const wc_caps *c)`
- Depends on: `include/webcaps.h`

## src/webcrypto.c
- Doc: webcrypto -- the primitives behind crypto.subtle (spec/webcrypto.md).
- Layer: utility
- Language: c
- Symbols:
  - `wcr_scalar_len` (function, line 21) `size_t wcr_scalar_len(wcr_curve c)`
  - `wcr_point_len` (function, line 22) `size_t wcr_point_len(wcr_curve c)`
  - `wcr_hash_len` (function, line 23) `size_t wcr_hash_len(wcr_hash h)`
  - `wcr_random` (function, line 25) `int wcr_random(uint8_t *out, size_t n)`
  - `ec_key` (function, line 31) `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)`
  - `ec_parts` (function, line 60) `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)`
  - `curve_of` (function, line 76) `static wcr_curve curve_of(EVP_PKEY *pkey)`
  - `wcr_ec_generate` (function, line 88) `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)`
  - `wcr_ec_check` (function, line 96) `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)`
  - `wcr_ec_pair_check` (function, line 103) `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)`
  - `wcr_ecdh` (function, line 110) `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)`
  - `p1363_from_der` (function, line 142) `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)`
  - `wcr_ecdsa_sign` (function, line 153) `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,
                 ...`
  - `wcr_ecdsa_verify` (function, line 170) `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,
   ...`
  - `wcr_hmac` (function, line 200) `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...`
  - `aes` (function, line 209) `static const EVP_CIPHER *aes(size_t klen, const char *mode)`
  - `wcr_aes_gcm` (function, line 218) `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
      ...`
  - `wcr_aes_cbc` (function, line 259) `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...`
  - `wcr_aes_ctr` (function, line 277) `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,
     ...`
  - `wcr_hkdf` (function, line 303) `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,
          ...`
  - `wcr_pbkdf2` (function, line 323) `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,
        ...`
  - `wcr_spki_encode` (function, line 335) `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)`
  - `wcr_spki_decode` (function, line 348) `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)`
  - `wcr_pkcs8_encode` (function, line 363) `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...`
  - `wcr_pkcs8_decode` (function, line 377) `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)`
  - `wcr_prime` (function, line 395) `void wcr_prime(void)`
- Depends on: `include/webcrypto.h`

## src/webext.c
- Doc: --- small helpers ---
- Layer: utility
- Language: c
- Symbols:
  - `url_parts` (struct, line 74)
  - `sbuf` (struct, line 539)
  - `dup_n` (function, line 16) `static char *dup_n(const char *s, size_t n)`
  - `lower` (function, line 25) `static char lower(char c)`
  - `eq_ci` (function, line 27) `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)`
  - `list_free` (function, line 33) `static void list_free(wx_list *l)`
  - `star_match` (function, line 41) `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)`
  - `wx_path_ok` (function, line 55) `int wx_path_ok(const char *rel)`
  - `split_url` (function, line 80) `static int split_url(const char *url, url_parts *u)`
  - `scheme_is` (function, line 108) `static int scheme_is(const url_parts *u, const char *s)`
  - `web_scheme` (function, line 110) `static int web_scheme(const url_parts *u)`
  - `wx_match_pattern` (function, line 114) `int wx_match_pattern(const char *pattern, const char *url)`
  - `wx_glob` (function, line 161) `int wx_glob(const char *glob, const char *url)`
  - `url_no_fragment` (function, line 166) `static size_t url_no_fragment(const char *url)`
  - `any_pattern` (function, line 168) `static int any_pattern(const wx_list *l, const char *url)`
  - `any_glob` (function, line 173) `static int any_glob(const wx_list *l, const char *url)`
  - `wx_cscript_applies` (function, line 182) `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)`
  - `cscript_free` (function, line 220) `static void cscript_free(wx_cscript *c)`
  - `read_cscript` (function, line 226) `static int read_cscript(const jsl_doc *d, int o, wx_cscript *c)`
  - `sanitized_id` (function, line 248) `static char *sanitized_id(const char *s, int braces)`
  - `text_field` (function, line 262) `static char *text_field(const jsl_doc *d, int root, const char *key)`
  - `gecko_id` (function, line 269) `static const char *gecko_id(const jsl_doc *d, int root)`
  - `wx_manifest_free` (function, line 279) `void wx_manifest_free(wx_manifest *m)`
  - `has_permission` (function, line 289) `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)`
  - `read_dnr` (function, line 300) `static int read_dnr(const jsl_doc *d, int root, wx_list *l)`
  - `wx_manifest_parse` (function, line 320) `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)`
  - `name_char` (function, line 362) `static int name_char(char c)`
  - `message_of` (function, line 366) `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)`
  - `wx_i18n_expand` (function, line 376) `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)`
  - `le32` (function, line 407) `static void le32(uint8_t *p, uint32_t v)`
  - `rd32` (function, line 408) `static uint32_t rd32(const uint8_t *p)`
  - `wx_buf_init` (function, line 410) `void wx_buf_init(wx_buf *b)`
  - `wx_buf_free` (function, line 412) `void wx_buf_free(wx_buf *b)`
  - `wx_buf_add` (function, line 414) `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...`
  - `wx_buf_mark` (function, line 442) `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)`
  - `wx_buf_rollback` (function, line 447) `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)`
  - `wx_buf_take` (function, line 453) `uint8_t *wx_buf_take(wx_buf *b, size_t *len)`
  - `wx_bundle_decode` (function, line 464) `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)`
  - `sput` (function, line 541) `static void sput(sbuf *s, const char *t, size_t l)`
  - `wx_js_program` (function, line 559) `char *wx_js_program(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, size_t *len)`
  - `SLIT` (function, line 571) `SLIT(&s, "(function()`
  - `WX_MAX_PATTERN_LEN` (macro, line 8) `#define WX_MAX_PATTERN_LEN`
  - `WX_MAX_PATH_LEN` (macro, line 9) `#define WX_MAX_PATH_LEN`
  - `WX_ID_MAX` (macro, line 10) `#define WX_ID_MAX`
  - `WX_HDR` (macro, line 11) `#define WX_HDR`
  - `WX_ITEM_HDR` (macro, line 12) `#define WX_ITEM_HDR`
  - `SLIT` (macro, line 557) `#define SLIT(s, lit)`
- Depends on: `include/json_lite.h`, `include/webext.h`

## src/webext_store.c
- Doc: wxs_src: Where an extension's files come from: its directory, or the ZIP of a .xpi/.crx/.zip *...
- Layer: data_access
- Language: c
- Symbols:
  - `wxs_file` (struct, line 18)
  - `wxs_entry` (struct, line 23)
  - `wxs_ext` (struct, line 27)
  - `wxs_store` (struct, line 41)
  - `wxs_src` (struct, line 96)
  - `m` (type_alias, line 26) `typedef struct wxs_ext { wx_manifest m;`
  - `dfd` (type_alias, line 96) `typedef struct wxs_src { int dfd;`
  - `read_beneath` (function, line 49) `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)`
  - `src_read` (function, line 101) `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)`
  - `files_free` (function, line 110) `static void files_free(wxs_file *f, size_t n)`
  - `ext_free` (function, line 116) `static void ext_free(wxs_ext *x)`
  - `read_list` (function, line 131) `static wxs_file *read_list(const wxs_src *src, const wx_list *l)`
  - `messages_of` (function, line 144) `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)`
  - `package_suffix` (function, line 161) `static const char *package_suffix(const char *name)`
  - `src_close` (function, line 198) `static void src_close(wxs_src *src, char *pkg)`
  - `load_dnr` (function, line 206) `static void load_dnr(wxs_store *s, const wxs_src *src, const char *name, int ext, wxs_ext *x)`
  - `load_one` (function, line 234) `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)`
  - `name_cmp` (function, line 286) `static int name_cmp(const void *a, const void *b)`
  - `load_into` (function, line 288) `static void load_into(wxs_store *s, const char *root)`
  - `store_new` (function, line 310) `static wxs_store *store_new(void)`
  - `wxs_load_root` (function, line 319) `wxs_store *wxs_load_root(const char *root)`
  - `wxs_load_dirs` (function, line 327) `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)`
  - `wxs_count` (function, line 340) `size_t wxs_count(const wxs_store *s)`
  - `wxs_id` (function, line 341) `const char *wxs_id(const wxs_store *s, size_t i)`
  - `wxs_name` (function, line 342) `const char *wxs_name(const wxs_store *s, size_t i)`
  - `wxs_bundle_for` (function, line 344) `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)`
  - `wxs_styles` (function, line 370) `int wxs_styles(const wxs_store *s, const char *url, int is_frame)`
  - `dnr_type_of` (function, line 380) `static dnr_type dnr_type_of(int dest)`
  - `wxs_net_decide` (function, line 396) `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...`
  - `wxs_redirect_body` (function, line 401) `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)`
  - `wxs_mime_of` (function, line 410) `const char *wxs_mime_of(const char *path)`
  - `wxs_net_rule_count` (function, line 426) `size_t wxs_net_rule_count(const wxs_store *s)`
  - `wxs_free` (function, line 428) `void wxs_free(wxs_store *s)`
  - `_GNU_SOURCE` (macro, line 1) `#define _GNU_SOURCE`
  - `WXS_MAX_RULES_FILE` (macro, line 38) `#define WXS_MAX_RULES_FILE`
  - `WXS_MAX_REDIRECTS` (macro, line 39) `#define WXS_MAX_REDIRECTS`
- Depends on: `include/json_lite.h`, `include/req_meta.h`, `include/webext.h`, `include/webext_store.h`, `include/zip_read.h`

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
  - `emit_data` (function, line 145) `static void emit_data(wf_list *out, const char *family,
                      const char *span, s...`
  - `scan_face_block` (function, line 182) `static void scan_face_block(const char *s, size_t bstart, size_t bend,
                          ...`
  - `lower_ch` (function, line 313) `&& lower_ch(s[k]) == 's' && k + 3 < bend
                && lower_ch(s[k + 1]) == 'r' && lower_ch...`
  - `wf_scan` (function, line 429) `int wf_scan(const char *css, size_t len, wf_list *out)`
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
  - `scan_inline` (function, line 183) `static void scan_inline(const char *html, size_t len, const char *page_url,
                     ...`
  - `document_pass` (function, line 234) `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
  - `wf_load_document` (function, line 269) `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                     co...`
  - `wf_prefetch_document` (function, line 275) `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
  - `here` (function, line 23) `* filtered here (a "" hint may still name one);`
  - `ref` (function, line 172) `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);`
  - `WF_DATA_URL_MAX` (macro, line 93) `#define WF_DATA_URL_MAX`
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

## src/wl_guard.c
- Layer: utility
- Language: c
- Symbols:
  - `wl_guard` (struct, line 19)
  - `guard_main` (function, line 26) `static void *guard_main(void *arg)`
  - `wlg_start` (function, line 45) `wl_guard *wlg_start(struct wl_display *display)`
  - `wlg_stop` (function, line 61) `void wlg_stop(wl_guard *g)`
  - `_DEFAULT_SOURCE` (macro, line 5) `#define _DEFAULT_SOURCE`
  - `WLG_POLL_MS` (macro, line 17) `#define WLG_POLL_MS`
- Depends on: `include/wl_guard.h`

## src/ws_hub.c
- Doc: wh_job: One open, owned by its thread until handed over through the pipe.
- Layer: utility
- Language: c
- Symbols:
  - `wh_conn` (struct, line 24)
  - `wh_hub` (struct, line 35)
  - `wh_job` (struct, line 43)
  - `used` (type_alias, line 23) `typedef struct wh_conn { int used;`
  - `wfd` (type_alias, line 43) `typedef struct wh_job { int wfd;`
  - `dup_str` (function, line 54) `static char *dup_str(const char *s)`
  - `job_free` (function, line 63) `static void job_free(wh_job *j)`
  - `job_str` (function, line 71) `static int job_str(wh_job *j, size_t slot, const char **field)`
  - `open_thread` (function, line 79) `static void *open_thread(void *arg)`
  - `conn_clear` (function, line 98) `static void conn_clear(wh_conn *c)`
  - `find_id` (function, line 104) `static wh_conn *find_id(wh_hub *h, int id)`
  - `find_token` (function, line 110) `static wh_conn *find_token(wh_hub *h, uint64_t token)`
  - `wh_new` (function, line 116) `wh_hub *wh_new(void)`
  - `wh_free` (function, line 129) `void wh_free(wh_hub *h)`
  - `wh_notify_fd` (function, line 144) `int wh_notify_fd(const wh_hub *h)`
  - `wh_open_async` (function, line 148) `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg)`
  - `wh_on_notify` (function, line 191) `void wh_on_notify(wh_hub *h, wh_emit_fn emit, void *ctx)`
  - `wh_send` (function, line 220) `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary)`
  - `wh_close` (function, line 227) `void wh_close(wh_hub *h, int id)`
  - `wh_close_all` (function, line 233) `void wh_close_all(wh_hub *h)`
  - `wh_poll_fds` (function, line 239) `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap)`
  - `fail_conn` (function, line 257) `static void fail_conn(wh_conn *c, int id, wh_emit_fn emit, void *ctx)`
  - `wh_on_readable` (function, line 265) `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx)`
  - `wh_count` (function, line 313) `size_t wh_count(const wh_hub *h)`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
  - `WH_READS_PER_PUMP` (macro, line 21) `#define WH_READS_PER_PUMP`
  - `WH_RECV_CHUNK` (macro, line 22) `#define WH_RECV_CHUNK`
- Depends on: `include/ws_hub.h`

## src/xfer_loop.c
- Doc: xl_job: #define _GNU_SOURCE #include "xfer_loop.h" #include <pthread.h> #include <signal.h>...
- Layer: utility
- Language: c
- Symbols:
  - `xl_job` (struct, line 17)
  - `finish` (function, line 30) `static void finish(xl_job *j, CURLcode rc)`
  - `admit_queued` (function, line 38) `static void admit_queued(void)`
  - `collect_finished` (function, line 51) `static void collect_finished(void)`
  - `loop_main` (function, line 64) `static void *loop_main(void *arg)`
  - `start_loop` (function, line 76) `static void start_loop(void)`
  - `xl_run` (function, line 96) `CURLcode xl_run(CURL *h)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
  - `XL_MAX_IDLE_CONNS` (macro, line 12) `#define XL_MAX_IDLE_CONNS`
  - `XL_POLL_MS` (macro, line 13) `#define XL_POLL_MS`
  - `XL_IDLE_POLL_MS` (macro, line 14) `#define XL_IDLE_POLL_MS`
- Depends on: `include/xfer_loop.h`

## src/zip_read.c
- Doc: find_eocd: skip = 12u + hs; } else if (ver == 2) { if (len < 16) return NULL; uint64_t ks =...
- Layer: utility
- Language: c
- Symbols:
  - `zr_entry` (struct, line 18)
  - `zr_archive` (struct, line 24)
  - `name` (type_alias, line 17) `typedef struct zr_entry { char name[ZR_MAX_NAME + 1];`
  - `rd16` (function, line 31) `static uint16_t rd16(const uint8_t *p)`
  - `rd32` (function, line 32) `static uint32_t rd32(const uint8_t *p)`
  - `zr_crx_payload` (function, line 34) `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len)`
  - `find_eocd` (function, line 61) `static long find_eocd(const uint8_t *d, size_t n)`
  - `zr_open` (function, line 70) `zr_archive *zr_open(const uint8_t *data, size_t len)`
  - `zr_count` (function, line 111) `size_t zr_count(const zr_archive *a)`
  - `zr_name` (function, line 113) `const char *zr_name(const zr_archive *a, size_t i)`
  - `zr_find` (function, line 115) `long zr_find(const zr_archive *a, const char *name)`
  - `zr_extract` (function, line 121) `uint8_t *zr_extract(const zr_archive *a, size_t i, size_t cap, size_t *len)`
  - `zr_free` (function, line 156) `void zr_free(zr_archive *a)`
  - `ZR_EOCD_SIG` (macro, line 9) `#define ZR_EOCD_SIG`
  - `ZR_CEN_SIG` (macro, line 10) `#define ZR_CEN_SIG`
  - `ZR_LOC_SIG` (macro, line 11) `#define ZR_LOC_SIG`
  - `ZR_EOCD_LEN` (macro, line 12) `#define ZR_EOCD_LEN`
  - `ZR_CEN_LEN` (macro, line 13) `#define ZR_CEN_LEN`
  - `ZR_LOC_LEN` (macro, line 14) `#define ZR_LOC_LEN`
  - `ZR_MAX_COMMENT` (macro, line 15) `#define ZR_MAX_COMMENT`
  - `ZR_FLAG_ENCRYPTED` (macro, line 16) `#define ZR_FLAG_ENCRYPTED`
- Depends on: `include/webext.h`, `include/zip_read.h`

## src/zoom.c
- Layer: utility
- Language: c
- Symbols:
  - `zm_clamp` (function, line 14) `int zm_clamp(int pct)`
  - `zm_zoom_in` (function, line 20) `int zm_zoom_in(int pct)`
  - `zm_zoom_out` (function, line 28) `int zm_zoom_out(int pct)`
  - `zm_reset` (function, line 36) `int zm_reset(void)`
  - `zm_scale` (function, line 40) `double zm_scale(int pct)`
  - `zm_apply` (function, line 44) `double zm_apply(double base_px, int pct)`
  - `ZM_LADDER_N` (macro, line 12) `#define ZM_LADDER_N`
- Depends on: `include/zoom.h`

