# Subsystem: include (page 9 of 9)
Previous: [KB_include_p8.md](KB_include_p8.md)

## include/webext.h
- Doc: wx_cscript: WX_OK = 0, WX_ERR_NULL, WX_ERR_JSON, WX_ERR_VERSION, WX_ERR_SHAPE, WX_ERR_OOM }...
- Layer: utility
- Language: h
- Symbols:
  - `wx_list` (struct, line 39)
  - `wx_cscript` (struct, line 45)
  - `wx_manifest` (struct, line 52)
  - `wx_buf` (struct, line 95)
  - `wx_item` (struct, line 119)
  - `exclude_globs` (type_alias, line 45) `typedef struct wx_cscript { wx_list matches, exclude_matches, include_globs, exclude_globs;`
  - `manifest_version` (type_alias, line 51) `typedef struct wx_manifest { int manifest_version;`
  - `kind` (type_alias, line 118) `typedef struct wx_item { wx_item_kind kind;`
  - `wx_manifest_free` (function, line 71) `void wx_manifest_free(wx_manifest *m);`
  - `wx_path_ok` (function, line 75) `int wx_path_ok(const char *rel);`
  - `wx_match_pattern` (function, line 79) `int wx_match_pattern(const char *pattern, const char *url);`
  - `wx_glob` (function, line 82) `int wx_glob(const char *glob, const char *url);`
  - `wx_cscript_applies` (function, line 86) `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);`
  - `wx_i18n_expand` (function, line 91) `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);`
  - `wx_buf_init` (function, line 102) `void wx_buf_init(wx_buf *b);`
  - `wx_buf_add` (function, line 106) `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len);`
  - `wx_buf_mark` (function, line 110) `size_t wx_buf_mark(const wx_buf *b, uint32_t *count);`
  - `wx_buf_rollback` (function, line 111) `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);`
  - `wx_buf_take` (function, line 115) `uint8_t *wx_buf_take(wx_buf *b, size_t *len);`
  - `wx_buf_free` (function, line 117) `void wx_buf_free(wx_buf *b);`
  - `wx_bundle_ext_mask` (function, line 128) `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);`
  - `inconsistency` (function, line 131) `* inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a * META item with the same...`
  - `global` (function, line 137) `* defines no global (spec/webext.md section 6). NULL when there is nothing to run, no META, * or on OOM. */ char...`
  - `wx_js_program_ch` (function, line 144) `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);`
  - `FREEDOM_WEBEXT_H` (macro, line 2) `#define FREEDOM_WEBEXT_H`
  - `WX_MAX_MANIFEST` (macro, line 18) `#define WX_MAX_MANIFEST`
  - `WX_MAX_SCRIPTS` (macro, line 19) `#define WX_MAX_SCRIPTS`
  - `WX_MAX_PATTERNS` (macro, line 20) `#define WX_MAX_PATTERNS`
  - `WX_MAX_FILES` (macro, line 21) `#define WX_MAX_FILES`
  - `WX_MAX_RULESETS` (macro, line 22) `#define WX_MAX_RULESETS`
  - `WX_MAX_FILE_BYTES` (macro, line 23) `#define WX_MAX_FILE_BYTES`
  - `WX_MAX_BUNDLE` (macro, line 24) `#define WX_MAX_BUNDLE`
  - `WX_MAX_ITEMS` (macro, line 25) `#define WX_MAX_ITEMS`
  - `WX_MAX_EXTS` (macro, line 26) `#define WX_MAX_EXTS`
  - `WX_MAX_TEXT_FIELD` (macro, line 27) `#define WX_MAX_TEXT_FIELD`
  - `WX_URL_MAX` (macro, line 28) `#define WX_URL_MAX`
- Imported by: `fuzz/fuzz_webext.c`, `fuzz/fuzz_zip_read.c`, `src/ext_host.c`, `src/tab_internal.h`, `src/webext.c`, `src/webext_store.c`, `src/zip_read.c`, `tests/test_webext.c`

## include/webext_store.h
- Doc: wxs_load_root: Loads every extension under root (a directory whose subdirectories are...
- Layer: data_access
- Language: h
- Symbols:
  - `wxs_store` (type_alias, line 20) `typedef struct wxs_store wxs_store;`
  - `wxs_load_root` (function, line 26) `wxs_store *wxs_load_root(const char *root);`
  - `wxs_load_dirs` (function, line 29) `wxs_store *wxs_load_dirs(const hcf_dirs *dirs);`
  - `wxs_count` (function, line 31) `size_t wxs_count(const wxs_store *s);`
  - `wxs_id` (function, line 32) `const char *wxs_id(const wxs_store *s, size_t i);`
  - `wxs_name` (function, line 33) `const char *wxs_name(const wxs_store *s, size_t i);`
  - `wxs_bundle_for` (function, line 37) `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);`
  - `wxs_styles` (function, line 41) `int wxs_styles(const wxs_store *s, const char *url, int is_frame);`
  - `make` (function, line 44) `* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user)...`
  - `wxs_redirect_body` (function, line 50) `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);`
  - `wxs_mime_of` (function, line 53) `const char *wxs_mime_of(const char *path);`
  - `wxs_net_rule_count` (function, line 56) `size_t wxs_net_rule_count(const wxs_store *s);`
  - `wxs_free` (function, line 59) `void wxs_free(wxs_store *s);`
  - `wxs_ext_id` (function, line 62) `const char *wxs_ext_id(const wxs_store *s, size_t ext);`
  - `none` (function, line 65) `* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t...`
  - `FREEDOM_WEBEXT_STORE_H` (macro, line 2) `#define FREEDOM_WEBEXT_STORE_H`
- Depends on: `include/dnr.h`, `include/host_conf.h`
- Imported by: `gui/bui_window.h`, `include/ext_host.h`, `src/frame_host.c`, `src/freedom.c`, `src/webext_store.c`, `tests/test_webext.c`

## include/webfont.h
- Doc: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- Layer: utility
- Language: h
- Symbols:
  - `wf_ref` (struct, line 31)
  - `wf_list` (struct, line 46)
  - `family` (type_alias, line 30) `typedef struct wf_ref { char family[WF_FAMILY_MAX];`
  - `wf_name_hash` (function, line 69) `static inline unsigned wf_name_hash(const char *s, size_t n)`
  - `here` (function, line 38) `* set with the decoded bytes owned here (freed by wf_list_free);`
  - `wf_scan` (function, line 52) `int wf_scan(const char *css, size_t len, wf_list *out);`
  - `wf_list_free` (function, line 53) `void wf_list_free(wf_list *l);`
  - `boundaries` (function, line 57) `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);`
  - `wf_supported_format` (function, line 60) `int wf_supported_format(const char *fmt);`
  - `FREEDOM_WEBFONT_H` (macro, line 2) `#define FREEDOM_WEBFONT_H`
  - `WF_FAMILY_MAX` (macro, line 20) `#define WF_FAMILY_MAX`
  - `WF_URL_MAX` (macro, line 21) `#define WF_URL_MAX`
  - `WF_FORMAT_MAX` (macro, line 22) `#define WF_FORMAT_MAX`
  - `WF_MAX_REFS` (macro, line 23) `#define WF_MAX_REFS`
  - `WF_MAX_FACE_BYTES` (macro, line 24) `#define WF_MAX_FACE_BYTES`
  - `WF_MAX_TOTAL_BYTES` (macro, line 25) `#define WF_MAX_TOTAL_BYTES`
  - `WF_DATA_URL_MAX` (macro, line 29) `#define WF_DATA_URL_MAX`
- Imported by: `fuzz/fuzz_webfont.c`, `fuzz/fuzz_webfont_register.c`, `gui/bui_window.h`, `src/css_internal.h`, `src/freedom.c`, `src/text_shape.c`, `src/webfont.c`, `src/webfont_load.c`, `tests/test_css.c`, `tests/test_page_view.c`, `tests/test_text_shape.c`, `tests/test_webfont.c`, `tests/test_webfont_load.c`

## include/webfont_load.h
- Doc: wf_sheet: One collected stylesheet: text plus the URL it was fetched from (the * resolution base...
- Layer: utility
- Language: h
- Symbols:
  - `wf_sheet` (struct, line 24)
  - `free` (function, line 31) `* free()), *out_status the HTTP status. Nonzero on refusal/error (fail-closed: * the face is skipped, never the...`
  - `skipped` (function, line 47) `* URLs are skipped (no base). Returns faces registered (>= 0) otherwise. */ int wf_load_document(wf_fetch_fn fetch...`
  - `wf_prefetch_document` (function, line 58) `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t...`
  - `FREEDOM_WEBFONT_LOAD_H` (macro, line 2) `#define FREEDOM_WEBFONT_LOAD_H`
  - `WF_LOAD_TRIES_PER_KEY` (macro, line 52) `#define WF_LOAD_TRIES_PER_KEY`
  - `WF_LOAD_MAX_KEYS` (macro, line 53) `#define WF_LOAD_MAX_KEYS`
  - `WF_LOAD_MAX_FETCHES` (macro, line 54) `#define WF_LOAD_MAX_FETCHES`
- Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/page_load.c`, `src/webfont_load.c`, `tests/test_webfont_load.c`

## include/wire_identity.h
- Doc: The connection says what the User-Agent says (spec/wire_identity.md): Firefox 153's TLS
- Layer: utility
- Language: h
- Symbols:
  - `wid_h2_setting` (struct, line 46)
  - `wid_h2_hdr` (struct, line 51)
  - `wid_h2_settings` (function, line 69) `size_t wid_h2_settings(wid_h2_setting *out, size_t cap);`
  - `wid_h2_rank` (function, line 72) `int wid_h2_rank(const uint8_t *name, size_t len);`
  - `wid_h2_order` (function, line 77) `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap);`
  - `wid_rsl_parse` (function, line 81) `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment);`
  - `wid_ech_grease` (function, line 85) `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap);`
  - `wid_dc_body` (variable, line 43) `extern const uint8_t wid_dc_body[WID_DC_LEN];`
  - `FREEDOM_WIRE_IDENTITY_H` (macro, line 2) `#define FREEDOM_WIRE_IDENTITY_H`
  - `WID_TLS13_CIPHERS` (macro, line 15) `#define WID_TLS13_CIPHERS`
  - `WID_TLS12_CIPHERS` (macro, line 16) `#define WID_TLS12_CIPHERS`
  - `WID_GROUPS` (macro, line 22) `#define WID_GROUPS`
  - `WID_SIGALGS` (macro, line 23) `#define WID_SIGALGS`
  - `WID_SIGALGS_PQ` (macro, line 27) `#define WID_SIGALGS_PQ`
  - `WID_EXT_RECORD_SIZE_LIMIT` (macro, line 29) `#define WID_EXT_RECORD_SIZE_LIMIT`
  - `WID_EXT_DELEGATED_CRED` (macro, line 30) `#define WID_EXT_DELEGATED_CRED`
  - `WID_EXT_ECH` (macro, line 31) `#define WID_EXT_ECH`
  - `WID_RSL_VALUE` (macro, line 32) `#define WID_RSL_VALUE`
  - `WID_RSL_MIN` (macro, line 33) `#define WID_RSL_MIN`
  - `WID_ECH_ENC` (macro, line 36) `#define WID_ECH_ENC`
  - `WID_ECH_PAYLOAD` (macro, line 37) `#define WID_ECH_PAYLOAD`
  - `WID_ECH_RANDOM` (macro, line 38) `#define WID_ECH_RANDOM`
  - `WID_ECH_LEN` (macro, line 39) `#define WID_ECH_LEN`
  - `WID_DC_LEN` (macro, line 42) `#define WID_DC_LEN`
  - `WID_H2_SETTINGS` (macro, line 47) `#define WID_H2_SETTINGS`
  - `WID_H2_CONN_WINDOW` (macro, line 48) `#define WID_H2_CONN_WINDOW`
  - `WID_H2_MAX_HDRS` (macro, line 49) `#define WID_H2_MAX_HDRS`
- Imported by: `fuzz/fuzz_wire_identity.c`, `src/wire_h2.c`, `src/wire_identity.c`, `src/wire_tls.c`, `tests/test_wire_identity.c`

## include/wire_tls.h
- Doc: OpenSSL glue of spec/wire_identity.md section 2.1: shapes an SSL_CTX into Firefox 153's ClientHello.
- Layer: utility
- Language: h
- Symbols:
  - `wtl_opts` (struct, line 10)
  - `closed` (function, line 19) `* 0 when OpenSSL refused a part: the caller fails closed (no connection with a half profile). */ int wtl_apply(void...`
  - `FREEDOM_WIRE_TLS_H` (macro, line 2) `#define FREEDOM_WIRE_TLS_H`
- Imported by: `src/secure_fetch.c`, `src/wire_tls.c`

## include/wl_display.h
- Doc: wd_pick: Choose the lowest-numbered "wayland-N" (N = digits only) from names[0..n).
- Layer: utility
- Language: h
- Symbols:
  - `pure` (function, line 3) `* wd_pick is pure (no I/O);`
  - `wd_pick` (function, line 16) `int wd_pick(const char *const *names, size_t n, char *out, size_t cap);`
  - `wd_resolve_env` (function, line 20) `int wd_resolve_env(void);`
  - `FREEDOM_WL_DISPLAY_H` (macro, line 6) `#define FREEDOM_WL_DISPLAY_H`
  - `WD_OK` (macro, line 10) `#define WD_OK`
  - `WD_NONE` (macro, line 11) `#define WD_NONE`
- Imported by: `src/freedom.c`, `src/wl_display.c`, `tests/test_wl_display.c`

## include/wl_guard.h
- Doc: wlg_start: wl_guard -- keeps the Wayland connection drained while the GUI thread is busy.
- Layer: utility
- Language: h
- Symbols:
  - `wl_display` (struct, line 8)
  - `wl_guard` (type_alias, line 21) `typedef struct wl_guard wl_guard;`
  - `wlg_start` (function, line 25) `wl_guard *wlg_start(struct wl_display *display);`
  - `wlg_stop` (function, line 28) `void wlg_stop(wl_guard *g);`
  - `FREEDOM_WL_GUARD_H` (macro, line 2) `#define FREEDOM_WL_GUARD_H`
- Imported by: `gui/bui_window.h`, `src/wl_guard.c`, `tests/test_wl_guard.c`

## include/ws_hub.h
- Doc: wh_new: #define WH_MAX 8   /* == JD_WS_MAX: sockets per page /* Event kinds delivered to the...
- Layer: utility
- Language: h
- Symbols:
  - `wh_hub` (type_alias, line 30) `typedef struct wh_hub wh_hub;`
  - `wh_new` (function, line 34) `wh_hub *wh_new(void);`
  - `wh_free` (function, line 38) `void wh_free(wh_hub *h);`
  - `wh_notify_fd` (function, line 41) `int wh_notify_fd(const wh_hub *h);`
  - `wh_open_async` (function, line 46) `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg);`
  - `generation` (function, line 50) `* previous generation (before wh_close_all) are closed and dropped silently. */ void wh_on_notify(wh_hub *h...`
  - `wh_send` (function, line 54) `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary);`
  - `wh_close` (function, line 58) `void wh_close(wh_hub *h, int id);`
  - `wh_close_all` (function, line 61) `void wh_close_all(wh_hub *h);`
  - `wh_poll_fds` (function, line 65) `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap);`
  - `wh_on_readable` (function, line 70) `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx);`
  - `wh_count` (function, line 73) `size_t wh_count(const wh_hub *h);`
  - `FREEDOM_WS_HUB_H` (macro, line 2) `#define FREEDOM_WS_HUB_H`
  - `WH_MAX` (macro, line 21) `#define WH_MAX`
  - `WH_CLOSE_ABNORMAL` (macro, line 27) `#define WH_CLOSE_ABNORMAL`
- Depends on: `include/secure_fetch.h`
- Imported by: `gui/bui_window.h`, `src/ws_hub.c`, `tests/test_ws_hub.c`

## include/xfer_loop.h
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_XFER_LOOP_H` (macro, line 2) `#define FREEDOM_XFER_LOOP_H`
- Imported by: `src/secure_fetch.c`, `src/xfer_loop.c`, `tests/test_xfer_loop.c`

## include/zip_read.h
- Doc: zr_open: Parses the central directory of the ZIP in data (borrowed: it must outlive the...
- Layer: utility
- Language: h
- Symbols:
  - `zr_archive` (type_alias, line 22) `typedef struct zr_archive zr_archive;`
  - `zr_open` (function, line 27) `zr_archive *zr_open(const uint8_t *data, size_t len);`
  - `zr_crx_payload` (function, line 32) `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len);`
  - `zr_count` (function, line 34) `size_t zr_count(const zr_archive *a);`
  - `zr_name` (function, line 37) `const char *zr_name(const zr_archive *a, size_t i);`
  - `zr_find` (function, line 40) `long zr_find(const zr_archive *a, const char *name);`
  - `out` (function, line 43) `* most cap and everything checks out (method, sizes, CRC-32, local header). NULL otherwise. */ uint8_t...`
  - `zr_free` (function, line 47) `void zr_free(zr_archive *a);`
  - `FREEDOM_ZIP_READ_H` (macro, line 2) `#define FREEDOM_ZIP_READ_H`
  - `ZR_MAX_ARCHIVE` (macro, line 19) `#define ZR_MAX_ARCHIVE`
  - `ZR_MAX_ENTRIES` (macro, line 20) `#define ZR_MAX_ENTRIES`
  - `ZR_MAX_NAME` (macro, line 21) `#define ZR_MAX_NAME`
- Imported by: `fuzz/fuzz_zip_read.c`, `src/webext_store.c`, `src/zip_read.c`, `tests/test_zip_read.c`

## include/zoom.h
- Doc: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Layer: utility
- Language: h
- Symbols:
  - `zm_clamp` (function, line 26) `int zm_clamp(int pct);`
  - `zm_zoom_in` (function, line 29) `int zm_zoom_in(int pct);`
  - `zm_zoom_out` (function, line 32) `int zm_zoom_out(int pct);`
  - `zm_reset` (function, line 35) `int zm_reset(void);`
  - `zm_scale` (function, line 38) `double zm_scale(int pct);`
  - `zm_apply` (function, line 42) `double zm_apply(double base_px, int pct);`
  - `FREEDOM_ZOOM_H` (macro, line 2) `#define FREEDOM_ZOOM_H`
  - `ZM_MIN_PCT` (macro, line 21) `#define ZM_MIN_PCT`
  - `ZM_MAX_PCT` (macro, line 22) `#define ZM_MAX_PCT`
  - `ZM_DEFAULT_PCT` (macro, line 23) `#define ZM_DEFAULT_PCT`
- Imported by: `gui/bui_window.h`, `src/prefs.c`, `src/zoom.c`, `tests/test_prefs.c`, `tests/test_zoom.c`

