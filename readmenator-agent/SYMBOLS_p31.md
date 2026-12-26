# Symbols (page 31 of 41)
Previous: [SYMBOLS_p30.md](SYMBOLS_p30.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `any_pattern` | function | `src/webext.c:179` | `static int any_pattern(const wx_list *l, const char *url)` |
| `cscript_free` | function | `src/webext.c:240` | `static void cscript_free(wx_cscript *c)` |
| `dup_n` | function | `src/webext.c:17` | `static char *dup_n(const char *s, size_t n)` |
| `eq_ci` | function | `src/webext.c:28` | `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)` |
| `gecko_id` | function | `src/webext.c:321` | `static const char *gecko_id(const jsl_doc *d, int root)` |
| `has_permission` | function | `src/webext.c:348` | `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)` |
| `ident_ok` | function | `src/webext.c:1029` | `static int ident_ok(const char *c)` |
| `le32` | function | `src/webext.c:579` | `static void le32(uint8_t *p, uint32_t v)` |
| `leads` | function | `src/webext.c:1041` | `* page code leads (through .constructor) to the PAGE's Function, never to this global. */ static ...` |
| `list_free` | function | `src/webext.c:34` | `static void list_free(wx_list *l)` |
| `lower` | function | `src/webext.c:26` | `static char lower(char c)` |
| `message_of` | function | `src/webext.c:538` | `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)` |
| `name_char` | function | `src/webext.c:534` | `static int name_char(char c)` |
| `ok` | function | `src/webext.c:207` | `* 0 ok (absent key = empty list), -1 the entry must be dropped. */ _Static_assert(WX_MAX_FILES <= 32u, "one bit per...` |
| `rd32` | function | `src/webext.c:580` | `static uint32_t rd32(const uint8_t *p)` |
| `read_bg` | function | `src/webext.c:409` | `static int read_bg(const jsl_doc *d, int root, wx_manifest *m)` |
| `read_cscript` | function | `src/webext.c:248` | `static int read_cscript(const jsl_doc *d, int o, int registered, wx_cscript *c)` |
| `read_cscripts` | function | `src/webext.c:276` | `static int read_cscripts(const jsl_doc *d, int cs, size_t cap, int registered, wx_manifest *out)` |
| `read_dnr` | function | `src/webext.c:360` | `static int read_dnr(const jsl_doc *d, int root, wx_manifest *m)` |
| `read_list` | function | `src/webext.c:209` | `static int read_list(const jsl_doc *d, int obj, const char *key, int path_mode, wx_list *l, uint3...` |
| `read_pages` | function | `src/webext.c:439` | `static int read_pages(const jsl_doc *d, int root, wx_manifest *m)` |
| `sanitized_id` | function | `src/webext.c:300` | `static char *sanitized_id(const char *s, int braces)` |
| `sbuf` | struct | `src/webext.c:1009` | `` |
| `scheme_is` | function | `src/webext.c:119` | `static int scheme_is(const url_parts *u, const char *s)` |
| `split_url` | function | `src/webext.c:91` | `static int split_url(const char *url, url_parts *u)` |
| `sput` | function | `src/webext.c:1011` | `static void sput(sbuf *s, const char *t, size_t l)` |
| `star_match` | function | `src/webext.c:42` | `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)` |
| `text_field` | function | `src/webext.c:314` | `static char *text_field(const jsl_doc *d, int root, const char *key)` |
| `url_no_fragment` | function | `src/webext.c:177` | `static size_t url_no_fragment(const char *url)` |
| `url_parts` | struct | `src/webext.c:85` | `` |
| `web_scheme` | function | `src/webext.c:121` | `static int web_scheme(const url_parts *u)` |
| `wx_buf_add` | function | `src/webext.c:586` | `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...` |
| `wx_buf_free` | function | `src/webext.c:584` | `void wx_buf_free(wx_buf *b)` |
| `wx_buf_init` | function | `src/webext.c:582` | `void wx_buf_init(wx_buf *b)` |
| `wx_buf_mark` | function | `src/webext.c:614` | `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)` |
| `wx_buf_rollback` | function | `src/webext.c:619` | `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)` |
| `wx_buf_take` | function | `src/webext.c:625` | `uint8_t *wx_buf_take(wx_buf *b, size_t *len)` |
| `wx_bundle_decode` | function | `src/webext.c:662` | `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)` |
| `wx_bundle_ext_mask` | function | `src/webext.c:645` | `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)` |
| `wx_cscript_applies` | function | `src/webext.c:193` | `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)` |
| `wx_cscripts_parse` | function | `src/webext.c:287` | `wx_status wx_cscripts_parse(const char *arr, size_t len, wx_manifest *out)` |
| `wx_empty_bundle` | function | `src/webext.c:636` | `uint8_t *wx_empty_bundle(size_t *len)` |
| `wx_ext_canonical` | function | `src/webext.c:481` | `int wx_ext_canonical(const char *url, char *out, size_t cap)` |
| `wx_ext_url` | function | `src/webext.c:454` | `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)` |
| `wx_glob` | function | `src/webext.c:172` | `int wx_glob(const char *glob, const char *url)` |
| `wx_i18n_expand` | function | `src/webext.c:548` | `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)` |
| `wx_js_inject_main` | function | `src/webext.c:1129` | `char *wx_js_inject_main(const char *chan, uint64_t id, const char *json, size_t jlen, size_t *len)` |
| `wx_js_program_ch` | function | `src/webext.c:1149` | `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,           ...` |
| `wx_js_user_begin` | function | `src/webext.c:1116` | `char *wx_js_user_begin(const char *metadata, size_t mlen, size_t *len)` |
| `wx_js_user_world` | function | `src/webext.c:1105` | `char *wx_js_user_world(size_t *len)` |
| `wx_js_world` | function | `src/webext.c:1080` | `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len)` |
| `wx_locale_ok` | function | `src/webext.c:56` | `int wx_locale_ok(const char *s)` |
| `wx_manifest_free` | function | `src/webext.c:331` | `void wx_manifest_free(wx_manifest *m)` |
| `wx_manifest_parse` | function | `src/webext.c:495` | `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)` |
| `wx_match_pattern` | function | `src/webext.c:125` | `int wx_match_pattern(const char *pattern, const char *url)` |
| `wx_path_ok` | function | `src/webext.c:66` | `int wx_path_ok(const char *rel)` |
| `WXS_ID_CAP` | macro | `src/webext_store.c:58` | `#define WXS_ID_CAP` |
| `WXS_MAX_ASSET` | macro | `src/webext_store.c:57` | `#define WXS_MAX_ASSET` |
| `WXS_MAX_REDIRECTS` | macro | `src/webext_store.c:56` | `#define WXS_MAX_REDIRECTS` |
| `WXS_MAX_RULES_FILE` | macro | `src/webext_store.c:55` | `#define WXS_MAX_RULES_FILE` |
| `_GNU_SOURCE` | macro | `src/webext_store.c:1` | `#define _GNU_SOURCE` |
| `dfd` | type_alias | `src/webext_store.c:33` | `typedef struct wxs_src { int dfd;` |
| `dnr_type_of` | function | `src/webext_store.c:566` | `static dnr_type dnr_type_of(int dest)` |
| `dyn_free` | function | `src/webext_store.c:150` | `static void dyn_free(wxs_dyn *d)` |
| `entries_free` | function | `src/webext_store.c:142` | `static void entries_free(wxs_entry *en, const wx_manifest *m)` |
| `ext_free` | function | `src/webext_store.c:158` | `static void ext_free(wxs_ext *x)` |
| `ext_may` | function | `src/webext_store.c:585` | `static int ext_may(void *ctx, int ext)` |
| `ext_perm` | struct | `src/webext_store.c:582` | `` |
| `files_free` | function | `src/webext_store.c:134` | `static void files_free(wxs_file *f, size_t n)` |
| `header_block` | function | `src/webext_store.c:608` | `static size_t header_block(const wxs_hdr_ask *a, const char *url, const char *method, int respons...` |
| `load_into` | function | `src/webext_store.c:385` | `static void load_into(wxs_store *s, const char *root)` |
| `load_one` | function | `src/webext_store.c:304` | `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)` |
| `m` | type_alias | `src/webext_store.c:37` | `typedef struct wxs_ext { wx_manifest m;` |
| `m` | type_alias | `src/webext_store.c:62` | `typedef struct wxs_dyn { wx_manifest m;` |
| `messages_of` | function | `src/webext_store.c:188` | `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)` |
| `name_cmp` | function | `src/webext_store.c:383` | `static int name_cmp(const void *a, const void *b)` |
| `net_build` | function | `src/webext_store.c:250` | `static dnr_engine *net_build(const wxs_store *s, int verbose)` |
| `net_start` | function | `src/webext_store.c:299` | `static void net_start(wxs_store *s)` |
| `package_suffix` | function | `src/webext_store.c:205` | `static const char *package_suffix(const char *name)` |
| `read_beneath` | function | `src/webext_store.c:80` | `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)` |
| `read_list` | function | `src/webext_store.c:175` | `static wxs_file *read_list(const wxs_src *src, const wx_list *l, uint32_t code)` |
| `src_close` | function | `src/webext_store.c:242` | `static void src_close(wxs_src *src, char *pkg)` |
| `src_read` | function | `src/webext_store.c:125` | `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)` |
| `store_new` | function | `src/webext_store.c:412` | `static wxs_store *store_new(void)` |
| `war_extend` | function | `src/webext_store.c:274` | `static void war_extend(wxs_store *s, const dnr_engine *e)` |
| `wxs_apply_api` | function | `src/webext_store.c:852` | `int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)` |
| `wxs_bg_bundle` | function | `src/webext_store.c:741` | `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_bg_doc` | function | `src/webext_store.c:818` | `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_bg_path` | function | `src/webext_store.c:813` | `const char *wxs_bg_path(const wxs_store *s, size_t ext)` |
| `wxs_bundle_for` | function | `src/webext_store.c:478` | `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)` |
| `wxs_count` | function | `src/webext_store.c:447` | `size_t wxs_count(const wxs_store *s)` |
| `wxs_dyn` | struct | `src/webext_store.c:62` | `` |
| `wxs_entry` | struct | `src/webext_store.c:27` | `` |
| `wxs_ext` | struct | `src/webext_store.c:38` | `` |
| `wxs_ext_applies` | function | `src/webext_store.c:513` | `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)` |
| `wxs_ext_id` | function | `src/webext_store.c:728` | `const char *wxs_ext_id(const wxs_store *s, size_t ext)` |
| `wxs_ext_index` | function | `src/webext_store.c:758` | `size_t wxs_ext_index(const wxs_store *s, const char *id)` |
| `wxs_file` | struct | `src/webext_store.c:22` | `` |
| `wxs_free` | function | `src/webext_store.c:716` | `void wxs_free(wxs_store *s)` |
| `wxs_has_action` | function | `src/webext_store.c:765` | `int wxs_has_action(const wxs_store *s, size_t ext)` |
| `wxs_host_allowed` | function | `src/webext_store.c:872` | `int wxs_host_allowed(const wxs_store *s, size_t ext, const char *url)` |
| `wxs_id` | function | `src/webext_store.c:448` | `const char *wxs_id(const wxs_store *s, size_t i)` |
| `wxs_is_disabled` | function | `src/webext_store.c:407` | `int wxs_is_disabled(const char *name)` |
| `wxs_load_dirs` | function | `src/webext_store.c:434` | `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)` |
| `wxs_load_root` | function | `src/webext_store.c:426` | `wxs_store *wxs_load_root(const char *root)` |
| `wxs_manifest_json` | function | `src/webext_store.c:525` | `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_meta` | function | `src/webext_store.c:532` | `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_mime_of` | function | `src/webext_store.c:645` | `const char *wxs_mime_of(const char *path)` |
| `wxs_name` | function | `src/webext_store.c:449` | `const char *wxs_name(const wxs_store *s, size_t i)` |
| `wxs_net_decide` | function | `src/webext_store.c:604` | `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...` |
| `wxs_net_route` | function | `src/webext_store.c:591` | `dnr_result wxs_net_route(const wxs_store *s, const char *url, const char *initiator, int dest, co...` |
| `wxs_net_rule_count` | function | `src/webext_store.c:661` | `size_t wxs_net_rule_count(const wxs_store *s)` |
| `wxs_options` | function | `src/webext_store.c:773` | `const char *wxs_options(const wxs_store *s, size_t ext)` |
| `wxs_page_bundle` | function | `src/webext_store.c:777` | `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len)` |
| `wxs_page_read` | function | `src/webext_store.c:795` | `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const...` |
| `wxs_popup` | function | `src/webext_store.c:769` | `const char *wxs_popup(const wxs_store *s, size_t ext)` |
| `wxs_read` | function | `src/webext_store.c:732` | `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)` |
| `wxs_redirect_body` | function | `src/webext_store.c:632` | `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)` |
| `wxs_request_headers` | function | `src/webext_store.c:620` | `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...` |
| `wxs_response_headers` | function | `src/webext_store.c:625` | `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char ...` |
| `wxs_set_dynamic` | function | `src/webext_store.c:539` | `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)` |
| `wxs_set_net` | function | `src/webext_store.c:670` | `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,               ...` |
| `wxs_src` | struct | `src/webext_store.c:33` | `` |
| `wxs_store` | struct | `src/webext_store.c:69` | `` |
| `wxs_styles` | function | `src/webext_store.c:502` | `int wxs_styles(const wxs_store *s, const char *url, int is_frame)` |
| `block_hash` | function | `src/webfont.c:613` | `static unsigned long long block_hash(const char *s, size_t n)` |
| `candidates` | function | `src/webfont.c:7` | `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);` |
| `ci_eq_span` | function | `src/webfont.c:29` | `static int ci_eq_span(const char *s, size_t n, const char *kw)` |
| `emit` | function | `src/webfont.c:130` | `static void emit(wf_list *out, const char *family,                  const char *url, size_t ulen,...` |
| `emit_data` | function | `src/webfont.c:147` | `static void emit_data(wf_list *out, const char *family,                       const char *span, s...` |
| `emit_family_format` | function | `src/webfont.c:102` | `static void emit_family_format(wf_ref *r, const char *family, const char *format)` |
| `emit_slot` | function | `src/webfont.c:87` | `static wf_ref *emit_slot(wf_list *out)` |
| `has_face` | function | `src/webfont.c:220` | `static int has_face(const wf_list *l, const char *family, int bold, int italic)` |
| `is_ws` | function | `src/webfont.c:20` | `static int is_ws(char c)` |
| `lower_ch` | function | `src/webfont.c:24` | `static int lower_ch(char c)` |
| `lower_ch` | function | `src/webfont.c:370` | `&& lower_ch(s[k]) == 's' && k + 3 < bend                 && lower_ch(s[k + 1]) == 'r' && lower_ch...` |
| `next_face` | function | `src/webfont.c:500` | `static int next_face(const char *css, size_t len, size_t *i, size_t *at, size_t *open, size_t *end)` |
| `range_covers` | function | `src/webfont.c:200` | `static int range_covers(const char *s, size_t n, unsigned long cp)` |
| `range_hex` | function | `src/webfont.c:182` | `static size_t range_hex(const char *s, size_t n, unsigned long *lo, unsigned long *hi)` |
| `scan_face_block` | function | `src/webfont.c:231` | `static void scan_face_block(const char *s, size_t bstart, size_t bend,                           ...` |
| `span_is_data` | function | `src/webfont.c:118` | `static int span_is_data(const char *span, size_t slen)` |
| `wf_declares_face` | function | `src/webfont.c:486` | `int wf_declares_face(const char *css, size_t len)` |
| `wf_list_free` | function | `src/webfont.c:50` | `void wf_list_free(wf_list *l)` |
| `wf_new_faces` | function | `src/webfont.c:619` | `size_t wf_new_faces(const char *css, size_t len, wf_seen *seen, char **out)` |
| `wf_only_faces` | function | `src/webfont.c:596` | `char *wf_only_faces(const char *css, size_t len, size_t *out_len)` |
| `wf_ref_move` | function | `src/webfont.c:65` | `void wf_ref_move(wf_ref *dst, wf_ref *src)` |
| `wf_scan` | function | `src/webfont.c:544` | `int wf_scan(const char *css, size_t len, wf_list *out)` |
| `wf_supported_format` | function | `src/webfont.c:75` | `int wf_supported_format(const char *fmt)` |
| `wf_weights_used` | function | `src/webfont.c:562` | `unsigned wf_weights_used(const char *css, size_t len)` |
| `WF_DATA_URL_MAX` | macro | `src/webfont_load.c:81` | `#define WF_DATA_URL_MAX` |
| `WF_PASS_WEIGHT` | macro | `src/webfont_load.c:53` | `#define WF_PASS_WEIGHT` |
| `document_pass` | function | `src/webfont_load.c:236` | `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `fetch` | type_alias | `src/webfont_load.c:41` | `typedef struct wf_cursor { wf_fetch_fn fetch;` |
| `font_magic` | function | `src/webfont_load.c:22` | `static int font_magic(const char *b, size_t n)` |
| `hash` | type_alias | `src/webfont_load.c:31` | `typedef struct wf_key { unsigned hash;` |
| `key_find` | function | `src/webfont_load.c:55` | `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)` |
| `process_refs` | function | `src/webfont_load.c:171` | `static void process_refs(wf_cursor *cur, const wf_ref *refs, size_t nrefs, const char *base_url)` |
| `ref` | function | `src/webfont_load.c:163` | `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);` |
| `scan_inline` | function | `src/webfont_load.c:185` | `static void scan_inline(const char *html, size_t len, const char *page_url,                      ...` |
| `wf_cursor` | struct | `src/webfont_load.c:41` | `` |
| `wf_key` | struct | `src/webfont_load.c:31` | `` |
| `wf_load_document` | function | `src/webfont_load.c:274` | `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                      co...` |
| `wf_prefetch_document` | function | `src/webfont_load.c:280` | `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `WH2_EXPORT` | macro | `src/wire_h2.c:15` | `#define WH2_EXPORT` |
| `_GNU_SOURCE` | macro | `src/wire_h2.c:8` | `#define _GNU_SOURCE` |
| `nghttp2_session_set_local_window_size` | function | `src/wire_h2.c:42` | `WH2_EXPORT int nghttp2_session_set_local_window_size(nghttp2_session *session, uint8_t flags,    ...` |
| `nghttp2_submit_request` | function | `src/wire_h2.c:50` | `WH2_EXPORT int32_t nghttp2_submit_request(nghttp2_session *session,                              ...` |
| `nghttp2_submit_settings` | function | `src/wire_h2.c:32` | `WH2_EXPORT int nghttp2_submit_settings(nghttp2_session *session, uint8_t flags,                  ...` |
| `real_of` | function | `src/wire_h2.c:30` | `static void *real_of(const char *name)` |
| `wid_ech_grease` | function | `src/wire_identity.c:65` | `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap)` |
| `wid_h2_order` | function | `src/wire_identity.c:40` | `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap)` |
| `wid_h2_rank` | function | `src/wire_identity.c:20` | `int wid_h2_rank(const uint8_t *name, size_t len)` |
| `wid_h2_settings` | function | `src/wire_identity.c:8` | `size_t wid_h2_settings(wid_h2_setting *out, size_t cap)` |
| `wid_rsl_parse` | function | `src/wire_identity.c:57` | `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment)` |
| `add_ext` | function | `src/wire_tls.c:10` | `static int add_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char **out,   ...` |
| `free_ext` | function | `src/wire_tls.c:40` | `static void free_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *out,  ...` |
| `parse_ext` | function | `src/wire_tls.c:46` | `static int parse_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *in,   ...` |
| `wtl_apply` | function | `src/wire_tls.c:68` | `int wtl_apply(void *ssl_ctx, const wtl_opts *opts)` |
| `WD_MAX_NAMES` | macro | `src/wl_display.c:10` | `#define WD_MAX_NAMES` |
| `WD_NAME_MAX` | macro | `src/wl_display.c:11` | `#define WD_NAME_MAX` |
| `WD_PREFIX` | macro | `src/wl_display.c:8` | `#define WD_PREFIX` |
| `WD_PREFIX_LEN` | macro | `src/wl_display.c:9` | `#define WD_PREFIX_LEN` |
| `_POSIX_C_SOURCE` | macro | `src/wl_display.c:1` | `#define _POSIX_C_SOURCE` |
| `wd_index` | function | `src/wl_display.c:13` | `static int wd_index(const char *name, unsigned long *idx)` |
| `wd_pick` | function | `src/wl_display.c:27` | `int wd_pick(const char *const *names, size_t n, char *out, size_t cap)` |
| `wd_resolve_env` | function | `src/wl_display.c:42` | `int wd_resolve_env(void)` |
| `WLG_POLL_MS` | macro | `src/wl_guard.c:17` | `#define WLG_POLL_MS` |
| `_DEFAULT_SOURCE` | macro | `src/wl_guard.c:5` | `#define _DEFAULT_SOURCE` |
| `guard_main` | function | `src/wl_guard.c:26` | `static void *guard_main(void *arg)` |
| `wl_guard` | struct | `src/wl_guard.c:19` | `` |
| `wlg_start` | function | `src/wl_guard.c:45` | `wl_guard *wlg_start(struct wl_display *display)` |
| `wlg_stop` | function | `src/wl_guard.c:61` | `void wlg_stop(wl_guard *g)` |
| `WH_READS_PER_PUMP` | macro | `src/ws_hub.c:21` | `#define WH_READS_PER_PUMP` |
| `WH_RECV_CHUNK` | macro | `src/ws_hub.c:22` | `#define WH_RECV_CHUNK` |
| `_POSIX_C_SOURCE` | macro | `src/ws_hub.c:6` | `#define _POSIX_C_SOURCE` |
| `conn_clear` | function | `src/ws_hub.c:98` | `static void conn_clear(wh_conn *c)` |
| `dup_str` | function | `src/ws_hub.c:54` | `static char *dup_str(const char *s)` |
| `fail_conn` | function | `src/ws_hub.c:257` | `static void fail_conn(wh_conn *c, int id, wh_emit_fn emit, void *ctx)` |
| `find_id` | function | `src/ws_hub.c:104` | `static wh_conn *find_id(wh_hub *h, int id)` |
| `find_token` | function | `src/ws_hub.c:110` | `static wh_conn *find_token(wh_hub *h, uint64_t token)` |
| `job_free` | function | `src/ws_hub.c:63` | `static void job_free(wh_job *j)` |
| `job_str` | function | `src/ws_hub.c:71` | `static int job_str(wh_job *j, size_t slot, const char **field)` |
| `open_thread` | function | `src/ws_hub.c:79` | `static void *open_thread(void *arg)` |
| `used` | type_alias | `src/ws_hub.c:23` | `typedef struct wh_conn { int used;` |
| `wfd` | type_alias | `src/ws_hub.c:43` | `typedef struct wh_job { int wfd;` |
| `wh_close` | function | `src/ws_hub.c:227` | `void wh_close(wh_hub *h, int id)` |
| `wh_close_all` | function | `src/ws_hub.c:233` | `void wh_close_all(wh_hub *h)` |
| `wh_conn` | struct | `src/ws_hub.c:24` | `` |
| `wh_count` | function | `src/ws_hub.c:313` | `size_t wh_count(const wh_hub *h)` |
| `wh_free` | function | `src/ws_hub.c:129` | `void wh_free(wh_hub *h)` |
| `wh_hub` | struct | `src/ws_hub.c:35` | `` |
| `wh_job` | struct | `src/ws_hub.c:43` | `` |
| `wh_new` | function | `src/ws_hub.c:116` | `wh_hub *wh_new(void)` |
| `wh_notify_fd` | function | `src/ws_hub.c:144` | `int wh_notify_fd(const wh_hub *h)` |
| `wh_on_notify` | function | `src/ws_hub.c:191` | `void wh_on_notify(wh_hub *h, wh_emit_fn emit, void *ctx)` |
| `wh_on_readable` | function | `src/ws_hub.c:265` | `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx)` |
| `wh_open_async` | function | `src/ws_hub.c:148` | `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg)` |
| `wh_poll_fds` | function | `src/ws_hub.c:239` | `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap)` |
| `wh_send` | function | `src/ws_hub.c:220` | `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary)` |
| `XL_IDLE_MS` | macro | `src/xfer_loop.c:21` | `#define XL_IDLE_MS` |
| `XL_IDLE_POLL_MS` | macro | `src/xfer_loop.c:23` | `#define XL_IDLE_POLL_MS` |
| `XL_IDLE_SITES` | macro | `src/xfer_loop.c:20` | `#define XL_IDLE_SITES` |
| `XL_MAX_IDLE_CONNS` | macro | `src/xfer_loop.c:19` | `#define XL_MAX_IDLE_CONNS` |
| `XL_POLL_MS` | macro | `src/xfer_loop.c:22` | `#define XL_POLL_MS` |
| `_GNU_SOURCE` | macro | `src/xfer_loop.c:4` | `#define _GNU_SOURCE` |
| `admit_queued` | function | `src/xfer_loop.c:103` | `static void admit_queued(void)` |
| `collect_finished` | function | `src/xfer_loop.c:118` | `static void collect_finished(xl_site *s)` |
| `drop_idle` | function | `src/xfer_loop.c:82` | `static void drop_idle(void)` |
| `fds_reserve` | function | `src/xfer_loop.c:136` | `static int fds_reserve(size_t n)` |
| `finish` | function | `src/xfer_loop.c:95` | `static void finish(xl_job *j, CURLcode rc)` |
| `loop_main` | function | `src/xfer_loop.c:177` | `static void *loop_main(void *arg)` |
| `now_ms` | function | `src/xfer_loop.c:50` | `static int64_t now_ms(void)` |
| `site_of` | function | `src/xfer_loop.c:57` | `static xl_site *site_of(const char *name)` |
| `start_loop` | function | `src/xfer_loop.c:192` | `static void start_loop(void)` |
| `wait_for_work` | function | `src/xfer_loop.c:147` | `static void wait_for_work(void)` |
| `xl_job` | struct | `src/xfer_loop.c:26` | `` |
| `xl_run` | function | `src/xfer_loop.c:208` | `CURLcode xl_run(CURL *h, const char *site)` |
| `xl_site` | struct | `src/xfer_loop.c:41` | `` |
| `ZR_CEN_LEN` | macro | `src/zip_read.c:13` | `#define ZR_CEN_LEN` |
| `ZR_CEN_SIG` | macro | `src/zip_read.c:10` | `#define ZR_CEN_SIG` |
| `ZR_EOCD_LEN` | macro | `src/zip_read.c:12` | `#define ZR_EOCD_LEN` |
| `ZR_EOCD_SIG` | macro | `src/zip_read.c:9` | `#define ZR_EOCD_SIG` |
| `ZR_FLAG_ENCRYPTED` | macro | `src/zip_read.c:16` | `#define ZR_FLAG_ENCRYPTED` |
| `ZR_LOC_LEN` | macro | `src/zip_read.c:14` | `#define ZR_LOC_LEN` |
| `ZR_LOC_SIG` | macro | `src/zip_read.c:11` | `#define ZR_LOC_SIG` |
| `ZR_MAX_COMMENT` | macro | `src/zip_read.c:15` | `#define ZR_MAX_COMMENT` |
| `find_eocd` | function | `src/zip_read.c:61` | `static long find_eocd(const uint8_t *d, size_t n)` |
| `name` | type_alias | `src/zip_read.c:17` | `typedef struct zr_entry { char name[ZR_MAX_NAME + 1];` |
| `rd16` | function | `src/zip_read.c:31` | `static uint16_t rd16(const uint8_t *p)` |
| `rd32` | function | `src/zip_read.c:32` | `static uint32_t rd32(const uint8_t *p)` |
| `zr_archive` | struct | `src/zip_read.c:24` | `` |
| `zr_count` | function | `src/zip_read.c:111` | `size_t zr_count(const zr_archive *a)` |
| `zr_crx_payload` | function | `src/zip_read.c:34` | `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len)` |
| `zr_entry` | struct | `src/zip_read.c:18` | `` |
| `zr_extract` | function | `src/zip_read.c:121` | `uint8_t *zr_extract(const zr_archive *a, size_t i, size_t cap, size_t *len)` |
| `zr_find` | function | `src/zip_read.c:115` | `long zr_find(const zr_archive *a, const char *name)` |
| `zr_free` | function | `src/zip_read.c:156` | `void zr_free(zr_archive *a)` |
| `zr_name` | function | `src/zip_read.c:113` | `const char *zr_name(const zr_archive *a, size_t i)` |
| `zr_open` | function | `src/zip_read.c:70` | `zr_archive *zr_open(const uint8_t *data, size_t len)` |
| `ZM_LADDER_N` | macro | `src/zoom.c:12` | `#define ZM_LADDER_N` |
| `zm_apply` | function | `src/zoom.c:44` | `double zm_apply(double base_px, int pct)` |
| `zm_clamp` | function | `src/zoom.c:14` | `int zm_clamp(int pct)` |
| `zm_reset` | function | `src/zoom.c:36` | `int zm_reset(void)` |
| `zm_scale` | function | `src/zoom.c:40` | `double zm_scale(int pct)` |
| `zm_zoom_in` | function | `src/zoom.c:20` | `int zm_zoom_in(int pct)` |
| `zm_zoom_out` | function | `src/zoom.c:28` | `int zm_zoom_out(int pct)` |
| `CLIP_MP4_H` | macro | `tests/clip_mp4.h:4` | `#define CLIP_MP4_H` |
| `CHECK` | macro | `tests/itest_secure_fetch.c:18` | `#define CHECK(cond, msg)` |
| `always_cancel` | function | `tests/itest_secure_fetch.c:16` | `static int always_cancel(void *ctx)` |
| `main` | function | `tests/itest_secure_fetch.c:28` | `int main(void)` |
| `main` | function | `tests/test_about_page.c:63` | `int main(void)` |
| `test_canonical` | function | `tests/test_about_page.c:54` | `static void test_canonical(void **state)` |
| `test_names_and_aliases` | function | `tests/test_about_page.c:10` | `static void test_names_and_aliases(void **state)` |
| `test_query_and_fragment` | function | `tests/test_about_page.c:37` | `static void test_query_and_fragment(void **state)` |
| `test_rejects_loose_names` | function | `tests/test_about_page.c:23` | `static void test_rejects_loose_names(void **state)` |
| `attr` | function | `tests/test_anchor.c:33` | `static const char *attr(const fixture *f, dom_node_id n, const char *name)` |
| `fixture` | struct | `tests/test_anchor.c:15` | `` |
| `load` | function | `tests/test_anchor.c:17` | `static int load(fixture *f, const char *html)` |
| `main` | function | `tests/test_anchor.c:222` | `int main(void)` |
| `tag` | function | `tests/test_anchor.c:29` | `static const char *tag(const fixture *f, dom_node_id n)` |
| `test_collect_subtree_then_following` | function | `tests/test_anchor.c:134` | `static void test_collect_subtree_then_following(void **state)` |
| `test_percent_decode` | function | `tests/test_anchor.c:37` | `static void test_percent_decode(void **state)` |
| `test_resolve_decoded` | function | `tests/test_anchor.c:97` | `static void test_resolve_decoded(void **state)` |
| `test_resolve_id_then_name` | function | `tests/test_anchor.c:54` | `static void test_resolve_id_then_name(void **state)` |
| `test_resolve_name_only_on_a` | function | `tests/test_anchor.c:71` | `static void test_resolve_name_only_on_a(void **state)` |
| `test_resolve_rejects_detached_and_bad_args` | function | `tests/test_anchor.c:112` | `static void test_resolve_rejects_detached_and_bad_args(void **state)` |
| `test_resolve_top_and_empty` | function | `tests/test_anchor.c:80` | `static void test_resolve_top_and_empty(void **state)` |
| `test_scroll_for` | function | `tests/test_anchor.c:212` | `static void test_scroll_for(void **state)` |
| `test_target_box` | function | `tests/test_anchor.c:163` | `static void test_target_box(void **state)` |
| `test_target_top` | function | `tests/test_anchor.c:186` | `static void test_target_top(void **state)` |
| `unload` | function | `tests/test_anchor.c:24` | `static void unload(fixture *f)` |
| `main` | function | `tests/test_anti_fp.c:197` | `int main(void)` |
| `test_boolean_props` | function | `tests/test_anti_fp.c:74` | `static void test_boolean_props(void **state)` |
| `test_bucket_screen` | function | `tests/test_anti_fp.c:83` | `static void test_bucket_screen(void **state)` |
| `test_coarsen_time` | function | `tests/test_anti_fp.c:18` | `static void test_coarsen_time(void **state)` |
| `test_identity_is_fixed` | function | `tests/test_anti_fp.c:34` | `static void test_identity_is_fixed(void **state)` |
| `test_legacy_identity_fixed` | function | `tests/test_anti_fp.c:61` | `static void test_legacy_identity_fixed(void **state)` |
| `test_origin_key_deterministic` | function | `tests/test_anti_fp.c:146` | `static void test_origin_key_deterministic(void **state)` |
| `test_origin_key_empty_namespace` | function | `tests/test_anti_fp.c:171` | `static void test_origin_key_empty_namespace(void **state)` |
| `test_origin_key_per_session` | function | `tests/test_anti_fp.c:165` | `static void test_origin_key_per_session(void **state)` |
| `test_origin_key_per_site` | function | `tests/test_anti_fp.c:153` | `static void test_origin_key_per_site(void **state)` |
| `test_origin_key_unlinks_readback` | function | `tests/test_anti_fp.c:183` | `static void test_origin_key_unlinks_readback(void **state)` |
| `test_perturb_bounded_lsb` | function | `tests/test_anti_fp.c:111` | `static void test_perturb_bounded_lsb(void **state)` |
| `test_perturb_deterministic` | function | `tests/test_anti_fp.c:101` | `static void test_perturb_deterministic(void **state)` |
| `test_perturb_key_sensitive` | function | `tests/test_anti_fp.c:126` | `static void test_perturb_key_sensitive(void **state)` |
| `test_perturb_safe_edges` | function | `tests/test_anti_fp.c:136` | `static void test_perturb_safe_edges(void **state)` |
| `cx` | function | `tests/test_app_menu.c:11` | `static double cx(am_rect r)` |
| `cy` | function | `tests/test_app_menu.c:12` | `static double cy(am_rect r)` |
| `main` | function | `tests/test_app_menu.c:122` | `int main(void)` |
| `test_hit_matches_geometry` | function | `tests/test_app_menu.c:62` | `static void test_hit_matches_geometry(void **state)` |
| `test_keyboard_step_skips_separators` | function | `tests/test_app_menu.c:105` | `static void test_keyboard_step_skips_separators(void **state)` |
| `test_layout_right_aligned_and_stacked` | function | `tests/test_app_menu.c:37` | `static void test_layout_right_aligned_and_stacked(void **state)` |
| `test_model_is_firefox_like` | function | `tests/test_app_menu.c:14` | `static void test_model_is_firefox_like(void **state)` |
| `test_short_window_compresses_inside_panel` | function | `tests/test_app_menu.c:90` | `static void test_short_window_compresses_inside_panel(void **state)` |
| `dbl_eq` | function | `tests/test_block_flow.c:21` | `static int dbl_eq(double a, double b)` |
| `main` | function | `tests/test_block_flow.c:105` | `int main(void)` |
| `test_collapse_n_edges` | function | `tests/test_block_flow.c:84` | `static void test_collapse_n_edges(void **state)` |
| `test_collapse_n_matches_binary` | function | `tests/test_block_flow.c:70` | `static void test_collapse_n_matches_binary(void **state)` |
| `test_margins_adjoin` | function | `tests/test_block_flow.c:95` | `static void test_margins_adjoin(void **state)` |
| `test_non_finite_is_absent` | function | `tests/test_block_flow.c:59` | `static void test_non_finite_is_absent(void **state)` |
| `test_two_negative_take_the_most_negative` | function | `tests/test_block_flow.c:50` | `static void test_two_negative_take_the_most_negative(void **state)` |
| `test_two_positive_collapse_to_max` | function | `tests/test_block_flow.c:29` | `static void test_two_positive_collapse_to_max(void **state)` |
| `fill` | function | `tests/test_blur_cache.c:13` | `static void fill(unsigned char *p, int seed)` |
| `main` | function | `tests/test_blur_cache.c:83` | `int main(void)` |
| `test_budget` | function | `tests/test_blur_cache.c:42` | `static void test_budget(void **state)` |
| `test_hit_equals_fresh` | function | `tests/test_blur_cache.c:19` | `static void test_hit_equals_fresh(void **state)` |
| `test_refusals` | function | `tests/test_blur_cache.c:64` | `static void test_refusals(void **state)` |
| `expect` | function | `tests/test_bookmark_io.c:15` | `static void expect(const bm_tree *t, const char *want)` |
| `lz` | function | `tests/test_bookmark_io.c:90` | `static size_t lz(const char *text, unsigned char *out)` |
| `main` | function | `tests/test_bookmark_io.c:188` | `int main(void)` |
| `read_ok` | function | `tests/test_bookmark_io.c:23` | `static bm_tree *read_ok(const char *text, bio_format f, size_t skipped)` |
| `test_chromium` | function | `tests/test_bookmark_io.c:137` | `static void test_chromium(void **s)` |
| `test_deep_html_keeps_links` | function | `tests/test_bookmark_io.c:167` | `static void test_deep_html_keeps_links(void **s)` |
| `test_export_reads_back` | function | `tests/test_bookmark_io.c:52` | `static void test_export_reads_back(void **s)` |
| `test_firefox_json` | function | `tests/test_bookmark_io.c:82` | `static void test_firefox_json(void **s)` |
| `test_firefox_jsonlz4` | function | `tests/test_bookmark_io.c:103` | `static void test_firefox_jsonlz4(void **s)` |
| `test_lz4_match_overlaps` | function | `tests/test_bookmark_io.c:124` | `static void test_lz4_match_overlaps(void **s)` |
| `test_netscape` | function | `tests/test_bookmark_io.c:44` | `static void test_netscape(void **s)` |
| `test_refuses_the_rest` | function | `tests/test_bookmark_io.c:154` | `static void test_refuses_the_rest(void **s)` |
| `bkp_star_build` | function | `tests/test_bookmark_page.c:155` | `bkp_star_build(&ss, (stp_rect)` |
| `build` | function | `tests/test_bookmark_page.c:32` | `static void build(const bkp_state *s, double w, double scroll)` |
| `item` | function | `tests/test_bookmark_page.c:19` | `static const stp_item *item(int act, bm_id arg)` |
| `main` | function | `tests/test_bookmark_page.c:163` | `int main(void)` |
| `sample` | function | `tests/test_bookmark_page.c:24` | `static bm_tree *sample(bm_id *f, bm_id *a, bm_id *b)` |
| `seven` | function | `tests/test_bookmark_page.c:15` | `static double seven(void *ctx, const char *s, size_t n, stp_font f)` |
| `test_edit_move_import` | function | `tests/test_bookmark_page.c:55` | `static void test_edit_move_import(void **s)` |
| `test_folder_and_rows` | function | `tests/test_bookmark_page.c:34` | `static void test_folder_and_rows(void **s)` |
| `test_history_and_search` | function | `tests/test_bookmark_page.c:95` | `static void test_history_and_search(void **s)` |
| `test_hostile_sizes` | function | `tests/test_bookmark_page.c:143` | `static void test_hostile_sizes(void **s)` |
| `test_only_visible_rows` | function | `tests/test_bookmark_page.c:79` | `static void test_only_visible_rows(void **s)` |
| `test_star_panel` | function | `tests/test_bookmark_page.c:113` | `static void test_star_panel(void **s)` |
| `add` | function | `tests/test_bookmarks.c:15` | `static bm_id add(bm_tree *t, bm_id in, const char *title, const char *url)` |
| `list` | function | `tests/test_bookmarks.c:22` | `static const char *list(const bm_tree *t, bm_id folder)` |
| `main` | function | `tests/test_bookmarks.c:259` | `int main(void)` |
| `test_clone_is_apart` | function | `tests/test_bookmarks.c:229` | `static void test_clone_is_apart(void **s)` |
| `test_codec_hostile` | function | `tests/test_bookmarks.c:244` | `static void test_codec_hostile(void **s)` |
| `test_codec_round_trip` | function | `tests/test_bookmarks.c:203` | `static void test_codec_round_trip(void **s)` |
| `test_depth_is_bounded` | function | `tests/test_bookmarks.c:89` | `static void test_depth_is_bounded(void **s)` |
| `test_full` | function | `tests/test_bookmarks.c:191` | `static void test_full(void **s)` |
| `test_index_follows_edits` | function | `tests/test_bookmarks.c:124` | `static void test_index_follows_edits(void **s)` |
| `test_merge_is_all_or_nothing` | function | `tests/test_bookmarks.c:177` | `static void test_merge_is_all_or_nothing(void **s)` |
| `test_merge_twice_changes_nothing` | function | `tests/test_bookmarks.c:155` | `static void test_merge_twice_changes_nothing(void **s)` |
| `test_move_and_order` | function | `tests/test_bookmarks.c:68` | `static void test_move_and_order(void **s)` |
| `test_only_web_and_file_addresses` | function | `tests/test_bookmarks.c:36` | `static void test_only_web_and_file_addresses(void **s)` |
| `test_remove_subtree_and_reuse` | function | `tests/test_bookmarks.c:101` | `static void test_remove_subtree_and_reuse(void **s)` |
| `test_sort_and_search` | function | `tests/test_bookmarks.c:137` | `static void test_sort_and_search(void **s)` |
| `test_title_is_cleaned` | function | `tests/test_bookmarks.c:54` | `static void test_title_is_cleaned(void **s)` |
| `cell` | function | `tests/test_border_collapse.c:14` | `static bcl_cell cell(int r, int c, int rs, int cs, bcl_side s)` |
| `line` | function | `tests/test_border_collapse.c:12` | `static bcl_side line(int w, int style, int color)` |
| `main` | function | `tests/test_border_collapse.c:89` | `int main(void)` |
| `test_other_styles_stay_whole` | function | `tests/test_border_collapse.c:69` | `static void test_other_styles_stay_whole(void **st)` |
| `test_refuses` | function | `tests/test_border_collapse.c:78` | `static void test_refuses(void **st)` |
| `test_row_border_and_hidden` | function | `tests/test_border_collapse.c:55` | `static void test_row_border_and_hidden(void **st)` |
| `test_shared_once` | function | `tests/test_border_collapse.c:29` | `static void test_shared_once(void **st)` |
| `test_table_frame` | function | `tests/test_border_collapse.c:43` | `static void test_table_frame(void **st)` |
| `test_winner` | function | `tests/test_border_collapse.c:18` | `static void test_winner(void **st)` |
| `main` | function | `tests/test_box_blur.c:181` | `int main(void)` |
| `mass` | function | `tests/test_box_blur.c:11` | `static long mass(const unsigned char *b, int n)` |
| `put_px` | function | `tests/test_box_blur.c:80` | `static void put_px(unsigned char *d, int stride, int x, int y, unsigned char a)` |
| `ref_blur` | function | `tests/test_box_blur.c:147` | `static void ref_blur(unsigned char *buf, int w, int h, int stride, double sigma)` |
| `ref_line` | function | `tests/test_box_blur.c:134` | `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `rng_next` | function | `tests/test_box_blur.c:159` | `static unsigned rng_next(unsigned *s)` |
| `test_blur_matches_reference_byte_for_byte` | function | `tests/test_box_blur.c:161` | `static void test_blur_matches_reference_byte_for_byte(void **state)` |
| `test_box_sizes` | function | `tests/test_box_blur.c:17` | `static void test_box_sizes(void **state)` |
| `test_impulse_conserves_mass_and_is_symmetric` | function | `tests/test_box_blur.c:34` | `static void test_impulse_conserves_mass_and_is_symmetric(void **state)` |
| `test_ink_rect_covers_every_pixel_the_blur_can_touch` | function | `tests/test_box_blur.c:112` | `static void test_ink_rect_covers_every_pixel_the_blur_can_touch(void **state)` |
| `test_ink_rect_empty_surface_has_no_ink` | function | `tests/test_box_blur.c:85` | `static void test_ink_rect_empty_surface_has_no_ink(void **state)` |
| `test_ink_rect_grows_by_the_blur_reach_and_clamps` | function | `tests/test_box_blur.c:93` | `static void test_ink_rect_grows_by_the_blur_reach_and_clamps(void **state)` |
| `test_invalid_arguments` | function | `tests/test_box_blur.c:69` | `static void test_invalid_arguments(void **state)` |
| `test_uniform_interior_unchanged` | function | `tests/test_box_blur.c:58` | `static void test_uniform_interior_unchanged(void **state)` |
| `test_zero_sigma_is_identity` | function | `tests/test_box_blur.c:50` | `static void test_zero_sigma_is_identity(void **state)` |
| `PICK` | macro | `tests/test_box_hit.c:95` | `#define PICK(level, x, y)` |
| `main` | function | `tests/test_box_hit.c:104` | `int main(void)` |
| `test_degenerate_skipped` | function | `tests/test_box_hit.c:50` | `static void test_degenerate_skipped(void **state)` |
| `test_descendant_beats_smaller_ancestor` | function | `tests/test_box_hit.c:68` | `static void test_descendant_beats_smaller_ancestor(void **state)` |
| `test_half_open_edges` | function | `tests/test_box_hit.c:28` | `static void test_half_open_edges(void **state)` |
| `test_innermost_wins` | function | `tests/test_box_hit.c:14` | `static void test_innermost_wins(void **state)` |
| `test_painted_last_wins` | function | `tests/test_box_hit.c:85` | `static void test_painted_last_wins(void **state)` |
| `test_ties_layer_then_order` | function | `tests/test_box_hit.c:37` | `static void test_ties_layer_then_order(void **state)` |
| `assert_edges` | function | `tests/test_box_style.c:28` | `static void assert_edges(bx_edges e, double t, double r, double b, double l)` |
| `dbl_eq` | function | `tests/test_box_style.c:23` | `static int dbl_eq(double a, double b)` |
| `main` | function | `tests/test_box_style.c:748` | `int main(void)` |
| `percentage` | function | `tests/test_box_style.c:549` | `* percentage (a plain `width:50%` leaves the px half UNSET, a plain `width:300px`  * leaves the p...` |
| `test_background_auto_of_a_ratio` | function | `tests/test_box_style.c:733` | `static void test_background_auto_of_a_ratio(void **state)` |
| `test_block_ua_box_heading_level_wins` | function | `tests/test_box_style.c:206` | `static void test_block_ua_box_heading_level_wins(void **state)` |
| `test_block_ua_box_is_content_independent` | function | `tests/test_box_style.c:195` | `static void test_block_ua_box_is_content_independent(void **state)` |
| `test_block_ua_box_is_total` | function | `tests/test_box_style.c:228` | `static void test_block_ua_box_is_total(void **state)` |
| `test_block_ua_box_list_item_wins_over_ancestor` | function | `tests/test_box_style.c:219` | `static void test_block_ua_box_list_item_wins_over_ancestor(void **state)` |
| `test_blockquote` | function | `tests/test_box_style.c:77` | `static void test_blockquote(void **state)` |
| `test_body_has_no_margin` | function | `tests/test_box_style.c:35` | `static void test_body_has_no_margin(void **state)` |
| `test_border_box_height` | function | `tests/test_box_style.c:481` | `static void test_border_box_height(void **state)` |
| `test_border_span` | function | `tests/test_box_style.c:652` | `static void test_border_span(void **state)` |
| `test_case_insensitive` | function | `tests/test_box_style.c:111` | `static void test_case_insensitive(void **state)` |
| `test_content_clipped` | function | `tests/test_box_style.c:499` | `static void test_content_clipped(void **state)` |
| `test_definite_content_h` | function | `tests/test_box_style.c:694` | `static void test_definite_content_h(void **state)` |
| `test_display_name` | function | `tests/test_box_style.c:375` | `static void test_display_name(void **state)` |
| `test_display_none_for_non_rendered` | function | `tests/test_box_style.c:102` | `static void test_display_none_for_non_rendered(void **state)` |
| `test_div_is_block` | function | `tests/test_box_style.c:134` | `static void test_div_is_block(void **state)` |
| `test_flex_max_clamp` | function | `tests/test_box_style.c:617` | `static void test_flex_max_clamp(void **state)` |
| `test_flex_min_clamp` | function | `tests/test_box_style.c:665` | `static void test_flex_min_clamp(void **state)` |
| `test_heading_ladder` | function | `tests/test_box_style.c:50` | `static void test_heading_ladder(void **state)` |
| `test_hr` | function | `tests/test_box_style.c:84` | `static void test_hr(void **state)` |
| `test_inline_and_inline_block` | function | `tests/test_box_style.c:91` | `static void test_inline_and_inline_block(void **state)` |
| `test_line_height_px` | function | `tests/test_box_style.c:707` | `static void test_line_height_px(void **state)` |
| `test_lists` | function | `tests/test_box_style.c:66` | `static void test_lists(void **state)` |
| `test_paragraph` | function | `tests/test_box_style.c:43` | `static void test_paragraph(void **state)` |
| `test_parse_display_case_and_trim` | function | `tests/test_box_style.c:348` | `static void test_parse_display_case_and_trim(void **state)` |
| `test_parse_display_errors` | function | `tests/test_box_style.c:357` | `static void test_parse_display_errors(void **state)` |
| `test_parse_display_inline_aliases` | function | `tests/test_box_style.c:339` | `static void test_parse_display_inline_aliases(void **state)` |
| `test_parse_display_keywords` | function | `tests/test_box_style.c:320` | `static void test_parse_display_keywords(void **state)` |
| `test_pct_block_size` | function | `tests/test_box_style.c:678` | `static void test_pct_block_size(void **state)` |
| `test_place_centering` | function | `tests/test_box_style.c:408` | `static void test_place_centering(void **state)` |
| `test_place_declared_width_overflows` | function | `tests/test_box_style.c:633` | `static void test_place_declared_width_overflows(void **state)` |
| `test_place_failclosed_bounds` | function | `tests/test_box_style.c:432` | `static void test_place_failclosed_bounds(void **state)` |
| `test_place_insets` | function | `tests/test_box_style.c:420` | `static void test_place_insets(void **state)` |
| `test_place_max_width_caps` | function | `tests/test_box_style.c:397` | `static void test_place_max_width_caps(void **state)` |
| `test_place_no_box_is_identity` | function | `tests/test_box_style.c:390` | `static void test_place_no_box_is_identity(void **state)` |
| `test_rel_shift` | function | `tests/test_box_style.c:719` | `static void test_rel_shift(void **state)` |
| `test_table_role_from_tag` | function | `tests/test_box_style.c:243` | `static void test_table_role_from_tag(void **state)` |
| `test_table_role_is_total` | function | `tests/test_box_style.c:273` | `static void test_table_role_is_total(void **state)` |
| `test_ua_case_insensitive_and_trimmed` | function | `tests/test_box_style.c:283` | `static void test_ua_case_insensitive_and_trimmed(void **state)` |
| `test_ua_code_space_is_total` | function | `tests/test_box_style.c:309` | `static void test_ua_code_space_is_total(void **state)` |
| `test_ua_fails_closed` | function | `tests/test_box_style.c:291` | `static void test_ua_fails_closed(void **state)` |
| `test_ua_list_item_is_distinct_but_unspaced` | function | `tests/test_box_style.c:182` | `static void test_ua_list_item_is_distinct_but_unspaced(void **state)` |
| `test_ua_spaced_tags_round_trip` | function | `tests/test_box_style.c:162` | `static void test_ua_spaced_tags_round_trip(void **state)` |
| `test_ua_structural_wrappers_have_no_margin` | function | `tests/test_box_style.c:145` | `static void test_ua_structural_wrappers_have_no_margin(void **state)` |
| `test_unknown_and_null_are_neutral_inline` | function | `tests/test_box_style.c:119` | `static void test_unknown_and_null_are_neutral_inline(void **state)` |
| `test_width_cap2_is_min_of_two_values` | function | `tests/test_box_style.c:530` | `static void test_width_cap2_is_min_of_two_values(void **state)` |
| `test_width_cap_pct` | function | `tests/test_box_style.c:515` | `static void test_width_cap_pct(void **state)` |
| `width` | function | `tests/test_box_style.c:559` | `* a negative width (CSS Values 4 section 10.1: out-of-range calc() results are * clamped at used-value time). */...` |
| `UNSET4` | macro | `tests/test_box_tree.c:708` | `#define UNSET4` |
| `assert_rect` | function | `tests/test_box_tree.c:30` | `static void assert_rect(const bt_node *n, double x, double y, double w, double h)` |
| `card` | function | `tests/test_box_tree.c:847` | `* containing block climbs the unplaced card(1) → placed ancestor(0, x=100). */ assert_true(dbl_eq(out[2].x, 100));` |
| `dbox` | function | `tests/test_box_tree.c:1358` | `static pv_box_def dbox(int parent, int position, int z)` |
| `main` | function | `tests/test_box_tree.c:1698` | `int main(void)` |
| `naive_order` | function | `tests/test_box_tree.c:1666` | `static void naive_order(const pv_box_def *b, size_t n, size_t i, char *seen, size_t *rank, size_t...` |
| `pin_box` | function | `tests/test_box_tree.c:935` | `static pv_box_def pin_box(int parent, int position)` |
| `test_abs_auto_offset` | function | `tests/test_box_tree.c:139` | `static void test_abs_auto_offset(void **state)` |
| `test_abspos_resolves_against_placed_ancestor` | function | `tests/test_box_tree.c:822` | `static void test_abspos_resolves_against_placed_ancestor(void **state)` |
| `test_abspos_unplaced_without_anchor_falls_to_viewport` | function | `tests/test_box_tree.c:852` | `static void test_abspos_unplaced_without_anchor_falls_to_viewport(void **state)` |
| `test_block_stacking_with_collapse` | function | `tests/test_box_tree.c:64` | `static void test_block_stacking_with_collapse(void **state)` |
| `test_box_hidden_ancestor` | function | `tests/test_box_tree.c:884` | `static void test_box_hidden_ancestor(void **state)` |
| `test_box_hidden_fail_closed` | function | `tests/test_box_tree.c:900` | `static void test_box_hidden_fail_closed(void **state)` |
| `test_box_hidden_self` | function | `tests/test_box_tree.c:872` | `static void test_box_hidden_self(void **state)` |
| `test_child_of_negative_context_follows_it` | function | `tests/test_box_tree.c:1418` | `static void test_child_of_negative_context_follows_it(void **state)` |
| `test_children_cap` | function | `tests/test_box_tree.c:465` | `static void test_children_cap(void **state)` |
| `test_containing_block_is_padding_box` | function | `tests/test_box_tree.c:1160` | `static void test_containing_block_is_padding_box(void **state)` |
| `test_defer_faded` | function | `tests/test_box_tree.c:1500` | `static void test_defer_faded(void **state)` |
| `test_defer_fails_open` | function | `tests/test_box_tree.c:1651` | `static void test_defer_fails_open(void **state)` |
| `test_defer_inside_a_context` | function | `tests/test_box_tree.c:1607` | `static void test_defer_inside_a_context(void **state)` |
| `test_defer_nested_higher_z_keeps_own_turn` | function | `tests/test_box_tree.c:1582` | `static void test_defer_nested_higher_z_keeps_own_turn(void **state)` |
| `test_defer_outermost_root_and_negative_z` | function | `tests/test_box_tree.c:1558` | `static void test_defer_outermost_root_and_negative_z(void **state)` |
| `test_defer_relative_after_abs` | function | `tests/test_box_tree.c:1482` | `static void test_defer_relative_after_abs(void **state)` |
| `test_defer_relative_before_abs_is_not_deferred` | function | `tests/test_box_tree.c:1531` | `static void test_defer_relative_before_abs_is_not_deferred(void **state)` |
| `test_defer_respects_z_order` | function | `tests/test_box_tree.c:1543` | `static void test_defer_respects_z_order(void **state)` |
| `test_defer_sticky_alone` | function | `tests/test_box_tree.c:1519` | `static void test_defer_sticky_alone(void **state)` |
| `test_defer_uses_tree_order_not_index` | function | `tests/test_box_tree.c:1635` | `static void test_defer_uses_tree_order_not_index(void **state)` |
| `test_defers_above_a_later_lower_box` | function | `tests/test_box_tree.c:1444` | `static void test_defers_above_a_later_lower_box(void **state)` |
| `test_depth_cap` | function | `tests/test_box_tree.c:475` | `static void test_depth_cap(void **state)` |
| `test_display_none_skipped` | function | `tests/test_box_tree.c:430` | `static void test_display_none_skipped(void **state)` |
| `test_fixed_pinned_absolute_is_not` | function | `tests/test_box_tree.c:956` | `static void test_fixed_pinned_absolute_is_not(void **state)` |
| `test_fixed_pinned_captured_by_transform_or_filter` | function | `tests/test_box_tree.c:966` | `static void test_fixed_pinned_captured_by_transform_or_filter(void **state)` |
| `test_fixed_pinned_fails_open` | function | `tests/test_box_tree.c:991` | `static void test_fixed_pinned_fails_open(void **state)` |
| `test_fixed_pinned_self_and_subtree` | function | `tests/test_box_tree.c:945` | `static void test_fixed_pinned_self_and_subtree(void **state)` |
| `test_flex_align_content` | function | `tests/test_box_tree.c:1225` | `static void test_flex_align_content(void **state)` |
| `test_flex_auto_margin_pushes_item` | function | `tests/test_box_tree.c:97` | `static void test_flex_auto_margin_pushes_item(void **state)` |
| `test_flex_cross_auto_margins` | function | `tests/test_box_tree.c:149` | `static void test_flex_cross_auto_margins(void **state)` |
| `test_flex_cross_axis_align` | function | `tests/test_box_tree.c:290` | `static void test_flex_cross_axis_align(void **state)` |
| `test_flex_gap_and_justify_center` | function | `tests/test_box_tree.c:165` | `static void test_flex_gap_and_justify_center(void **state)` |
| `test_flex_negative_gap` | function | `tests/test_box_tree.c:455` | `static void test_flex_negative_gap(void **state)` |
| `test_flex_nowrap_default_single_line_unchanged` | function | `tests/test_box_tree.c:203` | `static void test_flex_nowrap_default_single_line_unchanged(void **state)` |
| `test_flex_row_grow` | function | `tests/test_box_tree.c:77` | `static void test_flex_row_grow(void **state)` |
| `test_flex_row_reverse` | function | `tests/test_box_tree.c:246` | `static void test_flex_row_reverse(void **state)` |

Next: [SYMBOLS_p32.md](SYMBOLS_p32.md)
