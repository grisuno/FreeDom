# Subsystem: src (page 18 of 18)
Previous: [KB_src_p17.md](KB_src_p17.md)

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
  - `wxs_store` (struct, line 68)
  - `ext_perm` (struct, line 579)
  - `dfd` (type_alias, line 33) `typedef struct wxs_src { int dfd;`
  - `m` (type_alias, line 37) `typedef struct wxs_ext { wx_manifest m;`
  - `m` (type_alias, line 62) `typedef struct wxs_dyn { wx_manifest m;`
  - `read_beneath` (function, line 79) `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)`
  - `src_read` (function, line 124) `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)`
  - `files_free` (function, line 133) `static void files_free(wxs_file *f, size_t n)`
  - `entries_free` (function, line 141) `static void entries_free(wxs_entry *en, const wx_manifest *m)`
  - `dyn_free` (function, line 149) `static void dyn_free(wxs_dyn *d)`
  - `ext_free` (function, line 156) `static void ext_free(wxs_ext *x)`
  - `read_list` (function, line 172) `static wxs_file *read_list(const wxs_src *src, const wx_list *l)`
  - `messages_of` (function, line 185) `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)`
  - `package_suffix` (function, line 202) `static const char *package_suffix(const char *name)`
  - `src_close` (function, line 239) `static void src_close(wxs_src *src, char *pkg)`
  - `net_build` (function, line 247) `static dnr_engine *net_build(const wxs_store *s, int verbose)`
  - `war_extend` (function, line 271) `static void war_extend(wxs_store *s, const dnr_engine *e)`
  - `net_start` (function, line 296) `static void net_start(wxs_store *s)`
  - `load_one` (function, line 301) `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)`
  - `name_cmp` (function, line 380) `static int name_cmp(const void *a, const void *b)`
  - `load_into` (function, line 382) `static void load_into(wxs_store *s, const char *root)`
  - `wxs_is_disabled` (function, line 404) `int wxs_is_disabled(const char *name)`
  - `store_new` (function, line 409) `static wxs_store *store_new(void)`
  - `wxs_load_root` (function, line 423) `wxs_store *wxs_load_root(const char *root)`
  - `wxs_load_dirs` (function, line 431) `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)`
  - `wxs_count` (function, line 444) `size_t wxs_count(const wxs_store *s)`
  - `wxs_id` (function, line 445) `const char *wxs_id(const wxs_store *s, size_t i)`
  - `wxs_name` (function, line 446) `const char *wxs_name(const wxs_store *s, size_t i)`
  - `wxs_bundle_for` (function, line 466) `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)`
  - `wxs_styles` (function, line 490) `int wxs_styles(const wxs_store *s, const char *url, int is_frame)`
  - `wxs_ext_applies` (function, line 501) `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)`
  - `wxs_manifest_json` (function, line 513) `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_meta` (function, line 520) `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_set_dynamic` (function, line 527) `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)`
  - `dnr_type_of` (function, line 563) `static dnr_type dnr_type_of(int dest)`
  - `ext_may` (function, line 582) `static int ext_may(void *ctx, int ext)`
  - `wxs_net_route` (function, line 588) `dnr_result wxs_net_route(const wxs_store *s, const char *url, const char *initiator, int dest, co...`
  - `wxs_net_decide` (function, line 601) `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...`
  - `header_block` (function, line 605) `static size_t header_block(const wxs_hdr_ask *a, const char *url, const char *method, int respons...`
  - `wxs_request_headers` (function, line 617) `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...`
  - `wxs_response_headers` (function, line 622) `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char ...`
  - `wxs_redirect_body` (function, line 629) `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)`
  - `wxs_mime_of` (function, line 642) `const char *wxs_mime_of(const char *path)`
  - `wxs_net_rule_count` (function, line 658) `size_t wxs_net_rule_count(const wxs_store *s)`
  - `wxs_set_net` (function, line 667) `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,
              ...`
  - `wxs_free` (function, line 713) `void wxs_free(wxs_store *s)`
  - `wxs_ext_id` (function, line 725) `const char *wxs_ext_id(const wxs_store *s, size_t ext)`
  - `wxs_read` (function, line 729) `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)`
  - `wxs_bg_bundle` (function, line 738) `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_ext_index` (function, line 755) `size_t wxs_ext_index(const wxs_store *s, const char *id)`
  - `wxs_has_action` (function, line 762) `int wxs_has_action(const wxs_store *s, size_t ext)`
  - `wxs_popup` (function, line 766) `const char *wxs_popup(const wxs_store *s, size_t ext)`
  - `wxs_options` (function, line 770) `const char *wxs_options(const wxs_store *s, size_t ext)`
  - `wxs_page_bundle` (function, line 774) `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len)`
  - `wxs_page_read` (function, line 792) `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const...`
  - `wxs_bg_path` (function, line 810) `const char *wxs_bg_path(const wxs_store *s, size_t ext)`
  - `wxs_bg_doc` (function, line 815) `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)`
  - `wxs_apply_api` (function, line 849) `int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)`
  - `wxs_host_allowed` (function, line 869) `int wxs_host_allowed(const wxs_store *s, size_t ext, const char *url)`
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
  - `wf_scan` (function, line 484) `int wf_scan(const char *css, size_t len, wf_list *out)`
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

