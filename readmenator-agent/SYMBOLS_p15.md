# Symbols (page 15 of 41)
Previous: [SYMBOLS_p14.md](SYMBOLS_p14.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `FREEDOM_WEB_STORE_H` | macro | `include/web_store.h:2` | `#define FREEDOM_WEB_STORE_H` |
| `cws_crx_id` | function | `include/web_store.h:34` | `int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1]);` |
| `cws_crx_url` | function | `include/web_store.h:31` | `int cws_crx_url(const char *id, char *out, size_t cap);` |
| `cws_item_id` | function | `include/web_store.h:28` | `int cws_item_id(const char *url, char out[CWS_ID_LEN + 1]);` |
| `cws_status` | enum | `include/web_store.h:21` | `` |
| `FREEDOM_WEBCAPS_H` | macro | `include/webcaps.h:2` | `#define FREEDOM_WEBCAPS_H` |
| `WC_TICKS_UNLIMITED` | macro | `include/webcaps.h:92` | `#define WC_TICKS_UNLIMITED` |
| `WC_TICKS_UNTRUSTED` | macro | `include/webcaps.h:91` | `#define WC_TICKS_UNTRUSTED` |
| `js` | type_alias | `include/webcaps.h:38` | `typedef struct wc_caps { /* leak-free (global): granted by user toggle or allow.conf presentation-trust. */ bool js;` |
| `js_mode` | type_alias | `include/webcaps.h:58` | `typedef struct wc_input { jsp_mode js_mode;` |
| `wc_caps` | struct | `include/webcaps.h:38` | `` |
| `wc_input` | struct | `include/webcaps.h:58` | `` |
| `wc_tick_quota` | function | `include/webcaps.h:93` | `int wc_tick_quota(const wc_caps *c);` |
| `FREEDOM_WEBCRYPTO_H` | macro | `include/webcrypto.h:4` | `#define FREEDOM_WEBCRYPTO_H` |
| `WCR_MAX_DER` | macro | `include/webcrypto.h:16` | `#define WCR_MAX_DER` |
| `WCR_MAX_DIGEST` | macro | `include/webcrypto.h:17` | `#define WCR_MAX_DIGEST` |
| `WCR_MAX_POINT` | macro | `include/webcrypto.h:15` | `#define WCR_MAX_POINT` |
| `WCR_MAX_SCALAR` | macro | `include/webcrypto.h:14` | `#define WCR_MAX_SCALAR` |
| `wcr_aes_cbc` | function | `include/webcrypto.h:46` | `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, size_t n, uint8_t...` |
| `wcr_aes_ctr` | function | `include/webcrypto.h:49` | `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits, const uint8_t *in...` |
| `wcr_aes_gcm` | function | `include/webcrypto.h:42` | `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen, const uint8_t *aad...` |
| `wcr_ec_check` | function | `include/webcrypto.h:27` | `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen);` |
| `wcr_ec_generate` | function | `include/webcrypto.h:25` | `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q);` |
| `wcr_ec_pair_check` | function | `include/webcrypto.h:29` | `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q);` |
| `wcr_ecdh` | function | `include/webcrypto.h:31` | `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z);` |
| `wcr_ecdsa_sign` | function | `include/webcrypto.h:33` | `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q, const uint8_t *msg, size_t n...` |
| `wcr_ecdsa_verify` | function | `include/webcrypto.h:36` | `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n, const uint8_t *sig...` |
| `wcr_hash_len` | function | `include/webcrypto.h:21` | `size_t wcr_hash_len(wcr_hash h);` |
| `wcr_hkdf` | function | `include/webcrypto.h:51` | `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn, const uint8_t *info, size_t...` |
| `wcr_hmac` | function | `include/webcrypto.h:39` | `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *out);` |
| `wcr_pbkdf2` | function | `include/webcrypto.h:53` | `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn, unsigned iterations...` |
| `wcr_pkcs8_decode` | function | `include/webcrypto.h:59` | `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q);` |
| `wcr_pkcs8_encode` | function | `include/webcrypto.h:58` | `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);` |
| `wcr_point_len` | function | `include/webcrypto.h:20` | `size_t wcr_point_len(wcr_curve c);` |
| `wcr_prime` | function | `include/webcrypto.h:61` | `void wcr_prime(void);` |
| `wcr_random` | function | `include/webcrypto.h:23` | `int wcr_random(uint8_t *out, size_t n);` |
| `wcr_scalar_len` | function | `include/webcrypto.h:19` | `size_t wcr_scalar_len(wcr_curve c);` |
| `wcr_spki_decode` | function | `include/webcrypto.h:57` | `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q);` |
| `wcr_spki_encode` | function | `include/webcrypto.h:56` | `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);` |
| `FREEDOM_WEBCRYPTO_RSA_H` | macro | `include/webcrypto_rsa.h:5` | `#define FREEDOM_WEBCRYPTO_RSA_H` |
| `WRS_MAX_BITS` | macro | `include/webcrypto_rsa.h:15` | `#define WRS_MAX_BITS` |
| `WRS_MAX_DER` | macro | `include/webcrypto_rsa.h:17` | `#define WRS_MAX_DER` |
| `WRS_MAX_MOD` | macro | `include/webcrypto_rsa.h:16` | `#define WRS_MAX_MOD` |
| `WRS_MIN_BITS` | macro | `include/webcrypto_rsa.h:14` | `#define WRS_MIN_BITS` |
| `WRS_PARTS` | macro | `include/webcrypto_rsa.h:18` | `#define WRS_PARTS` |
| `n` | type_alias | `include/webcrypto_rsa.h:27` | `typedef struct wrs_part { size_t n;` |
| `priv` | type_alias | `include/webcrypto_rsa.h:21` | `typedef struct wrs_key { int priv;` |
| `wrs_decrypt` | function | `include/webcrypto_rsa.h:40` | `int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n...` |
| `wrs_encrypt` | function | `include/webcrypto_rsa.h:38` | `int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n...` |
| `wrs_from_parts` | function | `include/webcrypto_rsa.h:36` | `int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out);` |
| `wrs_generate` | function | `include/webcrypto_rsa.h:31` | `int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub);` |
| `wrs_import` | function | `include/webcrypto_rsa.h:33` | `int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out);` |
| `wrs_key` | struct | `include/webcrypto_rsa.h:22` | `` |
| `wrs_part` | struct | `include/webcrypto_rsa.h:28` | `` |
| `wrs_parts` | function | `include/webcrypto_rsa.h:35` | `int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count);` |
| `wrs_prime` | function | `include/webcrypto_rsa.h:49` | `void wrs_prime(void);` |
| `wrs_sign` | function | `include/webcrypto_rsa.h:43` | `int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n, uint8_t *sig...` |
| `wrs_verify` | function | `include/webcrypto_rsa.h:46` | `int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n, const uint8_t...` |
| `FREEDOM_WEBEXT_H` | macro | `include/webext.h:2` | `#define FREEDOM_WEBEXT_H` |
| `WX_LOCALE_MAX` | macro | `include/webext.h:31` | `#define WX_LOCALE_MAX` |
| `WX_MAX_BUNDLE` | macro | `include/webext.h:26` | `#define WX_MAX_BUNDLE` |
| `WX_MAX_DECLARED_RULESETS` | macro | `include/webext.h:24` | `#define WX_MAX_DECLARED_RULESETS` |
| `WX_MAX_EXTS` | macro | `include/webext.h:28` | `#define WX_MAX_EXTS` |
| `WX_MAX_FILES` | macro | `include/webext.h:21` | `#define WX_MAX_FILES` |
| `WX_MAX_FILE_BYTES` | macro | `include/webext.h:25` | `#define WX_MAX_FILE_BYTES` |
| `WX_MAX_ITEMS` | macro | `include/webext.h:27` | `#define WX_MAX_ITEMS` |
| `WX_MAX_MANIFEST` | macro | `include/webext.h:18` | `#define WX_MAX_MANIFEST` |
| `WX_MAX_PATTERNS` | macro | `include/webext.h:20` | `#define WX_MAX_PATTERNS` |
| `WX_MAX_REGISTERED` | macro | `include/webext.h:22` | `#define WX_MAX_REGISTERED` |
| `WX_MAX_RULESETS` | macro | `include/webext.h:23` | `#define WX_MAX_RULESETS` |
| `WX_MAX_SCRIPTS` | macro | `include/webext.h:19` | `#define WX_MAX_SCRIPTS` |
| `WX_MAX_TEXT_FIELD` | macro | `include/webext.h:29` | `#define WX_MAX_TEXT_FIELD` |
| `WX_URL_MAX` | macro | `include/webext.h:30` | `#define WX_URL_MAX` |
| `WX_USER_GLOBAL` | function | `include/webext.h:192` | `* the user world whose global is offered there as WX_USER_GLOBAL (taken and deleted). metadata: * JSON. NULL on OOM....` |
| `WX_USER_GLOBAL` | macro | `include/webext.h:194` | `#define WX_USER_GLOBAL` |
| `chan` | function | `include/webext.h:198` | `* channel offered as chan (taken and deleted first). json: the object of the wire message "i" *...` |
| `exclude_globs` | type_alias | `include/webext.h:55` | `typedef struct wx_cscript { wx_list matches, exclude_matches, include_globs, exclude_globs;` |
| `inconsistency` | function | `include/webext.h:176` | `* inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a * META item with the same...` |
| `kind` | type_alias | `include/webext.h:159` | `typedef struct wx_item { wx_item_kind kind;` |
| `manifest_version` | type_alias | `include/webext.h:64` | `typedef struct wx_manifest { int manifest_version;` |
| `page` | function | `include/webext.h:183` | `* under that global of the page (js_ext.h: an identifier, taken and deleted);` |
| `wx_buf` | struct | `include/webext.h:136` | `` |
| `wx_buf_add` | function | `include/webext.h:147` | `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len);` |
| `wx_buf_free` | function | `include/webext.h:158` | `void wx_buf_free(wx_buf *b);` |
| `wx_buf_init` | function | `include/webext.h:143` | `void wx_buf_init(wx_buf *b);` |
| `wx_buf_mark` | function | `include/webext.h:151` | `size_t wx_buf_mark(const wx_buf *b, uint32_t *count);` |
| `wx_buf_rollback` | function | `include/webext.h:152` | `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);` |
| `wx_buf_take` | function | `include/webext.h:156` | `uint8_t *wx_buf_take(wx_buf *b, size_t *len);` |
| `wx_bundle_ext_mask` | function | `include/webext.h:173` | `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);` |
| `wx_cscript` | struct | `include/webext.h:55` | `` |
| `wx_cscript_applies` | function | `include/webext.h:127` | `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);` |
| `wx_empty_bundle` | function | `include/webext.h:170` | `uint8_t *wx_empty_bundle(size_t *len);` |
| `wx_ext_canonical` | function | `include/webext.h:109` | `int wx_ext_canonical(const char *url, char *out, size_t cap);` |
| `wx_ext_url` | function | `include/webext.h:104` | `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);` |
| `wx_glob` | function | `include/webext.h:123` | `int wx_glob(const char *glob, const char *url);` |
| `wx_i18n_expand` | function | `include/webext.h:132` | `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);` |
| `wx_item` | struct | `include/webext.h:160` | `` |
| `wx_js_program_ch` | function | `include/webext.h:206` | `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);` |
| `wx_js_user_world` | function | `include/webext.h:189` | `char *wx_js_user_world(size_t *len);` |
| `wx_js_world` | function | `include/webext.h:185` | `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len);` |
| `wx_list` | struct | `include/webext.h:49` | `` |
| `wx_locale_ok` | function | `include/webext.h:112` | `int wx_locale_ok(const char *s);` |
| `wx_manifest` | struct | `include/webext.h:65` | `` |
| `wx_manifest_free` | function | `include/webext.h:99` | `void wx_manifest_free(wx_manifest *m);` |
| `wx_match_pattern` | function | `include/webext.h:120` | `int wx_match_pattern(const char *pattern, const char *url);` |
| `wx_path_ok` | function | `include/webext.h:116` | `int wx_path_ok(const char *rel);` |
| `FREEDOM_WEBEXT_STORE_H` | macro | `include/webext_store.h:2` | `#define FREEDOM_WEBEXT_STORE_H` |
| `WXS_DISABLED_EXT` | macro | `include/webext_store.h:30` | `#define WXS_DISABLED_EXT` |
| `make` | function | `include/webext_store.h:49` | `* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user)...` |
| `none` | function | `include/webext_store.h:135` | `* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t...` |
| `reach` | function | `include/webext_store.h:128` | `* its own pages reach (spec/ext_background.md "Red"). */ int wxs_host_allowed(const wxs_store *s, size_t ext, const...` |
| `wxs_apply_api` | function | `include/webext_store.h:86` | `int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);` |
| `wxs_bg_doc` | function | `include/webext_store.h:124` | `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_bg_path` | function | `include/webext_store.h:118` | `const char *wxs_bg_path(const wxs_store *s, size_t ext);` |
| `wxs_bundle_for` | function | `include/webext_store.h:42` | `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);` |
| `wxs_count` | function | `include/webext_store.h:36` | `size_t wxs_count(const wxs_store *s);` |
| `wxs_ext_applies` | function | `include/webext_store.h:106` | `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);` |
| `wxs_ext_id` | function | `include/webext_store.h:132` | `const char *wxs_ext_id(const wxs_store *s, size_t ext);` |
| `wxs_ext_index` | function | `include/webext_store.h:139` | `size_t wxs_ext_index(const wxs_store *s, const char *id);` |
| `wxs_free` | function | `include/webext_store.h:92` | `void wxs_free(wxs_store *s);` |
| `wxs_has_action` | function | `include/webext_store.h:142` | `int wxs_has_action(const wxs_store *s, size_t ext);` |
| `wxs_hdr_ask` | struct | `include/webext_store.h:59` | `` |
| `wxs_id` | function | `include/webext_store.h:37` | `const char *wxs_id(const wxs_store *s, size_t i);` |
| `wxs_is_disabled` | function | `include/webext_store.h:31` | `int wxs_is_disabled(const char *name);` |
| `wxs_load_dirs` | function | `include/webext_store.h:34` | `wxs_store *wxs_load_dirs(const hcf_dirs *dirs);` |
| `wxs_load_root` | function | `include/webext_store.h:26` | `wxs_store *wxs_load_root(const char *root);` |
| `wxs_manifest_json` | function | `include/webext_store.h:109` | `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_meta` | function | `include/webext_store.h:112` | `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_mime_of` | function | `include/webext_store.h:72` | `const char *wxs_mime_of(const char *path);` |
| `wxs_name` | function | `include/webext_store.h:38` | `const char *wxs_name(const wxs_store *s, size_t i);` |
| `wxs_net_rule_count` | function | `include/webext_store.h:89` | `size_t wxs_net_rule_count(const wxs_store *s);` |
| `wxs_options` | function | `include/webext_store.h:144` | `const char *wxs_options(const wxs_store *s, size_t ext);` |
| `wxs_page_bundle` | function | `include/webext_store.h:148` | `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len);` |
| `wxs_page_read` | function | `include/webext_store.h:153` | `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);` |
| `wxs_popup` | function | `include/webext_store.h:143` | `const char *wxs_popup(const wxs_store *s, size_t ext);` |
| `wxs_read` | function | `include/webext_store.h:114` | `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);` |
| `wxs_redirect_body` | function | `include/webext_store.h:69` | `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);` |
| `wxs_request_headers` | function | `include/webext_store.h:62` | `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);` |
| `wxs_response_headers` | function | `include/webext_store.h:65` | `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char *lines);` |
| `wxs_set_dynamic` | function | `include/webext_store.h:102` | `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);` |
| `wxs_set_net` | function | `include/webext_store.h:79` | `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len);` |
| `wxs_store` | type_alias | `include/webext_store.h:20` | `typedef struct wxs_store wxs_store;` |
| `wxs_styles` | function | `include/webext_store.h:46` | `int wxs_styles(const wxs_store *s, const char *url, int is_frame);` |
| `xa_result` | struct | `include/webext_store.h:83` | `` |
| `xa_state` | struct | `include/webext_store.h:82` | `` |
| `FREEDOM_WEBFONT_H` | macro | `include/webfont.h:2` | `#define FREEDOM_WEBFONT_H` |
| `WF_DATA_URL_MAX` | macro | `include/webfont.h:29` | `#define WF_DATA_URL_MAX` |
| `WF_FAMILY_MAX` | macro | `include/webfont.h:20` | `#define WF_FAMILY_MAX` |
| `WF_FORMAT_MAX` | macro | `include/webfont.h:22` | `#define WF_FORMAT_MAX` |
| `WF_MAX_FACE_BYTES` | macro | `include/webfont.h:24` | `#define WF_MAX_FACE_BYTES` |
| `WF_MAX_REFS` | macro | `include/webfont.h:23` | `#define WF_MAX_REFS` |
| `WF_MAX_TOTAL_BYTES` | macro | `include/webfont.h:25` | `#define WF_MAX_TOTAL_BYTES` |
| `WF_NEW_MAX_BYTES` | macro | `include/webfont.h:76` | `#define WF_NEW_MAX_BYTES` |
| `WF_SEEN_MAX` | macro | `include/webfont.h:75` | `#define WF_SEEN_MAX` |
| `WF_URL_MAX` | macro | `include/webfont.h:21` | `#define WF_URL_MAX` |
| `boundaries` | function | `include/webfont.h:85` | `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);` |
| `family` | type_alias | `include/webfont.h:30` | `typedef struct wf_ref { char family[WF_FAMILY_MAX];` |
| `hash` | type_alias | `include/webfont.h:77` | `typedef struct wf_seen { unsigned long long hash[WF_SEEN_MAX];` |
| `here` | function | `include/webfont.h:41` | `* set with the decoded bytes owned here (freed by wf_list_free);` |
| `out` | function | `include/webfont.h:72` | `* owned by the caller in *out (NULL for none);` |
| `wf_declares_face` | function | `include/webfont.h:59` | `int wf_declares_face(const char *css, size_t len);` |
| `wf_list` | struct | `include/webfont.h:49` | `` |
| `wf_list_free` | function | `include/webfont.h:60` | `void wf_list_free(wf_list *l);` |
| `wf_name_hash` | function | `include/webfont.h:97` | `static inline unsigned wf_name_hash(const char *s, size_t n)` |
| `wf_new_faces` | function | `include/webfont.h:81` | `size_t wf_new_faces(const char *css, size_t len, wf_seen *seen, char **out);` |
| `wf_only_faces` | function | `include/webfont.h:69` | `char *wf_only_faces(const char *css, size_t len, size_t *out_len);` |
| `wf_ref` | struct | `include/webfont.h:31` | `` |
| `wf_scan` | function | `include/webfont.h:55` | `int wf_scan(const char *css, size_t len, wf_list *out);` |
| `wf_seen` | struct | `include/webfont.h:77` | `` |
| `wf_supported_format` | function | `include/webfont.h:88` | `int wf_supported_format(const char *fmt);` |
| `wf_weight_face` | function | `include/webfont.h:111` | `static inline unsigned wf_weight_face(unsigned h, int weight)` |
| `wf_weights_used` | function | `include/webfont.h:64` | `unsigned wf_weights_used(const char *css, size_t len);` |
| `FREEDOM_WEBFONT_LOAD_H` | macro | `include/webfont_load.h:2` | `#define FREEDOM_WEBFONT_LOAD_H` |
| `WF_LOAD_MAX_FETCHES` | macro | `include/webfont_load.h:55` | `#define WF_LOAD_MAX_FETCHES` |
| `WF_LOAD_MAX_KEYS` | macro | `include/webfont_load.h:54` | `#define WF_LOAD_MAX_KEYS` |
| `WF_LOAD_TRIES_PER_KEY` | macro | `include/webfont_load.h:53` | `#define WF_LOAD_TRIES_PER_KEY` |
| `free` | function | `include/webfont_load.h:31` | `* free()), *out_status the HTTP status. Nonzero on refusal/error (fail-closed: * the face is skipped, never the...` |
| `wf_load_document` | function | `include/webfont_load.h:49` | `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t...` |
| `wf_prefetch_document` | function | `include/webfont_load.h:59` | `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t...` |
| `wf_sheet` | struct | `include/webfont_load.h:24` | `` |
| `FREEDOM_WIRE_IDENTITY_H` | macro | `include/wire_identity.h:2` | `#define FREEDOM_WIRE_IDENTITY_H` |
| `WID_DC_LEN` | macro | `include/wire_identity.h:42` | `#define WID_DC_LEN` |
| `WID_ECH_ENC` | macro | `include/wire_identity.h:36` | `#define WID_ECH_ENC` |
| `WID_ECH_LEN` | macro | `include/wire_identity.h:39` | `#define WID_ECH_LEN` |
| `WID_ECH_PAYLOAD` | macro | `include/wire_identity.h:37` | `#define WID_ECH_PAYLOAD` |
| `WID_ECH_RANDOM` | macro | `include/wire_identity.h:38` | `#define WID_ECH_RANDOM` |
| `WID_EXT_DELEGATED_CRED` | macro | `include/wire_identity.h:30` | `#define WID_EXT_DELEGATED_CRED` |
| `WID_EXT_ECH` | macro | `include/wire_identity.h:31` | `#define WID_EXT_ECH` |
| `WID_EXT_RECORD_SIZE_LIMIT` | macro | `include/wire_identity.h:29` | `#define WID_EXT_RECORD_SIZE_LIMIT` |
| `WID_GROUPS` | macro | `include/wire_identity.h:22` | `#define WID_GROUPS` |
| `WID_H2_CONN_WINDOW` | macro | `include/wire_identity.h:48` | `#define WID_H2_CONN_WINDOW` |
| `WID_H2_MAX_HDRS` | macro | `include/wire_identity.h:49` | `#define WID_H2_MAX_HDRS` |
| `WID_H2_SETTINGS` | macro | `include/wire_identity.h:47` | `#define WID_H2_SETTINGS` |
| `WID_RSL_MIN` | macro | `include/wire_identity.h:33` | `#define WID_RSL_MIN` |
| `WID_RSL_VALUE` | macro | `include/wire_identity.h:32` | `#define WID_RSL_VALUE` |
| `WID_SIGALGS` | macro | `include/wire_identity.h:23` | `#define WID_SIGALGS` |
| `WID_SIGALGS_PQ` | macro | `include/wire_identity.h:27` | `#define WID_SIGALGS_PQ` |
| `WID_TLS12_CIPHERS` | macro | `include/wire_identity.h:16` | `#define WID_TLS12_CIPHERS` |
| `WID_TLS13_CIPHERS` | macro | `include/wire_identity.h:15` | `#define WID_TLS13_CIPHERS` |
| `wid_dc_body` | variable | `include/wire_identity.h:43` | `extern const uint8_t wid_dc_body[WID_DC_LEN];` |
| `wid_ech_grease` | function | `include/wire_identity.h:85` | `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap);` |
| `wid_h2_hdr` | struct | `include/wire_identity.h:51` | `` |
| `wid_h2_order` | function | `include/wire_identity.h:77` | `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap);` |
| `wid_h2_rank` | function | `include/wire_identity.h:72` | `int wid_h2_rank(const uint8_t *name, size_t len);` |
| `wid_h2_setting` | struct | `include/wire_identity.h:46` | `` |
| `wid_h2_settings` | function | `include/wire_identity.h:69` | `size_t wid_h2_settings(wid_h2_setting *out, size_t cap);` |
| `wid_rsl_parse` | function | `include/wire_identity.h:81` | `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment);` |
| `FREEDOM_WIRE_TLS_H` | macro | `include/wire_tls.h:2` | `#define FREEDOM_WIRE_TLS_H` |
| `closed` | function | `include/wire_tls.h:19` | `* 0 when OpenSSL refused a part: the caller fails closed (no connection with a half profile). */ int wtl_apply(void...` |
| `wtl_opts` | struct | `include/wire_tls.h:10` | `` |
| `FREEDOM_WL_DISPLAY_H` | macro | `include/wl_display.h:6` | `#define FREEDOM_WL_DISPLAY_H` |
| `WD_NONE` | macro | `include/wl_display.h:11` | `#define WD_NONE` |
| `WD_OK` | macro | `include/wl_display.h:10` | `#define WD_OK` |
| `pure` | function | `include/wl_display.h:3` | `* wd_pick is pure (no I/O);` |
| `wd_pick` | function | `include/wl_display.h:16` | `int wd_pick(const char *const *names, size_t n, char *out, size_t cap);` |
| `wd_resolve_env` | function | `include/wl_display.h:20` | `int wd_resolve_env(void);` |
| `FREEDOM_WL_GUARD_H` | macro | `include/wl_guard.h:2` | `#define FREEDOM_WL_GUARD_H` |
| `wl_display` | struct | `include/wl_guard.h:8` | `` |
| `wl_guard` | type_alias | `include/wl_guard.h:21` | `typedef struct wl_guard wl_guard;` |
| `wlg_start` | function | `include/wl_guard.h:25` | `wl_guard *wlg_start(struct wl_display *display);` |
| `wlg_stop` | function | `include/wl_guard.h:28` | `void wlg_stop(wl_guard *g);` |
| `FREEDOM_WS_HUB_H` | macro | `include/ws_hub.h:2` | `#define FREEDOM_WS_HUB_H` |
| `WH_CLOSE_ABNORMAL` | macro | `include/ws_hub.h:27` | `#define WH_CLOSE_ABNORMAL` |
| `WH_MAX` | macro | `include/ws_hub.h:21` | `#define WH_MAX` |
| `generation` | function | `include/ws_hub.h:50` | `* previous generation (before wh_close_all) are closed and dropped silently. */ void wh_on_notify(wh_hub *h...` |
| `wh_close` | function | `include/ws_hub.h:58` | `void wh_close(wh_hub *h, int id);` |
| `wh_close_all` | function | `include/ws_hub.h:61` | `void wh_close_all(wh_hub *h);` |
| `wh_count` | function | `include/ws_hub.h:73` | `size_t wh_count(const wh_hub *h);` |
| `wh_free` | function | `include/ws_hub.h:38` | `void wh_free(wh_hub *h);` |
| `wh_hub` | type_alias | `include/ws_hub.h:30` | `typedef struct wh_hub wh_hub;` |
| `wh_new` | function | `include/ws_hub.h:34` | `wh_hub *wh_new(void);` |
| `wh_notify_fd` | function | `include/ws_hub.h:41` | `int wh_notify_fd(const wh_hub *h);` |
| `wh_on_readable` | function | `include/ws_hub.h:70` | `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx);` |
| `wh_open_async` | function | `include/ws_hub.h:46` | `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg);` |
| `wh_poll_fds` | function | `include/ws_hub.h:65` | `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap);` |
| `wh_send` | function | `include/ws_hub.h:54` | `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary);` |
| `FREEDOM_XFER_LOOP_H` | macro | `include/xfer_loop.h:2` | `#define FREEDOM_XFER_LOOP_H` |
| `FREEDOM_ZIP_READ_H` | macro | `include/zip_read.h:2` | `#define FREEDOM_ZIP_READ_H` |
| `ZR_MAX_ARCHIVE` | macro | `include/zip_read.h:19` | `#define ZR_MAX_ARCHIVE` |
| `ZR_MAX_ENTRIES` | macro | `include/zip_read.h:20` | `#define ZR_MAX_ENTRIES` |
| `ZR_MAX_NAME` | macro | `include/zip_read.h:21` | `#define ZR_MAX_NAME` |
| `out` | function | `include/zip_read.h:43` | `* most cap and everything checks out (method, sizes, CRC-32, local header). NULL otherwise. */ uint8_t...` |
| `zr_archive` | type_alias | `include/zip_read.h:22` | `typedef struct zr_archive zr_archive;` |
| `zr_count` | function | `include/zip_read.h:34` | `size_t zr_count(const zr_archive *a);` |
| `zr_crx_payload` | function | `include/zip_read.h:32` | `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len);` |
| `zr_find` | function | `include/zip_read.h:40` | `long zr_find(const zr_archive *a, const char *name);` |
| `zr_free` | function | `include/zip_read.h:47` | `void zr_free(zr_archive *a);` |
| `zr_name` | function | `include/zip_read.h:37` | `const char *zr_name(const zr_archive *a, size_t i);` |
| `zr_open` | function | `include/zip_read.h:27` | `zr_archive *zr_open(const uint8_t *data, size_t len);` |
| `FREEDOM_ZOOM_H` | macro | `include/zoom.h:2` | `#define FREEDOM_ZOOM_H` |
| `ZM_DEFAULT_PCT` | macro | `include/zoom.h:23` | `#define ZM_DEFAULT_PCT` |
| `ZM_MAX_PCT` | macro | `include/zoom.h:22` | `#define ZM_MAX_PCT` |
| `ZM_MIN_PCT` | macro | `include/zoom.h:21` | `#define ZM_MIN_PCT` |
| `zm_apply` | function | `include/zoom.h:42` | `double zm_apply(double base_px, int pct);` |
| `zm_clamp` | function | `include/zoom.h:26` | `int zm_clamp(int pct);` |
| `zm_reset` | function | `include/zoom.h:35` | `int zm_reset(void);` |
| `zm_scale` | function | `include/zoom.h:38` | `double zm_scale(int pct);` |
| `zm_zoom_in` | function | `include/zoom.h:29` | `int zm_zoom_in(int pct);` |
| `zm_zoom_out` | function | `include/zoom.h:32` | `int zm_zoom_out(int pct);` |
| `ab_canonical` | function | `src/about_page.c:62` | `const char *ab_canonical(ab_page p)` |
| `ab_classify` | function | `src/about_page.c:38` | `ab_page ab_classify(const char *url, const char **query)` |
| `ab_name` | struct | `src/about_page.c:10` | `` |
| `ab_query_len` | function | `src/about_page.c:55` | `unsigned long ab_query_len(const char *query)` |
| `lower` | function | `src/about_page.c:27` | `static char lower(char c)` |
| `match_ci` | function | `src/about_page.c:31` | `static size_t match_ci(const char *s, const char *lit)` |
| `MAX_FIELDS` | macro | `src/addon_api.c:6` | `#define MAX_FIELDS` |
| `aap_origin_ok` | function | `src/addon_api.c:8` | `int aap_origin_ok(const char *url)` |
| `aap_parse` | function | `src/addon_api.c:34` | `int aap_parse(const char *data, size_t len, aap_req *out)` |
| `copy_field` | function | `src/addon_api.c:14` | `static int copy_field(char *out, size_t cap, const char *s, size_t n)` |
| `hash_field` | function | `src/addon_api.c:21` | `static int hash_field(char out[AAP_HASH_HEX + 1], const char *s, size_t n)` |
| `anc_collect` | function | `src/anchor.c:93` | `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, size_t cap,       ...` |
| `anc_percent_decode` | function | `src/anchor.c:15` | `size_t anc_percent_decode(const char *in, char *out, size_t cap)` |
| `anc_resolve` | function | `src/anchor.c:63` | `anc_kind anc_resolve(const dom_index *idx, const char *fragment, dom_node_id *out)` |
| `anc_scroll_for` | function | `src/anchor.c:142` | `double anc_scroll_for(double top, double max_scroll)` |
| `anc_target_box` | function | `src/anchor.c:110` | `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub,               ...` |
| `anc_target_top` | function | `src/anchor.c:134` | `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub,               ...` |
| `first_named_a` | function | `src/anchor.c:35` | `static dom_node_id first_named_a(const dom_index *idx, const char *name)` |
| `hex_val` | function | `src/anchor.c:8` | `static int hex_val(int c)` |
| `is_top` | function | `src/anchor.c:59` | `static int is_top(const char *s)` |
| `next_preorder` | function | `src/anchor.c:81` | `static dom_node_id next_preorder(const dom_index *idx, dom_node_id cur, dom_node_id root,        ...` |
| `potential_indicated` | function | `src/anchor.c:54` | `static dom_node_id potential_indicated(const dom_index *idx, const char *s)` |
| `fp_accept_language` | function | `src/anti_fp.c:27` | `const char *fp_accept_language(void)` |
| `fp_accept_language_header` | function | `src/anti_fp.c:31` | `const char *fp_accept_language_header(void)` |
| `fp_app_code_name` | function | `src/anti_fp.c:61` | `const char *fp_app_code_name(void)` |
| `fp_app_name` | function | `src/anti_fp.c:69` | `const char *fp_app_name(void)` |
| `fp_app_version` | function | `src/anti_fp.c:57` | `const char *fp_app_version(void)` |
| `fp_bucket_screen` | function | `src/anti_fp.c:99` | `void fp_bucket_screen(int w, int h, int *out_w, int *out_h)` |
| `fp_build_id` | function | `src/anti_fp.c:81` | `const char *fp_build_id(void)` |
| `fp_coarsen_time_ms` | function | `src/anti_fp.c:17` | `uint64_t fp_coarsen_time_ms(uint64_t raw_ms)` |
| `fp_cookie_enabled` | function | `src/anti_fp.c:93` | `int fp_cookie_enabled(void)` |
| `fp_device_memory_gb` | function | `src/anti_fp.c:51` | `int fp_device_memory_gb(void)` |
| `fp_hardware_concurrency` | function | `src/anti_fp.c:47` | `int fp_hardware_concurrency(void)` |
| `fp_max_touch_points` | function | `src/anti_fp.c:85` | `int fp_max_touch_points(void)` |
| `fp_on_line` | function | `src/anti_fp.c:89` | `int fp_on_line(void)` |
| `fp_origin_key` | function | `src/anti_fp.c:139` | `uint64_t fp_origin_key(uint64_t session_key, const char *registrable_domain)` |
| `fp_oscpu` | function | `src/anti_fp.c:77` | `const char *fp_oscpu(void)` |
| `fp_perturb` | function | `src/anti_fp.c:128` | `void fp_perturb(uint8_t *buf, size_t len, uint64_t session_key)` |
| `fp_platform` | function | `src/anti_fp.c:39` | `const char *fp_platform(void)` |
| `fp_product` | function | `src/anti_fp.c:65` | `const char *fp_product(void)` |
| `fp_product_sub` | function | `src/anti_fp.c:73` | `const char *fp_product_sub(void)` |
| `fp_timezone` | function | `src/anti_fp.c:35` | `const char *fp_timezone(void)` |
| `fp_user_agent` | function | `src/anti_fp.c:23` | `const char *fp_user_agent(void)` |
| `fp_vendor` | function | `src/anti_fp.c:43` | `const char *fp_vendor(void)` |
| `splitmix64` | function | `src/anti_fp.c:121` | `static uint64_t splitmix64(uint64_t *state)` |
| `AM_N` | macro | `src/app_menu.c:34` | `#define AM_N` |
| `am_compute` | function | `src/app_menu.c:57` | `void am_compute(double right, double top, double max_h, am_layout *out)` |
| `am_count` | function | `src/app_menu.c:37` | `int am_count(void)` |
| `am_hit` | function | `src/app_menu.c:112` | `int am_hit(const am_layout *l, double x, double y, am_part *part)` |
| `am_item_at` | function | `src/app_menu.c:39` | `const am_item *am_item_at(int row)` |
| `am_row_of` | function | `src/app_menu.c:43` | `int am_row_of(am_action a)` |
| `am_step` | function | `src/app_menu.c:133` | `int am_step(int row, int dir)` |
| `finite_or_zero` | function | `src/app_menu.c:49` | `static double finite_or_zero(double v)` |
| `inside` | function | `src/app_menu.c:108` | `static int inside(am_rect r, double x, double y)` |
| `natural_h` | function | `src/app_menu.c:51` | `static double natural_h(am_action a)` |
| `AUS_PLAYERS` | macro | `src/audio_sink.c:15` | `#define AUS_PLAYERS` |
| `AUS_RETRY_MS` | macro | `src/audio_sink.c:16` | `#define AUS_RETRY_MS` |
| `_GNU_SOURCE` | macro | `src/audio_sink.c:4` | `#define _GNU_SOURCE` |
| `aus_init` | function | `src/audio_sink.c:18` | `void aus_init(aus_sink *s, int pipe_bytes)` |
| `aus_play` | function | `src/audio_sink.c:82` | `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms)` |
| `aus_stop` | function | `src/audio_sink.c:25` | `void aus_stop(aus_sink *s)` |
| `exec_player` | function | `src/audio_sink.c:41` | `static void exec_player(int idx, int rate, int ch)` |
| `spawn` | function | `src/audio_sink.c:55` | `static void spawn(aus_sink *s, int rate, int ch, uint64_t now_ms)` |
| `bf_collapse` | function | `src/block_flow.c:30` | `double bf_collapse(double a, double b)` |
| `bf_collapse_n` | function | `src/block_flow.c:15` | `double bf_collapse_n(const double *m, size_t n)` |
| `bf_margins_adjoin` | function | `src/block_flow.c:35` | `int bf_margins_adjoin(double border_px, double padding_px)` |
| `finite_or_zero` | function | `src/block_flow.c:11` | `static double finite_or_zero(double v)` |
| `bbc_blur` | function | `src/blur_cache.c:96` | `int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma)` |
| `bbc_bytes` | function | `src/blur_cache.c:121` | `size_t bbc_bytes(const bbc_cache *c)` |
| `bbc_cache` | struct | `src/blur_cache.c:18` | `` |
| `bbc_entry` | struct | `src/blur_cache.c:10` | `` |
| `bbc_free` | function | `src/blur_cache.c:42` | `void bbc_free(bbc_cache *c)` |
| `bbc_hits` | function | `src/blur_cache.c:122` | `size_t bbc_hits(const bbc_cache *c)` |
| `bbc_new` | function | `src/blur_cache.c:24` | `bbc_cache *bbc_new(size_t byte_budget, size_t max_entries)` |
| `blur_argb` | function | `src/blur_cache.c:77` | `static int blur_argb(unsigned char *px, int w, int h, int stride, double sigma)` |
| `copy_rows` | function | `src/blur_cache.c:56` | `static void copy_rows(unsigned char *to, size_t to_stride, const unsigned char *from, size_t from...` |
| `drop` | function | `src/blur_cache.c:35` | `static void drop(bbc_cache *c, bbc_entry *e)` |
| `make_room` | function | `src/blur_cache.c:62` | `static bbc_entry *make_room(bbc_cache *c, size_t need)` |
| `same_pixels` | function | `src/blur_cache.c:49` | `static int same_pixels(const bbc_entry *e, const unsigned char *px, int stride)` |
| `EPOCH_1601` | macro | `src/bookmark_io.c:15` | `#define EPOCH_1601` |
| `RAW_TITLE` | macro | `src/bookmark_io.c:14` | `#define RAW_TITLE` |
| `bio_export_html` | function | `src/bookmark_io.c:436` | `char *bio_export_html(const bm_tree *t, size_t *len)` |
| `bio_format_name` | function | `src/bookmark_io.c:23` | `const char *bio_format_name(bio_format f)` |
| `bio_import` | function | `src/bookmark_io.c:355` | `bio_status bio_import(const void *data, size_t len, bm_tree **out, bio_stats *st)` |
| `chromium_date` | function | `src/bookmark_io.c:259` | `static int64_t chromium_date(const jsl_doc *d, int node)` |
| `date` | type_alias | `src/bookmark_io.c:112` | `typedef struct tag { slice name, href, date;` |
| `date_of` | function | `src/bookmark_io.c:149` | `static int64_t date_of(slice s)` |
| `decode` | function | `src/bookmark_io.c:97` | `static int decode(const char *s, size_t n, char *out, size_t cap)` |
| `entity` | function | `src/bookmark_io.c:73` | `static size_t entity(const char *s, size_t n, uint32_t *cp)` |
| `entry` | struct | `src/bookmark_io.c:156` | `` |
| `flush` | function | `src/bookmark_io.c:167` | `static bm_id flush(reader *r, bm_id in, entry *e, char *url)` |
| `is_name` | function | `src/bookmark_io.c:54` | `static int is_name(const char *s, size_t n, const char *want)` |
| `kind` | type_alias | `src/bookmark_io.c:156` | `typedef struct entry { int kind;` |
| `low` | function | `src/bookmark_io.c:52` | `static char low(char c)` |
| `lz_len` | function | `src/bookmark_io.c:294` | `static int lz_len(const uint8_t **p, const uint8_t *end, size_t cap, size_t *n)` |
| `put` | function | `src/bookmark_io.c:390` | `static void put(sink *s, const char *p)` |
| `put_escaped` | function | `src/bookmark_io.c:396` | `static void put_escaped(sink *s, const char *p)` |
| `put_file` | function | `src/bookmark_io.c:425` | `static void put_file(sink *s, const bm_tree *t)` |
| `put_in` | function | `src/bookmark_io.c:41` | `static bm_id put_in(reader *r, bm_id folder, const char *title, const char *url, int64_t added)` |
| `put_list` | function | `src/bookmark_io.c:403` | `static void put_list(sink *s, const bm_tree *t, bm_id folder, int depth)` |
| `put_utf8` | function | `src/bookmark_io.c:59` | `static size_t put_utf8(char *d, uint32_t cp)` |
| `read_chromium` | function | `src/bookmark_io.c:265` | `static void read_chromium(reader *r, const jsl_doc *d, int node, bm_id in)` |
| `read_firefox` | function | `src/bookmark_io.c:238` | `static void read_firefox(reader *r, const jsl_doc *d, int node, bm_id in)` |
| `read_html` | function | `src/bookmark_io.c:179` | `static void read_html(reader *r, const char *p, const char *end)` |
| `read_json` | function | `src/bookmark_io.c:340` | `static bio_format read_json(reader *r, const char *text, size_t len)` |
| `read_roots` | function | `src/bookmark_io.c:278` | `static void read_roots(reader *r, const jsl_doc *d, int node, int level)` |
| `read_tag` | function | `src/bookmark_io.c:115` | `static const char *read_tag(const char *p, const char *end, tag *g)` |
| `reader` | struct | `src/bookmark_io.c:17` | `` |
| `seconds` | function | `src/bookmark_io.c:33` | `static int64_t seconds(double v)` |
| `sink` | struct | `src/bookmark_io.c:388` | `` |
| `slice` | struct | `src/bookmark_io.c:111` | `` |
| `tag` | struct | `src/bookmark_io.c:112` | `` |
| `take_text` | function | `src/bookmark_io.c:158` | `static void take_text(entry *e, const char *p, size_t n)` |
| `text_is` | function | `src/bookmark_io.c:231` | `static int text_is(const jsl_doc *d, int node, const char *key, const char *want)` |
| `unlz4` | function | `src/bookmark_io.c:307` | `static char *unlz4(const uint8_t *s, size_t len, size_t *out_len)` |
| `CARD_PAD` | macro | `src/bookmark_page.c:19` | `#define CARD_PAD` |
| `COLUMN_W` | macro | `src/bookmark_page.c:18` | `#define COLUMN_W` |
| `CTL_GAP` | macro | `src/bookmark_page.c:13` | `#define CTL_GAP` |
| `CTL_H` | macro | `src/bookmark_page.c:12` | `#define CTL_H` |
| `CTL_PAD` | macro | `src/bookmark_page.c:14` | `#define CTL_PAD` |
| `ICON_W` | macro | `src/bookmark_page.c:15` | `#define ICON_W` |
| `MARGIN` | macro | `src/bookmark_page.c:22` | `#define MARGIN` |
| `MAX_SIZE` | macro | `src/bookmark_page.c:23` | `#define MAX_SIZE` |
| `PAD_PAGE` | macro | `src/bookmark_page.c:11` | `#define PAD_PAGE` |
| `SEARCH_Y` | macro | `src/bookmark_page.c:17` | `#define SEARCH_Y` |
| `SIDE_PAD` | macro | `src/bookmark_page.c:16` | `#define SIDE_PAD` |
| `STAR_GAP` | macro | `src/bookmark_page.c:21` | `#define STAR_GAP` |
| `STAR_PAD` | macro | `src/bookmark_page.c:20` | `#define STAR_PAD` |
| `add` | function | `src/bookmark_page.c:35` | `static stp_item *add(builder *b, stp_kind k, bkp_act act, bm_id arg, double x, double w, double h...` |
| `bkp_build` | function | `src/bookmark_page.c:225` | `void bkp_build(const bkp_state *s, double w, double h, double scroll, stp_measure m, void *ctx, s...` |
| `bkp_star_build` | function | `src/bookmark_page.c:286` | `void bkp_star_build(const bkp_star *s, stp_rect anchor, double win_w, double win_h,              ...` |
| `builder` | struct | `src/bookmark_page.c:25` | `` |
| `button` | function | `src/bookmark_page.c:70` | `static stp_item *button(builder *b, bkp_act act, bm_id arg, const char *label)` |
| `crumbs` | function | `src/bookmark_page.c:142` | `static void crumbs(builder *b, const bkp_state *s, bm_id folder)` |
| `edit_card` | function | `src/bookmark_page.c:98` | `static void edit_card(builder *b, const bkp_state *s, const bm_info *x)` |
| `field` | function | `src/bookmark_page.c:91` | `static void field(builder *b, bkp_field f, const char *label)` |
| `history` | function | `src/bookmark_page.c:200` | `static void history(builder *b, const bkp_state *s, int searching, double h)` |
| `icon` | function | `src/bookmark_page.c:48` | `static void icon(stp_item *it, stp_icon i, int on)` |
| `is_folder` | function | `src/bookmark_page.c:84` | `static int is_folder(const bm_tree *t, bm_id id)` |
| `line_close` | function | `src/bookmark_page.c:74` | `static void line_close(builder *b)` |
| `line_open` | function | `src/bookmark_page.c:60` | `static void line_open(builder *b)` |
| `m` | type_alias | `src/bookmark_page.c:24` | `typedef struct builder { stp_measure m;` |
| `mark_row` | function | `src/bookmark_page.c:125` | `static void mark_row(builder *b, const bkp_state *s, bm_id id, double h)` |
| `marks` | function | `src/bookmark_page.c:156` | `static void marks(builder *b, const bkp_state *s, bm_id folder, int searching, double h)` |
| `name_of` | function | `src/bookmark_page.c:78` | `static const char *name_of(const bm_tree *t, bm_id id)` |
| `nav` | function | `src/bookmark_page.c:218` | `static void nav(builder *b, stp_layout *out, bkp_act act, bm_id arg, stp_icon i, int on, const ch...` |
| `on_screen` | function | `src/bookmark_page.c:121` | `static int on_screen(const builder *b, double h)` |
| `primary` | function | `src/bookmark_page.c:76` | `static void primary(stp_item *it)` |
| `put` | function | `src/bookmark_page.c:62` | `static stp_item *put(builder *b, stp_kind k, bkp_act act, bm_id arg, double w, const char *label)` |
| `sane` | function | `src/bookmark_page.c:33` | `static double sane(double v)` |
| `star_folders` | function | `src/bookmark_page.c:269` | `static void star_folders(builder *b, const bkp_star *s, bm_id in)` |
| `text` | function | `src/bookmark_page.c:50` | `static void text(builder *b, stp_kind k, stp_font f, const char *s)` |
| `BM_MAGIC` | macro | `src/bookmarks.c:18` | `#define BM_MAGIC` |
| `BM_VERSION` | macro | `src/bookmarks.c:19` | `#define BM_VERSION` |
| `BUCKETS` | macro | `src/bookmarks.c:20` | `#define BUCKETS` |
| `_POSIX_C_SOURCE` | macro | `src/bookmarks.c:8` | `#define _POSIX_C_SOURCE` |
| `at` | function | `src/bookmarks.c:120` | `static node *at(const bm_tree *t, bm_id id)` |
| `bm_add` | function | `src/bookmarks.c:240` | `bm_status bm_add(bm_tree *t, bm_id folder, const char *title, const char *url, int64_t added, bm_...` |
| `bm_clone` | function | `src/bookmarks.c:153` | `bm_tree *bm_clone(const bm_tree *t)` |
| `bm_count` | function | `src/bookmarks.c:173` | `void bm_count(const bm_tree *t, size_t *links, size_t *folders)` |
| `bm_find_url` | function | `src/bookmarks.c:346` | `bm_id bm_find_url(const bm_tree *t, const char *url)` |
| `bm_first` | function | `src/bookmarks.c:185` | `bm_id bm_first(const bm_tree *t, bm_id folder)` |
| `bm_format` | function | `src/bookmarks.c:445` | `char *bm_format(const bm_tree *t, size_t *len)` |
| `bm_free` | function | `src/bookmarks.c:142` | `void bm_free(bm_tree *t)` |
| `bm_get` | function | `src/bookmarks.c:178` | `int bm_get(const bm_tree *t, bm_id id, bm_info *out)` |
| `bm_merge` | function | `src/bookmarks.c:381` | `bm_status bm_merge(bm_tree *dst, bm_id folder, const bm_tree *src, bm_merged *what)` |
| `bm_move` | function | `src/bookmarks.c:297` | `bm_status bm_move(bm_tree *t, bm_id id, bm_id folder, bm_id before)` |
| `bm_new` | function | `src/bookmarks.c:129` | `bm_tree *bm_new(void)` |
| `bm_next` | function | `src/bookmarks.c:186` | `bm_id bm_next(const bm_tree *t, bm_id id)` |
| `bm_parse` | function | `src/bookmarks.c:469` | `bm_tree *bm_parse(const char *text, size_t len, bm_status *st)` |
| `bm_prev` | function | `src/bookmarks.c:187` | `bm_id bm_prev(const bm_tree *t, bm_id id)` |
| `bm_remove` | function | `src/bookmarks.c:286` | `bm_status bm_remove(bm_tree *t, bm_id id)` |
| `bm_search` | function | `src/bookmarks.c:362` | `size_t bm_search(const bm_tree *t, const char *query, bm_id *out, size_t cap)` |
| `bm_set` | function | `src/bookmarks.c:262` | `bm_status bm_set(bm_tree *t, bm_id id, const char *title, const char *url)` |
| `bm_sort` | function | `src/bookmarks.c:327` | `bm_status bm_sort(bm_tree *t, bm_id folder)` |
| `bm_tree` | struct | `src/bookmarks.c:30` | `` |
| `bm_url_ok` | function | `src/bookmarks.c:40` | `int bm_url_ok(const char *url)` |
| `by_title` | function | `src/bookmarks.c:318` | `static int by_title(const void *pa, const void *pb)` |
| `child_with` | function | `src/bookmarks.c:110` | `static bm_id child_with(const bm_tree *t, bm_id folder, const char *key, int is_folder)` |
| `clean_title` | function | `src/bookmarks.c:55` | `static char *clean_title(const char *src)` |
| `depth_of` | function | `src/bookmarks.c:205` | `static int depth_of(const bm_tree *t, bm_id id)` |
| `drop_one` | function | `src/bookmarks.c:275` | `static void drop_one(bm_tree *t, bm_id id)` |
| `folder_at` | function | `src/bookmarks.c:124` | `static node *folder_at(const bm_tree *t, bm_id id)` |
| `hash` | function | `src/bookmarks.c:81` | `static uint32_t hash(const char *s, bm_id seed)` |
| `holds` | function | `src/bookmarks.c:353` | `static int holds(const char *s, const char *word, size_t n)` |
| `index_add` | function | `src/bookmarks.c:89` | `static void index_add(bm_tree *t, bm_id id)` |
| `index_drop` | function | `src/bookmarks.c:100` | `static void index_drop(bm_tree *t, bm_id id)` |
| `key_of` | function | `src/bookmarks.c:87` | `static const char *key_of(const node *x)` |
| `link_in` | function | `src/bookmarks.c:189` | `static void link_in(bm_tree *t, bm_id id, bm_id folder, bm_id before)` |
| `link_out` | function | `src/bookmarks.c:198` | `static void link_out(bm_tree *t, bm_id id)` |
| `low` | function | `src/bookmarks.c:77` | `static char low(char c)` |
| `node` | struct | `src/bookmarks.c:22` | `` |
| `put` | function | `src/bookmarks.c:417` | `static void put(sink *s, const char *p, size_t n)` |
| `put_node` | function | `src/bookmarks.c:422` | `static void put_node(sink *s, const node *x)` |
| `put_tree` | function | `src/bookmarks.c:432` | `static void put_tree(sink *s, const bm_tree *t)` |
| `sink` | struct | `src/bookmarks.c:415` | `` |
| `sort_key` | struct | `src/bookmarks.c:316` | `` |
| `stamp` | function | `src/bookmarks.c:461` | `static int64_t stamp(char *s, char **rest)` |
| `take_slot` | function | `src/bookmarks.c:223` | `static bm_id take_slot(bm_tree *t)` |
| `walk` | function | `src/bookmarks.c:213` | `static bm_id walk(const bm_tree *t, bm_id top, bm_id id, int *d)` |
| `bcl_resolve` | function | `src/border_collapse.c:36` | `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_...` |
| `bcl_winner` | function | `src/border_collapse.c:16` | `bcl_side bcl_winner(bcl_side a, bcl_side b)` |
| `share` | function | `src/border_collapse.c:25` | `static bcl_side share(bcl_side w, int first)` |
| `style_rank` | function | `src/border_collapse.c:8` | `static int style_rank(int style)` |
| `whole` | function | `src/border_collapse.c:32` | `static bcl_side whole(bcl_side w)` |
| `BB_BOX_MAX` | macro | `src/box_blur.c:31` | `#define BB_BOX_MAX` |
| `bb_blur_a8` | function | `src/box_blur.c:82` | `int bb_blur_a8(unsigned char *buf, int w, int h, int stride, double sigma)` |
| `bb_box_sizes` | function | `src/box_blur.c:8` | `int bb_box_sizes(double sigma, int sizes[3])` |
| `bb_ink_rect` | function | `src/box_blur.c:102` | `int bb_ink_rect(const unsigned char *argb, int w, int h, int stride, double sigma, int rect[4])` |
| `box_avg` | function | `src/box_blur.c:33` | `static unsigned char box_avg(long sum, int bw, uint64_t m)` |
| `box_cols` | function | `src/box_blur.c:56` | `static void box_cols(unsigned char *buf, int w, int h, int stride, int bw,                      u...` |
| `box_line` | function | `src/box_blur.c:39` | `static void box_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `box_recip` | function | `src/box_blur.c:32` | `static uint64_t box_recip(int bw)` |
| `variance` | function | `src/box_blur.c:11` | `* width w has variance (w^2 - 1) / 12): the ideal common width, rounded down * to an odd wl and up to wu = wl + 2...` |
| `bh_pick` | function | `src/box_hit.c:82` | `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)` |
| `bh_pick_rect` | function | `src/box_hit.c:57` | `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py,                    ...` |
| `bh_pick_tree` | function | `src/box_hit.c:76` | `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,                       ...` |
| `branch_level` | function | `src/box_hit.c:41` | `static int branch_level(int id, int other, const int *parent, const int *level, size_t n)` |
| `contains` | function | `src/box_hit.c:8` | `static int contains(const bh_rect *b, double px, double py)` |
| `inside` | function | `src/box_hit.c:16` | `static int inside(int box, int anc, const int *parent, size_t nparent)` |
| `painted_over` | function | `src/box_hit.c:50` | `static int painted_over(int a, int b, const int *parent, const int *level, size_t n)` |
| `smallest` | function | `src/box_hit.c:25` | `static const bh_rect *smallest(const bh_rect *r, size_t n, double px, double py,                 ...` |
| `BLOCK` | macro | `src/box_style.c:67` | `#define BLOCK` |
| `BX_DISPLAY_MAX` | macro | `src/box_style.c:25` | `#define BX_DISPLAY_MAX` |
| `BX_TAG_MAX` | macro | `src/box_style.c:24` | `#define BX_TAG_MAX` |
| `DISP_N` | macro | `src/box_style.c:262` | `#define DISP_N` |
| `EDG` | macro | `src/box_style.c:72` | `#define EDG(t, r, b, l)` |
| `IBLOCK` | macro | `src/box_style.c:69` | `#define IBLOCK` |
| `INLINE` | macro | `src/box_style.c:68` | `#define INLINE` |
| `LITEM` | macro | `src/box_style.c:70` | `#define LITEM` |
| `NONE` | macro | `src/box_style.c:71` | `#define NONE` |
| `TAG_N` | macro | `src/box_style.c:161` | `#define TAG_N` |
| `T_CAP` | macro | `src/box_style.c:80` | `#define T_CAP` |
| `T_CELL` | macro | `src/box_style.c:79` | `#define T_CELL` |

Next: [SYMBOLS_p16.md](SYMBOLS_p16.md)
