# Symbols (page 10 of 27)
Previous: [SYMBOLS_p9.md](SYMBOLS_p9.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `wx_buf_init` | function | `include/webext.h:115` | `void wx_buf_init(wx_buf *b);` |
| `wx_buf_mark` | function | `include/webext.h:123` | `size_t wx_buf_mark(const wx_buf *b, uint32_t *count);` |
| `wx_buf_rollback` | function | `include/webext.h:124` | `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);` |
| `wx_buf_take` | function | `include/webext.h:128` | `uint8_t *wx_buf_take(wx_buf *b, size_t *len);` |
| `wx_bundle_ext_mask` | function | `include/webext.h:141` | `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);` |
| `wx_cscript` | struct | `include/webext.h:47` | `` |
| `wx_cscript_applies` | function | `include/webext.h:99` | `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);` |
| `wx_ext_url` | function | `include/webext.h:84` | `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);` |
| `wx_glob` | function | `include/webext.h:95` | `int wx_glob(const char *glob, const char *url);` |
| `wx_i18n_expand` | function | `include/webext.h:104` | `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);` |
| `wx_item` | struct | `include/webext.h:132` | `` |
| `wx_js_program_ch` | function | `include/webext.h:157` | `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);` |
| `wx_list` | struct | `include/webext.h:41` | `` |
| `wx_manifest` | struct | `include/webext.h:54` | `` |
| `wx_manifest_free` | function | `include/webext.h:79` | `void wx_manifest_free(wx_manifest *m);` |
| `wx_match_pattern` | function | `include/webext.h:92` | `int wx_match_pattern(const char *pattern, const char *url);` |
| `wx_path_ok` | function | `include/webext.h:88` | `int wx_path_ok(const char *rel);` |
| `FREEDOM_WEBEXT_STORE_H` | macro | `include/webext_store.h:2` | `#define FREEDOM_WEBEXT_STORE_H` |
| `make` | function | `include/webext_store.h:44` | `* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user)...` |
| `none` | function | `include/webext_store.h:103` | `* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t...` |
| `wxs_apply_api` | function | `include/webext_store.h:67` | `int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);` |
| `wxs_bg_doc` | function | `include/webext_store.h:97` | `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_bundle_for` | function | `include/webext_store.h:37` | `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);` |
| `wxs_count` | function | `include/webext_store.h:31` | `size_t wxs_count(const wxs_store *s);` |
| `wxs_ext_applies` | function | `include/webext_store.h:87` | `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);` |
| `wxs_ext_id` | function | `include/webext_store.h:100` | `const char *wxs_ext_id(const wxs_store *s, size_t ext);` |
| `wxs_ext_index` | function | `include/webext_store.h:107` | `size_t wxs_ext_index(const wxs_store *s, const char *id);` |
| `wxs_free` | function | `include/webext_store.h:73` | `void wxs_free(wxs_store *s);` |
| `wxs_id` | function | `include/webext_store.h:32` | `const char *wxs_id(const wxs_store *s, size_t i);` |
| `wxs_load_dirs` | function | `include/webext_store.h:29` | `wxs_store *wxs_load_dirs(const hcf_dirs *dirs);` |
| `wxs_load_root` | function | `include/webext_store.h:26` | `wxs_store *wxs_load_root(const char *root);` |
| `wxs_manifest_json` | function | `include/webext_store.h:90` | `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_mime_of` | function | `include/webext_store.h:53` | `const char *wxs_mime_of(const char *path);` |
| `wxs_name` | function | `include/webext_store.h:33` | `const char *wxs_name(const wxs_store *s, size_t i);` |
| `wxs_net_rule_count` | function | `include/webext_store.h:70` | `size_t wxs_net_rule_count(const wxs_store *s);` |
| `wxs_options` | function | `include/webext_store.h:111` | `const char *wxs_options(const wxs_store *s, size_t ext);` |
| `wxs_page_bundle` | function | `include/webext_store.h:114` | `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_page_read` | function | `include/webext_store.h:119` | `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);` |
| `wxs_popup` | function | `include/webext_store.h:110` | `const char *wxs_popup(const wxs_store *s, size_t ext);` |
| `wxs_read` | function | `include/webext_store.h:92` | `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);` |
| `wxs_redirect_body` | function | `include/webext_store.h:50` | `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);` |
| `wxs_set_dynamic` | function | `include/webext_store.h:83` | `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);` |
| `wxs_set_net` | function | `include/webext_store.h:60` | `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len);` |
| `wxs_store` | type_alias | `include/webext_store.h:20` | `typedef struct wxs_store wxs_store;` |
| `wxs_styles` | function | `include/webext_store.h:41` | `int wxs_styles(const wxs_store *s, const char *url, int is_frame);` |
| `xa_result` | struct | `include/webext_store.h:64` | `` |
| `xa_state` | struct | `include/webext_store.h:63` | `` |
| `FREEDOM_WEBFONT_H` | macro | `include/webfont.h:2` | `#define FREEDOM_WEBFONT_H` |
| `WF_DATA_URL_MAX` | macro | `include/webfont.h:29` | `#define WF_DATA_URL_MAX` |
| `WF_FAMILY_MAX` | macro | `include/webfont.h:20` | `#define WF_FAMILY_MAX` |
| `WF_FORMAT_MAX` | macro | `include/webfont.h:22` | `#define WF_FORMAT_MAX` |
| `WF_MAX_FACE_BYTES` | macro | `include/webfont.h:24` | `#define WF_MAX_FACE_BYTES` |
| `WF_MAX_REFS` | macro | `include/webfont.h:23` | `#define WF_MAX_REFS` |
| `WF_MAX_TOTAL_BYTES` | macro | `include/webfont.h:25` | `#define WF_MAX_TOTAL_BYTES` |
| `WF_URL_MAX` | macro | `include/webfont.h:21` | `#define WF_URL_MAX` |
| `boundaries` | function | `include/webfont.h:57` | `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);` |
| `family` | type_alias | `include/webfont.h:30` | `typedef struct wf_ref { char family[WF_FAMILY_MAX];` |
| `here` | function | `include/webfont.h:38` | `* set with the decoded bytes owned here (freed by wf_list_free);` |
| `wf_list` | struct | `include/webfont.h:46` | `` |
| `wf_list_free` | function | `include/webfont.h:53` | `void wf_list_free(wf_list *l);` |
| `wf_name_hash` | function | `include/webfont.h:69` | `static inline unsigned wf_name_hash(const char *s, size_t n)` |
| `wf_ref` | struct | `include/webfont.h:31` | `` |
| `wf_scan` | function | `include/webfont.h:52` | `int wf_scan(const char *css, size_t len, wf_list *out);` |
| `wf_supported_format` | function | `include/webfont.h:60` | `int wf_supported_format(const char *fmt);` |
| `FREEDOM_WEBFONT_LOAD_H` | macro | `include/webfont_load.h:2` | `#define FREEDOM_WEBFONT_LOAD_H` |
| `WF_LOAD_MAX_FETCHES` | macro | `include/webfont_load.h:54` | `#define WF_LOAD_MAX_FETCHES` |
| `WF_LOAD_MAX_KEYS` | macro | `include/webfont_load.h:53` | `#define WF_LOAD_MAX_KEYS` |
| `WF_LOAD_TRIES_PER_KEY` | macro | `include/webfont_load.h:52` | `#define WF_LOAD_TRIES_PER_KEY` |
| `free` | function | `include/webfont_load.h:31` | `* free()), *out_status the HTTP status. Nonzero on refusal/error (fail-closed: * the face is skipped, never the...` |
| `skipped` | function | `include/webfont_load.h:47` | `* URLs are skipped (no base). Returns faces registered (>= 0) otherwise. */ int wf_load_document(wf_fetch_fn fetch...` |
| `wf_prefetch_document` | function | `include/webfont_load.h:58` | `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t...` |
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
| `ab_canonical` | function | `src/about_page.c:61` | `const char *ab_canonical(ab_page p)` |
| `ab_classify` | function | `src/about_page.c:37` | `ab_page ab_classify(const char *url, const char **query)` |
| `ab_name` | struct | `src/about_page.c:10` | `` |
| `ab_query_len` | function | `src/about_page.c:54` | `unsigned long ab_query_len(const char *query)` |
| `lower` | function | `src/about_page.c:26` | `static char lower(char c)` |
| `match_ci` | function | `src/about_page.c:30` | `static size_t match_ci(const char *s, const char *lit)` |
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
| `AM_N` | macro | `src/app_menu.c:32` | `#define AM_N` |
| `am_compute` | function | `src/app_menu.c:55` | `void am_compute(double right, double top, double max_h, am_layout *out)` |
| `am_count` | function | `src/app_menu.c:35` | `int am_count(void)` |
| `am_hit` | function | `src/app_menu.c:110` | `int am_hit(const am_layout *l, double x, double y, am_part *part)` |
| `am_item_at` | function | `src/app_menu.c:37` | `const am_item *am_item_at(int row)` |
| `am_row_of` | function | `src/app_menu.c:41` | `int am_row_of(am_action a)` |
| `am_step` | function | `src/app_menu.c:131` | `int am_step(int row, int dir)` |
| `finite_or_zero` | function | `src/app_menu.c:47` | `static double finite_or_zero(double v)` |
| `inside` | function | `src/app_menu.c:106` | `static int inside(am_rect r, double x, double y)` |
| `natural_h` | function | `src/app_menu.c:49` | `static double natural_h(am_action a)` |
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
| `BB_BOX_MAX` | macro | `src/box_blur.c:31` | `#define BB_BOX_MAX` |
| `bb_blur_a8` | function | `src/box_blur.c:82` | `int bb_blur_a8(unsigned char *buf, int w, int h, int stride, double sigma)` |
| `bb_box_sizes` | function | `src/box_blur.c:8` | `int bb_box_sizes(double sigma, int sizes[3])` |
| `bb_ink_rect` | function | `src/box_blur.c:102` | `int bb_ink_rect(const unsigned char *argb, int w, int h, int stride, double sigma, int rect[4])` |
| `box_avg` | function | `src/box_blur.c:33` | `static unsigned char box_avg(long sum, int bw, uint64_t m)` |
| `box_cols` | function | `src/box_blur.c:56` | `static void box_cols(unsigned char *buf, int w, int h, int stride, int bw,                      u...` |
| `box_line` | function | `src/box_blur.c:39` | `static void box_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `box_recip` | function | `src/box_blur.c:32` | `static uint64_t box_recip(int bw)` |
| `variance` | function | `src/box_blur.c:11` | `* width w has variance (w^2 - 1) / 12): the ideal common width, rounded down * to an odd wl and up to wu = wl + 2...` |
| `bh_pick` | function | `src/box_hit.c:52` | `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)` |
| `bh_pick_tree` | function | `src/box_hit.c:40` | `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,                       ...` |
| `contains` | function | `src/box_hit.c:8` | `static int contains(const bh_rect *b, double px, double py)` |
| `inside` | function | `src/box_hit.c:16` | `static int inside(int box, int anc, const int *parent, size_t nparent)` |
| `smallest` | function | `src/box_hit.c:25` | `static const bh_rect *smallest(const bh_rect *r, size_t n, double px, double py,                 ...` |
| `BLOCK` | macro | `src/box_style.c:67` | `#define BLOCK` |
| `BX_DISPLAY_MAX` | macro | `src/box_style.c:25` | `#define BX_DISPLAY_MAX` |
| `BX_TAG_MAX` | macro | `src/box_style.c:24` | `#define BX_TAG_MAX` |
| `DISP_N` | macro | `src/box_style.c:259` | `#define DISP_N` |
| `EDG` | macro | `src/box_style.c:72` | `#define EDG(t, r, b, l)` |
| `IBLOCK` | macro | `src/box_style.c:69` | `#define IBLOCK` |
| `INLINE` | macro | `src/box_style.c:68` | `#define INLINE` |
| `LITEM` | macro | `src/box_style.c:70` | `#define LITEM` |
| `NONE` | macro | `src/box_style.c:71` | `#define NONE` |
| `TAG_N` | macro | `src/box_style.c:161` | `#define TAG_N` |
| `T_CAP` | macro | `src/box_style.c:80` | `#define T_CAP` |
| `T_CELL` | macro | `src/box_style.c:79` | `#define T_CELL` |
| `T_COL` | macro | `src/box_style.c:81` | `#define T_COL` |
| `T_GRP` | macro | `src/box_style.c:77` | `#define T_GRP` |
| `T_NO` | macro | `src/box_style.c:75` | `#define T_NO` |
| `T_ROW` | macro | `src/box_style.c:78` | `#define T_ROW` |
| `T_TBL` | macro | `src/box_style.c:76` | `#define T_TBL` |
| `ZERO` | macro | `src/box_style.c:73` | `#define ZERO` |
| `bg_size_component` | function | `src/box_style.c:425` | `static double bg_size_component(int px_val, int pct_pm, double area)` |
| `bx_background_layer` | function | `src/box_style.c:432` | `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h,                     ...` |
| `bx_block_ua_box` | function | `src/box_style.c:225` | `bx_box bx_block_ua_box(int heading_level, int in_list, bx_ua_tag ua)` |
| `bx_border_box_h` | function | `src/box_style.c:341` | `double bx_border_box_h(double declared_h, int border_box,                        double pad_t, do...` |
| `bx_border_span` | function | `src/box_style.c:413` | `double bx_border_span(double width_cap, int border_box,                       double pad_l, doubl...` |
| `bx_content_cap` | function | `src/box_style.c:395` | `double bx_content_cap(double width_cap, int border_box,                       double pad_l, doubl...` |
| `bx_content_clipped` | function | `src/box_style.c:367` | `int bx_content_clipped(int overflow_x, int overflow_y)` |
| `bx_default_for_tag` | function | `src/box_style.c:163` | `bx_box bx_default_for_tag(const char *tag)` |
| `bx_default_for_ua` | function | `src/box_style.c:219` | `bx_box bx_default_for_ua(bx_ua_tag id)` |
| `bx_definite_content_h` | function | `src/box_style.c:358` | `double bx_definite_content_h(double h, double min_h, double max_h,                              i...` |
| `bx_display_name` | function | `src/box_style.c:471` | `const char *bx_display_name(bx_display d)` |
| `bx_flex_max_clamp` | function | `src/box_style.c:484` | `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box,                      ...` |
| `bx_flex_min_clamp` | function | `src/box_style.c:406` | `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box,                       ...` |
| `bx_inset_used` | function | `src/box_style.c:273` | `static double bx_inset_used(double v)` |
| `bx_line_height_px` | function | `src/box_style.c:501` | `double bx_line_height_px(int line_scale, double font_px)` |
| `bx_lp_px` | function | `src/box_style.c:384` | `double bx_lp_px(int px_val, int pct_pm, double basis)` |
| `bx_parse_display` | function | `src/box_style.c:261` | `bx_status bx_parse_display(const char *token, bx_display *out)` |
| `bx_pct_block_size` | function | `src/box_style.c:352` | `double bx_pct_block_size(int px_val, int pct_pm, double cb_h)` |
| `bx_place` | function | `src/box_style.c:277` | `bx_hplace bx_place(double inset_l, double inset_r, double width_cap, int center,                 ...` |
| `bx_place_ex` | function | `src/box_style.c:491` | `bx_hplace bx_place_ex(double inset_l, double inset_r, double width_cap, int center,              ...` |
| `bx_rel_shift` | function | `src/box_style.c:378` | `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis)` |
| `bx_replaced_box` | function | `src/box_style.c:327` | `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den,                     doub...` |
| `bx_table_role_of` | function | `src/box_style.c:171` | `bx_table_role bx_table_role_of(const char *tag, css_display display)` |
| `bx_ua_of_tag` | function | `src/box_style.c:210` | `bx_ua_tag bx_ua_of_tag(const char *tag)` |
| `bx_width_cap` | function | `src/box_style.c:294` | `double bx_width_cap(int w_px, int w_pct, double avail_w)` |
| `bx_width_cap2` | function | `src/box_style.c:319` | `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w)` |
| `copy_lower_trim` | function | `src/box_style.c:37` | `static int copy_lower_trim(const char *in, char *out, size_t out_size)` |
| `disp_row` | struct | `src/box_style.c:241` | `` |
| `is_ws` | function | `src/box_style.c:31` | `static int is_ws(char c)` |
| `name_cmp` | function | `src/box_style.c:50` | `static int name_cmp(const void *key, const void *elem)` |
| `rel_auto` | function | `src/box_style.c:373` | `static int rel_auto(int px, int pct, double basis)` |
| `tag_row` | struct | `src/box_style.c:61` | `` |
| `take` | function | `src/box_style.c:301` | `* caller has to take (Sizing 3 section 5.1), so to a resolver that only sums a * px and a percentage half they read...` |
| `BT_LEN_AUTO` | macro | `src/box_tree.c:34` | `#define BT_LEN_AUTO` |
| `BT_SC_DEPTH` | macro | `src/box_tree.c:627` | `#define BT_SC_DEPTH` |
| `BT_WRAP_EPS` | macro | `src/box_tree.c:61` | `#define BT_WRAP_EPS` |
| `block` | function | `src/box_tree.c:587` | `* true block (same flow neighbourhood), strictly better than zeros. NULL      * placed keeps lega...` |
| `box_captures_fixed` | function | `src/box_tree.c:907` | `static int box_captures_fixed(const pv_box_def *b)` |
| `box_has_transform` | function | `src/box_tree.c:635` | `static int box_has_transform(const pv_box_def *b)` |
| `bt_box_hidden` | function | `src/box_tree.c:932` | `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)` |
| `bt_containing_block` | function | `src/box_tree.c:576` | `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,                         ...` |
| `bt_defer_roots` | function | `src/box_tree.c:964` | `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,                       const bt_positi...` |
| `bt_fixed_pinned` | function | `src/box_tree.c:915` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_in_subtree` | function | `src/box_tree.c:945` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)` |
| `bt_layout` | function | `src/box_tree.c:471` | `bt_status bt_layout(bt_node *root, double avail_w)` |
| `bt_oof_anchor` | function | `src/box_tree.c:897` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_oof_avail` | function | `src/box_tree.c:956` | `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)` |
| `bt_oof_root` | function | `src/box_tree.c:901` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_position_of` | function | `src/box_tree.c:731` | `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,                    const doubl...` |
| `bt_resolve_positioning` | function | `src/box_tree.c:606` | `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,                           ...` |
| `bt_resolve_positioning_ex` | function | `src/box_tree.c:798` | `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,                        ...` |
| `find_positioned_ancestor` | function | `src/box_tree.c:543` | `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,                        ...` |
| `height` | function | `src/box_tree.c:77` | `* exactly that height (Flexbox 9.4 step 15).  *  * wrap_reverse (node->wrap_reverse): when node->...` |
| `hypothetical_main` | function | `src/box_tree.c:98` | `static double hypothetical_main(const bt_node *n)` |
| `inset_unset` | function | `src/box_tree.c:572` | `static int inset_unset(int v, int pct_pm)` |
| `layout_block` | function | `src/box_tree.c:40` | `static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,                    ...` |
| `layout_flex` | function | `src/box_tree.c:102` | `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,                     ...` |
| `layout_grid` | function | `src/box_tree.c:286` | `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,                     ...` |
| `layout_node` | function | `src/box_tree.c:426` | `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)` |
| `len` | type_alias | `src/box_tree.c:628` | `typedef struct sc_chain { uint16_t len;` |
| `nest_in_contexts` | function | `src/box_tree.c:661` | `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,     ...` |
| `oof_walk` | function | `src/box_tree.c:880` | `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)` |
| `resolve_inset` | function | `src/box_tree.c:563` | `static double resolve_inset(int v, int pct_pm, double basis)` |
| `sc_chain` | struct | `src/box_tree.c:629` | `` |
| `sc_chain_compare` | function | `src/box_tree.c:652` | `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)` |
| `sc_forms` | function | `src/box_tree.c:642` | `static int sc_forms(const pv_box_def *b)` |
| `sized` | function | `src/box_tree.c:356` | `* the tracks are sized (CSS Grid 1 11.5, items spanning several tracks come * last);` |
| `tree_order` | function | `src/box_tree.c:513` | `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)` |
| `_POSIX_C_SOURCE` | macro | `src/browser.c:7` | `#define _POSIX_C_SOURCE` |
| `begin_pending` | function | `src/browser.c:74` | `static void begin_pending(browser_state *bs, int kind)` |
| `browser_abort_pending` | function | `src/browser.c:623` | `int browser_abort_pending(browser_state *bs)` |
| `browser_add_exception` | function | `src/browser.c:573` | `browser_status browser_add_exception(browser_state *bs, const char *host)` |
| `browser_back` | function | `src/browser.c:367` | `browser_status browser_back(browser_state *bs)` |
| `browser_can_back` | function | `src/browser.c:393` | `int browser_can_back(const browser_state *bs)` |
| `browser_can_forward` | function | `src/browser.c:397` | `int browser_can_forward(const browser_state *bs)` |
| `browser_closed_pop` | function | `src/browser.c:606` | `int browser_closed_pop(browser_closed *c, char *out, size_t cap)` |
| `browser_closed_push` | function | `src/browser.c:591` | `browser_status browser_closed_push(browser_closed *c, const char *url)` |
| `browser_commit_pending` | function | `src/browser.c:618` | `void browser_commit_pending(browser_state *bs)` |
| `browser_commit_url_bar` | function | `src/browser.c:235` | `browser_status browser_commit_url_bar(browser_state *bs)` |
| `browser_current_url` | function | `src/browser.c:401` | `const char *browser_current_url(const browser_state *bs)` |
| `browser_doc_index` | function | `src/browser.c:359` | `int browser_doc_index(const browser_state *bs)` |
| `browser_entry_doc` | function | `src/browser.c:354` | `int browser_entry_doc(const browser_state *bs, size_t pos)` |
| `browser_entry_scroll` | function | `src/browser.c:349` | `double browser_entry_scroll(const browser_state *bs)` |
| `browser_forward` | function | `src/browser.c:380` | `browser_status browser_forward(browser_state *bs)` |
| `browser_free` | function | `src/browser.c:211` | `void browser_free(browser_state *bs)` |
| `browser_has_pending` | function | `src/browser.c:653` | `int browser_has_pending(const browser_state *bs)` |
| `browser_init` | function | `src/browser.c:200` | `browser_status browser_init(browser_state *bs)` |
| `browser_is_exception` | function | `src/browser.c:565` | `int browser_is_exception(const browser_state *bs, const char *host)` |
| `browser_navigate` | function | `src/browser.c:291` | `browser_status browser_navigate(browser_state *bs, const char *url)` |
| `browser_push_state` | function | `src/browser.c:323` | `browser_status browser_push_state(browser_state *bs, const char *url)` |
| `browser_replace_state` | function | `src/browser.c:331` | `browser_status browser_replace_state(browser_state *bs, const char *url)` |
| `browser_set_entry_scroll` | function | `src/browser.c:344` | `void browser_set_entry_scroll(browser_state *bs, double scroll)` |
| `browser_set_page` | function | `src/browser.c:510` | `browser_status browser_set_page(browser_state *bs, const char *title,                            ...` |
| `browser_set_status` | function | `src/browser.c:532` | `browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)` |
| `browser_set_url_bar` | function | `src/browser.c:223` | `browser_status browser_set_url_bar(browser_state *bs, const char *url)` |
| `browser_status_text` | function | `src/browser.c:546` | `const char *browser_status_text(const browser_state *bs, uint64_t now_ms)` |
| `browser_url_bar_backspace` | function | `src/browser.c:442` | `browser_status browser_url_bar_backspace(browser_state *bs)` |
| `browser_url_bar_clear` | function | `src/browser.c:501` | `browser_status browser_url_bar_clear(browser_state *bs)` |
| `browser_url_bar_delete` | function | `src/browser.c:456` | `browser_status browser_url_bar_delete(browser_state *bs)` |
| `browser_url_bar_delete_selection` | function | `src/browser.c:417` | `int browser_url_bar_delete_selection(browser_state *bs)` |
| `browser_url_bar_extend_cursor` | function | `src/browser.c:477` | `browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)` |
| `browser_url_bar_insert` | function | `src/browser.c:427` | `browser_status browser_url_bar_insert(browser_state *bs, char c)` |
| `browser_url_bar_move_cursor` | function | `src/browser.c:467` | `browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)` |
| `browser_url_bar_select_all` | function | `src/browser.c:494` | `browser_status browser_url_bar_select_all(browser_state *bs)` |
| `browser_url_bar_selection` | function | `src/browser.c:406` | `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)` |
| `browser_url_bar_set_cursor` | function | `src/browser.c:486` | `browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)` |
| `clear_status` | function | `src/browser.c:28` | `static void clear_status(browser_state *bs)` |
| `cp1252_to_ucs` | function | `src/browser.c:132` | `static unsigned int cp1252_to_ucs(unsigned char c)` |
| `free_exceptions` | function | `src/browser.c:85` | `static void free_exceptions(browser_state *bs)` |
| `free_history` | function | `src/browser.c:33` | `static void free_history(browser_state *bs)` |
| `free_page` | function | `src/browser.c:18` | `static void free_page(browser_state *bs)` |
| `free_pending` | function | `src/browser.c:61` | `static void free_pending(browser_state *bs)` |
| `free_stash` | function | `src/browser.c:49` | `static void free_stash(browser_state *bs)` |
| `host_equal` | function | `src/browser.c:554` | `static int host_equal(const char *a, const char *b)` |
| `is_https_url` | function | `src/browser.c:94` | `static int is_https_url(const char *s)` |
| `is_local_path` | function | `src/browser.c:98` | `static int is_local_path(const char *s)` |
| `url_is_allowed` | function | `src/browser.c:103` | `static int url_is_allowed(const char *url)` |
| `utf8_encode` | function | `src/browser.c:146` | `static size_t utf8_encode(unsigned int cp, char *out)` |
| `xstrdup` | function | `src/browser.c:118` | `static char *xstrdup(const char *s)` |
| `_POSIX_C_SOURCE` | macro | `src/cached_fetch.c:7` | `#define _POSIX_C_SOURCE` |
| `cacheable_request` | function | `src/cached_fetch.c:26` | `static int cacheable_request(const sf_config *cfg, const char *url)` |
| `cf_attach_redirect_memory` | function | `src/cached_fetch.c:148` | `void cf_attach_redirect_memory(hc_store *store)` |
| `cf_get` | function | `src/cached_fetch.c:133` | `sf_status cf_get(const char *partition, const char *url, sf_config *cfg, sf_response *out,       ...` |
| `cf_get_with` | function | `src/cached_fetch.c:85` | `sf_status cf_get_with(hc_store *store, cf_fetch_fn fetch, const char *partition, const char *url,...` |
| `cf_set_store` | function | `src/cached_fetch.c:22` | `void cf_set_store(hc_store *store)` |
| `cf_store` | function | `src/cached_fetch.c:23` | `hc_store *cf_store(void)` |
| `copy_val` | function | `src/cached_fetch.c:33` | `static void copy_val(char *dst, size_t cap, const char *src)` |
| `meta_from_response` | function | `src/cached_fetch.c:40` | `static void meta_from_response(hc_meta *m, const sf_response *r, const char *url, time_t now)` |
| `redirect_load` | function | `src/cached_fetch.c:140` | `static int redirect_load(void *ctx, const char *from, time_t now, char *out, size_t cap)` |
| `redirect_save` | function | `src/cached_fetch.c:144` | `static void redirect_save(void *ctx, const char *from, const char *to, time_t now)` |
| `remember` | function | `src/cached_fetch.c:77` | `static void remember(hc_store *store, const char *partition, const char *url,                    ...` |
| `response_from_cache` | function | `src/cached_fetch.c:53` | `static int response_from_cache(sf_response *out, const hc_meta *m, uint8_t *body, size_t len)` |
| `trace` | function | `src/cached_fetch.c:18` | `static void trace(const char *what, const char *url)` |
| `C2D_COORD_LIMIT` | macro | `src/canvas2d.c:19` | `#define C2D_COORD_LIMIT` |
| `NOPS` | macro | `src/canvas2d.c:70` | `#define NOPS` |
| `_GNU_SOURCE` | macro | `src/canvas2d.c:4` | `#define _GNU_SOURCE` |
| `alloc_surface` | function | `src/canvas2d.c:138` | `static c2d_status alloc_surface(c2d_canvas *c, uint32_t w, uint32_t h)` |
| `apply_line` | function | `src/canvas2d.c:475` | `static void apply_line(c2d_canvas *c)` |
| `c2d_arc` | function | `src/canvas2d.c:381` | `c2d_status c2d_arc(c2d_canvas *c, double x, double y, double r, double a0, double a1, int ccw)` |
| `c2d_arc_to` | function | `src/canvas2d.c:393` | `c2d_status c2d_arc_to(c2d_canvas *c, double x1, double y1, double x2, double y2, double r)` |
| `c2d_begin_path` | function | `src/canvas2d.c:324` | `void c2d_begin_path(c2d_canvas *c)` |
| `c2d_bezier_to` | function | `src/canvas2d.c:361` | `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, doubl...` |
| `c2d_canvas` | struct | `src/canvas2d.c:44` | `` |
| `c2d_clear_rect` | function | `src/canvas2d.c:638` | `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h)` |
| `c2d_clip` | function | `src/canvas2d.c:550` | `void c2d_clip(c2d_canvas *c, int evenodd)` |
| `c2d_close_path` | function | `src/canvas2d.c:345` | `void c2d_close_path(c2d_canvas *c)` |
| `c2d_composite` | function | `src/canvas2d.c:248` | `const char *c2d_composite(const c2d_canvas *c)` |
| `c2d_draw_image` | function | `src/canvas2d.c:642` | `c2d_status c2d_draw_image(c2d_canvas *c, const uint8_t *argb, uint32_t w, uint32_t h,            ...` |
| `c2d_ellipse` | function | `src/canvas2d.c:426` | `c2d_status c2d_ellipse(c2d_canvas *c, double x, double y, double rx, double ry, double rot,      ...` |
| `c2d_fill` | function | `src/canvas2d.c:540` | `void c2d_fill(c2d_canvas *c, int evenodd)` |
| `c2d_fill_rect` | function | `src/canvas2d.c:636` | `void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h)` |
| `c2d_free` | function | `src/canvas2d.c:169` | `void c2d_free(c2d_canvas *c)` |
| `c2d_get_image_data` | function | `src/canvas2d.c:735` | `c2d_status c2d_get_image_data(const c2d_canvas *c, int32_t x, int32_t y, uint32_t w, uint32_t h, ...` |
| `c2d_get_transform` | function | `src/canvas2d.c:229` | `void c2d_get_transform(const c2d_canvas *c, double m[6])` |
| `c2d_global_alpha` | function | `src/canvas2d.c:240` | `double c2d_global_alpha(const c2d_canvas *c)` |
| `c2d_height` | function | `src/canvas2d.c:188` | `uint32_t c2d_height(const c2d_canvas *c)` |
| `c2d_is_point_in_path` | function | `src/canvas2d.c:583` | `int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd)` |
| `c2d_line_to` | function | `src/canvas2d.c:337` | `void c2d_line_to(c2d_canvas *c, double x, double y)` |
| `c2d_move_to` | function | `src/canvas2d.c:326` | `void c2d_move_to(c2d_canvas *c, double x, double y)` |
| `c2d_new` | function | `src/canvas2d.c:155` | `c2d_status c2d_new(uint32_t w, uint32_t h, c2d_canvas **out)` |
| `c2d_parse_color` | function | `src/canvas2d.c:863` | `int c2d_parse_color(const char *s, double rgba[4])` |
| `c2d_path_stash` | function | `src/canvas2d.c:594` | `void c2d_path_stash(c2d_canvas *c)` |
| `c2d_path_unstash` | function | `src/canvas2d.c:601` | `void c2d_path_unstash(c2d_canvas *c)` |
| `c2d_pixels` | function | `src/canvas2d.c:802` | `const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride)` |
| `c2d_put_image_data` | function | `src/canvas2d.c:765` | `c2d_status c2d_put_image_data(c2d_canvas *c, const uint8_t *rgba, uint32_t w, uint32_t h,        ...` |
| `c2d_quad_to` | function | `src/canvas2d.c:350` | `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y)` |
| `c2d_rect` | function | `src/canvas2d.c:445` | `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h)` |
| `c2d_resize` | function | `src/canvas2d.c:177` | `c2d_status c2d_resize(c2d_canvas *c, uint32_t w, uint32_t h)` |
| `c2d_restore` | function | `src/canvas2d.c:202` | `void c2d_restore(c2d_canvas *c)` |
| `c2d_save` | function | `src/canvas2d.c:192` | `void c2d_save(c2d_canvas *c)` |
| `c2d_serialize_color` | function | `src/canvas2d.c:885` | `size_t c2d_serialize_color(const double rgba[4], char *out, size_t cap)` |
| `c2d_set_color` | function | `src/canvas2d.c:280` | `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4])` |
| `c2d_set_composite` | function | `src/canvas2d.c:242` | `c2d_status c2d_set_composite(c2d_canvas *c, const char *op)` |
| `c2d_set_dash` | function | `src/canvas2d.c:265` | `c2d_status c2d_set_dash(c2d_canvas *c, const double *seg, size_t n, double offset)` |
| `c2d_set_global_alpha` | function | `src/canvas2d.c:236` | `void c2d_set_global_alpha(c2d_canvas *c, double a)` |
| `c2d_set_gradient` | function | `src/canvas2d.c:289` | `c2d_status c2d_set_gradient(c2d_canvas *c, int which, int kind, const double geo[6],             ...` |
| `c2d_set_line_cap` | function | `src/canvas2d.c:254` | `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap)` |
| `c2d_set_line_join` | function | `src/canvas2d.c:257` | `void c2d_set_line_join(c2d_canvas *c, c2d_join join)` |
| `c2d_set_line_width` | function | `src/canvas2d.c:250` | `void c2d_set_line_width(c2d_canvas *c, double w)` |
| `c2d_set_miter_limit` | function | `src/canvas2d.c:260` | `void c2d_set_miter_limit(c2d_canvas *c, double m)` |
| `c2d_set_none` | function | `src/canvas2d.c:314` | `void c2d_set_none(c2d_canvas *c, int which)` |
| `c2d_set_smoothing` | function | `src/canvas2d.c:278` | `void c2d_set_smoothing(c2d_canvas *c, int on)` |
| `c2d_set_transform` | function | `src/canvas2d.c:212` | `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)` |
| `c2d_state` | struct | `src/canvas2d.c:27` | `` |
| `c2d_stroke` | function | `src/canvas2d.c:545` | `void c2d_stroke(c2d_canvas *c)` |
| `c2d_stroke_rect` | function | `src/canvas2d.c:637` | `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h)` |
| `c2d_style` | struct | `src/canvas2d.c:21` | `` |
| `c2d_take_dirty` | function | `src/canvas2d.c:814` | `int c2d_take_dirty(c2d_canvas *c)` |
| `c2d_transform` | function | `src/canvas2d.c:218` | `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)` |
| `c2d_width` | function | `src/canvas2d.c:187` | `uint32_t c2d_width(const c2d_canvas *c)` |
| `ccur` | function | `src/canvas2d.c:77` | `static const c2d_state *ccur(const c2d_canvas *c)` |
| `clampc` | function | `src/canvas2d.c:73` | `static double clampc(double v)` |
| `cur` | function | `src/canvas2d.c:76` | `static c2d_state *cur(c2d_canvas *c)` |
| `destroy_cr` | function | `src/canvas2d.c:114` | `static void destroy_cr(c2d_canvas *c)` |
| `ensure_sub` | function | `src/canvas2d.c:333` | `static void ensure_sub(c2d_canvas *c, double x, double y)` |
| `fin` | function | `src/canvas2d.c:72` | `static int fin(double v)` |
| `heal` | function | `src/canvas2d.c:123` | `static void heal(c2d_canvas *c)` |
| `kind` | type_alias | `src/canvas2d.c:20` | `typedef struct c2d_style { int kind;` |
| `m` | type_alias | `src/canvas2d.c:26` | `typedef struct c2d_state { cairo_matrix_t m;` |
| `minutes` | function | `src/canvas2d.c:559` | `* of clips of huge curves ran the tessellator for minutes (fuzz-c2d). Past the bound the clip * becomes empty (fail...` |
| `norm_sweep` | function | `src/canvas2d.c:370` | `static void norm_sweep(double *a0, double *a1, int ccw)` |
| `paint_path` | function | `src/canvas2d.c:511` | `static void paint_path(c2d_canvas *c, int which, int evenodd)` |
| `path_length` | function | `src/canvas2d.c:454` | `static double path_length(cairo_t *cr, double cap)` |
| `path_ok` | function | `src/canvas2d.c:322` | `static int path_ok(c2d_canvas *c)` |
| `rect_op` | function | `src/canvas2d.c:613` | `static void rect_op(c2d_canvas *c, double x, double y, double w, double h, int mode)` |
| `reset_state` | function | `src/canvas2d.c:131` | `static void reset_state(c2d_canvas *c)` |
| `set_source` | function | `src/canvas2d.c:498` | `static double set_source(c2d_canvas *c, int which)` |
| `singular` | function | `src/canvas2d.c:100` | `static int singular(const cairo_matrix_t *m)` |
| `state_init` | function | `src/canvas2d.c:88` | `static void state_init(c2d_state *s)` |
| `style_drop` | function | `src/canvas2d.c:79` | `static void style_drop(c2d_style *s)` |
| `style_ref` | function | `src/canvas2d.c:84` | `static void style_ref(c2d_style *s)` |
| `sync_matrix` | function | `src/canvas2d.c:108` | `static void sync_matrix(c2d_canvas *c)` |
| `token_alpha` | function | `src/canvas2d.c:825` | `static double token_alpha(const char *s)` |
| `CHL_ID_INSET` | macro | `src/chrome_layout.c:13` | `#define CHL_ID_INSET` |
| `CHL_TAB_CLOSE_INSET` | macro | `src/chrome_layout.c:9` | `#define CHL_TAB_CLOSE_INSET` |
| `CHL_URL_GAP` | macro | `src/chrome_layout.c:11` | `#define CHL_URL_GAP` |
| `CHL_WIDTH_MAX` | macro | `src/chrome_layout.c:15` | `#define CHL_WIDTH_MAX` |
| `chl_compute` | function | `src/chrome_layout.c:38` | `chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)` |
| `chl_findbar_compute` | function | `src/chrome_layout.c:301` | `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)` |
| `chl_findbar_hit` | function | `src/chrome_layout.c:337` | `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)` |
| `chl_hit` | function | `src/chrome_layout.c:158` | `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)` |
| `chl_identity_label` | function | `src/chrome_layout.c:284` | `const char *chl_identity_label(chl_identity id)` |
| `chl_identity_of` | function | `src/chrome_layout.c:260` | `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,                ...` |
| `chl_move_index` | function | `src/chrome_layout.c:207` | `int chl_move_index(int i, int from, int to)` |
| `chl_rect_has` | function | `src/chrome_layout.c:26` | `int chl_rect_has(chl_rect r, double x, double y)` |
| `chl_set_actions` | function | `src/chrome_layout.c:121` | `void chl_set_actions(chl_layout *l, int n)` |
| `chl_tab_close_rect` | function | `src/chrome_layout.c:148` | `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)` |
| `chl_tab_drop_index` | function | `src/chrome_layout.c:197` | `int chl_tab_drop_index(const chl_layout *l, double x)` |
| `chl_tab_fallback_title` | function | `src/chrome_layout.c:349` | `void chl_tab_fallback_title(const char *url, char *out, size_t cap)` |
| `chl_tab_for_digit` | function | `src/chrome_layout.c:214` | `int chl_tab_for_digit(int digit, int tab_count)` |
| `chl_tab_rect` | function | `src/chrome_layout.c:138` | `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)` |
| `has_prefix_ci` | function | `src/chrome_layout.c:225` | `static int has_prefix_ci(const char *s, const char *prefix)` |
| `host_ends_with` | function | `src/chrome_layout.c:232` | `static int host_ends_with(const char *h, size_t n, const char *suffix)` |
| `lower` | function | `src/chrome_layout.c:222` | `static int lower(int c)` |
| `place_star` | function | `src/chrome_layout.c:31` | `static void place_star(chl_layout *l)` |
| `rect` | function | `src/chrome_layout.c:17` | `static chl_rect rect(double x, double y, double w, double h)` |
| `url_host` | function | `src/chrome_layout.c:242` | `static size_t url_host(const char *rest, const char **out)` |
| `CX_BUF` | macro | `src/compositor.c:74` | `#define CX_BUF` |
| `CX_RUN` | macro | `src/compositor.c:73` | `#define CX_RUN` |
| `cx_box_layer` | function | `src/compositor.c:37` | `cx_layer cx_box_layer(const cx_style *s)` |
| `cx_forms_stacking_context` | function | `src/compositor.c:19` | `int cx_forms_stacking_context(const cx_style *s)` |
| `cx_ink_reach` | function | `src/compositor.c:106` | `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset)` |
| `cx_item_compare` | function | `src/compositor.c:57` | `int cx_item_compare(const cx_item *a, const cx_item *b)` |
| `cx_sort` | function | `src/compositor.c:88` | `void cx_sort(cx_item *items, size_t n)` |
| `cx_span_visible` | function | `src/compositor.c:123` | `int cx_span_visible(double top, double h, double reach, double view_top, double view_h)` |
| `eff_z` | function | `src/compositor.c:53` | `static int eff_z(const cx_item *it)` |
| `insertion` | function | `src/compositor.c:72` | `* falls back to insertion (correct, only slower). */ #define CX_RUN 16u #define CX_BUF 1024u  sta...` |
| `add_rule` | function | `src/css.c:1074` | `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,                      siz...` |

Next: [SYMBOLS_p11.md](SYMBOLS_p11.md)
