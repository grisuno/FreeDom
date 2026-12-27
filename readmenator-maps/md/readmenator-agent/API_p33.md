# API (page 33 of 33)
Previous: [API_p32.md](API_p32.md)

## src/webext_store.c
Depends on: `include/ext_api.h`, `include/header_ops.h`, `include/json_lite.h`, `include/req_meta.h`, `include/url.h`, `include/webext.h`, `include/webext_store.h`, `include/zip_read.h`
- `read_beneath` (function) `src/webext_store.c:80` `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)` -- Opens rel (a wx_path_ok path) beneath dirfd without following any symlink, and reads it * whole when it is a regular...
- `src_read` (function) `src/webext_store.c:125` `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)`
- `files_free` (function) `src/webext_store.c:134` `static void files_free(wxs_file *f, size_t n)`
- `entries_free` (function) `src/webext_store.c:142` `static void entries_free(wxs_entry *en, const wx_manifest *m)`
- `dyn_free` (function) `src/webext_store.c:150` `static void dyn_free(wxs_dyn *d)`
- `ext_free` (function) `src/webext_store.c:158` `static void ext_free(wxs_ext *x)`
- `read_list` (function) `src/webext_store.c:175` `static wxs_file *read_list(const wxs_src *src, const wx_list *l, uint32_t code)` -- free(x->war); free(x->war_body); free(x->net_on); free(x->net_rules); files_free(x->bg, x->m.bg_scripts.n)...
- `messages_of` (function) `src/webext_store.c:188` `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)` -- /* code: bit i set when entry i is the text itself (wx_cscripts_parse). static wxs_file *read_list(const wxs_src...
- `package_suffix` (function) `src/webext_store.c:205` `static const char *package_suffix(const char *name)`
- `src_close` (function) `src/webext_store.c:242` `static void src_close(wxs_src *src, char *pkg)`
- `net_build` (function) `src/webext_store.c:250` `static dnr_engine *net_build(const wxs_store *s, int verbose)` -- A new engine from every extension's enabled rulesets and run-time rules (spec/dnr.md 1b), * read again from its package.
- `war_extend` (function) `src/webext_store.c:274` `static void war_extend(wxs_store *s, const dnr_engine *e)` -- The files the engine's redirects name, read from each package and appended to its table. * Only this (the writer)...
- `net_start` (function) `src/webext_store.c:299` `static void net_start(wxs_store *s)` -- char *b = src_read(&x->src, paths[k], WX_MAX_FILE_BYTES, &n); char *p = b ? strdup(paths[k]) : NULL; if (p == NULL)...
- `load_one` (function) `src/webext_store.c:304` `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)`
- `name_cmp` (function) `src/webext_store.c:383` `static int name_cmp(const void *a, const void *b)`
- `load_into` (function) `src/webext_store.c:385` `static void load_into(wxs_store *s, const char *root)`
- `wxs_is_disabled` (function) `src/webext_store.c:407` `int wxs_is_disabled(const char *name)`
- `store_new` (function) `src/webext_store.c:412` `static wxs_store *store_new(void)`
- `wxs_load_root` (function) `src/webext_store.c:426` `wxs_store *wxs_load_root(const char *root)`
- `wxs_load_dirs` (function) `src/webext_store.c:434` `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)`
- `wxs_count` (function) `src/webext_store.c:447` `size_t wxs_count(const wxs_store *s)`
- `wxs_id` (function) `src/webext_store.c:448` `const char *wxs_id(const wxs_store *s, size_t i)`
- `wxs_name` (function) `src/webext_store.c:449` `const char *wxs_name(const wxs_store *s, size_t i)`
- `wxs_bundle_for` (function) `src/webext_store.c:478` `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)`
- `wxs_styles` (function) `src/webext_store.c:502` `int wxs_styles(const wxs_store *s, const char *url, int is_frame)`
- `wxs_ext_applies` (function) `src/webext_store.c:513` `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)`
- `wxs_manifest_json` (function) `src/webext_store.c:525` `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_meta` (function) `src/webext_store.c:532` `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_set_dynamic` (function) `src/webext_store.c:539` `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)`
- `dnr_type_of` (function) `src/webext_store.c:566` `static dnr_type dnr_type_of(int dest)`
- `ext_may` (function) `src/webext_store.c:585` `static int ext_may(void *ctx, int ext)` -- case RQM_SCRIPT: case RQM_MODULE: case RQM_WORKER: return DNR_T_SCRIPT; case RQM_IMAGE:    return DNR_T_IMAGE; case...
- `wxs_net_route` (function) `src/webext_store.c:591` `dnr_result wxs_net_route(const wxs_store *s, const char *url, const char *initiator, int dest, co...`
- `wxs_net_decide` (function) `src/webext_store.c:604` `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...`
- `header_block` (function) `src/webext_store.c:608` `static size_t header_block(const wxs_hdr_ask *a, const char *url, const char *method, int respons...`
- `wxs_request_headers` (function) `src/webext_store.c:620` `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...`
- `wxs_response_headers` (function) `src/webext_store.c:625` `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char ...`
- `wxs_redirect_body` (function) `src/webext_store.c:632` `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)`
- `wxs_mime_of` (function) `src/webext_store.c:645` `const char *wxs_mime_of(const char *path)`
- `wxs_net_rule_count` (function) `src/webext_store.c:661` `size_t wxs_net_rule_count(const wxs_store *s)`
- `wxs_set_net` (function) `src/webext_store.c:670` `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,
              ...`
- `wxs_free` (function) `src/webext_store.c:716` `void wxs_free(wxs_store *s)`
- `wxs_ext_id` (function) `src/webext_store.c:728` `const char *wxs_ext_id(const wxs_store *s, size_t ext)`
- `wxs_read` (function) `src/webext_store.c:732` `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)`
- `wxs_bg_bundle` (function) `src/webext_store.c:741` `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_ext_index` (function) `src/webext_store.c:758` `size_t wxs_ext_index(const wxs_store *s, const char *id)`
- `wxs_has_action` (function) `src/webext_store.c:765` `int wxs_has_action(const wxs_store *s, size_t ext)`
- `wxs_popup` (function) `src/webext_store.c:769` `const char *wxs_popup(const wxs_store *s, size_t ext)`
- `wxs_options` (function) `src/webext_store.c:773` `const char *wxs_options(const wxs_store *s, size_t ext)`
- `wxs_page_bundle` (function) `src/webext_store.c:777` `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len)`
- `wxs_page_read` (function) `src/webext_store.c:795` `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const...`
- `wxs_bg_path` (function) `src/webext_store.c:813` `const char *wxs_bg_path(const wxs_store *s, size_t ext)`
- `wxs_bg_doc` (function) `src/webext_store.c:818` `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)`
- `wxs_apply_api` (function) `src/webext_store.c:852` `int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)`
- `wxs_host_allowed` (function) `src/webext_store.c:872` `int wxs_host_allowed(const wxs_store *s, size_t ext, const char *url)`

## src/webfont.c
Depends on: `include/data_url.h`, `include/webfont.h`
- `candidates` (function) `src/webfont.c:7` `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);`
- `is_ws` (function) `src/webfont.c:20` `static int is_ws(char c)`
- `lower_ch` (function) `src/webfont.c:24` `static int lower_ch(char c)`
- `ci_eq_span` (function) `src/webfont.c:29` `static int ci_eq_span(const char *s, size_t n, const char *kw)` -- #include <ctype.h> #include <stdint.h> #include <stdlib.h> #include <string.h> static int is_ws(char c) { return c...
- `wf_list_free` (function) `src/webfont.c:50` `void wf_list_free(wf_list *l)`
- `wf_ref_move` (function) `src/webfont.c:65` `void wf_ref_move(wf_ref *dst, wf_ref *src)`
- `wf_supported_format` (function) `src/webfont.c:75` `int wf_supported_format(const char *fmt)`
- `emit_slot` (function) `src/webfont.c:87` `static wf_ref *emit_slot(wf_list *out)` -- The base token: `woff2-variations` and `woff2 supports variations` (which the * scanner may have truncated) name the...
- `emit_family_format` (function) `src/webfont.c:102` `static void emit_family_format(wf_ref *r, const char *family, const char *format)`
- `span_is_data` (function) `src/webfont.c:118` `static int span_is_data(const char *span, size_t slen)` -- if (fl >= WF_FAMILY_MAX) fl = WF_FAMILY_MAX - 1; memcpy(r->family, family, fl); r->family[fl] = '\0'; if (format !=...
- `emit` (function) `src/webfont.c:130` `static void emit(wf_list *out, const char *family,
                 const char *url, size_t ulen,...` -- /* True when span[0,slen) is a data: URL (case-insensitive scheme). static int span_is_data(const char *span, size_t...
- `emit_data` (function) `src/webfont.c:147` `static void emit_data(wf_list *out, const char *family,
                      const char *span, s...` -- Appends one data: ref, decoding the bytes NOW (a data: URL never fits url[]; * the bytes ride the ref instead).
- `range_hex` (function) `src/webfont.c:182` `static size_t range_hex(const char *s, size_t n, unsigned long *lo, unsigned long *hi)` -- free(bytes); return; } emit_family_format(r, family, format); r->url[0] = '\0'; r->bold = bold ?
- `range_covers` (function) `src/webfont.c:200` `static int range_covers(const char *s, size_t n, unsigned long cp)` -- Whether a unicode-range value (CSS Fonts 4 4.5) holds cp.
- `has_face` (function) `src/webfont.c:220` `static int has_face(const wf_list *l, const char *family, int bold, int italic)`
- `scan_face_block` (function) `src/webfont.c:231` `static void scan_face_block(const char *s, size_t bstart, size_t bend,
                          ...` -- Parses one @font-face {...} body (bstart..bend, braces excluded) into the block's family/weight/style, then emits...
- `lower_ch` (function) `src/webfont.c:370` `&& lower_ch(s[k]) == 's' && k + 3 < bend
                && lower_ch(s[k + 1]) == 'r' && lower_ch...`
- `wf_declares_face` (function) `src/webfont.c:486` `int wf_declares_face(const char *css, size_t len)`
- `next_face` (function) `src/webfont.c:500` `static int next_face(const char *css, size_t len, size_t *i, size_t *at, size_t *open, size_t *end)` -- The next @font-face block of css at or after *i: *at is its '@', *open its '{' and *end one past its * '}'.
- `wf_scan` (function) `src/webfont.c:544` `int wf_scan(const char *css, size_t len, wf_list *out)`
- `wf_weights_used` (function) `src/webfont.c:562` `unsigned wf_weights_used(const char *css, size_t len)`
- `wf_only_faces` (function) `src/webfont.c:596` `char *wf_only_faces(const char *css, size_t len, size_t *out_len)`
- `block_hash` (function) `src/webfont.c:613` `static unsigned long long block_hash(const char *s, size_t n)`
- `wf_new_faces` (function) `src/webfont.c:619` `size_t wf_new_faces(const char *css, size_t len, wf_seen *seen, char **out)`

## src/webfont_load.c
Depends on: `include/data_url.h`, `include/req_meta.h`, `include/text_shape.h`, `include/url.h`, `include/webfont.h`, `include/webfont_load.h`
- `font_magic` (function) `src/webfont_load.c:22` `static int font_magic(const char *b, size_t n)` -- A font by its first bytes.
- `key_find` (function) `src/webfont_load.c:55` `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)`
- `ref` (function) `src/webfont_load.c:163` `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);`
- `process_refs` (function) `src/webfont_load.c:171` `static void process_refs(wf_cursor *cur, const wf_ref *refs, size_t nrefs, const char *base_url)` -- The registry keeps one face per family, weight and slant: the one that holds the letters wins over a script or...
- `scan_inline` (function) `src/webfont_load.c:185` `static void scan_inline(const char *html, size_t len, const char *page_url,
                     ...` -- Finds inline <style>...</style> bodies in html (case-insensitive tags) and processes each sheet's refs against the...
- `document_pass` (function) `src/webfont_load.c:236` `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,
                   ...`
- `wf_load_document` (function) `src/webfont_load.c:274` `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
                     co...`
- `wf_prefetch_document` (function) `src/webfont_load.c:280` `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,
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
- `now_ms` (function) `src/xfer_loop.c:53` `static int64_t now_ms(void)`
- `site_of` (function) `src/xfer_loop.c:60` `static xl_site *site_of(const char *name)` -- CURLM          *m; size_t          jobs; int64_t         used_ms; struct xl_site *next; } xl_site; static xl_site...
- `drop_idle` (function) `src/xfer_loop.c:85` `static void drop_idle(void)` -- free(s->name); free(s); return NULL; } curl_multi_setopt(s->m, CURLMOPT_PIPELINING, (long)CURLPIPE_MULTIPLEX)...
- `finish` (function) `src/xfer_loop.c:98` `static void finish(xl_job *j, CURLcode rc)`
- `admit_queued` (function) `src/xfer_loop.c:106` `static void admit_queued(void)`
- `collect_finished` (function) `src/xfer_loop.c:121` `static void collect_finished(xl_site *s)`
- `fds_reserve` (function) `src/xfer_loop.c:139` `static int fds_reserve(size_t n)`
- `wait_for_work` (function) `src/xfer_loop.c:150` `static void wait_for_work(void)` -- static struct pollfd *xl_fds;         /* the network thread's: [0] is xl_wake static size_t         xl_fds_cap...
- `loop_main` (function) `src/xfer_loop.c:180` `static void *loop_main(void *arg)`
- `start_loop` (function) `src/xfer_loop.c:195` `static void start_loop(void)`
- `xl_run` (function) `src/xfer_loop.c:211` `CURLcode xl_run(CURL *h, const char *site)`
- `xl_forget` (function) `src/xfer_loop.c:230` `void xl_forget(void)`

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

## tools/apigaps.py
- `firefox` (function) `tools/apigaps.py:20` `def firefox(url)`
- `freedom` (function) `tools/apigaps.py:26` `def freedom(url)`
- `main` (function) `tools/apigaps.py:36` `def main()`

## tools/cert_logs.py
- `c_bytes` (function) `tools/cert_logs.py:6` `def c_bytes(raw, pad)`
- `logs` (function) `tools/cert_logs.py:11` `def logs(text)`
- `roots` (function) `tools/cert_logs.py:30` `def roots(folder)`
- `main` (function) `tools/cert_logs.py:42` `def main()`

## tools/changelog.py
- `git` (function) `tools/changelog.py:14` `def git()`
- `section` (function) `tools/changelog.py:18` `def section(name, date, old, new)`
- `version` (function) `tools/changelog.py:33` `def version(row)`
- `main` (function) `tools/changelog.py:37` `def main()`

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

## tools/fflive.py
- `main` (function) `tools/fflive.py:23` `def main()`

## tools/ffq.py
- `main` (function) `tools/ffq.py:22` `def main()`

## tools/ffshot.py
- `main` (function) `tools/ffshot.py:24` `def main()`

## tools/fftime.py
- `main` (function) `tools/fftime.py:38` `def main()`

## tools/gconsole.py
- `key` (function) `tools/gconsole.py:22` `def key(line)` -- The words of a message without what changes between two loads (numbers, addresses, quotes).
- `freedom` (function) `tools/gconsole.py:28` `def freedom(url, wait, shot, tmp, binary)`
- `firefox` (function) `tools/gconsole.py:43` `def firefox(url, wait)`
- `main` (function) `tools/gconsole.py:49` `def main()`

## tools/gen_psl.c
- `vec_push` (function) `tools/gen_psl.c:27` `static void vec_push(vec *v, const char *s)`
- `cmp_str` (function) `tools/gen_psl.c:38` `static int cmp_str(const void *a, const void *b)`
- `sort_unique` (function) `tools/gen_psl.c:43` `static void sort_unique(vec *v)` -- v->cap = v->cap ? v->cap * 2 : 1024; v->items = (char **)realloc(v->items, v->cap * sizeof *v->items); if (v->items...
- `ascii_lower` (function) `tools/gen_psl.c:55` `static void ascii_lower(char *s)` -- /* Sorts then drops adjacent duplicates in place. static void sort_unique(vec *v) { qsort(v->items, v->len, sizeof...
- `emit` (function) `tools/gen_psl.c:61` `static void emit(const char *name, vec *v)`
- `main` (function) `tools/gen_psl.c:67` `int main(int argc, char **argv)`

## tools/gen_shims.c
- `main` (function) `tools/gen_shims.c:10` `int main(int argc, char **argv)`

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
- `main` (function) `tools/guishot.py:94` `def main()`

## tools/guistall.py
Depends on: `tools/guitime.py`
- `phases_of` (function) `tools/guistall.py:37` `def phases_of(lines)`
- `drive` (function) `tools/guistall.py:49` `def drive(xenv)`
- `xdo` (function) `tools/guistall.py:50` `def xdo()`
- `one_page` (function) `tools/guistall.py:66` `def one_page(a, url, env, tmp)`
- `main` (function) `tools/guistall.py:95` `def main()`

## tools/guitime.py
Imported by: `tools/guiscroll.py`, `tools/guishot.py`, `tools/guistall.py`, `tools/hitparity.py`
- `start_display` (function) `tools/guitime.py:34` `def start_display(workdir)` -- Starts Xvfb and a nested weston; returns (env, processes) or None when unavailable.
- `one_run` (function) `tools/guitime.py:67` `def one_run(binary, page, env, hosts_dir, tmp)`
- `main` (function) `tools/guitime.py:96` `def main()`

## tools/hitparity.py
Depends on: `tools/guitime.py`
- `with_probe` (function) `tools/hitparity.py:45` `def with_probe(page, tmp)`
- `in_freedom` (function) `tools/hitparity.py:54` `def in_freedom(binary, page, env, hosts, tmp)`
- `firefox` (function) `tools/hitparity.py:90` `def firefox()`
- `in_firefox` (function) `tools/hitparity.py:105` `def in_firefox(drv, page, got)`
- `score` (function) `tools/hitparity.py:117` `def score(kind, page, mine, theirs, verbose)`
- `main` (function) `tools/hitparity.py:125` `def main()`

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

## tools/parity_report.py
- `load` (function) `tools/parity_report.py:16` `def load(path)`
- `accepted` (function) `tools/parity_report.py:24` `def accepted()` -- Pages whose distance grew because they became more correct: name, the score accepted, why.
- `gate` (function) `tools/parity_report.py:37` `def gate(base_path, now_path)`
- `publish` (function) `tools/parity_report.py:51` `def publish(now_path, out_path, version)`
- `main` (function) `tools/parity_report.py:74` `def main()`

## tools/pngdiff.c
- `pd_reader_close` (function) `tools/pngdiff.c:79` `static void pd_reader_close(pd_reader *r)`
- `pd_reader_open` (function) `tools/pngdiff.c:88` `static int pd_reader_open(pd_reader *r, const char *path)` -- Opens `path` and normalises whatever colour type it carries into 8-bit RGB, so * the two passes below can assume...
- `png_set_background` (function) `tools/pngdiff.c:116` `png_set_background(r->png, &(png_color_16)` -- Compose against white rather than dropping alpha: a transparent region of a screenshot is what the viewer would see...
- `pd_lum` (function) `tools/pngdiff.c:141` `static double pd_lum(const png_byte *p)`
- `pd_rows` (function) `tools/pngdiff.c:147` `static uint32_t pd_rows(const pd_reader *r, uint32_t limit)` -- The rows of an image that are page: a screenshot of a page shorter than the window goes on in blank * down to its...
- `pd_background` (function) `tools/pngdiff.c:153` `static int pd_background(const char *path, uint32_t limit, double *out_bg)` -- Pass 1: the modal luminance IS the page background.
- `pd_profile_of` (function) `tools/pngdiff.c:181` `static int pd_profile_of(const char *path, uint32_t limit, pd_profile *out)` -- int b = (int)(pd_lum(&r.row[(size_t)x * 3u]) + 0.5); if (b < 0) b = 0; if (b > 255) b = 255; hist[b]++; } } int best...
- `pd_mae` (function) `tools/pngdiff.c:234` `static double pd_mae(const double *a, const double *b, size_t n)`
- `main` (function) `tools/pngdiff.c:240` `int main(int argc, char **argv)`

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

## tools/wirecheck.py
- `main` (function) `tools/wirecheck.py:14` `def main()`

